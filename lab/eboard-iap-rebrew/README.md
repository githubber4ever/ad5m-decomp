# `lab/eboard-iap-rebrew/` — Factory AD5M Pro Eboard 64-KiB IAP Bootloader (ARMCC 5.06u7)

Clean-room source decompilation and Keil MDK / ARMCC 5.06u7 reconstruction of the **FlashForge Adventurer 5M Pro Extruder Board (Eboard) 64-KiB IAP Bootloader** (`0x08000000..0x0800FFFF` on the Nationstech **N32G455** Cortex-M4F MCU).

- **Reference SWD dump:** `original/mcu-rebrew/ad5mpro_eboard_bootloader.bin` (`65,536 B`, SHA-256 `f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db`), staged from [`maci0/ad5m-decomp-deps`](https://github.com/maci0/ad5m-decomp-deps) and wrapped to ELF32 (`original/mcu-rebrew/ad5mpro_eboard_bootloader.elf`, active region `0x08000000..0x0800248C`, `9,356 B`).
- **Compiler:** Keil MDK 5.36 **ARM Compiler 5.06u7 (build 960)** in free MDK-Lite mode (`ARM_TOOL_VARIANT=mdk_lite`) running via Wine (`build/toolchains/armcc-5.06u7/`, packaged in `ad5m-decomp-deps`).
- **SDK:** Pinned Nationstech [`third_party/n32g45x-sdk/`](../../third_party/n32g45x-sdk/) (`N32G45x` CMSIS + StdPeriph drivers) plus 9 N32G45x SDK v1.x overrides in [`src/n32g45x_sdk_v1.c`](src/n32g45x_sdk_v1.c).

---

## Reconstruction Summary

| Component | Source | Functions | Match Status |
|---|---|---:|---|
| **First-Party FlashForge IAP** | [`src/main.c`](src/main.c), [`src/bsp_uart.c`](src/bsp_uart.c), [`src/n32g45x_it.c`](src/n32g45x_it.c), [`src/ringbuf.c`](src/ringbuf.c), [`src/crc16.c`](src/crc16.c) | **30 / 30** | **100.00% byte-identical** (`EXACT` / `RELOC` + linked-byte verified) |
| **N32G45x SDK v1.x Overrides** | [`src/n32g45x_sdk_v1.c`](src/n32g45x_sdk_v1.c) (`DMA_DeInit`, `FLASH_*`, `SetSysClock`, `SystemInit`, `TIM_ClrIntPendingBit`, `USART_Init`) | **9 / 9** | **100.00% byte-identical** |
| **N32G45x SDK v2.2 Unmodified** | `third_party/n32g45x-sdk/` (`BKP_*`, `DMA_*`, `GPIO_*`, `NVIC_*`, `PWR_*`, `RCC_*`, `TIM_*`, `USART_*`) | **24 / 24** | **100.00% byte-identical** |
| **Initialized `.data` & `.constdata`** | [`src/globals.c`](src/globals.c) + `n32g45x_rcc.c` (`ER_RW` `0x2e0` B → `164 B` `__decompress1` + `64 B` `.constdata`, `ER_ZI` `0x2628` B, `SP = 0x20002908`) | — | **100.00% byte-identical** (`164/164 B` compressed `.data`, `64/64 B` `.constdata`) |
| **ARMCC Microlib Runtime (`mc_w.l`)** | `mc_w.l(printfa.o)` & `mc_w.l(entry12b.o)` | — | **-40 B delta** vs stock (`_printf_core` in ARMCC 5.06u7 build 960 is `0x6b4` B vs `0x6dc` B in FlashForge's earlier 5.06 update; `entry12b.o` adds 4 B `nop.w`) |

> [!NOTE]
> **Why there is a 40-byte delta in the final linked binary:** Every single C function (all 30 first-party FlashForge functions + all 33 N32G45x SDK functions = **63/63 functions**), `.constdata` (`64/64 B`), and compressed `.data` (`164/164 B`) are **100.00% byte-identical**. The only difference in the final linked image is inside Keil's closed-source `mc_w.l` microlib archive (`_printf_core` is 40 bytes smaller in ARMCC 5.06u7 build 960 than in the earlier 5.06u5/u6 build FlashForge originally used, and `entry12b.o` adds a 4-byte `nop.w`).
>
> For a **100% open-source GCC** functional drop-in replacement that requires no Wine/ARMCC, see [`lab/mcu-rebrew/src/eboard_iap/eboard_iap.c`](../mcu-rebrew/src/eboard_iap/eboard_iap.c) (`1,180 B` → `64 KiB`).

---

## Key Reverse-Engineering Findings

1. **Factory Dump Layout (`65,536 B`):**
   - `0x08000000..0x0800248B` (`9,356 B`): Active FlashForge Eboard IAP bootloader compiled with Keil ARMCC 5.06 (`--cpu=Cortex-M4.fp --thumb -O0 -g --c99 --split_sections -D__MICROLIB -DHSE_VALUE=12000000`).
   - `0x0800248C..0x080027FF` (`884 B`): `0xFF` erased flash to the 2-KiB page boundary.
   - `0x08002800..0x0800FFFF` (`55,296 B`): Un-erased Nationstech factory wafer-test image (`HELLO NZ3601 FT/CP COS V1.09`, `May 18 2020`).
2. **Warm-Reset Bypass & XMODEM-1K Protocol:**
   - Checks `BKP_ReadBkpData(BKP_DAT1) == 0x1234`: clears `BKP_DAT1`, waits 2,000,000 loop iterations, and jumps to `0x08010000` (`iap_load_app`).
   - Otherwise initializes `USART1` (`PA9`/`PA10`, `115200 8N1`, DMA1 CH4 TX + CH5 RX circular `1035 B`) and emits `"Ready.\r\n"` every `0x002BB14C` iterations.
   - `USART1_IRQHandler` (`IDLEF`) handles `'A'` (boot app), `'C'` (unlock flash & erase 80 × 2 KiB = 160 KiB starting at `0x08010000`), `0x01` (`SOH`, 1,030-byte frame with 1,024-byte payload + little-endian XMODEM CRC-16), and `0x04` (`EOT`, lock flash & `NVIC_SystemReset()`).
3. **Archaeological Curiosities Preserved for 1:1 SRAM Match:**
   - `.data` (`0x2000001c..0x200002b3`) contains 8 unused FlashForge Finder/Creator bed-leveling G-code string arrays (`G90\nG28\nM132 X Y Z A B\n`, etc.) left over from an older FlashForge project template.
   - `g_printf_len` is defined as 1-byte `uint8_t` at `0x200002c1` in `.data` while `bsp_uart.c` accesses it via a 32-bit `extern uint32_t` store/load.

---

## Setup & Verification

1. **Install reference binaries & Keil MDK 5.36 ARMCC 5.06u7** (via private `ad5m-decomp-deps` repo + `wine`/`wine32`):
   ```bash
   sudo apt-get install -y wine wine32:i386
   ../ad5m-decomp-deps/install.sh .
   ```
2. **Run per-function Rebrew verification + full ARMCC link & byte-level check:**
   ```bash
   make test-eboard-iap
   ```
   Or directly:
   ```bash
   python3 lab/eboard-iap-rebrew/build-eboard-iap.py --verify
   ```
