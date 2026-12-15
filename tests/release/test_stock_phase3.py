"""Release tests for Phase 3: Printer Config, Model Selection, Klipper v0.11.0
Buildroot Package, and End-to-End Whole-Disk Integration.
"""

from __future__ import annotations

import configparser
import importlib.util
import json
import os
from pathlib import Path
import shutil
import stat
import subprocess
import sys
import tempfile
import unittest


REPO_ROOT = Path(__file__).resolve().parents[2]
BR_EXTERNAL = REPO_ROOT / "br-external"
OVERLAY_DIR = BR_EXTERNAL / "board" / "ad5m" / "stock" / "rootfs-overlay"
CONFIG_DIR = OVERLAY_DIR / "opt" / "config"
KLIPPER_PKG_DIR = BR_EXTERNAL / "package" / "ad5m-klipper"
DEFCONFIG = BR_EXTERNAL / "configs" / "ad5m_stock_abi_defconfig"

SELECT_MODEL = REPO_ROOT / "tools" / "build" / "select-stock-model.py"
GEN_SPLASHES = REPO_ROOT / "tools" / "build" / "generate-stock-splashes.py"
EXT4_BUILDER = REPO_ROOT / "tools" / "build" / "build-stock-ext4-parts.py"
DISK_BUILDER = REPO_ROOT / "tools" / "build" / "build-stock-disk-image.py"
BOARD_DATA = REPO_ROOT / "tools" / "build" / "build-stock-board-data.py"

DSP_INPUTS = Path(os.environ.get("AD5M_DSP_INPUTS", REPO_ROOT / "build" / "dsp-inputs"))
KLIPPER_V011_COMMIT = "e02b725602067a2cd098a62be9a4bb10fc74a9bd"


def _load_module(name: str, path: Path):
    spec = importlib.util.spec_from_file_location(name, path)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def _parse_klipper_cfg(path: Path) -> configparser.ConfigParser:
    parser = configparser.ConfigParser(interpolation=None, strict=True)
    parser.read_string(path.read_text(encoding="utf-8"), source=str(path))
    return parser


def _find_debugfs() -> str | None:
    """Locate debugfs like build-stock-ext4-parts.py find_tool: sbin first
    (minimal-PATH CI omit /sbin), then PATH. Exec check mirrors os.access."""
    for prefix in ("/usr/sbin", "/sbin", "/usr/bin", "/bin"):
        candidate = Path(prefix) / "debugfs"
        if candidate.is_file() and os.access(candidate, os.X_OK):
            return str(candidate)
    return shutil.which("debugfs")


DEBUGFS = _find_debugfs()


