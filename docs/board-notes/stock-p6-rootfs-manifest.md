# Stock FlashForge 5.2.0 OTA and `p6` rootfs 1:1 manifest

Inventory of files, ELFs, shared libraries, and scripts for a 1:1 rebuild of stock AD5M / 5M Pro `p6` (`rootfs.ext4`) userspace and 5.2.0 OTA payload in `ad5m-decomp` (modernized OS replacements live in ReForge OS).

## 1. Stock 5.2.0 OTA archive inventory (`Adventurer5M{,Pro}-5.2.0`)

Top-level payload (13 files Pro, 14 in 5M):

| File | Size (B) | SHA-256 (12) | Target path | Pro vs 5M |
|---|---:|---|---|---|
| `Cube-PLA-Test.gx` | 134,662 | `c8d167832293` | `/data/` & `/root/` | Same |
| `boot.img` / `start.img` / `end.img` | 3,072,000 ea | `b721deddbb0e` / `01cb6eb1d0ba` / `9eaeb9e47757` | `/opt/boot.img` & `/dev/fb0` splashes (800×480×4 BGRA) | Same |
| `flashforge_init.sh` | 6,266 | `7494f9f0b71e` | Run from `/data/update/` or `/mnt/` | 5M: `6,436 B` (`ed7a262d53bb`) |
| `freecach.sh` | n/a | n/a | `/opt/freecach.sh` | 5M only (`363 B`) |
| `inittab` / `shadow` | 1,284 / 273 | `52030eb5a9e0` / `2b1a715816c9` | `/etc/{inittab,shadow}` | Same |
| `mencoder` / `play` | 20,487,189 / 39,085 | `7141547bc9e8` / `39bc9ad3f764` | `/opt/mencoder` & `$WORK_DIR/play` | Same |
| `control-2.2.3.tar.xz` | 3,276,800 | `c39d4f708e4c` | `/opt/PROGRAM/control/2.2.3/` | 0 inner diffs |
| `kernel-2.1.6.tar.xz` | 10,014,720 | `ab1c32f650d1` | `/opt/PROGRAM/kernel/2.1.6/` | 0 inner diffs |
| `library-2.5.0.tar.xz` | 13,895,680 | `d16f2a14dcbf` | `/opt/PROGRAM/library/2.5.0/` | 0 inner diffs |
| `software-5.2.0.tar.xz` | 11,591,680 | `74979bf6bd17` | `/opt/PROGRAM/software/5.2.0/` | 4 diffs (`auto_run.sh`, `run.sh`, `firmwareExe`, `md5sum.list`) |

**Inner tarballs:**
- `control-2.2.3` (8 files): `Mainboard-20230831.bin` (`38,812 B`, byte-identical), `Eboard-20231012.hex` (`94,590 B`, byte-identical), `NationsCommand`, `IAPCommand`, `mcu.img`, `Update`, `run.sh`, `md5sum.list`.
- `kernel-2.1.6` (9 files): `uImage` (`5,195,072 B`), `sunxi.dtb` (`55,093 B`), `8821cu.ko` (`2,441,368 B`, all 3 byte-identical), `{,fast}bootlogo.bmp`, `rcS`, `udhcpd.conf`, `run.sh`, `md5sum.list`.
- `library-2.5.0` (7 files + 68 in `nim.tar`): `ffstartup-arm`, `ffstartup.cfg`, `env.cfg`, `create-rsa.sh`, `nim.tar` (66 NIM headers + `libnim{,_chatroom}.so`), `run.sh`, `md5sum.list`.
- `software-5.2.0` (26 files): `firmwareExe` (`9,946,238 B` Pro / `9,941,432 B` 5M), `auto_run.sh`, `rcS`, `run.sh`, `ntpclient`, `serial-test`, `zip`, `network/{hostapd,iwlist,wifi_reconnect}`, `config/server.json`, `client/*` (13 files), `firstVersion`, `md5sum.list`.

## 2. The 14 ELFs in stock 5.2.0 OTA

All 14 are ARM32 LSB (`EM_ARM`, EABI5); all except Go (`ffstartup-arm`) and `8821cu.ko` use soft-float (`0x5000202`/`0x5000200`) and `/lib/ld-linux.so.3`:

