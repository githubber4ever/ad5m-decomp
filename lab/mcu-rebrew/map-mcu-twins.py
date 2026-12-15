#!/usr/bin/env python3
"""Map byte-identical and relocation-normalized twin functions between
FlashForge AD5M/AD5M Pro Nationstech N32G455 MCU firmwares
(Mainboard-20230831.elf vs Eboard-20231012.elf, plus stock OTA archive scan).

Features:
  - Stdlib-only (Python 3.11+ with tomllib); reads ELF32 ARM images or raw .bin/.hex.
  - Pure-Python ARM Thumb-2 decoder & 3-tier normalizer:
      1. EXACT         : raw bytes identical
      2. RELOC         : same size; external BL/BLX/B.W/B<cc>.W/B.N/B<cc>.N targets
                         and Flash/SRAM literal pool pointers normalized; MMIO
                         peripheral addresses & numeric constants preserved
      3. RELOC_ALIGNED : same normalized instruction stream & ordered pool values,
                         tolerating +/-2 B literal-pool alignment padding shifts
  - Anchored Mainboard twin report (against rebrew-functions.toml)
  - Whole-binary function discovery & Mainboard <-> Eboard twin overlap (% of .text)
  - Annotated Eboard-only and Mainboard-only delta summaries (Klipper command_index
    handlers, vector table IRQs, MMIO peripherals, .rodata string references)
  - Optional scan of stock OTA archives ($FF5ADM_STOCK_DIR, else a sibling
    ff5adm-fw-archive checkout's blobs/stock) to inventory all Mainboard/Eboard
    firmware revisions and measure pairwise twin overlap.
"""

from __future__ import annotations

import argparse
import hashlib
import io
import json
import os
import re
import struct
import sys
import tarfile
import tomllib
import zipfile
import zlib
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

# @dataclass KW_ONLY lookup needs this module in sys.modules; importlib
# loaders that exec without registering first would otherwise fail.
if __name__ not in sys.modules:
    import types as _types

    class _LiveModule(_types.ModuleType):
        @property
        def __dict__(self):  # dataclass reads its module globals via this
            return globals()

    sys.modules[__name__] = _LiveModule(__name__)
    del _types, _LiveModule

# Nationstech N32G45x Cortex-M4F standard vector table names (indices 0..97)
VECTOR_NAMES: dict[int, str] = {
    1: "Reset_Handler",
    2: "NMI_Handler",
    3: "HardFault_Handler",
    4: "MemManage_Handler",
    5: "BusFault_Handler",
    6: "UsageFault_Handler",
    11: "SVC_Handler",
    12: "DebugMon_Handler",
    14: "PendSV_Handler",
    15: "SysTick_Handler",
    16: "WWDG_IRQHandler",
    17: "PVD_IRQHandler",
    18: "TAMPER_IRQHandler",
    19: "RTC_IRQHandler",
    20: "FLASH_IRQHandler",
    21: "RCC_IRQHandler",
    22: "EXTI0_IRQHandler",
    23: "EXTI1_IRQHandler",
    24: "EXTI2_IRQHandler",
    25: "EXTI3_IRQHandler",
    26: "EXTI4_IRQHandler",
    27: "DMA1_Channel1_IRQHandler",
    28: "DMA1_Channel2_IRQHandler",
    29: "DMA1_Channel3_IRQHandler",
    30: "DMA1_Channel4_IRQHandler",
    31: "DMA1_Channel5_IRQHandler",
    32: "DMA1_Channel6_IRQHandler",
    33: "DMA1_Channel7_IRQHandler",
    34: "ADC1_2_IRQHandler",
    35: "USB_HP_CAN1_TX_IRQHandler",
    36: "USB_LP_CAN1_RX0_IRQHandler",
    37: "CAN1_RX1_IRQHandler",
    38: "CAN1_SCE_IRQHandler",
    39: "EXTI9_5_IRQHandler",
    40: "TIM1_BRK_IRQHandler",
    41: "TIM1_UP_IRQHandler",
    42: "TIM1_TRG_COM_IRQHandler",
    43: "TIM1_CC_IRQHandler",
    44: "TIM2_IRQHandler",
    45: "TIM3_IRQHandler",
    46: "TIM4_IRQHandler",
    47: "I2C1_EV_IRQHandler",
    48: "I2C1_ER_IRQHandler",
    49: "I2C2_EV_IRQHandler",
    50: "I2C2_ER_IRQHandler",
    51: "SPI1_IRQHandler",
    52: "SPI2_I2S2_IRQHandler",
    53: "USART1_IRQHandler",
    54: "USART2_IRQHandler",
    55: "USART3_IRQHandler",
    56: "EXTI15_10_IRQHandler",
    57: "RTCAlarm_IRQHandler",
    58: "USBWakeUp_IRQHandler",
    59: "TIM8_BRK_IRQHandler",
    60: "TIM8_UP_IRQHandler",
    61: "TIM8_TRG_COM_IRQHandler",
    62: "TIM8_CC_IRQHandler",
    63: "ADC3_4_IRQHandler",
    66: "TIM5_IRQHandler",
    67: "SPI3_I2S3_IRQHandler",
    68: "UART4_IRQHandler",
    69: "UART5_IRQHandler",
    70: "TIM6_IRQHandler",
    71: "TIM7_IRQHandler",
    72: "DMA2_Channel1_IRQHandler",
    73: "DMA2_Channel2_IRQHandler",
    74: "DMA2_Channel3_IRQHandler",
    75: "DMA2_Channel4_IRQHandler",
    76: "DMA2_Channel5_IRQHandler",
    79: "UART6_IRQHandler",
    80: "UART7_IRQHandler",
}

# Nationstech N32G45x peripheral base address ranges for annotation
PERIPH_RANGES: list[tuple[int, int, str]] = [
    (0x40000000, 0x40000400, "TIM2"),
    (0x40000400, 0x40000800, "TIM3"),
    (0x40000800, 0x40000C00, "TIM4"),
    (0x40000C00, 0x40001000, "TIM5"),
    (0x40001000, 0x40001400, "TIM6"),
    (0x40001400, 0x40001800, "TIM7"),
    (0x40002800, 0x40002C00, "RTC"),
    (0x40002C00, 0x40003000, "WWDG"),
    (0x40003000, 0x40003400, "IWDG"),
    (0x40003800, 0x40003C00, "SPI2"),
    (0x40003C00, 0x40004000, "SPI3"),
    (0x40004400, 0x40004800, "USART2"),
    (0x40004800, 0x40004C00, "USART3"),
    (0x40004C00, 0x40005000, "UART4"),
    (0x40005000, 0x40005400, "UART5"),
    (0x40005400, 0x40005800, "I2C1"),
    (0x40005800, 0x40005C00, "I2C2"),
    (0x40005C00, 0x40006000, "USB"),
    (0x40006400, 0x40006800, "CAN1"),
    (0x40006C00, 0x40007000, "BKP"),
    (0x40007000, 0x40007400, "PWR"),
    (0x40007400, 0x40007800, "DAC"),
    (0x40010000, 0x40010400, "AFIO"),
    (0x40010400, 0x40010800, "EXTI"),
    (0x40010800, 0x40010C00, "GPIOA"),
    (0x40010C00, 0x40011000, "GPIOB"),
    (0x40011000, 0x40011400, "GPIOC"),
    (0x40011400, 0x40011800, "GPIOD"),
    (0x40011800, 0x40011C00, "GPIOE"),
    (0x40012C00, 0x40013000, "TIM1"),
    (0x40013000, 0x40013400, "SPI1"),
    (0x40013400, 0x40013800, "TIM8"),
    (0x40013800, 0x40013C00, "USART1"),
    (0x40015000, 0x40015400, "UART6"),
    (0x40015400, 0x40015800, "UART7"),
    (0x40020000, 0x40020400, "DMA1"),
    (0x40020400, 0x40020800, "DMA2"),
    (0x40020800, 0x40020C00, "ADC1"),
    (0x40020C00, 0x40021000, "ADC2"),
    (0x40021000, 0x40021400, "RCC"),
    (0x40021800, 0x40021C00, "ADC3"),
    (0x40021C00, 0x40022000, "ADC4"),
    (0x40022000, 0x40022400, "FLASH"),
    (0x40023000, 0x40023400, "CRC"),
    (0xE000E010, 0xE000E020, "SysTick"),
    (0xE000E100, 0xE000E500, "NVIC"),
    (0xE000ED00, 0xE000EF00, "SCB"),
    (0xE0001000, 0xE0002000, "DWT"),
]

