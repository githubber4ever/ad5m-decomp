# Stock kernel module packaging on the AD5M Pro

> Current status: flat `/lib/modules/8821cu.ko` reproduces byte-for-byte from pinned public source ([build audit](../board-notes/stock-bringup-rebuild.md)), superseding the historical "not feasible without NDA SDK" note in §8. Packaging and ELF facts below remain historical evidence; absence of vendor strings does not alone prove unmodified source history.

Date: 2026-06-04 · See also: [`../board-notes/README.md`](../board-notes/README.md) · [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4 · [`2026-06-04-bsp-kernel-rebuild-findings.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-bsp-kernel-rebuild-findings.md).

## Summary

- **Two paths:** `/lib/modules/5.4.61/` holds factory `make modules_install` + `depmod` output for `request_module()` hotplug (cameras, touch, crypto, alt Wi-Fi); flat `/lib/modules/8821cu.ko` is the OTA target explicitly `insmod`ed by `/opt/auto_run.sh` (no `uname -r`, no on-device `depmod`).
- **Bit-equivalent code/metadata:** Both `8821cu.ko` copies have identical `.text`/`.data`/`.rodata`/`.modinfo`/`__param`/`.symtab` (`v5.12.0-16-g5229e7f95.20210118_COEX20200730-5151`, `intree:Y`, `vermagic`). Flat copy is +36,200 B solely from bypassing `strip --strip-debug`.
- **Inert DWARF:** `.debug_*` covers only `8821cu.mod.c` (empty `debug_aranges`; `addr2line` returns `?` for all driver funcs because Realtek's Makefile strips `-g` on driver `.c` files). Costs 0 runtime RAM; rootfs has no `gdb`/`kgdb`/`addr2line`/`crash`.
- **Vanilla Realtek:** 0 FF strings/symbols; only Allwinner-Auto-SDK Kconfig/Makefile wiring + `MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver)` (for `vfs_getattr` under `CONFIG_LOAD_PHY_PARA_FROM_FILE=y`). Same `v5.12.0` lineage as `morrownr/8821cu-20210916`.
- **Never hotfixed:** `kernel-2.1.6.tar` payloads across `pro-3.1.3`, `5.0.3`, `5.1.2`, `5.1.4` have identical MD5s (only tar owner changed `larry/larry` → `wsl/wsl`).

## 1. Two-path rootfs layout (`Adventurer5M-factory.tar.xz`)

- Flat: `/lib/modules/8821cu.ko` (`2,441,368 B`, w/ `.debug_*`)
- Standard kbuild (`/lib/modules/5.4.61/`): `8821cu.ko` (`2,405,168 B`, stripped), `modules.{dep,alias,symbols,builtin}{,.bin}`, `modules.{devname,order,softdep}`, `Module.symvers`, `xr829.ko` (602 KB, w/ `.debug_*`), `xr829_wep.ko` (780 KB), `xr819s.ko` (546 KB), `xradio_btlpm.ko` (22 KB), camera sensors (`gc030a/0310/2385/5025_mipi`, `imx278/386{,_2lane}_mipi`, `ov2680_mipi`, `ov5640`, `ov8858_r2a_4lane`, `c2590_mipi`, `sp5409_mipi`, `nvp6158`), `gt9xxnew_ts.ko`, `md5.ko`, `sha1_generic.ko`, `sunxi-ce.ko`, `vf-test.ko` (all stripped except `xr829.ko`).

## 2. Byte-level diff of the two `8821cu.ko` copies

| Property | `/lib/modules/8821cu.ko` (flat) | `/lib/modules/5.4.61/8821cu.ko` (standard) |
|---|---|---|
| Size / ELF sections | 2,441,368 B / 48 | 2,405,168 B (−36,200 B) / 41 (−7 debug) |
| MD5 | `609e66d877c7bdb89e9bc826fea42c59` | `9eef6f1a1af4a9f6bea5488320350749` |
| Build-ID | `1b43ea87f9b4edd2fd9b48de9c8050a0013855ba` | `f7c284a28abb198174b3a16157d2c3ce0f10869c` |
| `.text` / `.data` / `.rodata` / `.modinfo` / `__param` | `0x11ec74` (1,174,132 B) / `0x375f0` / `0x191ac` / `0x23fa` / `0x974` | Identical |
| `.debug_{info,abbrev,aranges,line,str}` + `.rel.debug_*` | Present | Absent |

All modinfo fields (`version`, `srcversion`, `vermagic`, `license`, `author`, `intree:Y`, `staging:Y`, `import_ns` ×2) match; only debug sections and resulting build-ID differ.

## 3. OTA refresh and runtime loader

- `k-3.1.3/run.sh` copies `$WORK_DIR/$WIFI_DRIVER` (`MD5 609e66d877…`) directly to `/lib/modules/8821cu.ko` (no `uname -r`), leaving `/lib/modules/5.4.61/` untouched.
- `/opt/auto_run.sh` (launched at `rcS:50`, [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4) runs `insmod /lib/modules/8821cu.ko; sleep 2` directly rather than `modprobe`.

## 4. What the retained DWARF contains

| Field | Value |
|---|---|
| CUs / source | 1 CU: `drivers/staging/rtl8821cu/8821cu.mod.c` (`xr829.ko` likewise has 1 CU: `…/auto/kernel/xr829/xr829.mod.c`) |
| Producer | `GNU C89 5.3.1 20160412 -mlittle-endian -mabi=aapcs-linux -mfpu=vfp -marm -march=armv7-a -mfloat-abi=soft -mtune=cortex-a9 -mtls-dialect=gnu -g -Os -std=gnu90 ...` |
| `DW_AT_comp_dir` | `/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/out/kernel/build` |
| `debug_aranges` / `debug_line` | Empty (20-B header + 8-B zero terminator); only `int-ll64.h`, zero `.c` driver lines |

`arm-linux-gnueabi-addr2line -e 8821cu.ko -fp 0x00000008` returns `rtw_mp_cmd_hdl at rtw_cmd.c:?` (function and `.c` filename come from `.symtab`/`STT_FILE`, present in both copies; line is `?` for every driver function). The 36 KB describes only the modpost wrapper (`MODULE_INFO`, `MODULE_LICENSE`/`AUTHOR`/`DESCRIPTION`, `MODULE_ALIAS`, `__module_init`/`exit`, `__ksymtab`/`__kcrctab`, `.modinfo`).

## 5. SDK hint and why the flat copy is unstripped

`comp_dir` reveals `T113-Linux-Auto-v1.1` (where `Auto` = Allwinner's `evb1_auto` eMMC board template, not automotive; see [`stock-kernel-byte-identical-build.md`](stock-kernel-byte-identical-build.md) §9). That SDK adds `drivers/staging/rtl8821cu/` and `platform/framework/auto/kernel/xr829/` on top of the `iLotusK9`-class 5.4.61 base and is typically available only to commercial T113 licensees (FF presumably licensed it; unlike public DongshanPI/100ASK Tina4/5).

Kernel `.config` enables `CONFIG_DEBUG_INFO=y`, `CONFIG_DEBUG_KERNEL=y`, `CONFIG_KALLSYMS_ALL=y`, `CONFIG_MAGIC_SYSRQ=y`, `CONFIG_UNWINDER_ARM=y` (`KGDB`/`KDB` off). Realtek's Makefile strips `-g` from driver `.c` files, while `Makefile.modpost` compiles `.mod.c` with `-g`. `make modules_install` (`INSTALL_MOD_STRIP=1`) strips 23/25 modules in `5.4.61/`; flat `8821cu.ko` (copied pre-strip) and out-of-tree `xr829.ko` keep wrapper DWARF (`insmod` ignores non-`SHF_ALLOC` sections, so 0 runtime RAM cost).

## 6. Frozen OTA payload, in-tree status, and ReForge alignment

- **Why two paths:** flat path avoids `uname -r` and `depmod` (absent on rootfs) and matches `auto_run.sh`; `5.4.61/` serves `request_module()` hotplug via BusyBox `modprobe`.
- **Frozen kernel bundle:** `kernel-2.1.6.tar` across `pro-3.1.3`, `5.0.3`, `5.1.2`, `5.1.4` has identical MD5s (`8821cu.ko` `609e66d877…`, `uImage` `9f145b0b10…`, `sunxi.dtb` `c4aabbae50…`, `run.sh` `8eef8d43a0…`, `rcS` `a25c992521…`; no Wi-Fi files in `software`/`library`/`control`). Only tar owner/date changed (`larry/larry` 2023-08-01 → `wsl/wsl` 2025-09-28 in 5.0.3/5.1.2, repacked 2026-05-09 in 5.1.4). ReForge owns kernel/driver OTAs via [`ota.md`](https://github.com/maci0/reforge/blob/main/docs/ota.md).
- **"In-tree" correction:** `8821cu` is vendor-origin (never upstreamed), but built **in-tree** (`intree:Y` under `drivers/staging/rtl8821cu/` via `make modules`). Our public BSP snapshot lacked that directory (dropping `CONFIG_RTL8821CU=m` at `olddefconfig`), though stock `8821cu.ko` loads cleanly on rebuilt 5.4.61 (`vermagic` exact: `5.4.61 SMP preempt mod_unload ARMv7 p2v8`, GPL, 99.99% export match).
- **ReForge alignment:** `modules/{zram,f2fs}-bsp/` mirror this flat-path + explicit-`insmod` pattern (`/mod/modules/`: `S35zram` loads `zram.ko` + `zsmalloc.ko`; `packaging/live/flashforge_init.sh` loads `crc32_generic.ko` + `f2fs.ko`; `loop.ko` dropped with 2-partition USB layout), avoiding `depmod`/udev coupling.

## 7. Vanilla Realtek provenance (zero FF patches)

`8821cu.ko` (`v5.12.0-16-g5229e7f95.20210118_COEX20200730-5151`) matches the standard Realtek `v5.12.0` + COEX `20200730-5151` layout (`core/{,crypto/}`, `hal/{,rtl8821c/,btc/,efuse/}`, `os_dep/linux/`, `8821cu.mod.c`), the same upstream lineage as [`morrownr/8821cu-20210916`](https://github.com/morrownr/8821cu-20210916).

- **Strings/symbols audit:** 0 hits for `flash|adventurer|ff5m|forge|ad5m`, `^(ff_|fforge_|sunxi_rtl_|t113_|aw_)`, or `^(sunxi_can|sunxi_pwm_|sunxi_ir_)`; `download_flash_88xx`/`read_flash_88xx` are stock Realtek 88xx functions.
- **Three differences (all Allwinner/upstream defaults, 0 FF patches):**
  1. `MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver)` ×2 (Allwinner Auto SDK integration for `vfs_getattr`, same Android-GKI backport handled in `modules/f2fs-bsp/build.sh`; ×2 from multiple `.o` files).
  2. `CONFIG_LOAD_PHY_PARA_FROM_FILE=y` (vanilla Realtek default, triggers `filp_open`/`kernel_read` → `vfs_getattr`).
  3. `CONFIG_PLATFORM_AUTODETECT=y` (vanilla default; no T113 `CONFIG_PLATFORM_*` block).
- **Consequences:** Pure GPL Realtek + GPL Allwinner wiring (zero proprietary FF code); FF never maintained or hotfixed it (any Realtek fixes from 2021-01-18 onward are absent from the shipped binary); `morrownr/8821cu-20210916` is plug-compatible with 5 years of kernel API fixes.

## 8. Practical implications for ReForge

| Scenario | Action |
|---|---|
| Working Wi-Fi on stock 5.4.61 | Reuse stock `8821cu.ko` (`vermagic` matches; explicit `insmod`). |
| Functional source rebuild | Drop `morrownr/8821cu-20210916` into `drivers/net/wireless/rtl8821cu/` with Kconfig/Makefile (`CONFIG_RTL8821CU=m`). |
| Mainline Linux (Plan 5) | Use `CONFIG_RTW88_8821CU=m` (mainline 6.2+, solid 6.12+; station-mode-solid, AP/monitor weaker; see `../board-notes/README.md`). |
| Byte-identical stock `.ko` | Historical note: originally thought to require NDA `T113-Linux-Auto-v1.1`; **now achieved from pinned public source** ([`stock-bringup-rebuild.md`](../board-notes/stock-bringup-rebuild.md)). |

## Sources

- Internal: `Adventurer5M-factory.tar.xz`, `fw-analysis/pro-3.1.3.tgz` (`k-3.1.3/`), `stock-kernel-config-5.4.61.txt.gz`, `boot.md` §4, `2026-06-04-bsp-kernel-rebuild-findings.md`.
- External: Linux `scripts/Makefile.{modpost,modinst}` (`INSTALL_MOD_STRIP`), Realtek `v5.12.0-16-g5229e7f95`, [`morrownr/8821cu-20210916`](https://github.com/morrownr/8821cu-20210916).
- Inspection commands: `tar -tJf Adventurer5M-factory.tar.xz | grep lib/modules`, `arm-linux-gnueabi-readelf -SW <ko>`, `modinfo <ko>`, `arm-linux-gnueabi-readelf --debug-dump=info <ko> | grep -E "DW_AT_(producer|comp_dir|name)"`.
