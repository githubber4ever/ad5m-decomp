#ifndef REBREW_SCAFFOLD_CLOUDSLICEQUEUEDIALOG_H
#define REBREW_SCAFFOLD_CLOUDSLICEQUEUEDIALOG_H

#include <QtGui/QDialog>

class QCloseEvent;
namespace Ui { class CloudSliceQueueDialog; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e7cd8) & vtable (_ZTV @ 0x003e7ce8)
class CloudSliceQueueDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7c08, super=QDialog)
public:
    // firmwareExe .symtab: _ZN21CloudSliceQueueDialog25instCloudSliceQueueDialogE
    // @0x006a25a8 4B OBJECT GLOBAL .bss sec26 (canonical decl
    // ff_batch11_mainwindow.cpp; _GLOBAL__sub_I_ initializer @0x0039464).
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
    static const QMetaObject staticMetaObject; // _ZN21CloudSliceQueueDialog16staticMetaObjectE @0x3e7c08 16B .rodata
    static const void *const staticMetaObjectExtraData[2]; // _ZN21CloudSliceQueueDialog25staticMetaObjectExtraDataE @0x3e7df0 8B .rodata sec15 {0,qt_static_metacall@0x272141} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    // Verified layout (ctor 0x00263eb4, closeEvent 0x00264230;
    // canonical ff_batch11_dialogs.cpp/ff_batch7_ui2.cpp):
    // QDialog base 0x14, ui +0x14, m_closed +0x18, sizeof 0x1c.
    Ui::CloudSliceQueueDialog *ui; // +0x14
    bool m_closed;                 // +0x18 (strb in closeEvent)
    CloudSliceQueueDialog(QWidget *parent = 0); // _ZN21CloudSliceQueueDialogC1EP7QWidget/C2 @0x00263eb4
    virtual ~CloudSliceQueueDialog(); // _ZN21CloudSliceQueueDialogD1Ev/D2Ev @0x00263cf0, D0 @0x00263e98
    virtual void closeEvent(QCloseEvent *e);
    void sig_cancelQueue();
    void setQueueNumber(int num);
    void on_btn_cancel_clicked();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_cancelQueue()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_btn_cancel_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0027212c: CloudSliceQueueDialog::metaObject() const
    // slot[ 1] @ 0x00272170: CloudSliceQueueDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0027219c: CloudSliceQueueDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00263cf0: CloudSliceQueueDialog::~CloudSliceQueueDialog()
    // slot[ 4] @ 0x00263e98: CloudSliceQueueDialog::~CloudSliceQueueDialog()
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
    // slot[32] @ 0x00264230: CloudSliceQueueDialog::closeEvent(QCloseEvent*)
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
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e7cd8: _ZTI21CloudSliceQueueDialog
    // slot[59] @ 0x00263e91: non-virtual thunk to CloudSliceQueueDialog::~CloudSliceQueueDialog() [D1]
    // slot[60] @ 0x00263ead: non-virtual thunk to CloudSliceQueueDialog::~CloudSliceQueueDialog() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x00263b9c (66 B) _ZN21CloudSliceQueueDialog14setQueueNumberEi
    //   CloudSliceQueueDialog::setQueueNumber(int);
    // 0x00263be0 (272 B) _ZN21CloudSliceQueueDialog21on_btn_cancel_clickedEv
    //   CloudSliceQueueDialog::on_btn_cancel_clicked();
    // 0x00263cf0 (416 B) _ZN21CloudSliceQueueDialogD1Ev
    //   CloudSliceQueueDialog::~CloudSliceQueueDialog();
    // 0x00263cf0 (416 B) _ZN21CloudSliceQueueDialogD2Ev
    //   CloudSliceQueueDialog::~CloudSliceQueueDialog();
    // 0x00263e90 (8 B) _ZThn8_N21CloudSliceQueueDialogD1Ev
    //   non-virtual thunk to CloudSliceQueueDialog::~CloudSliceQueueDialog();
    // 0x00263e98 (18 B) _ZN21CloudSliceQueueDialogD0Ev
    //   CloudSliceQueueDialog::~CloudSliceQueueDialog();
    // 0x00263eac (8 B) _ZThn8_N21CloudSliceQueueDialogD0Ev
    //   non-virtual thunk to CloudSliceQueueDialog::~CloudSliceQueueDialog();
    // 0x00263eb4 (890 B) _ZN21CloudSliceQueueDialogC1EP7QWidget
    //   CloudSliceQueueDialog::CloudSliceQueueDialog(QWidget*);
    // 0x00263eb4 (890 B) _ZN21CloudSliceQueueDialogC2EP7QWidget
    //   CloudSliceQueueDialog::CloudSliceQueueDialog(QWidget*);
    // 0x00264230 (32 B) _ZN21CloudSliceQueueDialog10closeEventEP11QCloseEvent
    //   CloudSliceQueueDialog::closeEvent(QCloseEvent*);
    // 0x0027212c (20 B) _ZNK21CloudSliceQueueDialog10metaObjectEv
    //   CloudSliceQueueDialog::metaObject() const;
    // 0x00272140 (30 B) _ZN21CloudSliceQueueDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CloudSliceQueueDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00272160 (16 B) _ZN21CloudSliceQueueDialog15sig_cancelQueueEv
    //   CloudSliceQueueDialog::sig_cancelQueue();
    // 0x00272170 (44 B) _ZN21CloudSliceQueueDialog11qt_metacastEPKc
    //   CloudSliceQueueDialog::qt_metacast(char const*);
    // 0x0027219c (46 B) _ZN21CloudSliceQueueDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   CloudSliceQueueDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char csq_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char csq_assert_ui[( __builtin_offsetof(CloudSliceQueueDialog, ui) == 0x14) ? 1 : -1];
typedef char csq_assert_size[(sizeof(CloudSliceQueueDialog) == 0x1c) ? 1 : -1];
typedef char csq_assert_closed[( __builtin_offsetof(CloudSliceQueueDialog, m_closed) == 0x18) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_CLOUDSLICEQUEUEDIALOG_H