# Standard GNU Arm Embedded crti.o/crtn.o _init/_fini sequence at end of .text
INIT_FINI_SIG = bytes.fromhex("f8b500bff8bc08bc9e467047")  # push {r3-r7,lr}; nop; pop {r3-r7}; pop {r3}; mov lr,r3; bx lr

SRAM_START = 0x20000000
SRAM_END = 0x20024000  # 144 KB SRAM on N32G455

# Bound decompressed archive members and HEX spans so a crafted OTA/HEX
# fails closed instead of exhausting memory (stock MCU blobs are <1 MB).
_MAX_MEMBER_BYTES = 512 * 1024 * 1024
_MAX_HEX_SPAN_BYTES = 64 * 1024 * 1024
# Klipper identify JSON is a few KB; cap zlib output so a crafted ELF
# cannot exhaust memory via a decompression bomb (cf. _read_capped).
_MAX_KLIPPER_DICT_BYTES = 4 * 1024 * 1024


def _read_capped(fh, label: str = "archive member") -> bytes:
    chunks: list[bytes] = []
    total = 0
    while True:
        chunk = fh.read(1024 * 1024)
        if not chunk:
            break
        total += len(chunk)
        if total > _MAX_MEMBER_BYTES:
            raise ValueError(f"{label} exceeds {_MAX_MEMBER_BYTES}-byte cap")
        chunks.append(chunk)
    return b"".join(chunks)


def _zip_read_capped(zf: zipfile.ZipFile, name: str) -> bytes:
    with zf.open(name) as fh:
        return _read_capped(fh, name)


def periph_name(addr: int) -> str | None:
    for lo, hi, name in PERIPH_RANGES:
        if lo <= addr < hi:
            return name
    return None


def decode_intel_hex(hex_bytes: bytes) -> tuple[int, bytes]:
    """Decode Intel HEX bytes into (base_va, raw_bytes)."""
    upper = 0
    chunks: dict[int, bytes] = {}
    for lineno, raw_line in enumerate(hex_bytes.decode("ascii", errors="strict").splitlines(), start=1):
        line = raw_line.strip()
        if not line:
            continue
        if not line.startswith(":"):
            raise ValueError(f"Invalid Intel HEX line {lineno}: {line[:30]!r}")
        try:
            rec = bytes.fromhex(line[1:])
        except ValueError as error:
            raise ValueError(f"Invalid Intel HEX line {lineno}: non-hex data: {line[:30]!r}") from error
        if len(rec) < 5:
            raise ValueError(f"Invalid Intel HEX line {lineno}: truncated record: {line[:30]!r}")
        if (sum(rec) & 0xFF) != 0:
            raise ValueError(f"Invalid Intel HEX line {lineno}: checksum mismatch")
        count = rec[0]
        if len(rec) != count + 5:
            raise ValueError(f"Invalid Intel HEX line {lineno}: truncated record: {line[:30]!r}")
        addr16 = (rec[1] << 8) | rec[2]
        rtype = rec[3]
        data = rec[4 : 4 + count]
        if len(data) != count:
            raise ValueError(f"Invalid Intel HEX line {lineno}: length mismatch")
        if rtype == 0x00:
            if count == 0:
                continue
            addr = upper + addr16
            for existing_addr, existing_data in chunks.items():
                overlap_start = max(addr, existing_addr)
                overlap_end = min(addr + len(data), existing_addr + len(existing_data))
                if overlap_start < overlap_end:
                    new_slice = data[overlap_start - addr : overlap_end - addr]
                    old_slice = existing_data[overlap_start - existing_addr : overlap_end - existing_addr]
                    if new_slice != old_slice:
                        raise ValueError(f"Conflicting Intel HEX data at 0x{overlap_start:08x}")
            # Keep the longer record at a duplicate address; overwriting
            # with a shorter identical prefix would truncate the image.
            if addr not in chunks or len(data) > len(chunks[addr]):
                chunks[addr] = data
        elif rtype == 0x01:
            if count != 0:
                raise ValueError(f"Invalid Intel HEX line {lineno}: bad end-of-file record: {line[:30]!r}")
            # Fail closed on any non-blank content after EOF record.
            for tail in hex_bytes.decode("ascii", errors="strict").splitlines()[lineno:]:
                if tail.strip():
                    raise ValueError(f"Data after Intel HEX end-of-file record: {tail.strip()[:30]!r}")
            break
        elif rtype == 0x02:
            if count != 2:
                raise ValueError(f"Invalid Intel HEX line {lineno}: bad extended segment address record: {line[:30]!r}")
            upper = ((data[0] << 8) | data[1]) << 4
        elif rtype == 0x04:
            if count != 2:
                raise ValueError(f"Invalid Intel HEX line {lineno}: bad extended linear address record: {line[:30]!r}")
            upper = ((data[0] << 8) | data[1]) << 16
        elif rtype in (0x03, 0x05):
            # Start Segment/Linear Address: carries no flash data (stock
            # Eboard HEX includes type 05); validate shape, then ignore.
            if count != 4:
                raise ValueError(f"Invalid Intel HEX line {lineno}: bad start address record: {line[:30]!r}")
        else:
            raise ValueError(f"Invalid Intel HEX line {lineno}: unsupported Intel HEX record type {rtype}: {line[:30]!r}")
    else:
        raise ValueError("Truncated Intel HEX file: missing end-of-file record")
    if not chunks:
        raise ValueError("Empty Intel HEX file: no data records")
    min_addr = min(chunks)
    max_addr = max(a + len(d) for a, d in chunks.items())
    if max_addr - min_addr > _MAX_HEX_SPAN_BYTES:
        raise ValueError(f"Intel HEX span {max_addr - min_addr} bytes exceeds {_MAX_HEX_SPAN_BYTES}-byte cap")
    buf = bytearray([0xFF] * (max_addr - min_addr))
    for a, d in chunks.items():
        buf[a - min_addr : a - min_addr + len(d)] = d
    return min_addr, bytes(buf)


def load_elf_text(path: Path) -> tuple[int, bytes]:
    """Extract .text (sh_addr, raw_bytes) from an ELF32 little-endian ARM image."""
    blob = path.read_bytes()
    if len(blob) < 52 or blob[:4] != b"\x7fELF" or blob[4] != 1 or blob[5] != 1:
        raise ValueError(f"{path}: not an ELF32 little-endian file")
    try:
        e_shoff = struct.unpack_from("<I", blob, 32)[0]
        e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", blob, 46)
        if e_shoff == 0 or e_shentsize < 24 or e_shnum == 0 or e_shstrndx >= e_shnum:
            raise ValueError(f"{path}: invalid ELF section header table")
        shstr_base = e_shoff + e_shstrndx * e_shentsize
        shstr_off = struct.unpack_from("<I", blob, shstr_base + 16)[0]
        shstr_sz = struct.unpack_from("<I", blob, shstr_base + 20)[0]
        if shstr_off + shstr_sz > len(blob):
            raise ValueError(f"{path}: truncated ELF string table")
        shstr = blob[shstr_off : shstr_off + shstr_sz]
        for i in range(e_shnum):
            ent = e_shoff + i * e_shentsize
            sh_name, _sh_type, _sh_flags, sh_addr, sh_offset, sh_size = struct.unpack_from("<IIIIII", blob, ent)
            if sh_name >= len(shstr):
                raise ValueError(f"{path}: ELF section name out of range")
            end = shstr.find(b"\x00", sh_name)
            if end < 0:
                raise ValueError(f"{path}: unterminated ELF section name")
            name = shstr[sh_name:end].decode("ascii", errors="replace")
            if name == ".text":
                if sh_offset + sh_size > len(blob):
                    raise ValueError(f"{path}: truncated ELF .text section")
                return sh_addr, blob[sh_offset : sh_offset + sh_size]
    except struct.error as error:
        raise ValueError(f"{path}: truncated ELF file") from error
    raise ValueError(f"{path}: no .text section found")


def is_thumb32(hw1: int) -> bool:
    return (hw1 >> 11) in (0x1D, 0x1E, 0x1F)


def decode_bl_target(pc: int, hw1: int, hw2: int) -> int:
    """Decode Thumb-2 32-bit BL / B.W target address."""
    s = (hw1 >> 10) & 1
    imm10 = hw1 & 0x3FF
    j1 = (hw2 >> 13) & 1
    j2 = (hw2 >> 11) & 1
    imm11 = hw2 & 0x7FF
    i1 = 1 - (j1 ^ s)
    i2 = 1 - (j2 ^ s)
    imm25 = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1)
    if s:
        imm25 -= 1 << 25
    return (pc + 4 + imm25) & 0xFFFFFFFF


