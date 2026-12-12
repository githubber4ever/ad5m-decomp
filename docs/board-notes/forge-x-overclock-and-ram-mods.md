# Forge-X Hardware Tuning: CPU/eMMC Overclocking & Extra RAM Discoveries

Documents the hardware-tuning discoveries implemented in **Forge-X** ([`DrA1ex/ff5m`](https://github.com/DrA1ex/ff5m), `t113-profilectl` / `fgx-fdt`) and [`mlengle/ad5m-extra-ram`](https://github.com/mlengle/ad5m-extra-ram), alongside the physical 256 MB SoC swap documented in [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md).

---

## 1. CPU Overclocking (`1008 MHz` stock → up to `1392 MHz`)

### Why Stock Runs Locked at 1008 MHz
On stock AD5M firmware (`sunxi.dtb`, SHA-256 `27501dc48c5ad4c71e3a12742e3ef2a162d6a2d8285bbbac82488c7fade79e21`), the `vdd-cpu` regulator never registers in Linux, so **no `cpufreq` policy exists**. The dual Cortex-A7 cores remain pinned at U-Boot's initial boot clock of **1008 MHz** (observable only via `/sys/kernel/debug/clk/clk_summary` under `cpux`).

### How Forge-X Unlocks `cpufreq` & Overclocking
Forge-X's `t113-profilectl` + `fgx-fdt` patch the loaded `sunxi.dtb` to switch the CPU voltage regulator to **`sunxi-pwm-regulator`**, enabling Linux `cpufreq` scaling and a custom OPP table (with a **1008 MHz** thermal cooling floor):

| Profile Alias | Accepted Aliases | Exact Clock | Status / Notes |
|---|---|---:|---|
| `stock` | — | **1008 MHz** | U-Boot boot clock; no `cpufreq` policy registered |
| `1.1` | `1.10`, `1104` | **1104 MHz** | Managed OPP via `sunxi-pwm-regulator` |
| `1.15` | `1152` | **1152 MHz** | Managed OPP |
| `1.2` | `1.20`, `1200` | **1200 MHz** | Managed OPP (Allwinner T113-S3 rated nominal max) |
| `1.25` | `1248` | **1248 MHz** | Mild overclock |
| `1.3` | `1.30`, `1296` | **1296 MHz** | Overclock |
| `1.35` | `1344` | **1344 MHz** | Overclock |
| `1.4` | `1.40`, `1392` | **1392 MHz** | **Experimental** (`experimental-known-unstable-on-one-sample`) |

---

## 2. eMMC Bus Overclocking (`25 MHz` stock → up to `150 MHz` / `6×`)

Stock AD5M firmware leaves the onboard eMMC controller (`sdc2`) capped at **25 MHz** (`1×`). Forge-X detects the installed eMMC chip's hardware family (`hs2001v8` at 1.8 V vs `legacy3v3` at 3.3 V) and patches the DTB `max-frequency` and capability properties (`mmc-hs200-1_8v`, `mmc-ddr-1_8v`):

### Family A: `hs2001v8` (1.8 V HS200-capable eMMC)
| Profile ID | Bus Mode | Clock | Relative Gain | DTB Capabilities Removed | Negotiated Timing |
|---|---|---:|---:|---|---|
| `stock` (`25`) | HS200 | 25 MHz | **1×** | *(none)* | `9` (1.8 V) |
| `hs52` | HS52 | 50 MHz | **2×** | `mmc-hs200-1_8v`, `mmc-ddr-1_8v` | `1` (1.8 V / 3.3 V) |
| `50` | HS200 | 50 MHz | **2×** | *(none)* | `9` (1.8 V) |
| `ddr52` | DDR52 | 50 MHz (DDR) | **4×** | `mmc-hs200-1_8v` | `8` (1.8 V / 3.3 V) |
| `100` | HS200 | 100 MHz | **4×** | *(none)* | `9` (1.8 V) |
| `150` | HS200 | 150 MHz | **6×** | *(none)* | `9` (1.8 V) |

### Family B: `legacy3v3` (3.3 V Legacy eMMC)
| Profile ID | Bus Mode | Clock | Relative Gain | DTB Capabilities Removed | Negotiated Timing |
|---|---|---:|---:|---|---|
| `stock` (`25`) | Legacy | 25 MHz | **1×** | `mmc-hs200-1_8v`, `mmc-ddr-1_8v` | `0` (3.3 V) |
| `50` | HS52 | 50 MHz | **2×** | `mmc-hs200-1_8v`, `mmc-ddr-1_8v` | `1` (3.3 V) |
| `ddr52` | DDR52 | 50 MHz (DDR) | **4×** | `mmc-hs200-1_8v` | `8` (3.3 V / 1.8 V) |

---

## 3. Software Extra RAM (`+7,232 kB` / `~7.1 MiB` Reclaimed)

Discovered by [`mlengle/ad5m-extra-ram`](https://github.com/mlengle/ad5m-extra-ram) and integrated directly into Forge-X (`t113-profilectl` **EXTRA RAM** toggle) and zmod 1.7+.

### Where the ~7.1 MiB Comes From
Stock `sunxi.dtb` `/memreserve/` reserves **~8 MiB** of physical DRAM for two subsystems that stock AD5M Linux never uses:

| Reserved Region | Stock Size | Actually Needed? | Extra RAM Action |
|---|---:|---|---|
| **HiFi4 DSP0** (`boot_dsp0`) | **1 MiB + 64 KiB** (`1,088 kB`) | **No** — audio goes through Linux; DSP0 is unused | Skip `boot_dsp0` in U-Boot & drop DSP `/memreserve/` |
| **OP-TEE `TEE_RAM`** | **1 MiB** (`1,024 kB`) | **Yes** — required for PSCI CPU on/off & system reboot (removing it freezes the board) | **Kept** (verified at boot) |
| **OP-TEE Shared Memory (SHM)** | **2 MiB** (`2,048 kB`) | **No** — stock kernel has no OP-TEE client driver | Reclaimed |
| **OP-TEE Trusted App (TA) RAM** | **4 MiB** (`4,096 kB`) | **No** — no TAs are loaded | Reclaimed |
| **Total Reclaimed** | — | — | **`+7,232 kB` (~7.06 MiB)** |

### Measured Impact
| Board Variant | Stock `MemTotal` | With Extra RAM | Gain |
|---|---:|---:|---|
| **128 MB T113-S3 (stock)** | `110,404 kB` | **`117,636 kB`** | **`+7,232 kB`** (+24–35% typical `MemAvailable` during printing) |
| **256 MB T113-S4 (modded)** | `240,352 kB` | **`247,584 kB`** | **`+7,232 kB`** |

> **Important safety note:** Because Extra RAM modifies the U-Boot boot command (skipping `boot_dsp0`) and `/memreserve/` DTB entries, Forge-X enforces a one-shot trial boot with automatic fallback and warns users to **disable Extra RAM / restore stock hardware tuning before flashing stock firmware**.

---

## 4. Hardware 256 MB RAM Upgrade (T113-S3 → T113-S4 SoC Swap)

For doubling physical DRAM from **128 MB → 256 MB**, the community swaps the stock **T113-S3** TQFP package for the pin-compatible **T113-S4** (`T113M4020DC0`) with 256 MB in-package DDR3, paired with a 256 MB `boot0` SPL and a buzzer PWM DTB fix (and optionally combined with Extra RAM above for `247,584 kB` `MemTotal`). See [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md) for full hardware, FEL, and flashing details.

---

## 5. Trial-Boot & Rollback Safety Model (`t113-profilectl`)

Forge-X's tuning contract (`openwiki/workflows/recovery-tuning-contract.md`) protects against bricking from unstable CPU/eMMC/Extra-RAM settings:
1. **Immutable backup:** Before the first mutation, `t113-profilectl` snapshots `fw_printenv` + raw boot/env partitions into `/data/.forge-x-overclocking/profile/original/` with `SHA256SUMS`.
2. **One-shot candidate boot:** Any new CPU, eMMC, or Extra RAM profile arms a **one-shot** U-Boot trial that restores the previous confirmed boot command before booting the candidate. If the board crashes or hangs, a power cycle automatically reverts to the last confirmed profile.
3. **Runtime verification:** On boot, `verify` checks actual `cpufreq` clock, eMMC `ios` timing/voltage/clock, `MemTotal` / live reservations, and scans `dmesg` for fatal MMC/I/O errors before allowing the user to confirm the profile.
