#ifndef REBREW_SCAFFOLD_DRAWWIDGET_H
#define REBREW_SCAFFOLD_DRAWWIDGET_H

#include <stddef.h>
#include <stdint.h>
#include <string>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtGui/QDialog>

class Ui_DrawWidget;

// Layout per print_ui.cpp canonical EXCLUDE_OBJECT (interior
// carved per updateExcludeList @0x13bbd4 / doAppExcludeObjects
// @0x13c3cc element copies, 24B alloc): string Data* ctors at
// +0x00/+0x14, two-string copy via ldmia/stmia {r0,r1} at
// +0x08/+0x0c, strb flags at +0x04/+0x10 (ldrb [elem,#4]
// @0x13bcee, [elem,#16] @0x13bcf2); dtor ff_batch9_struct_dtors.cpp
// @0x00150340. Dtor evidence: EXCLUDE_OBJECT D1 @0x150340 touches
// only [r0,#0x14] first then [r5] (+0x00), i.e. exactly two
// std::string Data* members at +0x00/+0x14; the +0x08/+0x0c pair
// is copied as one 8B block (ldmia/stmia {r0,r1}) and never
// refcounted separately, so it is one opaque 8B span, not two
// strings. Members there are named by offset only (no evidenced
// name; never guess). Ctor
// _ZN10DrawWidgetC1E5QListI14EXCLUDE_OBJECTEP7QWidget
// @0x00245b38 mangling below needs this exact name.
// Attribution: DrawWidget/EXCLUDE_OBJECT members are
// first-party; QList<EXCLUDE_OBJECT> weak instantiations
// emitted in using TUs are Qt 4.8.6 library code, not first-party.
struct EXCLUDE_OBJECT {
    std::string s_0;    // +0x00 (dtor refcount @0x150358)
    bool b_04;          // +0x04 (strb @0x13ca58/@0x13ba2a)
    uint32_t pair_08[0x02]; // +0x08..+0x0f copied as one 8B block
                           // (ldmia/stmia {r0,r1} @0x13ca48/@0x13ba1a);
                           // dtor never touches it (no string member)
    bool b_10;          // +0x10 (strb @0x13ca62/@0x13ba34)
    uint8_t reserved_11[0x03]; // +0x11..+0x13 (no access evidenced)
    std::string s_1;    // +0x14 (dtor refcount first @0x150340)
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e6e2c) & vtable (_ZTV @ 0x003e6e38)
class DrawWidget : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e6c90, super=QDialog)
    // static DrawWidget *instDrawWidget @ 0x006a250c (4B .bss, _ZN10DrawWidget14instDrawWidgetE)
public:
    // Canonical layout (ff_batch7_ui2.cpp, ctor @0x00245b38: new
    // 0x24 -> str [r4+0x14] ui, float 2.0f/1.8f -> str
    // [r4+0x18/+0x1c] m_scaleX/m_scaleY, QList assign -> str
    // [r4+0x28] m_exclude, QMutex ctor @0x245bd4 on [r4+0x2c]
    // m_mutex; on_xLeft @0x2444c4 adjusts [r0+0x20] float).
    // Real Qt 4.8.6 QList/QMutex are single-pointer (4B ARM32).
    static DrawWidget *instDrawWidget;
    static const QMetaObject staticMetaObject;
    // _ZN10DrawWidget25staticMetaObjectExtraDataE @0x003e6f40,
    // 8B OBJECT GLOBAL HIDDEN .rodata = {0,
    // qt_static_metacall @0x00271bdd}; SMO word4 @0x003e6c90+12.
    // Declared-only (ProgressDialog.h spelling).
    static const void *const staticMetaObjectExtraData[2];
    Ui_DrawWidget *ui;               // +0x14 (ctor new 0x24, str [this,#20])
    float m_scaleX;                  // +0x18 (ctor 2.0f; QPainter::scale sx)
    float m_scaleY;                  // +0x1c (ctor 1.8f; QPainter::scale sy)
    float m_x;                       // +0x20 (on_xLeft float -= 20.0f)
    float m_y;                       // +0x24 (on_yUp @0x2444fc adjusts [r0+0x24])
    QList<EXCLUDE_OBJECT> m_exclude; // +0x28 (ctor QList assign)
    QMutex m_mutex;                  // +0x2c (ctor QMutex @0x245bd4)
    DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent = 0);
    void on_close_clicked();
    void on_xInc_clicked();
    void on_xDec_clicked();
    void on_set_clicked();
    void on_xLeft_clicked();
    void on_xRight_clicked();
    void on_yUp_clicked();
    void on_yDown_clicked();
    // Virtual overrides proven by vtable slots 18/29 and .symtab
    // block below (mousePressEvent @0x00244e4c, paintEvent
    // @0x002462b0); declared-only here, bodies stay in their
    // owning first-party TU.
