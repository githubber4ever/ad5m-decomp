# Factory N32G455 Stock Klipper MCU Rebrew Lab (FlashForge AD5M / AD5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and forensic toolchain fingerprint for FlashForge's factory **Nationstech N32G455 (ARM Cortex-M4F, Thumb-2)** stock Klipper v0.11.0 MCU firmwares (`Mainboard-20230831.bin` and `Eboard-20231012.hex`, pinned to **Adventurer 5M Pro 5.2.0** `control-2.2.3.tar.xz`).

> **Important:** Stock binaries are never committed to this repository. Extract and wrap both MCU images into the gitignored `../../build/mcu-rebrew/` directory using [`extract-mcu.py`](extract-mcu.py).
> **Dependencies & Library Marking:** See [`DEPENDENCIES.md`](DEPENDENCIES.md) for the complete memory map, component provenance, and 3-way Rebrew `FUNCTION` vs `LIBRARY` attribution rules.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Reconstruction scope (`mainboard`)** | **282 functions / 24,662 B across 41 TUs** | Clean-room C matching (zero inline asm / raw opcode blobs) compiled with GNU Arm Embedded GCC `10.3-2021.10` (`10.3.1 20210824`, `-O2 -fno-shrink-wrap -ffixed-r10`, `-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp -mthumb`) |
| **Target binary (`Mainboard-20230831.bin`)** | **38,812 B** (`31,144 B` `.text`, `0x08000000`) | Wrapped as `Mainboard-20230831.elf` (`arch = "arm32-thumb"`), SHA-256 `8b5d42a7…`, 335 discovered functions (`31,016 B` code) |
| **FlashForge Custom & Modified (`FUNCTION`)** | **79 functions — 25 EXACT + 54 RELOC (100.0%)** | **8,276 B** across 13 TUs (`ff_lookup.c`: 6 / 2,042 B, `ff_uart_dma.c`: 16 / 1,798 B, `ff_spi_i2c_pwm.c`: 10 / 1,474 B, `ff_system.c`: 5 / 720 B, `ff_gpio_adc.c`: 12 / 714 B, `ff_loadcell_tvoc.c`: 8 / 536 B, `ff_main.c`: 3 / 172 B, `armcm_timer.c`: 8 / 102 B, `n32g45x_it.c`: 7 / 14 B, plus 4 FlashForge-modified Klipper hooks: `sched_main` 264 B, `buttons_event` 208 B, `analog_in_event` 172 B, `command_config_thermocouple` 60 B) |
| **Upstream Klipper v0.11.0 Core (`LIBRARY`)** | **152 functions — 11 EXACT + 141 RELOC (100.0%)** | **12,780 B** across 24 TUs (`note = "Klipper v0.11.0"`; 13 TUs at 100%: `adccmds`, `debugcmds`, `endstop`, `i2ccmds`, `lcd_hd44780`, `neopixel`, `pulse_counter`, `pwmcmds`, `sensor_adxl345`, `sensor_angle`, `spi_software`, `spicmds`, `trsync`; plus `basecmd`, `buttons`, `command`, `gpiocmds`, `lcd_st7920`, `sched`, `sensor_mpu9250`, `stepper`, `thermocouple`, `tmcuart`, and `crc16_ccitt`) |
| **Vendor SDK & C Runtime (`LIBRARY`)** | **51 functions — 44 EXACT + 7 RELOC (100.0%)** | **3,606 B** across 10 TUs: **Nationstech N32G45x StdPeriph SDK** (47 / 3,438 B: `n32g45x_flash_pwr.c` 576 B, `n32g45x_dma_bkp.c` 542 B, `n32g45x_tim.c` 508 B, `n32g45x_rcc.c` 344 B, `n32g45x_usart.c` 334 B, `n32g45x_misc_exti.c` 306 B, `SystemInit` 300 B, `n32g45x_adc.c` 292 B, `n32g45x_gpio.c` 236 B) + **`newlib-nano`** (4 / 168 B in `newlib_crt.c`, `__libc_init_array` at `-Os`) |
| **Total Reconstructed / Matched (`mainboard`)** | **282 / 282 (100.0%) — 80 EXACT + 202 RELOC** | **24,662 / 38,812 B (63.54% of full flash; 79.17% of `31,144 B` `.text`)** across 41 TUs (`80 EXACT (28.3%)`, `202 RELOC (71.6%)`) |
| **Secondary target (`Eboard-20231012.hex`)** | **Extracted, ELF-wrapped & twin-mapped** | `94,590 B` Intel HEX (`c8621a42…`) -> `33,608 B` flash @ `0x08010000` (`fd56bf0b…`). **240 / 282 (85.1%)** anchored Mainboard functions (**20,250 B**) are direct twins in Eboard; whole-binary overlap is **277 twins / 23,394 B (90.00% of Eboard `.text`)** — see [`map-mcu-twins.py`](map-mcu-twins.py) |
| **Toolchain & ABI fingerprint** | **100% verified (13-toolchain sweep)** | GNU Arm Embedded `10.3-2021.10` (GCC `10.3.1 20210824`, Binutils `2.36.1`, `newlib-nano`), Cortex-M4F Thumb-2 (`fpv4-sp-d16`, `softfp`), `-O2 -fno-shrink-wrap -ffixed-r10` |
| **Rebrew CLI verification** | **Pass (`rebrew 6.147.0`)** | `rebrew test --all --no-promote`: `282 functions tested across 41 file(s)`, `EXACT 80 (28.3%)`, `RELOC 202 (71.6%)`, `No status changes.` |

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