| # | Path | Size (B) | SHA-256 (12) | Type | Toolchain | `.symtab`/DWARF | Status |
|---|---|---:|---|---|---|---|---|
| 1 | `sub-kernel/8821cu.ko` | 2,441,368 | `7c0a03672622` | `REL` | GCC 5.3.1 | 11,815 / y | Byte-identical (`7c0a0367…`) |
| 2 | `sub-software/firmwareExe` | 9,946,238 | `7cb00b58d269` | `EXEC` | GCC 4.9.4 | 60,204 / y | Rebrew (`lab/firmwareexe-rebrew/`) |
| 3 | `mencoder` | 20,487,189 | `7141547bc9e8` | `EXEC` static | GCC 4.9.4 | 36,108 / y | Built & verified (MPlayer 1.2.1 + static zlib, `qemu-arm` help match) via [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) |
| 4 | `play` | 39,085 | `39bc9ad3f764` | `EXEC` | GCC 4.9.4 | 545 / y | 0 diffs (106/106 funcs) in [`lab/tools-rebrew/play/`](../../lab/tools-rebrew/play/) |
| 5 | `sub-control/IAPCommand` | 18,666 | `87007f226836` | `EXEC` | GCC 4.9.4 | 201 / y | 0 diffs (26/26 funcs) in [`lab/tools-rebrew/iapcommand/`](../../lab/tools-rebrew/iapcommand/) |
| 6 | `sub-control/NationsCommand` | 40,343 | `0743e57d8cef` | `EXEC` | GCC 4.9.4 | 340 / y | 0 diffs (78/78 funcs) in [`lab/tools-rebrew/nationscommand/`](../../lab/tools-rebrew/nationscommand/) |
| 7 | `sub-library/ffstartup-arm` | 2,781,568 | `0c7a45215de7` | `EXEC` static | Go `1.10.4` | 4,055 / y | 37/37 EXACT (`qemu-arm` PASS) in [`lab/tools-rebrew/ffstartup-arm/`](../../lab/tools-rebrew/ffstartup-arm/) |
| 8 | `sub-software/serial-test` | 26,347 | `b2574f188da0` | `EXEC` | GCC 4.9.4 | 242 / y | 0 diffs (24/24 funcs) in [`lab/tools-rebrew/serial-test/`](../../lab/tools-rebrew/serial-test/) |
| 9 | `sub-software/ntpclient` | 18,268 | `7e91deed8081` | `EXEC` | GCC 4.9.4 | stripped | ABI-verified via `build-stock-opt-libs.sh` |
| 10 | `sub-software/zip` | 165,861 | `d4d2e30f37f7` | `EXEC` | GCC 4.9.4 | 726 / y | ABI-verified (Info-ZIP 3.0) via `build-stock-opt-libs.sh` |
| 11 | `sub-software/network/hostapd` | 1,004,676 | `287a1859ca2e` | `EXEC` | stripped (3.2) | stripped | ABI-verified (`hostapd 2.7` + `libnl-3.2.25` + OpenSSL 1.0.2d) |
| 12 | `sub-software/network/iwlist` | 49,456 | `c8f631d5a922` | `EXEC` | GCC 5.3.1 | 417 / y | ABI-verified (`wireless_tools.29`) |
| 13 | `sub-library/nim/.../libnim.so` | 5,658,009 | `82d9959c12e0` | `DYN` | GCC 4.9.4 | 38,636 / y | In progress: closed-source NIM v9.1.15; 15/15-symbol clean-room ABI stub verified |
| 14 | `sub-library/nim/.../libnim_chatroom.so` | 4,733,953 | `9b586fc164f3` | `DYN` | GCC 4.9.4 | 32,441 / y | In progress: closed-source NIM Chatroom; clean-room ABI stub verified |

## 3. Base `p6` `/opt/` runtime libraries (not in OTA)

