# AD5M vs AD5M Pro: stock firmware delta

Read-only analysis (blobs referenced by path + SHA-256).

**Summary:** Base AD5M and AD5M Pro share the same T113-S3 SoC, dual-MCU boards (`mcu` + `eboard`), Klipper `printer.base.cfg`, and `firmwareExe` codebase. They differ only in: (1) build-time model literal and UI skin in `firmwareExe`, (2) `MACHINE`+USB `PID` gate in `flashforge_init.sh`, and (3) runtime JSON flags in `/opt/config/Adventurer5M.json` (camera, filtration fans, dual filament sensors). All "Pro" Klipper objects exist in both; one ReForge image serves both.

## Evidence sources

- Base 5M pristine 3.1.3 rootfs: `tools/recovery/archive/Adventurer5M-factory.tar.xz` (`06375d…632e1`, ghzserg); `opt/PROGRAM/software/3.1.3/firmwareExe` (`53ef28ff…bf9a4`).
- Pro OTAs 3.1.3/5.0.3/5.1.2/5.1.4: `fw-analysis/pro-<ver>.tgz` (`software-<ver>.tar.xz`; `fw-analysis/sw-3.1.3/firmwareExe` `473c0aa2…266c76`, `fw-analysis/sw-5.1.2/firmwareExe` `ce817fc5…34cf081`).
- Pro golden rootfs: `tests/qemu-harness/build/stock-clean-rootfs.ext4` (forge-x-modified: `printer.cfg` includes `./mod/config/stock.cfg` & `./mod_data/user.cfg`, relocates `heater_bed`, adds `controller_fan driver_fan`, removes `chamber_led`/`pcb_fan`, changes servo `initial_angle` 90→115). There is no separate 'Pro' `printer.base.cfg` in any locally available pristine artifact; because `software-*.tar.xz` OTAs omit printer configs, the like-for-like delta uses pristine base-5M factory cfg + same-version 3.1.3 `firmwareExe` string diff.
- ReForge overlay: `br-external/board/reforge/rootfs-overlay/etc/reforge/printer.base.cfg`.

## 1. Hardware, MCU, and Klipper config

Both models are dual-MCU (`[mcu]` `/dev/ttyS5` mainboard + `[mcu eboard]` `/dev/ttyS1` toolhead @ 230400 baud; `eboard` is NOT Pro-only) with identical `control-2.2.3` MCU firmware (`Mainboard.bin` + `Eboard.hex`), TMC2209 currents (`sense_resistor: 0.10`: X/Y `0.9`, Z `0.6`, E `0.8`), and endstops (X `!eboard:PA15`, Y `!eboard:PB11`, Z `PB15`). No Klipper object is Pro-only; all objects below exist in the pristine base-5M config (`printer.base.cfg`; `[extruder]` in `printer.cfg`):

| Capability | Klipper object / pins (base-5M stock) | Model difference |
|---|---|---|
| Volume / Hotend | CoreXY `±125` X/Y, `230` Z (220×220×220 class), mesh `±105`; `[extruder]` (in `printer.cfg`) `max_temp 350`, `rot 4.7`, `0.4-300` | Identical |
| Chamber fan / heater | `[fan_generic chamber_fan]` `PC6` hw_pwm + `enable_pin: PC7`; no `[heater_chamber]` (only error string) | Passive enclosure on both |
| Filtration fans | `[fan_generic internal_fan]` `PB8`, `[fan_generic external_fan]` `PB6` | Gated by JSON `internalFan`/`externalFan`/`filterAir` |
| ADXL345 / Load cell / TVOC | `adxl345` `eboard:PA4`+sw-SPI; `MAX31856 weightValue` `PD5` (`PD6..8`, `W`); `MAX31865 tvocValue` `PD4` (`PE3..5`, `V`) | Identical |
| Filament / Probe / Power | Dual `e0_sensor !PB14` + `e1_sensor PE1`; `[probe] !PB4`, `level_h1..3` `PG2..4`, `servo my_servo PC9`; `btn_power !PC15`, `power_off PC14`, `clear_power_off PG1` | Dual sensors gated by JSON `{left,right}FilamentDetect` |
| Camera | `getCameraExist` + `mjpg-streamer` in both binaries | Populated on Pro (`cameraStatus:true`), absent on base 5M (`false`) |

## 2. Software, OTA gate, and feature flags

- **Single multi-model binary (3.1.3 diff):** Base hard-codes `Machine Type: Flashforge Adventurer 5M`, Pro `... 5M Pro`. Both ship both UI skins (`widgetADM`/`widgetADMPRO`, `*Pro.png` and base PNGs) and both open `/opt/config/Adventurer5M.json` (no `Adventurer5MPro.json`). The ~960-line string diff is compiler/RTTI noise and Pro icon names; cloud, camera, fan, `weightValue`, `tvocValue` strings are byte-identical.
- **OTA version map:** Kernel (`2.1.6`) and MCU (`2.2.3`) stay pinned across 3.1.3, 5.0.3, 5.1.2, 5.1.4; `library` moves `2.3.0` (3.1.3) → `2.5.0` (5.0.3–5.1.4); `software` tracks OTA version. Base 5M factory tar uses `software-3.1.3` + `control-2.2.3`.
- **OTA channel gate (`flashforge_init.sh`):** Authoritative model gate enforcing `MACHINE=Adventurer5MPro` + `PID=0024` against `$1`/`$2` (exits with `"Firmware does not match machine type."`; sets `SSID_NAME="Adventurer5M Pro"`; skipped if `/opt/screwflag` exists). Base 5M uses a different USB PID (both share log-zip password prefix `FFP0286`). Stock installer blocks cross-model flashing despite identical codebase.
- **JSON feature flags (`/opt/config/Adventurer5M.json`):** `cameraInfo.{cameraStatus,cameraVideo}`, `flashcloud.{flashCloudStatus,flashCloudServerUrl: https://cloud.sz3dp.com}`, `polarcloud.polarCloudStatus`, `network.*`, `webConsole` (`admin`/`ff123456`), `general.{filterAir,internalFan,externalFan,leftFilamentDetect,rightFilamentDetect,lcdProtect,ledStatus,buzzerStatus}`. Same cloud endpoints (`update.flashforge.com`, `cloud.sz3dp.com`, `api.fdmcloud.flashforge.com`, RTMP `115.231.29.49:2045`) and 3 templates (`Adventurer5M.json`, `guider3Ultra.json`, `ad5m.json`) appear in both.

## 3. Implication for ReForge

Ship one image and one `printer.base.cfg` (`br-external/board/reforge/rootfs-overlay/etc/reforge/printer.base.cfg` already holds the superset; its `position_max: 110.1` / `homing_speed: 25` / `second_homing_speed` are ReForge tuning, not a model split):
1. Treat camera, filtration fans, and `e1_sensor` as runtime-optional (do not hard-fail if absent).
2. Do not expose `[heater_chamber]` (neither model has active chamber heating).
3. Match `MACHINE`+`PID` (`Adventurer5MPro`/`0024` for Pro) only when emitting stock-OTA packages.
4. Do not split by build volume (~220×220×220 CoreXY) or hotend (300 °C single extruder).
