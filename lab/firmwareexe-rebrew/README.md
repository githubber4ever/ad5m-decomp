# `firmwareExe` Rebrew lab (FlashForge Adventurer 5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and toolchain fingerprint for stock `firmwareExe` (Adventurer 5M Pro 5.2.0).

> **Important:** Never commit stock binaries. Extract `firmwareExe` into gitignored `../../build/firmwareexe-rebrew/` via [`extract-firmwareexe.py`](extract-firmwareexe.py).
> - Dependencies & attribution: [`DEPENDENCIES.md`](DEPENDENCIES.md) (29 `DT_NEEDED` libs, 6 static third-party libs, `.symtab` counts, upstream URLs, `LIBRARY` vs `FUNCTION` rules).
> - Codegen patterns: [`CODEGEN-PATTERNS.md`](CODEGEN-PATTERNS.md) (GCC 4.9.4 Thumb-2, Qt 4.8.6, EH split, `.bss`/`.rodata` anchors, inlining, `QDebug`, `_GLOBAL__sub_I_*`).

## Reconstruction metrics

| Metric | Value | Notes |
|---|---|---|
| Scope | 18,784 funcs / 2,970,216 B (source + `match-lib`) | Clean-room C/C++ (zero inline asm / raw opcode blobs): first-party C++ (`-O2`/`-O0`, staged Qt 4.8.6 headers for `QBasicAtomicInt`/`QMutexLocker`/`QString`) and static/weak libs (`aliyun-oss-cpp-sdk`, `jsoncpp`, `tinyxml2` `-O0 -fPIC -fno-exceptions`; `libstdc++` 4.9.4 weak STL; `paho-mqtt-c 1.3.13` & `paho-mqtt-cpp 1.2.0` `-O3 -DNDEBUG -fPIC`; `librtmp 2.4` & `libqrencode 4.0.2` `-O2`; `minizip` `-O0`; `zlib 1.2.11` `-O3`; `Qt 4.8.6` inline/templates) |
| Target (`firmwareExe`, 5.2.0 Pro) | 9,946,238 B (9.5 MiB, 39 sections) | Unstripped `.symtab`, SHA-256 `7cb00b58…` |
| Symbol / TU inventory | 23,751 `FUNC` (`23,553` non-zero, `4,020,366 B`) / 440 `STT_FILE` | 23,558 Thumb-2 + 193 ARM stubs; 94 `moc_*.cpp`; 5,209 first-party (2,482,496 B) vs 18,344 static/weak lib (1,537,870 B; 11,101 core static / 1,013,392 B) |
| First-party (`FUNCTION`), Batch 11 snapshot | 2,516 / 5,209 (48.30%): 182E + 2,334R | 253,754 / 2,482,496 B (10.22%) across 113 TUs (105 Batch 1–10 + 8 Batch 11 `ff_batch11_*.cpp`) |
| Static/weak libs (`LIBRARY`), Batch 11 snapshot | 9,817 / 18,344 (53.52%): 2,926E + 6,891R | 707,428 / 1,537,870 B (46.00%) = 1,907 source-backed (86,598 B, 47 TUs) + 7,910 `match-lib` (620,830 B, 11 libs; see table below) |
| **Total Reconstructed / Matched** | **18,784 / 18,989 (98.92%): 4,138 EXACT + 14,646 RELOC** | **2,970,216 / 3,559,576 B (83.44% `.text`)**: EXACT 118,034 B, RELOC 2,852,182 B. 18,989 = unique addresses of 23,553 non-zero `FUNC` symbols; Batch 11 snapshot rows count symbols. |
| Toolchain / ABI | Verified end-to-end | Linaro GCC 4.9.4 (`4.9-2017.01`), `eglibc 2.19`, Qt 4.8.6 `qmake`, pure soft-float Thumb-2 (`0` VFP / 1,314,663 insns) |
| Rebrew CLI, Batch 11 snapshot | Pass (`rebrew 6.153.0`) | `rebrew test --all --no-promote`: 4,423 funcs across 160 files: 726 EXACT (16.4%), 3,697 RELOC (83.5%), no status changes (+ 7,910 `match-lib` rows in `rebrew-functions.toml`) |

### What RELOC does not check

EXACT compares every byte. RELOC compares instructions but ignores relocated operands (call targets, string/data addresses), so a RELOC match can still reference the wrong target or text.

[`tools/audit_operands.py`](tools/audit_operands.py) checks operands against stock:

```bash
python3 lab/firmwareexe-rebrew/tools/audit_operands.py --jobs 4
```

2026-12-25 result: 6,945 functions, 112,881 operands checked:

| Operands | Result |
|---:|---|
| 24 | Differ in Qt resource init functions (sources keep placeholders for vendor artwork/translations) |
| 2 | False positives in `httplib::Server::process_request` and `write_response_core` (section anchor for status table) |
| 1,026 | Unknown (missing from stock `.symtab`) |

Matched functions without a local source file are not operand-audited. `build-firmwareexe.py --verify` also does not catch wrong operands: it splices into a copy of stock and retains stock operands where ours differ, matching stock SHA-256 by construction.

With the default source extension, `rebrew test --all` skips C++ files containing only source anchors; verify those via `rebrew test <file> --va <addr> --symbol <ELF-name> --size <bytes> --cflags <flags> --no-promote` plus the operand audit. Under bulk C++ discovery, repeated local clone names can make call relocations ambiguous (e.g. both `MachineInfo` name receivers call the stock string-disposal clone at `0x0019b548`); explicit verification and the operand audit agree.

## Setup

Run from repo root:

1. **Host prerequisites & `rebrew` (`>= 6.149.0`, Python 3.11+):**
   ```bash
   sudo apt-get update && sudo apt-get install -y python3 python3-pip curl tar xz-utils
   pipx install "git+https://github.com/maci0/rebrew.git"
   rebrew --version   # expect >= 6.149.0
   ```
2. **Linaro GCC 4.9.4 (`4.9-2017.01`)** (gitignored in `build/toolchains/`; fetched from Armbian mirror because `releases.linaro.org` redirects 4.9, MD5 `7d409a976ac5bb68fe52b9c1dc503734`):
   ```bash
   mkdir -p build/toolchains
   curl -fSL -o build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz \
     https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz
   echo "7d409a976ac5bb68fe52b9c1dc503734  build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz" | md5sum -c -
   tar -xf build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz -C build/toolchains/
   TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin"
   sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/firmwareexe-rebrew/toolchains/linaro-arm-4.9.4.toml
   ```
