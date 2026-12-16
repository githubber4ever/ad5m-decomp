# Stock `/opt/` Runtime Libraries Cross-Build & Manifest

Reproducible Linaro GCC 4.9.4 cross-build pipeline and ABI verification manifest for the stock FlashForge Adventurer 5M / 5M Pro `/opt/` runtime libraries required by `firmwareExe` and the stock `p6` rootfs (Track 2 of [`docs/board-notes/stock-p6-rootfs-manifest.md`](../../docs/board-notes/stock-p6-rootfs-manifest.md)).

## Toolchain & Target ABI

- **Compiler**: Linaro GCC `4.9.4-2017.01` (`arm-linux-gnueabi-gcc` / `arm-linux-gnueabi-g++`)
  - Default prefix: `build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-`
- **Architecture & ABI flags**:
  ```
  -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb
  ```
- **Target ELF invariants** (verified by `--verify`):
  - Class / Machine: `ELF32`, LSB, `ARM` (`EM_ARM`)
  - EABI Flags: `0x5000202` (`Version5 EABI, soft-float ABI`)
  - Program interpreter (executables): `/lib/ld-linux.so.3`
  - `DT_SONAME` (shared libraries): exact match against `original/firmwareexe-rebrew/firmwareExe` `DT_NEEDED` entries

## Usage

```bash
# List all 10 supported packages, versions, and target /opt/ paths
tools/build/build-stock-opt-libs.sh --list

# Build all 10 packages in dependency order and verify all 27 ELF artifacts
tools/build/build-stock-opt-libs.sh --all --verify

# Build a subset of packages (automatically pulls in required deps such as openssl/boost for socketio, openssl for curl, or x264 for ffmpeg)
tools/build/build-stock-opt-libs.sh --only tslib,openssl,curl --verify
tools/build/build-stock-opt-libs.sh --only socketio,mjpg-streamer --verify
tools/build/build-stock-opt-libs.sh --only qt --verify

# Re-verify already-staged artifacts without rebuilding
tools/build/build-stock-opt-libs.sh --verify

# Force a clean rebuild of a component (preserves downloaded tarballs)
tools/build/build-stock-opt-libs.sh --clean --only qt --verify
```

Downloads, unpacked sources, out-of-tree build directories, and the staged `/opt/` rootfs tree are written exclusively under `build/stock-opt-libs/` (overridable via `--work-dir` and `--stage-dir`). The `third_party/qt` submodule is built strictly out-of-tree and remains clean.

## Component Manifest & Verification Results

All 10 components (27 ELF binaries/libraries/plugins) were cross-compiled with Linaro GCC 4.9.4 and passed `--verify` (`27/27 passed, 0 failed`), with every shared library's `DT_SONAME` cross-checked against `original/firmwareexe-rebrew/firmwareExe` `DT_NEEDED` (and `mjpg-streamer` `dlopen` plugins verified for ELF32 ARM `0x5000202` + `DT_SONAME`):

