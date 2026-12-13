# `firmwareExe` Rebrew Lab (FlashForge Adventurer 5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and forensic toolchain fingerprint for FlashForge's stock `firmwareExe` UI/controller binary (pinned to **Adventurer 5M Pro 5.2.0**).

> **Important:** Stock binaries are never committed to this repository. Extract `firmwareExe` into the gitignored `../../build/firmwareexe-rebrew/` directory using `extract-firmwareexe.py`.
> **Dependencies & Library Marking:** See [`DEPENDENCIES.md`](DEPENDENCIES.md) for the complete inventory of all 29 dynamic (`DT_NEEDED`) libraries, all 6 statically linked third-party libraries (with exact `.symtab` function/byte counts), and our Rebrew `LIBRARY` vs `FUNCTION` attribution rules.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Reconstruction scope** | **3,912 functions / 190,768 B across 139 TUs** | Clean-room C/C++ matching (zero inline asm / raw opcode blobs) across first-party FlashForge C++ (`-O2` / `-O0`) and statically linked libraries (`aliyun-oss-cpp-sdk` `-O0`, `tinyxml2` `-O0`, `jsoncpp` `-O0`, `libqrencode 4.0.2` `-O2`, `minizip` `-O0`, `zlib 1.2.11` `-O3`/`-O2`, `librtmp` `-O2`, `paho-mqtt-c 1.3.13` `-O2`, `paho-mqtt-cpp 1.2` `-O2`) |
| **Target binary (`firmwareExe`, 5.2.0 Pro)** | **9,946,238 B (9.5 MiB, 39 sections)** | Unstripped `.symtab`, SHA-256 `7cb00b58…` |
| **Symbol & TU inventory** | **23,751 defined `FUNC` / 440 `STT_FILE`** | 23,558 Thumb-2 funcs + 193 ARM stubs; 94 `moc_*.cpp`; 5,209 first-party funcs (2,482,496 B) vs 11,101 static third-party library funcs (1,013,392 B) |
| **First-Party FlashForge (`FUNCTION`)** | **2,005 / 5,209 (38.49%) — 169 EXACT + 1,836 RELOC (100.0%)** | **104,170 / 2,482,496 B (4.196%)** across 92 C++ TUs (51 Batch 1–8 TUs + 41 Batch 9 TUs: `ff_batch9_struct_dtors.cpp`, `ff_batch9_config_str.cpp`, `ff_batch9_o0_sdk.cpp`, `ff_batch9_struct_dtors2.cpp`, `ff_batch9_moc01..26.cpp`, `ff_batch9_dtors_extra.cpp`, `ff_batch9_o0_sdk2.cpp`, `ff_batch9_final_o2.cpp`, `ff_batch9_qwidget_thunks.cpp`, `ff_batch9_polish.cpp`, `ff_batch9_app_o2.cpp`, `ff_batch9_utils_app.cpp`, `ff_batch9_app_o2c.cpp`, `ff_batch9_free_funcs.cpp`, `ff_batch9_app_o2b.cpp`, `ff_batch9_moc_metacall.cpp`) |
| **Static Third-Party Libraries (`LIBRARY`)** | **1,907 / 11,101 (17.18%) — 544 EXACT + 1,363 RELOC (100.0%)** | **86,598 / 1,013,392 B (8.55%)** across 47 C/C++ TUs (`aliyun-oss-cpp-sdk`: 1,147 / 55,422 B, `tinyxml2`: 257 / 11,576 B, `jsoncpp`: 271 / 10,006 B, `libqrencode 4.0.2`: 44 / 2,564 B, `minizip`: 36 / 2,500 B, `zlib 1.2.11`: 17 / 1,810 B, `librtmp`: 49 / 1,122 B, `paho-mqtt-c 1.3.13`: 44 / 1,014 B, `paho-mqtt-cpp 1.2`: 42 / 584 B) |
| **Total Reconstructed / Matched** | **3,912 / 23,751 (16.47%) — 713 EXACT + 3,199 RELOC (100.0%)** | **190,768 bytes** verified across 139 TUs (`713 EXACT (18.2%)`, `3,199 RELOC (81.7%)`) |
| **Toolchain & ABI fingerprint** | **100% verified end-to-end** | Linaro GCC 4.9.4 (`4.9-2017.01`), `eglibc 2.19`, Qt 4.8.6 `qmake`, pure soft-float Thumb-2 (`0` VFP insns / 1,314,663) |
| **Rebrew CLI verification** | **Pass (`rebrew 6.147.0`)** | `rebrew test --all --no-promote`: `3912 functions tested across 139 file(s)`, `EXACT 713 (18.2%)`, `RELOC 3199 (81.7%)`, `No status changes.` |

## Setup Instructions

Follow these steps from the root of a fresh `ad5m-decomp` checkout:

### 1. Install Host Prerequisites & `rebrew` (`>= 6.147.0`)
```bash
# Ubuntu / Debian host packages
sudo apt-get update && sudo apt-get install -y \
  python3 python3-pip curl tar xz-utils

# Install Rebrew (>= 6.147.0; requires Python 3.11+ with pipx or uv/venv)
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 2. Download & Unpack Linaro GCC 4.9.4 (`4.9-2017.01`)
Stock `firmwareExe` was compiled with `gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi` (untracked under `build/toolchains/` — never commit toolchains). Because `releases.linaro.org` redirects legacy 4.9 URLs, fetch the exact tarball from the Armbian mirror and verify its MD5 checksum (`7d409a976ac5bb68fe52b9c1dc503734`):

```bash
mkdir -p build/toolchains
curl -fSL -o build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz \
  https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz

# Verify MD5 checksum (expected: 7d409a976ac5bb68fe52b9c1dc503734)
echo "7d409a976ac5bb68fe52b9c1dc503734  build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz" | md5sum -c -
tar -xf build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz -C build/toolchains/

# Point toolchains/linaro-arm-4.9.4.toml host_path at your checkout (absolute path required by rebrew 6.147.0):
TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/firmwareexe-rebrew/toolchains/linaro-arm-4.9.4.toml
```

### 3. Obtain & Extract Stock `firmwareExe` (`5.2.0` Pro)
Stock binaries are **never committed** to git. Obtain `Adventurer5MPro-5.2.0.tgz` from either:

- **Firmware archive:** [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) (`blobs/stock/Adventurer5MPro-5.2.0.tgz`)
- **Official FlashForge OTA download** (Adventurer 5M Pro firmware `5.2.0` / `3.2.5`+)

Run [`extract-firmwareexe.py`](extract-firmwareexe.py) to stage `build/firmwareexe-rebrew/firmwareExe` and verify its SHA-256 (`7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100`):

```bash
./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz
echo "7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100  build/firmwareexe-rebrew/firmwareExe" | sha256sum -c -
```

### 4. Verify Setup & Run Rebrew
```bash
cd lab/firmwareexe-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"

