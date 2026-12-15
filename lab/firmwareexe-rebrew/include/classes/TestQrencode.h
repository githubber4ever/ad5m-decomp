#ifndef REBREW_SCAFFOLD_TESTQRENCODE_H
#define REBREW_SCAFFOLD_TESTQRENCODE_H

#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

#include <stddef.h>

// Stock ui type is global Ui_TestQrencode
// (_ZN15Ui_TestQrencode7setupUiEP7QDialog @0x234ea0 WEAK, 8B):
// widget@+0x00 (QWidget ctor PLT 0x313e8, "widget" @0x39e884,
// str [r4,#0] @0x234f68), labelQrencode@+0x04 (QLabel ctor PLT
// 0x30cd8, "labelQrencode" @0x3bfd28, str [r4,#4] @0x235008).
// LIBRARY audit 2026-12-15: TestQrencode/Ui_TestQrencode are
// first-party FlashForge Qt dialog (FUNCTION, stock
// testQrencode.cpp), never libqrencode LIBRARY (third_party/
// libqrencode v4.0.2, toml note 'libqrencode 4.0.2'); the dialog
// merely displays a QR image. Qt 4.8.6 weak rows stay sourceless.
class Ui_TestQrencode {
public:
    QWidget *widget;      // +0x00 "widget"
    QLabel *labelQrencode; // +0x04 "labelQrencode"
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5fac) & vtable (_ZTV @ 0x003e5fb8)
class TestQrencode : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5f40, super=QDialog)
public:
    // .symtab: staticMetaObject @0x3e5f40 16B .rodata sec15
    // (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26);
    // staticMetaObjectExtraData @0x3e60c0 8B HIDDEN .rodata sec15
    // (canonical sibling spelling; declared-only, no definition here).
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32, qobjectdefs.h:478),
    // not void*const[2]; nested spelling matches Serial.h /
    // ff_batch9_moc03.cpp precedents (decl-only, codegen-neutral).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x2716cd} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // firmwareExe .symtab: _ZN12TestQrencode16instTestQrencodeE
    // @0x006a24c0 4B OBJECT GLOBAL .bss sec26.
    static TestQrencode *instTestQrencode;
    // Sole derived member: ctor @0x2348c0 new(8) then
    // str [this,#20] -> ui at +0x14 (str r0,[r5,#20] @0x2348e6;
    // QDialog head 0x14).
    Ui_TestQrencode *ui; // +0x14
    // --- Virtual table slots ---
    // slot[ 0] @ 0x002716d0: TestQrencode::metaObject() const
    // slot[ 1] @ 0x002716e4: TestQrencode::qt_metacast(char const*)
    // slot[ 2] @ 0x00271710: TestQrencode::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x002346fc: TestQrencode::~TestQrencode()
    // slot[ 4] @ 0x002348a4: TestQrencode::~TestQrencode()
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
    // 0x002346fc (416 B) _ZN12TestQrencodeD2Ev
    //   TestQrencode::~TestQrencode();
    // 0x002346fc (416 B) _ZN12TestQrencodeD1Ev
    //   TestQrencode::~TestQrencode();
    // 0x0023489c (8 B) _ZThn8_N12TestQrencodeD1Ev
    //   non-virtual thunk to TestQrencode::~TestQrencode();
    // 0x002348a4 (18 B) _ZN12TestQrencodeD0Ev
    //   TestQrencode::~TestQrencode();
    // 0x002348b8 (8 B) _ZThn8_N12TestQrencodeD0Ev
    //   non-virtual thunk to TestQrencode::~TestQrencode();
    // 0x002348c0 (1504 B) _ZN12TestQrencodeC1EP7QWidget
    //   TestQrencode::TestQrencode(QWidget*);
    // 0x002348c0 (1504 B) _ZN12TestQrencodeC2EP7QWidget
    //   TestQrencode::TestQrencode(QWidget*);
    // 0x002716cc (2 B) _ZN12TestQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   TestQrencode::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002716d0 (20 B) _ZNK12TestQrencode10metaObjectEv
    //   TestQrencode::metaObject() const;
    // 0x002716e4 (44 B) _ZN12TestQrencode11qt_metacastEPKc
    //   TestQrencode::qt_metacast(char const*);
    // 0x00271710 (4 B) _ZN12TestQrencode11qt_metacallEN11QMetaObject4CallEiPPv
    //   TestQrencode::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char testqrencode_assert_ui_size[(sizeof(Ui_TestQrencode) == 0x08) ? 1 : -1];
typedef char testqrencode_assert_ui[(__builtin_offsetof(TestQrencode, ui) == 0x14) ? 1 : -1];
typedef char testqrencode_assert_size[(sizeof(TestQrencode) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_TESTQRENCODE_H
