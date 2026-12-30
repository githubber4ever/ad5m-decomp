# Stock boot0 source reconstruction

Clean source build reproducing all code, board config, initialized data, and packing bytes of the 49,152-B AD5M `boot0.bin`. No hardware is flashed or tested.

## Build modes and provenance (G01, 2026-12-11)

- **Default archive-only mode:** empty commit label (local Tina SDK lacked `brandy-2.0/spl/.git`; upstream commit `5224261` unrecovered). Differs in 11 bytes: 7-char label @ `0x2f8` (`""` vs `5224261`) + 4-B additive checksum @ `0x0c`. SHA-256: `dcc60dce4700e9658f3f8c5d25ccdde1d5424b5cbeed16910ea1200779f45cc4`.
- **Opt-in byte-identical (`BOOT0_COMMIT_LABEL=5224261` or `--commit-label 5224261`; CLI overrides env):** `pack-stock-boot0.py` writes ASCII `5224261` into the 16-B header field @ `0x2f8` before computing checksum `0x778af875` @ `0x0c` → 49,152 B, 0 diffs, SHA-256 `f9397c286a0faba8cf19d7583b8f508470ce5e2ea1e6c53621d77d9f9b66093e`. `5224261` is an explicit factory build-version input; original Git commit remains unrecovered.

Optional 4th positional reference binary is read strictly post-packing (exits nonzero unless whole file matches; writes `manifest.json`). 4 args without `STOCK_BOOT0_BIN` runs a reference-free clean build.

## Source inputs, toolchains, and runtime closure

- **Base:** [szemzoa/sun8iw20_spl@`aedc18e734ecc71262fb64f962f485a12e56981c`](https://github.com/szemzoa/sun8iw20_spl/tree/aedc18e734ecc71262fb64f962f485a12e56981c) (`2cb993eb5218ec53c9f35f8aa2435cc9e3fbee5873203149b2159509e9ef775b`).
- **Board/efuse:** [DongshanPI/100ASK_T113-Pro_TinaSDK@`a4ec2a23d82a3ee0adcead212c0cb4cf472178d8`](https://github.com/DongshanPI/100ASK_T113-Pro_TinaSDK/tree/a4ec2a23d82a3ee0adcead212c0cb4cf472178d8/lichee/brandy-2.0/spl) (`e23fe799401693a0c93d1e595c2587208a96a231fa7c694bc9ab1ee0bc31b770`, `ceabd84839f88e73ee73a16bd07205fde9e08d576da519139b9722e5eeeaf402`; `drivers/sid.c`).
- **Bit-delay/tables:** [smaeul/sun20i_d1_spl@`d21a737da79521923e2f235891dab7b7fe5692ff` `mctl_hal.c`](https://github.com/smaeul/sun20i_d1_spl/blob/d21a737da79521923e2f235891dab7b7fe5692ff/drivers/dram/sun20iw1p1/lib-dram/mctl_hal.c) (SHA-256 `b89cdc4c78736e0e626906116e680e3567b0c519064141363a088ba4de20f377`; carries address-access and two reset/indexing fixes; unused code is discarded naturally).
- **`nboot/main/boot0_main.c`:** held SDK archive (`6ed0f793436067c694bcec3538b24861b48f8d914c603f48aa5939c26f158197`) + stock UART/control-flow changes. DRAM algorithms are readable Thumb asm (no original C spelling claimed); MMC diagnostics use explicit integer IDs (no `#line` padding).
- **Toolchains:** Linaro GCC 7.2.1 `2017.11` (all C/asm except 92-B chip-ID C unit) + 4.6.3 `2012.02` (chip-ID unit). External binaries (not bootstrapped); `libgcc.a` and bundled `libdram` are never linked/extracted. Packer regenerates the default-seed glibc PRNG tail + checksum; git discovery stops at output dir.
- **Runtime source closure (2026-10-28):** `_udivsi3` (632 B), `_divsi3` (688 B), `_dvmd_lnx` (12 B) compile from unmodified [GNU GCC 7.2.0 ARM sources](../../vendor/runtime/gcc-7.2.0-arm/README.md) into a deterministic archive, reproducing all 34,592 raw / 49,152 packed bytes ([proof](../../docs/board-notes/stock-boot0-runtime-proof.json); fresh build `build/stock-boot0-runtime/fresh-source-runtime` reproduces `dcc60dce...`). This closes the prebuilt target-runtime dependency, not compiler bootstrap or the unrecovered commit label.

```sh
# Archive-only (exits 1 on 11 provenance bytes)
tools/build/build-stock-boot0.sh /path/to/sun8iw20_spl-aedc18e734ecc71262fb64f962f485a12e56981c.tar.gz \
  /path/to/linaro72/bin/arm-linux-gnueabi- /path/to/linaro46/bin/arm-linux-gnueabi- \
  /path/to/original-boot0.bin /tmp/new-boot0-build

# Opt-in byte-identical (reference-free; or --commit-label 5224261)
BOOT0_COMMIT_LABEL=5224261 tools/build/build-stock-boot0.sh /path/to/sun8iw20_spl-aedc18e734ecc71262fb64f962f485a12e56981c.tar.gz \
  /path/to/linaro72/bin/arm-linux-gnueabi- /path/to/linaro46/bin/arm-linux-gnueabi- /tmp/new-boot0-build-clean

# Unit & freestanding QEMU division tests (6 unsigned, 6 signed, SIGFPE div-by-zero)
python3 -m unittest discover -s tests/release -p test_stock_boot0_packer.py
BOOT0_RUNTIME_CROSS=/path/to/linaro72/bin/arm-linux-gnueabi- python3 tests/release/test_stock_boot0_runtime.py
```
