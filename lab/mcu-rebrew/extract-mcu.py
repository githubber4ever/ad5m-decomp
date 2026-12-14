#!/usr/bin/env python3
"""Extract factory Nationstech N32G455 MCU firmwares (Mainboard-20230831.bin and
Eboard-20231012.hex) from a stock FlashForge AD5M/AD5M Pro OTA archive, decode
the Intel HEX Eboard image, verify pinned SHA-256 digests, and wrap both raw
flash images into minimal ELF32 ARM Thumb-2 executables for Rebrew.

Outputs (all under untracked original/mcu-rebrew/ by default):
  - Mainboard-20230831.bin  (38,812 B, flash @ 0x08000000)
  - Mainboard-20230831.elf  (ELF32 ET_EXEC EM_ARM, .text @ 0x08000000)
  - Eboard-20231012.hex     (94,590 B, Intel HEX)
  - Eboard-20231012.bin     (33,608 B, decoded flash @ 0x08010000)
  - Eboard-20231012.elf     (ELF32 ET_EXEC EM_ARM, .text @ 0x08010000)

Stdlib-only. Never commits or modifies stock binaries.
"""

from __future__ import annotations

import argparse
import hashlib
import io
import os
import re
import struct
import sys
import tarfile
import zipfile
from pathlib import Path

PINNED_SHA256 = {
    "Mainboard-20230831.bin": "8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a",
    "Eboard-20231012.hex": "c8621a4279770d1c13e0e32c17d608979536bc4eb3f4516443d15c13dd65bcac",
    "Eboard-20231012.bin": "fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8",
    "ad5mpro_eboard_bootloader.bin": "f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db",
}

MAINBOARD_BASE_VA = 0x08000000
EBOARD_BASE_VA = 0x08010000
EBOARD_IAP_BASE_VA = 0x08000000
EBOARD_IAP_ACTIVE_SIZE = 0x248C  # 9,356 B active ARMCC 5 bootloader (0x2800..0xFFFF is factory wafer-test remnant)

# Bound decompressed members and HEX spans so a crafted OTA/HEX fails
# closed instead of exhausting memory (stock MCU blobs are <1 MB; mirror
# extract-firmwareexe.py / map-mcu-twins.py caps).
_MAX_MEMBER_BYTES = 512 * 1024 * 1024
_MAX_HEX_SPAN_BYTES = 64 * 1024 * 1024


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


def decode_intel_hex(hex_bytes: bytes) -> tuple[int, bytes]:
    """Decode an Intel HEX file into (base_address, contiguous_bytes)."""
    upper = 0
    chunks: dict[int, bytes] = {}
    for lineno, raw_line in enumerate(hex_bytes.decode("ascii").splitlines(), start=1):
        line = raw_line.strip()
        if not line:
            continue
        if not line.startswith(":"):
            raise ValueError(f"Intel HEX line {lineno}: missing ':' prefix")
        try:
            rec = bytes.fromhex(line[1:])
        except ValueError as error:
            raise ValueError(f"Intel HEX line {lineno}: non-hex data") from error
        if len(rec) < 5:
            raise ValueError(f"Intel HEX line {lineno}: truncated record")
        if (sum(rec) & 0xFF) != 0:
            raise ValueError(f"Intel HEX line {lineno}: checksum mismatch")
        count = rec[0]
        if len(rec) != count + 5:
            raise ValueError(f"Intel HEX line {lineno}: length mismatch")
        addr16 = (rec[1] << 8) | rec[2]
        rtype = rec[3]
        data = rec[4 : 4 + count]
        if rtype == 0x00:  # Data
            if count == 0:
                continue
            addr = upper + addr16
            end = addr + len(data)
            for start, chunk in chunks.items():
                if addr < start + len(chunk) and start < end:
                    overlap_start = max(addr, start)
                    overlap_end = min(end, start + len(chunk))
                    new_slice = data[overlap_start - addr : overlap_end - addr]
                    old_slice = chunk[overlap_start - start : overlap_end - start]
                    if new_slice != old_slice:
                        raise ValueError(
                            f"Intel HEX line {lineno}: conflicting data at 0x{overlap_start:x}"
                        )
            # Keep the longer record at a duplicate address; overwriting
            # with a shorter identical prefix would truncate the image.
            if addr not in chunks or len(data) > len(chunks[addr]):
                chunks[addr] = data
        elif rtype == 0x01:  # EOF
            if count != 0:
                raise ValueError(f"Intel HEX line {lineno}: bad end-of-file record")
            for tail in hex_bytes.decode("ascii").splitlines()[lineno:]:
                if tail.strip():
                    raise ValueError("Data after Intel HEX end-of-file record")
            break
        elif rtype == 0x02:  # Extended Segment Address
            if count != 2:
                raise ValueError(f"Intel HEX line {lineno}: extended segment address needs 2 bytes")
            upper = ((data[0] << 8) | data[1]) << 4
        elif rtype == 0x04:  # Extended Linear Address
            if count != 2:
                raise ValueError(f"Intel HEX line {lineno}: extended linear address needs 2 bytes")
            upper = ((data[0] << 8) | data[1]) << 16
        elif rtype in (0x03, 0x05):  # Start Segment/Linear Address
            if count != 4:
                raise ValueError(f"Intel HEX line {lineno}: bad start address record")
            continue
        else:
            raise ValueError(f"Intel HEX line {lineno}: unsupported record type 0x{rtype:02x}")
    else:
        raise ValueError("Truncated Intel HEX file: missing end-of-file record")

    if not chunks:
        raise ValueError("Intel HEX contains no data records")
    min_addr = min(chunks.keys())
    max_addr = max(a + len(d) for a, d in chunks.items())
    if max_addr - min_addr > _MAX_HEX_SPAN_BYTES:
        raise ValueError(f"Intel HEX span {max_addr - min_addr} bytes exceeds {_MAX_HEX_SPAN_BYTES}-byte cap")
    buf = bytearray([0xFF] * (max_addr - min_addr))
    for a, d in chunks.items():
        off = a - min_addr
        buf[off : off + len(d)] = d
    return min_addr, bytes(buf)


