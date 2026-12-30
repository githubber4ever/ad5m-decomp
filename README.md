<p align="center">
  <a href="https://maci0.github.io/ad5m-decomp/"><img src="docs/assets/hero.svg" width="100%" alt="Rebuilding the AD5M firmware, byte for byte. The printer's main application drawn as a chip: colored cells are matched (same instructions, addresses not compared), hatched cells are not matched yet."></a>
</p>

# AD5M stock firmware decompilation

Clean-room source reconstruction of the FlashForge Adventurer 5M / 5M Pro stock firmware and OS image for Allwinner T113-S3 (R528, `sun8iw20`), targeting byte-for-byte parity with factory files. Bootloaders, kernel, secure OS, DSP, and MCU firmware meet that goal; `firmwareExe` is at 98.92% matched functions. ([ReForge OS](https://github.com/maci0/reforge), a replacement OS, is a separate project.)

**[Explore the firmware atlas](https://maci0.github.io/ad5m-decomp/)**: interactive chip map of `firmwareExe`, runnable state machines, and storage/memory maps.

## Progress

| Part | Role | Rebuilt | State |
|---|---|---:|---|
| [`firmwareExe`](lab/firmwareexe-rebrew/README.md) | Touchscreen UI, cloud, Wi-Fi, camera, OTA, Klipper bridge | 18,784 / 18,989 funcs (98.92%) | In progress (205 left) |
| [First-party tools](lab/tools-rebrew/README.md) | Buzzer, UART diagnostics, MCU flashers, supervisor | 271 / 271 funcs | Complete |
| [OP-TEE](lab/optee-rebrew/README.md) | Secure boot, crypto, keybox, standby | 300,248 / 300,248 B | Complete |
| [Motion MCUs](lab/mcu-rebrew/README.md) | Klipper v0.11 on mainboard & extruder board | 72,420 / 72,420 B | Complete |
| [Extruder bootloader](lab/eboard-iap-rebrew/README.md) | Factory 64-KiB serial IAP bootloader | 9,356 / 9,356 B | Complete |
| [HiFi4 DSP](lab/dsp-rebrew/README.md) | FreeRTOS audio core firmware (unused at runtime) | 261,240 / 261,240 B | Complete |

By size, `firmwareExe` is at `2,970,216 / 3,559,576 B` of `.text` (83.44%): `4,138` EXACT (every byte identical) and `14,646` RELOC (identical instructions, addresses uncompared, so a call target or string can still be wrong; [operand audit](lab/firmwareexe-rebrew/README.md#what-reloc-does-not-check) checks 6,945 functions). Full boot-chain/OS status: [status tracker](docs/board-notes/full-firmware-rebuild-tracker.md).

<details>
<summary>Targets, toolchains and checks</summary>

- [`lab/firmwareexe-rebrew/`](lab/firmwareexe-rebrew/README.md): `/opt/PROGRAM/firmwareExe` (9.95 MB, unstripped `.symtab`), Linaro GCC 4.9.4 (`4.9-2017.01`), Qt 4.8.6, `eglibc 2.19`. 945/945 TUs compile; 7,015 linked funcs (`1,793,812 B`) spliced into stock (keeping stock operands where ours differ → SHA-256 `7cb00b58…` by construction); 29/29 `DT_NEEDED` satisfied.
- [`lab/tools-rebrew/`](lab/tools-rebrew/README.md): `play` 106/106, `serial-test` 24/24, `NationsCommand` 78/78 (mainboard `/dev/ttyS5`), `IAPCommand` 26/26 (extruder `/dev/ttyS1`), `ffstartup-arm` 37/37: all EXACT (5/5 binaries; Linaro 4.9.4 + Go `1.10.4` `GOARM=5`).
- [`lab/optee-rebrew/`](lab/optee-rebrew/README.md): `optee.bin` (`300,248 B`, 0 diffs, `7ccd7a54…`) + `standby.bin` (`8,400 B`), 1,229/1,229 `.ARM.exidx`, 7/7 sections, 0 warnings (Linaro GCC 5.3.1).
- [`lab/mcu-rebrew/`](lab/mcu-rebrew/README.md): unified `#ifdef` Klipper v0.11.0 tree (`gcc-arm-none-eabi 10.3-2021.10`, `-O2 -fno-shrink-wrap -ffixed-r10`, N32G45x SDK): Mainboard `Mainboard-20230831.bin` (`38,812 B`, 334/334, `8b5d42a7…`), Eboard `Eboard-20231012.hex` (`33,608 B`, 300/300, `fd56bf0b…`), plus clean-room GCC `eboard_iap_64k.bin` (`1,260 B` padded to 64 KiB).
- [`lab/eboard-iap-rebrew/`](lab/eboard-iap-rebrew/README.md): `ad5mpro_eboard_bootloader.elf` @ `0x08000000` (`9,356 B` active / 64-KiB SWD dump, 0 diffs, `8b28b92a…`, 63/63 C + 16/16 RT, `SP=0x20002908`, `Reset=0x080001ad`, XMODEM-1K over `USART1` DMA, `BKP_DAT1 == 0x1234` bypass; Keil ARMCC 5.06u6 under Wine).
- [`lab/dsp-rebrew/`](lab/dsp-rebrew/README.md): `dsp0.elf` (`261,240 B`) + `dsp0.part` (1 MiB) in `p5`; 31/31 sections, 58/58 kernel C funcs, 12/12 checks (Cadence XCC 14.04 `RI-2020.4`, `aw_axi_cfg0`).

</details>

![AD5M stock firmware stack in boot order, with the reconstruction state of each part](docs/assets/stack-architecture.svg)

Stock MCUs run Klipper v0.11 (ReForge's Klipper 13 is a separate upgrade).

## Quickstart: rebuild from source

Builds and verifies a 7.8 GB (`7,818,182,656 B`) sparse eMMC image; full walkthrough, toolchain URLs, checksums, and pins in [`docs/REBUILDING-FROM-SOURCE.md`](docs/REBUILDING-FROM-SOURCE.md). Pass `--dry-run` to `build-stock-{bootchain,rootfs}.sh` to preview without toolchains.

```bash
# 0. Submodules, Qt 4.8.6 headers, tools (+ optional L0-L4 cross-toolchains)
make setup
make setup-toolchains

# 1. L0/L1/p1/p2/p3 (DTBs, env, boot0, 2023/2025 U-Boot, OP-TEE, TOC1s, reserved-gpt, boot-resource)
tools/build/build-stock-bootchain.sh --boot0-commit-label 5224261 --stock-layout -o build/stock-os/bootchain

# 2. L2 BSP Linux 5.4.61 uImage + 8821cu.ko, p5 HiFi4 DSP0
STOCK_UIMAGE=/path/to/stock-uImage tools/build/build-bsp-kernel-stock.sh \
  downloads/longan-t113-linux-5.4.tar.gz downloads/8821cu-20210118.tar.gz \
  /path/to/stock-Image /path/to/stock-8821cu.ko build/stock-os/kernel
python3 lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/stock-os/dsp0

# 3. L3 stock-ABI Buildroot rootfs (p6) + factory UDISK skeleton (p7)
tools/build/build-stock-rootfs.sh --model ad5m-pro --generate-splashes --with-udisk -o build/stock-os/rootfs

# 4. Assemble & verify 7,818,182,656 B sparse eMMC image + Backup GPT
python3 tools/build/build-stock-disk-image.py \
  --reserved-gpt build/stock-os/bootchain/reserved-gpt.bin \
  --boot-resource build/stock-os/bootchain/boot-resource.part \
  --env build/stock-os/bootchain/env.bin \
  --env-redund build/stock-os/bootchain/env-redund.bin \
  --boot-part build/stock-os/boot.part \
  --dsp0 build/stock-os/dsp0/dsp0.part \
  --rootfs build/stock-os/rootfs/rootfs.ext4 \
  --udisk build/stock-os/rootfs/udisk.ext4 \
  -o build/stock-os/ad5m-stock.img
python3 tools/build/build-stock-disk-image.py --verify build/stock-os/ad5m-stock.img
```

Flashing and recovery (USB, FEL, MCU, UART, SWD): [`docs/FLASHING-AND-RECOVERY.md`](docs/FLASHING-AND-RECOVERY.md). On-hardware boot verification is still open (G12).

## Storage, memory, and hardware notes

![7.8 GB eMMC and external N32G455 MCU flash layout, drawn to scale](docs/assets/emmc-partition-map.svg)

![Allwinner T113-S3 and Nationstech N32G455 memory and MMIO map](docs/assets/memory-mmio-map.svg)

- [Forge-X overclocking and extra RAM](docs/board-notes/forge-x-overclock-and-ram-mods.md): CPU `1008→1392 MHz` (`sunxi-pwm-regulator`), eMMC `25→150 MHz` (`6×`), `+7,232 kB` RAM reclaiming DSP0 + unused OP-TEE SHM/TA (1 MiB `TEE_RAM` kept).
- [256 MB RAM SoC swap](docs/board-notes/t113-s4-256mb-ram-upgrade.md): T113-S3 (128 MB) → pin-compatible T113-S4 (`T113M4020DC0`, 256 MB), FEL wiring, 256 MB `boot0`.

## Repository layout

| Path | Contents |
|---|---|
| [`lab/`](lab/README.md) | Rebrew labs above + stock image/UI analysis helpers |
| [`third_party/`](third_party/README.md) | Pinned shallow submodules (`qt` 4.8.6, `aliyun-oss-cpp-sdk`, `paho.mqtt.c` v1.3.13, `paho.mqtt.cpp` v1.2.0, `zlib` 1.2.11, `libqrencode` 4.0.2, `rtmpdump`, `klipper` 0.11.0, `n32g45x-sdk`) |
| [`vendor/`](vendor/README.md) | Clean-room OP-TEE sources/patches, kernel stock patches, GCC runtime sources |
| [`tools/`](tools/README.md) | Build/pack scripts (`tools/build/`), atlas site (`tools/atlas/`), diagram renderer ([`render-diagrams.py`](tools/docs/render-diagrams.py)) |
| [`br-external/board/ad5m/stock/`](br-external/board/ad5m/stock/README.md) | Stock DTBs, U-Boot env, stock-ABI Buildroot defconfig, rootfs overlay |
| [`docs/`](docs/README.md) | [Rebuilding](docs/REBUILDING-FROM-SOURCE.md), [board notes](docs/board-notes/README.md), [reverse engineering](docs/reverse-engineering/README.md), [rebuild tracker](docs/board-notes/full-firmware-rebuild-tracker.md), [OS rebuild plan](docs/plans/2026-12-11-full-stock-os-rebuild-plan.md) |
| [`tests/`](tests/README.md) | `pytest` release suites and QEMU guest fixtures (`tests/release/`) |

Related: [`maci0/reforge`](https://github.com/maci0/reforge) (replacement OS) · [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) (29 official OTAs through 5.2.0) · [`maci0/rebrew`](https://github.com/maci0/rebrew) (matching toolkit). Independent project, not affiliated with FlashForge.
