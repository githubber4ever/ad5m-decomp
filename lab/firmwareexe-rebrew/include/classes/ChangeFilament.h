#ifndef REBREW_SCAFFOLD_CHANGEFILAMENT_H
#define REBREW_SCAFFOLD_CHANGEFILAMENT_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QWidget>
#include <stdint.h>

class SerialObject;
namespace Ui { class ChangeFilament; }
#ifndef REBREW_FILAMENT_TYPE_DEFINED
#define REBREW_FILAMENT_TYPE_DEFINED
enum Filament_Type {
    Filament_Type_0 = 0, Filament_Type_1 = 1, Filament_Type_2 = 2,
    Filament_Type_3 = 3, Filament_Type_4 = 4, Filament_Type_5 = 5,
    Filament_Type_6 = 6, Filament_Type_7 = 7, Filament_Type_8 = 8,
    Filament_Type_9 = 9, Filament_Type_10 = 10, Filament_Type_11 = 11,
    Filament_Type_12 = 12
};
#endif

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e2dc0) & vtable (_ZTV @ 0x003e2dd0)
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): ChangeFilament/Ui_ChangeFilament are
// first-party FUNCTION (stock changeFilament.cpp; bodies in ff_batch11_dialogs.cpp), never
// LIBRARY. Qt 4.8.6 weak/template LIBRARY rows emitted for its signal types live sourceless in
// toml (note 'Qt 4.8.6'); toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0) touch none of this class's VAs.
class ChangeFilament : public QWidget /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e2c00, super=QWidget)
public:
    static ChangeFilament *instChangeFilament; // nm-verified singleton (see tail note)
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    Ui::ChangeFilament *ui;     // +0x14
    QTimer *m_timer;            // +0x18
    SerialObject *m_serial;     // +0x1c
    int m_targetTemp;           // +0x20 (ctor store)
    int m_retryCount;           // +0x24 (doLoadProgress ++,>2)
    int m_elapsedSec;           // +0x28 (doLoadProgress ++/s, >0x190/>0x258)
    bool m_isIdle;              // +0x2c
    uint8_t pad_2d[0x34 - 0x2d]; // +0x2d..+0x33
    Filament_Type m_filType;    // +0x34 (showFilamentType store; Load has m_state here)
    int m_state;                // +0x38
    int m_extrudeAmount;        // +0x3c (showFilamentType per-type)
    int m_feedRate;             // +0x40 (=0x12c; "G1 E300 F" @0x1a5fd6)

    void showFilamentType(Filament_Type type, bool flag);
    void initWidget();
    void moveCenter();
    void closeWidget();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   closeWidget()
    //   slot:   doLoadProgress()
    //   slot:   on_close_clicked()
    //   slot:   moveCenter()
    //   slot:   on_showFilamentType_clicked()
    //   slot:   confirmType(Filament_Type,int)
    //   slot:   on_start_clicked()
    //   slot:   on_again_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026de8c: ChangeFilament::metaObject() const
    // slot[ 1] @ 0x0026dedc: ChangeFilament::qt_metacast(char const*)
    // slot[ 2] @ 0x0026df08: ChangeFilament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001a6ab4: ChangeFilament::~ChangeFilament()
    // slot[ 4] @ 0x001a6c98: ChangeFilament::~ChangeFilament()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00030cb4: QWidget::setVisible(bool)
    // slot[14] @ 0x0002f938: QWidget::sizeHint() const
    // slot[15] @ 0x0002f9a8: QWidget::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x0002f1f0: QWidget::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0002fb58: QWidget::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031280: QWidget::closeEvent(QCloseEvent*)
    // slot[33] @ 0x00030a98: QWidget::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x0002e8c4: QWidget::showEvent(QShowEvent*)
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
    // Secondary QPaintDevice vtable (offset-to-top -8, for the
    // QWidget subobject at +8; _ZTV14ChangeFilament @0x003e2dd0
    // 252B OBJECT sec15 (.rodata) = 8B header + 54 primary +
    // 8B secondary header @ _ZTV+0xe0 + 5 entries @ _ZTV+0xe8):
    // slot[54] @ 0xfffffff8: <secondary vtable: offset-to-top -8>
    // slot[55] @ 0x003e2dc0: _ZTI14ChangeFilament
    // slot[56] @ 0x001a6c90: non-virtual thunk to ChangeFilament::~ChangeFilament() [D1] (_ZThn8_N14ChangeFilamentD1Ev)
    // slot[57] @ 0x001a6cac: non-virtual thunk to ChangeFilament::~ChangeFilament() [D0] (_ZThn8_N14ChangeFilamentD0Ev)
    // slot[58] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[59] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[60] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001a5800 (1384 B) _ZN14ChangeFilament16showFilamentTypeE13Filament_Typeb
    //   ChangeFilament::showFilamentType(Filament_Type, bool);
    // 0x001a5d68 (378 B) _ZN14ChangeFilament10initWidgetEv
    //   ChangeFilament::initWidget();
    // 0x001a5ee4 (1676 B) _ZN14ChangeFilament14doLoadProgressEv
    //   ChangeFilament::doLoadProgress();
    // 0x001a6570 (380 B) _ZN14ChangeFilament11closeWidgetEv
    //   ChangeFilament::closeWidget();
    // 0x001a66ec (522 B) _ZN14ChangeFilament16on_start_clickedEv
    //   ChangeFilament::on_start_clicked();
    // 0x001a68f8 (256 B) _ZN14ChangeFilament10moveCenterEv
    //   ChangeFilament::moveCenter();
    // 0x001a69f8 (4 B) _ZN14ChangeFilament16on_close_clickedEv
    //   ChangeFilament::on_close_clicked();
    // 0x001a69fc (90 B) _ZN14ChangeFilament27on_showFilamentType_clickedEv
    //   ChangeFilament::on_showFilamentType_clicked();
    // 0x001a6a58 (54 B) _ZN14ChangeFilament11confirmTypeE13Filament_Typei
    //   ChangeFilament::confirmType(Filament_Type, int);
    // 0x001a6a90 (34 B) _ZN14ChangeFilament16on_again_clickedEv
    //   ChangeFilament::on_again_clicked();
    // 0x001a6ab4 (476 B) _ZN14ChangeFilamentD1Ev
    //   ChangeFilament::~ChangeFilament();
    // 0x001a6ab4 (476 B) _ZN14ChangeFilamentD2Ev
    //   ChangeFilament::~ChangeFilament();
    // 0x001a6c90 (8 B) _ZThn8_N14ChangeFilamentD1Ev
    //   non-virtual thunk to ChangeFilament::~ChangeFilament();
    // 0x001a6c98 (18 B) _ZN14ChangeFilamentD0Ev
    //   ChangeFilament::~ChangeFilament();
    // 0x001a6cac (8 B) _ZThn8_N14ChangeFilamentD0Ev
    //   non-virtual thunk to ChangeFilament::~ChangeFilament();
    // 0x001a6cb4 (640 B) _ZN14ChangeFilamentC1E12ExtruderTypeP7QWidget
    //   ChangeFilament::ChangeFilament(ExtruderType, QWidget*);
    // 0x001a6cb4 (640 B) _ZN14ChangeFilamentC2E12ExtruderTypeP7QWidget
    //   ChangeFilament::ChangeFilament(ExtruderType, QWidget*);
    // 0x0026de8c (20 B) _ZNK14ChangeFilament10metaObjectEv
    //   ChangeFilament::metaObject() const;
    // 0x0026dea0 (60 B) _ZN14ChangeFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ChangeFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026dedc (44 B) _ZN14ChangeFilament11qt_metacastEPKc
    //   ChangeFilament::qt_metacast(char const*);
    // 0x0026df08 (48 B) _ZN14ChangeFilament11qt_metacallEN11QMetaObject4CallEiPPv
    //   ChangeFilament::qt_metacall(QMetaObject::Call, int, void**);
};

