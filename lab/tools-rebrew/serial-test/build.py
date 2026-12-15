#!/usr/bin/env python3
import hashlib
import os
import re
import subprocess
import sys

ROOT = "/home/antigravity/maci0/ad5m-decomp"
TC = f"{ROOT}/build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi"
SRC_DIR = f"{ROOT}/lab/tools-rebrew/serial-test"
BUILD_DIR = f"{ROOT}/build/tools-rebrew/serial-test"
ORIG_BIN = f"{ROOT}/original/tools-rebrew/serial-test"
OUT_BIN = f"{BUILD_DIR}/serial-test"

SOURCES = ["Serial.cpp", "Print.cpp", "Main.cpp"]
CXXFLAGS = []
LDFLAGS = []


def run(cmd, cwd=None):
    res = subprocess.run(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"CMD FAILED: {' '.join(cmd)}", file=sys.stderr)
        print(res.stdout, file=sys.stderr)
        print(res.stderr, file=sys.stderr)
        sys.exit(1)
    return res.stdout


def get_sections(elf_path):
    out = run([f"{TC}-readelf", "-SW", elf_path])
    secs = {}
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)", line)
        if m:
            name, addr, off, size = m.group(1), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)
            secs[name] = (addr, off, size)
    return secs


def get_funcs(elf_path):
    out = run([f"{TC}-readelf", "-sW", elf_path])
    funcs = []
    for line in out.splitlines():
        m = re.match(r"\s*\d+:\s+([0-9a-f]+)\s+(\d+)\s+FUNC\s+(\S+)\s+\S+\s+(\d+)\s+(\S+)", line)
        if m:
            addr = int(m.group(1), 16) & ~1
            size = int(m.group(2))
            name = m.group(5)
            if size > 0:
                funcs.append((addr, size, name))
    return funcs


def sha256_file(path):
    with open(path, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def build():
    os.makedirs(BUILD_DIR, exist_ok=True)
    objs = []
    for src in SOURCES:
        obj = os.path.join(BUILD_DIR, src.replace(".cpp", ".o"))
        run([f"{TC}-g++", *CXXFLAGS, "-c", src, "-o", obj], cwd=SRC_DIR)
        objs.append(obj)
    run([f"{TC}-g++", *objs, *LDFLAGS, "-o", OUT_BIN])


def compare():
    with open(ORIG_BIN, "rb") as f:
        orig_data = f.read()
    with open(OUT_BIN, "rb") as f:
        new_data = f.read()

    orig_secs = get_sections(ORIG_BIN)
    new_secs = get_sections(OUT_BIN)

    print("=== Section Comparison ===")
    all_sec_match = True
    for sec in [".text", ".rodata", ".data"]:
        oa, oo, osz = orig_secs[sec]
        na, no, nsz = new_secs[sec]
        ob = orig_data[oo : oo + osz]
        nb = new_data[no : no + nsz]
        exact = ob == nb
        if not exact:
            all_sec_match = False
        diff_cnt = sum(1 for a, b in zip(ob, nb) if a != b) + abs(osz - nsz)
        print(f"  {sec:8s}: orig={osz:5d}B @ 0x{oa:05x}  new={nsz:5d}B @ 0x{na:05x}  "
              f"{'EXACT' if exact else f'DIFF ({diff_cnt} bytes)'}")

    orig_text_addr, orig_text_off, _ = orig_secs[".text"]
    new_text_addr, new_text_off, _ = new_secs[".text"]

    orig_funcs = get_funcs(ORIG_BIN)
    new_funcs = get_funcs(OUT_BIN)

    # Filter out CRT/csu functions
    skip = {"__libc_csu_init", "__libc_csu_fini", "_start", "deregister_tm_clones",
            "register_tm_clones", "__do_global_dtors_aux", "frame_dummy"}

    # Match by name + occurrence index (for duplicate static __static_initialization_and_destruction_0)
    def index_funcs(flist):
        counts = {}
        res = []
        for addr, size, name in flist:
            if name in skip:
                continue
            idx = counts.get(name, 0)
            counts[name] = idx + 1
            res.append(((name, idx), addr, size))
        return res

    o_idx = index_funcs(orig_funcs)
    n_idx = {k: (a, s) for k, a, s in index_funcs(new_funcs)}

    print("\n=== Per-Function .text Comparison ===")
    matched = 0
    total = 0
    for key, oaddr, osize in o_idx:
        name, idx = key
        total += 1
        if key not in n_idx:
            print(f"  MISSING: {name} (orig {osize}B)")
            continue
        naddr, nsize = n_idx[key]
        ob = orig_data[orig_text_off + (oaddr - orig_text_addr) : orig_text_off + (oaddr - orig_text_addr) + osize]
        nb = new_data[new_text_off + (naddr - new_text_addr) : new_text_off + (naddr - new_text_addr) + nsize]
        if ob == nb:
            matched += 1
            status = "EXACT"
        else:
            diff_cnt = sum(1 for a, b in zip(ob, nb) if a != b) + abs(osize - nsize)
            status = f"DIFF (orig={osize}B new={nsize}B diff={diff_cnt}B)"
        label = name if idx == 0 else f"{name}#{idx}"
        print(f"  {label:55s} {status}")

    print(f"\nFunction match: {matched}/{total}")
    print("\n=== Whole-ELF Comparison ===")
    print(f"  orig: {len(orig_data)} B  SHA-256: {sha256_file(ORIG_BIN)}")
    print(f"  new : {len(new_data)} B  SHA-256: {sha256_file(OUT_BIN)}")
    print(f"  whole-ELF identical: {orig_data == new_data}")
    return all_sec_match and matched == total


if __name__ == "__main__":
    build()
    ok = compare()
    sys.exit(0 if ok else 1)