protected:
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public:
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()
    //   slot:   on_xInc_clicked()
    //   slot:   on_xDec_clicked()
    //   slot:   on_set_clicked()
    //   slot:   on_xLeft_clicked()
    //   slot:   on_xRight_clicked()
    //   slot:   on_yUp_clicked()
    //   slot:   on_yDown_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271b94: DrawWidget::metaObject() const
    // slot[ 1] @ 0x00271be4: DrawWidget::qt_metacast(char const*)
    // slot[ 2] @ 0x00271c10: DrawWidget::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00244820: DrawWidget::~DrawWidget()
    // slot[ 4] @ 0x002449d8: DrawWidget::~DrawWidget()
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
    // slot[18] @ 0x00244e4c: DrawWidget::mousePressEvent(QMouseEvent*)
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
    // slot[29] @ 0x002462b0: DrawWidget::paintEvent(QPaintEvent*)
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
    // 0x002444c4 (28 B) _ZN10DrawWidget16on_xLeft_clickedEv
    //   DrawWidget::on_xLeft_clicked();
    // 0x002444e0 (28 B) _ZN10DrawWidget17on_xRight_clickedEv
    //   DrawWidget::on_xRight_clicked();
    // 0x002444fc (28 B) _ZN10DrawWidget14on_yUp_clickedEv
    //   DrawWidget::on_yUp_clicked();
    // 0x00244518 (28 B) _ZN10DrawWidget16on_yDown_clickedEv
    //   DrawWidget::on_yDown_clicked();
    // 0x00244534 (334 B) _ZN10DrawWidget14on_set_clickedEv
    //   DrawWidget::on_set_clicked();
    // 0x00244684 (412 B) _ZN10DrawWidget16on_close_clickedEv
    //   DrawWidget::on_close_clicked();
    // 0x00244820 (432 B) _ZN10DrawWidgetD2Ev
    //   DrawWidget::~DrawWidget();
    // 0x00244820 (432 B) _ZN10DrawWidgetD1Ev
    //   DrawWidget::~DrawWidget();
    // 0x002449d0 (8 B) _ZThn8_N10DrawWidgetD1Ev
    //   non-virtual thunk to DrawWidget::~DrawWidget();
    // 0x002449d8 (18 B) _ZN10DrawWidgetD0Ev
    //   DrawWidget::~DrawWidget();
    // 0x002449ec (8 B) _ZThn8_N10DrawWidgetD0Ev
    //   non-virtual thunk to DrawWidget::~DrawWidget();
    // 0x002449f4 (540 B) _ZN10DrawWidget15on_xInc_clickedEv
    //   DrawWidget::on_xInc_clicked();
    // 0x00244c10 (572 B) _ZN10DrawWidget15on_xDec_clickedEv
    //   DrawWidget::on_xDec_clicked();
    // 0x00244e4c (3306 B) _ZN10DrawWidget15mousePressEventEP11QMouseEvent
    //   DrawWidget::mousePressEvent(QMouseEvent*);
    // 0x00245b38 (1910 B) _ZN10DrawWidgetC2E5QListI14EXCLUDE_OBJECTEP7QWidget
    //   DrawWidget::DrawWidget(QList<EXCLUDE_OBJECT>, QWidget*);
    // 0x00245b38 (1910 B) _ZN10DrawWidgetC1E5QListI14EXCLUDE_OBJECTEP7QWidget
    //   DrawWidget::DrawWidget(QList<EXCLUDE_OBJECT>, QWidget*);
    // 0x002462b0 (3058 B) _ZN10DrawWidget10paintEventEP11QPaintEvent
    //   DrawWidget::paintEvent(QPaintEvent*);
    // 0x00271b94 (20 B) _ZNK10DrawWidget10metaObjectEv
    //   DrawWidget::metaObject() const;
    // 0x00271ba8 (50 B) _ZN10DrawWidget18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   DrawWidget::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x00271bdc (8 B) _ZN10DrawWidget18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   DrawWidget::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271be4 (44 B) _ZN10DrawWidget11qt_metacastEPKc
    //   DrawWidget::qt_metacast(char const*);
    // 0x00271c10 (38 B) _ZN10DrawWidget11qt_metacallEN11QMetaObject4CallEiPPv
    //   DrawWidget::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (ARM32 targets only: QList/QMutex are one
// pointer word; on 64-bit hosts the sizes fail by design).
#if __SIZEOF_POINTER__ == 4
typedef char draw_assert_exclude_size[(sizeof(EXCLUDE_OBJECT) == 0x18) ? 1 : -1];
typedef char draw_assert_exclude_b04[(__builtin_offsetof(EXCLUDE_OBJECT, b_04) == 0x04) ? 1 : -1];
typedef char draw_assert_exclude_pair08[(__builtin_offsetof(EXCLUDE_OBJECT, pair_08) == 0x08) ? 1 : -1];
typedef char draw_assert_exclude_b10[(__builtin_offsetof(EXCLUDE_OBJECT, b_10) == 0x10) ? 1 : -1];
typedef char draw_assert_exclude_s1[(__builtin_offsetof(EXCLUDE_OBJECT, s_1) == 0x14) ? 1 : -1];
typedef char draw_assert_ui[(__builtin_offsetof(DrawWidget, ui) == 0x14) ? 1 : -1];
typedef char draw_assert_scaleX[(__builtin_offsetof(DrawWidget, m_scaleX) == 0x18) ? 1 : -1];
typedef char draw_assert_x[(__builtin_offsetof(DrawWidget, m_x) == 0x20) ? 1 : -1];
typedef char draw_assert_exclude[(__builtin_offsetof(DrawWidget, m_exclude) == 0x28) ? 1 : -1];
typedef char draw_assert_mutex[(__builtin_offsetof(DrawWidget, m_mutex) == 0x2c) ? 1 : -1];
typedef char draw_assert_size[(sizeof(DrawWidget) == 0x30) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_DRAWWIDGET_H
