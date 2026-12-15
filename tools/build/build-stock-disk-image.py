#!/usr/bin/env python3
"""Declarative sparse whole-disk eMMC image assembler and verifier for FlashForge AD5M.

Assembles all 7,818,182,656 bytes (15,269,888 x 512-byte sectors) sparsely from:
  - reserved-gpt.bin   (LBA 0..73,727,        37,748,736 B)
  - boot-resource.part (LBA 73,728..142,603,  35,264,512 B)
  - env.part           (LBA 142,604..144,651,  1,048,576 B)
  - env-redund.part    (LBA 144,652..146,699,  1,048,576 B; defaults to env.part)
  - boot.part          (LBA 146,700..217,099, 36,044,800 B; optional, zeroed if omitted)
  - dsp0.part          (LBA 217,100..219,147,  1,048,576 B)
  - rootfs.ext4        (LBA 219,148..2,840,587,  1,342,177,280 B)
  - udisk.ext4         (LBA 2,840,588..15,269,854, 6,363,784,704 B)
  - Backup GPT         (LBA 15,269,855..15,269,887, 16,896 B; generated from primary GPT)

Geometry constants are imported directly from tools/build/build-stock-reserved-gpt.py.
"""

from __future__ import annotations

import argparse
import errno
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import uuid
import zlib


def _load_reserved_gpt_module():
    path = Path(__file__).resolve().with_name("build-stock-reserved-gpt.py")
    spec = importlib.util.spec_from_file_location("_stock_reserved_gpt", path)
    if spec is None or spec.loader is None:
        raise ImportError(f"Could not load {path}")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


_RG = _load_reserved_gpt_module()

# Geometry constants imported from build-stock-reserved-gpt.py
SECTOR_SIZE: int = _RG.SECTOR_SIZE
RESERVED_SECTORS: int = _RG.TOTAL_SECTORS          # 73,728
RESERVED_SIZE: int = _RG.TOTAL_SIZE                # 37,748,736 B

LBA_MBR: int = _RG.LBA_MBR                         # 0
LBA_GPT_HEADER: int = _RG.LBA_GPT_HEADER           # 1
LBA_GPT_ENTRIES: int = _RG.LBA_GPT_ENTRIES         # 2
LBA_BOOT0_PRIMARY: int = _RG.LBA_BOOT0_PRIMARY     # 16
LBA_BOOT0_BACKUP: int = _RG.LBA_BOOT0_BACKUP       # 256
LBA_SDMMC_ARG: int = _RG.LBA_SDMMC_ARG             # 24504
LBA_TOC1_PRIMARY: int = _RG.LBA_TOC1_PRIMARY       # 24576
LBA_TOC1_BACKUP: int = _RG.LBA_TOC1_BACKUP         # 32800
LBA_LOGICAL_OFFSET: int = _RG.LBA_LOGICAL_OFFSET   # 40960

DISK_LAST_LBA: int = _RG.DISK_LAST_LBA             # 15,269,887
DISK_TOTAL_SECTORS: int = DISK_LAST_LBA + 1        # 15,269,888
DISK_TOTAL_SIZE: int = DISK_TOTAL_SECTORS * SECTOR_SIZE  # 7,818,182,656 B

FIRST_USABLE_LBA: int = _RG.FIRST_USABLE_LBA       # 73,728
LAST_USABLE_LBA: int = _RG.LAST_USABLE_LBA         # 15,269,854
LBA_BACKUP_GPT_ENTRIES: int = LAST_USABLE_LBA + 1  # 15,269,855
LBA_BACKUP_GPT_HEADER: int = DISK_LAST_LBA         # 15,269,887
BACKUP_GPT_ENTRY_SECTORS: int = LBA_BACKUP_GPT_HEADER - LBA_BACKUP_GPT_ENTRIES  # 32
BACKUP_GPT_SECTORS: int = DISK_TOTAL_SECTORS - LBA_BACKUP_GPT_ENTRIES           # 33

DISK_GUID: uuid.UUID = _RG.DISK_GUID
BASIC_DATA_TYPE_GUID: uuid.UUID = _RG.BASIC_DATA_TYPE_GUID
PART_ATTR_SUNXI: int = _RG.PART_ATTR_SUNXI
PARTITIONS: tuple[tuple[str, int, int, str], ...] = _RG.PARTITIONS

# Map partition name -> (start_lba, end_lba, size_bytes, unique_guid)
PARTITION_BY_NAME: dict[str, tuple[int, int, int, str]] = {
    name: (start_lba, end_lba, (end_lba - start_lba + 1) * SECTOR_SIZE, guid_str)
    for name, start_lba, end_lba, guid_str in PARTITIONS
}

GPT_HEADER_STRUCT = struct.Struct("<8sIIIIQQQQ16sQIII")
GPT_ENTRY_STRUCT = struct.Struct("<16s16sQQQ72s")
SUNXI_STAMP = 0x5F0A6C39
TOC1_HEADER_STRUCT = struct.Struct("<16s12I")
TOC1_END_MAGIC = 0x3B45494D
ENV_REDUND_SLOT_SIZE = 128 * 1024  # 131,072 bytes (4-byte CRC32 + 1-byte flag + data)

