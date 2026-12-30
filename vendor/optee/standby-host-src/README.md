# Secure-world standby caller helpers

Reconstructed ARM/Thumb units for the main OP-TEE secure OS (separate from `../standby-src/`). Run each test from the repo root as `python3 tests/release/<name>`. All tests run in userspace QEMU with modeled MMIO/privileged hooks (no hardware SMC, cache/MMU, reset, power, or suspend/resume ran). Unless noted, two clean builds match deployable binaries while earlier staged checkpoints failed whole-carrier equality.

## Host standby & resume units (`mmu.S`, `suspend.S`, `type.S`, `resume.S`, `reset-late.S`, `resume-primary.S`)

- **`mmu.S` (`0x41b2c966..0x41b2ca2b`, 198 B):** 5 Thumb helpers, 190/198 B match outside 2 `dcache_op_all` relocs (20-B upstream body exact). Caller preserves D-cache disable → SRAM → MMU enable → MMU disable order. Test: `test_stock_optee_host_mmu.py` (6 relocs, 6 delays; [proof](../../../docs/board-notes/stock-optee-host-mmu-proof.json)).
- **`suspend.S` (532 B):** 380/532 B match outside 38 relocs. Test: `test_stock_optee_host_suspend.py` (uses a test-only 16-KiB wrapper and ARM entry recorder, not the real SRAM image; 10 cases: both standby types, 0..4 PMU pairs, 240 param B, wrapper suffix, 12 diagnostics, call order; [proof](../../../docs/board-notes/stock-optee-host-suspend-proof.json)).
- **`type.S` (`0x41b11354`, 52 B):** 36/52 B match outside 4 relocs; flag bit 3 at `+4` selects type 2 (audio), else 1. Test: `test_stock_optee_host_type.py` (1,024 cases, linked into suspend tests; [proof](../../../docs/board-notes/stock-optee-host-type-proof.json)).
- **`resume.S` (`0x41b0c0fc` branch + `0x41b0c52c..0x41b0c5c7`, 156 B ARM):** 100/156 B match outside 14 relocs; `__get_core_pos` + 3 `cpu_mmu_enable*` (92 B) exact upstream; none of the three vendor setup calls is an empty stub. Link test with trap fixtures: `test_stock_optee_host_resume.py` ([proof](../../../docs/board-notes/stock-optee-host-resume-proof.json)).
- **MMU split (`0009`):** `TTBCR_N_VALUE=5` (128 MiB / 128 L1 / 512 B per thread; upstream 7) cuts init diffs 31→11 (6 relocs + panic line 253 vs 249); checkpoint carrier 283,112 B ([proof](../../../docs/board-notes/stock-optee-mmu-split-proof.json)).
- **Late reset & console (`0004`/`0010`):** `console_init` scans 6 UART clock bits (instruction shape differs from stock; `test_stock_optee_console.py`, 128 host cases); `reset-late.S` `plat_cpu_reset_late` (232 B, 196 match outside 9 relocs, unwind `0x80a8b0b0`; [proof](../../../docs/board-notes/stock-optee-late-reset-proof.json)).
- **`resume-primary.S` (`generic_boot_resume_primary`, 84 B):** 44 B match outside 10 relocs, unwind `0x8001a8b0`, two `bx lr` hooks; `0xb2000214` stores `a1`, returns resume vector, cleans/invalidates D-cache. Test: `test_stock_optee_resume_primary.py` (16 SIGILL-NSACR QEMU cases; [proof](../../../docs/board-notes/stock-optee-resume-primary-proof.json)).
- **Secondary boot / PSCI (`0011`):** `CFG_BOOT_SECONDARY_REQUEST=y`, `CFG_PSCI_ARM32=y` recovers 4 unchanged upstream C funcs (`generic_boot_core_{release,hpen}`, `smc_std_handler`, `tee_psci_handler`: 330 B, 238 match outside 23 relocs; spin-table dropped naturally; checkpoint 287,208 B; [proof](../../../docs/board-notes/stock-optee-secondary-boot-proof.json)).

## PSCI version and advertised feature responses

`psci-identification.c` (`0012`): strong `psci_version` (1.0) and `psci_features` (advertising only VERSION, SYSTEM_RESET, FEATURES, SYSTEM_SUSPEND), 42/42 B exact + unwinds under `-Os` with 0 relocs. Test: `test_stock_optee_psci_identification.py` (262,148 IDs; [proof](../../../docs/board-notes/stock-optee-psci-identification-proof.json); see [CPU-suspend handshake](#cpu-suspend-handshake)).

- **`system-suspend.c` (`0x41b11338`, 28 B):** 16 B match outside 3 relocs, unwind `0x80b108a9`, `sm_nsec_ctx.mon_lr` @ `0x7c`, 2-B `bx lr` pre-suspend hook. Test: `test_stock_optee_system_suspend.py` (10 composed cases w/ `suspend.S` + `type.S`; [proof](../../../docs/board-notes/stock-optee-system-suspend-proof.json)).
- **`cpu-control.S` (`0013`, 252 B):** `psci_cpu_on`, `psci_affinity_info`, outlined current-core query (172 B match outside 20 relocs, unwinds match, reuses 24-B upstream context setter). Preserves low-byte ID check, ignored affinity level, ARM shift edges, and affinity status clearing a control bit. `plat_init` maps `cpucfg_base` (`0x41b49d00`→`0x09010000`), `rtc_base` (`0x41b49d0c`→`0x07000400`). Test: `test_stock_optee_cpu_control.py` (1,024 + 6,288 + 1 cases; [proof](../../../docs/board-notes/stock-optee-cpu-control-proof.json)).
- **`system-reset.S` (`0014`, 32 B):** `psci_system_reset` (28 B match outside 1 `phys_to_virt_io` reloc, 12-B unwind); maps `0x07020800`, writes `0x203` @ `+0x10`, `0x0d140001` @ `+0x14`, WFI loop. Test: `test_stock_optee_system_reset.py` (4 cases; [proof](../../../docs/board-notes/stock-optee-system-reset-proof.json)).
- **`cpu-off.S` (`0015`, 60 B):** `psci_cpu_off` (36 B match outside 6 relocs, unwind `0x80028400`; accepts core 1 only, else −2; mask 7 + WFI); reuses `psci_armv7_cpu_off` (52 B, 3 relocs) and `psci_disable_smp` (20 B exact). Test: `test_stock_optee_cpu_off.py` (5 invalid + 4 terminal; [proof](../../../docs/board-notes/stock-optee-cpu-off-proof.json)).

## CPU-suspend handshake

`cpu-suspend.S` (`0016`): `psci_cpu_suspend` (204 B, 152 match outside 13 relocs, unwind `0x8003acb0`) + 14-B exact GIC-disable helper; reuses RTC/GIC maps. Test: `test_stock_optee_cpu_suspend.py` (10 invalid + 8 terminal cases across both cores & 4 affinity levels; [proof](../../../docs/board-notes/stock-optee-cpu-suspend-proof.json)). All 8 platform PSCI overrides have source (7 linked by `0016`; `system-suspend` wired in `0020`).

## ARISC wake configuration

Patch `0017` links `arisc-wakeup.S` + `standby-state.c` via OEM fast-call route and restores 4-thread config. `0x83000025`/`0x83000026` clear/set wake IRQs `< 1024`, or set/clear timeout when top 2 arg bits are set; `0x83000064` normalizes enable byte and stores 2 args; IRQ 35 selects audio standby via `type.S`. See [ARISC proof](../../../docs/board-notes/stock-optee-arisc-wakeup-proof.json).
