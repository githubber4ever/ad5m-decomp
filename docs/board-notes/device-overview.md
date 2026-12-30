# AD5M Pro device overview

Hardware and software of the FlashForge Adventurer 5M Pro (`root@192.168.0.158`, `kunos`). Index: [README.md](README.md).

## Hardware
- **SoC & memory:** Allwinner T113 (`sun8iw20`, D1-class), dual Cortex-A7 ARMv7, soft-float userland; 128 MB DDR (107 MB usable) + 256 MB zstd `zram0` (forge-x) + eMMC overflow swapfile.
- **eMMC:** 8 GB (`mmcblk0`, 7,456 MiB): `p1` 33M, `p2`/`p3` 1M (redundant env), `p4` 34M, `p5` 1M (DSP), `p6` 1280M, `p7` 6068M (`/data`).
- **Kernel:** stock 5.4.61 (`sun8iw20p1` BSP); modules `8821cu`, `zram`, `zsmalloc`. Mainline covers main peripherals incl. `rtw88`/`rtw8821cu` ([7.3 size study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md); DTS/display/runtime open).
- **Video Engine & camera:** Cedar @ `0x01C0E000` (rev `0x1667`): JPEG/MJPEG works, **no H.264 encoder** ([investigation](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md); stock uses software `libx264`). USB-UVC camera with native MJPEG (640×480 / 1280×720). Captured codec demos: `demoVdecoder`, `demoVencVdec`, `encoderTest`, `vdecoderdemo`, `vencoderDemo` (H.264 failed, JPEG worked).
- **MCUs & display:** 2× Nationstech N32G455 @ 230400 baud: mainboard (`/dev/ttyS5`), `eboard` (`/dev/ttyS1`), stock Klipper 0.11 / mods 0.13 ([`ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md)). SPI/RGB LCD (backlight via `dispdbg` + GPIO203), touch via `libts`.
- **Network:** Wi-Fi `wlan0` (Realtek RTL8821CU USB, 802.11ac 1×1, `8821cu`); Ethernet `eth0` (built-in `allwinner,sunxi-gmac` `/soc@3000000/eth@4500000`, external PHY + `phy-rst`, 10/100 via `phy-mode=rmii` despite RGMII-capable GMAC; bring up with `ifconfig eth0 up && udhcpc`).

## Software stack
- **Stock:** Buildroot Linux, Qt 4 `firmwareExe` (`/opt/PROGRAM/software/5.1.4/`), `/opt/klipper`, FlashForge/Alibaba/NetEase/Polar cloud, CPU `libx264`.
- **forge-x mod:** `/data/.mod/.forge-x` chroot adding Moonraker (`:7125`), Mainsail, optional GuppyScreen, `z*` CLI; keeps (`STOCK`) or replaces (`GUPPY`) `firmwareExe` ([`forge-x-boot-architecture.md`](forge-x-boot-architecture.md)).
- Related: [`../reverse-engineering/`](../reverse-engineering/) · `../../lab/venc-scratch/README.md` · `../../lab/ve-kmod/`.

## Consolidated security findings (stock)

Summary of the 15 findings in [`security-findings.md`](https://github.com/maci0/reforge/blob/main/docs/security-findings.md) (canonical list; keep in sync; closure and exposure vary by deployment mode; signed OTA and per-device keys are proposals, not current guarantees):
1. Unsigned OTAs (MD5 only) → root RCE via `run.sh`; dev HTTP update server shipped.
2. Unauthenticated LAN: TCP `:8899` (control, gcode upload/print, identity leak) & UDP `225.0.0.9` (cleartext serial/MAC/IP/cloud-bind).
3. Plaintext cloud MQTT `ws://:8083` (no TLS, unsigned commands).
4. Embedded secrets: qrc/Polar RSA private key, hardcoded HMAC log-upload secrets, zip password `FFP0286&*%root`, default UI creds `admin`/`ff123456`.
5. `curl -k`; shell injection in crypto/Wi-Fi/SSID paths; cleartext Wi-Fi creds.
6. No TLS pinning; writable `/opt/cacert.pem`; renamed `telnetd` (`myBin`).
7. Telemetry to FlashForge, Alibaba OSS, NetEase IM (China), and Polar (gcode, thumbnails, RTMP, logs, status).