COPY_CHUNK_SIZE = 4 * 1024 * 1024  # 4 MiB


def _parse_gpt_header(sector: bytes) -> dict[str, object]:
    if len(sector) != SECTOR_SIZE:
        raise ValueError(f"GPT header sector must be {SECTOR_SIZE} bytes, got {len(sector)}")
    (
        sig,
        revision,
        header_size,
        header_crc32,
        reserved1,
        current_lba,
        backup_lba,
        first_usable_lba,
        last_usable_lba,
        disk_guid_raw,
        part_entries_lba,
        num_part_entries,
        sizeof_part_entry,
        part_array_crc32,
    ) = GPT_HEADER_STRUCT.unpack_from(sector, 0)

    if sig != b"EFI PART":
        raise ValueError(f"Invalid GPT signature: {sig!r}")
    if header_size < GPT_HEADER_STRUCT.size or header_size > SECTOR_SIZE:
        raise ValueError(f"Invalid GPT header_size: {header_size}")
    if (
        sizeof_part_entry < GPT_ENTRY_STRUCT.size
        or num_part_entries < 1
        or num_part_entries * sizeof_part_entry > BACKUP_GPT_ENTRY_SECTORS * SECTOR_SIZE
    ):
        raise ValueError(
            f"Invalid GPT entry geometry: num_partition_entries={num_part_entries}, "
            f"sizeof_partition_entry={sizeof_part_entry}"
        )
    hdr_zeroed = bytearray(sector[:header_size])
    struct.pack_into("<I", hdr_zeroed, 16, 0)
    computed_crc = zlib.crc32(hdr_zeroed) & 0xFFFFFFFF

    return {
        "signature": sig,
        "revision": revision,
        "header_size": header_size,
        "header_crc32": header_crc32,
        "computed_header_crc32": computed_crc,
        "header_crc_valid": header_crc32 == computed_crc,
        "reserved1": reserved1,
        "current_lba": current_lba,
        "backup_lba": backup_lba,
        "first_usable_lba": first_usable_lba,
        "last_usable_lba": last_usable_lba,
        "disk_guid": uuid.UUID(bytes_le=disk_guid_raw),
        "partition_entries_lba": part_entries_lba,
        "num_partition_entries": num_part_entries,
        "sizeof_partition_entry": sizeof_part_entry,
        "partition_array_crc32": part_array_crc32,
    }


def build_backup_gpt(primary_hdr_sector: bytes, primary_entries: bytes) -> bytes:
    """Build the 33-sector Backup GPT (32 entry sectors + 1 header sector) from primary GPT."""
    pri = _parse_gpt_header(primary_hdr_sector)
    if not pri["header_crc_valid"]:
        raise ValueError(
            f"Primary GPT header CRC mismatch: stored=0x{pri['header_crc32']:08x}, "
            f"computed=0x{pri['computed_header_crc32']:08x}"
        )

    expected_entries_len = int(pri["num_partition_entries"]) * int(pri["sizeof_partition_entry"])
    if len(primary_entries) != expected_entries_len:
        raise ValueError(
            f"Primary GPT entries length mismatch: got {len(primary_entries)}, expected {expected_entries_len}"
        )

    entries_crc = zlib.crc32(primary_entries) & 0xFFFFFFFF
    if entries_crc != pri["partition_array_crc32"]:
        raise ValueError(
            f"Primary GPT entry array CRC mismatch: stored=0x{pri['partition_array_crc32']:08x}, "
            f"computed=0x{entries_crc:08x}"
        )

    entry_region_size = BACKUP_GPT_ENTRY_SECTORS * SECTOR_SIZE
    if len(primary_entries) > entry_region_size:
        raise ValueError(
            f"Partition entry array ({len(primary_entries)} B) exceeds 32-sector backup area ({entry_region_size} B)"
        )

    backup_entries_block = bytearray(entry_region_size)
    backup_entries_block[: len(primary_entries)] = primary_entries

    backup_hdr = bytearray(SECTOR_SIZE)
    GPT_HEADER_STRUCT.pack_into(
        backup_hdr,
        0,
        b"EFI PART",
        int(pri["revision"]),
        int(pri["header_size"]),
        0,  # header CRC32 placeholder
        int(pri["reserved1"]),
        LBA_BACKUP_GPT_HEADER,   # current_lba = 15,269,887
        LBA_GPT_HEADER,          # backup_lba = 1
        int(pri["first_usable_lba"]),
        int(pri["last_usable_lba"]),
        pri["disk_guid"].bytes_le,
        LBA_BACKUP_GPT_ENTRIES,  # partition_entries_lba = 15,269,855
        int(pri["num_partition_entries"]),
        int(pri["sizeof_partition_entry"]),
        entries_crc,
    )
    hdr_crc = zlib.crc32(backup_hdr[: int(pri["header_size"])]) & 0xFFFFFFFF
    struct.pack_into("<I", backup_hdr, 16, hdr_crc)

    return bytes(backup_entries_block) + bytes(backup_hdr)


