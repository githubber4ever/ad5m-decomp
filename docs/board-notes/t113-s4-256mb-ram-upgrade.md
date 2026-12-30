# T113-S4 256 MB RAM upgrade (AD5M SoC swap)

Hot-air swap replacing stock Allwinner T113-S3 (`sun8iw20`, 128 MB DDR3 SiP, TQFP) with pin-compatible T113-S4 (`T113M4020DC0`, 256 MB SiP DDR), eliminating 128-MB OOM pressure (input-shaper FFT, matplotlib). Source kit: `Переделка на T113-S4 08-01-25.zip` (manual v2 by `@darksimpson` 2024, bootloader `@xplayerx_d`, reference dump `AceOfBase`). Companions: [`stock-kernel-genealogy.md`](../reverse-engineering/stock-kernel-genealogy.md), [`partition-map.md`](partition-map.md).

## Firmware changes & enabling FEL
Only `boot0` (DRAM init) changes, plus optional TOC1 DTB buzzer fix (kernel, rootfs, MCUs, other partitions stay untouched). Stock AD5M has internal `USB0` pads and no exposed UART:
1. Solder USB header (e.g. `neokt593 PBS2-04`) to internal `USB0`, momentary button between `GND` and eMMC `CMD`, and 3.3 V UART (crossed TX/RX, GND).
2. Build USB-FEL cable: `white=RX`, `green=TX`, `black=GND`, **`red=5V` disconnected** (reversing 5V/GND destroys the board).
3. Hold `CMD`-to-`GND` while plugging USB-FEL (LEDs on + silent UART = FEL; Windows needs WinUSB via Zadig).

## Flashing (`xfel_t113_ds.exe`)
Windows `xfel` fork with direct-eMMC access (`libusb-1.0.dll`; Linux mainline [`xfel`](https://github.com/xboot/xfel) has `sdmmc`, though direct-eMMC `write` may need `@darksimpson`'s fork). Writing both `boot0` slots overwrites both fallback copies; have a rehearsed eMMC restore path first.

```
xfel_t113_ds version   # AWUSBFEX ID=0x00185900(R528/T113) dflag=0x44 dlength=0x08 scratchpad=0x00045000
xfel_t113_ds extra sdmmc um3 sm0 detect
xfel_t113_ds extra sdmmc um3 sm0 write 0x00002000 ad5m_bt0_t113m4_emmc.bin          # primary boot0
xfel_t113_ds extra sdmmc um3 sm0 write 0x00020000 ad5m_bt0_t113m4_emmc.bin          # backup boot0
xfel_t113_ds extra sdmmc um3 sm0 write 0x01004000 ad5m_sunxi-package_dtb_fix.bin    # optional buzzer fix (stock DTB swaps buzzer/display PWM channels; S4 does not reset PWMs on DTB reload)
```

## Kit contents

| File | Type | Role |
|---|---|---|
| `ad5m_bt0_t113m4_emmc.bin` | `eGON.BT0` SPL (48 KB) | 256 MB DRAM auto-scan + sunxi NAND/eMMC |
| `ad5m_sunxi-package_dtb_fix.bin` | `TOC1` | `u-boot` (`0xec000`) + `optee` (`0x494d8`) + buzzer-fixed `dtb` (`0xe800`) |
| `xfel_t113_ds.exe` + `libusb-1.0.dll` | Windows binary | Direct-eMMC `xfel` flasher |
| `eboard_run.zip` | Static ARM (`gnueabihf`) | Boots Eboard over `/dev/ttyS1` @ 115200: waits `Ready.\r\n`, sends `'A'`, expects `0x06` |
| `emmc_backup_AceOfBase_dump.bin` | Reference dump (zip pwd `123`) | FW 2.7.2, kernel 5.4.61, matching `partition-map.md` (`fw-archive/analysis/stock-emmc-dump-2.7.2-aceofbase.md`) |

## Software & swap notes
- No longer essential OOM mitigations: forge-x `shaper_calibrate.py` (`poll()` drain, 150 MB `RLIMIT_AS`, `oom_score_adj`, `EOFError`; PR #70), `zshaper.sh` matplotlib victim priority, klippy `oom_score_adj=-1000`.
- USB-NVMe swap is limited by USB 2.0 (`sunxi_ehci`/`ohci`/MUSB OTG, no XHCI) to ~30–40 MB/s seq / ~10–30 MB/s random (worse than existing ~320 MB zram @ ~50–150 MB/s, tens-of-ns latency; DDR3-1584 @ 1584 MHz ~1 GB/s memcpy / ~3 GB/s peak). NBD over 100 Mbit Ethernet (~10–11 MB/s, hundreds of µs–ms) **freezes the kernel in D-state mid-print on any network blip** (low-priority overflow only).