def decode_bcc_w_target(pc: int, hw1: int, hw2: int) -> int:
    """Decode Thumb-2 32-bit conditional B<cc>.W target address."""
    s = (hw1 >> 10) & 1
    imm6 = hw1 & 0x3F
    j1 = (hw2 >> 13) & 1
    j2 = (hw2 >> 11) & 1
    imm11 = hw2 & 0x7FF
    imm21 = (s << 20) | (j2 << 19) | (j1 << 18) | (imm6 << 12) | (imm11 << 1)
    if s:
        imm21 -= 1 << 21
    return (pc + 4 + imm21) & 0xFFFFFFFF


def decode_b_n_target(pc: int, hw1: int) -> int:
    imm11 = hw1 & 0x7FF
    if imm11 & 0x400:
        imm11 -= 0x800
    return (pc + 4 + (imm11 << 1)) & 0xFFFFFFFF


def decode_bcc_n_target(pc: int, hw1: int) -> int:
    imm8 = hw1 & 0xFF
    if imm8 & 0x80:
        imm8 -= 0x100
    return (pc + 4 + (imm8 << 1)) & 0xFFFFFFFF


@dataclass
class FunctionInfo:
    va: int
    size: int
    raw: bytes
    reloc_sig: bytes = b""
    aligned_sig: bytes = b""
    name: str = ""
    source_file: str = ""
    kind: str = ""
    status: str = ""
    klipper_cmds: list[str] = field(default_factory=list)
    vector_names: list[str] = field(default_factory=list)
    peripherals: list[str] = field(default_factory=list)
    strings: list[str] = field(default_factory=list)
    pool_flash_ptrs: list[int] = field(default_factory=list)
    callees: list[int] = field(default_factory=list)