def _pwrite_all(dst_fd: int, data: bytes, offset: int) -> None:
    view = memoryview(data)
    while view:
        written = os.pwrite(dst_fd, view, offset)
        if written <= 0:
            raise OSError(errno.EIO, "Short pwrite on disk image output")
        view = view[written:]
        offset += written


def _write_sparse_range(src_fd: int, dst_fd: int, dst_base_offset: int, length: int) -> int:
    """Copy `length` bytes from `src_fd` to `dst_fd` at `dst_base_offset`, preserving holes.

    Returns the number of non-hole bytes actually written.
    """
    written = 0
    pos = 0
    seek_data = getattr(os, "SEEK_DATA", None)
    seek_hole = getattr(os, "SEEK_HOLE", None)

    if seek_data is not None and seek_hole is not None:
        try:
            while pos < length:
                try:
                    data_start = os.lseek(src_fd, pos, seek_data)
                except OSError as exc:
                    if exc.errno == errno.ENXIO:
                        # Remaining tail is all holes
                        return written
                    raise
                if data_start >= length:
                    return written
                hole_start = os.lseek(src_fd, data_start, seek_hole)
                if hole_start <= data_start:
                    raise OSError(
                        errno.EIO,
                        f"SEEK_HOLE returned {hole_start} <= data start {data_start}",
                    )
                data_end = min(hole_start, length)

                os.lseek(src_fd, data_start, os.SEEK_SET)
                cur = data_start
                while cur < data_end:
                    to_read = min(COPY_CHUNK_SIZE, data_end - cur)
                    chunk = os.read(src_fd, to_read)
                    if not chunk:
                        raise EOFError(f"Unexpected EOF at offset {cur} of {length}")
                    if any(chunk):
                        _pwrite_all(dst_fd, chunk, dst_base_offset + cur)
                        written += len(chunk)
                    cur += len(chunk)
                pos = data_end
            return written
        except OSError as exc:
            if exc.errno not in (errno.EINVAL, errno.ENOTSUP, errno.EOPNOTSUPP):
                raise

    # Portable fallback if SEEK_DATA/SEEK_HOLE is unsupported.
    # Restart from 0: destination was freshly truncated and the fast path
    # may have partially written, so recount from the beginning.
    written = 0
    pos = 0
    os.lseek(src_fd, 0, os.SEEK_SET)
    while pos < length:
        to_read = min(COPY_CHUNK_SIZE, length - pos)
        chunk = os.read(src_fd, to_read)
        if not chunk:
            raise EOFError(f"Unexpected EOF at offset {pos} of {length}")
        if any(chunk):
            _pwrite_all(dst_fd, chunk, dst_base_offset + pos)
            written += len(chunk)
        pos += len(chunk)
    return written


def _validate_input_size(label: str, path: Path, expected_size: int) -> None:
    if not path.is_file():
        raise FileNotFoundError(f"{label} input not found: {path}")
    actual = path.stat().st_size
    if actual != expected_size:
        raise ValueError(
            f"{label} ({path.name}): exact size mismatch: got {actual:,} B, expected {expected_size:,} B"
        )


