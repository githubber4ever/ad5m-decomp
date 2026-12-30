# `firmwareExe`: reverse engineering overview (AD5M Pro stock UI)

Verified against `/opt/PROGRAM/software/5.1.4/firmwareExe` (`readelf -sW`, `c++filt`, `objdump -d`, `strings`). Detailed notes: [`gdb-firmwareexe-injection.md`](gdb-firmwareexe-injection.md) · [`ad5m-pro-klipper-hardware-config.md`](../ad5m-pro-klipper-hardware-config.md) · [`firmwareexe-orcaserver-lan-api.md`](firmwareexe-orcaserver-lan-api.md) · [`firmwareexe-ota-update.md`](firmwareexe-ota-update.md) · [`firmwareexe-cloud-command-surface.md`](firmwareexe-cloud-command-surface.md) · [`firmwareexe-lan-protocol-and-crypto.md`](firmwareexe-lan-protocol-and-crypto.md) · [`firmwareexe-local-print-api.md`](firmwareexe-local-print-api.md) · [`firmwareexe-cloud-rest-and-oss.md`](firmwareexe-cloud-rest-and-oss.md) · [`firmwareexe-filesystem-and-system.md`](firmwareexe-filesystem-and-system.md) · [`firmwareexe-network-wifi.md`](firmwareexe-network-wifi.md) · [`firmwareexe-ui-classes.md`](firmwareexe-ui-classes.md).

## 0. Binary identity

- Path/version: `/opt/PROGRAM/software/5.1.4/firmwareExe` (`5.1.4 20260514`, `Flashforge Adventurer 5M Pro`, `/opt/config/Adventurer5M.json`, tag `(AD5MP;`, RPATH `/opt/Guider3Plus/qt4.8.6/lib`, codenames `Guider3Plus`/`AD4`/`Guider`).
- Format/toolchain: ELF32 ARM EABI5 dynamic, unstripped (25,801 `FUNC`, 8,322 `OBJECT`), Linaro GCC 4.9.4 (`-mtune=cortex-a9`), Qt 4.8.6. Single Qt4 process; forge-x drives its singletons via gdb.
- `DT_NEEDED`: Qt4 (`Core`/`Gui`/`Network`), libcurl, OpenSSL 1.0.0, Boost 1.58, FFmpeg 58 + `libx264.148`, `libssioclient_arm`, `libnim`/`libnim_chatroom`, `libts`. Static: Aliyun OSS SDK, Paho MQTT C 1.3.13, `librtmp`, qrencode 4.0.2.

## 1. Architecture

- **UI / screens:** `MainWindow`, `Settings`, `*Dialog`, `MoreInfo`, `Config` (JSON `/opt/config/Adventurer5M.json`).
- **Camera / media:** `CameraFacade` → `CameraControl` → `{InputCamera (V4L2 /dev/video0), OutputHttp, RTMPControl (MJPEG→libx264 CPU→RTMP)}`, plus external `mjpg_streamer:8080`. No Allwinner VE hardware encoder (`VideoEnc*`/`cedar`/`venc` absent, confirming `lab/venc-scratch`).
- **Printer control:** `SerialObject` → `ClientAPI` (Klippy JSON-RPC over Unix socket `/tmp/uds`, not Moonraker; `:7125` absent) + raw `Serial` (`/dev/ttyS1` eboard / `/dev/ttyS5` mainboard @ 230400, Marlin-style, weight/TVOC/boot checks).
- **Cloud / network:** `AppClient`, `FlashClient`, `PolarClient`, `MqttManager`, `NimManager`, `OrcaServer`, `ServerListener`, `AlibabaCloud::OSS`.

## 2. gdb control surface

Lazy singletons (`inst<Class>` static pointers, null until first open; always null-check). Call pattern: `gdb -batch -ex "set auto-solib-add off" -ex "attach $pid" -ex "call (RET) MANGLED(INST_PTR,args)" -ex detach -ex quit`.

