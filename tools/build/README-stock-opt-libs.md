# Stock `/opt/` runtime libraries: cross-build and manifest

Reproducible Linaro GCC 4.9.4 cross-build pipeline and ABI verification manifest for the stock AD5M / 5M Pro `/opt/` runtime libraries required by `firmwareExe` and stock `p6` rootfs (Track 2 of [`stock-p6-rootfs-manifest.md`](../../docs/board-notes/stock-p6-rootfs-manifest.md)).

## Toolchain and target ABI

- **Compiler:** Linaro GCC `4.9.4-2017.01` (`build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-`)
- **Flags:** `-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb`
- **Verified ELF invariants (`--verify`):** `ELF32` LSB `EM_ARM`, `e_flags = 0x5000202` (EABI5 soft-float), `PT_INTERP = /lib/ld-linux.so.3` (or static `EXEC` for `mencoder`), exact `DT_SONAME` match vs `original/firmwareexe-rebrew/firmwareExe` `DT_NEEDED`.

## Usage

```bash
tools/build/build-stock-opt-libs.sh --list                     # list all 15 packages & paths
tools/build/build-stock-opt-libs.sh --all --verify             # build & verify all 33 ELFs + 29/29 DT_NEEDED
tools/build/build-stock-opt-libs.sh --only tslib,openssl,curl --verify   # subset (auto-pulls deps)
tools/build/build-stock-opt-libs.sh --verify                   # re-verify staged artifacts only
tools/build/build-stock-opt-libs.sh --clean --only qt --verify # clean rebuild (keeps downloads)
```

Work/stage files stay under `build/stock-opt-libs/` (overridable via `--work-dir`, `--stage-dir`); `third_party/{qt,zlib}` stay clean.

## Component manifest (33/33 ELFs PASS, 29/29 `firmwareExe` `DT_NEEDED` resolved)

All 22 staged `/opt/` `.so`s + 7 Linaro 4.9.4 sysroot `/lib/` `.so`s (`libdl.so.2`, `libpthread.so.0`, `libstdc++.so.6`, `libm.so.6`, `libgcc_s.so.1`, `libc.so.6`, `ld-linux.so.3`) resolve 29/29 `DT_NEEDED`; all rows below are `0x5000202` and `PASS`:

