/* Auto-scaffolded TU skeleton from STT_FILE 'showFileList.cpp'
 * Total: 91 funcs (56,454 B), unmatched: 58 funcs */
// Canonical: include/classes/ShowFileList.h. VA list below is
// the unmatched remainder of this original TU; matched
// decls/bodies live in src/firmwareexe TUs (see
// rebrew-functions.toml). Do not implement here without
// toml rebind (rehome truncates C++ names).
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): STT_FILE
// showFileList.cpp (91 funcs, 33 matched per tu-coverage.txt);
// matched ShowFileList bodies live in src/firmwareexe class/batch
// TUs under per-row flags, signal emitters in moc_ui_signals.cpp
// (-O2), metacall halves in ff_batch9_moc*/moc_*.cpp. Folding the
// 58 unmatched VAs below into a clean showfilelist.cpp TU needs
// decompiling them (firmwareexe-firstparty-matching) plus
// rehome-per-VA writes to rebrew-functions.toml, both outside
// this skeleton's scope. No body/anchor moved; LIBRARY clones
// below stay unbound until match-lib --apply (toml outside scope).
#include "classes/ShowFileList.h"



// ADDRESS: FIRMWAREEXE 0x00035b8c
// SYMBOL: _GLOBAL__sub_I__Z20CopyProgressCBResultii
// DEMANGLED: _GLOBAL__sub_I__Z20CopyProgressCBResultii  (148 B)

// LIBRARY (libstdc++ GCC 4.9.4): _M_dispose clone, not ShowFileList
// first-party. No toml row at this VA yet (bound clones are
// .part.2/.part.3 @0x33054/0x33184); recording needs match-lib
// --apply on the toml, outside this skeleton's writable scope.
// ADDRESS: FIRMWAREEXE 0x00067808
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// LIBRARY (Qt 4.8.6): QList<QString>::free clone, not ShowFileList
// first-party. No toml row at this VA yet; recording needs
// match-lib --apply on the toml, outside this skeleton's scope.
// ADDRESS: FIRMWAREEXE 0x00067850
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.26
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.26]  (70 B)

// LIBRARY (Qt 4.8.6): QList<QPair<QString,QString>>::free clone,
// not ShowFileList first-party. No toml row at this VA yet;
// recording needs match-lib --apply on the toml (out of scope here).
// ADDRESS: FIRMWAREEXE 0x00067898
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE4freeEPN9QListData4DataE.isra.29
// DEMANGLED: QList<QPair<QString, QString> >::free(QListData::Data*) [clone .isra.29]  (108 B)

// ADDRESS: FIRMWAREEXE 0x00067acc
// SYMBOL: _ZN12ShowFileList18showFileBusyDialogEv
// DEMANGLED: ShowFileList::showFileBusyDialog()  (280 B)

// ADDRESS: FIRMWAREEXE 0x00067bec
// SYMBOL: _ZN12ShowFileList16DatetimeToStringEl
// DEMANGLED: ShowFileList::DatetimeToString(long)  (244 B)

// ADDRESS: FIRMWAREEXE 0x00067d78
// SYMBOL: _ZN12ShowFileList19oneButtonDialogShowE7QStringS0_
// DEMANGLED: ShowFileList::oneButtonDialogShow(QString, QString)  (240 B)

// ADDRESS: FIRMWAREEXE 0x00067e68
// SYMBOL: _ZN12ShowFileList19on_listTime_pressedEv
// DEMANGLED: ShowFileList::on_listTime_pressed()  (440 B)

// ADDRESS: FIRMWAREEXE 0x00068024
// SYMBOL: _ZN12ShowFileList20on_listChara_pressedEv
// DEMANGLED: ShowFileList::on_listChara_pressed()  (444 B)

// ADDRESS: FIRMWAREEXE 0x000681e4
// SYMBOL: _ZN12ShowFileList17on_select_clickedEv
// DEMANGLED: ShowFileList::on_select_clicked()  (246 B)

// ADDRESS: FIRMWAREEXE 0x000682dc
// SYMBOL: _ZN12ShowFileList13slot_copyFailEv
// DEMANGLED: ShowFileList::slot_copyFail()  (324 B)

// ADDRESS: FIRMWAREEXE 0x00068508
// SYMBOL: _ZN12ShowFileList23on_selectAllBtn_clickedEv
// DEMANGLED: ShowFileList::on_selectAllBtn_clicked()  (382 B)

// ADDRESS: FIRMWAREEXE 0x00068694
// SYMBOL: _ZN12ShowFileListD1Ev
// DEMANGLED: ShowFileList::~ShowFileList()  (1104 B)

// ADDRESS: FIRMWAREEXE 0x00068b08
// SYMBOL: _ZN12ShowFileList10initRecordEv
// DEMANGLED: ShowFileList::initRecord()  (268 B)

// ADDRESS: FIRMWAREEXE 0x00068c14
// SYMBOL: _ZN12ShowFileList14slot_usbRemoveEv
// DEMANGLED: ShowFileList::slot_usbRemove()  (296 B)

