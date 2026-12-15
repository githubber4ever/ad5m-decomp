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
/* Auto-scaffolded TU skeleton from STT_FILE 'machineInfo.cpp'
 * Total: 100 funcs (41,722 B), unmatched: 30 funcs */

// ADDRESS: FIRMWAREEXE 0x00038528
// SYMBOL: _GLOBAL__sub_I__ZN11MachineInfo10translatorE
// DEMANGLED: _GLOBAL__sub_I__ZN11MachineInfo10translatorE  (150 B)

// ADDRESS: FIRMWAREEXE 0x0019b548
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// ADDRESS: FIRMWAREEXE 0x0019b590
// SYMBOL: _ZN11MachineInfo10initWidgetEv
// DEMANGLED: MachineInfo::initWidget()  (2528 B)

// ADDRESS: FIRMWAREEXE 0x0019bf70
// SYMBOL: _ZN11MachineInfo17updatePrinterNameEv
// DEMANGLED: MachineInfo::updatePrinterName()  (452 B)

// ADDRESS: FIRMWAREEXE 0x0019c644
// SYMBOL: _ZN11MachineInfo20on_btnUpdate_clickedEv
// DEMANGLED: MachineInfo::on_btnUpdate_clicked()  (448 B)

// ADDRESS: FIRMWAREEXE 0x0019ca58
// SYMBOL: _ZN11MachineInfo13deleteLogFileE7QString
// DEMANGLED: MachineInfo::deleteLogFile(QString)  (296 B)

// ADDRESS: FIRMWAREEXE 0x0019cb90
// SYMBOL: _ZN11MachineInfo15slot_copyFailedEv
// DEMANGLED: MachineInfo::slot_copyFailed()  (292 B)

// ADDRESS: FIRMWAREEXE 0x0019ccb4
// SYMBOL: _ZN11MachineInfo19slot_copySuccessfulEv
// DEMANGLED: MachineInfo::slot_copySuccessful()  (292 B)

// ADDRESS: FIRMWAREEXE 0x0019cdd8
// SYMBOL: _ZN11MachineInfo17slot_uploadFailedEv
// DEMANGLED: MachineInfo::slot_uploadFailed()  (292 B)

// ADDRESS: FIRMWAREEXE 0x0019cefc
// SYMBOL: _ZN11MachineInfo21slot_uploadSuccessfulEv
// DEMANGLED: MachineInfo::slot_uploadSuccessful()  (292 B)

// ADDRESS: FIRMWAREEXE 0x0019d1c0
// SYMBOL: _ZN11MachineInfo18on_btnName_clickedEv
// DEMANGLED: MachineInfo::on_btnName_clicked()  (406 B)

// ADDRESS: FIRMWAREEXE 0x0019d7e4
// SYMBOL: _ZN11MachineInfo20on_btnWeight_clickedEv
// DEMANGLED: MachineInfo::on_btnWeight_clicked()  (352 B)

// ADDRESS: FIRMWAREEXE 0x0019db8c
// SYMBOL: _ZN11MachineInfo19on_btnReset_clickedEv
// DEMANGLED: MachineInfo::on_btnReset_clicked()  (3500 B)

// ADDRESS: FIRMWAREEXE 0x0019e93c
// SYMBOL: _ZN11MachineInfo22on_btnFilament_clickedEv
// DEMANGLED: MachineInfo::on_btnFilament_clicked()  (290 B)

// ADDRESS: FIRMWAREEXE 0x0019edcc
// SYMBOL: _ZN11MachineInfo18on_btnSale_clickedEv
// DEMANGLED: MachineInfo::on_btnSale_clicked()  (254 B)

// ADDRESS: FIRMWAREEXE 0x0019f7c8
// SYMBOL: _ZN11MachineInfo19on_btnLocal_clickedEv
// DEMANGLED: MachineInfo::on_btnLocal_clicked()  (406 B)

// ADDRESS: FIRMWAREEXE 0x0019fb60
// SYMBOL: _ZN11MachineInfo18chooseExtruderInfoE7QString
// DEMANGLED: MachineInfo::chooseExtruderInfo(QString)  (232 B)

// ADDRESS: FIRMWAREEXE 0x0019fde0
// SYMBOL: _ZN11MachineInfoC1EP7QWidget
// DEMANGLED: MachineInfo::MachineInfo(QWidget*)  (800 B)

// ADDRESS: FIRMWAREEXE 0x001a0100
// SYMBOL: _ZN11MachineInfo20on_btnUpload_clickedEv
// DEMANGLED: MachineInfo::on_btnUpload_clicked()  (1100 B)

// ADDRESS: FIRMWAREEXE 0x001a054c
// SYMBOL: _ZN11MachineInfo16getMediaLogCountEv
// DEMANGLED: MachineInfo::getMediaLogCount()  (1044 B)

// ADDRESS: FIRMWAREEXE 0x001a0960
// SYMBOL: _ZN11MachineInfo14chooseLanguageE13Language_Type
// DEMANGLED: MachineInfo::chooseLanguage(Language_Type)  (1454 B)

// ADDRESS: FIRMWAREEXE 0x001a0f10
// SYMBOL: _ZN11MachineInfoD2Ev
// DEMANGLED: MachineInfo::~MachineInfo()  (384 B)

// ADDRESS: FIRMWAREEXE 0x001a10b4
// SYMBOL: _ZN11MachineInfo12receiveLocalE7QString
// DEMANGLED: MachineInfo::receiveLocal(QString)  (648 B)

// ADDRESS: FIRMWAREEXE 0x001a133c
// SYMBOL: _ZN11MachineInfo11receiveDataE7QString
// DEMANGLED: MachineInfo::receiveData(QString)  (620 B)

// ADDRESS: FIRMWAREEXE 0x001a15a8
// SYMBOL: _ZN11MachineInfo18on_btnLogs_clickedEv
// DEMANGLED: MachineInfo::on_btnLogs_clicked()  (1130 B)

// ADDRESS: FIRMWAREEXE 0x001a1a14
// SYMBOL: _ZN11MachineInfo16pingCheckNetworkESs
// DEMANGLED: MachineInfo::pingCheckNetwork(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (1112 B)

// ADDRESS: FIRMWAREEXE 0x001a1e6c
// SYMBOL: _Z21pthreadUploadLogfilesPv
// DEMANGLED: pthreadUploadLogfiles(void*)  (1300 B)

// ADDRESS: FIRMWAREEXE 0x001a2380
// SYMBOL: _Z19pthreadCopyLogfilesPv
// DEMANGLED: pthreadCopyLogfiles(void*)  (1014 B)

// ADDRESS: FIRMWAREEXE 0x001a2778
// SYMBOL: _ZN14Ui_MachineInfo13retranslateUiEP7QDialog
// DEMANGLED: Ui_MachineInfo::retranslateUi(QDialog*)  (2040 B)

// ADDRESS: FIRMWAREEXE 0x001a2f70
// SYMBOL: _ZN14Ui_MachineInfo7setupUiEP7QDialog
// DEMANGLED: Ui_MachineInfo::setupUi(QDialog*)  (10382 B)
