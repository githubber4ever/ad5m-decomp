#ifndef REBREW_SCAFFOLD_CLOUDDECOMPRESSINGDIALOG_H
#define REBREW_SCAFFOLD_CLOUDDECOMPRESSINGDIALOG_H

#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

// Ui setup inlined in ctor @0x265f28: new(12) Ui at +0x14
// (str [r5,#20] @0x265f4e); stores "widget"@+0 (QWidget PLT 0x313e8,
// name @0x39e884 via movw @0x26610e), "label_title"@+4 (QLabel PLT
// 0x30cd8, name @0x3d24a8), "label_loading"@+8 (QLabel PLT 0x30cd8,
// name @0x3d2bc4). No typed Ui_* setupUi symbol exists (inlined).
struct UiCloudDecompressingDialog {
    QWidget *widget;       // +0x00 "widget"
    QLabel *label_title;   // +0x04 "label_title"
    QLabel *label_loading; // +0x08 "label_loading"
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e8214) & vtable (_ZTV @ 0x003e8220)
class CloudDecompressingDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e8190, super=QDialog)
public:
    // _ZN24CloudDecompressingDialog16staticMetaObjectE @0x003e8190,
    // 16B .rodata (super _ZN7QDialog16staticMetaObjectE); declared-only.
    static const QMetaObject staticMetaObject;
    // _ZN24CloudDecompressingDialog28instCloudDecompressingDialogE
    // @0x6a25c8, 4B OBJECT GLOBAL .bss (ctor/showDialog MOVW/MOVT;
    // canonical ff_batch8_app_helpers.cpp/ff_batch8_settings_ui.cpp).
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    // +0x14 Ui* (only derived member evidenced; sizeof 0x18 per
    // ctor alloc `movs r0,#24` @0x26666c). Real Qt QDialog ends
    // +0x14, so no pad precedes ui. (Stub-QDialog TUs keep their
    // 0x14 pad spelling; offsets identical.)
    UiCloudDecompressingDialog *ui; // +0x14
    CloudDecompressingDialog(QWidget *parent = 0);
    static void showDialog();
    static void closeDialog();
    // Stock slots 0-4 are moc virtuals (vtable comments below);
    // declared-only here, bodies live in moc TUs.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~CloudDecompressingDialog();
    // --- Virtual table slots ---
    // slot[ 0] @ 0x002722b8: CloudDecompressingDialog::metaObject() const
    // slot[ 1] @ 0x002722cc: CloudDecompressingDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x002722f8: CloudDecompressingDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00265d64: CloudDecompressingDialog::~CloudDecompressingDialog()
    // slot[ 4] @ 0x00265f0c: CloudDecompressingDialog::~CloudDecompressingDialog()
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
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e8214: _ZTI24CloudDecompressingDialog
    // slot[59] @ 0x00265f04: non-virtual thunk to CloudDecompressingDialog::~CloudDecompressingDialog() [D1]
    // slot[60] @ 0x00265f20: non-virtual thunk to CloudDecompressingDialog::~CloudDecompressingDialog() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x00265d3c (38 B) _ZN24CloudDecompressingDialog11closeDialogEv
    //   CloudDecompressingDialog::closeDialog();
    // 0x00265d64 (416 B) _ZN24CloudDecompressingDialogD2Ev
    //   CloudDecompressingDialog::~CloudDecompressingDialog();
    // 0x00265d64 (416 B) _ZN24CloudDecompressingDialogD1Ev
    //   CloudDecompressingDialog::~CloudDecompressingDialog();
    // 0x00265f04 (8 B) _ZThn8_N24CloudDecompressingDialogD1Ev
    //   non-virtual thunk to CloudDecompressingDialog::~CloudDecompressingDialog();
    // 0x00265f0c (18 B) _ZN24CloudDecompressingDialogD0Ev
    //   CloudDecompressingDialog::~CloudDecompressingDialog();
    // 0x00265f20 (8 B) _ZThn8_N24CloudDecompressingDialogD0Ev
    //   non-virtual thunk to CloudDecompressingDialog::~CloudDecompressingDialog();
    // 0x00265f28 (1840 B) _ZN24CloudDecompressingDialogC1EP7QWidget
    //   CloudDecompressingDialog::CloudDecompressingDialog(QWidget*);
    // 0x00265f28 (1840 B) _ZN24CloudDecompressingDialogC2EP7QWidget
    //   CloudDecompressingDialog::CloudDecompressingDialog(QWidget*);
    // 0x00266658 (70 B) _ZN24CloudDecompressingDialog10showDialogEv
    //   CloudDecompressingDialog::showDialog();
    // 0x002722b4 (2 B) _ZN24CloudDecompressingDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CloudDecompressingDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002722b8 (20 B) _ZNK24CloudDecompressingDialog10metaObjectEv
    //   CloudDecompressingDialog::metaObject() const;
    // 0x002722cc (44 B) _ZN24CloudDecompressingDialog11qt_metacastEPKc
    //   CloudDecompressingDialog::qt_metacast(char const*);
    // 0x002722f8 (4 B) _ZN24CloudDecompressingDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   CloudDecompressingDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char rebrew_assert_clouddecompressingdialog_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char rebrew_assert_clouddecompressingdialog_ui[( __builtin_offsetof(CloudDecompressingDialog, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_clouddecompressingdialog_size[(sizeof(CloudDecompressingDialog) == 0x18) ? 1 : -1];
typedef char rebrew_assert_clouddecompressingdialog_ui_size[(sizeof(UiCloudDecompressingDialog) == 0x0c) ? 1 : -1];
typedef char rebrew_assert_clouddecompressingdialog_ui_loading[( __builtin_offsetof(UiCloudDecompressingDialog, label_loading) == 0x08) ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_CLOUDDECOMPRESSINGDIALOG_H
