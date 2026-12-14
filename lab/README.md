# Labs & Rebrew Workspaces

This directory holds the five tracked [Rebrew](https://github.com/maci0/rebrew) decompilation workspaces plus stock-firmware analysis helpers.

> Stock binaries are **never committed** to git. Each lab stages its verification target under the gitignored `original/` directory. See [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md) for toolchain downloads and setup.

## Rebrew Decompilation Projects

| Lab | What It Is | Target | Status |
|---|---|---|---|
| [`dsp-rebrew/`](dsp-rebrew/README.md) | **HiFi4 DSP Coprocessor Firmware** (Allwinner T113-S3 FreeRTOS DSP core loaded into `p5`) | `dsp0.elf` (261,240 B) + `dsp0.part` (1 MiB) | ✅ **100% byte-identical** |
| [`optee-rebrew/`](optee-rebrew/README.md) | **ARM TrustZone Secure World OS** (`optee.bin` + SRAM `standby.bin` inside TOC1) | `optee.bin` (300,248 B) + `standby.bin` (8,400 B) | ✅ **100% byte-identical** |
| [`firmwareexe-rebrew/`](firmwareexe-rebrew/README.md) | **Main Touchscreen UI & Printer App** (FlashForge Qt 4.8.6 GUI, cloud/Wi-Fi/camera/OTA, Klipper host bridge) | `firmwareExe` (9.95 MB, unstripped `.symtab`) | 🔄 **Active (52.36% matched)** |
| [`mcu-rebrew/`](mcu-rebrew/README.md) | **External N32G455 Stepper/Heater MCU Firmwares** (Unified `#ifdef` source tree for stock Klipper v0.11 Mainboard & Extruder Board + clean-room GCC IAP drop-in) | `Mainboard-20230831.bin` + `Eboard-20231012.hex` + `eboard_iap_64k.bin` | ✅ **100% byte-identical MCUs + GCC drop-in** |
| [`eboard-iap-rebrew/`](eboard-iap-rebrew/README.md) | **Factory AD5M Pro Eboard 64-KiB IAP Bootloader** (Keil MDK 5.29 ARMCC 5.06u6 decompilation of captured SWD dump) | `ad5mpro_eboard_bootloader.elf` (`9,356 B` active / `64 KiB` SWD dump) | ✅ **100% byte-identical (8,948/8,948 B code+data)** |

Each Rebrew lab also includes a `DEPENDENCIES.md` documenting upstream libraries, provenance, and `FUNCTION` vs `LIBRARY` attribution rules.

## Analysis Helpers & Findings

| Directory | Purpose |
|---|---|
| [`ad5m-vs-pro/`](ad5m-vs-pro/findings.md) | Diff analysis comparing FlashForge Adventurer 5M vs Adventurer 5M Pro stock firmware, config, and binaries. |
| `spike-stockui/` | Shell helpers (`extract.sh`, `analyze.sh`) used to unpack and inspect stock `firmwareExe` OTA archives. |
| [`stock-image-repro/`](stock-image-repro/findings.md) | Forensic notes on reproducing the stock eMMC image, FAT16 `boot-resource` layout, and partition geometry. |