| # | Component | Version | Upstream | Staged path | Size (B) | `DT_SONAME` / `PT_INTERP` |
|---|---|---|---|---|---:|---|
| 1 | `tslib` | `1.12` | `github.com/libts/tslib` (`tslib-1.12.tar.xz`) | `/opt/tslib-1.12/lib/libts.so.0` | 13,191 | `libts.so.0` |
| 2 | `openssl` | `1.0.2d` | `openssl.org/source/old/1.0.2/openssl-1.0.2d.tar.gz` | `/opt/openssl-1.0.2d/lib/libssl.so.1.0.0` | 349,417 | `libssl.so.1.0.0` |
| | | | | `/opt/openssl-1.0.2d/lib/libcrypto.so.1.0.0` | 1,562,331 | `libcrypto.so.1.0.0` |
| | | | | `/opt/openssl-1.0.2d/bin/openssl` | 495,561 | `/lib/ld-linux.so.3` |
| 3 | `curl` | `7.55.1` | `curl.se/download/curl-7.55.1.tar.gz` | `/opt/cloud/curl-7.55.1-https/lib/libcurl.so.4` | 333,588 | `libcurl.so.4` |
| 4 | `boost` | `1.58.0` | `archives.boost.io/release/1.58.0/source/boost_1_58_0.tar.bz2` | `/opt/cloud/boost/lib/libboost_random.so.1.58.0` | 28,594 | `libboost_random.so.1.58.0` |
| | | | | `/opt/cloud/boost/lib/libboost_system.so.1.58.0` | 15,086 | `libboost_system.so.1.58.0` |
| | | | | `/opt/cloud/boost/lib/libboost_date_time.so.1.58.0` | 81,389 | `libboost_date_time.so.1.58.0` |
| 5 | `socketio` | `1.6.1` | `socketio/socket.io-client-cpp` + `rapidjson@a36110e1` + `websocketpp@ac5d7ea5` | `/opt/cloud/socketio/lib/libssioclient_arm.so.1` | 1,085,366 | `libssioclient_arm.so.1` |
| 6 | `x264` | API `148` (`X264_BUILD 148`, `20170101-2245`) | `download.videolan.org/pub/videolan/x264/snapshots/x264-snapshot-20170101-2245-stable.tar.bz2` | `/opt/x264/lib/libx264.so.148` | 654,482 | `libx264.so.148` |
| 7 | `ffmpeg` | `4.0.2` | `ffmpeg.org/releases/ffmpeg-4.0.2.tar.xz` | `/opt/ffmpeg-4.0.2/lib/libavutil.so.56` | 350,932 | `libavutil.so.56` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavformat.so.58` | 1,585,824 | `libavformat.so.58` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavcodec.so.58` | 9,420,392 | `libavcodec.so.58` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavdevice.so.58` | 42,140 | `libavdevice.so.58` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libavfilter.so.7` | 1,876,684 | `libavfilter.so.7` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libpostproc.so.55` | 35,112 | `libpostproc.so.55` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libswresample.so.3` | 77,132 | `libswresample.so.3` |
| | | | | `/opt/ffmpeg-4.0.2/lib/libswscale.so.5` | 369,644 | `libswscale.so.5` |
| 8 | `qt` | `4.8.6` QWS | `third_party/qt` (`v4.8.6`, `343df131`) | `/opt/qt-4.8.6/lib/libQtCore.so.4` | 2,609,060 | `libQtCore.so.4` |
| | | | | `/opt/qt-4.8.6/lib/libQtGui.so.4` | 7,325,520 | `libQtGui.so.4` |
| | | | | `/opt/qt-4.8.6/lib/libQtNetwork.so.4` | 742,304 | `libQtNetwork.so.4` |
| 9 | `ntpclient` | `2015_365` | `doolittle.icarus.com/ntpclient/ntpclient_2015_365.tar.gz` | `/opt/ntpclient` | 36,663 | `/lib/ld-linux.so.3` |
| 10 | `mjpg-streamer` | `2.0-310b29f4` | `github.com/jacksonliam/mjpg-streamer` (`310b29f4a94c`) | `/opt/mjpg-streamer/mjpg_streamer` | 20,196 | `/lib/ld-linux.so.3` |
| | | | | `/opt/mjpg-streamer/{input_uvc,output_http,input_file,output_file}.so` | 42,037 / 34,136 / 20,453 / 22,803 | `*.so` |
| 11 | `nim-stubs` | `clean-room-abi` | Generated clean-room C no-op ABI stubs | `/opt/nim/lib/{libnim,libnim_chatroom}.so` | 7,713 / 6,426 | `libnim*.so` |
| 12 | `zip` | `3.0` | `sourceforge.net/project/infozip` (`zip30.tar.gz`) | `/bin/zip` | 169,498 | `/lib/ld-linux.so.3` |
| 13 | `iwlist` | `wireless_tools.29` | `hewlettpackard.github.io/wireless-tools/` | `/sbin/iwlist` | 57,568 | `/lib/ld-linux.so.3` |
| 14 | `hostapd` | `2.7` | `w1.fi/releases/hostapd-2.7.tar.gz` + static `libnl-3.2.25` | `/opt/PROGRAM/software/5.2.0/network/hostapd` | 3,173,381 | `/lib/ld-linux.so.3` |
| 15 | `mencoder` | `1.2.1` | `MPlayer-1.2.1.tar.xz` + static `third_party/zlib` (`1.2.11`) | `/opt/mencoder` | 17,262,937 | static `EXEC` |

## Inter-library links and build notes

