// Canonical layout: include/classes/MachineInfo.h (SMO @0x003e1c28
// 16B .rodata, _ZTI @0x003e2ae0; Ui_MachineInfo::setupUi @0x001a2f70,
// retranslateUi @0x001a2778, ctor @0x0019fde0). QDialog head 0x14:
// ui +0x14, m_serial +0x18, m_backTimer +0x1c, sizeof 0x20 (see
// header tail). Memberful spellings live in
// ff_batch11_moreinfo.cpp/machine_info.cpp twins.
// STT_FILE note (this run): firmwareExe .symtab lists only 2
// FUNCs under STT_FILE 'machineInfo.cpp' (_GLOBAL__sub_I
// @0x38528 150B + _M_dispose.part.0 @0x19b548 70B); the
// MachineInfo::/Ui_ bodies below are listed for the owning lane,
// not as this TU's unmatched rows. Do not rebind without toml.
// Consolidation re-verified 2026-12-15 (toml scan): 27 of 30
// entries unbound; deleteLogFile @0x19ca58 / on_btnFilament @0x19e93c
// / on_btnSale @0x19edcc carry nameless SIZE_MISMATCH toml rows
// (near-miss lane owns fixing, not this skeleton); no stale
// matched entry to drop. Thin wrappers bound in machine_info.cpp
// and heavier bodies in ff_batch11_moreinfo.cpp stay separate
// (different cflags; merge needs toml-owner rehome).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): MachineInfo::/Ui_ bodies below are
// first-party FUNCTION (Ui setupUi WEAK @0x001a2f70 / retranslateUi WEAK @0x001a2778 are
// uic-generated first-party, not Qt 4.8.6 LIBRARY), never LIBRARY. The interleaved
// std::string _Rep _M_dispose clone @0x0019b548 (70B LOCAL .part.0) is a libstdc++ (GCC 4.9.4)
// LIBRARY candidate (sibling .part.2/.3 @0x33054/@0x33184 already LIBRARY RELOC via libstdc++.a;
// @0x325a0 clone is LIBRARY but mis-noted 'Qt 4.8.6' in toml -- note fix needs toml-owner
// match-lib --apply rewrite, NOT hand-edit). Do not anchor _M_dispose here as FUNCTION.
// Toolchain archives (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B untomled,
// libgcc.a 0) touch no MachineInfo VA; do not hand-edit toml.
/* Auto-scaffolded TU skeleton from STT_FILE 'machineInfo.cpp'
 * Total: 100 funcs (41,722 B), unmatched: 30 funcs */

// VA 0x00038528 (unanchored skeleton entry; matched bodies live in
// src/firmwareexe TUs -- not a format-3 anchor, as no declaration
// follows here).
// Symbol _GLOBAL__sub_I__ZN11MachineInfo10translatorE
// Demangled _GLOBAL__sub_I__ZN11MachineInfo10translatorE  (150 B)

// VA 0x0019b548 (unanchored skeleton entry; see header note).
// Symbol _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// Demangled std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// VA 0x0019b590 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo10initWidgetEv
// Demangled MachineInfo::initWidget()  (2528 B)

// VA 0x0019bf70 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo17updatePrinterNameEv
// Demangled MachineInfo::updatePrinterName()  (452 B)

// VA 0x0019c644 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo20on_btnUpdate_clickedEv
// Demangled MachineInfo::on_btnUpdate_clicked()  (448 B)

// VA 0x0019ca58 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo13deleteLogFileE7QString
// Demangled MachineInfo::deleteLogFile(QString)  (296 B)

// VA 0x0019cb90 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo15slot_copyFailedEv
// Demangled MachineInfo::slot_copyFailed()  (292 B)

// VA 0x0019ccb4 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo19slot_copySuccessfulEv
// Demangled MachineInfo::slot_copySuccessful()  (292 B)

// VA 0x0019cdd8 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo17slot_uploadFailedEv
// Demangled MachineInfo::slot_uploadFailed()  (292 B)

// VA 0x0019cefc (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo21slot_uploadSuccessfulEv
// Demangled MachineInfo::slot_uploadSuccessful()  (292 B)

// VA 0x0019d1c0 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo18on_btnName_clickedEv
// Demangled MachineInfo::on_btnName_clicked()  (406 B)

// VA 0x0019d7e4 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo20on_btnWeight_clickedEv
// Demangled MachineInfo::on_btnWeight_clicked()  (352 B)

// VA 0x0019db8c (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo19on_btnReset_clickedEv
// Demangled MachineInfo::on_btnReset_clicked()  (3500 B)

// VA 0x0019e93c (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo22on_btnFilament_clickedEv
// Demangled MachineInfo::on_btnFilament_clicked()  (290 B)

// VA 0x0019edcc (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo18on_btnSale_clickedEv
// Demangled MachineInfo::on_btnSale_clicked()  (254 B)

// VA 0x0019f7c8 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo19on_btnLocal_clickedEv
// Demangled MachineInfo::on_btnLocal_clicked()  (406 B)

// VA 0x0019fb60 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo18chooseExtruderInfoE7QString
// Demangled MachineInfo::chooseExtruderInfo(QString)  (232 B)

// VA 0x0019fde0 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfoC1EP7QWidget
// Demangled MachineInfo::MachineInfo(QWidget*)  (800 B)

// VA 0x001a0100 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo20on_btnUpload_clickedEv
// Demangled MachineInfo::on_btnUpload_clicked()  (1100 B)

// VA 0x001a054c (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo16getMediaLogCountEv
// Demangled MachineInfo::getMediaLogCount()  (1044 B)

// VA 0x001a0960 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo14chooseLanguageE13Language_Type
// Demangled MachineInfo::chooseLanguage(Language_Type)  (1454 B)

// VA 0x001a0f10 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfoD2Ev
// Demangled MachineInfo::~MachineInfo()  (384 B)

// VA 0x001a10b4 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo12receiveLocalE7QString
// Demangled MachineInfo::receiveLocal(QString)  (648 B)

// VA 0x001a133c (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo11receiveDataE7QString
// Demangled MachineInfo::receiveData(QString)  (620 B)

// VA 0x001a15a8 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo18on_btnLogs_clickedEv
// Demangled MachineInfo::on_btnLogs_clicked()  (1130 B)

// VA 0x001a1a14 (unanchored skeleton entry; see header note).
// Symbol _ZN11MachineInfo16pingCheckNetworkESs
// Demangled MachineInfo::pingCheckNetwork(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (1112 B)

// VA 0x001a1e6c (unanchored skeleton entry; see header note).
// Symbol _Z21pthreadUploadLogfilesPv
// Demangled pthreadUploadLogfiles(void*)  (1300 B)

// VA 0x001a2380 (unanchored skeleton entry; see header note).
// Symbol _Z19pthreadCopyLogfilesPv
// Demangled pthreadCopyLogfiles(void*)  (1014 B)

// VA 0x001a2778 (unanchored skeleton entry; see header note).
// Symbol _ZN14Ui_MachineInfo13retranslateUiEP7QDialog
// Demangled Ui_MachineInfo::retranslateUi(QDialog*)  (2040 B)

// VA 0x001a2f70 (unanchored skeleton entry; see header note).
// Symbol _ZN14Ui_MachineInfo7setupUiEP7QDialog
// Demangled Ui_MachineInfo::setupUi(QDialog*)  (10382 B)
