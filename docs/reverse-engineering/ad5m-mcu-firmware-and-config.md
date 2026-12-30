# AD5M MCU firmware (v11 / v13) and config baselines

Date: 2026-06-02 (revised 2026-06-04: stock config comes from 3.1.3 OTA tar root; 5.0.3/5.1.2/5.1.4 omit it). Complete 3-source pin map: [`ad5m-pro-klipper-hardware-config.md`](ad5m-pro-klipper-hardware-config.md).

Sources (authority order):
1. `pro-3.1.3.tgz` tar root (`./printer.cfg`, `./printer.base.cfg`, alongside `software-3.1.3`/`control-2.2.3`/`kernel-2.1.6`/`library-2.3.0`): only self-contained OTA carrying config (`pro-5.0.3`, `pro-5.1.2`, `ff-pro-5.1.2-factory`, `pro-5.1.4` omit it).
2. `tools/recovery/archive/Adventurer5M-factory.tar.xz` (`opt/config/{printer.cfg,printer.cfg.tmp,printer.base.cfg}`), `tools/recovery/golden.img.gz` (`p6:/opt/config/`), `reference/ad5m-factory-config/`: all byte-identical to (1).
3. Live forge-x (`192.168.0.158:/opt/config`), `xblax/flashforge_ad5m_klipper_mod`, `ghzserg/zmod`, Klipper `docs/Config_Changes.md` @ `v0.13.0`.

## 1. MCU firmware versions (v11 / v13) and stock config location

- Two Nationstech N32G455 MCUs @ 230400 baud: `mcu` (`/dev/ttyS5`), `eboard` (`/dev/ttyS1`). Native Klipper: v0.11 on FF5M/Pro (`?-20230317_182329-ubuntu20-virtual-machine`), v0.12 on AD5X; mods offer v0.13.
- `query_adxl345` note (corrected 2026-06-04, `2026-06-04-klipper-v0.11-fork-deltas.md` §3): `clock=%u` was added before v0.11.0 (`query_adxl345 oid=%c clock=%u rest_ticks=%u`), so all 105 MCU commands match from v0.11 to v0.13 (historical mismatch was v0.10).
- Stock `control-2.2.3.tar.xz`: `Mainboard-20230831.bin`, `Eboard-20231012.hex` (embedded build `20230317`), `NationsCommand`, `IAPCommand`, `mcu.img`.
- **xblax** auto-flashes v0.13 (host `v0.13.0-285`, single v13 config, auto-downgrades on uninstall/dual-boot); **ZMod** defaults to native v11/v12 with opt-in v13 (`UPDATE_MCU [FORCE=11/12/13]`, `klipper13=1` in `mod_data/variables.cfg`; revert: delete `klipper13=1` + power-cycle; single config; `FIX_UPDATE_MCU`/`FIX_KLIPPER`). **Coupling rule:** run `UPDATE_MCU` before flashing stock or removing a v13 mod.
- Extract config without eMMC reader: `tar -xf pro-3.1.3.tgz ./printer.cfg ./printer.base.cfg`. `ff-pro-unbrick.tgz:img/factory-config.raw` is a per-unit calibration blob, not Klipper; USB-serial `printer111.cfg` exists only in factory rootfs (`reference/ad5m-factory-config/printer111.cfg`). On-device `printer.cfg` includes `printer.base.cfg`, `./mod/config/stock.cfg`, overrides, `./mod_data/user.cfg`, and `SAVE_CONFIG`.

## 2. Load cell and TVOC implementation

- **Stock (v11) & ZMod** use vanilla Klipper sensor types + leveling H-pins:
  - `[temperature_sensor weightValue]`: `sensor_type: MAX31856`, `sensor_pin: PD5`, sw-SPI sclk/mosi/miso `PD6`/`PD7`/`PD8`, `gcode_id: W`
  - `[temperature_sensor tvocValue]`: `sensor_type: MAX31865`, `sensor_pin: PD4`, sw-SPI sclk/mosi/miso `PE3`/`PE4`/`PE5`, `gcode_id: V`
  - `[output_pin level_h1/h2/h3/level_clear]` + `[probe] pin: !PB4`, `z_offset: -0.25` (set `z_offset` explicitly; only the FlashForge fork defaults it)
