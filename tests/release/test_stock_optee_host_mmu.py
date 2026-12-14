"""Check recovered host helper bytes/relocations and execute the delay in user mode."""
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / 'vendor/optee/standby-host-src/mmu.S'


def _primary_root():
    # Worktrees share toolchains via primary checkout (cf. tools/setup.sh PRIMARY_ROOT).
    try:
        common = subprocess.check_output(
            ['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10).strip()
    except Exception:
        return None
    common_path = Path(common)
    if not common_path.is_absolute():
        common_path = ROOT / common_path
    primary = common_path.resolve().parent
    return primary if primary != ROOT else None


def _find_cross() -> str:
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like the build scripts.

    Falls back to a toolchain staged under build/toolchains/ (the
    link-worktree-build layout) so the test is not silently skipped on
    checkouts where vendor/toolchains/ was never fetched.
    A PATH-relative CROSS_COMPILE (e.g. ``arm-linux-gnueabi-``) is honoured
    via shutil.which, not only Path(...).is_file().
    """
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    if env and shutil.which(env + 'gcc'):
        return env
    candidates = [
        env,
        str(ROOT / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
        str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
    ]
    primary = _primary_root()
    if primary:
        candidates.append(str(primary / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
        candidates.append(str(primary / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
    for prefix in candidates:
        if prefix and (Path(prefix + 'gcc').is_file() or shutil.which(prefix + 'gcc')):
            return prefix
    return candidates[1]


CROSS = _find_cross()


def _has_binutils():
    # Test runs gcc/ld/objcopy/readelf/nm/objdump; gcc alone is not
    # sufficient (a partial toolchain install or gcc-only CROSS_COMPILE
    # would otherwise fail mid-test instead of skipping), cf. cpu_off.
    return all(shutil.which(CROSS + t)
               for t in ('gcc', 'ld', 'objcopy', 'readelf', 'nm', 'objdump'))


@unittest.skipUnless(_has_binutils() and shutil.which('qemu-arm'),
                     'pinned Linaro 5.3.1 compiler+binutils and qemu-arm required')
class HostMmuTests(unittest.TestCase):
    def test_instruction_bytes_calls_and_delay(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', SOURCE, '-o', out / 'mmu.o'], check=True, timeout=60)
            relocations = subprocess.check_output([CROSS + 'readelf', '-rW', out / 'mmu.o'], text=True, timeout=60)
            for offset, target in [(0x1c, 'standby_host_delay'), (0x28, 'standby_host_delay'),
                                   (0x36, 'dcache_op_all'), (0x5c, 'dcache_op_all'),
                                   (0xa6, 'standby_host_delay'), (0xc2, 'standby_host_disable_sctlr_bits')]:
                self.assertIn(target, next(line for line in relocations.splitlines()
                                           if line.startswith(f'{offset:08x} ')))
            self.assertEqual(relocations.count('R_ARM_THM_'), 6)
            self.assertEqual(subprocess.check_output([CROSS + 'nm', '-u', out / 'mmu.o'], text=True, timeout=60).strip(),
                             'U dcache_op_all')
            # Synthetic test addresses verify genuine internal relocations independently of stock layout.
            subprocess.run([CROSS + 'ld', '-Ttext=0x10000', '--defsym=dcache_op_all=0x20000',
                            '-e', 'standby_host_delay', out / 'mmu.o', '-o', out / 'mmu.elf'], check=True, timeout=60)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text',
                            out / 'mmu.elf', out / 'mmu.bin'], check=True, timeout=60)
            code = bytearray((out / 'mmu.bin').read_bytes())
            self.assertEqual(len(code), 198)
            assembly = subprocess.check_output([CROSS + 'objdump', '-d', out / 'mmu.elf'], text=True, timeout=60)
            self.assertEqual(assembly.count('blx\t20000 <dcache_op_all>'), 2)
            for offset in (0x36, 0x5c):
                code[offset:offset + 4] = bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),
                             '08d4f7b2ca2e8fdde087e2537b4583159d5b452dbb747b2302e9648ff311ebda')
            (out / 'test.c').write_text('''
#include <unistd.h>
extern unsigned standby_host_delay(unsigned);
void dcache_op_all(void) { _exit(99); } /* Test trap: privileged paths must not execute. */
int main(void) {
    unsigned values[] = {0, 1, 4, 5, 0xffffffff, 0xdeadbeef};
    unsigned i;
    for (i = 0; i < sizeof(values)/sizeof(values[0]); ++i)
        if (standby_host_delay(values[i]) != values[i]) return 1;
    return 0;
}
''')
            subprocess.run([CROSS + 'gcc', '-static', '-O2', out / 'test.c', out / 'mmu.o',
                            '-o', out / 'test'], check=True, timeout=60)
            subprocess.run(['qemu-arm', out / 'test'], check=True, timeout=10)


if __name__ == '__main__':
    unittest.main()
