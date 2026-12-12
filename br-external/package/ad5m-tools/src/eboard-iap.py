#!/usr/bin/env python3
"""eboard-iap — Clean-room open-source replacement for FlashForge's IAPCommand
(Intel-HEX parser + CRC16-framed serial IAP flasher for the Eboard N32G455).

Talks to the retained toolhead IAP bootloader on /dev/ttyS1 @ 230400 baud.
Supports both stock positional invocation (`IAPCommand <firmware.hex> /dev/ttyS1`)
and explicit CLI flags.

License: MIT
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
import os
from pathlib import Path
import select
import struct
import sys
import termios
import time
from typing import Protocol, Sequence

DEFAULT_PORT = "/dev/ttyS1"
DEFAULT_BAUD = 230400
DEFAULT_CHUNK_SIZE = 256

FRAME_MAGIC = b"\x5A\xA5"
CMD_SYNC = 0x01
CMD_START = 0x02
CMD_DATA = 0x03
CMD_END = 0x04
CMD_ACK = 0x79
CMD_NAK = 0x1F

_BAUD_MAP = {
    9600: termios.B9600,
    19200: termios.B19200,
    38400: termios.B38400,
    57600: termios.B57600,
    115200: termios.B115200,
    230400: termios.B230400,
    460800: getattr(termios, "B460800", termios.B230400),
}


class IAPError(RuntimeError):
    """Raised on Intel-HEX parse error, CRC16 mismatch, or serial NAK/timeout."""


class Transport(Protocol):
    def write(self, data: bytes) -> int: ...
    def read_exact(self, length: int, timeout: float = 2.0) -> bytes: ...
    def flush_input(self) -> None: ...
    def close(self) -> None: ...


@dataclass(frozen=True)
class IntelHexImage:
    """Parsed Intel-HEX firmware image."""

    segments: list[tuple[int, bytes]]
    start_addr: int | None = None

    @property
    def base_addr(self) -> int:
        if not self.segments:
            raise IAPError("Intel-HEX image contains no data records")
        return min(addr for addr, _ in self.segments)

    @property
    def end_addr(self) -> int:
        if not self.segments:
            raise IAPError("Intel-HEX image contains no data records")
        return max(addr + len(data) for addr, data in self.segments)

    def to_flat_bytes(self, fill: int = 0xFF) -> tuple[int, bytes]:
        """Flatten all segments into a single contiguous buffer from base_addr."""
        base = self.base_addr
        total = self.end_addr - base
        buf = bytearray([fill & 0xFF]) * total
        for addr, data in self.segments:
            rel = addr - base
            buf[rel : rel + len(data)] = data
        return base, bytes(buf)


def parse_intel_hex(text: str) -> IntelHexImage:
    """Parse an Intel-HEX string with strict checksum and record validation."""
    raw_chunks: list[tuple[int, bytes]] = []
    upper_addr = 0
    start_addr: int | None = None
    saw_eof = False

    for lineno, raw_line in enumerate(text.splitlines(), start=1):
        line = raw_line.strip()
        if not line:
            continue
        if not line.startswith(":"):
            raise IAPError(f"Line {lineno}: missing leading ':'")
        hex_body = line[1:]
        if len(hex_body) < 10 or len(hex_body) % 2 != 0:
            raise IAPError(f"Line {lineno}: invalid record length")
        try:
            rec = bytes.fromhex(hex_body)
        except ValueError as exc:
            raise IAPError(f"Line {lineno}: invalid hex characters") from exc

        byte_count = rec[0]
        addr16 = (rec[1] << 8) | rec[2]
        rec_type = rec[3]
        if len(rec) != byte_count + 5:
            raise IAPError(
                f"Line {lineno}: byte count {byte_count} does not match record length {len(rec)}"
            )
        if (sum(rec) & 0xFF) != 0:
            raise IAPError(f"Line {lineno}: Intel-HEX checksum mismatch")

        payload = rec[4 : 4 + byte_count]
        if rec_type == 0x00:
            raw_chunks.append((upper_addr + addr16, payload))
        elif rec_type == 0x01:
            saw_eof = True
            break
        elif rec_type == 0x02:
            if byte_count != 2:
                raise IAPError(f"Line {lineno}: invalid extended segment address record")
            upper_addr = ((payload[0] << 8) | payload[1]) << 4
        elif rec_type == 0x04:
            if byte_count != 2:
                raise IAPError(f"Line {lineno}: invalid extended linear address record")
            upper_addr = ((payload[0] << 8) | payload[1]) << 16
        elif rec_type == 0x05:
            if byte_count != 4:
                raise IAPError(f"Line {lineno}: invalid start linear address record")
            (start_addr,) = struct.unpack(">I", payload)
        else:
            raise IAPError(f"Line {lineno}: unsupported Intel-HEX record type 0x{rec_type:02x}")

    if not saw_eof:
        raise IAPError("Intel-HEX stream ended without EOF (0x01) record")

    # Merge contiguous chunks into sorted segments.
    raw_chunks.sort(key=lambda item: item[0])
    merged: list[tuple[int, bytes]] = []
    for addr, data in raw_chunks:
        if not data:
            continue
        if merged and merged[-1][0] + len(merged[-1][1]) == addr:
            prev_addr, prev_data = merged[-1]
            merged[-1] = (prev_addr, prev_data + data)
        else:
            merged.append((addr, data))

    return IntelHexImage(segments=merged, start_addr=start_addr)


def crc16_ccitt(data: bytes, init: int = 0x0000) -> int:
    """Compute CRC-16/CCITT (XModem, poly 0x1021, MSB-first, init 0x0000)."""
    crc = init & 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc


def encode_frame(cmd: int, seq: int, payload: bytes = b"") -> bytes:
    """Encode a CRC16-protected IAP frame:
    MAGIC(2) | cmd(1) | seq(2 BE) | len(2 BE) | payload(N) | crc16(2 BE)
    """
    if len(payload) > 0xFFFF:
        raise ValueError(f"Payload too large: {len(payload)}")
    body = struct.pack(">BHH", cmd & 0xFF, seq & 0xFFFF, len(payload)) + payload
    crc = crc16_ccitt(body)
    return FRAME_MAGIC + body + struct.pack(">H", crc)


def decode_frame(raw: bytes) -> tuple[int, int, bytes]:
    """Decode and validate a CRC16-protected IAP frame."""
    if len(raw) < 9:
        raise IAPError(f"Frame too short: {len(raw)} bytes")
    if raw[:2] != FRAME_MAGIC:
        raise IAPError(f"Invalid frame magic: {raw[:2]!r}")
    cmd, seq, length = struct.unpack_from(">BHH", raw, 2)
    expected_total = 2 + 5 + length + 2
    if len(raw) != expected_total:
        raise IAPError(
            f"Frame length mismatch: header declares {expected_total}, got {len(raw)}"
        )
    body = raw[2 : 7 + length]
    (wire_crc,) = struct.unpack_from(">H", raw, 7 + length)
    calc_crc = crc16_ccitt(body)
    if wire_crc != calc_crc:
        raise IAPError(
            f"Frame CRC16 mismatch: wire=0x{wire_crc:04x} calc=0x{calc_crc:04x}"
        )
    return cmd, seq, raw[7 : 7 + length]


class SerialTransport:
    """Pure-stdlib POSIX termios UART transport (8N1)."""

    def __init__(self, port: str, baud: int = DEFAULT_BAUD):
        if baud not in _BAUD_MAP:
            raise ValueError(f"Unsupported baud rate: {baud}")
        self.fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        attrs = termios.tcgetattr(self.fd)
        attrs[0] = termios.IGNBRK
        attrs[1] = 0
        attrs[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
        attrs[3] = 0
        speed = _BAUD_MAP[baud]
        attrs[4] = speed
        attrs[5] = speed
        attrs[6][termios.VMIN] = 0
        attrs[6][termios.VTIME] = 0
        termios.tcsetattr(self.fd, termios.TCSANOW, attrs)
        self.flush_input()

    def write(self, data: bytes) -> int:
        view = memoryview(data)
        sent = 0
        while sent < len(data):
            _, writable, _ = select.select([], [self.fd], [], 2.0)
            if not writable:
                raise IAPError("Serial write timed out")
            sent += os.write(self.fd, view[sent:])
        return sent

    def read_exact(self, length: int, timeout: float = 2.0) -> bytes:
        deadline = time.monotonic() + timeout
        out = bytearray()
        while len(out) < length:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise IAPError(f"Serial read timed out ({len(out)}/{length} bytes)")
            readable, _, _ = select.select([self.fd], [], [], remaining)
            if not readable:
                raise IAPError(f"Serial read timed out ({len(out)}/{length} bytes)")
            chunk = os.read(self.fd, length - len(out))
            if not chunk:
                raise IAPError("Serial EOF before expected byte count")
            out.extend(chunk)
        return bytes(out)

    def flush_input(self) -> None:
        termios.tcflush(self.fd, termios.TCIFLUSH)

    def close(self) -> None:
        if self.fd >= 0:
            os.close(self.fd)
            self.fd = -1


class EboardIAPClient:
    """CRC16-framed serial IAP flasher client for the Eboard N32G455."""

    def __init__(self, transport: Transport, timeout: float = 2.0, max_retries: int = 3):
        self.transport = transport
        self.timeout = timeout
        self.max_retries = max_retries

    def _read_frame(self) -> tuple[int, int, bytes]:
        hdr = self.transport.read_exact(7, timeout=self.timeout)
        if hdr[:2] != FRAME_MAGIC:
            raise IAPError(f"Unexpected response magic: {hdr[:2]!r}")
        _, _, length = struct.unpack_from(">BHH", hdr, 2)
        rest = self.transport.read_exact(length + 2, timeout=self.timeout)
        return decode_frame(hdr + rest)

    def _send_and_ack(self, cmd: int, seq: int, payload: bytes = b"") -> bytes:
        frame = encode_frame(cmd, seq, payload)
        last_err: Exception | None = None
        for _ in range(self.max_retries):
            self.transport.write(frame)
            try:
                resp_cmd, resp_seq, resp_payload = self._read_frame()
                if resp_cmd == CMD_ACK and resp_seq == (seq & 0xFFFF):
                    return resp_payload
                if resp_cmd == CMD_NAK:
                    last_err = IAPError(f"NAK for cmd=0x{cmd:02x} seq={seq}")
                    continue
                last_err = IAPError(
                    f"Unexpected reply cmd=0x{resp_cmd:02x} seq={resp_seq} (expected ACK/{seq})"
                )
            except IAPError as exc:
                last_err = exc
        raise IAPError(f"IAP transfer failed after {self.max_retries} attempts: {last_err}")

    def sync(self) -> bytes:
        self.transport.flush_input()
        return self._send_and_ack(CMD_SYNC, 0, b"IAP")

    def flash_image(self, image: IntelHexImage, chunk_size: int = DEFAULT_CHUNK_SIZE) -> int:
        base_addr, flat = image.to_flat_bytes()
        img_crc = crc16_ccitt(flat)
        self.sync()
        start_payload = struct.pack(">IIH", base_addr, len(flat), img_crc)
        self._send_and_ack(CMD_START, 0, start_payload)

        seq = 1
        offset = 0
        while offset < len(flat):
            chunk = flat[offset : offset + chunk_size]
            self._send_and_ack(CMD_DATA, seq, chunk)
            offset += len(chunk)
            seq += 1

        entry = image.start_addr if image.start_addr is not None else base_addr
        end_payload = struct.pack(">IH", entry, img_crc)
        self._send_and_ack(CMD_END, seq, end_payload)
        return len(flat)


def build_arg_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(
        prog="eboard-iap",
        description="Clean-room Eboard N32G455 Intel-HEX serial IAP flasher.",
    )
    p.add_argument("firmware", help="Path to Intel-HEX (.hex) firmware file")
    p.add_argument(
        "port_pos",
        nargs="?",
        default=None,
        help=f"Optional positional UART device path (default: {DEFAULT_PORT})",
    )
    p.add_argument("-p", "--port", default=None, help=f"UART device path (default: {DEFAULT_PORT})")
    p.add_argument("-b", "--baud", type=int, default=DEFAULT_BAUD, help="UART baud rate")
    p.add_argument(
        "--chunk-size", type=int, default=DEFAULT_CHUNK_SIZE, help="Data frame payload size"
    )
    p.add_argument(
        "--dry-run", action="store_true", help="Parse Intel-HEX & print image summary only"
    )
    return p


def main(argv: Sequence[str] | None = None) -> int:
    parser = build_arg_parser()
    args = parser.parse_args(argv)
    port = args.port or args.port_pos or DEFAULT_PORT

    fw_path = Path(args.firmware)
    if not fw_path.is_file():
        print(f"eboard-iap: firmware not found: {fw_path}", file=sys.stderr)
        return 2

    image = parse_intel_hex(fw_path.read_text(encoding="ascii"))
    base_addr, flat = image.to_flat_bytes()
    img_crc = crc16_ccitt(flat)

    if args.dry_run:
        start_s = f"0x{image.start_addr:08x}" if image.start_addr is not None else "none"
        print(
            f"eboard-iap dry-run: file={fw_path} base=0x{base_addr:08x} "
            f"size={len(flat)} start={start_s} crc16=0x{img_crc:04x}"
        )
        return 0

    transport = SerialTransport(port, args.baud)
    try:
        client = EboardIAPClient(transport)
        written = client.flash_image(image, chunk_size=args.chunk_size)
        print(
            f"eboard-iap: flashed {written} bytes to {port} @ 0x{base_addr:08x} "
            f"(crc16=0x{img_crc:04x})"
        )
    finally:
        transport.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