- **xblax (v13)** uses custom out-of-tree modules (`[flashforge_loadcell]`/`[flashforge_tvoc]`, `sensor_type: flashforge_{loadcell,tvoc}`).

ReForge's `printer.base.cfg` originally inherited the xblax form, causing "Unknown temperature sensor" on vanilla Klipper. Rebasing on stock/ZMod (`MAX31856` + `MAX31865` + `[adxl345]` + `[probe] pin:!PB4 z_offset:-0.25`) restores load-cell Z-probe, TVOC, and bed mesh with vanilla Klipper and native v11 MCUs (`!PB4` is the loadcell comparator digital trigger, identical across all three).

## 3. Authoritative stock AD5M config (3.1.3 OTA, cross-validated)

Verbatim values (`printer.base.cfg` unless noted; byte-identical across `pro-3.1.3.tgz`, `p6:/opt/config/`, and `Adventurer5M-factory.tar.xz`):

| Section | Stock value |
|---|---|
| `[mcu]` / `[mcu eboard]` | `/dev/ttyS5` / `/dev/ttyS1`, `230400`, `restart_method: command` |
| `[stepper_x]` / `[stepper_y]` | X: step/dir/en `PC1`/`PC0`/`!PA1`, endstop `!eboard:PA15`; Y: step/dir/en `PA3`/`PA2`/`!PA6`, endstop `!eboard:PB11`; both: 16 µsteps, rot 40, `pos_endstop 110`, `min -125` `max 125`, `homing_speed 50`, retract `10@25` |
| `[stepper_z]` | step/dir/en `PC4`/`PA7`/`!PB1`, rot 8, endstop `PB15`, `pos_endstop 220`, `min -10` `max 230`, `homing_speed 20`, retract `5@10` |
| `[extruder]` (`printer.cfg`) | step `eboard:PB14`, dir `!eboard:PB15`, en `!eboard:PB12`, 16 µsteps, rot `4.7`, `Generic 3950` @ `eboard:PA0`, heater `eboard:PA8`, `min_extrude_temp 100`, PA `0.035`/`0.040`, `max_extrude_only 1500`, `max_cross_section 1000`, PID `38.331/6.084/60.372` |
| `[heater_bed]` (`printer.cfg`) | heater `PB9`, `Generic 3950` @ `PC3`, pullup `4700`, PID `32.79/4.970/54.118`, `max_temp 130` |
| `[tmc2209]` (`sense 0.10`) | X uart `PC2` / Y uart `PA4` (`run 0.9`, interp True); Z uart `PC5` (`0.6/0.6`); E uart `eboard:PB10` (`0.8/0.8`, `printer.cfg`) |
| `[adxl345]` / `[resonance_tester]` | cs `eboard:PA4`, sw-SPI sclk `eboard:PA5`, mosi `eboard:PA7`, miso `eboard:PA6`, `x,y,z`, 800 Hz; freq `5..100`, `probe_points 0,0,100` |
| `[probe]` / `[bed_mesh]` | `!PB4`, `z_offset -0.25`, speed 5, 3 samples avg, tol `0.100`, 2 retries; mesh `±105`, 5×5, pps 3×3, bicubic `0.2`, speed 300, `horizontal_move_z 5`, `move_check 8` |
| `[printer]` | `corexy`, `max_velocity 600`, `max_accel 20000`, `max_accel_to_decel 5000`, `max_z_velocity 25`, `max_z_accel 500`, `square_corner_velocity 25` |
| Loadcell / TVOC / Leveling | `MAX31856` `PD5` (sw-SPI sclk/mosi/miso `PD6`/`PD7`/`PD8`, `W`); `MAX31865` `PD4` (sw-SPI sclk/mosi/miso `PE3`/`PE4`/`PE5`, `V`); `level_h1..3` `PG2/3/4`, `level_clear PD10`, `check_level_pin !PE0` |
| Misc | `servo my_servo PC9` (`initial_angle 90`; forge-x/ZMod use 115), `idle_timeout 600`, `pause_resume` `recover_velocity 50`; fans: `heat_fan eboard:PB4`, `fanM106 eboard:PB5`, `chamber_fan PC6/PC7` hw_pwm, `internal_fan PB8`, `external_fan PB6`, `fan_generic pcb_fan PB7` (forge-x: `controller_fan driver_fan`); `M106`/`M107`/`M900` macros |

