#ifndef REBREW_SCAFFOLD_UNCOMPRESSPRINT_H
#define REBREW_SCAFFOLD_UNCOMPRESSPRINT_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

namespace Ui {
struct UncompressPrint {
    QWidget *widget;       // +0x00 "widget"
    QLabel *label;         // +0x04 "label" (setupUi)
    QLabel *showMessage;   // +0x08 "showMessage" (setLabelText [ui,#8])
};
}

// TU provenance (lane-17 consolidation, re-verified 2026-12-15):
// class TU uncompressPrint.cpp (4/7) -- setLabelText @0x252714
// file-bound in ff_batch7_ui.cpp, D0
// @0x2528f0 in ff_batch7_dtors.cpp; D1/D2 @0x25271c and ctor
// @0x25290c have no toml row. Moc TU moc_uncompressPrint.cpp (4/5):
// qt_static_metacall @0x271cf4 (ff_batch7_moc.cpp, EXACT),
// metaObject @0x271cf8 (moc_meta_object.cpp), qt_metacast
// @0x271d0c (moc_metacast.cpp), qt_metacall @0x271d38
// (moc_metacall.cpp) -- keep split; distinct from UncompressDialog
// TU (uncompressDialog.cpp @0x251xxx, moc_uncompressDialog.cpp
// @0x271cac..), do not merge the VA-adjacent clusters.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e72fc) & vtable (_ZTV @ 0x003e7308)
class UncompressPrint : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7288, super=QDialog)
    // .symtab: instUncompressPrint @0x6a2550 4B .bss sec26; staticMetaObject @0x3e7288 16B .rodata sec15 (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26); qt_meta_stringdata_UncompressPrint @0x3e7298 17B, qt_meta_data_UncompressPrint @0x3e72ac 60B (0 methods).
    static UncompressPrint *instUncompressPrint;
    static const QMetaObject staticMetaObject;
    // _ZN15UncompressPrint25staticMetaObjectExtraDataE @0x3e7410 8B HIDDEN .rodata (SMO word3; Qt 4.8.6 moc extra-data block, paired with SMO @0x3e7288 16B).
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
public:
    Ui::UncompressPrint *ui; // +0x14 (ff_batch7_ui.cpp; cf. CancelDialog.h)
    UncompressPrint(QString text, QWidget *parent = 0);
    ~UncompressPrint();
    void setLabelText(QString text);
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271cf8: UncompressPrint::metaObject() const
    // slot[ 1] @ 0x00271d0c: UncompressPrint::qt_metacast(char const*)
    // slot[ 2] @ 0x00271d38: UncompressPrint::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0025271c: UncompressPrint::~UncompressPrint()
    // slot[ 4] @ 0x002528f0: UncompressPrint::~UncompressPrint()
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
    // 0x00252714 (8 B) _ZN15UncompressPrint12setLabelTextE7QString
    //   UncompressPrint::setLabelText(QString);
    // 0x0025271c (460 B) _ZN15UncompressPrintD1Ev
    //   UncompressPrint::~UncompressPrint();
    // 0x0025271c (460 B) _ZN15UncompressPrintD2Ev
    //   UncompressPrint::~UncompressPrint();
    // 0x002528e8 (8 B) _ZThn8_N15UncompressPrintD1Ev
    //   non-virtual thunk to UncompressPrint::~UncompressPrint();
    // 0x002528f0 (18 B) _ZN15UncompressPrintD0Ev
    //   UncompressPrint::~UncompressPrint();
    // 0x00252904 (8 B) _ZThn8_N15UncompressPrintD0Ev
    //   non-virtual thunk to UncompressPrint::~UncompressPrint();
    // 0x0025290c (1834 B) _ZN15UncompressPrintC2E7QStringP7QWidget
    //   UncompressPrint::UncompressPrint(QString, QWidget*);
    // 0x0025290c (1834 B) _ZN15UncompressPrintC1E7QStringP7QWidget
    //   UncompressPrint::UncompressPrint(QString, QWidget*);
    // 0x00271cf4 (2 B) _ZN15UncompressPrint18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   UncompressPrint::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271cf8 (20 B) _ZNK15UncompressPrint10metaObjectEv
    //   UncompressPrint::metaObject() const;
    // 0x00271d0c (44 B) _ZN15UncompressPrint11qt_metacastEPKc
    //   UncompressPrint::qt_metacast(char const*);
    // 0x00271d38 (4 B) _ZN15UncompressPrint11qt_metacallEN11QMetaObject4CallEiPPv
    //   UncompressPrint::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char uncompressprint_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char uncompressprint_assert_ui[( __builtin_offsetof(UncompressPrint, ui) == 0x14) ? 1 : -1];
typedef char uncompressprint_assert_ui_size[(sizeof(Ui::UncompressPrint) == 0x0c) ? 1 : -1];
typedef char uncompressprint_assert_size[(sizeof(UncompressPrint) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_UNCOMPRESSPRINT_H
