#!/usr/bin/env python3
"""
build-stock-mcu.py - Clean-room from-source builder for AD5M N32G455 MCU firmwares.

Compiles and links BOTH:
  - mainboard: FLASH @ 0x08000000 -> build/mcu-rebrew/out/mainboard.{elf,bin}
  - eboard:    FLASH @ 0x08010000 -> build/mcu-rebrew/out/eboard.{elf,bin} + Eboard.hex

Reference binaries are NEVER read during compilation or linking; they are only
inspected post-build when --verify is passed.
"""

from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import struct
import subprocess
import sys
import zlib
from collections import Counter
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent.parent
TOOLCHAIN_BIN = (
    REPO_ROOT / "build" / "toolchains" / "gcc-arm-none-eabi-10.3-2021.10" / "bin"
)
OUT_DIR = REPO_ROOT / "build" / "mcu-rebrew" / "out"
REF_DIR = REPO_ROOT / "build" / "mcu-rebrew"

COMMON_CFLAGS = [
    "-mcpu=cortex-m4",
    "-mfpu=fpv4-sp-d16",
    "-mfloat-abi=softfp",
    "-mthumb",
    "-O2",
    "-fno-shrink-wrap",
    "-ffixed-r10",
    "-ffunction-sections",
    "-fdata-sections",
    "-fno-common",
]

TARGETS = {
    "mainboard": {
        "define": "-DBOARD_MAINBOARD=1",
        "linker": SCRIPT_DIR / "linker" / "mainboard.ld",
        "flash_base": 0x08000000,
        "flash_end": 0x08080000,
        "ref_bin": REF_DIR / "Mainboard-20230831.bin",
        "hex_out": None,
        "expected_active_vecs": 18,
    },
    "eboard": {
        "define": "-DBOARD_EBOARD=1",
        "linker": SCRIPT_DIR / "linker" / "eboard.ld",
        "flash_base": 0x08010000,
        "flash_end": 0x08080000,
        "ref_bin": REF_DIR / "Eboard-20231012.bin",
        "hex_out": OUT_DIR / "Eboard.hex",
        "expected_active_vecs": 12,
    },
}


def find_tool(name: str) -> str:
    candidate = TOOLCHAIN_BIN / name
    if candidate.is_file():
        return str(candidate)
    found = shutil.which(name)
    if found:
        return found
    raise FileNotFoundError(f"Required toolchain binary not found: {name}")


def run(cmd: list[str], verbose: bool = False) -> subprocess.CompletedProcess[str]:
    if verbose:
        print("  $", " ".join(cmd))
    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0:
        sys.stderr.write(f"Command failed ({res.returncode}): {' '.join(cmd)}\n")
        if res.stdout:
            sys.stderr.write(res.stdout)
        if res.stderr:
            sys.stderr.write(res.stderr)
        sys.exit(res.returncode)
    return res


def get_elf_sections(readelf: str, elf_path: Path) -> dict[str, tuple[int, int]]:
    res = run([readelf, "-S", "-W", str(elf_path)])
    sections: dict[str, tuple[int, int]] = {}
    for line in res.stdout.splitlines():
        parts = line.split()
        # Format: [Nr] Name Type Addr Off Size ...
        if len(parts) >= 7 and parts[0].startswith("["):
            if parts[0] == "[" and len(parts) >= 8:
                name, addr_s, size_s = parts[2], parts[4], parts[6]
            else:
                name, addr_s, size_s = parts[1], parts[3], parts[5]
            if name.startswith("."):
                try:
                    sections[name] = (int(addr_s, 16), int(size_s, 16))
                except ValueError:
                    pass
    return sections


