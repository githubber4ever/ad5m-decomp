/* Auto-scaffolded TU skeleton from STT_FILE 'progressdialog.cpp'
 * Total: 12 funcs (3,346 B), unmatched: 5 funcs
 * Consolidation (lane-17, re-verified 2026-12-14): setMax @0xd2ab4
 * body lives in ff_batch10_utils.cpp Qt-gated section (RELOC
 * 428B/31 relocs, rebrew 6.154.0) but its toml row has no
 * file=/kind=/symbol= bind (size/cflags/status only -- cflags
 * -O2 -std=gnu++11 -ffunction-sections -IQt include, unlike the
 * siblings below), so `source rehome 0xd2ab4=...` refuses
 * "no function row" and a `source register` rebind (dry-run:
 * 11 functions in ff_batch10_utils.cpp) writes
 * rebrew-functions.toml, outside this lane's writable scope.
 * D1 @0xd2c60 / ctor @0xd2e60 / Ui_ProgressDialog::setupUi @0xd3128
 * have no toml row and no src/ body yet -- first-party-matching
 * lane owns bodies, no TU move available. Bound siblings verified
 * in toml (all -O2, no -std/-ffunction-sections pin on the
 * file-bound rows): setButtonText @0xd2a4c / setLabelText @0xd2a54 /
 * on_ok_clicked @0xd2ab0 file-bound in ff_batch7_ui.cpp; setValue
 * @0xd2a5c RELOC row there with no file= bind (anchor-discovered);
 * D0 @0xd2e44 in ff_batch7_dtors.cpp. Separate moc_progressdialog.cpp TU (4/4
 * matched, 112B): qt_static_metacall @0x269b20 / qt_metacall
 * @0x269b58 (ff_batch7_moc.cpp), qt_metacast @0x269b2c
 * (moc_metacast.cpp), metaObject @0x269b0c (moc_meta_object.cpp) --
 * keep moc_* split, do not merge into progressdialog.cpp.
 * _GLOBAL__sub_I below is static-init glue.
 * Layout (include/classes/ProgressDialog.h, ff_batch7_ui.cpp):
 * ui +0x14 (Ui::ProgressDialog widget/progressBar/label/ok at
 * +0/+4/+8/+12), m_max +0x18 (setValue).
 * Re-verified lane-17 2026-12-15: ff_batch7_ui.cpp anchors
 * setButtonText/setLabelText/setValue/on_ok_clicked; D0 in
 * ff_batch7_dtors.cpp; moc siblings toml-bound as described.
 * `source register ff_batch10_utils.cpp --dry-run` = 11 fns
 * (toml write, out of scope). No move taken. */

// ADDRESS: FIRMWAREEXE 0x000363e4
// SYMBOL: _GLOBAL__sub_I__ZN14ProgressDialog18instProgressDialogE
// DEMANGLED: _GLOBAL__sub_I__ZN14ProgressDialog18instProgressDialogE  (54 B)

// ADDRESS: FIRMWAREEXE 0x000d2ab4
// SYMBOL: _ZN14ProgressDialog6setMaxEi
// DEMANGLED: ProgressDialog::setMax(int)  (428 B)

// ADDRESS: FIRMWAREEXE 0x000d2c60
// SYMBOL: _ZN14ProgressDialogD1Ev
// DEMANGLED: ProgressDialog::~ProgressDialog()  (476 B)

// ADDRESS: FIRMWAREEXE 0x000d2e60
// SYMBOL: _ZN14ProgressDialogC1E7QStringP7QWidget
// DEMANGLED: ProgressDialog::ProgressDialog(QString, QWidget*)  (712 B)

// ADDRESS: FIRMWAREEXE 0x000d3128
// SYMBOL: _ZN17Ui_ProgressDialog7setupUiEP7QDialog
// DEMANGLED: Ui_ProgressDialog::setupUi(QDialog*)  (1540 B)
