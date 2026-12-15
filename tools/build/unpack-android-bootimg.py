#!/usr/bin/env python3
"""
unpack-android-bootimg.py — minimal Android boot-image v0 unpacker.

The FlashForge AD5M Pro's mmcblk0p4 carries kernel + dtb + ramdisk + cmdline in
the standard Android boot-image format (the boot.md §1 cmdline confirms
"ANDROID! image format"). This is a no-dep Python replacement for `abootimg`
that handles the v0 header (`header_version == 0`), which is what FlashForge's
stock 2018.05 vendor U-Boot expects.

Header layout (v0): include/uapi/linux/android_boot.h equivalent.

Outputs into <outdir>:
  kernel        page-aligned slice
  ramdisk       page-aligned slice (or empty file if size==0)
  second        page-aligned slice (DTB on some FF builds; or empty)
  bootimg.cfg   key=value: cmdline, pagesize, kernel_addr, ramdisk_addr, ...
"""

from __future__ import annotations
import os
import stat
import struct
import sys
from pathlib import Path


# Android boot-image v0 header (AOSP `boot_img_hdr_v0` from include/bootimg/bootimg.h)
#   magic[8] kernel_size kernel_addr
#   ramdisk_size ramdisk_addr
#   second_size second_addr
#   tags_addr page_size header_version os_version
#   name[16] cmdline[512] id[8 × u32] extra_cmdline[1024]
HEADER_FMT = "<8sIIIIIIIIII16s512s8I1024s"
HEADER_SIZE = struct.calcsize(HEADER_FMT)
# 8 (magic) + 40 (10 × uint32) + 16 (name) + 512 (cmdline)
#   + 32 (8 × uint32 id) + 1024 (extra_cmdline) = 1632 bytes
assert HEADER_SIZE == 1632, HEADER_SIZE