def build_target(target: str, verbose: bool = False) -> tuple[Path, Path, Path | None]:
    cfg = TARGETS[target]
    cc = find_tool("arm-none-eabi-gcc")
    objcopy = find_tool("arm-none-eabi-objcopy")
    size_tool = find_tool("arm-none-eabi-size")

    obj_dir = OUT_DIR / "obj" / target
    obj_dir.mkdir(parents=True, exist_ok=True)
    OUT_DIR.mkdir(parents=True, exist_ok=True)

    inc_dir = SCRIPT_DIR / "src" / "mcu"
    boot_dir = SCRIPT_DIR / "src" / "mcu_boot"
    mcu_dir = SCRIPT_DIR / "src" / "mcu"

    boot_srcs = [
        boot_dir / "vectors.c",
        boot_dir / "startup_n32g45x.S",
        boot_dir / "cmsis_irq.c",
        boot_dir / "compile_time_request.c",
    ]
    mcu_srcs = sorted(mcu_dir.glob("*.c"))
    all_srcs = boot_srcs + mcu_srcs

    print(f"[{target}] Compiling {len(all_srcs)} sources ({len(boot_srcs)} boot + {len(mcu_srcs)} mcu)...")
    objs: list[str] = []
    for src in all_srcs:
        obj = obj_dir / f"{src.stem}.o"
        cmd = [
            cc,
            *COMMON_CFLAGS,
            cfg["define"],
            f"-I{inc_dir}",
            "-c",
            str(src),
            "-o",
            str(obj),
        ]
        run(cmd, verbose=verbose)
        objs.append(str(obj))

    elf_path = OUT_DIR / f"{target}.elf"
    bin_path = OUT_DIR / f"{target}.bin"
    map_path = OUT_DIR / f"{target}.map"
    hex_path: Path | None = cfg["hex_out"]

    print(f"[{target}] Linking -> {elf_path.relative_to(REPO_ROOT)}")
    link_cmd = [
        cc,
        "-mcpu=cortex-m4",
        "-mfpu=fpv4-sp-d16",
        "-mfloat-abi=softfp",
        "-mthumb",
        "--specs=nano.specs",
        "-nostartfiles",
        f"-T{cfg['linker']}",
        "-Wl,--gc-sections",
        f"-Wl,-Map={map_path}",
        *objs,
        "-o",
        str(elf_path),
    ]
    run(link_cmd, verbose=verbose)

    run([objcopy, "-O", "binary", str(elf_path), str(bin_path)], verbose=verbose)
    if hex_path is not None:
        run([objcopy, "-O", "ihex", str(elf_path), str(hex_path)], verbose=verbose)

    sz = run([size_tool, str(elf_path)])
    for line in sz.stdout.strip().splitlines():
        print(f"  {line}")

    bin_size = bin_path.stat().st_size
    bin_sha = hashlib.sha256(bin_path.read_bytes()).hexdigest()[:16]
    extra = f", {hex_path.name}={hex_path.stat().st_size:,} B" if hex_path else ""
    print(f"[{target}] Built {bin_path.name}: {bin_size:,} B (sha256:{bin_sha}...{extra})")
    return elf_path, bin_path, hex_path


def analyze_vectors(data: bytes) -> tuple[int, int, int, list[int]]:
    vecs = struct.unpack("<100I", data[:400])
    sp = vecs[0]
    reset = vecs[1]
    cnt = Counter(vecs[1:])
    default_h = cnt.most_common(1)[0][0]
    active_slots = [
        i for i in range(1, 98) if vecs[i] != default_h and vecs[i] not in (0, 0xFFFFFFFF)
    ]
    return sp, reset, default_h, active_slots


