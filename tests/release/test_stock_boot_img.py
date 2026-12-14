"""Tests for deterministic Android boot.img (p4) builder, cpio.gz initramfs, and whole-disk integration."""

from __future__ import annotations

import gzip
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[2]
# Private stock inputs are never tracked; locate via env override, else the
# in-tree build/ staging dir (symlinked into worktrees), else skip.
_DSP_ENV = os.environ.get("AD5M_DSP_INPUTS") or os.environ.get("AD5M_STOCK_INPUTS")
DSP_INPUTS = Path(
    os.path.expandvars(os.path.expanduser(_DSP_ENV))
    if _DSP_ENV
    else str(ROOT / "build" / "dsp-inputs")
)
if not DSP_INPUTS.is_dir() and not _DSP_ENV:
    # Fall back to the primary checkout in a git worktree where build/ was
    # never linked (mirrors the toolchain fallback in sibling OP-TEE tests).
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
        _cand = _primary / "build" / "dsp-inputs"
        if _cand.is_dir():
            DSP_INPUTS = _cand
BOOTIMG_SCRIPT = ROOT / "tools/build/build-stock-boot-img.py"
UNPACK_SCRIPT = ROOT / "tools/build/unpack-android-bootimg.py"
DISK_SCRIPT = ROOT / "tools/build/build-stock-disk-image.py"


def _load_module(name: str, rel_path: str):
    path = ROOT / rel_path
    spec = importlib.util.spec_from_file_location(name, path)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


BOOTIMG = _load_module("stock_boot_img", "tools/build/build-stock-boot-img.py")
DISK = _load_module("stock_disk_image", "tools/build/build-stock-disk-image.py")
EXT4 = _load_module("stock_ext4_parts", "tools/build/build-stock-ext4-parts.py")
BOARD = _load_module("stock_board_data", "tools/build/build-stock-board-data.py")


def _parse_bootimg_cfg(cfg_path: Path) -> dict[str, str]:
    out: dict[str, str] = {}
    for line in cfg_path.read_text(encoding="utf-8").splitlines():
        if not line or line.startswith("#") or "=" not in line:
            continue
        k, v = line.split("=", 1)
        out[k.strip()] = v.strip()
    return out


def _make_minimal_rootfs(stage: Path, fake_time: int) -> None:
    for d in ("bin", "etc/init.d", "lib/modules", "opt/config", "data"):
        (stage / d).mkdir(parents=True, exist_ok=True)
        os.chmod(stage / d, 0o755)
    (stage / "etc/hostname").write_text("kunos\n", encoding="ascii")
    (stage / "etc/init.d/rcS").write_text("#!/bin/sh\necho boot\n", encoding="ascii")
    os.chmod(stage / "etc/init.d/rcS", 0o755)
    EXT4.normalize_tree_timestamps(stage, fake_time)