// ADDRESS: FIRMWAREEXE 0x00068d3c
// SYMBOL: _ZN12ShowFileList22startPthreadUncompressEv
// DEMANGLED: ShowFileList::startPthreadUncompress()  (740 B)

// ADDRESS: FIRMWAREEXE 0x00069020
// SYMBOL: _ZN12ShowFileList13endUncompressEv
// DEMANGLED: ShowFileList::endUncompress()  (264 B)

// ADDRESS: FIRMWAREEXE 0x00069128
// SYMBOL: _ZN12ShowFileList17buildCopyTaskListEv
// DEMANGLED: ShowFileList::buildCopyTaskList()  (2392 B)

// ADDRESS: FIRMWAREEXE 0x00069a80
// SYMBOL: _ZN12ShowFileList18on_copyBtn_clickedEv
// DEMANGLED: ShowFileList::on_copyBtn_clicked()  (2172 B)

// ADDRESS: FIRMWAREEXE 0x0006a374
// SYMBOL: _ZN12ShowFileList13preBuildPrintE7QStringbi
// DEMANGLED: ShowFileList::preBuildPrint(QString, bool, int)  (302 B)

// ADDRESS: FIRMWAREEXE 0x0006a6fc
// SYMBOL: _ZN12ShowFileList19slot_copySuccessfulEv
// DEMANGLED: ShowFileList::slot_copySuccessful()  (896 B)

// ADDRESS: FIRMWAREEXE 0x0006aa7c
// SYMBOL: _ZN12ShowFileList11copyProcessEii
// DEMANGLED: ShowFileList::copyProcess(int, int)  (492 B)

// ADDRESS: FIRMWAREEXE 0x0006ac7c
// SYMBOL: _ZN12ShowFileList16removeSelectItemERK7QString
// DEMANGLED: ShowFileList::removeSelectItem(QString const&)  (1922 B)

// ADDRESS: FIRMWAREEXE 0x0006b400
// SYMBOL: _ZN12ShowFileList15startUncompressEv
// DEMANGLED: ShowFileList::startUncompress()  (2426 B)

// ADDRESS: FIRMWAREEXE 0x0006bd7c
// SYMBOL: _Z17pthreadUncompressPv
// DEMANGLED: pthreadUncompress(void*)  (272 B)

// ADDRESS: FIRMWAREEXE 0x0006be8c
// SYMBOL: _ZN12ShowFileList19showFileMsgToWidgetEv
// DEMANGLED: ShowFileList::showFileMsgToWidget()  (3246 B)

// ADDRESS: FIRMWAREEXE 0x0006cb3c
// SYMBOL: _ZN12ShowFileList17prepareShowWidgetEv
// DEMANGLED: ShowFileList::prepareShowWidget()  (1010 B)

// ADDRESS: FIRMWAREEXE 0x0006cf30
// SYMBOL: _ZN12ShowFileList15getDiskFileListE7QString
// DEMANGLED: ShowFileList::getDiskFileList(QString)  (3876 B)

// ADDRESS: FIRMWAREEXE 0x0006de54
// SYMBOL: _ZN12ShowFileList18initSearchFileListEv
// DEMANGLED: ShowFileList::initSearchFileList()  (800 B)

// ADDRESS: FIRMWAREEXE 0x0006e24c
// SYMBOL: _ZN12ShowFileListC1E18ShowFilesFromWhereP7QWidget
// DEMANGLED: ShowFileList::ShowFileList(ShowFilesFromWhere, QWidget*)  (1098 B)

// ADDRESS: FIRMWAREEXE 0x0006e6c4
// SYMBOL: _ZN12ShowFileList17initUsbFileWidgetEv
// DEMANGLED: ShowFileList::initUsbFileWidget()  (268 B)

// ADDRESS: FIRMWAREEXE 0x0006e804
// SYMBOL: _ZN12ShowFileList10initReviewE18ShowFilesFromWhere
// DEMANGLED: ShowFileList::initReview(ShowFilesFromWhere)  (392 B)

// ADDRESS: FIRMWAREEXE 0x0006e98c
// SYMBOL: _ZN12ShowFileList9resetViewEv
// DEMANGLED: ShowFileList::resetView()  (444 B)

// ADDRESS: FIRMWAREEXE 0x0006eb48
// SYMBOL: _ZN12ShowFileList22slot_click_btn_clickedEv
// DEMANGLED: ShowFileList::slot_click_btn_clicked()  (1326 B)

// ADDRESS: FIRMWAREEXE 0x0006f078
// SYMBOL: _ZN12ShowFileList15on_back_clickedEv
// DEMANGLED: ShowFileList::on_back_clicked()  (1036 B)

// ADDRESS: FIRMWAREEXE 0x0006f484
// SYMBOL: _ZN12ShowFileList18refreshAfterDeleteEv
// DEMANGLED: ShowFileList::refreshAfterDelete()  (394 B)

