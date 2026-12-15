#ifndef REBREW_SCAFFOLD_DELAYDIALOG_H
#define REBREW_SCAFFOLD_DELAYDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <stddef.h>

// Stock ui type is global Ui_DelayDialog
// (_ZN14Ui_DelayDialog7setupUiEP7QDialog @0x18bf3c WEAK, 16B:
// widget@+0x00, close@+0x04, confirm@+0x08, label@+0x0c);
// ff_batch9_moc06.cpp UiDelayDialog / ff_batch7_ui.cpp UiLabel12
// are offset-identical local views.
class Ui_DelayDialog {
public:
    QWidget *widget;      // +0x00 "widget"
    QToolButton *close;   // +0x04 "close"
    QToolButton *confirm; // +0x08 "confirm"
    QLabel *label;        // +0x0c "label"
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e06d4) & vtable (_ZTV @ 0x003e06e0)
// LIBRARY audit 2026-12-15: DelayDialog/Ui_DelayDialog are
// first-party FUNCTION (stock delayDialog.cpp; setupUi WEAK is
// uic-generated first-party, not Qt 4.8.6 LIBRARY). Qt weak rows
// for its types live sourceless in toml (note 'Qt 4.8.6').
class DelayDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e05f8, super=QDialog)
public:
    // .symtab: staticMetaObject @0x3e05f8 16B .rodata sec15
    // (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26);
    // staticMetaObjectExtraData @0x3e07e8 8B HIDDEN .rodata sec15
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
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x26d34d} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // firmwareExe .symtab: _ZN11DelayDialog15instDelayDialogE
    // @0x006a2200 4B OBJECT GLOBAL .bss sec26 (def in
    // ff_batch9_moc06.cpp DelayDialog::instDelayDialog).
    static DelayDialog *instDelayDialog;
    // Sole derived member: ctor @0x18bce0 new(16) then
    // str [this,#20] @0x18bd02 -> ui at +0x14 (QDialog head 0x14).
    Ui_DelayDialog *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
    void on_confirm_clicked();
    void slot_delay();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()
    //   slot:   on_confirm_clicked()
    //   slot:   slot_delay()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d320: DelayDialog::metaObject() const
    // slot[ 1] @ 0x0026d354: DelayDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d380: DelayDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0018bb1c: DelayDialog::~DelayDialog()
    // slot[ 4] @ 0x0018bcc4: DelayDialog::~DelayDialog()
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
    // 0x0018b8b0 (8 B) _ZN11DelayDialog12setLabelTextE7QString
    //   DelayDialog::setLabelText(QString);
    // 0x0018b8b8 (22 B) _ZN11DelayDialog18on_confirm_clickedEv
    //   DelayDialog::on_confirm_clicked();
    // 0x0018b8d0 (584 B) _ZN11DelayDialog10slot_delayEv
    //   DelayDialog::slot_delay();
    // 0x0018bb18 (4 B) _ZN11DelayDialog16on_close_clickedEv
    //   DelayDialog::on_close_clicked();
    // 0x0018bb1c (416 B) _ZN11DelayDialogD2Ev
    //   DelayDialog::~DelayDialog();
    // 0x0018bb1c (416 B) _ZN11DelayDialogD1Ev
    //   DelayDialog::~DelayDialog();
    // 0x0018bcbc (8 B) _ZThn8_N11DelayDialogD1Ev
    //   non-virtual thunk to DelayDialog::~DelayDialog();
    // 0x0018bcc4 (18 B) _ZN11DelayDialogD0Ev
    //   DelayDialog::~DelayDialog();
    // 0x0018bcd8 (8 B) _ZThn8_N11DelayDialogD0Ev
    //   non-virtual thunk to DelayDialog::~DelayDialog();
    // 0x0018bce0 (604 B) _ZN11DelayDialogC1EP7QWidget
    //   DelayDialog::DelayDialog(QWidget*);
    // 0x0018bce0 (604 B) _ZN11DelayDialogC2EP7QWidget
    //   DelayDialog::DelayDialog(QWidget*);
    // 0x0026d320 (20 B) _ZNK11DelayDialog10metaObjectEv
    //   DelayDialog::metaObject() const;
    // 0x0026d334 (24 B) _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   DelayDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026d34c (8 B) _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   DelayDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d354 (44 B) _ZN11DelayDialog11qt_metacastEPKc
    //   DelayDialog::qt_metacast(char const*);
    // 0x0026d380 (38 B) _ZN11DelayDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   DelayDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char delay_assert_ui_size[(sizeof(Ui_DelayDialog) == 0x10) ? 1 : -1];
typedef char delay_assert_ui[(__builtin_offsetof(DelayDialog, ui) == 0x14) ? 1 : -1];
typedef char delay_assert_size[(sizeof(DelayDialog) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_DELAYDIALOG_H
