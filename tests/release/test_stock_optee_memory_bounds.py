"""Compare runtime memory checks and execute the actual compiled core function."""
import hashlib
import os
import re
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
try:
    from elftools.elf.elffile import ELFFile
except ModuleNotFoundError as _elf_error:
    if _elf_error.name != 'elftools':
        raise
    # A venv python may miss pyelftools while the system python3 provides it
    # (e.g. /usr/lib/python3/dist-packages). Retry from well-known system
    # site-packages so `make test-release` (venv pytest) runs this gate
    # instead of silently skipping (cf. test_stock_build_id.py).
    import importlib.util as _ilu
    import sys as _sys
    import sysconfig as _sysconfig
    if _ilu.find_spec('elftools') is None:
        for _candidate in (
                '/usr/lib/python3/dist-packages',
                f'/usr/lib/python{_sys.version_info.major}.{_sys.version_info.minor}/dist-packages',
                f'/usr/lib/python{_sys.version_info.major}/dist-packages',
                f'/usr/local/lib/python{_sys.version_info.major}.{_sys.version_info.minor}/dist-packages',
                *_sysconfig.get_paths().values()):
            if _candidate not in _sys.path and Path(_candidate, 'elftools').is_dir():
                _sys.path.append(_candidate)
                break
    try:
        from elftools.elf.elffile import ELFFile
    except ModuleNotFoundError as _retry_error:
        if _retry_error.name != 'elftools':
            raise
        ELFFile = None  # type: ignore[assignment]

ROOT = Path(__file__).resolve().parents[2]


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


_PRIMARY = _primary_root()
CROSS = _find_cross()
# Worktrees share recorded builds via primary checkout (cf. tools/link-worktree-build.py);
# fall back to primary build/ only when it holds every artifact the gate
# needs. Previously core_mmu.o alone selected primary/build, so a primary
# with that object but no tee_misc.o/stock reference false-skipped the
# gate even when the local build/ artifacts were complete.
def _has_memory_bounds_artifacts(build_root: Path) -> bool:
    base = build_root / 'stock-optee-memory-bounds/source-a/build'
    return ((base / 'core/arch/arm/mm/core_mmu.o').is_file()
            and (base / 'core/kernel/tee_misc.o').is_file()
            and (build_root / 'stock-toc-reconstruction/optee.reference.bin').is_file())


_BUILD_ROOT = (_PRIMARY / 'build') if _PRIMARY and _has_memory_bounds_artifacts(
    _PRIMARY / 'build') else ROOT / 'build'
BUILD = _BUILD_ROOT / 'stock-optee-memory-bounds/source-a'
STOCK = _BUILD_ROOT / 'stock-toc-reconstruction/optee.reference.bin'


@unittest.skipUnless(ELFFile is not None
                     and (BUILD / 'build/core/arch/arm/mm/core_mmu.o').exists()
                     and (Path(CROSS + 'gcc').is_file() or shutil.which(CROSS + 'gcc'))
                     and (BUILD / 'build/core/kernel/tee_misc.o').exists()
                     and (ROOT / 'tests/release/stock_optee_memory_bounds_guest.c').exists()
                     and STOCK.exists() and shutil.which('qemu-arm'),
                     'pyelftools, cross gcc, recorded memory-bounds source build, stock and QEMU required')
class MemoryBoundsTests(unittest.TestCase):
    def test_full_section_and_production_runtime(self):
        with (BUILD / 'build/core/arch/arm/mm/core_mmu.o').open('rb') as stream:
            elf = ELFFile(stream)
            section = elf.get_section_by_name('.text.core_pbuf_is')
            self.assertIsNotNone(section, 'core_mmu.o lacks .text.core_pbuf_is')
            source = bytearray(section.data())
            self.assertEqual(len(source), 228)
            stock_bytes = STOCK.read_bytes()
            self.assertGreaterEqual(len(stock_bytes), 0xd5b0,
                                    'stock optee.reference.bin truncated before 0xd5b0')
            stock = bytearray(stock_bytes[0xd4cc:0xd5b0])
            self.assertEqual(len(stock), 228)
            rel_section = elf.get_section_by_name('.rel' + section.name)
            self.assertIsNotNone(rel_section, 'core_mmu.o lacks relocations for core_pbuf_is')
            rels = list(rel_section.iter_relocations())
            self.assertEqual(sorted(r['r_offset'] for r in rels),
                             [32,38,72,120,126,142,178,188,192,196,200,208,212,216,220,224])
            for rel in rels:
                self.assertIn(rel['r_info_type'], (2,10,30))
                off = rel['r_offset']
                source[off:off+4] = bytes(4)
                stock[off:off+4] = bytes(4)
            self.assertEqual(source, stock)
            self.assertEqual(hashlib.sha256(source).hexdigest(), '131bc81eb3e71dabb3dfae46fdb79f94ee22188fba08807a4fde538a6fadc45d')
        header = (BUILD / 'source-tree/core/arch/arm/include/mm/core_memprot.h').read_text()
        enum_match = re.search(r'enum buf_is_attr\s*\{[^}]+\};', header)
        self.assertIsNotNone(enum_match, 'core_memprot.h lacks enum buf_is_attr')
        enum = enum_match.group()
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            (out / 'memory-bounds-attributes.h').write_text(enum + '\n')
            subprocess.run([CROSS+'gcc','-static','-Os','-ffunction-sections','-fdata-sections',
                            '-Wl,--gc-sections','-Wall','-Wextra','-I'+folder,
                            ROOT/'tests/release/stock_optee_memory_bounds_guest.c',
                            BUILD/'build/core/arch/arm/mm/core_mmu.o',
                            BUILD/'build/core/kernel/tee_misc.o','-o',out/'guest'], check=True, timeout=60)
            subprocess.run(['qemu-arm',out/'guest'],check=True,timeout=15)


if __name__ == '__main__':
    unittest.main()
