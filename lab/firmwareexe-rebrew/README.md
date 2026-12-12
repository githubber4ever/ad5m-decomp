# `firmwareExe` Rebrew Lab (FlashForge Adventurer 5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and forensic toolchain fingerprint for FlashForge's stock `firmwareExe` UI/controller binary (pinned to **Adventurer 5M Pro 5.2.0**).

> **Important:** Stock binaries are never committed to this repository. Extract `firmwareExe` into the gitignored `../../build/firmwareexe-rebrew/` directory using `extract-firmwareexe.py`.
> **Dependencies & Library Marking:** See [`DEPENDENCIES.md`](DEPENDENCIES.md) for the complete inventory of all 29 dynamic (`DT_NEEDED`) libraries, all 6 statically linked third-party libraries (with exact `.symtab` function/byte counts), and our Rebrew `LIBRARY` vs `FUNCTION` attribution rules.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Reconstruction scope** | **124 functions / 6,098 B across 17 TUs** | Clean-room C/C++ matching (zero inline asm / raw opcode blobs) across first-party FlashForge C++ (`-O2` / `-O0`) and statically linked C libraries (`librtmp` `-O2`, `libqrencode 4.0.2` `-O2`, `zlib 1.2.11` `-O3`, `minizip` `-O0`) |
| **Target binary (`firmwareExe`, 5.2.0 Pro)** | **9,946,238 B (9.5 MiB, 39 sections)** | Unstripped `.symtab`, SHA-256 `7cb00b58…` |
| **Symbol & TU inventory** | **23,751 defined `FUNC` / 440 `STT_FILE`** | 23,558 Thumb-2 funcs + 193 ARM stubs; 94 `moc_*.cpp`; 5,209 first-party funcs (2,482,496 B) vs 11,101 static third-party library funcs (1,013,392 B) |
| **First-Party FlashForge (`FUNCTION`)** | **48 / 5,209 (0.92%) — 48 / 48 EXACT (100.0%)** | **532 / 2,482,496 B (0.021%)** across 5 C++ TUs (`main_window.cpp`, `flashforge_ui.cpp`, `ffsdk_file_handle.cpp`, `serial_object.cpp`, `wifi_info.cpp`) |
| **Static Third-Party Libraries (`LIBRARY`)** | **76 / 11,101 (0.68%) — 75 EXACT + 1 RELOC (100.0%)** | **5,566 / 1,013,392 B (0.55%)** across 12 C TUs (`libqrencode 4.0.2`: 26 / 2,110 B, `zlib 1.2.11`: 11 / 1,754 B, `minizip`: 13 / 1,126 B, `librtmp`: 26 / 576 B) |
| **Total Reconstructed / Matched** | **124 / 23,751 (0.52%) — 123 EXACT + 1 RELOC (100.0%)** | **6,098 bytes** verified across 17 TUs (`123 EXACT (99.1%)`, `1 RELOC (0.8%)`) |
| **Toolchain & ABI fingerprint** | **100% verified end-to-end** | Linaro GCC 4.9.4 (`4.9-2017.01`), `eglibc 2.19`, Qt 4.8.6 `qmake`, pure soft-float Thumb-2 (`0` VFP insns / 1,314,663) |
| **Rebrew CLI verification** | **Pass (`rebrew 6.147.0`)** | `rebrew test --all --no-promote`: `124 functions tested across 17 file(s)`, `EXACT 123 (99.1%)`, `RELOC 1 (0.8%)`, `No status changes.` |

## Setup Instructions

Follow these steps from the root of a fresh `ad5m-decomp` checkout:

### 1. Install `rebrew` (`>= 6.147.0`)
```bash
# Requires Python 3.11+ (with pipx or uv/venv)
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 2. Download & Unpack Linaro GCC 4.9.4 (`4.9-2017.01`)
Stock `firmwareExe` was compiled with `gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi` (untracked under `build/toolchains/` — never commit toolchains):

```bash
mkdir -p build/toolchains
# Note: releases.linaro.org redirects legacy 4.9 URLs; use an Armbian mirror:
curl -fSL -o build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz \
  https://mirror.twds.com.tw/armbian-dl/_toolchain/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz

# Verify MD5 checksum (expected: 7d409a976ac5bb68fe52b9c1dc503734)
echo "7d409a976ac5bb68fe52b9c1dc503734  build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz" | md5sum -c -
tar -xf build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi.tar.xz -C build/toolchains/

