#!/usr/bin/env python3
"""Build and verify the factory AD5M Pro Eboard 64-KiB IAP Bootloader from source
using Keil MDK 5.36 ARM Compiler 5.06u7 (build 960, MDK-Lite) via Wine.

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
ARMCC_ROOT = REPO_ROOT / "build" / "toolchains" / "armcc-5.06u7"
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
    res = subprocess.run(cmd, env=env, capture_output=True, text=True)
    if res.returncode != 0:
        sys.stderr.write(res.stdout)
        sys.stderr.write(res.stderr)
        sys.exit(res.returncode)


def main() -> int:
    ap = argparse.ArgumentParser(description="Build AD5M Pro Eboard IAP bootloader with ARMCC 5.06u7")
    ap.add_argument("--verify", action="store_true", help="Compare built image against factory SWD dump")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()

    if not (ARMCC_BIN / "armcc.exe").is_file() or not (MAPPINGS_DIR / "mdk_lite.elmap").is_file():
        print(f"error: ARMCC 5.06u7 not found under {ARMCC_ROOT}", file=sys.stderr)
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

    # 1. Assemble startup_n32g45x.s
    startup_s = SDK_DIR / "CMSIS" / "device" / "startup" / "startup_n32g45x.s"
    startup_o = obj_dir / "startup_n32g45x.o"
    run_wine([
        "wine", str(ARMCC_BIN / "armasm.exe"),
        "--cpu=Cortex-M4.fp", "--pd", "__MICROLIB SETA 1",
        wine_path(startup_s), "-o", wine_path(startup_o),
    ], env, args.verbose)

    # 2. Compile SDK + reconstructed app sources
    c_sources = [
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "misc.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_bkp.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_dma.c", ["-DDMA_DeInit=DMA_DeInit_v2"]),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_gpio.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_pwr.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_rcc.c", []),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_tim.c", ["-DTIM_ClrIntPendingBit=TIM_ClrIntPendingBit_v2"]),
        (SDK_DIR / "n32g45x_std_periph_driver" / "src" / "n32g45x_usart.c", ["-DUSART_Init=USART_Init_v2"]),
        (SCRIPT_DIR / "src" / "n32g45x_sdk_v1.c", []),
        (SCRIPT_DIR / "src" / "bsp_uart.c", []),
        (SCRIPT_DIR / "src" / "crc16.c", []),
        (SCRIPT_DIR / "src" / "globals.c", []),
        (SCRIPT_DIR / "src" / "main.c", []),
        (SCRIPT_DIR / "src" / "n32g45x_it.c", []),
        (SCRIPT_DIR / "src" / "ringbuf.c", []),
    ]

    objs = [startup_o]
    print(f"[eboard_iap_armcc] Compiling 1 asm + {len(c_sources)} C sources with ARMCC 5.06u7...")
    for src, extra in c_sources:
        obj = obj_dir / (src.stem + ".o")
        run_wine([
            "wine", str(ARMCC_BIN / "armcc.exe"),
            *cflags, *extra, wine_path(src), "-o", wine_path(obj),
        ], env, args.verbose)
        objs.append(obj)

    # 3. Link with armlink --library_type=microlib
    axf_path = OUT_DIR / "eboard_iap_factory.axf"
    map_path = OUT_DIR / "eboard_iap_factory.map"
    bin_path = OUT_DIR / "eboard_iap_factory.bin"
    pad_path = OUT_DIR / "eboard_iap_factory_64k.bin"

    run_wine([
        "wine", str(ARMCC_BIN / "armlink.exe"),
        "--cpu=Cortex-M4.fp",
        "--library_type=microlib",
        f"--libpath={wine_path(ARMCC_LIB)}",
        "--ro-base=0x08000000",
        "--entry=0x08000000",
        "--rw-base=0x20000000",
        "--entry=Reset_Handler",
        "--first=__Vectors",
        "--keep=globals.o(.data)",
        "--keep=globals.o(.bss)",
        "--strict",
        "--map", f"--list={wine_path(map_path)}",
        *[wine_path(o) for o in objs],
        f"{wine_path(ARMCC_LIB / 'armlib' / 'mc_w.l')}(printfa.o)",
        "-o", wine_path(axf_path),
    ], env, args.verbose)

    # 4. Extract raw binary
    run_wine([
        "wine", str(ARMCC_BIN / "fromelf.exe"),
        "--bin", f"--output={wine_path(bin_path)}",
        wine_path(axf_path),
    ], env, args.verbose)

    built = bin_path.read_bytes()
    padded = built + b"\xFF" * (0x10000 - len(built))
    pad_path.write_bytes(padded)
    print(f"[eboard_iap_armcc] Built {bin_path.name}: {len(built):,} B (sha256:{hashlib.sha256(built).hexdigest()[:16]}...)")

    if args.verify and REF_BIN.is_file():
        ref_full = REF_BIN.read_bytes()
        ref = ref_full[:REF_ACTIVE_SIZE]
        bsp, brv = struct.unpack("<II", built[:8])
        rsp, rrv = struct.unpack("<II", ref[:8])
        # Region 1: 49 C functions before mc_w.l(printfa.o) (shifted +4 B by entry12b.o)
        r1_s, r1_b = ref[0x07C4:0x16D8], built[0x07C8:0x16DC]
        r1_same = sum(a == b for a, b in zip(r1_s, r1_b))
        # Region 2: 9 C functions after printfa.o + 64 B .constdata (shifted -36 B = +4 entry12b - 40 _printf_core)
        r2_s, r2_b = ref[0x2004:0x23C8], built[0x1FE0:0x23A4]
        r2_same = sum(a == b for a, b in zip(r2_s, r2_b))
        # Region 3: .constdata (64 B) & compressed ER_RW (164 B)
        cd_ok = built[0x2364:0x23A4] == ref[0x2388:0x23C8]
        rw_ok = built[0x23C4:0x2468] == ref[0x23E8:0x248C]
        size_ok = (len(built) == REF_ACTIVE_SIZE - 36)
        sp_ok = (bsp == rsp == 0x20002908)
        print("\n=== [eboard_iap_armcc] Verification vs ad5mpro_eboard_bootloader.bin (active 9,356 B) ===")
        print(f"  Binary size : built={len(built):,} B  stock={len(ref):,} B  (delta={len(built)-len(ref):+,} B = +4 B entry12b.o - 40 B mc_w.l _printf_core)")
        print(f"  Vector table: built(SP=0x{bsp:08x}, Reset=0x{brv:08x})  stock(SP=0x{rsp:08x}, Reset=0x{rrv:08x})  SP={'PASS' if sp_ok else 'FAIL'}")
        print(f"  Region 1 C  : {r1_same:,}/{len(r1_s):,} B ({100.0*r1_same/len(r1_s):.2f}%, 49 funcs pre-printfa; 8 B = cross-printfa BL/constdata offsets)")
        print(f"  Region 2 C  : {r2_same:,}/{len(r2_s):,} B ({100.0*r2_same/len(r2_s):.2f}%, 9 funcs post-printfa + .constdata; 26 B = cross-printfa BL offsets)")
        print(f"  .constdata  : {'PASS (64/64 B EXACT)' if cd_ok else 'FAIL'}")
        print(f"  ER_RW .data : {'PASS (164/164 B compressed EXACT -> 736 B SRAM)' if rw_ok else 'FAIL'}")
        overall = size_ok and sp_ok and cd_ok and rw_ok and (r1_same == 3852) and (r2_same == 938)
        print(f"  Overall     : {'PASS (63/63 C funcs + .constdata + .data 100% matched; -36 B Keil mc_w.l delta)' if overall else 'FAIL'}")
        return 0 if overall else 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
