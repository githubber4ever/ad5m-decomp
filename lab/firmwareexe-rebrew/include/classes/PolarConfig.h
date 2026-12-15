#ifndef REBREW_SCAFFOLD_POLARCONFIG_H
#define REBREW_SCAFFOLD_POLARCONFIG_H

// LIBRARY audit 2026-12-15: first-party PolarConfig QDialog
// scaffold (FUNCTION lane); Qt 4.8.6 DT_NEEDED, zero rows here.
#include <stdint.h>
#include <QtGui/QDialog>
#include <QtCore/QString>

namespace Ui {
class PolarConfig;
} // namespace Ui

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003de200) & vtable (_ZTV @ 0x003de210)
class PolarConfig : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003de068, super=QDialog)
public:
    // _ZN11PolarConfig16staticMetaObjectE @0x003de068, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE,
    // stringdata, data, extradata (8B)}. Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN11PolarConfig25staticMetaObjectExtraDataE @0x003de318,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x0026c359}; SMO word4 points here.
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h:478; MoreInfo.h /
    // ff_batch11_dialogs.cpp PolarConfig canonical) -- former
    // void*const[2] misstated the type. Declared-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN11PolarConfig15instPolarConfigE @0x006a2128,
    // 4B OBJECT GLOBAL sec26 (.bss) = PolarConfig* (canonical
    // settings_ui.cpp / ff_batch11_mainwindow.cpp spelling;
    // _GLOBAL__sub_I__ZN11PolarConfig15instPolarConfigE @0x000379a0).
    static PolarConfig *instPolarConfig;
    // Canonical layout (sizeof 0x28; ctor @0x0015da38: Ui alloc
    // stored [this+0x14] @0x0015da60, QStringData singleton refs
    // at +0x20/+0x24; getPolarCloudAccount() swapped into +0x20
    // @0x0015dc6c / setPolarCloudAccount(this+0x20) @0x0015d1ee,
    // getPolarCloudPINCode() into +0x24 @0x0015dcbe (settings_ui.cpp)).
    // +0x18 is the cached Config::getPolarCloudStatus() word
    // (ctor calls getPolarCloudStatus @0xefd00 at 0x15dbbc, then
    // str 0 [this+0x18] @0x15dbcc / str r0 [this+0x18] @0x15ddb8;
    // polarSwitch ldr [this+0x18] @0x15d496 as tri-state, str
    // [this+0x18] @0x15d546/@0x15d620; connectedPolarCloud str
    // [this+0x18] @0x15cf80, disconnectedPolarCloud str
    // [this+0x18] @0x15cd44; settings_ui.cpp m_switchState
    // spelling). Full-word ldr/str at every access proves int
    // width, not bool byte. sizeof pin below is insensitive
    // (bool+3pad vs int+QString shifts nothing), so asserts the
    // word size. +0x1c..+0x1f has no this-relative access in any
    // PolarConfig body: eventFilter's str [r7,#0x1c] @0x15c818 is
    // stack (r7=sp+0x28 at 0x15c67a; stack slot for Keyboard arg),
    // Keyboard ctor call @0x15c870 passes sp-based arg6. Kept as
    // unnamed pad to m_account, not a focus-field member.
    // Vtable slot 6 is the eventFilter override @0x0015c66c.