3. **Extract stock `firmwareExe` (`5.2.0` Pro)** from [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) (`blobs/stock/Adventurer5MPro-5.2.0.tgz`) or official OTA (`5.2.0`/`3.2.5`+):
   ```bash
   ./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz
   echo "7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100  build/firmwareexe-rebrew/firmwareExe" | sha256sum -c -
   ```
4. **Stage upstream Qt 4.8.6 headers (Batch 11+)** in `build/upstream-libs/qt-4.8.6/include/` from `third_party/qt` (`v4.8.6`) so GCC 4.9.4 emits exact `QBasicAtomicInt` (`ldrex`/`add.w`/`strex`/`teq` + `dmb sy` via `qatomic_armv{7,6}.h`) and `QMutexLocker` without inline asm:
   ```bash
   make setup      # init third_party/qt, syncqt, qconfig.h
   make setup-qt   # Qt headers only (after submodule init)
   ```
5. **Verify & run Rebrew:**
   ```bash
   cd lab/firmwareexe-rebrew
   export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
   rebrew toolchain status linaro-arm-4.9.4-gcc --json
   rebrew toolchain status linaro-arm-4.9.4-g++ --json
   rebrew binary fingerprints && rebrew test --all --no-promote
   rebrew binary asm show 0xb57dd --size 8   # SerialObject::stopBuild()
   ```
6. **Pre-extracted C++ / Qt 4 / DWARF metadata & scaffolds** (generated by [`tools/cpp_elf_import.py`](../../tools/cpp_elf_import.py); regenerate via `make import-firmwareexe-meta` after promoting new matches):
   - `include/classes/*.h`: 130 first-party class headers (RTTI, Qt4 `Q_OBJECT` signals/slots/properties/enums, vtables, `.symtab` methods).
   - `include/dwarf_types.h`: DWARF struct layouts with byte offsets (from `libqrencode`).
   - `metadata/`: `summary.json`, `tu-coverage.txt` (431 `STT_FILE` TUs sorted by remaining bytes), `classes-rtti.json` (557 classes), `qt4-metaobjects.{json,txt}` (94 `QMetaObject`s).
   - `skeletons/*.cpp`: format-3 (`// ADDRESS:`/`// SYMBOL:`) unmatched stubs kept outside `src/firmwareexe/` so `rebrew test --all` builds only verified TUs.

## Target binary (`Adventurer5MPro-5.2.0.tgz`)

- Path: `Adventurer5MPro-5.2.0.tgz` → `software-5.2.0.tar.xz` (uncompressed GNU tar) → `./firmwareExe`
- Size: 9,946,238 B (9.5 MiB) · SHA-256: `7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100` · Build ID: `2c17b1316aa05d4be2415c7265cddab5fa7634a5`
- Non-Pro `Adventurer5M-5.2.0.tgz` ships a distinct `firmwareExe` (`0a3543529ff38e0b8b5c30f4f4483d61cc0a46c790c43db85c9e978b61711f3b`).

## Inferred toolchain and ABI

Full machine-readable audit: [`toolchain-fingerprint.json`](toolchain-fingerprint.json).

| Property | Inferred value | Primary evidence |
|---|---|---|
| Compiler / tarball | Linaro GCC 4.9-2017.01 (`4.9.4`) · `gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi` | `.comment`; `STT_FILE` `/opt/ad5dm-env/gcc-linaro-4.9.4-.../crti.o` |
| Triple / AS / libc | `arm-linux-gnueabi`, GNU AS 2.24.0, `eglibc 2.19` (`GLIBC_2.17`, Linux 2.6.31) | `INTERP` `/lib/ld-linux.so.3`, DWARF `DW_AT_{comp_dir,producer}`, `.note.ABI-tag` |
| C++ ABI | `libstdc++.so.6` (`GLIBCXX_3.4.20`, `CXXABI_1.3.5`, `CXXABI_ARM_1.3.3`), `-std=gnu++11`, `_GLIBCXX_USE_CXX11_ABI=0` | Pre-GCC-5 string/list ABI |
| CPU / FP ABI | ARMv7-A (Cortex-A9), Thumb-2 (`-mthumb`), pure soft-float (`-mfloat-abi=soft`) | `e_flags 0x5000202`, entry `0x3b09d`, 23,558 Thumb + 193 ARM stubs, `__aeabi_*`, 0 VFP / 1,314,663 insns (`Tag_FP_arch: VFPv3-D16` is Linaro default) |
| Optimization / EH | `-O2`, exceptions + RTTI on | `qrencode` DWARF, interleaved `movw`/`movt`, PLT tail `b.w`, omitted frame pointers, `.ARM.extab` 340 KB, `.ARM.exidx` 49 KB, 560 `_ZTI*` |
| Symbols / Debug | Unstripped `.symtab` (23,751 `FUNC`, 440 `STT_FILE`); DWARF only on eglibc CRT/io + `qrencode-4.0.2` (17 CUs) | First-party C++ compiled without `-g` |
| Build system | Qt 4.8.6 `qmake` | 94 `moc_*.cpp`, 2 `qrc_*.cpp`, `RPATH=/opt/Guider3Plus/qt4.8.6/lib`, `../source/...`, no CMake |

**Mitigations:** No PIE (`ET_EXEC`, `0x10000`), no RELRO, NX on (`PT_GNU_STACK` `RW`), no stack canary, no `FORTIFY_SOURCE`, `RPATH=/opt/Guider3Plus/qt4.8.6/lib`.

## Linked libraries

- **Dynamic (`DT_NEEDED`, corroborated by `env.cfg` in OTA `library-2.5.0.tar.xz`):** Qt 4.8.6 (`libQt{Gui,Network,Core}.so.4`), OpenSSL 1.0.2d (`lib{ssl,crypto}.so.1.0.0`), libcurl 7.55.1 (`libcurl.so.4`), Boost 1.58.0 (`libboost_{random,system,date_time}`), FFmpeg 4.0.2 (`libav{util.56,format.58,codec.58,device.58,filter.7}`, `libpostproc.55`, `libsw{resample.3,scale.5}`) + `libx264.so.148`, tslib 1.12 (`libts.so.0`), Socket.IO (`libssioclient_arm.so.1`), NetEase NIM (`libnim.so`, `libnim_chatroom.so`).
- **Statically linked:** Paho MQTT C 1.3.13 (`/opt/mqtt/paho.mqtt.c-1.3.13`) + C++ (`mqttpp`) 1.2; Alibaba Cloud OSS C++ SDK (`/opt/AD4/tools/aliyun-oss-cpp-sdk-master`, embeds `jsoncpp` & `tinyxml2`); `libqrencode` 4.0.2 (`/opt/AD4/tools/qrencode-4.0.2`); `zlib` 1.2.11 + `minizip` (`zip.c`, `unzip.c`, `ioapi.c`); `librtmp` (`../source/librtmp/*.c`).

