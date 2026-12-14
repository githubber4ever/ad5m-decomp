#!/usr/bin/env python3
"""Deterministic pure-Python Android boot.img (v0) builder for FlashForge AD5M p4 (`boot`).

Builds a standard AOSP Android boot-image v0 (`ANDROID!` magic) targeting the
FlashForge AD5M / AD5M Pro `mmcblk0p4` partition:
  - Partition slot:  p4 (`boot`), LBA 146,700..217,099 (70,400 sectors = 36,044,800 B)
  - Stock header:    page_size=2048, board="sun8i_arm", header_version=0, os_version=0,
                     kernel_addr=0x40008000, ramdisk_addr=0x41000000,
                     second_addr=0x40f00000, tags_addr=0x40000100, cmdline=""
  - Checksum:        standard AOSP v0 SHA-1 `id` over (kernel, ramdisk, second) + lengths
  - Initramfs:       rootless pure-Python deterministic SVR4 `newc` cpio.gz with fixed
                     uid=0/gid=0 and deterministic mtime (0 or SOURCE_DATE_EPOCH)

Output is compatible with `tools/build/unpack-android-bootimg.py` and (when built with
`--pad-partition`) directly accepted by `tools/build/build-stock-disk-image.py --boot-part`.
"""

from __future__ import annotations

import argparse
import gzip
import hashlib
import json
import os
from pathlib import Path
import stat
import struct


# Android boot-image v0 header (AOSP `boot_img_hdr_v0`, 1632 bytes)
ANDROID_MAGIC = b"ANDROID!"
HEADER_FMT = "<8sIIIIIIIIII16s512s8I1024s"
HEADER_SIZE = struct.calcsize(HEADER_FMT)
assert HEADER_SIZE == 1632, HEADER_SIZE

# Stock FlashForge AD5M mmcblk0p4 header defaults (captured from stock eMMC dump)
STOCK_BOARD_NAME = "sun8i_arm"
STOCK_PAGE_SIZE = 2048
STOCK_KERNEL_ADDR = 0x40008000
STOCK_RAMDISK_ADDR = 0x41000000
STOCK_SECOND_ADDR = 0x40F00000
STOCK_TAGS_ADDR = 0x40000100
STOCK_HEADER_VERSION = 0
STOCK_OS_VERSION = 0
STOCK_CMDLINE = ""
STOCK_EXTRA_CMDLINE = ""

# eMMC p4 (`boot`) partition geometry (from docs/board-notes/partition-map.md)
SECTOR_SIZE = 512
BOOT_PART_START_LBA = 146700
BOOT_PART_SECTORS = 70400
BOOT_PART_SIZE = BOOT_PART_SECTORS * SECTOR_SIZE  # 36,044,800 B

# Default minimal rescue /init script for Android-boot fallback
DEFAULT_RESCUE_INIT = (
    b"#!/bin/sh\n"
    b"export PATH=/bin:/sbin:/usr/bin:/usr/sbin\n"
    b"mount -t proc proc /proc 2>/dev/null || true\n"
    b"mount -t sysfs sysfs /sys 2>/dev/null || true\n"
    b"mount -t devtmpfs devtmpfs /dev 2>/dev/null || true\n"
    b"\n"
    b"ROOT_DEV=\"/dev/mmcblk0p6\"\n"
    b"for arg in $(cat /proc/cmdline 2>/dev/null); do\n"
    b"    case \"$arg\" in\n"
    b"        root=*) ROOT_DEV=\"${arg#root=}\" ;;\n"
    b"    esac\n"
    b"done\n"
    b"\n"
    b"if mount -o rw \"$ROOT_DEV\" /mnt/root 2>/dev/null; then\n"
    b"    if [ -x /mnt/root/sbin/init ]; then\n"
    b"        exec switch_root /mnt/root /sbin/init\n"
    b"    elif [ -x /mnt/root/init ]; then\n"
    b"        exec switch_root /mnt/root /init\n"
    b"    fi\n"
    b"fi\n"
    b"\n"
    b"echo \"[ad5m-rescue] dropping to rescue shell\"\n"
    b"exec /bin/sh\n"
)

RESCUE_DIRS = (
    "bin",
    "dev",
    "etc",
    "mnt",
    "mnt/root",
    "proc",
    "sbin",
    "sys",
    "tmp",
)

