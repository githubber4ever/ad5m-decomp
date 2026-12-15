"""Execute the source-built division runtime without a target libc."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


def _find_cross():
    env = os.path.expandvars(os.path.expanduser(os.environ.get(
        'BOOT0_RUNTIME_CROSS', os.environ.get('CROSS_COMPILE', ''))))
    # Explicit override wins when usable (incl. PATH-relative); a bogus
    # override must not silently skip when the pinned in-tree toolchain
    # is available. Mirrors test_stock_optee_standby_clock._find_cross.
    if env and shutil.which(env + 'gcc'):
        return env
    rels = [
        'vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
        'build/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
        'build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
        'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-',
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
    # No usable override or pinned toolchain: return the env override
    # verbatim if given (so skipUnless honours PATH-relative prefixes),
    # else the preferred in-tree prefix, so skipUnless skips instead of
    # silently using any PATH arm-linux-gnueabi-gcc (wrong version for
    # the 7.2.0 lib1funcs).
    return env or str(candidates[0])


CROSS = _find_cross()


@unittest.skipUnless(shutil.which(CROSS + 'gcc') and shutil.which('qemu-arm'),
                     'set BOOT0_RUNTIME_CROSS to Linaro 7.2.1; qemu-arm required')
class Boot0RuntimeTests(unittest.TestCase):
    def test_signed_unsigned_and_divide_by_zero_handler(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            objects = []
            for unit in ('udivsi3', 'divsi3', 'dvmd_lnx'):
                obj = out / (unit + '.o')
                subprocess.run([CROSS + 'gcc', '-c', '-g', '-O2', '-fPIC', '-DL_' + unit,
                                ROOT / 'vendor/runtime/gcc-7.2.0-arm/lib1funcs.S', '-o', obj],
                               check=True, timeout=30)
                objects.append(obj)
            source = out / 'test.c'
            source.write_text(r'''
extern unsigned __udivsi3(unsigned, unsigned);
extern int __divsi3(int, int);
extern int __aeabi_idiv0(int);
static volatile int raised;
int raise(int signal) { raised = signal; return 0; }
int main(void) {
    static const unsigned u[][3] = {
        {0, 1, 0}, {1, 2, 0}, {7, 3, 2}, {0xffffffffu, 1, 0xffffffffu},
        {0xffffffffu, 0x80000000u, 1}, {0x80000000u, 3, 715827882u}
    };
    static const int s[][3] = {
        {7, 3, 2}, {-7, 3, -2}, {7, -3, -2}, {-7, -3, 2},
        {(-2147483647-1), 1, (-2147483647-1)}, {2147483647, -2, -1073741823}
    };
    unsigned i;
    for (i = 0; i < sizeof(u)/sizeof(u[0]); ++i)
        if (__udivsi3(u[i][0], u[i][1]) != u[i][2]) return 1;
    for (i = 0; i < sizeof(s)/sizeof(s[0]); ++i)
        if (__divsi3(s[i][0], s[i][1]) != s[i][2]) return 2;
    __aeabi_idiv0(0);
    return raised != 8;
}
''')
            (out / 'entry.S').write_text(
                '.text\n.arm\n.global _start\n_start:\nbl main\nmov r7,#1\nsvc #0\n')
            binary = out / 'test'
            subprocess.run([CROSS + 'gcc', '-nostdlib', '-static', '-marm', '-O2',
                            '-Wl,-e,_start', source, out / 'entry.S', *objects,
                            '-o', binary],
                           check=True, timeout=30)
            subprocess.run(['qemu-arm', binary], check=True, timeout=10)


if __name__ == '__main__':
    unittest.main()