def assemble_disk_image(
    output_path: Path,
    reserved_gpt: Path,
    boot_resource: Path,
    env: Path,
    dsp0: Path,
    rootfs: Path,
    udisk: Path,
    env_redund: Path | None = None,
    boot: Path | None = None,
) -> dict[str, object]:
    """Assemble the complete 7,818,182,656-byte sparse AD5M eMMC disk image."""
    if env_redund is None:
        env_redund = env

    # Validate exact sizes of all inputs before creating output
    _validate_input_size("reserved-gpt", reserved_gpt, RESERVED_SIZE)
    region_inputs: list[tuple[str, int, int, Path | None]] = [
        ("reserved-gpt", 0, RESERVED_SIZE, reserved_gpt),
    ]
    part_map: dict[str, Path | None] = {
        "boot-resource": boot_resource,
        "env": env,
        "env-redund": env_redund,
        "boot": boot,
        "dsp0": dsp0,
        "rootfs": rootfs,
        "UDISK": udisk,
    }
    for name, start_lba, end_lba, _guid in PARTITIONS:
        expected_size = (end_lba - start_lba + 1) * SECTOR_SIZE
        p = part_map[name]
        if p is not None:
            _validate_input_size(name, p, expected_size)
        region_inputs.append((name, start_lba * SECTOR_SIZE, expected_size, p))

    # Read primary GPT header & entry array from reserved-gpt.bin to build backup GPT
    with reserved_gpt.open("rb") as rf:
        rf.seek(LBA_GPT_HEADER * SECTOR_SIZE)
        primary_hdr_sector = rf.read(SECTOR_SIZE)
        pri_hdr = _parse_gpt_header(primary_hdr_sector)
        rf.seek(int(pri_hdr["partition_entries_lba"]) * SECTOR_SIZE)
        entries_len = int(pri_hdr["num_partition_entries"]) * int(pri_hdr["sizeof_partition_entry"])
        primary_entries = rf.read(entries_len)

    backup_gpt_bytes = build_backup_gpt(primary_hdr_sector, primary_entries)
    if len(backup_gpt_bytes) != BACKUP_GPT_SECTORS * SECTOR_SIZE:
        raise ValueError(
            f"backup GPT size {len(backup_gpt_bytes)} != {BACKUP_GPT_SECTORS * SECTOR_SIZE}"
        )

    output_path.parent.mkdir(parents=True, exist_ok=True)
    tmp_path = output_path.with_name(output_path.name + ".tmp")
    # lexists unlink: a stale .tmp symlink must not be followed by O_TRUNC below.
    if tmp_path.is_symlink() or tmp_path.exists():
        tmp_path.unlink()

    bytes_written: dict[str, int] = {}
    try:
        # O_EXCL|O_NOFOLLOW: refuse a .tmp recreated as symlink/file after
        # the unlink above instead of following/truncating through it.
        _tmp_flags = os.O_RDWR | os.O_CREAT | os.O_EXCL | os.O_TRUNC
        if hasattr(os, "O_NOFOLLOW"):
            _tmp_flags |= os.O_NOFOLLOW
        dst_fd = os.open(tmp_path, _tmp_flags, 0o644)
        try:
            os.ftruncate(dst_fd, DISK_TOTAL_SIZE)

            for label, offset, size, src_path in region_inputs:
                if src_path is None:
                    bytes_written[label] = 0
                    continue
                src_fd = os.open(src_path, os.O_RDONLY)
                try:
                    bytes_written[label] = _write_sparse_range(src_fd, dst_fd, offset, size)
                finally:
                    os.close(src_fd)

            backup_offset = LBA_BACKUP_GPT_ENTRIES * SECTOR_SIZE
            _pwrite_all(dst_fd, backup_gpt_bytes, backup_offset)
            bytes_written["backup-gpt"] = len(backup_gpt_bytes)
        finally:
            os.close(dst_fd)

        tmp_path.replace(output_path)
    except Exception:
        if tmp_path.is_symlink() or tmp_path.exists():
            tmp_path.unlink()
        raise

    st = output_path.stat()
    return {
        "path": str(output_path),
        "size_bytes": st.st_size,
        "allocated_bytes": st.st_blocks * 512,
        "regions_written": bytes_written,
    }


def _verify_boot0(fh, lba: int, label: str) -> dict[str, object]:
    fh.seek(lba * SECTOR_SIZE)
    hdr = fh.read(512)
    if len(hdr) < 20:
        raise ValueError(f"{label} at LBA {lba}: truncated boot0 header ({len(hdr)} B)")
    magic = hdr[4:12]
    if magic != b"eGON.BT0":
        raise ValueError(f"{label} at LBA {lba}: bad magic {magic!r}")
    stored_csum, length = struct.unpack_from("<II", hdr, 12)
    if length < 512 or length % 4 != 0 or length > 256 * 1024:
        raise ValueError(f"{label} at LBA {lba}: invalid length {length}")
    fh.seek(lba * SECTOR_SIZE)
    buf = bytearray(fh.read(length))
    if len(buf) != length:
        raise ValueError(f"{label} at LBA {lba}: truncated ({len(buf)} < {length})")
    struct.pack_into("<I", buf, 12, SUNXI_STAMP)
    calc = sum(w[0] for w in struct.iter_unpack("<I", buf)) & 0xFFFFFFFF
    if calc != stored_csum:
        raise ValueError(
            f"{label} at LBA {lba}: additive checksum mismatch: "
            f"stored=0x{stored_csum:08x}, computed=0x{calc:08x}"
        )
    return {
        "lba": lba,
        "length": length,
        "checksum": f"0x{stored_csum:08x}",
        "valid": True,
    }


def _verify_toc1(fh, lba: int, label: str) -> dict[str, object]:
    fh.seek(lba * SECTOR_SIZE)
    hdr = fh.read(TOC1_HEADER_STRUCT.size)
    if len(hdr) < TOC1_HEADER_STRUCT.size:
        raise ValueError(f"{label} at LBA {lba}: truncated TOC1 header ({len(hdr)} B)")
    fields = TOC1_HEADER_STRUCT.unpack_from(hdr, 0)
    magic = fields[0]
    stored_csum = fields[2]
    items_nr = fields[5]
    length = fields[6]
    end_magic = fields[12]

    if not magic.startswith(b"sunxi-package"):
        raise ValueError(f"{label} at LBA {lba}: bad magic {magic!r}")
    if end_magic != TOC1_END_MAGIC:
        raise ValueError(f"{label} at LBA {lba}: bad end magic 0x{end_magic:08x}")
    if length < TOC1_HEADER_STRUCT.size or length % 4 != 0 or length > 8 * 1024 * 1024:
        raise ValueError(f"{label} at LBA {lba}: invalid length {length}")

    fh.seek(lba * SECTOR_SIZE)
    buf = bytearray(fh.read(length))
    if len(buf) != length:
        raise ValueError(f"{label} at LBA {lba}: truncated ({len(buf)} < {length})")
    struct.pack_into("<I", buf, 20, SUNXI_STAMP)
    calc = sum(w[0] for w in struct.iter_unpack("<I", buf)) & 0xFFFFFFFF
    if calc != stored_csum:
        raise ValueError(
            f"{label} at LBA {lba}: additive checksum mismatch: "
            f"stored=0x{stored_csum:08x}, computed=0x{calc:08x}"
        )
    return {
        "lba": lba,
        "length": length,
        "items": items_nr,
        "checksum": f"0x{stored_csum:08x}",
        "valid": True,
    }


