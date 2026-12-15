/* Auto-scaffolded TU skeleton from STT_FILE 'setTempDialog.cpp'
 * Total: 27 funcs (12,252 B), unmatched: 5 funcs */

// Consolidation cross-ref (2026-12-14): setTempDialog.cpp stock
// TU (STT_FILE, 27 funcs/12252B, tu-coverage 22/27 matched).
// 5 unmatched rows below have no toml rows (skeleton-only):
// _GLOBAL__sub_I TU-init, ~SetTempDialog D2, ctor C1,
// Ui_SetTempDialog::retranslateUi/setupUi. Bound fragments of
// this class live elsewhere (qt_metacall in moc_metacall.cpp,
// dtor decl-only there, singleton users in ff_batch8_settings_ui.cpp /
// print_ui.cpp); pulling them here needs toml rehome (out of
// scope). moc_setTempDialog.cpp is 6/7 matched (tu-coverage).
// Keep skeleton outside src/; do not hand-edit toml.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (first-party FUNCTION only);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.

// Meta/vtable evidence (firmwareExe .symtab, sec15 .rodata unless
// noted): _ZN13SetTempDialog16staticMetaObjectE @0x3daed0 (16B) =
// [superdata _ZN7QDialog16staticMetaObjectE @0x6a14c8 (16B sec26),
// stringdata _ZL32qt_meta_stringdata_SetTempDialog @0x3daee0 (451B),
// data _ZL26qt_meta_data_SetTempDialog @0x3db0a4 (460B); 14-word
// header [rev=6, classname=0, classinfo 0/0, methods=20 @word14,
// props/enums/ctors 0/0, flags=0, signals=1], extradata @0x3db398];
// _ZTI13SetTempDialog @0x3db280 (12B) base word+8 = _ZTI7QDialog
// @0x6a17f0 (12B sec26) -- QDialog-derived. _ZTV13SetTempDialog
// @0x3db290 (264B): words [0, _ZTI13SetTempDialog, metaObject
// 0x26b10d, qt_metacast 0x26b209, qt_metacall 0x26b235, D1/D2
// 0x117735 (416B, below), D0 0x1178dd, ...] -- D1/D0 at slots 3/4.
// The single signal is index 0 (sig_sendValue(int)); slots 1..19
// must not be emitted via QMetaObject::activate. Singleton
// _ZN13SetTempDialog17instSetTempDialogE @0x6a2054 (4B sec26 .bss
// OBJECT GLOBAL).

// ADDRESS: FIRMWAREEXE 0x000373fc
// SYMBOL: _GLOBAL__sub_I__ZN13SetTempDialog17instSetTempDialogE
// DEMANGLED: _GLOBAL__sub_I__ZN13SetTempDialog17instSetTempDialogE  (54 B)

// ADDRESS: FIRMWAREEXE 0x00117734
// SYMBOL: _ZN13SetTempDialogD2Ev
// DEMANGLED: SetTempDialog::~SetTempDialog()  (416 B)

// ADDRESS: FIRMWAREEXE 0x001178f8
// SYMBOL: _ZN13SetTempDialogC1E11SetTempTypeiP7QWidget
// DEMANGLED: SetTempDialog::SetTempDialog(SetTempType, int, QWidget*)  (1082 B)

// ADDRESS: FIRMWAREEXE 0x00117d34
// SYMBOL: _ZN16Ui_SetTempDialog13retranslateUiEP7QDialog
// DEMANGLED: Ui_SetTempDialog::retranslateUi(QDialog*)  (1404 B)

// ADDRESS: FIRMWAREEXE 0x001182b0
// SYMBOL: _ZN16Ui_SetTempDialog7setupUiEP7QDialog
// DEMANGLED: Ui_SetTempDialog::setupUi(QDialog*)  (4904 B)
