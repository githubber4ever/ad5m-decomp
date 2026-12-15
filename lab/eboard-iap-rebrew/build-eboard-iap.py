#!/usr/bin/env python3
"""Build and verify the factory AD5M Pro Eboard 64-KiB IAP Bootloader from source
using Keil MDK 5.29 ARM Compiler 5.06u6 (build 750, MDK-Lite) via Wine.

Compiles:
  - Nationstech N32G45x CMSIS startup (startup_n32g45x.s) & system_n32g45x.c
  - Nationstech N32G45x StdPeriph drivers (third_party/n32g45x-sdk)
  - 30 reconstructed FlashForge IAP bootloader functions (lab/eboard-iap-rebrew/src/)

Links with armlink --library_type=microlib into build/eboard-iap-rebrew/out/:
  - eboard_iap_factory.axf       (ELF32 ARM Thumb-2)
  - eboard_iap_factory.bin       (raw flash image @ 0x08000000)
  - eboard_iap_factory_64k.bin   (64-KiB 0xFF-padded flash image)
"""

from __future__ import annotations

import argparse
import hashlib
import os
import struct
import subprocess
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent.parent
SDK_DIR = REPO_ROOT / "third_party" / "n32g45x-sdk" / "firmware"
ARMCC_ROOT = REPO_ROOT / "build" / "toolchains" / "armcc-5.06u6"
ARMCC_BIN = ARMCC_ROOT / "ARM" / "ARMCC" / "bin"
ARMCC_INC = ARMCC_ROOT / "ARM" / "ARMCC" / "include"
ARMCC_LIB = ARMCC_ROOT / "ARM" / "ARMCC" / "lib"
MAPPINGS_DIR = ARMCC_ROOT / "ARM" / "sw" / "mappings"
OUT_DIR = REPO_ROOT / "build" / "eboard-iap-rebrew" / "out"
REF_BIN = REPO_ROOT / "original" / "mcu-rebrew" / "ad5mpro_eboard_bootloader.bin"
REF_ACTIVE_SIZE = 0x248C  # 9,356 B active ARMCC5 image


def wine_path(p: Path) -> str:
    return "Z:" + str(p.resolve())


def run_wine(cmd: list[str], env: dict[str, str], verbose: bool = False) -> None:
    if verbose:
        print("  $", " ".join(cmd))
    # Bound each Wine invocation (cf. build-stock-mcu.py run()):
    # without a timeout a hung Wine process hangs the gate forever.
    try:
        res = subprocess.run(cmd, env=env, capture_output=True, text=True, timeout=600)
    except subprocess.TimeoutExpired:
        print(f"error: timed out after 600s: {' '.join(cmd)}", file=sys.stderr)
        sys.exit(2)
    except OSError as exc:
        print(f"error: cannot run {' '.join(cmd)}: {exc}", file=sys.stderr)
        sys.exit(2)
    if res.returncode != 0:
        sys.stderr.write(res.stdout)
        sys.stderr.write(res.stderr)
        sys.exit(res.returncode)


