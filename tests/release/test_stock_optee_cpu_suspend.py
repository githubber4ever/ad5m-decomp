"""Compare the recovered suspend handshake and execute it against private banks."""

import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


def _has_binutils(prefix):
    # This gate runs gcc/objcopy/readelf; gcc alone is not sufficient
    # (a partial toolchain would fail mid-test instead of skipping,
    # cf. test_stock_optee_standby_clock).
    return bool(prefix) and all(shutil.which(prefix + t) for t in ('gcc', 'objcopy', 'readelf'))


def _find_cross():
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    # PATH-relative CROSS_COMPILE (e.g. "arm-linux-gnueabi-") must win
    # verbatim (canonical pattern in test_stock_optee_standby_clock.py);
    # Path(prefix+'gcc').is_file() alone would miss it and silently
    # fall through to the in-tree pinned path.
    if env and _has_binutils(env):
        return env
    candidates = [env,
                  str(ROOT / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
                  str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-')]
    # In a git worktree vendor/toolchains lives untracked in the primary
    # checkout; resolve its parent via the shared git dir so this gate
    # runs instead of silently skipping (cf. standby_clock test).
    try:
        common = subprocess.check_output(['git', 'rev-parse', '--git-common-dir'],
                                         cwd=ROOT, text=True, stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        common = ''
    if common:
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = ROOT / common_path
        primary = common_path.resolve().parent
        candidates.append(str(primary / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
        candidates.append(str(primary / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
    for prefix in candidates:
        if prefix and _has_binutils(prefix):
            return prefix
    return env or candidates[1]


CROSS = _find_cross()
SOURCE = ROOT / 'vendor/optee/standby-host-src/cpu-suspend.S'


@unittest.skipUnless(
    _has_binutils(CROSS) and shutil.which('qemu-arm'),
    'pinned Linaro 5.3.1 compiler+binutils and qemu-arm required',
)
class CpuSuspendTests(unittest.TestCase):
    def test_bytes_unwind_and_modeled_suspend(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', SOURCE, '-o', out / 'suspend.o'], check=True, timeout=30)
            rel = subprocess.check_output(
                [CROSS + 'readelf', '-rW', out / 'suspend.o'], text=True, timeout=30
            )
            fields = [0xe, 0x26, 0x38, 0x5c, 0x6c, 0x70, 0x74, 0x7a, 0xb0, 0xb4, 0xb8, 0xbc, 0xc8]
            text = rel.split("Relocation section '.rel.text.psci_cpu_suspend'", 1)[1].split(
                'Relocation section', 1
            )[0]
            self.assertEqual(
                [int(x, 16) for x in re.findall(r'^([0-9a-f]{8})\s', text, re.MULTILINE)],
                fields,
            )
            cases = [
                (
                    'psci_cpu_suspend',
                    204,
                    fields,
                    '3c687765788d7439e91490097caf306160d0c6b6de3c01dd051d14e92bc1037c',
                ),
                (
                    'standby_gic_cpuif_disable',
                    14,
                    [],
                    '547136a34ec863069ba9a8b9baf971fc23d5db0cb52c75cfae1f088add020d9e',
                ),
            ]
            for name, size, offsets, digest in cases:
                subprocess.run(
                    [CROSS + 'objcopy', '-O', 'binary', '-j', '.text.' + name,
                     out / 'suspend.o', out / (name + '.bin')],
                    check=True, timeout=30,
                )
                code = bytearray((out / (name + '.bin')).read_bytes())
                self.assertEqual(len(code), size)
                for offset in offsets:
                    code[offset:offset + 4] = bytes(4)
                self.assertEqual(hashlib.sha256(code).hexdigest(), digest)
            subprocess.run(
                [CROSS + 'objcopy', '-O', 'binary', '-j', '.ARM.exidx.text.psci_cpu_suspend',
                 out / 'suspend.o', out / 'unwind'],
                check=True, timeout=30,
            )
            self.assertEqual((out / 'unwind').read_bytes()[4:8], bytes.fromhex('b0ac0380'))
            subprocess.run(
                [CROSS + 'gcc', '-static', '-Os', '-marm', '-mcpu=cortex-a7', '-Wall', '-Wextra',
                 ROOT / 'tests/release/stock_optee_cpu_suspend_guest.c', SOURCE,
                 '-o', out / 'guest'],
                check=True, timeout=60,
            )
            subprocess.run(['qemu-arm', out / 'guest'], check=True, timeout=20)


if __name__ == '__main__':
    unittest.main()
