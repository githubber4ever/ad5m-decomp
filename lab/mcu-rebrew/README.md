# Factory N32G455 Stock Klipper MCU Rebrew Lab (FlashForge AD5M / AD5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and forensic toolchain fingerprint for FlashForge's factory **Nationstech N32G455 (ARM Cortex-M4F, Thumb-2)** stock Klipper v0.11 MCU firmwares (`Mainboard-20230831.bin` and `Eboard-20231012.hex`, pinned to **Adventurer 5M Pro 5.2.0** `control-2.2.3.tar.xz`).

> **Important:** Stock binaries are never committed to this repository. Extract and wrap both MCU images into the gitignored `../../build/mcu-rebrew/` directory using [`extract-mcu.py`](extract-mcu.py).
> **Dependencies & Library Marking:** See [`DEPENDENCIES.md`](DEPENDENCIES.md) for the complete memory map, component provenance, and Rebrew `FUNCTION` vs `LIBRARY` attribution rules.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Reconstruction scope (`mainboard`)** | **152 functions / 7,432 B across 38 TUs** | Clean-room C matching (zero inline asm / raw opcode blobs) compiled with GNU Arm Embedded GCC 9.2.1 (`9-2019-q4-major`, `-O2`, `-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp -mthumb`) |
| **Target binary (`Mainboard-20230831.bin`)** | **38,812 B** (`~31,152 B` `.text`, `0x08000000`) | Wrapped as `Mainboard-20230831.elf` (`arch = "arm32-thumb"`), SHA-256 `8b5d42a7…`, ~305 total functions |
| **First-Party FlashForge / Klipper v0.11 (`FUNCTION`)** | **117 functions — 29 EXACT + 88 RELOC (100.0%)** | **6,588 B** across 30 C TUs (`ff_lookup.c`: 6 / 2,042 B, `basecmd.c`: 17 / 548 B, `adccmds.c`: 4 / 496 B, `sched.c`: 12 / 404 B, `lcd_hd44780.c`: 2 / 332 B, `ff_uart_dma.c`: 8 / 250 B, `debugcmds.c`: 4 / 178 B, `endstop.c`: 2 / 176 B, `stepper.c`: 3 / 176 B, `trsync.c`: 4 / 160 B, `i2ccmds.c`: 3 / 156 B, `ff_loadcell_tvoc.c`: 3 / 152 B, `ff_system.c`: 4 / 132 B, `sensor_angle.c`: 1 / 128 B, `buttons.c`: 1 / 120 B, `spicmds.c`: 4 / 112 B, `tmcuart.c`: 1 / 112 B, `lcd_st7920.c`: 2 / 104 B, `armcm_timer.c`: 8 / 102 B, `pwmcmds.c`: 3 / 102 B, `ff_gpio_adc.c`: 3 / 100 B, `thermocouple.c`: 2 / 100 B, `gpiocmds.c`: 2 / 90 B, `ff_main.c`: 2 / 88 B, `sensor_adxl345.c`: 2 / 68 B, `sensor_mpu9250.c`: 2 / 68 B, `pulse_counter.c`: 1 / 48 B, `command.c`: 3 / 26 B, `n32g45x_it.c`: 7 / 14 B, `ff_spi_i2c_pwm.c`: 1 / 4 B) |
| **Vendor SDK & Runtime Libraries (`LIBRARY`)** | **35 functions — 34 EXACT + 1 RELOC (100.0%)** | **844 B** across 8 TUs (`n32g45x_misc_exti.c`: 4 / 194 B, `n32g45x_rcc.c`: 5 / 120 B, `n32g45x_adc.c`: 6 / 114 B, `n32g45x_flash_pwr.c`: 4 / 112 B, `newlib_crt.c`: 3 / 96 B, `n32g45x_dma_bkp.c`: 6 / 82 B, `n32g45x_tim.c`: 4 / 72 B, `n32g45x_usart.c`: 3 / 54 B) |
| **Total Reconstructed / Matched (`mainboard`)** | **152 / 152 (100.0%) — 63 EXACT + 89 RELOC** | **7,432 / 38,812 B (19.15% of full flash; 23.86% of ~31,152 B `.text`)** across 38 TUs (`63 EXACT (41.4%)`, `89 RELOC (58.5%)`) |
| **Secondary target (`Eboard-20231012.hex`)** | **Extracted & ELF-wrapped (`0` functions cataloged)** | `94,590 B` Intel HEX (`c8621a42…`) -> decoded `33,608 B` flash @ `0x08010000` (`fd56bf0b…`), target configured in `rebrew-project.toml` (`[targets.eboard]`) |
| **Toolchain & ABI fingerprint** | **100% verified end-to-end** | GNU Arm Embedded `9-2019-q4-major` (GCC `9.2.1 20191025`, Binutils `2.34`, `newlib-nano`), Cortex-M4F Thumb-2 (`fpv4-sp-d16`, `softfp`), `-O2` |
| **Rebrew CLI verification** | **Pass (`rebrew 6.147.0`)** | `rebrew test --all --no-promote`: `152 functions tested across 38 file(s)`, `EXACT 63 (41.4%)`, `RELOC 89 (58.5%)`, `No status changes.` |

