# Stock Linux 5.4.61 kernel: GNU build ID provenance and link-time reproduction

Target: AD5M / 5M Pro stock kernel (`Linux 5.4.61`, ARM32)
- Stock `NT_GNU_BUILD_ID`: `07002ca89d308edcf17b1bdca56d38bc46972263` (20 B at raw `Image` `0xacc154..0xacc167`)
- Stock raw `Image`: `12,970,156 B`, SHA-256 `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6`
- Stock `uImage`: `5,195,072 B`, SHA-256 `13c17296c9ed34cff1c355dc717ab76803410bd872a495bdefaca07cdaf89c79`

## 1. Summary

The rebuilt `Image` (12,970,156 B) matches stock byte-for-byte outside the 20-B `NT_GNU_BUILD_ID`:
1. **Link-time build ID (`KERNEL_BUILD_ID_MODE=link`, default):** `tools/build/build-bsp-kernel-stock.sh` passes `--build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263` via extracted top-level `Makefile` (`LDFLAGS_vmlinux += --build-id=0x...`), eliminating post-build binary patching (`patch-stock-kernel-build-id.py` remains only for legacy `patch` mode). `arch/arm/Makefile`, `arch/arm/boot/compressed/Makefile`, `sortextable`, and `KBUILD_LDFLAGS_MODULE` (`8821cu.ko`) stay untouched; direct `make Image`, `make zImage`, and `uImage` have 0 diffs.
2. **Natural SHA-1 (`KERNEL_BUILD_ID_MODE=natural`):** GNU `ld 2.25` hashes `138,771,303 B` of pre-sort `vmlinux`, of which `128,172,763 B` (92.36%) are stripped DWARF `.debug_*` sections absent from `Image`/`uImage`. Because patches `0001..0006` contain clean-room C compiled with `CONFIG_DEBUG_INFO=y`, natural SHA-1 requires the original NDA-gated `T113-Linux-Auto-v1.1` source or unstripped `vmlinux`.

## 2. Link-time `--build-id=0x...`: mechanism and verification

Passing `LDFLAGS_vmlinux=...` on the `make` CLI overrides both `arch/arm/Makefile:13` (`--no-undefined -X --pic-veneer`) and `arch/arm/boot/compressed/Makefile` (`-T arch/arm/boot/compressed/vmlinux.lds`), breaking `zImage` linking (`did you forget -T? / invalid data statement`). Instead, `link` mode edits top-level `Makefile:1008` in `$out/source-tree/Makefile`:

```diff
-LDFLAGS_vmlinux += --build-id
+LDFLAGS_vmlinux += --build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263
```

This preserves `arch/arm/Makefile`, decompressor `LDFLAGS_vmlinux`, `scripts/link-vmlinux.sh` + `sortextable` layout (0-B delta), `KBUILD_LDFLAGS_MODULE` (`8821cu.ko` keeps its natural SHA-1 build ID and byte-identity, SHA-256 `7c0a0367...`), and `.vmlinux.cmd` (stays up to date so `Image` is never regenerated).

| `KERNEL_BUILD_ID_MODE` | Linker flag (`vmlinux`) | Post-build patch | Result (`Image` / `uImage`) |
|---|---|---|---|
| `link` (default) | `--build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263` | None | Byte-identical (`902f44fe...` / `13c17296...`) |
| `natural` | `--build-id` (GNU `ld` SHA-1) | None | 0 payload diffs; differs only at `0xacc154..0xacc167` |
| `patch` (legacy) | `--build-id` (GNU `ld` SHA-1) | `patch-stock-kernel-build-id.py` (20 B) | Byte-identical (`902f44fe...` / `13c17296...`) |

**Verified link-mode outputs** (Linaro 5.3.1-2016.05 / `ld` 2.25.0 in `bwrap`, 0 diffs vs stock):
- `vmlinux` note @ `0x00984144`: `07002ca89d308edcf17b1bdca56d38bc46972263`
- `Image` (`make Image`): `12,970,156 B`, `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6`
- `zImage` (`make zImage`): `5,195,008 B`, `dd7fbccace45bbea6862597b86db12644480024ff6e276b93b6014123b9c5a34`
- `uImage` (`stock-kernel-wrappers.py pack`): `5,195,072 B`, `13c17296c9ed34cff1c355dc717ab76803410bd872a495bdefaca07cdaf89c79`

