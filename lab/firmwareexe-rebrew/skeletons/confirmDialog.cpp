/* Auto-scaffolded TU skeleton from STT_FILE 'confirmDialog.cpp'
 * Total: 9 funcs (4,616 B), unmatched: 5 funcs
 *
 * TU boundary (consolidation review): stock confirmDialog.cpp is
 * 4/9 matched (4,554/4,616B, tu-coverage.txt). Bound siblings stay
 * where bound (no VA moved; rehome needs a toml rebind +
 * destination edit out of scope): ~ConfirmDialog in
 * ff_batch7_dtors.cpp, on_close_clicked in ff_batch7_ui2.cpp,
 * qt_static_metacall in ff_batch7_moc.cpp, sigClose in
 * moc_ui_signals.cpp, qt_metacast @0x00269978 in
 * moc_metacast.cpp. Unmatched below (setLabelText @0x000d0294,
 * ctor @0x000d06ac, Ui_ConfirmDialog::setupUi @0x000d0bd4 +
 * _GLOBAL__sub_I @0x000362e0) are this TU's -O2 Qt bodies;
 * consolidate only via rehome.
 *
 * LIBRARY re-audit 2026-12-15: D1 @0x000d04e8 has no toml row
 * (staged unanchored in ff_batch9_moc12.cpp; do not anchor here);
 * Qt 4.8.6 is DT_NEEDED, staged headers emit no LIBRARY rows for
 * this TU. Archive probes hit only already-bound rows. */

// ADDRESS: FIRMWAREEXE 0x000362e0
// SYMBOL: _GLOBAL__sub_I__ZN13ConfirmDialog17instConfirmDialogE
// DEMANGLED: _GLOBAL__sub_I__ZN13ConfirmDialog17instConfirmDialogE  (54 B)

// ADDRESS: FIRMWAREEXE 0x000d0294
// SYMBOL: _ZN13ConfirmDialog12setLabelTextE9Icon_Type7QString
// DEMANGLED: ConfirmDialog::setLabelText(Icon_Type, QString)  (566 B)

// ADDRESS: FIRMWAREEXE 0x000d04e8
// SYMBOL: _ZN13ConfirmDialogD1Ev
// DEMANGLED: ConfirmDialog::~ConfirmDialog()  (416 B; nm -S .symtab D1/D2 @0x000d04e8 size 0x1a0, D0 @0x000d0690 -- VA even, Thumb LSB in value only)

// ADDRESS: FIRMWAREEXE 0x000d06ac
// SYMBOL: _ZN13ConfirmDialogC1E9Icon_Type7QStringS1_P7QWidget
// DEMANGLED: ConfirmDialog::ConfirmDialog(Icon_Type, QString, QString, QWidget*)  (1320 B)

// ADDRESS: FIRMWAREEXE 0x000d0bd4
// SYMBOL: _ZN16Ui_ConfirmDialog7setupUiEP7QDialog
// DEMANGLED: Ui_ConfirmDialog::setupUi(QDialog*)  (2198 B)
