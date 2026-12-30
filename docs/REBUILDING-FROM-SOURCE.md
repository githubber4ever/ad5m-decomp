# Rebuilding the official AD5M firmware from source

Walkthrough from a fresh `ad5m-decomp` checkout to a verified 7.8 GB (`7,818,182,656` B / `15,269,888` sectors) sparse eMMC image for the FlashForge Adventurer 5M / 5M Pro (Allwinner T113-S3 / R528 / `sun8iw20`), plus Rebrew lab verification.

> [!CAUTION]
> All build scripts are **host-only** and never write to flash or attached hardware. For flashing, UART/FEL/SWD pinouts, and unbrick playbooks, see [`docs/FLASHING-AND-RECOVERY.md`](FLASHING-AND-RECOVERY.md). On-hardware boot verification is tracked in [`docs/board-notes/full-firmware-rebuild-tracker.md`](board-notes/full-firmware-rebuild-tracker.md).

![7.8 GB eMMC and external N32G455 MCU firmware layout](assets/emmc-partition-map.svg)

---

## 1. Prerequisites and toolchains

### 1.1 Host OS packages (Ubuntu / Debian x86_64) & Rebrew (`>= 6.147.0`)

```bash
sudo apt-get update && sudo apt-get install -y \
  build-essential bc bison flex cpio curl file git patch rsync \
  tar bzip2 xz-utils unzip libssl-dev device-tree-compiler u-boot-tools \
  e2fsprogs bubblewrap python3 python3-pip python3-venv python3-pyelftools \
  python3-crypto pipx docker.io
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 1.2 Cross-compilation toolchains

Toolchains are **never committed**; stage them under gitignored `vendor/toolchains/` or `build/toolchains/`.

| Toolchain | Used by | Archive / Release | Verification | Staging path |
|---|---|---|---|---|
| Linaro GCC 4.6.3 (`2012.02`) | `boot0` chip-ID (`L0`) | [`gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2`](https://releases.linaro.org/archive/12.02/components/toolchain/binaries/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux.tar.bz2) | `gcc` SHA-256 `2a1337ee0a2b1151ec87a0ca974748c975c73342e68d598e5235c3fac3c5d9a8` (`build-stock-boot0.sh`) | `vendor/toolchains/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/` |
| Linaro GCC 4.9.4 (`4.9-2017.01`) | `lab/firmwareexe-rebrew/` (`L4`) | [`gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz`](https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz) | Tarball MD5 `7d409a976ac5bb68fe52b9c1dc503734` | `build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/` |
| Linaro GCC 5.3.1 (`5.3-2016.05`) | OP-TEE (`L1`), kernel + `8821cu.ko` (`L2`), stock-ABI rootfs (`L3`), `lab/optee-rebrew/` | [`gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz`](https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz) | Tarball SHA-256 `77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4` | `vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/` |
| Linaro GCC 7.2.1 (`7.2-2017.11`) | `boot0` (`L0`), 2023 & 2025 U-Boot (`L1`) | [`gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz`](https://releases.linaro.org/components/toolchain/binaries/7.2-2017.11/arm-linux-gnueabi/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi.tar.xz) | `gcc` SHA-256 `20280aed3a14ae280aa206c06aa888e1d9eac3c8023f493e529c9a66ffdcb0e0` (`build-stock-boot0.sh`) | `vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/` |
| GNU Arm Embedded `10.3-2021.10` | `lab/mcu-rebrew/` (`L4`, N32G455) | [`gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2`](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2) | Tarball SHA-256 `97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3` | `build/toolchains/gcc-arm-none-eabi-10.3-2021.10/` |
| Cadence XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`) | `p5` `dsp0` (`L2`), `lab/dsp-rebrew/` | [`maci0/reforge-dsp-inputs` `xtensa-xcc-14.04-aw_axi_cfg0`](https://github.com/maci0/reforge-dsp-inputs/releases/tag/xtensa-xcc-14.04-aw_axi_cfg0) | Docker `sha256:3764bd12e1d4d26147146decdc18ef744486e3550b13e9bb9bc006e953faa0d9` | Docker `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` |
| Keil MDK 5.29 ARMCC 5.06u6 (`build 750`, Wine) | `lab/eboard-iap-rebrew/` (`L4`, 64-KiB IAP) | [`MDK529.EXE`](https://armkeil.blob.core.windows.net/eval/MDK529.EXE) (`ad5m-decomp-deps`) | `ad5m-decomp-deps/SHA256SUMS` | `build/toolchains/armcc-5.06u6/` |

Run `make setup-toolchains` (covers the Linaro and GNU Arm toolchains) or fetch manually from the URLs above into `vendor/toolchains/` and `build/toolchains/`. ARMCC requires `wine` + `wine32:i386` and `build/toolchains/armcc-5.06u6/` (via `ad5m-decomp-deps/install.sh`). Load XCC via:

```bash
gh release download xtensa-xcc-14.04-aw_axi_cfg0 -R maci0/reforge-dsp-inputs -D build/toolchains
docker load -i build/toolchains/xtensa-xcc-14.04-aw_axi_cfg0.tar.gz
```

### 1.3 Pinned upstream source archives (SHA-256 verified by build scripts)

| Component | Upstream URL | Expected SHA-256 / Commit | Local path |
|---|---|---|---|
| `boot0` (`szemzoa/sun8iw20_spl`) | `https://codeload.github.com/szemzoa/sun8iw20_spl/tar.gz/aedc18e734ecc71262fb64f962f485a12e56981c` | `2cb993eb5218ec53c9f35f8aa2435cc9e3fbee5873203149b2159509e9ef775b` | `downloads/boot0-src.tar.gz` |
| U-Boot 2018.05 (`CamelShoko/longan-t113-u-boot-2018`) | `https://codeload.github.com/CamelShoko/longan-t113-u-boot-2018/zip/fc662c13f3fde9d8bda1a2ad3fc53ff827f92576` | `d4233e9c0f3695b5adf2ec8bb385b9f0f8e4b2e87748704a22367511ecd8b0ec` | `downloads/uboot-src.zip` |
| OP-TEE `3.7.0` (`OP-TEE/optee_os`) | `https://codeload.github.com/OP-TEE/optee_os/tar.gz/a2fa5018cb595a9cd9ab62e82c7485ca57a62084` | `1662d74cd682ebfe1d52b3ced8a61c2d490a12a011b9c4255a73bd6b460e1b58` | `downloads/optee-src.tar.gz` |
| BSP Linux 5.4.61 (`guanglun/longan-t113-linux-5.4`) | `https://codeload.github.com/guanglun/longan-t113-linux-5.4/tar.gz/d51ad00c047eccd5c88e807aedf56a5a25d9a155` | `2b85f5e3832c3ca2b6a00f179f7bccedeebdb6c6daf8ec087ac1dfeb22781b22` | `downloads/longan-t113-linux-5.4.tar.gz` |
| RTL8821CU (`rugameuser/8821cu-20210118`) | `https://codeload.github.com/rugameuser/8821cu-20210118/tar.gz/b6ad883ea547cbd5d144e6218cc122bb4de4ffc4` | `583ff0e2436d221a76a43680d5fcec03e2d3316cc3019d070f62af7cacd948d3` | `downloads/8821cu-20210118.tar.gz` |
| Tina BSP (`iLotusK9/linux_kernel_aw_t113`) | `https://github.com/iLotusK9/linux_kernel_aw_t113.git` | `349a0b9fe63a03ea21198d104e5e9e01e7c068a6` | `vendor/kernels/tina-bsp-kernel/` |
| FreeRTOS DSP0 (`pdscomp/oc-freertos-dsp-xt`) | `https://github.com/pdscomp/oc-freertos-dsp-xt.git` | Default branch | `build/oc-freertos-dsp-xt/` |
| Buildroot `2026.08.2` | `https://gitlab.com/buildroot.org/buildroot.git` (`2026.08.2`) | `cd8011d7c9965e1bcfc9c18d4272943f9c333b68` | `vendor/buildroot/` |

---

## 2. Optional verification inputs

Stock binaries are **never committed** and are not required to build L0/L1/p1–p7 from source: only for post-build `sha256sum`/`cmp` verification, `build-bsp-kernel-stock.sh` reference comparison, or Rebrew targets:
- [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive): official OTAs (`blobs/stock/Adventurer5MPro-5.2.0.tgz`, etc.) for stock `firmwareExe`, `Mainboard-20230831.bin`, `Eboard-20231012.hex`, `uImage`, `8821cu.ko`, and reference partitions.
- [`maci0/reforge-dsp-inputs`](https://github.com/maci0/reforge-dsp-inputs) (private): XCC 14.04 container (needed to compile `dsp0.elf`) and reference `dsp0.{elf,part}`.

---

## 3. Step-by-step build instructions (L0 to L4)

Run from the root of `ad5m-decomp`.

> [!TIP]
> `tools/build/build-stock-bootchain.sh --boot0-commit-label 5224261 --stock-layout -o build/stock-os/bootchain` (add `--dry-run` to preview) automates §3.1 and `p1`–`p3` of §3.2 in one command.

### 3.1 Layers 0 and 1: board data, `boot0`, U-Boot, OP-TEE, TOC1, and `reserved-gpt.bin`

```bash
export GCC72_PREFIX="$PWD/vendor/toolchains/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
export GCC46_PREFIX="$PWD/vendor/toolchains/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/bin/arm-linux-gnueabi-"
export GCC53_PREFIX="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"

# 1. DTBs & p2/p3 env (sunxi.dtb 55,093 B, toc-padded.dtb 59,392 B [2629b7fc…],
#    u-boot-control.dtb 17,784 B, env.bin & env-redund.bin 1,048,576 B [6c8985dc…])
python3 tools/build/build-stock-board-data.py build/stock-os/board-data
dtc -I dts -O dtb -o build/stock-os/board-data/toc-backup.dtb br-external/board/ad5m/stock/toc-backup.dts
python3 -c "from pathlib import Path; r=Path('build/stock-os/board-data/toc-backup.dtb').read_bytes(); assert len(r)<=59392; Path('build/stock-os/board-data/toc-backup-padded.dtb').write_bytes(r+b'\x00'*(59392-len(r)))"
# toc-backup-padded.dtb: 59,392 B, SHA-256 9cc6dbe9…

# 2. boot0 SPL (49,152 B; --commit-label 5224261 -> f9397c28…, omit -> dcc60dce…; optional ref arg before outdir)
tools/build/build-stock-boot0.sh --commit-label 5224261 \
  downloads/boot0-src.tar.gz "$GCC72_PREFIX" "$GCC46_PREFIX" build/stock-os/boot0

# 3. Primary 2023 (31aaa8a0…) & Backup Apr 2025 (b3194065…) U-Boot (966,656 B each)
tools/build/build-stock-uboot.sh --profile 2023-primary downloads/uboot-src.zip "$GCC72_PREFIX" build/stock-os/uboot-primary
tools/build/build-stock-uboot.sh --profile 2025-backup  downloads/uboot-src.zip "$GCC72_PREFIX" build/stock-os/uboot-backup

# 4. OP-TEE SRAM standby (8,400 B, 4b3d43d3…) & full carrier (300,248 B, 7ccd7a54…)
CROSS_COMPILE="$GCC53_PREFIX" tools/build/build-stock-optee-standby.sh build/stock-os/optee-standby
CROSS_COMPILE="$GCC53_PREFIX" tools/build/build-stock-optee.sh downloads/optee-src.tar.gz build/stock-os/optee

# 5. Primary (9345c28b…) & Backup (8f6d7336…) TOC1 packages (1,343,488 B each)
mkdir -p build/stock-os/toc1
python3 tools/build/pack-stock-toc1.py build/stock-os/uboot-primary/u-boot.bin build/stock-os/optee/optee.bin build/stock-os/board-data/toc-padded.dtb build/stock-os/toc1/sunxi-package.bin
python3 tools/build/pack-stock-toc1.py build/stock-os/uboot-backup/u-boot.bin  build/stock-os/optee/optee.bin build/stock-os/board-data/toc-backup-padded.dtb build/stock-os/toc1/sunxi-package-backup.bin

# 6. 36-MiB reserved-gpt.bin (37,748,736 B, e5ac1cab…; optional --verify ref)
python3 tools/build/build-stock-reserved-gpt.py \
  --boot0 build/stock-os/boot0/boot0.bin \
  --toc1-primary build/stock-os/toc1/sunxi-package.bin \
  --toc1-backup build/stock-os/toc1/sunxi-package-backup.bin \
  -o build/stock-os/reserved-gpt.bin
```

### 3.2 Layer 2: BSP Linux 5.4.61 + `8821cu.ko`, `p1` FAT16, `p2`/`p3` `env`, `p4` `boot.img`, `p5` DSP0

`build-bsp-kernel-stock.sh` runs inside `bubblewrap` and uses link-time `--build-id=0x07002ca8…` (`KERNEL_BUILD_ID_MODE=link`, default) with no post-build patching. `p2`/`p3` `env{,-redund}.bin` (`1,048,576 B` each) are already built in §3.1 Step 1.

```bash
# 1. Kernel (uImage 5,195,072 B [13c17296…], zImage [dd7fbcca…], Image [902f44fe…]) & 8821cu.ko (2,441,368 B [7c0a0367…])
STOCK_UIMAGE=/path/to/stock-uImage CROSS_COMPILE="$GCC53_PREFIX" PINS_LOCK=/path/to/pins.lock \
  tools/build/build-bsp-kernel-stock.sh \
    downloads/longan-t113-linux-5.4.tar.gz downloads/8821cu-20210118.tar.gz \
    /path/to/stock-Image /path/to/stock-8821cu.ko build/stock-os/kernel

# 2. p1 boot-resource.part (35,264,512 B FAT16; stage 26 payloads incl. uImage, sunxi.dtb, generate-stock-splashes.py BMPs)
#    Omit --stock-layout for sequential allocation; pass --audit <ref> for region diff.
python3 tools/build/build-stock-boot-resource.py \
  --input-dir build/stock-os/boot-resource-input --stock-layout -o build/stock-os/boot-resource.part

# 3. p4 Android boot.img (36,044,800 B; swap --no-ramdisk for --busybox <bin> rescue initramfs or --initramfs-dir <dir>)
python3 tools/build/build-stock-boot-img.py \
  --kernel build/stock-os/kernel/zImage --dtb build/stock-os/board-data/sunxi.dtb \
  --no-ramdisk --pad-partition -o build/stock-os/boot.part

# 4. p5 HiFi4 DSP0 (dsp0.elf 261,240 B [61ed4f19…], dsp0.part 1,048,576 B [3ce7c4ff…]; pass --reference / --reference-part to verify)
git clone https://github.com/pdscomp/oc-freertos-dsp-xt.git build/oc-freertos-dsp-xt
python3 lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/stock-os/dsp0
```

### 3.3 Layer 3: `p6` stock-ABI rootfs, `p7` `UDISK`, and 7.8 GB sparse eMMC image

`build-stock-rootfs.sh` runs `generate-stock-splashes.py`, `select-stock-model.py` (`ad5m` or `ad5m-pro`), Buildroot (`ad5m_stock_abi_defconfig`, Linaro 5.3.1 soft-float), and `build-stock-ext4-parts.py` (rootless, Linux 5.4.61-safe `^metadata_csum_seed,^orphan_file`, auto-checked with `e2fsck -fn`):

```bash
# 1. Build p6 rootfs.ext4 (1,342,177,280 B) and p7 udisk.ext4 (6,363,784,704 B)
tools/build/build-stock-rootfs.sh \
  --model ad5m-pro --buildroot-dir "$PWD/vendor/buildroot" \
  --toolchain-path "$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi" \
  --generate-splashes --with-udisk -o build/stock-os/rootfs

# Optional standalone overlay staging or p7 UDISK image:
python3 tools/build/select-stock-model.py --model ad5m-pro -o build/stock-os/overlay-ad5m-pro
python3 tools/build/build-stock-ext4-parts.py --udisk-out build/stock-os/rootfs/udisk.ext4

# 2. Assemble & verify 7,818,182,656-B (15,269,888-sector) sparse eMMC image + backup GPT
python3 tools/build/build-stock-disk-image.py \
  --reserved-gpt build/stock-os/reserved-gpt.bin \
  --boot-resource build/stock-os/boot-resource.part \
  --env build/stock-os/board-data/env.bin \
  --env-redund build/stock-os/board-data/env-redund.bin \
  --boot-part build/stock-os/boot.part \
  --dsp0 build/stock-os/dsp0/dsp0.part \
  --rootfs build/stock-os/rootfs/rootfs.ext4 \
  --udisk build/stock-os/rootfs/udisk.ext4 \
  -o build/stock-os/ad5m-stock.img
python3 tools/build/build-stock-disk-image.py --verify build/stock-os/ad5m-stock.img
```

### 3.4 Layer 4: verifying the Rebrew labs

With toolchains (§1.2) and optional target binaries (§2) staged (see each lab's `README.md` and `DEPENDENCIES.md`):

- **`lab/dsp-rebrew/` (HiFi4 DSP, byte-identical):** `cd lab/dsp-rebrew && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew toolchain status xtensa-xcc --json && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew test --all --no-promote`
- **`lab/optee-rebrew/` (OP-TEE, byte-identical):** `cd lab/optee-rebrew && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew toolchain status linaro-arm-5.3.1 --json && REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew test --all --no-promote`
- **`lab/firmwareexe-rebrew/` (Qt 4.8.6 UI, 18,784 / 18,989 matched, 98.92%):** stage via `./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz`, then `make test-firmwareexe` (or `cd lab/firmwareexe-rebrew && export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" && rebrew toolchain status linaro-arm-4.9.4-g++ --json && rebrew test --all --no-promote`).
- **`lab/mcu-rebrew/` (N32G455 Mainboard & Eboard, unified `#ifdef` tree):** stage via `./lab/mcu-rebrew/extract-mcu.py /path/to/Adventurer5MPro-5.2.0.tgz`, then `make test-mcu` (or `cd lab/mcu-rebrew && export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" && rebrew toolchain status arm-none-eabi-10.3.1 --json && rebrew test --target mainboard --all --no-promote && rebrew test --target eboard --all --no-promote`).
- **`lab/eboard-iap-rebrew/` (factory 64-KiB Eboard IAP; requires `wine` + `wine32:i386` and `build/toolchains/armcc-5.06u6/` via `ad5m-decomp-deps/install.sh`):** `make test-eboard-iap` → `9,356/9,356 B` (100.00%, SHA-256 `8b28b92a…`) in `build/eboard-iap-rebrew/out/eboard_iap_factory.bin`.

---

## 4. Automated test suite

Host-only unit/packing tests require no hardware or external blobs (full list in [`tests/README.md`](../tests/README.md)):

```bash
pytest -q tests/release/test_stock_boot_img.py \
          tests/release/test_stock_disk_image.py \
          tests/release/test_stock_kernel_build_id.py \
          tests/release/test_stock_boot0_packer.py \
          tests/release/test_stock_toc1_packer.py \
          tests/release/test_stock_board_data.py
```
