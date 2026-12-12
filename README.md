# AD5M Stock Firmware Decompilation & Byte-Identical Rebuild

Clean-room decompilation, reverse engineering, and byte-identical from-source reconstruction of the **FlashForge Adventurer 5M / 5M Pro** (Allwinner T113-S3 / R528 / `sun8iw20`) stock firmware and OS image — separated from the [ReForge OS](https://github.com/maci0/reforge) replacement OS repository.

> **Status Tracker (with Toolchains):** See [`docs/board-notes/full-firmware-rebuild-tracker.md`](docs/board-notes/full-firmware-rebuild-tracker.md) for the live ✅/🔄/❌/🚫 status table across every boot stage, kernel, partition, userspace package, and MCU image.

## Rebrew Projects

| Project | Target | Toolchain | Reconstruction Metrics | Status |
|---|---|---|---|---|
| [`lab/dsp-rebrew/`](lab/dsp-rebrew/README.md) | `dsp0.elf` (261,240 B) + `dsp0.part` (1 MiB) | Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) | **261,240/261,240 B (100%)**, 31/31 sections, 58/58 kernel C funcs, 12/12 checks | ✅ **100% byte-identical** |
| [`lab/optee-rebrew/`](lab/optee-rebrew/README.md) | `optee.bin` (300,248 B) + `standby.bin` (8,400 B) | Linaro GCC 5.3.1 (`arm-linux-gnueabi`, Thumb-2 / ARM) | **300,248/300,248 B (0-B delta)**, standby **100%**, **1,226/1,229 (99.76%)** `.ARM.exidx`, 54/54 vendor funcs clean | 🔄 **99.76% (Wave 7 active)** |
| [`lab/firmwareexe-rebrew/`](lab/firmwareexe-rebrew/README.md) | `firmwareExe` (9.95 MB, unstripped `.symtab`) | Linaro GCC 4.9.4 (`4.9-2017.01`) + Qt 4.8.6 (`eglibc 2.19`) | **0/23,751 funcs (0.00%)**, 440 `STT_FILE`, **100%** toolchain & ABI fingerprinted | 🚫 Excluded (scaffold ready) |

## Repository Layout

- `lab/` — Rebrew projects (`dsp-rebrew/`, `optee-rebrew/`, `firmwareexe-rebrew/`) and stock image/UI analysis helpers.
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
