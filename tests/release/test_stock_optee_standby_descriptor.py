"""Verify the recovered descriptor selector's complete bytes and ARM behavior."""
import hashlib
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / 'vendor/optee/standby-src/descriptor.S'


def _has_binutils(prefix):
    # Test runs gcc/objcopy/readelf/nm; gcc alone is not sufficient
    # (a partial toolchain would fail mid-test instead of skipping).
    return bool(prefix) and all(shutil.which(prefix + t) for t in ('gcc', 'objcopy', 'readelf', 'nm'))


def _find_cross():
    import os
    # Honour $VAR/~ in STANDBY_CROSS/CROSS_COMPILE like cpu_control and
    # test_stock_kernel_build_id; a literal '~/...' or '$HOME/...' prefix
    # never resolves via shutil.which and would skip despite a valid gcc.
    env = os.path.expandvars(os.path.expanduser(
        os.environ.get('STANDBY_CROSS', os.environ.get('CROSS_COMPILE', ''))))
    # Explicit override wins when usable (incl. PATH-relative); a bogus
    # override must not silently skip when the pinned in-tree toolchain
    # is available. Mirrors test_stock_optee_standby_clock._find_cross.
    if env and _has_binutils(env):
        return env
    rels = [
        'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
        'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
        'build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
    ]
    candidates = [ROOT / rel for rel in rels]
    # In a git worktree vendor/toolchains lives untracked in the primary
    # checkout (see tools/setup.sh); resolve its parent via the shared
    # git dir so this gate runs instead of silently skipping. Mirrors
    # test_stock_optee_standby_clock._find_cross.
    try:
        common = subprocess.check_output(
            ['git', '-C', str(ROOT), 'rev-parse', '--git-common-dir'],
            text=True, stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, OSError, subprocess.TimeoutExpired):
        common = ''
    if common:
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = ROOT / common_path
        primary = common_path.resolve().parent
        candidates += [primary / rel for rel in rels]
    for cand in candidates:
        if Path(str(cand) + 'gcc').is_file():
            return str(cand)
    # No usable override or pinned toolchain: preserve env verbatim so
    # skipUnless can honour PATH-relative prefixes.
    return env or str(candidates[0])


CROSS = _find_cross()


@unittest.skipUnless(_has_binutils(CROSS) and shutil.which('qemu-arm'),
                     'pinned Linaro 5.3.1 and qemu-arm required')
class StandbyDescriptorTests(unittest.TestCase):
    def test_complete_body_and_selection_edges(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', '-marm', '-march=armv7-a', SOURCE,
                            '-o', out / 'descriptor.o'], check=True, timeout=30)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.standby_find_descriptor',
                            out / 'descriptor.o', out / 'descriptor.bin'], check=True, timeout=30)
            body = (out / 'descriptor.bin').read_bytes()
            self.assertEqual(len(body), 88)
            self.assertEqual(hashlib.sha256(body).hexdigest(),
                             'c2ccd9a776d6e8f8c467636e496ff1fd918cf46bcf6df6b78421151779e444ac')
            self.assertIn('There are no relocations', subprocess.check_output(
                [CROSS + 'readelf', '-rW', out / 'descriptor.o'], text=True, timeout=30))
            self.assertFalse(subprocess.check_output(
                [CROSS + 'nm', '-u', out / 'descriptor.o'], timeout=30).strip())
            (out / 'test.c').write_text(r'''
#include <stdint.h>
#include "pmic-data.h"
static const struct standby_pmic_entry entries[34];
static int check(uint32_t count, uint32_t flags, const struct standby_pmic_entry *expected) {
    struct standby_pmic_device descriptor = {0, 0, count, entries};
    return standby_find_descriptor(&descriptor, flags) != expected;
}
int main(void) {
    unsigned count, bit;
    for (count = 0; count <= 33; ++count) {
        if (check(count, 0, (const struct standby_pmic_entry *)0)) return 1;
        if (check(count, 1, entries)) return 2;
        for (bit = 1; bit < 32; ++bit) {
            unsigned flag = 1u << bit;
            const struct standby_pmic_entry *expected = bit <= count ? entries + bit : (const struct standby_pmic_entry *)0;
            if (check(count, flag, expected)) return 3;
            if (check(count, flag | 1, entries)) return 4;
        }
    }
    if (check(31, 0x80000088, entries + 3)) return 5;
    if (check(255, 0, (const struct standby_pmic_entry *)0)) return 6;
    /* ARM register shifts use the low byte of the shift count. */
    if (check(256, 0, (const struct standby_pmic_entry *)0)) return 7;
    return 0;
}
''')
            (out / 'entry.S').write_text(
                '.text\n.arm\n.global _start\n_start:\nbl main\nmov r7,#1\nsvc #0\n')
            subprocess.run([CROSS + 'gcc', '-nostdlib', '-static', '-marm', '-march=armv7-a',
                            '-O2', '-fno-builtin', '-I' + str(ROOT / 'vendor/optee/standby-src'),
                            '-Wl,-e,_start', out / 'test.c',
                            out / 'entry.S', out / 'descriptor.o', '-o', out / 'test'],
                           check=True, timeout=30)
            subprocess.run(['qemu-arm', out / 'test'], check=True, timeout=10)


if __name__ == '__main__':
    unittest.main()
