"""Compare resume instructions and verify ARM/Thumb symbolic call linkage."""
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
_PINNED = ('vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi'
           '/bin/arm-linux-gnueabi-')


def _find_cross():
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like the build scripts.

    Mirrors test_stock_optee_standby_clock._find_cross: a PATH-relative
    CROSS_COMPILE (e.g. ``arm-linux-gnueabi-``) wins verbatim via
    shutil.which, in-tree/build pinned paths are fallbacks, and in a
    git worktree the primary checkout (which vendors the toolchain
    untracked) is resolved via the shared git dir against ROOT, not
    the process cwd.
    """
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    if env and shutil.which(env + 'gcc'):
        return env
    candidates = [env, str(ROOT / _PINNED),
                  str(ROOT / 'build/toolchains' / _PINNED.removeprefix('vendor/toolchains/'))]
    try:
        common = subprocess.check_output(
            ['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        common = ''
    if common:
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = ROOT / common_path
        primary = common_path.resolve().parent
        candidates.append(str(primary / _PINNED))
        candidates.append(str(primary / 'build/toolchains'
                              / _PINNED.removeprefix('vendor/toolchains/')))
    for prefix in candidates:
        if prefix and Path(prefix + 'gcc').is_file():
            return prefix
    return candidates[0] or candidates[1]


CROSS = _find_cross()
SOURCE = ROOT / 'vendor/optee/standby-host-src/resume.S'


def _has_binutils():
    # Tests also run objcopy/readelf/nm/ld/objdump; gcc alone is not
    # sufficient (partial toolchain install would fail instead of skip).
    return all(shutil.which(CROSS + tool) for tool in ('gcc', 'objcopy', 'readelf', 'nm', 'ld', 'objdump'))


class EnvTailTests(unittest.TestCase):
    # Pure-Python verify (no cross toolchain): must not be skipped with
    # HostResumeTests when Linaro binutils are unavailable.
    def test_env_tail_default_rejects_nonzero(self):
        # _verify_env default must use stock 1 MiB partition size; omitting
        # partition_size must not silently skip the non-zero-tail check.
        import importlib.util
        import struct as _struct
        import zlib

        spec = importlib.util.spec_from_file_location(
            'stock_disk_image_env', ROOT / 'tools/build/build-stock-disk-image.py')
        assert spec is not None and spec.loader is not None
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'env.img'
            slot = bytearray(mod.ENV_REDUND_SLOT_SIZE)
            slot[4] = 1
            _struct.pack_into('<I', slot, 0, zlib.crc32(bytes(slot[5:])) & 0xFFFFFFFF)
            tail_size = 1024 * 1024 - mod.ENV_REDUND_SLOT_SIZE
            path.write_bytes(bytes(slot) + b'\xff' + bytes(tail_size - 1))
            with path.open('rb') as fh:
                with self.assertRaises(ValueError):
                    mod._verify_env(fh, 0, 'env')
            # Unknown label without explicit size must fail loud.
            with path.open('rb') as fh:
                with self.assertRaises(ValueError):
                    mod._verify_env(fh, 0, 'env-typo')

    def test_env_tail_zero_passes_and_short_explicit_size_rejects(self):
        import importlib.util
        import struct as _struct
        import zlib

        spec = importlib.util.spec_from_file_location(
            'stock_disk_image_env2', ROOT / 'tools/build/build-stock-disk-image.py')
        assert spec is not None and spec.loader is not None
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'env.img'
            slot = bytearray(mod.ENV_REDUND_SLOT_SIZE)
            slot[4] = 1
            _struct.pack_into('<I', slot, 0, zlib.crc32(bytes(slot[5:])) & 0xFFFFFFFF)
            tail_size = 1024 * 1024 - mod.ENV_REDUND_SLOT_SIZE
            path.write_bytes(bytes(slot) + bytes(tail_size))
            with path.open('rb') as fh:
                result = mod._verify_env(fh, 0, 'env')
            self.assertTrue(result['valid'])
            self.assertEqual(result['flags'], 1)
            # Explicit size smaller than one redundant slot must fail loud,
            # not underflow into a skipped tail check.
            with path.open('rb') as fh:
                with self.assertRaises(ValueError):
                    mod._verify_env(fh, 0, 'env', mod.ENV_REDUND_SLOT_SIZE - 1)


@unittest.skipUnless(_has_binutils(), 'pinned Linaro 5.3.1 compiler+binutils required')
class HostResumeTests(unittest.TestCase):
    def test_late_reset_hook_bytes_and_dependencies(self):
        source = ROOT / 'vendor/optee/standby-host-src/reset-late.S'
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', source, '-o', out / 'late.o'], check=True, timeout=30)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.plat_cpu_reset_late',
                            out / 'late.o', out / 'late.bin'], check=True, timeout=30)
            code = bytearray((out / 'late.bin').read_bytes())
            self.assertEqual(len(code), 232)
            relocations = subprocess.check_output([CROSS + 'readelf', '-rW', out / 'late.o'], text=True, timeout=30)
            self.assertIn('Relocation section', relocations)
            relocations = relocations.split('Relocation section', 2)[1]
            self.assertEqual(relocations.count('R_ARM_'), 9)
            expected = [(2, 'thread_get_exceptions'), (0x12, '_assert_log'), (0x16, '_assert_break'),
                        (0x1a, '__get_core_pos'), (0x7c, 'udelay'),
                        (0xa4, '.rodata.plat_cpu_reset_late'), (0xa8, '.rodata.plat_cpu_reset_late'),
                        (0xac, '.rodata.plat_cpu_reset_late'), (0xb0, 'standby_counter_frequency')]
            for offset, target in expected:
                row = next(line for line in relocations.splitlines() if line.startswith(f'{offset:08x} '))
                self.assertIn(target, row)
                code[offset:offset + 4] = bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),
                             '9f4c9d95aeaf0080d30b0d187b5f4cc664bec76752456c68e62d545e077c11c5')
            subprocess.run([CROSS + 'objcopy', '-O', 'binary',
                            '-j', '.ARM.exidx.text.plat_cpu_reset_late',
                            out / 'late.o', out / 'unwind.bin'], check=True, timeout=30)
            self.assertEqual((out / 'unwind.bin').read_bytes()[4:8], bytes.fromhex('b0b0a880'))
            symbols = subprocess.check_output([CROSS + 'nm', '-S', out / 'late.o'], text=True, timeout=30)
            self.assertRegex(symbols, r'00000000 00000004 B standby_counter_frequency')

    def test_instruction_bytes_and_interworking(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run([CROSS + 'gcc', '-c', SOURCE, '-o', out / 'resume.o'], check=True, timeout=30)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.standby_host_resume',
                            out / 'resume.o', out / 'resume.bin'], check=True, timeout=30)
            code = bytearray((out / 'resume.bin').read_bytes())
            self.assertEqual(len(code), 156)
            relocations = subprocess.check_output([CROSS + 'readelf', '-rW', out / 'resume.o'], text=True, timeout=30)
            self.assertIn("'.rel.text.standby_host_resume'", relocations)
            self.assertIn('R_ARM_JUMP24', relocations.split("'.rel.text.standby_host_resume'", 1)[0])
            body = relocations.split("'.rel.text.standby_host_resume'", 1)[1]
            rows = re.findall(r'^([0-9a-f]{8})\s+\S+\s+(R_ARM_\S+)\s+\S+\s+(.+)$', body, re.MULTILINE)
            expected = [(0,'R_ARM_CALL','plat_cpu_reset_early'), (0x2c,'R_ARM_CALL','__get_core_pos'),
                        (0x34,'R_ARM_JUMP24','unhandled_cpu'), (0x50,'R_ARM_CALL','plat_cpu_reset_late'),
                        (0x54,'R_ARM_CALL','console_init'), (0x5c,'R_ARM_CALL','dcache_op_level1'),
                        (0x60,'R_ARM_CALL','core_init_mmu_regs'), (0x64,'R_ARM_CALL','cpu_mmu_enable'),
                        (0x68,'R_ARM_CALL','cpu_mmu_enable_icache'), (0x6c,'R_ARM_CALL','cpu_mmu_enable_dcache'),
                        (0x70,'R_ARM_CALL','generic_boot_resume_primary'),
                        (0x90,'R_ARM_ABS32','reset_vect_table'), (0x94,'R_ARM_ABS32','stack_tmp_stride'),
                        (0x98,'R_ARM_ABS32','stack_tmp_export')]
            self.assertEqual([(int(o,16), k, n) for o,k,n in rows], expected)
            for offset, _, _ in expected:
                code[offset:offset + 4] = bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),
                             '2230668d7c920ac6d795b0b50fea8a4ffe6d9542aa92120db6a33c485a313545')
            thumb = {'plat_cpu_reset_late', 'console_init',
                     'core_init_mmu_regs', 'generic_boot_resume_primary'}
            # Link-only traps validate interworking without executing privileged reset code.
            fixture = ['.syntax unified', '.arch armv7-a', '.text']
            for _, kind, name in expected:
                if kind == 'R_ARM_ABS32':
                    fixture += ['.data', '.balign 4', '.global ' + name, name + ': .word 0']
                else:
                    fixture += ['.text', '.thumb' if name in thumb else '.arm', '.balign 4',
                                '.global ' + name, '.type ' + name + ',%function']
                    if name in thumb:
                        fixture += ['.thumb_func']
                    fixture += [name + ': udf #0']
            fixture += ['.section .note.GNU-stack,"",%progbits']
            (out / 'fixture.S').write_text('\n'.join(fixture) + '\n')
            subprocess.run([CROSS + 'gcc', '-c', out / 'fixture.S', '-o', out / 'fixture.o'], check=True, timeout=30)
            subprocess.run([CROSS + 'ld', '-Ttext=0x10000', '-e', 'standby_host_resume_entry',
                            out / 'resume.o', out / 'fixture.o', '-o', out / 'resume.elf'], check=True, timeout=30)
            self.assertFalse(subprocess.check_output([CROSS + 'nm', '-u', out / 'resume.elf'], timeout=30).strip())
            assembly = subprocess.check_output([CROSS + 'objdump', '-d', out / 'resume.elf'], text=True, timeout=30)
            for _, kind, name in expected:
                if kind == 'R_ARM_ABS32':
                    continue
                op = 'blx' if name in thumb else ('bge' if name == 'unhandled_cpu' else 'bl')
                self.assertRegex(assembly, rf'\b{op}\s+[0-9a-f]+ <{name}>')
            self.assertRegex(assembly, r'\bb\s+[0-9a-f]+ <standby_host_resume>')


if __name__ == '__main__':
    unittest.main()