`tests/release/test_stock_kernel_build_id.py` verifies `bash -n`, env validation, and `--build-id=0x...` vs natural `--build-id` via `calculate-stock-build-id.py` (identical size, only 20-B descriptor differs).

## 3. Contents of GNU `ld 2.25`'s 138,771,303-byte SHA-1 stream

`tools/build/calculate-stock-build-id.py` models BFD 2.25's pre-`sortextable` write-time checksum (verified across all 64 trials in `docs/board-notes/stock-kernel-input-trials.json` and control ELF `6ef4fefd...` → `a776534a8692e21511f8b66c56519f62013e9a44`). BFD hashes headers but skips contents of `.bss` (`187,152 B`), `.shstrtab` (`415 B`), `.symtab` (`2,296,928 B`), `.strtab` (`1,514,183 B`).

| Category | Bytes | Share | Checkable in `Image`? | Status vs stock |
|---|---:|---:|:---:|---|
| ELF headers (`Ehdr` 52 + 9 `Phdr` 288 + 39 `Shdr` 1,560; `e_phoff`/`e_shoff`/`sh_offset` zeroed) | 1,900 | 0.0014% | No | Unverified for original ELF (stripped by `objcopy -O binary`) |
| Loaded sections (24 allocated `PROGBITS`/note sections: `.head.text`, `.text`, `.rodata`, `.modinfo`, `__ksymtab*`, `__param`, `__modver`, `__ex_table`, `.ARM.unwind_*`, `.notes`, `.vectors`, `.stubs`, `.init.*`, `.exit.text`, `.data..percpu`, `.data`, `__bug_table`) | 10,596,544 | 7.6360% | Yes | 0 diffs (outside 36-B zeroed GNU note & 1-B `sortextable` flag @ `0xb2a174`) |
| Non-loaded metadata (`.comment` 45 B + `.ARM.attributes` 51 B) | 96 | 0.00007% | No | Compatible; not directly observed in stock `vmlinux` |
| Stripped DWARF (8 `.debug_*` sections) | 128,172,763 | 92.3626% | No | Unrecoverable from delivered binary |
| **Total** | **138,771,303** | **100%** | **7.64%** | **0 diffs in all checkable bytes** |

**Stripped DWARF breakdown (`128,172,763 B`):** `.debug_info` `108,555,503 B` (1,836 CU DIE trees: funcs, inlines, locals, params, types, decl lines/cols), `.debug_line` `7,557,562 B` (dirs, `<stdarg.h>` include dir, 270,681 file entries w/ `mtime=0`, `length=0`), `.debug_loc` `4,446,836 B`, `.debug_abbrev` `2,609,530 B`, `.debug_str` `2,438,456 B`, `.debug_frame` `1,371,468 B`, `.debug_ranges` `1,120,352 B`, `.debug_aranges` `73,056 B`.

## 4. Audit of factory build inputs and trial matrices

| Input | Recovered value | Evidence |
|---|---|---|
| Kernel source (`__FILE__`) | `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel/linux-5.4` | 737 unique `/home/` paths in stock `Image` |
| Earlier checkout / `O=` | `/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/{kernel/linux-5.4,out/kernel/build}` | `DW_AT_comp_dir`/`include_directory` in `8821cu.ko` (`7c0a0367...`) & `xr829.ko` (`407b0013...`) |
| SDK target / Buildroot | `t113`/`evb1_auto`/`longan`; Buildroot `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/buildroot` | `ghzserg/FF` stock rootfs (`stock/usr/bin/mysqlbug`, `stock/lib/bash/Makefile.inc`, `stock/usr/lib/python3.7/config-3.7m-arm-linux-gnueabi/Makefile`, `stock/usr/lib/xml2Conf.sh`) |
| Toolchains | Userspace: Linaro GCC `7.3.1 20180425` (`/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/buildroot/host/bin/`); Kernel: Linaro GCC `5.3.1 20160412` + `ld 2.25` | `mysqlbug`, Linux banner, `8821cu.ko` `DW_AT_producer` |
| `.config` / metadata | SHA-256 `096f50196b283a2922639e777a4315a75f1a680c77eec61bb0400c95c0f68f6a` (`IKCONFIG.gz` 26,144 B); `KBUILD_BUILD_USER=root`, `KBUILD_BUILD_HOST=linux-virtual-machine`, `KBUILD_BUILD_VERSION=52`, `KBUILD_BUILD_TIMESTAMP="Wed Aug 23 15:33:33 CST 2023"`, `SOURCE_DATE_EPOCH=1692776013`, `uImage` `1692776025` | Banner & `uImage` header |
| Other factory binaries | 0 `/home/` paths in `boot0.bin`/`u-boot-backup.bin`/`optee.bin`; also audited `uImage`, `md5.ko`, `sha1_generic.ko`, `sunxi-ce.ko`, `gt9xxnew_ts.ko`, `xr819s.ko`, `vf-test.ko` (only `8821cu.ko` & `xr829.ko` keep `.mod.c` DWARF) | Audited |
| Public mirrors | `guanglun/longan-t113-linux-5.4@d51ad00c`, `iLotusK9/linux_kernel_aw_t113@349a0b9` (4 files), `open-cores/tina-t113-linux-5.4-new` | `guanglun` & `open-cores` omit `sunxi_can*`; `T113-Linux-Auto-v1.1` NDA-gated |

