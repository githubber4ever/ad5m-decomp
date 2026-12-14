"""Compare wake handler/settings and exercise its complete IRQ domain with the real type reader."""
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / 'vendor/optee/standby-host-src'


def _primary_root():
    # Worktrees share toolchains via primary checkout (cf. tools/setup.sh PRIMARY_ROOT).
    try:
        common = subprocess.check_output(
            ['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10).strip()
    except (subprocess.CalledProcessError, FileNotFoundError,
            subprocess.TimeoutExpired, OSError):
        return None
    if not common:
        return None
    common_path = Path(common)
    if not common_path.is_absolute():
        common_path = ROOT / common_path
    primary = common_path.resolve().parent
    return primary if primary != ROOT else None


def _find_cross():
    """Pinned Linaro 5.3.1 prefix, honouring CROSS_COMPILE like sibling gates.

    Honours $VAR/~ and PATH-relative prefixes; falls back to
    vendor/toolchains/, build/toolchains/ (link-worktree-build layout),
    then the primary checkout, so the gate is not silently skipped in
    a worktree where vendor/toolchains/ was never fetched.
    """
    pinned = ('vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-'
              'gnueabi/bin/arm-linux-gnueabi-')
    env = os.path.expandvars(os.path.expanduser(os.environ.get('CROSS_COMPILE', '')))
    # PATH-relative CROSS_COMPILE (e.g. "arm-linux-gnueabi-") must win
    # verbatim; Path(prefix+'gcc').is_file() alone would miss it.
    if env and shutil.which(env + 'gcc'):
        return env
    candidates = [
        env,
        str(ROOT / pinned),
        str(ROOT / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'),
    ]
    primary = _primary_root()
    if primary:
        candidates.append(str(primary / pinned))
        candidates.append(str(primary / 'build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-'))
    for prefix in candidates:
        if prefix and (Path(prefix + 'gcc').is_file() or shutil.which(prefix + 'gcc')):
            return prefix
    return candidates[0] or candidates[1]


CROSS = _find_cross()

def _has_binutils():
    # Test also runs objcopy/readelf/nm; gcc alone is not sufficient
    # (partial toolchain install would otherwise fail instead of skip).
    return all(shutil.which(CROSS+t) for t in ('gcc', 'objcopy', 'readelf', 'nm'))

@unittest.skipUnless(_has_binutils() and shutil.which('qemu-arm'),
    'pinned Linaro 5.3.1 compiler+binutils (vendor/toolchains/) and qemu-arm required')
class AriscWakeTests(unittest.TestCase):
    def test_encodings_settings_and_irq_configuration(self):
        with tempfile.TemporaryDirectory() as folder:
            out=Path(folder)
            subprocess.run([CROSS+'gcc','-c',SOURCE/'arisc-wakeup.S','-o',out/'handler.o'],check=True,timeout=60)
            subprocess.run([CROSS+'objcopy','-O','binary','-j','.text.sunxi_arisc_handler',out/'handler.o',out/'handler.bin'],check=True,timeout=60)
            code=bytearray((out/'handler.bin').read_bytes());self.assertEqual(len(code),200)
            rel=subprocess.check_output([CROSS+'readelf','-rW',out/'handler.o'],text=True,timeout=60)
            rel_parts=rel.split("Relocation section '.rel.text.sunxi_arisc_handler'",1)
            self.assertEqual(len(rel_parts),2,'readelf output missing .rel.text.sunxi_arisc_handler section')
            body=rel_parts[1].split('Relocation section',1)[0]
            fields=[0x76,0xb8,0xbc,0xc0,0xc4]
            self.assertEqual([int(x,16) for x in re.findall(r'^([0-9a-f]{8})\s',body,re.M)],fields)
            for o in fields:code[o:o+4]=bytes(4)
            self.assertEqual(hashlib.sha256(code).hexdigest(),'8140624b6926a1f0dfef3d0f89184d58f241a38dd74860c8fbb11496d966db2f')
            subprocess.run([CROSS+'objcopy','-O','binary','-j','.ARM.exidx.text.sunxi_arisc_handler',out/'handler.o',out/'unwind'],check=True,timeout=60)
            self.assertEqual((out/'unwind').read_bytes()[4:8],bytes.fromhex('b0aa0180'))
            subprocess.run([CROSS+'gcc','-c','-Os','-fno-common','-fdata-sections',SOURCE/'standby-state.c','-o',out/'state.o'],check=True,timeout=60)
            subprocess.run([CROSS+'objcopy','-O','binary','-j','.data.standby_host_settings',out/'state.o',out/'settings.bin'],check=True,timeout=60)
            self.assertEqual((out/'settings.bin').read_bytes(),bytes.fromhex('01000000000000400001000000000000'))
            symbols=subprocess.check_output([CROSS+'nm','-S',out/'state.o'],text=True,timeout=60)
            self.assertRegex(symbols,r'00000000 00000080 B standby_host_request')
            subprocess.run([CROSS+'gcc','-static','-Os','-marm','-mcpu=cortex-a7','-Wall','-Wextra','-I'+str(SOURCE),
                            ROOT/'tests/release/stock_optee_arisc_wakeup_guest.c',SOURCE/'arisc-wakeup.S',
                            SOURCE/'standby-state.c',SOURCE/'type.S','-o',out/'guest'],check=True,timeout=60)
            subprocess.run(['qemu-arm',out/'guest'],check=True,timeout=15)

if __name__=='__main__':unittest.main()