class FirmwareImage:
    """Loaded Cortex-M4F flash image with layout, symbols, and function discovery."""

    def __init__(self, name: str, base_va: int, raw: bytes) -> None:
        self.name = name
        self.base_va = base_va
        self.raw = raw
        self.end_va = base_va + len(raw)
        self.sha256 = hashlib.sha256(raw).hexdigest()

        # Vector table is 400 B (0x190) on N32G45x
        self.vec_size = 0x190
        if len(raw) < self.vec_size:
            raise ValueError(
                f"{name}: image too small for vector table ({len(raw)} B < {self.vec_size} B)"
            )
        self.code_start = base_va + self.vec_size
        self.code_end = self._detect_code_end()

        # Vector table entries -> function VA -> list of vector names
        self.vector_map: dict[int, list[str]] = defaultdict(list)
        self.reset_va: int = 0
        self.default_handler_va: int = 0
        self._parse_vectors()

        # Klipper identify dict & command_index
        self.klipper_dict_va: int | None = None
        self.klipper_dict: dict[str, Any] | None = None
        self.command_index_va: int | None = None
        self.cmd_handlers: dict[int, list[str]] = defaultdict(list)
        self._parse_klipper_metadata()

        # Discovered functions (populated on demand)
        self.functions: list[FunctionInfo] = []

    def is_flash_addr(self, addr: int) -> bool:
        return self.base_va <= addr < self.end_va

    def is_code_addr(self, addr: int) -> bool:
        return self.code_start <= addr < self.code_end

    def read_u16(self, va: int) -> int:
        off = va - self.base_va
        if off < 0 or off + 2 > len(self.raw):
            raise ValueError(f"read_u16 out of bounds: va=0x{va:08x} in {self.name}")
        return struct.unpack_from("<H", self.raw, off)[0]

    def read_u32(self, va: int) -> int:
        off = va - self.base_va
        if off < 0 or off + 4 > len(self.raw):
            raise ValueError(f"read_u32 out of bounds: va=0x{va:08x} in {self.name}")
        return struct.unpack_from("<I", self.raw, off)[0]

    def read_bytes(self, va: int, size: int) -> bytes:
        if size < 0:
            raise ValueError(f"read_bytes negative size: {size}")
        off = va - self.base_va
        if off < 0 or off + size > len(self.raw):
            raise ValueError(
                f"read_bytes out of bounds: va=0x{va:08x} size={size} in {self.name}"
            )
        return self.raw[off : off + size]

    def read_cstr(self, va: int, max_len: int = 64) -> str | None:
        if not (self.code_end <= va < self.end_va):
            return None
        off = va - self.base_va
        end = self.raw.find(b"\x00", off, min(len(self.raw), off + max_len))
        if end <= off:
            return None
        chunk = self.raw[off:end]
        if len(chunk) < 3:
            return None
        if all(0x20 <= b < 0x7F for b in chunk):
            return chunk.decode("ascii")
        return None

    def _detect_code_end(self) -> int:
        # Look for _init / _fini pair at the end of .text
        pos = self.raw.rfind(INIT_FINI_SIG)
        if pos != -1:
            end_off = pos + len(INIT_FINI_SIG)
            # Align up to 4 bytes
            end_off = (end_off + 3) & ~3
            return self.base_va + end_off
        # Fallback: locate Klipper zlib dict and walk back
        return self.end_va

    def _parse_vectors(self) -> None:
        counts: Counter[int] = Counter()
        for idx in range(1, self.vec_size // 4):
            val = struct.unpack_from("<I", self.raw, idx * 4)[0]
            if (val & 1) and self.is_code_addr(val & ~1):
                va = val & ~1
                counts[va] += 1
                vname = VECTOR_NAMES.get(idx, f"IRQ_{idx - 16}_Handler")
                self.vector_map[va].append(vname)
                if idx == 1:
                    self.reset_va = va
        if counts:
            most_common_va, cnt = counts.most_common(1)[0]
            if cnt >= 5:
                self.default_handler_va = most_common_va
                self.vector_map[most_common_va] = ["Default_Handler"]

    def _parse_klipper_metadata(self) -> None:
        # 1. Find zlib-compressed Klipper identify JSON in .rodata
        start_off = self.code_end - self.base_va
        for i in range(start_off, len(self.raw) - 2):
            if self.raw[i] == 0x78 and self.raw[i + 1] in (0x9C, 0xDA, 0x5E, 0x01):
                try:
                    _obj = zlib.decompressobj()
                    dec = _obj.decompress(self.raw[i:], _MAX_KLIPPER_DICT_BYTES + 1)
                    if len(dec) > _MAX_KLIPPER_DICT_BYTES or not _obj.eof:
                        continue
                    if dec.startswith(b'{"build_versions"'):
                        self.klipper_dict_va = self.base_va + i
                        self.klipper_dict = json.loads(dec)
                        break
                except Exception:
                    continue

        if not self.klipper_dict:
            return

        id_to_cmd: dict[int, str] = {}
        _commands = self.klipper_dict.get("commands", {})
        if not isinstance(_commands, dict):
            return
        for cmd_fmt, msg_id in _commands.items():
            if not isinstance(cmd_fmt, str) or not cmd_fmt.split():
                continue
            try:
                _mid = int(msg_id)
            except (TypeError, ValueError):
                continue
            if isinstance(msg_id, float) and msg_id != _mid:
                continue
            id_to_cmd[_mid] = cmd_fmt.split()[0]

        # 2. Scan .rodata for command_index (contiguous 12-byte entries with msg_id 1..N)
        n_cmds = len(id_to_cmd)
        for off in range(start_off, len(self.raw) - 12 * 10, 4):
            ok = True
            for k in range(10):
                w0, w1, w2 = struct.unpack_from("<III", self.raw, off + k * 12)
                if (w0 & 0xFF) != (k + 1):
                    ok = False
                    break
                if not ((w2 & 1) and self.is_code_addr(w2 & ~1)):
                    ok = False
                    break
                if w1 != 0 and not (self.code_end <= w1 < self.end_va):
                    ok = False
                    break
            if ok:
                self.command_index_va = self.base_va + off
                for k in range(n_cmds):
                    if off + (k + 1) * 12 > len(self.raw):
                        break
                    w0, w1, w2 = struct.unpack_from("<III", self.raw, off + k * 12)
                    msg_id = w0 & 0xFF
                    if msg_id != k + 1 or not ((w2 & 1) and self.is_code_addr(w2 & ~1)):
                        break
                    fn_va = w2 & ~1
                    cmd_name = id_to_cmd.get(msg_id, f"cmd_{msg_id}")
                    self.cmd_handlers[fn_va].append(cmd_name)
                break

    def normalize_function(self, va: int, size: int) -> tuple[bytes, bytes, list[str], list[str], list[int], list[int]]:
        """Normalize a Thumb-2 function at [va, va+size).

        Returns:
          (reloc_sig, aligned_sig, peripherals, strings, pool_flash_ptrs, callees)
        """
        fn_end = va + size
        raw = self.read_bytes(va, size)

        # Pass 1: find all literal pool slots referenced by PC-relative loads inside [va, fn_end)
        pool_addrs: dict[int, int] = {}  # addr -> width (4 or 8)
        pc = va
        while pc < fn_end:
            if pc in pool_addrs:
                pc += pool_addrs[pc]
                continue
            if pc + 2 > fn_end:
                break
            hw1 = struct.unpack_from("<H", raw, pc - va)[0]
            if is_thumb32(hw1) and pc + 4 <= fn_end:
                hw2 = struct.unpack_from("<H", raw, pc + 2 - va)[0]
                # LDR.W Rt, [PC, #+/-imm12]
                if (hw1 & 0xFF7F) == 0xF85F:
                    u = (hw1 >> 7) & 1
                    imm12 = hw2 & 0xFFF
                    base = (pc + 4) & ~3
                    target = base + imm12 if u else base - imm12
                    if va <= target <= fn_end - 4:
                        pool_addrs[target] = 4
                # VLDR Sd/Dd, [PC, #+/-imm8*4]
                elif (hw1 & 0xFF3F) == 0xED1F and (hw2 & 0x0E00) == 0x0A00:
                    u = (hw1 >> 7) & 1
                    is_double = (hw2 >> 8) & 1
                    imm = (hw2 & 0xFF) << 2
                    base = (pc + 4) & ~3
                    target = base + imm if u else base - imm
                    width = 8 if is_double else 4
                    if va <= target <= fn_end - width:
                        pool_addrs[target] = width
                pc += 4
            else:
                # 16-bit LDR Rt, [PC, #imm8*4]
                if (hw1 & 0xF800) == 0x4800:
                    target = ((pc + 4) & ~3) + ((hw1 & 0xFF) << 2)
                    if va <= target <= fn_end - 4:
                        pool_addrs[target] = 4
                pc += 2

        # Mark all bytes belonging to literal pools
        pool_byte_set: set[int] = set()
        for paddr, pw in pool_addrs.items():
            for k in range(pw):
                pool_byte_set.add(paddr + k)

        # Pass 2: build reloc_sig (same-size normalized) and aligned_sig (alignment-tolerant)
        reloc_out = bytearray()
        aligned_insns = bytearray()
        aligned_pools = bytearray()
        pool_order: dict[int, int] = {}

        periphs: list[str] = []
        strings: list[str] = []
        flash_ptrs: list[int] = []
        callees: list[int] = []

        def norm_pool_word(val: int) -> bytes:
            if self.is_flash_addr(val & ~1):
                flash_ptrs.append(val)
                s = self.read_cstr(val)
                if s is not None and s not in strings:
                    strings.append(s)
                if val & 1 and self.is_code_addr(val & ~1):
                    return b"PFC\x00"  # Pool Flash Code ptr
                return b"PFD\x00"  # Pool Flash Data ptr
            if SRAM_START <= val < SRAM_END:
                return b"PSR\x00"  # Pool SRAM ptr
            pn = periph_name(val)
            if pn is not None and pn not in periphs:
                periphs.append(pn)
            return struct.pack("<I", val)

        def record_pool_ref(target: int, width: int) -> int:
            if target not in pool_order:
                pool_order[target] = len(pool_order)
                if va <= target <= fn_end - width:
                    for woff in range(0, width, 4):
                        val = struct.unpack_from("<I", raw, target + woff - va)[0]
                        aligned_pools.extend(norm_pool_word(val))
                elif self.is_flash_addr(target) and target + width <= self.end_va:
                    for woff in range(0, width, 4):
                        val = self.read_u32(target + woff)
                        aligned_pools.extend(norm_pool_word(val))
                else:
                    aligned_pools.extend(b"PEX\x00" * (width // 4))
            return pool_order[target]

        pc = va
        while pc < fn_end:
            if pc in pool_addrs:
                pw = pool_addrs[pc]
                for woff in range(0, pw, 4):
                    val = struct.unpack_from("<I", raw, pc + woff - va)[0]
                    reloc_out.extend(norm_pool_word(val))
                pc += pw
                continue

            # Check if this 2-byte slot is padding right before a literal pool or at function end
            if pc + 2 <= fn_end:
                hw1 = struct.unpack_from("<H", raw, pc - va)[0]
            else:
                reloc_out.append(raw[pc - va])
                pc += 1
                continue

            if hw1 in (0x0000, 0xBF00) and (
                (pc + 2 in pool_addrs) or (pc + 2 == fn_end)
            ):
                # Trailing or pre-pool alignment pad
                reloc_out.extend(struct.pack("<H", hw1))
                # Omit pure alignment pad from aligned_insns so +/-2B pool shift matches!
                pc += 2
                continue

            if is_thumb32(hw1) and pc + 4 <= fn_end and (pc + 2) not in pool_byte_set:
                hw2 = struct.unpack_from("<H", raw, pc + 2 - va)[0]
                nhw1, nhw2 = hw1, hw2
                ahw1, ahw2 = hw1, hw2

                # BL / BLX (imm)
                if (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0xD000:
                    target = decode_bl_target(pc, hw1, hw2)
                    if self.is_code_addr(target):
                        callees.append(target)
                    nhw1 = hw1 & 0xF800
                    nhw2 = hw2 & 0xD000
                    ahw1, ahw2 = nhw1, nhw2
                # B.W unconditional
                elif (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0x9000:
                    target = decode_bl_target(pc, hw1, hw2)
                    if not (va <= target < fn_end):
                        if self.is_code_addr(target):
                            callees.append(target)
                        nhw1 = hw1 & 0xF800
                        nhw2 = hw2 & 0xD000
                        ahw1, ahw2 = nhw1, nhw2
                # B<cc>.W conditional
                elif (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0x8000 and ((hw1 >> 6) & 0xF) < 14:
                    target = decode_bcc_w_target(pc, hw1, hw2)
                    if not (va <= target < fn_end):
                        if self.is_code_addr(target):
                            callees.append(target)
                        nhw1 = hw1 & 0xFBC0
                        nhw2 = hw2 & 0xD000
                        ahw1, ahw2 = nhw1, nhw2
                # LDR.W Rt, [PC, #+/-imm12]
                elif (hw1 & 0xFF7F) == 0xF85F:
                    u = (hw1 >> 7) & 1
                    imm12 = hw2 & 0xFFF
                    base = (pc + 4) & ~3
                    target = base + imm12 if u else base - imm12
                    slot = record_pool_ref(target, 4)
                    # For reloc_sig, keep exact offset; for aligned_sig, normalize to slot index
                    ahw1 = hw1 & 0xFF7F
                    ahw2 = (hw2 & 0xF000) | (slot & 0xFFF)
                # VLDR Sd/Dd, [PC, #+/-imm8*4]
                elif (hw1 & 0xFF3F) == 0xED1F and (hw2 & 0x0E00) == 0x0A00:
                    u = (hw1 >> 7) & 1
                    is_double = (hw2 >> 8) & 1
                    imm = (hw2 & 0xFF) << 2
                    base = (pc + 4) & ~3
                    target = base + imm if u else base - imm
                    slot = record_pool_ref(target, 8 if is_double else 4)
                    ahw1 = hw1 & 0xFF3F
                    ahw2 = (hw2 & 0xFF00) | (slot & 0xFF)
                # ADR.W Rd, #+/-imm12
                elif (hw1 & 0xFBEF) in (0xF20F, 0xF2AF) and (hw2 & 0x8000) == 0:
                    nhw1 = hw1 & 0xFBEF
                    nhw2 = hw2 & 0x0F00
                    ahw1, ahw2 = nhw1, nhw2

                reloc_out.extend(struct.pack("<HH", nhw1, nhw2))
                aligned_insns.extend(struct.pack("<HH", ahw1, ahw2))
                pc += 4
            else:
                nhw1 = hw1
                ahw1 = hw1
                # 16-bit LDR Rt, [PC, #imm8*4]
                if (hw1 & 0xF800) == 0x4800:
                    target = ((pc + 4) & ~3) + ((hw1 & 0xFF) << 2)
                    slot = record_pool_ref(target, 4)
                    ahw1 = (hw1 & 0xFF00) | (slot & 0xFF)
                # 16-bit ADR Rd, #imm8*4
                elif (hw1 & 0xF800) == 0xA000:
                    nhw1 = hw1 & 0xFF00
                    ahw1 = nhw1
                # 16-bit B.N
                elif (hw1 & 0xF800) == 0xE000:
                    target = decode_b_n_target(pc, hw1)
                    if not (va <= target < fn_end):
                        if self.is_code_addr(target):
                            callees.append(target)
                        nhw1 = hw1 & 0xF800
                        ahw1 = nhw1
                # 16-bit B<cc>.N
                elif (hw1 & 0xF000) == 0xD000 and ((hw1 >> 8) & 0xF) < 14:
                    target = decode_bcc_n_target(pc, hw1)
                    if not (va <= target < fn_end):
                        if self.is_code_addr(target):
                            callees.append(target)
                        nhw1 = hw1 & 0xFF00
                        ahw1 = nhw1

                reloc_out.extend(struct.pack("<H", nhw1))
                aligned_insns.extend(struct.pack("<H", ahw1))
                pc += 2

        aligned_sig = bytes(aligned_insns) + b"\xFF\xFEPOOL\xFE\xFF" + bytes(aligned_pools)
        return bytes(reloc_out), aligned_sig, periphs, strings, flash_ptrs, callees

    def discover_functions(self, extra_anchors: list[tuple[int, int]] | None = None) -> list[FunctionInfo]:
        """Discover all functions in [code_start, code_end) via BL targets, vector table,
        Klipper command_index, .rodata/.text Thumb function pointers, and tail-call B.W targets.
        """
        entries: set[int] = set()

        # 1. Code start + vector table + command_index
        entries.add(self.code_start)
        entries.update(self.vector_map.keys())
        entries.update(self.cmd_handlers.keys())

        # _init and _fini at end of .text
        pos = self.raw.rfind(INIT_FINI_SIG)
        if pos != -1:
            entries.add(self.base_va + pos)
            prev = self.raw.rfind(INIT_FINI_SIG, 0, pos)
            if prev != -1 and pos - prev <= 16:
                entries.add(self.base_va + prev)

        # Optional known anchors (e.g., from rebrew-functions.toml)
        anchor_ends: dict[int, int] = {}
        if extra_anchors:
            for a_va, a_sz in extra_anchors:
                if self.is_code_addr(a_va):
                    entries.add(a_va)
                    anchor_ends[a_va] = a_va + a_sz

        # 2. Scan .rodata (and .data init) for aligned Thumb function pointers
        ro_start = self.code_end - self.base_va
        for off in range(ro_start, len(self.raw) - 3, 4):
            val = struct.unpack_from("<I", self.raw, off)[0]
            if (val & 1) and self.is_code_addr(val & ~1):
                target = val & ~1
                # Exclude pointers inside zlib stream (random bytes)
                if self.klipper_dict_va is not None and self.klipper_dict_va <= self.base_va + off < self.klipper_dict_va + 2800:
                    continue
                entries.add(target)

        # 3. Linear Thumb-2 scan of .text for BL targets & literal pool Thumb function pointers
        #    (skip literal pools referenced by LDR [PC, #imm] so pool data isn't decoded as BL!)
        pool_bytes: set[int] = set()
        pc = self.code_start
        while pc < self.code_end:
            if pc in pool_bytes:
                pc += 2
                continue
            hw1 = self.read_u16(pc)
            if is_thumb32(hw1) and pc + 4 <= self.code_end:
                hw2 = self.read_u16(pc + 2)
                # BL
                if (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0xD000:
                    target = decode_bl_target(pc, hw1, hw2)
                    if self.is_code_addr(target):
                        entries.add(target)
                # LDR.W Rt, [PC, #+/-imm12]
                elif (hw1 & 0xFF7F) == 0xF85F:
                    u = (hw1 >> 7) & 1
                    imm12 = hw2 & 0xFFF
                    base = (pc + 4) & ~3
                    paddr = base + imm12 if u else base - imm12
                    if self.is_code_addr(paddr) and paddr + 4 <= self.code_end:
                        for k in range(4):
                            pool_bytes.add(paddr + k)
                        pval = self.read_u32(paddr)
                        if (pval & 1) and self.is_code_addr(pval & ~1):
                            entries.add(pval & ~1)
                pc += 4
            else:
                # 16-bit LDR Rt, [PC, #imm8*4]
                if (hw1 & 0xF800) == 0x4800:
                    paddr = ((pc + 4) & ~3) + ((hw1 & 0xFF) << 2)
                    if self.is_code_addr(paddr) and paddr + 4 <= self.code_end:
                        for k in range(4):
                            pool_bytes.add(paddr + k)
                        pval = self.read_u32(paddr)
                        if (pval & 1) and self.is_code_addr(pval & ~1):
                            entries.add(pval & ~1)
                pc += 2

        # Filter out any bogus entry landing inside a known literal pool
        entries = {e for e in entries if e not in pool_bytes}

        # 4. Iterative refinement: discover external B.W tail-call targets (long jumps >= 16 bytes
        #    outside current function span) and prologue-after-epilogue gaps
        for _ in range(3):
            sorted_e = sorted(entries)
            new_entries: set[int] = set()
            for idx, fn_va in enumerate(sorted_e):
                fn_end = sorted_e[idx + 1] if idx + 1 < len(sorted_e) else self.code_end
                pc = fn_va
                while pc < fn_end:
                    if pc in pool_bytes:
                        pc += 2
                        continue
                    hw1 = self.read_u16(pc)
                    if is_thumb32(hw1) and pc + 4 <= fn_end:
                        hw2 = self.read_u16(pc + 2)
                        # Unconditional B.W jumping outside [fn_va, fn_end) -> tail call!
                        if (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0x9000:
                            target = decode_bl_target(pc, hw1, hw2)
                            if self.is_code_addr(target) and not (fn_va <= target < fn_end) and target not in pool_bytes:
                                new_entries.add(target)
                        pc += 4
                    else:
                        pc += 2
            if not new_entries - entries:
                break
            entries |= new_entries

        # 5. Also add standard GCC prologues immediately following a function terminator + pool + pad
        #    if a function span looks suspiciously large or has a dead/static function after bx lr / pop {..., pc}
        sorted_e = sorted(entries)
        extra_prologues: set[int] = set()
        for idx, fn_va in enumerate(sorted_e):
            fn_end = sorted_e[idx + 1] if idx + 1 < len(sorted_e) else self.code_end
            # Check if there's an obvious push {..., lr} (0xB5xx or 0xE92D 0x4xxx) right after a literal pool
            pc = fn_va
            seen_return = False
            while pc < fn_end:
                if pc in pool_bytes:
                    # Skip entire literal pool run
                    while pc < fn_end and pc in pool_bytes:
                        pc += 2
                    # After a literal pool + optional 0x0000/0xbf00 pad, if we already saw a return
                    # and the next halfword is a push {..., lr}, that's a new unreferenced function!
                    while pc < fn_end and self.read_u16(pc) in (0x0000, 0xBF00):
                        pc += 2
                    if seen_return and pc < fn_end:
                        nhw = self.read_u16(pc)
                        if (nhw & 0xFF00) == 0xB500 or (
                            nhw == 0xE92D and pc + 4 <= fn_end and (self.read_u16(pc + 2) & 0x4000)
                        ):
                            extra_prologues.add(pc)
                            seen_return = False
                    continue
                hw1 = self.read_u16(pc)
                if is_thumb32(hw1) and pc + 4 <= fn_end:
                    hw2 = self.read_u16(pc + 2)
                    # pop.w {..., pc}
                    if hw1 == 0xE8BD and (hw2 & 0x8000):
                        seen_return = True
                    pc += 4
                else:
                    if hw1 == 0x4770 or (hw1 & 0xFF00) == 0xBD00:
                        seen_return = True
                    pc += 2

        entries |= extra_prologues

        # Build FunctionInfo list
        sorted_e = sorted(entries)
        funcs: list[FunctionInfo] = []
        for idx, fn_va in enumerate(sorted_e):
            next_va = sorted_e[idx + 1] if idx + 1 < len(sorted_e) else self.code_end
            # Trim trailing 0x0000 / 0xBF00 alignment pad unless anchored
            fn_end = next_va
            if fn_va in anchor_ends and anchor_ends[fn_va] <= next_va:
                fn_end = anchor_ends[fn_va]
            else:
                while fn_end - fn_va > 2 and (fn_end - 2) not in pool_bytes and self.read_u16(fn_end - 2) in (0x0000, 0xBF00):
                    fn_end -= 2
            size = fn_end - fn_va
            if size <= 0:
                continue
            raw = self.read_bytes(fn_va, size)
            reloc_sig, aligned_sig, periphs, strings, flash_ptrs, callees = self.normalize_function(fn_va, size)
            fi = FunctionInfo(
                va=fn_va,
                size=size,
                raw=raw,
                reloc_sig=reloc_sig,
                aligned_sig=aligned_sig,
                klipper_cmds=list(self.cmd_handlers.get(fn_va, [])),
                vector_names=list(self.vector_map.get(fn_va, [])),
                peripherals=periphs,
                strings=strings,
                pool_flash_ptrs=flash_ptrs,
                callees=callees,
            )
            funcs.append(fi)

        self.functions = funcs
        return funcs


@dataclass
class TwinMatch:
    src: FunctionInfo
    dst: FunctionInfo
    tier: str  # "EXACT", "RELOC", "RELOC_ALIGNED"


def match_functions(
    src_funcs: list[FunctionInfo],
    dst_funcs: list[FunctionInfo],
    src_img: FirmwareImage,
    dst_img: FirmwareImage,
) -> tuple[list[TwinMatch], list[FunctionInfo], list[FunctionInfo]]:
    """1:1 twin matching across 3 tiers (EXACT -> RELOC -> RELOC_ALIGNED),
    breaking ties by Klipper command name, vector name, and relative .text position.
    """
    src_span = max(1, src_img.code_end - src_img.code_start)
    dst_span = max(1, dst_img.code_end - dst_img.code_start)

    def tie_score(sf: FunctionInfo, df: FunctionInfo) -> tuple[int, int, float]:
        # Lower is better
        cmd_match = 0 if (sf.klipper_cmds and set(sf.klipper_cmds) & set(df.klipper_cmds)) else 1
        vec_match = 0 if (sf.vector_names and set(sf.vector_names) & set(df.vector_names)) else 1
        rel_diff = abs(
            (sf.va - src_img.code_start) / src_span - (df.va - dst_img.code_start) / dst_span
        )
        return (cmd_match, vec_match, rel_diff)

    matched_src: set[int] = set()
    matched_dst: set[int] = set()
    matches: list[TwinMatch] = []

    def run_tier(tier: str, key_fn) -> None:
        dst_by_key: dict[bytes, list[FunctionInfo]] = defaultdict(list)
        for df in dst_funcs:
            if df.va not in matched_dst:
                dst_by_key[key_fn(df)].append(df)

        # Match larger functions first (more unique) so tiny stubs don't steal matches
        candidates = [sf for sf in src_funcs if sf.va not in matched_src]
        candidates.sort(key=lambda f: (-f.size, f.va))
        for sf in candidates:
            key = key_fn(sf)
            pool = [df for df in dst_by_key.get(key, []) if df.va not in matched_dst]
            if not pool:
                continue
            best = min(pool, key=lambda df: tie_score(sf, df))
            matched_src.add(sf.va)
            matched_dst.add(best.va)
            matches.append(TwinMatch(src=sf, dst=best, tier=tier))

    run_tier("EXACT", lambda f: f.raw)
    run_tier("RELOC", lambda f: f.reloc_sig)
    run_tier("RELOC_ALIGNED", lambda f: f.aligned_sig)

    matches.sort(key=lambda m: m.src.va)
    unmatched_src = [f for f in src_funcs if f.va not in matched_src]
    unmatched_dst = [f for f in dst_funcs if f.va not in matched_dst]
    return matches, unmatched_src, unmatched_dst


def load_anchored_functions(toml_path: Path, img: FirmwareImage) -> list[FunctionInfo]:
    """Load anchored Mainboard functions from rebrew-functions.toml."""
    with toml_path.open("rb") as fh:
        data = tomllib.load(fh)
    anchored: list[FunctionInfo] = []
    for key, entry in data.items():
        if not isinstance(entry, dict):
            continue
        if not key.startswith("MCU.0x"):
            continue
        va = int(key.split(".", 1)[1], 16)
        size = int(entry["size"])
        raw = img.read_bytes(va, size)
        reloc_sig, aligned_sig, periphs, strings, flash_ptrs, callees = img.normalize_function(va, size)
        anchored.append(
            FunctionInfo(
                va=va,
                size=size,
                raw=raw,
                reloc_sig=reloc_sig,
                aligned_sig=aligned_sig,
                name=str(entry.get("name", "")),
                source_file=str(entry.get("file", "")),
                kind=str(entry.get("kind", "")),
                status=str(entry.get("status", "")),
                klipper_cmds=list(img.cmd_handlers.get(va, [])),
                vector_names=list(img.vector_map.get(va, [])),
                peripherals=periphs,
                strings=strings,
                pool_flash_ptrs=flash_ptrs,
                callees=callees,
            )
        )
    anchored.sort(key=lambda f: f.va)
    return anchored


def scan_stock_archives(stock_dir: Path) -> list[dict[str, Any]]:
    """Scan all stock OTA archives (.tgz, .zip, .rar-as-tar) for MCU firmware blobs."""
    by_decoded: dict[tuple[str, str], dict[str, Any]] = {}

    def record_blob(ota_name: str, ctrl_name: str, filename: str, raw_blob: bytes) -> None:
        raw_sha = hashlib.sha256(raw_blob).hexdigest()
        if filename.lower().endswith(".hex"):
            base_va, decoded = decode_intel_hex(raw_blob)
        else:
            base_va = 0x08000000 if filename.lower().startswith("mainboard") else 0x08010000
            decoded = raw_blob
        dec_sha = hashlib.sha256(decoded).hexdigest()
        key = (filename, dec_sha)
        if key not in by_decoded:
            by_decoded[key] = {
                "filename": filename,
                "base_va": base_va,
                "raw_size": len(raw_blob),
                "decoded_size": len(decoded),
                "raw_sha256s": set(),
                "decoded_sha256": dec_sha,
                "decoded_bytes": decoded,
                "otas": [],
            }
        by_decoded[key]["raw_sha256s"].add(raw_sha[:12])
        by_decoded[key]["otas"].append(f"{ota_name} ({ctrl_name})")

    def scan_control_tar(ctrl_bytes: bytes, ota_name: str, ctrl_name: str) -> None:
        with tarfile.open(fileobj=io.BytesIO(ctrl_bytes), mode="r:*") as ct:
            for cm in ct.getmembers():
                if not cm.isfile():
                    continue
                cb = os.path.basename(cm.name)
                if re.fullmatch(r"(?:Mainboard|Eboard)-[0-9]+\.(?:bin|hex)", cb, re.IGNORECASE):
                    fh = ct.extractfile(cm)
                    if fh is not None:
                        try:
                            record_blob(ota_name, ctrl_name, cb, _read_capped(fh, cm.name))
                        except (ValueError, UnicodeDecodeError):
                            continue

    def scan_ota_tar(tf: tarfile.TarFile, ota_name: str) -> None:
        for m in tf.getmembers():
            if not m.isfile():
                continue
            base = os.path.basename(m.name)
            if re.fullmatch(r"control-[0-9.]+\.tar(?:\.xz|\.gz)?", base):
                fh = tf.extractfile(m)
                if fh is not None:
                    try:
                        scan_control_tar(_read_capped(fh, m.name), ota_name, base)
                    except (tarfile.TarError, ValueError, EOFError, OSError):
                        continue

    for p in sorted(stock_dir.iterdir()):
        if not p.is_file():
            continue
        if zipfile.is_zipfile(p):
            with zipfile.ZipFile(p, "r") as zf:
                for n in zf.namelist():
                    base = os.path.basename(n)
                    if base.startswith("._"):
                        continue
                    if re.fullmatch(r"control-[0-9.]+\.tar(?:\.xz|\.gz)?", base):
                        try:
                            scan_control_tar(_zip_read_capped(zf, n), p.name, base)
                        except (tarfile.TarError, ValueError, EOFError, OSError, zipfile.BadZipFile):
                            continue
                    elif base.endswith((".tgz", ".tar", ".tar.gz")):
                        try:
                            with tarfile.open(fileobj=io.BytesIO(_zip_read_capped(zf, n)), mode="r:*") as tf:
                                scan_ota_tar(tf, p.name)
                        except (tarfile.TarError, ValueError, EOFError, OSError, zipfile.BadZipFile):
                            continue
        else:
            # Handles .tgz as well as Adventurer5MPro-3.1.4.rar (actually a POSIX tar archive)
            try:
                with tarfile.open(p, mode="r:*") as tf:
                    scan_ota_tar(tf, p.name)
            except Exception:
                continue

    results = list(by_decoded.values())
    results.sort(key=lambda r: (r["filename"], r["decoded_sha256"]))
    return results


def describe_fn(f: FunctionInfo) -> str:
    tags: list[str] = []
    if f.name:
        tags.append(f"{f.name} ({f.source_file})")
    if f.vector_names:
        tags.append("VEC:" + ",".join(f.vector_names[:2]))
    if f.klipper_cmds:
        tags.append("CMD:" + ",".join(f.klipper_cmds[:3]))
    if f.peripherals:
        tags.append("MMIO:" + ",".join(f.peripherals[:4]))
    if f.strings:
        preview = "; ".join(repr(s[:32]) for s in f.strings[:2])
        tags.append(f"STR:{preview}")
    return " | ".join(tags) if tags else "(unannotated)"


def main(argv: list[str] | None = None) -> int:
    script_dir = Path(__file__).resolve().parent
    repo_root = script_dir.parents[1]

    def _default_elf(stock_name: str, built_name: str) -> Path:
        # Stock ELFs live in original/mcu-rebrew/ (rebrew-project.toml);
        # clean-room builds land in build/mcu-rebrew/out/{mainboard,eboard}.elf
        # (build-stock-mcu.py OUT_DIR). Legacy build/mcu-rebrew/<stock> last.
        for cand in (
            repo_root / "original" / "mcu-rebrew" / stock_name,
            repo_root / "build" / "mcu-rebrew" / "out" / built_name,
            repo_root / "build" / "mcu-rebrew" / stock_name,
        ):
            if cand.is_file():
                return cand
        return repo_root / "original" / "mcu-rebrew" / stock_name

    default_mb = _default_elf("Mainboard-20230831.elf", "mainboard.elf")
    default_eb = _default_elf("Eboard-20231012.elf", "eboard.elf")
    default_toml = script_dir / "rebrew-functions.toml"
    # Portable default: $FF5ADM_STOCK_DIR, else sibling ff5adm-fw-archive checkout.
    _stock_env = os.environ.get("FF5ADM_STOCK_DIR", "").strip()
    default_stock = (
        Path(os.path.expandvars(_stock_env)).expanduser()
        if _stock_env
        else repo_root.parent / "ff5adm-fw-archive" / "blobs" / "stock"
    )

    parser = argparse.ArgumentParser(
        description="Map byte-identical & relocation-normalized twin functions between Mainboard and Eboard N32G455 firmwares."
    )
    parser.add_argument("--mainboard-elf", type=Path, default=default_mb)
    parser.add_argument("--eboard-elf", type=Path, default=default_eb)
    parser.add_argument("--toml", type=Path, default=default_toml)
    parser.add_argument(
        "--stock-dir",
        type=Path,
        default=default_stock if default_stock.is_dir() else None,
        help="Stock OTA archive directory to scan for other MCU revisions",
    )
    parser.add_argument("--no-stock-scan", action="store_true", help="Skip scanning stock OTA archives")
    parser.add_argument("--list-anchored", action="store_true", help="Print full table of all anchored Mainboard -> Eboard twins")
    parser.add_argument("--json", type=Path, default=None, help="Optional path to write JSON report")
    args = parser.parse_args(argv)

    missing = [p for p in (args.mainboard_elf, args.eboard_elf) if not p.is_file()]
    if missing:
        for path in missing:
            print(f"error: ELF not found: {path}", file=sys.stderr)
        print(
            "Place stock ELFs in original/mcu-rebrew/, build clean-room ELFs first "
            "(make test-mcu), or pass --mainboard-elf/--eboard-elf.",
            file=sys.stderr,
        )
        return 2
    try:
        mb_base, mb_raw = load_elf_text(args.mainboard_elf)
        eb_base, eb_raw = load_elf_text(args.eboard_elf)
        mb_img = FirmwareImage("Mainboard-20230831", mb_base, mb_raw)
        eb_img = FirmwareImage("Eboard-20231012", eb_base, eb_raw)
    except (ValueError, OSError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2

    try:
        anchored = load_anchored_functions(args.toml, mb_img)
    except (ValueError, OSError, KeyError) as exc:
        print(f"error: cannot load anchored functions from {args.toml}: {exc}", file=sys.stderr)
        return 2
    anchor_by_va = {f.va: f for f in anchored}

    # Discover all functions in both binaries (seeding Mainboard with known anchor boundaries)
    mb_funcs = mb_img.discover_functions(extra_anchors=[(f.va, f.size) for f in anchored])
    eb_funcs = eb_img.discover_functions()

    # Copy anchored metadata onto discovered Mainboard functions
    for mf in mb_funcs:
        if mf.va in anchor_by_va:
            af = anchor_by_va[mf.va]
            mf.name = af.name
            mf.source_file = af.source_file
            mf.kind = af.kind
            mf.status = af.status

    # 1. Whole-binary matching (Mainboard <-> Eboard)
    all_matches, mb_only, eb_only = match_functions(mb_funcs, eb_funcs, mb_img, eb_img)
    match_by_mb_va = {m.src.va: m for m in all_matches}

    # 2. Anchored Mainboard functions matched in Eboard
    anchored_matches: list[TwinMatch] = []
    anchored_unmatched: list[FunctionInfo] = []
    for af in anchored:
        m = match_by_mb_va.get(af.va)
        if m is not None:
            anchored_matches.append(TwinMatch(src=af, dst=m.dst, tier=m.tier))
        else:
            anchored_unmatched.append(af)

    # Metrics
    mb_text_bytes = mb_img.code_end - mb_img.code_start
    eb_text_bytes = eb_img.code_end - eb_img.code_start
    mb_disc_bytes = sum(f.size for f in mb_funcs)
    eb_disc_bytes = sum(f.size for f in eb_funcs)
    shared_mb_bytes = sum(m.src.size for m in all_matches)
    shared_eb_bytes = sum(m.dst.size for m in all_matches)
    tier_counts = Counter(m.tier for m in all_matches)
    anch_tier_counts = Counter(m.tier for m in anchored_matches)

    print("=" * 78)
    print("MCU TWIN MAPPER: Mainboard-20230831.elf <-> Eboard-20231012.elf")
    print("=" * 78)
    print(f"Mainboard: {len(mb_raw):,} B flash @ 0x{mb_base:08x} | .text 0x{mb_img.code_start:08x}..0x{mb_img.code_end:08x} ({mb_text_bytes:,} B) | {len(mb_funcs)} discovered funcs ({mb_disc_bytes:,} B)")
    print(f"Eboard   : {len(eb_raw):,} B flash @ 0x{eb_base:08x} | .text 0x{eb_img.code_start:08x}..0x{eb_img.code_end:08x} ({eb_text_bytes:,} B) | {len(eb_funcs)} discovered funcs ({eb_disc_bytes:,} B)")
    def _fmt_va(va: int | None) -> str:
        return f"0x{va:08x}" if va is not None else "n/a"

    def _pct(num: int, den: int) -> float:
        return 100.0 * num / den if den else 0.0

    print(f"Klipper identify dict identical: {mb_img.klipper_dict == eb_img.klipper_dict} (Mainboard @ {_fmt_va(mb_img.klipper_dict_va)}, Eboard @ {_fmt_va(eb_img.klipper_dict_va)}, {len(mb_img.cmd_handlers)} command_index handlers)")

    print("\n--- 1. Anchored Mainboard Functions (rebrew-functions.toml) -> Eboard Twins ---")
    anch_bytes_total = sum(f.size for f in anchored)
    anch_bytes_matched = sum(m.src.size for m in anchored_matches)
    print(
        f"Matched: {len(anchored_matches)} / {len(anchored)} ({_pct(len(anchored_matches), len(anchored)):.1f}%) "
        f"| {anch_bytes_matched:,} / {anch_bytes_total:,} B ({_pct(anch_bytes_matched, anch_bytes_total):.1f}%)"
    )
    print(
        f"  Tiers: EXACT={anch_tier_counts['EXACT']}, RELOC={anch_tier_counts['RELOC']}, "
        f"RELOC_ALIGNED={anch_tier_counts['RELOC_ALIGNED']}, UNMATCHED={len(anchored_unmatched)}"
    )

    by_kind = defaultdict(lambda: [0, 0])
    for af in anchored:
        by_kind[af.kind][1] += 1
        if af.va in match_by_mb_va:
            by_kind[af.kind][0] += 1
    for kind, (hit, tot) in sorted(by_kind.items()):
        print(f"  Kind {kind:8s}: {hit:3d} / {tot:3d} ({100.0 * hit / tot:.1f}%)")

    if anchored_unmatched:
        print(f"\n  Anchored Mainboard functions WITHOUT a twin in Eboard ({len(anchored_unmatched)}):")
        for af in anchored_unmatched:
            print(f"    0x{af.va:08x} ({af.size:4d} B)  {af.name:36s} [{af.kind:8s}]  {af.source_file}")

    if args.list_anchored:
        print(f"\n  All {len(anchored_matches)} Anchored Mainboard -> Eboard Twin Mappings:")
        for m in anchored_matches:
            print(
                f"    MB 0x{m.src.va:08x} ({m.src.size:4d} B) -> EB 0x{m.dst.va:08x} ({m.dst.size:4d} B) "
                f"[{m.tier:13s}]  {m.src.name:34s} ({m.src.source_file})"
            )

    print("\n--- 2. Whole-Binary Twin Overlap (Mainboard <-> Eboard) ---")
    print(f"Matched twin pairs : {len(all_matches)} functions (EXACT={tier_counts['EXACT']}, RELOC={tier_counts['RELOC']}, RELOC_ALIGNED={tier_counts['RELOC_ALIGNED']})")
    print(
        f"Mainboard shared   : {shared_mb_bytes:,} / {mb_text_bytes:,} B .text ({_pct(shared_mb_bytes, mb_text_bytes):.2f}%) "
        f"| {len(all_matches)} / {len(mb_funcs)} funcs ({_pct(len(all_matches), len(mb_funcs)):.1f}%)"
    )
    print(
        f"Eboard shared      : {shared_eb_bytes:,} / {eb_text_bytes:,} B .text ({_pct(shared_eb_bytes, eb_text_bytes):.2f}%) "
        f"| {len(all_matches)} / {len(eb_funcs)} funcs ({_pct(len(all_matches), len(eb_funcs)):.1f}%)"
    )
    print(f"Mainboard-only     : {len(mb_only)} funcs / {sum(f.size for f in mb_only):,} B")
    print(f"Eboard-only        : {len(eb_only)} funcs / {sum(f.size for f in eb_only):,} B")

    # Unified source-tree checks: link-order monotonicity & command_index overlap
    big_matches = [m for m in all_matches if m.src.size > 4]
    inversions = sum(
        1 for i in range(len(big_matches) - 1) if big_matches[i].dst.va > big_matches[i + 1].dst.va
    )
    print(
        f"Link-order check   : {max(0, len(big_matches) - 1 - inversions)}/{max(0, len(big_matches) - 1)} "
        f"strictly monotonic (>4B twins, {inversions} inversions)"
    )
    if mb_img.command_index_va is not None and eb_img.command_index_va is not None:
        n_cmds = len(mb_img.klipper_dict.get("commands", {})) if mb_img.klipper_dict else 0
        same_meta = 0
        same_handler_code = 0
        diff_cmds: list[str] = []
        eb_by_va = {f.va: f for f in eb_funcs}
        mb_by_va = {f.va: f for f in mb_funcs}
        for k in range(n_cmds):
            mw0, _mw1, mw2 = struct.unpack_from("<III", mb_img.raw, mb_img.command_index_va - mb_img.base_va + k * 12)
            ew0, _ew1, ew2 = struct.unpack_from("<III", eb_img.raw, eb_img.command_index_va - eb_img.base_va + k * 12)
            if mw0 == ew0:
                same_meta += 1
            mfn, efn = mw2 & ~1, ew2 & ~1
            mf, ef = mb_by_va.get(mfn), eb_by_va.get(efn)
            if mf and ef and (mf.raw == ef.raw or mf.reloc_sig == ef.reloc_sig or mf.aligned_sig == ef.aligned_sig):
                same_handler_code += 1
            else:
                cname = ",".join(mb_img.cmd_handlers.get(mfn, [f"cmd_{k + 1}"]))
                diff_cmds.append(f"{cname} (MB 0x{mfn:08x} vs EB 0x{efn:08x})")
        print(
            f"command_index      : MB @ 0x{mb_img.command_index_va:08x} vs EB @ 0x{eb_img.command_index_va:08x} | "
            f"{same_meta}/{n_cmds} identical metadata, {same_handler_code}/{n_cmds} twin handlers"
        )
        if diff_cmds:
            print(f"  Differing cmd handlers: {', '.join(diff_cmds)}")

    print(f"\n--- 3. Eboard-Only Delta ({len(eb_only)} funcs, {sum(f.size for f in eb_only):,} B) ---")
    for f in sorted(eb_only, key=lambda x: x.va):
        print(f"  EB 0x{f.va:08x} ({f.size:4d} B)  {describe_fn(f)}")

    print(f"\n--- 4. Mainboard-Only Delta ({len(mb_only)} funcs, {sum(f.size for f in mb_only):,} B) ---")
    for f in sorted(mb_only, key=lambda x: x.va):
        print(f"  MB 0x{f.va:08x} ({f.size:4d} B)  {describe_fn(f)}")

    # 5. Stock OTA archive scan
    stock_report: list[dict[str, Any]] = []
    if not args.no_stock_scan and args.stock_dir and args.stock_dir.is_dir():
        print(f"\n--- 5. Stock OTA Archive Inventory ({args.stock_dir}) ---")
        revs = scan_stock_archives(args.stock_dir)
        for rev in revs:
            try:
                img = FirmwareImage(rev["filename"], rev["base_va"], rev["decoded_bytes"])
            except ValueError as exc:
                print(f"  {rev['filename']:24s} skipped: {exc}")
                continue
            funcs = img.discover_functions()
            txt_bytes = img.code_end - img.code_start
            # Compare against Mainboard-20230831 and Eboard-20231012
            m_mb, _, _ = match_functions(funcs, mb_funcs, img, mb_img)
            m_eb, _, _ = match_functions(funcs, eb_funcs, img, eb_img)
            mb_pct = 100.0 * sum(m.src.size for m in m_mb) / max(1, txt_bytes)
            eb_pct = 100.0 * sum(m.src.size for m in m_eb) / max(1, txt_bytes)
            print(
                f"  {rev['filename']:24s} dec={rev['decoded_size']:6,d} B (.text {txt_bytes:6,d} B, {len(funcs):3d} funcs) "
                f"dec_sha={rev['decoded_sha256'][:12]} raw_shas={sorted(rev['raw_sha256s'])} "
                f"OTAs={len(rev['otas']):2d} | vs MB={len(m_mb):3d} ({mb_pct:5.1f}%) | vs EB={len(m_eb):3d} ({eb_pct:5.1f}%)"
            )
            print(f"    OTAs: {rev['otas'][0]}" + (f" .. {rev['otas'][-1]}" if len(rev["otas"]) > 1 else ""))
            stock_report.append(
                {
                    "filename": rev["filename"],
                    "decoded_size": rev["decoded_size"],
                    "text_bytes": txt_bytes,
                    "func_count": len(funcs),
                    "decoded_sha256": rev["decoded_sha256"],
                    "raw_sha256s": sorted(rev["raw_sha256s"]),
                    "ota_count": len(rev["otas"]),
                    "otas": rev["otas"],
                    "twins_vs_mainboard": len(m_mb),
                    "twins_vs_mainboard_pct": round(mb_pct, 2),
                    "twins_vs_eboard": len(m_eb),
                    "twins_vs_eboard_pct": round(eb_pct, 2),
                }
            )

    if args.json:
        payload = {
            "mainboard": {
                "size": len(mb_raw),
                "text_start": f"0x{mb_img.code_start:08x}",
                "text_end": f"0x{mb_img.code_end:08x}",
                "text_bytes": mb_text_bytes,
                "discovered_funcs": len(mb_funcs),
            },
            "eboard": {
                "size": len(eb_raw),
                "text_start": f"0x{eb_img.code_start:08x}",
                "text_end": f"0x{eb_img.code_end:08x}",
                "text_bytes": eb_text_bytes,
                "discovered_funcs": len(eb_funcs),
            },
            "anchored_summary": {
                "total": len(anchored),
                "matched": len(anchored_matches),
                "unmatched": len(anchored_unmatched),
                "tiers": dict(anch_tier_counts),
                "matched_bytes": anch_bytes_matched,
                "total_bytes": anch_bytes_total,
            },
            "whole_binary_summary": {
                "matched_pairs": len(all_matches),
                "tiers": dict(tier_counts),
                "shared_mb_bytes": shared_mb_bytes,
                "shared_mb_pct": round(_pct(shared_mb_bytes, mb_text_bytes), 2),
                "shared_eb_bytes": shared_eb_bytes,
                "shared_eb_pct": round(_pct(shared_eb_bytes, eb_text_bytes), 2),
                "mb_only_funcs": len(mb_only),
                "mb_only_bytes": sum(f.size for f in mb_only),
                "eb_only_funcs": len(eb_only),
                "eb_only_bytes": sum(f.size for f in eb_only),
            },
            "anchored_twins": [
                {
                    "name": m.src.name,
                    "file": m.src.source_file,
                    "kind": m.src.kind,
                    "mb_va": f"0x{m.src.va:08x}",
                    "mb_size": m.src.size,
                    "eb_va": f"0x{m.dst.va:08x}",
                    "eb_size": m.dst.size,
                    "tier": m.tier,
                }
                for m in anchored_matches
            ],
            "anchored_unmatched": [
                {
                    "name": f.name,
                    "file": f.source_file,
                    "kind": f.kind,
                    "mb_va": f"0x{f.va:08x}",
                    "mb_size": f.size,
                }
                for f in anchored_unmatched
            ],
            "stock_revisions": stock_report,
        }
        args.json.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
        print(f"\nWrote JSON report to {args.json}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
