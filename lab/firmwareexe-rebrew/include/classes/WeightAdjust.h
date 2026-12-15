#ifndef REBREW_SCAFFOLD_WEIGHTADJUST_H
#define REBREW_SCAFFOLD_WEIGHTADJUST_H

#include <QtGui/QDialog>
#include <QtCore/QTimer>

class SerialObject;
namespace Ui { class WeightAdjust; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e04dc) & vtable (_ZTV @ 0x003e04e8)
class WeightAdjust : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e0318, super=QDialog)
public:
    // _ZN12WeightAdjust16instWeightAdjustE @0x6a21f8 4B .bss sec26
    static WeightAdjust *instWeightAdjust;
    static const QMetaObject staticMetaObject; // _ZN12WeightAdjust16staticMetaObjectE @0x3e0318 16B .rodata
    static const void *const staticMetaObjectExtraData[2]; // _ZN12WeightAdjust25staticMetaObjectExtraDataE @0x3e05f0 8B .rodata sec15 {0,qt_static_metacall@0x26d2c5} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    // Verified layout (ctor 0x0018a798: ui str +0x14, m_serial
    // str +0x18 from SerialObject::getInstance, word str +0x1c,
    // QTimer new/ctor/connect/start stored +0x20; sizeof 0x24).
    // Ui::WeightAdjust (Ui_WeightAdjust::setupUi @0x18ab4c,
    // objdump-verified stores+objectNames): +0x00 widget,
    // +0x04 close, +0x08 label (QLabel; getWeightValue @0x18987c
    // ldr [ui,#8]), +0x0c H1, +0x10 H2S500, +0x14 H3S200, +0x18
    // moveUp, +0x1c moveDown, +0x20 Point, +0x24 labelM114
    // (QLabel; goMove @0x189756 ldr [ui,#36]). Canonical
    // ff_batch9_final_o2.cpp WeightAdjustUi spells label/labelM114.
    Ui::WeightAdjust *ui;   // +0x14
    SerialObject *m_serial; // +0x18
    float m_zPosition;      // +0x1c (Z: field parsed by goMove @0x1896e0/on_Point_clicked @0x18a098: QString::toFloat @0x314a0 result str [r5,#0x1c] @0x18979c in ff_batch9_final_o2.cpp; zeroed in ctor @0x18a798)
    QTimer *m_timer;        // +0x20
    WeightAdjust(QWidget *parent = 0); // _ZN12WeightAdjustC1EP7QWidget/C2 @0x0018a798
    virtual ~WeightAdjust(); // _ZN12WeightAdjustD1Ev/D2Ev @0x0018a5c4, D0 @0x0018a77c
    void on_close_clicked(); // @0x00189974 (b.w close; bound ff_batch7_ui.cpp)
    void getWeightValue();   // @0x00189850 (void slot; canonical ff_batch9_moc12.cpp)
    void on_H1_clicked();    // @0x00189978
    void goMove();           // @0x001896e0
    void on_H2S500_clicked();// @0x00189ae8
    void on_H3S200_clicked();// @0x00189c2c
    void on_moveUp_clicked();// @0x00189d70
    void on_Point_clicked(); // @0x0018a098
    void on_moveDown_clicked();// @0x0018a298
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x0026d2c4 (+ .part.0 @0x0026d28c)
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()
    //   slot:   getWeightValue()
    //   slot:   on_H1_clicked()
    //   slot:   goMove()
    //   slot:   on_H2S500_clicked()
    //   slot:   on_H3S200_clicked()
    //   slot:   on_moveUp_clicked()
    //   slot:   on_Point_clicked()
    //   slot:   on_moveDown_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d278: WeightAdjust::metaObject() const
    // slot[ 1] @ 0x0026d2cc: WeightAdjust::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d2f8: WeightAdjust::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0018a5c4: WeightAdjust::~WeightAdjust()
    // slot[ 4] @ 0x0018a77c: WeightAdjust::~WeightAdjust()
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
    // slot[58] @ 0x003e04dc: _ZTI12WeightAdjust
    // slot[59] @ 0x0018a775: non-virtual thunk to WeightAdjust::~WeightAdjust() [D1]
    // slot[60] @ 0x0018a791: non-virtual thunk to WeightAdjust::~WeightAdjust() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001896e0 (366 B) _ZN12WeightAdjust6goMoveEv
    //   WeightAdjust::goMove();
    // 0x00189850 (292 B) _ZN12WeightAdjust14getWeightValueEv
    //   WeightAdjust::getWeightValue();
    // 0x00189974 (4 B) _ZN12WeightAdjust16on_close_clickedEv
    //   WeightAdjust::on_close_clicked();
    // 0x00189978 (368 B) _ZN12WeightAdjust13on_H1_clickedEv
    //   WeightAdjust::on_H1_clicked();
    // 0x00189ae8 (324 B) _ZN12WeightAdjust17on_H2S500_clickedEv
    //   WeightAdjust::on_H2S500_clicked();
    // 0x00189c2c (324 B) _ZN12WeightAdjust17on_H3S200_clickedEv
    //   WeightAdjust::on_H3S200_clicked();
    // 0x00189d70 (808 B) _ZN12WeightAdjust17on_moveUp_clickedEv
    //   WeightAdjust::on_moveUp_clicked();
    // 0x0018a098 (512 B) _ZN12WeightAdjust16on_Point_clickedEv
    //   WeightAdjust::on_Point_clicked();
    // 0x0018a298 (812 B) _ZN12WeightAdjust19on_moveDown_clickedEv
    //   WeightAdjust::on_moveDown_clicked();
    // 0x0018a5c4 (432 B) _ZN12WeightAdjustD2Ev
    //   WeightAdjust::~WeightAdjust();
    // 0x0018a5c4 (432 B) _ZN12WeightAdjustD1Ev
    //   WeightAdjust::~WeightAdjust();
    // 0x0018a774 (8 B) _ZThn8_N12WeightAdjustD1Ev
    //   non-virtual thunk to WeightAdjust::~WeightAdjust();
    // 0x0018a77c (18 B) _ZN12WeightAdjustD0Ev
    //   WeightAdjust::~WeightAdjust();
    // 0x0018a790 (8 B) _ZThn8_N12WeightAdjustD0Ev
    //   non-virtual thunk to WeightAdjust::~WeightAdjust();
    // 0x0018a798 (948 B) _ZN12WeightAdjustC1EP7QWidget
    //   WeightAdjust::WeightAdjust(QWidget*);
    // 0x0018a798 (948 B) _ZN12WeightAdjustC2EP7QWidget
    //   WeightAdjust::WeightAdjust(QWidget*);
    // 0x0026d278 (20 B) _ZNK12WeightAdjust10metaObjectEv
    //   WeightAdjust::metaObject() const;
    // 0x0026d28c (56 B) _ZN12WeightAdjust18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   WeightAdjust::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026d2c4 (8 B) _ZN12WeightAdjust18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   WeightAdjust::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d2cc (44 B) _ZN12WeightAdjust11qt_metacastEPKc
    //   WeightAdjust::qt_metacast(char const*);
    // 0x0026d2f8 (38 B) _ZN12WeightAdjust11qt_metacallEN11QMetaObject4CallEiPPv
    //   WeightAdjust::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char wa_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char wa_assert_ui[( __builtin_offsetof(WeightAdjust, ui) == 0x14) ? 1 : -1];
typedef char wa_assert_size[(sizeof(WeightAdjust) == 0x24) ? 1 : -1];
typedef char wa_assert_serial[( __builtin_offsetof(WeightAdjust, m_serial) == 0x18) ? 1 : -1];
typedef char wa_assert_zpos[( __builtin_offsetof(WeightAdjust, m_zPosition) == 0x1c) ? 1 : -1];
typedef char wa_assert_timer[( __builtin_offsetof(WeightAdjust, m_timer) == 0x20) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_WEIGHTADJUST_H
