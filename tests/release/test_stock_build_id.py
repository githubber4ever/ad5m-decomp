"""Check the checksum model against the actual historical linker."""
import importlib.util
from io import BytesIO
import os
from pathlib import Path
import shutil
import subprocess
import struct
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
# A venv python may miss pyelftools while the system python3 provides it
# (e.g. /usr/lib/python3/dist-packages). Retry from well-known system
# site-packages so `make test-release` (venv pytest) runs this gate
# instead of silently skipping (cf. compare-stock-module.py).
if importlib.util.find_spec('elftools') is None:
    import sys as _sys
    for _candidate in (
            f'/usr/lib/python{_sys.version_info.major}.{_sys.version_info.minor}/dist-packages',
            f'/usr/lib/python{_sys.version_info.major}/dist-packages',
            f'/usr/local/lib/python{_sys.version_info.major}.{_sys.version_info.minor}/dist-packages',
            '/usr/lib/python3/dist-packages'):
        if _candidate not in _sys.path and Path(_candidate, 'elftools').is_dir():
            _sys.path.append(_candidate)
            break
SPEC = importlib.util.spec_from_file_location('build_id', ROOT / 'tools/build/calculate-stock-build-id.py')
MODEL = importlib.util.module_from_spec(SPEC)
try:
    SPEC.loader.exec_module(MODEL)
except ModuleNotFoundError as error:
    if error.name != 'elftools':
        raise
    MODEL = None
else:
    # Model imports cleanly without pyelftools (ELFFile=None sentinel) and
    # only raises when calculate() runs; gate on the sentinel so a missing
    # elftools skips instead of failing mid-test.
    if getattr(MODEL, 'ELFFile', None) is None:
        MODEL = None


def _has_toolchain(prefix):
    return bool(prefix) and all(shutil.which(prefix + tool) for tool in ('as', 'ld'))


def _find_cross():
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    # PATH-relative CROSS_COMPILE (e.g. "arm-linux-gnueabi-") must win
    # verbatim; Path(prefix+'as').is_file() alone would miss it and
    # silently fall through to the in-tree pinned path.
    if env and _has_toolchain(env):
        return env
    candidates = [env,
                  str(ROOT / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
                  str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-')]
    # In a git worktree vendor/toolchains lives untracked in the primary
    # checkout; resolve its parent via the shared git dir so this gate
    # runs instead of silently skipping (cf. standby_clock test).
    try:
        common = subprocess.check_output(['git', 'rev-parse', '--git-common-dir'],
                                         cwd=ROOT, text=True, stderr=subprocess.DEVNULL,
                                         timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        common = ''
    if common:
        # git-common-dir is relative to cwd (ROOT) in a worktree; resolve
        # against ROOT, not the process cwd, so a relocated checkout or a
        # pytest invocation from elsewhere still finds the pinned toolchain.
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = ROOT / common_path
        primary = common_path.resolve().parent
        candidates.append(str(primary / 'vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
        candidates.append(str(primary / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
    for prefix in candidates:
        if prefix and _has_toolchain(prefix):
            return prefix
    return candidates[0] or candidates[1]


CROSS = _find_cross()


@unittest.skipUnless(MODEL and _has_toolchain(CROSS), 'requires pyelftools and pinned toolchain (vendor/toolchains or build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi)')
class BuildIdTest(unittest.TestCase):
    def test_linker_digest_and_debug_mutation(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source, obj, output = (root / name for name in ('input.s', 'input.o', 'output.elf'))
            source.write_text('.syntax unified\n.arm\n.text\n.global _start\n_start: bx lr\n'
                              '.section .debug_str,"MS",%progbits,1\n.asciz "original-name"\n')
            subprocess.run([CROSS + 'as', '-o', obj, source], check=True, capture_output=True, timeout=30)
            subprocess.run([CROSS + 'ld', '--build-id=sha1', '-o', output, obj],
                           check=True, capture_output=True, timeout=30)
            data = output.read_bytes()
            report = MODEL.calculate(data, include_headers=True)
            self.assertTrue(report['matches'])
            header = report['headers']['elf']
            self.assertEqual(struct.unpack_from('<II', bytes.fromhex(header['hashed_bytes']), 28), (0, 0))
            self.assertEqual(header['fields']['e_phoff'], 0)
            self.assertEqual(header['fields']['e_shoff'], 0)
            elf = MODEL.ELFFile(BytesIO(data))
            self.assertGreater(elf['e_shoff'], 0)
            symbol_header = next(s for s in report['headers']['section'] if s['name'] == '.symtab')
            self.assertFalse(symbol_header['contents_hashed'])
            self.assertGreater(symbol_header['fields']['sh_size'], 0)
            self.assertEqual(symbol_header['fields']['sh_offset'], 0)
            section = elf.get_section_by_name('.debug_str')
            self.assertFalse(section['sh_flags'] & 2)  # Not loaded at runtime.
            changed = bytearray(data)
            changed[section['sh_offset']] ^= 1
            changed_report = MODEL.calculate(changed, include_headers=True)
            self.assertFalse(changed_report['matches'])
            self.assertEqual(changed_report['headers']['elf'], header)
            self.assertEqual([s['hashed_bytes'] for s in changed_report['headers']['section']],
                             [s['hashed_bytes'] for s in report['headers']['section']])
            self.assertEqual(output.read_bytes(), data)


if __name__ == '__main__':
    unittest.main()