class TestPrinterHardwareConfigs(unittest.TestCase):
    def test_printer_base_cfg_hardware_pins_and_structure(self):
        base_path = CONFIG_DIR / "printer.base.cfg"
        self.assertTrue(base_path.is_file(), f"Missing {base_path}")
        cfg = _parse_klipper_cfg(base_path)

        # Dual-MCU topology
        self.assertEqual(cfg.get("mcu", "serial"), "/dev/ttyS5")
        self.assertEqual(cfg.get("mcu", "baud"), "230400")
        self.assertEqual(cfg.get("mcu", "restart_method"), "command")

        self.assertEqual(cfg.get("mcu eboard", "serial"), "/dev/ttyS1")
        self.assertEqual(cfg.get("mcu eboard", "baud"), "230400")
        self.assertEqual(cfg.get("mcu eboard", "restart_method"), "command")

        # CoreXY kinematics & v0.11 cruise spelling
        self.assertEqual(cfg.get("printer", "kinematics"), "corexy")
        self.assertEqual(cfg.get("printer", "max_velocity"), "600")
        self.assertEqual(cfg.get("printer", "max_accel"), "20000")
        self.assertEqual(cfg.get("printer", "max_accel_to_decel"), "5000")

        # Steppers & MCU endstop split (X/Y on eboard, Z on main MCU)
        self.assertEqual(cfg.get("stepper_x", "step_pin"), "PC1")
        self.assertEqual(cfg.get("stepper_x", "dir_pin"), "PC0")
        self.assertEqual(cfg.get("stepper_x", "enable_pin"), "!PA1")
        self.assertEqual(cfg.get("stepper_x", "endstop_pin"), "!eboard:PA15")

        self.assertEqual(cfg.get("stepper_y", "step_pin"), "PA3")
        self.assertEqual(cfg.get("stepper_y", "dir_pin"), "PA2")
        self.assertEqual(cfg.get("stepper_y", "enable_pin"), "!PA6")
        self.assertEqual(cfg.get("stepper_y", "endstop_pin"), "!eboard:PB11")

        self.assertEqual(cfg.get("stepper_z", "step_pin"), "PC4")
        self.assertEqual(cfg.get("stepper_z", "dir_pin"), "PA7")
        self.assertEqual(cfg.get("stepper_z", "enable_pin"), "!PB1")
        self.assertEqual(cfg.get("stepper_z", "endstop_pin"), "PB15")

        # TMC2209 X/Y/Z/E
        self.assertEqual(cfg.get("tmc2209 stepper_x", "uart_pin"), "PC2")
        self.assertEqual(cfg.get("tmc2209 stepper_x", "run_current"), "0.9")
        self.assertEqual(cfg.get("tmc2209 stepper_y", "uart_pin"), "PA4")
        self.assertEqual(cfg.get("tmc2209 stepper_y", "run_current"), "0.9")
        self.assertEqual(cfg.get("tmc2209 stepper_z", "uart_pin"), "PC5")
        self.assertEqual(cfg.get("tmc2209 stepper_z", "run_current"), "0.6")
        self.assertEqual(cfg.get("tmc2209 extruder", "uart_pin"), "eboard:PB10")
        self.assertEqual(cfg.get("tmc2209 extruder", "run_current"), "0.8")

        # Extruder & Bed heaters/thermistors
        self.assertEqual(cfg.get("extruder", "step_pin"), "eboard:PB14")
        self.assertEqual(cfg.get("extruder", "dir_pin"), "!eboard:PB15")
        self.assertEqual(cfg.get("extruder", "enable_pin"), "!eboard:PB12")
        self.assertEqual(cfg.get("extruder", "heater_pin"), "eboard:PA8")
        self.assertEqual(cfg.get("extruder", "sensor_pin"), "eboard:PA0")
        self.assertEqual(cfg.get("extruder", "sensor_type"), "Generic 3950")

        self.assertEqual(cfg.get("heater_bed", "heater_pin"), "PB9")
        self.assertEqual(cfg.get("heater_bed", "sensor_pin"), "PC3")
        self.assertEqual(cfg.get("heater_bed", "sensor_type"), "Generic 3950")
        self.assertEqual(cfg.get("heater_bed", "pullup_resistor"), "4700")

        # ADXL345 software SPI on eboard
        self.assertEqual(cfg.get("adxl345", "cs_pin"), "eboard:PA4")
        self.assertEqual(cfg.get("adxl345", "spi_software_sclk_pin"), "eboard:PA5")
        self.assertEqual(cfg.get("adxl345", "spi_software_mosi_pin"), "eboard:PA7")
        self.assertEqual(cfg.get("adxl345", "spi_software_miso_pin"), "eboard:PA6")
        self.assertEqual(cfg.get("adxl345", "rate"), "800")

        # Loadcell / probe / leveling pins
        self.assertEqual(cfg.get("probe", "pin"), "!PB4")
        self.assertEqual(cfg.get("probe", "z_offset"), "-0.25")
        self.assertEqual(cfg.get("temperature_sensor weightValue", "sensor_type"), "MAX31856")
        self.assertEqual(cfg.get("temperature_sensor weightValue", "sensor_pin"), "PD5")
        self.assertEqual(cfg.get("output_pin level_h1", "pin"), "PG2")
        self.assertEqual(cfg.get("output_pin level_h2", "pin"), "PG3")
        self.assertEqual(cfg.get("output_pin level_h3", "pin"), "PG4")
        self.assertEqual(cfg.get("output_pin level_clear", "pin"), "PD10")

        # Core fans & sensors
        self.assertEqual(cfg.get("heater_fan heat_fan", "pin"), "eboard:PB4")
        self.assertEqual(cfg.get("fan_generic fanM106", "pin"), "eboard:PB5")
        self.assertEqual(cfg.get("fan_generic pcb_fan", "pin"), "PB7")
        self.assertEqual(cfg.get("filament_switch_sensor e0_sensor", "switch_pin"), "!PB14")
        self.assertEqual(cfg.get("led chamber_led", "white_pin"), "PA8")

    def test_printer_cfg_and_printer_pro_cfg_profiles(self):
        base_profile = _parse_klipper_cfg(CONFIG_DIR / "printer.cfg")
        self.assertIn("include printer.base.cfg", base_profile.sections())
        self.assertIn("gcode_macro M106", base_profile.sections())
        self.assertIn("gcode_macro M107", base_profile.sections())
        self.assertNotIn("fan_generic chamber_fan", base_profile.sections())
        self.assertNotIn("fan_generic internal_fan", base_profile.sections())
        self.assertNotIn("fan_generic external_fan", base_profile.sections())
        self.assertNotIn("temperature_sensor tvocValue", base_profile.sections())

        pro_profile = _parse_klipper_cfg(CONFIG_DIR / "printer-pro.cfg")
        self.assertIn("include printer.base.cfg", pro_profile.sections())
        self.assertEqual(pro_profile.get("fan_generic chamber_fan", "pin"), "PC6")
        self.assertEqual(pro_profile.get("fan_generic chamber_fan", "enable_pin"), "PC7")
        self.assertEqual(pro_profile.get("fan_generic chamber_fan", "hardware_pwm"), "True")
        self.assertEqual(pro_profile.get("fan_generic internal_fan", "pin"), "PB8")
        self.assertEqual(pro_profile.get("fan_generic external_fan", "pin"), "PB6")
        self.assertEqual(pro_profile.get("temperature_sensor tvocValue", "sensor_type"), "MAX31865")
        self.assertEqual(pro_profile.get("temperature_sensor tvocValue", "sensor_pin"), "PD4")
        self.assertIn("gcode_macro AIR_CIRCULATION_INTERNAL", pro_profile.sections())
        self.assertIn("gcode_macro AIR_CIRCULATION_EXTERNAL", pro_profile.sections())
        self.assertIn("gcode_macro AIR_CIRCULATION_OFF", pro_profile.sections())

    def test_model_json_descriptors_are_clean_and_non_telemetry(self):
        ad5m = json.loads((CONFIG_DIR / "Adventurer5M.json").read_text(encoding="utf-8"))
        pro = json.loads((CONFIG_DIR / "Adventurer5MPro.json").read_text(encoding="utf-8"))

        self.assertEqual(ad5m["model_id"], "ad5m")
        self.assertEqual(ad5m["model"], "Adventurer5M")
        self.assertFalse(ad5m["features"]["enclosure"])
        self.assertFalse(ad5m["features"]["chamber_fan"])
        self.assertFalse(ad5m["features"]["air_filtration"])
        self.assertFalse(ad5m["telemetry"]["enabled"])
        self.assertEqual(ad5m["telemetry"]["cloud_endpoints"], [])

        self.assertEqual(pro["model_id"], "ad5m-pro")
        self.assertEqual(pro["model"], "Adventurer5MPro")
        self.assertTrue(pro["features"]["enclosure"])
        self.assertTrue(pro["features"]["chamber_fan"])
        self.assertTrue(pro["features"]["internal_circulation_fan"])
        self.assertTrue(pro["features"]["external_exhaust_fan"])
        self.assertTrue(pro["features"]["air_filtration"])
        self.assertTrue(pro["features"]["tvoc_sensor"])
        self.assertFalse(pro["telemetry"]["enabled"])
        self.assertEqual(pro["telemetry"]["cloud_endpoints"], [])


