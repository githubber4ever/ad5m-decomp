#ifndef REBREW_SCAFFOLD_SETTEMPDIALOG_H
#define REBREW_SCAFFOLD_SETTEMPDIALOG_H

#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Canonical shared header (consolidated 2026-12-14, firmwareexe-qt-and-types
// lane): replaces the ad-hoc per-TU decls in ff_batch11_kb_temp.cpp
// (real-Qt canonical layout), ff_batch8_settings_ui.cpp, print_ui.cpp,
// ff_batch7_moc.cpp, ff_batch7_dtors.cpp, moc_metacall.cpp,
// moc_meta_object.cpp, moc_metacast.cpp, moc_ui_signals.cpp,
// flashforge_app_extra.cpp (each declaring a subset or a stub-base
// offset twin). No TU defines members here beyond declarations, so
// including this header is codegen-neutral (verified: full
// rebrew test --all --no-promote).
// Verified .symtab: _ZTV13SetTempDialog @0x003db290, 264B OBJECT GLOBAL
// .rodata; _ZTI13SetTempDialog @0x003db280, 12B OBJECT GLOBAL .rodata
// (__si_class_type_info, base _ZTI7QDialog @0x006a17f0);
// _ZN13SetTempDialog16staticMetaObjectE @0x003daed0, 16B OBJECT GLOBAL
// .rodata = {super 0x006a14c8 (QDialog), stringdata 0x003daee0,
// data 0x003db0a4, extra 0x003db398};
// _ZN13SetTempDialog25staticMetaObjectExtraDataE @0x003db398, 8B OBJECT
// GLOBAL HIDDEN .rodata = {0, qt_static_metacall @0x0026b1d5};
// _ZL32qt_meta_stringdata_SetTempDialog @0x003daee0, 451B LOCAL .rodata;
// _ZL26qt_meta_data_SetTempDialog @0x003db0a4, 460B LOCAL .rodata:
// rev=6, methods=20, signalCount=1 (word5=14, word13=1); record0
// sig_sendValue nameOff=21 flags=5 (signal), records1..19 slots
// flags=8. Singleton:
// _ZN13SetTempDialog17instSetTempDialogE @0x006a2054, 4B OBJECT GLOBAL
// .bss -- declare as static SetTempDialog *instSetTempDialog (see
// ff_batch8_settings_ui.cpp / print_ui.cpp). Not a member subobject.
// Layout (real QDialog base is 0x14B: vptr +0x00, d_ptr +0x04,
// QPaintDevice painters +0x0c, QWidgetData* data +0x10):
//   +0x14 Ui::SetTempDialog *ui        (ctor @0x1178f8: str [this,#0x14]
//                                       @0x117924; ff_batch11_kb_temp.cpp)
//   +0x18 int m_maxTemp                (ctor str [this,#0x18] @0x117bc2)
//   +0x1c int m_minTemp                (ctor str [this,#0x1c] @0x117bc4;
//                                       TEMP_ name cross-check below)
//   +0x20 int m_curTemp                (ctor str [this,#0x20] @0x117bce)
// sizeof == 0x24. SetTempType (ctor arg1, _ZN13SetTempDialogC1E11SetTempTypeiP7QWidget
// @0x1178f8) is the ff_batch8_settings_ui.cpp/print_ui.cpp enum stored
// via Home::m_tempType +0x1c there; it is a ctor parameter type, not
// a member here. Ctor switch @0x117a82 compares arg1 (r9) against
// 1/2/3/4 only: 1 -> max=280,min=100 (@0x117bbc); 2 ->
// max=110,min=0 (@0x117cb4); 3 -> max=100,min=0 (@0x117c1c);
// 4 -> max=100,min=0 (@0x117bc2 via @0x117bdc). Values 2/3 keep the
// evidenced TEMP_EXTRUDER_L/TEMP_PLATFORM names (Home handlers
// ff_batch8_settings_ui.cpp:377/392); 1/4 names are unattested in
// any TU or metaobject string, so they stay value-only.
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

