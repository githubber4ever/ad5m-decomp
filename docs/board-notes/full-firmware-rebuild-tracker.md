# Full AD5M Firmware & OS From-Scratch Rebuild Tracker

Tracks every component required to rebuild the complete FlashForge Adventurer 5M / 5M Pro stock firmware and OS image from scratch from source, including ongoing Rebrew decompilation of `firmwareExe` in `lab/firmwareexe-rebrew/`.

Legend: ✅ **Verified 100% byte-identical / source-built** · 🔄 **In progress** · ❌ **Not yet rebuilt from source**

---

## Stack Architecture & Completion Overview

```mermaid
flowchart TB
    classDef done fill:#1b5e20,stroke:#4caf50,color:#ffffff
    classDef wip fill:#e65100,stroke:#ff9800,color:#ffffff
    classDef todo fill:#7f1d1d,stroke:#ef4444,color:#ffffff

    subgraph L4["Layer 4: External N32G455 MCUs (Stock Klipper v0.11, Unified #ifdef Tree, UART ttyS5 / ttyS1)"]
        mcu_stock["Stock Klipper v0.11 Mainboard (82.15% .text — 292 funcs) & Eboard (88.39% .text — 268 funcs)"]:::wip
        mcu_iap["Eboard 64-KiB IAP (0x08000000) — 0% (No Dump)"]:::todo
    end

    subgraph L3["Layer 3: Userspace Rootfs (p6 ext4, 1.28 GiB) & Data (p7 ext4, 6.07 GiB)"]
        rootfs["p6: Stock-ABI Open-Source Rootfs (Buildroot + Klipper v0.11 + ad5m-tools + ext4) — 100%"]:::done
        fwexe["p6 /opt/PROGRAM/firmwareExe (Qt 4.8 UI) — 31.75% First-Party (1,654) + 1,307 LIBRARY (2,961 total, 113,082 B)"]:::wip
        udisk["p7: UDISK (/data/) + Whole-Disk Assembler & Backup GPT — 100%"]:::done
    end

    subgraph L2["Layer 2: Boot Partitions, Linux Kernel & DSP Coprocessor (p1..p5)"]
        p1_fat["p1: boot-resource FAT16 (35.3 MiB, active payloads) — 100%"]:::done
        kernel["p1: BSP Linux 5.4.61 uImage + 8821cu.ko — 100%"]:::done
        env["p2/p3: U-Boot env & env-redund (1 MiB x2) — 100%"]:::done
        p4_boot["p4: Android boot.img (34.4 MiB, deterministic builder) — 100%"]:::done
        p5_dsp["p5: dsp0.elf + dsp0.part (HiFi4 FreeRTOS, 1 MiB) — 100%"]:::done
    end

    subgraph L1["Layer 1: Secure World & Bootloader (TOC1 @ LBA 24,576 & 32,800)"]
        uboot["Primary U-Boot 2023 & Backup U-Boot 2025 + 4 DTBs — 100%"]:::done
        standby["OP-TEE SRAM Standby (standby.bin + 16-KiB wrapper) — 100%"]:::done
        optee["OP-TEE Carrier (optee.bin, 300,248 B) — 100% Byte-Identical (0 diffs)"]:::done
        toc1["TOC1 Packages (sunxi-package*.bin, 1.34 MiB x2) — 100% Byte-Identical (0 diffs)"]:::done
    end

    subgraph L0["Layer 0: eMMC Reserved Prefix & SPL (LBA 0..73,727, 36 MiB)"]
        gpt["reserved-gpt.bin (MBR + Primary GPT + sdmmc_arg + 20-MiB Mirror) — 100%"]:::done
        boot0["boot0 SPL Primary (LBA 16) & Backup (LBA 256) — 100%"]:::done
    end

    gpt --> boot0
    boot0 --> toc1
    uboot --> toc1
    standby --> optee
    optee --> toc1
    toc1 --> p1_fat
    toc1 --> env
    p1_fat --> kernel
    kernel --> p5_dsp
    kernel --> rootfs
    rootfs --> fwexe
    rootfs --> udisk
    rootfs --> mcu_stock
    mcu_stock --> mcu_iap
```

