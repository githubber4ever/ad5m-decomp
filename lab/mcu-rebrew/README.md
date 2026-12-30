# Rebrew lab for factory N32G455 Klipper MCU firmware (AD5M / AD5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and toolchain fingerprint for factory Nationstech N32G455 (Cortex-M4F, Thumb-2) Klipper v0.11.0 MCUs (`Mainboard-20230831.bin`, `Eboard-20231012.hex`, from 5.2.0 `control-2.2.3.tar.xz`).

> **Important:** Never commit stock binaries. Extract/wrap into gitignored `../../build/mcu-rebrew/` via [`extract-mcu.py`](extract-mcu.py). Memory map, provenance, and 3-way `FUNCTION`/`LIBRARY` rules: [`DEPENDENCIES.md`](DEPENDENCIES.md).

## Reconstruction metrics

Both targets build from one shared tree ([`src/mcu/`](src/mcu/), `shared_dir = "src/mcu"`) via `BOARD_MAINBOARD=1` / `BOARD_EBOARD=1` and dual `// ADDRESS: MCU` + `// ADDRESS: EBOARD` anchors on shared twins. Clean-room C (zero raw opcode/data blobs; standard CMSIS instructions in `armcm_boot.c`/`ff_gpio_write.c` only), compiled with GNU Arm Embedded `10.3-2021.10` (`10.3.1 20210824`, `-O2 -fno-shrink-wrap -ffixed-r10 -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp -mthumb`).

### Target 1: `mainboard` (`Mainboard-20230831.bin`, `module = "MCU"`)

