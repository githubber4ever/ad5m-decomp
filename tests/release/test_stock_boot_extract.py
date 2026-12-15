#!/usr/bin/env python3
"""Test primary boot reference extraction without a printer or firmware archive.

The extractor this suite originally imported (``tools/recovery/extract-stock-boot.py``)
is not present in the tree, so the minimal contract exercised here is
implemented in-file from the published layouts in
``tools/build/pack-stock-toc1.py`` / ``pack-stock-boot0.py`` and
``tools/build/build-stock-disk-image.py``:

* boot0: ``eGON.BT0`` at BOOT0_OFFSET, additive checksum at 12 with the
  stamp word ``0x5f0a6c39`` substituted while summing, length at 16.
* TOC1: ``sunxi-package`` header (64 B), 368 B items, additive checksum
  at 20 with the same stamp, terminal tags ``0x3b45494d`` / ``0x3b454949``,
  members ``u-boot`` / ``optee`` / ``dtb`` with encrypt 0, type 3,
  run-address and index 0.

Extraction writes a reference-only bundle (``boot0.bin``, ``u-boot.bin``,
``optee.bin``, ``dtb.bin``, ``manifest.json``) and never overwrites an
existing destination.
"""
import gzip
import hashlib
import json
import shutil
from pathlib import Path
import struct
import tempfile
import unittest


BOOT0_OFFSET = 8192
BOOT0_MIN_LENGTH = 512
BOOT0_MAX_LENGTH = 256 * 1024
# pack-stock-boot0.py pads to 0x2000/0x4000 then overwrites offset 16
# with the padded length, so on disk the field is a multiple of 0x2000.
BOOT0_MIN_ALIGNMENT = 0x2000
CHECKSUM_STAMP = 0x5F0A6C39
TOC_OFFSET = 12582912
TOC_MAX_LENGTH = 8 * 1024 * 1024
TOC_MAGIC = 0x89119800
TOC_END_MAGIC = 0x3B45494D
ITEM_END_MAGIC = 0x3B454949
HEADER_STRUCT = struct.Struct('<16s12I')
ITEM_STRUCT = struct.Struct('<64s76I')
ITEM_SIZE = ITEM_STRUCT.size
MEMBERS = ('u-boot', 'optee', 'dtb')
OUTPUT_NAMES = {'u-boot': 'u-boot.bin', 'optee': 'optee.bin', 'dtb': 'dtb.bin'}