### 2. Download & Unpack GNU Arm Embedded Toolchain `10.3-2021.10` (GCC 10.3.1)
Stock `Mainboard-20230831.bin` and `Eboard-20231012.hex` were compiled with `arm-none-eabi-gcc` `10.3.1 20210824` (`10.3-2021.10`, untracked under `build/toolchains/` — never commit toolchains):

```bash
mkdir -p build/toolchains
curl -fSL -o build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 \
  https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2

# Verify SHA-256 checksum
echo "97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3  build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2" | sha256sum -c -
tar -xjf build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 -C build/toolchains/

# Point toolchains/arm-none-eabi-10.3.1.toml host_path at your checkout (absolute path required by rebrew):
TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-arm-none-eabi-10.3-2021.10/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/mcu-rebrew/toolchains/arm-none-eabi-10.3.1.toml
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
- **`newlib-nano` & `libgcc`:** bundled inside `gcc-arm-none-eabi-10.3-2021.10`

### 5. Verify Setup & Run Rebrew
```bash
cd lab/mcu-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"

rebrew toolchain status arm-none-eabi-10.3.1 --json
rebrew test --all --no-promote

# Optional: compare Mainboard <-> Eboard twin overlap
./map-mcu-twins.py
```

Omit `--no-promote` to record verified `EXACT`/`RELOC` status and digests back into `rebrew-functions.toml`.

## Target Binaries & Mainboard ↔ Eboard Shared Source Analysis

Both firmwares are built from a **single unified source tree with `#ifdef` board selection** (confirmed by [`map-mcu-twins.py`](map-mcu-twins.py)):

- **Mainboard (`Mainboard-20230831.bin`):** `38,812 B` (`31,144 B` `.text`, flash base `0x08000000`, `Reset_Handler` `0x08006c5d`, initial SP `0x20020000`, SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a`). Identical across all **29/29** stock OTAs.
- **Extruder Board (`Eboard-20231012.hex`):** `94,590 B` Intel HEX (`c8621a42…`) -> decoded `33,608 B` (`25,992 B` `.text`, flash base `0x08010000`, `Reset_Handler` `0x08015e7d`, SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8`). Identical across **27** OTAs (`2.4.5..5.2.0`); the first 64 KiB (`0x08000000..0x0800ffff`) is the retained Nationstech/FlashForge IAP bootloader, absent from stock OTA archives.
- **Twin Overlap:** **277 twin pairs** (**88 EXACT + 189 RELOC**) totaling **23,394 B** of shared `.text` (**90.00%** of Eboard `.text`, **75.12%** of Mainboard `.text`), with **257/257** strictly monotonic link order (**0 inversions**), byte-identical 2,742 B zlib Klipper identify dicts (`0x080086a0` vs `0x08017280`), and 75/75 identical `command_index` descriptors (73/75 twin handlers; only `finalize_config` and `config_thermocouple` differ).