namespace Ui {
// Full layout per Ui_SetTempDialog::setupUi @0x1182b0 (flashforge_
// app_extra.cpp canonical Ui twin): store [ui,#off] before
// setObjectName, ctor PLT in parens (QWidget 0x313e8, QLabel
// 0x30cd8, QToolButton 0x2efc8) -- widget@+0x00, title@+0x04,
// cancel@+0x08, ok@+0x0c, label@+0x10, decrease@+0x14,
// increase@+0x18, temp@+0x1c (on_decrease ldr r1,[r3,#28]
// @0x116636 through ui+0x1c; ff_batch11_kb_temp.cpp dereferences
// this slot as its `label`), stop@+0x20, widgetNumber@+0x24,
// number1@+0x28, number2@+0x2c, number3@+0x30, number6@+0x34,
// number4@+0x38, number5@+0x3c, number9@+0x40, number7@+0x44,
// number8@+0x48, number0@+0x4c, numberDelete@+0x50,
// numberClear@+0x54 (on_numberClear_{pressed,released} ldr
// [ui,#0x54] @0x1175b8; QPushButton* per ff_batch11 canonical).
// All slots 4B pointers; sizeof(Ui::SetTempDialog)==0x58.
class SetTempDialog {
public:
    QWidget *widget;         // +0x00 "widget" (setupUi @0x118378)
    QLabel *title;           // +0x04 "title" (setupUi @0x118418)
    QToolButton *cancel;     // +0x08 "cancel" (setupUi @0x1184e2)
    QToolButton *ok;         // +0x0c "ok" (setupUi @0x118588)
    QLabel *label;           // +0x10 "label" (setupUi @0x118632)
    QToolButton *decrease;   // +0x14 "decrease" (setupUi @0x11880e)
    QToolButton *increase;   // +0x18 "increase" (setupUi @0x1188a4)
    QLabel *temp;            // +0x1c "temp" (setupUi @0x118944)
    QToolButton *stop;       // +0x20 "stop" (setupUi @0x1189e8)
    QWidget *widgetNumber;   // +0x24 "widgetNumber" (setupUi @0x118a92)
    QToolButton *number1;    // +0x28 "number1" (setupUi @0x118b2c)
    QToolButton *number2;    // +0x2c "number2" (setupUi @0x118bcc)
    QToolButton *number3;    // +0x30 "number3" (setupUi @0x118c6c)
    QToolButton *number6;    // +0x34 "number6" (setupUi @0x118d10)
    QToolButton *number4;    // +0x38 "number4" (setupUi @0x118db0)
    QToolButton *number5;    // +0x3c "number5" (setupUi @0x118e54)
    QToolButton *number9;    // +0x40 "number9" (setupUi @0x118ef4)
    QToolButton *number7;    // +0x44 "number7" (setupUi @0x118f98)
    QToolButton *number8;    // +0x48 "number8" (setupUi @0x11903c)
    QToolButton *number0;    // +0x4c "number0" (setupUi @0x1190e0)
    QToolButton *numberDelete; // +0x50 "numberDelete" (setupUi @0x119180)
    QPushButton *numberClear;  // +0x54 "numberClear" (setupUi @0x119286)
};
}

class SetTempDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003daed0, super=QDialog)
public:
    static const QMetaObject staticMetaObject; // @0x003daed0, 16B .rodata
    // Declared-only (8B {0, qt_static_metacall @0x0026b1d5}; SMO word4
    // @0x003daed0+0x0c points here). Size pin matters for any TU that
    // odr-uses it; declaring does not emit it.
    static const void *const staticMetaObjectExtraData[2]; // @0x003db398, 8B .rodata
    static SetTempDialog *instSetTempDialog; // @0x006a2054, 4B .bss
    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
    virtual ~SetTempDialog();
    Ui::SetTempDialog *ui; // +0x14
    int m_maxTemp;         // +0x18
    int m_minTemp;         // +0x1c
    int m_curTemp;         // +0x20

    // --- Qt4 signals (staticMetaObject) ---
    void sig_sendValue(int val); // param name per ff_batch11_kb_temp.cpp caller spelling (emit sig_sendValue(m_curTemp)); codegen-neutral
    // --- Qt4 slots (staticMetaObject) ---
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_cancel_clicked();
    void on_stop_clicked();
    void on_number0_clicked();
    void on_number1_clicked();
    void on_number2_clicked();
    void on_number3_clicked();
    void on_number4_clicked();
    void on_number5_clicked();
    void on_number6_clicked();
    void on_number7_clicked();
    void on_number8_clicked();
    void on_number9_clicked();
    void on_numberDelete_clicked();
    void on_numberClear_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b10c: SetTempDialog::metaObject() const
    // slot[ 1] @ 0x0026b208: SetTempDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b234: SetTempDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00117734: SetTempDialog::~SetTempDialog()
    // slot[ 4] @ 0x001178dc: SetTempDialog::~SetTempDialog()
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
    // slot[58] @ 0x003db280: _ZTI13SetTempDialog
    // slot[59] @ 0x001178d4: _ZThn8_N13SetTempDialogD1Ev (D1/D2 thunk)
    // slot[60] @ 0x001178f0: _ZThn8_N13SetTempDialogD0Ev (D0 thunk)
    // slot[61] @ 0x0002e6e4: _ZThn8_NK7QWidget7devTypeEv (non-virtual thunk to QWidget::devType() const)
    // slot[62] @ 0x0002ebb8: _ZThn8_NK7QWidget11paintEngineEv (non-virtual thunk to QWidget::paintEngine() const)
    // slot[63] @ 0x000303e8: _ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE (non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const)

    // --- Discovered methods (.symtab) ---
    // 0x0011662c (208 B) _ZN13SetTempDialog19on_decrease_clickedEv
    //   SetTempDialog::on_decrease_clicked();
    // 0x001166fc (208 B) _ZN13SetTempDialog19on_increase_clickedEv
    //   SetTempDialog::on_increase_clicked();
    // 0x001167cc (84 B) _ZN13SetTempDialog13on_ok_clickedEv
    //   SetTempDialog::on_ok_clicked();
    // 0x00116820 (4 B) _ZN13SetTempDialog17on_cancel_clickedEv
    //   SetTempDialog::on_cancel_clicked();
    // 0x00116824 (20 B) _ZN13SetTempDialog15on_stop_clickedEv
    //   SetTempDialog::on_stop_clicked();
    // 0x00116838 (324 B) _ZN13SetTempDialog18on_number0_clickedEv
    //   SetTempDialog::on_number0_clicked();
    // 0x0011697c (324 B) _ZN13SetTempDialog18on_number1_clickedEv
    //   SetTempDialog::on_number1_clicked();
    // 0x00116ac0 (324 B) _ZN13SetTempDialog18on_number2_clickedEv
    //   SetTempDialog::on_number2_clicked();
    // 0x00116c04 (324 B) _ZN13SetTempDialog18on_number3_clickedEv
    //   SetTempDialog::on_number3_clicked();
    // 0x00116d48 (324 B) _ZN13SetTempDialog18on_number4_clickedEv
    //   SetTempDialog::on_number4_clicked();
    // 0x00116e8c (324 B) _ZN13SetTempDialog18on_number5_clickedEv
    //   SetTempDialog::on_number5_clicked();
    // 0x00116fd0 (324 B) _ZN13SetTempDialog18on_number6_clickedEv
    //   SetTempDialog::on_number6_clicked();
    // 0x00117114 (324 B) _ZN13SetTempDialog18on_number7_clickedEv
    //   SetTempDialog::on_number7_clicked();
    // 0x00117258 (324 B) _ZN13SetTempDialog18on_number8_clickedEv
    //   SetTempDialog::on_number8_clicked();
    // 0x0011739c (324 B) _ZN13SetTempDialog18on_number9_clickedEv
    //   SetTempDialog::on_number9_clicked();
    // 0x001174e0 (122 B) _ZN13SetTempDialog23on_numberDelete_clickedEv
    //   SetTempDialog::on_numberDelete_clicked();
    // 0x0011755c (80 B) _ZN13SetTempDialog22on_numberClear_clickedEv
    //   SetTempDialog::on_numberClear_clicked();
    // 0x001175ac (196 B) _ZN13SetTempDialog22on_numberClear_pressedEv
    //   SetTempDialog::on_numberClear_pressed();
    // 0x00117670 (196 B) _ZN13SetTempDialog23on_numberClear_releasedEv
    //   SetTempDialog::on_numberClear_released();
    // 0x00117734 (416 B) _ZN13SetTempDialogD2Ev
    //   SetTempDialog::~SetTempDialog();
    // 0x00117734 (416 B) _ZN13SetTempDialogD1Ev
    //   SetTempDialog::~SetTempDialog();
    // 0x001178d4 (8 B) _ZThn8_N13SetTempDialogD1Ev
    //   non-virtual thunk to SetTempDialog::~SetTempDialog();
    // 0x001178dc (18 B) _ZN13SetTempDialogD0Ev
    //   SetTempDialog::~SetTempDialog();
    // 0x001178f0 (8 B) _ZThn8_N13SetTempDialogD0Ev
    //   non-virtual thunk to SetTempDialog::~SetTempDialog();
    // 0x001178f8 (1082 B) _ZN13SetTempDialogC1E11SetTempTypeiP7QWidget
    //   SetTempDialog::SetTempDialog(SetTempType, int, QWidget*);
    // 0x001178f8 (1082 B) _ZN13SetTempDialogC2E11SetTempTypeiP7QWidget
    //   SetTempDialog::SetTempDialog(SetTempType, int, QWidget*);
    // 0x0026b10c (20 B) _ZNK13SetTempDialog10metaObjectEv
    //   SetTempDialog::metaObject() const;
    // 0x0026b120 (180 B) _ZN13SetTempDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   SetTempDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026b1d4 (16 B) _ZN13SetTempDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   SetTempDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b1e4 (34 B) _ZN13SetTempDialog13sig_sendValueEi
    //   SetTempDialog::sig_sendValue(int);
    // 0x0026b208 (44 B) _ZN13SetTempDialog11qt_metacastEPKc
    //   SetTempDialog::qt_metacast(char const*);
    // 0x0026b234 (42 B) _ZN13SetTempDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   SetTempDialog::qt_metacall(QMetaObject::Call, int, void**);
};