# Point toolchains/linaro-arm-4.9.4.toml host_path at your checkout (absolute path required by rebrew 6.147.0):
TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/firmwareexe-rebrew/toolchains/linaro-arm-4.9.4.toml
```

### 3. Extract Stock `firmwareExe` (5.2.0 Pro)
Supply your own `Adventurer5MPro-5.2.0.tgz` OTA archive (never committed to git). The extractor stages `build/firmwareexe-rebrew/firmwareExe` and verifies its SHA-256 (`7cb00b58…`):

```bash
./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz
```

### 4. Verify Setup & Run Rebrew
```bash
cd lab/firmwareexe-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"

rebrew toolchain status linaro-arm-4.9.4-g++ --json
rebrew binary fingerprints
rebrew test --all --no-promote
rebrew binary asm show 0xb57dd --size 8   # SerialObject::stopBuild()
```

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

## Verified Matched Functions (124 / 124 Matched: 123 EXACT + 1 RELOC, 6,098 bytes)

All 124 functions are clean-room C/C++ reconstructions (zero inline assembly or raw opcode blobs), compiled with Linaro GCC 4.9-2017.01 (`arm-linux-gnueabi-gcc` / `arm-linux-gnueabi-g++` 4.9.4) and verified via `REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains rebrew test --all --no-promote`. First-party FlashForge application code is marked `kind = "FUNCTION"`, while statically linked third-party libraries are marked `kind = "LIBRARY"` with library/version notes in `rebrew-functions.toml`.

### First-Party FlashForge (`FUNCTION` — 48 / 5,209 funcs, 532 / 2,482,496 B, 100.0% EXACT)

| Component | Source TU | Opt | Functions | Matched Bytes | Status |
|---|---|---|---:|---:|---|
| FlashForge `MainWindow` | `src/firmwareexe/main_window.cpp` | `-O2` | 5 (`resetIsError`, `setPrintTimeUsed`, `setPrintBuildTime`, `cameraOpenDelay`, `getEnableWhenWaitMovie`) | 172 B | **5 / 5 EXACT** |
| FlashForge UI / Controller | `src/firmwareexe/flashforge_ui.cpp` | `-O2` | 18 (`ShowFileList`, `Settings`, `Filament`, `MoreInfo`, `Serial`, `Config`, `GetConfigFile`, `Print`, `FanRunInfo`, `QrencodeApp`, `AppClient`, `InputCamera`, `OutputHttp`, `GuiderQrencode`) | 156 B | **18 / 18 EXACT** |
| FlashForge `ffsdk::FileHandle` | `src/firmwareexe/ffsdk_file_handle.cpp` | `-O0` | 4 (`FileHandle`, `handle`, `autoClose`, `setAutoClose`) | 108 B | **4 / 4 EXACT** |
| FlashForge `SerialObject` | `src/firmwareexe/serial_object.cpp` | `-O2` | 11 (`setShutDown`, `stopBuild`, `sendG28Status`, `startRecvPthread`, `doApiAsyncRecv`, `setRightFilamentDetect`, `setSaveConfig`, `setConnectFlashPrint`, `setCanPoweroff`, `hostHappendError`, `printFileTemperature`) | 56 B | **11 / 11 EXACT** |
| FlashForge `WIFINAMESPACE::WifiInfo` | `src/firmwareexe/wifi_info.cpp` | `-O2` | 10 (`setSignalLevel`, `setLockedFlag`, `setEapMothod`, `setEapPhase2`, `setWifiMgmt`, `wifiMgmt`, `eapMethod`, `eapPhsae2`, `signalLevel`, `locked`) | 40 B | **10 / 10 EXACT** |
| **First-Party Subtotal** | **5 C++ TUs** | | **48 functions** | **532 B** | **48 / 48 EXACT (100.0%)** |

### Static Third-Party Libraries (`LIBRARY` — 76 / 11,101 funcs, 5,566 / 1,013,392 B, 75 EXACT + 1 RELOC)

| Component | Source TU | Opt | Functions | Matched Bytes | Status |
|---|---|---|---:|---:|---|
| `libqrencode 4.0.2` (`mask.c`) | `src/firmwareexe/mask.c` | `-O2` | 10 (`Mask_mask0`..`Mask_mask7`, `Mask_calcN1N3`, `Mask_evaluateSymbol`) | 1,388 B | **9 EXACT + 1 RELOC** |
| `libqrencode 4.0.2` (`mmask.c`) | `src/firmwareexe/mmask.c` | `-O2` | 4 (`MMask_mask0`..`MMask_mask3`) | 394 B | **4 / 4 EXACT** |
| `libqrencode 4.0.2` (`qrencode.c` / `qrinput.c`) | `src/firmwareexe/qrencode.c` | `-O2` | 12 (`FrameFiller_next`, `QRcode_List_size`, `QRcode_APIVersion`, `QRcode_clearCache`, `QRinput_isSplittableMode`, `QRinput_getVersion`, `QRinput_getErrorCorrectionLevel`, `QRinput_estimateBitsMode*`, `QRinput_Struct_setParity`) | 328 B | **12 / 12 EXACT** |
| `zlib 1.2.11` (`adler32.c`) | `src/firmwareexe/adler32.c` | `-O3` | 1 (`adler32_z`) | 754 B | **1 / 1 EXACT** |
| `zlib 1.2.11` (`inflate.c`) | `src/firmwareexe/inflate.c` | `-O3` | 8 (`inflateResetKeep`, `inflatePrime`, `inflateGetHeader`, `inflateSyncPoint`, `inflateUndermine`, `inflateValidate`, `inflateMark`, `inflateCodesUsed`) | 596 B | **8 / 8 EXACT** |
| `zlib 1.2.11` (`crc32.c`) | `src/firmwareexe/crc32.c` | `-O3` | 1 (`crc32_combine_`) | 400 B | **1 / 1 EXACT** |
| `zlib 1.2.11` (`zutil.c`) | `src/firmwareexe/zutil.c` | `-O2` | 1 (`zlibCompileFlags`) | 4 B | **1 / 1 EXACT** |
| `minizip` (`unzip.c`) | `src/firmwareexe/unzip.c` | `-O0` | 10 (`strcmpcasenosensitive_internal`, `unzGetGlobalInfo64`, `unzGetGlobalInfo`, `unz64local_DosDateToTmuDate`, `unzGetFilePos64`, `unzGetCurrentFileZStreamPos64`, `unztell`, `unztell64`, `unzeof`, `decrypt_byte`) | 880 B | **10 / 10 EXACT** |
| `minizip` (`zip.c`) | `src/firmwareexe/zip.c` | `-O0` | 2 (`init_linkedlist`, `zip64local_putValue_inmemory`) | 138 B | **2 / 2 EXACT** |
| `minizip` (`ioapi.c`) | `src/firmwareexe/ioapi.c` | `-O0` | 1 (`fill_zlib_filefunc64_32_def_from_filefunc32`) | 108 B | **1 / 1 EXACT** |
| `librtmp` (`amf.c`) | `src/firmwareexe/amf.c` | `-O2` | 21 (`AMF_Decode*`, `AMF_Encode*`, `AMFProp_*`, `AMF3ReadInteger`, `AMF_CountProp`) | 528 B | **21 / 21 EXACT** |
| `librtmp` (`rtmp.c`) | `src/firmwareexe/rtmp.c` | `-O2` | 5 (`RTMPPacket_Reset`, `RTMP_GetDuration`, `RTMP_IsConnected`, `RTMP_Socket`, `RTMP_SetBufferMS`) | 48 B | **5 / 5 EXACT** |
| **Library Subtotal** | **12 C TUs** | | **76 functions** | **5,566 B** | **75 EXACT + 1 RELOC (100.0%)** |
| **Grand Total** | **17 TUs** | | **124 functions** | **6,098 B** | **123 EXACT + 1 RELOC (100.0%)** |

Exact verification output (`REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains rebrew test --all --no-promote`):

```text
Found 124 annotations (124 unique VAs); inventory: 0 functions (thunks: 0)

Batch Summary

  124 functions tested across 17 file(s)

  EXACT          123  ( 99.1%)  ███████████████████████████████████████░
  RELOC            1  (  0.8%)  █░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░

  No status changes.
```

## Rebrew 6.147.0 Verification Notes & Observed Gaps

Tested with `rebrew 6.147.0` and `REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains`:

- `rebrew test --all --no-promote` — **Pass** (`124 functions tested across 17 file(s)`, `EXACT 123 (99.1%)`, `RELOC 1 (0.8%)`, `No status changes.`).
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