## Cross-release toolchain comparison (`2.3.1` vs `3.1.3` vs `5.2.0`)

Identical toolchain across all three releases (`.comment`, `.ARM.attributes`, `e_flags 0x5000202`, `.note.ABI-tag` Linux 2.6.31):

| Release | Size | `FUNC` | Host toolchain path | Qt `RPATH` | Notable changes |
|---|---:|---:|---|---|---|
| `2.3.1` | 4.6 MiB | 10,879 | `/opt/AD4/tools/gcc-linaro-4.9.4-...` | `/opt/AD4/qt-gm-4.8.6-arm/lib` | Baseline (no NIM, OSS, or Paho MQTT) |
| `3.1.3` | 8.5 MiB | 21,375 | `/opt/AD4/tools/gcc-linaro-4.9.4-...` | `/opt/AD4/qt-gm-4.8.6-arm/lib` | Added NetEase NIM (`libnim*`), `libdl`, Aliyun OSS SDK |
| `5.2.0` | 9.5 MiB | 23,751 | `/opt/ad5dm-env/gcc-linaro-4.9.4-...` | `/opt/Guider3Plus/qt4.8.6/lib` | Added Paho MQTT C 1.3.13 + C++ 1.2 |

## Matched functions (pre-Batch-11: 11,927, plus Batch 11 breakdown below)

All 4,049 pre-Batch-11 source-backed functions (`250,826 B`, 152 TUs under `src/firmwareexe/`) are clean-room C/C++ verified with Linaro 4.9.4 (`rebrew test --all --no-promote`), alongside 7,878 `match-lib` upstream functions (`618,608 B`). First-party is `kind = "FUNCTION"`; third-party/weak STL is `kind = "LIBRARY"`. Status notation: `E` = EXACT, `R` = RELOC.

### First-party FlashForge (`FUNCTION`: 2,142 / 5,209 funcs, 164,228 / 2,482,496 B, 178E + 1,964R)

All TUs under `src/firmwareexe/`:

| TU | Opt | Funcs / Scope | Bytes | Status |
|---|---|---|---:|---|
| `ff_batch10_ui_core.cpp` | `-O2` | 30 (`MainWindow::showMainIcon` 2,704 B, `changeMainwindow`, 13 lang slots, `MoreInfo` 4, `MachineInfo::doTranslationLabel`, `buzzerPlay` 4, `Print` 2, `GuiderWifi::doInitWifi`) | 16,146 | 30R |
| `ff_batch10_o0_sdk2.cpp` | `-O0` | 11 (remaining `-O0` `ffupserver::UpdateServerImpl` & `NetworkManager` incl. `checkUpdateForNewServer` 3,418 B, `feedback` 2,026 B, `getUpdateDownLoadUrl` 1,758 B) | 14,640 | 11R |
| `ff_batch9_struct_dtors.cpp` | `-O2` | 31 (`AppRegInfo`, `StatusDetail`, `PrinterInfo`, `MqttMgrRegInfo`, `platform_config`, `general_config`, `webConsole_info`, `region_domains`, etc.) | 14,224 | 31R |
| `ff_batch9_config_str.cpp` | `-O2` | 46 (`Config` string getters/setters/`init*Config`, `OrcaServer`, `PolarClient::sendCancelStatus`, `AppPostStatus::~AppPostStatus`) | 10,262 | 46R |
| `ff_batch8_config_set.cpp` | `-O2` | 69 (`Config::set*` persistent INI writers) | 9,284 | 69R |
| `ff_batch10_net_cloud.cpp` | `-O2` | 18 (`AppClient` 8, `AppRegInfo`, `GlobalDomainManager` 2, `HttpCmdManager`, `UpdateManager` 2, `VideoNetwork::post`, `DownLoadFile::postFormData`, `NimManager::sendP2PDataMsg`, `MqttManager::qt_static_metacall`) | 9,238 | 18R |
| `ff_batch10_o0_sdk.cpp` | `-O0` | 13 (`ffsdk::FileManager`, `ZipImpl`, `NetworkServer`, `NetworkSocket`, `CommServer`, `Utils`, `receiveThread`) | 7,332 | 13R |
| `ff_batch10_serial_free2.cpp` | `-O2` | 12 (`AliLiveUrlGenerator` 4, `base64Encode`, `UrlSaveBase64::base64Encode`, `WIFINAMESPACE::Wifi::exec_cmd_get_output`, `QrencodeApp::convertToGrayImage`, `writeCrashToFd`, `registerCrashHandlers`, `IsPointOnLine`, `joinHeaders`) | 7,102 | 12R |
| `ff_batch8_config_get.cpp` | `-O2` | 49 (`Config::get*` persistent INI readers) | 4,826 | 49R |
| `moc_metacast.cpp` | `-O2` | 88 (Qt4 `moc` `qt_metacast(const char*)` across 88 `Q_OBJECT` classes) | 3,872 | 88R |
| `ff_batch9_o0_sdk.cpp` | `-O0` | 14 (`StatusDetail` ctors/`operator=`, `ffsdk::{FileManager,Utils,CommServer::CommListener}`, `ffupserver::UpdateServerImpl::checkDownloadResult`) | 2,960 | 14R |
| `ff_batch8_structs.cpp` | `-O0` | 21 (`PrinterInfo`, `PrinterStatus`, `StatusRsp`, `StatusRspData`, `ffupserver::{Request,Check,Download}Param` ctors/dtors/copy/assign) | 2,760 | 21R |
| `moc_metacall.cpp` | `-O2` | 74 (Qt4 `moc` `qt_metacall` across 74 `Q_OBJECT` classes) | 2,662 | 74R |
| `ff_batch9_struct_dtors2.cpp` | `-O2` | 3 (`CameraRun`, `AppPrintingInfo`, `PrinterStatus` dtors) | 2,096 | 3R |
| `ff_batch8_settings_ui.cpp` | `-O2` | 17 (`MainWindow::showGuiderWidget`, `Home`, `ShowFileList`, `Settings::showNetwork*`, `SerialObject::setVSInfoFilament`, `NetworkWifi::connectedEapWifi`) | 1,970 | 17R |
| `ff_batch9_moc01..26.cpp` (26 TUs) | `-O2` | 52 (26 UI `qt_static_metacall` wrappers + IPA-split `.part` jump tables) | 1,958 | 26E+26R |
| `polar_flash_client.cpp` | `-O2` | 66 (`PolarClient` 25, `FlashClient` 19, `ServerListener` 22) | 1,864 | 66R |
| `ff_batch8_cloud_upserver.cpp` | `-O0` | 34 (`CloudClient`, `ffupserver::{UpdateServer,UpdateServerImpl}`, `NetworkManager`) | 1,796 | 34R |
| `ff_batch9_dtors_extra.cpp` | `-O2` | 5 (`ffupserver::{Check,Download}Param`, `QtLog`, `OrcaMulticast`, `Serial` dtors) | 1,730 | 5R |
| `ff_batch9_o0_sdk2.cpp` | `-O0` | 8 (`ffsdk::{NetworkServer,Utils::combine,ZipImpl::fileTime,asyncEntryListThread}`, `NetworkManager::get`, `CloudClient::generateSnapshot`) | 1,708 | 8R |
| `moc_meta_object.cpp` | `-O2` | 85 (Qt4 `moc` `metaObject() const` across 85 `Q_OBJECT` classes) | 1,700 | 85R |
| `ff_batch7_dtors.cpp` | `-O2` | 92 (virtual deleting destructors `D0Ev`) | 1,656 | 92R |
| `ff_batch7_app.cpp` | `-O2` | 30 (`allow_core`, `MainWindow::showGuiderStart`, `ShowFileList`, `MoreInfo`, `SerialObject::setHomedStatus`, `Config::getFilamentType`, `NetworkStatic`, `Guider*`, `MachineInfo`, `LcdDisplay`, `QrencodeApp`, `getUserInfoThread`, `AppNetworkManager`/`VideoNetwork`, `region_domains::operator=`, `OrcaMulticast`, `NimManager::setRegInfo`, multi-slot `qt_static_metacall`) | 1,654 | 30R |
| `ff_batch8_o0_extra.cpp` | `-O0` | 12 (`ffsdk::CommServer`, `FileManager::rename`, `asyncCopyThread`, `Utils::*Trim`, `CloudClient`, `ffupserver::UpdateServerImpl`/`downloadThreadFunc`/`progressCB`) | 1,636 | 12R |
| `ff_batch8_ffsdk.cpp` | `-O0` | 27 (`ffsdk::{CommServer,FileManager,NetworkServer,NetworkSocket,Utils,ZipImpl}`) | 1,504 | 27R |
| `ff_batch10_serial_free.cpp` | `-O2` | 7 (`onWriteData`, `PowerSavingModeFile`, `update_keys`, `AnalysisGcodeOffset`, `ProgressCallback`, `IsIntersect`, `base64Decode`) | 1,482 | 1E+6R |
| `ff_batch9_final_o2.cpp` | `-O2` | 8 (`GlobalApplication`, `UpdateManager`, `CameraFacade`, `Config::initWebConsoleInfo`, `MoreInfo`) | 1,474 | 8R |
| `moc_ui_signals.cpp` | `-O2` | 68 (Qt4 `moc` signal emitters across 33 UI/network/dialog/cloud classes: `ShowFileList`, `MoreInfo`, `PreBuild`, `Serial`, `HotPlug`, `ConfirmDialog`, `PrintCompleteDialog`, `Wifi`, `NetworkWifi`/`Hot`, `SetTempDialog`, `SelectFilament`, `Language`, `SetParameter`, `ClientAPI`, `ShowCameraPicture`, `ShowBigPicture`, `PlayCameraVideo`, `CustomTemp`, `UpdateMainDialog`, `Scanner`, `GuiderLevelPrint`, `MachineInfo`, `GlobalDomainManager`, `ExtruderTypeInfo`, `CameraFacade`, `CompletePrintDialog`, `ErrorDialog`, `GuiderWifi`, `CancelDialog`, `NimManager`, `CloudSlice{Queue,Progress}Dialog`) | 1,470 | 68R |
| `moc_app_client.cpp` | `-O2` | 54 (`AppClient` `moc` signal emitters 0..53) | 1,442 | 54R |
| `ff_batch8_ffsdk2.cpp` | `-O0` | 15 (`ffsdk::CommServer`, `FileManager::exists`, `NetworkServer`, `Utils::{toUpper,toLower,createThread}`, `CloudClient::run`, `NetworkManager`) | 1,370 | 15R |
| `camera_ui.cpp` | `-O2` | 42 (`InputCamera` 12, `CameraControl` 8, `CameraFacade` 8, `ShowCameraPicture` 9, `PlayCameraVideo` 5) | 1,244 | 42R |
| `ff_batch8_ui_dialogs.cpp` | `-O2` | 13 (`PrintList::getInstance`, `CameraRun`, `ClientAPI`, `UpdateMainDialog`, `GuiderLevelPrint`, `MachineInfo`, `ChangeFilament`, `GlobalApplication::notify`, `AppClient::getInternalStatus`) | 1,244 | 13R |
| `ff_batch7_extra.cpp` | `-O2` | 22 (`MqttCallback::~MqttCallback`, `Config::getCmdLastMsgId`, `GetConfigFile`, `FanRunInfo`, `VideoNetwork`, `OssLogUploader`, `SerialObject::getVSInfoFilament`, `MainWindow::{startPolarCloud,on_Next_clicked}`, `cameraOpThread`, `PreBuild::doEndUncompress`, `NetworkWifi`, `{Select,Load,Guider,Change}Filament`, `MachineInfo::slot_debug`) | 1,202 | 22R |
| `main_window.cpp` | `-O2` | 64 (temp/weight/TVOC getters, mutex-guarded accessors, `goHome`, `sendRtmpH264Frame`, `actionVideoStream`, `doUpdateLedStatus`, `on_calibration_clicked`, 13 language handlers, etc.) | 1,192 | 13E+51R |
| `ff_batch9_qwidget_thunks.cpp` | `-O2` | 146 (`QWidget`/`QDialog` & `ServerListener` MI non-virtual thunks) | 1,168 | 146R |
| `ff_batch10_serial_qtlog.cpp` | `-O2` | 4 (`Serial::{Serial,open}`, `QtLog::{QtLog,shiftFiles}`) | 1,146 | 4R |
| `printer_dialogs.cpp` | `-O2` | 36 (`UnloadFilament` 14, `GuiderWifi` 8, `GuiderLevelPrint` 4, `HotPlug` 3, `PrintCompleteDialog` 3, `CompletePrintDialog` 3, `CustomTemp` 1) | 1,134 | 36R |
| `print_ui.cpp` | `-O2` | 36 (`Print` controls, slots, signals, state handlers) | 1,120 | 36R |
| `mqtt_update_mgr.cpp` | `-O2` | 33 (`MqttManager` 15, `UpdateManager` 18) | 956 | 33R |
| `orca_server.cpp` | `-O2` | 26 (`OrcaServer` LAN/slicer handlers & signals) | 910 | 26R |
| `app_client.cpp` | `-O2` | 30 (`get/setBaseUrl`, `JobId`, `SliceTaskId`, `getDelayVideoInfo`, `closeNim`, `doNimLoginFailed`, `getCumulativeFilament`, `initStr`, `clearJobId`, `doEndCheckMd5`, `resetGetUserInfoRunning`, `ackCmdResult`, `PostStatusThreadExit`, `QuickPost`, wrappers) | 908 | 30R |
| `ff_batch8_app_helpers.cpp` | `-O2` | 27 (app helpers, getters/setters, callbacks) | 900 | 27R |
| `ff_batch7_moc.cpp` | `-O2` | 43 (Qt4 `moc` `qt_static_metacall`, `qt_metacall`, `std::string` signals) | 858 | 15E+28R |
| `ffsdk.cpp` | `-O0` | 27 (`CommServer`, `CommListener`, `FileManager`, `compareFileInfo`, `Mutex`, `MutexLocker`, `NetworkServer` incl. `crc32`, `NetworkSocket`, `ZipImpl`) | 844 | 14E+13R |
| `ff_batch7_ui2.cpp` | `-O2` | 32 (`Home`, `SelectDialog`, `ConfirmDialog`, `Network{Wifi,Static}`, `{Load,Change}Filament`, `CloudDownLoadProgress`, `UpdateFirmwareDialog`, `DelayDialog`, `Guider*`, `License`, `QrencodeApp`, `DrawWidget`, `ErrorDialog`, `CancelDialog`, `CloudSlice*Dialog`) | 820 | 32R |
| `ff_batch8_final_o0.cpp` | `-O0` | 4 (`CloudClient::~CloudClient`, `readRegistrationCodeFromLocal`, `ffupserver::UpdateServerImpl::{~UpdateServerImpl,download}`) | 804 | 4R |
| `ff_batch8_ui_extra.cpp` | `-O2` | 5 (`MainWindow::{guiderPrintResult,showCloudDownloadProgress,setPrinterStatus}`, `Settings::closeAllWidget`, `Print::mainDoPrintSetControl`) | 776 | 5R |
| `ff_batch8_final_o2.cpp` | `-O2` | 7 (`ShowFileList::refreshCheckBox`, `Settings::showStepDetail`, `WIFINAMESPACE::isCountryKeyLine`, `DownLoadFile::downloadSaveToStr`, `OrcaMulticast::stop`, `CameraFacade::~CameraFacade`, `GuiderWifi::hideOneLableDialog`) | 762 | 7R |
| `moc_serial_object.cpp` | `-O2` | 29 (`SerialObject` `moc` signals) | 756 | 29R |
| `ff_batch10_ssio.cpp` | `-O2` | 26 (`ssio::message`, `{int,double,string,object}_message`) | 734 | 8E+18R |
| `ff_batch10_camera.cpp` | `-O2` | 3 (`InputCamera::{setSnapShotFileName,setSnapshotDir,getSnapShotFilePathName}`) | 722 | 3R |
| `ff_batch9_polish.cpp` | `-O2` | 5 (`QrencodeApp::invertAndAddFive`, `AppClient::timeToString`, `Config::getRegionDomains`, `NimSendMsgCB`, `NetworkHot::initShowMsgPage`) | 664 | 5R |
| `settings_ui.cpp` | `-O2` | 23 (`Settings` slots & controls) | 634 | 23R |
| `flashforge_ui.cpp` | `-O2` | 59 (29 UI/controller classes: `Home`, `ShowFileList`, `Settings`, `Filament`, `MoreInfo`, `PreBuild`, `PrintList`, `Serial`, `Keyboard`, `Config`, `GetConfigFile`, `Print`, `Tool`, `ShowCameraPicture`, `ShowBigPicture`, `PlayCameraVideo`, `Update{Firmware,Main}Dialog`, `FanRunInfo`, `Guider{Filament,LevelPrint,Qrencode}`, `SetFanDialog`, `LcdDisplay`, `QrencodeApp`, `AppClient`, `InputCamera`, `OutputHttp`, `MqttCallback`) | 626 | 59E |
| `ff_batch10_utils.cpp` | `-O2` | 7 (`Utils::{leftTrim,rightTrim,trim,toUpper,toLower,startWith,endWith}`) | 622 | 7R |
| `ff_batch7_net.cpp` | `-O2` | 24 (`ClientAPI`, `polarUpdateStatus`, `DownLoadFile`, `AppClient` threads, `AppNetworkManager`/`VideoNetwork`, `HttpCmdManager`, `GlobalDomainManager`, `OrcaMulticast`, `RTMPControl`, `Nim{Disconnect,Logout}CB`) | 576 | 24R |
| `ff_batch7_controllers.cpp` | `-O2` | 36 (pthread entries, `Config`, `Serial`, `Wifi`, `FanRunInfo`, `Utils::isThreadExists`, `CameraRun`, `server_early_exit`) | 564 | 2E+34R |
| `serial_object.cpp` | `-O2` | 32 (`closeRealPthread`, `QMutex`-guarded accessors, `apiClient{Open,Close}`, `setzAdjustPrinting`, `setSpeedPrinting`, `setNozzleHeat`, flags) | 524 | 12E+20R |
| `ff_batch9_app_o2.cpp` | `-O2` | 6 (`AliLiveUrlGenerator`, `buzzerPlay::start`, `restartWifiDevice`, `crashHandler`, `downloadProgress`, `domainsEqual`) | 508 | 6R |
| `ff_batch9_utils_app.cpp` | `-O2` | 11 (`QtLog`, `QrencodeApp`, `Print`, `PrintList`, `q{Init,Cleanup}Resources_resource`, `PRINTFLOG`, `setCrashLogPath`) | 470 | 1E+10R |
| `moc_main_window.cpp` | `-O2` | 18 (`MainWindow` `moc` signals) | 470 | 18R |
| `ff_batch10_small.cpp` | `-O2` | 4 (`ServerListener::~ServerListener` thunks, `Config::{getBootstrapUrl,setRegionDomains}`) | 452 | 4R |
| `language_filament_ui.cpp` | `-O2` | 24 (14 `Language` slots + 10 `SelectFilament` presets: PLA 220°C, PLA-CF/TPU 230°C, ABS/PETG 240°C, PETG-CF 250°C, PC/PA 270°C) | 388 | 24R |
| `ff_batch9_app_o2c.cpp` | `-O2` | 3 (`Settings::updateCameraPage`, `ShowFileList::{preBuildRemove,preBuildCopy}`) | 370 | 3R |
| `flashforge_app_extra.cpp` | `-O2` | 27 (`Home` 5, `ShowFileList` 4, `PreBuild` 4, `NetworkWifi` 2, `SetTempDialog` 2, `SetParameter` 2, `UpdateMainDialog` 5, `NimManager` 3) | 350 | 27R |
| `ff_batch10_net_cloud2.cpp` | `-O2` | 1 (`NimManager::qt_static_metacall`) | 348 | 1R |
| `update_server.cpp` | `-O0` | 8 (`ffupserver::UpdateServer`) | 330 | 8R |
| `ff_batch8_singletons.cpp` | `-O2` | 3 (`MainWindow::{startOpenShotPicture,startCamera}`, `ffsdk::Singleton<CameraFacade>::instance`) | 328 | 3R |
| `ff_batch9_free_funcs.cpp` | `-O2` | 6 (`q{Init,Cleanup}Resources_language`, `unwindCallback`, `pthreadM105`, `vpclose`) | 320 | 6R |
| `ff_batch7_ui.cpp` | `-O2` | 50 (UI slots, setters, progress callbacks) | 296 | 2E+48R |
| `ffupserver.cpp` | `-O0` | 6 (`CloudClient::{doNotify,doConnectionStatusNotify}`, `UpdateServerImpl::stopDownload`, `threadExist`, `isResponseCodeSuccess`, `NetworkManager::NetworkManager`) | 272 | 5E+1R |
| `keyboard_ui.cpp` | `-O2` | 17 (`Keyboard` slots & handlers) | 270 | 17R |
| `ff_batch9_app_o2b.cpp` | `-O2` | 4 (`downloadProgress`, `Settings::{setCalibratonButtonEnable,on_zAutoStop_clicked}`, `AppClient::appFastUpdateStatus`) | 186 | 4R |
| `ff_batch9_moc_metacall.cpp` | `-O2` | 3 (`SelectDialog`, `NetworkEth`, `GuiderPrintState` `qt_metacall`) | 126 | 3R |
| `machine_info.cpp` | `-O2` | 26 (`on_back_pressed` 10s debug timer, `on_back_released`, copy/upload signals, `btn*` & switch handlers) | 120 | 26R |
| `ffsdk_file_handle.cpp` | `-O0` | 4 (`FileHandle`, `handle`, `autoClose`, `setAutoClose`) | 108 | 4E |
| `global_domain_manager.cpp` | `-O2` | 1 (`nextFailBackoffMs`) | 102 | 1E |
| `ff_batch10_o0_sdk_o2.cpp` | `-O2` | 1 (`ffsdk::Singleton<FanRunInfo>::instance`) | 94 | 1R |
| `wifi_info.cpp` | `-O2` | 14 (`WIFINAMESPACE::WifiInfo` getters/setters) | 62 | 10E+4R |
| `nim_manager.cpp` | `-O2` | 5 (`getNimCntStatus`, `setConnectStatus`, `nimCleanup`, `delayLogin`, `doKickout`) | 30 | 5E |
| **First-Party Subtotal** | **105 TUs** | **2,142 functions** | **164,228** | **178E+1,964R** |