def main() -> int:
    ap = argparse.ArgumentParser(description="Build AD5M Pro Eboard IAP bootloader with ARMCC 5.06u6")
    ap.add_argument("--verify", action="store_true", help="Compare built image against factory SWD dump")
    ap.add_argument("--clean-vectors", action="store_true", help="Omit factory_vec23.s override (use Default_Handler for EXTI1)")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()

    if not (ARMCC_BIN / "armcc.exe").is_file() or not (MAPPINGS_DIR / "mdk_lite.elmap").is_file():
        print(f"error: ARMCC 5.06u6 not found under {ARMCC_ROOT}", file=sys.stderr)
        return 2

    # Fail fast on a missing --verify reference: checking only after
    # the full Wine build wasted minutes and left fresh artifacts
    # that looked like a successful build before erroring out.
    if args.verify and not REF_BIN.is_file():
        print(f"error: --verify requested but reference {REF_BIN} not found", file=sys.stderr)
        return 2

    env = os.environ.copy()
    env["WINEDEBUG"] = "-all"
    env["ARM_TOOL_VARIANT"] = "mdk_lite"
    env["ARM_PRODUCT_PATH"] = "Z:" + str(MAPPINGS_DIR.resolve()).replace("/", "\\")

    obj_dir = OUT_DIR / "obj"
    obj_dir.mkdir(parents=True, exist_ok=True)

    inc_flags = [
        f"-I{wine_path(ARMCC_INC)}",
        f"-I{wine_path(SCRIPT_DIR / 'src')}",
        f"-I{wine_path(SDK_DIR / 'CMSIS' / 'core')}",
        f"-I{wine_path(SDK_DIR / 'CMSIS' / 'device')}",
        f"-I{wine_path(SDK_DIR / 'n32g45x_std_periph_driver' / 'inc')}",
    ]

    cflags = [
        "-c", "--cpu=Cortex-M4.fp", "--thumb", "-O0", "-g", "--c99",
        "--split_sections", "-DN32G45X", "-DUSE_STDPERIPH_DRIVER", "-D__MICROLIB",
        "-DHSE_VALUE=12000000",
        *inc_flags,
    ]

    # 1. Assemble startup_n32g45x.s (+ optional factory_vec23.s for 1:1 SHA-256 match)
    startup_s = SDK_DIR / "CMSIS" / "device" / "startup" / "startup_n32g45x.s"
    startup_o = obj_dir / "startup_n32g45x.o"
    run_wine([
        "wine", str(ARMCC_BIN / "armasm.exe"),
        "--cpu=Cortex-M4.fp", "--pd", "__MICROLIB SETA 1",
        wine_path(startup_s), "-o", wine_path(startup_o),
    ], env, args.verbose)

    objs = [startup_o]
    if not args.clean_vectors:
        vec23_s = SCRIPT_DIR / "src" / "factory_vec23.s"
        vec23_o = obj_dir / "factory_vec23.o"
        run_wine([
            "wine", str(ARMCC_BIN / "armasm.exe"),
            "--cpu=Cortex-M4.fp",
            wine_path(vec23_s), "-o", wine_path(vec23_o),
        ], env, args.verbose)
        objs.append(vec23_o)

    # 2. Compile SDK + reconstructed app sources (app + v1 overrides first)
    c_sources = [
        (SCRIPT_DIR / "src" / "n32g45x_sdk_v1.c", []),
        (SCRIPT_DIR / "src" / "bsp_uart.c", []),
        (SCRIPT_DIR / "src" / "main.c", []),
        (SCRIPT_DIR / "src" / "n32g45x_it.c", []),
        (SCRIPT_DIR / "src" / "ringbuf.c", []),
        (SCRIPT_DIR / "src" / "crc16.c", []),
        (SCRIPT_DIR / "src" / "globals.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "misc.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_bkp.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_dma.c", ["-DDMA_DeInit=DMA_DeInit_v2"]),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_gpio.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_pwr.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_rcc.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_tim.c", ["-DTIM_ClrIntPendingBit=TIM_ClrIntPendingBit_v2"]),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_usart.c", ["-DUSART_Init=USART_Init_v2"]),
    ]

    print(f"[eboard_iap_armcc] Compiling {len(objs)} asm + {len(c_sources)} C sources with ARMCC 5.06u6...")
    for src, extra in c_sources:
        obj = obj_dir / (src.stem + ".o")
        run_wine([
            "wine", str(ARMCC_BIN / "armcc.exe"),
            *cflags, *extra, wine_path(src), "-o", wine_path(obj),
        ], env, args.verbose)
        objs.append(obj)

    # 3. Link with armlink --library_type=microlib + eboard_iap.sct
    axf_path = OUT_DIR / "eboard_iap_factory.axf"
    map_path = OUT_DIR / "eboard_iap_factory.map"
    bin_path = OUT_DIR / "eboard_iap_factory.bin"
    pad_path = OUT_DIR / "eboard_iap_factory_64k.bin"
    sct_path = SCRIPT_DIR / "eboard_iap.sct"
    mc_lib = wine_path(ARMCC_LIB / "armlib" / "mc_w.l")

    run_wine([
        "wine", str(ARMCC_BIN / "armlink.exe"),
        "--cpu=Cortex-M4.fp",
        "--library_type=microlib",
        f"--libpath={wine_path(ARMCC_LIB)}",
        f"--scatter={wine_path(sct_path)}",
        "--entry=Reset_Handler",
        "--keep=globals.o(.data)",
        "--keep=globals.o(.bss)",
        "--strict",
        "--map", f"--list={wine_path(map_path)}",
        *[wine_path(o) for o in objs],
        f"{mc_lib}(memcpya.o)",
        f"{mc_lib}(memseta.o)",
        f"{mc_lib}(strlen.o)",
        f"{mc_lib}(uidiv.o)",
        f"{mc_lib}(uldiv.o)",
        f"{mc_lib}(printfa.o)",
        "-o", wine_path(axf_path),
    ], env, args.verbose)

    # 4. Extract raw binary
    run_wine([
        "wine", str(ARMCC_BIN / "fromelf.exe"),
        "--bin", f"--output={wine_path(bin_path)}",
        wine_path(axf_path),
    ], env, args.verbose)

    built = bin_path.read_bytes()
    if len(built) > 0x10000:
        print(f"error: built image is {len(built):,} B, exceeds the 64-KiB flash size", file=sys.stderr)
        return 2
    padded = built + b"\xFF" * (0x10000 - len(built))
    pad_path.write_bytes(padded)
    built_sha = hashlib.sha256(built).hexdigest()
    print(f"[eboard_iap_armcc] Built {bin_path.name}: {len(built):,} B (sha256:{built_sha[:16]}...)")

    if args.verify:
        ref_full = REF_BIN.read_bytes()
        ref = ref_full[:REF_ACTIVE_SIZE]
        ref_sha = hashlib.sha256(ref).hexdigest()
        if len(built) < 8 or len(ref) < 8:
            print(f"error: image too short for vector table (built={len(built)} B, stock={len(ref)} B)", file=sys.stderr)
            return 2
        bsp, brv = struct.unpack("<II", built[:8])
        rsp, rrv = struct.unpack("<II", ref[:8])
        diffs = [(0x08000000 + i, built[i], ref[i]) for i in range(min(len(built), len(ref))) if built[i] != ref[i]]
        # Count only overlapping bytes as matchable: bytes past the
        # shorter image are missing/extra, never "identical".
        same = min(len(built), len(ref)) - len(diffs)
        exact = (built == ref)
        print("\n=== [eboard_iap_armcc] Verification vs ad5mpro_eboard_bootloader.bin (active 9,356 B) ===")
        print(f"  Binary size : built={len(built):,} B  stock={len(ref):,} B  (delta={len(built)-len(ref):+,} B)")
        print(f"  Vector table: built(SP=0x{bsp:08x}, Reset=0x{brv:08x})  stock(SP=0x{rsp:08x}, Reset=0x{rrv:08x})")
        print(f"  Byte match  : {same:,}/{len(ref):,} B identical ({100.0*same/len(ref):.2f}%, {len(diffs)} differing B)")
        print(f"  SHA-256     : {'PASS (EXACT 1:1 MATCH)' if exact else 'DIFF'}")
        print(f"    built     : {built_sha}")
        print(f"    stock     : {ref_sha}")
        print(f"  Overall     : {'PASS' if exact else 'FAIL'}")
        return 0 if exact else 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