---

## 1. Early Boot & SoC Firmware

| Component | Target Size | Toolchain | Status | Notes / Proof |
|---|---:|---|:---:|---|
| `boot0` (primary & backup SPL) | 49,152 B | Linaro GCC 7.2.1 (`arm-linux-gnueabi`) + Linaro GCC 4.6.3 (`boot0` lib) | ✅ | 100% byte-identical (`f9397c28…`) with opt-in `BOOT0_COMMIT_LABEL=5224261`; default archive-only (`dcc60dce…`) preserved ([`build-stock-boot0.sh`](../../tools/build/build-stock-boot0.sh)) |
| Primary U-Boot (2023) | 966,656 B | Linaro GCC 7.2.1 (`arm-linux-gnueabi`) | ✅ | 100% byte-identical (`31aaa8a0…`) ([`build-stock-uboot.sh`](../../tools/build/build-stock-uboot.sh)) |
| Backup U-Boot (April 2025) | 966,656 B | Linaro GCC 7.2.1 (`arm-linux-gnueabi`) | ✅ | 100% byte-identical (`b3194065…`) ([`stock-uboot-2025-backup.patch`](../../tools/build/patches/stock-uboot-2025-backup.patch)) |
| DTBs (kernel, primary TOC, backup TOC, U-Boot control) | 59,392 B (TOC) | `dtc` (Device Tree Compiler) | ✅ | All 4 DTBs 100% byte-identical (`2629b7fc…`, `9cc6dbe9…`, etc.) |
| OP-TEE SRAM standby (`standby.bin` & 16-KiB wrapper) | 8,400 B / 16,384 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, `-marm -O2`) | ✅ | 100% byte-identical (`4b3d43d3…`, 0 diffs in `0x4000..0x7fff`) |
| OP-TEE secure OS carrier (`optee.bin`) | 300,248 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, Thumb-2) | ✅ | **100.00% byte-identical (`0` diffs / 300,248 B, SHA-256 `7ccd7a54…`)**, 0 warnings, **1,229 / 1,229** `.ARM.exidx`, **7 / 7 sections 100%**; dual clean reference-free builds verified ([`lab/optee-rebrew/`](../../lab/optee-rebrew/README.md)) |
| Primary & backup TOC1 (`sunxi-package*.bin`) | 1,343,488 B ×2 | Python [`pack-stock-toc1.py`](../../tools/build/pack-stock-toc1.py) | ✅ | **100.00% byte-identical (`0` diffs / 1,343,488 B)** from 100% source-built U-Boot + OP-TEE + DTBs (`9345c28b…`, `8f6d7336…`) |
| DSP0 FreeRTOS ELF (`dsp0.elf`) | 261,240 B | Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) via Rebrew + `dsp_pack.c` | ✅ | 100% byte-identical (`61ed4f19…`, 31/31 sections) ([`lab/dsp-rebrew/`](../../lab/dsp-rebrew/README.md)) |
| DSP0 1-MiB flash partition (`dsp0.part`) | 1,048,576 B | Python [`rebuild-dsp.py`](../../lab/dsp-rebrew/rebuild-dsp.py) (64-KiB chunked / 512-B sector writer) | ✅ | 100% byte-identical (`3ce7c4ff…`, including 392-B 64-KiB-buffer tail) |

---

## 2. Linux Kernel & Modules