### Static and weak third-party libraries (`LIBRARY`: 9,817 / 18,344 funcs, 707,428 / 1,537,870 B, 2,926E + 6,891R)

#### Source-backed third-party TUs (`1,907` funcs, `86,598 B`, 47 TUs under `src/firmwareexe/`)

| Library | TU | Opt | Funcs / Scope | Bytes | Status |
|---|---|---|---|---:|---|
| `aliyun-oss-cpp-sdk` | `lib_batch8_oss_outcome.cpp` | `-O0` | 208 (`Outcome<OssError, *>` ctors/dtors/`isSuccess`/`error`/`result`) | 10,258 | 28E+180R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_dtors_pic.cpp` | `-O0` | 103 (`-fPIC` dtors) | 8,052 | 103R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_client.cpp` | `-O0` | 131 (`OssClient` methods) | 6,396 | 131R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_result_ctors.cpp` | `-O0` | 78 (result ctors) | 6,224 | 78R |
| `aliyun-oss-cpp-sdk` | `lib_batch7_oss_sdk.cpp` | `-O0` | 212 (model getters/setters, requests, results, metadata, encryption, lifecycle, logging, CORS, website, tagging) | 5,124 | 164E+48R |
| `tinyxml2` (OSS) | `lib_batch8_tinyxml2.cpp` | `-O0` | 69 (`XML*`, `StrPair`, `MemPoolT`, `-fPIC`) | 4,792 | 16E+53R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_ctors_cm_pic.cpp` | `-O0` | 46 (`-fPIC` copy/move ctors) | 4,152 | 46R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_ctors_def_pic.cpp` | `-O0` | 55 (`-fPIC` default ctors) | 4,032 | 55R |
| `aliyun-oss-cpp-sdk` | `lib_batch8_oss_dtors.cpp` | `-O0` | 116 (request/result/client/strategy `D0Ev`/`D2Ev`) | 3,480 | 116R |
| `tinyxml2` (OSS) | `tinyxml2_extra.cpp` | `-O0` | 64 (`XMLNode`/`Text`/`Comment`/`Declaration`/`Unknown`/`Attribute`/`Element`) | 2,976 | 4E+60R |
| `jsoncpp` (OSS) | `jsoncpp_extra.cpp` | `-O0` | 50 (`StaticString`, `Value`, `CZString`, `CommentInfo`) | 1,796 | 22E+28R |
| `aliyun-oss-cpp-sdk` | `oss_sdk.cpp` | `-O0` | 64 (`OssError`, `Error`, `Credentials`, `Part`, `Url`, `Http{Message,Request,Response}`) | 1,768 | 26E+38R |
| `jsoncpp` (OSS) | `lib_batch9_jsoncpp.cpp` | `-O0` | 42 (`Json::Value`, iterators, readers, builders) | 1,616 | 4E+38R |
| `jsoncpp` (OSS) | `lib_batch8_jsoncpp.cpp` | `-O0` | 43 (`Value*Iterator*`, `Value`, `PathArgument`, `CommentInfo`) | 1,568 | 2E+41R |
| `jsoncpp` (OSS) | `jsoncpp.cpp` | `-O0` | 33 (`Value`, `StaticString`, `Features`, `Reader`, `OurReader`, `FastWriter`) | 1,550 | 33E |
| `jsoncpp` (`OSS::Json`) | `lib_batch8_oss_jsoncpp.cpp` | `-O0` | 42 (`Reader`, `OurReader`, `Value*Iterator*`, `Value`) | 1,528 | 2E+40R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_ctors_cm.cpp` | `-O0` | 22 (copy/move ctors) | 1,486 | 22R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_ctors_def.cpp` | `-O0` | 25 (default ctors) | 1,408 | 25R |
| `libqrencode 4.0.2` | `mask.c` | `-O2` | 10 (`Mask_mask0..7`, `Mask_calcN1N3`, `Mask_evaluateSymbol`) | 1,388 | 9E+1R |
| `tinyxml2` (OSS) | `tinyxml2.cpp` | `-O0` | 54 (`StrPair`, `XMLVisitor`/`Util`/`Node`/`Element`/`Document`/etc.) | 1,372 | 48E+6R |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_dtors.cpp` | `-O0` | 25 (dtors) | 1,346 | 25R |
| `jsoncpp` (OSS) | `lib_batch7_jsoncpp.cpp` | `-O0` | 46 (`Value`, iterators, `PathArgument`, writers/builders) | 1,266 | 5E+41R |
| `tinyxml2` (OSS) | `lib_batch9_oss_tinyxml2.cpp` | `-O0` | 26 (`-fPIC` methods) | 1,222 | 1E+25R |
| `tinyxml2` (OSS) | `lib_batch7_tinyxml2.cpp` | `-O0` | 44 (`XMLNode`/`Element`/`Document`/`Printer`, `MemPoolT`, `DynArray`) | 1,214 | 20E+24R |
| `aliyun-oss-cpp-sdk` | `lib_batch8_oss_sdk.cpp` | `-O0` | 41 (`PutObject`/`Oss`/`OssObject`/`Resumable`/`Service`/`SetBucketAcl`/`DeleteObjects` requests) | 1,136 | 32E+9R |
| `minizip` (`unzip.c`) | `unzip.c` | `-O0` | 12 (`strcmpcasenosensitive_internal`, `unzGetGlobalInfo*`, `unz64local_*`, `unztell*`, `unzeof`, `decrypt_byte`, `update_keys`) | 1,114 | 12E |
| `paho-mqtt-c 1.3.13` | `paho_mqtt_c.c` | `-O2` | 28 (`MQTTTime_difftime`, `MQTTLenStringRead`, `MQTTPacket_VBI*`, `read/write{Int,Int4,Char}`, `List*`, `Tree*`, `isRed`/`isBlack`) | 756 | 28E |
| `zlib 1.2.11` | `adler32.c` | `-O3` | 1 (`adler32_z`) | 754 | 1E |
| `jsoncpp` (`OSS::Json`) | `lib_batch9_oss_jsoncpp.cpp` | `-O0` | 15 (`-fPIC` methods) | 682 | 1E+14R |
| `zlib 1.2.11` | `inflate.c` | `-O3` | 8 (`inflate{ResetKeep,Prime,GetHeader,SyncPoint,Undermine,Validate,Mark,CodesUsed}`) | 596 | 8E |
| `aliyun-oss-cpp-sdk` | `lib_batch9_oss_methods.cpp` | `-O0` | 21 (model & client methods) | 560 | 21R |
| `zlib 1.2.11` / `minizip` | `lib_batch7_zlib_minizip.c` | `-O2`/`-O0` | 19 (4× `zutil.c` + 15× `unzip`/`zip`/`ioapi.c`) | 534 | 19R |
| `minizip` (`zip.c`) | `zip.c` | `-O0` | 5 (`update_keys`, `init_linkedlist`, `zip64local_*`) | 532 | 5E |
| `librtmp` (`amf.c`) | `amf.c` | `-O2` | 21 (`AMF_Decode*`, `AMF_Encode*`, `AMFProp_*`, `AMF3ReadInteger`, `AMF_CountProp`) | 528 | 21E |
| `librtmp` | `lib_batch7_rtmp.c` | `-O2` | 19 (`AMF*`, `RTMP_Log*`, `RTMP_*`) | 458 | 19R |
| `libqrencode 4.0.2` | `lib_batch7_qrencode.c` | `-O2` | 18 (`BitStream_*`, `QRinput_*`, `QRcode_*`) | 454 | 18R |
| `zlib 1.2.11` | `crc32.c` | `-O3` | 1 (`crc32_combine_`) | 400 | 1E |
| `libqrencode 4.0.2` | `mmask.c` | `-O2` | 4 (`MMask_mask0..3`) | 394 | 4E |
| `minizip` (`ioapi.c`) | `ioapi.c` | `-O0` | 4 (`call_z{open,seek,tell}64`, `fill_zlib_filefunc64_32_def_from_filefunc32`) | 362 | 4E |
| `libqrencode 4.0.2` | `qrencode.c` | `-O2` | 12 (`FrameFiller_next`, `QRcode_*`, `QRinput_*`) | 328 | 12E |
| `paho-mqtt-cpp 1.2` | `lib_batch8_mqttpp.cpp` | `-O2` | 31 (`mqtt::{callback,async_client,token,message,connect_options}`) | 298 | 16E+15R |
| `paho-mqtt-cpp 1.2` | `lib_batch9_mqttpp.cpp` | `-O2` | 11 (`mqtt::` wrappers) | 286 | 11R |
| `paho-mqtt-c 1.3.13` | `lib_batch7_paho_mqtt.c` | `-O2` | 13 (`MQTT*`/`Tree*`/`List*`/`Log*`) | 190 | 5E+8R |
| `librtmp` (`rtmp.c`) | `rtmp.c` | `-O2` | 9 (`GetDigestOffset2`, `RTMPPacket_Reset`, `RTMP_{LibVersion,EnableWrite,GetDuration,IsConnected,Socket,IsTimedout,SetBufferMS}`) | 136 | 9E |
| `paho-mqtt-c 1.3.13` | `lib_batch8_paho_mqtt.c` | `-O2` | 3 (`MQTTPacket_name`, `Log_setTraceCallback`, `Thread_destroy_cond`, `-fPIC`) | 68 | 3R |
| `zlib 1.2.11` | `lib_batch8_zlib_minizip.c` | `-O2` | 2 (`get_crc_table`, `adler32`) | 14 | 2R |
| `zlib 1.2.11` | `zutil.c` | `-O2` | 1 (`zlibCompileFlags`) | 4 | 1E |
| **Subtotal** | **47 TUs** | | **1,907 functions** | **86,598** | **544E+1,363R** |

