#ifndef REBREW_SCAFFOLD_MAKEIMG_H
#define REBREW_SCAFFOLD_MAKEIMG_H

#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

// Canonical Ui_MakeImg: ctor @0x1a8ac0 movs #4 (Ui alloc) then
// str [r4,#0x14] @0x1a8ae4 -- a single pointer slot, filled
// inlined in the ctor (no Ui_MakeImg::setupUi symbol in
// .symtab): operator new(20) @0x1a8c90, QWidgetTextControl
// (PLT 0x313e8) ctor(parent=this) @0x1a8c9a, str [ui,#0]
// @0x1a8ca2, setObjectName("widget" @0x39e884) @0x1a8cb6.
// The earlier "never constructed/dereferenced" note was wrong:
// the ctor @0x1a8bde ldr [r4,#0x14] load is the second use of
// the slot; the construct/deref above is the first. 4B slot,
// layout unchanged.
class Ui_MakeImg {
public:
    QWidget *widget; // +0x00 "widget" (ctor PLT 0x313e8 @0x1a8c9a,
                     // str [r5,#0] @0x1a8ca2, name @0x39e884)
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e3144) & vtable (_ZTV @ 0x003e3150)
class MakeImg : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e30e0, super=QDialog)
public:
    // .symtab: instMakeImg @0x6a22c8 4B .bss sec26; staticMetaObject @0x3e30e0 16B .rodata sec15; qt_meta_stringdata @0x3e30f0 9B, qt_meta_data @0x3e30fc 60B.
    static MakeImg *instMakeImg;
    static const QMetaObject staticMetaObject;
    // _ZN7MakeImg25staticMetaObjectExtraDataE @0x3e3258 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x26dfc1} (SMO word3 @0x3e30e0+12; canonical ProgressDialog/Serial spelling, lone void* typed it 4B).
    static const void *const staticMetaObjectExtraData[2];
    // QDialog head ends +0x14: ctor @0x1a8ac0 str [r4,#0x14] after
    // movs #4 Ui alloc @0x1a8ae0. Sole member (no other store in
    // ctor @0x1a8ac0 / dtor @0x1a88fc).
    Ui_MakeImg *ui; // +0x14
    MakeImg(QWidget *parent = 0);
    ~MakeImg();
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026dfc4: MakeImg::metaObject() const
    // slot[ 1] @ 0x0026dfd8: MakeImg::qt_metacast(char const*)
    // slot[ 2] @ 0x0026e004: MakeImg::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001a88fc: MakeImg::~MakeImg()
    // slot[ 4] @ 0x001a8aa4: MakeImg::~MakeImg()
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
    // 264B _ZTV @0x3e3150 = 2 header words + 57 primary slots + 7-word
    // secondary (QWidget subobject, offset -8) group; slots[57+] below
    // verified against raw .rodata words (classes-rtti.json lists
    // primary slots only). Thunk targets already in Discovered below.
    // sec hdr    @ 0x003e323c: -8 (0xfffffff8), ZTI @0x003e3144
    // sec slot[0] @ 0x001a8a9c: non-virtual thunk to MakeImg::~MakeImg() (D1, _ZThn8_N7MakeImgD1Ev)
    // sec slot[1] @ 0x001a8ab8: non-virtual thunk to MakeImg::~MakeImg() (D0, _ZThn8_N7MakeImgD0Ev)
    // sec slot[2] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const (_ZThn8_NK7QWidget7devTypeEv)
    // sec slot[3] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const (_ZThn8_NK7QWidget11paintEngineEv)
    // sec slot[4] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const (_ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE)

    // --- Discovered methods (.symtab) ---
    // 0x001a88fc (416 B) _ZN7MakeImgD1Ev
    //   MakeImg::~MakeImg();
    // 0x001a88fc (416 B) _ZN7MakeImgD2Ev
    //   MakeImg::~MakeImg();
    // 0x001a8a9c (8 B) _ZThn8_N7MakeImgD1Ev
    //   non-virtual thunk to MakeImg::~MakeImg();
    // 0x001a8aa4 (18 B) _ZN7MakeImgD0Ev
    //   MakeImg::~MakeImg();
    // 0x001a8ab8 (8 B) _ZThn8_N7MakeImgD0Ev
    //   non-virtual thunk to MakeImg::~MakeImg();
    // 0x001a8ac0 (1020 B) _ZN7MakeImgC2EP7QWidget
    //   MakeImg::MakeImg(QWidget*);
    // 0x001a8ac0 (1020 B) _ZN7MakeImgC1EP7QWidget
    //   MakeImg::MakeImg(QWidget*);
    // 0x0026dfc0 (2 B) _ZN7MakeImg18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   MakeImg::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026dfc4 (20 B) _ZNK7MakeImg10metaObjectEv
    //   MakeImg::metaObject() const;
    // 0x0026dfd8 (44 B) _ZN7MakeImg11qt_metacastEPKc
    //   MakeImg::qt_metacast(char const*);
    // 0x0026e004 (4 B) _ZN7MakeImg11qt_metacallEN11QMetaObject4CallEiPPv
    //   MakeImg::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt 4.8.6 bases; fail compile on drift).
typedef char makeimg_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char makeimg_assert_ui[( __builtin_offsetof(MakeImg, ui) == 0x14) ? 1 : -1];
typedef char makeimg_assert_size[(sizeof(MakeImg) == 0x18) ? 1 : -1];
typedef char makeimg_assert_ui_size[(sizeof(Ui_MakeImg) == 0x04) ? 1 : -1];
typedef char makeimg_assert_ui_widget[( __builtin_offsetof(Ui_MakeImg, widget) == 0x00) ? 1 : -1];

#endif // REBREW_SCAFFOLD_MAKEIMG_H
