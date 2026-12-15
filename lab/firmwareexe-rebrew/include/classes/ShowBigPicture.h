#ifndef REBREW_SCAFFOLD_SHOWBIGPICTURE_H
#define REBREW_SCAFFOLD_SHOWBIGPICTURE_H

#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>

// TU boundary (consolidation review): types-only header, no
// ownership. Bound bodies stay in their current TUs (no VA moved;
// rehome needs a toml rebind + destination edit out of scope):
// showBigPicture.cpp app bodies split across ff_batch7_ui.cpp
// (on_back_clicked/copyFinished/copyFail), ff_batch7_dtors.cpp
// (~ShowBigPicture), flashforge_ui.cpp (copyProcess @0x001760b4,
// ctor cluster @0x001787f0; tu-coverage.txt 8/19),
// moc_showBigPicture.cpp (6/7, 148B) qt_static_metacall
// @0x0026cb64 in ff_batch9_moc22.cpp, metaObject @0x0026cb50 in
// moc_meta_object.cpp, qt_metacast in moc_metacast.cpp, sig_* in
// moc_ui_signals.cpp. All -O2; keep moc_* separated by method.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dee4c, 12B OBJECT sec15
// (.rodata)) & vtable (_ZTV @ 0x003dee58, 264B OBJECT sec15 (.rodata)).
// Qt4 meta-object: staticMetaObject @0x003decc0 (16B, sec15) =
// {super _ZN7QDialog16staticMetaObjectE, stringdata
// _ZL33qt_meta_stringdata_ShowBigPicture @0x003decd0 (159B, sec15),
// data _ZL27qt_meta_data_ShowBigPicture @0x003ded70 (200B, sec15;
// rev6, methodCount 7, signalCount 2), extraData
// _ZN14ShowBigPicture25staticMetaObjectExtraDataE @0x003def60 (8B)}.
class ShowBigPicture : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003decc0, super=QDialog)
    // .symtab: instShowBigPicture @0x6a2174 4B .bss sec26;
    // staticMetaObject @0x3decc0 16B .rodata sec15 (super
    // _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26, in imported
    // Qt lib); declared-only.
    static ShowBigPicture *instShowBigPicture;
    static const QMetaObject staticMetaObject;
