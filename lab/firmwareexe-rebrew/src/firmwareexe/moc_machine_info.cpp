// Qt 4.8.6 moc TU for MachineInfo::qt_static_metacall (0x0026da28, 950 B)
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <string>

enum Language_Type { LANGUAGE_TYPE_0 = 0 };

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_copySuccessful();
    void sig_copyFailed();
    void sig_uploadSuccessful();
    void sig_uploadFailed();
    void translationLabel();
    void on_btnUpdate_pressed();
    void on_btnUpdate_clicked();
    void on_btnUpdate_released();
    void on_btnReset_pressed();
    void on_btnReset_clicked();
    void on_btnReset_released();
    void on_btnAdmReset_pressed();
    void on_btnAdmReset_clicked();
    void on_btnAdmReset_released();
    void on_btnLanguage_pressed();
    void on_btnLanguage_clicked();
    void on_btnLanguage_released();
    void on_btnName_pressed();
    void on_btnName_clicked();
    void on_btnName_released();
    void on_btnLicense_clicked();
    void on_btnLicense_pressed();
    void on_btnLicense_released();
    void on_btnLogs_pressed();
    void on_btnLogs_clicked();
    void on_btnLogs_released();
    void on_btnUpload_pressed();
    void on_btnUpload_released();
    void on_btnUpload_clicked();
    void receiveData(QString _t1);
    void receiveLocal(QString _t1);
    void chooseLanguage(Language_Type _t1);
    void chooseExtruderInfo(QString _t1);
    void slot_copySuccessful();
    void slot_copyFailed();
    void slot_uploadSuccessful();
    void slot_uploadFailed();
    void doTranslationLabel();
    void on_btnWeight_clicked();
    void on_btnWeight_pressed();
    void on_btnWeight_released();
    void on_btnFilament_clicked();
    void on_btnFilamentSwitch_clicked();
    void slot_debug();
    void on_back_pressed();
    void on_back_released();
    void on_btnSale_clicked();
    void on_btnSale_pressed();
    void on_btnSale_released();
    void on_btnMaintain_clicked();
    void on_btnMaintain_pressed();
    void on_btnMaintain_released();
    void on_btnSound_clicked();
    void on_btnSoundSwitch_clicked();
    void on_btnPower_clicked();
    void on_btnPowerSwitch_clicked();
    void on_btnLanguage2_clicked();
    void on_btnUpdate2_clicked();
    void on_btnName2_clicked();
    void on_btnName2_pressed();
    void on_btnName2_released();
    void on_btnUpdate2_pressed();
    void on_btnUpdate2_released();
    void on_btnLanguage2_pressed();
    void on_btnLanguage2_released();
    void on_left_clicked();
    void on_right_clicked();
    void on_btnAccount_clicked();
    void on_btnAccount_pressed();
    void on_btnAccount_released();
    void on_btnLocal_clicked();
    void on_btnLocal_pressed();
    void on_btnLocal_released();
    void on_btnLocal2_clicked();
    void on_btnLocal2_pressed();
    void on_btnLocal2_released();
    void on_btnExtruderType_clicked();
    void on_btnExtruderType_pressed();
    void on_btnExtruderType_released();
    void on_btnExtruderType2_clicked();
    void on_btnExtruderType2_pressed();
    void on_btnExtruderType2_released();
    void on_btnLcdSwitch_clicked();
    void on_btnLcd_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0026da28