def verify_target(target: str, elf_path: Path, bin_path: Path, hex_path: Path | None) -> bool:
    cfg = TARGETS[target]
    ref_path: Path = cfg["ref_bin"]
    readelf = find_tool("arm-none-eabi-readelf")

    built = bin_path.read_bytes()
    ref = ref_path.read_bytes()
    ident_json = (SCRIPT_DIR / "src" / "mcu_boot" / "identify_dict.json").read_bytes()
    ident_zlib = zlib.compress(ident_json, 9)

    print(f"\n=== [{target}] Post-Build Verification vs {ref_path.name} ===")
    ok = True

    # 1. Size comparison
    delta = len(built) - len(ref)
    print(f"  Binary size : built={len(built):,} B  stock={len(ref):,} B  (delta={delta:+,} B)")

    # 2. Vector table check
    b_sp, b_rst, b_def, b_slots = analyze_vectors(built)
    r_sp, r_rst, r_def, r_slots = analyze_vectors(ref)
    sp_ok = b_sp == r_sp == 0x20020000
    rst_ok = (b_rst & 1) == 1 and cfg["flash_base"] <= (b_rst & ~1) < cfg["flash_end"]
    slots_ok = b_slots == r_slots
    trailer_ok = built[392:400] == ref[392:400]
    vec_ok = sp_ok and rst_ok and slots_ok and trailer_ok
    if not vec_ok:
        ok = False
    print(
        f"  Vector table: {'PASS' if vec_ok else 'FAIL'} "
        f"(SP=0x{b_sp:08x}, Reset=0x{b_rst:08x}, Default=0x{b_def:08x}, "
        f"active_slots={len(b_slots)}/{len(r_slots)} match={slots_ok}, trailer_match={trailer_ok})"
    )

    # 3. Identify dict zlib blob check (2,742 B)
    b_id_off = built.find(ident_zlib)
    r_id_off = ref.find(ident_zlib)
    ident_ok = (b_id_off != -1) and (r_id_off != -1)
    if not ident_ok:
        ok = False
    print(
        f"  Identify dict: {'PASS' if ident_ok else 'FAIL'} "
        f"(zlib level=9, {len(ident_zlib):,} B exact match: "
        f"built@0x{cfg['flash_base'] + b_id_off:08x}, stock@0x{cfg['flash_base'] + r_id_off:08x})"
    )

    # 4. ELF section summary
    secs = get_elf_sections(readelf, elf_path)
    print("  ELF sections:")
    for sname in (".isr_vector", ".text", ".rodata", ".data", ".bss"):
        if sname in secs:
            addr, size = secs[sname]
            print(f"    {sname:12s} addr=0x{addr:08x}  size={size:6,d} B (0x{size:04x})")

    # 5. Intel HEX sanity check (Eboard)
    if hex_path is not None:
        hex_lines = hex_path.read_text().splitlines()
        hex_ok = (
            len(hex_lines) > 10
            and hex_lines[0].startswith(":020000040801")
            and hex_lines[-1] == ":00000001FF"
        )
        if not hex_ok:
            ok = False
        print(
            f"  Intel HEX   : {'PASS' if hex_ok else 'FAIL'} "
            f"({hex_path.name}, {hex_path.stat().st_size:,} B, {len(hex_lines)} records)"
        )

    # 6. Byte-level prefix / overlap summary
    min_len = min(len(built), len(ref))
    same_bytes = sum(1 for i in range(min_len) if built[i] == ref[i])
    print(
        f"  Raw overlap : {same_bytes:,}/{min_len:,} B identical at same offset "
        f"({100.0 * same_bytes / min_len:.2f}%)"
    )
    print(f"  Overall     : {'PASS' if ok else 'FAIL'}")
    return ok


def main() -> int:
    parser = argparse.ArgumentParser(description="Build AD5M stock N32G455 MCU firmware from source")
    parser.add_argument(
        "--target",
        choices=["mainboard", "eboard", "all"],
        default="all",
        help="Target firmware to build (default: all)",
    )
    parser.add_argument(
        "--verify",
        action="store_true",
        help="Run post-build verification against stock reference binaries",
    )
    parser.add_argument("-v", "--verbose", action="store_true", help="Print compiler/linker commands")
    args = parser.parse_args()

    targets = ["mainboard", "eboard"] if args.target == "all" else [args.target]
    all_ok = True
    for tgt in targets:
        elf_p, bin_p, hex_p = build_target(tgt, verbose=args.verbose)
        if args.verify:
            if not verify_target(tgt, elf_p, bin_p, hex_p):
                all_ok = False

    return 0 if all_ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
