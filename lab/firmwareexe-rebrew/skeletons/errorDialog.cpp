// .symtab evidence (no code in this skeleton): singleton
// _ZN11ErrorDialog15instErrorDialogE @0x6a24d0 4B OBJECT GLOBAL
// sec26 (.bss) = ErrorDialog* (zero-init).
// Layout note: canonical include/classes/ErrorDialog.h carries
// Ui::ErrorDialog* ui +0x14 (ctor @0x2368ac new 20B Ui, str
// [this,#20]; setLabelText @0x23650c [ui,#16/#12]), mirroring the
// CancelDialog layout in include/classes/CancelDialog.h.
// _ZTV11ErrorDialog @0x3e63b0 264B, _ZTI11ErrorDialog @0x3e63a0 12B
// .rodata; staticMetaObject @0x3e62f0 16B .rodata;
// qt_meta_stringdata_ErrorDialog @0x3e6300 44B,
// qt_meta_data_ErrorDialog @0x3e632c 100B (rev6, methodCount 2 =
// 1 signal sigClose + 1 slot on_close_clicked); ExtraData
// @0x3e64b8 8B OBJECT GLOBAL .rodata.

/* Auto-scaffolded TU skeleton from STT_FILE 'errorDialog.cpp'
 * Total: 9 funcs (4,386 B), unmatched: 5 funcs
 * Consolidation audit (tu-coverage: errorDialog.cpp 4/9 matched;
 * moc_errorDialog.cpp 5/6): rows stay in this skeleton -- no hand
 * body to move in this lane, and bound siblings must not merge
 * across TUs: setLabelText/~ErrorDialog/ctor/Ui setupUi are
 * unmatched first-party bodies (firmwareexe-firstparty-matching
 * owns them); already-bound ErrorDialog bodies live in their own
 * TUs (on_close_clicked @0x2366d4 in ff_batch7_ui2.cpp, sigClose
 * emitter @0x271810 in moc_ui_signals.cpp, qt_metacast @0x271820
 * in moc_metacast.cpp, qt_static_metacall @0x2717f0 in
 * ff_batch7_moc.cpp; only D0 @0x236890 is bound in
 * ff_batch7_dtors.cpp -- D1/D2 @0x2366e8 (416B) have no toml row;
 * real D1 candidate staged unanchored in ff_batch11_kb_temp.cpp)
 * and rebinding needs
 * `rebrew source rehome` by the toml owner. Class TU stays
 * separate from moc_errorDialog.cpp; do not merge with -O0
 * ffsdk or -fPIC library TUs. */

// ADDRESS: FIRMWAREEXE 0x00038f00
// SYMBOL: _GLOBAL__sub_I__ZN11ErrorDialog15instErrorDialogE
// DEMANGLED: _GLOBAL__sub_I__ZN11ErrorDialog15instErrorDialogE  (54 B)

// ADDRESS: FIRMWAREEXE 0x0023650c
// SYMBOL: _ZN11ErrorDialog12setLabelTextE9Icon_Type7QString
// DEMANGLED: ErrorDialog::setLabelText(Icon_Type, QString)  (456 B)

// ADDRESS: FIRMWAREEXE 0x002366e8
// SYMBOL: _ZN11ErrorDialogD1Ev
// DEMANGLED: ErrorDialog::~ErrorDialog()  (416 B)

// ADDRESS: FIRMWAREEXE 0x002368ac
// SYMBOL: _ZN11ErrorDialogC1E9Icon_Type7QStringS1_P7QWidget
// DEMANGLED: ErrorDialog::ErrorDialog(Icon_Type, QString, QString, QWidget*)  (1202 B)

// ADDRESS: FIRMWAREEXE 0x00236d60
// SYMBOL: _ZN14Ui_ErrorDialog7setupUiEP7QDialog
// DEMANGLED: Ui_ErrorDialog::setupUi(QDialog*)  (2206 B)
