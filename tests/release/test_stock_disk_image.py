"""Tests for deterministic ext4 partition builders and sparse whole-disk eMMC assembly."""

from __future__ import annotations

import errno
import hashlib
import importlib.util
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest import mock


ROOT = Path(__file__).resolve().parents[2]
# Real stock inputs are private and never tracked; locate them via env
# override, else the conventional in-tree build/ staging dir, else skip.
_STOCK_INPUTS_ENV = os.environ.get("AD5M_STOCK_INPUTS", "")
DSP_INPUTS = Path(
    os.path.expandvars(os.path.expanduser(_STOCK_INPUTS_ENV))
    if _STOCK_INPUTS_ENV
    else str(ROOT / "build" / "stock-inputs")
)
if not DSP_INPUTS.is_dir() and not _STOCK_INPUTS_ENV:
    # Fall back to the primary checkout in a git worktree where build/ was
    # never linked (mirrors test_stock_boot_img.py).
    try:
        _common = subprocess.check_output(
            ["git", "rev-parse", "--git-common-dir"],
            cwd=ROOT, text=True, stderr=subprocess.DEVNULL, timeout=10,
        ).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        _common = ""
    if _common:
        _cp = Path(_common)
        _primary = (ROOT / _cp).resolve().parent if not _cp.is_absolute() else _cp.resolve().parent
        _cand = _primary / "build" / "stock-inputs"
        if _cand.is_dir():
            DSP_INPUTS = _cand


def _load_module(name: str, rel_path: str):
    path = ROOT / rel_path
    spec = importlib.util.spec_from_file_location(name, path)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


EXT4 = _load_module("stock_ext4_parts", "tools/build/build-stock-ext4-parts.py")
DISK = _load_module("stock_disk_image", "tools/build/build-stock-disk-image.py")
BOARD = _load_module("stock_board_data", "tools/build/build-stock-board-data.py")


def _iter_data_extents(fd: int, size: int) -> list[tuple[int, int]]:
    """Return sorted (start, end) non-hole byte ranges in a sparse file.

    Falls back to a single full-file extent when the filesystem does not
    support SEEK_DATA/SEEK_HOLE (EINVAL/EOPNOTSUPP), so sparse comparison
    stays correct (if slower) on such filesystems.
    """
    if size == 0:
        return []
    extents: list[tuple[int, int]] = []
    pos = 0
    while pos < size:
        try:
            data_start = os.lseek(fd, pos, os.SEEK_DATA)
        except OSError as exc:
            if exc.errno == errno.ENXIO:
                break
            if exc.errno in (errno.EINVAL, errno.EOPNOTSUPP):
                return [(0, size)]
            raise
        if data_start >= size:
            break
        try:
            hole_start = os.lseek(fd, data_start, os.SEEK_HOLE)
        except OSError as exc:
            if exc.errno in (errno.EINVAL, errno.EOPNOTSUPP):
                return [(0, size)]
            raise
        if hole_start <= data_start:
            # Degenerate SEEK_HOLE result would not advance pos; fall back
            # to a single full-file extent instead of looping forever.
            return [(0, size)]
        data_end = min(hole_start, size)
        extents.append((data_start, data_end))
        pos = data_end
    return extents


def _sparse_files_identical(path_a: Path, path_b: Path) -> bool:
    """Compare two sparse files byte-for-byte without reading multi-GiB zero holes."""
    size_a = path_a.stat().st_size
    size_b = path_b.stat().st_size
    if size_a != size_b:
        return False

    fd_a = None
    fd_b = None
    try:
        fd_a = os.open(path_a, os.O_RDONLY)
        fd_b = os.open(path_b, os.O_RDONLY)
        ext_a = _iter_data_extents(fd_a, size_a)
        ext_b = _iter_data_extents(fd_b, size_b)
        # Union of non-hole intervals; any byte outside the union is zero in both files.
        intervals = sorted(ext_a + ext_b)
        merged: list[tuple[int, int]] = []
        for s, e in intervals:
            if merged and s <= merged[-1][1]:
                merged[-1] = (merged[-1][0], max(merged[-1][1], e))
            else:
                merged.append((s, e))

        chunk_sz = 4 * 1024 * 1024
        for s, e in merged:
            cur = s
            while cur < e:
                n = min(chunk_sz, e - cur)
                # pread may return short reads; advance only by bytes
                # actually read, else differing tail bytes are skipped.
                chunk_a = bytearray()
                chunk_b = bytearray()
                # pread may return short reads legally; require both
                # buffers filled or fail closed (empty only at EOF).
                while len(chunk_a) < n:
                    part = os.pread(fd_a, n - len(chunk_a), cur + len(chunk_a))
                    if not part:
                        break
                    chunk_a += part
                while len(chunk_b) < n:
                    part = os.pread(fd_b, n - len(chunk_b), cur + len(chunk_b))
                    if not part:
                        break
                    chunk_b += part
                # A short chunk means EOF raced the stat/extent scan;
                # equal short chunks do not prove the remaining bytes
                # of this chunk identical, so fail rather than skip.
                if len(chunk_a) != n or len(chunk_b) != n:
                    return False
                if chunk_a != chunk_b:
                    return False
                cur += n
        return True
    finally:
        if fd_a is not None:
            os.close(fd_a)
        if fd_b is not None:
            os.close(fd_b)