class StockBootImgHeaderAndRoundTripTest(unittest.TestCase):
    def test_header_geometry_sha1_id_and_unpack_roundtrip(self):
        kernel_payload = b"\x00\x00\xa0\xe1" * 1024 + b"LINUX-5.4.61-ZIMAGE-TEST"
        dtb_payload = b"\xd0\x0d\xfe\xed" + b"\x00" * 4092

        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)
            kernel_path = td_path / "zImage"
            dtb_path = td_path / "sunxi.dtb"
            busybox_path = td_path / "busybox"
            out_img = td_path / "boot.img"

            kernel_path.write_bytes(kernel_payload)
            dtb_path.write_bytes(dtb_payload)
            busybox_path.write_bytes(b"\x7fELF" + b"\x01\x01\x01\x00" + b"BUSYBOX-STUB" * 16)

            res = subprocess.run(
                [
                    sys.executable,
                    str(BOOTIMG_SCRIPT),
                    "--kernel",
                    str(kernel_path),
                    "--dtb",
                    str(dtb_path),
                    "--busybox",
                    str(busybox_path),
                    "-o",
                    str(out_img),
                    "--json",
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(res.returncode, 0, res.stdout + res.stderr)
            meta = json.loads(res.stdout)

            raw = out_img.read_bytes()
            self.assertEqual(raw[:8], b"ANDROID!")
            self.assertEqual(meta["page_size"], 2048)
            self.assertEqual(meta["board_name"], "sun8i_arm")
            self.assertEqual(meta["header_version"], 0)
            self.assertEqual(meta["os_version"], "0x0")
            self.assertEqual(meta["kernel_addr"], "0x40008000")
            self.assertEqual(meta["ramdisk_addr"], "0x41000000")
            self.assertEqual(meta["second_addr"], "0x40f00000")
            self.assertEqual(meta["tags_addr"], "0x40000100")
            self.assertEqual(meta["cmdline"], "")
            self.assertTrue(meta["id_valid"])

            # Verify exact page-aligned size
            expected_len = (
                2048
                + BOOTIMG.align_up(len(kernel_payload), 2048)
                + BOOTIMG.align_up(meta["ramdisk_size"], 2048)
                + BOOTIMG.align_up(len(dtb_payload), 2048)
            )
            self.assertEqual(len(raw), expected_len)

            # Round-trip unpack via tools/build/unpack-android-bootimg.py
            unpack_dir = td_path / "unpacked"
            unp = subprocess.run(
                [sys.executable, str(UNPACK_SCRIPT), str(out_img), str(unpack_dir)],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(unp.returncode, 0, unp.stdout + unp.stderr)

            unpacked_kernel = (unpack_dir / "kernel").read_bytes()
            unpacked_ramdisk = (unpack_dir / "ramdisk").read_bytes()
            unpacked_second = (unpack_dir / "second").read_bytes()
            cfg = _parse_bootimg_cfg(unpack_dir / "bootimg.cfg")

            self.assertEqual(unpacked_kernel, kernel_payload)
            self.assertEqual(unpacked_second, dtb_payload)
            self.assertEqual(len(unpacked_ramdisk), meta["ramdisk_size"])
            self.assertEqual(cfg["pagesize"], "0x800")
            self.assertEqual(cfg["kerneladdr"], "0x40008000")
            self.assertEqual(cfg["ramdiskaddr"], "0x41000000")
            self.assertEqual(cfg["secondaddr"], "0x40f00000")
            self.assertEqual(cfg["tagsaddr"], "0x40000100")
            self.assertEqual(cfg["name"], "sun8i_arm")
            self.assertEqual(cfg["cmdline"], "")
            self.assertEqual(cfg["header_version"], "0")
            self.assertEqual(cfg["os_version"], "0x0")

            # Independently verify standard AOSP v0 SHA-1 id over unpacked slices
            sha = hashlib.sha1()
            sha.update(unpacked_kernel)
            sha.update(struct.pack("<I", len(unpacked_kernel)))
            sha.update(unpacked_ramdisk)
            sha.update(struct.pack("<I", len(unpacked_ramdisk)))
            sha.update(unpacked_second)
            sha.update(struct.pack("<I", len(unpacked_second)))
            self.assertEqual(meta["id_sha1"], sha.hexdigest())

            # Verify ramdisk is a valid gzip-compressed newc cpio archive with mtime=0
            self.assertEqual(unpacked_ramdisk[:2], b"\x1f\x8b")
            gzip_mtime = struct.unpack_from("<I", unpacked_ramdisk, 4)[0]
            self.assertEqual(gzip_mtime, 0)
            cpio_raw = gzip.decompress(unpacked_ramdisk)
            self.assertTrue(cpio_raw.startswith(b"070701"))
            self.assertIn(b"TRAILER!!!", cpio_raw)

            cpio_bin = shutil.which("cpio")
            if cpio_bin:
                cpio_list = subprocess.run(
                    [cpio_bin, "-it"],
                    input=cpio_raw,
                    capture_output=True,
                    check=False,
                    timeout=30,
                )
                self.assertEqual(cpio_list.returncode, 0, cpio_list.stderr.decode("utf-8", "replace"))
                members = set(cpio_list.stdout.decode("utf-8").splitlines())
                self.assertIn("init", members)
                self.assertIn("bin/busybox", members)
                self.assertIn("bin/sh", members)
                self.assertIn("sbin/switch_root", members)

            # Negative check: flipping 1 byte in kernel payload fails SHA-1 verification
            corrupted = bytearray(raw)
            corrupted[2048] ^= 0x01
            with self.assertRaises(ValueError):
                BOOTIMG.verify_boot_image(bytes(corrupted))

    def test_dual_run_determinism_unpadded_and_padded_partition(self):
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)
            kernel_path = td_path / "Image"
            kernel_path.write_bytes(b"\x10\x20\x30\x40" * 2048)

            initramfs_dir = td_path / "initramfs-root"
            (initramfs_dir / "bin").mkdir(parents=True)
            (initramfs_dir / "etc").mkdir(parents=True)
            (initramfs_dir / "init").write_text("#!/bin/sh\nexec /bin/sh\n", encoding="ascii")
            os.chmod(initramfs_dir / "init", 0o755)
            (initramfs_dir / "bin/busybox").write_bytes(b"\x7fELF-BB")
            os.chmod(initramfs_dir / "bin/busybox", 0o755)
            os.symlink("busybox", initramfs_dir / "bin/sh")
            (initramfs_dir / "etc/motd").write_text("AD5M Rescue\n", encoding="ascii")

            img1 = td_path / "boot1.img"
            img2 = td_path / "boot2.img"
            part1 = td_path / "boot1.part"
            part2 = td_path / "boot2.part"

            env = dict(os.environ)
            env["SOURCE_DATE_EPOCH"] = "1692776013"

            for out, padded in ((img1, False), (img2, False), (part1, True), (part2, True)):
                cmd = [
                    sys.executable,
                    str(BOOTIMG_SCRIPT),
                    "--kernel",
                    str(kernel_path),
                    "--initramfs-dir",
                    str(initramfs_dir),
                    "-o",
                    str(out),
                ]
                if padded:
                    cmd.append("--pad-partition")
                res = subprocess.run(cmd, env=env, capture_output=True, text=True, check=False, timeout=60)
                self.assertEqual(res.returncode, 0, res.stdout + res.stderr)

            self.assertEqual(
                hashlib.sha256(img1.read_bytes()).hexdigest(),
                hashlib.sha256(img2.read_bytes()).hexdigest(),
            )
            self.assertEqual(part1.stat().st_size, 36_044_800)
            self.assertEqual(part2.stat().st_size, 36_044_800)
            self.assertEqual(
                hashlib.sha256(part1.read_bytes()).hexdigest(),
                hashlib.sha256(part2.read_bytes()).hexdigest(),
            )
            # Padded partition starts with exact unpadded boot.img followed by zero pad
            img1_bytes = img1.read_bytes()
            part1_bytes = part1.read_bytes()
            self.assertEqual(part1_bytes[: len(img1_bytes)], img1_bytes)
            self.assertEqual(part1_bytes[len(img1_bytes) :], b"\x00" * (36_044_800 - len(img1_bytes)))

    def test_partition_overflow_rejected(self):
        oversized_kernel = b"\xaa" * (BOOTIMG.BOOT_PART_SIZE + 1)
        with self.assertRaises(ValueError):
            BOOTIMG.build_boot_image(oversized_kernel, pad_partition=True)


class StockBootImgWholeDiskIntegrationTest(unittest.TestCase):
    @unittest.skipUnless(
        (DSP_INPUTS / "reserved-gpt.bin").is_file()
        and (DSP_INPUTS / "boot-resource.part").is_file()
        and (DSP_INPUTS / "dsp0.part").is_file(),
        f"Real stock inputs not present in DSP_INPUTS (set AD5M_DSP_INPUTS or AD5M_STOCK_INPUTS to override, default {DSP_INPUTS})",
    )
    def test_end_to_end_whole_disk_assembly_with_boot_part_and_verify(self):
        fake_time = 1700000000
        with tempfile.TemporaryDirectory() as td:
            td_path = Path(td)

            # 1. Source-built env.part and sunxi.dtb
            env_text = (
                ROOT / "br-external/board/ad5m/stock/environment.txt"
            ).read_text(encoding="ascii")
            env_path = td_path / "env.part"
            env_path.write_bytes(BOARD.environment(env_text))

            dtb_path = td_path / "sunxi.dtb"
            if shutil.which("dtc"):
                subprocess.run(
                    [
                        "dtc",
                        "-I",
                        "dts",
                        "-O",
                        "dtb",
                        "-o",
                        str(dtb_path),
                        str(ROOT / "br-external/board/ad5m/stock/kernel.dts"),
                    ],
                    check=True,
                    capture_output=True,
                    timeout=60,
                )
            else:
                dtb_path.write_bytes(b"\xd0\x0d\xfe\xed" + b"\x00" * 508)

            # 2. Build padded 36,044,800-B p4 boot.part
            kernel_path = td_path / "zImage"
            kernel_path.write_bytes(b"\x00\x00\xa0\xe1" * 4096)
            boot_part_path = td_path / "boot.part"

            build_boot_cmd = [
                sys.executable,
                str(BOOTIMG_SCRIPT),
                "--kernel",
                str(kernel_path),
                "--dtb",
                str(dtb_path),
                "--pad-partition",
                "-o",
                str(boot_part_path),
                "--json",
            ]
            staged_busybox = ROOT / "build/stock-os/rootfs/staged-rootfs-ad5m/bin/busybox"
            if staged_busybox.is_file():
                build_boot_cmd.extend(["--busybox", str(staged_busybox)])

            boot_res = subprocess.run(build_boot_cmd, capture_output=True, text=True, check=False, timeout=60)
            self.assertEqual(boot_res.returncode, 0, boot_res.stdout + boot_res.stderr)
            boot_meta = json.loads(boot_res.stdout)
            self.assertEqual(boot_part_path.stat().st_size, 36_044_800)

            # 3. Generate full-size rootfs.ext4 and udisk.ext4
            rootfs_src = td_path / "rootfs-src"
            _make_minimal_rootfs(rootfs_src, fake_time)
            rootfs_path = td_path / "rootfs.ext4"
            udisk_path = td_path / "udisk.ext4"
            EXT4.build_rootfs_image(rootfs_src, rootfs_path, fake_time=fake_time)
            EXT4.build_udisk_image(udisk_path, fake_time=fake_time)

            # 4. Assemble whole-disk image via CLI passing --boot-part
            disk_path = td_path / "ad5m-with-boot.img"
            asm_cli = subprocess.run(
                [
                    sys.executable,
                    str(DISK_SCRIPT),
                    "--reserved-gpt",
                    str(DSP_INPUTS / "reserved-gpt.bin"),
                    "--boot-resource",
                    str(DSP_INPUTS / "boot-resource.part"),
                    "--env",
                    str(env_path),
                    "--boot-part",
                    str(boot_part_path),
                    "--dsp0",
                    str(DSP_INPUTS / "dsp0.part"),
                    "--rootfs",
                    str(rootfs_path),
                    "--udisk",
                    str(udisk_path),
                    "-o",
                    str(disk_path),
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=120,
            )
            self.assertEqual(asm_cli.returncode, 0, asm_cli.stdout + asm_cli.stderr)
            self.assertIn("PASS:", asm_cli.stdout)
            self.assertEqual(disk_path.stat().st_size, 7_818_182_656)

            # 5. Verify via CLI --verify --json
            ver_cli = subprocess.run(
                [
                    sys.executable,
                    str(DISK_SCRIPT),
                    "--verify",
                    str(disk_path),
                    "--json",
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=120,
            )
            self.assertEqual(ver_cli.returncode, 0, ver_cli.stdout + ver_cli.stderr)
            ver = json.loads(ver_cli.stdout)
            self.assertTrue(ver["boot"]["present"])
            self.assertTrue(ver["boot"]["valid"])
            self.assertEqual(ver["boot"]["magic"], "ANDROID!")
            self.assertEqual(ver["boot"]["board_name"], "sun8i_arm")
            self.assertEqual(ver["boot"]["kernel_addr"], "0x40008000")
            self.assertEqual(ver["boot"]["ramdisk_addr"], "0x41000000")
            self.assertEqual(ver["boot"]["tags_addr"], "0x40000100")
            self.assertEqual(ver["boot"]["id_sha1"], boot_meta["id_sha1"])

            # 6. Extract p4 slice from disk image and verify byte-equality + unpack roundtrip
            carved_p4 = td_path / "carved-p4.part"
            with disk_path.open("rb") as fh:
                fh.seek(146700 * 512)
                carved_p4.write_bytes(fh.read(36_044_800))
            self.assertEqual(
                hashlib.sha256(carved_p4.read_bytes()).hexdigest(),
                hashlib.sha256(boot_part_path.read_bytes()).hexdigest(),
            )
            unp = subprocess.run(
                [sys.executable, str(UNPACK_SCRIPT), str(carved_p4), str(td_path / "carved-unp")],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(unp.returncode, 0, unp.stdout + unp.stderr)
            self.assertEqual((td_path / "carved-unp/kernel").read_bytes(), kernel_path.read_bytes())
            self.assertEqual((td_path / "carved-unp/second").read_bytes(), dtb_path.read_bytes())

            # 7. Negative test: corrupting 1 byte inside p4 kernel fails verify_disk_image
            with disk_path.open("r+b") as fh:
                fh.seek(146700 * 512 + 2048)
                orig = fh.read(1)
                fh.seek(146700 * 512 + 2048)
                fh.write(bytes([orig[0] ^ 0xFF]))
            with self.assertRaises(ValueError):
                DISK.verify_disk_image(disk_path, run_sgdisk=False)


if __name__ == "__main__":
    unittest.main()
