// Canonical layout: include/classes/UpdateFirmwareDialog.h (SMO
// @0x003df8d8 16B .rodata, _ZTI @0x003df9d0; singleton isShowDialog
// per _GLOBAL__sub_I below).
// STT_FILE note (this run): .symtab lists only 1 FUNC under
// STT_FILE 'updateFirmwareDialog.cpp' (_GLOBAL__sub_I @0x37e40
// 54B); bodies below are for the owning lane, not TU rows.
// Moc TU is the separate skeletons/moc_updateFirmwareDialog.cpp.
// Ui slots (setupUi @0x180b0c): ui +0x14; widget/title/cancel/ok/
// label/records/description/title_3/forceUpgrade +0x00..+0x20.
// Singletons: isShowDialog (this TU init) + instUpdateFirmware-
// Dialog @0x6a21b0 4B GLOBAL .bss (moc_updateFirmwareDialog.cpp).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound or implied
// here (first-party FUNCTION only; Ui setupUi @0x00180b0c is uic-generated first-party, not
// Qt 4.8.6 LIBRARY); toolchain archives (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a
// 5/96B untomled, libgcc.a 0) touch none of this TU's VAs. Do not hand-edit toml.
/* Auto-scaffolded TU skeleton from STT_FILE 'updateFirmwareDialog.cpp'
 * Total: 12 funcs (5,150 B), unmatched: 4 funcs */

// VA 0x00037e40 (unanchored skeleton entry; matched bodies live in
// src/firmwareexe TUs -- not a format-3 anchor, as no declaration
// follows here).
// Symbol _GLOBAL__sub_I__ZN20UpdateFirmwareDialog12isShowDialogE
// Demangled _GLOBAL__sub_I__ZN20UpdateFirmwareDialog12isShowDialogE  (54 B)

// VA 0x00180540 (unanchored skeleton entry; see header note).
// Symbol _ZN20UpdateFirmwareDialogD1Ev
// Demangled UpdateFirmwareDialog::~UpdateFirmwareDialog()  (564 B)

// VA 0x00180798 (unanchored skeleton entry; see header note).
// Symbol _ZN20UpdateFirmwareDialogC2E7QStringS0_S0_S0_P7QWidget
// Demangled UpdateFirmwareDialog::UpdateFirmwareDialog(QString, QString, QString, QString, QWidget*)  (884 B)

// VA 0x00180b0c (unanchored skeleton entry; see header note).
// Symbol _ZN23Ui_UpdateFirmwareDialog7setupUiEP7QDialog
// Demangled Ui_UpdateFirmwareDialog::setupUi(QDialog*)  (3508 B)