def build_arm32_thumb_elf(raw: bytes, base_va: int) -> bytes:
    """Wrap raw Cortex-M4F flash bytes in a minimal ET_EXEC ARM32 ELF at base_va."""
    text_off = 0x1000
    text_size = len(raw)

    # Read Reset_Handler vector from Cortex-M vector table word 1 (bit 0 = Thumb)
    if len(raw) >= 8:
        reset_vec = struct.unpack_from("<I", raw, 4)[0]
    else:
        reset_vec = base_va | 1

    shstrtab = b"\x00.text\x00.shstrtab\x00"
    shstrtab_off = text_off + text_size
    shoff = (shstrtab_off + len(shstrtab) + 3) & ~3

    e_ident = (
        b"\x7fELF"
        + bytes([1, 1, 1, 0])  # ELFCLASS32, ELFDATA2LSB, EV_CURRENT, ELFOSABI_NONE
        + b"\x00" * 8
    )
    ehdr = struct.pack(
        "<16sHHIIIIIHHHHHH",
        e_ident,
        2,  # ET_EXEC
        40,  # EM_ARM
        1,  # EV_CURRENT
        reset_vec,  # e_entry (Reset_Handler Thumb VA)
        52,  # e_phoff
        shoff,  # e_shoff
        0x05000200,  # EF_ARM_EABI_VER5 | EF_ARM_SOFT_FLOAT
        52,  # e_ehsize
        32,  # e_phentsize
        1,  # e_phnum
        40,  # e_shentsize
        3,  # e_shnum
        2,  # e_shstrndx
    )

    phdr = struct.pack(
        "<IIIIIIII",
        1,  # PT_LOAD
        text_off,
        base_va,
        base_va,
        text_size,
        text_size,
        5,  # PF_R | PF_X
        0x1000,
    )

    sh_null = struct.pack("<IIIIIIIIII", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    sh_text = struct.pack(
        "<IIIIIIIIII",
        1,  # ".text"
        1,  # SHT_PROGBITS
        6,  # SHF_ALLOC | SHF_EXECINSTR
        base_va,
        text_off,
        text_size,
        0,
        0,
        4,
        0,
    )
    sh_shstrtab = struct.pack(
        "<IIIIIIIIII",
        7,  # ".shstrtab"
        3,  # SHT_STRTAB
        0,
        0,
        shstrtab_off,
        len(shstrtab),
        0,
        0,
        1,
        0,
    )

    pad_to_text = b"\x00" * (text_off - len(ehdr) - len(phdr))
    pad_to_shdr = b"\x00" * (shoff - shstrtab_off - len(shstrtab))
    return ehdr + phdr + pad_to_text + raw + shstrtab + pad_to_shdr + sh_null + sh_text + sh_shstrtab


def _extract_from_ota_tar(tar_obj: tarfile.TarFile) -> dict[str, bytes]:
    ctrl_member = None
    for member in tar_obj.getmembers():
        base = os.path.basename(member.name)
        if re.fullmatch(r"control-[0-9.]+\.tar(?:\.xz|\.gz)?", base):
            ctrl_member = member
            break
    if ctrl_member is None:
        raise FileNotFoundError("No control-*.tar* member found in OTA archive")

    ctrl_fh = tar_obj.extractfile(ctrl_member)
    if ctrl_fh is None:
        raise RuntimeError(f"Could not read {ctrl_member.name} from OTA archive")

    ctrl_bytes = _read_capped(ctrl_fh, ctrl_member.name)
    found: dict[str, bytes] = {}
    with tarfile.open(fileobj=io.BytesIO(ctrl_bytes), mode="r:*") as ctrl_tar:
        for member in ctrl_tar.getmembers():
            if not member.isfile():
                continue
            base = os.path.basename(member.name)
            if re.fullmatch(r"Mainboard-[0-9]+\.bin", base) or re.fullmatch(
                r"Eboard-[0-9]+\.hex", base
            ):
                fh = ctrl_tar.extractfile(member)
                if fh is not None:
                    found[base] = _read_capped(fh, member.name)
    if not found:
        raise FileNotFoundError(f"No Mainboard-*.bin or Eboard-*.hex found inside {ctrl_member.name}")
    return found


def extract_mcu_blobs(archive_path: Path) -> dict[str, bytes]:
    if zipfile.is_zipfile(archive_path):
        with zipfile.ZipFile(archive_path, "r") as zf:
            tgz_names = [n for n in zf.namelist() if n.endswith((".tgz", ".tar", ".tar.gz"))]
            if not tgz_names:
                raise FileNotFoundError(f"No inner .tgz/.tar found inside {archive_path}")
            if len(tgz_names) > 1:
                raise ValueError(
                    f"Ambiguous OTA zip {archive_path}: multiple inner archives {tgz_names}; "
                    "refusing to guess by namelist order"
                )
            inner_bytes = _zip_read_capped(zf, tgz_names[0])
            with tarfile.open(fileobj=io.BytesIO(inner_bytes), mode="r:*") as tf:
                return _extract_from_ota_tar(tf)

    with tarfile.open(archive_path, mode="r:*") as tf:
        return _extract_from_ota_tar(tf)


def verify_sha256(name: str, data: bytes, allow_any: bool) -> str:
    digest = hashlib.sha256(data).hexdigest()
    expected = PINNED_SHA256.get(name)
    if not allow_any and expected is not None and digest != expected:
        raise ValueError(
            f"SHA-256 mismatch for {name}:\n  got:      {digest}\n  expected: {expected}"
        )
    return digest


def main(argv: list[str] | None = None) -> int:
    repo_root = Path(__file__).resolve().parents[2]
    default_out = repo_root / "original" / "mcu-rebrew"

    parser = argparse.ArgumentParser(
        description=(
            "Extract Mainboard-20230831.bin and Eboard-20231012.hex from a FlashForge "
            "OTA archive into original/mcu-rebrew/ and wrap them as ELF32 ARM Thumb-2 images."
        )
    )
    parser.add_argument(
        "ota_archive",
        type=Path,
        nargs="?",
        help="Path to stock OTA archive (e.g. Adventurer5MPro-5.2.0.tgz)",
    )
    parser.add_argument(
        "--wrap-eboard-iap",
        type=Path,
        default=None,
        help=(
            "Wrap a 64-KiB SWD dump (ad5mpro_eboard_bootloader.bin) into an ELF32 ARM Thumb-2 "
            "image covering the active 9,356 B bootloader at 0x08000000"
        ),
    )
    parser.add_argument(
        "-o",
        "--output-dir",
        type=Path,
        default=default_out,
        help=f"Output directory (default: {default_out})",
    )
    parser.add_argument(
        "--allow-any-sha256",
        action="store_true",
        help="Skip pinned SHA-256 verification",
    )
    args = parser.parse_args(argv)

    if args.wrap_eboard_iap is not None:
        iap_bin = args.wrap_eboard_iap
        if not iap_bin.is_file():
            print(f"error: IAP bootloader dump not found: {iap_bin}", file=sys.stderr)
            return 2
        raw_iap = iap_bin.read_bytes()
        digest = verify_sha256(iap_bin.name, raw_iap, args.allow_any_sha256)
        active = raw_iap[:EBOARD_IAP_ACTIVE_SIZE] if len(raw_iap) >= EBOARD_IAP_ACTIVE_SIZE else raw_iap
        args.output_dir.mkdir(parents=True, exist_ok=True)
        elf_path = args.output_dir / (iap_bin.stem + ".elf")
        elf_bytes = build_arm32_thumb_elf(active, EBOARD_IAP_BASE_VA)
        elf_path.write_bytes(elf_bytes)
        sp, reset = struct.unpack_from("<II", active, 0) if len(active) >= 8 else (0, 0)
        print(
            f"Wrapped   {elf_path.name:<32s} ({len(elf_bytes):>6,} B, active {len(active):,} B) "
            f".text @ 0x{EBOARD_IAP_BASE_VA:08x} (SP=0x{sp:08x}, Reset=0x{reset:08x}) sha256={digest[:16]}..."
        )
        if args.ota_archive is None:
            return 0

    if args.ota_archive is None:
        parser.error("ota_archive is required unless --wrap-eboard-iap is given")
    if not args.ota_archive.is_file():
        print(f"error: archive not found: {args.ota_archive}", file=sys.stderr)
        return 2

    blobs = extract_mcu_blobs(args.ota_archive)
    args.output_dir.mkdir(parents=True, exist_ok=True)

    for name, data in sorted(blobs.items()):
        digest = verify_sha256(name, data, args.allow_any_sha256)
        out_path = args.output_dir / name
        out_path.write_bytes(data)
        status = "verified" if (not args.allow_any_sha256 and name in PINNED_SHA256) else "unverified"
        print(f"Extracted {name:<24s} ({len(data):>6,} B) sha256={digest} ({status})")

        if name.startswith("Mainboard-") and name.endswith(".bin"):
            elf_path = args.output_dir / (Path(name).stem + ".elf")
            elf_bytes = build_arm32_thumb_elf(data, MAINBOARD_BASE_VA)
            elf_path.write_bytes(elf_bytes)
            if len(data) >= 8:
                sp, reset = struct.unpack_from("<II", data, 0)
                vec_info = f"(SP=0x{sp:08x}, Reset=0x{reset:08x})"
            else:
                vec_info = "(vector table unreadable: image < 8 B)"
            print(
                f"Wrapped   {elf_path.name:<24s} ({len(elf_bytes):>6,} B) "
                f".text @ 0x{MAINBOARD_BASE_VA:08x} {vec_info}"
            )
        elif name.startswith("Eboard-") and name.endswith(".hex"):
            base_addr, raw_eboard = decode_intel_hex(data)
            bin_name = Path(name).stem + ".bin"
            eb_digest = verify_sha256(bin_name, raw_eboard, args.allow_any_sha256)
            bin_path = args.output_dir / bin_name
            bin_path.write_bytes(raw_eboard)
            eb_status = (
                "verified" if (not args.allow_any_sha256 and bin_name in PINNED_SHA256) else "unverified"
            )
            print(
                f"Decoded   {bin_name:<24s} ({len(raw_eboard):>6,} B) "
                f"base=0x{base_addr:08x} sha256={eb_digest} ({eb_status})"
            )
            elf_path = args.output_dir / (Path(name).stem + ".elf")
            elf_bytes = build_arm32_thumb_elf(raw_eboard, base_addr)
            elf_path.write_bytes(elf_bytes)
            if len(raw_eboard) >= 8:
                sp, reset = struct.unpack_from("<II", raw_eboard, 0)
                vec_info = f"(SP=0x{sp:08x}, Reset=0x{reset:08x})"
            else:
                vec_info = "(vector table unreadable: image < 8 B)"
            print(
                f"Wrapped   {elf_path.name:<24s} ({len(elf_bytes):>6,} B) "
                f".text @ 0x{base_addr:08x} {vec_info}"
            )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
