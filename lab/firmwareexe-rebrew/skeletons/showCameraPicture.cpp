/* Auto-scaffolded TU skeleton from STT_FILE 'showCameraPicture.cpp'
 * Total: 49 funcs (38,122 B), unmatched: 28 funcs (36,692 B; 1,430 B matched)
 * Library clusters (route via match-lib, not FUNCTION):
 *  - libstdc++: _M_dispose @0x0016caf8
 *  - Qt 4.8.6 templates: QList<QString>::free .isra.25 @0x0016cb40 (70B),
 *    QList<QPair<QString,QString>>::free .isra.28 @0x0016cb88 (108B)
 * Probed 2026-12-15: staged-Qt QList<QString>::free 0x46B identical
 * modulo relocs; match-lib returns 0 (.isra clones). Keep unbound.
 * _GLOBAL__sub_I @0x00037b38 (148B) is first-party TU-startup.
 * Canonical layout: include/classes/ShowCameraPicture.h (QDialog
 * 0x14 head, m_selectedList +0x18, m_pairList +0x1c, ui +0x20,
 * m_files +0x24, m_mode +0x30, m_curPath +0x34, m_picBtns +0x38,
 * m_checkBoxes +0x48, m_labels +0x58, m_page +0x6c,
 * m_bSelectMode +0x7c, m_bSelectAll +0x7d, sizeof 0x80;
 * _ZTI @0x3deba4, _ZTV @0x3debb0). Bodies below anchor there. */

// ADDRESS: FIRMWAREEXE 0x00037b38
// SYMBOL: _GLOBAL__sub_I__Z20CameraCopyProgressCBii
// DEMANGLED: _GLOBAL__sub_I__Z20CameraCopyProgressCBii  (148 B)

// ADDRESS: FIRMWAREEXE 0x0016caf8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// ADDRESS: FIRMWAREEXE 0x0016cb40
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.25
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.25]  (70 B)

// ADDRESS: FIRMWAREEXE 0x0016cb88
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE4freeEPN9QListData4DataE.isra.28
// DEMANGLED: QList<QPair<QString, QString> >::free(QListData::Data*) [clone .isra.28]  (108 B)

// ADDRESS: FIRMWAREEXE 0x0016ccac
// SYMBOL: _ZN17ShowCameraPicture19oneButtonDialogShowE7QStringS0_
// DEMANGLED: ShowCameraPicture::oneButtonDialogShow(QString, QString)  (286 B)

// ADDRESS: FIRMWAREEXE 0x0016d0f4
// SYMBOL: _ZN17ShowCameraPicture23on_selectAllBtn_clickedEv
// DEMANGLED: ShowCameraPicture::on_selectAllBtn_clicked()  (378 B)

// ADDRESS: FIRMWAREEXE 0x0016d270
// SYMBOL: _ZN17ShowCameraPicture13currentSuffixEv
// DEMANGLED: ShowCameraPicture::currentSuffix()  (486 B)

// ADDRESS: FIRMWAREEXE 0x0016d458
// SYMBOL: _ZN17ShowCameraPictureD1Ev
// DEMANGLED: ShowCameraPicture::~ShowCameraPicture()  (866 B)

// ADDRESS: FIRMWAREEXE 0x0016d7e0
// SYMBOL: _ZN17ShowCameraPicture16removeSelectItemERK7QString
// DEMANGLED: ShowCameraPicture::removeSelectItem(QString const&)  (2180 B)

// ADDRESS: FIRMWAREEXE 0x0016e064
// SYMBOL: _ZN17ShowCameraPicture17buildCopyTaskListEv
// DEMANGLED: ShowCameraPicture::buildCopyTaskList()  (2646 B)

// ADDRESS: FIRMWAREEXE 0x0016eabc
// SYMBOL: _ZN17ShowCameraPicture18on_copyBtn_clickedEv
// DEMANGLED: ShowCameraPicture::on_copyBtn_clicked()  (1228 B)

// ADDRESS: FIRMWAREEXE 0x0016ef88
// SYMBOL: _ZN17ShowCameraPicture15slot_copyFailedEv
// DEMANGLED: ShowCameraPicture::slot_copyFailed()  (576 B)

