"""Release tests for Phase 2 Buildroot BR2_EXTERNAL tree, stock-compatible rootfs
overlay, Phase 0 bootchain orchestrator, and deterministic ext4 rootfs assembly.
"""

from __future__ import annotations

from pathlib import Path
import os
import shutil
import stat
import subprocess
import sys
import tempfile
import unittest


REPO_ROOT = Path(__file__).resolve().parents[2]
BR_EXTERNAL = REPO_ROOT / "br-external"
OVERLAY_DIR = BR_EXTERNAL / "board" / "ad5m" / "stock" / "rootfs-overlay"
DEFCONFIG = BR_EXTERNAL / "configs" / "ad5m_stock_abi_defconfig"
BOOTCHAIN_SH = REPO_ROOT / "tools" / "build" / "build-stock-bootchain.sh"
EXT4_BUILDER = REPO_ROOT / "tools" / "build" / "build-stock-ext4-parts.py"
PARTITION_MAP = REPO_ROOT / "docs" / "board-notes" / "partition-map.md"


def find_e2fsprog(name: str) -> str | None:
    """Locate an e2fsprogs binary, mirroring build-stock-ext4-parts.py find_tool.

    Preferring /usr/sbin and /sbin over PATH: e2fsprogs lives in sbin, which
    minimal-PATH CI images (and macOS) omit, while the builder under test
    already searches sbin first, so the test must find the same binary.
    Explicit <NAME>_BIN env override (builder arg/env) must not silently
    fall back to a system tool: return the resolved override or None.
    """
    env_var = name.upper() + "_BIN"
    override = os.environ.get(env_var)
    if override is not None:
        return override if shutil.which(override) else None
    for prefix in ("/usr/sbin", "/sbin", "/usr/bin", "/bin"):
        candidate = Path(prefix) / name
        # os.access mirrors builder find_tool exactly (effective-uid exec
        # check); mode-bit test would diverge for ACL-only executables.
        if candidate.is_file() and os.access(candidate, os.X_OK):
            return str(candidate)
    return shutil.which(name)


EXECUTABLE_OVERLAY_SCRIPTS = (
    "etc/init.d/rcS",
    "etc/init.d/rcK",
    "bin/wifi_reconnect",
    "bin/create-rsa.sh",
    "opt/auto_run.sh",
    "opt/klipper/start.sh",
    "opt/klipper/usb_map.sh",
)

REQUIRED_OVERLAY_FILES = (
    "etc/inittab",
    "etc/init.d/rcS",
    "etc/init.d/rcK",
    "etc/fstab",
    "etc/hostname",
    "etc/fw_env.config",
    "etc/udhcpd.conf",
    "etc/rtl_hostapd_2G.conf",
    "bin/wifi_reconnect",
    "bin/create-rsa.sh",
    "opt/auto_run.sh",
    "opt/klipper/start.sh",
    "opt/klipper/usb_map.sh",
    "opt/PROGRAM/ffstartup.cfg",
)


class TestBuildrootExternalStructure(unittest.TestCase):
    def test_external_desc(self):
        desc = (BR_EXTERNAL / "external.desc").read_text(encoding="utf-8")
        self.assertRegex(desc, r"(?m)^name:\s*AD5M_STOCK\s*$")
        self.assertRegex(desc, r"(?m)^desc:\s*.+$")

    def test_external_mk(self):
        mk = (BR_EXTERNAL / "external.mk").read_text(encoding="utf-8")
        self.assertIn("BR2_EXTERNAL_AD5M_STOCK_PATH", mk)
        self.assertIn("package/*/*.mk", mk)

    def test_config_in_sources_ad5m_tools(self):
        cfg = (BR_EXTERNAL / "Config.in").read_text(encoding="utf-8")
        self.assertIn("package/ad5m-tools/Config.in", cfg)
        self.assertIn("BR2_EXTERNAL_AD5M_STOCK_PATH", cfg)

    def test_ad5m_stock_abi_defconfig(self):
        text = DEFCONFIG.read_text(encoding="utf-8")
        required_lines = (
            "BR2_arm=y",
            "BR2_cortex_a7=y",
            "BR2_ARM_EABI=y",
            "BR2_ARM_SOFT_FLOAT=y",
            "BR2_TOOLCHAIN_EXTERNAL=y",
            "gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi",
            "BR2_PACKAGE_BUSYBOX=y",
            "BR2_PACKAGE_EUDEV=y",
            "BR2_PACKAGE_TINYALSA=y",
            "BR2_PACKAGE_WPA_SUPPLICANT=y",
            "BR2_PACKAGE_HOSTAPD=y",
            "BR2_PACKAGE_WIRELESS_TOOLS=y",
            "BR2_PACKAGE_E2FSPROGS=y",
            "BR2_PACKAGE_UBOOT_TOOLS=y",
            "BR2_PACKAGE_ZIP=y",
            "BR2_PACKAGE_OPENSSL=y",
            "BR2_PACKAGE_CA_CERTIFICATES=y",
            "BR2_PACKAGE_AD5M_TOOLS=y",
            'BR2_ROOTFS_OVERLAY="$(BR2_EXTERNAL_AD5M_STOCK_PATH)/board/ad5m/stock/rootfs-overlay"',
        )
        for token in required_lines:
            self.assertIn(token, text, f"Missing {token!r} in {DEFCONFIG}")


