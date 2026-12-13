# Board Notes — FlashForge AD5M Pro (Allwinner T113-S3)

Device/platform reference captured from the live unit (`root@192.168.0.158`, hostname
`kunos`): hardware inventory, the forge-x mod boot stack, and the raw kernel artifacts the
Plan 5 kernel + U-Boot + genimage work extracts parameters from. **Reference — not shipped.**

## Captured artifacts (this dir)

- [`partition-map.md`](partition-map.md) — **canonical eMMC partition layout**
  (GPT offsets, sizes, filesystems, mountpoints, brick-safety tier for each
  of the 7 partitions). The single source of truth for "what's at
  `mmcblk0pN`".
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md) — **what's part of
  the Allwinner Tina SDK base vs what FlashForge added** in the stock
  `mmcblk0p6` rootfs. Per-directory breakdown of `/opt`, `/etc`, `/usr/bin`,
  etc. Reference for the Mode 3 (full-replacement) rootfs design.
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md) — **where each of the
  five distinct stock firmware-upgrade paths is triggered from**: USB `.tgz`,
  USB bare `flashforge_init.sh`, MCU firmware (`Update` flag), host software
  subpackage, kernel/library subpackage, plus the cloud OTA flow. Maps each
  stock path to its ReForge equivalent.
- [`device-overview.md`](device-overview.md) — hardware inventory (SoC,
  DRAM, peripherals).
- `stock-kernel-config-5.4.61.txt.gz` — the **exact stock kernel `.config`** (`/proc/config.gz`,
  1017 `CONFIG_` lines). The slim-down baseline for `reforge_t113_defconfig`.
- `running-unit-probe.txt` — uname, cmdline, lsmod.

## Kernel cmdline (stock)

```
earlycon=uart8250,mmio32,0x05000000 clk_ignore_unused initcall_debug=0
console=ttyS3,115200 loglevel=4 root=/dev/mmcblk0p6 init=/init
partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:env-redund@mmcblk0p3:boot@mmcblk0p4:dsp0@mmcblk0p5:rootfs@mmcblk0p6:UDISK@mmcblk0p7
cma=16M snum= mac_addr= wifi_mac= bt_mac= specialstr= gpt=1
androidboot.hardware=sun8iw20p1 boot_type=1 androidboot.boot_type=1
uboot_message=2018.05-g2a24076-dirty(04/18/2025-11:25:23)
disp_reserve=1536000,0x448ee000 androidboot.dramsize=128
```

## Derived facts

| Fact | Value | Relevant to |
|---|---|---|
| Console UART | `ttyS3` @ 115200, base `0x05000000` | kernel console, U-Boot stdout |
| Root partition | `mmcblk0p6` (rootfs), ext4 | genimage, fstab |
| Data partition | `mmcblk0p7` (UDISK / `/data`) | genimage, fstab |
| Reserved | `p5 = dsp0` — HiFi4 DSP firmware | partition map; leave intact |
| CMA | 16 MB | display/DMA; kernel `cma=` |
| DRAM | **128 MB** | U-Boot DRAM init, RAM budget |
| Display reserve | `1536000 @ 0x448ee000` | framebuffer / DRM |
| SoC id | `sun8iw20p1` | DT compatible, U-Boot board |
| Vendor U-Boot | **2018.05** (vendor fork) | mainline replacement remains planned; see the [rebuild audit](stock-bringup-rebuild.md) for the stock reproduction |
| Loaded modules | only `8821cu` (RTL8821CU wifi/BT) | mainline `CONFIG_RTW88_8821CU` replaces it (see notes) |

## Notes

- Stock kernel is essentially monolithic (one loaded vendor Wi-Fi module). When building
  `reforge_t113_defconfig` from mainline-LTS, the captured stock `.config` is the
  authoritative list of which subsystems/drivers this board actually uses — start
  from a board-minimal config and cross-check against it, rather than shipping a
  generic sunxi defconfig.
