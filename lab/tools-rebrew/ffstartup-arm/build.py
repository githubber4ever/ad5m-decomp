#!/usr/bin/env python3
"""Build and verify clean-room Go 1.10.4 reconstruction of FlashForge ffstartup-arm.

Compares all 37 first-party functions across packages `main`, `core`, and `logger`
against original/tools-rebrew/ffstartup-arm, and runs functional verification
against stock ffstartup.cfg + env.cfg via qemu-arm.
"""

import os
import re
import shutil
import stat
import subprocess
import sys
import tarfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
LAB_DIR = ROOT / "lab" / "tools-rebrew" / "ffstartup-arm"
BUILD_DIR = ROOT / "build" / "tools-rebrew" / "ffstartup-arm"
ORIG_BIN = ROOT / "original" / "tools-rebrew" / "ffstartup-arm"
BUILT_BIN = BUILD_DIR / "ffstartup-arm"

GO110_DIR = BUILD_DIR / "go1.10.4"
GO110_BIN = GO110_DIR / "bin" / "go"
GO110_URL = "https://go.dev/dl/go1.10.4.linux-amd64.tar.gz"

GOPATH_VENDOR = BUILD_DIR / "gopath"
GOCONFIG_DIR = GOPATH_VENDOR / "src" / "github.com" / "Unknwon" / "goconfig"

FIRST_PARTY_PREFIXES = ("main.", "core.", "logger.")


def ensure_toolchain():
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    if not GO110_BIN.exists():
        tgz = BUILD_DIR / "go1.10.4.linux-amd64.tar.gz"
        print(f"[toolchain] Downloading {GO110_URL} ...")
        urllib.request.urlretrieve(GO110_URL, tgz)
        GO110_DIR.mkdir(parents=True, exist_ok=True)
        with tarfile.open(tgz, "r:gz") as tf:
            for member in tf.getmembers():
                parts = Path(member.name).parts
                if len(parts) <= 1:
                    continue
                member.name = str(Path(*parts[1:]))
                tf.extract(member, GO110_DIR)
        tgz.unlink(missing_ok=True)

    if not GOCONFIG_DIR.exists():
        GOCONFIG_DIR.parent.mkdir(parents=True, exist_ok=True)
        print("[toolchain] Cloning github.com/Unknwon/goconfig ...")
        subprocess.run(
            ["git", "clone", "--depth", "1", "https://github.com/Unknwon/goconfig.git", str(GOCONFIG_DIR)],
            check=True,
        )


def build_binary():
    env = os.environ.copy()
    env.update(
        {
            "GOROOT": str(GO110_DIR),
            "GOPATH": f"{LAB_DIR}:{GOPATH_VENDOR}",
            "GOOS": "linux",
            "GOARCH": "arm",
            "GOARM": "5",
            "CGO_ENABLED": "0",
        }
    )
    cmd = [str(GO110_BIN), "build", "-o", str(BUILT_BIN), str(LAB_DIR / "src" / "ffstartup.go")]
    print(f"[build] GOOS=linux GOARCH=arm GOARM=5 CGO_ENABLED=0 go1.10.4 build -> {BUILT_BIN.relative_to(ROOT)}")
    subprocess.run(cmd, env=env, check=True)


def get_first_party_funcs(binary: Path):
    out = subprocess.check_output([str(GO110_BIN), "tool", "nm", "-size", str(binary)], text=True)
    funcs = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 4 and parts[2] in ("T", "t"):
            name = parts[3]
            if name.startswith(FIRST_PARTY_PREFIXES):
                funcs[name] = (int(parts[0], 16), int(parts[1]))
    return funcs


def norm_disasm(binary: Path, func_name: str):
    pat = "^" + re.escape(func_name) + "$"
    out = subprocess.check_output([str(GO110_BIN), "tool", "objdump", "-s", pat, str(binary)], text=True)
    insns = []
    for line in out.splitlines():
        m = re.match(r"\s+\S+:\d+\s+0x([0-9a-f]+)\s+([0-9a-f]{8})\s+(.*)", line)
        if m:
            insns.append((int(m.group(1), 16), m.group(3).strip()))
    if not insns:
        return []
    base = insns[0][0]
    pool_addrs = set()
    for addr, asm in insns:
        m2 = re.match(r"MOVW 0x([0-9a-f]+)\(R15\), R\d+", asm)
        if m2:
            pool_addrs.add(addr + 8 + int(m2.group(1), 16))
    norm = []
    for addr, asm in insns:
        rel = addr - base
        if addr in pool_addrs:
            norm.append((rel, "<POOL>"))
            continue
        m_pool = re.match(r"MOVW 0x[0-9a-f]+\(R15\), (R\d+)", asm)
        m_br = re.match(r"(B(?:\.\w+)?)\s+0x([0-9a-f]+)", asm)
        if m_pool:
            norm.append((rel, f"MOVW POOL(R15), {m_pool.group(1)}"))
        elif m_br:
            tgt = int(m_br.group(2), 16) - base
            norm.append((rel, f"{m_br.group(1)} +{tgt:#x}"))
        elif re.match(r"BL\s+0x[0-9a-f]+", asm):
            norm.append((rel, "BL duff"))
        else:
            norm.append((rel, asm))
    return norm