// Canonical member layout (ff_batch11_dialogs.cpp ctor @0x001a6cb4,
// doLoadProgress @0x001a5ee4, showFilamentType @0x001a5800; real-Qt
// QWidget head 0x14, sizeof 0x44):
//   ui +0x14 (Ui::ChangeFilament*), m_timer +0x18 (QTimer*),
//   m_serial +0x1c (SerialObject*), m_targetTemp +0x20 (int,
//   ctor store), m_retryCount +0x24 (int; doLoadProgress ++,>2),
//   m_elapsedSec +0x28 (int; doLoadProgress ++/s, >0x190/>0x258),
//   m_isIdle +0x2c (bool), pad +0x2d..0x33,
//   m_filType +0x34 (Filament_Type; showFilamentType store),
//   m_state +0x38 (int), m_extrudeAmount +0x3c (int;
//   showFilamentType per-type), m_feedRate +0x40 (int=0x12c;
//   doLoadProgress "G1 E300 F"+this @0x1a5fd6).
// NOTE interior order differs from LoadFilament (+0x34 is m_state
// there, m_filType is +0x40): do not unify the two tails.
// Singleton instChangeFilament @0x6a22c0 (4B GLOBAL .bss sec26,
// nm-verified). Real Qt4.8.6 header (this run): members above verbatim from
// ff_batch11_dialogs.cpp twin; ff_batch11_mainwindow.cpp now
// includes this header instead of its pointer-only stub.
// rebrew test on every src/ includer TU is the drift gate.

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_ChangeFilament_ui_0x14[( __builtin_offsetof(ChangeFilament, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_ChangeFilament_timer_0x18[( __builtin_offsetof(ChangeFilament, m_timer) == 0x18) ? 1 : -1];
typedef char rebrew_assert_ChangeFilament_sizeof_0x44[(sizeof(ChangeFilament) == 0x44) ? 1 : -1];
#pragma GCC diagnostic pop
#endif // REBREW_SCAFFOLD_CHANGEFILAMENT_H
