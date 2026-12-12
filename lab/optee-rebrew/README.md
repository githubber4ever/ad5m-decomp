# Stock T113 OP-TEE reconstruction with Rebrew

This Rebrew project targets the Allwinner T113 (`sun8iw20p1`) stock OP-TEE binary
(`optee.bin`, 300,248 bytes, SHA-256
`7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`), wrapped at
its runtime load address `0x41b00000` as an ARM32 Thumb-2 ELF
(`arch = "arm32-thumb"`).

It catalogs 54 reconstructed vendor functions across 10 translation units:
- 49 functions from `vendor/optee/vendor-ce-sid/` (SID/efuse, CE/SS hardware
  AES, keybox, hash, TA preprocess, SMC/DRM, CAN driver and SMC handler)
- 5 functions from `vendor/optee/vendor-ta-core/sunxi_utils.c` (`sunxi_utils.ta`
  pseudo-TA)

Each file under `src/optee/` is a thin `#include` wrapper pointing directly at
the canonical source file under `../../vendor/optee/`, so function-level
verification always tests the tracked upstream sources without duplicating code.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Whole-binary byte match (`optee.bin`)** | **289,767 / 300,248 B (96.51%)** | Exact 300,248 B (0-B delta), **10,481** differing bytes (down from 166,266) |
| **100% byte-identical sections** | **5 / 7 sections (0 diffs)** | `header` (16,384 B), `standby` (16,384 B), `.ARM.exidx` (9,832 B), `.ARM.extab` (2,216 B), `.data` (1,240 B) |
| **`.ARM.exidx` functions matched** | **1,229 / 1,229 (100.00%)** | Both size-matched AND exact-VA matched (`0` differing bytes / 9,832 B) |
| **`.text` byte match** | **177,852 / 180,224 B (98.68%)** | 2,372 differing bytes |
| **`.rodata` byte match** | **65,859 / 73,968 B (89.04%)** | `ldelf` (20,480 B) & `ta_pub_key..libutils` (16,030 B) are **0 diffs** |
| **Rebrew cataloged vendor functions** | **54 functions (7,268 B, 10 TUs)** | `rebrew test --all --no-promote`: **54 / 54 clean** |
| **Dual-build determinism** | **Pass (`0` warnings under `WARNS=3`)** | Reference-free dual clean builds `cmp -s` exit 0 |
| **Toolchain** | **Linaro GCC 5.3.1 (`2016.05`)** | `arm-linux-gnueabi`, Thumb-2 carrier / ARM standby |

## Prerequisites

1. **Pinned toolchain:** Linaro GCC 5.3.1 (`2016.05`) `arm-linux-gnueabi-gcc`
   installed under
   `vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/`.
   The overlay profile in `toolchains/linaro-arm-5.3.1.toml` points to this
   toolchain; `base_cflags = "-fdebug-prefix-map=.=."` in `rebrew-project.toml`
   keeps Rebrew's path-remapping compatible with GCC 5.3.1 (which predates
   `-ffile-prefix-map` / `-fmacro-prefix-map`).
2. **Rebrew `>= 6.147.0`:** Required for `arch = "arm32-thumb"`, POSIX rooted
   `-I`, and `-isystem`/`-include` path rewriting.
3. **OP-TEE carrier headers:** Built under `build/optee-carrier/stage4-a/`
   (provides upstream `optee_os` 3.7.0 headers and generated
   `build/include/generated/conf.h`; see [Full carrier build](#full-carrier-build)).
4. **User-supplied `optee.bin`:** Never committed to this repository.

## 1. Wrap stock `optee.bin`

Wrap your local `optee.bin` into an untracked ELF32 ARM executable at
`../../build/optee-rebrew/stock-optee.elf` (`.text` @ `0x41b00000`):

```sh
cd lab/optee-rebrew
python3 wrap-stock-optee.py /path/to/optee.bin
```

## 2. Inspect and verify with Rebrew

From `lab/optee-rebrew/`:

```sh
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"

# Verify overlay toolchain and project health
rebrew toolchain status linaro-arm-5.3.1 --json
rebrew doctor --json

# Disassemble Thumb-2 function (bit 0 set selects Thumb mode; can_clk_control @ 0x41b2d8c6)
rebrew binary asm show 0x41b2d8c7 --size 20

# Compile and compare individual translation units (non-mutating with --no-promote)
rebrew test src/optee/sunxi_can_drv.c --no-promote
rebrew test src/optee/sunxi_utils.c --no-promote

# Batch verification across all 54 cataloged vendor functions
rebrew test --all --no-promote

# Instruction-level diff against stock optee.bin
rebrew diff src/optee/sunxi_utils.c
```

Omit `--no-promote` to record verified `EXACT`/`RELOC` status and digests back
into `rebrew-functions.toml`.

## Full carrier build

To build the complete OP-TEE carrier from the pinned upstream `optee_os` 3.7.0
tarball, `vendor/optee/stock-patches/`, and the vendor sources (never flashing):

```sh
tools/build/build-stock-optee.sh /path/to/optee_os-3.7.0.tar.gz build/optee-carrier/stage4-a [/path/to/optee.bin]
```