- **Key singletons (`OBJECT`):** `_ZN10MainWindow14instMainWindowE`, `_ZN8Settings12instSettingsE`, `_ZN6Config17m_singletonConfigE` (prefer `_ZN6Config11getInstanceEv`), `_ZN12CancelDialog16instCancelDialogE`, `_ZN19CompletePrintDialog23instCompletePrintDialogE`, `_ZN5ffsdk9SingletonI12CameraFacadeE10m_instanceE` (`0x64ffa8`), `_ZN16UpdateMainDialog20instUpdateMainDialogE`, `_ZN11FlashConfig15instFlashConfigE` (`0x650518`), `MqttManager::getInstance()` (`0x65078c`), plus `Home`, `Print`, `MachineInfo`, `MoreInfo`, `Keyboard`, `Language`, `ShowFileList`, `*Filament`, `SetParameter`, `Network*`, `License`, `Scanner`, `LcdProtect`, `ShowCameraPicture`/`PlayCameraVideo`, `*Dialog`, `Guider*`.
- **Callable methods:** `_ZN10MainWindow11closeCameraEv` (releases `/dev/video0`), `_ZN10MainWindow10openCameraEv`, `_ZN10MainWindow19on_settings_clickedEv`, `_ZN10MainWindow15on_home_clickedEv`, `_ZN8Settings7saveCfgEv` (save + restart Klipper), `_ZN6Config13writeToConfigEv`, `_ZN12CancelDialog13setStateClearEv`, `_ZN10MainWindow10doPowerOffEv` (**dangerous: power off**), `_ZN12CameraFacade11closeCameraEv` (full V4L2 teardown). forge-x `restart_klipper.sh` calls `on_settings_clicked` (constructs `instSettings`, otherwise null) → `saveCfg` → `on_home_clicked`; `close_dialogs.sh` dismisses stuck dialogs.
- **`MoreInfo` (`instMoreInfo`):** hidden ungated engineering G-code console (`on_send_clicked`, live config get/put, jog, `on_*Fan_clicked`, `on_nozzle_*`, `on_bed_*`, `doPidStart`, `doShaperCalibrateX/Y`, `on_M112_clicked`). Do not invoke blind. Also `MainWindow::testPrint()` (`/opt/config/test.gx`) and `doDebugMemInfo`.

## 3. Config, camera, and printer control

- **Config (`Config::getInstance()`, `/opt/config/Adventurer5M.json`):** `readFromConfig()`/`writeToConfig()`, sub-trees `General`, `Network`, `Camera`, `Filament`, `Log`, `WebConsole`, `FlashCloud`, `PolarCloud`, `PrinterosCloud`; `get/set<Name>` (every setter persists to JSON: `Camera*`, `LedStatus`, `Fan*`, `AirStatus`, `Filament*`, `zProbeOffset`, `LevelPrintPointZ`, `LeftExtruder*Offset`, `Network*`/`Wifi*`, `*Cloud*`, `Printer{Name,SerialNumber,Language}`, `Brightness`, `BuzzerStatus`, `RecoverStatus`). **Pitfall:** `MainWindow::doSetCameraStatus(bool)` no-ops when flag already matches (panel preview does not set flag); call `closeCamera()` / `CameraFacade::closeCamera()` directly.
- **Camera (`/dev/video0`):**
  1. External `mjpg_streamer`: `/opt/mjpg-streamer/bin/mjpg_streamer -i "input_uvc.so -r 1280x720 -f 30" -o "output_file.so -f /data/camera -d 3000 -s 2" -o "output_http.so -w /opt/mjpg-streamer/www --port 8080" &` (`killall mjpg_streamer` to stop).
  2. In-process: `InputCamera` (V4L2 `'MJPG'`) → `libavcodec` (decode only) → `libswscale` → `libx264` CPU encode (`RTMPControl::X264Init/Encode`, 640×480 `ultrafast`/`zerolatency`, 9 x264 imports) → `librtmp` to `rtmp://livepush.flashforge.com/` (plus hardcoded test `rtmp://115.231.29.49:2045/Adventurer5M/SNMOMC9900796`).
  3. Snapshots/timelapse: `/data/camera/{jpeg,jpeg-video,video,cloud}`, MP4 via `mencoder -ovc lavc -lavcopts vcodec=mpeg4`, cloud `/data/camera/cloud/cloud.jpg` via OSS. Off chain: `MainWindow::closeCamera` → `CameraFacade::closeCamera` → `CameraControl::closeCamera` → `OutputHttp::stopHttpServerPthread` + `InputCamera::stopCamera` (`closeCameraDevice`).
