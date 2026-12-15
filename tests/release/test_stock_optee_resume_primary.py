"""Compare primary-resume source bytes/unwind and execute with modeled CP15 state."""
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
    # An empty prefix must not pass: shutil.which('gcc') would find
    # the host x86 binutils instead of skipping (cf. standby_twi gate).
    return bool(prefix) and all(shutil.which(prefix + t) for t in ('gcc', 'objcopy', 'readelf'))


def _find_cross():
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like the build scripts.

    Falls back to the primary checkout so linked worktrees (where
    vendor/toolchains is not linked) still run instead of silently
    skipping. Mirrors test_stock_optee_standby_twi._find_cross; a
    PATH-relative CROSS_COMPILE (e.g. ``arm-linux-gnueabi-``) is honoured
    via shutil.which, not only Path(...).is_file(). Honours $VAR/~ in
    CROSS_COMPILE like the sibling gates; an unexpanded literal never
    resolves and would silently skip.
    """
    rel = 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    if env and _has_binutils(env):
        return env
    candidates = [env,
                  str(ROOT / rel), str(ROOT / 'build/toolchains' / rel.removeprefix('vendor/toolchains/'))]
    # Primary checkout: walk up from ROOT looking for a sibling tree that
    # has the toolchain vendored (worktree .git file points at it).
    try:
        common = subprocess.check_output(
            ['git', '-C', str(ROOT), 'rev-parse', '--git-common-dir'],
            text=True, stderr=subprocess.DEVNULL, timeout=10).strip()
        if common:
            common_path = Path(common)
            if not common_path.is_absolute():
                common_path = ROOT / common_path
            primary = common_path.resolve().parent
        else:
            primary = None
    except (subprocess.CalledProcessError, subprocess.TimeoutExpired, OSError):
        primary = None
    if primary is not None:
        candidates.append(str(primary / rel))
        candidates.append(str(primary / 'build/toolchains'
                              / rel.removeprefix('vendor/toolchains/')))
    for cand in candidates:
        if cand and _has_binutils(cand):
            return cand
    return candidates[0] or candidates[1]


CROSS = _find_cross()
SOURCE = ROOT / 'vendor/optee/standby-host-src/resume-primary.S'


@unittest.skipUnless(_has_binutils(CROSS) and shutil.which('qemu-arm'),
                     'pinned Linaro 5.3.1 and qemu-arm required')
class PrimaryResumeTests(unittest.TestCase):
    def test_instructions_unwind_and_modeled_resume(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', SOURCE, '-o', out / 'resume.o'], check=True, timeout=60)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.generic_boot_resume_primary',
                            out / 'resume.o', out / 'resume.bin'], check=True, timeout=60)
            code = bytearray((out / 'resume.bin').read_bytes())
            self.assertEqual(len(code), 84)
            rel = subprocess.check_output([CROSS + 'readelf', '-rW', out / 'resume.o'], text=True, timeout=60)
            parts = rel.split('Relocation section', 2)
            self.assertGreater(len(parts), 1, f"no relocation section in readelf output:\n{rel}")
            body = parts[1]
            rows = re.findall(r'^([0-9a-f]{8})\s+\S+\s+(R_ARM_\S+)\s+\S+\s+(.+)$', body, re.MULTILINE)
            expected = [(6,'R_ARM_THM_CALL','thread_set_exceptions'),
                        (0xa,'R_ARM_THM_CALL','thread_init_per_cpu'), (0x10,'R_ARM_THM_CALL','init_sec_mon'),
                        (0x14,'R_ARM_THM_CALL','main_init_gic'), (0x36,'R_ARM_THM_CALL','trace_printf'),
                        (0x3a,'R_ARM_THM_CALL','standby_resume_hook_before_return'),
                        (0x44,'R_ARM_THM_JUMP24','standby_resume_hook_tail'),
                        (0x48,'R_ARM_ABS32','standby_ns_resume_entry'),
                        (0x4c,'R_ARM_ABS32','.rodata.generic_boot_resume_primary'),
                        (0x50,'R_ARM_ABS32','.rodata.generic_boot_resume_primary')]
            self.assertEqual([(int(o,16),k,n) for o,k,n in rows], expected)
            for offset, _, _ in expected:
                code[offset:offset + 4] = bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),
                             '306c859a8a45efc5a062c061eec6946c40ad6c1991df8b6667a97c2067e419cc')
            subprocess.run([CROSS + 'objcopy', '-O', 'binary',
                            '-j', '.ARM.exidx.text.generic_boot_resume_primary',
                            out / 'resume.o', out / 'unwind.bin'], check=True, timeout=60)
            self.assertEqual((out / 'unwind.bin').read_bytes()[4:8], bytes.fromhex('b0a80180'))
            for name in ('standby_resume_hook_before_return', 'standby_resume_hook_tail'):
                subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.' + name,
                                out / 'resume.o', out / (name + '.bin')], check=True, timeout=60)
                self.assertEqual((out / (name + '.bin')).read_bytes(), bytes.fromhex('7047'))
            subprocess.run([CROSS + 'gcc', '-static', '-O2', '-marm', '-march=armv7-a', '-Wall', '-Wextra',
                            ROOT / 'tests/release/stock_optee_resume_primary_guest.c', SOURCE,
                            '-o', out / 'guest'], check=True, timeout=60)
            subprocess.run(['qemu-arm', out / 'guest'], check=True, timeout=15)


if __name__ == '__main__':
    unittest.main()
