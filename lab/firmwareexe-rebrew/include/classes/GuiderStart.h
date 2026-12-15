#ifndef REBREW_SCAFFOLD_GUIDERSTART_H
#define REBREW_SCAFFOLD_GUIDERSTART_H

#include <QtGui/QWidget>
#include <QtGui/QDialog>

namespace Ui { class GuiderStart; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e08cc) & vtable (_ZTV @ 0x003e08d8)
class GuiderStart : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e07f0, super=QDialog)
public:
    // .symtab: instGuiderStart @0x6a2214 4B .bss sec26; staticMetaObject @0x3e07f0 16B .rodata; qt_meta_stringdata @0x3e0800 68B, qt_meta_data @0x3e0844 120B.
    static GuiderStart *instGuiderStart;
    static const QMetaObject staticMetaObject;
    // _ZN11GuiderStart25staticMetaObjectExtraDataE @0x3e09e0 8B HIDDEN .rodata (SMO word3;
    // Qt 4.8.6 moc extra-data block, paired with SMO @0x3e07f0 16B).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32), not void*const[2];
    // decl-only here (definition in moc TU; cf. Serial.h precedent).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall@0x26d3d5}
    // Verified layout (real Qt 4.8.6: QDialog ends +0x14, sizeof
    // 0x18): ctor @0x0018c7cc stores Ui_GuiderStart alloc at
    // [this+0x14] @0x18c7f0 (ff_batch9_moc07.cpp pins ui@+0x14,
    // sizeof==0x18; ff_batch7_ui2.cpp/ui@+0x14 canonical). No
    // further member is evidenced in ctor/dtor/slots.
    Ui::GuiderStart *ui; // +0x14
    GuiderStart(QWidget *parent = 0);
    virtual ~GuiderStart();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void on_Next_clicked();
    void on_back_clicked();
    void on_drop_clicked();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_Next_clicked()
    //   slot:   on_back_clicked()
    //   slot:   on_drop_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d3a8: GuiderStart::metaObject() const
    // slot[ 1] @ 0x0026d3dc: GuiderStart::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d408: GuiderStart::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0018c608: GuiderStart::~GuiderStart()
    // slot[ 4] @ 0x0018c7b0: GuiderStart::~GuiderStart()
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
    // 0x0018c594 (66 B) _ZN11GuiderStart15on_Next_clickedEv
    //   GuiderStart::on_Next_clicked();
    // 0x0018c5d8 (24 B) _ZN11GuiderStart15on_back_clickedEv
    //   GuiderStart::on_back_clicked();
    // 0x0018c5f0 (24 B) _ZN11GuiderStart15on_drop_clickedEv
    //   GuiderStart::on_drop_clicked();
    // 0x0018c608 (416 B) _ZN11GuiderStartD2Ev
    //   GuiderStart::~GuiderStart();
    // 0x0018c608 (416 B) _ZN11GuiderStartD1Ev
    //   GuiderStart::~GuiderStart();
    // 0x0018c7a8 (8 B) _ZThn8_N11GuiderStartD1Ev
    //   non-virtual thunk to GuiderStart::~GuiderStart();
    // 0x0018c7b0 (18 B) _ZN11GuiderStartD0Ev
    //   GuiderStart::~GuiderStart();
    // 0x0018c7c4 (8 B) _ZThn8_N11GuiderStartD0Ev
    //   non-virtual thunk to GuiderStart::~GuiderStart();
    // 0x0018c7cc (580 B) _ZN11GuiderStartC2EP7QWidget
    //   GuiderStart::GuiderStart(QWidget*);
    // 0x0018c7cc (580 B) _ZN11GuiderStartC1EP7QWidget
    //   GuiderStart::GuiderStart(QWidget*);
    // 0x0026d3a8 (20 B) _ZNK11GuiderStart10metaObjectEv
    //   GuiderStart::metaObject() const;
    // 0x0026d3bc (24 B) _ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   GuiderStart::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026d3d4 (8 B) _ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderStart::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d3dc (44 B) _ZN11GuiderStart11qt_metacastEPKc
    //   GuiderStart::qt_metacast(char const*);
    // 0x0026d408 (38 B) _ZN11GuiderStart11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderStart::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only pins (LP64 hosts widen pointers and shift offsets);
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char guiderstart_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char guiderstart_assert_ui[( __builtin_offsetof(GuiderStart, ui) == 0x14) ? 1 : -1];
typedef char guiderstart_assert_size[(sizeof(GuiderStart) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_GUIDERSTART_H