## Setup Instructions

Follow these steps from the root of a fresh `ad5m-decomp` checkout:

### 1. Install Host Prerequisites & `rebrew` (`>= 6.147.0`)
```bash
# Ubuntu / Debian host packages
sudo apt-get update && sudo apt-get install -y \
  python3 python3-pip curl tar bzip2 xz-utils

# Install Rebrew (>= 6.147.0; requires Python 3.11+ with pipx or uv/venv)
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 2. Download & Unpack GNU Arm Embedded Toolchain `9-2019-q4-major` (GCC 9.2.1)
Stock `Mainboard-20230831.bin` and `Eboard-20231012.hex` were compiled with `arm-none-eabi-gcc` `9.2.1 20191025` (`9-2019-q4-major`, untracked under `build/toolchains/` — never commit toolchains):

```bash
mkdir -p build/toolchains
curl -fSL -o build/toolchains/gcc-arm-none-eabi-9-2019-q4-major-x86_64-linux.tar.bz2 \
  https://developer.arm.com/-/media/Files/downloads/gnu-rm/9-2019q4/gcc-arm-none-eabi-9-2019-q4-major-x86_64-linux.tar.bz2

# Verify SHA-256 checksum
echo "bcd840f839d5bf49279638e9f67890b2ef3a7c9c7a9b25271e83ec4ff41d177a  build/toolchains/gcc-arm-none-eabi-9-2019-q4-major-x86_64-linux.tar.bz2" | sha256sum -c -
tar -xjf build/toolchains/gcc-arm-none-eabi-9-2019-q4-major-x86_64-linux.tar.bz2 -C build/toolchains/