| Metric | Value | Notes |
|---|---|---|
| Target (`Mainboard-20230831.bin`) | `38,812 B` (`31,144 B` `.text`, `0x08000000`) | Wrapped `Mainboard-20230831.elf` (`arm32-thumb`), SHA-256 `8b5d42a7…`, 334 funcs (`31,014 B` code + `130 B` align = `31,144 B` `.text`) |
| FlashForge (`FUNCTION`) | 96: 33E + 63R (100%) | `9,842 B` / 16 TUs (`ff_{lookup,uart_dma,spi_i2c_pwm,system,gpio_adc,gpio_write,loadcell_tvoc,main}.c`, `armcm_{boot,timer}.c`, `n32g45x_it.c` + 5 hooks: `sched_main`, `buttons_event`, `analog_in_event`, `command_config_thermocouple`, `command_finalize_config` 1024-move cap) |
| Klipper v0.11.0 (`LIBRARY`) | 169: 12E + 157R (100%) | `15,186 B` / 25 TUs (`note = "Klipper v0.11.0"`) |
| Vendor SDK + RT (`LIBRARY`) | 69: 60E + 9R (100%) | `5,986 B`: N32G45x SDK (48: 42E+6R / `3,814 B`, 9 TUs, incl. `GPIO_ConfigPinRemap`), `newlib-nano` (8: 7E+1R / `374 B`, 4 in `newlib_crt.c` + 4 `match-lib` `libc_nano.a`: `memchr`/`setjmp`/`longjmp`/`strcmp`), `libgcc` (9E / `1,710 B` `match-lib` `libgcc.a`: `__muldf3`/`__aeabi_drsub`/`__subdf3`/`__floatunsidf`/`__floatsidf`/`__extendsfdf2`/`__floatundidf`/`__fixdfsi`/`__truncdfsf2`), `crtbegin.o` (2R / `64 B`), `crti`/`crtn` (2E / `24 B` in `armcm_boot.c`) |
| **Total Matched** | **334 / 334 (100%): 105E + 229R** | **`31,014 / 31,014 B` code (100% code; 99.58% `.text` + `130 B` pad; 79.91% flash)** across 43 C TUs (319 funcs) + 15 archive `LIBRARY` rows (`1,980 B`) |
| Rebrew CLI (`6.149.0`) | Pass | `rebrew test --target mainboard --all --no-promote`: 319 funcs / 43 files (92E 28.8%, 227R 71.1%, 0 changes); `status`: `80.1%` of virtual `.text` (`31,098B / 38,812B`, incl. 84 B padding) |
| Full link (`build-stock-mcu.py`) | **Pass: `38,812 / 38,812 B` (0 diff)** | SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a`; `.isr_vector` 400 B, `.text` 31,144 B, `.rodata` 7,180 B, `.data` 80 B, `.bss` 652 B; 334/334 syms, vectors 18/18, identify dict `2,742 B` exact |

### Target 2: `eboard` (`Eboard-20231012.hex`, `module = "EBOARD"`)

| Metric | Value | Notes |
|---|---|---|
| Target (`Eboard-20231012.hex`) | `33,608 B` (`25,992 B` `.text`, `0x08010000`) | `94,590 B` HEX (`c8621a42…`) → `33,608 B` (`fd56bf0b…`), 300 funcs (`25,904 B` code + `88 B` pad = `25,992 B` `.text`) |
| FlashForge (`FUNCTION`) | 85: 33E + 52R (100%) | `8,118 B` / 16 TUs (shared twins + `#ifdef BOARD_EBOARD`: `main`, `gpio_out_write`, `gpio_adc_setup`, `analog_in_event` hotend safety interlock, `buttons_event`, `sched_main`, `command_finalize_config` 2048-move cap, `command_config_thermocouple`, `thermocouple_task`, `console_task` 32-B magic callback, `ctr_run_{init,task}funcs`, `EXTI15_10_IRQHandler`, `ff_swtimer_{init,poll}`, `ff_eboard_led_init`, `serial_init`) |
| Klipper v0.11.0 (`LIBRARY`) | 170: 14E + 156R (100%) | `15,094 B` / 25 TUs (168 shared twins + IWDG `watchdog_{init,reset}`) |
| Vendor SDK + RT (`LIBRARY`) | 45: 38E + 7R (100%) | `2,692 B`: N32G45x SDK (32: 28E+4R / `2,198 B`, 8 TUs, incl. `SystemInit` VTOR `0x08010000`, `GPIO_{Set,Reset}Bits`), `newlib-nano` (9: 8E+1R / `406 B`, 5 in `newlib_crt.c` incl. `memcmp` + 4 `libc_nano.a`), `crtbegin.o` (2R / `64 B`), `crti`/`crtn` (2E / `24 B`) |
| **Total Matched** | **300 / 300 (100%): 85E + 215R** | **`25,904 / 25,904 B` code (100% code; 99.66% `.text` + `88 B` pad; 77.08% flash)** across 42 C TUs (294 funcs) + 6 archive `LIBRARY` rows (`270 B`) |
| Rebrew CLI (`6.149.0`) | Pass | `rebrew test --target eboard --all --no-promote`: 294 funcs / 42 files (81E 27.5%, 213R 72.4%, 0 changes); `status`: `77.2%` of virtual `.text` (`25,951B / 33,608B`, incl. 47 B padding) |
| Full link (`build-stock-mcu.py`) | **Pass: `33,608 / 33,608 B` (0 diff)** | SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8`; `.isr_vector` 400 B, `.text` 25,992 B, `.rodata` 7,152 B, `.data` 56 B, `.bss` 564 B; 300/300 syms, vectors 12/12, identify dict `2,742 B` exact, `Eboard.hex` (`94,606 B`, 2,106 records) PASS |

### Target 3: `eboard_iap` (clean-room drop-in 64-KiB Eboard IAP, `0x08000000`)

> [!IMPORTANT]
> **Functional drop-in (NOT byte-matched):** Factory 64-KiB IAP (`0x08000000..0x0800FFFF`, absent from OTAs) is rebuilt byte-identically in [`eboard-iap-rebrew/`](../eboard-iap-rebrew/README.md). [`src/eboard_iap/eboard_iap.c`](src/eboard_iap/eboard_iap.c) is a wire-compatible GCC drop-in (`1,260 B` raw → `65,536 B` `eboard_iap_64k.bin` + `eboard_iap.hex`, `-Os -nostdlib -Wall -Wextra -Werror`, `115200 8E1` XMODEM-1K, `"Ready.\r\n"`, `'A'`/`'C'`/`EOT`, `BKP_DR1 == 0x1234` bypass). Build: `python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify`. Factory source sets 8N1 vs 8E1 ([unresolved conflict](../../docs/board-notes/eboard-iap-bootloader.md#2-bootloader-architecture-and-memory-map)); SWD capture: [guide](../../docs/board-notes/eboard-iap-bootloader.md#6-swd-dump-guide).

## Setup

From repo root (requires Python 3.11+, `rebrew >= 6.149.0` via `pipx install "git+https://github.com/maci0/rebrew.git"`):

```bash
# 0. Host prerequisites (bzip2 needed for tar -xjf)
sudo apt-get update && sudo apt-get install -y python3 python3-pip curl tar bzip2 xz-utils

# 1. Install GNU Arm Embedded 10.3-2021.10 into build/toolchains/ (or run make setup-toolchains)
mkdir -p build/toolchains
curl -fSL -o build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 \
  https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2