class TestRootfsOverlay(unittest.TestCase):
    def test_required_overlay_files_exist(self):
        for rel in REQUIRED_OVERLAY_FILES:
            path = OVERLAY_DIR / rel
            self.assertTrue(path.is_file(), f"Missing overlay file: {path}")

    def test_overlay_hostname_and_configs(self):
        self.assertEqual(
            (OVERLAY_DIR / "etc/hostname").read_text(encoding="utf-8").strip(),
            "kunos",
        )
        inittab = (OVERLAY_DIR / "etc/inittab").read_text(encoding="utf-8")
        self.assertIn("ttyS3::respawn:/sbin/getty -L ttyS3 115200 vt100", inittab)
        self.assertIn("::sysinit:/etc/init.d/rcS", inittab)
        self.assertIn("::shutdown:/etc/init.d/rcK", inittab)

        rcs = (OVERLAY_DIR / "etc/init.d/rcS").read_text(encoding="utf-8")
        for expected in ("/etc/MAC", "/etc/init.d/S??*", "tinymix", "libcrypto.so.1.0.0", "/opt/auto_run.sh"):
            self.assertIn(expected, rcs)

        auto_run = (OVERLAY_DIR / "opt/auto_run.sh").read_text(encoding="utf-8")
        for expected in (
            "/dev/mmcblk0p7",
            "fsck.ext4",
            "8821cu.ko",
            "/dev/sda",
            "Adventurer5M*.tgz",
            "flashforge_init.sh",
            "/opt/klipper/usb_map.sh",
            "/opt/PROGRAM/ffstartup-arm",
        ):
            self.assertIn(expected, auto_run)

        ffstartup_cfg = (OVERLAY_DIR / "opt/PROGRAM/ffstartup.cfg").read_text(encoding="utf-8")
        self.assertIn("program_root = /opt/PROGRAM", ffstartup_cfg)

    def test_overlay_scripts_syntax_and_executable_bits(self):
        for rel in EXECUTABLE_OVERLAY_SCRIPTS:
            script = OVERLAY_DIR / rel
            mode = script.stat().st_mode
            self.assertTrue(
                bool(mode & stat.S_IXUSR),
                f"Expected executable bit on {script} (mode={oct(mode)})",
            )
            sh_res = subprocess.run(
                ["sh", "-n", str(script)],
                capture_output=True,
                text=True,
                check=False,
                timeout=10,
            )
            self.assertEqual(
                sh_res.returncode,
                0,
                f"sh -n failed for {script}:\n{sh_res.stderr}",
            )
            bash_res = subprocess.run(
                ["bash", "-n", str(script)],
                capture_output=True,
                text=True,
                check=False,
                timeout=10,
            )
            self.assertEqual(
                bash_res.returncode,
                0,
                f"bash -n failed for {script}:\n{bash_res.stderr}",
            )

    def test_overlay_is_clean_no_vendor_secrets_or_bloat(self):
        forbidden_patterns = (
            "shenzhenbest",
            "cloud.flashforge",
            "telnetd",
            "S50telnet",
            "S50postgresql",
            "$1$",  # MD5 crypt root password hash
            "$6$",  # SHA-512 crypt root password hash
        )
        for path in OVERLAY_DIR.rglob("*"):
            if not path.is_file():
                continue
            # Overlay may contain binary payloads; scan bytes so a non-UTF-8
            # file cannot crash the test (tokens are ASCII, bytes-safe).
            content = path.read_bytes().decode("utf-8", errors="ignore")
            for token in forbidden_patterns:
                self.assertNotIn(
                    token,
                    content,
                    f"Forbidden vendor/bloat token {token!r} found in {path}",
                )

    def test_fw_env_config_matches_partition_map(self):
        pmap = PARTITION_MAP.read_text(encoding="utf-8")
        self.assertRegex(pmap, r"\*\*p2\*\*\s*\|\s*`env`\s*\|\s*142 604\s*\|\s*2 048")
        self.assertRegex(pmap, r"\*\*p3\*\*\s*\|\s*`env-redund`\s*\|\s*144 652\s*\|\s*2 048")

        fw_env = (OVERLAY_DIR / "etc/fw_env.config").read_text(encoding="utf-8")
        entries = []
        for raw_line in fw_env.splitlines():
            line = raw_line.strip()
            if not line or line.startswith("#"):
                continue
            parts = line.split()
            self.assertGreaterEqual(len(parts), 4, f"Malformed fw_env.config line: {line}")
            entries.append(parts[:4])

        self.assertEqual(len(entries), 2, "Expected primary (p2) and redundant (p3) entries")
        self.assertEqual(entries[0][0], "/dev/mmcblk0p2")
        self.assertEqual(entries[1][0], "/dev/mmcblk0p3")
        for dev, offset_s, env_size_s, sector_size_s in entries:
            offset = int(offset_s, 0)
            env_size = int(env_size_s, 0)
            sector_size = int(sector_size_s, 0)
            self.assertEqual(offset, 0, f"{dev} offset must be 0 within partition")
            self.assertEqual(env_size, 0x20000, f"{dev} env size must be 128 KiB (0x20000)")
            self.assertEqual(sector_size, 0x20000, f"{dev} sector size must match 0x20000")
            # Partition is 2048 * 512 = 1 MiB (0x100000); env must fit within it.
            self.assertLessEqual(offset + env_size, 2048 * 512)