// ADDRESS: FIRMWAREEXE 0x0016f1c8
// SYMBOL: _ZN17ShowCameraPicture19slot_copySuccessfulEv
// DEMANGLED: ShowCameraPicture::slot_copySuccessful()  (628 B)

// ADDRESS: FIRMWAREEXE 0x0016f43c
// SYMBOL: _ZN17ShowCameraPicture11copyProcessEii
// DEMANGLED: ShowCameraPicture::copyProcess(int, int)  (480 B)

// ADDRESS: FIRMWAREEXE 0x0016f630
// SYMBOL: _ZN17ShowCameraPicture14slot_usbRemoveEv
// DEMANGLED: ShowCameraPicture::slot_usbRemove()  (404 B)

// ADDRESS: FIRMWAREEXE 0x0016f7c4
// SYMBOL: _ZN17ShowCameraPicture19showFileMsgToWidgetEv
// DEMANGLED: ShowCameraPicture::showFileMsgToWidget()  (3978 B)

// ADDRESS: FIRMWAREEXE 0x00170750
// SYMBOL: _ZN17ShowCameraPicture15getDiskFileListE7QStringb
// DEMANGLED: ShowCameraPicture::getDiskFileList(QString, bool)  (3796 B)

// ADDRESS: FIRMWAREEXE 0x00171624
// SYMBOL: _ZN17ShowCameraPicture18refreshAfterDeleteEv
// DEMANGLED: ShowCameraPicture::refreshAfterDelete()  (374 B)

// ADDRESS: FIRMWAREEXE 0x0017179c
// SYMBOL: _ZN17ShowCameraPicture20on_deleteBtn_clickedEv
// DEMANGLED: ShowCameraPicture::on_deleteBtn_clicked()  (1428 B)

// ADDRESS: FIRMWAREEXE 0x00171d30
// SYMBOL: _ZN17ShowCameraPicture22slot_click_btn_clickedEv
// DEMANGLED: ShowCameraPicture::slot_click_btn_clicked()  (1078 B)

// ADDRESS: FIRMWAREEXE 0x00172168
// SYMBOL: _ZN17ShowCameraPicture15on_back_clickedEv
// DEMANGLED: ShowCameraPicture::on_back_clicked()  (948 B)

// ADDRESS: FIRMWAREEXE 0x001726ac
// SYMBOL: _ZN17ShowCameraPictureC2E20ShowCameraImageVideoP7QWidget
// DEMANGLED: ShowCameraPicture::ShowCameraPicture(ShowCameraImageVideo, QWidget*)  (748 B)

// ADDRESS: FIRMWAREEXE 0x00172998
// SYMBOL: _ZN17ShowCameraPicture15on_down_pressedEv
// DEMANGLED: ShowCameraPicture::on_down_pressed()  (3124 B)

// ADDRESS: FIRMWAREEXE 0x001735cc
// SYMBOL: _ZN17ShowCameraPicture13on_up_pressedEv
// DEMANGLED: ShowCameraPicture::on_up_pressed()  (1878 B)

// ADDRESS: FIRMWAREEXE 0x00173d24
// SYMBOL: _ZL11calcFileMd5RK7QString
// DEMANGLED: calcFileMd5(QString const&)  (904 B)

// ADDRESS: FIRMWAREEXE 0x001740ac
// SYMBOL: _Z22pthreadCopyCameraImagePv
// DEMANGLED: pthreadCopyCameraImage(void*)  (2152 B)

// ADDRESS: FIRMWAREEXE 0x00174914
// SYMBOL: _ZN20Ui_ShowCameraPicture13retranslateUiEP7QDialog
// DEMANGLED: Ui_ShowCameraPicture::retranslateUi(QDialog*)  (1164 B)

// ADDRESS: FIRMWAREEXE 0x00174da0
// SYMBOL: _ZN20Ui_ShowCameraPicture7setupUiEP7QDialog
// DEMANGLED: Ui_ShowCameraPicture::setupUi(QDialog*)  (4566 B)
