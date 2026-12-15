#ifndef REBREW_SCAFFOLD_SETFANDIALOG_H
#define REBREW_SCAFFOLD_SETFANDIALOG_H

#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>
#include <stdint.h>

class QLabel;
class QToolButton;
class SerialObject;
// Stock Ui type is the global class ::Ui_SetFanDialog, not Ui:::
// _ZN15Ui_SetFanDialog7setupUiEP7QDialog @0x19ac20 WEAK (nm-verified);
// Ui::SetFanDialog would mangle setupUi as _ZN2Ui12SetFanDialog...
// with no binary evidence. Layout per setupUi @0x19ac20 (ctor
// @0x19a9b0 news 32B, movs r0,#32 @0x19a9c6 -> str [this,#20]
// @0x19a9d4; the 20B at @0x19accc in setupUi is a QWidget alloc, not
// this struct): 8 ptr slots +0x00..+0x1c (str [r4,#0] @0x19ace8 ..
// str [r4,#28] @0x19b1c0). All slots objdump-verified 2026-12-14
// (per-slot str + setObjectName .rodata VA + PLT ctor): +0x00
// "onePagewidget" QWidget (@0x19ace8, @0x3a6278), +0x04
// "labelChamberFan" QLabel (@0x3b3774), +0x08 "chamberFan" QLabel
// (@0x39e884), +0x0c "chamberInc" QToolButton (@0x3b3768), +0x10
// "clearFan" QLabel (@0x3bcc34), +0x14 "clearFanSwitch" QToolButton
// (@0x3bcc84), +0x18 "chamberDec" QToolButton (@0x3b375c), +0x1c
// "toolButton" QToolButton (@0x3b0674); sizeof(::Ui_SetFanDialog)
// ==0x20. setupUi decl mangles to the stock WEAK symbol; sibling
// TUs spelling Ui::SetFanDialog keep that name locally (moc TU
// offsets unchanged, all 4B ptrs) -- this header is canonical for
// the mangling.
class Ui_SetFanDialog {
public:
    QWidget *onePagewidget;      // +0x00 "onePagewidget" (QWidgetC1)
    QLabel *labelChamberFan;     // +0x04 "labelChamberFan" (QLabelC1)
    QLabel *chamberFan;          // +0x08 "chamberFan" (QLabelC1)
    QToolButton *chamberInc;     // +0x0c "chamberInc" (QToolButtonC1)
    QLabel *clearFan;            // +0x10 "clearFan" (QLabelC1)
    QToolButton *clearFanSwitch; // +0x14 "clearFanSwitch" (QToolButtonC1)
    QToolButton *chamberDec;     // +0x18 "chamberDec" (QToolButtonC1)
    QToolButton *toolButton;     // +0x1c "toolButton" (QToolButtonC1)
    void setupUi(QDialog *);
};
namespace Ui {
typedef ::Ui_SetFanDialog SetFanDialog;
} // namespace Ui

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e1b08) & vtable (_ZTV @ 0x003e1b18)
class SetFanDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e19e8, super=QDialog)
public:
    // _ZN12SetFanDialog16staticMetaObjectE @0x003e19e8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8 (16B sec26 .bss, Qt-core side), stringdata _ZL31qt_meta_stringdata_SetFanDialog
    // @0x003e19f8 (115B), data _ZL25qt_meta_data_SetFanDialog
    // @0x003e1a6c (140B: rev6, methodCount 4 = 0 signals + 4 slots), extradata
    // _ZN12SetFanDialog25staticMetaObjectExtraDataE @0x003e1c20 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN12SetFanDialog16instSetFanDialogE
    // @0x006a2294, 4B OBJECT GLOBAL sec26 (.bss) = SetFanDialog*
    // (.symtab-verified; zero-init, decl-only in this header).
    static SetFanDialog *instSetFanDialog;
    // QDialog head ends +0x14. Ctor @0x19a9d4: ui new -> [this,#20]
    // (+0x14); strb 0,[this,#24] @0x19ab34 (+0x18, sole 1B zero-init
    // in ctor, no other access in ctor/slots/ctor TU -- semantic
    // name unattested, do not guess; kept positional explicit-byte
    // (not pad_18: only +0x18 itself is evidenced, +0x19..+0x1b are
    // alignment to float); m_chamberSpeed float +0x1c (zero word
    // str [r4,#28] @0x19ab3e; on_chamberDec @0x19a3d8 ldr/str
    // [r5,#28]); m_serial SerialObject* +0x20 (str [r4,#32] @0x19ab4e
    // from SerialObject::getInstance).
    ::Ui_SetFanDialog *ui;         // +0x14 (stock ::Ui_SetFanDialog, see above)
    uint8_t m_zeroInit_18;         // +0x18 (strb 0 @0x19ab34 only; name unattested)
    uint8_t pad_19[0x1c - 0x19];   // +0x19..+0x1b (alignment to float)
    float m_chamberSpeed;          // +0x1c
    SerialObject *m_serial;        // +0x20
    SetFanDialog(QWidget *parent = 0);
    ~SetFanDialog();
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void on_clearFanSwitch_clicked();
    void on_toolButton_clicked();
    void initWidget(); // _ZN12SetFanDialog10initWidgetEv @0x19a3d0 (2B, flashforge_ui.cpp)
    // Qt4 moc trio (vtable slots 0-2 below; decl-only here, bodies
    // in moc TUs -- cf. Filament.h/CloudSliceProgressDialog.h).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // Attribution (2026-12-14, re-verified 2026-12-15): SetFanDialog::* rows are first-party
    // FUNCTION (moc-generated dispatch included), never LIBRARY.
    // initWidget @0x19a3d0 above is declared here (was only in the
    // discovered-methods comment) to match flashforge_ui.cpp.
    // Qt 4.8.6 weak/template helpers emitted by includers are
    // LIBRARY candidates for match-lib only; do not anchor them here.
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_chamberDec_clicked()
    //   slot:   on_chamberInc_clicked()
    //   slot:   on_clearFanSwitch_clicked()
    //   slot:   on_toolButton_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d984: SetFanDialog::metaObject() const
    // slot[ 1] @ 0x0026d9c0: SetFanDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d9ec: SetFanDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0019a7ec: SetFanDialog::~SetFanDialog()
    // slot[ 4] @ 0x0019a994: SetFanDialog::~SetFanDialog()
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
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI12SetFanDialog @0x003e1b08,
    // then D1 thunk _ZThn8_N12SetFanDialogD1Ev @0x0019a98d,
    // D0 thunk _ZThn8_N12SetFanDialogD0Ev @0x0019a9a9,
    // QWidget::~QWidget thunks @0x0002e6e4/@0x0002ebb8/@0x000303e8.
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x0019a3d0 (2 B) _ZN12SetFanDialog10initWidgetEv
    //   SetFanDialog::initWidget();
    // 0x0019a3d4 (4 B) _ZN12SetFanDialog21on_toolButton_clickedEv
    //   SetFanDialog::on_toolButton_clicked();
    // 0x0019a3d8 (520 B) _ZN12SetFanDialog21on_chamberDec_clickedEv
    //   SetFanDialog::on_chamberDec_clicked();
    // 0x0019a5e0 (520 B) _ZN12SetFanDialog21on_chamberInc_clickedEv
    //   SetFanDialog::on_chamberInc_clicked();
    // 0x0019a7e8 (2 B) _ZN12SetFanDialog25on_clearFanSwitch_clickedEv
    //   SetFanDialog::on_clearFanSwitch_clicked();
    // 0x0019a7ec (416 B) _ZN12SetFanDialogD1Ev
    //   SetFanDialog::~SetFanDialog();
    // 0x0019a7ec (416 B) _ZN12SetFanDialogD2Ev
    //   SetFanDialog::~SetFanDialog();
    // 0x0019a98c (8 B) _ZThn8_N12SetFanDialogD1Ev
    //   non-virtual thunk to SetFanDialog::~SetFanDialog();
    // 0x0019a994 (18 B) _ZN12SetFanDialogD0Ev
    //   SetFanDialog::~SetFanDialog();
    // 0x0019a9a8 (8 B) _ZThn8_N12SetFanDialogD0Ev
    //   non-virtual thunk to SetFanDialog::~SetFanDialog();
    // 0x0019a9b0 (624 B) _ZN12SetFanDialogC1EP7QWidget
    //   SetFanDialog::SetFanDialog(QWidget*);
    // 0x0019a9b0 (624 B) _ZN12SetFanDialogC2EP7QWidget
    //   SetFanDialog::SetFanDialog(QWidget*);
    // 0x0026d984 (20 B) _ZNK12SetFanDialog10metaObjectEv
    //   SetFanDialog::metaObject() const;
    // 0x0026d998 (30 B) _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   SetFanDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026d9b8 (8 B) _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   SetFanDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d9c0 (44 B) _ZN12SetFanDialog11qt_metacastEPKc
    //   SetFanDialog::qt_metacast(char const*);
    // 0x0026d9ec (38 B) _ZN12SetFanDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   SetFanDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char setfandialog_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char setfandialog_assert_ui[( __builtin_offsetof(SetFanDialog, ui) == 0x14) ? 1 : -1];
typedef char setfandialog_assert_zero18[( __builtin_offsetof(SetFanDialog, m_zeroInit_18) == 0x18) ? 1 : -1];
typedef char setfandialog_assert_m_chamberSpeed[( __builtin_offsetof(SetFanDialog, m_chamberSpeed) == 0x1c) ? 1 : -1];
typedef char setfandialog_assert_m_serial[( __builtin_offsetof(SetFanDialog, m_serial) == 0x20) ? 1 : -1];
typedef char setfandialog_assert_ui_size[(sizeof(::Ui_SetFanDialog) == 0x20) ? 1 : -1];
typedef char setfandialog_assert_size[(sizeof(SetFanDialog) == 0x24) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_SETFANDIALOG_H