class TestBootchainOrchestrator(unittest.TestCase):
    def test_bootchain_syntax_executable_and_dry_run(self):
        self.assertTrue(BOOTCHAIN_SH.is_file(), f"Missing {BOOTCHAIN_SH}")
        self.assertTrue(bool(BOOTCHAIN_SH.stat().st_mode & stat.S_IXUSR))

        syntax = subprocess.run(
            ["bash", "-n", str(BOOTCHAIN_SH)],
            capture_output=True,
            text=True,
            check=False,
            timeout=10,
        )
        self.assertEqual(syntax.returncode, 0, f"bash -n failed:\n{syntax.stderr}")

        dry = subprocess.run(
            [str(BOOTCHAIN_SH), "--dry-run"],
            capture_output=True,
            text=True,
            check=False,
            timeout=60,
        )
        self.assertEqual(dry.returncode, 0, f"--dry-run failed:\n{dry.stderr}")

        expected_stages = (
            "[stage:board-data]",
            "build-stock-board-data.py",
            "[stage:toc-backup-dtb]",
            "[stage:boot0]",
            "build-stock-boot0.sh",
            "[stage:uboot-primary]",
            "build-stock-uboot.sh --profile 2023-primary",
            "[stage:uboot-backup]",
            "build-stock-uboot.sh --profile 2025-backup",
            "[stage:optee]",
            "build-stock-optee.sh",
            "[stage:toc1-primary]",
            "pack-stock-toc1.py",
            "[stage:toc1-backup]",
            "[stage:reserved-gpt]",
            "build-stock-reserved-gpt.py",
            "[stage:boot-resource]",
            "build-stock-boot-resource.py",
            "[stage:manifest]",
            "SHA256SUMS",
        )
        for token in expected_stages:
            self.assertIn(token, dry.stdout, f"Missing {token!r} in --dry-run output")


