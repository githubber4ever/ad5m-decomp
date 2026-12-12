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
| **Whole-binary byte match (`optee.bin`)** | **300,067 / 300,248 B (99.94%)** | Exact 300,248 B (0-B delta), only **181** differing bytes across 3 funcs (down from 166,266) |
| **100% byte-identical sections** | **5 / 7 sections (0 diffs)** | `header` (16,384 B), `standby` (16,384 B), `.ARM.exidx` (9,832 B), `.ARM.extab` (2,216 B), `.data` (1,240 B) |
| **`.ARM.exidx` functions matched** | **1,229 / 1,229 (100.00%)** | Both size-matched AND exact-VA matched (`0` differing bytes / 9,832 B) |
| **`.text` byte match** | **180,097 / 180,224 B (99.93%)** | Only **127** differing bytes left (`sunxi_keybox_store` 76, `secure_object_down` 28, `tee_shm_phys_to_virt` 23); `console_init` & all veneers **0 diffs** |
| **`.rodata` byte match** | **73,914 / 73,968 B (99.93%)** | Only **54 B** left (`sunxi_keybox_store` string order); `entry_std.o`, `ldelf`, `ta_pub_key..libutils`, `core_mmu.o`, `generic_boot.o`, `sunxi_utils.o`, & `scattered_arrays` are **0 diffs** |
| **Rebrew cataloged vendor functions** | **54 functions (7,268 B, 10 TUs)** | `rebrew test --all --no-promote`: **54 / 54 clean** |
| **Dual-build determinism** | **Pass (`0` warnings under `WARNS=3`)** | Reference-free dual clean builds `cmp -s` exit 0 (`0e4be6ce…`) |
| **Toolchain** | **Linaro GCC 5.3.1 (`2016.05`)** | `arm-linux-gnueabi`, Thumb-2 carrier / ARM standby |

## Setup Instructions

Follow these steps from the root of a fresh `ad5m-decomp` checkout:

### 1. Install `rebrew` (`>= 6.147.0`) & Build Prerequisites
Requires `arch = "arm32-thumb"`, POSIX rooted `-I`, and `-isystem`/`-include` path rewriting (merged in `maci0/rebrew` PR #99):

```bash
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0

# Host tools needed for OP-TEE carrier build & wrapping
sudo apt-get install -y python3-pyelftools python3-cryptography make git curl tar
```

### 2. Download & Unpack Linaro GCC 5.3.1 (`2016.05`)
```bash
mkdir -p build/toolchains
curl -fSL -o build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz \
  https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz
tar -xf build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz -C build/toolchains/

# Point toolchains/linaro-arm-5.3.1.toml host_path at your checkout:
TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/optee-rebrew/toolchains/linaro-arm-5.3.1.toml
```

### 3. Download Upstream `optee_os` 3.7.0 & Generate Carrier Headers
Rebrew compiles vendor TUs against the generated OP-TEE 3.7.0 headers (`build/optee-carrier/stage4-a/build/include/generated/conf.h`):

```bash
mkdir -p build/optee-carrier
curl -fSL -o build/optee-carrier/optee_os-3.7.0.tar.gz \
  https://github.com/OP-TEE/optee_os/archive/refs/tags/3.7.0.tar.gz

CROSS_COMPILE="$PWD/build/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-" \
  ./tools/build/build-stock-optee.sh build/optee-carrier/optee_os-3.7.0.tar.gz build/optee-carrier/stage4-a
```

### 4. Wrap Stock `optee.bin`
Supply your own extracted `optee.bin` (`300,248 B`, SHA-256 `7ccd7a54…`, never committed). Wrap it into an untracked ELF32 ARM executable at `build/optee-rebrew/stock-optee.elf` (`.text` @ `0x41b00000`):

```bash
cd lab/optee-rebrew
python3 wrap-stock-optee.py /path/to/optee.bin
```

### 5. Inspect and Verify with Rebrew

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