- `8821cu` (RTL8821CU) is **Realtek's GPL vendor driver** (distinct from
  mainline `rtw88`). The Allwinner T113-Linux-Auto SDK imports the
  Realtek source into the kernel tree at `drivers/staging/rtl8821cu/` and wires it
  via `CONFIG_RTL8821CU=m`, so the kernel build produces `8821cu.ko` as an in-tree
  module (`modinfo` says `intree:Y`). FF installs it twice: a stripped copy at the
  standard kbuild path `/lib/modules/5.4.61/8821cu.ko`, and a debug-info-retaining
  flat copy at `/lib/modules/8821cu.ko` that `auto_run.sh` `insmod`s explicitly
  (the OTA only refreshes the flat copy). The public iLotusK9 BSP snapshot lacks
  `drivers/staging/rtl8821cu/`, but the separate pinned reconstruction now builds
  the deployed flat module byte for byte. See the [current build audit](stock-bringup-rebuild.md)
  for source pins, exact comparison and validation limits. Packaging analysis:
  [`../reverse-engineering/stock-kernel-modules-packaging.md`](../reverse-engineering/stock-kernel-modules-packaging.md).
  The mainline size proxy selects `CONFIG_RTW88_8821CU` (rtw88 family) for Wi-Fi
  and omits Bluetooth. Driver availability does not establish AD5M board or
  access-point validation. See the
  [mainline build study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md) in `maci0/reforge`.
- The `dsp0@p5` partition holds HiFi4 DSP firmware loaded by U-Boot. Both `dsp0.elf`
  (261,240 B) and `dsp0.part` (1 MiB) now reproduce 100% byte-identically from source.
  See [`lab/dsp-rebrew/README.md`](../../lab/dsp-rebrew/README.md).

---

## Documentation index

This dir holds **device/platform reference**, **rebuild tracking**, and **machine-readable proof JSONs**. The **stock-firmware reverse-engineering finding
reports** (`firmwareExe` analysis + the stock Klipper pin map + kernel provenance) live in
[`../reverse-engineering/`](../reverse-engineering/README.md).

### Rebuild Tracking, Hardware & Mod Architecture (this dir)
- [`full-firmware-rebuild-tracker.md`](full-firmware-rebuild-tracker.md) — live ✅/🔄/❌ completion status across all layers (L0 → L4) with toolchains.
- [`stock-bringup-rebuild.md`](stock-bringup-rebuild.md) — historical stock bring-up source-build audit and reference hashes.
- [`byte-identical-bringup-gaps.md`](byte-identical-bringup-gaps.md) — byte-identity gap ledger (G01..G12) and closure criteria.
- [`partition-map.md`](partition-map.md) — canonical eMMC GPT partition layout (`mmcblk0p1`..`p7`).
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md) — Tina SDK base vs FlashForge additions in `p6`.
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md) — the five stock firmware-upgrade paths.
- [`device-overview.md`](device-overview.md) — hardware/stack inventory + security summary.
- [`forge-x-boot-architecture.md`](forge-x-boot-architecture.md) — the forge-x mod boot/chroot/service stack.
- [`forge-x-camera.md`](forge-x-camera.md) — the mod camera (`mjpg_streamer` MJPEG passthrough) + configuration.
- [`forge-x-overclock-and-ram-mods.md`](forge-x-overclock-and-ram-mods.md) — CPU/eMMC overclocking and `+7,232 kB` software Extra RAM analysis.
- [`eboard-iap-bootloader.md`](eboard-iap-bootloader.md) — Eboard 64-KiB IAP bootloader (`0x08000000`) research dossier, verified `115200 8E1` XMODEM-1K wire protocol, `BKP_DR1 == 0x1234` warm-reset bypass, and official Nationstech / NSING N32G455 datasheets & manuals.
- [`usb-serial-kmod.md`](usb-serial-kmod.md) — building out-of-tree USB-serial kmods (`ftdi_sio`/`ch341`/`pl2303`) against the 5.4.61 BSP.
- [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md) — pin-compatible T113-S3 (128 MB) → T113-S4 (256 MB) SoC swap, FEL wiring, and 256 MB `boot0`.
- `stock-kernel-config-5.4.61.txt.gz`, `running-unit-probe.txt`, `stock-*.json` — captured kernel config, unit probe, and machine-readable verification proofs.

### Related
- End-to-end build guide: [`../REBUILDING-FROM-SOURCE.md`](../REBUILDING-FROM-SOURCE.md).
- MCU firmware + config-baseline detail:
  [`../reverse-engineering/ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md).
