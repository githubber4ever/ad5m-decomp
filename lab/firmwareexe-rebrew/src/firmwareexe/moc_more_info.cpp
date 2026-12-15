// Qt 4.8.6 moc TU for MoreInfo::qt_static_metacall (0x0026821c, 902 B)
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <string>

// Stock moc_moreInfo.cpp includes a header with a static QString global
// (see _GLOBAL__sub_I__ZN8MoreInfo18qt_static_metacall... @ 0x000397a0),
// which takes &QString::~QString for __cxa_atexit and causes GCC 4.9.4 -O2
// to emit a cold out-of-line call to _ZN7QStringD1Ev in the EH landing pad.
static QString s_moreinfo_header_qstring("");

class MoreInfo : public QDialog {
    Q_OBJECT
public:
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
    void showInputShaperInfo(QString _t1);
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
};

// ADDRESS: FIRMWAREEXE 0x0026821c
// SYMBOL: _ZN8MoreInfo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MoreInfo::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        MoreInfo *_t = static_cast<MoreInfo *>(_o);
        switch (_id) {
        case 0: _t->sig_pidComplete(); break;
        case 1: _t->on_restart_clicked(); break;
        case 2: _t->on_switchEnv_clicked(); break;
        case 3: _t->on_envLock_clicked(); break;
        case 4: _t->slot_temp(); break;
        case 5: _t->on_btn0_clicked(); break;
        case 6: _t->on_btn1_clicked(); break;
        case 7: _t->on_btn2_clicked(); break;
        case 8: _t->on_btn3_clicked(); break;
        case 9: _t->on_btn4_clicked(); break;
        case 10: _t->on_btn5_clicked(); break;
        case 11: _t->on_btn6_clicked(); break;
        case 12: _t->on_btn7_clicked(); break;
        case 13: _t->on_btn8_clicked(); break;
        case 14: _t->on_btn9_clicked(); break;
        case 15: _t->on_btnPoint_clicked(); break;
        case 16: _t->on_negative_clicked(); break;
        case 17: _t->on_btnG_clicked(); break;
        case 18: _t->on_send_clicked(); break;
        case 19: _t->on_btnM_clicked(); break;
        case 20: _t->on_btnE_clicked(); break;
        case 21: _t->on_btnF_clicked(); break;
        case 22: _t->on_btnS_clicked(); break;
        case 23: _t->on_btnT_clicked(); break;
        case 24: _t->on_btnX_clicked(); break;
        case 25: _t->on_btnY_clicked(); break;
        case 26: _t->on_btnZ_clicked(); break;
        case 27: _t->on_btnSpace_clicked(); break;
        case 28: _t->on_remove_clicked(); break;
        case 29: _t->on_M112_clicked(); break;
        case 30: _t->on_restart2_clicked(); break;
        case 31: _t->on_chamberFan_clicked(); break;
        case 32: _t->on_clearScreen_clicked(); break;
        case 33: _t->on_extruderHeaterFan_clicked(); break;
        case 34: _t->on_testPin_clicked(); break;
        case 35: _t->on_bed_inc_t_clicked(); break;
        case 36: _t->on_bed_dec_t_clicked(); break;
        case 37: _t->on_bed_inc_clicked(); break;
        case 38: _t->on_bed_dec_clicked(); break;
        case 39: _t->on_bed_start_clicked(); break;
        case 40: _t->on_bed_stop_clicked(); break;
        case 41: _t->slot_checkBedTemperature(); break;
        case 42: _t->on_nozzle_inc_t_clicked(); break;
        case 43: _t->on_nozzle_dec_t_clicked(); break;
        case 44: _t->on_nozzle_inc_clicked(); break;
        case 45: _t->on_nozzle_dec_clicked(); break;
        case 46: _t->on_nozzle_start_clicked(); break;
        case 47: _t->on_nozzle_stop_clicked(); break;
        case 48: _t->slot_checkNozzleTemperature(); break;
        case 49: _t->on_getCfg_clicked(); break;
        case 50: _t->on_putCfg_clicked(); break;
        case 51: _t->on_xyInc_clicked(); break;
        case 52: _t->on_xyDec_clicked(); break;
        case 53: _t->on_xyStart_clicked(); break;
        case 54: _t->slot_xyTest(); break;
        case 55: _t->on_zInc_clicked(); break;
        case 56: _t->on_zDec_clicked(); break;
        case 57: _t->on_zStart_clicked(); break;
        case 58: _t->slot_zTest(); break;
        case 59: _t->on_startX_clicked(); break;
        case 60: _t->on_setX_clicked(); break;
        case 61: _t->on_startY_clicked(); break;
        case 62: _t->on_setY_clicked(); break;
        case 63: _t->showInputShaperInfo((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 64: _t->on_Home_clicked(); break;
        case 65: _t->on_close_clicked(); break;
        case 66: _t->on_saveconfig_clicked(); break;
        case 67: _t->on_filter0Fan_clicked(); break;
        case 68: _t->on_filter1Fan_clicked(); break;
        case 69: _t->on_home_clicked(); break;
        case 70: _t->on_startXY_clicked(); break;
        case 71: _t->on_xyStop_clicked(); break;
        case 72: _t->on_zStop_clicked(); break;
        case 73: _t->on_filament_clicked(); break;
        case 74: _t->on_pcbFan_clicked(); break;
        case 75: _t->on_servo_clicked(); break;
        case 76: _t->on_filter_inc_clicked(); break;
        case 77: _t->on_filter_dec_clicked(); break;
        case 78: _t->on_internelFan_clicked(); break;
        case 79: _t->on_external_clicked(); break;
        case 80: _t->on_pid_clicked(); break;
        case 81: _t->on_pid_inc_clicked(); break;
        case 82: _t->on_pid_dec_clicked(); break;
        case 83: _t->on_pidStart_clicked(); break;
        case 84: _t->on_pidSave_clicked(); break;
        case 85: _t->doPidStart(); break;
        case 86: _t->slot_pidComplete(); break;
        case 87: _t->on_zOffset_clicked(); break;
        case 88: _t->on_setOffset_clicked(); break;
        case 89: _t->on_offset1_clicked(); break;
        case 90: _t->on_offset2_clicked(); break;
        case 91: _t->on_offset3_clicked(); break;
        case 92: _t->on_h_nozzle_inc_t_clicked(); break;
        case 93: _t->on_h_nozzle_dec_t_clicked(); break;
        case 94: _t->on_h_nozzle_start_clicked(); break;
        case 95: _t->on_h_nozzle_stop_clicked(); break;
        case 96: _t->on_tempInc_clicked(); break;
        case 97: _t->on_tempDec_clicked(); break;
        case 98: _t->on_tempStart_clicked(); break;
        case 99: _t->on_tempStop_clicked(); break;
        default: ;
        }
    }
}

void MoreInfo::sig_pidComplete() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
