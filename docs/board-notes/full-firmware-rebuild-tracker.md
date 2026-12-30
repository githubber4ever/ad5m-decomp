# Full AD5M firmware and OS rebuild tracker

Tracks every component required to rebuild the AD5M / 5M Pro stock firmware and OS image from source, including `firmwareExe` in `lab/firmwareexe-rebrew/`. Status: **Done** (byte-identical or source-built as noted), **In progress** (partly rebuilt), **Open** (not yet rebuilt/verified).

![AD5M stock firmware stack and reconstruction progress](../assets/stack-architecture.svg)

## 1. Early boot and SoC firmware

| Component | Size | Toolchain | Status | Proof / Notes |
|---|---:|---|:---:|---|
| `boot0` (primary & backup) | 49,152 B | Linaro 7.2.1 + 4.6.3 | Done | Byte-identical (`f9397c28…`) w/ `BOOT0_COMMIT_LABEL=5224261`; archive-only (`dcc60dce…`) preserved ([`build-stock-boot0.sh`](../../tools/build/build-stock-boot0.sh)) |
| Primary / Backup U-Boot (2023 / Apr 2025) | 966,656 B ×2 | Linaro 7.2.1 | Done | Byte-identical (`31aaa8a0…` / `b3194065…`; [`build-stock-uboot.sh`](../../tools/build/build-stock-uboot.sh), [`stock-uboot-2025-backup.patch`](../../tools/build/patches/stock-uboot-2025-backup.patch)) |
| 4 DTBs (kernel, primary/backup TOC, U-Boot) | 59,392 B (TOC) | `dtc` | Done | All 4 byte-identical (`2629b7fc…`, `9cc6dbe9…`, etc.) |
| OP-TEE standby & wrapper | 8,400 / 16,384 B | Linaro 5.3.1 (`-marm -O2`) | Done | Byte-identical (`4b3d43d3…`, 0 diffs in `0x4000..0x7fff`) |
| OP-TEE carrier (`optee.bin`) | 300,248 B | Linaro 5.3.1 (Thumb-2) | Done | Byte-identical (`7ccd7a54…`, 0 diffs, 0 warnings, 1,229/1,229 `.ARM.exidx`, 7/7 sections, 2 clean builds; [`lab/optee-rebrew/`](../../lab/optee-rebrew/README.md)) |
| Primary & backup TOC1 | 1,343,488 B ×2 | [`pack-stock-toc1.py`](../../tools/build/pack-stock-toc1.py) | Done | Byte-identical (`9345c28b…`, `8f6d7336…`) from source-built U-Boot, OP-TEE, DTBs |
| DSP0 ELF (`dsp0.elf`) & `dsp0.part` | 261,240 / 1,048,576 B | XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) + [`rebuild-dsp.py`](../../lab/dsp-rebrew/rebuild-dsp.py) | Done | Byte-identical (`61ed4f19…`, 31/31 sections; `3ce7c4ff…`, incl. 392-B tail; [`lab/dsp-rebrew/`](../../lab/dsp-rebrew/README.md)) |

## 2. Linux kernel and modules

| Component | Size | Toolchain | Status | Proof / Notes |
|---|---:|---|:---:|---|
| BSP Linux 5.4.61 (`Image`/`zImage`/`uImage`) | 5,195,072 B | Linaro 5.3.1 + `ld 2.25` (`--build-id=0x…`) + `mkimage` + `gzip` | Done | Byte-identical (`902f44fe…`/`dd7fbcca…`/`13c17296…`, 0 diffs) via link-time `--build-id=0x07002ca8…` ([`build-bsp-kernel-stock.sh`](../../tools/build/build-bsp-kernel-stock.sh)) |
| Wi-Fi driver (`rtl8821cu.ko`) | 2,441,368 B | Linaro 5.3.1 | Done | Byte-identical (`7c0a0367…`, natural build ID) |
| Natural unpatched `vmlinux` SHA-1 (G08) | 20 B (`NT_GNU_BUILD_ID`) | `ld 2.25` SHA-1 (138.8 MB, 128.2 MB DWARF) | Open | 0 diffs in all 10.6 MB loaded bytes; natural SHA-1 needs NDA `T113-Linux-Auto-v1.1` source/DWARF ([`stock-kernel-build-id-provenance.md`](../reverse-engineering/stock-kernel-build-id-provenance.md)) |

## 3. Partitions, filesystems and whole-disk image