#### Upstream static library verification (`rebrew match-lib`: `7,878` pre-Batch-11 on `6.149.0` + `32` Qt 4.8.6 = `7,910` funcs, `620,830 B`, `2,382E + 5,528R`)

Verified against pinned upstream C/C++ sources with Linaro GCC 4.9.4 and stored as sourceless `kind = "LIBRARY"` (`updated_by = "match"`) rows in `rebrew-functions.toml` (`openssl-1.0.2d` and `curl-7.55.1` confirmed dynamically linked with 0 static `.symtab` defs):

| Library (`note` in TOML) | Linaro GCC 4.9.4 Flags | `match-lib` Funcs | `match-lib` B | Combined (`Source + match-lib`) |
|---|---|---:|---:|---:|
| `aliyun-oss-cpp-sdk` | `-O0 -fPIC -fno-exceptions` | 4,678 (`1,569E+3,109R`) | 333,378 | 5,825 / 388,800 B |
| `jsoncpp (aliyun-oss-cpp-sdk)` | `-O0 -fPIC -fno-exceptions` | 877 (`201E+676R`) | 72,138 | 1,148 / 82,144 B |
| `libstdc++ (GCC 4.9.4)` (weak STL) | `-O0`/`-O3 -fPIC` | 1,627 (`536E+1,091R`) | 67,716 | 1,627 / 67,716 B |
| `paho-mqtt-c 1.3.13` | `-O3 -DNDEBUG -fPIC -DOPENSSL -D_GNU_SOURCE -DPAHO_MQTT_STATIC -fvisibility=hidden` | 193 (`18E+175R`) | 45,236 | 237 / 46,250 B |
| `paho-mqtt-cpp 1.2.0` | `-O3 -DNDEBUG -fPIC -std=c++11 -DOPENSSL` | 180 (`14E+166R`) | 29,206 | 222 / 29,790 B |
| `tinyxml2 (aliyun-oss-cpp-sdk)` | `-O0 -fPIC -fno-exceptions` | 103 (`6E+97R`) | 12,752 | 360 / 24,328 B |
| `minizip (zlib 1.2.11)` | `-O0` | 62 (`21E+41R`) | 17,080 | 98 / 19,580 B |
| `librtmp (rtmpdump 2.4)` | `-O2 -DUSE_OPENSSL` | 74 (`3E+71R`) | 16,374 | 123 / 17,496 B |
| `zlib 1.2.11` | `-O3 -D_LARGEFILE64_SOURCE=1` | 19 (`7E+12R`) | 14,298 | 36 / 16,108 B |
| `libqrencode 4.0.2` | `-O2 -DHAVE_CONFIG_H` | 65 (`5E+60R`) | 10,430 | 109 / 12,994 B |
| `Qt 4.8.6` (inline/templates) | `-O2 -std=gnu++11` | 32 (`2E+30R`) | 2,222 | 32 / 2,222 B |
| **`match-lib` Subtotal** | **11 libraries** | **7,910 (`2,382E+5,528R`)** | **620,830** | **9,817 / 707,428 B** (`LIBRARY`) |
| Batch 11 first-party (Qt 4.8.6) | 8 TUs (`ff_batch11_*.cpp`) | 374 (`4E+370R`) | 89,526 | 2,516 / 253,754 B (`FUNCTION`, 48.30% / 10.22%) |
| **Grand Total (`FUNCTION` + `LIBRARY`)** | **160 TUs + 11 libs** | **12,333** | **961,182** | **3,108E + 9,225R (100.0%)** |