def align_up(n: int, page: int) -> int:
    return ((n + page - 1) // page) * page


def _write_output(path: Path, data: bytes, input_id: tuple[int, int] | None = None) -> None:
    """Write via O_NOFOLLOW+fstat so a symlink swapped in after the
    pre-check cannot redirect the write (TOCTOU). If input_id is given,
    also refuse when the opened file is the input image itself (a
    hardlink swapped in after the pre-check). Raises OSError."""
    # No O_TRUNC at open: fstat/input-inode checks must pass before the
    # file is truncated, or a hardlink swapped in after the pre-check
    # would already have emptied the input image when the check fires.
    flags = os.O_WRONLY | os.O_CREAT
    if hasattr(os, "O_NOFOLLOW"):
        flags |= os.O_NOFOLLOW
    fd = os.open(path, flags, 0o644)
    try:
        opened = os.fstat(fd)
        if not stat.S_ISREG(opened.st_mode):
            raise OSError(f"cannot write {path}: not a regular file")
        if input_id is not None and (opened.st_dev, opened.st_ino) == input_id:
            raise OSError(f"output {path.name} would overwrite input image")
        os.ftruncate(fd, 0)
        with os.fdopen(fd, "wb") as stream:
            fd = -1
            stream.write(data)
    finally:
        if fd >= 0:
            os.close(fd)


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        sys.stderr.write(f"usage: {argv[0]} <boot.img> <outdir>\n")
        return 2

    boot_img, outdir = argv[1], Path(argv[2])
    try:
        img_file = open(boot_img, "rb")
    except OSError as exc:
        sys.stderr.write(f"ERROR: cannot open {boot_img}: {exc.strerror or exc}\n")
        return 1

    with img_file as f:
        img_size = os.fstat(f.fileno()).st_size
        hdr = f.read(HEADER_SIZE)
        if len(hdr) != HEADER_SIZE:
            sys.stderr.write("ERROR: short read on header\n")
            return 1

        fields = struct.unpack(HEADER_FMT, hdr)
        (
            magic,
            kernel_size, kernel_addr,
            ramdisk_size, ramdisk_addr,
            second_size, second_addr,
            tags_addr,
            page_size,
            header_version,
            os_version,
            name,
            cmdline,
            *id_words_and_extra,
        ) = fields
        # The trailing 8 × uint32 id[] + 1024-byte extra_cmdline come back as 9 values.
        _id_words = id_words_and_extra[:8]
        extra_cmdline = id_words_and_extra[8]

        if magic != b"ANDROID!":
            sys.stderr.write(f"ERROR: bad magic {magic!r}\n")
            return 1

        if page_size < HEADER_SIZE or page_size & (page_size - 1):
            sys.stderr.write(f"ERROR: invalid page_size {page_size}\n")
            return 1

        if header_version != 0:
            sys.stderr.write(f"ERROR: unsupported header_version {header_version} (only v0)\n")
            return 1

        if kernel_size == 0:
            sys.stderr.write("ERROR: invalid kernel_size 0\n")
            return 1

        # Fixed-size C strings: stop at first NUL, ignore any trailing junk.
        name = name.split(b"\x00", 1)[0].decode("utf-8", "replace")
        cmdline = cmdline.split(b"\x00", 1)[0].decode("utf-8", "replace")
        extra_cmdline = extra_cmdline.split(b"\x00", 1)[0].decode("utf-8", "replace")
        # bootimg.cfg is line-oriented key=value; reject control characters
        # that would forge extra keys instead of writing an ambiguous cfg.
        # The source path is written on the cfg's first line, so it needs
        # the same check (a newline in the filename would forge cfg keys).
        # Reject every character str.splitlines() treats as a line boundary
        # (C0 controls, DEL/C1 controls incl. NEL, U+2028/U+2029), not only
        # ASCII controls: a UTF-8 U+2028 in cmdline otherwise forges a cfg key.
        for label, value in (("name", name), ("cmdline", cmdline),
                             ("extra_cmdline", extra_cmdline),
                             ("boot_img path", boot_img)):
            if any(c in "\x1c\x1d\x1e\x85\u2028\u2029" or ord(c) < 0x20
                   or 0x7f <= ord(c) <= 0x9f for c in value):
                sys.stderr.write(f"ERROR: invalid control character in {label}\n")
                return 1

        # Reject slices extending past EOF before allocating/reading them.
        # Every present slice except the last must be followed by its full
        # page padding, and the last present slice by its raw bytes: this
        # covers the aligned end of every slice except the last present
        # one, whose trailing padding may be absent (covers kernel-only,
        # kernel+ramdisk, and kernel+second truncations alike).
        kernel_off = page_size
        ramdisk_off = kernel_off + align_up(kernel_size, page_size)
        second_off = ramdisk_off + align_up(ramdisk_size, page_size)
        total_size = (
            second_off + second_size
            if second_size
            else (ramdisk_off + ramdisk_size
                  if ramdisk_size
                  else kernel_off + kernel_size)
        )
        if total_size > img_size:
            sys.stderr.write(
                f"ERROR: image truncated: slices need {total_size} bytes, "
                f"file has {img_size}\n"
            )
            return 1

        # Reject outputs that resolve to the input image itself: writing
        # the first slice would truncate the file later slices read from.
        # A pre-created output hardlinked to the input has a different
        # path but the same inode, so compare (st_dev, st_ino) as well:
        # otherwise the write clobbers the input and bootsize (re-stat'ed
        # after the writes below) would report the truncated size.
        input_real = os.path.realpath(boot_img)
        input_stat = os.stat(boot_img)
        for output_name in ("kernel", "ramdisk", "second", "bootimg.cfg"):
            output_path = outdir / output_name
            same_file = os.path.realpath(output_path) == input_real
            if not same_file and output_path.exists():
                try:
                    out_stat = os.stat(output_path)
                except OSError:
                    out_stat = None
                same_file = (
                    out_stat is not None
                    and (out_stat.st_dev, out_stat.st_ino)
                    == (input_stat.st_dev, input_stat.st_ino)
                )
            if same_file:
                sys.stderr.write(
                    f"ERROR: output {output_name} would overwrite input image\n"
                )
                return 1

        try:
            outdir.mkdir(parents=True, exist_ok=True)
        except OSError as exc:
            sys.stderr.write(f"ERROR: cannot create output directory {outdir}: {exc}\n")
            return 1

        # Print header summary
        sys.stderr.write(
            f"[unpack] magic={magic.decode('ascii', 'replace')} ver={header_version} "
            f"page={page_size} kernel={kernel_size} ramdisk={ramdisk_size} "
            f"second={second_size} tags=0x{tags_addr:x}\n"
        )
        sys.stderr.write(f"[unpack] name={name!r}\n")
        sys.stderr.write(f"[unpack] cmdline={cmdline!r}\n")
        if extra_cmdline:
            sys.stderr.write(f"[unpack] extra_cmdline={extra_cmdline!r}\n")

        # Read every slice fully before writing any output, so a short
        # read or unwritable later slice cannot leave earlier outputs
        # (e.g. kernel) clobbered with no bootimg.cfg beside them.
        slices: list[tuple[Path, bytes]] = []
        for out_name, off, size in (
            ("kernel", kernel_off, kernel_size),
            ("ramdisk", ramdisk_off, ramdisk_size),
            ("second", second_off, second_size),
        ):
            f.seek(off)
            data = f.read(size) if size else b""
            if len(data) != size:
                sys.stderr.write(f"ERROR: short read on {out_name}: expected {size} bytes at {off}, got {len(data)}\n")
                return 1
            slices.append((outdir / out_name, data))

        # Refuse to overwrite any output that is not a regular file
        # (e.g. a directory or symlink) before writing the earlier slices.
        # Symlinks are rejected too: write_bytes would follow them and
        # clobber the target (incl. another output or the cfg). Include
        # bootimg.cfg so a bad cfg path cannot leave partial slices.
        for path, _data in slices + [(outdir / "bootimg.cfg", b"")]:
            if path.is_symlink() or (path.exists() and not path.is_file()):
                sys.stderr.write(f"ERROR: cannot write {path}: not a regular file\n")
                return 1

        input_id = (input_stat.st_dev, input_stat.st_ino)
        for path, data in slices:
            try:
                _write_output(path, data, input_id)
            except OSError as exc:
                sys.stderr.write(f"ERROR: cannot write {path}: {exc.strerror or exc}\n")
                return 1
            sys.stderr.write(f"[unpack] wrote {path}  ({len(data)} bytes)\n")

        cfg = outdir / "bootimg.cfg"
        try:
            cfg_text = (
            f"# from {boot_img}\n"
            f"bootsize=0x{img_size:x}\n"
            f"pagesize=0x{page_size:x}\n"
            f"kerneladdr=0x{kernel_addr:x}\n"
            f"ramdiskaddr=0x{ramdisk_addr:x}\n"
            f"secondaddr=0x{second_addr:x}\n"
            f"tagsaddr=0x{tags_addr:x}\n"
            f"name={name}\n"
            f"cmdline={cmdline}\n"
            f"extra_cmdline={extra_cmdline}\n"
            f"header_version={header_version}\n"
            f"os_version=0x{os_version:x}\n"
            )
            _write_output(cfg, cfg_text.encode("utf-8", "surrogateescape"), input_id)
        except (OSError, UnicodeEncodeError) as exc:
            sys.stderr.write(f"ERROR: cannot write {cfg}: {exc.strerror or exc}\n")
            return 1
        sys.stderr.write(f"[unpack] wrote {cfg}\n")

    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
