#ifndef REBREW_SCAFFOLD_SHOWCAMERAPICTURE_H
#define REBREW_SCAFFOLD_SHOWCAMERAPICTURE_H

// LIBRARY audit 2026-12-15: first-party ShowCameraPicture
// QDialog scaffold (FUNCTION lane); QList/QPair member proofs
// bind the HEADER only (sizeof asserts below), no LIBRARY
// FUNCTION rows; Qt 4.8.6 DT_NEEDED. Do not tag LIBRARY.
#include <stdint.h>
#include <QtGui/QDialog>
#include <QtGui/QCheckBox>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtCore/QPair>
#include <QtCore/QStringList>
#include <vector>

class QWidget;

// ShowCameraImageVideo (camera_ui.cpp/ff_batch11_print_wifi.cpp
// canonical; ShowCamera_Image=0, ShowCamera_Video=1, ctor arg
// _ZN17ShowCameraPictureC2E20ShowCameraImageVideoP7QWidget).
enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};

namespace Ui {
class ShowCameraPicture;
} // namespace Ui

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003deba4) & vtable (_ZTV @ 0x003debb0)
class ShowCameraPicture : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003de8f8, super=QDialog)
public:
    // _ZN17ShowCameraPicture16staticMetaObjectE @0x003de8f8, 16B
    // OBJECT GLOBAL sec15 (.rodata) = {superdata
    // _ZN7QDialog16staticMetaObjectE @0x006a14c8, stringdata
    // @0x003de908 (308B), data @0x003dea3c (340B: rev6, 14 methods,
    // 2 signals sig_copySuccessful/sig_copyFailed at indexes 0/1),
    // extradata @0x003decb8 (8B)} (moc_show_camera_picture.cpp).
    // Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN17ShowCameraPicture25staticMetaObjectExtraDataE
    // @0x003decb8, 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x0026cad5}; SMO word4 points here.
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h:478; MoreInfo.h /
    // moc_show_camera_picture.cpp canonical) -- former
    // void*const[2] misstated the type. Declared-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN17ShowCameraPicture21instShowCameraPictureE
    // @0x006a2160, 4B OBJECT GLOBAL sec26 (.bss) =
    // ShowCameraPicture* (canonical ff_batch11_kb_temp.cpp /
    // camera_ui.cpp spelling).
    static ShowCameraPicture *instShowCameraPicture;
    // Canonical layout (sizeof 0x80; camera_ui.cpp /
    // ff_batch11_print_wifi.cpp / moc_show_camera_picture.cpp):
    // QList<QString> m_selectedList +0x18 (initWidgetShow
    // add r0,#0x18 -> QList::clear @0x0016cfe0), ui +0x20,
    // vector<CameraFileItem> m_files +0x24 (12B), m_mode +0x30
    // (ShowCameraImageVideo; currentRootPath cmp #1 @0x0016cc4c),
    // m_picBtns[4] +0x38, m_checkBoxes[4] +0x48, m_page +0x6c,
    // m_bSelectMode +0x7c (on_select_clicked toggle @0x0016ceec).
    // +0x14 word (QDialog tail under the 0x14 real base) has no
    // evidenced name. The former +0x1c/+0x34/+0x58/+0x70 pads are
    // typed members (ctor @0x1726ac / dtor @0x16d458 evidence):
    // +0x1c QList<QPair<QString,QString>> (shared_null store
    // @0x1726ec, cleanup QList<QPair<...>>D1 @0x172950/@0x16d750,
    // same spelling as ShowFileList.h m_pairList), +0x34 QString
    // (shared_null 0x6a1598 store str.w [r5,#52] @0x17271e +
    // refcount bump, QStringD1 on this+0x34 in ctor cleanup
    // @0x172970 and dtor @0x16d69e), m_labels[4] QLabel* +0x58
    // (ctor stores ui+0x20/+0x24/+0x2c/+0x40 at +0x58/+0x5c/+0x60/
    // +0x64 @0x1727fc..@0x172804; visibleBtn @0x16cc7c walks
    // +0x58..+0x64 setVisible after m_picBtns +0x38..+0x44 --
    // flashforge_ui.cpp m_labels spelling), +0x68 word zeroed by
    // ctor @0x17280c between m_labels[3] (+0x64) and m_page
    // (+0x6c); kept as pad_68 (no name evidenced). Ctor zeroes
    // +0x68/+0x6c/+0x70/+0x74/+0x78 words and the +0x7c
    // byte (@0x172806..@0x172816); byte +0x7d is toggled by
    // on_selectAllBtn (@0x16d0fa/@0x16d10c, cleared by
    // on_back_clicked @0x172176), complementing m_bSelectMode
    // +0x7c (slot_click_btn reads +0x7c @0x171e74). Tail bytes
    // +0x7e/+0x7f have no evidenced access; kept as size tail.
