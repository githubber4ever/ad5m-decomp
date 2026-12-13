# Factory N32G455 MCU Firmware Dependency & Library Inventory

Complete provenance and Rebrew attribution inventory for FlashForge's factory **Nationstech N32G455 (ARM Cortex-M4F, Thumb-2)** Klipper v0.11 MCU firmwares:

- **`Mainboard-20230831.bin`**: `38,812 B`, flash base `0x08000000`, SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a`
- **`Eboard-20231012.hex`** (`94,590 B`, SHA-256 `c8621a4279770d1c13e0e32c17d608979536bc4eb3f4516443d15c13dd65bcac`) -> decoded **`Eboard-20231012.bin`**: `33,608 B`, flash base `0x08010000`, SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8`

---

## 1. Rebrew Attribution Rules (`FUNCTION` vs `LIBRARY`)

To keep reconstruction metrics honest and cleanly distinguish FlashForge/Klipper application firmware from vendor peripheral SDK and C runtime libraries:

- **First-Party FlashForge & Klipper v0.11 Application Firmware (`FUNCTION`)**:
  - Marked with `// FUNCTION: MCU 0x<va>` and `kind = "FUNCTION"` in `rebrew-functions.toml`.
  - Covers:
    1. **Klipper v0.11 MCU core** (`adccmds.c`, `basecmd.c`, `buttons.c`, `command.c`, `debugcmds.c`, `endstop.c`, `gpiocmds.c`, `i2ccmds.c`, `lcd_hd44780.c`, `lcd_st7920.c`, `neopixel.c`, `pulse_counter.c`, `pwmcmds.c`, `sched.c`, `sensor_adxl345.c`, `sensor_angle.c`, `sensor_mpu9250.c`, `spi_software.c`, `spicmds.c`, `stepper.c`, `thermocouple.c`, `tmcuart.c`, `trsync.c`), adapted by FlashForge for out-of-tree compilation (runtime `lookup_static_string_id` / `lookup_encoder` helpers instead of `compile_time_request.py` macros).
    2. **FlashForge N32G455 board port & proprietary extensions** (`main`, IRQ/SysTick/UART/DMA/ADC/GPIO/SPI/I2C/PWM/timer glue, plus proprietary Mainboard loadcell/MAX31856 and TVOC/MAX31865 UART/DMA/float spoofing logic).
- **Vendor SDK & Toolchain Static Libraries (`LIBRARY`)**:
  - Marked with `// LIBRARY: MCU 0x<va>` and `kind = "LIBRARY"` in `rebrew-functions.toml`, with the library name recorded in `note`.
  - Covers:
    1. **Nationstech N32G45x StdPeriph SDK** (`n32g45x_gpio.c`, `n32g45x_rcc.c`, `n32g45x_usart.c`, `n32g45x_dma.c`, `n32g45x_tim.c`, `n32g45x_adc.c`, `n32g45x_spi.c`, `n32g45x_i2c.c`, `misc.c`, `system_n32g45x.c`, `startup_n32g45x.s`).
    2. **`newlib-nano` & `libgcc`** (`__libc_init_array`, `memcpy`, `memset`, `memmove`, `_sbrk`, ARM EABI helpers, CRT startup).

---

## 2. `Mainboard-20230831.bin` Memory & Code Map (`38,812 B`, `0x08000000..0x0800979c`)

