# `firmwareExe` codegen patterns (GCC 4.9.4 / Qt 4.8.6 / `rebrew`)

Recurring Linaro GCC 4.9.4 (`4.9-2017.01`, ARMv7-A Thumb-2 soft-float), Qt 4.8.6, and `rebrew` codegen patterns from Waves 9–14 (`a0fc96f0`..`8b1b6391`, 17,314/18,989 funcs, 91.18%) and Waves 16–19. Reference before tuning C++ or sweeping flags on unmatched functions.

## 1. Base flags and `-DQT_NO_EXCEPTIONS`

Default flags ([`rebrew-project.toml`](rebrew-project.toml)): `-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2`. First-party Qt TUs add `-std=gnu++11 -ffunction-sections -I../../build/upstream-libs/qt-4.8.6/include{,/QtCore,/QtGui,/QtNetwork}`.

- **With `-DQT_NO_EXCEPTIONS`:** disables `QT_TRY`/`QT_CATCH` in Qt headers (`qdebug.h`/`~QDebug()`) while keeping C++ EH (`__cxa_end_cleanup`, `std::terminate`, `.ARM.extab` dtor landing pads).
- **Without `-DQT_NO_EXCEPTIONS`:** keeps Qt `QT_TRY`/`QT_CATCH` landing pads. Required by many stock TUs (`AppClient`, `OrcaServer`, `MainWindow`, `Print` dialogs, `NetworkWifi`, `HttpCmdManager`, `SerialObject`), e.g. `Print::initWidget` (`0x00146fe8`, [`print_w9.cpp`](src/firmwareexe/print_w9.cpp)), [`orca_server_w9.cpp`](src/firmwareexe/orca_server_w9.cpp), `SerialObject::waitArriveTemperature` (`0x000b76e4`, [`serial_object_w10.cpp`](src/firmwareexe/serial_object_w10.cpp)), `ShowCameraPicture::on_deleteBtn_clicked` (`0x0017179c`, [`show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp); `0x001726ac` in the same TU passes it).

## 2. Section anchors (`.bss` preamble offsets)

Under `-O2` (`-fsection-anchors` default), GCC addresses TU-local `.bss` via anchor + offset (`str r2, [r3, #4]` for 4-B preamble; `[r3, #16]` for 16-B preamble). Matching `Class::instClass` stores requires matching the preceding `.bss` preamble:
- **4 B:** `static QString ICON_PATH;`
- **16 B:** `static QString ICON_PATH;` + `#include <iostream>` (`std::__ioinit`) + `namespace mqtt { static std::string VERSION_STR; static std::string COPYRIGHT; }`

Examples: [`show_big_picture_w12.cpp`](src/firmwareexe/show_big_picture_w12.cpp), [`filament_dialogs_w12.cpp`](src/firmwareexe/filament_dialogs_w12.cpp), [`network_static_ctor_w14.cpp`](src/firmwareexe/network_static_ctor_w14.cpp); `RecoveryProgressDialog::setMax` (`0x00253094`, [`progress_dialogs_w12.cpp`](src/firmwareexe/progress_dialogs_w12.cpp)) uses `// CFLAGS-EXTRA: -fno-section-anchors`; [`tu_sfl_w109.cpp`](src/firmwareexe/tu_sfl_w109.cpp) removes unused `<iostream>` so `ICON_PATH` sits at offset 0 (operand audit may flag compiler local anchor as unknown; verify section+offset against stock); [`machineinfo_dtor_w129.cpp`](src/firmwareexe/machineinfo_dtor_w129.cpp) clears `MachineInfo::instMachineInfo` at anchor `ICON_PATH` (`0x006a2298`) + `0x14`. Rule of thumb: give each singleton ctor/dtor its own TU when multiple `Class::inst*` symbols shift offsets.

## 3. `.rodata` anchor (`__func__` / `__FUNCTION__` literal pool vs `movw`/`movt`)

In a single-function TU, `__func__` lands at `.rodata+0x00`, causing GCC 4.9.4 to emit `movw`+`movt` (+4 B) instead of `ldr rX, [pc, #imm]`. Workarounds:
1. Precede the function with a `.rodata` anchor:
   ```cpp
   // Pattern A (e.g. dialog_unload_fil_w14.cpp, dialog_progress_w14.cpp, dialog_cloud_dl_prog_w14.cpp)
   static const char _rodata_anchor_wt[16] = "unloadFilament";
   extern "C" const char *_get_rodata_anchor_wt() { return _rodata_anchor_wt; }
   // Pattern B (e.g. server_listener_w14.cpp, update_fw_dialog_ctor_w14.cpp)
   static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }
   ```
2. Pass `-fno-merge-constants` (Wave 14 dialog ctors without `setStyleSheet()`, [`lib_batch7_paho_mqtt.c`](src/firmwareexe/lib_batch7_paho_mqtt.c)).

## 4. Inlining budget and TU context

GCC 4.9.4 inlining/partial-inlining depends on the whole TU. Function-specific patterns:
- `ShowFileList::initSearchFileList`: `QString::fromAscii` for local path + direct assignment for USB reproduces local cleanup and `show()` block.
- `SerialObject::waitArriveTemperature`: predict bed-only low-target exit to align shared comparison and nozzle-flag/mutex-locker registers.
- `MainWindow::doVideoTimeOut`: keep camera-error/timeout inside open-video branch, predict timeout true. `bootSerialMainEboardMcu`: `--param builtin-expect-probability=65` on ready-error prediction reproduces stock fallthrough.
- `MainWindow::slotEndUncompress`: early return on no-print aligns EH order; put Qt header override before upstream Qt includes to keep final `~QString` out-of-line.
- `Print::initWidget`: early return after starting decompression + `inline-unit-growth=25`.
- `Settings` TU: `inline-unit-growth=58` (down from 60 after adding `doCameraOpFinished`) preserves `on_camera_clicked` & camera handlers; `on_video_clicked` uses `std::unique_ptr::reset`; `on_move_test_clicked` uses `QString().number(pos)` (default-constructed receiver emits its own refcount cleanup, unlike `QString::number`).
- `UpdateMainDialog::findNewFirmware`: predict nonempty package list. `CameraControl::suspendForEncode`: bind mutex pointer inside suspend branch before stopping stream + `-fno-crossjumping`.
- `MainWindow::doNotifyWanBind`: cold label on first optional space + `__builtin_expect` on second + `--param builtin-expect-probability=90`.
- `appRegThread`: cold one-time timeout block + `-fno-ivopts`. `PlayerThreadHandler`: `const` notes pointer + `-fno-ivopts -fno-sched-spec`, keep descriptor failure under lock guard.
- Repeated async field loads: local `volatile` ref preserves reload (`AppClient::getPrintingInfo` reloads elapsed time).

### Commonly tuned flags
- `--param large-unit-insns=100 --param inline-unit-growth=N` (`N=0..180`): [`app_client_w9.cpp`](src/firmwareexe/app_client_w9.cpp) (`20`), [`app_client_w11.cpp`](src/firmwareexe/app_client_w11.cpp) (`28`, `30`), [`print_w12.cpp`](src/firmwareexe/print_w12.cpp) (`30`, `47`, `50`).
- `-fno-inline-functions-called-once`: keeps cold-EH `~QString()` and `std::string::_Rep::_M_dispose.part.*` out-of-line.
- `REBREW_INLINE_QDEBUG_BUFFER_DTOR` + `REBREW_OUTLINE_QSTRING_DTOR`: inline stream release, out-of-line log-arg cleanups (3 `MoreInfo` workers w/ `inline-unit-growth=36 -DQT_NO_EXCEPTIONS`; `MachineInfo::receiveData` w/ default budget). `MachineInfo::receiveLocal` uses a scoped owner for out-of-line trimmed-name `~QString` while inlining Qt logging cleanups.
- `--param max-inline-insns-single=30` (`0x001726ac`, [`show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp)); `-fno-partial-inlining` (suppress `.part.0`); `-finline-functions` (`0x001d0e94`).

### Sibling TU context (`// UNPROMOTED-CTX:`)
Keep unpromoted sibling defs marked `// UNPROMOTED-CTX:` when their order steers partial inlining of `_M_dispose.part.*` or outlining of `~QByteArray`/`~QString`: [`app_client_w10.cpp`](src/firmwareexe/app_client_w10.cpp), [`app_client_w11.cpp`](src/firmwareexe/app_client_w11.cpp) (L305–414), [`machine_info_w11.cpp`](src/firmwareexe/machine_info_w11.cpp) (L149–171), [`show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp), [`more_info_dtor_w13.cpp`](src/firmwareexe/more_info_dtor_w13.cpp).

## 5. Custom `QDebug` and `__LINE__` matching

- Wrong `QtMsgType` (`QtDebugMsg=0`, `QtWarningMsg=1`, `QtCriticalMsg=2`) causes a 1-byte immediate diff.
- Minimal `QDebug` wrapper with inline `QDebug(QtMsgType)` + out-of-line `QDebug &operator<<(const char*)` matches out-of-line `operator<<` calls ([`main_window_dbg_w11.cpp`](src/firmwareexe/main_window_dbg_w11.cpp), [`main_window_dbg_w12.cpp`](src/firmwareexe/main_window_dbg_w12.cpp)).
- `#line N "../source/..."` matches logged `__LINE__` (restore the real filename/line afterward if needed): [`app_client_w11.cpp`](src/firmwareexe/app_client_w11.cpp) (`1122 "../source/app/appClient.cpp"`), [`orca_server_w9.cpp`](src/firmwareexe/orca_server_w9.cpp) (`5762 "../source/httplib/httplib.h"`), [`camera_control_w12.cpp`](src/firmwareexe/camera_control_w12.cpp) (`225 "../source/videoStreamer/CameraControl.cpp"`), [`main_window_dbg_w12.cpp`](src/firmwareexe/main_window_dbg_w12.cpp), [`main_window_dbg_w13.cpp`](src/firmwareexe/main_window_dbg_w13.cpp).

## 6. Qt / C++ idioms steering register allocation and evaluation order

| Idiom | GCC 4.9.4 effect | Examples |
|---|---|---|
| `QString(msg)` in `new ConfirmDialog(...)` | Explicit temp alters copy-ctor / cleanup edge order | [`main_window_w10.cpp`](src/firmwareexe/main_window_w10.cpp), [`home_w10.cpp`](src/firmwareexe/home_w10.cpp), [`show_big_picture_w12.cpp`](src/firmwareexe/show_big_picture_w12.cpp) |
| `QList::at(i)` vs `operator[]` | `const` access avoids `QList::detach()` | First-party list loops |
| `QString().number(...)` / `QString().fromStdString(...)` | Temporary receiver changes `this`/arg setup and dtor placement | [`dialog_load_fil_w14.cpp`](src/firmwareexe/dialog_load_fil_w14.cpp), [`dialog_change_fil_w14.cpp`](src/firmwareexe/dialog_change_fil_w14.cpp), [`server_listener_w10.cpp`](src/firmwareexe/server_listener_w10.cpp), [`app_client_w10.cpp`](src/firmwareexe/app_client_w10.cpp), [`main_window_w12.cpp`](src/firmwareexe/main_window_w12.cpp), [`print_list_w14.cpp`](src/firmwareexe/print_list_w14.cpp) |
| `authToken.clear()` | Matches `QString::clear()` sequence before conditional `fromStdString` | [`app_client_w10.cpp`](src/firmwareexe/app_client_w10.cpp) |
| `static ClientAPI *clientOpen()` | Avoids reloading `this` into `r0` before call | [`serial_object_w10.cpp`](src/firmwareexe/serial_object_w10.cpp) |
| `-fno-tree-ccp` / `-fno-tree-loop-ivcanon` | Prevents folding branch/temp (`0x0017179c`) or altering loop counter (`0x001726ac`) | [`show_camera_picture_w11.cpp`](src/firmwareexe/show_camera_picture_w11.cpp) |
| `-fno-expensive-optimizations` / `-fno-reorder-blocks` | Suppresses RTL peephole / BB layout diffs | General sweeps |
| `int` vs `float` struct fields | Soft-float `int` avoids differing `ldm` merging vs `float` | Struct matching |

## 7. `_GLOBAL__sub_I_*` static initializers and `rebrew` anchors

| Size | Preamble / Contents | Examples |
|---:|---|---|
| 16 / 42 / 54 / 56 / 80 B | `-O0` wrapper / `<iostream>` / `ICON_PATH` / pad+`ICON_PATH` / `ICON_PATH`+`<iostream>` | `sub_i_*_w14.cpp`, [`sub_i_cancel_dialog_w14.cpp`](src/firmwareexe/sub_i_cancel_dialog_w14.cpp), [`sub_i_qtlog_w14.cpp`](src/firmwareexe/sub_i_qtlog_w14.cpp) |
| 120 B | 3 `QString`s (`ICON_PATH`, `OSS_KEY_A`, `OSS_KEY_B`) | [`sub_i_oss_log_uploader_w15.cpp`](src/firmwareexe/sub_i_oss_log_uploader_w15.cpp) |
| 148 B | `ICON_PATH` + `<iostream>` + 2 Paho `std::string`s (`LIB_NAME`, `COPYRIGHT`) | [`sub_i_mqtt_mgr_w14.cpp`](src/firmwareexe/sub_i_mqtt_mgr_w14.cpp), [`sub_i_wifi_w14.cpp`](src/firmwareexe/sub_i_wifi_w14.cpp), [`sub_i_network_static_w14.cpp`](src/firmwareexe/sub_i_network_static_w14.cpp) |
| 150 / 154 B | Reordered 148-B preamble or `QString`/148-B + non-static `.bss` global pulled into `.LANCHOR0` (w/o `-fno-toplevel-reorder`) | 150 B: [`sub_i_input_camera_w15.cpp`](src/firmwareexe/sub_i_input_camera_w15.cpp), [`sub_i_machine_info_w15.cpp`](src/firmwareexe/sub_i_machine_info_w15.cpp); 154 B: [`sub_i_log_flag_w15.cpp`](src/firmwareexe/sub_i_log_flag_w15.cpp), [`sub_i_update_main_dialog_w15.cpp`](src/firmwareexe/sub_i_update_main_dialog_w15.cpp) |
| 180 / 196 B | 148 B + `struct Arg` (2 `std::string`s) / `struct ThreadArg` (10 `std::string`s) | [`sub_i_arg_w15.cpp`](src/firmwareexe/sub_i_arg_w15.cpp), [`sub_i_g_arg_w15.cpp`](src/firmwareexe/sub_i_g_arg_w15.cpp) |
| 242 B | `ICON_PATH` + `<iostream>` + 5 `Config` URL `std::string`s (`DEFAULT_PLATFORM_{APP,HEALTHX}_URL`, `TEST_PLATFORM_APP_URL`, `{DEFAULT,TEST}_BOOTSTRAP_URL`) | [`sub_i_config_w15.cpp`](src/firmwareexe/sub_i_config_w15.cpp) |
| 274 / 326 / 390 B | 148 B + 1 `ffsdk::Singleton<FanRunInfo\|CameraFacade>` (+126 B each: `m_instance`+`m_mutex`) / + `SerialObject::m_str` / + both `CameraFacade` then `FanRunInfo` | [`sub_i_print_w15.cpp`](src/firmwareexe/sub_i_print_w15.cpp), [`sub_i_settings_w15.cpp`](src/firmwareexe/sub_i_settings_w15.cpp), [`sub_i_orca_server_w15.cpp`](src/firmwareexe/sub_i_orca_server_w15.cpp), [`sub_i_network_wifi_w15.cpp`](src/firmwareexe/sub_i_network_wifi_w15.cpp) (11 TUs), [`sub_i_serial_object_w15.cpp`](src/firmwareexe/sub_i_serial_object_w15.cpp), [`sub_i_main_window_w15.cpp`](src/firmwareexe/sub_i_main_window_w15.cpp) |

**Quirks:**
- GCC ignores `weak` on `_GLOBAL__sub_I_<sym>` (always named from first non-static global).
- Pull `.bss` globals (`logFlag`, `MachineInfo::translator`, `UpdateMainDialog::instUpdateMainDialog`) into `.LANCHOR0` via a small exported reader (`_ref_logFlag()`, `_ref_translator_mi()`, `_ref_update_main_dialog()`).
- Reference `Singleton<T>` `m_instance.get()` and `&m_mutex` in exact stock order.
- Place dummy `static void _sub_i_anchor() {}` **below** static member defs / explicit instantiations (or `_anchor_1/2/3` after each instantiation, e.g. [`buzzer_deque_w15.cpp`](src/firmwareexe/buzzer_deque_w15.cpp), [`oss_sdk_req_w14.cpp`](src/firmwareexe/oss_sdk_req_w14.cpp)) to attach `// ADDRESS:` / `// SYMBOL:`:
  ```cpp
  CancelDialog *CancelDialog::instCancelDialog = 0;
  // ADDRESS: FIRMWAREEXE 0x0003928c
  // SYMBOL: _GLOBAL__sub_I__ZN12CancelDialog16instCancelDialogE
  static void _sub_i_anchor() {}
  ```

## 8. Aliyun OSS SDK split

- `-O0 -fno-exceptions -fPIC`: request/model/SDK implementation ([`oss_sdk_req_w14.cpp`](src/firmwareexe/oss_sdk_req_w14.cpp), upstream `match-lib`).
- `-O2`: compiler-generated/inlined dtors in optimized first-party TUs ([`oss_sdk_dtors_w14.cpp`](src/firmwareexe/oss_sdk_dtors_w14.cpp)).

## 9. Waves 16–19 codegen patterns

- **Wave 16:** `T(T&&) noexcept` (no user `~T()`) drops 16-B EH pads in `-O0` `new_allocator::construct`/`_Construct` and selects `__make_move_if_noexcept_iterator` ([`ffsdk_stl_w16.cpp`](src/firmwareexe/ffsdk_stl_w16.cpp), [`ffupserver_stl_w16.cpp`](src/firmwareexe/ffupserver_stl_w16.cpp)); `-fno-devirtualize-speculatively` drops 24-B `_M_destroy` check in `-O3` Paho `mqtt::disconnect_options::operator=` ([`mqttpp_w16.cpp`](src/firmwareexe/mqttpp_w16.cpp)); `#line` + EOF `_anchor_<va>()` stubs match `jsoncpp` 1.8.4 lines (`Value::Value` L412, `Reader::addComment` L383/386, `OurReader::addComment` L1347/1350; 16 matches, [`jsoncpp_w16.cpp`](src/firmwareexe/jsoncpp_w16.cpp)).
- **Wave 17:** `_ZNSs4_Rep10_M_disposeERKSaIcE.part.*`: `-O2` emits 70 B, `-O2 -fno-reorder-blocks` emits 68 B ([`str_dispose_part_w17.cpp`](src/firmwareexe/str_dispose_part_w17.cpp), 50 matches); `0x0020fdf0`/`0x00216ad4` add `--param max-grow-copy-bb-insns=0`. `-O0` `jsoncpp` `Json::Value`: `#define JSON_USE_EXCEPTION 1` + out-of-line `type()` ([`jsoncpp_w17.cpp`](src/firmwareexe/jsoncpp_w17.cpp)). Drop explicit `pad11[3]` in `QList<EXCLUDE_OBJECT>` ([`qt_templates_w17.cpp`](src/firmwareexe/qt_templates_w17.cpp)). `enum CURLcode` return on `-O0` `NetworkManager::download` ([`ffupserver_w17.cpp`](src/firmwareexe/ffupserver_w17.cpp)); `-fno-section-anchors` on `MqttManager::mqttInit` lambda ([`func_handlers_w17.cpp`](src/firmwareexe/func_handlers_w17.cpp)). Retired VAs (`0x27c18c`/`0x27c1c0`/`0x27c254`) compile EXACT, but `rebrew test` refuses to persist a verdict until they are un-retired in `binding_history`.
- **Wave 18:** `-O0 -ffunction-sections` emits `R_ARM_THM_CALL` for local static `bl` calls so RELOC normalizes them (11 remaining `Json::` → 100%, [`jsoncpp_w18.cpp`](src/firmwareexe/jsoncpp_w18.cpp)). Boost 1.58.0 (`-I../../build/stock-opt-libs/build/boost_1_58_0`): `-DMATCH_RESULTS_LINE_OFFSET=-5` aligns `-O0` `match_results.hpp` asserts while keeping `-O2` `.part.*` lines ([`boost_small_w18.cpp`](src/firmwareexe/boost_small_w18.cpp), 16 matches). `cpp-httplib 0.14.3`: add second callers to stop single-use inlining of `std::function::operator()` ([`httplib_a_w18.cpp`](src/firmwareexe/httplib_a_w18.cpp)). `-O0` `ffsdk::FileManager::entryList`: `bool isDir = S_ISDIR(st.st_mode) != 0;` avoids `ite` ([`ffsdk_o0_w18.cpp`](src/firmwareexe/ffsdk_o0_w18.cpp)).
- **Wave 19:** `--param inline-unit-growth=6` stops recursive inlining of `boost::cpp_regex_traits<char>::isctype` in `mask_horizontal` (4 matchers, [`boost_o2_w19.cpp`](src/firmwareexe/boost_o2_w19.cpp)). Nested structs w/ out-of-line dtors (`Config::Config`, 9 structs) or flattened member-initializers (`PolarClient`) align C++ EH pads ([`config_ctor_w19.cpp`](src/firmwareexe/config_ctor_w19.cpp), [`core_ctors_w19.cpp`](src/firmwareexe/core_ctors_w19.cpp)). Unrolling fixed `std::string` arrays into fields (`FlashClient::FlashClient`) drops init/dtor loops ([`flash_client_ctor_w19.cpp`](src/firmwareexe/flash_client_ctor_w19.cpp)).
