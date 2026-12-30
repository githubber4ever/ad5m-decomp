# Eboard 64-KiB IAP bootloader (`0x08000000`) and N32G455 reference

Reference for the resident 64-KiB IAP bootloader (`0x08000000..0x0800FFFF`) on the AD5M / AD5M Pro Extruder Board (Eboard) Nationstech N32G455, official datasheets/manuals, and SWD capture.

> [!IMPORTANT]
> - **Factory SWD dump** (`ad5mpro_eboard_bootloader.bin`, 65,536 B, SHA-256 `f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db`, staged via `ad5m-decomp-deps` at `original/mcu-rebrew/ad5mpro_eboard_bootloader.{bin,elf}`): Keil MDK 5.29 / ARMCC 5.06u6 (`build 750`, `--cpu=Cortex-M4.fp -O0 --c99 -D__MICROLIB`). Layout: `0x08000000..0x0800248B` (9,356 B active IAP: SP `0x20002908`, Reset `0x080001ad`, `USART1_IRQHandler` + DMA RX, `FLASH_EraseOnePage` × 80 = 160 KiB, `FLASH_ProgramWord`, `BKP_ReadBkpData(4) == 0x1234`), `0x0800248C..0x080027FF` (884 B `0xFF` pad to 2-KiB boundary), `0x08002800..0x0800FFFF` (55,296 B leftover wafer-test image `HELLO NZ3601 FT/CP COS V1.09`, `May 18 2020`). Absent from all stock OTAs (which ship only `Eboard-20231012.hex` at `0x08010000`).
> - **Factory reconstruction (`lab/eboard-iap-rebrew/`):** 63/63 C funcs (30 FF + 9 SDK v1.x overrides + 24 SDK v2.2), 16/16 microlib RT objects, 64/64 B `.constdata`, 164/164 B compressed `.data` (`ER_RW` `0x2e0` B) → **9,356/9,356 B**, 0 diffs (SHA-256 `8b28b92a…`) via `make test-eboard-iap`. `src/factory_vec23.s` reproduces `vec[23] = 0x085C01C7`; `--clean-vectors` uses `Default_Handler`.
> - **Clean-room GCC drop-in:** [`lab/mcu-rebrew/src/eboard_iap/eboard_iap.c`](../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) + [`eboard_iap.ld`](../../lab/mcu-rebrew/linker/eboard_iap.ld) via `python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify` → `build/mcu-rebrew/out/{eboard_iap.bin (1,260 B, SP 0x20020000, Reset 0x08000155), eboard_iap_64k.bin (65,536 B, 0xFF-padded), eboard_iap.hex (3,598 B)}`. Functional replacement (`USART1` `PA9`/`PA10` `115200 8E1` `WL=1`, `BKP_DR1 == 0x1234` bypass, 2-KiB erase / 32-bit write; compatible with `IAPCommand`, `boot_eboard_mcu`, `eboard-iap.py`, `flash_iap.py`, `Eboard-20231012.hex`), **not** byte-identical to ARMCC.

## 2. Bootloader architecture and memory map