def _parse_partition_map_md() -> list[tuple[str, int, int]]:
    """Parse (name, start_lba, size_lba) rows from docs/board-notes/partition-map.md."""
    text = (ROOT / "docs/board-notes/partition-map.md").read_text(encoding="utf-8")
    rows: list[tuple[str, int, int]] = []
    pattern = re.compile(
        r"^\|\s*\*\*p\d+\*\*\s*\|\s*`([^`]+)`\s*\|\s*([\d ]+)\s*\|\s*([\d ]+)\s*\|"
    )
    for line in text.splitlines():
        m = pattern.match(line)
        if m:
            name = m.group(1)
            start_lba = int(m.group(2).replace(" ", ""))
            size_lba = int(m.group(3).replace(" ", ""))
            rows.append((name, start_lba, size_lba))
    return rows


def _make_minimal_rootfs(stage: Path, fake_time: int) -> None:
    """Create a minimal deterministic rootfs tree for testing."""
    for d in ("bin", "etc/init.d", "lib/modules", "opt/config", "data"):
        (stage / d).mkdir(parents=True, exist_ok=True)
        os.chmod(stage / d, 0o755)
    (stage / "etc/hostname").write_text("kunos\n", encoding="ascii")
    (stage / "etc/init.d/rcS").write_text("#!/bin/sh\necho boot\n", encoding="ascii")
    os.chmod(stage / "etc/init.d/rcS", 0o755)
    EXT4.normalize_tree_timestamps(stage, fake_time)


class StockExt4PartsTest(unittest.TestCase):
    def test_small_ext4_dual_run_byte_identical_and_e2fsck_clean(self):
        fake_time = 1700000000
        small_size = 16 * 1024 * 1024  # 16 MiB
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)
            rootfs_src = td_path / "rootfs-src"
            _make_minimal_rootfs(rootfs_src, fake_time)

            r1 = td_path / "rootfs1.ext4"
            r2 = td_path / "rootfs2.ext4"
            info_r1 = EXT4.build_rootfs_image(
                rootfs_src, r1, size_bytes=small_size, fake_time=fake_time
            )
            info_r2 = EXT4.build_rootfs_image(
                rootfs_src, r2, size_bytes=small_size, fake_time=fake_time
            )
            self.assertEqual(info_r1["e2fsck_rc"], 0)
            self.assertEqual(info_r2["e2fsck_rc"], 0)
            self.assertEqual(
                hashlib.sha256(r1.read_bytes()).hexdigest(),
                hashlib.sha256(r2.read_bytes()).hexdigest(),
            )
            self.assertNotIn("orphan_file", info_r1.get("features", []))
            self.assertNotIn("metadata_csum_seed", info_r1.get("features", []))

            u1 = td_path / "udisk1.ext4"
            u2 = td_path / "udisk2.ext4"
            info_u1 = EXT4.build_udisk_image(
                u1, size_bytes=small_size, fake_time=fake_time
            )
            info_u2 = EXT4.build_udisk_image(
                u2, size_bytes=small_size, fake_time=fake_time
            )
            self.assertEqual(info_u1["e2fsck_rc"], 0)
            self.assertEqual(info_u2["e2fsck_rc"], 0)
            self.assertEqual(
                hashlib.sha256(u1.read_bytes()).hexdigest(),
                hashlib.sha256(u2.read_bytes()).hexdigest(),
            )

            # Verify factory /data/ skeleton directories exist inside udisk.ext4
            debugfs = EXT4.find_tool("debugfs")
            for rel in EXT4.UDISK_FACTORY_DIRS:
                res = subprocess.run(
                    [debugfs, "-R", f"stat /{rel}", str(u1)],
                    capture_output=True,
                    text=True,
                    check=True,
                    timeout=60,
                )
                self.assertIn("Type: directory", res.stdout, f"Missing skeleton dir /{rel}")

            # Verify inode ctime is clamped to fake_time (not host wall-clock st_ctime)
            stat_res = subprocess.run(
                [debugfs, "-R", "stat /etc/hostname", str(r1)],
                capture_output=True,
                text=True,
                check=True,
                timeout=60,
            )
            self.assertIn(f"ctime: 0x{fake_time:08x}:00000000", stat_res.stdout)

    def test_full_size_ext4_dual_run_deterministic_and_e2fsck_clean(self):
        fake_time = 1700000000
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)
            rootfs_src = td_path / "rootfs-src"
            _make_minimal_rootfs(rootfs_src, fake_time)

            r1 = td_path / "rootfs1.ext4"
            r2 = td_path / "rootfs2.ext4"
            info_r1 = EXT4.build_rootfs_image(rootfs_src, r1, fake_time=fake_time)
            info_r2 = EXT4.build_rootfs_image(rootfs_src, r2, fake_time=fake_time)
            self.assertEqual(info_r1["size_bytes"], EXT4.ROOTFS_SIZE)
            self.assertEqual(info_r1["e2fsck_rc"], 0)
            self.assertEqual(info_r2["e2fsck_rc"], 0)
            self.assertTrue(_sparse_files_identical(r1, r2), "Full rootfs.ext4 dual-run differed")

            u1 = td_path / "udisk1.ext4"
            u2 = td_path / "udisk2.ext4"
            info_u1 = EXT4.build_udisk_image(u1, fake_time=fake_time)
            info_u2 = EXT4.build_udisk_image(u2, fake_time=fake_time)
            self.assertEqual(info_u1["size_bytes"], EXT4.UDISK_SIZE)
            self.assertEqual(info_u1["e2fsck_rc"], 0)
            self.assertEqual(info_u2["e2fsck_rc"], 0)
            self.assertTrue(_sparse_files_identical(u1, u2), "Full udisk.ext4 dual-run differed")


