# AD5M Stock Firmware Decompilation & Byte-Identical Rebuild

Clean-room decompilation, reverse engineering, and byte-identical from-source reconstruction of the **FlashForge Adventurer 5M / 5M Pro** (Allwinner T113-S3 / R528 / `sun8iw20`) stock firmware and OS image — separated from the [ReForge OS](https://github.com/maci0/reforge) replacement OS repository.

> **Status Tracker (with Toolchains):** See [`docs/board-notes/full-firmware-rebuild-tracker.md`](docs/board-notes/full-firmware-rebuild-tracker.md) for the live ✅/🔄/❌/🚫 status table across every boot stage, kernel, partition, userspace package, and MCU image.

## Rebrew Projects

| Project | Target | Toolchain | Reconstruction Metrics | Status |
|---|---|---|---|---|
| [`lab/dsp-rebrew/`](lab/dsp-rebrew/README.md) | `dsp0.elf` (261,240 B) + `dsp0.part` (1 MiB) | Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) | **261,240/261,240 B (100%)**, 31/31 sections, 58/58 kernel C funcs, 12/12 checks | ✅ **100% byte-identical** |
| [`lab/optee-rebrew/`](lab/optee-rebrew/README.md) | `optee.bin` (300,248 B) + `standby.bin` (8,400 B) | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, Thumb-2 / ARM) | **300,248/300,248 B (100.00%, 0 diffs)**, **1,229/1,229** `.ARM.exidx`, **7/7 sections 100%**, `0` warnings (`7ccd7a54…`) | ✅ **100% byte-identical** |
| [`lab/firmwareexe-rebrew/`](lab/firmwareexe-rebrew/README.md) | `firmwareExe` (9.95 MB, unstripped `.symtab`) | Linaro GCC 4.9.4 (`4.9-2017.01`) + Qt 4.8.6 (`eglibc 2.19`) | **2,961 matched (680 EXACT + 2,281 RELOC, 113,082 B, 85 TUs)**: **1,654/5,209 (31.75%)** first-party `FUNCTION` (`63,946 B`) + **1,307/11,101 (11.77%)** `LIBRARY` (`49,136 B`) | 🔄 **Active (2,961 matched)** |
| [`lab/mcu-rebrew/`](lab/mcu-rebrew/README.md) | `Mainboard-20230831.bin` (`38,812 B`) + `Eboard-20231012.hex` (`33,608 B`) — **unified `#ifdef` source tree** | `gcc-arm-none-eabi` `10.3-2021.10` (`-O2 -fno-shrink-wrap -ffixed-r10`, Thumb-2) + Klipper v0.11.0 + N32G45x SDK | **Mainboard: 292/292 (82.15% `.text`, `25,586 B`)** (`81` FF `FUNCTION` + `160` Klipper + `51` SDK/newlib) · **Eboard: 268/268 (88.39% `.text`, `22,974 B`)** (`70` FF `FUNCTION` + `161` Klipper + `37` SDK/newlib; 249 twins + 19 `#ifdef`) | 🔄 **Active (560 total across 2 targets)** |

## Stack Architecture & Reconstruction Progress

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

Legend: **Green** = 100% byte-identical / source-built · **Orange** = In progress · **Red** = Not yet rebuilt. *(Note: Stock AD5M MCUs run Klipper **v0.11**; ReForge's source-built Klipper 13 is a separate replacement OS upgrade, not stock.)*

## Hardware & Tuning Notes

- **Forge-X Overclocking & Extra RAM:** [`docs/board-notes/forge-x-overclock-and-ram-mods.md`](docs/board-notes/forge-x-overclock-and-ram-mods.md) — CPU `1008 → 1392 MHz` (`sunxi-pwm-regulator`), eMMC `25 → 150 MHz` (`6×`), and `+7,232 kB` software Extra RAM (reclaiming DSP0 + unused OP-TEE SHM/TA while keeping 1 MiB `TEE_RAM`).
- **256 MB RAM SoC Swap:** [`docs/board-notes/t113-s4-256mb-ram-upgrade.md`](docs/board-notes/t113-s4-256mb-ram-upgrade.md) — Pin-compatible T113-S3 (128 MB) → T113-S4 (`T113M4020DC0`, 256 MB) hardware upgrade, FEL wiring, and 256 MB `boot0`.

## Repository Layout

- `lab/` — Rebrew projects (`dsp-rebrew/`, `optee-rebrew/`, `firmwareexe-rebrew/`, `mcu-rebrew/`) and stock image/UI analysis helpers.
- `vendor/` — Clean-room reconstructed OP-TEE standby/carrier sources & patches (`vendor/optee/`), kernel stock patches (`vendor/kernels/`), and GCC runtime sources (`vendor/runtime/`).
- `tools/build/` — Reproducible build & packing scripts for `boot0`, 2023 primary & 2025 backup U-Boot, OP-TEE, TOC1, BSP Linux 5.4.61 + `rtl8821cu.ko`, `boot-resource.part`, `env`, and `reserved-gpt.bin`.
- `br-external/board/reforge/stock/` — Stock Device Trees (`kernel.dts`, `toc.dts`, `toc-backup.dts`, `u-boot-control.dts`) and U-Boot environment.
- `docs/board-notes/` & `docs/reverse-engineering/` — Hardware notes, byte-identical proof JSONs, stock UI / MCU reverse engineering, and the [Full Firmware Rebuild Tracker](docs/board-notes/full-firmware-rebuild-tracker.md).
- `docs/plans/2026-12-11-full-stock-os-rebuild-plan.md` — 7-phase plan for rebuilding the complete stock ext4 rootfs (`p6`) and whole-disk eMMC image from source.
- `tests/release/` — Automated verification tests and guest fixtures for `boot0`, U-Boot, TOC1, OP-TEE standby/host, and board data.

## Related Repositories

- **ReForge OS** (modern replacement OS): [`maci0/reforge`](https://github.com/maci0/reforge)
- **Stock Firmware Archive** (29 official OTA releases through 5.2.0): [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive)
- **Rebrew** (matching decompilation toolkit): [`maci0/rebrew`](https://github.com/maci0/rebrew)
