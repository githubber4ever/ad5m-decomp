#ifndef REBREW_SCAFFOLD_PRINTCOMPLETEDIALOG_H
#define REBREW_SCAFFOLD_PRINTCOMPLETEDIALOG_H

#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <stddef.h>

// Stock ui type is global Ui_PrintCompleteDialog
// (_ZN22Ui_PrintCompleteDialog7setupUiEP7QDialog @0xd18dc WEAK,
// 24B): widget@+0x00 (QWidget ctor PLT 0x313e8, "widget"
// @0x39e884), title@+0x04 (QLabel ctor PLT 0x30cd8, "title"
// @0x398a84), close@+0x08 (QToolButton ctor PLT 0x2efc8, "close"
// @0x39c19c), confirm@+0x0c (QToolButton, "confirm" @0x3a9468),
// label@+0x10 (QLabel, "label" @0x39ed8c), next@+0x14
// (QToolButton, "next" @0x3aa074) -- store [r4,#off] immediately
// before QObject::setObjectName in setupUi @0xd18dc.
class Ui_PrintCompleteDialog {
public:
    QWidget *widget;     // +0x00 "widget"
    QLabel *title;       // +0x04 "title" (QLabel ctor @0xd1a36)
    QToolButton *close;  // +0x08 "close" (QToolButton ctor @0xd1b0e)
    QToolButton *confirm; // +0x0c "confirm"
    QLabel *label;       // +0x10 "label" (QLabel ctor @0xd1c58)
    QToolButton *next;   // +0x14 "next"
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d88bc) & vtable (_ZTV @ 0x003d88c8)
// LIBRARY audit 2026-12-15: PrintCompleteDialog/Ui_ are first-party
// FUNCTION (stock printCompleteDialog.cpp; setupUi WEAK is uic
// first-party, not Qt 4.8.6 LIBRARY; Qt weak rows sourceless in toml).
class PrintCompleteDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d8768, super=QDialog)
public:
    // .symtab: staticMetaObject @0x3d8768 16B .rodata sec15
    // (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26);
    // staticMetaObjectExtraData @0x3d89d0 8B HIDDEN .rodata sec15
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
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x2699e9} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // firmwareExe .symtab: _ZN19PrintCompleteDialog23instPrintCompleteDialogE
    // @0x006a1de8 4B OBJECT GLOBAL .bss sec26.
    static PrintCompleteDialog *instPrintCompleteDialog;
    // Sole derived member: ctor @0xd1684 new(24) then
    // str [this,#20] -> ui at +0x14 (QDialog head 0x14).
    Ui_PrintCompleteDialog *ui; // +0x14
    // Declared signals (.symtab _ZN19PrintCompleteDialog11sig_confirmEv
    // @0x269a38, 8sig_next @0x269a48, 9sig_close @0x269a58; moc emitters
    // in moc_ui_signals.cpp; on_*_clicked bodies call them,
    // printer_dialogs.cpp @0xd146c..). Decl-only here (no includer).
    void sig_confirm();
    void sig_next();
    void sig_close();
    void on_confirm_clicked();
    void on_next_clicked();
    void on_close_clicked();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_confirm()
    //   signal: sig_next()
    //   signal: sig_close()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_confirm_clicked()
    //   slot:   on_next_clicked()
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002699d4: PrintCompleteDialog::metaObject() const
    // slot[ 1] @ 0x00269a68: PrintCompleteDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00269a94: PrintCompleteDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000d14c0: PrintCompleteDialog::~PrintCompleteDialog()
    // slot[ 4] @ 0x000d1668: PrintCompleteDialog::~PrintCompleteDialog()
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
    // 0x000d146c (28 B) _ZN19PrintCompleteDialog18on_confirm_clickedEv
    //   PrintCompleteDialog::on_confirm_clicked();
    // 0x000d1488 (28 B) _ZN19PrintCompleteDialog15on_next_clickedEv
    //   PrintCompleteDialog::on_next_clicked();
    // 0x000d14a4 (28 B) _ZN19PrintCompleteDialog16on_close_clickedEv
    //   PrintCompleteDialog::on_close_clicked();
    // 0x000d14c0 (416 B) _ZN19PrintCompleteDialogD2Ev
    //   PrintCompleteDialog::~PrintCompleteDialog();
    // 0x000d14c0 (416 B) _ZN19PrintCompleteDialogD1Ev
    //   PrintCompleteDialog::~PrintCompleteDialog();
    // 0x000d1660 (8 B) _ZThn8_N19PrintCompleteDialogD1Ev
    //   non-virtual thunk to PrintCompleteDialog::~PrintCompleteDialog();
    // 0x000d1668 (18 B) _ZN19PrintCompleteDialogD0Ev
    //   PrintCompleteDialog::~PrintCompleteDialog();
    // 0x000d167c (8 B) _ZThn8_N19PrintCompleteDialogD0Ev
    //   non-virtual thunk to PrintCompleteDialog::~PrintCompleteDialog();
    // 0x000d1684 (600 B) _ZN19PrintCompleteDialogC1EP7QWidget7QString
    //   PrintCompleteDialog::PrintCompleteDialog(QWidget*, QString);
    // 0x000d1684 (600 B) _ZN19PrintCompleteDialogC2EP7QWidget7QString
    //   PrintCompleteDialog::PrintCompleteDialog(QWidget*, QString);
    // 0x002699d4 (20 B) _ZNK19PrintCompleteDialog10metaObjectEv
    //   PrintCompleteDialog::metaObject() const;
    // 0x002699e8 (78 B) _ZN19PrintCompleteDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   PrintCompleteDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269a38 (16 B) _ZN19PrintCompleteDialog11sig_confirmEv
    //   PrintCompleteDialog::sig_confirm();
    // 0x00269a48 (16 B) _ZN19PrintCompleteDialog8sig_nextEv
    //   PrintCompleteDialog::sig_next();
    // 0x00269a58 (16 B) _ZN19PrintCompleteDialog9sig_closeEv
    //   PrintCompleteDialog::sig_close();
    // 0x00269a68 (44 B) _ZN19PrintCompleteDialog11qt_metacastEPKc
    //   PrintCompleteDialog::qt_metacast(char const*);
    // 0x00269a94 (48 B) _ZN19PrintCompleteDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   PrintCompleteDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char printcomplete_assert_ui_size[(sizeof(Ui_PrintCompleteDialog) == 0x18) ? 1 : -1];
typedef char printcomplete_assert_ui[(__builtin_offsetof(PrintCompleteDialog, ui) == 0x14) ? 1 : -1];
typedef char printcomplete_assert_size[(sizeof(PrintCompleteDialog) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_PRINTCOMPLETEDIALOG_H