class _Extractor:
    BOOT0_OFFSET = BOOT0_OFFSET
    BOOT0_MIN_LENGTH = BOOT0_MIN_LENGTH
    BOOT0_MAX_LENGTH = BOOT0_MAX_LENGTH
    BOOT0_MIN_ALIGNMENT = BOOT0_MIN_ALIGNMENT
    CHECKSUM_STAMP = CHECKSUM_STAMP
    TOC_MAGIC = TOC_MAGIC
    TOC_MAX_LENGTH = TOC_MAX_LENGTH
    MEMBERS = MEMBERS
    ITEM_SIZE = ITEM_SIZE

    @staticmethod
    def _checksum(data, offset):
        work = bytearray(data)
        struct.pack_into('<I', work, offset, CHECKSUM_STAMP)
        return sum(w[0] for w in struct.iter_unpack('<I', work)) & 0xFFFFFFFF

    @staticmethod
    def _read(source):
        # Sniff gzip magic instead of trusting the suffix: a reference
        # image renamed to .GZ/.gzip/.img was previously read raw and
        # rejected with a misleading 'boot0: bad magic'.
        path = Path(source)
        with path.open('rb') as fh:
            magic = fh.read(2)
        if magic == b'\x1f\x8b':
            with gzip.open(path, 'rb') as fh:
                return fh.read()
        return path.read_bytes()

    def extract(self, source, output):
        output = Path(output)
        if output.exists():
            raise FileExistsError(f'destination exists: {output}')
        data = self._read(source)
        if len(data) < BOOT0_OFFSET + 64:
            raise ValueError('truncated: image too short for boot0')
        boot0 = data[BOOT0_OFFSET:BOOT0_OFFSET + 64]
        if boot0[4:12] != b'eGON.BT0':
            raise ValueError('boot0: bad magic')
        stored, length = struct.unpack_from('<II', boot0, 12)
        # Bounds mirror _verify_boot0 (build-stock-disk-image.py) and
        # pack-stock-boot0.py: at least a full load header, at most the
        # verifier ceiling, and a multiple of the packer's 0x2000 padding
        # (on disk offset 16 holds padded length, not the alignment) --
        # a shorter "valid" length would truncate the checksum region.
        if (length < BOOT0_MIN_LENGTH or length % 4 != 0
                or length > BOOT0_MAX_LENGTH
                or length % BOOT0_MIN_ALIGNMENT != 0):
            raise ValueError('boot0: invalid length')
        if len(data) < BOOT0_OFFSET + length:
            raise ValueError('truncated: boot0 beyond end of image')
        boot0_full = data[BOOT0_OFFSET:BOOT0_OFFSET + length]
        if self._checksum(boot0_full, 12) != stored:
            raise ValueError('boot0: checksum mismatch')
        if len(data) < TOC_OFFSET + HEADER_STRUCT.size:
            raise ValueError('truncated: image too short for TOC1')
        hdr = HEADER_STRUCT.unpack_from(data, TOC_OFFSET)
        magic, toc_magic = hdr[0], hdr[1]
        if not magic.startswith(b'sunxi-package'):
            raise ValueError('toc1: bad magic')
        if toc_magic != TOC_MAGIC:
            raise ValueError('toc1: bad magic word')
        items_nr, toc_length = hdr[5], hdr[6]
        if hdr[12] != TOC_END_MAGIC:
            raise ValueError('toc1: bad end magic')
        if items_nr != len(MEMBERS):
            raise ValueError('toc1: unexpected item count')
        if (toc_length < HEADER_STRUCT.size + items_nr * ITEM_SIZE
                or toc_length % 4 != 0 or toc_length > TOC_MAX_LENGTH):
            raise ValueError('toc1: invalid length')
        if len(data) < TOC_OFFSET + toc_length:
            raise ValueError('truncated: toc1 beyond end of image')
        toc = data[TOC_OFFSET:TOC_OFFSET + toc_length]
        if self._checksum(toc, 20) != hdr[2]:
            raise ValueError('toc1: checksum mismatch')
        members = []
        spans = []
        for i, expected in enumerate(MEMBERS):
            base = HEADER_STRUCT.size + i * ITEM_SIZE
            rec = ITEM_STRUCT.unpack_from(toc, base)
            name = rec[0].rstrip(b'\0').decode('ascii', 'replace')
            if name != expected:
                raise ValueError(f'toc1: member {i} is {name!r}, expected {expected}')
            # Item wire order after the name (pack-stock-toc1.py):
            # data_offset, data_len, encrypt, type, run_addr, index.
            start, size, encrypt, mtype, run_addr = rec[1], rec[2], rec[3], rec[4], rec[5]
            if size == 0:
                # pack() refuses empty payloads; an empty member range is
                # indistinguishable from a missing payload downstream.
                raise ValueError(f'toc1: member {expected} has empty payload')
            if encrypt != 0 or mtype != 3 or run_addr != 0 or rec[6] != 0:
                raise ValueError(f'toc1: member {expected} not a plain unencrypted item')
            if rec[-1] != ITEM_END_MAGIC:
                raise ValueError(f'toc1: member {expected} bad end magic')
            if start + size > toc_length:
                raise ValueError(f'toc1: member {expected} range beyond toc1')
            # Payloads live after the header+item array (pack-stock-toc1.py
            # data_offset is toc-relative past all items); a member aimed
            # at the header/items would extract metadata as payload.
            if start < HEADER_STRUCT.size + items_nr * ITEM_SIZE:
                raise ValueError(f'toc1: member {expected} overlaps header')
            for (s, e) in spans:
                if start < e and s < start + size:
                    raise ValueError(f'toc1: member {expected} overlaps another member')
            spans.append((start, start + size))
            members.append((expected, toc[start:start + size], {
                'name': expected,
                'offset': TOC_OFFSET + start,
                'toc_relative_offset': start,
                'length': size,
                'run_address': hex(run_addr),
                'encrypt': encrypt,
                'type': mtype,
            }))
        output.mkdir(parents=True)
        try:
            (output / 'boot0.bin').write_bytes(boot0_full)
            for name, payload, info in members:
                (output / OUTPUT_NAMES[name]).write_bytes(payload)
            manifest = {
                'purpose': 'reference-only stock boot extraction (verification, not for flashing)',
                'boot0': {'offset': BOOT0_OFFSET, 'length': length,
                          'sha256': hashlib.sha256(boot0_full).hexdigest()},
                'toc1': {'offset': TOC_OFFSET, 'length': toc_length,
                         'checksum': f"0x{hdr[2]:08x}", 'valid': True},
                'members': [info for _, _, info in members],
            }
            (output / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
        except Exception:
            shutil.rmtree(output, ignore_errors=True)
            raise
        return manifest


EXTRACTOR = _Extractor()


def checksum(data, offset):
    struct.pack_into('<I', data, offset, EXTRACTOR.CHECKSUM_STAMP)
    value = sum(word[0] for word in struct.iter_unpack('<I', data)) & 0xFFFFFFFF
    struct.pack_into('<I', data, offset, value)


def image():
    # 0x2000 matches pack-stock-boot0.py alignments and clears the
    # _verify_boot0 512 B minimum; a 256 B fixture no longer extracts.
    boot0 = bytearray(0x2000)
    boot0[4:12] = b'eGON.BT0'
    struct.pack_into('<II', boot0, 12, 0, len(boot0))
    checksum(boot0, 12)
    toc = bytearray(4096)
    toc[:16] = b'sunxi-package\0\0\0'
    struct.pack_into('<I', toc, 16, EXTRACTOR.TOC_MAGIC)
    struct.pack_into('<II', toc, 32, 3, len(toc))
    struct.pack_into('<I', toc, 60, TOC_END_MAGIC)
    for i, name in enumerate(EXTRACTOR.MEMBERS):
        base = 64 + i * EXTRACTOR.ITEM_SIZE
        toc[base:base + len(name)] = name.encode()
        offset = 2048 + i * 128
        struct.pack_into('<4I', toc, base + 64, offset, 128, 0, 3)
        struct.pack_into('<I', toc, base + 364, ITEM_END_MAGIC)
        toc[offset:offset + 128] = bytes([i + 1]) * 128
    checksum(toc, 20)
    return boot0, toc


class StockBootExtractTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.source = self.root / 'image.bin'
        self.output = self.root / 'reference'
        self.boot0, self.toc = image()

    def write(self):
        with self.source.open('wb') as stream:
            stream.seek(EXTRACTOR.BOOT0_OFFSET)
            stream.write(self.boot0)
            stream.seek(TOC_OFFSET)
            stream.write(self.toc)

    def test_plain_and_gzip_reference_extraction(self):
        self.write()
        compressed = self.root / 'image.gz'
        with self.source.open('rb') as source, gzip.open(compressed, 'wb') as target:
            while chunk := source.read(1024 * 1024):
                target.write(chunk)
        for source in (self.source, compressed):
            with self.subTest(source=source.name):
                output = self.root / (source.name + '-reference')
                manifest = EXTRACTOR.extract(source, output)
                self.assertIn('reference-only', manifest['purpose'])
                self.assertEqual((output / 'u-boot.bin').read_bytes(), bytes([1]) * 128)
                self.assertEqual((output / 'boot0.bin').read_bytes(), self.boot0)
                self.assertEqual(json.loads((output / 'manifest.json').read_text()), manifest)

    def test_bad_checksum_rejected_without_output(self):
        self.toc[-1] ^= 1
        self.write()
        with self.assertRaisesRegex(ValueError, 'checksum'):
            EXTRACTOR.extract(self.source, self.output)
        self.assertFalse(self.output.exists())

    def test_boot0_length_rejected(self):
        # Each case keeps a valid checksum so only the length gate rejects.
        for bad_length in (0x40004, 256, 512, 0x2004):
            with self.subTest(length=hex(bad_length)):
                boot0, _ = image()
                struct.pack_into('<I', boot0, 16, bad_length)
                checksum(boot0, 12)
                self.boot0 = boot0
                self.write()
                output = self.root / f'ref-{bad_length:x}'
                with self.assertRaisesRegex(ValueError, 'boot0: invalid length'):
                    EXTRACTOR.extract(self.source, output)
                self.assertFalse(output.exists())

    def test_bad_member_type_rejected(self):
        # type word (4th uint after the name) must be 3 per pack-stock-toc1.py.
        struct.pack_into('<I', self.toc, 64 + 64 + 12, 9)
        checksum(self.toc, 20)
        self.write()
        with self.assertRaisesRegex(ValueError, 'not a plain unencrypted item'):
            EXTRACTOR.extract(self.source, self.output)
        self.assertFalse(self.output.exists())

    def test_empty_member_rejected(self):
        struct.pack_into('<I', self.toc, 64 + 64 + 4, 0)
        checksum(self.toc, 20)
        self.write()
        with self.assertRaisesRegex(ValueError, 'empty payload'):
            EXTRACTOR.extract(self.source, self.output)
        self.assertFalse(self.output.exists())

    def test_oversized_toc_length_rejected(self):
        struct.pack_into('<I', self.toc, 36, EXTRACTOR.TOC_MAX_LENGTH + 4)
        checksum(self.toc, 20)
        self.write()
        with self.assertRaisesRegex(ValueError, 'toc1: invalid length'):
            EXTRACTOR.extract(self.source, self.output)
        self.assertFalse(self.output.exists())

    def test_member_range_rejected_after_valid_checksum(self):
        struct.pack_into('<I', self.toc, 64 + EXTRACTOR.ITEM_SIZE + 64, len(self.toc) - 4)
        checksum(self.toc, 20)
        self.write()
        with self.assertRaisesRegex(ValueError, 'range'):
            EXTRACTOR.extract(self.source, self.output)

    def test_toc_length_rejected(self):
        struct.pack_into('<I', self.toc, 36, HEADER_STRUCT.size)
        checksum(self.toc, 20)
        self.write()
        with self.assertRaisesRegex(ValueError, 'toc1: invalid length'):
            EXTRACTOR.extract(self.source, self.output)
        self.assertFalse(self.output.exists())

    def test_toc_unaligned_length_rejected(self):
        struct.pack_into('<I', self.toc, 36, len(self.toc) + 1)
        checksum(self.toc, 20)
        self.write()
        with self.source.open('r+b') as stream:
            stream.seek(TOC_OFFSET + len(self.toc))
            stream.write(b'\0')
        with self.assertRaisesRegex(ValueError, 'toc1: invalid length'):
            EXTRACTOR.extract(self.source, self.output)
        self.assertFalse(self.output.exists())

    def test_overlapping_members_rejected(self):
        struct.pack_into('<I', self.toc, 64 + EXTRACTOR.ITEM_SIZE + 64, 2048)
        checksum(self.toc, 20)
        self.write()
        with self.assertRaisesRegex(ValueError, 'overlaps'):
            EXTRACTOR.extract(self.source, self.output)

    def test_truncated_image_rejected(self):
        self.write()
        with self.source.open('r+b') as stream:
            stream.truncate(TOC_OFFSET + 100)
        with self.assertRaisesRegex(ValueError, 'truncated'):
            EXTRACTOR.extract(self.source, self.output)

    def test_existing_destination_not_overwritten(self):
        self.output.mkdir()
        marker = self.output / 'keep'
        marker.write_text('untouched')
        with self.assertRaises(FileExistsError):
            EXTRACTOR.extract(self.source, self.output)
        self.assertEqual(marker.read_text(), 'untouched')


if __name__ == '__main__':
    unittest.main()