private:
    Ui::PolarConfig *ui; // +0x14 Ui::PolarConfig* (setupUi @0x15e038)
    int m_polarCloudStatus; // +0x18 (full-word ldr/str cached getPolarCloudStatus(); settings_ui.cpp m_switchState slot)
    uint8_t pad_1c[4];      // +0x1c..+0x1f (no this-relative access; eventFilter [r7,#0x1c] is sp-relative)
    QString m_account; // +0x20 (get/setPolarCloudAccount)
    QString m_pinCode; // +0x24 (get/setPolarCloudPINCode; sizeof = 0x28)
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   polarSwitch()
    //   slot:   on_save_clicked()
    //   slot:   disconnectedPolarCloud()
    //   slot:   connectedPolarCloud()
    //   slot:   receiveData(QString)
    //   slot:   on_polarSelectShowBtn_clicked()
    //   slot:   slot_disconnectDialog()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026c344: PolarConfig::metaObject() const
    // slot[ 1] @ 0x0026c3e0: PolarConfig::qt_metacast(char const*)
    // slot[ 2] @ 0x0026c40c: PolarConfig::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0015ca28: PolarConfig::~PolarConfig()
    // slot[ 4] @ 0x0015cc20: PolarConfig::~PolarConfig()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x0015c66c: PolarConfig::eventFilter(QObject*, QEvent*)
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
    // 0x0015c2c0 (416 B) _ZN11PolarConfig21slot_disconnectDialogEv
    //   PolarConfig::slot_disconnectDialog();
    // 0x0015c460 (524 B) _ZN11PolarConfig11receiveDataE7QString
    //   PolarConfig::receiveData(QString);
    // 0x0015c66c (956 B) _ZN11PolarConfig11eventFilterEP7QObjectP6QEvent
    //   PolarConfig::eventFilter(QObject*, QEvent*);
    // 0x0015ca28 (496 B) _ZN11PolarConfigD1Ev
    //   PolarConfig::~PolarConfig();
    // 0x0015ca28 (496 B) _ZN11PolarConfigD2Ev
    //   PolarConfig::~PolarConfig();
    // 0x0015cc18 (8 B) _ZThn8_N11PolarConfigD1Ev
    //   non-virtual thunk to PolarConfig::~PolarConfig();
    // 0x0015cc20 (18 B) _ZN11PolarConfigD0Ev
    //   PolarConfig::~PolarConfig();
    // 0x0015cc34 (8 B) _ZThn8_N11PolarConfigD0Ev
    //   non-virtual thunk to PolarConfig::~PolarConfig();
    // 0x0015cc3c (572 B) _ZN11PolarConfig22disconnectedPolarCloudEv
    //   PolarConfig::disconnectedPolarCloud();
    // 0x0015ce78 (572 B) _ZN11PolarConfig19connectedPolarCloudEv
    //   PolarConfig::connectedPolarCloud();
    // 0x0015d0b4 (744 B) _ZN11PolarConfig15on_save_clickedEv
    //   PolarConfig::on_save_clicked();
    // 0x0015d39c (1688 B) _ZN11PolarConfig11polarSwitchEv
    //   PolarConfig::polarSwitch();
    // 0x0015da34 (4 B) _ZN11PolarConfig29on_polarSelectShowBtn_clickedEv
    //   PolarConfig::on_polarSelectShowBtn_clicked();
    // 0x0015da38 (1534 B) _ZN11PolarConfigC1EP7QWidget
    //   PolarConfig::PolarConfig(QWidget*);
    // 0x0015da38 (1534 B) _ZN11PolarConfigC2EP7QWidget
    //   PolarConfig::PolarConfig(QWidget*);
    // 0x0026c344 (20 B) _ZNK11PolarConfig10metaObjectEv
    //   PolarConfig::metaObject() const;
    // 0x0026c358 (134 B) _ZN11PolarConfig18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   PolarConfig::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026c3e0 (44 B) _ZN11PolarConfig11qt_metacastEPKc
    //   PolarConfig::qt_metacast(char const*);
    // 0x0026c40c (48 B) _ZN11PolarConfig11qt_metacallEN11QMetaObject4CallEiPPv
    //   PolarConfig::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only size/offset pins (LP64 hosts widen pointers; cf.
// Keyboard.h/CustomTemp.h). Members are private, so offsetof
// here is ill-formed under GCC/Clang (access error, not just
// -Winvalid-offsetof); pin layout via sizeof steps instead:
// ui@+0x14 (QDialog 0x14 + ptr), int + 4B pad = +0x18..+0x1f,
// then two 4B QString slots to sizeof 0x28. Status pin asserts
// int width (full-word accesses above), not bool.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char polarconfig_assert_size[(sizeof(PolarConfig) == 0x28) ? 1 : -1];
typedef char polarconfig_assert_status_size[(sizeof(int) == 4) ? 1 : -1];
typedef char polarconfig_assert_qstring_size[(sizeof(QString) == 4) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_POLARCONFIG_H