**Natural SHA-1 trials:**
1. **64-case matrix (`docs/board-notes/stock-kernel-input-trials.json`):** 2 `O=` dirs × 4 toolchain paths × 8 `sunxi_can` debug/asm profiles (`canonical`, `native-helper`, `{helper,both,caller,native-helper-caller}-g0`, `{generated,vendor-producer}-S`) → 64/64 matched `12,970,156 B` (0 payload diffs) and `calculate-stock-build-id.py`; 0/64 matched stock ID.
2. **Longan Buildroot layout trial (2026-12-12, `natural` mode):** `STOCK_OUT_DIR` (`O=`) `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/kernel/build`, `STOCK_TOOLCHAIN_DIR=/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/buildroot/host/opt/ext-toolchain` (43–44 of 1,880 `.o` files embed `<toolchain>/lib/gcc/arm-linux-gnueabi/5.3.1/include` via `<stdarg.h>`/`<stddef.h>`) → `12,970,156 B`, 0 diffs outside `0xacc154..0xacc167`, `Image` SHA-256 `55071a3c1abf74b70b4ba5b23b7b78e9c4e3cad80129a93eacd5c19f0d4960ae`, ID `f5108dc75c862bea4642a5cdeab87549a2f560c9` (`matches_stock_build_id: false`).

## 5. Unrecovered inputs that change DWARF & conclusion

Even with exact factory `O=` and toolchain paths, three unrecovered inputs still alter the 128-MB DWARF stream:
1. **Clean-room C in `vendor/kernels/stock-patches/0001..0006` (compiled with `-g`):** `0006` (`sunxi_can_asm.c`, 456 L: inferred funcs/locals/comments/lines), `0001` (`sunxi_can_asm.h`, 149 L), `0002` (`dev_fb.c`/`dev_disp.{c,h}`, 109-L `fb_free_bootlogo_buffer`), `0003` (`sunxi-gmac.c`, `spi-sunxi.c`, `#line 909`/`1394`; intermediate DWARF line entries and local names remain reconstructed), `0004` (`gt9xx.c`, `CFLAGS_gt9xx.o += -DDEBUG` in `gt9xxnew/Makefile`, `sunxi-mmc.c`), `0005` (`sun6i-dma.c`, `sun4i-ts.c`, `sunxi-iommu.c`, `fs/fuse/dir.c`, `disp_lcd.c`).
2. **Exact factory Linaro 5.3.1 kernel toolchain path** (`mysqlbug`/`Makefile.inc` establish userspace GCC 7.3.1 only).
3. **Stripped ELF metadata:** pre-`sortextable` `__ex_table` order, ELF headers (1,900 B), `.comment`/`.ARM.attributes` (96 B).

**Conclusion:** `KERNEL_BUILD_ID_MODE=link` reproduces byte-identical `Image` (`12,970,156 B`), `zImage` (`5,195,008 B`), and `uImage` (`5,195,072 B`) without post-build patching. Natural SHA-1 equality requires the original NDA-gated `T113-Linux-Auto-v1.1` + FlashForge source tree and exact factory Linaro 5.3.1 path, or the original unstripped `vmlinux`.
