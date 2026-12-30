# Factory N32G455 MCU firmware dependency and library inventory

Provenance and Rebrew attribution for factory N32G455 (Cortex-M4F, Thumb-2) Klipper v0.11.0 MCUs:
- `Mainboard-20230831.bin`: `38,812 B` (`31,144 B` `.text`), base `0x08000000`, SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a` (29/29 OTAs).
- `Eboard-20231012.hex` (`94,590 B`, `c8621a4279770d1c13e0e32c17d608979536bc4eb3f4516443d15c13dd65bcac`) → `Eboard-20231012.bin`: `33,608 B` (`25,992 B` `.text`), base `0x08010000`, SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8` (27 OTAs `2.4.5..5.2.0`; 1-B delta in `finalize_config` vs `2.3.7`).

## 1. Rebrew attribution rules (`FUNCTION` vs `LIBRARY`)

1. **FlashForge custom & modified (`kind = "FUNCTION"`):**
   - `mainboard` 79 funcs (25E+54R, `8,276 B`, 13 TUs); `eboard` 66 funcs (25E+41R, `6,512 B`, 13 TUs: 55 twins + 11 `#ifdef BOARD_EBOARD`).
   - Board port/drivers: `ff_lookup.c` (`lookup_static_string_id`/`lookup_encoder`/`ctr_run_*`), `ff_uart_dma.c` (Mainboard UART4/5 + DMA1/2 + console TX), `ff_spi_i2c_pwm.c`, `ff_system.c` (`gpio_peripheral`, `dynalloc_start`), `ff_gpio_adc.c`, `ff_loadcell_tvoc.c` (Mainboard EXTI15/TIM4/swtimer; Eboard EXTI11/TIM4/swtimer + PB7 interlock LED), `ff_main.c` (`USART1_IRQHandler`, `serial_{enable_tx_irq,init}`), `armcm_timer.c`, `n32g45x_it.c`.
   - 4 modified Klipper hooks (`#ifdef BOARD_EBOARD`): `analog_in_event` (Eboard thermistor interlock), `buttons_event` (`ff_button0_state` both + `ff_button2_state` Mainboard), `sched_main`, `command_config_thermocouple`.
2. **Upstream Klipper v0.11.0 (`kind = "LIBRARY"`, `note = "Klipper v0.11.0"`):**
   - `mainboard` 152 funcs (11E+141R, `12,780 B`, 24 TUs); `eboard` 154 funcs (13E+141R, `12,832 B`, 25 TUs: + Eboard IWDG `watchdog_{init,reset}` in `ff_system.c`).
   - Unmodified modules: `adccmds`, `basecmd`, `buttons`, `command`, `debugcmds`, `endstop`, `gpiocmds`, `i2ccmds`, `lcd_hd44780`, `lcd_st7920`, `neopixel`, `pulse_counter`, `pwmcmds`, `sched`, `sensor_{adxl345,angle,mpu9250}`, `spi_software`, `spicmds`, `stepper`, `thermocouple`, `tmcuart`, `trsync`, `crc16_ccitt` (`armcm_timer.c`), Eboard `watchdog_*`.
3. **Vendor SDK & C runtime (`kind = "LIBRARY"`):**
   - `mainboard` 51 funcs (44E+7R, `3,606 B`, 10 TUs): N32G45x StdPeriph SDK 47 (41E+6R, `3,438 B`, 9 TUs: `n32g45x_{adc,dma_bkp,flash_pwr,gpio,misc_exti,rcc,tim,usart}.c` + `SystemInit`); `newlib-nano` 4 (3E+1R, `168 B` in `newlib_crt.c`: `__libc_init_array`, `memcpy`, `memmove`, `memset`).
   - `eboard` 37 funcs (32E+5R, `2,398 B`, 9 TUs): N32G45x SDK 32 (28E+4R, `2,198 B`, 8 TUs: 29 twins + `SystemInit` VTOR `0x08010000`, `GPIO_{Set,Reset}Bits`); `newlib-nano` 5 (4E+1R, `200 B`: + `memcmp`).