def compare_binaries():
    orig_funcs = get_first_party_funcs(ORIG_BIN)
    built_funcs = get_first_party_funcs(BUILT_BIN)

    missing = sorted(set(orig_funcs) - set(built_funcs))
    extra = sorted(set(built_funcs) - set(orig_funcs))
    if missing or extra:
        print(f"[FAIL] Symbol mismatch! missing={missing} extra={extra}")
        return False

    all_names = sorted(orig_funcs.keys())
    exact_size = 0
    exact_insn = 0
    pkg_stats = {p: [0, 0, 0] for p in ("main.", "core.", "logger.")}

    print(f"\n{'Status':<14} {'Orig B':>7} {'Built B':>7} {'Insns':>6}  Symbol")
    print("-" * 74)
    for name in all_names:
        _, osz = orig_funcs[name]
        _, bsz = built_funcs[name]
        on = norm_disasm(ORIG_BIN, name)
        bn = norm_disasm(BUILT_BIN, name)
        sz_ok = osz == bsz
        ins_ok = on == bn

        pkg = next(p for p in FIRST_PARTY_PREFIXES if name.startswith(p))
        pkg_stats[pkg][0] += 1
        if sz_ok:
            exact_size += 1
            pkg_stats[pkg][1] += 1
        if ins_ok:
            exact_insn += 1
            pkg_stats[pkg][2] += 1

        if sz_ok and ins_ok:
            status = "EXACT"
        elif sz_ok:
            status = "SIZE-MATCH"
        else:
            status = "DIFF"
        print(f"{status:<14} {osz:>7} {bsz:>7} {len(on):>6}  {name}")

    print("-" * 74)
    for pkg, (tot, sz_m, ins_m) in pkg_stats.items():
        print(f"  {pkg:<10} {ins_m:>2}/{tot:<2} exact instructions, {sz_m:>2}/{tot:<2} exact size")
    print(f"  TOTAL      {exact_insn:>2}/{len(all_names):<2} exact instructions, {exact_size:>2}/{len(all_names):<2} exact size")
    print(f"  Binary size: orig={ORIG_BIN.stat().st_size:,} B, built={BUILT_BIN.stat().st_size:,} B")
    return True