- **Printer control (`SerialObject`):**
  - Klippy `/tmp/uds`: `objects/query` (`id 98888888`: `virtual_sdcard`, `print_stats`, `extruder`, `heater_bed`, `toolhead`, `gcode_move`, `filament_switch_sensor e0_sensor`, `temperature_sensor weightValue`/`tvocValue`, `gcode_button btn_power`), `gcode/subscribe_output` (`99999999`), `gcode/script`, `gcode/restart`, `gcode/firmware_restart`.
  - Print states (`None`/`Heating`/`Play`/`Pause`/`Paused`/`Resuming`/`Stop`/`Complete`): `M21`/`M23`/`M24`/`M25`/`M26 S<off>`/`M27`; pause `M25`+`SAVE_GCODE_STATE NAME=PAUSE_state`; resume `RESTORE_GCODE_STATE NAME=PAUSE_state MOVE=1`+`M24`+`CLEAR_PAUSE`; cancel `CANCEL_PRINT`; power-loss `/opt/config/PowerOff` + `M26 S<seek>`; live adjust `SET_GCODE_OFFSET Z=`, `M220 S`, `SET_FAN_SPEED`; `SAVE_CONFIG` restarts Klipper.
  - Calibration (`GuiderLevelPrint`/`MoreInfo`): `BED_MESH_{CALIBRATE,CLEAR,MAP}`, `PROBE_CALIBRATE`, `Z_OFFSET_APPLY_PROBE`, `SHAPER_CALIBRATE`, `PID_CALIBRATE`; X/Y limits −125..+125 (250 mm coordinate spans, not a measured build volume), 0.4 mm extruder, default shaper `mzv`/`47.4`. Files in `/data/{3mf,queue,uploadThumbnail}`, USB `/media`; filament via `M104`/`M109` + `G1 E…`.

## 4. Cloud, network, and shell-outs

| Client | Transport | Target | Purpose |
|---|---|---|---|
| `AppClient` | HTTPS+NIM+MQTT | `api.voxelshare.com` / `cloud.sz3dp.com` | Register, status, logs, remote cmds |
| `FlashClient` | HTTPS+RTMP | FlashForge + `live*.flashforge.com` | FlashCloud jobs + live camera |
| `PolarClient` | socket.io/TLS | `printer2.polar3d.com` | Opt-in PolarCloud (serial+PIN, `rsapub.pem`) |
| `MqttManager` | Plaintext MQTT/WS (Paho) | Cloud broker `:8083/mqtt` | Realtime cmd/status; creds from `/api/v2/external/truck/device/mqtt/config` |
| `NimManager` | NetEase IM SDK | NetEase (Yunxin) | Realtime IM/"team" push |
| `OrcaServer` | httplib HTTP | LAN `:8898` | OrcaSlicer/LAN API (`/uploadGcode`, `/printGcode`, `/printer/status`, …) |
| `ServerListener` | TCP + UDP mcast `225.0.0.9` | LAN | Discovery + legacy LAN protocol |
| `AlibabaCloud::OSS` | HTTPS | Aliyun OSS | Object storage (gcode/thumbs/logs/timelapse), STS from `/oss_access` |

Telemetry leaving the printer when cloud is enabled: device id/serial/MAC, continuous status uploads, gcode+thumbnails to Alibaba OSS, timelapse/delay video, full diagnostic logs (`/data/logFiles/*`), device events, camera RTMP to `livepush.flashforge.com`, NetEase IM, and optional PolarCloud. MQTT is a remote-control surface (print/pause/cancel/power/temp/fan/light/camera). Killing `AppClient`/`FlashClient`/`PolarClient`/`MqttManager`/`NimManager` removes off-LAN exfiltration while keeping LAN-only `OrcaServer`+`ServerListener`+`mjpg_streamer`.

