# Stock T113 OP-TEE dependency and component inventory (`sun8iw20p1`)

Provenance for stock T113 OP-TEE (`optee.bin` `300,248 B`, 7 sections, 1,229 `.ARM.exidx`, VA `0x41b00000`, SHA-256 `7ccd7a54ae2142f68d6bac60e3e2b36ccbfa2ec677aa6ce84342cc6f1b821c99`; embedded `standby.bin` `8,400 B` in `16,384-B` `0x4000..0x7fff`, SHA-256 `4b3d43d353d9419e107d556a2e4ded905ad658a59816ae0c18097b8b67decdca`). Both reproduce byte-identically with Linaro GCC 5.3.1 (`2016.05`).

## Component provenance

| Component | Identity | Compiler / ABI | License | Source |
|---|---|---|---|---|
| OP-TEE OS Core, `libmpa`, `libtomcrypt`, `libutils`/`libutee`/`ldelf` | `3.7.0` (`a2fa5018cb595a9cd9ab62e82c7485ca57a62084`) + SM2/SM3/SM4 (`0001`, `0002`, `0019`), embedded `ldelf` (`.rodata` `0x34000..0x39000`, weak-sym patch `0022`), `hardware_info_asm.S` | Linaro `5.3.1`, Cortex-A7 Thumb-2 (`-Os -mthumb -mfloat-abi=soft -funwind-tables`) | BSD-2-Clause (`libtomcrypt`: Unlicense / BSD-2-Clause) | [`OP-TEE/optee_os`](https://github.com/OP-TEE/optee_os/tree/a2fa5018cb595a9cd9ab62e82c7485ca57a62084) + [`vendor/optee/stock-patches/`](../../vendor/optee/stock-patches/) |
| Vendor CE / SID / Keybox / DRM / CAN | 49 funcs (`6,544 B` code, `688 B` `.data`, `48 B` `smc_ops_table`, 9 TUs: `sunxi_{efuse,ce,keybox,hash,ta_preprocess,smc_drm,can_drv,can,can_smc}.c`) | Same (`WARNS=3 -Werror`) | Clean-room | [`vendor/optee/vendor-ce-sid/`](../../vendor/optee/vendor-ce-sid/README.md) |
| `sunxi_utils.ta` Pseudo-TA | 5 funcs (`724 B`, UUID `475f147a-69c5-11ea-10b8-005056977883`: `efuse_burn`, `sunxi_rpmb_key_burn`, `secure_object_down`, `invoke_command`, `mobj_get_va`) | Same (`WARNS=3 -Werror`) | Clean-room | [`vendor/optee/vendor-ta-core/`](../../vendor/optee/vendor-ta-core/README.md) |
| SRAM Standby & Host Wrapper | `standby.bin` (`8,400 B`) + wrapper/PSCI (`16,384 B`) | Linaro `5.3.1` ARM32 (`-marm -O2`) | Clean-room | [`standby-src/`](../../vendor/optee/standby-src/), [`standby-host-src/`](../../vendor/optee/standby-host-src/) |
| Carrier Patches & Host Tools | 46 patches (`0001`..`0046`, `--fuzz=0`); Python 3 (`pyelftools`, `cryptography`, `pycryptodome`) | x86_64 host | Clean-room / GPL-3.0 / BSD / Apache-2.0 | [`stock-patches/`](../../vendor/optee/stock-patches/), `releases.linaro.org` |

## Verification scope

- `src/optee/` wraps all 54 vendor functions (`7,268 B`, 10 TUs) via thin `#include`s pointing at `../../vendor/optee/`.
- [`build-stock-optee.sh`](../../tools/build/build-stock-optee.sh) compiles both `standby.bin` (via [`build-stock-optee-standby.sh`](../../tools/build/build-stock-optee-standby.sh)) and OP-TEE `3.7.0`, producing byte-identical `optee.bin` (`300,248 B`, 0 diffs) with `OPTEE_STOCK_METADATA=1`.
