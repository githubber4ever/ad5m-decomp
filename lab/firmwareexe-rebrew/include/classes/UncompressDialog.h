#ifndef REBREW_SCAFFOLD_UNCOMPRESSDIALOG_H
#define REBREW_SCAFFOLD_UNCOMPRESSDIALOG_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QDialog>

namespace Ui { class UncompressDialog; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e716c) & vtable (_ZTV @ 0x003e7178)
class UncompressDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e70f8, super=QDialog)
    // static UncompressDialog *instUncompressDialog @ 0x006a253c (4B .bss, _ZN16UncompressDialog20instUncompressDialogE)
public:
    // Canonical layout (ff_batch7_ui.cpp / ff_batch7_extra.cpp):
    // real Qt 4.8.6 QDialog ends +0x14, Ui alloc stored
    // [this,#0x14] in ctor
    // _ZN16UncompressDialogC1E7QStringP7QWidget @0x00251fe8
    // (UiShowMessage8-view widget@+0/label@+4/showMessage@+8 in
    // ff_batch7_ui), plus m_obj18 at +0x18 (heap 8B QObject*
    // owned ptr: ctor new 8B @0x25251c, QObjectPrivate ctor
    // PLT @0x3172c, stored [this,#0x18] @0x25252e, used as
    // QWidget* parent arg @0x25256a; dtor vcall [obj,#0x10]
    // @0x251f06 then operator delete @0x251f08 and nulls
    // [this,#0x18] @0x251f0c) and QString m_text at +0x1c
    // (ctor stores shared_null 0x6a1598 [this,#0x1c]
    // @0x25201c; dtor refcount-release @0x251f20) -- sizeof
    // 0x20. Member names at +0x18/+0x1c sealed by offset (no
    // meta/UI name evidenced; never guess). setLabelText
    // @0x00251df0 per .symtab below. Same tail in sibling
    // UncompressPrint ctor @0x25290c ([this,#0x1c] @0x252940).
    static const QMetaObject staticMetaObject;
    // _ZN16UncompressDialog25staticMetaObjectExtraDataE
    // @0x003e7280, 8B OBJECT GLOBAL HIDDEN .rodata = {0,
    // qt_static_metacall @0x00271cad}; SMO word4 @0x003e70f8+12.
    // Declared-only (ProgressDialog.h spelling).
    static const void *const staticMetaObjectExtraData[2];
    static UncompressDialog *instUncompressDialog;
    Ui::UncompressDialog *ui; // +0x14
    QObject *m_obj18;         // +0x18 owned heap ptr (see above)
    QString m_text;           // +0x1c (ctor QString arg; sizeof 0x20)
    UncompressDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271cb0: UncompressDialog::metaObject() const
    // slot[ 1] @ 0x00271cc4: UncompressDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00271cf0: UncompressDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00251df8: UncompressDialog::~UncompressDialog()
    // slot[ 4] @ 0x00251fcc: UncompressDialog::~UncompressDialog()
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
    // 0x00251df0 (8 B) _ZN16UncompressDialog12setLabelTextE7QString
    //   UncompressDialog::setLabelText(QString);
    // 0x00251df8 (460 B) _ZN16UncompressDialogD2Ev
    //   UncompressDialog::~UncompressDialog();
    // 0x00251df8 (460 B) _ZN16UncompressDialogD1Ev
    //   UncompressDialog::~UncompressDialog();
    // 0x00251fc4 (8 B) _ZThn8_N16UncompressDialogD1Ev
    //   non-virtual thunk to UncompressDialog::~UncompressDialog();
    // 0x00251fcc (18 B) _ZN16UncompressDialogD0Ev
    //   UncompressDialog::~UncompressDialog();
    // 0x00251fe0 (8 B) _ZThn8_N16UncompressDialogD0Ev
    //   non-virtual thunk to UncompressDialog::~UncompressDialog();
    // 0x00251fe8 (1834 B) _ZN16UncompressDialogC2E7QStringP7QWidget
    //   UncompressDialog::UncompressDialog(QString, QWidget*);
    // 0x00251fe8 (1834 B) _ZN16UncompressDialogC1E7QStringP7QWidget
    //   UncompressDialog::UncompressDialog(QString, QWidget*);
    // 0x00271cac (2 B) _ZN16UncompressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   UncompressDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271cb0 (20 B) _ZNK16UncompressDialog10metaObjectEv
    //   UncompressDialog::metaObject() const;
    // 0x00271cc4 (44 B) _ZN16UncompressDialog11qt_metacastEPKc
    //   UncompressDialog::qt_metacast(char const*);
    // 0x00271cf0 (4 B) _ZN16UncompressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   UncompressDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (ARM32 targets only; fail compile on drift).
#if __SIZEOF_POINTER__ == 4
typedef char uncomp_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char uncomp_assert_ui[(__builtin_offsetof(UncompressDialog, ui) == 0x14) ? 1 : -1];
typedef char uncomp_assert_obj18[(__builtin_offsetof(UncompressDialog, m_obj18) == 0x18) ? 1 : -1];
typedef char uncomp_assert_text[(__builtin_offsetof(UncompressDialog, m_text) == 0x1c) ? 1 : -1];
typedef char uncomp_assert_size[(sizeof(UncompressDialog) == 0x20) ? 1 : -1];
typedef char uncomp_assert_inst[(sizeof(UncompressDialog::instUncompressDialog) == 4) ? 1 : -1];

#endif // __SIZEOF_POINTER__ == 4

#endif // REBREW_SCAFFOLD_UNCOMPRESSDIALOG_H