def _verify_env(fh, lba: int, label: str, partition_size: int | None = None) -> dict[str, object]:
    # Default to the stock 1 MiB env partition size so the non-zero-tail
    # check below cannot be silently skipped by omitting partition_size.
    if partition_size is None:
        if label not in PARTITION_BY_NAME:
            raise ValueError(
                f"{label} at LBA {lba}: unknown env partition label, pass partition_size explicitly"
            )
        partition_size = PARTITION_BY_NAME[label][2]
    fh.seek(lba * SECTOR_SIZE)
    slot = fh.read(ENV_REDUND_SLOT_SIZE)
    if len(slot) != ENV_REDUND_SLOT_SIZE:
        raise ValueError(f"{label} at LBA {lba}: truncated env slot")
    stored_crc = struct.unpack_from("<I", slot, 0)[0]
    flags = slot[4]
    calc_crc = zlib.crc32(slot[5:]) & 0xFFFFFFFF
    if calc_crc != stored_crc:
        raise ValueError(
            f"{label} at LBA {lba}: env CRC32 mismatch: "
            f"stored=0x{stored_crc:08x}, computed=0x{calc_crc:08x}"
        )
    # Stock env partitions are 1 MiB: one 128-KiB redundant slot followed
    # by zero padding (see build-stock-board-data.environment()). Non-zero
    # tail bytes are non-stock even though U-Boot ignores them.
    if partition_size < ENV_REDUND_SLOT_SIZE:
        raise ValueError(f"{label} at LBA {lba}: partition size {partition_size} < env slot")
    remaining = partition_size - ENV_REDUND_SLOT_SIZE
    while remaining:
        chunk = fh.read(min(remaining, COPY_CHUNK_SIZE))
        if not chunk:
            raise ValueError(f"{label} at LBA {lba}: truncated env partition tail")
        if any(chunk):
            raise ValueError(f"{label} at LBA {lba}: non-zero env partition tail past slot")
        remaining -= len(chunk)
    return {
        "lba": lba,
        "flags": flags,
        "crc32": f"0x{stored_crc:08x}",
        "valid": True,
    }