// SYMBOL: _ZN11MachineInfo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MachineInfo::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        MachineInfo *_t = static_cast<MachineInfo *>(_o);
        switch (_id) {
        case 0: _t->sig_copySuccessful(); break;
        case 1: _t->sig_copyFailed(); break;
        case 2: _t->sig_uploadSuccessful(); break;
        case 3: _t->sig_uploadFailed(); break;
        case 4: _t->translationLabel(); break;
        case 5: _t->on_btnUpdate_pressed(); break;
        case 6: _t->on_btnUpdate_clicked(); break;
        case 7: _t->on_btnUpdate_released(); break;
        case 8: _t->on_btnReset_pressed(); break;
        case 9: _t->on_btnReset_clicked(); break;
        case 10: _t->on_btnReset_released(); break;
        case 11: _t->on_btnAdmReset_pressed(); break;
        case 12: _t->on_btnAdmReset_clicked(); break;
        case 13: _t->on_btnAdmReset_released(); break;
        case 14: _t->on_btnLanguage_pressed(); break;
        case 15: _t->on_btnLanguage_clicked(); break;
        case 16: _t->on_btnLanguage_released(); break;
        case 17: _t->on_btnName_pressed(); break;
        case 18: _t->on_btnName_clicked(); break;
        case 19: _t->on_btnName_released(); break;
        case 20: _t->on_btnLicense_clicked(); break;
        case 21: _t->on_btnLicense_pressed(); break;
        case 22: _t->on_btnLicense_released(); break;
        case 23: _t->on_btnLogs_pressed(); break;
        case 24: _t->on_btnLogs_clicked(); break;
        case 25: _t->on_btnLogs_released(); break;
        case 26: _t->on_btnUpload_pressed(); break;
        case 27: _t->on_btnUpload_released(); break;
        case 28: _t->on_btnUpload_clicked(); break;
        case 29: _t->receiveData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 30: _t->receiveLocal((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 31: _t->chooseLanguage((*reinterpret_cast< Language_Type(*)>(_a[1]))); break;
        case 32: _t->chooseExtruderInfo((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 33: _t->slot_copySuccessful(); break;
        case 34: _t->slot_copyFailed(); break;
        case 35: _t->slot_uploadSuccessful(); break;
        case 36: _t->slot_uploadFailed(); break;
        case 37: _t->doTranslationLabel(); break;
        case 38: _t->on_btnWeight_clicked(); break;
        case 39: _t->on_btnWeight_pressed(); break;
        case 40: _t->on_btnWeight_released(); break;
        case 41: _t->on_btnFilament_clicked(); break;
        case 42: _t->on_btnFilamentSwitch_clicked(); break;
        case 43: _t->slot_debug(); break;
        case 44: _t->on_back_pressed(); break;
        case 45: _t->on_back_released(); break;
        case 46: _t->on_btnSale_clicked(); break;
        case 47: _t->on_btnSale_pressed(); break;
        case 48: _t->on_btnSale_released(); break;
        case 49: _t->on_btnMaintain_clicked(); break;
        case 50: _t->on_btnMaintain_pressed(); break;
        case 51: _t->on_btnMaintain_released(); break;
        case 52: _t->on_btnSound_clicked(); break;
        case 53: _t->on_btnSoundSwitch_clicked(); break;
        case 54: _t->on_btnPower_clicked(); break;
        case 55: _t->on_btnPowerSwitch_clicked(); break;
        case 56: _t->on_btnLanguage2_clicked(); break;
        case 57: _t->on_btnUpdate2_clicked(); break;
        case 58: _t->on_btnName2_clicked(); break;
        case 59: _t->on_btnName2_pressed(); break;
        case 60: _t->on_btnName2_released(); break;
        case 61: _t->on_btnUpdate2_pressed(); break;
        case 62: _t->on_btnUpdate2_released(); break;
        case 63: _t->on_btnLanguage2_pressed(); break;
        case 64: _t->on_btnLanguage2_released(); break;
        case 65: _t->on_left_clicked(); break;
        case 66: _t->on_right_clicked(); break;
        case 67: _t->on_btnAccount_clicked(); break;
        case 68: _t->on_btnAccount_pressed(); break;
        case 69: _t->on_btnAccount_released(); break;
        case 70: _t->on_btnLocal_clicked(); break;
        case 71: _t->on_btnLocal_pressed(); break;
        case 72: _t->on_btnLocal_released(); break;
        case 73: _t->on_btnLocal2_clicked(); break;
        case 74: _t->on_btnLocal2_pressed(); break;
        case 75: _t->on_btnLocal2_released(); break;
        case 76: _t->on_btnExtruderType_clicked(); break;
        case 77: _t->on_btnExtruderType_pressed(); break;
        case 78: _t->on_btnExtruderType_released(); break;
        case 79: _t->on_btnExtruderType2_clicked(); break;
        case 80: _t->on_btnExtruderType2_pressed(); break;
        case 81: _t->on_btnExtruderType2_released(); break;
        case 82: _t->on_btnLcdSwitch_clicked(); break;
        case 83: _t->on_btnLcd_clicked(); break;
        default: ;
        }
    }
}

void MachineInfo::sig_copySuccessful() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
void MachineInfo::sig_copyFailed() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
void MachineInfo::sig_uploadSuccessful() { QMetaObject::activate(this, &staticMetaObject, 2, 0); }
void MachineInfo::sig_uploadFailed() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
void MachineInfo::translationLabel() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
