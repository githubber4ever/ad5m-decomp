# `firmwareExe` Codegen Patterns (GCC 4.9.4 / Qt 4.8.6 / `rebrew`)

This document catalogs the recurring **Linaro GCC 4.9.4 (`4.9-2017.01`, ARMv7-A Thumb-2 soft-float)**, **Qt 4.8.6**, and **`rebrew`** code-generation patterns discovered while matching `firmwareExe` across Waves 9–14 (`a0fc96f0` → `8b1b6391`, **17,314 / 18,989 funcs, 91.18%**).

Use this as a quick reference before tweaking C++ source or sweeping compiler flags on remaining unmatched functions.

---

## 1. Base Flags & the `-DQT_NO_EXCEPTIONS` Split

Default project flags in [`rebrew-project.toml`](rebrew-project.toml):

```text
-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2
```

First-party Qt C++ TUs typically add:

```text
-std=gnu++11 -ffunction-sections \
  -I../../build/upstream-libs/qt-4.8.6/include \
  -I../../build/upstream-libs/qt-4.8.6/include/QtCore \
  -I../../build/upstream-libs/qt-4.8.6/include/QtGui \
  -I../../build/upstream-libs/qt-4.8.6/include/QtNetwork
```

### When to pass `-DQT_NO_EXCEPTIONS` vs omit it

- **With `-DQT_NO_EXCEPTIONS`:** disables `QT_TRY` / `QT_CATCH` blocks inside Qt headers (notably `qdebug.h` / `~QDebug()`), while **keeping C++ exception handling active** (`__cxa_end_cleanup`, `std::terminate`, `.ARM.extab` landing pads for destructors).
- **Without `-DQT_NO_EXCEPTIONS`:** emits Qt's own `QT_TRY` / `QT_CATCH` landing pads. Many stock TUs (including `AppClient`, `OrcaServer`, `MainWindow`, `Print` dialogs, `NetworkWifi`, `HttpCmdManager`, and `SerialObject`) retain these landing pads and **must omit** `-DQT_NO_EXCEPTIONS` to match.

