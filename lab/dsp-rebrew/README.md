# Stock FreeRTOS DSP reconstruction with Rebrew

Targets the stock Xtensa `aw_axi_cfg0` ELF (`261,240 B`, all 31 sections, SHA-256 `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`) and 1-MiB `dsp0.part` (`1,048,576 B`, SHA-256 `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`). Both reproduce byte-identically from pristine [`pdscomp/oc-freertos-dsp-xt`](https://github.com/pdscomp/oc-freertos-dsp-xt) + [`stock-dsp.patch`](stock-dsp.patch) + [`cohort-candidate.config`](cohort-candidate.config). Components (FreeRTOS v10.x, Allwinner `rtos-hal`, `newlib`/`libgloss`, Cadence HAL): [`DEPENDENCIES.md`](DEPENDENCIES.md).

## Reconstruction metrics

| Metric | Value | Notes |
|---|---|---|
| Whole-binary (`dsp0.elf`) | `261,240 / 261,240 B` (100%) | 0 diffs (`61ed4f19…`), ELF hdr, 12 phdrs, 31/31 sections + shdrs |
| Flash partition (`dsp0.part`) | `1,048,576 / 1,048,576 B` (100%) | 0 diffs (`3ce7c4ff…`, incl. 392-B tail) |
| Kernel C component proof | 58/58 funcs (100%) | `10,305 B` init, `263,152 B` BSS (`cca2466d…`) |
| Standalone Rebrew proofs | 2/2 verified | `fls` (`0x32020b10`, 95 B `EXACT`) + `main` (`0x3200bb60`, 28 B, 4 call relaxations; [`main-rebrew-proof.json`](main-rebrew-proof.json)) |
| Determinism / Toolchain | Pass (12/12 checks, Docker & `unshare`) | Cadence XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`, `-O3 -g3`, `reforge/xtensa-xcc`) |

## Setup

From repo root (requires Python 3.11+, `gcc` for `dsp_pack.c`, `rebrew >= 6.147.0`, and Docker or rootless `unshare` via `util-linux` + `maci0/rebrew` PR #86):

```bash
# 1. Host tools & Rebrew
sudo apt-get update && sudo apt-get install -y python3 python3-pip curl tar git gcc util-linux
pipx install "git+https://github.com/maci0/rebrew.git" && rebrew --version

# 2. Load XCC 14.04 image (ID sha256:3764bd12e1d4d26147146decdc18ef744486e3550b13e9bb9bc006e953faa0d9;
#    originally sha256:c398e497143e99013d9dd5e677cbc2f06e1ad446d74ab37eb9961c0fb5222165;
#    private repo: https://github.com/maci0/reforge-dsp-inputs/releases/tag/xtensa-xcc-14.04-aw_axi_cfg0;
#    can also be staged for --backend unshare)
mkdir -p build/toolchains
gh release download xtensa-xcc-14.04-aw_axi_cfg0 -R maci0/reforge-dsp-inputs -D build/toolchains
docker load -i build/toolchains/xtensa-xcc-14.04-aw_axi_cfg0.tar.gz   # toolchains/xtensa-xcc.toml needs no edits

# 3. Clone pinned FreeRTOS DSP source
git clone https://github.com/pdscomp/oc-freertos-dsp-xt.git build/oc-freertos-dsp-xt
git -C build/oc-freertos-dsp-xt checkout 91148809209fa0d5eb4591273fd08233cf9cc48f

# 4. Optional verification-only stock refs (NEVER committed or read during build; from private reforge-dsp-inputs, golden.img.gz p5 [ELF is its leading 261,240 bytes], or https://github.com/maci0/ff5adm-fw-archive)
mkdir -p original/dsp-rebrew build/stock-dsp-rebuild
cp /path/to/dsp0.elf  original/dsp-rebrew/stock.elf
cp /path/to/dsp0.part build/stock-dsp-rebuild/dsp0.part
echo "61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1  original/dsp-rebrew/stock.elf" | sha256sum -c -
echo "3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1  build/stock-dsp-rebuild/dsp0.part" | sha256sum -c -

# 5. Verify overlay & standalone function proofs
(cd lab/dsp-rebrew && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew toolchain status xtensa-xcc-14.04-aw_axi_cfg0 --json && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew doctor --json && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew test --all --no-promote)
```

Upstream Xtensa support merged in `maci0/rebrew` PRs #56 and #86 (13,338 tests / 40 skips; `docs/XTENSA.md`). Local investigation notes (`../../build/stock-dsp-rebuild/`): `stock.i64`, `ida.log`, `ida-stock.json`, `baseline-O2.elf`, `candidate-O3.elf`, `candidate-cohort.elf` (`.text` 87,232 vs 92,784; `.rodata` 23,912 vs 24,384; `.data` 16,680 vs 16,948; BSS 281,840 vs 281,832; stock includes `notifier.c` and `sunxi_dma_core.c`; `main` at `0x3200bb60` unconditionally starts sound card, UART console, scheduler). No firmware was flashed; hardware behavior remains unverified.

## Complete byte-identical DSP0 ELF

[`rebuild-dsp.py`](rebuild-dsp.py) stages an isolated copy of `oc-freertos-dsp-xt@91148809209fa0d5eb4591273fd08233cf9cc48f`, applies `stock-dsp.patch` + `cohort-candidate.config`, runs `xt-make` and `xt-strip` in XCC 14.04 via Rebrew `run_toolchain` (pass `--backend unshare` for rootless Linux user-namespace overlayfs; cache/tmp must be on a non-overlay filesystem), and packs with upstream `freertos/pack/dsp_pack.c`. Stock is never read during build:

```sh
uv run --script lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/dsp-full-a --reference original/dsp-rebrew/stock.elf --reference-part build/stock-dsp-rebuild/dsp0.part
uv run --script lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/dsp-full-b
uv run --script lab/dsp-rebrew/check-dsp-rebuild.py build/dsp-full-a build/dsp-full-b original/dsp-rebrew/stock.elf --reference-part build/stock-dsp-rebuild/dsp0.part
cmp build/dsp-full-b/dsp0.elf  original/dsp-rebrew/stock.elf
cmp build/dsp-full-b/dsp0.part build/stock-dsp-rebuild/dsp0.part
```

Two clean builds match stock byte-for-byte:
- `dsp0.elf`: `261,240 B`, SHA-256 `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`.
- `dsp0.part`: `1,048,576 B`, SHA-256 `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1` (392 non-zero tail bytes at `0x3fc78..0x3fe00` repeat `dsp0.elf[0x2fc78:0x2fe00]` from an unzeroed 64-KiB transfer buffer rounded to a 512-B sector, then zeroes to 1 MiB).
- 12 checks verify dual-build determinism and reject 1-B flips across `.oemhead.text`, `.rodata`, `.text`, `.data`, `.comment`, the 392-B tail, and truncation ([`dsp-proof.json`](dsp-proof.json)).

## Complete kernel C component

The retained FreeRTOS C core and `heap_4` (7 modules compiled; event groups and stream buffers retain nothing) reproduce byte-identically: 58 functions, `10,305 B` initialized data/code/literals, and `263,152 B` BSS placement/size (`kernel-component.bin` SHA-256 `cca2466dabfe9baad47f8aa090eceeda017f5e0339041db86833f693a8572a50`). `kernel-layout.json` pins all 25 source inputs, the candidate configuration, image, and external bindings (Xtensa port/hooks/CRT stay external here and are covered by the full rebuild above). Recipe pins Rebrew 6.156.0; tracked [`kernel-proof.json`](kernel-proof.json) and [`comparison.json`](comparison.json) record Rebrew 6.9.0.

```sh
DSP_SOURCE=build/oc-freertos-dsp-xt/freertos STOCK_DSP=original/dsp-rebrew/stock.elf
uv run --script lab/dsp-rebrew/rebuild-kernel.py "$DSP_SOURCE" build/dsp-kernel-a --reference "$STOCK_DSP"
uv run --script lab/dsp-rebrew/rebuild-kernel.py "$DSP_SOURCE" build/dsp-kernel-b
uv run --script lab/dsp-rebrew/check-kernel-rebuild.py "$DSP_SOURCE" build/dsp-kernel-a build/dsp-kernel-b "$STOCK_DSP"
cmp build/dsp-kernel-a/kernel-component.bin build/dsp-kernel-a/reference-component.bin
```

Each output dir must be new (`kernel.elf` has external anchors/gaps and its whole file is not the stock firmware; `kernel-component.bin` concatenates file-backed ranges; BSS is checked separately). Two pristine builds match; 9 checks reject 1-B flips in every range, wrong function length, and a +4-B shifted `sprintf` binding.

## Kernel version evidence

The 7 kernel files + `task.h` match upstream [FreeRTOS V10.2.0](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/233285746e7280e91239d64718ef52b32ee91f68/FreeRTOS/Source) after line-ending normalization (Xtensa port 1.7; the port README's 10.0.0 and 2.0 labels are not stock-version evidence). Stock retains no version string/symbols, and V10.2.0 vs V10.2.1 `tasks.c` produce identical allocated sections and relocations, so exact patch/vendor revision remains unidentifiable without an original manifest ([`freertos-version-proof.json`](freertos-version-proof.json)).
