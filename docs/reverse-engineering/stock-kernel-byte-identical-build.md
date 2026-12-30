# Byte-identical reproduction of the stock AD5M Pro kernel (historical 2026-06-04 study)

Status (rechecked 2026-10-25): historical experiment (+128 B `Image`, 5,915,891 diffs from `0xf968c`, 1,021,580 leading matching bytes, exact banner & `IKCONFIG.gz`), superseded by the 2026-10-26 byte-identical reconstruction with a link-time or patched 20-B GNU build ID. Use the [current recipe](../board-notes/stock-bringup-rebuild.md#accepted-kernel-result-and-remaining-bring-up-target) (`build-bsp-kernel-stock.sh` now takes source archives, references, and a fresh output dir).

See also: [`stock-kernel-modules-packaging.md`](stock-kernel-modules-packaging.md) · [`2026-06-04-bsp-kernel-rebuild-findings.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-bsp-kernel-rebuild-findings.md) · [`2026-06-04-brick-safe-kernel-test-paths.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-brick-safe-kernel-test-paths.md).

## Summary (2026-06-04 study)
- Public-source build: `iLotusK9/linux_kernel_aw_t113@349a0b9` + Linaro 5.3.1 + captured `.config` + apply/revert patch (`0001-byte-identical-reproduction.patch`).
- Delta is +128 B (`mod 128 = 44` for both; `mod 256 = 44` vs `172`, 256-B `.data` alignment crossing); exact `vermagic`, banner (`#52`), `IKCONFIG.gz`, and first 1,021,580 B; ~15 net-extra symbols are dead drivers (§6).

## 1. Build configuration

| Aspect | Value | Source |
|---|---|---|
| Kernel / toolchain | `Linux 5.4.61` · Linaro GCC 5.3-2016.05 (`5.3.1 20160412`) + `ld` 2.25 Linaro 2016_02 | BSP submodule + `.config` + banner |
| Source tree path | `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel/linux-5.4/` | Stock `__FILE__` strings; matched via bind-mount |
| Build metadata | `SOURCE_DATE_EPOCH=1692776013`, `KBUILD_BUILD_USER=root`, `KBUILD_BUILD_HOST=linux-virtual-machine`, `KBUILD_BUILD_TIMESTAMP="Wed Aug 23 15:33:33 CST 2023"`, `KBUILD_BUILD_VERSION=52`, empty `LOCALVERSION` & `.scmversion` | Captured from stock banner (`#52`; `.scmversion` suppresses `+`) |
| `vermagic` | `5.4.61 SMP preempt mod_unload ARMv7 p2v8` | Byte-identical to stock |
| GCC plugins / pins | `CONFIG_PLUGIN_HOSTCC=""` (stock host had no `g++`); `pins.lock` rows `tina-bsp-kernel`, `gcc-linaro-5.3.1` | sha256-verified |

Fetch Linaro 5.3.1 (176 MB, gitignored, sha256 `77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4`) via `mkdir -p vendor/toolchains && FETCH_LINARO=1 ./vendor/fetch.sh`. Installed/live ReForge userland runs on the stock kernel (neither `.tgz` nor live launcher installs a kernel). Buildroot (`make kernel`, GCC 15 `-Os`) and standalone GCC 9.5.0 (`build-bsp-kernel.sh`) are separate reference builds; see [`2026-06-04-bsp-kernel-rebuild-findings.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-bsp-kernel-rebuild-findings.md) and [`2026-06-06-kernel-compiler-and-size-options.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-06-kernel-compiler-and-size-options.md).

## 2. Reproducer (historical 2026-06-04 runner)

No-arg commands below record the former runner and do not run against today's script (use [current recipe](../board-notes/stock-bringup-rebuild.md)):

```sh
# One-time setup (bind-mount, not symlink, so kbuild realpath preserves __FILE__;
# does not survive a reboot; add to /etc/fstab if you want it permanent):
mkdir -p vendor/toolchains && FETCH_LINARO=1 ./vendor/fetch.sh
sudo mkdir -p /home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel
sudo chown -R $USER /home/linux
sudo mount --bind $(pwd)/vendor/kernels/tina-bsp-kernel \
    /home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel/linux-5.4

# Historical build (~28 s, byte-deterministic; outputs in build/bsp-kernel-rebuild-stock/artifacts/):
# Image.ours-linaro, Image.stock (symlink), vmlinux.ours-linaro, System.map.ours-linaro
make bsp-kernel-stock   # or tools/build/build-bsp-kernel-stock.sh

# Verify size delta (+128 B) and IKCONFIG.gz byte-identity:
python3 -c "
import os
o = os.path.getsize('build/bsp-kernel-rebuild-stock/artifacts/Image.ours-linaro')
s = os.path.getsize('build/bsp-kernel-rebuild/artifacts/Image.stock')
print(f'ours - stock = {o-s:+} B ({100*(o-s)/s:+.6f}%)')"
diff <(zcat docs/board-notes/stock-kernel-config-5.4.61.txt.gz) \
     <(python3 -c "import gzip; d=open('build/bsp-kernel-rebuild-stock/artifacts/vmlinux.ours-linaro','rb').read(); print(gzip.decompress(d[d.find(b'IKCFG_ST')+8:d.find(b'IKCFG_ED')]).decode())")
```

## 3. Patch overlay structure

[`0001-byte-identical-reproduction.patch`](../../vendor/kernels/patches/0001-byte-identical-reproduction.patch) (~27.5 KB against `349a0b9`; see [`vendor/kernels/patches/README.md`](../../vendor/kernels/patches/README.md)) is applied before `make` and reverted via `trap revert_patch EXIT INT TERM`. Seven groups close IKCONFIG byte-identically and cut ours-only symbols from 529 to 484:

| # | Patch group | Why |
|---|---|---|
| 1 | `CAN_SUN8I` in `drivers/net/can/{Kconfig,Makefile}` | Stock IKCONFIG has `CONFIG_CAN_SUN8I=y`; BSP had orphan `sunxi_can.c` + `sunxi_can_asm.S` without wiring. |
| 2 | Reconstructed `drivers/net/can/sunxi_can_asm.h` | Omitted from public BSP; 30 `SUNXI_*` defs from mainline `sun4i_can.c` + 12 `can_asm_*` prototypes from call sites. |
| 3 | Stub `drivers/staging/rtl8821cu/Kconfig` + `source` in `drivers/staging/Kconfig` | Stock has `CONFIG_RTL8821CU=m` right after `R8188EU`; no Makefile target (config-only stub). |
| 4 | `depends on FORCE_HIDE_NEWER_BSP` on 14 newer Kconfig stanzas | `FORCE_HIDE_NEWER_BSP` is undefined so Kconfig treats it as `n`, hiding post-FF entries from `olddefconfig`: `BT_HCIUART_RTL3WIRE`, `RTL8189FS`, `PINCTRL_SUN55IW3{,_R}`, `MFD_ACX00`, `SND_SOC_SUNXI_{SPDIF,DMIC,DAUDIO,COMPONENTS}` + V2 menu, `SND_SOC_TD100`, `RPMSG_SUNXI_TTY{,_CLIENT_SAMPLE}`. |
| 5 | `CONFIG_PLUGIN_HOSTCC` default `""` in `scripts/gcc-plugins/Kconfig` | Auto-hides `CONFIG_GCC_PLUGINS` to match stock host without `g++`. |
| 6 | Import `drivers/pwm/pwm-sunxi-g_dev.c` (`ayueying/linux-5.4`, 5,668 B, sha256 `f53450ae74…`, 2019 AllWinner) + Makefile | Restores 9 stock PWM symbols (`sunxi_pwm_{class,dev,exit,fops,init,open,release,unlocked_ioctl}`, `__initcall_sunxi_pwm_init6`). |
| 7 | Comment out `#define BTCOEX` (`drivers/bluetooth/hci_uart.h:15`) + drop `rtk_coex.o` | Removes 30 post-FF Realtek BT-WiFi coex symbols. |

## 4. Byte breakdown of the residual delta

`Image.ours-linaro` (12,970,284 B) − `Image.stock` (12,970,156 B) = **+128 B** (`IKCONFIG.gz`: 0 B Δ):

| Region | ours B | stock B | Δ |
|---|---:|---:|---:|
| `kallsyms_offsets` | 4×72,486 = 289,944 | 4×72,471 = 289,884 | +60 |
| `kallsyms_names` | 877,876 | 878,060 | −184 |
| `kallsyms_{markers,token_table,token_index,base+num}` | 1,136 + 920 + 512 + 8 | same | 0 |
| **kallsyms total** | 1,170,756 | 1,170,520 | **+236** |
| Non-kallsyms (text/rodata/data/init/bss) | n/a | n/a | −108 |
| **Image total** | **12,970,284** | **12,970,156** | **+128** |

+236 B kallsyms is from 15 net-extra symbols; −108 B non-kallsyms is mostly missing `disp2` bootlogo and `sunxi_ir_recv`. Both sizes share `mod 128 = 44`, while `mod 256` is `44` vs `172` (Δ = 128): one `.data`/`.bss` section crossed a 256-B linker alignment boundary, quantizing small deltas into 0 B or 128 B steps.

## 5. Validation: byte-identical vs differing

| Property | ours-linaro | stock | Match? |
|---|---|---|---|
| `vermagic` | `5.4.61 SMP preempt mod_unload ARMv7 p2v8` | same | exact |
| Linux banner | `Linux version 5.4.61 (root@linux-virtual-machine) (gcc version 5.3.1 20160412 (Linaro GCC 5.3-2016.05) ) #52 SMP PREEMPT Wed Aug 23 15:33:33 CST 2023` | same | exact |
| `__FILE__` strings | `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel/linux-5.4/...` | same | exact (bind-mount) |
| `IKCONFIG.gz` | 26,144 B | 26,144 B | exact |
| `EXPORT_SYMBOL` count | 9,055 | 9,056 | −1 (`sunxi_smc_get_tcoffer_ver` hidden) |
| `__create_page_tables` (`0x15c..0x245`) | shifted (~896 B higher end symbol) | ref | shifted |
| First post-kallsyms diff | `0xf968c` (`sys_call_table` area; first 1 MB identical) | ref | 5,915,891 B differ |
| Image size | 12,970,284 B | 12,970,156 B | +128 B |

## 6. Dead-driver audit

Cross-referenced against stock DTB (`fw-analysis/k-3.1.3/sunxi.dtb`) and userspace (`printer.base.cfg`, `fe-3.1.3.str`, `env.cfg`, `k-3.1.3/run.sh`):

| Subsystem | Side | DTB | Userspace consumer | Verdict |
|---|---|---|---|---|
| `sunxi_can` | both | `can@0x0` `disabled` | None (MCUs use `/dev/ttyS1`, `/dev/ttyS5`) | dead |
| PWM sysfs (`pwm-sunxi-group.c`) | both | `pwm@2000c00`, `pwm3@2000c13` `okay` | `/sys/class/pwm/pwmchip{0..3}/pwm*/{export,enable,period,duty_cycle}` | alive (heater/fan/light) |
| PWM chrdev (`pwm-sunxi-g_dev.c`, group 6) | now both | none | No `/dev/sunxi_pwm*` ref | dead (5,668 B for kallsyms match) |
| IR `sunxi_ir_recv_*` vs `sunxi_irrx_*` | swap | `s_cir@7040000`, `ir_tx` `okay` | `/dev/input/event0` is TSLIB touchscreen (`QWS_MOUSE_PROTO=TSLIB:/dev/input/event0`) | dead (no IR remote) |
| Bootlogo (`boot_code`, `fb_free_bootlogo_buffer`, `need_free_boot_fb`) | stock only | FB feature | `bootlogo.bmp` / `fastbootlogo.bmp` → `/media/` | alive (boot logo) |
| `disp_mgr_dmabuf_list_add` (`disp2`) | stock only | `disp@5000000`, `lcd_fb0@0` `okay` | `/dev/fb0` 5" LCD | alive (LCD) |
| MII sysfs (`dev_attr_mii_reg`, `mii_reg_show`) | stock only | `gmac@0/@1` `okay` | None | dead (debug sysfs) |
| SPI slave (`sunxi_spi_slave_set_txdata`) | stock only | `spi@4025000`/`4026000` `okay` | None | dead |
| BT-coex (`rtk_btcoex_*`, `rtl_l2_*`, `udpsocket_*`) | removed (group 7) | none | `BT_HCIUART_RTL3WIRE` off | dead |
| DCXO (`dcxo_ictrl_*`) & newer SoC (`sun20iw1p1_ths`, `sun55i_wdt_reg`, `sunxi_smc_get_tcoffer_ver`, `sunxi_rtc_v201_data`) | ours only | none | N/A | dead |

Only bootlogo handoff (3 `disp2` symbols) was live and unmatched here; all other residual symbol diffs are dead code on AD5M Pro.

**Future lean-kernel strip candidates** (GCC 9.5.0 estimated ~60 KB below; GCC 15 `-Os` lean-config estimates ~1.5 MB; see [`2026-06-06-kernel-compiler-and-size-options.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-06-kernel-compiler-and-size-options.md); not deployed; current stock & Buildroot configs retain CAN/IR/BT): `CONFIG_CAN_SUN8I=n` (~7 KB), `pwm-sunxi-g_dev` (5.7 KB), `CONFIG_IR{,_RX}_SUNXI=n` (~25 KB), BT-coex (~20 KB, already dropped), SPI slave + MII sysfs (~4–6 KB).

## 7. Status by L-tier (2026-06-04 study)

| Tier | Goal | Status |
|---|---|---|
| L1 | Functional equivalence (Tier 1+2+3) | Done ([GCC 9.5.0 findings](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-bsp-kernel-rebuild-findings.md)) |
| L2 | `vermagic` + banner byte-identical | Done (Linaro 5.3.1) |
| L3 | `Image` byte-identical | Not reached in 2026-06-04 study (+128 B alignment artifact) |
| L4 / L5 | `boot.img` (`p4`) / `kernel-2.1.6.tar` byte-identical | Mechanical after L3 |

## 8. Options evaluated for the +128 B residual

- **Path A (acquire Auto SDK / older `disp2`):** Closed-source `disp2` bootlogo symbols, older `sunxi-ir-dev.c` (`longsleep/linux-pine64` has 5/7 symbols, arm64), and Auto SDK `sunxi_can_asm.h` were not publicly mirrored (§9).
- **Path B (manual substitutions):** Diminishing returns beyond §3's 7 groups (adapting arm64 IR, removing DCXO/newer-SoC Kconfig `select`s).
- **Path C (accept +128 B in 2026-06-04 study, chosen then):** Functional parity, exact `vermagic`/banner/`IKCONFIG.gz`/first 1 MB; 5,915,891 B differ from `0xf968c`; all substantive diffs are dead code (§6).

## 9. Upstream SDK availability sweep

Stock `__FILE__` path shows Allwinner `T113-Linux-Auto-v1.1`. Per Tina SDK docs (`device/config/chips/t113[_i]/configs/{evb1,evb1_auto,evb1_auto_nand}`), `evb1_auto` is the default eMMC boot template (not automotive).

### Public mirrors & code search

| Source | Description | Missing symbols? |
|---|---|---|
| `iLotusK9/linux_kernel_aw_t113@349a0b9` | Flat `mangopi-sbc` import (BSP submodule pin) | No bootlogo, newer IR |
| `cfelicio/tina-linux-5.4@ec045c7e` (2025-01-06) | Used by Carlos Felicio for AD5M USB-serial kmods (`dev_disp.c` +3.4 KB, `dev_fb.c` +761 B vs iLotusK9) | No bootlogo |
| `ayueying/linux-5.4@ff6b1361` (2022-09-08) / `Noooooob233/tina-d1-linux-5.4` | Has `pwm-sunxi-g_dev.c` (incorporated) | No bootlogo; `sunxi_irrx_*` (20,258 B) |
| `paulwratt/mangopi-sbc-tina-linux-5.4`, `guanglun/longan-t113-linux-5.4`, `open-cores/tina-t113-linux-5.4-new`, `armbian/linux@sun8i` | Tina/Longan/sun8i mirrors | No bootlogo |
| `longsleep/linux-pine64` | Pine64 BSP | 5/7 `sunxi_ir_recv_*` (arm64) |
| `DongshanPI/100ASK_T113-Pro_TinaSDK*`, `100askTeam/Tina5-LinuxSDK` | Overlays/skeleton without lichee kernel tree (base tarball on Baidu Pan) | Uninspected |
| `Tina-Linux/linux-5.4`, `mangopi-sbc/tina-linux-5.4` | Upstream originals | Deleted (404) |

GitHub Code Search, Sourcegraph, and direct mirror checks returned zero hits for `boot_code`, `fb_free_bootlogo_buffer`, `need_free_boot_fb` (grep.app was HTTP 429 rate-limited, with no positive results during earlier attempts).

### Gated distribution channels (2026-11-13: SharePoint returned HTTP 403 anonymously, current authenticated access not re-verified; 2026-06-04 authenticated inspection below)

- **OneDrive mirror ([Ohmbed Kernel Substack](https://ohmbedkernel.substack.com/p/embedded-linux-with-t113-s3-part), [SharePoint link](https://pham1998-my.sharepoint.com/:u:/g/personal/quangphuoc_pham1998_onmicrosoft_com/ERBXYam6mHpNg1Rdh0HeohkBxOJkypNFj6kCwWINp_9D1Q?e=FEauTz)):** ~11 GB `tina-linux.tar.gz` (Microsoft login required; `lichee.zip` 663 MB + `prebuilt.zip` 1,009 MB from LCMaker LCPI-T113 VMware image). Inspected 2026-06-04: negative: `HEAD` `0d4903ebd9d2194ad914686d5b0fc1ddacf11a9d` (Linux 5.4.61 `"Kleptomaniac Octopus"`, `evb1`/`mq_r` only, no `evb1_auto`) is byte-identical (`md5sum`) to our `iLotusK9` submodule across `sunxi_can.c`, `sunxi_can_asm.S`, `sunxi-ir-dev.c`, `pwm/Makefile`, `hci_uart.h`, `dev_disp.c`, `dev_fb.c`, and lacks the same 4 files (`sunxi_can_asm.h`, `pwm-sunxi-g_dev.c`, `rtl8821cu/`, bootlogo funcs). Still useful for `brandy-2.0`, Tina build scripts, and `prebuilt.zip`.
- **Baidu Pan (not verified working):** [100ASK `Tina-SDK` (`pwd=qcw7`)](https://pan.baidu.com/s/13uKlqDXImmMl9cgKc41tZg?pwd=qcw7), [aw-ol topic 1034](https://bbs.aw-ol.com/topic/1034), 100ASK `tina5sdk-bsp-50ae436fe556be2253856af283b1e094.tar.gz` (~3.3 GB); Baidu account/client gated; original `T113-Linux-Auto-v1.1` link broken.
- **Allwinner portal (`https://open.allwinnertech.com/`):** NDA + SSH-key approval required.
- **FlashForge GPL (`flashforge.com/gpl`, `/legal/gpl`):** 404; published `FlashForge/AD5M_Series_Klipper` (GPL-3) but not Linux kernel (flagged in Issue #1).

[Carlos Felicio's post](https://carlosfelic.io/misc/enabling-serial-over-usb-on-the-flashforge-adventurer-5m-pro/) (Oct 2025) confirmed `cfelicio/tina-linux-5.4` + Linaro 7.4.1 builds `vermagic`-matched USB-serial modules (`5.4.61 SMP preempt mod_unload ARMv7 p2v8`). Closing the historical +128 B delta required reverse-engineering the missing functions (later completed in [`stock-bringup-rebuild.md`](../board-notes/stock-bringup-rebuild.md)).

## 10. Sources

- **Repo artifacts:** [`build-bsp-kernel-stock.sh`](../../tools/build/build-bsp-kernel-stock.sh), [`build-bsp-kernel.sh`](https://github.com/maci0/reforge/blob/main/tools/build/build-bsp-kernel.sh), [`0001-byte-identical-reproduction.patch`](../../vendor/kernels/patches/0001-byte-identical-reproduction.patch) (26.7 KB), [`vendor/kernels/patches/README.md`](../../vendor/kernels/patches/README.md), [`pwm-sunxi-g_dev.c`](../../vendor/upstream-snippets/pwm-sunxi-g_dev/pwm-sunxi-g_dev.c), [`stock-kernel-config-5.4.61.txt.gz`](../board-notes/stock-kernel-config-5.4.61.txt.gz), [`vendor/README.md`](../../vendor/README.md), [`kallsyms-symbol-diff.md`](kallsyms-symbol-diff.md), `build/bsp-kernel-rebuild/artifacts/Image.stock`.
- **Dead-driver evidence:** `fw-analysis/{k-3.1.3/sunxi.dtb,x-3.1.3/printer.base.cfg,fe-3.1.3.str,lib-3.1.3/env.cfg,k-3.1.3/run.sh}`.
- **External:** [Linaro 5.3-2016.05](https://releases.linaro.org/components/toolchain/binaries/5.3-2016.05/arm-linux-gnueabi/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi.tar.xz) (`77cccd433d680251c8b9bfa01890cb6921548513a39fac35c1f4b9f0a47e5aa4`), [LXG `evb1_auto` post](http://lixiaogang03.github.io/2023/10/18/T113-Linux%E7%B3%BB%E7%BB%9F/), mainline `sun4i_can.c`, `bbs.aw-ol.com/topic/1926`, Linux `reproducible-builds.rst`, `scripts/setlocalversion`, `kernel/kallsyms.c`.

## Appendix A: build progression history

1. **Pass 1 (GCC 9.5.0, local path):** −756 B (−0.0058%); Tier 1 (boots in QEMU) / Tier 2 (modules cross-load against stock) / Tier 3 (exports byte-identical) pass, `vermagic` differs (`9.5.0` vs `5.3.1`).
2. **Pass 2 (Linaro 5.3.1):**
   - No `CAN_SUN8I`: −96 B total
   - + `CAN_SUN8I` + header: +91 IKCONFIG, +37 non-IKCONFIG → +128 B
   - + 12 `FORCE_HIDE_NEWER_BSP`: +14 / +114 → +128 B
   - + `RTL8821CU` stub: +12 / +116 → +128 B
   - + Audio V2 hidden + `PLUGIN_HOSTCC=""`: 0 / +128 → +128 B
3. **Iterations 3–4 (`autoresearch.*` logs not retained):**

| Iter | Change | ours-only | stock-only | kallsyms Δ | non-kallsyms Δ | Total Δ | first_diff |
|---|---|---:|---:|---:|---:|---:|---|
| 0 | Pass-2 baseline | 529 | 490 | +824 B | −696 B | +128 B | `0x15c` |
| 3 | + `pwm-sunxi-g_dev.c` (+9 PWM syms) | 529 | 474 | +1,088 B | −960 B | +128 B | `0x15c` |
| 4 | − `BTCOEX` / `rtk_coex.o` (−30 syms) | 484 | 472 | +236 B | −108 B | +128 B | `0xf968c` |
