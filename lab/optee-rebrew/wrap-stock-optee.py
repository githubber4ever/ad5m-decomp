#!/usr/bin/env python3
"""Wrap a raw Allwinner T113 OP-TEE flat binary (optee.bin) into a minimal
ELF32 ARM executable loaded at 0x41b00000 so Rebrew can inspect and compare it.

Stdlib-only. Never commits or modifies the input optee.bin.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

STOCK_OPTEE_SHA256 = "7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99"
DEFAULT_BASE_VA = 0x41B00000


def _base_va(v: str) -> int:
    try:
        va = int(v, 0)
    except ValueError:
        raise argparse.ArgumentTypeError(f"invalid base VA: {v!r}")
    if not 0 < va <= 0xFFFFFFFF:
        raise argparse.ArgumentTypeError(f"base VA out of ELF32 range: {v!r}")
    if va % 0x1000:
        raise argparse.ArgumentTypeError(
            f"base VA must be 0x1000-aligned for p_align congruence: {v!r}")
    return va


def build_arm32_elf(raw: bytes, base_va: int) -> bytes:
    """Wrap raw bytes in a minimal ET_EXEC ARM32 ELF at base_va."""
    if not raw:
        raise ValueError("refusing to wrap empty input as an ELF image")
    if not 0 < base_va <= 0xFFFFFFFF:
        raise ValueError(f"base VA out of 32-bit range: {base_va:#x}")
    if base_va & 0xFFF:
        raise ValueError(f"base VA must be page-aligned (0x1000): {base_va:#x}")
    if base_va + len(raw) > 0x100000000:
        raise ValueError("image end wraps past 32-bit address space")
    # ELF32 offsets are 32-bit: header+segment+shstrtab+3 section
    # headers must fit, else struct.pack raises struct.error (not
    # ValueError) past main()'s handler as a traceback.
    if 0x1000 + len(raw) + 120 > 0xFFFFFFFF:
        raise ValueError("image too large for ELF32 offsets")
    text_off = 0x1000
    text_size = len(raw)

    shstrtab = b"\x00.text\x00.shstrtab\x00"
    shstrtab_off = text_off + text_size
    shoff = (shstrtab_off + len(shstrtab) + 3) & ~3

    # ELF32 header (52 bytes)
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
        base_va,  # e_entry
        52,  # e_phoff
        shoff,  # e_shoff
        0x05000000,  # EF_ARM_EABI_VER5
        52,  # e_ehsize
        32,  # e_phentsize
        1,  # e_phnum
        40,  # e_shentsize
        3,  # e_shnum
        2,  # e_shstrndx
    )

    # Program header: single PT_LOAD RX segment covering raw image
    phdr = struct.pack(
        "<IIIIIIII",
        1,  # PT_LOAD
        text_off,  # p_offset
        base_va,  # p_vaddr
        base_va,  # p_paddr
        text_size,  # p_filesz
        text_size,  # p_memsz
        5,  # PF_R | PF_X
        0x1000,  # p_align
    )

    # Section headers: NULL, .text, .shstrtab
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


def main(argv: list[str] | None = None) -> int:
    default_out = (
        Path(__file__).resolve().parent.parent.parent
        / "original"
        / "optee-rebrew"
        / "stock-optee.elf"
    )
    parser = argparse.ArgumentParser(
        description="Wrap raw optee.bin into an ELF32 ARM executable for Rebrew."
    )
    parser.add_argument("optee_bin", type=Path, help="Path to user-supplied raw optee.bin")
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        default=default_out,
        help=f"Output ELF path (default: {default_out})",
    )
    parser.add_argument(
        "--base-va",
        type=_base_va,
        default=DEFAULT_BASE_VA,
        help=f"Load virtual address (default: 0x{DEFAULT_BASE_VA:08x})",
    )
    args = parser.parse_args(argv)

    if not args.optee_bin.is_file():
        print(f"error: input file not found: {args.optee_bin}", file=sys.stderr)
        return 2

    # Never clobber the input (docstring promise), even via symlink/hardlink.
    same_file = args.optee_bin.resolve() == args.output.resolve()
    if not same_file and args.output.exists():
        try:
            same_file = args.optee_bin.samefile(args.output)
        except OSError:
            pass
    if same_file:
        print(f"error: output must differ from input: {args.output}", file=sys.stderr)
        return 2

    # Bound the read before loading: build_arm32_elf rejects oversize
    # input only after read_bytes() has already loaded it, so a
    # multi-GiB input would exhaust memory before any size check.
    # Cap at build_arm32_elf's own ELF32 ceiling (0x1000 header +
    # raw + shstrtab/headers must fit in u32) and read at most
    # cap+1 bytes: that refuses absurd files without loading them
    # whole, and a file that grows between stat and read still
    # trips the length check below instead of wrapping silently.
    _MAX_INPUT = 0xFFFFFFFF - 0x1000 - 120
    try:
        if args.optee_bin.stat().st_size > _MAX_INPUT:
            print(f"error: input file too large for ELF32 image: {args.optee_bin}",
                  file=sys.stderr)
            return 2
        with args.optee_bin.open("rb") as fh:
            raw = fh.read(_MAX_INPUT + 1)
        if len(raw) > _MAX_INPUT:
            print(f"error: input file too large for ELF32 image: {args.optee_bin}",
                  file=sys.stderr)
            return 2
    except OSError as exc:
        print(f"error: cannot read input {args.optee_bin}: {exc.strerror or exc}", file=sys.stderr)
        return 2
    if not raw:
        print(f"error: input file is empty: {args.optee_bin}", file=sys.stderr)
        return 2
    digest = hashlib.sha256(raw).hexdigest()
    try:
        elf_bytes = build_arm32_elf(raw, args.base_va)
    except ValueError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2

    # Write via a temp file in the output dir + os.replace, refusing to
    # follow a symlink at the output path (write_bytes would clobber the
    # symlink target, bypassing the same-file guard above).
    try:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        if args.output.is_symlink():
            print(f"error: output must differ from input: {args.output}", file=sys.stderr)
            return 2
        import os
        import tempfile
        fd, tmp_name = tempfile.mkstemp(
            dir=str(args.output.parent), prefix=".stock-optee-", suffix=".tmp")
        try:
            with os.fdopen(fd, "wb") as fh:
                fh.write(elf_bytes)
            # mkstemp creates 0600; the ELF is a build artifact read
            # by other tools/users, so use normal 0644 permissions.
            os.chmod(tmp_name, 0o644)
            os.replace(tmp_name, args.output)
        except BaseException:
            try:
                os.unlink(tmp_name)
            except OSError:
                pass
            raise
    except OSError as exc:
        print(f"error: cannot write output {args.output}: {exc.strerror or exc}", file=sys.stderr)
        return 2

    match_note = "matches stock G02" if digest == STOCK_OPTEE_SHA256 else "non-stock SHA-256"
    print(f"wrapped {args.optee_bin} ({len(raw)} bytes, sha256={digest}, {match_note})")
    print(f"wrote   {args.output} ({len(elf_bytes)} bytes, .text @ 0x{args.base_va:08x})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