class TestSelectStockModel(unittest.TestCase):
    def test_select_script_is_executable(self):
        self.assertTrue(SELECT_MODEL.is_file())
        self.assertTrue(bool(SELECT_MODEL.stat().st_mode & stat.S_IXUSR))

    def test_stage_ad5m_and_ad5m_pro_models(self):
        with tempfile.TemporaryDirectory(prefix="ad5m-model-select-") as td:
            td_path = Path(td)

            # 1. Stage base AD5M
            out_base = td_path / "overlay-ad5m"
            res_base = subprocess.run(
                [sys.executable, str(SELECT_MODEL), "--model", "ad5m", "--out-dir", str(out_base)],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(res_base.returncode, 0, res_base.stdout + res_base.stderr)
            summary_base = json.loads(res_base.stdout)
            self.assertEqual(summary_base["model"], "ad5m")
            self.assertEqual(summary_base["model_json"], "opt/config/Adventurer5M.json")
            self.assertIn("opt/config/printer.cfg", summary_base["included_configs"])
            self.assertIn("opt/config/printer.base.cfg", summary_base["included_configs"])

            cfg_base = out_base / "opt" / "config"
            self.assertTrue((cfg_base / "printer.cfg").is_file())
            self.assertTrue((cfg_base / "printer.base.cfg").is_file())
            self.assertTrue((cfg_base / "Adventurer5M.json").is_file())
            self.assertFalse((cfg_base / "printer-pro.cfg").exists())
            self.assertFalse((cfg_base / "Adventurer5MPro.json").exists())
            self.assertNotIn("chamber_fan", (cfg_base / "printer.cfg").read_text(encoding="utf-8"))

            # 2. Stage AD5M Pro
            out_pro = td_path / "overlay-ad5m-pro"
            res_pro = subprocess.run(
                [sys.executable, str(SELECT_MODEL), "--model", "ad5m-pro", "--out-dir", str(out_pro)],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(res_pro.returncode, 0, res_pro.stdout + res_pro.stderr)
            summary_pro = json.loads(res_pro.stdout)
            self.assertEqual(summary_pro["model"], "ad5m-pro")
            self.assertEqual(summary_pro["model_json"], "opt/config/Adventurer5MPro.json")
            self.assertIn("opt/config/printer.cfg", summary_pro["included_configs"])
            self.assertIn("opt/config/printer.base.cfg", summary_pro["included_configs"])

            cfg_pro = out_pro / "opt" / "config"
            self.assertTrue((cfg_pro / "printer.cfg").is_file())
            self.assertTrue((cfg_pro / "printer.base.cfg").is_file())
            self.assertTrue((cfg_pro / "Adventurer5MPro.json").is_file())
            self.assertFalse((cfg_pro / "printer-pro.cfg").exists())
            self.assertFalse((cfg_pro / "Adventurer5M.json").exists())
            pro_text = (cfg_pro / "printer.cfg").read_text(encoding="utf-8")
            self.assertIn("[fan_generic chamber_fan]", pro_text)
            self.assertIn("[fan_generic internal_fan]", pro_text)
            self.assertIn("[fan_generic external_fan]", pro_text)
            self.assertIn("[temperature_sensor tvocValue]", pro_text)

    def test_missing_include_rejected(self):
        with tempfile.TemporaryDirectory(prefix="ad5m-missing-inc-") as td:
            td_path = Path(td)
            broken_src = td_path / "broken-overlay"
            shutil.copytree(OVERLAY_DIR, broken_src)
            printer_cfg = broken_src / "opt" / "config" / "printer.cfg"
            printer_cfg.write_text(
                printer_cfg.read_text(encoding="utf-8") + "\n[include missing_extra.cfg]\n",
                encoding="utf-8",
            )

            res = subprocess.run(
                [
                    sys.executable,
                    str(SELECT_MODEL),
                    "--model",
                    "ad5m",
                    "--overlay-src",
                    str(broken_src),
                    "--out-dir",
                    str(td_path / "staged"),
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertNotEqual(res.returncode, 0)
            self.assertIn("missing_extra.cfg", res.stderr)


class TestAd5mKlipperPackage(unittest.TestCase):
    def test_ad5m_klipper_package_files_and_wiring(self):
        cfg_in = KLIPPER_PKG_DIR / "Config.in"
        mk_file = KLIPPER_PKG_DIR / "ad5m-klipper.mk"
        self.assertTrue(cfg_in.is_file(), f"Missing {cfg_in}")
        self.assertTrue(mk_file.is_file(), f"Missing {mk_file}")

        cfg_text = cfg_in.read_text(encoding="utf-8")
        self.assertIn("config BR2_PACKAGE_AD5M_KLIPPER", cfg_text)
        self.assertIn("select BR2_PACKAGE_PYTHON3", cfg_text)
        self.assertIn("select BR2_PACKAGE_PYTHON_CFFI", cfg_text)
        self.assertIn("select BR2_PACKAGE_PYTHON_SERIAL", cfg_text)
        self.assertIn("select BR2_PACKAGE_PYTHON_GREENLET", cfg_text)

        mk_text = mk_file.read_text(encoding="utf-8")
        self.assertIn(f"AD5M_KLIPPER_VERSION = {KLIPPER_V011_COMMIT}", mk_text)
        self.assertIn("https://github.com/Klipper3d/klipper.git", mk_text)
        self.assertIn("AD5M_KLIPPER_SITE_METHOD = git", mk_text)
        self.assertIn("c_helper.so", mk_text)
        self.assertIn("$(TARGET_DIR)/opt/klipper/klippy", mk_text)
        self.assertIn("$(eval $(generic-package))", mk_text)
        # Stock-ABI rootfs is soft-float (arm-linux-gnueabi); never hardcode hard-float ABI.
        self.assertNotIn("-mfloat-abi=hard", mk_text)

        top_cfg = (BR_EXTERNAL / "Config.in").read_text(encoding="utf-8")
        self.assertIn("package/ad5m-klipper/Config.in", top_cfg)

        defconfig_text = DEFCONFIG.read_text(encoding="utf-8")
        self.assertIn("BR2_PACKAGE_AD5M_KLIPPER=y", defconfig_text)


class TestPhase3EndToEndWholeDiskIntegration(unittest.TestCase):
    @unittest.skipUnless(
        (DSP_INPUTS / "reserved-gpt.bin").is_file()
        and (DSP_INPUTS / "boot-resource.part").is_file()
        and (DSP_INPUTS / "dsp0.part").is_file(),
        f"Real stock inputs not present in {DSP_INPUTS} (set AD5M_DSP_INPUTS)",
    )
    @unittest.skipUnless(
        DEBUGFS,
        "debugfs (e2fsprogs) required for ext4 verification",
    )
    def test_full_phase3_pipeline_model_splashes_ext4_and_whole_disk_verify(self):
        board = _load_module("stock_board_data_p3", BOARD_DATA)
        fake_time = "1700000000"

        with tempfile.TemporaryDirectory(prefix="ad5m-phase3-e2e-") as td:
            td_path = Path(td)

            # 1. Generate deterministic open-source splashes (BMP + BGRA32)
            splashes_dir = td_path / "splashes"
            sp_res = subprocess.run(
                [sys.executable, str(GEN_SPLASHES), "--out-dir", str(splashes_dir), "--manifest"],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(sp_res.returncode, 0, sp_res.stdout + sp_res.stderr)
            self.assertTrue((splashes_dir / "boot.img").is_file())
            self.assertTrue((splashes_dir / "bootlogo.bmp").is_file())

            # 2. Stage AD5M Pro model overlay with generated splashes
            staged_rootfs = td_path / "staged-rootfs"
            sel_res = subprocess.run(
                [
                    sys.executable,
                    str(SELECT_MODEL),
                    "--model",
                    "ad5m-pro",
                    "--splashes-dir",
                    str(splashes_dir),
                    "--out-dir",
                    str(staged_rootfs),
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(sel_res.returncode, 0, sel_res.stdout + sel_res.stderr)

            # 3. Source-build env.part from br-external/board/ad5m/stock/environment.txt
            env_text = (
                REPO_ROOT / "br-external" / "board" / "ad5m" / "stock" / "environment.txt"
            ).read_text(encoding="ascii")
            env_path = td_path / "env.part"
            env_path.write_bytes(board.environment(env_text))
            self.assertEqual(env_path.stat().st_size, 1024 * 1024)

            # 4. Build full-size deterministic rootfs.ext4 (p6) and udisk.ext4 (p7)
            rootfs_ext4 = td_path / "rootfs.ext4"
            udisk_ext4 = td_path / "udisk.ext4"
            ext4_res = subprocess.run(
                [
                    sys.executable,
                    str(EXT4_BUILDER),
                    "--rootfs-dir",
                    str(staged_rootfs),
                    "--rootfs-out",
                    str(rootfs_ext4),
                    "--udisk-out",
                    str(udisk_ext4),
                    "--fake-time",
                    fake_time,
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(ext4_res.returncode, 0, ext4_res.stdout + ext4_res.stderr)

            # Confirm staged Pro configs & splashes landed inside rootfs.ext4
            assert DEBUGFS is not None  # skipUnless guards entry
            debugfs = DEBUGFS
            for rel in (
                "opt/config/printer.cfg",
                "opt/config/printer.base.cfg",
                "opt/config/Adventurer5MPro.json",
                "opt/splashes/boot.img",
                "opt/splashes/mcu.img",
            ):
                stat_res = subprocess.run(
                    [debugfs, "-R", f"stat /{rel}", str(rootfs_ext4)],
                    capture_output=True,
                    text=True,
                    check=True,
                    timeout=60,
                )
                self.assertIn("Type: regular", stat_res.stdout, f"Missing /{rel} in rootfs.ext4")

            # 5. Assemble sparse 7,818,182,656-byte whole-disk image
            disk_img = td_path / "ad5m-pro-stock.img"
            disk_res = subprocess.run(
                [
                    sys.executable,
                    str(DISK_BUILDER),
                    "--reserved-gpt",
                    str(DSP_INPUTS / "reserved-gpt.bin"),
                    "--boot-resource",
                    str(DSP_INPUTS / "boot-resource.part"),
                    "--env",
                    str(env_path),
                    "--env-redund",
                    str(env_path),
                    "--dsp0",
                    str(DSP_INPUTS / "dsp0.part"),
                    "--rootfs",
                    str(rootfs_ext4),
                    "--udisk",
                    str(udisk_ext4),
                    "--output",
                    str(disk_img),
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(disk_res.returncode, 0, disk_res.stdout + disk_res.stderr)
            self.assertEqual(disk_img.stat().st_size, 7818182656)
            # Sparse allocation should remain well under 512 MiB
            self.assertLess(disk_img.stat().st_blocks * 512, 512 * 1024 * 1024)

            # 6. Explicit standalone --verify pass on the assembled whole-disk image
            ver_res = subprocess.run(
                [
                    sys.executable,
                    str(DISK_BUILDER),
                    "--verify",
                    str(disk_img),
                ],
                capture_output=True,
                text=True,
                check=False,
                timeout=60,
            )
            self.assertEqual(ver_res.returncode, 0, ver_res.stdout + ver_res.stderr)
            self.assertIn("PASS:", ver_res.stdout)


if __name__ == "__main__":
    unittest.main()
