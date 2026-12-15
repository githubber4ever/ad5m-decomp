#ifndef REBREW_SCAFFOLD_WAITTEMPARRIVE_H
#define REBREW_SCAFFOLD_WAITTEMPARRIVE_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QDialog>

class SerialObject;
namespace Ui { class WaitTempArrive; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003df7bc) & vtable (_ZTV @ 0x003df7c8)
class WaitTempArrive : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003df6e0, super=QDialog)
public:
    // _ZN14WaitTempArrive16staticMetaObjectE @0x003df6e0, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL33qt_meta_stringdata_WaitTempArrive
    // @0x003df6f0 (61B), data _ZL27qt_meta_data_WaitTempArrive
    // @0x003df730 (120B: rev6, methodCount 3 = 0 signals + 3 slots),
    // extradata _ZN14WaitTempArrive25staticMetaObjectExtraDataE @0x003df8d0 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN14WaitTempArrive25staticMetaObjectExtraDataE @0x003df8d0,
    // 8B OBJECT GLOBAL HIDDEN .rodata = {0, qt_static_metacall
    // @0x0026ce81} (nm --print-size; Qt 4.8.6 moc extra-data block,
    // paired with SMO @0x003df6e0 16B). Real type per Qt 4.8.6
    // qobjectdefs.h is QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32; cf. ff_batch9_moc03.cpp
    // precedent) -- the former `void *const[2]` spelling
    // misstated the type. Decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN14WaitTempArrive18instWaitTempArriveE
    // @0x006a21a4, 4B OBJECT GLOBAL sec26 (.bss) = WaitTempArrive*
    // (.symtab-verified skeleton decl; zero-init, decl-only here).
    static WaitTempArrive *instWaitTempArrive;
    // Verified layout (canonical ff_batch11_dialogs.cpp
    // WaitTempArrive): QDialog ends +0x14; ui@+0x14, m_serial@+0x18
    // (slot_move @0x17f57c homeManager/sendGcodeCmd); sizeof 0x1c.
    Ui::WaitTempArrive *ui; // +0x14
    SerialObject *m_serial; // +0x18
    // Ctor/dtor/metaObject/qt_metacast/qt_metacall in .symtab
    // (_ZN14WaitTempArriveC1EP7QWidget @0x17fbe8,
    // D1Ev/D0Ev @0x17fa24/0x17fbcc, metaObject @0x26ce54,
    // qt_metacast @0x26ce88, qt_metacall @0x26ceb4); decl-only
    // here (bodies in canonical TUs).
    WaitTempArrive(QWidget *parent = 0);
    virtual ~WaitTempArrive();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x0026ce80 (8B; .part.0 @0x0026ce68)
    void on_close_clicked();
    void slot_move();
    void slot_timer();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()
    //   slot:   slot_timer()
    //   slot:   slot_move()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026ce54: WaitTempArrive::metaObject() const
    // slot[ 1] @ 0x0026ce88: WaitTempArrive::qt_metacast(char const*)
    // slot[ 2] @ 0x0026ceb4: WaitTempArrive::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0017fa24: WaitTempArrive::~WaitTempArrive()
    // slot[ 4] @ 0x0017fbcc: WaitTempArrive::~WaitTempArrive()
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
    // slot[58] @ 0x003df7bc: _ZTI14WaitTempArrive
    // slot[59] @ 0x0017fbc4: non-virtual thunk to WaitTempArrive::~WaitTempArrive() [D1]
    // slot[60] @ 0x0017fbe0: non-virtual thunk to WaitTempArrive::~WaitTempArrive() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x0017f57c (362 B) _ZN14WaitTempArrive9slot_moveEv
    //   WaitTempArrive::slot_move();
    // 0x0017f6e8 (602 B) _ZN14WaitTempArrive10slot_timerEv
    //   WaitTempArrive::slot_timer();
    // 0x0017f944 (224 B) _ZN14WaitTempArrive16on_close_clickedEv
    //   WaitTempArrive::on_close_clicked();
    // 0x0017fa24 (416 B) _ZN14WaitTempArriveD2Ev
    //   WaitTempArrive::~WaitTempArrive();
    // 0x0017fa24 (416 B) _ZN14WaitTempArriveD1Ev
    //   WaitTempArrive::~WaitTempArrive();
    // 0x0017fbc4 (8 B) _ZThn8_N14WaitTempArriveD1Ev
    //   non-virtual thunk to WaitTempArrive::~WaitTempArrive();
    // 0x0017fbcc (18 B) _ZN14WaitTempArriveD0Ev
    //   WaitTempArrive::~WaitTempArrive();
    // 0x0017fbe0 (8 B) _ZThn8_N14WaitTempArriveD0Ev
    //   non-virtual thunk to WaitTempArrive::~WaitTempArrive();
    // 0x0017fbe8 (640 B) _ZN14WaitTempArriveC1EP7QWidget
    //   WaitTempArrive::WaitTempArrive(QWidget*);
    // 0x0017fbe8 (640 B) _ZN14WaitTempArriveC2EP7QWidget
    //   WaitTempArrive::WaitTempArrive(QWidget*);
    // 0x0026ce54 (20 B) _ZNK14WaitTempArrive10metaObjectEv
    //   WaitTempArrive::metaObject() const;
    // 0x0026ce68 (24 B) _ZN14WaitTempArrive18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   WaitTempArrive::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026ce80 (8 B) _ZN14WaitTempArrive18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   WaitTempArrive::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026ce88 (44 B) _ZN14WaitTempArrive11qt_metacastEPKc
    //   WaitTempArrive::qt_metacast(char const*);
    // 0x0026ceb4 (38 B) _ZN14WaitTempArrive11qt_metacallEN11QMetaObject4CallEiPPv
    //   WaitTempArrive::qt_metacall(QMetaObject::Call, int, void**);
};
// ILP32-only pins (LP64 hosts widen pointers; cf. SetFanDialog.h).
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char waittemp_assert_qobject_head[(sizeof(QObject) == 8) ? 1 : -1];
typedef char waittemp_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char waittemp_assert_ui[( __builtin_offsetof(WaitTempArrive, ui) == 0x14) ? 1 : -1];
typedef char waittemp_assert_serial[( __builtin_offsetof(WaitTempArrive, m_serial) == 0x18) ? 1 : -1];
typedef char waittemp_assert_size[(sizeof(WaitTempArrive) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_WAITTEMPARRIVE_H