RESCUE_BUSYBOX_APPLETS = (
    ("bin/sh", "busybox"),
    ("bin/cat", "busybox"),
    ("bin/echo", "busybox"),
    ("bin/mkdir", "busybox"),
    ("bin/mount", "busybox"),
    ("bin/sleep", "busybox"),
    ("bin/umount", "busybox"),
    ("sbin/init", "../bin/busybox"),
    ("sbin/switch_root", "../bin/busybox"),
)


def align_up(n: int, align: int) -> int:
    if align <= 0:
        raise ValueError(f"alignment must be positive, got {align}")
    if n < 0:
        raise ValueError(f"cannot align negative value, got {n}")
    return ((n + align - 1) // align) * align


def _validate_mtime(mtime: int) -> int:
    if not 0 <= mtime <= 0xFFFFFFFF:
        raise ValueError(f"mtime out of range (0..4294967295): {mtime}")
    return mtime


def _pad4(data: bytes) -> bytes:
    rem = len(data) % 4
    return data if rem == 0 else data + b"\x00" * (4 - rem)


def _cpio_newc_entry(
    name: str,
    mode: int,
    data: bytes,
    *,
    ino: int,
    mtime: int,
    nlink: int,
) -> bytes:
    """Encode a single SVR4 `newc` (070701) CPIO archive entry."""
    _validate_mtime(mtime)
    name_bytes = name.encode("utf-8") + b"\x00"
    header = (
        f"070701"
        f"{ino & 0xFFFFFFFF:08x}"
        f"{mode & 0xFFFFFFFF:08x}"
        f"{0:08x}"  # uid = 0
        f"{0:08x}"  # gid = 0
        f"{nlink & 0xFFFFFFFF:08x}"
        f"{mtime & 0xFFFFFFFF:08x}"
        f"{len(data) & 0xFFFFFFFF:08x}"
        f"{0:08x}"  # devmajor
        f"{0:08x}"  # devminor
        f"{0:08x}"  # rdevmajor
        f"{0:08x}"  # rdevminor
        f"{len(name_bytes) & 0xFFFFFFFF:08x}"
        f"{0:08x}"  # check (unused in newc)
    ).encode("ascii")
    assert len(header) == 110
    return _pad4(header + name_bytes) + _pad4(data)


def build_cpio_newc(entries: list[tuple[str, int, bytes]], *, mtime: int = 0) -> bytes:
    """Build a deterministic SVR4 `newc` CPIO archive from (path, mode, data) tuples.

    Paths are normalized to relative POSIX paths without leading `/` and sorted
    lexicographically. All entries use uid=0, gid=0, sequential inodes, and fixed `mtime`.
    """
    _validate_mtime(mtime)
    normalized: list[tuple[str, int, bytes]] = []
    seen: set[str] = set()
    for raw_name, mode, data in entries:
        if "\x00" in raw_name:
            raise ValueError(f"cpio entry name must not contain NUL: {raw_name!r}")
        if not raw_name.strip("/"):
            continue
        parts = [p for p in Path(raw_name).parts if p not in ("/", ".", "")]
        name = "/".join(parts)
        if not name:
            continue
        if ".." in parts:
            raise ValueError(f"Refusing path traversal in cpio entry: {raw_name!r}")
        if stat.S_ISDIR(mode) and data:
            raise ValueError(f"Directory cpio entry must not carry data: {raw_name!r}")
        if name in seen or name == "TRAILER!!!":
            raise ValueError(f"Duplicate cpio entry: {name!r}")
        seen.add(name)
        normalized.append((name, mode, data))

    normalized.sort(key=lambda item: item[0])

    chunks: list[bytes] = []
    for idx, (name, mode, data) in enumerate(normalized, start=1):
        is_dir = stat.S_ISDIR(mode)
        payload = b"" if is_dir else data
        nlink = 2 if is_dir else 1
        chunks.append(
            _cpio_newc_entry(
                name,
                mode,
                payload,
                ino=idx,
                mtime=mtime,
                nlink=nlink,
            )
        )

    # Standard TRAILER!!! record
    chunks.append(
        _cpio_newc_entry(
            "TRAILER!!!",
            0,
            b"",
            ino=0,
            mtime=0,
            nlink=1,
        )
    )

    raw = b"".join(chunks)
    # Pad archive to 512-byte block boundary (matches GNU/BSD cpio convention)
    padded_len = align_up(len(raw), 512)
    return raw.ljust(padded_len, b"\x00")


def compress_cpio_gz(cpio_bytes: bytes, *, mtime: int = 0) -> bytes:
    """Deterministically gzip-compress a CPIO archive with fixed mtime and no filename."""
    return gzip.compress(cpio_bytes, compresslevel=9, mtime=_validate_mtime(mtime))


def build_initramfs_from_dir(root_dir: Path, *, mtime: int = 0) -> bytes:
    """Pack a directory tree rootlessly into a deterministic `newc` cpio.gz initramfs."""
    if not root_dir.is_dir():
        raise FileNotFoundError(f"initramfs directory not found: {root_dir}")

    entries: list[tuple[str, int, bytes]] = []
    for dirpath, dirnames, filenames in os.walk(root_dir, followlinks=False):
        dirnames.sort()
        filenames.sort()
        cur_dir = Path(dirpath)
        rel_dir = cur_dir.relative_to(root_dir)
        if rel_dir != Path("."):
            st = os.lstat(cur_dir)
            mode = stat.S_IFDIR | stat.S_IMODE(st.st_mode)
            entries.append((rel_dir.as_posix(), mode, b""))

        for fname in filenames:
            fpath = cur_dir / fname
            rel_path = fpath.relative_to(root_dir).as_posix()
            st = os.lstat(fpath)
            if stat.S_ISLNK(st.st_mode):
                target = os.readlink(fpath).encode("utf-8")
                entries.append((rel_path, stat.S_IFLNK | 0o777, target))
            elif stat.S_ISREG(st.st_mode):
                mode = stat.S_IFREG | stat.S_IMODE(st.st_mode)
                entries.append((rel_path, mode, fpath.read_bytes()))
            else:
                raise ValueError(f"Unsupported special file in initramfs dir: {fpath}")

        # Also handle symlinked directories (os.walk puts them in dirnames when followlinks=False)
        for dname in list(dirnames):
            dpath = cur_dir / dname
            st = os.lstat(dpath)
            if stat.S_ISLNK(st.st_mode):
                rel_path = dpath.relative_to(root_dir).as_posix()
                target = os.readlink(dpath).encode("utf-8")
                entries.append((rel_path, stat.S_IFLNK | 0o777, target))
                dirnames.remove(dname)

    cpio_bytes = build_cpio_newc(entries, mtime=mtime)
    return compress_cpio_gz(cpio_bytes, mtime=mtime)


def build_rescue_initramfs(
    *,
    busybox_path: Path | None = None,
    init_script: bytes | None = None,
    mtime: int = 0,
) -> bytes:
    """Build a minimal deterministic rescue initramfs (`cpio.gz`) in pure Python."""
    entries: list[tuple[str, int, bytes]] = []
    for d in RESCUE_DIRS:
        entries.append((d, stat.S_IFDIR | 0o755, b""))

    script = DEFAULT_RESCUE_INIT if init_script is None else init_script
    entries.append(("init", stat.S_IFREG | 0o755, script))

    if busybox_path is not None:
        if not busybox_path.is_file():
            raise FileNotFoundError(f"busybox binary not found: {busybox_path}")
        entries.append(("bin/busybox", stat.S_IFREG | 0o755, busybox_path.read_bytes()))
        for link_path, target in RESCUE_BUSYBOX_APPLETS:
            entries.append((link_path, stat.S_IFLNK | 0o777, target.encode("utf-8")))

    cpio_bytes = build_cpio_newc(entries, mtime=mtime)
    return compress_cpio_gz(cpio_bytes, mtime=mtime)


def compute_bootimg_id(kernel: bytes, ramdisk: bytes, second: bytes) -> bytes:
    """Compute the standard AOSP Android bootimg v0 SHA-1 `id` field (32 bytes, zero-padded)."""
    sha = hashlib.sha1()
    sha.update(kernel)
    sha.update(struct.pack("<I", len(kernel)))
    sha.update(ramdisk)
    sha.update(struct.pack("<I", len(ramdisk)))
    sha.update(second)
    sha.update(struct.pack("<I", len(second)))
    return sha.digest().ljust(32, b"\x00")


def build_boot_image(
    kernel: bytes,
    ramdisk: bytes = b"",
    second: bytes = b"",
    *,
    page_size: int = STOCK_PAGE_SIZE,
    kernel_addr: int = STOCK_KERNEL_ADDR,
    ramdisk_addr: int = STOCK_RAMDISK_ADDR,
    second_addr: int = STOCK_SECOND_ADDR,
    tags_addr: int = STOCK_TAGS_ADDR,
    board_name: str = STOCK_BOARD_NAME,
    cmdline: str = STOCK_CMDLINE,
    extra_cmdline: str = STOCK_EXTRA_CMDLINE,
    header_version: int = STOCK_HEADER_VERSION,
    os_version: int = STOCK_OS_VERSION,
    pad_partition: bool = False,
    partition_size: int = BOOT_PART_SIZE,
) -> bytes:
    """Pack kernel + optional ramdisk + optional second/DTB into an Android boot.img v0."""
    if not kernel:
        raise ValueError("kernel payload must not be empty")
    if page_size < HEADER_SIZE or page_size > 1 << 20 or (page_size & (page_size - 1)) != 0:
        raise ValueError(
            f"page_size must be a power of 2 between {HEADER_SIZE} and {1 << 20}, got {page_size}"
        )
    if header_version != 0:
        raise ValueError(f"only Android boot header_version=0 is supported, got {header_version}")
    for label, value in (
        ("kernel_addr", kernel_addr),
        ("ramdisk_addr", ramdisk_addr),
        ("second_addr", second_addr),
        ("tags_addr", tags_addr),
        ("os_version", os_version),
    ):
        if not 0 <= value <= 0xFFFFFFFF:
            raise ValueError(f"{label} must be in 0..4294967295, got {value}")

    name_bytes = board_name.encode("utf-8")
    if len(name_bytes) >= 16:
        raise ValueError(f"board_name must be < 16 UTF-8 bytes, got {len(name_bytes)}")
    name_padded = name_bytes.ljust(16, b"\x00")

    if "\x00" in cmdline or "\x00" in extra_cmdline or "\x00" in board_name:
        raise ValueError("cmdline, extra_cmdline and board_name must not contain NUL")
    cmd_bytes = cmdline.encode("utf-8")
    extra_bytes = extra_cmdline.encode("utf-8")
    if not extra_bytes and len(cmd_bytes) > 511:
        split = 511
        while (cmd_bytes[split] & 0xC0) == 0x80:
            split -= 1
        extra_bytes = cmd_bytes[split:]
        cmd_bytes = cmd_bytes[:split]
    if len(cmd_bytes) >= 512:
        raise ValueError(f"cmdline must be < 512 UTF-8 bytes, got {len(cmd_bytes)}")
    if len(extra_bytes) >= 1024:
        raise ValueError(f"extra_cmdline must be < 1024 UTF-8 bytes, got {len(extra_bytes)}")
    cmd_padded = cmd_bytes.ljust(512, b"\x00")
    extra_padded = extra_bytes.ljust(1024, b"\x00")

    id_bytes = compute_bootimg_id(kernel, ramdisk, second)
    id_words = struct.unpack("<8I", id_bytes)

    header = struct.pack(
        HEADER_FMT,
        ANDROID_MAGIC,
        len(kernel),
        kernel_addr,
        len(ramdisk),
        ramdisk_addr,
        len(second),
        second_addr,
        tags_addr,
        page_size,
        header_version,
        os_version,
        name_padded,
        cmd_padded,
        *id_words,
        extra_padded,
    )
    assert len(header) == HEADER_SIZE

    parts = [
        header.ljust(page_size, b"\x00"),
        kernel.ljust(align_up(len(kernel), page_size), b"\x00"),
    ]
    if ramdisk:
        parts.append(ramdisk.ljust(align_up(len(ramdisk), page_size), b"\x00"))
    if second:
        parts.append(second.ljust(align_up(len(second), page_size), b"\x00"))

    image = b"".join(parts)
    if pad_partition:
        if len(image) > partition_size:
            raise ValueError(
                f"boot.img ({len(image):,} B) exceeds p4 partition size ({partition_size:,} B)"
            )
        image = image.ljust(partition_size, b"\x00")
    return image


def verify_boot_image(data: bytes) -> dict[str, object]:
    """Parse and validate an Android boot.img v0 buffer including its SHA-1 `id` checksum."""
    if len(data) < HEADER_SIZE:
        raise ValueError(f"boot image too small for header: {len(data)} < {HEADER_SIZE}")

    fields = struct.unpack_from(HEADER_FMT, data, 0)
    (
        magic,
        kernel_size,
        kernel_addr,
        ramdisk_size,
        ramdisk_addr,
        second_size,
        second_addr,
        tags_addr,
        page_size,
        header_version,
        os_version,
        name_raw,
        cmdline_raw,
        *id_words_and_extra,
    ) = fields
    id_words = id_words_and_extra[:8]
    extra_raw = id_words_and_extra[8]

    if magic != ANDROID_MAGIC:
        raise ValueError(f"Invalid Android boot magic: {magic!r}")
    if kernel_size == 0:
        raise ValueError("Invalid Android boot image: kernel_size must not be 0")
    if page_size < HEADER_SIZE or page_size > 1 << 20 or (page_size & (page_size - 1)) != 0:
        raise ValueError(f"Invalid page_size: {page_size}")
    if header_version != 0:
        raise ValueError(f"Invalid header_version: {header_version} (only v0 supported)")

    kernel_off = page_size
    ramdisk_off = kernel_off + align_up(kernel_size, page_size)
    second_off = ramdisk_off + align_up(ramdisk_size, page_size)
    min_size = second_off + align_up(second_size, page_size)
    if len(data) < min_size:
        raise ValueError(f"Truncated boot image: {len(data)} < {min_size}")

    kernel = data[kernel_off : kernel_off + kernel_size]
    ramdisk = data[ramdisk_off : ramdisk_off + ramdisk_size]
    second = data[second_off : second_off + second_size]

    stored_id = struct.pack("<8I", *id_words)
    computed_id = compute_bootimg_id(kernel, ramdisk, second)
    if stored_id != computed_id:
        raise ValueError(
            f"Android boot.img SHA-1 id mismatch: "
            f"stored={stored_id[:20].hex()}, computed={computed_id[:20].hex()}"
        )

    return {
        "magic": magic.decode("ascii"),
        "header_version": header_version,
        "os_version": f"0x{os_version:x}",
        "page_size": page_size,
        "board_name": name_raw.rstrip(b"\x00").decode("utf-8", "replace"),
        "cmdline": cmdline_raw.rstrip(b"\x00").decode("utf-8", "replace"),
        "extra_cmdline": extra_raw.rstrip(b"\x00").decode("utf-8", "replace"),
        "kernel_size": kernel_size,
        "kernel_addr": f"0x{kernel_addr:08x}",
        "ramdisk_size": ramdisk_size,
        "ramdisk_addr": f"0x{ramdisk_addr:08x}",
        "second_size": second_size,
        "second_addr": f"0x{second_addr:08x}",
        "tags_addr": f"0x{tags_addr:08x}",
        "id_sha1": stored_id[:20].hex(),
        "id_valid": True,
        "image_size": len(data),
        "payload_end": min_size,
    }


def _parse_int(value: str) -> int:
    return int(value, 0)


def _default_mtime() -> int:
    raw = os.environ.get("SOURCE_DATE_EPOCH", "0").strip()
    if not raw:
        return 0
    try:
        value = int(raw)
    except ValueError:
        raise ValueError(f"invalid SOURCE_DATE_EPOCH: {raw!r}") from None
    if not 0 <= value <= 0xFFFFFFFF:
        raise ValueError(f"SOURCE_DATE_EPOCH out of range (0..4294967295): {value}")
    return value


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--kernel", type=Path, required=True, help="Path to kernel zImage or Image")
    parser.add_argument(
        "--dtb",
        "--second",
        dest="second",
        type=Path,
        default=None,
        help="Optional sunxi.dtb / second-stage payload",
    )

    ramdisk_grp = parser.add_mutually_exclusive_group()
    ramdisk_grp.add_argument(
        "--ramdisk",
        type=Path,
        default=None,
        help="Path to pre-built ramdisk (e.g. initramfs.cpio.gz)",
    )
    ramdisk_grp.add_argument(
        "--initramfs-dir",
        type=Path,
        default=None,
        help="Directory to pack rootlessly into a deterministic cpio.gz initramfs",
    )
    ramdisk_grp.add_argument(
        "--busybox",
        type=Path,
        default=None,
        help="Build minimal rescue initramfs containing /init and /bin/busybox (+ applets)",
    )
    ramdisk_grp.add_argument(
        "--no-ramdisk",
        action="store_true",
        help="Omit ramdisk (ramdisk_size=0)",
    )

    parser.add_argument("--board-name", default=STOCK_BOARD_NAME, help=f"Board name (default: {STOCK_BOARD_NAME})")
    parser.add_argument("--page-size", type=_parse_int, default=STOCK_PAGE_SIZE, help=f"Page size (default: {STOCK_PAGE_SIZE})")
    parser.add_argument("--kernel-addr", type=_parse_int, default=STOCK_KERNEL_ADDR, help=f"Kernel load address (default: 0x{STOCK_KERNEL_ADDR:08x})")
    parser.add_argument("--ramdisk-addr", type=_parse_int, default=STOCK_RAMDISK_ADDR, help=f"Ramdisk load address (default: 0x{STOCK_RAMDISK_ADDR:08x})")
    parser.add_argument("--second-addr", type=_parse_int, default=STOCK_SECOND_ADDR, help=f"Second/DTB load address (default: 0x{STOCK_SECOND_ADDR:08x})")
    parser.add_argument("--tags-addr", type=_parse_int, default=STOCK_TAGS_ADDR, help=f"Tags/ATAGs address (default: 0x{STOCK_TAGS_ADDR:08x})")
    parser.add_argument("--cmdline", default=STOCK_CMDLINE, help="Kernel cmdline in header (stock default: empty)")
    parser.add_argument("--extra-cmdline", default=STOCK_EXTRA_CMDLINE, help="Extra cmdline in header (default: empty)")
    parser.add_argument("--header-version", type=_parse_int, default=STOCK_HEADER_VERSION, help="Android boot header version (default: 0)")
    parser.add_argument("--os-version", type=_parse_int, default=STOCK_OS_VERSION, help="Android OS version field (default: 0)")
    parser.add_argument(
        "--mtime",
        type=int,
        default=None,
        help="Fixed mtime for cpio.gz initramfs (default: SOURCE_DATE_EPOCH or 0)",
    )
    parser.add_argument(
        "--pad-partition",
        action="store_true",
        help=f"Zero-pad output to exact p4 partition size ({BOOT_PART_SIZE:,} B)",
    )
    parser.add_argument("-o", "--output", type=Path, required=True, help="Output boot.img or boot.part path")
    parser.add_argument("--json", action="store_true", help="Print build metadata as JSON")
    args = parser.parse_args(argv)

    if args.mtime is None:
        try:
            mtime = _default_mtime()
        except ValueError as exc:
            parser.error(str(exc))
    else:
        try:
            mtime = _validate_mtime(args.mtime)
        except ValueError as exc:
            parser.error(str(exc))

    if not args.kernel.is_file():
        parser.error(f"kernel file not found: {args.kernel}")
    kernel_bytes = args.kernel.read_bytes()

    second_bytes = b""
    if args.second is not None:
        if not args.second.is_file():
            parser.error(f"dtb/second file not found: {args.second}")
        second_bytes = args.second.read_bytes()

    if args.no_ramdisk:
        ramdisk_bytes = b""
    elif args.ramdisk is not None:
        if not args.ramdisk.is_file():
            parser.error(f"ramdisk file not found: {args.ramdisk}")
        ramdisk_bytes = args.ramdisk.read_bytes()
    elif args.initramfs_dir is not None:
        ramdisk_bytes = build_initramfs_from_dir(args.initramfs_dir, mtime=mtime)
    else:
        ramdisk_bytes = build_rescue_initramfs(busybox_path=args.busybox, mtime=mtime)

    image = build_boot_image(
        kernel=kernel_bytes,
        ramdisk=ramdisk_bytes,
        second=second_bytes,
        page_size=args.page_size,
        kernel_addr=args.kernel_addr,
        ramdisk_addr=args.ramdisk_addr,
        second_addr=args.second_addr,
        tags_addr=args.tags_addr,
        board_name=args.board_name,
        cmdline=args.cmdline,
        extra_cmdline=args.extra_cmdline,
        header_version=args.header_version,
        os_version=args.os_version,
        pad_partition=args.pad_partition,
    )

    info = verify_boot_image(image)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(image)
    info["output"] = str(args.output)
    info["sha256"] = hashlib.sha256(image).hexdigest()
    info["pad_partition"] = args.pad_partition

    if args.json:
        print(json.dumps(info, indent=2))
    else:
        print(
            f"Wrote {args.output} ({len(image):,} B, "
            f"kernel={info['kernel_size']:,} B, ramdisk={info['ramdisk_size']:,} B, "
            f"second={info['second_size']:,} B, id={info['id_sha1'][:12]}..., "
            f"sha256={info['sha256'][:12]}...)"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
