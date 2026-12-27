#!/usr/bin/env python3
"""Fast binary-search IPA unit-growth budget finder for firmwareExe.

GCC's IPA inliner caps total TU growth at `max(unit_size, large-unit-insns) * inline-unit-growth / 100`.
Because compiled function size is monotonically non-decreasing in that budget,
binary-searching `large-unit-insns` (at fixed `inline-unit-growth=10`, i.e., 0.1-insn steps
per 10-insn `lui` step) locates the exact budget that matches target_size in ~10 compiles (~5s)
instead of 200+ linear compiles.
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO_ROOT = ROOT.parent.parent
TOOLCHAIN = REPO_ROOT / "build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin"
GXX = str(TOOLCHAIN / "arm-linux-gnueabi-g++")
OBJDUMP = str(TOOLCHAIN / "arm-linux-gnueabi-objdump")
NM = str(TOOLCHAIN / "arm-linux-gnueabi-nm")
BIN = REPO_ROOT / "original/firmwareexe-rebrew/firmwareExe"
REBREW = "/home/antigravity/maci0/rebrew/.venv/bin/rebrew"

SINGLE_TOGGLES = [
    "-fno-tree-vrp",
    "-fno-tree-ccp",
    "-fno-tree-copy-prop",
    "-fno-tree-dominator-opts",
    "-fno-tree-dce",
    "-fno-inline-small-functions",
    "-fno-partial-inlining",
    "-fno-devirtualize",
    "-fno-schedule-insns2",
    "-fno-schedule-insns",
    "-fno-gcse",
    "-fno-crossjumping",
]


def elf_func_size(va: int) -> int | None:
    r = subprocess.run([NM, "-S", str(BIN)], capture_output=True, text=True)
    va_hex = f"{va:08x}"
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 4 and parts[0].lower() == va_hex:
            try:
                return int(parts[1], 16)
            except ValueError:
                pass
    return None


def parse_target(src: Path, va_arg: str | None, sym_arg: str | None, size_arg: int | None) -> tuple[int, str, int]:
    txt = src.read_text(errors="ignore")
    if va_arg:
        va = int(va_arg, 16)
    else:
        m = re.search(r"//\s*UNPROMOTED:\s*FIRMWAREEXE\s*(0x[0-9a-fA-F]+)", txt) or re.search(
            r"//\s*ADDRESS:\s*FIRMWAREEXE\s*(0x[0-9a-fA-F]+)", txt
        )
        if not m:
            sys.exit(f"Could not find VA tag in {src}")
        va = int(m.group(1), 16)
    if sym_arg:
        sym = sym_arg
    else:
        m = re.search(r"//\s*UNPROMOTED_SYMBOL:\s*(\S+)", txt) or re.search(
            r"//\s*SYMBOL:\s*(\S+)", txt
        )
        if not m:
            sys.exit(f"Could not find SYMBOL tag in {src}")
        sym = m.group(1)

    if size_arg is not None:
        target_sz = size_arg
    else:
        target_sz = elf_func_size(va)
        if target_sz is None:
            sys.exit(f"Could not find size for 0x{va:08x} in stock ELF")
    return va, sym, target_sz


def compile_size(src: Path, sym: str, cflags: list[str], tmp_o: Path) -> int | None:
    cmd = ["ccache", GXX, "-c", str(src), "-o", str(tmp_o)] + cflags
    r = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if r.returncode != 0:
        return None
    r2 = subprocess.run([OBJDUMP, "-t", str(tmp_o)], capture_output=True, text=True)
    for line in r2.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 6 and parts[-1] == sym and "F" in parts[1:4]:
            # GNU objdump -t: addr flags section size name
            for tok in parts:
                pass
            # size is the hex token immediately before symbol name
            try:
                return int(parts[-2], 16)
            except ValueError:
                pass
    return None


def rebrew_dry_run(src: Path, va: int, sym: str, size: int, cflags: list[str]) -> str:
    env = os.environ.copy()
    env["REBREW_TOOLCHAIN_OVERLAY_DIR"] = "toolchains"
    cmd = [
        REBREW, "test", str(src),
        "--va", f"0x{va:08x}",
        "--symbol", sym,
        "--size", str(size),
        "--dry-run",
        "--cflags", " ".join(cflags),
    ]
    r = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True)
    out = (r.stdout + "\n" + r.stderr).strip()
    for line in out.splitlines():
        if any(k in line for k in ("EXACT", "RELOC", "NEAR_MATCHING", "SIZE_MISMATCH", "STUB", "ERROR")):
            return line.strip()
    return out.splitlines()[-1] if out else f"rc={r.returncode}"


def bsearch_budget(src: Path, sym: str, target_sz: int, base_flags: list[str], tmp_o: Path) -> list[tuple[list[str], int]]:
    """2-stage binary search over (iug, lui):
    Stage 1: binary search inline-unit-growth in [0, 500] at large-unit-insns=10.
    Stage 2: binary search large-unit-insns in [10, 50000] at iug=max(1, iug_lo) for 1-insn resolution.
    """
    def eval_cfg(lui: int, iug: int) -> tuple[list[str], int | None]:
        f = base_flags + ["--param", f"large-unit-insns={lui}", "--param", f"inline-unit-growth={iug}"]
        return f, compile_size(src, sym, f, tmp_o)

    min_flags, sz_min = eval_cfg(10, 0)
    max_flags, sz_max = eval_cfg(20000, 500)
    if sz_min is None or sz_max is None:
        print(f"  [err] compile failed (min={sz_min}, max={sz_max})")
        return []
    print(f"  bracket: min={sz_min} B, max={sz_max} B, target={target_sz} B")
    if target_sz < sz_min or target_sz > sz_max:
        return []

    hits: list[tuple[list[str], int]] = []
    if sz_min == target_sz:
        hits.append((min_flags, sz_min))
        return hits
    if sz_max == target_sz:
        hits.append((max_flags, sz_max))
        return hits

    # Stage 1: binary search iug in [0, 500] at lui=10 to find largest iug with sz <= target_sz
    lo, hi = 0, 500
    iug_lo = 0
    best_cfg = (10, 0, sz_min)
    best_diff = abs(sz_min - target_sz)
    while lo <= hi:
        mid = (lo + hi) // 2
        f, sz = eval_cfg(10, mid)
        if sz is None:
            break
        if abs(sz - target_sz) < best_diff:
            best_diff = abs(sz - target_sz)
            best_cfg = (10, mid, sz)
        if sz == target_sz:
            hits.append((f, sz))
            return hits
        elif sz < target_sz:
            iug_lo = mid
            lo = mid + 1
        else:
            hi = mid - 1

    # Stage 2: binary search lui in [10, 50000] at iug = max(1, iug_lo)
    # (If iug_lo == 0, budget is 0 regardless of lui, so try iug=1 instead to sweep 0.01*lui = 1..500 insns)
    stage2_iug = iug_lo if iug_lo >= 1 else 1
    lo, hi = 10, 50000
    while lo <= hi:
        mid = (lo + hi) // 2
        f, sz = eval_cfg(mid, stage2_iug)
        if sz is None:
            break
        if abs(sz - target_sz) < best_diff:
            best_diff = abs(sz - target_sz)
            best_cfg = (mid, stage2_iug, sz)
        if sz == target_sz:
            hits.append((f, sz))
            return hits
        elif sz < target_sz:
            lo = mid + 1
        else:
            hi = mid - 1

    print(f"  closest: {best_cfg[2]} B (diff {best_cfg[2] - target_sz:+d} B) at lui={best_cfg[0]}, iug={best_cfg[1]}")
    return hits


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("src", help="Path to TU .cpp relative to lab/firmwareexe-rebrew/")
    ap.add_argument("--va", help="Optional target VA hex")
    ap.add_argument("--symbol", help="Optional target mangled symbol")
    ap.add_argument("--size", type=int, help="Optional target size in bytes")
    ap.add_argument("--extra", default="", help="Extra cflags")
    ap.add_argument("--toggles", action="store_true", help="Run single-flag toggles on exact-size hits")
    args = ap.parse_args()

    src = Path(args.src)
    va, sym, target_sz = parse_target(src, args.va, args.symbol, args.size)
    print(f"=== {src} | 0x{va:08x} {sym} ({target_sz} B) ===")

    base = [
        "-O2", "-std=gnu++11", "-ffunction-sections", "-DQT_NO_EXCEPTIONS",
        "-Iinclude", "-I../../build/upstream-libs/qt-4.8.6/include",
    ]
    if args.extra:
        base.extend(args.extra.split())

    with tempfile.TemporaryDirectory() as td:
        tmp_o = Path(td) / "out.o"
        hits = bsearch_budget(src, sym, target_sz, base, tmp_o)
        for flags, sz in hits:
            verdict = rebrew_dry_run(src, va, sym, target_sz, flags)
            print(f"  EXACT SIZE ({sz} B): {verdict}")
            print(f"    cflags: {' '.join(flags)}")
            if "RELOC" in verdict or "EXACT" in verdict:
                return
            if args.toggles:
                for tog in SINGLE_TOGGLES:
                    tf = flags + [tog]
                    tsz = compile_size(src, sym, tf, tmp_o)
                    if tsz == target_sz:
                        tv = rebrew_dry_run(src, va, sym, target_sz, tf)
                        print(f"    [{tog}]: {tv}")
                        if "RELOC" in tv or "EXACT" in tv:
                            print(f"    MATCHED cflags: {' '.join(tf)}")
                            return


if __name__ == "__main__":
    main()
