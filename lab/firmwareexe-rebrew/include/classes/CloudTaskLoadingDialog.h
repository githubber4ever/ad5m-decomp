#ifndef REBREW_SCAFFOLD_CLOUDTASKLOADINGDIALOG_H
#define REBREW_SCAFFOLD_CLOUDTASKLOADINGDIALOG_H

// Consolidation note (2026-12-14): QDialog TU (cloudTaskLoadingDialog.cpp
// STT_FILE). Bodies are split across batch TUs, not one TU here:
// qt_static_metacall @0x0027226c EXACT in ff_batch7_moc.cpp,
// metaObject @0x00272270 RELOC in moc_meta_object.cpp, qt_metacast
// @0x00272284 RELOC in moc_metacast.cpp, qt_metacall @0x002722b0
// RELOC in moc_metacall.cpp, D0 @0x00265624 RELOC in
// ff_batch7_dtors.cpp, secondary thunks @0x0026561c/@0x00265638
// RELOC in ff_batch9_qwidget_thunks.cpp; D1/D2 @0x00265474 (424 B)
// and C1/C2 @0x00265640 (1788 B) have no source binding yet
// (firstparty-matching lane). Header stays scaffold-only.
// Stock Ui_CloudTaskLoadingDialog (setupUi inlined in ctor
// @0x00265640): new(12) @0x265658 -> three pointer slots, ctor
// stores @0x265836/@0x2658da/@0x2659ae, setObjectName strings
// "widget" @0x39e884 (QWidget C1 0x313e8 @0x26582e),
// "label_text" @0x3d2b18 (QLabel C1 0x30cd8 @0x2658d2),
// "label" @0x39ed8c (QLabel C1 @0x2659a6). No Ui_* setupUi symbol
// in .symtab (inlined only).
#include <stddef.h>
#include <stdint.h>
#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