public:
    // Verified layout (ctor @0x1766bc: QString share at +0x14, new
    // Ui 24B at +0x18; setupUi @0x177e14 stores at +0,+4,+8,+12,
    // +16,+20). Ui names are .ui objectNames; slots below prove
    // back/exportBtn/delectBtn are QPushButton.
    QString m_filePath;               // +0x14 ctor param QString
    struct Ui_ShowBigPicture {
        QWidget *widget;              // +0x00
        QLabel *labelImage;           // +0x04 objectName labelImage
        QLabel *labelMessage;         // +0x08 objectName labelMessage
        QPushButton *delectBtn;       // +0x0c on_delectBtn_clicked
        QPushButton *exportBtn;       // +0x10 on_exportBtn_clicked
        QPushButton *back;            // +0x14 on_back_clicked
    };  // sizeof 0x18, 24B alloc in ctor
    Ui_ShowBigPicture *ui;            // +0x18
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_copySuccessful()
    //   signal: sig_copyFailed()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_back_clicked()
    //   slot:   on_exportBtn_clicked()
    //   slot:   on_delectBtn_clicked()
    //   slot:   slot_copySuccessful()
    //   slot:   slot_copyFailed()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026cb50: ShowBigPicture::metaObject() const
    // slot[ 1] @ 0x0026cbcc: ShowBigPicture::qt_metacast(char const*)
    // slot[ 2] @ 0x0026cbf8: ShowBigPicture::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00176494: ShowBigPicture::~ShowBigPicture()
    // slot[ 4] @ 0x001766a0: ShowBigPicture::~ShowBigPicture()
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
    // Secondary QPaintDevice vtable group (offset-to-top -8, for
    // the QWidget subobject at +8; _ZTV14ShowBigPicture
    // @0x003dee58 264B OBJECT sec15 (.rodata) = 8B header +
    // 57 primary + 8B secondary header + 5 entries):
    // slot[57] @ 0xfffffff8: <secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003dee4c: _ZTI14ShowBigPicture
    // slot[59] @ 0x00176698: non-virtual thunk to ShowBigPicture::~ShowBigPicture() [D1] (_ZThn8_N14ShowBigPictureD1Ev)
    // slot[60] @ 0x001766b4: non-virtual thunk to ShowBigPicture::~ShowBigPicture() [D0] (_ZThn8_N14ShowBigPictureD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x00175f7c (4 B) _ZN14ShowBigPicture15on_back_clickedEv
    //   ShowBigPicture::on_back_clicked();
    // 0x00175f80 (298 B) _ZN14ShowBigPicture19oneButtonDialogShowE9Icon_Type7QString
    //   ShowBigPicture::oneButtonDialogShow(Icon_Type, QString);
    // 0x001760ac (4 B) _ZN14ShowBigPicture12copyFinishedEv
    //   ShowBigPicture::copyFinished();
    // 0x001760b0 (4 B) _ZN14ShowBigPicture8copyFailEv
    //   ShowBigPicture::copyFail();
    // 0x001760b4 (2 B) _ZN14ShowBigPicture11copyProcessEii
    //   ShowBigPicture::copyProcess(int, int);
    // 0x001760b8 (494 B) _ZN14ShowBigPicture19slot_copySuccessfulEv
    //   ShowBigPicture::slot_copySuccessful();
    // 0x001762a8 (492 B) _ZN14ShowBigPicture15slot_copyFailedEv
    //   ShowBigPicture::slot_copyFailed();
    // 0x00176494 (516 B) _ZN14ShowBigPictureD1Ev
    //   ShowBigPicture::~ShowBigPicture();
    // 0x00176494 (516 B) _ZN14ShowBigPictureD2Ev
    //   ShowBigPicture::~ShowBigPicture();
    // 0x001766a0 (18 B) _ZN14ShowBigPictureD0Ev
    //   ShowBigPicture::~ShowBigPicture();
    // 0x00176698 (8 B) _ZThn8_N14ShowBigPictureD1Ev
    //   non-virtual thunk to ShowBigPicture::~ShowBigPicture();
    // 0x001766b4 (8 B) _ZThn8_N14ShowBigPictureD0Ev
    //   non-virtual thunk to ShowBigPicture::~ShowBigPicture();
    // 0x001766bc (1386 B) _ZN14ShowBigPictureC1E7QStringP7QWidget
    //   ShowBigPicture::ShowBigPicture(QString, QWidget*);
    // 0x001766bc (1386 B) _ZN14ShowBigPictureC2E7QStringP7QWidget
    //   ShowBigPicture::ShowBigPicture(QString, QWidget*);
    // 0x0017748c (948 B) _ZN14ShowBigPicture20on_delectBtn_clickedEv
    //   ShowBigPicture::on_delectBtn_clicked();
    // 0x00177840 (1492 B) _ZN14ShowBigPicture20on_exportBtn_clickedEv
    //   ShowBigPicture::on_exportBtn_clicked();
    // 0x0026cb50 (20 B) _ZNK14ShowBigPicture10metaObjectEv
    //   ShowBigPicture::metaObject() const;
    // 0x0026cb64 (72 B) _ZN14ShowBigPicture18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ShowBigPicture::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026cbac (16 B) _ZN14ShowBigPicture18sig_copySuccessfulEv
    //   ShowBigPicture::sig_copySuccessful();
    // 0x0026cbbc (16 B) _ZN14ShowBigPicture14sig_copyFailedEv
    //   ShowBigPicture::sig_copyFailed();
    // 0x0026cbcc (44 B) _ZN14ShowBigPicture11qt_metacastEPKc
    //   ShowBigPicture::qt_metacast(char const*);
    // 0x0026cbf8 (48 B) _ZN14ShowBigPicture11qt_metacallEN11QMetaObject4CallEiPPv
    //   ShowBigPicture::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified layout pins (staged Qt 4.8.6 headers, ARM32):
// QDialog base 0x14 + QString 4B (m_filePath, +0x14) + Ui* 4B = 0x1c;
// Ui struct 6 pointers = 0x18 (matches 24B alloc in ctor; see
// Verified layout comment above). sizeof(ShowBigPicture) itself is
// not read back from a stock _Znwj in the bound TUs, so these pins
// guard the header field arithmetic only. ILP32-only: LP64 hosts
// widen pointers (same guard as NetworkMode.h).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char sbp_assert_size[(sizeof(ShowBigPicture) == 0x1c) ? 1 : -1];
typedef char sbp_assert_ui_size[(sizeof(ShowBigPicture::Ui_ShowBigPicture) == 0x18) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_SHOWBIGPICTURE_H
// LIBRARY re-audit 2026-12-15: Qt 4.8.6 DT_NEEDED, staged headers emit no LIBRARY rows for this TU; bound bodies are first-party FUNCTION.