Required by `firmwareExe` (`29` `DT_NEEDED`); all `/opt/` libs built & ABI-verified (`0x5000202`) by [`tools/build/build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh) (full manifest in [`README-stock-opt-libs.md`](../../tools/build/README-stock-opt-libs.md)):

| `/opt/` path | Version | Libraries / role | Status |
|---|---|---|---|
| `/opt/qt-4.8.6/` | Qt 4.8.6 QWS | `libQt{Core,Gui,Network}.so.4`, fonts, plugins | Built out-of-tree from `third_party/qt`, ABI PASS |
| `/opt/tslib-1.12/` | tslib 1.12 | `libts.so.0`, `ts.conf`, `pointercal` (`LD_PRELOAD` in `env.cfg`) | ABI PASS |
| `/opt/openssl-1.0.2d/` | OpenSSL 1.0.2d | `lib{ssl,crypto}.so.1.0.0`, `openssl` CLI | ABI PASS |
| `/opt/cloud/curl-7.55.1-https/` | cURL 7.55.1 | `libcurl.so.4` (links OpenSSL 1.0.2d) | ABI PASS |
| `/opt/cloud/boost/` | Boost 1.58.0 | `libboost_{random,system,date_time}.so.1.58.0` | ABI PASS |
| `/opt/cloud/socketio/` | socket.io-client-cpp 1.6.1 | `libssioclient_arm.so.1` (15/15 `ssio::` parity) | ABI PASS |
| `/opt/ffmpeg-4.0.2/` + `/opt/x264/` | FFmpeg 4.0.2 + x264 API 148 | 8 FFmpeg `.so`s + `libx264.so.148` | ABI PASS |
| `/opt/mjpg-streamer/` | mjpg-streamer | `mjpg_streamer` + 4 plugins | ABI PASS |
| `/opt/klipper/` | Klipper v0.11.0 (+ FF) | Printer host + `c_helper.so` | Built (`BR2_PACKAGE_AD5M_KLIPPER=y`) |
| `/opt/Python-3.7.11/` + `/opt/libffi-3.4.4/` | Python 3.7.11 + libffi 3.4.4 | Klipper runtime | In progress: replaced by Buildroot Python 3 + `libffi` |

## 4. Script/config diffs vs `br-external/board/ad5m/stock/rootfs-overlay/`

| Stock OTA | Overlay path | Differences for 1:1 parity |
|---|---|---|
| `rcS` | `etc/init.d/rcS` | Fixed `tinymix set "ADC3 Input MIC3 Boost Switch" 1`; stock also runs `/etc/adb_conf.sh start &` |
| `inittab` | `etc/inittab` | Added `/dev/{fd,stdin,stdout,stderr}` symlinks; stock also runs `swapon -a` and comments out `ctrlaltdel` |
| `udhcpd.conf` | `etc/udhcpd.conf` | Stock: `192.168.0.2–230`, `max_leases 16`, `router 192.168.0.1`, `dns 8.8.8.8 114.114.114.114`, `lease_file /tmp/conf/udhcpd.leases` |
| `auto_run.sh` | `opt/auto_run.sh` | Stock passes `-f /opt/PROGRAM/ffstartup.cfg &` (overlay uses `-c`), lets `firmwareExe` launch Klipper, runs `reboot -f` after MCU `Update` |
| `ffstartup.cfg` + `env.cfg` | `opt/PROGRAM/ffstartup.cfg` | Stock uses `[common]`/`[startup]`/`[env]` + `env.cfg`; overlay uses clean-room `[program]` for `ffstartup-compat.c` |
| `create-rsa.sh` | `bin/create-rsa.sh` | Stock uses `/opt/openssl-1.0.2d/bin/openssl` and writes DES3 `private.pem` |
| `shadow`, `config/server.json`, `client/*` | *(absent)* | Needed for 1:1 stock rootfs |

## 5. Order of work to reach 1:1

1. Complete `lab/firmwareexe-rebrew/` to 100%.
2. Done in [`lab/tools-rebrew/`](../../lab/tools-rebrew/README.md): 5 small first-party ELFs (`play`, `IAPCommand`, `NationsCommand`, `serial-test`, `ffstartup-arm`).
3. Stage Linaro GCC 4.9.4 (`-D_GLIBCXX_USE_CXX11_ABI=0`) `/opt/` libs (built and ABI-verified via `build-stock-opt-libs.sh`; exact stock parity open).
4. Stage verbatim stock init scripts/configs/web assets and match `mke2fs` parameters for `p6`/`p7`.