Examples:
- [`src/firmwareexe/print_w9.cpp`](src/firmwareexe/print_w9.cpp) — notes `Print::initWidget()` (`0x00146fe8`) requires omitting `-DQT_NO_EXCEPTIONS`.
- [`src/firmwareexe/orca_server_w9.cpp`](src/firmwareexe/orca_server_w9.cpp) — `OrcaServer` near-miss notes show `-DQT_NO_EXCEPTIONS` diverges from stock landing pads.
- [`src/firmwareexe/serial_object_w10.cpp`](src/firmwareexe/serial_object_w10.cpp) — `SerialObject::waitArriveTemperature` (`0x000b76e4`) uses plain base flags without `-DQT_NO_EXCEPTIONS`.
- [`src/firmwareexe/show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp) — `ShowCameraPicture::on_deleteBtn_clicked` (`0x0017179c`) omits `-DQT_NO_EXCEPTIONS`, while other functions in the same TU (`0x001726ac`) pass it.

---

## 2. Section Anchors (`.bss` Preamble Offsets)

With `-fsection-anchors` (enabled by default at `-O2`), GCC addresses TU-local `.bss` objects via an anchor base register plus a fixed offset, e.g.:

```asm
str r2, [r3, #4]    @ 4 B preamble (static QString ICON_PATH)
str r2, [r3, #16]   @ 16 B preamble (std::__ioinit + Paho VERSION_STR + COPYRIGHT)
```

Because `firmwareExe` headers included `static QString ICON_PATH`, `<iostream>` (`std::__ioinit`), and Paho MQTT headers (`mqtt::VERSION_STR`, `mqtt::COPYRIGHT`), matching `Class::instClass` stores requires reproducing the exact preceding `.bss` preamble size:

- **4 B preamble:** `static QString ICON_PATH;`
- **16 B preamble:** `#include <iostream>` + `namespace mqtt { static std::string VERSION_STR; static std::string COPYRIGHT; }`

Examples:
- [`src/firmwareexe/show_big_picture_w12.cpp`](src/firmwareexe/show_big_picture_w12.cpp) — `ICON_PATH` + `<iostream>` + `mqtt::VERSION_STR` + `mqtt::COPYRIGHT` before `ShowBigPicture::instShowBigPicture`.
- [`src/firmwareexe/filament_dialogs_w12.cpp`](src/firmwareexe/filament_dialogs_w12.cpp) — separates filament dialog singleton definitions to align `.bss` offsets.
- [`src/firmwareexe/network_static_ctor_w14.cpp`](src/firmwareexe/network_static_ctor_w14.cpp) — `ICON_PATH` + `<iostream>` + `mqtt::*` preamble placed in a dedicated ctor TU so `NetworkStatic::instNetworkStatic` lands at the stock offset.
- [`src/firmwareexe/progress_dialogs_w12.cpp`](src/firmwareexe/progress_dialogs_w12.cpp) — `RecoveryProgressDialog::setMax` (`0x00253094`) uses `// CFLAGS-EXTRA: -fno-section-anchors` to suppress anchored addressing.

**Rule of thumb:** put each singleton constructor or destructor in its own TU when multiple `Class::inst*` symbols share a file and shift each other's anchor offsets.

---

## 3. `.rodata` Anchor (`__func__` / `__FUNCTION__` Literal Pool vs `movw`/`movt`)

In a single-function TU, GCC places the `__func__` / `__FUNCTION__` string literal at `.rodata+0x00`. On ARMv7-A Thumb-2, GCC 4.9.4 then tends to materialize that offset-0 address with `movw` + `movt` (+4 B) instead of a PC-relative literal pool load (`ldr rX, [pc, #imm]`).

Two reliable workarounds:
1. **Add a small `.rodata` anchor** before the target function so `__func__` is pushed off offset 0:
   ```cpp
   // Pattern A: named buffer + extern "C" getter
   static const char _rodata_anchor_wt[16] = "unloadFilament";
   extern "C" const char *_get_rodata_anchor_wt() { return _rodata_anchor_wt; }

   // Pattern B: used helper returning __func__
   static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }
   ```
   Examples:
   - [`src/firmwareexe/dialog_unload_fil_w14.cpp`](src/firmwareexe/dialog_unload_fil_w14.cpp) (`_rodata_anchor_wt`)
   - [`src/firmwareexe/dialog_progress_w14.cpp`](src/firmwareexe/dialog_progress_w14.cpp) (`_rodata_anchor_pd`)
   - [`src/firmwareexe/dialog_cloud_dl_prog_w14.cpp`](src/firmwareexe/dialog_cloud_dl_prog_w14.cpp) (`_rodata_anchor_cd`)
   - [`src/firmwareexe/server_listener_w14.cpp`](src/firmwareexe/server_listener_w14.cpp), [`src/firmwareexe/update_fw_dialog_ctor_w14.cpp`](src/firmwareexe/update_fw_dialog_ctor_w14.cpp) (`s_*_rodata_anchor()`)
2. **Pass `-fno-merge-constants`** (used on dialog constructors without `setStyleSheet()`, e.g., Wave 14 dialog ctors and [`src/firmwareexe/lib_batch7_paho_mqtt.c`](src/firmwareexe/lib_batch7_paho_mqtt.c)).

---

## 4. Inlining Budget & TU Context

GCC 4.9.4's inlining and partial-inlining decisions depend heavily on the size and contents of the whole translation unit, not just the function under test.

### Commonly tuned flags
- `--param large-unit-insns=100 --param inline-unit-growth=N` (sweeping `N` from `0` to `180`):
  - [`src/firmwareexe/app_client_w9.cpp`](src/firmwareexe/app_client_w9.cpp) (`inline-unit-growth=20`)
  - [`src/firmwareexe/app_client_w11.cpp`](src/firmwareexe/app_client_w11.cpp) (`inline-unit-growth=28`, `30`)
  - [`src/firmwareexe/print_w12.cpp`](src/firmwareexe/print_w12.cpp) (`inline-unit-growth=30`, `47`, `50`)
- `-fno-inline-functions-called-once` — forces cold-EH `~QString()` and `std::string::_Rep::_M_dispose.part.*` helpers to stay out-of-line.
- `--param max-inline-insns-single=N` — e.g. `max-inline-insns-single=30` on `0x001726ac` in [`src/firmwareexe/show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp).
- `-fno-partial-inlining` — prevents splitting cold paths into `.part.0` clones.
- `-finline-functions` — verified on `0x001d0e94` when stock aggressively inlined small helpers.

### Sibling TU context (`// UNPROMOTED-CTX:`)

Keep unpromoted sibling definitions in the TU (marked with `// UNPROMOTED-CTX:`) when their presence and definition order steer GCC's partial inlining of `std::string::_Rep::_M_dispose.part.*` or outlining of `~QByteArray()` / `~QString()`:

- [`src/firmwareexe/app_client_w10.cpp`](src/firmwareexe/app_client_w10.cpp)
- [`src/firmwareexe/app_client_w11.cpp`](src/firmwareexe/app_client_w11.cpp) (lines 305–414)
- [`src/firmwareexe/machine_info_w11.cpp`](src/firmwareexe/machine_info_w11.cpp) (lines 149–171: `.part.0/_M_dispose` and `toStdString()` outlining context)
- [`src/firmwareexe/show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp)
- [`src/firmwareexe/more_info_dtor_w13.cpp`](src/firmwareexe/more_info_dtor_w13.cpp)

---

## 5. Custom `QDebug` Header Pattern & `__LINE__` Matching

- **`qCritical()` vs `qDebug()` / `qWarning()`:** a wrong `QtMsgType` enum value (`QtDebugMsg = 0`, `QtWarningMsg = 1`, `QtCriticalMsg = 2`) produces a classic 1-byte immediate diff.
- **Inline `QDebug(QtMsgType)` + out-of-line `operator<<(const char*)`:** when stock emits an out-of-line `QDebug::operator<<(const char*)` call instead of inlining `QTextStream`, declare a minimal `QDebug` wrapper with inline `QDebug(QtMsgType)` and out-of-line `QDebug &operator<<(const char *t);`.
  - Examples: [`src/firmwareexe/main_window_dbg_w11.cpp`](src/firmwareexe/main_window_dbg_w11.cpp), [`src/firmwareexe/main_window_dbg_w12.cpp`](src/firmwareexe/main_window_dbg_w12.cpp).
- **`#line N "../source/..."`:** when a function logs `__LINE__`, match the stock line number with a `#line` directive (and restore the real filename/line afterward if needed):
  - [`src/firmwareexe/app_client_w11.cpp`](src/firmwareexe/app_client_w11.cpp) (`#line 1122 "../source/app/appClient.cpp"`)
  - [`src/firmwareexe/orca_server_w9.cpp`](src/firmwareexe/orca_server_w9.cpp) (`#line 5762 "../source/httplib/httplib.h"`)
  - [`src/firmwareexe/camera_control_w12.cpp`](src/firmwareexe/camera_control_w12.cpp) (`#line 225 "../source/videoStreamer/CameraControl.cpp"`)
  - [`src/firmwareexe/main_window_dbg_w12.cpp`](src/firmwareexe/main_window_dbg_w12.cpp), [`src/firmwareexe/main_window_dbg_w13.cpp`](src/firmwareexe/main_window_dbg_w13.cpp)

---

## 6. Qt / C++ Idioms That Steer Regalloc & Evaluation Order

| Idiom | Why it matters in GCC 4.9.4 | Example(s) |
|---|---|---|
| `QString(msg)` in `new ConfirmDialog(...)` | Explicit temporary changes copy-ctor / cleanup edge order | [`main_window_w10.cpp`](src/firmwareexe/main_window_w10.cpp), [`home_w10.cpp`](src/firmwareexe/home_w10.cpp), [`show_big_picture_w12.cpp`](src/firmwareexe/show_big_picture_w12.cpp) |
| `QList::at(i)` vs `operator[]` | `at(i)` is `const` and avoids emitting `QList::detach()` | First-party list loops |
| `QString().number(...)` vs `QString::number(...)` | Temporary instance form alters `this`/arg setup and dtor placement | [`dialog_load_fil_w14.cpp`](src/firmwareexe/dialog_load_fil_w14.cpp), [`dialog_change_fil_w14.cpp`](src/firmwareexe/dialog_change_fil_w14.cpp) |
| `QString().fromStdString(...)` vs `QString::fromStdString(...)` | Same temporary-receiver effect for `std::string` conversions | [`server_listener_w10.cpp`](src/firmwareexe/server_listener_w10.cpp), [`app_client_w10.cpp`](src/firmwareexe/app_client_w10.cpp), [`main_window_w12.cpp`](src/firmwareexe/main_window_w12.cpp), [`print_list_w14.cpp`](src/firmwareexe/print_list_w14.cpp) |
| `authToken.clear()` | Emits exact `QString::clear()` / assignment sequence before conditional `fromStdString` | [`app_client_w10.cpp`](src/firmwareexe/app_client_w10.cpp) |
| `static ClientAPI *clientOpen()` | Avoids reloading `this` into `r0` before the call | [`serial_object_w10.cpp`](src/firmwareexe/serial_object_w10.cpp) |
| `-fno-tree-ccp` | Prevents constant propagation from folding a branch/temp away | [`show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp) (`ShowCameraPicture::on_deleteBtn_clicked`, `0x0017179c`) |
| `-fno-tree-loop-ivcanon` | Preserves loop counter layout | [`show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp) (`0x001726ac`) |
| `-fno-expensive-optimizations` / `-fno-reorder-blocks` | Suppresses specific RTL peephole or basic-block layout transforms when stock differs only in scheduling | General flag-sweep toolbox |
| Field type (`int` vs `float`) | Soft-float `int` fields avoid GCC merging adjacent loads into `ldm` differently from `float` | Struct layout matching |

---

## 7. `_GLOBAL__sub_I_*` Static Initializers & `rebrew` Anchor Patterns

Stock `firmwareExe` static initializer functions (`_GLOBAL__sub_I_<first_global_sym>`) fall into predictable size buckets depending on which headers/globals appear in the TU:

| Stock size | Contents / Preamble | Example TU |
|---:|---|---|
| **16 B** | `-O0` wrapper | `sub_i_*_w14.cpp` |
| **42 B** | `<iostream>` (`std::__ioinit`) | `sub_i_*_w14.cpp` |
| **54 B** | `static const QString ICON_PATH = ":/res/icon/";` | [`sub_i_cancel_dialog_w14.cpp`](src/firmwareexe/sub_i_cancel_dialog_w14.cpp) |
| **56 B** | Padding + `ICON_PATH` | `sub_i_*_w14.cpp` |
| **80 B** | `ICON_PATH` + `<iostream>` | [`sub_i_qtlog_w14.cpp`](src/firmwareexe/sub_i_qtlog_w14.cpp) |
| **148 B** | `ICON_PATH` + `<iostream>` + 2 Paho `std::string`s (`LIB_NAME`, `COPYRIGHT`) | [`sub_i_mqtt_mgr_w14.cpp`](src/firmwareexe/sub_i_mqtt_mgr_w14.cpp), [`sub_i_wifi_w14.cpp`](src/firmwareexe/sub_i_wifi_w14.cpp), [`sub_i_network_static_w14.cpp`](src/firmwareexe/sub_i_network_static_w14.cpp) |

### Key `rebrew` / GCC quirks
- **GCC ignores `weak` on `_GLOBAL__sub_I_<sym>`** — the symbol name is always derived from the first non-static global symbol initialized or defined in the TU.
- **Anchor comment placement:** place a dummy `static void _sub_i_anchor() {}` **below** the static data member definitions (or explicit template instantiations) so `rebrew` has a function node to attach `// ADDRESS:` / `// SYMBOL:` and persist the match in `rebrew-functions.toml`:

  ```cpp
  CancelDialog *CancelDialog::instCancelDialog = 0;

  // ADDRESS: FIRMWAREEXE 0x0003928c
  // SYMBOL: _GLOBAL__sub_I__ZN12CancelDialog16instCancelDialogE
  static void _sub_i_anchor() {}
  ```

  Used across all 34 `sub_i_*_w14.cpp` TUs and template-heavy TUs such as [`src/firmwareexe/oss_sdk_req_w14.cpp`](src/firmwareexe/oss_sdk_req_w14.cpp).

---

## 8. Aliyun OSS SDK: `-O0 -fno-exceptions -fPIC` vs `-O2` Split

Statically linked `aliyun-oss-cpp-sdk` code in `firmwareExe` is split across two optimization profiles:
- **`-O0 -fno-exceptions -fPIC`:** request/model methods and SDK implementation code (e.g. [`src/firmwareexe/oss_sdk_req_w14.cpp`](src/firmwareexe/oss_sdk_req_w14.cpp), plus upstream `match-lib` objects).
- **`-O2`:** compiler-generated/inlined destructors instantiated in optimized first-party TUs (e.g. [`src/firmwareexe/oss_sdk_dtors_w14.cpp`](src/firmwareexe/oss_sdk_dtors_w14.cpp)).
