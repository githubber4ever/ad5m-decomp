"""Check recovered caller encodings and execute parameter transfer with test services."""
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
    # (a partial toolchain would fail mid-test instead of skipping).
    # Empty prefix must not pass: shutil.which('gcc') would find host x86
    # tools and fail mid-test instead of skipping.
    return bool(prefix) and all(shutil.which(prefix + t) for t in ('gcc', 'objcopy', 'readelf'))


def _find_cross() -> str:
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like the build scripts.

    Falls back to a toolchain staged under build/toolchains/ (the
    link-worktree-build layout) so the test is not silently skipped on
    checkouts where vendor/toolchains/ was never fetched.
    A PATH-relative CROSS_COMPILE (e.g. ``arm-linux-gnueabi-``) is honoured
    via shutil.which, not only Path(...).is_file().
    """
    candidates = [
        os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', ''))),
        str(ROOT / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
        str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
    ]
    try:
        common = subprocess.check_output(
            ['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        common = ''
    if common:
        # git-common-dir is relative to cwd (ROOT) in a worktree; resolve
        # against ROOT, not the process cwd (cf. test_stock_optee_standby_clock).
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = ROOT / common_path
        primary = common_path.resolve().parent
        candidates.append(str(primary / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
        candidates.append(str(primary / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
    for prefix in candidates:
        if prefix and _has_binutils(prefix):
            return prefix
    return candidates[1]


CROSS = _find_cross()
SOURCE = ROOT / 'vendor/optee/standby-host-src/suspend.S'


@unittest.skipUnless(_has_binutils(CROSS) and shutil.which('qemu-arm'),
                     'pinned Linaro 5.3.1 and qemu-arm required')
class HostSuspendTests(unittest.TestCase):
    def test_source_bytes_relocations_and_parameter_transfer(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', SOURCE, '-o', out / 'suspend.o'], check=True, timeout=30)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.standby_host_suspend',
                            out / 'suspend.o', out / 'suspend.bin'], check=True, timeout=30)
            code = bytearray((out / 'suspend.bin').read_bytes())
            self.assertEqual(len(code), 532)
            relocations = subprocess.check_output([CROSS + 'readelf', '-rW', out / 'suspend.o'], text=True, timeout=30)
            rows = re.findall(r'^([0-9a-f]{8})\s+\S+\s+(R_ARM_\S+)\s+\S+\s+(.+)$',
                              relocations, re.MULTILINE)
            calls = [int(offset, 16) for offset, kind, _ in rows if kind == 'R_ARM_THM_CALL']
            pointers = [int(offset, 16) for offset, kind, _ in rows if kind == 'R_ARM_ABS32']
            self.assertEqual(calls, [0x2,0x12,0x36,0xa6,0xb8,0xce,0xe4,0xfa,0x110,
                                     0x126,0x13c,0x152,0x168,0x184,0x196,0x19e,0x1a2,0x1b2])
            self.assertEqual(pointers, [0x1bc,0x1c0,0x1c4,0x1c8,0x1cc,0x1d4,
                                       *range(0x1d8,0x20c,4),0x210])
            self.assertEqual(len(rows), 38)
            for offset, _, _ in rows:
                start = int(offset, 16)
                code[start:start + 4] = bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),
                             'f1578c88d781ac9d9bf3787bd268507c6de0d76ea93a7956fec52e7415b8e296')
            subprocess.run([CROSS + 'gcc', '-static', '-O2', '-mthumb', '-march=armv7-a',
                            '-fno-builtin', '-Wall', '-Wextra', '-Wl,-Ttext-segment=0x400000',
                            ROOT / 'tests/release/stock_optee_host_suspend_guest.c',
                            ROOT / 'tests/release/stock_optee_host_suspend_fixture.S', SOURCE,
                            ROOT / 'vendor/optee/standby-host-src/type.S',
                            '-o', out / 'guest'], check=True, timeout=60)
            subprocess.run(['qemu-arm', out / 'guest'], check=True, timeout=15)


if __name__ == '__main__':
    unittest.main()