class Ui_CloudTaskLoadingDialog {
public:
    QWidget *widget;     // +0x00 "widget"
    QLabel *label_text;  // +0x04 "label_text"
    QLabel *label;       // +0x08 "label"
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e8070, 12B OBJECT GLOBAL sec15 .rodata) & vtable (_ZTV @ 0x003e8080, 264B OBJECT GLOBAL sec15 .rodata: primary 57 slots + secondary +8 group below)
class CloudTaskLoadingDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7ff0, super=QDialog via _ZN7QDialog16staticMetaObjectE @ 0x006a14c8 16B .bss; qt_meta_stringdata_CloudTaskLoadingDialog @ 0x003e8000 24B LOCAL .rodata, qt_meta_data_CloudTaskLoadingDialog @ 0x003e8018 60B LOCAL .rodata; 0 signals/0 slots per qt4-metaobjects.json)
public:
    // _ZN22CloudTaskLoadingDialog16staticMetaObjectE @0x003e7ff0, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL41qt_meta_stringdata_CloudTaskLoadingDialog
    // @0x003e8000 (24B), data _ZL35qt_meta_data_CloudTaskLoadingDialog
    // @0x003e8018 (60B), extradata
    // _ZN22CloudTaskLoadingDialog25staticMetaObjectExtraDataE @0x003e8188 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN22CloudTaskLoadingDialog26instCloudTaskLoadingDialogE
    // @0x006a25c4, 4B OBJECT GLOBAL sec26 (.bss) = CloudTaskLoadingDialog*
    // (.symtab-verified; zero-init, decl-only in this header).
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
    // QDialog head ends +0x14; ctor @0x265640 news Ui (12B) ->
    // str [this,#0x14] @0x26566a (ff_batch11_mainwindow.cpp
    // CloudTaskLoadingDialog: ui +0x14, padTail preserves sizeof
    // 0x1c, no second derived field evidenced in ctor/dtor).
    // Allocation @0x5b8de `movs r0,#28` before C1 @0x265640 proves
    // sizeof==0x1c (stripped caller; GuiderPrintState allocates
    // 24 at @0x44a68 by contrast), so the tail word is spelled
    // here as in ff_batch11_mainwindow.cpp (was missing: this
    // header yielded sizeof 0x18).
    Ui_CloudTaskLoadingDialog *ui; // +0x14
    uint8_t padTail[0x1c - 0x18];   // +0x18..+0x1c (sizeof pin)
    CloudTaskLoadingDialog(QWidget *parent = 0);
    ~CloudTaskLoadingDialog();
    // Qt4 moc trio redeclared (vtable slots 0-2; bodies in
    // moc_meta_object/moc_metacast/moc_metacall TUs -- without
    // these a vtable-emitting includer inherits QDialog slots).
    // qt_static_metacall @0x27226c (2B EXACT) dispatches 0 methods
    // per qt_meta_data_CloudTaskLoadingDialog @0x3e8018 (60B).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00272270: CloudTaskLoadingDialog::metaObject() const
    // slot[ 1] @ 0x00272284: CloudTaskLoadingDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x002722b0: CloudTaskLoadingDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00265474: CloudTaskLoadingDialog::~CloudTaskLoadingDialog()
    // slot[ 4] @ 0x00265624: CloudTaskLoadingDialog::~CloudTaskLoadingDialog()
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
    // --- Secondary vtable group (+8, QWidget/QPaintDevice, offset-to-top -8 @ 0x003e816c) ---
    // slot[0] @ 0x0026561c: _ZThn8_N22CloudTaskLoadingDialogD1Ev (non-virtual thunk to CloudTaskLoadingDialog::~CloudTaskLoadingDialog())
    // slot[1] @ 0x00265638: _ZThn8_N22CloudTaskLoadingDialogD0Ev (non-virtual thunk to CloudTaskLoadingDialog::~CloudTaskLoadingDialog())
    // slot[2] @ 0x0002e6e4: _ZThn8_NK7QWidget7devTypeEv (UND thunk to QWidget::devType() const)
    // slot[3] @ 0x0002ebb8: _ZThn8_NK7QWidget11paintEngineEv (UND thunk to QWidget::paintEngine() const)
    // slot[4] @ 0x000303e8: _ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE (UND thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const)

    // --- Discovered methods (.symtab) ---
    // 0x00265474 (424 B) _ZN22CloudTaskLoadingDialogD1Ev
    //   CloudTaskLoadingDialog::~CloudTaskLoadingDialog();
    // 0x00265474 (424 B) _ZN22CloudTaskLoadingDialogD2Ev
    //   CloudTaskLoadingDialog::~CloudTaskLoadingDialog();
    // 0x0026561c (8 B) _ZThn8_N22CloudTaskLoadingDialogD1Ev
    //   non-virtual thunk to CloudTaskLoadingDialog::~CloudTaskLoadingDialog();
    // 0x00265624 (18 B) _ZN22CloudTaskLoadingDialogD0Ev
    //   CloudTaskLoadingDialog::~CloudTaskLoadingDialog();
    // 0x00265638 (8 B) _ZThn8_N22CloudTaskLoadingDialogD0Ev
    //   non-virtual thunk to CloudTaskLoadingDialog::~CloudTaskLoadingDialog();
    // 0x00265640 (1788 B) _ZN22CloudTaskLoadingDialogC2EP7QWidget
    //   CloudTaskLoadingDialog::CloudTaskLoadingDialog(QWidget*);
    // 0x00265640 (1788 B) _ZN22CloudTaskLoadingDialogC1EP7QWidget
    //   CloudTaskLoadingDialog::CloudTaskLoadingDialog(QWidget*);
    // 0x0027226c (2 B) _ZN22CloudTaskLoadingDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CloudTaskLoadingDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00272270 (20 B) _ZNK22CloudTaskLoadingDialog10metaObjectEv
    //   CloudTaskLoadingDialog::metaObject() const;
    // 0x00272284 (44 B) _ZN22CloudTaskLoadingDialog11qt_metacastEPKc
    //   CloudTaskLoadingDialog::qt_metacast(char const*);
    // 0x002722b0 (4 B) _ZN22CloudTaskLoadingDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   CloudTaskLoadingDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset pins (fail compile on drift; emit no code): ui str
// [this,#0x14] @0x26566a, alloc 28 @0x5b8de, Ui stores
// @0x265836/@0x2658da/@0x2659ae. Spelled offsetof (identical
// constant; -Winvalid-offsetof still fires on polymorphic type).
typedef char cloudtask_assert_ui[(offsetof(CloudTaskLoadingDialog, ui) == 0x14) ? 1 : -1];
typedef char cloudtask_assert_size[(sizeof(CloudTaskLoadingDialog) == 0x1c) ? 1 : -1];
typedef char cloudtask_assert_ui_widget[(offsetof(Ui_CloudTaskLoadingDialog, widget) == 0x00) ? 1 : -1];
typedef char cloudtask_assert_ui_label_text[(offsetof(Ui_CloudTaskLoadingDialog, label_text) == 0x04) ? 1 : -1];
typedef char cloudtask_assert_ui_label[(offsetof(Ui_CloudTaskLoadingDialog, label) == 0x08) ? 1 : -1];
typedef char cloudtask_assert_ui_size[(sizeof(Ui_CloudTaskLoadingDialog) == 12) ? 1 : -1];

#endif // REBREW_SCAFFOLD_CLOUDTASKLOADINGDIALOG_H
