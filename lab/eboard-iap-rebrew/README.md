# Factory AD5M Pro Eboard 64-KiB IAP bootloader (`lab/eboard-iap-rebrew/`, ARMCC 5.06u6)

Clean-room decompilation of the resident 64-KiB IAP bootloader on the AD5M Pro extruder board (`0x08000000..0x0800FFFF`, Nationstech N32G455 Cortex-M4F), rebuilt byte-identically with Keil MDK 5.29 / ARMCC 5.06u6 (`build 750`, `ARM_TOOL_VARIANT=mdk_lite`, Wine in `build/toolchains/armcc-5.06u6/`).

- **Reference SWD dump:** `original/mcu-rebrew/ad5mpro_eboard_bootloader.bin` (`65,536 B`, SHA-256 `f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db`, from private [`maci0/ad5m-decomp-deps`](https://github.com/maci0/ad5m-decomp-deps), wrapped as `ad5mpro_eboard_bootloader.elf`, active `0x08000000..0x0800248C`, `9,356 B`).
- **SDK:** pinned [`third_party/n32g45x-sdk/`](../../third_party/n32g45x-sdk/) + 9 SDK v1.x overrides in [`src/n32g45x_sdk_v1.c`](src/n32g45x_sdk_v1.c).

## Reconstruction summary

| Component | Source | Funcs | Status |
|---|---|---:|---|
| First-party IAP | `src/{main,bsp_uart,n32g45x_it,ringbuf,crc16}.c` | 30/30 | Byte-identical |
| N32G45x SDK v1.x overrides | [`src/n32g45x_sdk_v1.c`](src/n32g45x_sdk_v1.c) (`DMA_DeInit`, `FLASH_*`, `SetSysClock`, `SystemInit`, `TIM_ClrIntPendingBit`, `USART_Init`) | 9/9 | Byte-identical |
| N32G45x SDK v2.2 (unmodified) | `third_party/n32g45x-sdk/` (`BKP`/`DMA`/`GPIO`/`NVIC`/`PWR`/`RCC`/`TIM`/`USART`) | 24/24 | Byte-identical |
| ARMCC Microlib (`mc_w.l`/`mf_w.l`) | `memcpya`, `memseta`, `strlen`, `uidiv`, `uldiv`, `printfa`, FP, `init`, `__dclz77c` ([`eboard_iap.sct`](eboard_iap.sct)) | 16/16 | Byte-identical |
| `.data` & `.constdata` | [`src/globals.c`](src/globals.c) + `n32g45x_rcc.c` (`ER_RW` `0x2e0` B → `164 B` compressed, `64 B` `.constdata`, `ER_ZI` `0x2628` B, `SP=0x20002908`) | n/a | Byte-identical |
| **Full active image** | [`build-eboard-iap.py`](build-eboard-iap.py) (`9,356 B`, 0 diffs) | **63 C + 16 RT** | **9,356/9,356 B (100%, SHA-256 `8b28b92a190e34fa48e2d886052350c450ec44a4b1a4a3658c8c328342e6845e`)** |

> [!NOTE]
> `src/factory_vec23.s` overrides `[WEAK]` `EXTI1_IRQHandler` (unused IRQ slot `vec[23]` @ `0x0800005c`) to match factory `0x085C01C7` (vs `Default_Handler 0x080001c7`); pass `--clean-vectors` to use `Default_Handler`. For a Wine/ARMCC-free GCC functional drop-in (`1,260 B` → 64 KiB), see [`lab/mcu-rebrew/src/eboard_iap/eboard_iap.c`](../mcu-rebrew/src/eboard_iap/eboard_iap.c).

## Reverse-engineering findings

- **64-KiB dump layout:** `0x08000000..0x0800248B` (`9,356 B` active IAP: `--cpu=Cortex-M4.fp --thumb -O0 -g --c99 --split_sections -D__MICROLIB -DHSE_VALUE=12000000`), `0x0800248C..0x080027FF` (`884 B` `0xFF`), `0x08002800..0x0800FFFF` (`55,296 B` wafer-test `HELLO NZ3601 FT/CP COS V1.09`, `May 18 2020`).
- **Protocol & bypass:** If `BKP_ReadBkpData(BKP_DAT1) == 0x1234`, clears `BKP_DAT1`, waits 2,000,000 iterations, and jumps to `0x08010000` (`iap_load_app`). Else initializes `USART1` (`PA9`/`PA10`, `115200 8N1`, DMA1 CH4 TX + CH5 RX circular `1035 B`) and emits `"Ready.\r\n"` every `0x002BB14C` iterations. `USART1_IRQHandler` (`IDLEF`) handles `'A'` (boot), `'C'` (unlock + erase 80×2 KiB = 160 KiB from `0x08010000`), `0x01` (`SOH`, 1,030-B frame: 1,024-B payload + LE XMODEM CRC-16), and `0x04` (`EOT`: lock + `NVIC_SystemReset()`).
- **SRAM leftovers kept for 1:1:** `.data` (`0x2000001c..0x200002b3`) holds 8 unused Finder/Creator bed-leveling G-code strings (`G90\nG28\nM132 X Y Z A B\n`, etc.); `g_printf_len` is 1-B `uint8_t` @ `0x200002c1` accessed via 32-bit `extern uint32_t` in `bsp_uart.c`.

## Setup and verification

```bash
sudo apt-get install -y wine wine32:i386 && ../ad5m-decomp-deps/install.sh .
make test-eboard-iap   # or: python3 lab/eboard-iap-rebrew/build-eboard-iap.py --verify
```