## 4. Parameter deltas: stock (v11), xblax (v13), ZMod (v11), ReForge

MCUs, TMC2209s, ADXL345, resonance_tester, and X/Y/Z pins are identical across stock/xblax/ZMod:

| Parameter | Stock (v11) | xblax (v13) | ZMod (v11) | ReForge (post-strip) |
|---|---|---|---|---|
| X/Y max/min & homing | `125/−125`, `50` (Z `20`) | `110.1/−110`, `25` (Z `25`, 2nd `2.5`) | `125/−125`, `50` (Z `20`) | `125/−125`, `50` (Z `20`) |
| Extruder rot / min_temp | `4.7` / `100` | `4.4` / `170` | `4.7` / `100` | `4.7` (`4.4` in `tuning.cfg`) / inherits |
| Extruder / Bed PID | `38.331/6.084/60.372` / `32.79/4.970/54.118` | `33.443/4.372/63.961` / `74.793/1.619/863.863` | `20.109/1.943/52.031` / stock bed | stock |
| `[printer]` cruise | `max_accel_to_decel 5000` | `minimum_cruise_ratio 0.5` | `max_accel_to_decel 5000` | `max_accel_to_decel 5000` |
| Probe / mesh / shaper | 3 samples / `5`/`8` / `52.2`/`48.2` mzv | 1 sample / `1`/`5` / `mzv 52.5`/`zv 50` | 3 samples / `5`/`8` / `47.4`/`46.2` mzv | disabled |
| Loadcell/TVOC & retract | `MAX31856`/`MAX31865` / none | `flashforge_*` / `0.8`/`35` | `MAX31856`/`MAX31865` / none | stripped / present |

## 5. Klipper v0.11 → v0.13 config changes (`Config_Changes.md`; v0.11.0 = 2022-11-29, v0.12.0 = 2023-10-13, v0.13.0 = 2025-04-10)

- `20230201`: `[bed_mesh]` drops `default` autoload (add `BED_MESH_PROFILE LOAD=default` in `START_PRINT`).
- `20230525`: `SHAPER_CALIBRATE` applies immediately if `[input_shaper]` enabled.
- `20240215`: `SET_EXTRUDER_STEP_DISTANCE`, `SYNC_STEPPER_TO_EXTRUDER`, `shared_heater` removed.
- `20240313`: `max_accel_to_decel` deprecated → `minimum_cruise_ratio` (still accepted w/ warning in v0.13).
- `20240415`: `[virtual_sdcard] on_error_gcode` defaults to `TURN_OFF_HEATERS`.
- `20240912`: `[output_pin]` `maximum_mcu_duration`/`static_value` removed; `SET_PIN`/`SET_SERVO`/`SET_FAN_SPEED`/`M106`/`M107` collated (only the latest rapid update may apply).
- `20241112`: `CHIPS=` (`TEST_RESONANCES`, `SHAPER_CALIBRATE`) requires full chip name. `20241203`: sweeping resonance test needs ±30 mm X/Y clearance (centered `0,0,100` is fine; restore old via `sweeping_period: 0`, `accel_per_hz: 75`). `20250131`: `SAVE_VARIABLE` needs lowercase `VARIABLE=`.

## 6. Recommendations for ReForge

- **v11 path (lowest risk, no MCU flash):** rebase `printer.base.cfg` on stock (`MAX31856`, `MAX31865`, `[adxl345]`, `[probe] pin:!PB4 z_offset:-0.25`, `level_h*`), pin host Klipper v0.11 (`shaper_freq_x 52.2`/`y 48.2`), keep `max_accel_to_decel: 5000`.
- **v13 path:** flash both MCUs via IAP, run v0.13 host with `minimum_cruise_ratio: 0.5`, keep xblax-style auto-downgrade on uninstall/dual-boot.
- **Switching:** follow ZMod (single config + atomic flag like `klipper13=1` swapping MCU fw, host Klipper, and cruise key).
