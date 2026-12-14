"""Compile the generated-payload wrapper and check its complete observed alignment tail."""
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
PATCH = ROOT / 'vendor/optee/stock-patches/0008-source-standby-wrapper.patch'


def _has_binutils(prefix):
    # This gate and build-stock-optee-standby.sh run
    # gcc/ld/nm/objcopy; the test itself also runs readelf. gcc alone
    # is not sufficient (a partial toolchain would fail mid-test
    # instead of skipping).
    return all(shutil.which(prefix + t) for t in ('gcc', 'ld', 'nm', 'objcopy', 'readelf'))


def _find_cross() -> str:
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like the build scripts.

    Falls back to build/toolchains/ (the link-worktree-build layout) and to
    the primary checkout in a git worktree (vendor/toolchains/ is untracked
    there, see tools/setup.sh PRIMARY_ROOT) so this gate runs instead of
    silently skipping on worktree checkouts.

    A PATH-relative CROSS_COMPILE (e.g. ``arm-linux-gnueabi-``) must survive
    verbatim so ``shutil.which`` in skipUnless can find it (mirrors
    test_stock_optee_standby_memory._find_cross); ``Path(prefix + 'gcc')``
    would miss it and silently skip despite a working PATH toolchain.
    """
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    if env and _has_binutils(env):
        return env
    toolchain = 'gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'
    candidates = [
        env,
        str(ROOT / 'vendor/toolchains' / toolchain),
        str(ROOT / 'build/toolchains' / toolchain),
    ]
    try:
        common = subprocess.check_output(['git', 'rev-parse', '--git-common-dir'],
                                         cwd=ROOT, text=True, stderr=subprocess.DEVNULL,
                                         timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, OSError,
            subprocess.TimeoutExpired):
        common = ''
    if common:
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = ROOT / common_path
        primary = common_path.resolve().parent
        candidates.append(str(primary / 'vendor/toolchains' / toolchain))
        candidates.append(str(primary / 'build/toolchains' / toolchain))
    for prefix in candidates:
        if prefix and _has_binutils(prefix):
            return prefix
    return candidates[0] or candidates[1]


CROSS = _find_cross()


@unittest.skipUnless(_has_binutils(CROSS) and shutil.which('patch'),
                     'pinned Linaro 5.3.1 and patch required')
class StandbyWrapperTests(unittest.TestCase):
    def test_source_payload_nop_zero_alignment_and_symbols(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder)
            subprocess.run(
                [ROOT / 'tools/build/build-stock-optee-standby.sh', out / 'payload'],
                check=True, capture_output=True, text=True, timeout=60,
                env=dict(os.environ, CROSS_COMPILE=CROSS))
            patch = PATCH.read_text()
            marker = '+++ b/core/arch/arm/plat-sun8iw20p1/standby_blob.S\n'
            self.assertIn(marker, patch)
            text = patch.split(marker, 1)[1]
            # Bound to this file's diff: stop at the next file header so a
            # later diff in the patch cannot leak into the generated asm.
            lines = []
            for line in text.splitlines():
                if line.startswith('--- ') or line.startswith('diff --git '):
                    break
                if line.startswith('+') and not line.startswith('+++'):
                    lines.append(line[1:])
            assembly = '\n'.join(lines) + '\n'
            (out / 'wrapper.S').write_text(assembly)
            subprocess.run([CROSS + 'gcc', '-c', '-marm', '-march=armv7-a',
                            '-DSUNXI_STANDBY_BINARY="' + str(out / 'payload/standby.bin') + '"',
                            out / 'wrapper.S', '-o', out / 'wrapper.o'], check=True, timeout=60)
            subprocess.run([CROSS + 'objcopy', '-O', 'binary', '-j', '.text.sunxi_standby_wrapper',
                            out / 'wrapper.o', out / 'wrapper.bin'], check=True, timeout=60)
            payload = (out / 'payload/standby.bin').read_bytes()
            wrapper = (out / 'wrapper.bin').read_bytes()
            self.assertEqual(len(payload), 8400)
            # Payload must be byte-identical to stock: standby_dram_state[110]
            # (440 B) places clock aux at 0x2228c, TWI state at 0x22290 and
            # __bss_end at 0x2229c exactly as stock. A [106] declaration would
            # shift all three by 16 bytes and change the hash below.
            self.assertEqual(hashlib.sha256(payload).hexdigest(),
                             '4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca')
            self.assertEqual(len(wrapper), 16384)
            self.assertEqual(wrapper[:len(payload)], payload)
            self.assertEqual(hashlib.sha256(wrapper[len(payload):]).hexdigest(),
                             'c01be9b660290524d2451112765a6c4e286271edc408913ed780d5cec9ac3ddc')
            symbols = subprocess.check_output([CROSS + 'nm', '-n', out / 'wrapper.o'], text=True, timeout=60)
            for address, name in [('00000000', 'sunxi_standby_wrapper_start'),
                                  ('000020d0', 'sunxi_standby_payload_end'),
                                  ('00004000', 'sunxi_standby_wrapper_end')]:
                line = next((entry for entry in symbols.splitlines()
                             if entry.endswith(' ' + name)), None)
                self.assertIsNotNone(line, f'missing symbol {name}')
                self.assertIn(address, line)
            self.assertFalse(
                subprocess.check_output([CROSS + 'nm', '-u', out / 'wrapper.o'], timeout=60).strip())
            self.assertIn('There are no relocations', subprocess.check_output(
                [CROSS + 'readelf', '-rW', out / 'wrapper.o'], text=True, timeout=60))


if __name__ == '__main__':
    unittest.main()