| Property | Verified value | Provenance |
|---|---|---|
| MCU | Nationstech N32G455 (`N32G455xC`/`xE`, Cortex-M4F, 144 MHz, 12 MHz HSE, 512 KiB Flash, 144 KiB SRAM) | Stock `Eboard-20231012.hex` + PCB scans (`g992`) |
| Bootloader / App | `0x08000000..0x0800FFFF` (64 KiB, pages 0–31 @ 2 KiB) / `0x08010000..0x0807FFFF` (448 KiB, `VTOR=0x08010000`) | `Eboard-20231012.hex`, `kiln-os`, [`eboard.ld`](../../lab/mcu-rebrew/linker/eboard.ld) |
| App check | Factory: `(initial_SP & 0x2FFE0000) == 0x20020000` (`kiln-os` documents `0x20000000`) | [`main.c`](../../lab/eboard-iap-rebrew/src/main.c#L18), `djvalic/kiln-os` |
| Host UART | MCU `USART1` (`PA9` TX / `PA10` RX) ↔ T113-S3 `/dev/ttyS1` (`uart1`, `PG6`/`PG7`) | Stock `kernel.dts` + `xblax` `boot_eboard_mcu.c` |
| Serial framing | `115200 8E1` (even parity, `INPCK` clear) in IAP; `230400 8N1` in Klipper | `free-ad5x` `IAPCommand.c` + `kiln-os` `flash_iap.py`. **Unresolved:** factory source sets `USART_PE_NO` (8N1, [`bsp_uart.c`](../../lab/eboard-iap-rebrew/src/bsp_uart.c#L131)); keep hardware-tested `8E1` until measured. |
| Warm-reset bypass | `BKP_DAT1` (`BKP_DR1`) @ `0x40006C04 == 0x1234` | [`armcm_reset()`](../../lab/mcu-rebrew/src/mcu_boot/cmsis_irq.c#L74-L84) enables `RCC_APB1_PERIPH_PWR\|BKP` (`0x18000000`), `PWR_BackupAccessEnable(ENABLE)`, `BKP_WriteBkpData(4, 0x1234U)`, `SCB->AIRCR = 0x05FA0004`. |

**Boot decision tree:**
1. **Cold power-on (`BKP_DR1 != 0x1234`):** loops transmitting `"Ready."` (or `"Ready\r\n"`) at `115200 8E1`, waiting indefinitely for `'A'` (`0x41`, jump to app) or `'C'` (`0x43`, flash upload).
2. **Warm reset (`FIRMWARE_RESTART`, `BKP_DR1 == 0x1234`):** skips `"Ready."`, sets `VTOR = 0x08010000`, jumps straight to app.
3. **Enter IAP from Klipper:** run `stty 230400 < /dev/ttyS1`, then `printf '~ \x1c Request Serial Bootloader!! ~' > /dev/ttyS1` (230400 8N1; modded builds reset without `0x1234`; stock `app_startup.sh` uses a cold power cycle when `/opt/PROGRAM/control/<ver>/Update` exists).

## 3. Wire protocol (`IAPCommand`, custom XMODEM-1K)

From Ghidra decompilation of `IAPCommand` (`sterling5241/free-ad5x` `ifs/iap/IAPCommand.c`) and live hardware verification (`djvalic/kiln-os` `tools/flash_iap.py`). Implemented and unit-tested in [`eboard-iap.py`](../../br-external/package/ad5m-tools/src/eboard-iap.py) ([`test_ad5m_tools.py`](../../tests/release/test_ad5m_tools.py)).

- **Port:** `115200 8E1` raw (`iflag=0` w/ `INPCK` clear, `oflag=0`, `cflag=CS8|CREAD|CLOCAL|PARENB`).
- **Control bytes:** `0x01` `SOH` (start 1,030-B frame, H→M), `0x04` `EOT` (end, H→M), `0x06` `ACK` (M→H), `0x07` `HD` (`"Update :HD"` skip, M→H), `0x15` `NAK` (CRC/framing error, resend, M→H), `0x41` `'A'` (boot `0x08010000`, H→M), `0x43` `'C'` (sync/download mode, H→M).
- **Boot-only sequence:** wait for `"Ready."` @ `115200` → send `'A'` → receive `0x06` → app boots at `0x08010000` (`230400 8N1`).
- **Flash sequence (`IAPCommand <file.hex> /dev/ttyS1`):**
  1. Send `'C'` (`0x43`) at 1 Hz until `0x06` (`ACK`) or `0x07` (`HD` skip).
  2. Stream sequential 1,030-B frames from `0x08010000`: `0x01(1) | seq(1, 0-based mod 256) | valid_len(2 LE, 1..1024; 0x0400 full) | data(1024, 0xFF-padded) | crc16_ccitt_xmodem(2 LE, poly 0x1021 init 0x0000 over all 1024 B)`.
  3. On `0x06`, advance (`0x08010000 + block*1024`); on `0x15`, resend (≤ 10 retries). **Safety rule (`kiln-os`):** resend **only** on explicit `NAK` (`0x15`), never on timeout/lost `ACK` (stock bootloader already incremented its write pointer; abort before `EOT` and power-cycle on timeout).
  4. Send `0x04` (`EOT`) → `0x06`; send `'A'` (`0x41`) → `0x06` (boots app). Stock `IAPCommand` then runs `touch /root/N32`, removes `./Update`, `sync()`, and prints `STM32iap finished NA.`.

## 4. Official Nationstech / NSING N32G455 docs, SDKs, and tools

Product portals: [NSING (EN)](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) · [Nationstech (CN)](https://www.nationstech.com/product/general/n32g/n32g45x/n32g455/).

| Document | Ver | Scope & links |
|---|---|---|
| Datasheet (`EN_DS_N32G455`) | V2.6.0 | Pinouts, memory map, clocks, Flash/SRAM. [PDF Mirror](https://285624.selcdn.ru/syms1/iblock/48e/48e6965fa8f787f7127b9b8bf0a2ed5b/57f1e237509bd5eacc484c99a5833fb7.pdf) · [NSING](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) |
| Product Brief | V1.4.0 | Peripheral/package matrix. [PDF](https://www.nsing.com.sg/uploads/packs/1662453005463021.pdf) |
| User Manual (`UM_N32G45x`) / Errata (`ES_N32G455`) | V3.5.0 / V1.5.0 | `FLASH` (`0x40022000`, 2-KiB erase/32-bit write), `BKP` (`0x40006C00`), `PWR` (`0x40007000`), `RCC` (`0x40021000`), `USART1` (`0x40013800`), `AFIO`, `BOOT0`/`1`, RDP L0–L2. [NSING Portal](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) |
| BOOT Interface User Guide | V1.2.0 | Mask-ROM USART/DFU protocol (`0xAA 0x55`, `CMD_SET_BR`, `CMD_GET_INF`, erase/write/CRC32; Mainboard `NationsCommand`). [PDF EN](https://www.nationstech.com/uploads/Microcontrollers/N32G4FRxx_V3.2.0/8-User_Guide/EN_UG_N32G45x&N32G4FR&N32WB452_Series_BOOT_interface_instruction_use_guide_V1.2.pdf) · [PDF CN](https://www.nationstech.com/uploads/%E9%80%9A%E7%94%A8MCU/N32G4FR/%E8%8A%AF%E7%89%87%E6%96%87%E6%A1%A3/%E4%BD%BF%E7%94%A8%E6%8C%87%E5%8D%97/UG_N32G45x&N32G4FR&N32WB452%E7%B3%BB%E5%88%97BOOT%E6%8E%A5%E5%8F%A3%E6%8C%87%E4%BB%A4%E4%BD%BF%E7%94%A8%E6%8C%87%E5%8D%97.pdf) |
| Serial IAP App Note | V1.1.0 | IAP architecture, erase/write, jump-to-app. [NSING](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) · [EEWorld](https://en.eeworld.com.cn/bbs/thread-1202623-1-1.html) |
| Jump to BOOT App Note | V1.2.0 | Jump to ROM BOOT w/o `BOOT0` (`HSI+PLL` 72 MHz). [NSING](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) · [Scribd](https://www.scribd.com/document/748423124/AN-N32G45x-N32G4FR-N32WB452%E7%B3%BB%E5%88%97BOOT%E8%B7%B3%E8%BD%AC%E5%BA%94%E7%94%A8%E7%AC%94%E8%AE%B0V1) · [GitHub](https://github.com/zxf1023818103/Nations.N32G45X_bootjump) |
| Hardware Design / GCC / Low Power / ADC Guides | V1.1 / V3.0 / V1.1 / V1.1 | [HW Design](https://www.nsing.com.sg/uploads/EN_UG_N32G45X_N32G4FR_Series_Hardware_Design_Guide.pdf) · [GCC](https://www.nsing.com.sg/uploads/EN_AN_N32A455_N32G45x_N32G4FR_N32WB452_N32G43x_N32L43x_N32L40x_GCCDevelopmentEnvironmentApplicationNote_V3.0.pdf) · [Low Power (`BKP_DATx`)](https://nsing.com.sg/uploads/MCUProducts/N32G451/Chip_Documentation/Application_Note/EN_AN_N32G45x_N32G4FR_N32WB452_Series_Low_Power_Application_Note.pdf) · [ADC (`<=72 MHz`)](https://www.nsing.com.sg/uploads/Microcontrollers/N32G455xx_V3.5.0/8-User_Guide/EN_UG_N32G4x_N32L4x_Series_ADC_User_Guide_V1.1.0.pdf) |

- **SDK mirrors:** [NSING-Community/N32G45x-SDK](https://github.com/NSING-Community/N32G45x-SDK) · [NationsTechCoreLib/N32G455xx](https://github.com/NationsTechCoreLib/N32G455xx) · [axfnull/N32G45x_CodeLib](https://github.com/axfnull/N32G45x_CodeLib) (V2.1.0)
- **Host flashers & alt bootloaders:** [kiln-os `flash_iap.py`](https://github.com/djvalic/kiln-os/blob/main/tools/flash_iap.py) · [`eboard-iap.py`](../../br-external/package/ad5m-tools/src/eboard-iap.py) · [xblax `boot_eboard_mcu.c`](https://github.com/xblax/flashforge_ad5m_klipper_mod/blob/master/device_tools/mcu/boot_eboard_mcu.c) · [Katapult (`n32g45x`)](https://github.com/loss-and-quick/katapult/tree/n32g45x)

## 6. SWD dump guide

### 6.1 Target files & wiring (3.3 V ONLY, NEVER 5 V)

| File | Range | Size | Purpose |
|---|---|---:|---|
| `eboard_iap_64k.bin` *(required)* | `0x08000000..0x0800FFFF` | `65,536 B` | Factory 64-KiB IAP |
| `eboard_full_512k.bin` *(recommended)* | `0x08000000..0x0807FFFF` | `524,288 B` | Full flash backup (cross-check `0x08010000` vs stock `Eboard-20231012.bin`) |
| `eboard_optbytes.bin` / `eboard_sysmem.bin` *(opt)* | `0x1FFFF800..0x1FFFF80F` / `0x1FFFF000..0x1FFFF7FF` | `16 B` / `2,048 B` | Option bytes (RDP/WRP) / system memory header |

Power off, open extruder shroud, wire ST-Link V2 / CMSIS-DAP / J-Link directly to N32G455: `SWDIO`→`PA13` (LQFP48 p34 / 64 p46 / 100 p72), `SWCLK`→`PA14` (p37/49/76), `NRST`→`NRST` (p7/7/14, for `connect_assert_srst`), `GND`→GND, `3.3V` sense-only (**never** dual-power if toolhead cable is live). See also [`FLASHING-AND-RECOVERY.md`](../FLASHING-AND-RECOVERY.md#dumping-flash-via-swd-capturing-the-missing-64-kib-eboard-iap).

> [!CAUTION]
> **RDP Safety:** If reads fault or return all `0x00`/`0xFF` (RDP Level 1), **NEVER** `unlock`, `mass_erase`, or clear RDP in Option Bytes; clearing RDP mass-erases all 512 KiB and destroys the 64-KiB factory IAP.

### 6.2 Capture commands (OpenOCD / `pyocd` / J-Link)

```bash
# Option A: OpenOCD (ST-Link V2; for CMSIS-DAP use interface/cmsis-dap.cfg + 'transport select swd';
#           if DBGMCU CPUTAPID fails, add -c "set CPUTAPID 0x2ba01477" before stm32f1x.cfg)
openocd -f interface/stlink.cfg -c "transport select hla_swd" -c "set WORKAREASIZE 0x4000" \
  -c "source [find target/stm32f1x.cfg]" -c "reset_config srst_only srst_nogate connect_assert_srst" \
  -c "init; halt" \
  -c "dump_image eboard_iap_64k.bin 0x08000000 0x10000" \
  -c "dump_image eboard_full_512k.bin 0x08000000 0x80000" \
  -c "dump_image eboard_optbytes.bin 0x1FFFF800 0x10" -c "resume; exit"

# Option B: pyocd (confirm chip suffix on package: n32g455ccl7/rel7/vel7)
pip install pyocd && pyocd pack install n32g455
pyocd cmd -t n32g455rel7 -c "halt" \
  -c "savemem 0x08000000 0x10000 eboard_iap_64k.bin" \
  -c "savemem 0x08000000 0x80000 eboard_full_512k.bin" \
  -c "savemem 0x1FFFF800 0x10 eboard_optbytes.bin" -c "go"

# Option C: J-Link Commander
JLinkExe -device Cortex-M4 -if SWD -speed 1000 -autoconnect 1 <<'EOF'
h
savebin eboard_iap_64k.bin 0x08000000 0x10000
savebin eboard_full_512k.bin 0x08000000 0x80000
savebin eboard_optbytes.bin 0x1FFFF800 0x10
g
exit
EOF
```

### 6.3 Verify and stage (NEVER commit dumps to this public repo)

```bash
hexdump -C -n 64 eboard_iap_64k.bin          # Word 0 SP in 0x20000000..0x20020000; Word 1 odd Reset in 0x08000040..0x0800FFFF
strings -t x eboard_iap_64k.bin | head -n 30 # Expect "Ready" banner
dd if=eboard_full_512k.bin bs=1 skip=65536 count=33608 status=none | sha256sum
# Expect stock Eboard-20231012.bin SHA-256: fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8
sha256sum eboard_iap_64k.bin eboard_full_512k.bin eboard_optbytes.bin
```

Archive privately (e.g. `maci0/reforge-dsp-inputs`) and copy locally to `build/mcu-rebrew/eboard_iap_64k.bin`; [`lab/eboard-iap-rebrew/`](../../lab/eboard-iap-rebrew/README.md) rebuilds the active 9,356 B byte-identically.
