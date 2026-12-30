# Standalone SRAM standby reconstruction

Current build (2026-10-28) emits the complete 8,400-B SRAM image (7,144 B funcs + 1,256 B params/data/literals), byte-identical to stock without normalization (SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`, 0 diffs). BSS spans 460 B (`0x220d0..0x2229c` exclusive: saved SP, 440-B `standby_dram_state[110]`, aux `0x2228c`, TWI `0x22290`); entry clear uses unsigned `BLS` through `0x2229c` inclusive (+1 B past BSS).

Applies to all sections:
- Compiler: pinned Linaro GCC 5.3.1, `-O2 -marm -march=armv7-a -mtune=cortex-a9 -ffreestanding -fno-builtin -fno-unwind-tables -ffunction-sections` (does not establish original compiler/C spelling).
- Every test below builds twice from copied sources (0 undefs, no imported target runtime) and runs in ARM QEMU against virtual MMIO banks (SIGSEGV word trap). No physical PMIC/TWI, DRAM retention, clock, CP15/WFI, or suspend/resume ran on hardware.
- Preserved stock quirks are for fidelity and must NOT be treated as corrected/hardware-safe drivers.
- [Division runtime](runtime/README.md): U-Boot `lib1funcs.S` (420 B) + `standby-div0.patch`. Earlier milestone sections below predate `standby_dram_state[110]`.

## Memory helpers (`memory.c`)

`standby_dram_master_enable` (`0x202a0` / carrier `0x42a0`, 36 B) and `standby_dram_master_disable` (`0x202c4` / `0x42c4`, 32 B) write DRAM master masks (`0x03102020`, `0x03102024`, `0x03102028`). `standby_dram_checksum` (`0x20ed4` / `0x4ed4`, 48 B) sums 32-bit words from param indices 33/34 (preserving wrap & partial-word truncation). Test ([proof](../../../docs/board-notes/stock-optee-standby-memory-proof.json)):

```sh
standby_cross="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
standby_out=$(mktemp -d)
"${standby_cross}gcc" -c -O2 -marm -march=armv7-a -mtune=cortex-a9 -ffreestanding -fno-builtin -fno-unwind-tables -ffunction-sections vendor/optee/standby-src/memory.c -o "$standby_out/memory.o"
python3 tests/release/test_stock_optee_standby_memory.py
```

## Counted-delay recovery (2026-10-28)

`spin.S` (exact): 40-B 17-pass loop @ `0x21b10` + 12-B countdown @ `0x21b38` (runs 1 sub even for 0). `delay.S`: 8-B `(count << 2) mod 2^32` @ `0x210a4` + 56-B chunked delay (40,000-iter/10-chunk + `rem*1000<<2`) @ `0x210ac` (3 relocs → `standby_delay_cycles`). `runtime/with-spin.lds` links 472 B exact @ carrier `0x5b10`. Test: `python3 tests/release/test_stock_optee_standby_delay.py` (counts 0..17, wrap, boundaries 10/11/20/21/25; [proof](../../../docs/board-notes/stock-optee-standby-delay-proof.json)).

## Descriptor selection recovery (2026-10-28)

`descriptor.S`: exact 88-B selector @ `0x21260` (carrier `0x5260`; inclusive bound `+8`, array `+12`). Bit 0 → entry 0; else lowest set bit ≤ bound → `base + idx*48`; else null (ARM shift semantics). Test: `python3 tests/release/test_stock_optee_standby_descriptor.py` (bounds 0..33, masks through 256; [proof](../../../docs/board-notes/stock-optee-standby-descriptor-proof.json)).

## PMIC register helpers and tables (2026-10-28)

- `pmic.c`: read (`0x212b8`, 20 B), write (`0x212cc`, 20 B), masked update (`0x212e0`, 120 B), exact outside 4 `standby_twi_transfer` (`0x21880`) branches. Quirk: compares `(old & mask)` vs **unmasked** request before skipping; writes byte-truncated `(old & ~mask) | (req & mask)`. QEMU: 327,680 cases (256×256×5) + error/skip.
- `pmic-data.c`: 16-B device record (addr 0), 16×48-B entries, 3 piecewise voltage tables (112 B) = 896 B @ carrier `0x5d08..0x5d77`, `0x5dc0..0x60cf` (exact outside 4 `R_ARM_ABS32` ptrs; inclusive count 16 allows bit 16 → one-past-end). Test: `python3 tests/release/test_stock_optee_standby_pmic.py` ([proof](../../../docs/board-notes/stock-optee-standby-pmic-proof.json)).

## Connected TWI engine (2026-10-28)

`twi.c` (`-fno-section-anchors`), `twi-transfer.S`, `twi.h`: 932 B @ `0x21754..0x21af7` (carrier `0x5754..0x5af7`): stop/poll (144 B asm), save/div/reset (80 B C), set div (24 B C), restore (52 B C), single-reg transfer (632 B asm), 20-B 5-controller table (`0x21d78`), 12-B BSS (`0x22290`). `twi.lds` matches outside 12 MOVW/MOVT (`0x000f0fff`). Quirks: only op `1` writes; ignores stop errors; copies final byte before rejecting status; status 8-bit while reg/rep-start write full word; init waits indefinitely for reset, restore does not. Test: `python3 tests/release/test_stock_optee_standby_twi.py` (5 controllers, 327,679-iter timeouts, PMIC callers; [proof](../../../docs/board-notes/stock-optee-standby-twi-proof.json)).

## Connected regulator and stack recovery (2026-10-28)

`regulator.{S,h}` (`0x21358..0x21753`, 1,020 B) + `stack.S` (`0x21af8..0x21b0f`: 12-B switch, 8-B restore, 4-B literal `0x20000+0x8000-16`). `pmic-twi-runtime.lds` links 2,696 B @ carrier `0x5260..0x5ce7` (all branches exact; 12 TWI MOVW/MOVT masked). Quirks: linear rounds up unclamped; piecewise rounds down; unmasked codes; default disable can write clear bit; explicit enable/disable compares full byte; invalid selection faults on null read. Test: `python3 tests/release/test_stock_optee_standby_regulator.py` (4,096 voltage + 4,096 enable, null-read SIGSEGV, stack switch; [proof](../../../docs/board-notes/stock-optee-standby-regulator-proof.json)).

## PMIC setup, grouped control and secure WFI (2026-10-28)

- `pmic-setup.c` (prep 108 B, reg-3 read 20 B, init 24 B) + `pmic-group.S` (132 B ARM asm for signed-byte loads/regalloc) + `power.S` (96-B secure-WFI @ `0x210e4`, exact; compared statically, never executed in QEMU). Quirks: prep writes `0xff` to `0x48..0x4a` ignoring status, then `0x1d` to `0x26` returning its status; group scans bits 0..15, matches full reg field, calls update even when empty; init stores full addr word, calls TWI init, always returns 0.
- `pmic-control-runtime.lds`: 3,076 B @ carrier `0x50e4..0x5ce7` (18 MOVW/MOVT masked: 6 for `0x21dc0` + 12 TWI). Test: `python3 tests/release/test_stock_optee_standby_pmic_setup.py` (1,048,576 grouped cases; [proof](../../../docs/board-notes/stock-optee-standby-pmic-setup-proof.json)).

## Clock sequence and complete initialized suffix (2026-10-28)

`clock.S` (`0x20f04..0x210a3`: select 96 B, entry 208 B, exit 112 B) + `clock-data.c` (84 B: 8 PLL regs, 6×8-B saved records, param-base) + 4-B BSS aux word. Quirks: select ORs `(mode<<31)|(mode<<30)|(mode<<29)` with low 29 bits; entry saves once on `flag==0`, sets `flag=1`, writes controls twice, keeps unused read; exit restores without clearing records. `clock-control-runtime.lds` links 4,556 B @ carrier `0x4f04..0x60cf` (3,556 B code + 1,000 B data; 26 MOVW/MOVT + 4 relative-exact ABS32; exposed preceding 444-B BSS offset). Test: `python3 tests/release/test_stock_optee_standby_clock.py` (16/42/24 MMIO ops; [proof](../../../docs/board-notes/stock-optee-standby-clock-proof.json)).

## Complete initialized image and DRAM reconstruction (2026-10-28)

Adds `entry.S`, `dram.S`, `parameters.c` (24-word `dram_v2.h` prefix + 36 extension slots = 240-B ABI), `dram-state.c` (saved SP + `standby_dram_state[110]` = 440 B: 106 snapshot words max `0x1a4`, placing `standby_clock_saved_aux` @ `0x2228c` and `standby_twi_state` @ `0x22290`), and `standby.lds` (`__bss_end` @ `0x2229c`).

```sh
tools/build/build-stock-optee-standby.sh build/standby-source-new
tools/build/build-stock-optee-standby.sh build/standby-source-check build/stock-optee-standby-recovery/standby.reference.bin
python3 tests/release/test_stock_optee_standby_full.py
```

Builder requires a fresh dir (default Linaro 5.3.1, overridable via `CROSS_COMPILE`; optional ref checked post-link, exits 1 on diff). Output: 8,400 B, SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca` (0 diffs). QEMU checks 4 virtual MMIO banks (132 snapshot ops / 106 words, 17 destructive writes, 3 ready polls, 83 lane restores, 4 common-config ops, 8 modulation modes, TPR5/6 policy) and 1-B/trailing-byte rejection ([proof](../../../docs/board-notes/stock-optee-standby-full-proof.json)). Entry/CP15/WFI, PLL-lock poll, and full DRAM resume are untested.

## Source-built carrier wrapper integration (2026-10-30)

Patch `0008-source-standby-wrapper.patch` embeds the 8,400-B image + 48-B ARM NOP tail + 7,936 zero B = 16 KiB (0 diffs). Historical checkpoint carrier: 283,112 B (241,732 shared-extent diffs; allocated sections match across builds). Test: `python3 tests/release/test_stock_optee_standby_wrapper.py` ([proof](../../../docs/board-notes/stock-optee-standby-wrapper-proof.json)).
