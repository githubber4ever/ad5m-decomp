# Build and packing tools (`tools/build/`)

Deterministic, host-only build, packing, and verification scripts for all AD5M / 5M Pro stock firmware layers. End-to-end usage, toolchains, and pins: [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).

## Orchestrators
- `tools/build/build-stock-bootchain.sh`: L0/L1/p1/p2/p3 pipeline (`board-data` → `boot0` → primary/backup U-Boot → OP-TEE → TOC1s → `reserved-gpt.bin` → `boot-resource.part` → `SHA256SUMS`; supports `--dry-run`).
- `tools/build/build-stock-rootfs.sh`: L3 stock-ABI Buildroot pipeline (`generate-stock-splashes.py` → `select-stock-model.py` → `ad5m_stock_abi_defconfig` → `build-stock-ext4-parts.py`; supports `--dry-run`).
- `tools/build/build-stock-disk-image.py`: assembles & verifies (`--verify`) the `7,818,182,656`-B sparse eMMC image + Backup GPT.

## Layer scripts (`tools/build/`)
- **L0 (prefix & SPL):** `build-stock-boot0.sh` ([docs](build/README-stock-boot0.md), `49,152 B`, `--commit-label 5224261`), `pack-stock-boot0.py`, `build-stock-reserved-gpt.py` (36-MiB MBR/GPT/20-MiB mirror/`sdmmc_arg`/`boot0`/TOC1).
- **L1 (TOC1):** `build-stock-uboot.sh` (`--profile 2023-primary` / `2025-backup`, `966,656 B` each), `stock-uboot-image.py`, `build-stock-optee-standby.sh` (`standby.bin`, `8,400 B`), `build-stock-optee.sh` (`optee.bin`, `300,248 B`, embeds the standby image), `pack-stock-toc1.py` ([docs](build/README-stock-toc1.md), unencrypted 3-member `sunxi-package`: `u-boot`, `optee`, `dtb`, `1,343,488 B`).
- **L2 (kernel & p1–p4):** `build-bsp-kernel-stock.sh` (Linux 5.4.61 `Image`/`zImage`/`uImage` + `rtl8821cu.ko` in `bwrap`, link-time `--build-id`), `build-stock-board-data.py` (`sunxi.dtb`, `toc-padded.dtb`, `u-boot-control.dtb`, `p2`/`p3` `env.bin`/`env-redund.bin`), `build-stock-boot-resource.py` (`p1` FAT16, `35,264,512 B`, clean or `--stock-layout`), `generate-stock-splashes.py`, `build-stock-boot-img.py` / `unpack-android-bootimg.py` (`p4` Android v0, `36,044,800 B`), kernel helpers (`calculate-stock-build-id.py`, `compare-stock-{kernel,module}.py`, `patch-stock-kernel-build-id.py`, `stock-kernel-wrappers.py`).
- **L3 (p6/p7):** `select-stock-model.py` (`ad5m`/`ad5m-pro` overlay), `build-stock-ext4-parts.py` (rootless deterministic Linux-5.4-safe ext4 for `p6` `rootfs.ext4` / `p7` `udisk.ext4`), `env.sh`, `patches/` (`boot0`, U-Boot).

## ELF metadata & TU planning (`tools/cpp_elf_import.py`)

Standalone C++, Qt 4, and DWARF importer for unstripped ELFs (e.g. `firmwareExe`):
- `summary <elf>`: `STT_FILE` TUs, Itanium ABI classes/vtables, Qt 4 `QMetaObject`s, DWARF `.debug_info`.
- `tus <elf> [--rebrew-toml ...] [--emit-skeletons <dir>]`: groups funcs by `STT_FILE` (`$t`/`$a`/`$x` mapping symbols + DWARF `low_pc`), reports Rebrew coverage, scaffolds `.cpp` stubs.
- `classes <elf> [--class <regex>] [--emit-headers <dir>]`: parses `_ZTI*` RTTI, `_ZTV*` vtables, and demangled methods; scaffolds `.h` headers.
- `qt-meta <elf> [--class <regex>]`: decodes `*16staticMetaObjectE` superclass, signals, slots, properties, enums, classinfo.
- `dwarf <elf> [--emit-header <path>]`: extracts DWARF CUs, struct byte offsets, and function ranges into a C header.
- `consolidate <elf> [--rebrew-toml ...] [--src-dir ...] [--filter ...] [--emit-markdown <path>] [--json]`: read-only plan folding `ff_batch*`/`lib_batch*` TUs into original `STT_FILE`s (isolates `moc_*.cpp`, refuses mixed `-O0`/`-O2`, flags duplicate-VA/unbound funcs, emits `rebrew source rehome --dry-run` and `rebrew test <target> --no-promote` / `rebrew test --all --no-promote` commands; never moves code or edits TOML).