// ADDRESS: FIRMWAREEXE 0x0006f610
// SYMBOL: _ZN12ShowFileList20on_deleteBtn_clickedEv
// DEMANGLED: ShowFileList::on_deleteBtn_clicked()  (1476 B)

// ADDRESS: FIRMWAREEXE 0x0006fe74
// SYMBOL: _ZN12ShowFileList15doEndUncompressEv
// DEMANGLED: ShowFileList::doEndUncompress()  (264 B)

// ADDRESS: FIRMWAREEXE 0x0006ff7c
// SYMBOL: _ZN12ShowFileList15on_down_pressedEv
// DEMANGLED: ShowFileList::on_down_pressed()  (3680 B)

// ADDRESS: FIRMWAREEXE 0x00070ddc
// SYMBOL: _ZN12ShowFileList13on_up_pressedEv
// DEMANGLED: ShowFileList::on_up_pressed()  (1920 B)

// ADDRESS: FIRMWAREEXE 0x0007155c
// SYMBOL: _ZN12ShowFileList6getMd5E7QString
// DEMANGLED: ShowFileList::getMd5(QString)  (556 B)

// ADDRESS: FIRMWAREEXE 0x00071788
// SYMBOL: _Z24pthreadTFDiskCopyAllFilePv
// DEMANGLED: pthreadTFDiskCopyAllFile(void*)  (3682 B)

// ADDRESS: FIRMWAREEXE 0x000725ec
// SYMBOL: _ZNSt17_Function_handlerIFviiESt5_BindIFPS0_St12_PlaceholderILi1EES3_ILi2EEEEE9_M_invokeERKSt9_Any_dataii
// DEMANGLED: std::_Function_handler<void (int, int), std::_Bind<void (*(std::_Placeholder<1>, std::_Placeholder<2>))(int, int)> >::_M_invoke(std::_Any_data const&, int, int)  (10 B)

// ADDRESS: FIRMWAREEXE 0x000725f8
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFPFviiESt12_PlaceholderILi1EES4_ILi2EEEEE10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<std::_Bind<void (*(std::_Placeholder<1>, std::_Placeholder<2>))(int, int)> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (72 B)

// ADDRESS: FIRMWAREEXE 0x00072678
// SYMBOL: _ZN15Ui_ShowFileList13retranslateUiEP7QDialog
// DEMANGLED: Ui_ShowFileList::retranslateUi(QDialog*)  (1706 B)

// ADDRESS: FIRMWAREEXE 0x00072d24
// SYMBOL: _ZN15Ui_ShowFileList7setupUiEP7QDialog
// DEMANGLED: Ui_ShowFileList::setupUi(QDialog*)  (6392 B)

// ADDRESS: FIRMWAREEXE 0x0007461c
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EED1Ev
// DEMANGLED: QList<QPair<QString, QString> >::~QList()  (36 B)

// ADDRESS: FIRMWAREEXE 0x00074640
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE5clearEv
// DEMANGLED: QList<QPair<QString, QString> >::clear()  (56 B)

// ADDRESS: FIRMWAREEXE 0x000746d8
// SYMBOL: _ZNSt10_List_baseIN5ffsdk8FileInfoESaIS1_EE8_M_clearEv
// DEMANGLED: std::_List_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_clear()  (212 B)

// ADDRESS: FIRMWAREEXE 0x000747ac
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE18detach_helper_growEii
// DEMANGLED: QList<QPair<QString, QString> >::detach_helper_grow(int, int)  (276 B)

// ADDRESS: FIRMWAREEXE 0x000748c0
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE6appendERKS2_
// DEMANGLED: QList<QPair<QString, QString> >::append(QPair<QString, QString> const&)  (84 B)

// ADDRESS: FIRMWAREEXE 0x00074a24
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// DEMANGLED: void std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_emplace_back_aux<ffsdk::FileInfo const&>(ffsdk::FileInfo const&)  (556 B)

// ADDRESS: FIRMWAREEXE 0x00074c50
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EEaSERKS3_
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::operator=(std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)  (952 B)

// ADDRESS: FIRMWAREEXE 0x00075008
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI22compare_character_timeEEvOS3_T_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::merge<compare_character_time>(std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >&&, compare_character_time)  (74 B)

// ADDRESS: FIRMWAREEXE 0x00075054
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI22compare_character_timeEEvT_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::sort<compare_character_time>(compare_character_time)  (218 B)

// ADDRESS: FIRMWAREEXE 0x00075130
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI20compare_character_AZEEvOS3_T_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::merge<compare_character_AZ>(std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >&&, compare_character_AZ)  (398 B)

// ADDRESS: FIRMWAREEXE 0x000752c0
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI20compare_character_AZEEvT_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::sort<compare_character_AZ>(compare_character_AZ)  (246 B)

// ADDRESS: FIRMWAREEXE 0x000753b8
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE13detach_helperEi
// DEMANGLED: QList<QPair<QString, QString> >::detach_helper(int)  (136 B)