Endpoints: `cloud.sz3dp.com`, `api.voxelshare.com`, `api.fdmcloud.flashforge.com`, `hz.sz3dp.com:11002`, `update{,.cn}.sz3dp.com:10443`, `update.voxelshare.com/api/updates/...`, `printer2.polar3d.com`. Ports: MJPEG 8080, OrcaServer 8898, plaintext MQTT-WS 8083, RTMP 1935/2045, mcast `225.0.0.9`, AP GW `192.168.0.240`, misc `:11177`. Pings `8.8.8.8`; NTP `pool.ntp.org`.

Shell-outs (`/bin/sh -c`): `/opt/klipper/start.sh &`, `cp` `printer.cfg` both ways between `/media` and `/opt/config/`, `wpa_supplicant`/`hostapd`/`udhcpc`/`udhcpd`/`ifconfig wlan0 192.168.0.240`, AP creds echoed to `/etc/rtl_hostapd_2G.conf`, `dmesg > /data/logFiles/...`, `core_pattern → /data/logFiles/firmwareExe.core`, `drop_caches`, `/sys/class/gpio/gpio203` + `dispdbg setbl`, `tar -xvf`, `zip -r -P'…'`, `openssl dgst -sign`, `/opt/ntpclient`, `mv /usr/sbin/telnetd /usr/sbin/myBin`.

## 5. Security findings

1. Embedded 2048-bit RSA private key (default qrc blob for Polar Cloud challenge signing, not firmware; earlier `ws.cloud.flashforge.com` leaf-cert claim is unconfirmed; see [`firmwareexe-lan-protocol-and-crypto.md`](firmwareexe-lan-protocol-and-crypto.md)). Private key omitted; shared creds/constants recorded as evidence.
2. Static zip password `FFP0286&*%root`; default UI config creds `admin` / `ff123456` (`Adventurer5M.json`); on-disk `/opt/key.{priv,pub}` (`create-rsa.sh`), `/usr/share/public.pem`.
3. `curl -k` on `authToken:`-bearing POST (MITM); hardcoded dev hosts `http://10.33.11.172:32112` (HTTP update), `10.33.23.222`, fixed RTMP `115.231.29.49:2045` with an embedded serial token; renamed `telnetd` (`myBin`).
4. Unsigned OTAs (MD5 only) run `system("tar -xvf")` and `system(".../run.sh")` as root → root RCE on MITM/tamper.
5. Unauthenticated LAN TCP `:8899` (`ServerListener`: take-control `M601`, arbitrary gcode upload+print `M28`/`M23`, identity leak `M115`) and UDP discovery (`225.0.0.9:8899` / bcast `19000` leaking serial/MAC/model/IP/cloud-bind). LAN HTTP `:8898` uses weak serial+code only.
6. Plaintext cloud MQTT (`ws://:8083/mqtt`, no TLS, no per-command auth) drives heaters/motion/power; third-party routing via NetEase IM + Aliyun OSS.
7. Shell command injection with cloud-supplied fields in `echo -n '<challenge>' | openssl dgst -sign` and `curl -F 'X-Amz-Signature=..'`, plus unescaped touchscreen Wi-Fi STA/AP SSID/PSK in `wpa_cli`/`echo`/`system()` (Wi-Fi passphrases also stored in cleartext in `/etc/rtl_hostapd_2G.conf`).
8. Hardcoded log-upload HMAC secrets (`A7dK9xP2LmQ4sT8Z`, `s9Kf3Lx2Pq8Vn4TzA1mR6YwB`, `model_log_upload`) → forgeable `/api/v3/model/log/upload`.

## 6. Class inventory (method counts)

App: `MainWindow` (250), `Config` (162), `AppClient` (156), `Print` (134), `SerialObject` (131), `MoreInfo` (101), `Settings` (101), `MachineInfo` (99), `ffupserver` (85), `PolarClient` (72), `ServerListener` (67), `OrcaServer` (60), `ShowFileList` (60), `WIFINAMESPACE` (58), `FlashClient` (46), `Keyboard` (46), `MqttManager` (41), `InputCamera` (38), `ShowCameraPicture` (36), `UpdateManager` (35), `NimManager` (35), `GuiderWifi` (35), `NetworkWifi`/`Language`/`GuiderLevelPrint` (33), `UnloadFilament` (26). Libraries: `AlibabaCloud` (2,933), `boost` (729), `Json` (370), `mqtt` (358), `ffsdk` (137), `httplib` (92).