> Format=3 rule: `src/mcu/*.c` carry only `// ADDRESS: MCU` / `EBOARD` markers; `kind`/`note`/`size`/`symbol`/`cflags` live exclusively in `rebrew-functions.toml`.

## 2. `Mainboard-20230831.bin` memory map (`38,812 B`, `0x08000000..0x0800979c`)

| Range | Size | Component | Kind / Note | Notes |
|---|---:|---|---|---|
| `0x08000000..0x0800018f` | 400 B | Vector table (`g_pfnVectors`) | `LIBRARY` | SP `0x20020000`, Reset `0x08006c5d`, Default `0x08006ca5`, 18 vectors |
| `0x08000190..0x0800095f` | 2,000 B | `crtbegin.o` + `libgcc.a` softfp | `LIBRARY` (`libgcc`) | `frame_dummy` (`0x08000190`), `_arm_{muldf3,addsubdf3,fixdfsi,truncdfsf2}` |
| `0x08000960..0x0800486f` | 16,144 B | Klipper v0.11.0 (23 TUs) | `LIBRARY` / `FUNCTION` (4 hooks) | `adccmds`..`trsync` |
| `0x08004870..0x08006c5b` | 9,196 B | FF N32G455 port + `main` + IRQs | `FUNCTION` (`SystemInit`/`crc16_ccitt` `LIBRARY`) | `SystemInit` (`0x08005680`), lookups (`0x08004970`, `0x08004db4`), `main` (`0x08006790`), `SysTick` (`0x08006b40`), `crc16_ccitt` (`0x08006c20`) |
| `0x08006c5c..0x08006ca7` | 76 B | `Reset_Handler`/`Default_Handler` | `LIBRARY` | `.data` `0x0800974c→0x20000000` (80 B), `.bss` `0x20000050..0x200002dc` (652 B) |
| `0x08006ca8..0x08007a77` | 3,536 B | N32G45x StdPeriph SDK | `LIBRARY` | `GPIO`/`USART`/`RCC`/`NVIC`/`EXTI`/`ADC`/`TIM`/`FLASH`/`DMA` |
| `0x08007a78..0x08007b3f` | 200 B | `newlib-nano` | `LIBRARY` | `__libc_init_array` (`0x08007a78`), `memchr`, `setjmp`, `strcmp`, `memcpy`/`memmove`/`memset` |
| `0x08007b40..0x0800979b` | 7,260 B | `.rodata` (`0x08007b40..0x0800974b`, 7,180 B) + `.data` (80 B) | Data | Zlib identify dict @ `0x080086a0..0x08009156` (2,742 B), `command_index` (75×12 B) @ `0x08009168` |

## 3. Provenance summary

Pinned upstream submodules (`third_party/klipper`, `third_party/n32g45x-sdk`) are initialized via `git submodule update --init --depth 1` (see [`third_party/README.md`](../../third_party/README.md)).

| Component | Version | License | Source |
|---|---|---|---|
| FF N32G455 port & extensions | Proprietary AD5M/Pro HAL + loadcell/TVOC | Proprietary (clean-room reconstructed here) | Reverse-engineered from stock MCUs |
| Klipper MCU core | `v0.11.0` (dict `2023-03-17`) | GPL-3.0 | [`Klipper3d/klipper@v0.11.0`](https://github.com/Klipper3d/klipper/tree/v0.11.0) (`third_party/klipper`) |
| N32G45x StdPeriph SDK | N32G45x Firmware Library | BSD-3-Clause | `third_party/n32g45x-sdk` |
| `newlib-nano` & `libgcc` | GNU Arm Embedded `10.3-2021.10` (`10.3.1` / Binutils `2.36.1`) | BSD / GPL-3.0-with-GCC-exception | [ARM Developer](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2) |
