# Vendor Sources, Patches & Runtime Components

Clean-room reconstructed platform sources, minimal patches against pinned upstream trees, and retained GNU runtime sources used during stock firmware builds.

> **Toolchains & upstream tarballs are never committed.** Stage external toolchains under the gitignored `vendor/toolchains/` directory and upstream Buildroot under `vendor/buildroot/` as documented in [`docs/REBUILDING-FROM-SOURCE.md`](../docs/REBUILDING-FROM-SOURCE.md).

## Directory Layout

| Path | Description |
|---|---|
| `vendor/optee/` | Clean-room T113-S3 OP-TEE OS 3.7.0 reconstruction: |
| ├─ [`vendor/optee/standby-src/`](optee/standby-src/README.md) | 8,400-byte SRAM standby C/assembly sources (`standby.bin`) + [`runtime/`](optee/standby-src/runtime/README.md). |
| ├─ [`vendor/optee/standby-host-src/`](optee/standby-host-src/README.md) | Host-side OP-TEE suspend/resume, PSCI, MMU, and late-reset sources. |
| ├─ [`vendor/optee/stock-patches/`](optee/stock-patches/README.md) | Ordered patch series applied to upstream `OP-TEE/optee_os` `3.7.0`. |
| ├─ [`vendor/optee/vendor-ce-sid/`](optee/vendor-ce-sid/README.md) | Reconstructed Allwinner Crypto Engine (CE) & SID/eFuse drivers. |
| └─ [`vendor/optee/vendor-ta-core/`](optee/vendor-ta-core/README.md) | Reconstructed Allwinner keybox/SST/hardware-policy TA core. |
| `vendor/kernels/` | Kernel patches for the Allwinner T113-S3 Linux 5.4.61 BSP: |
| ├─ [`vendor/kernels/patches/`](kernels/patches/README.md) | General BSP kernel fixes. |
| └─ `vendor/kernels/stock-patches/` | Stock-identical Linux 5.4.61 & `rtl8821cu.ko` patch series used by `tools/build/build-bsp-kernel-stock.sh`. |
| [`vendor/runtime/gcc-7.2.0-arm/`](runtime/gcc-7.2.0-arm/README.md) | Unmodified GNU ARM runtime sources (`_udivsi3`, `_divsi3`, `_dvmd_lnx`) compiled from source for `boot0` (replacing prebuilt `libgcc.a`). |
| [`vendor/upstream-snippets/pwm-sunxi-g_dev/`](upstream-snippets/pwm-sunxi-g_dev/README.md) | Reference snippet for the Allwinner `pwm-sunxi` driver. |
