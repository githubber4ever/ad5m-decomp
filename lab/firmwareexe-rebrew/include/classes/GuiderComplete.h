#ifndef REBREW_SCAFFOLD_GUIDERCOMPLETE_H
#define REBREW_SCAFFOLD_GUIDERCOMPLETE_H

#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Canonical ::Ui_GuiderComplete (.symtab _ZN17Ui_GuiderComplete
// 7setupUiEP7QDialog @0x1984b8: ctor @0x1982c4 movs #0x14 alloc
// = 5 pointer slots, stored ui+0x00..+0x10; PLT-resolved ctor +
// setObjectName string per slot: +0x00 QWidget "successWidget",
// +0x04 QToolButton "home", +0x08 QLabel "title_2",
// +0x0c QLabel "label", +0x10 QLabel "showMessage";
// ldr [r4,#0x10] @0x19899a).
class Ui_GuiderComplete {
public:
    QWidget *successWidget; // +0x00 "successWidget" (QWidget C1 PLT)
    QToolButton *home;      // +0x04 "home" (QToolButton C1 PLT)
    QLabel *title_2;        // +0x08 "title_2" (QLabel C1 PLT)
    QLabel *label;          // +0x0c "label" (QLabel C1 PLT)
    QLabel *showMessage;    // +0x10 "showMessage" (QLabel C1 PLT)
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e1500) & vtable (_ZTV @ 0x003e1510)
class GuiderComplete : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e1468, super=QDialog)
public:
    // .symtab: instGuiderComplete @0x6a2264 4B .bss sec26; staticMetaObject @0x3e1468 16B .rodata sec15; qt_meta_stringdata @0x3e1478 35B, qt_meta_data @0x3e149c 80B.
    static GuiderComplete *instGuiderComplete;
    static const QMetaObject staticMetaObject;
    // _ZN14GuiderComplete25staticMetaObjectExtraDataE @0x3e1618 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x26d821} (SMO word3 @0x3e1468+12; canonical ProgressDialog/Serial spelling, lone void* typed it 4B).
    static const void *const staticMetaObjectExtraData[2];
    // QDialog head ends +0x14: ctor @0x1982da movs #0x14 (Ui alloc),
    // str [r4,#0x14] @0x1982e8; dtor @0x198210 ldr [r6,#0x14]
    // then delete ui. No other member store in ctor/dtor or
    // on_home_clicked @0x1980e4, so ui is the sole member (+0x14).
    Ui_GuiderComplete *ui; // +0x14
    GuiderComplete(QWidget *parent = 0);
    ~GuiderComplete();
    void on_home_clicked();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_home_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d80c: GuiderComplete::metaObject() const
    // slot[ 1] @ 0x0026d82c: GuiderComplete::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d858: GuiderComplete::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00198100: GuiderComplete::~GuiderComplete()
    // slot[ 4] @ 0x001982a8: GuiderComplete::~GuiderComplete()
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
    // 264B _ZTV @0x3e1510 = 2 header words + 57 primary slots + 7-word
    // secondary (QWidget subobject, offset -8) group; slots[57+] below
    // verified against raw .rodata words (classes-rtti.json lists
    // primary slots only). Thunk targets already in Discovered below.
    // sec hdr    @ 0x003e15fc: -8 (0xfffffff8), ZTI @0x003e1500
    // sec slot[0] @ 0x001982a0: non-virtual thunk to GuiderComplete::~GuiderComplete() (D1, _ZThn8_N14GuiderCompleteD1Ev)
    // sec slot[1] @ 0x001982bc: non-virtual thunk to GuiderComplete::~GuiderComplete() (D0, _ZThn8_N14GuiderCompleteD0Ev)
    // sec slot[2] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const (_ZThn8_NK7QWidget7devTypeEv)
    // sec slot[3] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const (_ZThn8_NK7QWidget11paintEngineEv)
    // sec slot[4] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const (_ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE)

    // --- Discovered methods (.symtab) ---
    // 0x001980e4 (28 B) _ZN14GuiderComplete15on_home_clickedEv
    //   GuiderComplete::on_home_clicked();
    // 0x00198100 (416 B) _ZN14GuiderCompleteD2Ev
    //   GuiderComplete::~GuiderComplete();
    // 0x00198100 (416 B) _ZN14GuiderCompleteD1Ev
    //   GuiderComplete::~GuiderComplete();
    // 0x001982a0 (8 B) _ZThn8_N14GuiderCompleteD1Ev
    //   non-virtual thunk to GuiderComplete::~GuiderComplete();
    // 0x001982a8 (18 B) _ZN14GuiderCompleteD0Ev
    //   GuiderComplete::~GuiderComplete();
    // 0x001982bc (8 B) _ZThn8_N14GuiderCompleteD0Ev
    //   non-virtual thunk to GuiderComplete::~GuiderComplete();
    // 0x001982c4 (500 B) _ZN14GuiderCompleteC2EP7QWidget
    //   GuiderComplete::GuiderComplete(QWidget*);
    // 0x001982c4 (500 B) _ZN14GuiderCompleteC1EP7QWidget
    //   GuiderComplete::GuiderComplete(QWidget*);
    // 0x0026d80c (20 B) _ZNK14GuiderComplete10metaObjectEv
    //   GuiderComplete::metaObject() const;
    // 0x0026d820 (10 B) _ZN14GuiderComplete18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderComplete::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d82c (44 B) _ZN14GuiderComplete11qt_metacastEPKc
    //   GuiderComplete::qt_metacast(char const*);
    // 0x0026d858 (38 B) _ZN14GuiderComplete11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderComplete::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt 4.8.6 bases; fail compile on drift).
typedef char guidercomplete_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char guidercomplete_assert_ui[( __builtin_offsetof(GuiderComplete, ui) == 0x14) ? 1 : -1];
typedef char guidercomplete_assert_size[(sizeof(GuiderComplete) == 0x18) ? 1 : -1];
typedef char guidercomplete_assert_ui_size[(sizeof(Ui_GuiderComplete) == 0x14) ? 1 : -1];
typedef char guidercomplete_assert_ui_home[( __builtin_offsetof(Ui_GuiderComplete, home) == 0x04) ? 1 : -1];
typedef char guidercomplete_assert_ui_showmessage[( __builtin_offsetof(Ui_GuiderComplete, showMessage) == 0x10) ? 1 : -1];

#endif // REBREW_SCAFFOLD_GUIDERCOMPLETE_H
