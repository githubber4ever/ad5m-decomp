# Byte-identical bring-up: remaining gaps

DSP status updated 2026-10-31; baseline `2e5c7dd`. **The complete captured machine image and original boot chain are not yet byte-for-byte reproducible from source.** For history/recipes, see [stock-bringup-rebuild.md](stock-bringup-rebuild.md); for offsets/hashes, see [stock-boot-artifacts.json](stock-boot-artifacts.json).

"Identical" means whole-file byte equality, including metadata and padding. Size equality, matching function shapes, valid checksums, or successful boot do not establish equality; source reconstruction, repeatability, stock equality, and hardware validation are separate claims.

Scope: G01–G05 early boot; G09 runtime source closure; G10 factory MCUs; G12 physical validation; G06/G07/G11 partitions, whole disk, and stock userspace (updated ReForge userspace is separate); G08 accepted kernel ELF/debug residual.

## Verified results that are not open binary gaps

| Component | Established result | Limit |
|---|---|---|
| `boot0` (primary & backup) | All 49,152 B match stock (`f9397c286a0faba8cf19d7583b8f508470ce5e2ea1e6c53621d77d9f9b66093e`) across 2 clean builds with opt-in `BOOT0_COMMIT_LABEL=5224261`. | Archive-only mode (`dcc60dce...`) remains default; `5224261` came from factory `boot0` and the original Git commit is unrecovered. |
| 2023 primary & 2025 backup U-Boot | Both 966,656-B builds match stock across 2 clean builds (`tools/build/build-stock-uboot.sh`): 2023 (`31aaa8a085b4985dafdad87d97637fcc1d35a300101295edfaf51c826ff53019`), Apr 2025 (`b31940650d2072b403cd109b4def5e435abf1326f8fd1292d67c83d0898ecfe3`). | None |
| Kernel, primary/backup TOC & U-Boot control DTBs | All 4 recovered DTS builds match stock, incl. `toc-backup.dts` (`9cc6dbe97217514628c34741d905224e75e28c0958745cc552cbe438fc7f1e04`). | LCD PWM7 (kernel/backup TOC) and PWM6 (primary TOC) are intentionally distinct. |
| OP-TEE SRAM standby & wrapper | All 8,400 standby B (`4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`) and 16,384 wrapper B (`0x4000..0x7fff`) match stock. | Main carrier is also byte-identical (300,248 B, 0 diffs; G02). |
| 36-MiB `reserved-gpt.bin` | All 37,748,736 B match stock (`e5ac1cabf2b26e2b942dc44eaa4cc34ebba589f0cc11ece2d70cf680c97dd868`) via `tools/build/build-stock-reserved-gpt.py`. | Embedded TOC1s are byte-identical from source-built parts (G05). |
| Kernel delivery `Image`/`zImage`/`uImage` | All 3 match stock after user-authorized 20-B raw `Image` build-ID patch. | Natural `Image.source` and `vmlinux` remain untouched; ELF/debug provenance open (G08). |
| Deployed flat RTL8821CU module | All 2,441,368 B match stock (`7c0a036726227752359556f8e109683d5ce836bb65ec64afd46bfb754d6afa69`), natural `srcversion`/build-ID. | Covers selected flat module only, not other rootfs module/firmware variants. |
| Both env partitions | Both 1-MiB files match stock (active flag, CRC, record order, padding). | Does not prove whole-disk placement alone. |
| Complete DSP0 ELF & `dsp0.part` | All 261,240 ELF B (`61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`) and 1,048,576 `dsp0.part` B (`3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`) match stock across 2 clean builds ([proof](../../lab/dsp-rebrew/README.md#complete-byte-identical-dsp0-elf)). | Hardware flashing separate (G12). |
| ReForge rootfs | Fresh source build + ARM QEMU integration pass (live Moonraker API, source-built Mainsail). | Updated distro, not stock equality; 1 fresh build (not two-build certified). |
| Optional Klipper 13 | 2 clean newlib/MCU closures reproduce all 12 packaged files; matching host package also builds. | Intentional v13 upgrade, not factory MCU; same source-built compilers reused. |

Integrated Buildroot kernel (GCC 15) and stock-identical kernel delivery (historical toolchain) have distinct provenance even though Buildroot's device DTB matches stock.

## G01: boot0 source label and derived checksum (CLOSED with explicit build-version input)

Closed for byte-identical packaging (49,152 B); original Git commit unrecovered. Two clean builds with opt-in `BOOT0_COMMIT_LABEL=5224261` / `--commit-label 5224261` (reference-free 4-arg mode in `tools/build/build-stock-boot0.sh`) yield SHA-256 `f9397c286a0faba8cf19d7583b8f508470ce5e2ea1e6c53621d77d9f9b66093e` (regenerated additive checksum `0x778af875`). Default archive-only mode yields `dcc60dce4700e9658f3f8c5d25ccdde1d5424b5cbeed16910ea1200779f45cc4`. Local Tina SDK lacked `brandy-2.0/spl/.git` and public mirrors stripped Allwinner's Gerrit history; `5224261` is an explicit factory build-version input ([recipe](../../tools/build/README-stock-boot0.md)).

## G02: OP-TEE runtime, layout and original build inputs (CLOSED)

Closed 2026-12-12 (`ae6640a3`): `optee.bin` is byte-identical to stock (300,248 B, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`, 0 diffs, 1,229/1,229 `.ARM.exidx`; [metrics](../../lab/optee-rebrew/README.md#reconstruction-metrics)). Vendor revision `53fe17e2-dirty`, its dirty changes, build number 6, and February 18, 2022 build inputs have not been recovered. Below records the pre-closure Stage 6 audit trail (QEMU cases use simulated register banks and test substitutes; privileged paths and physical suspend/reset/CPU-off were not executed):

- **Stage 6 carrier baseline (patches 0019–0032):** 300,248 B (0-B delta, 0 `WARNS=3` warnings, 2 equal clean builds; default SHA-256 `b5b422315b729792b889593af98609985a038339d8b9d116c04fa480e53fc92b`, `OPTEE_STOCK_METADATA=1` SHA-256 `31cf07dbae4f72ab78bf54baadc74ed8f1656addc7e7f2434e10eb932f41f566` reproducing banner `53fe17e2-dirty #6 Fri Feb 18 08:54:51 UTC 2022`; default recipe identifies as `3.7.0-reforge-reconstruction`). Exact `.rodata` (`0x41b34000`), `ldelf` (`0x348c4`), `.data` (`0x41b49000`, `0x4d8` B, 0 non-pointer word diffs), TA RSA key (`0x39c64` = `keys/default_ta.pem`), 1,217/1,229 default (1,219/1,229 with stock metadata) `.ARM.exidx`, first 240 funcs (`0x41b02000..0x41b108dc`) at exact VAs, `vendor-ce-sid/` 46/49 exact (`sunxi_efuse.c` 13/13, `sunxi_ce.c` 9/9, `sunxi_can*.c` 9/9, `sunxi_hash.c` 3/3, `.data` 688/688 B), `sunxi_utils.c` 4/5 exact. Pre-closure residual was 4 near-exact pure-C funcs (`tee_shm_phys_to_virt` 19 diffs, `sunxi_ta_preprocess` 81 diffs, `secure_object_down` 94 hw diffs, `sunxi_keybox_store` 688/696 B) + 10 `.ARM.exidx` entries (`__tee_entry_fast` 724 vs 756 B + adjacent vendor entries). `-O2` was rejected (−579 matches / −67,018 B, 0 gained); `-Os` retained.
- **SRAM standby (CLOSED, byte-identical):** Offsets `0x4000..0x60cf` hold an 8,400-B image linked for SRAM `0x20000` (240-B param header + ARM entry `0x200f0`). [`build-stock-optee-standby.sh`](../../tools/build/build-stock-optee-standby.sh) reproduces all 8,400 B across 2 clean builds with no stock executable bytes used as build inputs (`4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`; `standby.elf` `cd994954b2d2af2851a5bddd5aff79932b29fe7c38c723741978c5cd5bc0716b`; [proof](stock-optee-standby-full-proof.json), [history](../../vendor/optee/standby-src/README.md)). Earlier 16-B BSS gap (444 vs 460 B) closed by Allwinner's `static unsigned int reg[110];` (440 B / `0x1b8`, bumped from D1 `reg[100]` in `cc-t113/lichee_brandy-2.0_opensbi` when `reg[100..105]` were added on `sun8iw20p1`; confirmed by DWARF `DW_AT_upper_bound: 109` in `sam-yangjj/tina-v821-v1.3-rtos` `libdram_standby.a`), plus inclusive BSS clear (`<= &__bss_end`) and 12-B `standby_twi.c` BSS (`TwiClkRegBak`, `TwiCtlRegBak`, `twi_reg`). Exact BSS map in `vendor/optee/standby-src/dram-state.{c,h}`: `0x220d0` saved SP, `0x220d4` DRAM state, `0x2228c` clock aux, `0x22290` TWI state, `0x2229c` `__bss_end`. `0008-source-standby-wrapper.patch` embeds standby + 7,984-B alignment tail (12 ARM NOPs to 256 B, then zeroes to 16 KiB at `0x4000..0x7fff`, 16,384/16,384 B match; [wrapper proof](stock-optee-standby-wrapper-proof.json)). ARM tests cover 4 virtual MMIO banks, clock/TWI/regulator, and division/stack helpers (entry, CP15/WFI, PLL lock, full DRAM resume untested).
- **Vendor services & PSCI overrides (reconstructed & QEMU-tested before final closure):**
  - Hash installer (172 B, 11 relocs, unwind match; [proof](stock-optee-hash-installer-proof.json)), SMC mapper (400 B, 12 relocs, unwind match; [proof](stock-optee-smc-proof.json)), hardware-ID policy (336 B, XOR data, `CANTUNWIND`, 15 QEMU cases; [proof](stock-optee-hardware-policy-proof.json)).
  - Host cache/MMU helpers (5 funcs, 198 B, 190 non-reloc B + 2 `dcache_op_all` relocs, 20-B entry, 6 QEMU cases; preserves D-cache disable → SRAM → MMU enable → MMU disable; [proof](stock-optee-host-mmu-proof.json)).
  - Suspend caller (532 B, 380 non-reloc B, 38 relocs, 10 QEMU cases; [proof](stock-optee-host-suspend-proof.json)) and standby-type reader (52 B, 36 non-reloc B, 4 relocs, 1,024 flag combos proving bit 3 selects audio standby, resume vector to `0x41b0c52c`; [proof](stock-optee-host-type-proof.json)).
  - ARM resume vector + 156-B reset routine (100 non-reloc B, 14 relocs, 4 upstream helpers 92 B; [proof](stock-optee-host-resume-proof.json)); `TTBCR_N_VALUE=5` restores 128-MiB TTBR0 split and 512-B user L1 tables (`core_init_mmu_regs` diffs 31→11, 6 relocs + panic line 253 vs 249; [proof](stock-optee-mmu-split-proof.json)).
  - `plat_cpu_reset_late` (232 B, 196 non-reloc B, 9 relocs, compact unwind) + `console_init` (128 host cases; [proof](stock-optee-late-reset-proof.json)); `generic_boot_resume_primary` (84 B, 44 non-reloc B, 10 relocs, 16 QEMU cases, two 2-B return hooks, op `0xb2000214` supplies saved entry; [proof](stock-optee-resume-primary-proof.json)).
  - Secondary-boot/PSCI upstream recovery: 4 funcs (330 B, 238 non-reloc B, 23 relocs, 13 PSCI bindings; spin-table eliminated naturally; [proof](stock-optee-secondary-boot-proof.json)).
  - PSCI overrides (all 8 bodies recovered): version/features (42 B exact, PSCI 1.0 + 4 IDs: VERSION, SYSTEM_RESET, FEATURES, SYSTEM_SUSPEND; 262,148 QEMU IDs; [proof](stock-optee-psci-identification-proof.json)); `psci_system_suspend` (28 B, 16 non-reloc B, 3 relocs, 10 composed QEMU cases updating saved resume fields + `mon_lr`; [proof](stock-optee-system-suspend-proof.json)); CPU-on + affinity-info + current-core (252 B, 172 non-reloc B, 20 relocs, 1,024 CPU-on + 6,288 affinity + 1 assert QEMU cases, `cpucfg_base=0x09010000`, `rtc_base=0x07000400`, patch 0013 + 24-B context setter; [proof](stock-optee-cpu-control-proof.json)); watchdog reset (32 B, 28 non-reloc B, 1 reloc, `0x07020800`, 4 QEMU cases; [proof](stock-optee-system-reset-proof.json)); CPU-off (60 B, 36 non-reloc B, 6 relocs + upstream cache-shutdown 52 B / SMP-disable 20 B, 9 QEMU cases; [proof](stock-optee-cpu-off-proof.json)); CPU-suspend (204 B, 152 non-reloc B, 13 relocs + 14-B GIC-disable exact, 18 QEMU cases; [proof](stock-optee-cpu-suspend-proof.json)).
  - OEM ARISC wake handler (200 B, 180 non-reloc B, 5 relocs, 16-B init, 1,024-IRQ bitmap incl. IRQ 35 audio standby, 4 threads restored; [proof](stock-optee-arisc-wakeup-proof.json)); generic copy `0xb2000213` uses `phys_to_virt_io` (28 non-reloc B, 4 relocs; no direct ARM B/BL callers in verified kernel text, indirect callers and other images remain unchecked; [proof](stock-optee-config-producer-proof.json)).
- **Core correspondence & memory bounds (pre-closure):** Pre-installer baseline mapped 913 funcs (125,412 B, 2,541 constraints). 17 sections (2,860 B) differed by 1 MOV/MOVW immediate byte (`tee_mmu_map_param` 557 vs 558, `copy_in_params` 51 vs 52; [proof](stock-optee-core-immediates-proof.json)). Target audit ([proof](stock-optee-core-targets-proof.json)) checked 135 targets (55 callees + 50 strings match), rejecting lookalike `core_mmu_get_entry` at `0x41b0d630` (setter) and finding true getter at `0x41b0d700` (+41 assert-line shift: 1363 vs 1322). `core_pbuf_is` restored 512-KiB core RAM, `tee_mm_sec_ddr.lo/hi`, and shared-memory bounds (228 B, 164 non-reloc B, 16 relocs, 19,280 QEMU samples; [proof](stock-optee-memory-bounds-proof.json)). 16 physical-map records matched names/types/addrs/lengths; first 8,192 header B matched outside 3 link-derived pubkey offset words; 12 platform/helper bodies (1,528 B) matched outside relocs. Recipe: [vendor/optee/stock-patches/README.md](../../vendor/optee/stock-patches/README.md).

## G03: DSP0 firmware and 1-MiB `dsp0.part` partition (CLOSED)

Closed. Both the 261,240-B DSP0 ELF (loaded by U-Boot from `p5`) and 1,048,576-B `dsp0.part` reproduce byte-identically from source:
- **Complete ELF:** 261,240 B, SHA-256 `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`, version `sun8iw20_fpga_v0.5.0-37-gfb1fe0d`, from `pdscomp/oc-freertos-dsp-xt@91148809209fa0d5eb4591273fd08233cf9cc48f` + `cohort-candidate.config` + [`stock-dsp.patch`](../../lab/dsp-rebrew/stock-dsp.patch) via Rebrew + XCC 14.04 (`reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0`), `xt-strip`, and `freertos/pack/dsp_pack.c`.
- **Complete `dsp0.part`:** 1,048,576 B, SHA-256 `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`. The 392 non-zero tail bytes (`0x3fc78..0x3fe00`) copy `dsp0.elf[0x2fc78:0x2fe00]` (unzeroed 64-KiB flash-writer buffer flushed to 512-B sector boundary `0x3fe00`), then zeroes to 1 MiB. Two clean builds (second reference-free) match; 12 controls reject 1-byte flips and truncation ([recipe](../../lab/dsp-rebrew/README.md#complete-byte-identical-dsp0-elf), [proof](../../lab/dsp-rebrew/dsp-proof.json)).
- **Retained kernel milestone:** FreeRTOS C core + `heap_4` (58 funcs, 10,305 init B, 263,152 BSS B) independently verified ([recipe](../../lab/dsp-rebrew/README.md#complete-kernel-c-component), [layout](../../lab/dsp-rebrew/kernel-layout.json), [proof](../../lab/dsp-rebrew/kernel-proof.json), [version](../../lab/dsp-rebrew/freertos-version-proof.json)). Historical 257,240-B external candidate: [static comparison](stock-dsp-static-comparison-proof.json). Hardware test under G12.

## G04: 2025 backup U-Boot and backup TOC DTB (CLOSED)

Closed. Both reproduce byte-identically from source:
- **2025 backup U-Boot (`2018.05-g2a24076-dirty`, 2025-04-18):** `tools/build/build-stock-uboot.sh` + `tools/build/patches/stock-uboot-2025-backup.patch` reproduces 966,656 B across 2 clean builds, SHA-256 `b31940650d2072b403cd109b4def5e435abf1326f8fd1292d67c83d0898ecfe3` (2023 primary stays `31aaa8a0...`).
- **Backup TOC DTB:** `br-external/board/ad5m/stock/toc-backup.dts` (PWM7, padded to 59,392 B), SHA-256 `9cc6dbe97217514628c34741d905224e75e28c0958745cc552cbe438fc7f1e04`.

## G05: complete primary/backup TOC packaging (CLOSED)

Closed 2026-12-12 (`ae6640a3`) once OP-TEE (G02) closed. [`pack-stock-toc1.py`](../../tools/build/pack-stock-toc1.py) reproduces both 1,343,488-B containers byte-for-byte from source-built U-Boot, DTBs, and `optee.bin` ([recipe](../../tools/build/README-stock-toc1.md)):
- Primary: `9345c28b17c90b994e7688bf611ca275b5be230ce6e9a0e9e74b8c7983f1bc07`
- Golden backup: `8f6d733683e8e3bba479584983002be88fca56de01b08b4ddc8f0d84a9664849`

## G06: boot-resource FAT filesystem and inactive Android carrier

`tools/build/build-stock-boot-resource.py` (`--stock-layout`, Allwinner `fsbuild` FAT16: `tot32=262144`, `vol_lab="Volumn"`, 2× 256-sector FATs, 4 sectors/cluster, 35,264,512 B) matches factory `boot-resource.part` with 0 diffs across BPB, FAT1/2, active root entries `0..22`, trailing entries, `wavefile/` & `bat/`, and all 26 active payloads (20,261,769 B) across 2 clean builds. All 1,175,863 differing bytes are unrecoverable runtime residuals: deleted root entry `[23]` (`\xe5OOT    BMP`, 20 B), `uImage` cluster 2883 slack (512 B), `lcd_compatible_index.txt` cluster 2911 slack (1,879 B of U-Boot DRAM heap/stack with `0x4486xxxx` pointers and `[mmc`/`sunxi-mmc0` logs), and 626 unallocated clusters (1,173,452 B of deleted BMP remnants). Inactive `p4` Android `boot.img` remains separate.

## G07: GPT, reserved areas and whole captured disk

`tools/build/build-stock-reserved-gpt.py` reproduces the full 36-MiB prefix (`reserved-gpt.bin`, 37,748,736 B, SHA-256 `e5ac1cabf2b26e2b942dc44eaa4cc34ebba589f0cc11ece2d70cf680c97dd868`) across 2 clean builds: protective MBR, primary GPT (`reserved1=1`, computed CRC32s, 7 entries), `boot0` @ `0x2000`/`0x20000`, `sdmmc_arg` (`MMC_PRIV_INFO` 124 B @ LBA 24504, byte-sum `0x399c`), `sunxi-package` @ `0xc00000`/`0x1004000`, and 20-MiB `SUNXI_MMC_LOGICAL_OFFSET` MBR+GPT mirror @ `0x01400000`. Stock `p6` (`rootfs`) and `p7` (`UDISK`) ext4 snapshots (allocation, timestamps, journals, logs, user state) remain outside source-only whole-disk equality.

## G08: accepted kernel ELF/debug provenance residual

Natural raw `Image` differs only in 20 build-ID bytes (`0xacc154..0xacc167`; 0-B size delta). The user-authorized patch closes delivery `Image`/`zImage`/`uImage` after verifying whole-file SHA-256; `Image.source` and `vmlinux` stay untouched. Original unstripped ELF, debug sections, symbol/string tables, and build inputs remain unavailable; residual is accepted only for delivered kernel bring-up ([stock-bringup-rebuild.md](stock-bringup-rebuild.md)).

## G09: historical toolchain/runtime source closure

Historical Linaro compilers are pinned binary tools without source bootstraps.
- `boot0` runtime (closed 2026-10-28): `_udivsi3`, `_divsi3`, `_dvmd_lnx` (1,332 text B) compile from unmodified GNU ARM source ([README](../../vendor/runtime/gcc-7.2.0-arm/README.md), [proof](stock-boot0-runtime-proof.json)); compiler `libgcc.a` and opaque DRAM archive remain excluded.
- Link audit (2026-10-28, [proof](stock-runtime-link-audit.json)): 5/6 stages are target-runtime source-closed (`boot0`, `u-boot` [3 members from own `arch/arm/lib/lib.a`], `kernel`, `rtl8821cu`, `optee` core [193 own archive members, 0 `libgcc.a`] + `optee-standby`). Only `dsp0` links prebuilt Cadence XCC 14.04 target archives (`libc.a`, `libm.a`, `libxtutil.a`, `libhal.a`, `libgcc.a`, LSP crt/xtos) without `dsp0.map`. Git discovery in OP-TEE is bounded so parent repos cannot contaminate version strings.

## G10: factory MCU applications and retained IAP

Optional Klipper v13 does not reproduce factory firmware:

| Factory artifact | Size | SHA-256 |
|---|---:|---|
| `Mainboard-20230831.bin` | 38,812 | `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a` |
| `Eboard-20231012.hex` (OTA) | 94,590 | `c8621a4279770d1c13e0e32c17d608979536bc4eb3f4516443d15c13dd65bcac` |
| Decoded Eboard app | 33,608 | `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8` |

Both identify `?-20230317_182329-ubuntu20-virtual-machine` (GCC 9.2.1, binutils 2.34, 144 MHz, SP `0x20020000`, `stm32f103xe` label). Audit across 27 OTAs confirms Nationstech N32G455 (Cortex-M4F, FPU on, 144 MHz, `newlib-nano`, `-mfpu=fpv4-sp-d16 -mfloat-abi=softfp`, no `-flto`) in an unpublished N32G45x StdPeriph project reusing one 2023-03-17 `compile_time_request.c`, with proprietary Mainboard UART/DMA/float loadcell+TVOC spoofing code; Eboard app starts at `0x08010000` and the 64-KiB IAP (`0x08000000`) is absent from all 27 OTAs (`eboard_run` is a host launcher; `mcu.img` is a splash). Closing requires N32-aware source/toolchain recovery and SWD/vendor IAP capture. Never substitute v13 or infer identity from public Klipper host sources.

## G11: remaining deployed components and updated userspace scope

Not every module, firmware variant, or userspace asset in stock rootfs is audited. Flat `/lib/modules/8821cu.ko` equality does not generalize to `/lib/modules/5.4.61/8821cu.ko` without comparison; built-in kernel code (incl. MCU UART) is covered by raw `Image` equality. Updated ReForge services and v13 establish neither stock equality nor two-build rootfs reproducibility.

## G12: physical validation and end-to-end acceptance

No bootloader/env/flash write, physical printer boot, or MCU flash has run. QEMU does not validate T113 BROM, slot selection, SRAM suspend/resume, PMIC/DRAM timing, IRQ routing, real kmod loading, MCU UART, or calibration; matching zram vermagic/exports is static evidence only. Acceptance requires source-closed builds, strict hashes, exact containers/partitions, and recorded hardware bring-up/recovery testing (hardware success cannot waive byte mismatches; byte equality does not replace hardware testing).

## Evidence and maintenance

Committed entry points: [`build-stock-boot0.sh`](../../tools/build/build-stock-boot0.sh) + [`pack-stock-boot0.py`](../../tools/build/pack-stock-boot0.py) · [`build-stock-optee.sh`](../../tools/build/build-stock-optee.sh) + [`vendor/optee/stock-patches/README.md`](../../vendor/optee/stock-patches/README.md) · [`build-stock-uboot.sh`](../../tools/build/build-stock-uboot.sh) · [`build-bsp-kernel-stock.sh`](../../tools/build/build-bsp-kernel-stock.sh) + [`patch-stock-kernel-build-id.py`](../../tools/build/patch-stock-kernel-build-id.py) + [`build-stock-board-data.py`](../../tools/build/build-stock-board-data.py).

Local retained research state (not portable build inputs): `/tmp/reforge-boot0-source/closure-proof.json`, `build/stock-boot0-source-closure-check/manifest.json`, `/tmp/reforge-stock-optee/header-reconstruction/final-clean-proof.json`, `/tmp/reforge-optee-core-config/report.json`, `/tmp/reforge-stock-dsp/{reproduction-status.json,docker-host-network-probe-results.json}` (portable recipe/proof: [`lab/dsp-rebrew/`](../../lab/dsp-rebrew/README.md)), `/tmp/reforge-factory-mcu-audit/report.json`, `/tmp/reforge-rootfs-clean-proof/{build-report.json,integration.log,full-stack-smoke.log,device-dtb-report.json}`.

Close a gap only when stated evidence is produced; never promote `/tmp` experiments to verified recipes without sealing and rerunning.
