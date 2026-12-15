#ifndef REBREW_SCAFFOLD_ONELABLEDIALOG_H
#define REBREW_SCAFFOLD_ONELABLEDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

#include <stddef.h>

// Stock ui type has no Ui_*::setupUi symbol: setupUi is inlined
// in ctor @0xe4acc (new 8B, widget@+0x00, label@+0x04;
// setLabelText @0xe48e0 ldr [ui,#4]). ff_batch7_ui.cpp UiLabel4 /
// ff_batch11_mainwindow.cpp UiLabel4_OneLable are offset-identical
// local views; this global Ui_OneLableDialog spelling mirrors the
// Ui_<Class> convention of DelayDialog/PrintCompleteDialog/
// TestQrencode above without claiming a separate setupUi symbol.
class Ui_OneLableDialog {
public:
    QWidget *widget; // +0x00 "widget"
    QLabel *label;   // +0x04 "label"
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d9650) & vtable (_ZTV @ 0x003d9660)
// LIBRARY audit 2026-12-15: OneLableDialog/Ui_OneLableDialog are
// first-party FUNCTION (stock oneLableDialog.cpp, setupUi inlined
// in ctor), never Qt 4.8.6 LIBRARY; Qt weak rows sourceless in toml.
class OneLableDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d95e0, super=QDialog)
public:
    // .symtab: staticMetaObject @0x3d95e0 16B .rodata sec15
    // (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26);
    // staticMetaObjectExtraData @0x3d9768 8B HIDDEN .rodata sec15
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
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x26a241} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // firmwareExe .symtab: _ZN14OneLableDialog18instOneLableDialogE
    // @0x006a1e34 4B OBJECT GLOBAL .bss sec26.
    static OneLableDialog *instOneLableDialog;
    // Sole derived member before QString message @+0x18 (ctor
    // @0xe4acc new(8) then str [this,#20] -> ui at +0x14;
    // ff_batch11_mainwindow.cpp canonical m_message spelling).
    Ui_OneLableDialog *ui; // +0x14
    QString m_message;     // +0x18 (ctor arg stored, shared_null init @0xe4b00)
    void setLabelText(QString text);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026a244: OneLableDialog::metaObject() const
    // slot[ 1] @ 0x0026a258: OneLableDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026a284: OneLableDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000e48e8: OneLableDialog::~OneLableDialog()
    // slot[ 4] @ 0x000e4ab0: OneLableDialog::~OneLableDialog()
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
    // 0x000e48e0 (8 B) _ZN14OneLableDialog12setLabelTextE7QString
    //   OneLableDialog::setLabelText(QString);
    // 0x000e48e8 (448 B) _ZN14OneLableDialogD2Ev
    //   OneLableDialog::~OneLableDialog();
    // 0x000e48e8 (448 B) _ZN14OneLableDialogD1Ev
    //   OneLableDialog::~OneLableDialog();
    // 0x000e4aa8 (8 B) _ZThn8_N14OneLableDialogD1Ev
    //   non-virtual thunk to OneLableDialog::~OneLableDialog();
    // 0x000e4ab0 (18 B) _ZN14OneLableDialogD0Ev
    //   OneLableDialog::~OneLableDialog();
    // 0x000e4ac4 (8 B) _ZThn8_N14OneLableDialogD0Ev
    //   non-virtual thunk to OneLableDialog::~OneLableDialog();
    // 0x000e4acc (1368 B) _ZN14OneLableDialogC1E7QStringP7QWidget
    //   OneLableDialog::OneLableDialog(QString, QWidget*);
    // 0x000e4acc (1368 B) _ZN14OneLableDialogC2E7QStringP7QWidget
    //   OneLableDialog::OneLableDialog(QString, QWidget*);
    // 0x0026a240 (2 B) _ZN14OneLableDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   OneLableDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026a244 (20 B) _ZNK14OneLableDialog10metaObjectEv
    //   OneLableDialog::metaObject() const;
    // 0x0026a258 (44 B) _ZN14OneLableDialog11qt_metacastEPKc
    //   OneLableDialog::qt_metacast(char const*);
    // 0x0026a284 (4 B) _ZN14OneLableDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   OneLableDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char onelable_assert_ui_size[(sizeof(Ui_OneLableDialog) == 0x08) ? 1 : -1];
typedef char onelable_assert_ui[(__builtin_offsetof(OneLableDialog, ui) == 0x14) ? 1 : -1];
typedef char onelable_assert_msg[(__builtin_offsetof(OneLableDialog, m_message) == 0x18) ? 1 : -1];
typedef char onelable_assert_size[(sizeof(OneLableDialog) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_ONELABLEDIALOG_H