| # | Component | Exact Version | Upstream Source | Staged Path (`<stage>/...`) | Size (B) | ELF Flags | `DT_SONAME` / `PT_INTERP` | Status |
|---|---|---|---|---|---:|---|---|---|
| 1 | `tslib` | `1.12` | `github.com/libts/tslib/releases/download/1.12/tslib-1.12.tar.xz` | `/opt/tslib-1.12/lib/libts.so.0` | 13,191 | `0x5000202` | `libts.so.0` | PASS |
| 2 | `openssl` | `1.0.2d` | `openssl.org/source/old/1.0.2/openssl-1.0.2d.tar.gz` | `/opt/openssl-1.0.2d/lib/libssl.so.1.0.0` | 349,417 | `0x5000202` | `libssl.so.1.0.0` | PASS |
| | | | | `/opt/openssl-1.0.2d/lib/libcrypto.so.1.0.0` | 1,562,331 | `0x5000202` | `libcrypto.so.1.0.0` | PASS |
| | | | | `/opt/openssl-1.0.2d/bin/openssl` | 495,561 | `0x5000202` | `/lib/ld-linux.so.3` | PASS |
| 3 | `curl` | `7.55.1` | `curl.se/download/curl-7.55.1.tar.gz` | `/opt/cloud/curl-7.55.1-https/lib/libcurl.so.4` | 333,588 | `0x5000202` | `libcurl.so.4` | PASS |
| 4 | `boost` | `1.58.0` | `archives.boost.io/release/1.58.0/source/boost_1_58_0.tar.bz2` | `/opt/cloud/boost/lib/libboost_random.so.1.58.0` | 28,594 | `0x5000202` | `libboost_random.so.1.58.0` | PASS |
| | | | | `/opt/cloud/boost/lib/libboost_system.so.1.58.0` | 15,086 | `0x5000202` | `libboost_system.so.1.58.0` | PASS |
| | | | | `/opt/cloud/boost/lib/libboost_date_time.so.1.58.0` | 81,389 | `0x5000202` | `libboost_date_time.so.1.58.0` | PASS |
| 5 | `socketio` | `1.6.1` | `github.com/socketio/socket.io-client-cpp` (`1.6.1`) + `rapidjson` (`a36110e1`) + `websocketpp` (`ac5d7ea5`) | `/opt/cloud/socketio/lib/libssioclient_arm.so.1` | 1,085,366 | `0x5000202` | `libssioclient_arm.so.1` | PASS |
| 6 | `x264` | API `148` (`20170101-2245-stable`) | `download.videolan.org/pub/videolan/x264/snapshots/x264-snapshot-20170101-2245-stable.tar.bz2` | `/opt/x264/lib/libx264.so.148` | 654,482 | `0x5000202` | `libx264.so.148` | PASS |
| 7 | `ffmpeg` | `4.0.2` | `ffmpeg.org/releases/ffmpeg-4.0.2.tar.xz` | `/opt/ffmpeg-4.0.2/lib/libavutil.so.56` | 350,932 | `0x5000202` | `libavutil.so.56` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavformat.so.58` | 1,585,824 | `0x5000202` | `libavformat.so.58` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavcodec.so.58` | 9,420,392 | `0x5000202` | `libavcodec.so.58` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavdevice.so.58` | 42,140 | `0x5000202` | `libavdevice.so.58` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavfilter.so.7` | 1,876,684 | `0x5000202` | `libavfilter.so.7` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libpostproc.so.55` | 35,112 | `0x5000202` | `libpostproc.so.55` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libswresample.so.3` | 77,132 | `0x5000202` | `libswresample.so.3` | PASS |
| | | | | `/opt/ffmpeg-4.0.2/lib/libswscale.so.5` | 369,644 | `0x5000202` | `libswscale.so.5` | PASS |
| 8 | `qt` | `4.8.6` QWS | Local submodule `third_party/qt` (`v4.8.6`, commit `343df131`) | `/opt/qt-4.8.6/lib/libQtCore.so.4` | 2,609,060 | `0x5000202` | `libQtCore.so.4` | PASS |
| | | | | `/opt/qt-4.8.6/lib/libQtGui.so.4` | 7,325,520 | `0x5000202` | `libQtGui.so.4` | PASS |
| | | | | `/opt/qt-4.8.6/lib/libQtNetwork.so.4` | 742,304 | `0x5000202` | `libQtNetwork.so.4` | PASS |
| 9 | `ntpclient` | `v2015_PRE` (`2015_365`) | `doolittle.icarus.com/ntpclient/ntpclient_2015_365.tar.gz` | `/opt/ntpclient` | 36,663 | `0x5000202` | `/lib/ld-linux.so.3` | PASS |
| 10 | `mjpg-streamer` | `2.0-310b29f4` | `github.com/jacksonliam/mjpg-streamer` (`310b29f4a94c`) | `/opt/mjpg-streamer/mjpg_streamer` | 20,196 | `0x5000202` | `/lib/ld-linux.so.3` | PASS |
| | | | | `/opt/mjpg-streamer/input_uvc.so` | 42,037 | `0x5000202` | `input_uvc.so` | PASS |
| | | | | `/opt/mjpg-streamer/output_http.so` | 34,136 | `0x5000202` | `output_http.so` | PASS |
| | | | | `/opt/mjpg-streamer/input_file.so` | 20,453 | `0x5000202` | `input_file.so` | PASS |
| | | | | `/opt/mjpg-streamer/output_file.so` | 22,803 | `0x5000202` | `output_file.so` | PASS |

### Verified Inter-Library Links

