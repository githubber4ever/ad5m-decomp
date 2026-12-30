# Reproducing the stock FlashForge AD5M Pro eMMC image with Allwinner Tina/T113 BSP

Read-only analysis of the stock golden eMMC image + vendored Tina BSP kernel (Allwinner T113-S3 / `sun8iw20p1`, die-compatible with R528: dual Cortex-A7 + HiFi4 Xtensa LX7 DSP + unused RISC-V E907).

> **Update:** Later work reproduced primary/backup U-Boot, `boot0`, OP-TEE, and the full DSP0 ELF (`261,240 B`) and 1-MiB `dsp0.part` from source, superseding the original no-source/compiler-blocked notes below. Whole-image reproduction remains open. See [`lab/dsp-rebrew/README.md`](../dsp-rebrew/README.md) and [`byte-identical-bringup-gaps.md`](../../docs/board-notes/byte-identical-bringup-gaps.md#g03-dsp0-firmware-and-1-mib-dsp0part-partition-closed).

Inspected artifacts (512-B sectors unless noted):
- `tools/recovery/golden.img.gz`: SHA-256 `880edd11d9ee45bb05dfc9fd19bd37ba8ccb505f2eb37177e92baa9891e7ead7`, `7,818,182,656 B` uncompressed (`tests/qemu-harness/build/golden-raw.img`, `stock-clean-rootfs.ext4`).
- `vendor/kernels/tina-bsp-kernel/`: Linux 5.4.61 (`arch/arm/configs/sun8iw20p1smp_t113_auto_defconfig`).

## 1. GPT structure (`sfdisk -d`)

`label: gpt`, `label-id: AB6F3888-569A-4926-9668-80941DCB40BC`, `first-lba: 73728` (36 MiB boot reserve), `last-lba: 15269854`, 7 entries, type GUID `EBD0A0A2-B9E5-4433-87C0-68B6B72699C7`, sequential part GUIDs (`...8B2E45`..`4B`), `attrs="GUID:63"` (fingerprint of Allwinner `sunxi-pack` from `sys_partition.fex`):

| # | Name | Start (sec) | Size (sec) | Byte offset | Size | Contents |
|---|---|---:|---:|---:|---|---|
| p1 | `boot-resource` | 73728 | 68876 | `0x2400000` (37,748,736) | 33.6 MiB | FAT16 (`"Volumn"`): `uImage`, `sunxi.dtb`, logos, fonts, `bat/`, `wavefile/` |
| p2 | `env` | 142604 | 2048 | 73,013,248 | 1.0 MiB | U-Boot env (plaintext key=val) |
| p3 | `env-redund` | 144652 | 2048 | 74,061,824 | 1.0 MiB | Identical redundant U-Boot env (`CONFIG_ENV_OFFSET_REDUND`) |
| p4 | `boot` | 146700 | 70400 | 75,110,400 | 34.4 MiB | Android bootimg (`ANDROID!`, secondary/recovery kernel) |
| p5 | `dsp0` | 217100 | 2048 | 111,155,200 | 1.0 MiB | HiFi4 Xtensa ELF DSP firmware |
| p6 | `rootfs` | 219148 | 2621440 | 112,203,776 | 1.25 GiB | ext4 Buildroot 2019.02.1 + FF `/opt` |
| p7 | `UDISK` | 2840588 | 12429267 | 1,454,381,056 | ~5.93 GiB | ext4 user `/data` (empty at pack time) |

### Per-partition details
- **p1 (`boot-resource`, FAT16 `"Volumn"`):** `uImage` (`5,195,072 B`, legacy U-Boot Linux-5.4.61 ARM uncompressed, payload `5,195,008 B`, 2023-08-23 07:33:45, Load/Entry `0x40008000`, active kernel via `boot_uImage`), `sunxi.dtb` (`55,093 B`, `allwinner,r528`/`arm,sun8iw20p1`), `bootlogo.bmp`/`fastbootlogo.bmp` (`1,152,054 B` = 800×480×3 + 54), `font24.sft` (`344,813 B`), `font32.sft` (`357,443 B`), `magic.bin` (`512 B`: `a1sp9maK` + `de37ee6c-6dc4-4d74-86f0-db32116efb53e0e4`), `lcd_compatible_index.txt` (`16 B`), `wavefile/{default_5_8.awf,vcom.bin,default.awf}`, `bat/{bat0..10,battery,battery_charge,bempty,low_pwr}.bmp`.
- **p4 (`boot`, `ANDROID!`):** kernel `0x40008000`, ramdisk `0x41000000`, page 2048, board `sun8i_arm`. Banner: `Linux version 5.4.61 (root@linux-virtual-machine) (arm-linux-gnueabi-gcc (Linaro GCC 5.3-2016.05) 5.3.1 20160412, GNU ld 2.25.0 Linaro 2016_02) #52 SMP PREEMPT Wed Aug 23 15:33:33 CST 2023`. Embedded path: `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel/linux-5.4/...`.
- **p5 (`dsp0`):** 32-bit LSB Xtensa ELF, static, stripped (`AW-SOUND-CORE`, `HW_VERSION="LX7.1.4"`, `#Xtensa Compiler Version 14.04 : arch/sun8iw20/init-sun8iw20.c`, `RELEASE_VERSION="14.04"`). Loaded by U-Boot (`boot_dsp0`). FreeRTOS C core + `heap_4` (58 funcs, 10,305 init B, 263,152 BSS B; [kernel recipe](../dsp-rebrew/README.md#complete-kernel-c-component)) and full ELF/partition (G03) now build byte-identically from source.
- **p6 (`rootfs`, ext4):** 4096-B blocks, 327,680 blocks (1.25 GiB), 81,920 inodes, deterministic packer UUID `57f8f4bc-abf4-655f-bf67-946fc0f9f25b`. `/usr/lib/os-release`: `NAME=Buildroot VERSION=2019.02.1-svn19 ID=buildroot`. BusyBox init (`/init -> bin/busybox`, `/etc/inittab`, `S01..S80` + custom `rcS`; `/etc/fstab` mounts virtual FS only, root from cmdline `root=/dev/mmcblk0p6`). FF additions: `/opt/{PROGRAM,klipper,qt-4.8.6,Python-3.7.11,ffmpeg-4.0.2,mjpg-streamer,x264,mencoder,cloud,tslib-1.12,libffi-3.4.4,openssl-1.0.2d,nim}` + keys (`private.pem`, `key.{pub,priv}`, `cacert.pem`), `/system`, `/data`, `/Settings`.

## 2. Bootloader and boot flow

36-MiB pre-p1 reserve:
- `boot0` / SPL @ `0x2000` (sector 16, 2 copies): `eGON.BT0`, `HELLO! BOOT0 is starting!`, `SUNXI SD/MMC`.
- Dual `TOC1` packages @ bytes `13,272,349` and `17,483,854` (each bundling `u-boot`+`optee`+`dtb`):
  - `@13303528`: `U-Boot 2018.05 (Aug 25 2023 - 17:05:54 +0800) Allwinner Technology` (factory, matches Aug 2023 kernel).
  - `@17515089`: `U-Boot 2018.05-g2a24076-dirty (Apr 18 2025 - 11:25:23 +0800) Allwinner Technology` (later update).

Verbatim `p2`/`p3` U-Boot env:
```
earlycon=uart8250,mmio32,0x05000000   console=ttyS3,115200   loglevel=4   cma=16M
mmc_root=/dev/mmcblk0p6   init=/init   dsp0_partition=dsp0   bootdelay=3
setargs_mmc=setenv bootargs earlycon=... console=... root=${mmc_root} init=${init} ... gpt=1
boot_dsp0=sunxi_flash read 43000000 ${dsp0_partition};bootr 43000000 0 0
boot_uImage=part list mmc 0;fatload mmc 0:1 0x43000000 uImage;fatload mmc 0:1 0x44864e70 sunxi.dtb;fdt resize;bootm 0x43000000 - 0x44864e70
boot_normal=sunxi_flash read 43000000 boot;bootm 43000000
bootcmd=run setargs_mmc boot_dsp0 boot_uImage
```

U-Boot sets `root=/dev/mmcblk0p6`, starts DSP from p5 (`bootr`), then `fatload`s `uImage` + `sunxi.dtb` from p1 and runs `bootm` (`boot_normal` on p4 is fallback).

## 3. TinaSDK build flow and inferred FlashForge pipeline

The vendored tree (`vendor/kernels/tina-bsp-kernel/`) is the kernel only; U-Boot, `boot0`, Buildroot target, and the `pack`/`dragon` tooling live in the full Tina/longan SDK (not vendored).

- **Tina/longan SDK (`T113-Linux-Auto-v1.1`):** Kernel Linux 5.4.61 (`sun8iw20p1smp_t113_auto_defconfig`, 265 lines; siblings `..._t113_recovery_defconfig` 4,104 lines, `..._auto_nand_defconfig`), Linaro GCC 5.3-2016.05; Buildroot 2019.02.1; U-Boot 2018.05 (`brandy-2.0`, `sun8iw20p1`); HiFi4 DSP (XCC 14.04). Built on `linux-virtual-machine` under `/home/linux/work/hard_t113_s3/...`.
- **Allwinner pack (`sunxi-pack`/`dragonsecboot`):** `device/config/chips/sun8iw20p1/configs/<board>/` inputs (`sys_config.fex` → `sunxi.dtb`, `sys_partition.fex` → 7-partition table, `env.cfg` → p2/p3, `image.cfg`) → `boot0_sdcard.fex` (sec 16), dual `u-boot.fex`/`toc1.fex` (reserve), `boot.fex` (p4), `boot-resource.fex` (p1), `dsp0.fex` (p5), `rootfs.fex` (p6) → `sys.img` (7,818,182,656 B, sequential GUIDs, `attrs=GUID:63`, 36-MiB reserve, redundant env/TOC1, fixed ext4 UUID).
- **App layer (`/opt/PROGRAM`):** Supervised by `ffstartup-arm` (2.78 MB, mtime 2020) via `ffstartup.cfg` (`AppName = ./software/%VERSION%/firmwareExe`, `AppArgs = -1;-D;-qws`, `EnvFile = ./library/%VERSION%/env.cfg`). Rootfs component dirs (FF application versions, independent of the Linux 5.4.61 kernel): `kernel/2.1.6`, `control/2.2.3` (`Mainboard.bin`/`Eboard.hex`), `library/2.5.0`, `software/5.1.4` (`firmwareExe`, `client`, `network`, `ntpclient`, `rcS`, `run.sh`, `auto_run.sh`, `md5sum.list`, `firstVersion`, `zip`) + `/opt/klipper` (`klippy/`, `src/`, `config/`, `start.sh`, `usb_map.sh`, `pycmd.py`).
- **OTA overlay (`Adventurer5MPro-<ver>.tgz`, ~66 MB):** Incremental `tar -x` overlays via `flashforge_init.sh` (no `mkfs`/`dd`; base FS/GPT/bootloader are factory-flashed). Cross-ref: `docs/research/kernel/2026-06-01-stock-recovery-images.md`.
- **Historical assessment:** Initial study noted signed/proprietary blockers (`boot0`, dual TOC1, DSP0, `firmwareExe`/`ffstartup-arm`/MCUs, timestamps/paths) and functional reproducibility via Tina only by grafting `boot0`, TOC1, `dsp0`, and `/opt` (`Adventurer5M-factory.tar.xz`). Primary/backup U-Boot, `boot0`, OP-TEE, and DSP0 have since been rebuilt from source ([`byte-identical-bringup-gaps.md`](../../docs/board-notes/byte-identical-bringup-gaps.md)).