echo "97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3  build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2" | sha256sum -c -
tar -xjf build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 -C build/toolchains/
sed -i "s|^host_path = .*|host_path = \"$PWD/build/toolchains/gcc-arm-none-eabi-10.3-2021.10/bin\"|" lab/mcu-rebrew/toolchains/arm-none-eabi-10.3.1.toml

# 2. Extract & ELF-wrap stock MCUs from Adventurer5MPro-5.2.0.tgz (official OTA or https://github.com/maci0/ff5adm-fw-archive blobs/stock/Adventurer5MPro-5.2.0.tgz)
./lab/mcu-rebrew/extract-mcu.py /path/to/Adventurer5MPro-5.2.0.tgz

# 3. Verify (omit --no-promote to update rebrew-functions.toml)
cd lab/mcu-rebrew && export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status arm-none-eabi-10.3.1 --json
rebrew test --target mainboard --all --no-promote
rebrew test --target eboard --all --no-promote
python3 build-stock-mcu.py --target all --verify
./map-mcu-twins.py --no-stock-scan
```

Upstream refs (optional, TUs are self-contained; see [`DEPENDENCIES.md`](DEPENDENCIES.md)): Klipper [`v0.11.0`](https://github.com/Klipper3d/klipper/tree/v0.11.0), N32G45x StdPeriph SDK, `newlib-nano`/`libgcc` bundled with GCC 10.3.1.

## Target binaries and twin overlap

Confirmed via [`map-mcu-twins.py`](map-mcu-twins.py):
- **Mainboard (`Mainboard-20230831.bin`):** `38,812 B`, base `0x08000000`, `Reset_Handler 0x08006c5d`, SP `0x20020000`, identical across 29/29 OTAs.
- **Eboard (`Eboard-20231012.hex`):** `94,590 B` HEX → `33,608 B` @ `0x08010000`, `Reset_Handler 0x08015e7d`, identical across 27 OTAs (`2.4.5..5.2.0`).
- **Twins:** 277 pairs (88E+189R) = `23,394 B` `.text` (90.00% of Eboard, 75.12% of Mainboard), 257/257 monotonic link order (0 inversions), byte-identical `2,742 B` zlib Klipper identify dicts (`0x080086a0` vs `0x08017280`), 75/75 identical `command_index` entries (73/75 twin handlers; only `finalize_config` and `config_thermocouple` differ).

## Inferred toolchain and ABI

Full audit: [`toolchain-fingerprint.json`](toolchain-fingerprint.json).

| Property | Value | Evidence |
|---|---|---|
| Compiler / Binutils / RT | GNU Arm Embedded `10.3-2021.10` (`10.3.1 20210824`), Binutils `2.36.1`, `newlib-nano`, `libgcc` | 13-toolchain sweep (`5.4..12.3`): `<=8.3` fails `libgcc`/`libc_nano`; `>=11.2` adds `register_tm_clones` & breaks 14 Wave-1 funcs; `9.2.1`/`9.3.1` score 0/19 on `struct gpio_out` (`ldrd` vs `adds+ldmia`); `10.3.1` uniquely matches `command_neopixel_send` (`0x08002610`/`0x08002630`), `GPIO_InitPeripheral` (`0x08006ca8`), and 12/12 `thumb/v7e-m+fp/softfp` RT objects |
| Why `build_versions` says `9.2.1` | Frozen `compile_time_request.c` | Generated once on Ubuntu 20.04 (`?-20230317_182329-ubuntu20-virtual-machine`, Ubuntu `15:9-2019-q4-0ubuntu1`), reused in both boards, then compiled in the N32G45x SDK project with GCC `10.3-2021.10` |
| CPU / FP / Flags | Cortex-M4F Thumb-2, FPv4-SP-D16 `softfp`, `-O2 -fno-shrink-wrap -ffixed-r10` (no LTO; `-Os` `libc_nano.a`) | `SystemInit` enables CPACR CP10/CP11; `vdiv.f32` (`0x080040c4`, float in `r0`), `vmov s16, r3` spill; 0 shrink-wrapped funcs; register histogram proves `r10=0` on both boards (`r8=268, r9=187, fp=113, ip=144` / `r8=224, r9=164, fp=92, ip=108`) |
| Build system | Out-of-tree N32G45x StdPeriph SDK project | Shared tree w/ `#ifdef` + runtime `lookup_static_string_id` (`0x08004970`) / `lookup_encoder` (`0x08004db4`) |
