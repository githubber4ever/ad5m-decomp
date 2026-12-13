# Documentation Index

Documentation for the **FlashForge Adventurer 5M / 5M Pro** (`sun8iw20` / Allwinner T113-S3) stock firmware decompilation and byte-identical from-source rebuild.

## Top-Level Guides

- **[`REBUILDING-FROM-SOURCE.md`](REBUILDING-FROM-SOURCE.md)** — Complete step-by-step guide from a fresh clone to a verified 7.8 GiB eMMC image (toolchains, checksums, upstream pins, L0 → L4 commands, and Rebrew lab verification).
- **[`FLASHING-AND-RECOVERY.md`](FLASHING-AND-RECOVERY.md)** — USB/partition/FEL/MCU flashing procedures, UART/FEL/SWD hardware debug pinouts, and unbrick recovery playbooks.
- **[`board-notes/full-firmware-rebuild-tracker.md`](board-notes/full-firmware-rebuild-tracker.md)** — Live completion status table (✅ / 🔄 / ❌) across every boot stage, kernel, partition, userspace package, and MCU image.
- **[`plans/2026-12-11-full-stock-os-rebuild-plan.md`](plans/2026-12-11-full-stock-os-rebuild-plan.md)** — 7-phase engineering plan for rebuilding the complete stock ext4 rootfs (`p6`) and whole-disk eMMC image from source.

## Subdirectories

| Directory | Contents |
|---|---|
| [`board-notes/`](board-notes/README.md) | Hardware inventory, canonical eMMC partition map, stock rootfs provenance, firmware upgrade mechanisms, hardware overclocking / 256 MB RAM swap notes, byte-identity gap ledger, and machine-readable proof JSONs. |
| [`reverse-engineering/`](reverse-engineering/README.md) | Binary reverse-engineering reports for `firmwareExe` (11 docs under `stock-ui/`), stock Klipper hardware config, N32G455 MCU firmware, and BSP Linux 5.4.61 kernel genealogy / build-ID provenance. |
| `plans/` | Architecture and phased rebuild plans ([`2026-12-11-full-stock-os-rebuild-plan.md`](plans/2026-12-11-full-stock-os-rebuild-plan.md)). |

> **Looking for ReForge OS documentation?** Replacement OS guides (deployment modes, OTA, security findings, mainline kernel research) live in [`maci0/reforge`](https://github.com/maci0/reforge/tree/main/docs).