def verify_runtime():
    qemu = shutil.which("qemu-arm")
    if not qemu:
        print("\n[verify] qemu-arm not found; skipping runtime verification")
        return True

    print("\n[verify] Running functional tests via qemu-arm ...")

    # 1. Check -v
    res_v = subprocess.run([qemu, str(BUILT_BIN), "-v"], capture_output=True, text=True, check=True)
    assert "1.0.0" in res_v.stdout, f"Unexpected -v output: {res_v.stdout!r}"
    print(f"  -v OK: {res_v.stdout.strip()}")

    # 2. Check -h
    res_h = subprocess.run([qemu, str(BUILT_BIN), "-h"], capture_output=True, text=True, check=True)
    for flag_tok in ("-P", "-a", "-e", "-f", "-h", "-v", "display thi help message and exit"):
        assert flag_tok in (res_h.stdout + res_h.stderr), f"Missing {flag_tok!r} in -h output"
    print("  -h OK")

    # 3. Stock ffstartup.cfg + env.cfg end-to-end test
    sandbox = BUILD_DIR / "test_sandbox"
    if sandbox.exists():
        shutil.rmtree(sandbox)
    sandbox.mkdir(parents=True)

    for rel in (
        "logs",
        "kernel/1.0.0",
        "control/1.0.0",
        "library/1.2.3",
        "software/2.4.5",
        "software/2.0.0",
        "software/1.0.0",
        "software/temp",
    ):
        (sandbox / rel).mkdir(parents=True, exist_ok=True)

    # Stock-format ffstartup.cfg (pointing LogDir at ./logs and Duration=1)
    ffstartup_cfg = sandbox / "ffstartup.cfg"
    ffstartup_cfg.write_text(
        """[common]
LogDir = ./logs
LogLevel = 0
LogConsole = true

[startup]
RootPath = ./
AppName = ./software/%VERSION%/firmwareExe
AppArgs = -1;-D;-qws
Kernel = kernel
Control = control
Library = library
Software = software
BeforeRun = 
RemoveFlag = true
Duration = 1

[env]
EnvFile = ./library/%VERSION%/env.cfg
"""
    )

    # Stock-format env.cfg
    env_cfg = sandbox / "library" / "1.2.3" / "env.cfg"
    env_cfg.write_text(
        """WORK_DIR=/opt/PROGRAM
LIBRARY_DIR=%(WORK_DIR)s/library/%VERSION%
CLOUD_DIR=/opt/cloud
TSLIBDIR=/opt/tslib-1.12
TSLIB_CALIBFILE=%(TSLIBDIR)s/etc/pointercal
LD_PRELOAD=%(TSLIBDIR)s/lib/libts.so
QTDIR=/opt/qt-4.8.6
QT_PLUGIN_PATH=%(QTDIR)s/plugins
PATH=%(CLOUD_DIR)s/curl-7.55.1-https/bin:%(TSLIBDIR)s/bin:$PATH
LD_LIBRARY_PATH=%(TSLIBDIR)s/lib:%(QTDIR)s/lib:$LD_LIBRARY_PATH
"""
    )

    # Dummy firmwareExe script to capture argv & env vars
    capture_file = sandbox / "captured.txt"
    fw_exe = sandbox / "software" / "2.4.5" / "firmwareExe"
    fw_exe.write_text(
        f"""#!/bin/sh
{{
  echo "ARGS=$*"
  echo "WORK_DIR=$WORK_DIR"
  echo "LIBRARY_DIR=$LIBRARY_DIR"
  echo "TSLIBDIR=$TSLIBDIR"
  echo "TSLIB_CALIBFILE=$TSLIB_CALIBFILE"
  echo "QTDIR=$QTDIR"
  echo "QT_PLUGIN_PATH=$QT_PLUGIN_PATH"
}} > "{capture_file}"
exit 0
"""
    )
    fw_exe.chmod(fw_exe.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)

    # Run ffstartup-arm -f ffstartup.cfg (unset LD_PRELOAD from dummy env check by avoiding host ld.so crash?
    # Note: LD_PRELOAD=/opt/tslib-1.12/lib/libts.so only prints a harmless warning in /bin/sh if missing, exit 0)
    res_run = subprocess.run(
        [qemu, str(BUILT_BIN), "-f", str(ffstartup_cfg)],
        cwd=str(sandbox),
        capture_output=True,
        text=True,
        timeout=15,
    )
    assert res_run.returncode == 0, f"ffstartup-arm exited {res_run.returncode}:\n{res_run.stdout}\n{res_run.stderr}"
    assert capture_file.exists(), f"firmwareExe was not executed!\n{res_run.stdout}\n{res_run.stderr}"

    captured = dict(
        line.split("=", 1) for line in capture_file.read_text().splitlines() if "=" in line
    )
    assert captured["ARGS"] == "-1 -D -qws", f"Unexpected ARGS: {captured}"
    assert captured["LIBRARY_DIR"] == "/opt/PROGRAM/library/1.2.3", f"Unexpected LIBRARY_DIR: {captured}"
    assert captured["TSLIB_CALIBFILE"] == "/opt/tslib-1.12/etc/pointercal", f"Unexpected TSLIB_CALIBFILE: {captured}"
    assert captured["QT_PLUGIN_PATH"] == "/opt/qt-4.8.6/plugins", f"Unexpected QT_PLUGIN_PATH: {captured}"
    assert not (sandbox / "software" / "temp").exists(), "temp folder should have been removed (RemoveFlag=true)"
    # Note: stock core.initVersion has `if err != nil && res < 0` when picking Secondary from Olds
    # (sorted ["1.0.0", "2.0.0"]), so "1.0.0" remains Secondary and "2.0.0" is removed as Old.
    assert not (sandbox / "software" / "2.0.0").exists(), "old version 2.0.0 should have been removed (RemoveFlag=true)"
    assert (sandbox / "software" / "1.0.0").exists(), "secondary version 1.0.0 should remain (exited before Duration)"
    assert (sandbox / "logs" / "ffstartup-arm.log").exists(), "log file was not created"

    print("  stock ffstartup.cfg + env.cfg end-to-end test OK:")
    print(f"    ARGS            = {captured['ARGS']}")
    print(f"    LIBRARY_DIR     = {captured['LIBRARY_DIR']}")
    print(f"    TSLIB_CALIBFILE = {captured['TSLIB_CALIBFILE']}")
    print(f"    QT_PLUGIN_PATH  = {captured['QT_PLUGIN_PATH']}")
    print("    RemoveFlag      = temp/ & old version removed, secondary preserved (exact stock behavior)")

    shutil.rmtree(sandbox)
    return True


def main():
    ensure_toolchain()
    build_binary()
    ok_cmp = compare_binaries()
    ok_run = verify_runtime()
    sys.exit(0 if (ok_cmp and ok_run) else 1)


if __name__ == "__main__":
    main()
