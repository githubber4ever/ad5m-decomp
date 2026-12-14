#ifndef REBREW_SCAFFOLD_SETTEMPDIALOG_H
#define REBREW_SCAFFOLD_SETTEMPDIALOG_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003db280) & vtable (_ZTV @ 0x003db290)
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
class SetTempDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003daed0, super=QDialog)
public:
    static SetTempDialog *instSetTempDialog; // @0x006a2054, 4B .bss
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_sendValue(int)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_decrease_clicked()
    //   slot:   on_increase_clicked()
    //   slot:   on_ok_clicked()
    //   slot:   on_cancel_clicked()
    //   slot:   on_stop_clicked()
    //   slot:   on_number0_clicked()
    //   slot:   on_number1_clicked()
    //   slot:   on_number2_clicked()
    //   slot:   on_number3_clicked()
    //   slot:   on_number4_clicked()
    //   slot:   on_number5_clicked()
    //   slot:   on_number6_clicked()
    //   slot:   on_number7_clicked()
    //   slot:   on_number8_clicked()
    //   slot:   on_number9_clicked()
    //   slot:   on_numberDelete_clicked()
    //   slot:   on_numberClear_clicked()
    //   slot:   on_numberClear_pressed()
    //   slot:   on_numberClear_released()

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

#endif // REBREW_SCAFFOLD_SETTEMPDIALOG_H
