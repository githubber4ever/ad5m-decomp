# Board notes: FlashForge AD5M Pro (Allwinner T113-S3)

Platform reference captured from a running printer, `root@192.168.0.158` (`kunos`): hardware inventory, forge-x boot stack, and raw kernel artifacts for Plan 5 kernel/U-Boot/genimage work. Reference only, not shipped.

## Stock kernel cmdline & derived facts

```
earlycon=uart8250,mmio32,0x05000000 clk_ignore_unused initcall_debug=0
console=ttyS3,115200 loglevel=4 root=/dev/mmcblk0p6 init=/init
partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:env-redund@mmcblk0p3:boot@mmcblk0p4:dsp0@mmcblk0p5:rootfs@mmcblk0p6:UDISK@mmcblk0p7
cma=16M snum= mac_addr= wifi_mac= bt_mac= specialstr= gpt=1
androidboot.hardware=sun8iw20p1 boot_type=1 androidboot.boot_type=1
uboot_message=2018.05-g2a24076-dirty(04/18/2025-11:25:23)
disp_reserve=1536000,0x448ee000 androidboot.dramsize=128
```

- **Console:** `ttyS3` @ 115200, base `0x05000000`. **Root / Data:** `mmcblk0p6` (`rootfs` ext4) / `mmcblk0p7` (`UDISK`, `/data`). **Reserved:** `p5 = dsp0` (leave intact; both `dsp0.elf` `261,240 B` and `dsp0.part` 1 MiB build byte-identically: [`lab/dsp-rebrew/README.md`](../../lab/dsp-rebrew/README.md)).
- **Memory / SoC:** 128 MB DRAM, 16 MB CMA, display reserve `1536000 @ 0x448ee000`, `sun8iw20p1`, vendor U-Boot 2018.05 ([rebuild audit](stock-bringup-rebuild.md)).
- **Modules:** Stock kernel is monolithic except `8821cu` (take `reforge_t113_defconfig` drivers from `stock-kernel-config-5.4.61.txt.gz`, not generic sunxi). `8821cu` is Realtek's GPL vendor driver imported in-tree (`drivers/staging/rtl8821cu/`, `CONFIG_RTL8821CU=m`, `intree:Y`; the public iLotusK9 BSP omits this driver); stock ships stripped `/lib/modules/5.4.61/8821cu.ko` + unstripped flat `/lib/modules/8821cu.ko` (`auto_run.sh` `insmod`s flat; OTAs update only the flat copy; now rebuilt byte-identically: [build audit](stock-bringup-rebuild.md), [packaging](../reverse-engineering/stock-kernel-modules-packaging.md)). The mainline size-proxy build uses `CONFIG_RTW88_8821CU` (Wi-Fi only, no BT; board/AP validation open: [mainline study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md)).

## Directory index

Reverse-engineering reports live in [`../reverse-engineering/`](../reverse-engineering/README.md); related: [`../REBUILDING-FROM-SOURCE.md`](../REBUILDING-FROM-SOURCE.md), [`../reverse-engineering/ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md).

- [`full-firmware-rebuild-tracker.md`](full-firmware-rebuild-tracker.md): L0–L4 rebuild status & toolchains.
- [`stock-bringup-rebuild.md`](stock-bringup-rebuild.md): bring-up build audit & reference hashes.
- [`byte-identical-bringup-gaps.md`](byte-identical-bringup-gaps.md): G01–G12 gap ledger.
- [`partition-map.md`](partition-map.md): canonical eMMC GPT layout (`mmcblk0p1`..`p7`) & brick tiers.
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md): Tina SDK vs FlashForge in `p6`.
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md): 5 stock upgrade triggers + cloud OTA + ReForge equivalents.
- [`device-overview.md`](device-overview.md): SoC, DRAM, peripherals, security summary.
- [`forge-x-boot-architecture.md`](forge-x-boot-architecture.md) · [`forge-x-camera.md`](forge-x-camera.md) · [`forge-x-overclock-and-ram-mods.md`](forge-x-overclock-and-ram-mods.md): forge-x boot/chroot, camera, OC & `+7,232 kB` Extra RAM.
- [`eboard-iap-bootloader.md`](eboard-iap-bootloader.md): Eboard 64-KiB IAP (`0x08000000`), `115200 8E1` XMODEM-1K, `BKP_DR1 == 0x1234`, N32G455 manuals.
- [`usb-serial-kmod.md`](usb-serial-kmod.md): out-of-tree USB-serial kmods (`ftdi_sio`/`ch341`/`pl2303`) for 5.4.61 BSP.
- [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md): T113-S3 (128 MB) → T113-S4 (256 MB) swap, FEL wiring, 256 MB `boot0`.
- `stock-kernel-config-5.4.61.txt.gz` (1,017 `CONFIG_` lines), `running-unit-probe.txt` (`uname`, cmdline, `lsmod`), `stock-*.json` (verification proofs).
