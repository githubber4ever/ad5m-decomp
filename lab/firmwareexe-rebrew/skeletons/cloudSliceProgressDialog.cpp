
// Canonical layout (ff_batch11_dialogs.cpp / include/classes/
// CloudSliceProgressDialog.h): ui +0x14, m_closed +0x18; ctor
// @0x264c28, setupUi @0x264f48, D1 @0x264a5c (skeleton below).
// .symtab evidence (no code in this skeleton): singleton
// _ZN24CloudSliceProgressDialog28instCloudSliceProgressDialogE @0x6a25bc
// 4B OBJECT GLOBAL sec26 (.bss) = CloudSliceProgressDialog* (zero-init).
// _ZTV24CloudSliceProgressDialog @0x3e7ee0 264B: 57 primary slots +
// QPaintDevice secondary group (offset -8, header 0xfffffff8, D1/D0
// thunks @0x264c05/@0x264c21, QWidget thunks @0x2e6e4/@0x2ebb8/@0x303e8).

/* Auto-scaffolded TU skeleton from STT_FILE 'cloudSliceProgressDialog.cpp'
 * Total: 10 funcs (3,164 B), unmatched: 4 funcs
 * LIBRARY re-audit 2026-12-15 (lane 28): libstdc++.a 5/170B,
 * libgcc.a 0, libc_nonshared.a 5/96B (untomled) -- none at the
 * 4 VAs below; D0 @0x264c0c stays FUNCTION in ff_batch7_dtors.cpp.
 * Attribution (2026-12-14, re-verified 2026-12-15): no library rows here. All 4 are
 * first-party, not library: _GLOBAL__sub_I @0x394f8 (148B
 * singleton-init, nm), D1 @0x264a5c (424B), ctor C2 @0x264c28 (768B;
 * D0 @0x264c0c is the ff_batch7_dtors.cpp FUNCTION anchor), and
 * Ui::setupUi @0x264f48 (1322B WEAK, moc-generated first-party, nm).
 * Qt 4.8.6 weak/template helpers emitted by includers are LIBRARY
 * candidates for match-lib only; do not anchor them here. */

// ADDRESS: 0x000394f8
// SYMBOL: _GLOBAL__sub_I__ZN24CloudSliceProgressDialog28instCloudSliceProgressDialogE
// DEMANGLED: _GLOBAL__sub_I__ZN24CloudSliceProgressDialog28instCloudSliceProgressDialogE  (148 B)

// ADDRESS: 0x00264a5c
// SYMBOL: _ZN24CloudSliceProgressDialogD1Ev
// DEMANGLED: CloudSliceProgressDialog::~CloudSliceProgressDialog()  (424 B)

// ADDRESS: 0x00264c28
// SYMBOL: _ZN24CloudSliceProgressDialogC2EP7QWidget
// DEMANGLED: CloudSliceProgressDialog::CloudSliceProgressDialog(QWidget*)  (768 B)

// ADDRESS: 0x00264f48
// SYMBOL: _ZN27Ui_CloudSliceProgressDialog7setupUiEP7QDialog
// DEMANGLED: Ui_CloudSliceProgressDialog::setupUi(QDialog*)  (1322 B)
