# Stock AD5M Pro bring-up: source builds and byte-identity status

DSP status updated 2026-10-31; other checks retain their recorded dates. **The complete original boot chain is not yet byte-identically rebuilt.** No flash or device was written, no physical hardware boot/suspend/module load was tested, and reference bytes stay separate from build outputs (no prebuilt target code is imported). For the gap ledger, see [byte-identical-bringup-gaps.md](byte-identical-bringup-gaps.md); for hashes and offsets, see [stock-boot-artifacts.json](stock-boot-artifacts.json).

## Accepted kernel result and remaining bring-up target

On 2026-10-26 the user accepted the raw kernel's 20-byte metadata-only difference (both `Image`s are 12,970,156 B; only GNU build ID `0xacc154..0xacc167` differs) and authorized an explicit 20-byte delivery patch (`Image.source` and `vmlinux` remain untouched). Repacking that patched delivery `Image` reproduces `zImage` and `uImage` byte-identically without claiming ELF/debug recovery. Boot stages and board configs remain strict whole-file targets; updated userspace and optional Klipper 13 are verified separately.

## Reference identity and configured boot path

The reference is `tools/recovery/golden.img.gz` (compressed SHA-256 `c09dfbf7aa0e049d2ad179ccd7632b156667b5b0ae92ff2c914517963e21702e`), corroborated for primary `boot0`, primary TOC1, and env by Forge-X and AceOfBase dumps ([stock-boot-artifacts.json](stock-boot-artifacts.json)).
- Validated envs execute `run setargs_mmc boot_dsp0 boot_uImage` (loading `uImage` + `sunxi.dtb` from FAT `p1`, not `p4`). [running-unit-probe.txt](running-unit-probe.txt) shows `uboot_message=2018.05-g2a24076-dirty(04/18/2025-11:25:23)` (from `sunxi_bootargs.c`, matching golden backup TOC @ `0x1004000`, whereas AceOfBase backup matches 2023 primary). Without a UART trace confirming slot selection, the 2023 primary target must not be described as the build observed running in that probe.
- Three distinct DTBs: U-Boot control FDT (17,784 B), TOC external FDT (`lcd_pwm_ch6`, 55,093 B in 59,392 B slot), and FAT `p1` kernel FDT (`lcd_pwm_ch7`, 55,093 B; matches AceOfBase).

## Source-build status