# Point toolchains/arm-none-eabi-9.2.1.toml host_path at your checkout (absolute path required by rebrew):
TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-arm-none-eabi-9-2019-q4-major/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/mcu-rebrew/toolchains/arm-none-eabi-9.2.1.toml
```

### 3. Obtain, Extract & Wrap Stock MCU Firmwares (`Mainboard-20230831.bin` & `Eboard-20231012.hex`)
Stock binaries are **never committed** to git. Obtain `Adventurer5MPro-5.2.0.tgz` from either:

- **Firmware archive:** [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) (`blobs/stock/Adventurer5MPro-5.2.0.tgz`)
- **Official FlashForge OTA download** (Adventurer 5M / 5M Pro firmware `5.2.0`, containing `control-2.2.3.tar.xz`)

Run [`extract-mcu.py`](extract-mcu.py) to stage both raw images, decode the Intel HEX Eboard firmware, verify pinned SHA-256 digests (`8b5d42a7…` and `c8621a42…` / `fd56bf0b…`), and wrap both into minimal ELF32 ARM Thumb-2 executables under `build/mcu-rebrew/`:

```bash
./lab/mcu-rebrew/extract-mcu.py /path/to/Adventurer5MPro-5.2.0.tgz
```

### 4. Upstream Reference Sources (Optional, for Decompilation Reference)
Not required to run `rebrew test`, since all reconstructed C TUs live self-contained under `src/mainboard/`. When extending coverage, consult the upstream sources cataloged in [`DEPENDENCIES.md`](DEPENDENCIES.md):

- **Klipper `v0.11.0` MCU core:** <https://github.com/Klipper3d/klipper/tree/v0.11.0> (`src/*.c`)
- **Nationstech N32G45x StdPeriph SDK:** Nationstech N32G45x Firmware Library (`n32g45x_*.c`, `system_n32g45x.c`, `startup_n32g45x.s`)
- **`newlib-nano` & `libgcc`:** bundled inside `gcc-arm-none-eabi-9-2019-q4-major`

### 5. Verify Setup & Run Rebrew
```bash
cd lab/mcu-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"

rebrew toolchain status arm-none-eabi-9.2.1 --json
rebrew test --all --no-promote
```

Omit `--no-promote` to record verified `EXACT`/`RELOC` status and digests back into `rebrew-functions.toml`.

## Target Binaries (`Adventurer5MPro-5.2.0.tgz` -> `control-2.2.3.tar.xz`)

- **Mainboard (`Mainboard-20230831.bin`):**
  - **Size:** `38,812 B` (flash base `0x08000000`, `Reset_Handler` `0x08006c5d`, initial SP `0x20020000`)
  - **SHA-256:** `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a`
  - **Klipper identify dict:** `0x080086a0` (`2,742 B` zlib -> `7,539 B` JSON, 75 commands / 28 responses)
- **Extruder Board (`Eboard-20231012.hex`):**
  - **Intel HEX Size:** `94,590 B`, SHA-256 `c8621a4279770d1c13e0e32c17d608979536bc4eb3f4516443d15c13dd65bcac`
  - **Decoded Binary (`Eboard-20231012.bin`):** `33,608 B` (flash base `0x08010000`, `Reset_Handler` `0x08015e7d`), SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8`
  - **Note:** The first 64 KiB (`0x08000000..0x0800ffff`) is the retained Nationstech/FlashForge IAP bootloader, absent from stock OTA archives.

## Inferred Toolchain & ABI

Full machine-readable audit: [`toolchain-fingerprint.json`](toolchain-fingerprint.json).

| Property | Inferred Value | Primary Evidence |
|---|---|---|
| **Compiler** | **GNU Arm Embedded `9-2019-q4-major` (GCC `9.2.1 20191025`)** | Embedded Klipper `build_versions`: `gcc: (15:9-2019-q4-0ubuntu1) 9.2.1 20191025 (release) [ARM/arm-9-branch revision 277599]` |
| **Binutils** | **GNU Binutils `2.34`** | Embedded Klipper `build_versions`: `binutils: (2.34-4ubuntu1+13ubuntu1) 2.34` |
| **Target triple** | `arm-none-eabi` | Bare-metal Cortex-M4F ELF (`newlib-nano`) |
| **CPU / ISA** | Cortex-M4F, **Thumb-2** (`-mcpu=cortex-m4 -mthumb`) | Vector table + Thumb-2 codegen + `SystemInit` enabling CPACR CP10/CP11 |
| **Floating-Point ABI** | **FPv4-SP-D16 `softfp`** (`-mfpu=fpv4-sp-d16 -mfloat-abi=softfp`) | `vdiv.f32` in `thermocouple.c` (`0x080040c4`) passing float in `r0`; `vmov s16, r3` integer spill in `neopixel.c` |
| **Optimization** | **`-O2`** (no LTO) | 152/152 byte-exact/reloc-exact matches (`FLASH_Unlock`, `FLASH_GetSTS`, `TIM_*`, `RCC_*`, `ADC_*`, `DMA_*`, Klipper core, FlashForge port); separate alphabetical TUs |
| **Build System** | Out-of-tree Nationstech N32G45x StdPeriph SDK project | Pre-generated `2023-03-17` `compile_time_request.c` + runtime `lookup_static_string_id` (`0x08004970`) / `lookup_encoder` (`0x08004db4`) helpers |