private:
    struct CameraFileItem { uint8_t data[20]; }; // 20B element (camera_ui.cpp canonical)
    uint8_t pad_14[0x18 - 0x14]; // +0x14..+0x17
    QList<QString> m_selectedList; // +0x18
    QList<QPair<QString, QString> > m_pairList; // +0x1c (4B; ctor shared_null @0x1726ec, QList<QPair<QString,QString>>D1 cleanup @0x172950/@0x16d750; ShowFileList.h spelling, name unattested)
    Ui::ShowCameraPicture *ui;     // +0x20 Ui::ShowCameraPicture* (setupUi @0x174da0)
    std::vector<CameraFileItem> m_files; // +0x24 (12B header)
    ShowCameraImageVideo m_mode;   // +0x30 ShowCameraImageVideo (Image=0, Video=1)
    QString m_curPath;             // +0x34 (ctor shared_null store @0x17271e; QStringD1 cleanup @0x172970/dtor @0x16d69e; name per ShowFileList.h m_curPath +0x38 convention)
    QPushButton *m_picBtns[4];     // +0x38 QPushButton* x4 (pictureBtnStyle @0x0016cdcc)
    QCheckBox *m_checkBoxes[4];    // +0x48 QCheckBox* x4 (disableBox @0x0016cc14)
    QLabel *m_labels[4];           // +0x58 QLabel* x4 (ctor ui loads @0x1727fc..@0x172804; visibleBtn setVisible @0x16cc7c; flashforge_ui.cpp)
    uint8_t pad_68[4];             // +0x68..+0x6b (ctor word zero @0x17280c; unnamed)
    int m_page;                    // +0x6c
    uint8_t pad_70[0x7c - 0x70];   // +0x70..+0x7b (ctor zeroes words; unnamed in binary)
    bool m_bSelectMode;            // +0x7c
    bool m_bSelectAll;             // +0x7d (on_selectAllBtn_clicked ldrb/strb @0x16d0fa/@0x16d10c; on_back_clicked strb 0 @0x172176)
    uint8_t pad_7e[2];             // +0x7e..+0x7f (sizeof = 0x80)
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_copySuccessful()
    //   signal: sig_copyFailed()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_back_clicked()
    //   slot:   on_up_pressed()
    //   slot:   on_down_pressed()
    //   slot:   on_copyBtn_clicked()
    //   slot:   slot_click_btn_clicked()
    //   slot:   on_selectAllBtn_clicked()
    //   slot:   on_deleteBtn_clicked()
    //   slot:   slot_usbRemove()
    //   slot:   on_select_clicked()
    //   slot:   on_selectCancel_clicked()
    //   slot:   slot_copySuccessful()
    //   slot:   slot_copyFailed()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026ca58: ShowCameraPicture::metaObject() const
    // slot[ 1] @ 0x0026cafc: ShowCameraPicture::qt_metacast(char const*)
    // slot[ 2] @ 0x0026cb28: ShowCameraPicture::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0016d458: ShowCameraPicture::~ShowCameraPicture()
    // slot[ 4] @ 0x0016d7c4: ShowCameraPicture::~ShowCameraPicture()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x00031f34: QDialog::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00031c1c: QDialog::setVisible(bool)
    // slot[14] @ 0x000305b8: QDialog::sizeHint() const
    // slot[15] @ 0x00032494: QDialog::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x00031fcc: QDialog::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0003086c: QDialog::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031b64: QDialog::closeEvent(QCloseEvent*)
    // slot[33] @ 0x0002ea5c: QDialog::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x000317fc: QDialog::showEvent(QShowEvent*)
    // slot[41] @ 0x00030460: QWidget::hideEvent(QHideEvent*)
    // slot[42] @ 0x0002e744: QWidget::qwsEvent(QWSEvent*)
    // slot[43] @ 0x0002fc78: QWidget::changeEvent(QEvent*)
    // slot[44] @ 0x00030cc0: QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // slot[45] @ 0x0002ee44: QWidget::inputMethodEvent(QInputMethodEvent*)
    // slot[46] @ 0x0002f848: QWidget::inputMethodQuery(Qt::InputMethodQuery) const
    // slot[47] @ 0x0002fff4: QWidget::focusNextPrevChild(bool)
    // slot[48] @ 0x0002eef0: QWidget::styleChange(QStyle&)
    // slot[49] @ 0x0003057c: QWidget::enabledChange(bool)
    // slot[50] @ 0x000322e4: QWidget::paletteChange(QPalette const&)
    // slot[51] @ 0x00030ac8: QWidget::fontChange(QFont const&)
    // slot[52] @ 0x0002e714: QWidget::windowActivationChange(bool)
    // slot[53] @ 0x00031838: QWidget::languageChange()
    // slot[54] @ 0x00030754: QDialog::done(int)
    // slot[55] @ 0x0002f3a8: QDialog::accept()
    // slot[56] @ 0x0002f8fc: QDialog::reject()

    // --- Discovered methods (.symtab) ---
    // 0x0016cbf4 (30 B) _ZN17ShowCameraPicture10visibleBoxEb
    //   ShowCameraPicture::visibleBox(bool);
    // 0x0016cc14 (26 B) _ZN17ShowCameraPicture10disableBoxEv
    //   ShowCameraPicture::disableBox();
    // 0x0016cc30 (28 B) _ZN17ShowCameraPicture9selectBoxEb
    //   ShowCameraPicture::selectBox(bool);
    // 0x0016cc4c (46 B) _ZN17ShowCameraPicture15currentRootPathEv
    //   ShowCameraPicture::currentRootPath();
    // 0x0016cc7c (40 B) _ZN17ShowCameraPicture10visibleBtnEb
    //   ShowCameraPicture::visibleBtn(bool);
    // 0x0016cca4 (4 B) _ZN17ShowCameraPicture8copyFailEv
    //   ShowCameraPicture::copyFail();
    // 0x0016cca8 (4 B) _ZN17ShowCameraPicture14copySuccessfulEv
    //   ShowCameraPicture::copySuccessful();
    // 0x0016ccac (286 B) _ZN17ShowCameraPicture19oneButtonDialogShowE7QStringS0_
    //   ShowCameraPicture::oneButtonDialogShow(QString, QString);
    // 0x0016cdcc (112 B) _ZN17ShowCameraPicture15pictureBtnStyleEv
    //   ShowCameraPicture::pictureBtnStyle();
    // 0x0016ce3c (176 B) _ZN17ShowCameraPicture13videoBtnStyleEv
    //   ShowCameraPicture::videoBtnStyle();
    // 0x0016ceec (244 B) _ZN17ShowCameraPicture17on_select_clickedEv
    //   ShowCameraPicture::on_select_clicked();
    // 0x0016cfe0 (84 B) _ZN17ShowCameraPicture14initWidgetShowE20ShowCameraImageVideo
    //   ShowCameraPicture::initWidgetShow(ShowCameraImageVideo);
    // 0x0016d034 (114 B) _ZN17ShowCameraPicture23on_selectCancel_clickedEv
    //   ShowCameraPicture::on_selectCancel_clicked();
    // 0x0016d0a8 (74 B) _ZN17ShowCameraPicture15refreshCheckBoxEiRK7QString
    //   ShowCameraPicture::refreshCheckBox(int, QString const&);
    // 0x0016d0f4 (378 B) _ZN17ShowCameraPicture23on_selectAllBtn_clickedEv
    //   ShowCameraPicture::on_selectAllBtn_clicked();
    // 0x0016d270 (486 B) _ZN17ShowCameraPicture13currentSuffixEv
    //   ShowCameraPicture::currentSuffix();
    // 0x0016d458 (866 B) _ZN17ShowCameraPictureD1Ev
    //   ShowCameraPicture::~ShowCameraPicture();
    // 0x0016d458 (866 B) _ZN17ShowCameraPictureD2Ev
    //   ShowCameraPicture::~ShowCameraPicture();
    // 0x0016d7bc (8 B) _ZThn8_N17ShowCameraPictureD1Ev
    //   non-virtual thunk to ShowCameraPicture::~ShowCameraPicture();
    // 0x0016d7c4 (18 B) _ZN17ShowCameraPictureD0Ev
    //   ShowCameraPicture::~ShowCameraPicture();
    // 0x0016d7d8 (8 B) _ZThn8_N17ShowCameraPictureD0Ev
    //   non-virtual thunk to ShowCameraPicture::~ShowCameraPicture();
    // 0x0016d7e0 (2180 B) _ZN17ShowCameraPicture16removeSelectItemERK7QString
    //   ShowCameraPicture::removeSelectItem(QString const&);
    // 0x0016e064 (2646 B) _ZN17ShowCameraPicture17buildCopyTaskListEv
    //   ShowCameraPicture::buildCopyTaskList();
    // 0x0016eabc (1228 B) _ZN17ShowCameraPicture18on_copyBtn_clickedEv
    //   ShowCameraPicture::on_copyBtn_clicked();
    // 0x0016ef88 (576 B) _ZN17ShowCameraPicture15slot_copyFailedEv
    //   ShowCameraPicture::slot_copyFailed();
    // 0x0016f1c8 (628 B) _ZN17ShowCameraPicture19slot_copySuccessfulEv
    //   ShowCameraPicture::slot_copySuccessful();
    // 0x0016f43c (480 B) _ZN17ShowCameraPicture11copyProcessEii
    //   ShowCameraPicture::copyProcess(int, int);
    // 0x0016f630 (404 B) _ZN17ShowCameraPicture14slot_usbRemoveEv
    //   ShowCameraPicture::slot_usbRemove();
    // 0x0016f7c4 (3978 B) _ZN17ShowCameraPicture19showFileMsgToWidgetEv
    //   ShowCameraPicture::showFileMsgToWidget();
    // 0x00170750 (3796 B) _ZN17ShowCameraPicture15getDiskFileListE7QStringb
    //   ShowCameraPicture::getDiskFileList(QString, bool);
    // 0x00171624 (374 B) _ZN17ShowCameraPicture18refreshAfterDeleteEv
    //   ShowCameraPicture::refreshAfterDelete();
    // 0x0017179c (1428 B) _ZN17ShowCameraPicture20on_deleteBtn_clickedEv
    //   ShowCameraPicture::on_deleteBtn_clicked();
    // 0x00171d30 (1078 B) _ZN17ShowCameraPicture22slot_click_btn_clickedEv
    //   ShowCameraPicture::slot_click_btn_clicked();
    // 0x00172168 (948 B) _ZN17ShowCameraPicture15on_back_clickedEv
    //   ShowCameraPicture::on_back_clicked();
    // 0x0017251c (194 B) _ZN17ShowCameraPicture13showVideoInfoEv
    //   ShowCameraPicture::showVideoInfo();
    // 0x001725e0 (4 B) _ZN17ShowCameraPicture13showVideoPageEv
    //   ShowCameraPicture::showVideoPage();
    // 0x001725e4 (194 B) _ZN17ShowCameraPicture13showAlbumInfoEv
    //   ShowCameraPicture::showAlbumInfo();
    // 0x001726a8 (4 B) _ZN17ShowCameraPicture15showPicturePageEv
    //   ShowCameraPicture::showPicturePage();
    // 0x001726ac (748 B) _ZN17ShowCameraPictureC2E20ShowCameraImageVideoP7QWidget
    //   ShowCameraPicture::ShowCameraPicture(ShowCameraImageVideo, QWidget*);
    // 0x001726ac (748 B) _ZN17ShowCameraPictureC1E20ShowCameraImageVideoP7QWidget
    //   ShowCameraPicture::ShowCameraPicture(ShowCameraImageVideo, QWidget*);
    // 0x00172998 (3124 B) _ZN17ShowCameraPicture15on_down_pressedEv
    //   ShowCameraPicture::on_down_pressed();
    // 0x001735cc (1878 B) _ZN17ShowCameraPicture13on_up_pressedEv
    //   ShowCameraPicture::on_up_pressed();
    // 0x0026ca58 (20 B) _ZNK17ShowCameraPicture10metaObjectEv
    //   ShowCameraPicture::metaObject() const;
    // 0x0026ca6c (104 B) _ZN17ShowCameraPicture18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   ShowCameraPicture::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026cad4 (8 B) _ZN17ShowCameraPicture18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ShowCameraPicture::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026cadc (16 B) _ZN17ShowCameraPicture18sig_copySuccessfulEv
    //   ShowCameraPicture::sig_copySuccessful();
    // 0x0026caec (16 B) _ZN17ShowCameraPicture14sig_copyFailedEv
    //   ShowCameraPicture::sig_copyFailed();
    // 0x0026cafc (44 B) _ZN17ShowCameraPicture11qt_metacastEPKc
    //   ShowCameraPicture::qt_metacast(char const*);
    // 0x0026cb28 (38 B) _ZN17ShowCameraPicture11qt_metacallEN11QMetaObject4CallEiPPv
    //   ShowCameraPicture::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only size pin (LP64 hosts widen pointers; cf. Keyboard.h).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char showcamerapicture_assert_size[(sizeof(ShowCameraPicture) == 0x80) ? 1 : -1];
typedef char showcamerapicture_assert_m_pairList[(sizeof(QList<QPair<QString, QString> >) == 4) ? 1 : -1];
typedef char showcamerapicture_assert_m_curPath[(sizeof(QString) == 4) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_SHOWCAMERAPICTURE_H