def _verify_boot_part(fh, start_lba: int, size_bytes: int) -> dict[str, object]:
    """Verify optional p4 Android boot.img header and SHA-1 id if present (non-zero)."""
    fh.seek(start_lba * SECTOR_SIZE)
    magic = fh.read(8)
    if magic == b"\x00" * 8:
        return {"present": False}
    if magic != b"ANDROID!":
        raise ValueError(f"p4 boot at LBA {start_lba}: unexpected magic {magic!r}")

    hdr_fmt = "<8sIIIIIIIIII16s512s8I1024s"
    hdr_size = struct.calcsize(hdr_fmt)
    fh.seek(start_lba * SECTOR_SIZE)
    hdr_raw = fh.read(hdr_size)
    if len(hdr_raw) != hdr_size:
        raise ValueError(f"p4 boot at LBA {start_lba}: truncated Android boot header")

    fields = struct.unpack(hdr_fmt, hdr_raw)
    (
        _magic,
        kernel_size,
        kernel_addr,
        ramdisk_size,
        ramdisk_addr,
        second_size,
        second_addr,
        tags_addr,
        page_size,
        header_version,
        _os_version,
        name_raw,
        _cmdline_raw,
        *id_words_and_extra,
    ) = fields
    id_words = id_words_and_extra[:8]
    if page_size < hdr_size or (page_size & (page_size - 1)) != 0:
        raise ValueError(f"p4 boot at LBA {start_lba}: invalid page_size {page_size}")

    def _align(n: int) -> int:
        return ((n + page_size - 1) // page_size) * page_size

    kernel_off = page_size
    ramdisk_off = kernel_off + _align(kernel_size)
    second_off = ramdisk_off + _align(ramdisk_size)
    payload_end = second_off + _align(second_size)
    if payload_end > size_bytes:
        raise ValueError(
            f"p4 boot at LBA {start_lba}: payload ({payload_end:,} B) exceeds partition ({size_bytes:,} B)"
        )

    base = start_lba * SECTOR_SIZE
    fh.seek(base + kernel_off)
    kernel_data = fh.read(kernel_size)
    if len(kernel_data) != kernel_size:
        raise ValueError(f"p4 boot at LBA {start_lba}: truncated kernel ({len(kernel_data)} < {kernel_size})")
    fh.seek(base + ramdisk_off)
    ramdisk_data = fh.read(ramdisk_size) if ramdisk_size else b""
    if len(ramdisk_data) != ramdisk_size:
        raise ValueError(f"p4 boot at LBA {start_lba}: truncated ramdisk ({len(ramdisk_data)} < {ramdisk_size})")
    fh.seek(base + second_off)
    second_data = fh.read(second_size) if second_size else b""
    if len(second_data) != second_size:
        raise ValueError(f"p4 boot at LBA {start_lba}: truncated second ({len(second_data)} < {second_size})")

    sha = hashlib.sha1()
    sha.update(kernel_data)
    sha.update(struct.pack("<I", kernel_size))
    sha.update(ramdisk_data)
    sha.update(struct.pack("<I", ramdisk_size))
    sha.update(second_data)
    sha.update(struct.pack("<I", second_size))
    computed_id = sha.digest().ljust(32, b"\x00")
    stored_id = struct.pack("<8I", *id_words)
    if stored_id != computed_id:
        raise ValueError(
            f"p4 boot at LBA {start_lba}: Android boot.img SHA-1 id mismatch: "
            f"stored={stored_id[:20].hex()}, computed={computed_id[:20].hex()}"
        )

    return {
        "present": True,
        "magic": "ANDROID!",
        "header_version": header_version,
        "page_size": page_size,
        "board_name": name_raw.split(b"\x00", 1)[0].decode("utf-8", "replace"),
        "kernel_size": kernel_size,
        "kernel_addr": f"0x{kernel_addr:08x}",
        "ramdisk_size": ramdisk_size,
        "ramdisk_addr": f"0x{ramdisk_addr:08x}",
        "second_size": second_size,
        "second_addr": f"0x{second_addr:08x}",
        "tags_addr": f"0x{tags_addr:08x}",
        "id_sha1": stored_id[:20].hex(),
        "valid": True,
    }


def verify_disk_image(disk_path: Path, run_sgdisk: bool = True) -> dict[str, object]:
    """Verify full-disk image geometry, primary/backup GPT CRCs, boot0, TOC1, env, and sgdisk -v."""
    if not disk_path.is_file():
        raise FileNotFoundError(f"Disk image not found: {disk_path}")

    actual_size = disk_path.stat().st_size
    if actual_size != DISK_TOTAL_SIZE:
        raise ValueError(
            f"Disk image size mismatch: got {actual_size:,} B, expected {DISK_TOTAL_SIZE:,} B"
        )

    with disk_path.open("rb") as fh:
        # 1. Protective MBR
        fh.seek(0)
        mbr = fh.read(SECTOR_SIZE)
        if mbr[0x1FE:0x200] != b"\x55\xaa":
            raise ValueError("Protective MBR missing 0x55AA boot signature")
        part_type = mbr[0x1BE + 4]
        if part_type != 0xEE:
            raise ValueError(f"Protective MBR partition 0 type is 0x{part_type:02x}, expected 0xee")

        # 2. Primary GPT header & entries
        fh.seek(LBA_GPT_HEADER * SECTOR_SIZE)
        pri_hdr = _parse_gpt_header(fh.read(SECTOR_SIZE))
        if not pri_hdr["header_crc_valid"]:
            raise ValueError("Primary GPT header CRC32 invalid")
        if pri_hdr["current_lba"] != LBA_GPT_HEADER:
            raise ValueError(f"Primary GPT current_lba={pri_hdr['current_lba']}, expected {LBA_GPT_HEADER}")
        if pri_hdr["backup_lba"] != LBA_BACKUP_GPT_HEADER:
            raise ValueError(f"Primary GPT backup_lba={pri_hdr['backup_lba']}, expected {LBA_BACKUP_GPT_HEADER}")
        if pri_hdr["first_usable_lba"] != FIRST_USABLE_LBA:
            raise ValueError(f"Primary GPT first_usable_lba={pri_hdr['first_usable_lba']}, expected {FIRST_USABLE_LBA}")
        if pri_hdr["last_usable_lba"] != LAST_USABLE_LBA:
            raise ValueError(f"Primary GPT last_usable_lba={pri_hdr['last_usable_lba']}, expected {LAST_USABLE_LBA}")
        if pri_hdr["disk_guid"] != DISK_GUID:
            raise ValueError(f"Primary GPT disk_guid={pri_hdr['disk_guid']}, expected {DISK_GUID}")

        npe = int(pri_hdr["num_partition_entries"])
        pesz = int(pri_hdr["sizeof_partition_entry"])
        fh.seek(int(pri_hdr["partition_entries_lba"]) * SECTOR_SIZE)
        pri_entries = fh.read(npe * pesz)
        if len(pri_entries) != npe * pesz:
            raise ValueError(
                f"Primary GPT entries truncated: got {len(pri_entries)} B, expected {npe * pesz} B"
            )
        pri_entries_crc = zlib.crc32(pri_entries) & 0xFFFFFFFF
        if pri_entries_crc != pri_hdr["partition_array_crc32"]:
            raise ValueError(
                f"Primary GPT entries CRC32 mismatch: stored=0x{pri_hdr['partition_array_crc32']:08x}, "
                f"computed=0x{pri_entries_crc:08x}"
            )

        # 3. Backup GPT header & entries
        fh.seek(LBA_BACKUP_GPT_HEADER * SECTOR_SIZE)
        bak_hdr = _parse_gpt_header(fh.read(SECTOR_SIZE))
        if not bak_hdr["header_crc_valid"]:
            raise ValueError("Backup GPT header CRC32 invalid")
        if bak_hdr["current_lba"] != LBA_BACKUP_GPT_HEADER:
            raise ValueError(f"Backup GPT current_lba={bak_hdr['current_lba']}, expected {LBA_BACKUP_GPT_HEADER}")
        if bak_hdr["backup_lba"] != LBA_GPT_HEADER:
            raise ValueError(f"Backup GPT backup_lba={bak_hdr['backup_lba']}, expected {LBA_GPT_HEADER}")
        if bak_hdr["partition_entries_lba"] != LBA_BACKUP_GPT_ENTRIES:
            raise ValueError(
                f"Backup GPT partition_entries_lba={bak_hdr['partition_entries_lba']}, "
                f"expected {LBA_BACKUP_GPT_ENTRIES}"
            )
        for field in (
            "revision",
            "header_size",
            "reserved1",
            "first_usable_lba",
            "last_usable_lba",
            "disk_guid",
            "num_partition_entries",
            "sizeof_partition_entry",
            "partition_array_crc32",
        ):
            if bak_hdr[field] != pri_hdr[field]:
                raise ValueError(
                    f"Primary/Backup GPT mismatch on {field}: {pri_hdr[field]!r} vs {bak_hdr[field]!r}"
                )

        fh.seek(LBA_BACKUP_GPT_ENTRIES * SECTOR_SIZE)
        bak_entries = fh.read(npe * pesz)
        if len(bak_entries) != npe * pesz:
            raise ValueError(
                f"Backup GPT entries truncated: got {len(bak_entries)} B, expected {npe * pesz} B"
            )
        bak_entries_crc = zlib.crc32(bak_entries) & 0xFFFFFFFF
        if bak_entries_crc != bak_hdr["partition_array_crc32"]:
            raise ValueError(
                f"Backup GPT entries CRC32 mismatch: stored=0x{bak_hdr['partition_array_crc32']:08x}, "
                f"computed=0x{bak_entries_crc:08x}"
            )
        if bak_entries != pri_entries:
            raise ValueError("Backup GPT partition entry array differs from primary")

        # 4. Verify partition entries match declarative PARTITIONS
        parsed_parts: list[dict[str, object]] = []
        if npe < len(PARTITIONS):
            raise ValueError(f"GPT has only {npe} partition entries, expected at least {len(PARTITIONS)}")
        for idx, (exp_name, exp_start, exp_end, exp_guid) in enumerate(PARTITIONS):
            type_raw, uniq_raw, start_lba, end_lba, attrs, name_raw = GPT_ENTRY_STRUCT.unpack_from(
                pri_entries, idx * pesz
            )
            type_guid = uuid.UUID(bytes_le=type_raw)
            uniq_guid = uuid.UUID(bytes_le=uniq_raw)
            name = name_raw.decode("utf-16le").rstrip("\x00")
            if name != exp_name:
                raise ValueError(f"p{idx + 1} name mismatch: {name!r} != {exp_name!r}")
            if start_lba != exp_start or end_lba != exp_end:
                raise ValueError(
                    f"p{idx + 1} ({name}) LBA mismatch: {start_lba}..{end_lba} != {exp_start}..{exp_end}"
                )
            if type_guid != BASIC_DATA_TYPE_GUID:
                raise ValueError(f"p{idx + 1} ({name}) type GUID mismatch: {type_guid}")
            if str(uniq_guid) != exp_guid:
                raise ValueError(f"p{idx + 1} ({name}) unique GUID mismatch: {uniq_guid} != {exp_guid}")
            if attrs != PART_ATTR_SUNXI:
                raise ValueError(f"p{idx + 1} ({name}) attrs mismatch: 0x{attrs:016x}")
            parsed_parts.append(
                {
                    "index": idx + 1,
                    "name": name,
                    "start_lba": start_lba,
                    "end_lba": end_lba,
                    "sectors": end_lba - start_lba + 1,
                    "guid": str(uniq_guid),
                }
            )

        # 5. boot0, TOC1, env, and optional p4 Android boot.img checksums
        boot0_pri = _verify_boot0(fh, LBA_BOOT0_PRIMARY, "boot0-primary")
        boot0_bak = _verify_boot0(fh, LBA_BOOT0_BACKUP, "boot0-backup")
        toc1_pri = _verify_toc1(fh, LBA_TOC1_PRIMARY, "toc1-primary")
        toc1_bak = _verify_toc1(fh, LBA_TOC1_BACKUP, "toc1-backup")
        env_pri = _verify_env(fh, PARTITION_BY_NAME["env"][0], "env", PARTITION_BY_NAME["env"][2])
        env_red = _verify_env(
            fh, PARTITION_BY_NAME["env-redund"][0], "env-redund", PARTITION_BY_NAME["env-redund"][2]
        )
        boot_part_info = _verify_boot_part(
            fh, PARTITION_BY_NAME["boot"][0], PARTITION_BY_NAME["boot"][2]
        )

    # 6. Optional sgdisk -v check if installed
    sgdisk_result: dict[str, object]
    sgdisk_bin = shutil.which("sgdisk")
    if run_sgdisk and sgdisk_bin:
        try:
            res = subprocess.run(
                [sgdisk_bin, "-v", str(disk_path)],
                capture_output=True,
                text=True,
                check=False,
                timeout=120,
            )
        except subprocess.TimeoutExpired as exc:
            raise RuntimeError(f"sgdisk -v timed out on {disk_path}: {exc}") from exc
        if res.returncode != 0:
            raise RuntimeError(
                f"sgdisk -v failed on {disk_path} (rc={res.returncode}):\n"
                f"{res.stdout}\n{res.stderr}"
            )
        sgdisk_result = {"status": "passed", "returncode": res.returncode}
    else:
        sgdisk_result = {"status": "skipped (sgdisk not installed)"}

    return {
        "path": str(disk_path),
        "size_bytes": actual_size,
        "sectors": DISK_TOTAL_SECTORS,
        "primary_gpt_header_crc32": f"0x{pri_hdr['header_crc32']:08x}",
        "backup_gpt_header_crc32": f"0x{bak_hdr['header_crc32']:08x}",
        "partition_array_crc32": f"0x{pri_entries_crc:08x}",
        "partitions": parsed_parts,
        "boot0_primary": boot0_pri,
        "boot0_backup": boot0_bak,
        "toc1_primary": toc1_pri,
        "toc1_backup": toc1_bak,
        "env": env_pri,
        "env_redund": env_red,
        "boot": boot_part_info,
        "sgdisk": sgdisk_result,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--verify",
        type=Path,
        default=None,
        help="Verify an existing whole-disk image without assembling",
    )
    parser.add_argument("--reserved-gpt", type=Path, default=None, help="Path to reserved-gpt.bin (37,748,736 B)")
    parser.add_argument("--boot-resource", type=Path, default=None, help="Path to boot-resource.part (35,264,512 B)")
    parser.add_argument("--env", type=Path, default=None, help="Path to env.part / env.bin (1,048,576 B)")
    parser.add_argument("--env-redund", type=Path, default=None, help="Optional env-redund.part (defaults to --env)")
    parser.add_argument(
        "--boot",
        "--boot-part",
        dest="boot",
        type=Path,
        default=None,
        help="Optional boot.part (36,044,800 B; zeroed if omitted)",
    )
    parser.add_argument("--dsp0", type=Path, default=None, help="Path to dsp0.part (1,048,576 B)")
    parser.add_argument("--rootfs", type=Path, default=None, help="Path to rootfs.ext4 (1,342,177,280 B)")
    parser.add_argument("--udisk", type=Path, default=None, help="Path to udisk.ext4 (6,363,784,704 B)")
    parser.add_argument("-o", "--output", type=Path, default=None, help="Output sparse whole-disk image path")
    parser.add_argument("--no-verify", action="store_true", help="Skip post-assembly verification")
    parser.add_argument("--json", action="store_true", help="Print verification report as JSON")
    args = parser.parse_args(argv)

    if args.verify is not None:
        report = verify_disk_image(args.verify)
        if args.json:
            print(json.dumps(report, indent=2))
        else:
            print(
                f"PASS: {args.verify} ({report['size_bytes']:,} B, "
                f"primary/backup GPT CRCs valid, boot0={report['boot0_primary']['checksum']}, "
                f"toc1={report['toc1_primary']['checksum']}/{report['toc1_backup']['checksum']}, "
                f"env={report['env']['crc32']}, sgdisk={report['sgdisk']['status']})"
            )
        return 0

    required = {
        "--reserved-gpt": args.reserved_gpt,
        "--boot-resource": args.boot_resource,
        "--env": args.env,
        "--dsp0": args.dsp0,
        "--rootfs": args.rootfs,
        "--udisk": args.udisk,
        "-o/--output": args.output,
    }
    missing = [flag for flag, val in required.items() if val is None]
    if missing:
        parser.error(f"Assembly requires: {', '.join(missing)} (or pass --verify <disk.img>)")

    asm_report = assemble_disk_image(
        output_path=args.output,
        reserved_gpt=args.reserved_gpt,
        boot_resource=args.boot_resource,
        env=args.env,
        env_redund=args.env_redund,
        boot=args.boot,
        dsp0=args.dsp0,
        rootfs=args.rootfs,
        udisk=args.udisk,
    )
    if not args.json:
        print(
            f"Wrote {args.output} ({asm_report['size_bytes']:,} B logical, "
            f"{asm_report['allocated_bytes'] / (1024 * 1024):.1f} MiB allocated on disk)"
        )

    if args.no_verify:
        if args.json:
            print(json.dumps(asm_report, indent=2))
    else:
        ver_report = verify_disk_image(args.output)
        if args.json:
            print(json.dumps(ver_report, indent=2))
        else:
            print(
                f"PASS: verified primary/backup GPT, boot0={ver_report['boot0_primary']['checksum']}, "
                f"toc1={ver_report['toc1_primary']['checksum']}/{ver_report['toc1_backup']['checksum']}, "
                f"env={ver_report['env']['crc32']}, sgdisk={ver_report['sgdisk']['status']}"
            )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