class SparseFilesIdenticalTest(unittest.TestCase):
    def test_short_pread_chunk_is_not_identical(self):
        # EOF racing the extent scan yields a short chunk; equal short
        # chunks must not be treated as proven-identical (bytes skipped).
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)
            a = td_path / "a.bin"
            b = td_path / "b.bin"
            data = b"A" * 4096
            a.write_bytes(data)
            b.write_bytes(data)
            self.assertTrue(_sparse_files_identical(a, b))
            real_pread = os.pread

            def short_pread(fd, count, offset):
                if offset == 0:
                    return real_pread(fd, 1, offset)
                return b""

            with mock.patch.object(os, "pread", short_pread):
                self.assertFalse(_sparse_files_identical(a, b))


class StockWholeDiskAssemblyTest(unittest.TestCase):
    def test_geometry_matches_partition_map_doc(self):
        doc_rows = _parse_partition_map_md()
        self.assertEqual(len(doc_rows), len(DISK.PARTITIONS))
        for (doc_name, doc_start, doc_size), (name, start_lba, end_lba, _guid) in zip(
            doc_rows, DISK.PARTITIONS
        ):
            self.assertEqual(name, doc_name)
            self.assertEqual(start_lba, doc_start)
            self.assertEqual(end_lba - start_lba + 1, doc_size)

    @unittest.skipUnless(
        (DSP_INPUTS / "reserved-gpt.bin").is_file()
        and (DSP_INPUTS / "boot-resource.part").is_file()
        and (DSP_INPUTS / "dsp0.part").is_file(),
        "Real stock inputs not present (set AD5M_STOCK_INPUTS or stage under build/stock-inputs)",
    )
    def test_end_to_end_sparse_whole_disk_assembly_and_verify(self):
        fake_time = 1700000000
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)

            # 1. Source-built env.part from br-external/board/ad5m/stock/environment.txt
            env_text = (
                ROOT / "br-external/board/ad5m/stock/environment.txt"
            ).read_text(encoding="ascii")
            env_bytes = BOARD.environment(env_text)
            self.assertEqual(len(env_bytes), 1024 * 1024)
            env_path = td_path / "env.part"
            env_path.write_bytes(env_bytes)

            # 2. Generate full-size rootfs.ext4 and udisk.ext4
            rootfs_src = td_path / "rootfs-src"
            _make_minimal_rootfs(rootfs_src, fake_time)
            rootfs_path = td_path / "rootfs.ext4"
            udisk_path = td_path / "udisk.ext4"
            EXT4.build_rootfs_image(rootfs_src, rootfs_path, fake_time=fake_time)
            EXT4.build_udisk_image(udisk_path, fake_time=fake_time)

            # 3. Assemble 7,818,182,656-B sparse whole-disk image
            disk_path = td_path / "ad5m-stock.img"
            asm = DISK.assemble_disk_image(
                output_path=disk_path,
                reserved_gpt=DSP_INPUTS / "reserved-gpt.bin",
                boot_resource=DSP_INPUTS / "boot-resource.part",
                env=env_path,
                env_redund=env_path,
                boot=None,  # p4 zeroed (sparse)
                dsp0=DSP_INPUTS / "dsp0.part",
                rootfs=rootfs_path,
                udisk=udisk_path,
            )
            self.assertEqual(asm["size_bytes"], 7818182656)
            # Confirm image stayed sparse (well under 512 MiB allocated on disk)
            self.assertLess(asm["allocated_bytes"], 512 * 1024 * 1024)

            # 4. Run full verification (primary/backup GPT CRCs, boot0, TOC1, env, sgdisk -v if present)
            ver = DISK.verify_disk_image(disk_path)
            self.assertEqual(ver["size_bytes"], 7818182656)
            self.assertEqual(ver["sectors"], 15269888)
            self.assertEqual(ver["boot0_primary"]["checksum"], "0x778af875")
            self.assertEqual(ver["boot0_backup"]["checksum"], "0x778af875")
            self.assertEqual(ver["toc1_primary"]["checksum"], "0x61492f60")
            self.assertEqual(ver["toc1_backup"]["checksum"], "0x22a79b32")
            self.assertEqual(ver["env"]["crc32"], "0xe1e6741d")
            self.assertEqual(ver["env_redund"]["crc32"], "0xe1e6741d")

            # Verify parsed GPT partitions match partition-map.md & expected GUIDs
            doc_rows = _parse_partition_map_md()
            self.assertEqual(len(ver["partitions"]), len(doc_rows))
            for idx, (part, (doc_name, doc_start, doc_size)) in enumerate(
                zip(ver["partitions"], doc_rows)
            ):
                self.assertEqual(part["name"], doc_name)
                self.assertEqual(part["start_lba"], doc_start)
                self.assertEqual(part["sectors"], doc_size)
                self.assertEqual(part["guid"], DISK.PARTITIONS[idx][3])

            # 5. Spot-check partition payloads at exact LBA * 512 offsets
            with disk_path.open("rb") as fh:
                # p1 boot-resource FAT16 boot sector signature
                fh.seek(73728 * 512)
                p1_hdr = fh.read(512)
                self.assertEqual(p1_hdr[510:512], b"\x55\xaa")
                self.assertIn(b"FAT16", p1_hdr[54:62])

                # p4 boot is zeroed
                fh.seek(146700 * 512)
                self.assertEqual(fh.read(4096), b"\x00" * 4096)

                # p5 dsp0 starts with ELF header
                fh.seek(217100 * 512)
                self.assertEqual(fh.read(4), b"\x7fELF")

                # p6 rootfs ext4 superblock magic 0xEF53 at +1024+56
                fh.seek(219148 * 512 + 1024 + 56)
                self.assertEqual(struct.unpack("<H", fh.read(2))[0], 0xEF53)

                # p7 UDISK ext4 superblock magic 0xEF53 at +1024+56
                fh.seek(2840588 * 512 + 1024 + 56)
                self.assertEqual(struct.unpack("<H", fh.read(2))[0], 0xEF53)

            # 6. CLI --verify smoke test
            cli = subprocess.run(
                [
                    sys.executable,
                    str(ROOT / "tools/build/build-stock-disk-image.py"),
                    "--verify",
                    str(disk_path),
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(cli.returncode, 0, cli.stdout + cli.stderr)
            self.assertIn("PASS:", cli.stdout)

            # 7. Negative test: corrupting Backup GPT header fails verification
            with disk_path.open("r+b") as fh:
                fh.seek(DISK.LBA_BACKUP_GPT_HEADER * 512 + 24)
                orig = fh.read(1)
                fh.seek(DISK.LBA_BACKUP_GPT_HEADER * 512 + 24)
                fh.write(bytes([orig[0] ^ 0xFF]))
            with self.assertRaises(ValueError):
                DISK.verify_disk_image(disk_path, run_sgdisk=False)

    def test_size_mismatch_rejected(self):
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)
            bad = td_path / "bad.bin"
            bad.write_bytes(b"\x00" * 1024)
            with self.assertRaises(ValueError):
                DISK.assemble_disk_image(
                    output_path=td_path / "out.img",
                    reserved_gpt=bad,
                    boot_resource=bad,
                    env=bad,
                    dsp0=bad,
                    rootfs=bad,
                    udisk=bad,
                )


if __name__ == "__main__":
    unittest.main()