| Component | Size | Toolchain | Status | Proof / Notes |
|---|---:|---|:---:|---|
| 36-MiB `reserved-gpt.bin` | 37,748,736 B | [`build-stock-reserved-gpt.py`](../../tools/build/build-stock-reserved-gpt.py) | Done | Byte-identical (`e5ac1cab…`, MBR+GPT+`sdmmc_arg`+boot copies+20-MiB mirror) |
| `boot-resource.part` (p1, FAT16) | 35,264,512 B | [`build-stock-boot-resource.py`](../../tools/build/build-stock-boot-resource.py) | Done | 0 diffs across BPB, FAT1/2, active dirs, 26 payloads (remaining 1.17 MB is deleted-file/U-Boot DRAM slack) |
| `env` & `env-redund` (p2/p3) | 1,048,576 B ×2 | [`build-stock-board-data.py`](../../tools/build/build-stock-board-data.py) | Done | Byte-identical (`6c8985dc…`) |
| Android `boot.img` (p4, inactive) | 36,044,800 B | [`build-stock-boot-img.py`](../../tools/build/build-stock-boot-img.py) | Done | Deterministic v0 `ANDROID!` (`sun8i_arm`, AOSP SHA-1, pure-Python `cpio.gz`, `--pad-partition`; `test_stock_boot_img.py` 4/4) |
| Stock-ABI rootfs (`p6`, ext4) | 1,342,177,280 B | Buildroot `2026.08.2` + Linaro 5.3.1 + `mke2fs` | Done | `rootfs.tar` (52 MB) + `rootfs.ext4` (`e2fsck -fn` PASS; BusyBox, `ad5m-tools`, `ad5m-klipper` v0.11 `c_helper.so`, `python-greenlet`, `eudev`, `e2fsprogs`, OpenSSL, `tinyalsa`, `uboot-tools`, `wireless_tools`, `zip`; [`build-stock-rootfs.sh`](../../tools/build/build-stock-rootfs.sh)) |
| `UDISK` (`p7`, ext4) | 6,363,784,704 B | [`build-stock-ext4-parts.py`](../../tools/build/build-stock-ext4-parts.py) | Done | Deterministic rootless builder w/ `/data/` skeleton (`e2fsck -fn`, `test_stock_disk_image.py`) |
| Whole-disk + Backup GPT | 7,818,182,656 B | [`build-stock-disk-image.py`](../../tools/build/build-stock-disk-image.py) | Done | Sparse 15,269,888-sector eMMC + 33-sector Backup GPT + `--verify` (`test_stock_disk_image.py` 5/5) |

## 4. Userspace and MCU firmware

| Component | Target | Toolchain | Status | Proof / Notes |
|---|---|---|:---:|---|
| `firmwareExe` UI | 9.95 MB, 18,989 funcs | Linaro 4.9.4 (`eglibc 2.19`, `GLIBCXX_3.4.20`, `-O2 -mthumb -std=gnu++11`) + Qt 4.8.6 | In progress | `18,784 / 18,989` funcs (98.92%: `4,138` EXACT + `14,646` RELOC, 205 unmatched), `2,970,216 / 3,559,576` B `.text` (83.44%); 940/940 TUs compile (7,010 linked / `1,790,392 B` spliced into stock, keeping stock operands where ours differ → `7cb00b58…` by construction; [addresses not compared](../../lab/firmwareexe-rebrew/README.md#what-reloc-does-not-check)); 29/29 `DT_NEEDED` ([`lab/firmwareexe-rebrew/`](../../lab/firmwareexe-rebrew/README.md), [`DEPENDENCIES.md`](../../lab/firmwareexe-rebrew/DEPENDENCIES.md)) |
| 5 first-party tools | `play`, `serial-test`, `NationsCommand`, `IAPCommand`, `ffstartup-arm` | Linaro 4.9.4 + Go `1.10.4` (`GOARM=5`) | Done | 271/271 funcs EXACT: `play` 106, `serial-test` 24, `NationsCommand` 78, `ffstartup-arm` 37, `IAPCommand` 26 ([`lab/tools-rebrew/`](../../lab/tools-rebrew/README.md)) |
| `/opt/` runtime libs & tools | 15 pkgs / 33 ELFs | Linaro 4.9.4 (`-mfloat-abi=soft -mthumb`) | Done | 33/33 ABI-verified (`0x5000202`, `/lib/ld-linux.so.3`, 29/29 `DT_NEEDED`, `mencoder` `qemu-arm` PASS; [`build-stock-opt-libs.sh`](../../tools/build/build-stock-opt-libs.sh), [`README-stock-opt-libs.md`](../../tools/build/README-stock-opt-libs.md)) |
| Stock-ABI rootfs stack | `p6` (`ad5m-tools`, `ad5m-klipper`, overlay, splashes) | Buildroot `2026.08.2` + Linaro 5.3.1 | Done | `rootfs.tar`/`.ext4` ABI-verified (`e2fsck -fn` PASS, 35/35 pytest) |
| Factory N32G455 MCUs (Klipper v0.11) | `Mainboard-20230831.bin` (`38,812 B`), `Eboard-20231012.hex` (`33,608 B`) | `gcc-arm-none-eabi 10.3-2021.10` (`-O2 -fno-shrink-wrap -ffixed-r10`, `newlib-nano`, `softfp`) + N32G45x SDK | Done | Byte-identical ([`build-stock-mcu.py`](../../lab/mcu-rebrew/build-stock-mcu.py)): Mainboard `38,812/38,812 B` (`8b5d42a7…`, 334/334), Eboard `33,608/33,608 B` (`fd56bf0b…`, 300/300; [`lab/mcu-rebrew/`](../../lab/mcu-rebrew/README.md)). Klipper 13 is a separate upgrade |
| Factory Eboard 64-KiB IAP (`0x08000000..0x0800ffff`) | `9,356 B` active / 64 KiB | Keil ARMCC 5.06u6 (`-O0 --c99 -D__MICROLIB`) + GCC drop-in (`1,260 B`) | Done | Byte-identical (`9,356/9,356 B`, `8b28b92a…`, 63/63 C + 16/16 RT; [`lab/eboard-iap-rebrew/`](../../lab/eboard-iap-rebrew/README.md)) + clean-room GCC drop-in ([`eboard_iap.c`](../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c)) |
| Hardware boot verification (G12) | Device | Hardware eMMC / FEL | Open | Not yet tested on physical printer |