class TestRootfsBuilderWrapper(unittest.TestCase):
    def test_rootfs_script_syntax_executable_and_dry_run(self):
        rootfs_sh = REPO_ROOT / "tools" / "build" / "build-stock-rootfs.sh"
        self.assertTrue(rootfs_sh.is_file(), f"Missing {rootfs_sh}")
        self.assertTrue(bool(rootfs_sh.stat().st_mode & stat.S_IXUSR))

        syntax = subprocess.run(
            ["bash", "-n", str(rootfs_sh)],
            capture_output=True,
            text=True,
            check=False,
            timeout=10,
        )
        self.assertEqual(syntax.returncode, 0, f"bash -n failed:\n{syntax.stderr}")

        dry = subprocess.run(
            [str(rootfs_sh), "--dry-run", "--model", "ad5m-pro", "--generate-splashes", "--with-udisk"],
            capture_output=True,
            text=True,
            check=False,
            timeout=60,
        )
        self.assertEqual(dry.returncode, 0, f"--dry-run failed:\n{dry.stderr}")

        expected_stages = (
            "[stage:splashes]",
            "generate-stock-splashes.py",
            "[stage:select-model]",
            "select-stock-model.py --model ad5m-pro",
            "[stage:buildroot-defconfig]",
            "ad5m_stock_abi_defconfig",
            "[stage:buildroot-build]",
            "BR2_TOOLCHAIN_EXTERNAL_PATH=",
            "[stage:stage-rootfs]",
            "[stage:ext4-parts]",
            "build-stock-ext4-parts.py",
            "--udisk-out",
            "[stage:manifest]",
            "SHA256SUMS",
        )
        for token in expected_stages:
            self.assertIn(token, dry.stdout, f"Missing {token!r} in --dry-run output")


class TestDeterministicRootfsExt4FromOverlay(unittest.TestCase):
    def test_build_rootfs_ext4_from_overlay_passes_e2fsck_and_is_reproducible(self):
        with tempfile.TemporaryDirectory(prefix="ad5m-rootfs-overlay-") as tmp:
            tmp_path = Path(tmp)
            staged = tmp_path / "staged-rootfs"
            shutil.copytree(OVERLAY_DIR, staged)
            # Ensure standard mountpoint dirs exist as Buildroot skeleton provides.
            for d in ("dev", "proc", "sys", "tmp", "run", "mnt", "data", "lib/modules"):
                (staged / d).mkdir(parents=True, exist_ok=True)

            img = tmp_path / "rootfs.ext4"
            # Use a compact 16 MiB size for fast CI verification while still running
            # build-stock-ext4-parts.py's full mke2fs + e2fsck -fn + dumpe2fs checks.
            test_size = str(16 * 1024 * 1024)

            res = subprocess.run(
                [
                    sys.executable,
                    str(EXT4_BUILDER),
                    "--rootfs-dir",
                    str(staged),
                    "--rootfs-out",
                    str(img),
                    "--rootfs-size",
                    test_size,
                    "--fake-time",
                    "1700000000",
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=120,
            )
            self.assertEqual(
                res.returncode,
                0,
                f"build-stock-ext4-parts.py failed:\n{res.stdout}\n{res.stderr}",
            )
            self.assertTrue(img.is_file())
            self.assertEqual(img.stat().st_size, int(test_size))

            # Independent e2fsck -fn verification
            e2fsck = find_e2fsprog("e2fsck")
            self.assertIsNotNone(e2fsck, "e2fsck not found in /usr/sbin, /sbin, or PATH")
            fsck_res = subprocess.run(
                [e2fsck, "-fn", str(img)],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(
                fsck_res.returncode,
                0,
                f"e2fsck -fn failed:\n{fsck_res.stdout}\n{fsck_res.stderr}",
            )

            # Verify deterministic UUID and Linux-5.4-safe feature set
            dumpe2fs = find_e2fsprog("dumpe2fs")
            self.assertIsNotNone(dumpe2fs, "dumpe2fs not found in /usr/sbin, /sbin, or PATH")
            dump_res = subprocess.run(
                [dumpe2fs, "-h", str(img)],
                capture_output=True,
                text=True,
                check=True,
                timeout=60,
            )
            self.assertIn("5f0a6c39-0006-4ad5-8000-000000000006", dump_res.stdout)
            self.assertNotIn("orphan_file", dump_res.stdout)
            self.assertNotIn("metadata_csum_seed", dump_res.stdout)

            # Verify staged overlay files are present inside the ext4 image
            debugfs = find_e2fsprog("debugfs")
            self.assertIsNotNone(debugfs, "debugfs not found in /usr/sbin, /sbin, or PATH")
            for rel in REQUIRED_OVERLAY_FILES:
                stat_res = subprocess.run(
                    [debugfs, "-R", f"stat /{rel}", str(img)],
                    capture_output=True,
                    text=True,
                    check=True,
                    timeout=60,
                )
                self.assertIn("Type: regular", stat_res.stdout, f"Missing /{rel} in rootfs.ext4")


if __name__ == "__main__":
    unittest.main()
