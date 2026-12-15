#!/usr/bin/env python3
import hashlib
import os
import subprocess
import sys

ROOT = "/home/antigravity/maci0/ad5m-decomp"
SRC_DIR = os.path.dirname(os.path.abspath(__file__))
BUILD_DIR = os.path.join(ROOT, "build/tools-rebrew/iapcommand")
ORIG_BIN = os.path.join(ROOT, "original/tools-rebrew/IAPCommand")
OUT_BIN = os.path.join(BUILD_DIR, "IAPCommand")

TC_PREFIX = os.path.join(
    ROOT,
    "build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-",
)
CC = TC_PREFIX + "gcc"
READELF = TC_PREFIX + "readelf"
OBJDUMP = TC_PREFIX + "objdump"

SOURCES = [
    "main.c",
    "hexfile.c",
    "memmap.c",
    "serial.c",
    "stm32.c",
    "gpio.c",
]

CFLAGS = ["-O3", "-std=gnu99", "-Wall"]


def run(cmd, **kwargs):
    return subprocess.run(cmd, check=True, text=True, **kwargs)


def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        h.update(f.read())
    return h.hexdigest()


def parse_sections(elf_path):
    out = run([READELF, "-S", "-W", elf_path], capture_output=True).stdout
    secs = {}
    for line in out.splitlines():
        line = line.strip()
        if not line.startswith("["):
            continue
        bracket_end = line.find("]")
        rest = line[bracket_end + 1 :].split()
        if len(rest) < 6:
            continue
        name, stype = rest[0], rest[1]
        try:
            addr = int(rest[2], 16)
            off = int(rest[3], 16)
            size = int(rest[4], 16)
        except ValueError:
            continue
        secs[name] = {"type": stype, "addr": addr, "off": off, "size": size}
    return secs


def parse_func_symbols(elf_path):
    out = run([READELF, "-s", "-W", elf_path], capture_output=True).stdout
    funcs = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) < 8:
            continue
        if parts[3] != "FUNC":
            continue
        name = parts[7]
        addr = int(parts[1], 16) & ~1
        size = int(parts[2], 0)
        if size > 0:
            funcs[name] = (addr, size)
    return funcs


def read_section_bytes(elf_path, sec):
    if sec["type"] == "NOBITS":
        return b""
    with open(elf_path, "rb") as f:
        f.seek(sec["off"])
        return f.read(sec["size"])


def build():
    os.makedirs(BUILD_DIR, exist_ok=True)
    objs = []
    for src in SOURCES:
        obj = os.path.join(BUILD_DIR, src[:-2] + ".o")
        cmd = [CC] + CFLAGS + ["-c", src, "-o", obj]
        run(cmd, cwd=SRC_DIR)
        objs.append(obj)
    run([CC] + objs + ["-o", OUT_BIN], cwd=SRC_DIR)


def compare():
    orig_secs = parse_sections(ORIG_BIN)
    new_secs = parse_sections(OUT_BIN)

    print("=== Section Comparison ===")
    for name in [".text", ".rodata", ".data", ".bss"]:
        os_ = orig_secs.get(name)
        ns_ = new_secs.get(name)
        if not os_ or not ns_:
            print(f"  {name:10s}: missing in one binary")
            continue
        if name == ".bss":
            match = os_["size"] == ns_["size"]
            print(
                f"  {name:10s}: orig=0x{os_['size']:x} ({os_['size']}B), "
                f"new=0x{ns_['size']:x} ({ns_['size']}B) -> {'EXACT' if match else 'DIFF'}"
            )
            continue
        ob = read_section_bytes(ORIG_BIN, os_)
        nb = read_section_bytes(OUT_BIN, ns_)
        if ob == nb:
            print(
                f"  {name:10s}: {len(ob)}/{len(ob)} bytes (100.00% 0-diff)"
            )
        else:
            min_len = min(len(ob), len(nb))
            same = sum(1 for a, b in zip(ob, nb) if a == b)
            print(
                f"  {name:10s}: orig={len(ob)}B, new={len(nb)}B, "
                f"same_at_offset={same}/{min_len} ({len(ob) - same} diff vs orig)"
            )

    print("\n=== Per-Function .text Comparison ===")
    orig_funcs = parse_func_symbols(ORIG_BIN)
    new_funcs = parse_func_symbols(OUT_BIN)
    orig_text = read_section_bytes(ORIG_BIN, orig_secs[".text"])
    new_text = read_section_bytes(OUT_BIN, new_secs[".text"])
    orig_text_va = orig_secs[".text"]["addr"]
    new_text_va = new_secs[".text"]["addr"]

    skip_crt = {
        "_start",
        "call_weak_fn",
        "deregister_tm_clones",
        "register_tm_clones",
        "__do_global_dtors_aux",
        "frame_dummy",
        "__libc_csu_init",
        "__libc_csu_fini",
        "_init",
        "_fini",
    }

    user_funcs = [
        (addr, name, size)
        for name, (addr, size) in orig_funcs.items()
        if name not in skip_crt
    ]
    user_funcs.sort()

    matched_funcs = 0
    total_orig_bytes = 0
    total_matched_bytes = 0
    for oaddr, name, osize in user_funcs:
        ob = orig_text[oaddr - orig_text_va : oaddr - orig_text_va + osize]
        total_orig_bytes += osize
        if name not in new_funcs:
            print(f"  {name:24s}: MISSING (orig {osize}B)")
            continue
        naddr, nsize = new_funcs[name]
        nb = new_text[naddr - new_text_va : naddr - new_text_va + nsize]
        if ob == nb:
            matched_funcs += 1
            total_matched_bytes += osize
            print(f"  {name:24s}: EXACT ({osize}B)")
        else:
            same = sum(1 for a, b in zip(ob, nb) if a == b)
            total_matched_bytes += same
            print(
                f"  {name:24s}: DIFF  orig={osize}B (0x{oaddr:x}) new={nsize}B (0x{naddr:x}) same={same}/{osize}"
            )

    print(
        f"\nFunctions matched: {matched_funcs}/{len(user_funcs)} "
        f"(user .text bytes: {total_matched_bytes}/{total_orig_bytes})"
    )

    print("\n=== Whole-File ELF Comparison ===")
    orig_bytes = open(ORIG_BIN, "rb").read()
    new_bytes = open(OUT_BIN, "rb").read()
    print(f"  orig: {len(orig_bytes)} B, SHA-256 = {sha256_file(ORIG_BIN)}")
    print(f"  new : {len(new_bytes)} B, SHA-256 = {sha256_file(OUT_BIN)}")
    if orig_bytes == new_bytes:
        print("  WHOLE FILE: 100% BYTE-IDENTICAL!")


if __name__ == "__main__":
    build()
    compare()