rebrew toolchain status linaro-arm-4.9.4-gcc --json
rebrew toolchain status linaro-arm-4.9.4-g++ --json
rebrew binary fingerprints
rebrew test --all --no-promote
rebrew binary asm show 0xb57dd --size 8   # SerialObject::stopBuild()
```

See [`DEPENDENCIES.md`](DEPENDENCIES.md) for the complete inventory of all 29 dynamic (`DT_NEEDED`) libraries, all 6 statically linked third-party libraries (with upstream URLs), and Rebrew `FUNCTION` vs `LIBRARY` attribution rules.

## Target Binary (`Adventurer5MPro-5.2.0.tgz`)

- **Archive path:** `Adventurer5MPro-5.2.0.tgz` -> `software-5.2.0.tar.xz` (uncompressed GNU tar) -> `./firmwareExe`
- **Size:** 9,946,238 bytes (9.5 MiB)
- **SHA-256:** `7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100`
- **ELF Build ID:** `2c17b1316aa05d4be2415c7265cddab5fa7634a5`
- **Note:** Non-Pro `Adventurer5M-5.2.0.tgz` ships a distinct `firmwareExe` (`0a3543529ff38e0b8b5c30f4f4483d61cc0a46c790c43db85c9e978b61711f3b`).

## Inferred Toolchain & ABI

Full machine-readable audit: [`toolchain-fingerprint.json`](toolchain-fingerprint.json).

| Property | Inferred Value | Primary Evidence |
|---|---|---|
| **Compiler** | **Linaro GCC 4.9-2017.01 (GCC 4.9.4)** | `.comment`: `GCC: (Linaro GCC 4.9-2017.01) 4.9.4` |
| **Toolchain tarball** | `gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi` | `STT_FILE`: `/opt/ad5dm-env/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/.../crti.o` |
| **Target triple** | `arm-linux-gnueabi` | `INTERP`: `/lib/ld-linux.so.3`, DWARF `DW_AT_comp_dir` |
| **Assembler** | GNU AS 2.24.0 | DWARF `DW_AT_producer` on `start.S`, `crti.S`, `crtn.S` |
| **C Library** | **eglibc 2.19** (`linaro_eglibc-2_19`) | DWARF `DW_AT_comp_dir`, max `VERNEED` `GLIBC_2.17`, `.note.ABI-tag` Linux 2.6.31 |
| **C++ Runtime / ABI** | `libstdc++.so.6` (`GLIBCXX_3.4.20`, `CXXABI_1.3.5`, `CXXABI_ARM_1.3.3`) | Pre-GCC-5 C++98 string/list ABI (`_GLIBCXX_USE_CXX11_ABI=0`), C++11 enabled (`-std=gnu++11`) |
| **CPU / ISA** | ARMv7-A, tuned Cortex-A9, **Thumb-2 default** (`-mthumb`) | `DW_AT_producer`, `.ARM.attributes`, entry `0x3b09d`, 23,558 Thumb vs 193 zero-byte ARM stubs |
| **Floating-Point ABI** | **Pure soft-float** (`-mfloat-abi=soft`) | `e_flags: 0x5000202`, `DW_AT_producer`, `__aeabi_*` calls, **0 VFP instructions** across 1,314,663 scanned instructions (`Tag_FP_arch: VFPv3-D16` is Linaro's build default) |
| **Optimization** | `-O2` | DWARF `DW_AT_producer` on `qrencode-4.0.2`, interleaved `movw`/`movt`, tail-call `b.w` to PLT, omitted frame pointers, Qt4 `qmake` release default |
| **Exceptions / RTTI** | Enabled | `.ARM.extab` (340 KB), `.ARM.exidx` (49 KB), 560 `_ZTI*` typeinfo symbols |
| **Symbols / Debug** | **Unstripped `.symtab`** (23,751 defined `FUNC`, 440 `STT_FILE`) | DWARF present only for eglibc CRT/io + statically linked `qrencode-4.0.2` (17 CUs); FlashForge C++ compiled without `-g` |
| **Build System** | **Qt 4.8.6 `qmake`** | 94 `moc_*.cpp`, 2 `qrc_*.cpp`, `RPATH=/opt/Guider3Plus/qt4.8.6/lib`, `../source/...` relative paths, zero CMake strings |

### Security Mitigations

- **PIE:** No (`ET_EXEC`, base `0x10000`)
- **RELRO:** None (no `PT_GNU_RELRO`, no `DT_BIND_NOW`)
- **NX:** Yes (`PT_GNU_STACK` is `RW`)
- **Stack Canary:** None (no `__stack_chk_fail`)
- **FORTIFY_SOURCE:** None (no `*_chk` imports)
- **RPATH:** Present (`/opt/Guider3Plus/qt4.8.6/lib`)

## Linked Libraries

- **Dynamic (`DT_NEEDED`, versions corroborated by OTA `library-2.5.0.tar.xz` -> `env.cfg`):**
  - Qt **4.8.6** (`libQtGui.so.4`, `libQtNetwork.so.4`, `libQtCore.so.4`)
  - OpenSSL **1.0.2d** (`libssl.so.1.0.0`, `libcrypto.so.1.0.0`)
  - libcurl **7.55.1** (`libcurl.so.4`)
  - Boost **1.58.0** (`libboost_random`, `libboost_system`, `libboost_date_time`)
  - FFmpeg **4.0.2** (`libavutil.56`, `libavformat.58`, `libavcodec.58`, `libavdevice.58`, `libavfilter.7`, `libpostproc.55`, `libswresample.3`, `libswscale.5`) + `libx264.so.148`
  - tslib **1.12** (`libts.so.0`), Socket.IO (`libssioclient_arm.so.1`), NetEase NIM (`libnim.so`, `libnim_chatroom.so`)
- **Statically linked into `firmwareExe`:**
  - Eclipse Paho MQTT C **1.3.13** (`/opt/mqtt/paho.mqtt.c-1.3.13`) + Paho MQTT C++ (`mqttpp`) **1.2**
  - Alibaba Cloud OSS C++ SDK (`/opt/AD4/tools/aliyun-oss-cpp-sdk-master`, embeds `jsoncpp`)
  - `libqrencode` **4.0.2** (`/opt/AD4/tools/qrencode-4.0.2`)
  - `zlib` **1.2.11** + `minizip` (`zip.c`, `unzip.c`, `ioapi.c`)
  - `librtmp` (`../source/librtmp/*.c`)

## Cross-Release Toolchain Comparison (`2.3.1` vs `3.1.3` vs `5.2.0`)

**The compiler toolchain never changed across releases.** All three sampled releases (`2.3.1`, `3.1.3`, `5.2.0`) have identical `.comment` (`GCC: (Linaro GCC 4.9-2017.01) 4.9.4`), identical `.ARM.attributes`, identical `e_flags` (`0x5000202`), and identical `.note.ABI-tag` (`Linux 2.6.31`).

| Release | Size | Defined `FUNC` | Host Toolchain Path | Qt `RPATH` | Notable Library Changes |
|---|---:|---:|---|---|---|
| `2.3.1` | 4.6 MiB | 10,879 | `/opt/AD4/tools/gcc-linaro-4.9.4-...` | `/opt/AD4/qt-gm-4.8.6-arm/lib` | Baseline (no NIM, no Aliyun OSS, no Paho MQTT) |
| `3.1.3` | 8.5 MiB | 21,375 | `/opt/AD4/tools/gcc-linaro-4.9.4-...` | `/opt/AD4/qt-gm-4.8.6-arm/lib` | Added NetEase NIM (`libnim*`), `libdl`, Aliyun OSS C++ SDK |
| `5.2.0` | 9.5 MiB | 23,751 | `/opt/ad5dm-env/gcc-linaro-4.9.4-...` | `/opt/Guider3Plus/qt4.8.6/lib` | Added Paho MQTT C 1.3.13 + C++ 1.2 |

## Verified Matched Functions (3,912 / 3,912 Matched: 713 EXACT + 3,199 RELOC, 190,768 bytes)

All 3,912 functions are clean-room C/C++ reconstructions (zero inline assembly or raw opcode blobs), compiled with Linaro GCC 4.9-2017.01 (`arm-linux-gnueabi-gcc` / `arm-linux-gnueabi-g++` 4.9.4) and verified via `REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains rebrew test --all --no-promote`. First-party FlashForge application code is marked `kind = "FUNCTION"`, while statically linked third-party libraries are marked `kind = "LIBRARY"` with library/version notes in `rebrew-functions.toml`.

### First-Party FlashForge (`FUNCTION` — 2,005 / 5,209 funcs, 104,170 / 2,482,496 B, 169 EXACT + 1,836 RELOC)

| Component | Source TU | Opt | Functions | Matched Bytes | Status |
|---|---|---|---:|---:|---|
| FlashForge Config/Cloud/App Struct Destructors (batch 9) | `src/firmwareexe/ff_batch9_struct_dtors.cpp` | `-O2` | 31 (`AppRegInfo`, `StatusDetail`, `PrinterInfo`, `MqttMgrRegInfo`, `platform_config`, `general_config`, `webConsole_info`, `region_domains`, etc.) | 14,224 B | **31 / 31 RELOC** |
| FlashForge `Config` String & Server Methods (batch 9) | `src/firmwareexe/ff_batch9_config_str.cpp` | `-O2` | 46 (`Config` string getters/setters/`init*Config`, `OrcaServer`, `PolarClient::sendCancelStatus`, `AppPostStatus::~AppPostStatus`) | 10,262 B | **46 / 46 RELOC** |
| FlashForge `Config` setters (batch 8) | `src/firmwareexe/ff_batch8_config_set.cpp` | `-O2` | 69 (`Config::set*` persistent INI configuration writers) | 9,284 B | **69 / 69 RELOC** |
| FlashForge `Config` getters (batch 8) | `src/firmwareexe/ff_batch8_config_get.cpp` | `-O2` | 49 (`Config::get*` persistent INI configuration readers) | 4,826 B | **49 / 49 RELOC** |
| FlashForge Qt4 `moc` `qt_metacast` | `src/firmwareexe/moc_metacast.cpp` | `-O2` | 88 (Qt4 `moc` `qt_metacast(const char*)` across 88 first-party FlashForge `Q_OBJECT` classes) | 3,872 B | **88 / 88 RELOC** |
| FlashForge `ffsdk` / `StatusDetail` / `ffupserver` (batch 9) | `src/firmwareexe/ff_batch9_o0_sdk.cpp` | `-O0` | 14 (`StatusDetail` ctors/`operator=`, `ffsdk::FileManager`, `ffsdk::Utils`, `ffsdk::CommServer::CommListener`, `ffupserver::UpdateServerImpl::checkDownloadResult`) | 2,960 B | **14 / 14 RELOC** |
| FlashForge Data Structs & Params (batch 8) | `src/firmwareexe/ff_batch8_structs.cpp` | `-O0` | 21 (`PrinterInfo`, `PrinterStatus`, `StatusRsp`, `StatusRspData`, `ffupserver::RequestParam`/`CheckParam`/`DownloadParam` ctors, dtors, copy/assign) | 2,760 B | **21 / 21 RELOC** |
| FlashForge Qt4 `moc` `qt_metacall` | `src/firmwareexe/moc_metacall.cpp` | `-O2` | 74 (Qt4 `moc` `qt_metacall(QMetaObject::Call, int, void**)` across 74 first-party FlashForge `Q_OBJECT` classes) | 2,662 B | **74 / 74 RELOC** |
| FlashForge Struct Destructors 2 (batch 9) | `src/firmwareexe/ff_batch9_struct_dtors2.cpp` | `-O2` | 3 (`CameraRun`, `AppPrintingInfo`, `PrinterStatus` destructors) | 2,096 B | **3 / 3 RELOC** |
| FlashForge Settings & Network UI (batch 8) | `src/firmwareexe/ff_batch8_settings_ui.cpp` | `-O2` | 17 (`MainWindow::showGuiderWidget`, `Home`, `ShowFileList`, `Settings::showNetwork*`, `SerialObject::setVSInfoFilament`, `NetworkWifi::connectedEapWifi`) | 1,970 B | **17 / 17 RELOC** |
| FlashForge Qt4 `moc` `qt_static_metacall` + `.part` (batch 9) | `src/firmwareexe/ff_batch9_moc01..26.cpp` (26 TUs) | `-O2` | 52 (remaining 26 first-party UI `qt_static_metacall` wrappers + IPA-split `.part` jump tables) | 1,958 B | **26 EXACT + 26 RELOC** |
| FlashForge `PolarClient` / `FlashClient` / `ServerListener` | `src/firmwareexe/polar_flash_client.cpp` | `-O2` | 66 (`PolarClient`: 25, `FlashClient`: 19, `ServerListener`: 22) | 1,864 B | **66 / 66 RELOC** |
| FlashForge `CloudClient` & `ffupserver` (batch 8) | `src/firmwareexe/ff_batch8_cloud_upserver.cpp` | `-O0` | 34 (`CloudClient`, `ffupserver::UpdateServer`, `ffupserver::UpdateServerImpl`, `NetworkManager`) | 1,796 B | **34 / 34 RELOC** |
| FlashForge Extra Destructors (batch 9) | `src/firmwareexe/ff_batch9_dtors_extra.cpp` | `-O2` | 5 (`ffupserver::CheckParam`, `ffupserver::DownloadParam`, `QtLog`, `OrcaMulticast`, `Serial` destructors) | 1,730 B | **5 / 5 RELOC** |
| FlashForge `ffsdk` / `CloudClient` `-O0` 2 (batch 9) | `src/firmwareexe/ff_batch9_o0_sdk2.cpp` | `-O0` | 8 (`ffsdk::NetworkServer`, `ffsdk::Utils::combine`, `ffsdk::ZipImpl::fileTime`, `ffsdk::asyncEntryListThread`, `NetworkManager::get`, `CloudClient::generateSnapshot`) | 1,708 B | **8 / 8 RELOC** |
| FlashForge Qt4 `moc` `metaObject` | `src/firmwareexe/moc_meta_object.cpp` | `-O2` | 85 (Qt4 `moc` `metaObject() const` across 85 first-party FlashForge `Q_OBJECT` classes) | 1,700 B | **85 / 85 RELOC** |
| FlashForge Virtual Deleting Destructors | `src/firmwareexe/ff_batch7_dtors.cpp` | `-O2` | 92 (first-party FlashForge virtual deleting destructors `D0Ev`) | 1,656 B | **92 / 92 RELOC** |
| FlashForge Application Core & Dialogs | `src/firmwareexe/ff_batch7_app.cpp` | `-O2` | 30 (`allow_core`, `MainWindow::showGuiderStart`, `ShowFileList`, `MoreInfo`, `SerialObject::setHomedStatus`, `Config::getFilamentType`, `NetworkStatic`, `Guider*`, `MachineInfo`, `LcdDisplay`, `QrencodeApp`, `getUserInfoThread`, `AppNetworkManager`/`VideoNetwork`, `region_domains::operator=`, `OrcaMulticast`, `NimManager::setRegInfo`, multi-slot `qt_static_metacall`) | 1,654 B | **30 / 30 RELOC** |
| FlashForge `ffsdk` / `ffupserver` `-O0` Helpers (batch 8) | `src/firmwareexe/ff_batch8_o0_extra.cpp` | `-O0` | 12 (`ffsdk::CommServer`, `FileManager::rename`, `asyncCopyThread`, `Utils::*Trim`, `CloudClient`, `ffupserver::UpdateServerImpl`/`downloadThreadFunc`/`progressCB`) | 1,636 B | **12 / 12 RELOC** |
| FlashForge `ffsdk` Core (batch 8) | `src/firmwareexe/ff_batch8_ffsdk.cpp` | `-O0` | 27 (`ffsdk::CommServer`, `FileManager`, `NetworkServer`, `NetworkSocket`, `Utils`, `ZipImpl`) | 1,504 B | **27 / 27 RELOC** |
| FlashForge App & UI Final (batch 9) | `src/firmwareexe/ff_batch9_final_o2.cpp` | `-O2` | 8 (`GlobalApplication`, `UpdateManager`, `CameraFacade`, `Config::initWebConsoleInfo`, `MoreInfo`) | 1,474 B | **8 / 8 RELOC** |
| FlashForge Qt4 `moc` UI signals | `src/firmwareexe/moc_ui_signals.cpp` | `-O2` | 68 (Qt4 `moc` signal emitters across `ShowFileList`, `MoreInfo`, `PreBuild`, `Serial`, `HotPlug`, `ConfirmDialog`, `PrintCompleteDialog`, `WIFINAMESPACE::Wifi`, `NetworkWifi`, `NetworkHot`, `SetTempDialog`, `SelectFilament`, `Language`, `SetParameter`, `ClientAPI`, `ShowCameraPicture`, `ShowBigPicture`, `PlayCameraVideo`, `CustomTemp`, `UpdateMainDialog`, `Scanner`, `GuiderLevelPrint`, `MachineInfo`, `GlobalDomainManager`, `ExtruderTypeInfo`, `CameraFacade`, `CompletePrintDialog`, `ErrorDialog`, `GuiderWifi`, `CancelDialog`, `NimManager`, `CloudSliceQueueDialog`, `CloudSliceProgressDialog`) | 1,470 B | **68 / 68 RELOC** |
| FlashForge `moc_appClient` signals | `src/firmwareexe/moc_app_client.cpp` | `-O2` | 54 (`AppClient` Qt4 `moc` signal emitters 0..53) | 1,442 B | **54 / 54 RELOC** |
| FlashForge `ffsdk` / `CloudClient` (batch 8) | `src/firmwareexe/ff_batch8_ffsdk2.cpp` | `-O0` | 15 (`ffsdk::CommServer`, `FileManager::exists`, `NetworkServer`, `Utils::toUpper`/`toLower`/`createThread`, `CloudClient::run`, `NetworkManager`) | 1,370 B | **15 / 15 RELOC** |
| FlashForge Camera UI & Control | `src/firmwareexe/camera_ui.cpp` | `-O2` | 42 (`InputCamera`: 12, `CameraControl`: 8, `CameraFacade`: 8, `ShowCameraPicture`: 9, `PlayCameraVideo`: 5) | 1,244 B | **42 / 42 RELOC** |
| FlashForge UI Dialogs & Clients (batch 8) | `src/firmwareexe/ff_batch8_ui_dialogs.cpp` | `-O2` | 13 (`PrintList::getInstance`, `CameraRun`, `ClientAPI`, `UpdateMainDialog`, `GuiderLevelPrint`, `MachineInfo`, `ChangeFilament`, `GlobalApplication::notify`, `AppClient::getInternalStatus`) | 1,244 B | **13 / 13 RELOC** |
| FlashForge Application & Filament Handlers (extra) | `src/firmwareexe/ff_batch7_extra.cpp` | `-O2` | 22 (`MqttManager::MqttCallback::~MqttCallback`, `Config::getCmdLastMsgId`, `GetConfigFile`, `FanRunInfo`, `VideoNetwork`, `OssLogUploader`, `SerialObject::getVSInfoFilament`, `MainWindow::startPolarCloud`/`on_Next_clicked`, `cameraOpThread`, `PreBuild::doEndUncompress`, `NetworkWifi`, `SelectFilament`/`LoadFilament`/`GuiderFilament`/`ChangeFilament`, `MachineInfo::slot_debug`) | 1,202 B | **22 / 22 RELOC** |
| FlashForge `MainWindow` | `src/firmwareexe/main_window.cpp` | `-O2` | 64 (temp/weight/TVOC getters, mutex-guarded status/move/network/extruder/LED/camera/home/print-file accessors, `goHome`, `sendRtmpH264Frame`, `actionVideoStream`, `doUpdateLedStatus`, `on_calibration_clicked`, 13 language handlers, etc.) | 1,192 B | **13 EXACT + 51 RELOC** |
| FlashForge `QWidget` / `ServerListener` MI Thunks (batch 9) | `src/firmwareexe/ff_batch9_qwidget_thunks.cpp` | `-O2` | 146 (`QWidget`/`QDialog` & `ServerListener` multiple-inheritance non-virtual thunks) | 1,168 B | **146 / 146 RELOC** |
| FlashForge Printer Dialogs | `src/firmwareexe/printer_dialogs.cpp` | `-O2` | 36 (`UnloadFilament`: 14, `GuiderWifi`: 8, `GuiderLevelPrint`: 4, `HotPlug`: 3, `PrintCompleteDialog`: 3, `CompletePrintDialog`: 3, `CustomTemp`: 1) | 1,134 B | **36 / 36 RELOC** |
| FlashForge `Print` UI | `src/firmwareexe/print_ui.cpp` | `-O2` | 36 (`Print` print-screen controls, slots, signals, state handlers) | 1,120 B | **36 / 36 RELOC** |
| FlashForge `MqttManager` & `UpdateManager` | `src/firmwareexe/mqtt_update_mgr.cpp` | `-O2` | 33 (`MqttManager`: 15, `UpdateManager`: 18) | 956 B | **33 / 33 RELOC** |
| FlashForge `OrcaServer` | `src/firmwareexe/orca_server.cpp` | `-O2` | 26 (`OrcaServer` LAN/slicer server handlers & signals) | 910 B | **26 / 26 RELOC** |
| FlashForge `AppClient` | `src/firmwareexe/app_client.cpp` | `-O2` | 30 (`get/setBaseUrl`, `get/setJobId`, `get/setSliceTaskId`, `getDelayVideoInfo`, `closeNim`, `doNimLoginFailed`, `getCumulativeFilament`, `initStr`, `clearJobId`, `doEndCheckMd5`, `resetGetUserInfoRunning`, `ackCmdResult`, `set/getPostStatusThreadExit`, `get/setQuickPost`, progress/signal wrappers) | 908 B | **30 / 30 RELOC** |
| FlashForge Application Helpers (batch 8) | `src/firmwareexe/ff_batch8_app_helpers.cpp` | `-O2` | 27 (first-party application helpers, getters/setters, callbacks) | 900 B | **27 / 27 RELOC** |
| FlashForge Qt4 `moc` (`qt_static_metacall` & signals) | `src/firmwareexe/ff_batch7_moc.cpp` | `-O2` | 43 (Qt4 `moc` `qt_static_metacall`, `qt_metacall`, `std::string` signal emitters) | 858 B | **15 EXACT + 28 RELOC** |
| FlashForge `ffsdk` SDK | `src/firmwareexe/ffsdk.cpp` | `-O0` | 27 (`CommServer`, `CommListener`, `FileManager` incl. `setFileName`/`type`/`exists`/`remove`/`rename`/`copy`/`entryList`, `compareFileInfo`, `Mutex` full lifecycle, `MutexLocker`, `NetworkServer` incl. `crc32`, `NetworkSocket`, `ZipImpl`) | 844 B | **14 EXACT + 13 RELOC** |
| FlashForge UI Dialogs & Wizards | `src/firmwareexe/ff_batch7_ui2.cpp` | `-O2` | 32 (`Home`, `SelectDialog`, `ConfirmDialog`, `NetworkWifi`/`NetworkStatic`, `LoadFilament`/`ChangeFilament`, `CloudDownLoadProgress`, `UpdateFirmwareDialog`, `DelayDialog`, `Guider*`, `License`, `QrencodeApp`, `DrawWidget`, `ErrorDialog`, `CancelDialog`, `CloudSlice*Dialog`) | 820 B | **32 / 32 RELOC** |
| FlashForge `CloudClient` / `ffupserver` Final (batch 8) | `src/firmwareexe/ff_batch8_final_o0.cpp` | `-O0` | 4 (`CloudClient::~CloudClient`, `readRegistrationCodeFromLocal`, `ffupserver::UpdateServerImpl::~UpdateServerImpl`/`download`) | 804 B | **4 / 4 RELOC** |
| FlashForge UI Extra (batch 8) | `src/firmwareexe/ff_batch8_ui_extra.cpp` | `-O2` | 5 (`MainWindow::guiderPrintResult`/`showCloudDownloadProgress`/`setPrinterStatus`, `Settings::closeAllWidget`, `Print::mainDoPrintSetControl`) | 776 B | **5 / 5 RELOC** |
| FlashForge Application Final (batch 8) | `src/firmwareexe/ff_batch8_final_o2.cpp` | `-O2` | 7 (`ShowFileList::refreshCheckBox`, `Settings::showStepDetail`, `WIFINAMESPACE::isCountryKeyLine`, `DownLoadFile::downloadSaveToStr`, `OrcaMulticast::stop`, `CameraFacade::~CameraFacade`, `GuiderWifi::hideOneLableDialog`) | 762 B | **7 / 7 RELOC** |
| FlashForge `moc_serialObject` signals | `src/firmwareexe/moc_serial_object.cpp` | `-O2` | 29 (`SerialObject` Qt4 `moc` signal emitters) | 756 B | **29 / 29 RELOC** |
| FlashForge Polish & Callbacks (batch 9) | `src/firmwareexe/ff_batch9_polish.cpp` | `-O2` | 5 (`QrencodeApp::invertAndAddFive`, `AppClient::timeToString`, `Config::getRegionDomains`, `NimSendMsgCB`, `NetworkHot::initShowMsgPage`) | 664 B | **5 / 5 RELOC** |
| FlashForge `Settings` UI | `src/firmwareexe/settings_ui.cpp` | `-O2` | 23 (`Settings` dialog slots & controls) | 634 B | **23 / 23 RELOC** |
| FlashForge UI / Controller | `src/firmwareexe/flashforge_ui.cpp` | `-O2` | 59 (`Home`, `ShowFileList`, `Settings`, `Filament`, `MoreInfo`, `PreBuild`, `PrintList`, `Serial`, `Keyboard`, `Config`, `GetConfigFile`, `Print`, `Tool`, `ShowCameraPicture`, `ShowBigPicture`, `PlayCameraVideo`, `UpdateFirmwareDialog`, `UpdateMainDialog`, `FanRunInfo`, `GuiderFilament`, `GuiderLevelPrint`, `SetFanDialog`, `LcdDisplay`, `QrencodeApp`, `AppClient`, `InputCamera`, `OutputHttp`, `GuiderQrencode`, `MqttManager::MqttCallback`) | 626 B | **59 / 59 EXACT** |
| FlashForge Network & Cloud Handlers | `src/firmwareexe/ff_batch7_net.cpp` | `-O2` | 24 (`ClientAPI`, `polarUpdateStatus`, `DownLoadFile`, `AppClient` threads, `AppNetworkManager`/`VideoNetwork`, `HttpCmdManager`, `GlobalDomainManager`, `OrcaMulticast`, `RTMPControl`, `NimDisconnectCB`/`NimLogoutCB`) | 576 B | **24 / 24 RELOC** |
| FlashForge Controllers & Threads | `src/firmwareexe/ff_batch7_controllers.cpp` | `-O2` | 36 (pthread entrypoints, `Config`, `Serial`, `WIFINAMESPACE::Wifi`, `FanRunInfo`, `Utils::isThreadExists`, `CameraRun`, `server_early_exit`) | 564 B | **2 EXACT + 34 RELOC** |
| FlashForge `SerialObject` | `src/firmwareexe/serial_object.cpp` | `-O2` | 32 (`closeRealPthread`, `QMutex`-guarded `recvId`/`e0Filament`/`isPrinting`/`filamentLength`/`homedStatus`/`recoveryPrintSize`/`coolRightFan`/`realPrintSpeed`, `apiClientOpen`/`Close`, `setzAdjustPrinting`, `setSpeedPrinting`, `setNozzleHeat`, flags) | 524 B | **12 EXACT + 20 RELOC** |
| FlashForge App `-O2` Helpers (batch 9) | `src/firmwareexe/ff_batch9_app_o2.cpp` | `-O2` | 6 (`AliLiveUrlGenerator`, `buzzerPlay::start`, `restartWifiDevice`, `crashHandler`, `downloadProgress`, `domainsEqual`) | 508 B | **6 / 6 RELOC** |
| FlashForge Utils & App (batch 9) | `src/firmwareexe/ff_batch9_utils_app.cpp` | `-O2` | 11 (`QtLog`, `QrencodeApp`, `Print`, `PrintList`, `qInitResources_resource`/`qCleanupResources_resource`, `PRINTFLOG`, `setCrashLogPath`) | 470 B | **1 EXACT + 10 RELOC** |
| FlashForge `moc_mainWindow` signals | `src/firmwareexe/moc_main_window.cpp` | `-O2` | 18 (`MainWindow` Qt4 `moc` signal emitters) | 470 B | **18 / 18 RELOC** |
| FlashForge `Language` & `SelectFilament` UI | `src/firmwareexe/language_filament_ui.cpp` | `-O2` | 24 (14 `Language` selection & close slots + 10 `SelectFilament` material/temp preset slots: PLA 220°C, PLA-CF 230°C, ABS 240°C, PETG 240°C, PETG-CF 250°C, TPU 230°C, PC/PA 270°C) | 388 B | **24 / 24 RELOC** |
| FlashForge Settings/FileList `-O2` (batch 9) | `src/firmwareexe/ff_batch9_app_o2c.cpp` | `-O2` | 3 (`Settings::updateCameraPage`, `ShowFileList::preBuildRemove`, `ShowFileList::preBuildCopy`) | 370 B | **3 / 3 RELOC** |
| FlashForge Application UI & Controller (extra) | `src/firmwareexe/flashforge_app_extra.cpp` | `-O2` | 27 (`Home`: 5, `ShowFileList`: 4, `PreBuild`: 4, `NetworkWifi`: 2, `SetTempDialog`: 2, `SetParameter`: 2, `UpdateMainDialog`: 5, `NimManager`: 3) | 350 B | **27 / 27 RELOC** |
| FlashForge `ffupserver::UpdateServer` | `src/firmwareexe/update_server.cpp` | `-O0` | 8 (`ffupserver::UpdateServer` OTA update server methods) | 330 B | **8 / 8 RELOC** |
| FlashForge Singletons & Camera Launch (batch 8) | `src/firmwareexe/ff_batch8_singletons.cpp` | `-O2` | 3 (`MainWindow::startOpenShotPicture`, `MainWindow::startCamera`, `ffsdk::Singleton<CameraFacade>::instance`) | 328 B | **3 / 3 RELOC** |
| FlashForge Free Functions (batch 9) | `src/firmwareexe/ff_batch9_free_funcs.cpp` | `-O2` | 6 (`qInitResources_language`/`qCleanupResources_language`, `unwindCallback`, `pthreadM105`, `vpclose`) | 320 B | **6 / 6 RELOC** |
| FlashForge UI Slots & Callbacks | `src/firmwareexe/ff_batch7_ui.cpp` | `-O2` | 50 (UI slots, label/button/description setters, progress callbacks) | 296 B | **2 EXACT + 48 RELOC** |
| FlashForge `ffupserver` / `CloudClient` | `src/firmwareexe/ffupserver.cpp` | `-O0` | 6 (`CloudClient::doNotify`, `doConnectionStatusNotify`, `UpdateServerImpl::stopDownload`, `threadExist`, `isResponseCodeSuccess`, `NetworkManager::NetworkManager`) | 272 B | **5 EXACT + 1 RELOC** |
| FlashForge `Keyboard` UI | `src/firmwareexe/keyboard_ui.cpp` | `-O2` | 17 (`Keyboard` on-screen keyboard slots & handlers) | 270 B | **17 / 17 RELOC** |
| FlashForge App `-O2` B (batch 9) | `src/firmwareexe/ff_batch9_app_o2b.cpp` | `-O2` | 4 (`downloadProgress`, `Settings::setCalibratonButtonEnable`, `Settings::on_zAutoStop_clicked`, `AppClient::appFastUpdateStatus`) | 186 B | **4 / 4 RELOC** |
| FlashForge `moc` `qt_metacall` (batch 9) | `src/firmwareexe/ff_batch9_moc_metacall.cpp` | `-O2` | 3 (`SelectDialog`, `NetworkEth`, `GuiderPrintState` `qt_metacall`) | 126 B | **3 / 3 RELOC** |
| FlashForge `MachineInfo` | `src/firmwareexe/machine_info.cpp` | `-O2` | 26 (`on_back_pressed` 10s debug hold timer, `on_back_released`, `copy/upload` status signals, `btnUpdate2`/`btnName2`/`btnLanguage2`/`btnLocal2`/`btnExtruderType2`/`btnAdmReset`/switch handlers) | 120 B | **26 / 26 RELOC** |
| FlashForge `ffsdk::FileHandle` | `src/firmwareexe/ffsdk_file_handle.cpp` | `-O0` | 4 (`FileHandle`, `handle`, `autoClose`, `setAutoClose`) | 108 B | **4 / 4 EXACT** |
| FlashForge `GlobalDomainManager` | `src/firmwareexe/global_domain_manager.cpp` | `-O2` | 1 (`nextFailBackoffMs`) | 102 B | **1 / 1 EXACT** |
| FlashForge `WIFINAMESPACE::WifiInfo` | `src/firmwareexe/wifi_info.cpp` | `-O2` | 14 (`setSignalLevel`, `setLockedFlag`, `setEapMothod`, `setEapPhase2`, `setPassword`, `setIdentity`, `setWifiMgmt`, `setSSIDName`, `setConnect`, `wifiMgmt`, `eapMethod`, `eapPhsae2`, `signalLevel`, `locked`) | 62 B | **10 EXACT + 4 RELOC** |
| FlashForge `NimManager` | `src/firmwareexe/nim_manager.cpp` | `-O2` | 5 (`getNimCntStatus`, `setConnectStatus`, `nimCleanup`, `delayLogin`, `doKickout`) | 30 B | **5 / 5 EXACT** |
| **First-Party Subtotal** | **92 C++ TUs** | | **2,005 functions** | **104,170 B** | **169 EXACT + 1,836 RELOC (100.0%)** |

### Static Third-Party Libraries (`LIBRARY` — 1,907 / 11,101 funcs, 86,598 / 1,013,392 B, 544 EXACT + 1,363 RELOC)

| Component | Source TU | Opt | Functions | Matched Bytes | Status |
|---|---|---|---:|---:|---|
| `aliyun-oss-cpp-sdk` (`Outcome<E,R>`, batch 8) | `src/firmwareexe/lib_batch8_oss_outcome.cpp` | `-O0` | 208 (`AlibabaCloud::OSS::Outcome<OssError, *>` ctors, dtors, `isSuccess`, `error`, `result`) | 10,258 B | **28 EXACT + 180 RELOC** |
| `aliyun-oss-cpp-sdk` (PIC destructors, batch 9) | `src/firmwareexe/lib_batch9_oss_dtors_pic.cpp` | `-O0` | 103 (`AlibabaCloud::OSS` `-fPIC` destructors) | 8,052 B | **103 / 103 RELOC** |
| `aliyun-oss-cpp-sdk` (`OssClient`, batch 9) | `src/firmwareexe/lib_batch9_oss_client.cpp` | `-O0` | 131 (`AlibabaCloud::OSS::OssClient` methods) | 6,396 B | **131 / 131 RELOC** |
| `aliyun-oss-cpp-sdk` (result ctors, batch 9) | `src/firmwareexe/lib_batch9_oss_result_ctors.cpp` | `-O0` | 78 (`AlibabaCloud::OSS` result constructors) | 6,224 B | **78 / 78 RELOC** |
| `aliyun-oss-cpp-sdk` (`master`, batch 7) | `src/firmwareexe/lib_batch7_oss_sdk.cpp` | `-O0` | 212 (`AlibabaCloud::OSS` model getters/setters, requests, results, metadata, encryption, lifecycle, logging, CORS, website, tagging) | 5,124 B | **164 EXACT + 48 RELOC** |
| `tinyxml2` (`aliyun-oss-cpp-sdk`, batch 8) | `src/firmwareexe/lib_batch8_tinyxml2.cpp` | `-O0` | 69 (`XMLPrinter`, `XMLElement`, `XMLNode`, `XMLDocument`, `XMLAttribute`, `StrPair`, `MemPoolT`, `-fPIC`) | 4,792 B | **16 EXACT + 53 RELOC** |
| `aliyun-oss-cpp-sdk` (PIC copy/move ctors, batch 9) | `src/firmwareexe/lib_batch9_oss_ctors_cm_pic.cpp` | `-O0` | 46 (`AlibabaCloud::OSS` `-fPIC` copy/move constructors) | 4,152 B | **46 / 46 RELOC** |
| `aliyun-oss-cpp-sdk` (PIC default ctors, batch 9) | `src/firmwareexe/lib_batch9_oss_ctors_def_pic.cpp` | `-O0` | 55 (`AlibabaCloud::OSS` `-fPIC` default constructors) | 4,032 B | **55 / 55 RELOC** |
| `aliyun-oss-cpp-sdk` (destructors, batch 8) | `src/firmwareexe/lib_batch8_oss_dtors.cpp` | `-O0` | 116 (`AlibabaCloud::OSS` request/result/client/strategy destructors `D0Ev`/`D2Ev`) | 3,480 B | **116 / 116 RELOC** |
| `tinyxml2` (`aliyun-oss-cpp-sdk`, extra) | `src/firmwareexe/tinyxml2_extra.cpp` | `-O0` | 64 (`XMLNode`, `XMLText`, `XMLComment`, `XMLDeclaration`, `XMLUnknown`, `XMLAttribute`, `XMLElement`) | 2,976 B | **4 EXACT + 60 RELOC** |
| `jsoncpp` (`aliyun-oss-cpp-sdk`, extra) | `src/firmwareexe/jsoncpp_extra.cpp` | `-O0` | 50 (`StaticString`, `Value`, `Value::CZString`, `Value::CommentInfo`) | 1,796 B | **22 EXACT + 28 RELOC** |
| `aliyun-oss-cpp-sdk` (`master`) | `src/firmwareexe/oss_sdk.cpp` | `-O0` | 64 (`OssError`, `Error`, `Credentials`, `Part`, `Url`, `HttpMessage`, `HttpRequest`, `HttpResponse`) | 1,768 B | **26 EXACT + 38 RELOC** |
| `jsoncpp` (`aliyun-oss-cpp-sdk`, batch 9) | `src/firmwareexe/lib_batch9_jsoncpp.cpp` | `-O0` | 42 (`Json::Value`, iterators, readers, builders) | 1,616 B | **4 EXACT + 38 RELOC** |
| `jsoncpp` (`aliyun-oss-cpp-sdk`, batch 8) | `src/firmwareexe/lib_batch8_jsoncpp.cpp` | `-O0` | 43 (`Json::ValueIteratorBase`, `ValueConstIterator`, `ValueIterator`, `Value`, `PathArgument`, `CommentInfo`) | 1,568 B | **2 EXACT + 41 RELOC** |
| `jsoncpp` (`aliyun-oss-cpp-sdk`) | `src/firmwareexe/jsoncpp.cpp` | `-O0` | 33 (`Value::CommentInfo`, `Value::CZString`, `Value`, `StaticString`, `Features`, `Reader`, `OurReader`, `FastWriter`) | 1,550 B | **33 / 33 EXACT** |
| `jsoncpp` (`AlibabaCloud::OSS::Json`, batch 8) | `src/firmwareexe/lib_batch8_oss_jsoncpp.cpp` | `-O0` | 42 (`AlibabaCloud::OSS::Json::Reader`, `OurReader`, `ValueIteratorBase`, `ValueConstIterator`, `ValueIterator`, `Value`) | 1,528 B | **2 EXACT + 40 RELOC** |
| `aliyun-oss-cpp-sdk` (copy/move ctors, batch 9) | `src/firmwareexe/lib_batch9_oss_ctors_cm.cpp` | `-O0` | 22 (`AlibabaCloud::OSS` copy/move constructors) | 1,486 B | **22 / 22 RELOC** |
| `aliyun-oss-cpp-sdk` (default ctors, batch 9) | `src/firmwareexe/lib_batch9_oss_ctors_def.cpp` | `-O0` | 25 (`AlibabaCloud::OSS` default constructors) | 1,408 B | **25 / 25 RELOC** |
| `libqrencode 4.0.2` (`mask.c`) | `src/firmwareexe/mask.c` | `-O2` | 10 (`Mask_mask0`..`Mask_mask7`, `Mask_calcN1N3`, `Mask_evaluateSymbol`) | 1,388 B | **9 EXACT + 1 RELOC** |
| `tinyxml2` (`aliyun-oss-cpp-sdk`) | `src/firmwareexe/tinyxml2.cpp` | `-O0` | 54 (`StrPair`, `XMLVisitor`, `XMLUtil`, `XMLNode`, `XMLText`, `XMLComment`, `XMLDeclaration`, `XMLUnknown`, `XMLAttribute`, `XMLElement`, `XMLDocument`) | 1,372 B | **48 EXACT + 6 RELOC** |
| `aliyun-oss-cpp-sdk` (destructors, batch 9) | `src/firmwareexe/lib_batch9_oss_dtors.cpp` | `-O0` | 25 (`AlibabaCloud::OSS` destructors) | 1,346 B | **25 / 25 RELOC** |
| `jsoncpp` (`aliyun-oss-cpp-sdk`, batch 7) | `src/firmwareexe/lib_batch7_jsoncpp.cpp` | `-O0` | 46 (`Value`, `ValueIteratorBase`, `ValueConstIterator`, `ValueIterator`, `PathArgument`, `StyledWriter`, `StyledStreamWriter`, `StreamWriterBuilder`, `CharReaderBuilder`) | 1,266 B | **5 EXACT + 41 RELOC** |
| `tinyxml2` (`aliyun-oss-cpp-sdk`, batch 9) | `src/firmwareexe/lib_batch9_oss_tinyxml2.cpp` | `-O0` | 26 (`tinyxml2` `-fPIC` methods) | 1,222 B | **1 EXACT + 25 RELOC** |
| `tinyxml2` (`aliyun-oss-cpp-sdk`, batch 7) | `src/firmwareexe/lib_batch7_tinyxml2.cpp` | `-O0` | 44 (`XMLNode`, `XMLElement`, `XMLDocument`, `XMLPrinter`, `MemPoolT`, `DynArray`) | 1,214 B | **20 EXACT + 24 RELOC** |
| `aliyun-oss-cpp-sdk` (`master`, batch 8) | `src/firmwareexe/lib_batch8_oss_sdk.cpp` | `-O0` | 41 (`PutObjectRequest`, `OssRequest`, `OssObjectRequest`, `OssResumableBaseRequest`, `ServiceRequest`, `SetBucketAclRequest`, `DeleteObjectsRequest`) | 1,136 B | **32 EXACT + 9 RELOC** |
| `minizip` (`unzip.c`) | `src/firmwareexe/unzip.c` | `-O0` | 12 (`strcmpcasenosensitive_internal`, `unzGetGlobalInfo64`, `unzGetGlobalInfo`, `unz64local_DosDateToTmuDate`, `unzGetFilePos64`, `unzGetCurrentFileZStreamPos64`, `unztell`, `unztell64`, `unzeof`, `decrypt_byte`, `update_keys`, `unz64local_getByte`) | 1,114 B | **12 / 12 EXACT** |
| `paho-mqtt-c 1.3.13` | `src/firmwareexe/paho_mqtt_c.c` | `-O2` | 28 (`MQTTTime_difftime`, `MQTTLenStringRead`, `MQTTPacket_VBIlen`, `MQTTPacket_VBIdecode`, `readInt`/`writeInt`/`readInt4`/`writeInt4`/`readChar`/`writeChar`, `List*`, `Tree*`, `isRed`/`isBlack`, comparators) | 756 B | **28 / 28 EXACT** |
| `zlib 1.2.11` (`adler32.c`) | `src/firmwareexe/adler32.c` | `-O3` | 1 (`adler32_z`) | 754 B | **1 / 1 EXACT** |
| `jsoncpp` (`AlibabaCloud::OSS::Json`, batch 9) | `src/firmwareexe/lib_batch9_oss_jsoncpp.cpp` | `-O0` | 15 (`AlibabaCloud::OSS::Json` `-fPIC` methods) | 682 B | **1 EXACT + 14 RELOC** |
| `zlib 1.2.11` (`inflate.c`) | `src/firmwareexe/inflate.c` | `-O3` | 8 (`inflateResetKeep`, `inflatePrime`, `inflateGetHeader`, `inflateSyncPoint`, `inflateUndermine`, `inflateValidate`, `inflateMark`, `inflateCodesUsed`) | 596 B | **8 / 8 EXACT** |
| `aliyun-oss-cpp-sdk` (methods, batch 9) | `src/firmwareexe/lib_batch9_oss_methods.cpp` | `-O0` | 21 (`AlibabaCloud::OSS` model & client methods) | 560 B | **21 / 21 RELOC** |
| `zlib 1.2.11` / `minizip` (batch 7) | `src/firmwareexe/lib_batch7_zlib_minizip.c` | `-O2`/`-O0` | 19 (4× `zlib 1.2.11 (zutil.c)` + 15× `minizip (unzip.c / zip.c / ioapi.c)`) | 534 B | **19 / 19 RELOC** |
| `minizip` (`zip.c`) | `src/firmwareexe/zip.c` | `-O0` | 5 (`update_keys`, `init_linkedlist`, `zip64local_putValue`, `zip64local_putValue_inmemory`, `zip64local_TmzDateToDosDate`) | 532 B | **5 / 5 EXACT** |
| `librtmp` (`amf.c`) | `src/firmwareexe/amf.c` | `-O2` | 21 (`AMF_Decode*`, `AMF_Encode*`, `AMFProp_*`, `AMF3ReadInteger`, `AMF_CountProp`) | 528 B | **21 / 21 EXACT** |
| `librtmp` (`log.c` / `rtmp.c` / `amf.c`, batch 7) | `src/firmwareexe/lib_batch7_rtmp.c` | `-O2` | 19 (`AMFProp_*`, `AMF_*`, `RTMP_Log*`, `RTMP_*`) | 458 B | **19 / 19 RELOC** |
| `libqrencode 4.0.2` (`qrencode.c` / `qrinput.c` / `bitstream.c`, batch 7) | `src/firmwareexe/lib_batch7_qrencode.c` | `-O2` | 18 (`BitStream_*`, `QRinput_*`, `QRcode_*`) | 454 B | **18 / 18 RELOC** |
| `zlib 1.2.11` (`crc32.c`) | `src/firmwareexe/crc32.c` | `-O3` | 1 (`crc32_combine_`) | 400 B | **1 / 1 EXACT** |
| `libqrencode 4.0.2` (`mmask.c`) | `src/firmwareexe/mmask.c` | `-O2` | 4 (`MMask_mask0`..`MMask_mask3`) | 394 B | **4 / 4 EXACT** |
| `minizip` (`ioapi.c`) | `src/firmwareexe/ioapi.c` | `-O0` | 4 (`call_zopen64`, `call_zseek64`, `call_ztell64`, `fill_zlib_filefunc64_32_def_from_filefunc32`) | 362 B | **4 / 4 EXACT** |
| `libqrencode 4.0.2` (`qrencode.c` / `qrinput.c`) | `src/firmwareexe/qrencode.c` | `-O2` | 12 (`FrameFiller_next`, `QRcode_List_size`, `QRcode_APIVersion`, `QRcode_clearCache`, `QRinput_isSplittableMode`, `QRinput_getVersion`, `QRinput_getErrorCorrectionLevel`, `QRinput_estimateBitsMode*`, `QRinput_Struct_setParity`) | 328 B | **12 / 12 EXACT** |
| `paho-mqtt-cpp 1.2` (batch 8) | `src/firmwareexe/lib_batch8_mqttpp.cpp` | `-O2` | 31 (`mqtt::callback`, `mqtt::async_client`, `mqtt::token`, `mqtt::message`, `mqtt::connect_options` methods) | 298 B | **16 EXACT + 15 RELOC** |
| `paho-mqtt-cpp 1.2` (batch 9) | `src/firmwareexe/lib_batch9_mqttpp.cpp` | `-O2` | 11 (`mqtt::` C++ wrapper methods) | 286 B | **11 / 11 RELOC** |
| `paho-mqtt-c 1.3.13` (batch 7) | `src/firmwareexe/lib_batch7_paho_mqtt.c` | `-O2` | 13 (`MQTT*` / `Tree*` / `List*` / `Log*` helpers) | 190 B | **5 EXACT + 8 RELOC** |
| `librtmp` (`rtmp.c`) | `src/firmwareexe/rtmp.c` | `-O2` | 9 (`GetDigestOffset2`, `RTMPPacket_Reset`, `RTMP_LibVersion`, `RTMP_EnableWrite`, `RTMP_GetDuration`, `RTMP_IsConnected`, `RTMP_Socket`, `RTMP_IsTimedout`, `RTMP_SetBufferMS`) | 136 B | **9 / 9 EXACT** |
| `paho-mqtt-c 1.3.13` (batch 8) | `src/firmwareexe/lib_batch8_paho_mqtt.c` | `-O2` | 3 (`MQTTPacket_name`, `Log_setTraceCallback`, `Thread_destroy_cond`, `-fPIC`) | 68 B | **3 / 3 RELOC** |
| `zlib 1.2.11` (batch 8) | `src/firmwareexe/lib_batch8_zlib_minizip.c` | `-O2` | 2 (`get_crc_table`, `adler32`) | 14 B | **2 / 2 RELOC** |
| `zlib 1.2.11` (`zutil.c`) | `src/firmwareexe/zutil.c` | `-O2` | 1 (`zlibCompileFlags`) | 4 B | **1 / 1 EXACT** |
| **Library Subtotal** | **47 C/C++ TUs** | | **1,907 functions** | **86,598 B** | **544 EXACT + 1,363 RELOC (100.0%)** |
| **Grand Total** | **139 TUs** | | **3,912 functions** | **190,768 B** | **713 EXACT + 3,199 RELOC (100.0%)** |

Exact verification output (`REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains rebrew test --all --no-promote`):

```text
Found 3912 annotations (3912 unique VAs); inventory: 0 functions (thunks: 0)

Batch Summary

  3912 functions tested across 139 file(s)

  EXACT          713  ( 18.2%)  ███████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░
  RELOC         3199  ( 81.7%)  ████████████████████████████████░░░░░░░░

  No status changes.
```

## Rebrew 6.147.0 Verification Notes & Observed Gaps

Tested with `rebrew 6.147.0` and `REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains`:

- `rebrew test --all --no-promote` — **Pass** (`3912 functions tested across 139 file(s)`, `EXACT 713 (18.2%)`, `RELOC 3199 (81.7%)`, `No status changes.`).
- `rebrew binary fingerprints` — **Pass** (loads ELF, `arch=arm32`, 39 sections, hashes & entropy).
- `rebrew binary asm show 0xb57dd --size 8` (`SerialObject::stopBuild`) and `0xb5509 --size 144` (`SerialObject::setChamberFanControl`) — **Pass** (clean Thumb-2 disassembly, odd Thumb entry VA handled properly).
- **Observed Rebrew gaps:**
  1. `toolchains/` overlay is not auto-discovered from the project directory; callers must export `REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains`.
  2. `rebrew binary info` does not exist in `6.147.0` (use `rebrew binary fingerprints` or `rebrew binary analyze`).
  3. `rebrew doctor --json` emits a false-positive `Toolchain alignment` warning (`detected delphi (Delphi RTL strings present)`) on this ARM32 Linux GCC 4.9.4 Qt4 C++ ELF.
  4. `rebrew doctor --json` reports `Compiler: Wine is not installed or not in PATH` when a `runtime = "native"` overlay toolchain has no `compiler.command` in `rebrew-project.toml` — even when `host_path` is set in the overlay and `rebrew test` succeeds natively.
  5. `rebrew diff <va>` ignores a native overlay toolchain's `host_path` and fails with `Compiler not found: [Errno 2] No such file or directory: 'wine'` when `compiler.command` is omitted from `rebrew-project.toml`.
  6. A project-relative `compiler.command` (e.g. `../../build/toolchains/...`) passes `rebrew doctor` (resolved against `cfg.root`) but fails in `rebrew test` (`[Errno 2] No such file or directory`) because `rebrew test` executes the compiler from a temp build workdir without resolving relative `compiler.command` paths against `cfg.root`.
  7. `host_path` in a `toolchains/*.toml` overlay is not resolved relative to the project root before `cwd=workdir`, requiring an absolute `host_path` for native execution.