## Inferred Toolchain & ABI

Full machine-readable audit: [`toolchain-fingerprint.json`](toolchain-fingerprint.json).

| Property | Inferred Value | Primary Evidence |
|---|---|---|
| **Compiler** | **GNU Arm Embedded `10.3-2021.10` (GCC `10.3.1 20210824`)** | 13-toolchain sweep (`5.4..12.3`): GCC `<= 8.3` fails `libgcc`/`libc_nano`; GCC `>= 11.2` adds `register_tm_clones` to `crtbegin.o` and breaks 14 Wave 1 functions; GCC `9.2.1/9.3.1` score `0/19` on `struct gpio_out` codegen (`ldrd` vs `adds+ldmia`); GCC `10.3.1` uniquely matches `command_neopixel_send` (`0x08002610`/`0x08002630`) and `GPIO_InitPeripheral` (`0x08006ca8`) |
| **Binutils & Runtime** | **GNU Binutils `2.36.1`, `newlib-nano`, `libgcc`** | **12/12** runtime objects (`crtbegin.o`, `libgcc.a` `_arm_muldf3`/`_arm_addsubdf3`/`_arm_fixdfsi`/`_arm_truncdfsf2`, `libc_nano.a` `memchr`/`setjmp`/`strcmp`/`memcpy-stub`/`memmove`/`memset`/`lib_a-init`) match **100%** in `thumb/v7e-m+fp/softfp` on both Mainboard and Eboard |
| **Why `build_versions` says `9.2.1`** | Pre-generated `compile_time_request.c` | FlashForge ran Klipper's `compile_time_request.py` once on an Ubuntu 20.04 VM on `2023-03-17` (`?-20230317_182329-ubuntu20-virtual-machine`, Ubuntu `15:9-2019-q4-0ubuntu1`), froze the generated `compile_time_request.c` (identical in both Mainboard and Eboard), and compiled the out-of-tree Nationstech SDK project with GCC `10.3-2021.10` |
| **CPU / ISA** | Cortex-M4F, **Thumb-2** (`-mcpu=cortex-m4 -mthumb`) | Vector table + Thumb-2 codegen + `SystemInit` enabling CPACR CP10/CP11 |
| **Floating-Point ABI** | **FPv4-SP-D16 `softfp`** (`-mfpu=fpv4-sp-d16 -mfloat-abi=softfp`) | `vdiv.f32` in `thermocouple.c` (`0x080040c4`) passing float in `r0`; `vmov s16, r3` integer spill in `neopixel.c` |
| **Optimization & Codegen Flags** | **`-O2 -fno-shrink-wrap -ffixed-r10`** (no LTO; `-Os` for `libc_nano.a`) | Zero shrink-wrapped functions in stock `.text`; register histogram across ALL `.text` in both Mainboard (`r8=268, r9=187, r10=0, fp=113, ip=144`) and Eboard (`r8=224, r9=164, r10=0, fp=92, ip=108`) proves `r10` is never allocated; **282/282** byte-exact/reloc-exact Rebrew matches |
| **Build System** | Out-of-tree Nationstech N32G45x StdPeriph SDK project | Unified Mainboard/Eboard source tree with `#ifdef` board selection + runtime `lookup_static_string_id` (`0x08004970`) / `lookup_encoder` (`0x08004db4`) helpers |
