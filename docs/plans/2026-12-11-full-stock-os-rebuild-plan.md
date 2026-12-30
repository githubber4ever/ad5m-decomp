# Full stock AD5M OS image source-rebuild plan

Date: 2026-12-11
Scope: End-to-end plan to rebuild the FlashForge Adventurer 5M / 5M Pro eMMC OS image (`7,818,182,656` B / `15,269,888` sectors) from source inside `reforge`, excluding proprietary `firmwareExe` while accounting for every other proprietary binary/asset.

Evidence: stock OTAs in `ff5adm-fw-archive/blobs/stock/` (`Adventurer5M{,Pro}-5.2.0.tgz`, `2.3.1`, `3.1.3`, `3.2.5`); [`byte-identical-bringup-gaps.md`](../board-notes/byte-identical-bringup-gaps.md); [`stock-boot-artifacts.json`](../board-notes/stock-boot-artifacts.json); [`partition-map.md`](../board-notes/partition-map.md); [`stock-rootfs-provenance.md`](../board-notes/stock-rootfs-provenance.md); [`fw-upgrade-mechanisms.md`](../board-notes/fw-upgrade-mechanisms.md); [`2026-06-04-klipper-v0.11-fork-deltas.md`](https://github.com/maci0/reforge/blob/main/docs/research/2026-06-04-klipper-v0.11-fork-deltas.md); [`firmwareexe-filesystem-and-system.md`](../reverse-engineering/stock-ui/firmwareexe-filesystem-and-system.md).

---

## 1. Executive summary and target architecture

Everything below `p6` is 99%+ source-rebuilt and verified (`boot0`, 2023/2025 U-Boot, 4 DTBs, byte-identical OP-TEE since 2026-12-12, TOC1, 36-MiB `reserved-gpt.bin`, `boot-resource.part`, `env`/`env-redund`, Linux 5.4.61 `uImage` + `8821cu.ko`, `dsp0.part`). Remaining work for LBA `0..15,269,887`:
1. Close OP-TEE carrier delta (G02): done 2026-12-12 (`ae6640a3`).
2. Rebuild `p6` (`rootfs`, 1,280 MiB ext4) from pinned Buildroot + `/opt/`.
3. Replace 5 small proprietary helpers (`ffstartup-arm`, `NationsCommand`, `IAPCommand`, `play`, `serial-test`; omit/stub `libnim*.so`).
4. Populate `p7` (`UDISK`, 6,069 MiB ext4) factory `/data/` skeleton and assemble whole-disk + Backup GPT (`tools/build/build-stock-disk-image.py`).

### Two rootfs build profiles

Stock 5.2.0 uses a two-toolchain soft-float (`arm-linux-gnueabi`, `/lib/ld-linux.so.3`) ABI:
- Tina SDK / Buildroot base (`/bin`, `/sbin`, `/usr`, `/lib`, kernel, `8821cu.ko`, `iwlist`): Linaro GCC 5.3-2016.05 (`5.3.1 20160412`, `vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi`).
- FlashForge `/opt/` layer (`firmwareExe`, `mencoder`, `play`, `ntpclient`, `serial-test`, `zip`, `NationsCommand`, `IAPCommand`, `libnim*.so`, Qt 4.8.6, tslib 1.12, FFmpeg 4.0.2, x264, Boost 1.58.0, OpenSSL 1.0.2d, curl 7.55.1, Python 3.7.11, libffi 3.4.4): `GNU/Linux 2.6.31`, Linaro GCC 4.9-2017.01 (`4.9.4`).
- ReForge `br-external/configs/reforge_defconfig`: `arm-linux-gnueabihf` (VFPv4 + Thumb-2, GCC 15.2, glibc, Linux 5.4.61 headers).

| Profile | ABI / toolchain | Purpose | Drop-in `firmwareExe`? |
|---|---|---|---|
| **A: stock-ABI parity** | `arm-linux-gnueabi` (`/lib/ld-linux.so.3`), Buildroot + Linaro 5.3.1 (base) & 4.9.4 (`/opt/`) | 1:1 behavioral & ABI rebuild excl. `firmwareExe` | Yes (with user-supplied `firmwareExe` + `libnim*.so` or stubs) |
| **B: modern stock-layout (default)** | `arm-linux-gnueabihf`, Buildroot 2026.02 (`reforge_defconfig`, GCC 15.2, glibc, 5.4.61 headers) | 100% source-built OS on stock boot chain + GPT (Klipper + Moonraker + Mainsail + GuppyScreen + ustreamer + stock USB hook) | No (replaces `firmwareExe`/Qt 4.8/Python 3.7 with GuppyScreen/Mainsail + Python 3.14) |

Phases 0, 1, 5, 6 are shared; Phases 2–4 differ.

---

## 2. Complete stock AD5M OS component audit and classification

### 2.1 Bucket 1: already source-built and verified in `reforge`

| Component | Partition / offset | Stock size | Status | Script / provenance |
|---|---|---:|---|---|
| `boot0.bin` (primary & backup) | Raw LBA `16` (`0x2000`), `256` (`0x20000`) | 49,152 B | Byte-identical (`f9397c28...` w/ `BOOT0_COMMIT_LABEL=5224261`; default `dcc60dce...`) | `tools/build/{build-stock-boot0.sh,pack-stock-boot0.py}` |
| U-Boot 2023 primary / 2025 backup | TOC1 @ LBA `24576` / `32800` | 966,656 B each | Byte-identical (`31aaa8a0...` / `b3194065...`) | `tools/build/build-stock-uboot.sh` |
| 4 DTBs (`kernel`, `toc`, `toc-backup`, `u-boot-control`) | p1 `sunxi.dtb`, TOC1s, U-Boot | 55,093 / 59,392 / 17,784 B | Byte-identical | `br-external/board/ad5m/stock/*.dts` |
| OP-TEE (`optee.bin`) + SRAM standby | TOC1s | 300,248 B (8,400 B / 16 KiB wrapper) | Byte-identical (0 diffs, 1,229/1,229 `.ARM.exidx`; G02 closed) | `tools/build/build-stock-optee{,-standby}.sh` |
| `sunxi-package` TOC1s | Raw LBA `24576` (`0xc00000`), `32800` (`0x1004000`) | 1,343,488 B each | Byte-identical (`9345c28b...`, `8f6d7336...`) | `tools/build/pack-stock-toc1.py` |
| 36-MiB `reserved-gpt.bin` | Raw LBA `0..73727` | 37,748,736 B | Byte-identical (`e5ac1cab...`) incl. MBR, GPT, `sdmmc_arg`, 20-MiB mirror | `tools/build/build-stock-reserved-gpt.py` |
| `boot-resource.part` (FAT16) | p1 (`73728..142603`) | 35,264,512 B | 0 diffs across BPB, FAT1/2, active dirs, 26 payloads (G06) | `tools/build/build-stock-boot-resource.py` |
| `env` & `env-redund` | p2 (`142604..144651`), p3 (`144652..146699`) | 1,048,576 B each | Byte-identical (`6c8985dc...`, CRC `0xe1e6741d`) | `tools/build/build-stock-board-data.py` + `environment.txt` |
| BSP Linux 5.4.61 `uImage`/`zImage`/`Image` | p1 `/uImage` | 5,195,072 B | Byte-identical (authorized 20-B build-ID patch; G08 accepted) | `tools/build/build-bsp-kernel-stock.sh` |
| `8821cu.ko` (RTL8821CU Wi-Fi) | p6 `/lib/modules/{,5.4.61/}8821cu.ko` | 2,441,368 B | Byte-identical (`7c0a0367...`, natural build-ID) | `tools/build/build-bsp-kernel-stock.sh` |
| `dsp0.elf` & `dsp0.part` | p5 (`217100..219147`) | 261,240 / 1,048,576 B | Byte-identical (`61ed4f19...` / `3ce7c4ff...`) | `lab/dsp-rebrew/` |
| Klipper host v0.11.0 + AD5M patches | p6 `/opt/klipper/` | ~50 MB | Packaged (`v0.11.0` `e02b7256...` + 6 patches; see `2026-06-04-klipper-v0.11-fork-deltas.md`) | `br-external/package/klipper/klipper.mk` |
| Optional Klipper 13 MCU + host | Optional G10 replacement | 12 files | Source-built & reproducible (v13 upgrade, not factory blob) | `br-external/package/klipper13/` |

---

### 2.2 Bucket 2: open-source upstream components in stock rootfs

Observed in stock eMMC rootfs (`stock-rootfs-provenance.md`) and OTAs (`5.2.0`, `3.2.5`, `3.1.3`, `2.3.1`):

#### A. Tina SDK / Buildroot base (`/bin`, `/sbin`, `/lib`, `/usr`, `/etc`)
Built in stock with Linaro GCC 5.3-2016.05 (`arm-linux-gnueabi`) against Tina-Auto Linux 5.4.61 headers:

| Component | Stock path(s) | Upstream / version | Parity? | Profile A / B action |
|---|---|---|---|---|
| glibc | `/lib/{ld-linux.so.3,libc.so.6,libm,libpthread,librt,libdl,libstdc++,libgcc_s}` | Linaro 5.3 sysroot glibc (2.21/2.23, `GNU/Linux 2.6.31–3.2.0`) | Core | A: external Linaro 5.3.1 sysroot or `BR2_arm` softfp glibc; B: Buildroot 2026.02 `gnueabihf` glibc |
| BusyBox | `/bin/busybox`, `/init`, `/linuxrc`, `/bin/*`, `/sbin/*` | 1.29–1.33 (`init`, `ash`, `mount`, `fsck`, `tar`, `md5sum`, `ifconfig`, `udhcpc`, `udhcpd`, `getty`, `reboot`, `insmod`) | Core | `BR2_PACKAGE_BUSYBOX` matching `inittab`/`auto_run.sh`/`rcS` |
| eudev | `/etc/init.d/S10udev`, `/etc/udev/rules.d/` | Buildroot `eudev` (`/dev/sda*`, `/dev/video0`, `/dev/input/event0`) | Yes | `BR2_PACKAGE_EUDEV=y` |
| D-Bus | `/etc/init.d/S30dbus`, `/etc/dbus-1/` | Buildroot `dbus` | Optional | A: include; B: omit |
| tinyalsa (`tinymix`) | `/usr/bin/tinymix` (`rcS` ADC3/HpSpeaker/Headphone) | Upstream `tinyalsa` | Yes | `BR2_PACKAGE_TINYALSA=y` |
| wpa_supplicant + wpa_cli | `/usr/sbin/wpa_{supplicant,cli}`, `/etc/wpa_supplicant.conf` | `w1.fi/hostap` | Yes | `BR2_PACKAGE_WPA_SUPPLICANT=y` (in `reforge_defconfig`) |
| hostapd | `/opt/PROGRAM/software/<ver>/network/hostapd` | `hostap_2_7` (`libnl-3/genl/route.so.200`, `libssl/libcrypto.so.1.1`) | Yes | `BR2_PACKAGE_HOSTAPD=y` (+ `libnl`, OpenSSL) |
| wireless-tools (`iwlist`) | `/sbin/iwlist` (`software/run.sh`) | v29/30 (Linaro 5.3.1) | Yes | `BR2_PACKAGE_WIRELESS_TOOLS=y` |
| e2fsprogs (`fsck.ext4`/`e2fsck`) | `/sbin/{fsck,e2fsck}` (`auto_run.sh` on `mmcblk0p7`) | Upstream `e2fsprogs` | Yes | `BR2_PACKAGE_E2FSPROGS=y` |
| u-boot-tools | `/usr/sbin/fw_printenv`, `/etc/fw_env.config` | Upstream `u-boot-tools` | Yes | `BR2_PACKAGE_UBOOT_TOOLS=y` |
| Info-ZIP (`zip`) | `/bin/zip` (165,861 B, `software/run.sh`) | Info-ZIP 3.0 (Linaro 4.9.4) | Yes | `BR2_PACKAGE_INFOZIP=y` |
| OpenSSL 1.1 | `/usr/lib/lib{ssl,crypto}.so.1.1` (`rcS` symlinks `.so.1.0.0`→`.1.1`) | OpenSSL 1.1.x | Yes | `BR2_PACKAGE_LIBOPENSSL=y` |
| adbd | `/etc/adb_conf.sh` (`rcS`) | Allwinner Tina `android-tools` | Optional | B: omit (no ext USB0); A: optional |
| Unused Tina packages | PostgreSQL (`S50postgresql`), BlueZ, GStreamer, `can-utils`, `csslint`, `dnsmasq` (`S80dnsmasq`), `telnetd` (`S50telnet`), `alsamixer`, `/THIS_IS_NOT_YOUR_ROOT_FILESYSTEM` | Tina `BR2_PACKAGE_ALL` leftovers | No | Drop in both (saves ~400+ MB on p6, removes `S50telnet`) |

#### B. FlashForge `/opt/` open-source stack
Cross-compiled in stock with Linaro GCC 4.9-2017.01 (`arm-linux-gnueabi`; from `library-2.5.0/env.cfg` & `firmwareExe` `DT_NEEDED`):

| Component | Stock path | Version / SONAMEs | Upstream | Profile A | Profile B |
|---|---|---|---|---|---|
| Klipper (`klippy`) | `/opt/klipper/` | `v0.11.0` (`e02b7256...`) + 6 FF deltas + `c_helper.so` | `Klipper3d/klipper` | `br-external/package/klipper` (+ `.gx`/`tmc.py` parity optional) | Built in `br-external/package/klipper` |
| Python + Klipper deps | `/opt/Python-3.7.11/` | 3.7.11 + `cffi`, `pyserial`, `greenlet`, `jinja2`, `markupsafe`, `numpy` | `python.org` + PyPI | Build 3.7.11 + wheels into `/opt/Python-3.7.11` | System Python 3.14 |
| OpenSSL 1.0.2d | `/opt/openssl-1.0.2d/` | `lib{ssl,crypto}.so.1.0.0`, `openssl` (`create-rsa.sh`) | `openssl.org` (`OpenSSL_1_0_2d`) | Build for `firmwareExe`/Py3.7 ABI | Drop (system OpenSSL 3.5.9) |
| libffi | `/opt/libffi-3.4.4/` | `3.4.4` (`libffi.so.8`) | `libffi/libffi` (`v3.4.4`) | Buildroot `libffi` 3.4.4 | System `libffi` |
| ntpclient | `/opt/ntpclient` (18,268 B) | v2015_PRE (GPLv2) | `troglobit/ntpclient` | Build from source (1 C file + `librt`) | BusyBox `ntpd` or `ntpclient` |
| mjpg-streamer | `/opt/mjpg-streamer/` | UVC MJPEG HTTP streamer | `jacksonliam/mjpg-streamer` | Build from source | `ustreamer` |
| Qt 4.8.6 Embedded (QWS) | `/opt/qt-4.8.6/` | `libQt{Core,Gui,Network}.so.4`, LinuxFB + tslib plugins | `download.qt.io/archive/qt/4.8/4.8.6/` | Build only for drop-in `firmwareExe` | Drop (GuppyScreen / LVGL) |
| tslib | `/opt/tslib-1.12/` | `1.12` (`libts.so.0`, `ts_calibrate`) | `libts/tslib` (`1.12`) | `BR2_PACKAGE_TSLIB` (or pin 1.12) | Drop (`libevdev`) |
| FFmpeg | `/opt/ffmpeg-4.0.2/` | `4.0.2` (`libav{util.56,format.58,codec.58,device.58,filter.7}`, `libpostproc.55`, `libsw{resample.3,scale.5}`) | `ffmpeg.org` (`n4.0.2`) | `--enable-shared --enable-gpl --enable-libx264` | Drop (or Buildroot `ffmpeg`) |
| x264 | `/opt/x264/` | API 148 (`libx264.so.148`, 2015–2017) | `videolan/x264` (`stable` @ 148) | Build for FFmpeg/`firmwareExe` | Drop |
| MEncoder | `/opt/mencoder` (20,487,189 B static) | `MEncoder 1.2.1-4.9.4` | `MPlayer-1.2.1.tar.xz` | `--disable-mplayer --enable-mencoder` | Drop |
| cURL | `/opt/cloud/curl-7.55.1-https/` | `7.55.1` (`libcurl.so.4`, OpenSSL 1.0.2d) | `curl.se` (`curl-7_55_1`) | Build for `firmwareExe` | System `libcurl` |
| Boost | `/opt/cloud/boost/` | `1.58.0` (`libboost_{random,system,date_time}.so.1.58.0`, regex) | `boost.org` (`boost_1_58_0`) | Build for `firmwareExe` | Drop |
| JsonCpp | `/opt/cloud/jsoncpp/` | `open-source-parsers/jsoncpp` | GitHub | Build for `firmwareExe` | Drop |
| socket.io-client-cpp | `/opt/cloud/socketio/` | `libssioclient_arm.so.1` | `socketio/socket.io-client-cpp` | Build for `firmwareExe` | Drop |
| CA Certificates | `/opt/cacert.pem` | Mozilla CA bundle | `curl.se/ca/cacert.pem` | `BR2_PACKAGE_CA_CERTIFICATES=y` | `BR2_PACKAGE_CA_CERTIFICATES=y` |
| Web UI JS/CSS | `/opt/PROGRAM/software/<ver>/client/` | `jquery-3.2.1.js`, `jquery.cookie.js`, `w3.css` | jQuery / W3.CSS | Only for `firmwareExe` HTTP server | Mainsail |

Stock does **not** ship Moonraker (`firmwareExe` uses Klippy Unix socket `/tmp/uds`); Profile B replaces `firmwareExe` with Moonraker + Mainsail + GuppyScreen.

#### C. Stock init scripts and configs (plain text, overlay-tracked)
Verified from 5.2.0/3.2.5 OTAs and `reference/ad5m-factory-config/`:
- `/etc/inittab` (`ttyS3::respawn:/sbin/getty -L ttyS3 115200 vt100`, `::sysinit:/etc/preinit`, `::sysinit:/etc/init.d/rcS`), `/etc/init.d/{rcS,rcK}` (`rcS`: `/etc/MAC`, `S??*`, `/etc/adb_conf.sh`, 3 `tinymix` switches, `lib{crypto,ssl}.so.1.0.0→1.1`, `/opt/auto_run.sh &`).
- `/etc/{hostname,issue,os-release,passwd,group,shadow,fstab,fw_env.config,udhcpd.conf,rtl_hostapd_2G.conf,wpa_supplicant.conf,MAC}` (`hostname`=`kunos`; replace hardcoded root hash in `shadow`; `MAC` per-unit placeholder), `/bin/wifi_reconnect` (6-line `wpa_cli` hook).
- `/opt/auto_run.sh` (p7 `fsck`/`mount`, `insmod /lib/modules/8821cu.ko`, `/dev/sda*` scan for `Adventurer5M*.tgz` & `flashforge_init.sh`, `usb_map.sh`, MCU `Update` trigger, launcher), `/opt/klipper/{start.sh,usb_map.sh}`, `/opt/config/{printer.cfg,printer.base.cfg,Adventurer5M.json}` (5M vs 5M Pro defaults), `/bin/create-rsa.sh`, `/opt/freecach.sh`, `/opt/PROGRAM/ffstartup.cfg`, `/opt/PROGRAM/library/<ver>/env.cfg`, `/opt/PROGRAM/{control,kernel,library,software}/<ver>/run.sh`.

---

### 2.3 Bucket 3: proprietary and vendor-only components (complete list)

Found across all 29 stock OTAs and eMMC dumps:

#### 1. Explicitly excluded by scope
| Artifact | Stock path | Size | Toolchain / ABI | Notes |
|---|---|---:|---|---|
| `firmwareExe` | `/opt/PROGRAM/software/<ver>/firmwareExe` (`/data/logFiles/firmwareExe`) | 9,946,238 B (5.2.0 Pro) | Linaro 4.9.4, `arm-linux-gnueabi`, Qt 4.8.6 + Boost 1.58 + FFmpeg 4.0.2 + NIM | Monolithic Qt UI, LAN/OrcaServer/cloud/OTA client. Excluded by scope; replaced by GuppyScreen + Moonraker + Mainsail in Profile B. |

#### 2. Other closed-source userspace binaries
| Artifact | Stock path | Size | Toolchain / symbols | Clean-room replacement plan |
|---|---|---:|---|---|
| `ffstartup-arm` | `/opt/PROGRAM/ffstartup-arm` | 2,781,568 B | Static Go 1.10 ARM, unstripped (`core.*`, INI/env/supervisor) | ~200 LOC Go/sh: parses `ffstartup.cfg` + `env.cfg`, picks newest `/opt/PROGRAM/{kernel,control,library,software}/<ver>`, supervises UI w/ restart. |
| `NationsCommand` | `/opt/PROGRAM/control/<ver>/NationsCommand` | 40,343 B | Linaro 4.9.4 C++, unstripped (`ISPCommand::*`, `gpio_*`, `stm32crc`) | ~400 LOC C/Python: N32G45x USART ROM ISP (`/dev/ttyS5`, 230400, GPIO boot0/reset, erase/write/CRC). |
| `IAPCommand` | `/opt/PROGRAM/control/<ver>/IAPCommand` | 18,666 B | Linaro 4.9.4 C, unstripped (26 funcs: `readHexFile`, `crc16`, `fillPacket`, `stm32Sync`, `gpio_*`) | ~250 LOC C/Python: Intel-HEX serial IAP flasher on `/dev/ttyS1` for retained 64-KiB Eboard IAP. |
| `play` | OTA `./play` | 39,085 B | Linaro 4.9.4 C++, unstripped (10 funcs: `buzzerPlay::*`, `PlayerThreadHandler`) | ~80 LOC C: plays completion chime on buzzer/audio at end of `flashforge_init.sh`. |
| `serial-test` | `/opt/PROGRAM/software/<ver>/serial-test` | 26,347 B | Linaro 4.9.4 C++, unstripped (15 funcs: `Serial::*`, `interactive`, `repeat`) | ~100 LOC C or omit (unused at runtime; factory UART test). |
| `libnim.so` & `libnim_chatroom.so` | `/opt/nim/lib/` (`nim.tar`) | 5,658,009 + 4,733,953 B | Linaro 4.9.4, unstripped (`nim/include/*.h` in `nim.tar`) | NetEase Yunxin IM cloud SDK (only linked by `firmwareExe`). Omit when `firmwareExe` excluded; `nim/include/*.h` allows no-op ABI stubs for offline Profile A. |

#### 3. Closed-source MCU firmware blobs (G10)
| Artifact | Stock path | Size | SHA-256 | Notes |
|---|---|---:|---|---|
| `Mainboard-20230831.bin` | `/opt/PROGRAM/control/2.2.3/` | 38,812 B | `8b5d42a7...` | N32G455 Klipper v0.11 + proprietary UART/DMA/loadcell/TVOC (G10). ReForge ships source-built Klipper 13 (`br-external/package/klipper13/`). |
| `Eboard-20231012.hex` | `/opt/PROGRAM/control/2.2.3/` | 94,590 B | `c8621a42...` | Toolhead N32G455 app at `0x08010000` (64-KiB IAP at `0x08000000` absent from all OTAs; G10). |

#### 4. Static artwork and non-code vendor assets
- `p1` `boot-resource`: `bootlogo.bmp` & `fastbootlogo.bmp` (800×480×24 BMP, 1,152,054 B each), `bat/*.bmp` (15 files), `font{24,32}.sft`, `magic.bin` (512 B), `wavefile/{default.awf,default_5_8.awf,vcom.bin}`, `lcd_compatible_index.txt` (16 B). Replace BMPs via Python/PIL; drop unused `wavefile/`/`bat/` (keep `lcd_compatible_index.txt` + `magic.bin` if U-Boot queries them).
- Raw framebuffer splashes: `{boot,start,end,mcu}.img` (3,072,000 B each, 800×480 BGRA32 double-buffer); generate from PNG/SVG via Python/PIL.
- Sample G-code & web assets: `Cube-PLA-Test.gx`, `model/*.gcode` (3.2.5), `client/{Header,Home}.html`, `client/images/*.png` (replaceable/droppable).

---

## 3. End-to-end whole-disk image assembly pipeline

Onboard eMMC is 7,818,182,656 B (`15,269,888` × 512-B sectors; matches `tools/build/build-stock-reserved-gpt.py` and `docs/board-notes/partition-map.md`):

```text
LBA Range                 Size (Bytes)     Part / Region          Producer Script / Tool
────────────────────────────────────────────────────────────────────────────────────────────────────
0 .. 73,727               37,748,736       reserved-gpt.bin       tools/build/build-stock-reserved-gpt.py
  ├─ LBA 0                512              Protective MBR           (declarative)
  ├─ LBA 1..33            16,896           Primary GPT + entries    (declarative, DISK_GUID ab6f3888-...)
  ├─ LBA 16..111          49,152           boot0 primary            tools/build/build-stock-boot0.sh
  ├─ LBA 256..351         49,152           boot0 backup             tools/build/build-stock-boot0.sh
  ├─ LBA 24504            512              sdmmc_arg (124 B)        (declarative checksum 0x399c)
  ├─ LBA 24576..27199     1,343,488        TOC1 primary             pack-stock-toc1.py (uboot23+optee+toc.dtb)
  ├─ LBA 32800..35423     1,343,488        TOC1 backup              pack-stock-toc1.py (uboot25+optee+toc-backup.dtb)
  └─ LBA 40960..40993     17,408           20-MiB MBR+GPT mirror    (SUNXI_MMC_LOGICAL_OFFSET)
73,728 .. 142,603         35,264,512       p1: boot-resource      tools/build/build-stock-boot-resource.py (FAT16)
142,604 .. 144,651        1,048,576        p2: env                tools/build/build-stock-board-data.py
144,652 .. 146,699        1,048,576        p3: env-redund         tools/build/build-stock-board-data.py (same)
146,700 .. 217,099        36,044,800       p4: boot (inactive)    zero-filled OR mkbootimg(zImage+dtb+initrd)
217,100 .. 219,147        1,048,576        p5: dsp0               lab/dsp-rebrew/ -> dsp0.part
219,148 .. 2,840,587      1,342,177,280    p6: rootfs (ext4)      mke2fs -t ext4 -d <rootfs_stage> (1,280 MiB)
2,840,588 .. 15,269,854   6,363,784,704    p7: UDISK (ext4)       mke2fs -t ext4 -d <udisk_stage> (6,069 MiB)
15,269,855 .. 15,269,887  16,896           Backup GPT             build-stock-disk-image.py
  ├─ LBA 15,269,855..886  16,384           Backup GPT entries       (identical 128-entry array as LBA 2..33)
  └─ LBA 15,269,887       512              Backup GPT header        (current=15269887, backup=1, entries=15269855)
────────────────────────────────────────────────────────────────────────────────────────────────────
TOTAL: 15,269,888 sectors = 7,818,182,656 bytes (7,456 MiB)
```

### Critical assembly details
1. **Rootless builds:** `build-stock-boot-resource.py` (FAT16) and `mke2fs -t ext4 -d <dir>` (`e2fsprogs >= 1.47`, `-E root_owner=0:0,hash_seed=<fixed-uuid>`, `E2FSPROGS_FAKE_TIME=<SOURCE_DATE_EPOCH>`) need no root/loop devices.
2. **Sparse output + delivery:** `build-stock-disk-image.py` writes sparse `7,818,182,656`-B raw image (`truncate` + `seek` to `LBA * 512`), SHA-256 manifest, and `zstd`/`gzip` (or `.tgz`/`bmap`).
3. **Backup GPT parity:** Mirror primary GPT (`reserved1=1`, `DISK_GUID=ab6f3888-569a-4926-9668-80941dcb40bc`, 7 partition GUIDs `a0085546-4166-744a-a353-fca9272b8e45..4b`, `PART_ATTR_SUNXI=0x8000000000000000`) at LBA `15,269,855` (entries) and `15,269,887` (header w/ recomputed CRC32) so `gpt=1` and `sgdisk -v` pass cleanly.
4. **p4 (`boot`):** Zero-filled works with `boot_uImage` (loads `uImage`+`sunxi.dtb` from p1); optionally `mkbootimg` (`zImage`+`sunxi.dtb`+BusyBox initramfs) for Android fallback.
5. **p6 ext4 compatibility (Linux 5.4.61):** Disable newer host features (`-O ^metadata_csum_seed,^orphan_file`, or `-O has_journal,ext_attr,resize_inode,dir_index,filetype,extent,64bit,flex_bg,sparse_super,large_file,huge_file,dir_nlink,extra_isize,metadata_csum`).
6. **p7 (`UDISK`) skeleton:** Pre-create `/data/{3mf/{model,temp,thum,usb,usb/thum},camera/{jpeg,jpeg-video,video},logFiles,queue,uploadThumbnail}`.

---

## 4. Phased implementation plan

- **Phase 0 (boot-chain closure, G02 done 2026-12-12):** Top-level `tools/build/build-stock-bootchain.sh` runs all boot builders (`boot0`, U-Boot primary/backup, OP-TEE, TOC1 primary/backup, `reserved-gpt.bin`, kernel, board-data, `boot-resource.part`, `dsp0.part`) into `build/stock-os/bootchain/`. *Gate:* 2 clean runs produce identical SHA-256s for all artifacts.
- **Phase 1 (clean-room helpers in `br-external/package/ad5m-tools/`, MIT/GPLv2):** Implement `ffstartup-compat`, `nations-isp`, `eboard-iap`, `ad5m-chime`, and `tools/build/generate-stock-splashes.py`. *Gate:* host/QEMU unit+protocol tests pass; zero closed-source helper binaries remain.
- **Phase 2 (rootfs defconfig + overlay):**
  - *Profile B (default):* `br-external/configs/reforge_full_disk_defconfig` extends `reforge_defconfig` with `TINYALSA`, `E2FSPROGS`, `UBOOT_TOOLS` (+ `/etc/fw_env.config`), `HOSTAPD`, `WIRELESS_TOOLS`, `INFOZIP`, `CA_CERTIFICATES`, `AD5M_TOOLS`, byte-identical `8821cu.ko` in `/lib/modules/{,5.4.61/}`, and clean `rcS` + `auto_run.sh` preserving both stock USB hooks (`Adventurer5M*.tgz`, bare `flashforge_init.sh`) and `/etc/MAC` while dropping unused Tina packages (`postgresql`, `telnetd`, `dnsmasq`, `bluez`, `gstreamer`) and cloud endpoints.
  - *Profile A (optional):* `br-external/configs/stock_abi_defconfig` (`BR2_ARM_EABI=y` softfp, external Linaro 5.3.1) + legacy `/opt/` stack + `libnim` no-op stubs.
  - *Gate:* clean `rootfs.tar`; `readelf -d` shows zero missing `DT_NEEDED` across `target/`.
- **Phase 3 (printer config & MCU):** Stage `/opt/config/{printer.cfg,printer.base.cfg}` from `reference/ad5m-factory-config/` (parameterized for `AD5M` vs `AD5MPro`), wire `usb_map.sh` (`/dev/ttyS5`, `/dev/ttyS1`) and `c_helper.so`. Default ships `br-external/package/klipper13/` or leaves factory MCU untouched (no `Update` flag); stock MCU blobs remain out-of-band optional.
- **Phase 4 (`tools/build/build-stock-ext4-parts.py`):** Deterministically builds `rootfs.ext4` (`1,342,177,280` B = `2,621,440` sectors) and `udisk.ext4` (`6,363,784,704` B = `12,429,267` sectors) via `mke2fs -t ext4 -d`, runs `e2fsck -fn` (0 errors), and checks headroom (`p6` < 300 MiB Profile B, < 700 MiB Profile A vs 1,280 MiB).
- **Phase 5 (`tools/build/build-stock-disk-image.py`):** Validates exact sizes of all 8 inputs, writes sparse `7,818,182,656`-B disk, appends 33-sector backup GPT (`15,269,855..15,269,887`), and verifies `sgdisk -v`, `sfdisk -d` vs `partition-map.md`, `fsck.vfat -n` (`p1`), `e2fsck -fn` (`p6`/`p7`), `boot0` checksum (`0x778af875`), TOC1 checksums, and `env` CRC32 (`0xe1e6741d`).
- **Phase 6 (emulated + hardware validation, G12):**
  1. QEMU ARM (`qemu-system-arm -M virt -m 128 -smp 2`): verify PID 1 → `rcS` → `auto_run.sh`, `/data` rw, Klippy + Moonraker `:7125` + Mainsail `:80` (B) or `ffstartup-compat` + Klippy (A), mock USB `flashforge_init.sh`, and RSS within 128 MiB DRAM (+ zram).
  2. Dual-build reproducibility: 2 clean builds match (`cmp -s`/SHA-256).
  3. Hardware bring-up: flash spare/backed-up eMMC via reader (RUNBOOK Path B; **never overwrite the only factory eMMC without verified `golden.img.gz`**); verify BROM→`boot0`→OP-TEE→U-Boot→`p1`→`p6`→`p7`, `8821cu.ko` Wi-Fi, `eth0` `/etc/MAC`, Goodix/LCD/`dispdbg`/buzzer, Klippy homing on `ttyS5`/`ttyS1`, and USB `.tgz` recovery (Path A).

---

## 5. Remaining non-open-source gaps

1. `firmwareExe` (9.95 MB): excluded by design; replaced by GuppyScreen + Moonraker + Mainsail (B) or user-supplied (A).
2. `libnim.so` / `libnim_chatroom.so` (10.39 MB): closed-source NetEase SDK; omitted (or stubbed in A).
3. Factory N32G455 MCU blobs (G10): `Mainboard-20230831.bin`, `Eboard-20231012.hex`, retained 64-KiB Eboard IAP; open-source replacement is Klipper 13 (`br-external/package/klipper13/`).
4. Toolchain bootstrap (G09): Linaro 5.3.1 / 4.9.4 and Cadence XCC 14.04 are pinned prebuilts.
5. Hardware validation (G12): required on AD5M hardware via eMMC reader before production readiness.