- `libcurl.so.4` links `libssl.so.1.0.0` and `libcrypto.so.1.0.0` (from staged OpenSSL 1.0.2d).
- `libssioclient_arm.so.1` links `libboost_system.so.1.58.0`, `libboost_date_time.so.1.58.0`, `libboost_random.so.1.58.0` (from staged Boost 1.58.0) and `libssl.so.1.0.0`, `libcrypto.so.1.0.0` (from staged OpenSSL 1.0.2d), and exports all `15/15` `ssio::` symbols imported (`UND`) by stock `firmwareExe`.
- `libavcodec.so.58` links `libx264.so.148`, `libswresample.so.3`, and `libavutil.so.56`.
- `libQtGui.so.4` links `libQtCore.so.4`, `libQtNetwork.so.4`, and `libts.so.0` (with `-qt-mouse-tslib` enabled when `tslib` is staged).
- `mjpg_streamer` links only `libpthread.so.0`, `libdl.so.2`, and `libc.so.6` with `DT_RUNPATH=/opt/mjpg-streamer`, and all 4 plugins (`input_uvc.so`, `output_http.so`, `input_file.so`, `output_file.so`) link only `libc.so.6`.

## Build Notes & Portability Details

1. **`tslib 1.12`**: Built in-tree inside `build/stock-opt-libs/build/tslib-1.12` (autotools `.deps` in `plugins/` fails out-of-tree) with `ac_cv_func_malloc_0_nonnull=yes` and `ac_cv_func_realloc_0_nonnull=yes` to prevent `rpl_malloc`/`rpl_realloc` cross-compile stubs.
2. **`OpenSSL 1.0.2d`**: Configured with `linux-armv4 shared no-asm` (avoids ARM/Thumb-2 inline assembly mismatch under `-mthumb`), compiled single-threaded (`make -j1`), and installed via `install_sw` (skips legacy POD manpage generation on modern Perl).
3. **`socket.io-client-cpp 1.6.1` (`libssioclient_arm.so.1`)**:
   - Built with `-std=c++11 -DSIO_TLS` against staged Boost 1.58.0 (`system`, `date_time`, `random`) and OpenSSL 1.0.2d, using pinned `rapidjson` (`a36110e1`) and `websocketpp` (`ac5d7ea5`) submodule tarballs.
   - Applies FlashForge's two stock ABI renames to the build copy (`namespace sio` -> `namespace ssio`, `socket::emit` -> `socket::io_emit` to avoid Qt 4's `#define emit` macro collision), achieving `15/15` exact mangled C++ symbol parity with stock `firmwareExe`'s `UND` `ssio::` imports.
4. **`x264` API 148**: Pinned to official VideoLAN snapshot `x264-snapshot-20170101-2245-stable` (`#define X264_BUILD 148`) with `--disable-asm` for clean soft-float Thumb builds.
5. **`FFmpeg 4.0.2`**: Configured with `--enable-gpl --enable-libx264 --enable-postproc --enable-thumb --disable-neon --disable-vfp` so all 8 required libraries (including `libpostproc.so.55` and `libx264.so.148` linkage) are produced.
6. **`Qt 4.8.6 QWS` (out-of-tree)**:
   - Uses local `third_party/qt` without modifying a single file in the submodule.
   - Generates `arm-none-linux-gnueabi-*` wrapper scripts in `build/stock-opt-libs/qt-wrappers/bin/` to bridge Qt's `qws/linux-arm-gnueabi-g++` mkspec to Linaro GCC 4.9.4 with exact stock ARMv7 soft-float flags.
   - Applies an out-of-tree `#if defined(__GNUC__) && (__GNUC__ >= 9)` `Q_FOREACH` fix to the generated `build/stock-opt-libs/build/qt-4.8.6/include/QtCore/qglobal.h` forwarding header so host `uic` (built with Ubuntu 24.04 GCC 13) does not miscompile `continue` inside `foreach` loops while leaving target GCC 4.9.4 code completely untouched.
   - Builds sub-targets in strict dependency order: `sub-tools-bootstrap` -> `sub-moc sub-rcc sub-uic` -> `sub-corelib` -> `sub-network` -> `sub-gui`.
7. **`mjpg-streamer` (`2.0-310b29f4`)**:
   - Built directly from `jacksonliam/mjpg-streamer` (`mjpg-streamer-experimental`) with `-DNO_LIBJPEG` (omitting `jpeg_utils.c`), keeping native UVC MJPEG 1:1 passthrough with zero external `libjpeg.so` runtime dependency.
   - Stages `/opt/mjpg-streamer/mjpg_streamer` (plus `/opt/mjpg-streamer/bin/mjpg_streamer -> ../mjpg_streamer` symlink for stock `firmwareExe` invocation compatibility), plugins `input_uvc.so`, `output_http.so`, `input_file.so`, `output_file.so`, and web assets under `/opt/mjpg-streamer/www/`.