typedef char SetTempDialog_ui_at_0x14[__builtin_offsetof(SetTempDialog, ui) == 0x14 ? 1 : -1];
typedef char SetTempDialog_m_maxTemp_at_0x18[__builtin_offsetof(SetTempDialog, m_maxTemp) == 0x18 ? 1 : -1];
typedef char SetTempDialog_m_minTemp_at_0x1c[__builtin_offsetof(SetTempDialog, m_minTemp) == 0x1c ? 1 : -1];
typedef char SetTempDialog_m_curTemp_at_0x20[__builtin_offsetof(SetTempDialog, m_curTemp) == 0x20 ? 1 : -1];
typedef char SetTempDialog_size_0x24[sizeof(SetTempDialog) == 0x24 ? 1 : -1];
typedef char Ui_SetTempDialog_temp_at_0x1c[__builtin_offsetof(Ui::SetTempDialog, temp) == 0x1c ? 1 : -1];
typedef char Ui_SetTempDialog_numberClear_at_0x54[__builtin_offsetof(Ui::SetTempDialog, numberClear) == 0x54 ? 1 : -1];
typedef char Ui_SetTempDialog_size_0x58[sizeof(Ui::SetTempDialog) == 0x58 ? 1 : -1];

#endif // REBREW_SCAFFOLD_SETTEMPDIALOG_H
