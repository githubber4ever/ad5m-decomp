#!/usr/bin/env python3
"""Protect existing kernel outputs and references from reconstruction builds."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/build/build-bsp-kernel-stock.sh'
# Tests must always pass OUT explicitly: the script defaults OUT under the
# repo when unset, so omitting it would write into the working tree.


class StockKernelTest(unittest.TestCase):
    def test_existing_output_is_preserved_before_any_build(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / 'output'
            output.mkdir()
            reference = output / 'Image.stock'
            reference.write_bytes(b'original kernel reference')
            result = subprocess.run(
                ['bash', str(SCRIPT), *([str(reference)] * 4)],
                env={**os.environ, 'OUT': str(output), 'STOCK_REF': str(reference)},
                capture_output=True, text=True, timeout=30)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('Output directory must be new', result.stderr)
            self.assertEqual(reference.read_bytes(), b'original kernel reference')
            self.assertEqual(list(output.iterdir()), [reference])

    def test_dangling_symlink_output_is_rejected_before_any_build(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / 'output'
            output.mkdir()
            reference = output / 'Image.stock'
            reference.write_bytes(b'original kernel reference')
            dangling = Path(tmp) / 'dangling-output'
            dangling.symlink_to(Path(tmp) / 'missing-target')
            result = subprocess.run(
                ['bash', str(SCRIPT), *([str(reference)] * 4)],
                env={**os.environ, 'OUT': str(dangling), 'STOCK_REF': str(reference)},
                capture_output=True, text=True, timeout=30)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('Output directory must be new', result.stderr)
            self.assertTrue(dangling.is_symlink())
            self.assertFalse((Path(tmp) / 'missing-target').exists())
            self.assertEqual(reference.read_bytes(), b'original kernel reference')


if __name__ == '__main__':
    unittest.main()