1. **`tslib 1.12`:** Built in-tree in `build/stock-opt-libs/build/tslib-1.12` (autotools `.deps` fails out-of-tree) with `ac_cv_func_{malloc,realloc}_0_nonnull=yes` to suppress `rpl_*` stubs.
2. **`OpenSSL 1.0.2d`:** `linux-armv4 shared no-asm` (avoids ARM/Thumb-2 asm mismatch), `make -j1`, `install_sw` (skips legacy POD manpages).
3. **`curl 7.55.1`:** Links staged `lib{ssl,crypto}.so.1.0.0`.
4. **`socket.io-client-cpp 1.6.1` (`libssioclient_arm.so.1`):** `-std=c++11 -DSIO_TLS` against staged Boost 1.58.0 (`system`, `date_time`, `random`) and OpenSSL 1.0.2d. Applies stock ABI renames (`namespace sio`→`ssio`, `socket::emit`→`io_emit` for Qt 4 `#define emit`), achieving `15/15` exact mangled `ssio::` symbol parity with `firmwareExe`.
5. **`x264` API 148 & `FFmpeg 4.0.2`:** `x264` uses `--disable-asm`; `FFmpeg` uses `--enable-gpl --enable-libx264 --enable-postproc --enable-thumb --disable-neon --disable-vfp` (`libavcodec.so.58` links `libx264.so.148`, `libswresample.so.3`, `libavutil.so.56`).
6. **`Qt 4.8.6` QWS:** Out-of-tree from `third_party/qt` via `arm-none-linux-gnueabi-*` wrappers (`build/stock-opt-libs/qt-wrappers/bin/`). Patches generated `qglobal.h` `#if __GNUC__ >= 9` `Q_FOREACH` so host `uic` (Ubuntu 24.04 GCC 13) does not miscompile `continue` inside `foreach`, without touching target GCC 4.9.4 code. Strict order: `sub-tools-bootstrap` → `sub-{moc,rcc,uic}` → `sub-corelib` → `sub-network` → `sub-gui` (`libQtGui.so.4` links `libQt{Core,Network}.so.4`, plus `libts.so.0` via `-qt-mouse-tslib` when `tslib` is staged).
7. **`mjpg-streamer`:** Built from `mjpg-streamer-experimental` with `-DNO_LIBJPEG` (drops `jpeg_utils.c`; 1:1 UVC MJPEG passthrough, no `libjpeg.so`); `DT_RUNPATH=/opt/mjpg-streamer`, links only `libpthread`/`libdl`/`libc` (plugins link only `libc`); symlinks `/opt/mjpg-streamer/bin/mjpg_streamer -> ../mjpg_streamer` and stages `www/`.
8. **`nim-stubs`:** Clean-room C no-op stubs exporting all `15/15` `nim_*` `UND` symbols (`libnim.so`) + `nim_chatroom_{init,cleanup}` (`libnim_chatroom.so`), linking only `libc.so.6`.
9. **`zip 3.0` / `iwlist`:** `zip` cross-built via `unix/Makefile` (`-DUNIX -DNO_BZIP2_SUPPORT -DLARGE_FILE_SUPPORT -DUNICODE_SUPPORT -DHAVE_DIRENT_H -DHAVE_TERMIOS_H`, links `libc`). `iwlist` prefers Linaro 5.3.1 (fallback 4.9.4), `BUILD_STATIC=y` (`libiw.a`), links `libm`/`libc`.
10. **`hostapd 2.7`:** Static `libnl-3.2.25` (`--enable-static --disable-shared --disable-cli --disable-pthreads`) + `CONFIG_DRIVER_{NL80211,HOSTAP,NONE}=y`, `CONFIG_LIBNL32=y`, `CONFIG_IEEE80211{N,AC,W}=y`, `CONFIG_TLS=openssl` (links `libcrypto.so.1.0.0`, `libm`, `libdl`, `librt`, `libc`).
11. **`mencoder 1.2.1`:** Static `EXEC` (`--disable-mplayer --enable-mencoder --enable-static`, internal FFmpeg, `mf://`, static `third_party/zlib`; flags recovered from the stock OTA 5.2.0 binary's embedded configuration string), matching stock `-ovc`/`-of`/`-oac help` (verified under `LC_ALL=C qemu-arm`).
