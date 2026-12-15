#ifndef REBREW_SCAFFOLD_MOREINFO_H
#define REBREW_SCAFFOLD_MOREINFO_H

#include <stddef.h>
#include <stdint.h>
#include <QtCore/QString>
#include <QtGui/QDialog>

class SerialObject;
namespace Ui { class MoreInfo; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d727c) & vtable (_ZTV @ 0x003d7288)
class MoreInfo : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d6218, super=QDialog)
public:
    // _ZN8MoreInfo16staticMetaObjectE @0x003d6218, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL27qt_meta_stringdata_MoreInfo
    // @0x003d6228 (2108B), data _ZL21qt_meta_data_MoreInfo
    // @0x003d6a64 (2060B: rev6, methodCount 100 = 1 signal + 99 slots),
    // extradata _ZN8MoreInfo25staticMetaObjectExtraDataE @0x003d7390 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN8MoreInfo25staticMetaObjectExtraDataE @0x003d7390, 8B OBJECT
    // GLOBAL HIDDEN .rodata = {0, qt_static_metacall @0x0026821d}
    // (nm --print-size; Qt 4.8.6 moc extra-data block, paired with
    // SMO @0x003d6218 16B). Real type per Qt 4.8.6 qobjectdefs.h
    // is QMetaObjectExtraData {objects*, static_metacall} (8B
    // ARM32; cf. ff_batch9_moc03.cpp precedent) -- the former
    // `void *const[2]` spelling misstated the type. Decl-only
    // here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN8MoreInfo12instMoreInfoE
    // @0x006a1934, 4B OBJECT GLOBAL sec26 (.bss) = MoreInfo*
    // (.symtab-verified; zero-init, decl-only in this header).
    static MoreInfo *instMoreInfo;
    // Verified layout (canonical ff_batch11_moreinfo.cpp MoreInfo):
    // QDialog ends +0x14; ui@+0x14, m_serial@+0x18, bool block
    // +0x1c..+0x24 (m_chamberFanOn on/off vs SET_FAN_SPEED
    // @0x8e1e9; +0x22 ctor strb0 @0x92f6a unnamed in binary, kept
    // offset-named), pad +0x25..+0x27, m_servoAngle int@+0x28
    // (on_servo_clicked); sizeof 0x2c.
    Ui::MoreInfo *ui;              // +0x14
    SerialObject *m_serial;        // +0x18
    bool m_chamberFanOn;           // +0x1c
    bool m_extruderHeaterFanOff;   // +0x1d
    bool m_testPin;                // +0x1e
    bool m_filter0Fan;             // +0x1f
    bool m_filter1Fan;             // +0x20
    bool m_pcbFanOn;               // +0x21
    bool m_field22;                // +0x22 (ctor strb 0 @0x92f6a; unnamed)
    bool m_xyStop;                 // +0x23
    bool m_zStop;                  // +0x24
    uint8_t pad_25[3];             // +0x25..+0x27
    int m_servoAngle;              // +0x28
    // Ctor/dtor/metaObject/qt_metacast/qt_metacall in .symtab
    // (_ZN8MoreInfoC1EP7QWidget @0x92e30, D1Ev/D0Ev
    // @0x923dc/0x92538, metaObject @0x268208, qt_metacast
    // @0x2685b4, qt_metacall @0x2685e0); decl-only here
    // (bodies in canonical TUs ff_batch11_moreinfo.cpp et al.).
    MoreInfo(QWidget *parent = 0);
    virtual ~MoreInfo();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x0026821c (902B)
    // Qt4 meta-object declarations (qt_meta_data_MoreInfo @0x3d6a64:
    // methodCount 100 = 1 signal + 99 slots, signalCount 1;
    // qt_meta_stringdata_MoreInfo @0x3d6228 2108B). All void(); sole
    // parameterised slot showInputShaperInfo(QString) (symtab
    // _ZN8MoreInfo19showInputShaperInfoE7QString). Declared-only
    // here (scaffold header); bodies in canonical TUs
    // (ff_batch11_moreinfo.cpp et al.).
    void sig_pidComplete();
    void on_restart_clicked();
    void on_switchEnv_clicked();
    void on_envLock_clicked();
    void slot_temp();
    void on_btn0_clicked();
    void on_btn1_clicked();
    void on_btn2_clicked();
    void on_btn3_clicked();
    void on_btn4_clicked();
    void on_btn5_clicked();
    void on_btn6_clicked();
    void on_btn7_clicked();
    void on_btn8_clicked();
    void on_btn9_clicked();
    void on_btnPoint_clicked();
    void on_negative_clicked();
    void on_btnG_clicked();
    void on_send_clicked();
    void on_btnM_clicked();
    void on_btnE_clicked();
    void on_btnF_clicked();
    void on_btnS_clicked();
    void on_btnT_clicked();
    void on_btnX_clicked();
    void on_btnY_clicked();
    void on_btnZ_clicked();
    void on_btnSpace_clicked();
    void on_remove_clicked();
    void on_M112_clicked();
    void on_restart2_clicked();
    void on_chamberFan_clicked();
    void on_clearScreen_clicked();
    void on_extruderHeaterFan_clicked();
    void on_testPin_clicked();
    void on_bed_inc_t_clicked();
    void on_bed_dec_t_clicked();
    void on_bed_inc_clicked();
    void on_bed_dec_clicked();
    void on_bed_start_clicked();
    void on_bed_stop_clicked();
    void slot_checkBedTemperature();
    void on_nozzle_inc_t_clicked();
    void on_nozzle_dec_t_clicked();
    void on_nozzle_inc_clicked();
    void on_nozzle_dec_clicked();
    void on_nozzle_start_clicked();
    void on_nozzle_stop_clicked();
    void slot_checkNozzleTemperature();
    void on_getCfg_clicked();
    void on_putCfg_clicked();
    void on_xyInc_clicked();
    void on_xyDec_clicked();
    void on_xyStart_clicked();
    void slot_xyTest();
    void on_zInc_clicked();
    void on_zDec_clicked();
    void on_zStart_clicked();
    void slot_zTest();
    void on_startX_clicked();
    void on_setX_clicked();
    void on_startY_clicked();
    void on_setY_clicked();
    void showInputShaperInfo(QString info);
    void on_Home_clicked();
    void on_close_clicked();
    void on_saveconfig_clicked();
    void on_filter0Fan_clicked();
    void on_filter1Fan_clicked();
    void on_home_clicked();
    void on_startXY_clicked();
    void on_xyStop_clicked();
    void on_zStop_clicked();
    void on_filament_clicked();
    void on_pcbFan_clicked();
    void on_servo_clicked();
    void on_filter_inc_clicked();
    void on_filter_dec_clicked();
    void on_internelFan_clicked();
    void on_external_clicked();
    void on_pid_clicked();
    void on_pid_inc_clicked();
    void on_pid_dec_clicked();
    void on_pidStart_clicked();
    void on_pidSave_clicked();
    void doPidStart();
    void slot_pidComplete();
    void on_zOffset_clicked();
    void on_setOffset_clicked();
    void on_offset1_clicked();
    void on_offset2_clicked();
    void on_offset3_clicked();
    void on_h_nozzle_inc_t_clicked();
    void on_h_nozzle_dec_t_clicked();
    void on_h_nozzle_start_clicked();
    void on_h_nozzle_stop_clicked();
    void on_tempInc_clicked();
    void on_tempDec_clicked();
    void on_tempStart_clicked();
    void on_tempStop_clicked();
    // Non-slot helpers (.symtab; not in qt_meta_data_MoreInfo):
    // updateEnvButtonText/updateEnvLockButtonText @0x8ca3c/0x8cb00
    // (defined ff_batch9_final_o2.cpp; switchEnv/envLock labels),
    // doShaperCalibrateX/Y @0x8fb40/0x8fbc0 and
    // pthreadDoPidCalibrate @0x90a20 (defined
    // ff_batch11_moreinfo.cpp). Declared-only here (scaffold).
    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void doShaperCalibrateX();
    void doShaperCalibrateY();
    void pthreadDoPidCalibrate();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_pidComplete()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_restart_clicked()
    //   slot:   on_switchEnv_clicked()
    //   slot:   on_envLock_clicked()
    //   slot:   slot_temp()
    //   slot:   on_btn0_clicked()
    //   slot:   on_btn1_clicked()
    //   slot:   on_btn2_clicked()
    //   slot:   on_btn3_clicked()
    //   slot:   on_btn4_clicked()
    //   slot:   on_btn5_clicked()
    //   slot:   on_btn6_clicked()
    //   slot:   on_btn7_clicked()
    //   slot:   on_btn8_clicked()
    //   slot:   on_btn9_clicked()
    //   slot:   on_btnPoint_clicked()
    //   slot:   on_negative_clicked()
    //   slot:   on_btnG_clicked()
    //   slot:   on_send_clicked()
    //   slot:   on_btnM_clicked()
    //   slot:   on_btnE_clicked()
    //   slot:   on_btnF_clicked()
    //   slot:   on_btnS_clicked()
    //   slot:   on_btnT_clicked()
    //   slot:   on_btnX_clicked()
    //   slot:   on_btnY_clicked()
    //   slot:   on_btnZ_clicked()
    //   slot:   on_btnSpace_clicked()
    //   slot:   on_remove_clicked()
    //   slot:   on_M112_clicked()
    //   slot:   on_restart2_clicked()
    //   slot:   on_chamberFan_clicked()
    //   slot:   on_clearScreen_clicked()
    //   slot:   on_extruderHeaterFan_clicked()
    //   slot:   on_testPin_clicked()
    //   slot:   on_bed_inc_t_clicked()
    //   slot:   on_bed_dec_t_clicked()
    //   slot:   on_bed_inc_clicked()
    //   slot:   on_bed_dec_clicked()
    //   slot:   on_bed_start_clicked()
    //   slot:   on_bed_stop_clicked()
    //   slot:   slot_checkBedTemperature()
    //   slot:   on_nozzle_inc_t_clicked()
    //   slot:   on_nozzle_dec_t_clicked()
    //   slot:   on_nozzle_inc_clicked()
    //   slot:   on_nozzle_dec_clicked()
    //   slot:   on_nozzle_start_clicked()
    //   slot:   on_nozzle_stop_clicked()
    //   slot:   slot_checkNozzleTemperature()
    //   slot:   on_getCfg_clicked()
    //   slot:   on_putCfg_clicked()
    //   slot:   on_xyInc_clicked()
    //   slot:   on_xyDec_clicked()
    //   slot:   on_xyStart_clicked()
    //   slot:   slot_xyTest()
    //   slot:   on_zInc_clicked()
    //   slot:   on_zDec_clicked()
    //   slot:   on_zStart_clicked()
    //   slot:   slot_zTest()
    //   slot:   on_startX_clicked()
    //   slot:   on_setX_clicked()
    //   slot:   on_startY_clicked()
    //   slot:   on_setY_clicked()
    //   slot:   showInputShaperInfo(QString)
    //   slot:   on_Home_clicked()
    //   slot:   on_close_clicked()
    //   slot:   on_saveconfig_clicked()
    //   slot:   on_filter0Fan_clicked()
    //   slot:   on_filter1Fan_clicked()
    //   slot:   on_home_clicked()
    //   slot:   on_startXY_clicked()
    //   slot:   on_xyStop_clicked()
    //   slot:   on_zStop_clicked()
    //   slot:   on_filament_clicked()
    //   slot:   on_pcbFan_clicked()
    //   slot:   on_servo_clicked()
    //   slot:   on_filter_inc_clicked()
    //   slot:   on_filter_dec_clicked()
    //   slot:   on_internelFan_clicked()
    //   slot:   on_external_clicked()
    //   slot:   on_pid_clicked()
    //   slot:   on_pid_inc_clicked()
    //   slot:   on_pid_dec_clicked()
    //   slot:   on_pidStart_clicked()
    //   slot:   on_pidSave_clicked()
    //   slot:   doPidStart()
    //   slot:   slot_pidComplete()
    //   slot:   on_zOffset_clicked()
    //   slot:   on_setOffset_clicked()
    //   slot:   on_offset1_clicked()
    //   slot:   on_offset2_clicked()
    //   slot:   on_offset3_clicked()
    //   slot:   on_h_nozzle_inc_t_clicked()
    //   slot:   on_h_nozzle_dec_t_clicked()
    //   slot:   on_h_nozzle_start_clicked()
    //   slot:   on_h_nozzle_stop_clicked()
    //   slot:   on_tempInc_clicked()
    //   slot:   on_tempDec_clicked()
    //   slot:   on_tempStart_clicked()
    //   slot:   on_tempStop_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268208: MoreInfo::metaObject() const
    // slot[ 1] @ 0x002685b4: MoreInfo::qt_metacast(char const*)
    // slot[ 2] @ 0x002685e0: MoreInfo::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000923dc: MoreInfo::~MoreInfo()
    // slot[ 4] @ 0x00092538: MoreInfo::~MoreInfo()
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
    // slot[58] @ 0x003d727c: _ZTI8MoreInfo
    // slot[59] @ 0x00092530: non-virtual thunk to MoreInfo::~MoreInfo() [D1]
    // slot[60] @ 0x0009254c: non-virtual thunk to MoreInfo::~MoreInfo() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x0008ca3c (194 B) _ZN8MoreInfo19updateEnvButtonTextEv
    //   MoreInfo::updateEnvButtonText();
    // 0x0008cb00 (194 B) _ZN8MoreInfo23updateEnvLockButtonTextEv
    //   MoreInfo::updateEnvLockButtonText();
    // 0x0008cbc4 (220 B) _ZN8MoreInfo9slot_tempEv
    //   MoreInfo::slot_temp();
    // 0x0008cca0 (380 B) _ZN8MoreInfo18on_restart_clickedEv
    //   MoreInfo::on_restart_clicked();
    // 0x0008ce1c (192 B) _ZN8MoreInfo15on_btn0_clickedEv
    //   MoreInfo::on_btn0_clicked();
    // 0x0008cedc (192 B) _ZN8MoreInfo15on_btn1_clickedEv
    //   MoreInfo::on_btn1_clicked();
    // 0x0008cf9c (192 B) _ZN8MoreInfo15on_btn2_clickedEv
    //   MoreInfo::on_btn2_clicked();
    // 0x0008d05c (192 B) _ZN8MoreInfo15on_btn3_clickedEv
    //   MoreInfo::on_btn3_clicked();
    // 0x0008d11c (192 B) _ZN8MoreInfo15on_btn4_clickedEv
    //   MoreInfo::on_btn4_clicked();
    // 0x0008d1dc (192 B) _ZN8MoreInfo15on_btn5_clickedEv
    //   MoreInfo::on_btn5_clicked();
    // 0x0008d29c (192 B) _ZN8MoreInfo15on_btn6_clickedEv
    //   MoreInfo::on_btn6_clicked();
    // 0x0008d35c (192 B) _ZN8MoreInfo15on_btn7_clickedEv
    //   MoreInfo::on_btn7_clicked();
    // 0x0008d41c (192 B) _ZN8MoreInfo15on_btn8_clickedEv
    //   MoreInfo::on_btn8_clicked();
    // 0x0008d4dc (192 B) _ZN8MoreInfo15on_btn9_clickedEv
    //   MoreInfo::on_btn9_clicked();
    // 0x0008d59c (192 B) _ZN8MoreInfo19on_btnPoint_clickedEv
    //   MoreInfo::on_btnPoint_clicked();
    // 0x0008d65c (192 B) _ZN8MoreInfo19on_negative_clickedEv
    //   MoreInfo::on_negative_clicked();
    // 0x0008d71c (192 B) _ZN8MoreInfo15on_btnG_clickedEv
    //   MoreInfo::on_btnG_clicked();
    // 0x0008d7dc (192 B) _ZN8MoreInfo15on_btnM_clickedEv
    //   MoreInfo::on_btnM_clicked();
    // 0x0008d89c (192 B) _ZN8MoreInfo15on_btnE_clickedEv
    //   MoreInfo::on_btnE_clicked();
    // 0x0008d95c (192 B) _ZN8MoreInfo15on_btnF_clickedEv
    //   MoreInfo::on_btnF_clicked();
    // 0x0008da1c (192 B) _ZN8MoreInfo15on_btnS_clickedEv
    //   MoreInfo::on_btnS_clicked();
    // 0x0008dadc (192 B) _ZN8MoreInfo15on_btnT_clickedEv
    //   MoreInfo::on_btnT_clicked();
    // 0x0008db9c (192 B) _ZN8MoreInfo15on_btnX_clickedEv
    //   MoreInfo::on_btnX_clicked();
    // 0x0008dc5c (192 B) _ZN8MoreInfo15on_btnY_clickedEv
    //   MoreInfo::on_btnY_clicked();
    // 0x0008dd1c (192 B) _ZN8MoreInfo15on_btnZ_clickedEv
    //   MoreInfo::on_btnZ_clicked();
    // 0x0008dddc (192 B) _ZN8MoreInfo19on_btnSpace_clickedEv
    //   MoreInfo::on_btnSpace_clicked();
    // 0x0008de9c (120 B) _ZN8MoreInfo17on_remove_clickedEv
    //   MoreInfo::on_remove_clicked();
    // 0x0008df14 (248 B) _ZN8MoreInfo15on_send_clickedEv
    //   MoreInfo::on_send_clicked();
    // 0x0008e00c (204 B) _ZN8MoreInfo15on_M112_clickedEv
    //   MoreInfo::on_M112_clicked();
    // 0x0008e0d8 (272 B) _ZN8MoreInfo19on_restart2_clickedEv
    //   MoreInfo::on_restart2_clicked();
    // 0x0008e1e8 (458 B) _ZN8MoreInfo21on_chamberFan_clickedEv
    //   MoreInfo::on_chamberFan_clicked();
    // 0x0008e3b4 (8 B) _ZN8MoreInfo22on_clearScreen_clickedEv
    //   MoreInfo::on_clearScreen_clicked();
    // 0x0008e3bc (494 B) _ZN8MoreInfo28on_extruderHeaterFan_clickedEv
    //   MoreInfo::on_extruderHeaterFan_clicked();
    // 0x0008e5ac (246 B) _ZN8MoreInfo18on_testPin_clickedEv
    //   MoreInfo::on_testPin_clicked();
    // 0x0008e6a4 (198 B) _ZN8MoreInfo20on_bed_inc_t_clickedEv
    //   MoreInfo::on_bed_inc_t_clicked();
    // 0x0008e76c (198 B) _ZN8MoreInfo20on_bed_dec_t_clickedEv
    //   MoreInfo::on_bed_dec_t_clicked();
    // 0x0008e834 (198 B) _ZN8MoreInfo18on_bed_inc_clickedEv
    //   MoreInfo::on_bed_inc_clicked();
    // 0x0008e8fc (198 B) _ZN8MoreInfo18on_bed_dec_clickedEv
    //   MoreInfo::on_bed_dec_clicked();
    // 0x0008e9c4 (98 B) _ZN8MoreInfo20on_bed_start_clickedEv
    //   MoreInfo::on_bed_start_clicked();
    // 0x0008ea28 (2 B) _ZN8MoreInfo19on_bed_stop_clickedEv
    //   MoreInfo::on_bed_stop_clicked();
    // 0x0008ea2c (198 B) _ZN8MoreInfo23on_nozzle_inc_t_clickedEv
    //   MoreInfo::on_nozzle_inc_t_clicked();
    // 0x0008eaf4 (198 B) _ZN8MoreInfo23on_nozzle_dec_t_clickedEv
    //   MoreInfo::on_nozzle_dec_t_clicked();
    // 0x0008ebbc (198 B) _ZN8MoreInfo21on_nozzle_inc_clickedEv
    //   MoreInfo::on_nozzle_inc_clicked();
    // 0x0008ec84 (198 B) _ZN8MoreInfo21on_nozzle_dec_clickedEv
    //   MoreInfo::on_nozzle_dec_clicked();
    // 0x0008ed4c (98 B) _ZN8MoreInfo23on_nozzle_start_clickedEv
    //   MoreInfo::on_nozzle_start_clicked();
    // 0x0008edb0 (2 B) _ZN8MoreInfo22on_nozzle_stop_clickedEv
    //   MoreInfo::on_nozzle_stop_clicked();
    // 0x0008edb4 (404 B) _ZN8MoreInfo17on_getCfg_clickedEv
    //   MoreInfo::on_getCfg_clicked();
    // 0x0008ef48 (384 B) _ZN8MoreInfo17on_putCfg_clickedEv
    //   MoreInfo::on_putCfg_clicked();
    // 0x0008f0c8 (200 B) _ZN8MoreInfo16on_xyInc_clickedEv
    //   MoreInfo::on_xyInc_clicked();
    // 0x0008f190 (200 B) _ZN8MoreInfo16on_xyDec_clickedEv
    //   MoreInfo::on_xyDec_clicked();
    // 0x0008f258 (720 B) _ZN8MoreInfo18on_xyStart_clickedEv
    //   MoreInfo::on_xyStart_clicked();
    // 0x0008f528 (8 B) _ZN8MoreInfo17on_xyStop_clickedEv
    //   MoreInfo::on_xyStop_clicked();
    // 0x0008f530 (216 B) _ZN8MoreInfo11slot_xyTestEv
    //   MoreInfo::slot_xyTest();
    // 0x0008f608 (200 B) _ZN8MoreInfo15on_zInc_clickedEv
    //   MoreInfo::on_zInc_clicked();
    // 0x0008f6d0 (200 B) _ZN8MoreInfo15on_zDec_clickedEv
    //   MoreInfo::on_zDec_clicked();
    // 0x0008f798 (216 B) _ZN8MoreInfo17on_zStart_clickedEv
    //   MoreInfo::on_zStart_clicked();
    // 0x0008f870 (8 B) _ZN8MoreInfo16on_zStop_clickedEv
    //   MoreInfo::on_zStop_clicked();
    // 0x0008f878 (216 B) _ZN8MoreInfo10slot_zTestEv
    //   MoreInfo::slot_zTest();
    // 0x0008f950 (246 B) _ZN8MoreInfo15on_setX_clickedEv
    //   MoreInfo::on_setX_clicked();
    // 0x0008fa48 (246 B) _ZN8MoreInfo15on_setY_clickedEv
    //   MoreInfo::on_setY_clicked();
    // 0x0008fb40 (114 B) _ZN8MoreInfo18doShaperCalibrateXEv
    //   MoreInfo::doShaperCalibrateX();
    // 0x0008fbc0 (114 B) _ZN8MoreInfo18doShaperCalibrateYEv
    //   MoreInfo::doShaperCalibrateY();
    // 0x0008fc40 (260 B) _ZN8MoreInfo15on_Home_clickedEv
    //   MoreInfo::on_Home_clicked();
    // 0x0008fd44 (4 B) _ZN8MoreInfo16on_close_clickedEv
    //   MoreInfo::on_close_clicked();
    // 0x0008fd48 (354 B) _ZN8MoreInfo21on_saveconfig_clickedEv
    //   MoreInfo::on_saveconfig_clicked();
    // 0x0008feac (244 B) _ZN8MoreInfo21on_filter0Fan_clickedEv
    //   MoreInfo::on_filter0Fan_clicked();
    // 0x0008ffa0 (250 B) _ZN8MoreInfo21on_filter1Fan_clickedEv
    //   MoreInfo::on_filter1Fan_clicked();
    // 0x0009009c (12 B) _ZN8MoreInfo15on_home_clickedEv
    //   MoreInfo::on_home_clicked();
    // 0x000900a8 (114 B) _ZN8MoreInfo18on_startXY_clickedEv
    //   MoreInfo::on_startXY_clicked();
    // 0x0009011c (202 B) _ZN8MoreInfo19on_filament_clickedEv
    //   MoreInfo::on_filament_clicked();
    // 0x000901e8 (264 B) _ZN8MoreInfo17on_pcbFan_clickedEv
    //   MoreInfo::on_pcbFan_clicked();
    // 0x000902f0 (268 B) _ZN8MoreInfo16on_servo_clickedEv
    //   MoreInfo::on_servo_clicked();
    // 0x000903fc (198 B) _ZN8MoreInfo21on_filter_inc_clickedEv
    //   MoreInfo::on_filter_inc_clicked();
    // 0x000904c4 (200 B) _ZN8MoreInfo21on_filter_dec_clickedEv
    //   MoreInfo::on_filter_dec_clicked();
    // 0x0009058c (264 B) _ZN8MoreInfo22on_internelFan_clickedEv
    //   MoreInfo::on_internelFan_clicked();
    // 0x00090694 (264 B) _ZN8MoreInfo19on_external_clickedEv
    //   MoreInfo::on_external_clicked();
    // 0x0009079c (202 B) _ZN8MoreInfo14on_pid_clickedEv
    //   MoreInfo::on_pid_clicked();
    // 0x00090868 (198 B) _ZN8MoreInfo18on_pid_inc_clickedEv
    //   MoreInfo::on_pid_inc_clicked();
    // 0x00090930 (198 B) _ZN8MoreInfo18on_pid_dec_clickedEv
    //   MoreInfo::on_pid_dec_clicked();
    // 0x000909f8 (38 B) _ZN8MoreInfo19on_pidStart_clickedEv
    //   MoreInfo::on_pidStart_clicked();
    // 0x00090a20 (208 B) _ZN8MoreInfo21pthreadDoPidCalibrateEv
    //   MoreInfo::pthreadDoPidCalibrate();
    // 0x00090afc (14 B) _ZN8MoreInfo16slot_pidCompleteEv
    //   MoreInfo::slot_pidComplete();
    // 0x00090b0c (194 B) _ZN8MoreInfo18on_pidSave_clickedEv
    //   MoreInfo::on_pidSave_clicked();
    // 0x00090bd0 (202 B) _ZN8MoreInfo20on_setOffset_clickedEv
    //   MoreInfo::on_setOffset_clicked();
    // 0x00090c9c (202 B) _ZN8MoreInfo18on_offset1_clickedEv
    //   MoreInfo::on_offset1_clicked();
    // 0x00090d68 (202 B) _ZN8MoreInfo18on_offset2_clickedEv
    //   MoreInfo::on_offset2_clicked();
    // 0x00090e34 (202 B) _ZN8MoreInfo18on_offset3_clickedEv
    //   MoreInfo::on_offset3_clicked();
    // 0x00090f00 (194 B) _ZN8MoreInfo25on_h_nozzle_inc_t_clickedEv
    //   MoreInfo::on_h_nozzle_inc_t_clicked();
    // 0x00090fc4 (194 B) _ZN8MoreInfo25on_h_nozzle_dec_t_clickedEv
    //   MoreInfo::on_h_nozzle_dec_t_clicked();
    // 0x00091088 (186 B) _ZN8MoreInfo25on_h_nozzle_start_clickedEv
    //   MoreInfo::on_h_nozzle_start_clicked();
    // 0x00091144 (124 B) _ZN8MoreInfo24on_h_nozzle_stop_clickedEv
    //   MoreInfo::on_h_nozzle_stop_clicked();
    // 0x000911c0 (198 B) _ZN8MoreInfo18on_tempInc_clickedEv
    //   MoreInfo::on_tempInc_clicked();
    // 0x00091288 (198 B) _ZN8MoreInfo18on_tempDec_clickedEv
    //   MoreInfo::on_tempDec_clicked();
    // 0x00091350 (2 B) _ZN8MoreInfo20on_tempStart_clickedEv
    //   MoreInfo::on_tempStart_clicked();
    // 0x00091354 (8 B) _ZN8MoreInfo19on_tempStop_clickedEv
    //   MoreInfo::on_tempStop_clicked();
    // 0x0009135c (782 B) _ZN8MoreInfo20on_switchEnv_clickedEv
    //   MoreInfo::on_switchEnv_clicked();
    // 0x0009166c (780 B) _ZN8MoreInfo18on_envLock_clickedEv
    //   MoreInfo::on_envLock_clicked();
    // 0x00091978 (612 B) _ZN8MoreInfo24slot_checkBedTemperatureEv
    //   MoreInfo::slot_checkBedTemperature();
    // 0x00091bdc (608 B) _ZN8MoreInfo27slot_checkNozzleTemperatureEv
    //   MoreInfo::slot_checkNozzleTemperature();
    // 0x00091e3c (1440 B) _ZN8MoreInfo19showInputShaperInfoE7QString
    //   MoreInfo::showInputShaperInfo(QString);
    // 0x000923dc (340 B) _ZN8MoreInfoD2Ev
    //   MoreInfo::~MoreInfo();
    // 0x000923dc (340 B) _ZN8MoreInfoD1Ev
    //   MoreInfo::~MoreInfo();
    // 0x00092530 (8 B) _ZThn8_N8MoreInfoD1Ev
    //   non-virtual thunk to MoreInfo::~MoreInfo();
    // 0x00092538 (18 B) _ZN8MoreInfoD0Ev
    //   MoreInfo::~MoreInfo();
    // 0x0009254c (8 B) _ZThn8_N8MoreInfoD0Ev
    //   non-virtual thunk to MoreInfo::~MoreInfo();
    // 0x00092554 (748 B) _ZN8MoreInfo10doPidStartEv
    //   MoreInfo::doPidStart();
    // 0x00092840 (760 B) _ZN8MoreInfo17on_startX_clickedEv
    //   MoreInfo::on_startX_clicked();
    // 0x00092b38 (760 B) _ZN8MoreInfo17on_startY_clickedEv
    //   MoreInfo::on_startY_clicked();
    // 0x00092e30 (696 B) _ZN8MoreInfoC1EP7QWidget
    //   MoreInfo::MoreInfo(QWidget*);
    // 0x00092e30 (696 B) _ZN8MoreInfoC2EP7QWidget
    //   MoreInfo::MoreInfo(QWidget*);
    // 0x000930e8 (660 B) _ZN8MoreInfo18on_zOffset_clickedEv
    //   MoreInfo::on_zOffset_clicked();
    // 0x00268208 (20 B) _ZNK8MoreInfo10metaObjectEv
    //   MoreInfo::metaObject() const;
    // 0x0026821c (902 B) _ZN8MoreInfo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   MoreInfo::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002685a4 (16 B) _ZN8MoreInfo15sig_pidCompleteEv
    //   MoreInfo::sig_pidComplete();
    // 0x002685b4 (44 B) _ZN8MoreInfo11qt_metacastEPKc
    //   MoreInfo::qt_metacast(char const*);
    // 0x002685e0 (48 B) _ZN8MoreInfo11qt_metacallEN11QMetaObject4CallEiPPv
    //   MoreInfo::qt_metacall(QMetaObject::Call, int, void**);
};
// ILP32-only pins (LP64 hosts widen pointers; cf. SetFanDialog.h).
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char moreinfo_assert_qobject_head[(sizeof(QObject) == 8) ? 1 : -1];
typedef char moreinfo_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char moreinfo_assert_ui[( __builtin_offsetof(MoreInfo, ui) == 0x14) ? 1 : -1];
typedef char moreinfo_assert_servo[( __builtin_offsetof(MoreInfo, m_servoAngle) == 0x28) ? 1 : -1];
typedef char moreinfo_assert_size[(sizeof(MoreInfo) == 0x2c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_MOREINFO_H
