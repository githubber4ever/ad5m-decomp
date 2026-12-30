# Stock rootfs provenance: Tina SDK and FlashForge

Breakdown of `mmcblk0p6` (~1.3 GB ext4) between Allwinner Tina SDK ([`T113-Linux-Auto-v1.1`](https://github.com/Allwinner-Homlet/T113-Linux-Auto-v1.1), HTTP 404 on 2026-11-13; Buildroot-derived "Allwinner KunoOS Platform") and FlashForge additions, informing Mode 3 rootfs design. Kernel lineage: [`stock-kernel-genealogy.md`](../reverse-engineering/stock-kernel-genealogy.md).

Source: `tools/recovery/forge-x-20260531-152104.img.gz` (`p6`, via `debugfs`), a modded capture (forge-x modifies `/opt`, `/bin`, `/etc`; see [install footprint](forge-x-boot-architecture.md#stock-rootfs-footprint)). A pristine factory comparison is needed before calling `S00init` or `/opt` attributions stock. Use [stock-bringup-rebuild.md](stock-bringup-rebuild.md) for strict clean-stock hashes.

## Top-level layout and Tina/Buildroot signals

| Path | Origin | Notes |
|---|---|---|
| `/bin/`, `/sbin/`, `/lib/`, `/lib32/` (`→ lib`) | Tina | BusyBox + symlinks, base libs |
| `/usr/{bin,sbin,lib,share}/` | Tina | 600+ Buildroot `BR2_PACKAGE_ALL=y` leftovers (PostgreSQL, `can-utils`, BlueZ, GStreamer, `csslint`, `alsamixer`) |
| `/lib/modules/5.4.61/8821cu.ko` | Tina | Single captured Wi-Fi module (from `drivers/staging/rtl8821cu/`; inventory alone doesn't prove provenance) |
| `/init`, `/linuxrc` (`→ /bin/busybox`) | Tina | Buildroot BusyBox PID 1 |
| `/dev/`, `/proc/`, `/sys/`, `/run/`, `/tmp/`, `/var/`, `/media/`, `/mnt/`, `/root/` | Tina | Standard/empty mountpoints (`auto_run.sh` mounts USB at `/mnt`) |
| `/system/`, `/Settings/`, `/data/` | Tina/Allwinner | Android-style mountpoints (`mmcblk0p7` mounts at `/data`) |
| `/THIS_IS_NOT_YOUR_ROOT_FILESYSTEM` (1,336 B) | Tina/Buildroot | Buildroot `target/` warning file shipped accidentally |
| `/etc/` | Mostly Tina + FF | Tina: `issue` (`Welcome to Allwinner KunoOS Platform`), `os-release`, `hostname` (`kunos`), `passwd`/`group`/`shadow`, `profile`, `protocols`, `services`, `inittab` (Erik Andersen), `rcK`, `S01syslogd`..`S80dnsmasq`, `adb_conf.sh`, `udev/`, `network/`, `dbus-1/`, `dnsmasq.conf`, `fw_env.config`, `/etc/preinit` (called by `inittab` but absent on stock; [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §2). FF additions: `rcS` tail (`tinymix`, `lib{crypto,ssl}.so.1.0.0→1.1`, `/opt/auto_run.sh &`; forge-x adds `S55boot`/`S60dropbear`/`S98camera`/`S98zssh`/`S99root`; ReForge `S01reforge`), `wpa_supplicant.conf`, `/etc/wifi/`, `/etc/MAC` (`rcS:2` `eth0` MAC), `qtenv.sh` (commented out in `rcS`). **`S00init`**: unverified origin in modded capture (treated as mod residue). |
| `/opt/` (`0700`, uid 501 / gid 20) | Mixed capture | Contains FF product + probable mod additions; inode uid/gid alone does not establish factory origin. |

## `/opt` breakdown

| Group | Path | Size | Role |
|---|---|---:|---|
| Klipper host | `/opt/klipper/` | ~50 MB | Klipper v0.11 (`2026-06-04-klipper-v0.11-fork-deltas.md`) + `start.sh` (`LD_LIBRARY_PATH` OpenSSL/libffi, Python 3.7 → `klippy.py /opt/config/printer.cfg`) |
| Config / Python | `/opt/config/`, `/opt/Python-3.7.11/`, `/opt/openssl-1.0.2d/`, `/opt/libffi-3.4.4/` | ~30 MB | `printer{,.base}.cfg` (extracted to `reference/ad5m-factory-config/`), FF-built Python 3.7.11 + OpenSSL 1.0.2d + libffi 3.4.4 |
| Stock UI | `/opt/PROGRAM/`, `/opt/qt-4.8.6/`, `/opt/tslib-1.12/` | ~155 MB | `ffstartup-arm`, `firmwareExe`, `control/<ver>/{run.sh,Mainboard-20230831.bin,Eboard-20231012.hex}`, Qt 4.8.6, tslib 1.12 |
| Camera / video | `/opt/mjpg-streamer/`, `/opt/ffmpeg-4.0.2/`, `/opt/x264/`, `/opt/mencoder` (20 MB), `/opt/AD4/` | ~55 MB | MJPEG stream & video encoding |
| Cloud / auth | `/opt/cloud/`, `/opt/cacert.pem` (218 KB), `/opt/{key.pub,key.priv,private.pem}`, `/opt/ntpclient` (18 KB) | varies | FF/NetEase cloud SDK (dropped by ReForge), CA bundle, per-unit RSA keys, NTP |
| Vestigial / mod | `/opt/{screwflag,nim/,manualEnv.sh (936 B),boot.img (3 MB),pycmd.py (644 B),logFiles/}` & `/opt/{home,usr,bin,lib,etc,share,var,root,tmp,sbin,libexec}/` (2024-01, `0755 501:20`) | varies | `screwflag` (0 B; its presence bypasses the OTA model gate, see [`lab/ad5m-vs-pro/findings.md`](../../lab/ad5m-vs-pro/findings.md)), NetEase NIM SDK, dev leftovers (`boot.img` commented `#cat ... > /dev/fb0`), empty `logFiles/` (real logs in `/data/logFiles/`), and Forge-X/Entware dirs (unverified factory origin) |

`/opt/auto_run.sh` (79-line FF script started by `rcS`, [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4): (1) mounts `/data` (`p7`), (2) `insmod`s `8821cu.ko`, (3) scans `/dev/sda*` for `Adventurer5MPro-*.tgz` or bare `flashforge_init.sh`, (4) runs MCU update if `/opt/PROGRAM/control/<latest>/Update` exists, (5) starts `ffstartup-arm`.

## Implications for Mode 3 (full-replacement rootfs)

- **Replace:** `/opt/klipper/` → v0.11.0 + 6 patches; `/opt/{Python-3.7.11,openssl-1.0.2d,libffi-3.4.4}` → Buildroot Python 3.14 / `libssl` / `libffi`; `/opt/PROGRAM` (`firmwareExe`) + Qt/tslib → GuppyScreen (LVGL) + Mainsail (keep `/opt/PROGRAM/control/<ver>/` for MCU updates); camera stack → `mjpg-streamer` / `ustreamer`; `/opt/auto_run.sh` → ReForge init **preserving USB `Adventurer5MPro-*.tgz` recovery hook**.
- **Drop:** `/opt/{cloud,cacert.pem,key.*,private.pem,ntpclient,screwflag,boot.img,nim,manualEnv.sh,pycmd.py}`, Tina bloat (`postgresql`, `dnsmasq`, `telnet`), `/system/`, `/Settings/`, `/THIS_IS_NOT_YOUR_ROOT_FILESYSTEM`.
- **Keep from Tina:** BusyBox `/bin`/`/sbin`, trimmed `S??*`, rebuilt `8821cu.ko`, Wi-Fi (`net-up.sh`), `/etc/MAC`, `/etc/fw_env.config`, USB `.tgz` `/data/update/flashforge_init.sh` recovery hook ([Mode 3](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md#mode-3--full-replacement-own-kernel--rootfs)).

See also: [`partition-map.md`](partition-map.md) · [`README.md`](README.md) · `stock-kernel-config-5.4.61.txt.gz` · [`stock-kernel-modules-packaging.md`](../reverse-engineering/stock-kernel-modules-packaging.md) · [`2026-06-04-klipper-v0.11-fork-deltas.md`](https://github.com/maci0/reforge/blob/main/docs/research/2026-06-04-klipper-v0.11-fork-deltas.md) · [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4 · [`deployment-modes.md`](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md)
