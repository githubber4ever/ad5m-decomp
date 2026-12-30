# Allwinner T113 OP-TEE `sunxi_utils.ta`, `ldelf` weak-symbol helper, and core/MMU/config deltas

Source-only reconstructions for G02 OP-TEE (`optee.bin`, `300,248 B`, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`), compiled with pinned Linaro GCC 5.3.1 under `WARNS=3 -Werror`.

## Components

1. **`sunxi_utils.c`** (`core/pta/sunxi_utils.c`, UUID `475f147a-69c5-11ea-10b8-005056977883`, `PTA_DEFAULT_FLAGS`): `efuse_burn` (`0x41b16fa8`, 188 B exact), `sunxi_rpmb_key_burn` (`0x41b17064`, 36 B exact, Rebrew `RELOC`), `secure_object_down` (`0x41b17088`, 384 B, exact size/frame/flow/EMSG lines 93/130/137; register rotation only), `invoke_command` (`0x41b17208`, 100 B exact, Rebrew `RELOC`), `mobj_get_va` (`0x41b2dc3c`, 16 B exact). Calls `sunxi_efuse_write`, `tee_otp_get_hw_unique_key`, `sunxi_aes_decrypt_with_hardware_key`, `sunxi_keybox_{store,read}` from `vendor/optee/vendor-ce-sid/`.
2. **`0022-ldelf-weak-sym-helper.patch`** (`ldelf/ta_elf_rel.c`): `__sunxi_resolve_weak_sym`, `sunxi_resolve_weak_sym_helper`, `STB_WEAK` fallback matching assert/`err` lines (44, 71, 82, 105, 132, 144, 195, 208); 7/7 funcs (`1,808 B`) exact in `ldelf_data` (`0x34000..0x39000`).
3. **`0023-system-pta-secstor-workaround.patch`** (`core/pta/system.c`): `"Secure Storage TA"` `TEE_ERROR_GENERIC` workaround in `system_open_ta_binary`; `invoke_command` (`0x41b16778`, `2,096 B`) exact.
4. **`0024-trace-level-and-config.patch`** (`conf.mk`, `trace.h`): `CFG_TEE_CORE_LOG_LEVEL := 1` (matches core `.data` @ `0x49004` & `ldelf`; drops `dhex_dump` & `TRACE_SYSCALLS` 4-B table entries) while keeping `IMSG`/`DMSG`/`FMSG` unconditionally enabled for runtime `trace_set_level()`.
5. **`0025-mmu-drm-mobj-phys-map-order.patch`** (`core_mmu.{h,c}`, `core_mmu_v7.c`, `main.c`, `tee_mmu.c`, `mobj.c`): reverses 16 `register_phys_mem*` decls in `main.c` for stock `phys_mem_map` order (`SRAM_BASE`..`0x03040000+0x800`); adds `core_mmu_is_drm_va` (`0x41b2c280`, 32 B), `core_mmu_drm_va_to_pa` (`0x41b2c2a0`, 16 B), `core_mmu_map_drm_user` (`0x41b2c682`, 48 B, 32 MiB @ `0x02000000`, `0xc1e` L1); wires `tee_mmu_set_ctx` (`0x41b0e3a0`, 124 B) to `smc_get_drm_{addr,size}`; adds early return in `teecore_init_ta_ram` (`0x41b0e994`, 180 B) and `tee_mm_sec_ddr.entry` guard in `mobj_init` (`0x41b0f890`, 120 B); all exact.

## Additional cataloged deltas & build wiring

- **Line-shift diffs:** 17+ single-immediate `assert()`/`DMSG()` `__LINE__` shifts (`thread.c` +1/+7, `abort.c` +5, `core_mmu.c` +30/+34/+41, `tee_mmu.c` +1, `core_mmu_v7.c` +4/+6).
- **Custom syscalls SCN 71–74 (`TEE_SCN_MAX=74` in `arch_svc.c`, moving `tee_svc_handler` to L208):** `0x41b2e16c` (4 B → `0x41b13d3c`), `0x41b2e170` (4 B → keybox read `0x41b1409c`), `0x41b2e174` (20 B → efuse read `0x41b2d812`), `0x41b19648` (68 B → `sunxi_efuse_write` `0x41b14b1c`).
- **`syscall_cache_operation` (`0x41b100c0`):** falls back to `core_mmu_is_drm_va` (`0x41b2c280`) when `tee_mmu_check_access_rights` fails.
- **`generic_boot.c`:** places `generic_boot_resume_primary` (`0x41b0c038`, 84 B) right after `generic_boot_init_secondary` (`0x41b0bff4`, 68 B), matching stock rather than placing it in `resume_primary.S`.
- **Metadata:** `TEE_IMPL_VERSION=53fe17e2-dirty`, `SOURCE_DATE_EPOCH=1645174491` (`Fri Feb 18 08:54:51 UTC 2022`), `#6`.
- **Integration (`tools/build/build-stock-optee.sh`):** applies `0001`..`0041` (non-post-copy) from `vendor/optee/stock-patches/` (`patch --batch --forward --fuzz=0 -p1`), copies `vendor-ta-core/sunxi_utils.c` + `vendor-ce-sid/*.{c,h}`, then applies `post_copy_patches` (`0032`, `0034`, `0037`, `0039`, `0042`..`0046`).
