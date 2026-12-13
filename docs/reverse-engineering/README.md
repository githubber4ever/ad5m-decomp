# Stock firmware reverse-engineering

> **For a consolidated security-findings view across all the docs in this folder —
> 15 findings with severity + closure status per ReForge deployment mode — see
> [`security-findings.md` in `maci0/reforge`](https://github.com/maci0/reforge/blob/main/docs/security-findings.md).** This README indexes the
> per-component RE notes that the security doc draws from.

Finding reports from reverse-engineering the **stock FlashForge AD5M Pro firmware** — primarily the
non-stripped QT4 UI app `firmwareExe` (`/opt/PROGRAM/software/5.1.4/`) plus the stock Klipper
config. All findings were verified against the on-device binary (`arm-linux-gnueabi` toolchain:
`readelf -sW`, `c++filt`, `objdump -d`, `strings`). Companion device/platform reference:
[`../board-notes/`](../board-notes/README.md) (device-overview, forge-x boot, kernel config).

## firmwareExe (stock UI app)
- [firmwareexe-reverse-engineering.md](stock-ui/firmwareexe-reverse-engineering.md) — overview, architecture, security summary.
- [gdb-firmwareexe-injection.md](stock-ui/gdb-firmwareexe-injection.md) — drive the UI from shell via gdb method-injection.
- [firmwareexe-local-print-api.md](stock-ui/firmwareexe-local-print-api.md) — Klippy socket `/tmp/uds` (ETX-framed) + print g-code.
- [firmwareexe-orcaserver-lan-api.md](stock-ui/firmwareexe-orcaserver-lan-api.md) — LAN HTTP API (:8898).
- [firmwareexe-lan-protocol-and-crypto.md](stock-ui/firmwareexe-lan-protocol-and-crypto.md) — raw TCP 8899, UDP discovery, crypto/keys.
- [firmwareexe-cloud-command-surface.md](stock-ui/firmwareexe-cloud-command-surface.md) — MQTT/NIM remote-control surface.
- [firmwareexe-cloud-rest-and-oss.md](stock-ui/firmwareexe-cloud-rest-and-oss.md) — cloud REST catalog + Alibaba OSS upload.
- [firmwareexe-ota-update.md](stock-ui/firmwareexe-ota-update.md) — OTA path (MD5-only, unsigned).
- [firmwareexe-network-wifi.md](stock-ui/firmwareexe-network-wifi.md) — wifi/eth/AP/static via shell-outs.
- [firmwareexe-filesystem-and-system.md](stock-ui/firmwareexe-filesystem-and-system.md) — ffsdk, filesystem map, USB, PWM, display.
- [firmwareexe-ui-classes.md](stock-ui/firmwareexe-ui-classes.md) — Keyboard/Language/Scanner/Guider/dialogs/QR.

## Stock Klipper config
- [ad5m-pro-klipper-hardware-config.md](ad5m-pro-klipper-hardware-config.md) — complete pin map / printer.cfg
  (cross-validated against firmwareExe 5.1.4, factory 3.1.3, and the forge-x live config).

## Stock kernel / modules / SoC
- [stock-kernel-genealogy.md](stock-kernel-genealogy.md) — **start here for the kernel
  lineage:** mainline 5.4 → Allwinner sun8iw20 BSP fork → Tina-Linux → **T113-Linux-Auto-v1.1**
  (automotive SDK) → FF build. Exact Wi-Fi driver (RTL8821CU v5.12.0), the sunxi subsystems on
  top of base Tina, and the **public-vs-NDA boundary**.
- [stock-kernel-modules-packaging.md](stock-kernel-modules-packaging.md) — how FF packages
  and loads kernel modules: standard `/lib/modules/5.4.61/` kbuild layout + a flat duplicate
  of `8821cu.ko` at `/lib/modules/8821cu.ko` (insmod'd by `auto_run.sh`); the unstripped
  DWARF is a build-pipeline artifact, not a runtime gdb capability.
- [stock-kernel-byte-identical-build.md](stock-kernel-byte-identical-build.md) — **reference
  method** for reproducing the stock `Image` host-only from public source (Linaro GCC 5.3.1 +
  exact build path). See also [`stock-kernel-build-id-provenance.md`](stock-kernel-build-id-provenance.md)
  and the [bringup audit](../board-notes/stock-bringup-rebuild.md). The dated
  experiment + dead-driver audit lives in `maci0/reforge` at
  [`2026-06-04-byte-identical-kernel-reproduction.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-byte-identical-kernel-reproduction.md);
  for the mainline alternative see [`2026-06-01-t113-mainline-kernel-support.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-01-t113-mainline-kernel-support.md).
- [stock-kernel-build-id-provenance.md](stock-kernel-build-id-provenance.md) — GNU `ld 2.25` SHA-1 build-ID provenance and link-time `--build-id` verification.
- [kallsyms-symbol-diff.md](kallsyms-symbol-diff.md) — full ours-vs-stock kallsyms symbol-set classification (the data behind the byte-identical +236 B kallsyms delta).

## Stock firmware releases & MCU
- **Per-version firmware changelog + the archive itself** live in
  [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) — `analysis/stock-fw-changelog.md`
  (artifact-grounded changelog of every downloadable release, Pro 2.3.1 → 5.2.0 and 5M 3.1.3 →
  5.2.0, with the per-version software/kernel/library/control fingerprint) backed by `firmware-manifest.tsv` (sha256 + fingerprints) and
  `fetch-all-firmware.sh`. The blobs are archived there, not in this repo.
- [ad5m-mcu-firmware-and-config.md](ad5m-mcu-firmware-and-config.md) — the N32G455 MCU firmware
  (Klipper v11/v13) + config baselines.

## The full stock picture — companion locations
Stock-firmware analysis spans several layers; this folder is the *binary/RE* layer. Its companions:
- **Hardware/platform** → [`../board-notes/`](../board-notes/README.md): partition map, stock-rootfs
  provenance (Tina vs FF), the five firmware-upgrade paths, device overview, stock kernel config.
- **Dated investigations (ReForge OS)** → [`docs/research/` in `maci0/reforge`](https://github.com/maci0/reforge/blob/main/docs/research/README.md): T113 mainline-kernel
  support, BSP rebuild, recovery-image landscape.
- **Firmware archive + version changelog + checksums** → [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive).
- **Full-eMMC recovery images + procedures** → [`tools/recovery/` in `maci0/reforge`](https://github.com/maci0/reforge/blob/main/tools/recovery/recovery-sources.md).

## Related (not stock-fw RE)
- [`../board-notes/device-overview.md`](../board-notes/device-overview.md) — hardware/stack inventory + consolidated security findings.
- [`../board-notes/forge-x-boot-architecture.md`](../board-notes/forge-x-boot-architecture.md) — the forge-x **mod** boot/chroot stack.
- [`ad5m-mcu-firmware-and-config.md`](ad5m-mcu-firmware-and-config.md) — MCU firmware (v11/v13, N32G455) + config diff vs mods.
- Cedar VE encode investigation (`lab/venc-scratch/`, `lab/venc-vendor/` in `maci0/reforge`): the T113-S3 has no H.264 encoder (HW JPEG/MJPEG works); stock uses x264 software. Final finding: [`2026-06-04-cedar-ve-encode-and-camera-fw.md`](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md).