#### Batch 11 per-file breakdown (`+374` `FUNCTION` / `+89,526 B` + `32` Qt 4.8.6 `match-lib` / `+2,222 B`)

| File (under `src/firmwareexe/`) | Funcs | Status | Bytes | Scope |
|---|---:|---|---:|---|
| `ff_batch11_moreinfo.cpp` | 99 | 99R | 19,164 | `MoreInfo` (65), `MachineInfo` (34) |
| `ff_batch11_kb_temp.cpp` | 93 | 93R | 23,760 | `Settings` (32), `CustomTemp` (18), `Keyboard` (18), `SetTempDialog` (17), `ExtruderTypeInfo` (8) |
| `ff_batch11_dialogs.cpp` | 53 | 53R | 22,414 | `GuiderLevelPrint` (8), `NetworkStatic` (5), `GuiderFilament` (5), `NetworkEth` (4), `{Load,Change,Unload}Filament` (9), `UpdateMainDialog`/`SetFanDialog`/`Home`/wizards (22) |
| `ff_batch11_mainwindow.cpp` | 53 | 53R | 12,734 | `MainWindow` (53 UI/network/camera/cloud-slice methods) |
| `ff_batch11_print_wifi.cpp` | 36 | 4E+32R | 5,098 | `WifiInfo`/`Wifi` (8), `ShowFileList` (6), `ShowCameraPicture` (6), `Print` (6), `HotPlug` (3), `PreBuild` (3), `PlayCameraVideo` (2), `NetworkWifi` (1), `HttpCmdManager` (1) |
| `ff_batch11_serial_app.cpp` | 33 | 33R | 4,836 | `SerialObject` (20), `AppClient` (4), `GlobalDomainManager` (5), `FlashClient` (2), `PolarClient` (1), `HttpCmdManager` (1) |
| `ff_batch11_qt_core.cpp` | 6 | 6R | 544 | Qt 4.8.6 proof (`MainWindow::errorKlipper`, `SerialObject::setAsynGcodeAdjust*`, `AppClient::emitCloudDownloadErrorDialogShow`) |
| `ff_batch11_o0_socket.cpp` | 1 | 1R | 976 | `ffsdk::socketThread` (`0x00279b48`, `-O0`, restored via `rebrew` PR #108 ARM32 `coff_reloc.py` fix) |

## Rebrew verification notes (`rebrew 6.153.0` + PR #108)

Verified on `rebrew 6.153.0` (`fix/arm32-reloc-match-lib-polish`, PR [#108](https://github.com/maci0/rebrew/pull/108)) with `REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains` (and absolute `host_path`):
- `rebrew test --all --no-promote`: pass (4,423 annotations / 160 files: 726E 16.4%, 3,697R 83.5%, 0 status changes; ignores sourceless `match-lib` rows).
- Standalone `rebrew test <file> --no-promote`: pass (PR #108; `ff_batch11_o0_socket.cpp` `0x00279b48` passes `976/976 B`, 68 relocs).
- `rebrew status --json`: pass (PR #108 includes sourceless `match-lib` rows in totals).
- `rebrew binary fingerprints` and `rebrew binary asm show`: pass.