| Component | Target Size | Toolchain | Status | Notes / Proof |
|---|---:|---|:---:|---|
| BSP Linux 5.4.61 (`Image` / `zImage` / `uImage`) | 5,195,072 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`) + GNU `ld 2.25` (`--build-id=0x…`) + `mkimage` + host `gzip` | ✅ | **100% byte-identical** (`Image` `902f44fe…`, `zImage` `dd7fbcca…`, `uImage` `13c17296…`, 0 diffs) via link-time `--build-id=0x07002ca8…` with **zero post-build patching** ([`build-bsp-kernel-stock.sh`](../../tools/build/build-bsp-kernel-stock.sh)) |
| Out-of-tree Wi-Fi driver (`rtl8821cu.ko`) | 2,441,368 B | Linaro GCC 5.3.1 (`arm-linux-gnueabi`) | ✅ | 100% byte-identical (`7c0a0367…`, natural build ID) |
| Natural unpatched `vmlinux` SHA-1 provenance (G08) | 20 B (`NT_GNU_BUILD_ID`) | GNU `ld 2.25` SHA-1 over 138.8 MB (128.2 MB stripped DWARF) | ❌ | All 10.6 MB loaded bytes are **0 diffs**; natural SHA-1 requires original NDA-gated `T113-Linux-Auto-v1.1` DWARF/source tree ([`stock-kernel-build-id-provenance.md`](../reverse-engineering/stock-kernel-build-id-provenance.md)) |

---

## 3. Partitions, Filesystems & Whole-Disk Image

| Component | Target Size | Toolchain | Status | Notes / Proof |
|---|---:|---|:---:|---|
| 36-MiB reserved + GPT prefix (`reserved-gpt.bin`) | 37,748,736 B | Python [`build-stock-reserved-gpt.py`](../../tools/build/build-stock-reserved-gpt.py) | ✅ | 100% byte-identical (`e5ac1cab…`, MBR + GPT + `sdmmc_arg` + boot copies + 20-MiB mirror) |
| `boot-resource.part` (p1, FAT16) | 35,264,512 B | Python [`build-stock-boot-resource.py`](../../tools/build/build-stock-boot-resource.py) (`fsbuild`-compatible FAT16) | ✅ | 0 diffs across BPB, FAT1/FAT2, active root entries, subdirs & all 26 active file payloads; remaining 1.17 MB forensically confirmed as unrecoverable deleted-file & live U-Boot DRAM slack |
| `env` & `env-redund` (p2 / p3) | 1,048,576 B ×2 | `mkenvimage` / Python [`build-stock-board-data.py`](../../tools/build/build-stock-board-data.py) | ✅ | 100% byte-identical (`6c8985dc…`) |
| Inactive Android `boot.img` (p4) | 36,044,800 B (34.4 MiB) | Python [`build-stock-boot-img.py`](../../tools/build/build-stock-boot-img.py) | ✅ | Deterministic Android bootimg v0 (`ANDROID!`, stock `sun8i_arm` addresses, AOSP SHA-1 `id`, pure-Python `cpio.gz` rescue initramfs, `--pad-partition` to `36,044,800 B`) + `--boot-part` verified in whole-disk assembler (`test_stock_boot_img.py`: 4/4 passed) |
| Stock-ABI OS rootfs (`p6`, ext4) | 1,342,177,280 B | Buildroot `2026.08.2` + Linaro GCC 5.3.1 (`arm-linux-gnueabi`, soft-float `/lib/ld-linux.so.3`) + `mke2fs` | ✅ | **Full `rootfs.tar` (52 MB) + `rootfs.ext4` (1,342,177,280 B, `e2fsck -fn` PASS)** built from source incl. BusyBox, `ad5m-tools`, `ad5m-klipper` v0.11 (`c_helper.so`), `python-greenlet`, `eudev`, `e2fsprogs`, OpenSSL, `tinyalsa`, `uboot-tools`, `wireless_tools`, `zip` ([`build-stock-rootfs.sh`](../../tools/build/build-stock-rootfs.sh)) |
| `UDISK` user data partition (`p7`, ext4) | 6,363,784,704 B | Python [`build-stock-ext4-parts.py`](../../tools/build/build-stock-ext4-parts.py) (`mke2fs -t ext4 -d`, Linux 5.4 flags) | ✅ | Deterministic rootless builder with factory `/data/` skeleton + `e2fsck -fn` verified (`test_stock_disk_image.py`) |
| End-to-end whole-disk image assembler + Backup GPT | 7,818,182,656 B | Python [`build-stock-disk-image.py`](../../tools/build/build-stock-disk-image.py) | ✅ | Sparse 15,269,888-sector eMMC assembler + 33-sector Backup GPT + `--verify` (`test_stock_disk_image.py`: 5/5 passed) |

---

## 4. Userspace & MCU Firmware

| Component | Target | Toolchain | Status | Notes / Proof |
|---|---|---|:---:|---|
| FlashForge `firmwareExe` UI binary | 9.95 MB, unstripped `.symtab`, 23,553 non-zero funcs | **Linaro GCC 4.9.4 (`4.9-2017.01`)** + GNU AS 2.24.0 + `eglibc 2.19` + `GLIBCXX_3.4.20` (`-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mthumb -O2 -std=gnu++11`) + **Qt 4.8.6 `qmake`** | 🔄 | **2,961 / 2,961 matched (680 EXACT + 2,281 RELOC, 113,082 B, 85 TUs)**: **1,654/5,209 (31.75%)** first-party `FUNCTION` (`63,946 B`) + **1,307/11,101 (11.77%)** `LIBRARY` (`49,136 B`) ([`lab/firmwareexe-rebrew/`](../../lab/firmwareexe-rebrew/README.md), [`DEPENDENCIES.md`](../../lab/firmwareexe-rebrew/DEPENDENCIES.md)) |
| Stock-ABI open-source rootfs stack (`ad5m-tools`, `ad5m-klipper` v0.11, `BR2_EXTERNAL`, overlay, `select-stock-model.py`, `build-stock-rootfs.sh`, `build-stock-bootchain.sh`, splashes) | `p6` rootfs | Buildroot `2026.08.2` + Linaro GCC 5.3.1 (`arm-linux-gnueabi`, soft-float) | ✅ | **Full `rootfs.tar` + `rootfs.ext4` built & ABI-verified (`0x5000202`, `/lib/ld-linux.so.3`, `e2fsck -fn` PASS)** + **35/35 pytest** |
| Factory N32G455 MCU apps — **Stock Klipper v0.11** (`Mainboard-20230831.bin`, `Eboard-20231012.hex`) | N32G455 (`38,812 B` / `33,608 B`, unified `#ifdef` tree) | `gcc-arm-none-eabi` `10.3-2021.10` (`-O2 -fno-shrink-wrap -ffixed-r10`, Thumb-2, `newlib-nano`, `-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp`) + Klipper v0.11.0 + Nationstech N32G45x StdPeriph SDK | 🔄 | **Mainboard: 292/292 (82.15% `.text`, `25,586 B`)** (`81` FF `FUNCTION` + `160` Klipper + `51` SDK/newlib) · **Eboard: 268/268 (88.39% `.text`, `22,974 B`)** (`70` FF `FUNCTION` + `161` Klipper + `37` SDK/newlib; 249 twins + 19 `#ifdef`) ([`lab/mcu-rebrew/`](../../lab/mcu-rebrew/README.md), [`DEPENDENCIES.md`](../../lab/mcu-rebrew/DEPENDENCIES.md)) *(ReForge's Klipper 13 is a separate replacement upgrade, not stock)* |
| Factory Eboard 64-KiB IAP bootloader (`0x08000000..0x0800ffff`) | N32G455 | Unknown (ARM Cortex-M4) | ❌ | Absent from all OTAs; requires physical SWD/JTAG dump |
| Physical flashing & on-hardware boot verification (G12) | Device | Hardware eMMC / FEL | ❌ | Not yet tested on physical hardware |
