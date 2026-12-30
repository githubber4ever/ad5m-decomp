# Stock T113 OP-TEE reconstruction with Rebrew

Rebrew workspace for Allwinner T113 (`sun8iw20p1`) stock `optee.bin` (`300,248 B`, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`), wrapped at `0x41b00000` (`arch = "arm32-thumb"`). Catalogs 54 vendor functions across 10 TUs via thin `#include` wrappers in `src/optee/` (no code duplication): 49 in `vendor/optee/vendor-ce-sid/` (SID/efuse, CE/SS AES, keybox, hash, TA preprocess, SMC/DRM, CAN) and 5 in `vendor/optee/vendor-ta-core/sunxi_utils.c`. Dependencies (OP-TEE `3.7.0`, `libmpa`, `libtomcrypt`, `libutils`/`ldelf`, vendor services, `standby.bin`): [`DEPENDENCIES.md`](DEPENDENCIES.md).

## Reconstruction metrics

| Metric | Value | Notes |
|---|---|---|
| Whole-binary (`optee.bin`) | `300,248 / 300,248 B` (100%) | 0 diffs (`7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`) |
| Sections & `.ARM.exidx` | 7/7 sections, 1,229/1,229 funcs (100%) | `header`, `standby` (`8,400 B`), `.text` (`180,224 B`), `.rodata` (`73,968 B`), `.ARM.exidx` (`9,832 B`), `.ARM.extab`, `.data`: all 0 diffs |
| Source-only TOC1 (`sunxi-package*.bin`) | `1,343,488 / 1,343,488 B` (100%) | 0 diffs (`9345c28b…`, `8f6d7336…`) |
| Rebrew vendor catalog | 54 funcs (`7,268 B`, 10 TUs) | `rebrew test --all --no-promote`: 54/54 clean |
| Determinism & toolchain | Pass (0 warnings under `WARNS=3`, 2 clean builds without stock ref) | Linaro GCC 5.3.1 (`2016.05`, `arm-linux-gnueabi`, Thumb-2 carrier / ARM standby) |

## Setup & verification

From repo root (requires `rebrew >= 6.147.0` w/ `maci0/rebrew` PR #99, `pyelftools`, `cryptography`, `pycryptodome`):

```bash
# 1. Host tools & Rebrew
sudo apt-get update && sudo apt-get install -y python3 python3-pyelftools python3-cryptography python3-pycryptodome make patch curl tar xz-utils git
pipx install "git+https://github.com/maci0/rebrew.git" && rebrew --version

# 2. Linaro GCC 5.3.1 (2016.05) into vendor/toolchains/
mkdir -p vendor/toolchains
curl -fSL -o vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz \
  https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz
echo "77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4  vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz" | sha256sum -c -
tar -xf vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz -C vendor/toolchains/
sed -i "s|^host_path = .*|host_path = \"$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin\"|" lab/optee-rebrew/toolchains/linaro-arm-5.3.1.toml

# 3. Upstream optee_os 3.7.0 & full carrier build (generates build/optee-carrier/stage4-a/build/include/generated/conf.h for Rebrew; never flashes)
mkdir -p build/optee-carrier
curl -fSL -o build/optee-carrier/optee_os-3.7.0.tar.gz \
  https://codeload.github.com/OP-TEE/optee_os/tar.gz/a2fa5018cb595a9cd9ab62e82c7485ca57a62084
echo "1662d74cd682ebfe1d52b3ced8a61c2d490a12a011b9c4255a73bd6b460e1b58  build/optee-carrier/optee_os-3.7.0.tar.gz" | sha256sum -c -
OPTEE_STOCK_METADATA=1 ./tools/build/build-stock-optee.sh build/optee-carrier/optee_os-3.7.0.tar.gz build/optee-carrier/stage4-a

# 4. Wrap stock optee.bin into original/optee-rebrew/stock-optee.elf (verification only; NEVER commit; obtain from reforge-dsp-inputs, extract the boot partitions yourself from golden.img.gz, or https://github.com/maci0/ff5adm-fw-archive)
#    standby.bin (8,400 B) SHA-256: 4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca
echo "7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99  /path/to/optee.bin" | sha256sum -c -
python3 lab/optee-rebrew/wrap-stock-optee.py /path/to/optee.bin

# 5. Run Rebrew & 0-diff carrier check (omit --no-promote to update rebrew-functions.toml)
cd lab/optee-rebrew && export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status linaro-arm-5.3.1 --json && rebrew doctor --json && rebrew test --all --no-promote
OPTEE_STOCK_METADATA=1 ../../tools/build/build-stock-optee.sh ../../build/optee-carrier/optee_os-3.7.0.tar.gz ../../build/optee-carrier/stage4-verify /path/to/optee.bin
cmp -s ../../build/optee-carrier/stage4-verify/artifacts/optee.bin /path/to/optee.bin && echo "EXACT 0-DIFF MATCH"
```

Single-function inspection examples: `rebrew binary asm show 0x41b2d8c7 --size 20` (bit 0 = Thumb), `rebrew test src/optee/sunxi_can_drv.c --no-promote`, `rebrew diff src/optee/sunxi_utils.c`.