| Stage | Original identity | Current result / missing input |
|---|---|---|
| boot0 / SPL | Two identical 48 KiB eGON copies at `0x2000` and `0x20000`; commit field `5224261`, DRAM driver `V0.32`, DDR3 at 792 MHz. | Two clean builds match all code, relocations, config, data, and packing bytes; only 11 bytes differ (7-byte commit label + 4-byte derived checksum). Archive mode emits an empty label; original commit `5224261` is unrecovered and not substituted by default, so whole-file comparison fails. |
| Primary U-Boot | 2018.05, 2023-08-25 17:05:54 +0800; Linaro GCC 7.2.1 20171011, binutils 2.28.2.20170706. Original revision unknown. | Byte-identical: 966,656 B, SHA-256 `31aaa8a085b4985dafdad87d97637fcc1d35a300101295edfaf51c826ff53019`, from pinned older source, recovered patch, and source-compiled control DTS. |
| OP-TEE secure world | Build `53fe17e2-dirty`, Linaro 5.3.1, build #6, 2022-02-18. | Sealed source-only recipe (upstream 3.7 + published SM3/SM4 + reconstructed T113 platform, standby/DRAM, vendor services) is byte-identical (300,248 B, 0 diffs; [metrics](../../lab/optee-rebrew/README.md#reconstruction-metrics)). |
| Kernel delivery | p1 `uImage` decompresses to raw `Image` (12,970,156 B, SHA-256 `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6`). | Whole-file identical after user-authorized 20-B metadata patch; untouched source output preserved separately. Full ELF/debug identity not claimed. |
| zImage / uImage | `zImage` `dd7fbccace45bbea6862597b86db12644480024ff6e276b93b6014123b9c5a34`; `uImage` `13c17296c9ed34cff1c355dc717ab76803410bd872a495bdefaca07cdaf89c79`. | Whole-file identical with source-built decompressor, gzip stream, and regenerated legacy header/CRCs after patching raw `Image` before compression. |
| Board DTBs / envs | Kernel, primary TOC, and U-Boot control DTBs; both 1-MiB env partitions. | Byte-identical from committed recovered DTS/text inputs and strict builder; no firmware image required. |
| DSP0 | Active `bootcmd` loads Xtensa ELF from `p5` (261,240 B, SHA-256 `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`, matching held SDK). | Kernel C component (58 funcs, 10,305 init B, 263,152 BSS B; XCC 14.04 + Rebrew 6.9.0, [recipe/proof](../../lab/dsp-rebrew/README.md#complete-kernel-c-component)), complete ELF, and 1-MiB `dsp0.part` are all byte-identical across two pristine builds ([G03](byte-identical-bringup-gaps.md#g03-dsp0-firmware-and-1-mib-dsp0part-partition-closed)); version `sun8iw20_fpga_v0.5.0-37-gfb1fe0d`. |
| Wi-Fi module | Deployed flat RTL8821CU module, 2,441,368 B. | Byte-identical: SHA-256 `7c0a036726227752359556f8e109683d5ce836bb65ec64afd46bfb754d6afa69`, natural source-version and build-id, no metadata overrides. |
| Optional zram / zsmalloc | Add-on modules for stock 5.4.61 ABI. | Compiled from pinned vendor BSP in package-private tree (+ static `swapon_prio`). GCC 15.3 build verified exact `vermagic` and kernel/peer exports. |
| Rootfs / services | ReForge Buildroot source packages. | Fresh build in `build/output-source-clean` (with source-built Node.js + locked npm Mainsail) passes ARM QEMU integration (live Moonraker API + Mainsail HTTP). |
| Factory MCUs / retained IAP | Mainboard and Eboard identify as `?-20230317_182329-ubuntu20-virtual-machine`, GCC 9.2.1, 144 MHz, STM32F103 with N32-like memory. | Original source/build identity unresolved (public v0.11 STM32 configs do not explain clock/RAM settings). Retained 64-KiB Eboard IAP is absent from application HEX; v13 repeatability does not establish factory equality. |
| Optional Klipper 13 MCUs | Matching host + MCU source pin. | Two independently rebuilt newlib/MCU closures produce identical libraries and all 12 packaged firmware files (incl. ELF). Intentional v13 upgrade, not factory equality. |

Held SDK: `/home/maci/Desktop/Projects/flashforge/lichee.zip` (`lichee/brandy-2.0`, `lichee/linux-5.4`; SHA-256 `6ed0f793436067c694bcec3538b24861b48f8d914c603f48aa5939c26f158197`). Bounded source inventory; missing original source may exist elsewhere.

## Fresh ReForge rootfs validation

Fresh source build in `build/output-source-clean` (default Klipper v0.11, source-built Node.js/Mainsail, zram/zsmalloc, static swap helper; 68 target + 61 host packages): compressed rootfs is 29,961,988 B, SHA-256 `07d39f171586cc2833a13a6b870789de9123cf7056eb385081e6f58cdf897bf5`. ARM QEMU smoke/integration passed (BusyBox, Python std/ext imports, Klipper import test, live Moonraker API with zero failed components, Mainsail HTTP), targeting this archive explicitly.

```sh
# Use a new output directory after changing the toolchain.
make -C vendor/buildroot BR2_EXTERNAL="$PWD/br-external" \
    O="$PWD/build/output-source-clean" reforge_defconfig
make -C vendor/buildroot BR2_EXTERNAL="$PWD/br-external" \
    O="$PWD/build/output-source-clean" -j"$(nproc)"
ROOTFS_TAR="$PWD/build/output-source-clean/images/rootfs.tar.xz" \
    tests/smoke/chroot_integration.sh
```

Device builds use the recovered stock DTS (`images/board.dtb`: 55,093 B, SHA-256 `27501dc48c5ad4c71e3a12742e3ef2a162d6a2d8285bbbac82488c7fade79e21`), selected via `local.mk` (loaded before Buildroot validates custom DTS); QEMU selects its placeholder separately. The DTB-only rebuild left rootfs archives, zImage, and target content unchanged. The Buildroot zImage uses GCC 15; stock-identical kernel delivery is built separately in `build/stock-kernel-delivery-verified/artifacts`.

## Incomplete boot-stage source builds

The boot0 [research recipe](../../tools/build/README-stock-boot0.md) and OP-TEE [research profile](../../vendor/optee/stock-patches/README.md) compile from pinned archives plus recovered C/asm; comparisons enforce whole-file identity and retain candidate + diff reports on failure (size equality never counts as pass).

Two clean boot0 builds (in-repo and out-of-repo) produce SHA-256 `dcc60dce4700e9658f3f8c5d25ccdde1d5424b5cbeed16910ea1200779f45cc4`. Every byte outside `0x0c..0x0f` (regenerated checksum) and `0x2f8..0x2fe` (empty archive label vs stock `5224261`) matches stock: an 11-byte diff, 0-byte size delta. The packer regenerates the stock 14,560-byte tail via the host tool's default-seed glibc PRNG before overlaying compiled code and checksum. One legacy chip-ID unit requires GCC 4.6.3 (rest uses GCC 7.2.1); git discovery is bounded to the build tree, and neither label nor checksum is patched by default.

OP-TEE research builds retain an honest reconstruction version label; before full carrier closure (see [Source-build status](#source-build-status) and G02), candidates stayed separate from byte-identical U-Boot/kernel outputs.

## Reproducible board configuration

The [recovered source configuration](../../br-external/board/ad5m/stock/README.md) compiles kernel DTB, primary-TOC DTB, U-Boot control DTB, and both redundant env partitions without a reference image, verifying all 6 outputs against fixed stock SHA-256 pins:

```sh
python3 tools/build/build-stock-board-data.py build/stock-board-data
```

Primary TOC DTS differs from kernel DTS only in LCD PWM6 vs PWM7; TOC allocation is zero-padded. Env encoding preserves variable order/whitespace, computes CRC32 over the 128-KiB slot, sets active flag `1`, and zero-pads to 1 MiB.

## Authorized kernel metadata patch and exact delivery wrappers

```sh
python3 tools/build/patch-stock-kernel-build-id.py Image.source Image.stock
```

The patcher enforces the 12,970,156-B profile and GNU note header, modifies only `0xacc154..0xacc167`, refuses to overwrite existing outputs, leaves input untouched, emits both IDs/hashes in JSON, and rejects input unless output SHA-256 equals stock `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6` (preventing masked code/data diffs; no natural build-ID equality claimed).

The full kernel recipe requires `STOCK_UIMAGE=/path/to/original/uImage` plus positional references. Clean run `build/stock-kernel-delivery-verified/` preserved `artifacts/Image.source` and `vmlinux`, wrote `kernel-build-id-patch.json`, and matched delivery `Image`, `zImage`, `uImage`, and `8821cu.ko` byte-identically (corroborated by an independent wrapper build). `comparison.json` checks delivery `Image`, `kernel-source-comparison.json` retains the 20-B source diff, and `wrapper-comparison.json` verifies `uImage` payload, CRCs, and metadata (`uImage` timestamp `1692776025`; source kernel `1692776013`).

## Original U-Boot comparison build

Requires local source, fresh output dir, and explicit compiler prefix; downloads nothing and extracts no bundled binary toolchain. Source ZIP is pinned to [`CamelShoko/longan-t113-u-boot-2018@fc662c13f3fde9d8bda1a2ad3fc53ff827f92576`](https://github.com/CamelShoko/longan-t113-u-boot-2018/tree/fc662c13f3fde9d8bda1a2ad3fc53ff827f92576) (SHA-256 `d4233e9c0f3695b5adf2ec8bb385b9f0f8e4b2e87748704a22367511ecd8b0ec`), matching both stock MMC/NAND revision markers unlike the newer held SDK. The builder applies recovered patches in an isolated temp tree, compiles recovered control DTS, regenerates length/additive-checksum fields, aligns with `0xff` to 16 KiB (rejecting overflow without truncation), recovers the 128-B generated challenge initializer as C data from reference (vendor Makefile otherwise reads `/dev/urandom`), and freezes the timestamp. Those inputs do not prove `sun8iw20p1_auto_defconfig` or this snapshot is FlashForge's exact original.

```sh
python3 tools/recovery/extract-stock-boot.py tools/recovery/golden.img.gz build/stock-boot-reference
curl -fL https://codeload.github.com/CamelShoko/longan-t113-u-boot-2018/zip/fc662c13f3fde9d8bda1a2ad3fc53ff827f92576 -o /tmp/stock-uboot-source.zip
tools/build/build-stock-uboot.sh /tmp/stock-uboot-source.zip \
    /path/to/linaro-7.2/bin/arm-linux-gnueabi- \
    build/stock-boot-reference/u-boot.bin build/stock-uboot
```

Outputs: ELF/BIN/DTB, logs, `inputs.json`, `comparison.json`. **Any byte mismatch exits nonzero.**

## Verified byte-identical primary U-Boot

Clean build `build/stock-uboot-identical/u-boot.bin` (and an independent candidate): 966,656 B, 0 diffs, SHA-256 `31aaa8a085b4985dafdad87d97637fcc1d35a300101295edfaf51c826ff53019`, passing `cmp` vs 2023 primary. Layout: 932,512 B source-built core + 17,784 B source-compiled control DTB + 16,360 B `0xff` alignment fill; packing modifies only checksum and two packed-length fields.

[tools/build/patches/stock-uboot-2023.patch](../../tools/build/patches/stock-uboot-2023.patch) (established via IDA Pro 9.4 decompilation and ARM disassembly) reconstructs boot logging, disabled USB-burn entry (retaining the dead body after early return preserves GCC `__func__` IDs and linker string order), UART/I2C header pins, HDMI PHY settings, MMC recovery arg, and LCD wait before `env_load`. `env_load` uses explicit GCC loop-optimization and register variables to match instructions. These prove complete artifact equality, not original source spelling, compiler flags, or Linaro toolchain bootstrap.

## Earlier generic-SDK comparisons

Two clean generic-SDK builds (using the SDK Linaro binary toolchain) produced SHA-256 `d6290d48f2c935b34d12ceebf2e28e5b7aed81fd5fcf71a874b4208ba082f3a0`: 873,000 mismatched shared-offset bytes (first at offset 12, header checksum) before final packing was reproduced.

## Initial generic-SDK size difference (2026-10-25 investigation)

The +195 B delta was net layout difference, not a 195-B code change:

| Region | Stock B | Candidate B | Delta |
|---|---:|---:|---:|
| Header | 1,600 | 1,600 | 0 |
| Executable text | 522,872 | 524,624 | +1,752 |
| `.rodata` + end alignment | 197,212 | 198,000 | +788 |
| ELF hash table | 24 | 24 | 0 |
| Pre-data alignment | 4 | 0 | −4 |
| Data, GOT, linker lists | 114,552 | 131,060 | +16,508 |
| ARM-relative relocations | 96,248 | 96,952 | +704 |
| Appended control DTB | 17,784 | 14,591 | −3,193 |
| Final `0xff` packing fill | 16,360 | 0 | −16,360 |
| **Total** | **966,656** | **966,851** | **+195** |

Pre-DTB was +19,748 B: stock relocs `0xcc2a8..0xe3aa0` (12,031 `R_ARM_RELATIVE`) vs candidate `0xd0d0c..0xe87c4` (12,119, +704 B); stock boundaries were recovered from the 32-pointer CPSR-name table, 24-B ELF hash, 16-B timer object, and consecutive reloc records.
- Disabling `CONFIG_LCD_SUPPORT_T050K589` removed 16,616 B (15,264-B JD9365 init table, 52-B panel desc, 4-B pointer, 720-B text, 324-B rodata, 256-B relocs, −4-B align).
- Also disabling `CONFIG_SUNXI_MEM_INFO` removed 1,492 B (280-B text, 260-B rodata, 4-B align, 800-B `g_memory_info`, 28-B cmd desc, 120-B relocs; absent in stock).
- Residual 1,640 B (+752 text, +204 rodata, −4 align, +360 data, +328 relocs / 41 entries): the +360 B data is six 60-B SPI-NAND descriptors (`DS35X2GBXXX`, `SCN00SA3W1AI8A`, `GD5F4GQ6UEY1G`, `FS35SQA001G`, `XT26G02CWSIG`, `XT26G04CWSIG`); `XT26G01C` `OperationOpt` changed `0x7`→`0x1` (quad→dual).
- Source revision markers differed: stock MMC `uboot2018:2021-09-07 19:43:00` vs held SDK `drivers/mmc/mmc_def.h` `uboot2018:2021-12-20 13:35:00`, plus USB/partition-update/SPI debug strings.
- Control DTB diff: stock has +1 node, +110 properties, +2,068 B struct, +1,125 B strings, phandle renumbering, and 3 display-pin mux values. Recovered control DTS compiles to all 17,784 stock bytes (SHA-256 `488d06dfbab38e7e6d06ec9354e2fdb4d8ceadfa89b082641c1d2073a37c6731`).
- Local diff artifacts: `build/stock-uboot-diff/{byte-differences.tsv.gz,layout-comparison.json,dtb-semantic.diff,dtb-comparison.json,string-diff.json}` (verified to reconstruct candidate when applied to stock).

## Size-zero source build

Corrected generic-SDK packing (`build/stock-uboot-size-zero/`, SHA-256 `92ccc0b70ae4dde5fc6b987e0e06c5147431f94acca2e7620418cee0d18ab6e2`, matching an independent build) emits 966,656 B (`size_delta: 0`): 934,152 B core + 17,784 B recovered control DTB + 14,720 B `0xff` fill, with regenerated checksum/lengths. Tests verify exact repacking, preserving larger cores, rejecting corrupt refs/DTBs, and refusing truncation. Because the unpadded core remained +1,640 B with 786,077 differing shared-offset bytes, the strict script still exited nonzero.

## Verified kernel source reconstruction

Clean build `build/stock-kernel-authentic-can-inputs/` produces a 12,970,156-B `Image` (0-B size delta vs stock `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6`): all 12,970,136 bytes outside the 20-B GNU build-ID (`0xacc154..0xacc167`), including the full compressed kallsyms table (72,471 identical symbol names/addresses/types), match stock. Earlier builds differed by 13,029 B then 39 B; original framebuffer inputs and Goodix preprocessing closed those naturally without overrides.

Read-only [compare-stock-kernel.py](../../tools/build/compare-stock-kernel.py) validates compressed tables, markers, token indexes, alignment, decoded records, and all bytes outside validated metadata, reporting `payload_equal` separately from `full_file_equal` (tested against code/data/symbol/metadata mutations).

Foundation: pinned [`guanglun/longan-t113-linux-5.4@d51ad00c047eccd5c88e807aedf56a5a25d9a155`](https://github.com/guanglun/longan-t113-linux-5.4/tree/d51ad00c047eccd5c88e807aedf56a5a25d9a155) + selected held-BSP CAN/I2C/PWM sources + [vendor/kernels/stock-patches](../../vendor/kernels/stock-patches) (established via IDA Pro ARM32, kallsyms, and object diffs):
- Display/FB: unchanged from `yangchaohong/AbFixedWings-kernel@d2f4699308d190ad9abc96a879368be296e8dc63`: `dev_fb.c` (`3ab64e3faf0ba3c599f300735aa7bcb9ab77477801cee4c7c4e3e409f6f77d34`), `dev_disp.h` (`67d71e7b9b6feed7227245eb8be6a74d1cb15bd684b76141b0a03de440908b43`), `dev_disp.c` (`afc5d09ddb4337b27d1cf5cc0817ec09f677ae8d1f31796ab2f0636f6749e600`, restoring compiled-out log placement and shadowed outer `int i = 0` that fixed 7 private-symbol UIDs).
- Goodix (`gt9xx.o`): inferred `CFLAGS_gt9xx.o += -DDEBUG` selects the macro branch of `include/linux/printk.h` instead of an unused `print_hex_dump_debug` inline (7 params + result + function = 9 entities), restoring all 10 stock UIDs while keeping all 15 allocated sections and 4,960 relocs identical.
- Original kernel debug ELF is absent from held archives (SDK `vmlinux` is a June 2025 GCC 6.4.1 build, not August 2023 GCC 5.3.1).
- CAN header: unchanged 149-line vendor file [`MYIR-ALLWINNER/myir-t1-kernel@2697a98867b8eb1d4059084a3aa3a357fc42a77f/drivers/net/can/sunxi_can_asm.h`](https://github.com/MYIR-ALLWINNER/myir-t1-kernel/blob/2697a98867b8eb1d4059084a3aa3a357fc42a77f/drivers/net/can/sunxi_can_asm.h) (`28dd938ae6ed015292b5f619b8cdc6c3a852d11ae1d412c57081737f28224d07`). That tree's assembly is an older 2,964-B version vs stock's 4,292 B; original helper C/debug inputs remain unknown. Rebuilt `Image` SHA-256: `f5d40c6d7b14206e8464fbf80d02b0606609309f6c398460af168550d9e8db39` (only the 20-B build-ID differs; Wi-Fi byte-identical).
- Because debug info is enabled and hashed into GNU build-ID before stripping (even renaming a C parameter changes build-ID with identical machine code), matching executable behavior does not recover discarded source/debug inputs.

### IDA 9.4 build-ID investigation

In the stock ARM32 IDA DB, `__start_notes` at `0xc0ad4144` (file `0xacc144`) holds a GNU note (`namesz=4`, `descsz=20`, `type=3`, owner `GNU`, descriptor `07002ca89d308edcf17b1bdca56d38bc46972263`) spanning `0xacc154..0xacc167`, with no direct references found (bounded by DB coverage).

Decompiling pinned Linaro `ld` (SHA-256 `aea26a4804c52ffbaa646b68254fc3136e355396eb755bf9389808caf198abc5`: `generate_build_id` `0x41f3a0`, `bfd_elf32_checksum_contents` `0x45a0e0`, `write_build_id` `0x421b20`/`0x4259a0`) confirmed the SHA-1 hashes normalized ELF headers and section contents including debug sections prior to stripping. The 160-bit digest cannot invert discarded debug inputs (local IDA evidence in `/tmp/reforge-ida-buildid/`).

Forward model in read-only [`calculate-stock-build-id.py`](../../tools/build/calculate-stock-build-id.py) (must run on pre-`sortextable`, pre-`objcopy` ELF; not `sha1sum Image`/`vmlinux`):
1. SHA-1 52-B LE ARM32 ELF header with `e_phoff`/`e_shoff` zeroed.
2. Append each 32-B program header unchanged in ELF order.
3. For each section in ELF order: append 40-B section header (`sh_offset` zeroed), then contents except `SHT_NOBITS`, `.symtab`, `.strtab`, `.shstrtab` (observed BFD buffer behavior; headers still hashed).
4. Zero the entire 36-B GNU note (header/owner/descriptor) inside its section while keeping the neighboring Linux note and all other bytes.
5. Write the 20-B SHA-1 digest into the GNU note descriptor.

```sh
python3 tools/build/calculate-stock-build-id.py PRE_SORT_ELF
python3 tests/release/test_stock_build_id.py
```

Independently reproduced pre-sort kernel ID `bed97c2650c095afe984b33260f005d8dc141eb9` and stock flat Wi-Fi module ID `1b43ea87f9b4edd2fd9b48de9c8050a0013855ba`; its test verifies linking with pinned tools and confirms nonallocated debug edits change the digest.

### Reproducibility audit and remaining historical inputs

Per [Reproducible Builds](https://reproducible-builds.org/docs/definition/) ([build-path](https://reproducible-builds.org/docs/build-path/), [kernel kbuild](https://docs.kernel.org/5.15/kbuild/reproducible-builds.html)), debug paths are build inputs and must match historical paths for stock equality. A second clean authentic-CAN build (`LC_ALL=C`, `TZ=UTC`, `BUILD_JOBS=16`; `build/stock-kernel-reproducibility-audit/reproducibility.json`) reproduced all 6 artifacts identically (`vmlinux`: 142,826,184 B, SHA-256 `0a934d3309fdd49793cb9649134c1dd54ba4a8ff9f41062b65251f12d7b53d0c`; same-host check).

Pre-sort relink audit (`/tmp/reforge-kernel-link-audit/model-report.json`) reproduced `bed97c2650c095afe984b33260f005d8dc141eb9` and showed final ELF differs from pre-sort ELF by 1 byte (`main_extable_sort_needed`, raw `0xb2a174`, `1`→`0`), confirming post-`sortextable` ELFs cannot test the link-time hash directly.

Audit also exposed 42 CUs embedding `/home/maci/` GCC include paths. Binding the compiler at inferred SDK path `out/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi` (recorded as inferred in `inputs.json`) removed all `/home/maci/` paths (`build/stock-kernel-sdk-toolchain-path/`: `Image` `48335d88a43ffcc14bd7d341bd2f98adeea4a73b2bc0527f9c61c8df2b2882c5`, ID `a776534a8692e21511f8b66c56519f62013e9a44`; still only 20-B ID diff; Wi-Fi identical). Repeat clean build `build/stock-kernel-toolchain-path-verified/` matched all 6 artifacts including `vmlinux` `edee648898df7b07717dc6ec1df3d95896564c097b79c246b87d92c55068fba6`. Four CAN debug/pipeline variants retested under this path (`/tmp/reforge-can-sdk-toolchain/report.json`, restoring `artifacts/kernel.config` first to avoid the later module config) preserved full payload without matching stock ID.

Needed to close natural build-ID: factory compiler dir, kernel output-dir spelling, and original `.buildconfig`/`.cmd`/logs/CAN asm/debug ELF references. Final natural acceptance requires whole raw `Image` SHA-256 `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6`.

Current `disp_lcd.c` is authenticated unchanged against [`turing-machines/linux@dc6e999b53b3994078cff097ca569a3143660185`](https://github.com/turing-machines/linux/blob/dc6e999b53b3994078cff097ca569a3143660185/drivers/video/fbdev/sunxi/disp2/disp/de/disp_lcd.c) (`5b8d11ea9a8419963a1006eb4dce15a9b825080456bbed73585ad7ada4d043f5`). `JasonYANG170/LubanCat` was rejected (adds absent `get_gamma_tbl` ABI member, drops reload helper).

### Tested path and source/debug candidates

On 2026-10-26, 64 validated combinations were tested ([stock-kernel-input-trials.json](stock-kernel-input-trials.json), scratch in `/tmp/reforge-compiler-path-axis/`):
- 2 output dirs (`out/kernel/build` under current `_s3` SDK and earlier checkout observed in stock module DWARF; `longan` platform-packaging paths rejected pre-build).
- 4 compiler dirs (`out/gcc-linaro-...`, `out/toolchain/gcc-linaro-...`, `out/external-toolchain/gcc-arm`, and earlier checkout's `out/gcc-linaro-...`).
- 8 CAN source/debug envelopes (normal C debug, caller/helper debug omissions, variable spellings from vendor asm, and 2 source-generated asm pipelines; one replaying vendor expanded args matched all 5,347 B / 85 lines of published asm prefix and retained 4,292 B exec / 104 B unwind without establishing original helper C).

Result: 0 whole-file matches (note: a chance 19-B vs 20-B SHA-1 diff is not proximity); all 64 Images are 12,970,156 B with identical payload outside the 20-B ID, independently checked and build-ID-verified (restoring kernel `.config` and regenerating thin archives per run). These results reject these particular combined reconstructions (not every possible historical path, source spelling, or debug configuration), and the tested paths are not confirmed factory kernel paths. Production defaults were unchanged.

### Field-by-field ELF header audit

```sh
python3 tools/build/calculate-stock-build-id.py PRE_SORT_ELF --headers
```

[stock-kernel-elf-headers.json](stock-kernel-elf-headers.json) records 1,900 hashed header bytes (52-B ELF + 9×32-B program + 39×40-B section headers). Across all 64 candidates, all ELF/program bytes and 466/476 decoded fields are invariant; only 10 vary:

| Fields | Identified cause |
|---|---|
| `sh_size` for `.debug_{line,info,abbrev,aranges,frame,ranges,loc,str}` | Debug contents, paths, and compilation pipeline. |
| `.symtab.sh_size`, `.symtab.sh_info` | Local ARM `$d` mapping symbols from debug sections (−1 debug-frame = −16 B symbol, −1 first-global index). |

Compiler-path deltas shift `.debug_line.sh_size` by 42× path-length delta; shortening output dir by 13 chars removes 728 B from `.debug_info` (56 inline dirs; asm helper adds 1) and 13 B from `.debug_str`. Physical `e_phoff`/`e_shoff`/`sh_offset` are zeroed in the hash (`p_offset` is not). Original stripped ELF headers/segments/permissions cannot be directly recovered from stock raw `Image`; matches are conditional section-layout constraints, and current fields must not be labeled directly verified original header bytes.

Headers alone do not determine the hash: generic vs vendor-replayed asm have identical hashed headers but differ by 1 `.debug_line` byte (`eb 00` vs `e4 00`, `DW_LNS_advance_line` 107 vs 100, shifting 1,046 line rows by 7 due to verbose compiler option comments) with identical machine code.

Expanded kallsyms + linker-script checks match all 43 derived address/size fields across 25 allocated sections, 2 composite section-ends, 2 vector/stub addresses, and 143 location markers (e.g. `.text` `0xc0100000` size `0x69be10`; `.notes` `0xc0ad4144` size `0x3c`; `.data` `0xc0c00000` size `0x60060` bounded by `__stop___verbose` = `__start___bug_table` = `0xc0c60060`; intentionally separating `__end_rodata`/`.rodata` end and `__bss_start`/`.bss` start where a 20-B alignment gap exists). Four string-section bounds derive from raw NUL-terminated stock strings (1,526 module-metadata records `0xc0a45280..0xc0a54efa` = `0xfc7b`; 9,093 export records `0xc0a6f758..0xc0a9ad5c` = `0x2b605`); `__exit` start is bounded by `_einittext` = `ikconfig_cleanup` = `0xc0b2795c`.

ABI corroboration: all 25 stock module ELFs match the 16-B ELF identity, ARM/EABI5 target, 306 common ARM attributes, and 7 nonlayout header fields for `.comment`/`.ARM.attributes`. Module `e_flags=0x05000000` must not replace kernel `0x05000202`: GNU ld 2.25 (verified in pinned binary + source) adds `EF_ARM_HASENTRY=0x2` and `EF_ARM_ABI_FLOAT_SOFT=0x200` for non-VFP executables. No inconsistent header field was found.

### Remaining hash-input verification

[stock-kernel-hash-input-verification.json](stock-kernel-hash-input-verification.json) audits the 138,771,303 bytes hashed by the pre-sort ELF:

| Input group | Hashed B | Verification boundary |
|---|---:|---|
| Normalized ELF/prog/sec headers | 1,900 | Generation reproduced; original tables absent. |
| Loaded section contents | 10,596,544 | Matches stock by load address except GNU descriptor + pre-sort flag; original pre-sort extable order unknown. |
| Debug sections | 128,172,763 | Stock module debug corroborates a subset; original kernel debug absent. |
| Compiler `.comment` | 45 | Reproduced from source inputs + linker merge rules; original kernel bytes absent. |
| `.ARM.attributes` | 51 | Reproduced from source inputs; stock modules corroborate common tags only. |

Key verification results:
- Linker merge check: byte-identical Wi-Fi module's 8,142-B relocatable `.comment` merges to 45 B in final ELF; Wi-Fi + `head.o` + `proc-v7.o` reproduce exact kernel `.comment` and `.ARM.attributes` (division/virtualization tags come from `proc-v7.o`). Across 1,841 kernel objects, 1,780 share one compiler comment and 61 have none (no foreign compiler/host paths).
- Module DWARF check: 2 debug-bearing stock modules encode 140 named records across 45 headers; comparing against 15 kernel CUs gives 3,878 conflict-free pairs (133 exact + 7 where current adds sizes missing from stock forward decls; checkout prefixes normalized read-only). This does not establish byte identity for original kernel DIE ordering, references, or complete debug data.
- DWARF metadata: all 270,681 current file entries (and 56 per stock module CU) have timestamp/length 0; all 1,350,776 line ops contain no dynamic files and no CU timestamps; 1,764 producer strings match stock modules exactly (others are asm/per-file Kbuild variants).
- Headers: all 72 program-header fields and 39 section-name offsets match input graph + linker policy (RWE stack from 61 legacy asm inputs lacking GNU-stack notes; writable `.rodata` from 37 `ro_after_init` sections).
- Pre-sort extable: current table is already sorted, but stock pre-sort order cannot be uniquely recovered from sorted raw `Image`.
- Bounded lookups on GitHub and `debuginfod.elfutils.org` found no match for stock ID. **Complete verification against the original link-time hash stream remains unachieved** without original unstripped ELF/debug/build artifacts.

| Area | Recovered original behavior |
|---|---|
| Framebuffer | Defer freeing boot FB until display startup + 30 ms; original uncached ION allocation and panel layout. |
| Display manager | Canonical 200-B private state, 7-entry ref history, older DMA-buffer aging/unmap (66/66 functions match). |
| CAN | Recovered C replacing differing generated asm: 13 helpers, 4,292 B exec, all unwind descriptors match; preserves volatile arithmetic, firmware calls, I/O, unassigned reset-map entries, and C diagnostics. |
| IR / GMAC / SPI | Old receiver globals/PM, MII reg dump, GMAC clock/reset, per-transfer SPI buffers, both stock polling fixes, original diagnostic locations. |
| Regulator / MMC / touch | Fixed 4-ms CPU-regulator delay, 30-MHz MMC default, original touch sampling thresholds, boot diagnostics. |
| Core / DMA / IOMMU / LCD | Zeroed FUSE alloc, DMA NULL guard, IOMMU resume clock enable, original DPHY clock lifetime; LCD pinned to `yangchaohong/AbFixedWings-kernel@d2f4699308d190ad9abc96a879368be296e8dc63`. |

MCU UARTs use built-in `sunxi-uart` (no missing MCU Linux module); `boot_code` is an IR global, not bootlogo. Whole-file comparison exposed shared-function and initialized-data diffs missed by missing-symbol-only checks.

Byte-identical flat RTL8821CU module (`/lib/modules/8821cu.ko`): 2,441,368 B, SHA-256 `7c0a036726227752359556f8e109683d5ce836bb65ec64afd46bfb754d6afa69` (all 4,448 functions, symbols, relocs, DWARF, metadata, natural `srcversion` `91923B9ABAF58831D5783DF`, and GNU build-ID verified by [compare-stock-module.py](../../tools/build/compare-stock-module.py), `full_file_equal=true`). Embedded controller firmware remains upstream C-array data.
- Source bodies ([rtl8821cu-sources.json](../../vendor/kernels/stock-patches/rtl8821cu-sources.json)): 13 older vendor bodies eliminate all `#line` directives (10 from pinned kernel RTL8821CS v5.12, 1 from Khadas March 2021 USB, 2 older vendor APIs; baseline USB TX kept). Three mixed CRLF files are kept untouched so natural `srcversion` matches.
- Inferred module Kconfig delta: enabling `CONFIG_TCP_MD5SIG` (plus moving the namespace import in `osdep_service.c` right after includes) naturally restores the final 6 compiler lock-key IDs without changing code/data/ABI/DWARF bytes; the builder verifies this single-option delta against `kernel.config` and records `module.config`.
- Linker model independently confirmed `srcversion` recovery naturally yields stock build-ID (binary equality proves reproduction, not unique historical lexical identity).

Kernel builds run with captured `.config` and Linaro 5.3.1 inside a private `bubblewrap` namespace binding both original source paths and inferred SDK output dir `hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/kernel/build` (removing caller paths from DWARF; two builds in distinct dirs match `vmlinux`, `Image`, and Wi-Fi byte-identically; Wi-Fi's earlier-checkout output path is directly in stock DWARF). The builder rejects existing outputs and prebuilt objects/archives/modules, verifies all source/ref hashes, and retains original SPI/IR cleanup quirks for fidelity.

### Current kernel and Wi-Fi reproduction command

```sh
curl -fL https://codeload.github.com/guanglun/longan-t113-linux-5.4/tar.gz/d51ad00c047eccd5c88e807aedf56a5a25d9a155 -o /tmp/stock-kernel-source.tar.gz
curl -fL https://codeload.github.com/rugameuser/8821cu-20210118/tar.gz/b6ad883ea547cbd5d144e6218cc122bb4de4ffc4 -o /tmp/stock-wifi-source.tar.gz
STOCK_UIMAGE=/path/to/original/uImage \
  tools/build/build-bsp-kernel-stock.sh /tmp/stock-kernel-source.tar.gz \
    /tmp/stock-wifi-source.tar.gz /path/to/original-Image.raw \
    /path/to/original-flat-8821cu.ko build/stock-kernel-reproduced
```

Host requires `bubblewrap`, Python + `pyelftools`, standard kernel build tools, and pinned Linaro 5.3.1 under `vendor/toolchains/`. The captured raw `Image` and flat module must have the reference hashes above. The similarly named `/lib/modules/5.4.61/8821cu.ko` is a different packaging variant, not this target.

## Earlier kernel comparison and limits

Historical cached build `build/bsp-kernel-rebuild-stock/artifacts/Image.ours-linaro` (`8fa9bb8ddc316b28fc83d107727ea11c25f64fd0fa85f349c8e464ad72831b18`, 12,970,284 B, +128 B, 5,915,891 diffs from `0xf968c`, Wi-Fi Kconfig stub) is superseded above. Remaining gaps are tracked in [byte-identical-bringup-gaps.md](byte-identical-bringup-gaps.md).