| Address Range | Size | Section / Component | Rebrew Kind | Notes |
|---|---:|---|---|---|
| `0x08000000..0x0800018f` | 400 B | Cortex-M4F Vector Table (`g_pfnVectors`) | `LIBRARY` (startup) | Initial SP `0x20020000`, `Reset_Handler` `0x08006c5d`, `Default_Handler` `0x08006ca5`, 18 active exception/IRQ vectors |
| `0x08000190..0x080007ef` | 1,632 B | CRT / early Klipper init & allocator helpers | `LIBRARY` / `FUNCTION` | `frame_dummy`, `alloc` helpers |
| `0x080007f0..0x080047ff` | 16,400 B | Klipper v0.11 MCU core (alphabetical TUs) | `FUNCTION` | `adccmds`, `basecmd`, `buttons`, `command`, `debugcmds`, `endstop`, `gpiocmds`, `i2ccmds`, `lcd_*`, `neopixel`, `pulse_counter`, `pwmcmds`, `sched`, `sensor_*`, `spi*`, `stepper`, `thermocouple` (w/ FlashForge float loadcell/TVOC), `tmcuart`, `trsync` |
| `0x08004800..0x08006c5b` | 9,308 B | FlashForge N32G455 platform port + `main` + IRQs | `FUNCTION` | `SystemInit` (`0x08005680`), runtime string/encoder lookup (`0x08004970`, `0x08004db4`), UART/DMA/loadcell/TVOC/timer/GPIO/ADC/SPI/I2C/PWM drivers, `main` (`0x08006790`), `SysTick_Handler` (`0x08006b40`), `command_reset` (`0x08006a6c`), `crc16_ccitt` |
| `0x08006c5c..0x08006ca7` | 76 B | `Reset_Handler` & `Default_Handler` | `LIBRARY` | `startup_n32g45x.s` (`.data` copy `0x0800974c -> 0x20000000` 80 B, `.bss` zero `0x20000050..0x200002dc` 652 B) |
| `0x08006ca8..0x08007853` | 2,988 B | Nationstech N32G45x StdPeriph SDK | `LIBRARY` | `GPIO_InitPeripheral`, `GPIO_ConfigPinRemap`, `RCC_*`, `USART_*`, `DMA_*`, `TIM_*`, `ADC_*`, `SPI_*`, `I2C_*`, `NVIC_*` |
| `0x08007854..0x08007b3f` | 748 B | `newlib-nano` / `libgcc` | `LIBRARY` | `__libc_init_array` (`0x08007a78`), `memcpy`/`memset`/`memmove`/EABI helpers |
| `0x08007b40..0x0800974b` | 7,180 B | `.rodata` (strings, `command_index`, identify dict) | Data | Zlib Klipper identify dict @ `0x080086a0..0x08009156` (2,742 B), `command_index` (75 entries × 12 B) @ `0x08009168` |
| `0x0800974c..0x0800979b` | 80 B | `.data` initializers (LMA -> `0x20000000`) | Data | Copied to SRAM by `Reset_Handler` |
| **Total** | **38,812 B** | **Complete `Mainboard-20230831.bin`** | — | **~305 total functions across ~31,152 B `.text`** |

---

## 3. Component Provenance Summary

| Component | Version / Identity | License | Upstream / Source |
|---|---|---|---|
| **Klipper MCU Core** | `v0.11.0` era (built `2023-03-17`, out-of-tree) | GPL-3.0 | [`Klipper3d/klipper` (`v0.11.0`)](https://github.com/Klipper3d/klipper/tree/v0.11.0) (`src/*.c`) |
| **Nationstech N32G45x StdPeriph SDK** | N32G45x Firmware Library (`n32g45x_*.c`) | BSD-3-Clause | Nationstech N32G45x SDK |
| **FlashForge N32G455 Board Port & Loadcell/TVOC** | Proprietary AD5M/AD5M Pro extensions | Proprietary (clean-room reconstructed here) | Reverse-engineered from `Mainboard-20230831.bin` / `Eboard-20231012.hex` |
| **`newlib-nano` & `libgcc`** | GNU Arm Embedded `9-2019-q4-major` (GCC `9.2.1` + Binutils `2.34`) | BSD / GPL-3.0-with-GCC-exception | [ARM Developer (`gcc-arm-none-eabi-9-2019-q4-major`)](https://developer.arm.com/-/media/Files/downloads/gnu-rm/9-2019q4/gcc-arm-none-eabi-9-2019-q4-major-x86_64-linux.tar.bz2) |
