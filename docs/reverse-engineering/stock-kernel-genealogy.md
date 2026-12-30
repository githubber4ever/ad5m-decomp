# Stock kernel genealogy: mainline Linux to AD5M

> Scope: traces lineage of shipped artifacts (from `8821cu.ko`, `uImage`, `/proc/config.gz`), not current SDK availability or licensing. Later reconstruction produced `boot0`/OP-TEE candidates and a byte-identical delivered kernel (explicit 20-B build-ID patch; ELF/debug inputs remain unrecovered); see [`byte-identical-bringup-gaps.md`](../board-notes/byte-identical-bringup-gaps.md), [`stock-rootfs-provenance.md`](../board-notes/stock-rootfs-provenance.md), and [`stock-kernel-byte-identical-build.md`](stock-kernel-byte-identical-build.md).

## Lineage & SoC

`Linux 5.4` → Allwinner `sun8iw20` BSP `linux-5.4` (`DISP2`, `G2D`, `VIN`, Cedar/VE, CAN, `arisc`, SPI-NAND) → Tina-Linux ("KunoOS Platform") → `T113-Linux-Auto-v1.1` → FlashForge AD5M/Pro `uImage` (`Linux 5.4.61`).

- **SoC:** Allwinner T113-S3 (`sun8iw20`), dual Cortex-A7 ARMv7 + 128 MB SiP DDR3 (ARM sibling of RISC-V D1/D1-H; [datasheet v1.6](https://linux-sunxi.org/File:T113-s3_datasheet_v1.6.pdf), [linux-sunxi](https://linux-sunxi.org/T113-s3), [CNX](https://www.cnx-software.com/2022/02/13/allwinner-t113-s3-dual-core-cortex-a7-soc-features-128mb-ddr3-targets-automotive-and-industrial-applications/)).
- **Kernel:** `5.4.61` (`CONFIG_ARCH_SUN8IW20=y`, `CONFIG_SUNXI_SOC_NAME="sun8iw20"`), Linaro GCC `5.3-2016.05` (`5.3.1`). `T113-Linux-Auto-v1.1` evidenced by `8821cu.ko` build path (`/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/kernel/linux-5.4/drivers/staging/rtl8821cu/...`) and enabled `CONFIG_CAN{,_RAW,_BCM,_GW,_SUN8I}=y` (public mirror family: [`Allwinner-Homlet`](https://github.com/Allwinner-Homlet)).

## Wi-Fi driver & non-mainline sunxi subsystems

- **`/lib/modules/5.4.61/8821cu.ko`:** Realtek RTL8821CU (USB Wi-Fi+BT, GPL), `v5.12.0-16-g5229e7f95.20210118_COEX20200730-5151`, vermagic `5.4.61 SMP preempt mod_unload ARMv7 p2v8`, bit-identical across 3.1.3–5.1.7 (`kernel-2.1.6`).
- **Non-mainline subsystems** (establish Tina-Auto lineage, not authorship; [`stock-bringup-rebuild.md`](../board-notes/stock-bringup-rebuild.md)): `CONFIG_DISP2_SUNXI=y` (+SMBL/ENHANCE, `/dev/disp`), `CONFIG_SUNXI_G2D[_MIXER/_ROTATE]=y`, `CONFIG_VIDEO_SUNXI_VIN=y` & `CONFIG_CAN_SUN8I=y` (unused on AD5M), Cedar/VE (GPL driver, NDA `libcedarc`/firmware), `SUNXI_*` (`arisc`, SPI-NAND, DMA, TWI, PWM).

## Public vs NDA split

- **Public (GPL/AWOL):** `sun8iw20` `linux-5.4` BSP, Realtek `rtl8821cu`, Tina/Buildroot packages, T113-S3 datasheet v1.6, shipped configs/DTB/modules.
- **NDA (`allwinnertech` portal):** full NDA Tina SDK, `boot0`/SPL blobs, `libcedarc`, full register manual / TF-A docs, prebuilt HiFi4 DSP (reconstructed in [`lab/dsp-rebrew/README.md`](../../lab/dsp-rebrew/README.md)). ReForge does not need the closed pieces when keeping the stock kernel and replacing userland.
