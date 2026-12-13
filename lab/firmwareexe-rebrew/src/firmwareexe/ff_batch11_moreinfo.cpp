#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QTextEdit>
#include <QtGui/QWidget>
#include <stdint.h>

// TU ownership (consolidated view; see rebrew-functions.toml for per-VA
// flags/status bindings -- do not move bodies without rebrew tooling):
//   MoreInfo     moreInfo.cpp      VA 0x0008cbc4-0x00091288  -O2 Qt
//   MachineInfo  machineInfo.cpp   VA 0x0019c4a4-0x0019fc54  -O2 Qt
// Ranges are disjoint (non-contiguous), so the two classes are kept as
// separate sections of this file only until their bindings can be split
// with rebrew tooling; they must not be merged with -O0 (ffsdk/OSS)
// TUs. Moc bodies for these classes live in moc_*.cpp TUs.
// Verified in firmwareExe .symtab (numeric VA order): MoreInfo bodies
// are one contiguous FUNC run 0x0008cbc4 (slot_temp) .. 0x00091288
// (on_tempDec_clicked); MachineInfo bodies are one run 0x0019c4a4
// (on_btnUpdate_pressed) .. 0x0019fc54 (on_btnLcd_clicked). The runs
// are disjoint, i.e. distinct original .o files (moreInfo.cpp /
// machineInfo.cpp), so each class below is a self-contained section
// (Ui struct, class declaration, bodies VA-ascending) and the two
// classes are never interleaved. Both runs are -O2 Qt and thus
// flag-compatible with each other, but rebrew-functions.toml binds
// every VA here to THIS filename: splitting into stock-named
// moreinfo.cpp + machine_info.cpp (machine_info.cpp already exists
// for the thin forwarding wrappers at 0x0019c570..) must go through
// rebrew rebind tooling, never hand moves or hand-editing the toml.
// Moc bodies stay in moc_*.cpp TUs. Never merge -O0 ffsdk/OSS TUs.

// Stock moreInfo.cpp/machineInfo.cpp each own a file-local ICON_PATH
// (_ZL9ICON_PATH, 4B in .bss; 173 such copies in .symtab, no global
// _Z9ICON_PATH). Keep this TU's copy file-local too, not extern.
static QString ICON_PATH;

enum APIType {
    APIType_0 = 0
};

class SerialObject {
public:
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    QString getTemperatureStr();
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};

class Config {
public:
    bool getPowerStatus();
    void setPowerStatus(bool status);
    bool getBuzzerStatus();
    void setBuzzerStatus(bool status);
    bool getLcdProtect();
    void setLcdProtect(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

// Stock base is QDialog: _ZTI15WaitMovieDialog -> _ZTI7QDialog and
// _ZN15WaitMovieDialog16staticMetaObjectE superdata ->
// _ZN7QDialog16staticMetaObjectE (.rodata, 0x3d89d8). QWidget was wrong.
class WaitMovieDialog : public QDialog {
public:
    uint8_t pad_14[0x28 - 0x14];
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
};

// ============================================================
// MoreInfo section (moreInfo.cpp, VA 0x0008cbc4-0x00091288, -O2 Qt)
// ============================================================
namespace Ui {

struct MoreInfo {
    uint8_t pad_00[0x08];
    QTextEdit *textEdit;        // 0x08 (Ui name per ff_batch7_ui.cpp/ff_batch10_ui_core.cpp MoreInfoUi)
    uint8_t pad_0c[0x64 - 0x0c];
    QLineEdit *h_nozzle_t;      // 0x64
    uint8_t pad_68[0xa4 - 0x68];
    QLineEdit *lineEdit;        // 0xa4
    uint8_t pad_a8[0xac - 0xa8];
    QTextEdit *textEdit2;       // 0xac (second QTextEdit; only use appends M112 reply)
    uint8_t pad_b0[0x104 - 0xb0];
    QLineEdit *bed_val;         // 0x104
    QLineEdit *bed_t;           // 0x108
    uint8_t pad_10c[0x130 - 0x10c];
    QLineEdit *nozzle_val;      // 0x130
    QLineEdit *nozzle_t;        // 0x134
    uint8_t pad_138[0x140 - 0x138];
    QLabel *tempLabel;          // 0x140
    uint8_t pad_144[0x160 - 0x144];
    QLineEdit *xy_val;          // 0x160
    uint8_t pad_164[0x180 - 0x164];
    QLineEdit *z_val;           // 0x180
    uint8_t pad_184[0x19c - 0x184];
    QLineEdit *filter_val;      // 0x19c
    uint8_t pad_1a0[0x1b4 - 0x1a0];
    QLineEdit *pid_val;         // 0x1b4
    uint8_t pad_1b8[0x1c8 - 0x1b8];
    QLineEdit *temp_val;        // 0x1c8
    uint8_t pad_1cc[0x1e4 - 0x1cc];
    QTextEdit *shaperTextEdit;  // 0x1e4
    uint8_t pad_1e8[0x1f4 - 0x1e8];
    QLineEdit *xLineEdit;       // 0x1f4
    QLineEdit *yLineEdit;       // 0x1f8
};

} // namespace Ui

// Stock base is QDialog: _ZTI8MoreInfo -> _ZTI7QDialog, staticMetaObject
// (0x3d6218) super = _ZN7QDialog16staticMetaObjectE, qt_metacall PLT ->
// QDialog::qt_metacall, 100 methods / 1 signal in qt_meta_data_MoreInfo.
class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;         // 0x14
    SerialObject *m_serial;   // 0x18
    uint8_t pad_1c;           // 0x1c (no accessor in any TU yet)
    // Canonical bool block, consolidated across TUs (layouts agree, this
    // TU previously left +0x1d/+0x21/+0x23/+0x24 inside opaque pads):
    //   ff_batch10_ui_core.cpp MoreInfo: m_extruderHeaterFanOff +0x1d,
    //     m_pcbFanOn +0x21 (toggled in on_pcbFan_clicked), m_xyStop +0x23
    //   flashforge_ui.cpp MoreInfo: m_xyStop +0x23 (on_xyStop_clicked),
    //     m_zStop +0x24 (on_zStop_clicked)
    // m_extruderHeaterFanOff is declared-only there (handler declared,
    // not defined in ui_core); kept for layout parity, unused here.
    bool m_extruderHeaterFanOff; // 0x1d
    bool m_testPin;           // 0x1e
    bool m_filter0Fan;        // 0x1f
    bool m_filter1Fan;        // 0x20
    bool m_pcbFanOn;          // 0x21
    uint8_t pad_22;           // 0x22
    bool m_xyStop;            // 0x23
    bool m_zStop;             // 0x24

    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void sig_pidComplete(); // Qt signal, local index 0 (qt_meta_data_MoreInfo 0x3d6a64: 100 methods, 1 signal)

    void slot_temp();
    void slot_checkBedTemperature();
    void slot_checkNozzleTemperature();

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
    void on_testPin_clicked();

    void on_bed_inc_t_clicked();
    void on_bed_dec_t_clicked();
    void on_bed_inc_clicked();
    void on_bed_dec_clicked();
    void on_bed_start_clicked();
    void on_nozzle_inc_t_clicked();
    void on_nozzle_dec_t_clicked();
    void on_nozzle_inc_clicked();
    void on_nozzle_dec_clicked();
    void on_nozzle_start_clicked();
    void on_xyInc_clicked();
    void on_xyDec_clicked();
    void on_zInc_clicked();
    void on_zDec_clicked();
    void on_setX_clicked();
    void on_setY_clicked();
    void doShaperCalibrateX();
    void doShaperCalibrateY();
    void on_Home_clicked();
    void on_filter0Fan_clicked();
    void on_filter1Fan_clicked();
    void on_startXY_clicked();
    void on_filament_clicked();
    void on_filter_inc_clicked();
    void on_filter_dec_clicked();
    void on_pid_clicked();
    void on_pid_inc_clicked();
    void on_pid_dec_clicked();
    void pthreadDoPidCalibrate();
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
};

// ============================================================
// MachineInfo section (machineInfo.cpp, VA 0x0019c4a4-0x0019fc54, -O2 Qt)
// ============================================================
namespace Ui {
struct MachineInfo {
    uint8_t pad_00[0x04];
    QWidget *frame2;                   // 0x04
    uint8_t pad_08[0x10 - 0x08];
    QPushButton *btnSoundSwitch;       // 0x10
    uint8_t pad_14[0x28 - 0x14];
    QPushButton *btnPowerSwitch;       // 0x28
    uint8_t pad_2c[0x30 - 0x2c];
    QPushButton *btnLanguage;          // 0x30
    QPushButton *btnLanguageIcon;      // 0x34
    QPushButton *btnLanguage2;         // 0x38
    uint8_t pad_3c[0x44 - 0x3c];
    QPushButton *btnLcdSwitch;         // 0x44
    uint8_t pad_48[0x4c - 0x48];
    QPushButton *btnAdmReset;          // 0x4c
    QPushButton *btnAdmResetIcon;      // 0x50
    QWidget *frame1;                   // 0x54
    uint8_t pad_58[0x5c - 0x58];
    QPushButton *btnName;              // 0x5c
    QPushButton *btnNameIcon;          // 0x60
    QPushButton *btnName2;             // 0x64
    uint8_t pad_68[0x6c - 0x68];
    QPushButton *btnUpdate;            // 0x6c
    QPushButton *btnUpdateIcon;        // 0x70
    QPushButton *btnUpdate2;           // 0x74
    uint8_t pad_78[0x7c - 0x78];
    QPushButton *btnAccount;           // 0x7c
    QPushButton *btnAccountIcon;       // 0x80
    uint8_t pad_84[0x88 - 0x84];
    QPushButton *btnLocal;             // 0x88
    QPushButton *btnLocalIcon;         // 0x8c
    QPushButton *btnLocal2;            // 0x90
    uint8_t pad_94[0x98 - 0x94];
    QPushButton *btnExtruderType;      // 0x98
    QPushButton *btnExtruderTypeIcon;  // 0x9c
    QPushButton *btnExtruderType2;     // 0xa0
    uint8_t pad_a4[0xac - 0xa4];
    QPushButton *left;                 // 0xac
    QPushButton *right;                // 0xb0
    QPushButton *pageBtn;              // 0xb4
    QWidget *frame3;                   // 0xb8
    uint8_t pad_bc[0xc0 - 0xbc];
    QPushButton *btnReset;             // 0xc0
    QPushButton *btnResetIcon;         // 0xc4
    uint8_t pad_c8[0xcc - 0xc8];
    QPushButton *btnSale;              // 0xcc
    QPushButton *btnSaleIcon;          // 0xd0
    uint8_t pad_d4[0xd8 - 0xd4];
    QPushButton *btnMaintain;          // 0xd8
    QPushButton *btnMaintainIcon;      // 0xdc
    uint8_t pad_e0[0xe4 - 0xe0];
    QPushButton *btnLicense;           // 0xe4
    QPushButton *btnLicenseIcon;       // 0xe8
    uint8_t pad_ec[0xf0 - 0xec];
    QPushButton *btnLogs;              // 0xf0
    QPushButton *btnLogsIcon;          // 0xf4
    QWidget *frame4;                   // 0xf8
    uint8_t pad_fc[0x100 - 0xfc];
    QPushButton *btnWeight;            // 0x100
    QPushButton *btnWeightIcon;        // 0x104
    QPushButton *btnUpload;            // 0x108
    uint8_t pad_10c[0x110 - 0x10c];
    QPushButton *btnUploadIcon;        // 0x110
};
} // namespace Ui

// Stock base is QDialog: _ZTI11MachineInfo -> _ZTI7QDialog, staticMetaObject
// super = _ZN7QDialog16staticMetaObjectE (same evidence as MoreInfo).
class MachineInfo : public QDialog {
public:
    Ui::MachineInfo *ui;      // 0x14
    uint8_t pad_18[0x04];     // 0x18 (no accessor in any TU yet)
    // +0x1c back-timer: machine_info.cpp on_back_pressed/released
    // (start/stop via m_backTimer), ff_batch7_extra.cpp slot_debug
    // (m_timer->stop() at same slot). Not touched by this TU.
    QTimer *m_backTimer;      // 0x1c

    void on_btnUpdate_pressed();
    void on_btnUpdate_released();
    void on_btnLogs_pressed();
    void on_btnLogs_released();
    void on_btnUpload_pressed();
    void on_btnUpload_released();
    void on_btnName_pressed();
    void on_btnName_released();
    void on_btnLicense_pressed();
    void on_btnLicense_released();
    void on_btnLanguage_pressed();
    void on_btnLanguage_released();
    void on_btnWeight_pressed();
    void on_btnWeight_released();
    void on_btnAdmReset_pressed();
    void on_btnAdmReset_released();
    void on_btnReset_pressed();
    void on_btnReset_released();
    void updatePowerOff();
    void on_btnPower_clicked();
    void on_btnSale_pressed();
    void on_btnSale_released();
    void on_btnMaintain_pressed();
    void on_btnMaintain_released();
    void on_btnSound_clicked();
    void on_left_clicked();
    void on_right_clicked();
    void on_btnAccount_pressed();
    void on_btnAccount_released();
    void on_btnLocal_pressed();
    void on_btnLocal_released();
    void on_btnExtruderType_pressed();
    void on_btnExtruderType_released();
    void on_btnLcd_clicked();
};

// --- MoreInfo (moreinfo.cpp, VA 0x0008cbc4-0x00091288) ---
// MachineInfo implementations follow after all MoreInfo implementations.

// ADDRESS: FIRMWAREEXE 0x0008cbc4
// SYMBOL: _ZN8MoreInfo9slot_tempEv
void MoreInfo::slot_temp()
{
    ui->textEdit->append(m_serial->getTemperatureStr().trimmed());
    ui->tempLabel->setText(m_serial->getTemperatureStr().trimmed());
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
}

// ADDRESS: FIRMWAREEXE 0x0008ce1c
// SYMBOL: _ZN8MoreInfo15on_btn0_clickedEv
void MoreInfo::on_btn0_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "0");
}

// ADDRESS: FIRMWAREEXE 0x0008cedc
// SYMBOL: _ZN8MoreInfo15on_btn1_clickedEv
void MoreInfo::on_btn1_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "1");
}

// ADDRESS: FIRMWAREEXE 0x0008cf9c
// SYMBOL: _ZN8MoreInfo15on_btn2_clickedEv
void MoreInfo::on_btn2_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "2");
}

// ADDRESS: FIRMWAREEXE 0x0008d05c
// SYMBOL: _ZN8MoreInfo15on_btn3_clickedEv
void MoreInfo::on_btn3_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "3");
}

// ADDRESS: FIRMWAREEXE 0x0008d11c
// SYMBOL: _ZN8MoreInfo15on_btn4_clickedEv
void MoreInfo::on_btn4_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "4");
}

// ADDRESS: FIRMWAREEXE 0x0008d1dc
// SYMBOL: _ZN8MoreInfo15on_btn5_clickedEv
void MoreInfo::on_btn5_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "5");
}

// ADDRESS: FIRMWAREEXE 0x0008d29c
// SYMBOL: _ZN8MoreInfo15on_btn6_clickedEv
void MoreInfo::on_btn6_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "6");
}

// ADDRESS: FIRMWAREEXE 0x0008d35c
// SYMBOL: _ZN8MoreInfo15on_btn7_clickedEv
void MoreInfo::on_btn7_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "7");
}

// ADDRESS: FIRMWAREEXE 0x0008d41c
// SYMBOL: _ZN8MoreInfo15on_btn8_clickedEv
void MoreInfo::on_btn8_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "8");
}

// ADDRESS: FIRMWAREEXE 0x0008d4dc
// SYMBOL: _ZN8MoreInfo15on_btn9_clickedEv
void MoreInfo::on_btn9_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "9");
}

// ADDRESS: FIRMWAREEXE 0x0008d59c
// SYMBOL: _ZN8MoreInfo19on_btnPoint_clickedEv
void MoreInfo::on_btnPoint_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + ".");
}

// ADDRESS: FIRMWAREEXE 0x0008d65c
// SYMBOL: _ZN8MoreInfo19on_negative_clickedEv
void MoreInfo::on_negative_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "-");
}

// ADDRESS: FIRMWAREEXE 0x0008d71c
// SYMBOL: _ZN8MoreInfo15on_btnG_clickedEv
void MoreInfo::on_btnG_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "G");
}

// ADDRESS: FIRMWAREEXE 0x0008d7dc
// SYMBOL: _ZN8MoreInfo15on_btnM_clickedEv
void MoreInfo::on_btnM_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "M");
}

// ADDRESS: FIRMWAREEXE 0x0008d89c
// SYMBOL: _ZN8MoreInfo15on_btnE_clickedEv
void MoreInfo::on_btnE_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "E");
}

// ADDRESS: FIRMWAREEXE 0x0008d95c
// SYMBOL: _ZN8MoreInfo15on_btnF_clickedEv
void MoreInfo::on_btnF_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "F");
}

// ADDRESS: FIRMWAREEXE 0x0008da1c
// SYMBOL: _ZN8MoreInfo15on_btnS_clickedEv
void MoreInfo::on_btnS_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "S");
}

// ADDRESS: FIRMWAREEXE 0x0008dadc
// SYMBOL: _ZN8MoreInfo15on_btnT_clickedEv
void MoreInfo::on_btnT_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "T");
}

// ADDRESS: FIRMWAREEXE 0x0008db9c
// SYMBOL: _ZN8MoreInfo15on_btnX_clickedEv
void MoreInfo::on_btnX_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "X");
}

// ADDRESS: FIRMWAREEXE 0x0008dc5c
// SYMBOL: _ZN8MoreInfo15on_btnY_clickedEv
void MoreInfo::on_btnY_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "Y");
}

// ADDRESS: FIRMWAREEXE 0x0008dd1c
// SYMBOL: _ZN8MoreInfo15on_btnZ_clickedEv
void MoreInfo::on_btnZ_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "Z");
}

// ADDRESS: FIRMWAREEXE 0x0008dddc
// SYMBOL: _ZN8MoreInfo19on_btnSpace_clickedEv
void MoreInfo::on_btnSpace_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + " ");
}

// ADDRESS: FIRMWAREEXE 0x0008de9c
// SYMBOL: _ZN8MoreInfo17on_remove_clickedEv
void MoreInfo::on_remove_clicked()
{
    QString str = ui->lineEdit->text();
    str = str.left(str.length() - 1);
    ui->lineEdit->setText(str);
}

// ADDRESS: FIRMWAREEXE 0x0008e00c
// SYMBOL: _ZN8MoreInfo15on_M112_clickedEv
void MoreInfo::on_M112_clicked()
{
    QString str = m_serial->sendGcodeCmd("M112", true, APIType_0, false, false);
    ui->textEdit2->append("M112 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x0008e5ac
// SYMBOL: _ZN8MoreInfo18on_testPin_clickedEv
void MoreInfo::on_testPin_clicked()
{
    if (m_testPin) {
        m_testPin = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=1", true, APIType_0, false, false);
    } else {
        m_testPin = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=0", true, APIType_0, false, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0008e6a4
// SYMBOL: _ZN8MoreInfo20on_bed_inc_t_clickedEv
void MoreInfo::on_bed_inc_t_clicked()
{
    int val = ui->bed_t->text().toInt();
    ui->bed_t->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e76c
// SYMBOL: _ZN8MoreInfo20on_bed_dec_t_clickedEv
void MoreInfo::on_bed_dec_t_clicked()
{
    int val = ui->bed_t->text().toInt();
    ui->bed_t->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e834
// SYMBOL: _ZN8MoreInfo18on_bed_inc_clickedEv
void MoreInfo::on_bed_inc_clicked()
{
    int val = ui->bed_val->text().toInt();
    ui->bed_val->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e8fc
// SYMBOL: _ZN8MoreInfo18on_bed_dec_clickedEv
void MoreInfo::on_bed_dec_clicked()
{
    int val = ui->bed_val->text().toInt();
    ui->bed_val->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e9c4
// SYMBOL: _ZN8MoreInfo20on_bed_start_clickedEv
void MoreInfo::on_bed_start_clicked()
{
    m_serial->setPlatformHeat(ui->bed_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}

// ADDRESS: FIRMWAREEXE 0x0008ea2c
// SYMBOL: _ZN8MoreInfo23on_nozzle_inc_t_clickedEv
void MoreInfo::on_nozzle_inc_t_clicked()
{
    int val = ui->nozzle_t->text().toInt();
    ui->nozzle_t->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008eaf4
// SYMBOL: _ZN8MoreInfo23on_nozzle_dec_t_clickedEv
void MoreInfo::on_nozzle_dec_t_clicked()
{
    int val = ui->nozzle_t->text().toInt();
    ui->nozzle_t->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008ebbc
// SYMBOL: _ZN8MoreInfo21on_nozzle_inc_clickedEv
void MoreInfo::on_nozzle_inc_clicked()
{
    int val = ui->nozzle_val->text().toInt();
    ui->nozzle_val->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008ec84
// SYMBOL: _ZN8MoreInfo21on_nozzle_dec_clickedEv
void MoreInfo::on_nozzle_dec_clicked()
{
    int val = ui->nozzle_val->text().toInt();
    ui->nozzle_val->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008ed4c
// SYMBOL: _ZN8MoreInfo23on_nozzle_start_clickedEv
void MoreInfo::on_nozzle_start_clicked()
{
    m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}

// ADDRESS: FIRMWAREEXE 0x0008f0c8
// SYMBOL: _ZN8MoreInfo16on_xyInc_clickedEv
void MoreInfo::on_xyInc_clicked()
{
    int val = ui->xy_val->text().toInt();
    ui->xy_val->setText(QString().number(val + 100));
}

// ADDRESS: FIRMWAREEXE 0x0008f190
// SYMBOL: _ZN8MoreInfo16on_xyDec_clickedEv
void MoreInfo::on_xyDec_clicked()
{
    int val = ui->xy_val->text().toInt();
    ui->xy_val->setText(QString().number(val - 100));
}

// ADDRESS: FIRMWAREEXE 0x0008f608
// SYMBOL: _ZN8MoreInfo15on_zInc_clickedEv
void MoreInfo::on_zInc_clicked()
{
    int val = ui->z_val->text().toInt();
    ui->z_val->setText(QString().number(val + 50));
}

// ADDRESS: FIRMWAREEXE 0x0008f6d0
// SYMBOL: _ZN8MoreInfo15on_zDec_clickedEv
void MoreInfo::on_zDec_clicked()
{
    int val = ui->z_val->text().toInt();
    ui->z_val->setText(QString().number(val - 50));
}

// ADDRESS: FIRMWAREEXE 0x0008f950
// SYMBOL: _ZN8MoreInfo15on_setX_clickedEv
void MoreInfo::on_setX_clicked()
{
    QString cmd = "SET_INPUT_SHAPER " + ui->xLineEdit->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->shaperTextEdit->append(ret);
}

// ADDRESS: FIRMWAREEXE 0x0008fa48
// SYMBOL: _ZN8MoreInfo15on_setY_clickedEv
void MoreInfo::on_setY_clicked()
{
    QString cmd = "SET_INPUT_SHAPER " + ui->yLineEdit->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->shaperTextEdit->append(ret);
}

// ADDRESS: FIRMWAREEXE 0x0008fb40
// SYMBOL: _ZN8MoreInfo18doShaperCalibrateXEv
void MoreInfo::doShaperCalibrateX()
{
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=X", true, APIType_0, false, true);
}

// ADDRESS: FIRMWAREEXE 0x0008fbc0
// SYMBOL: _ZN8MoreInfo18doShaperCalibrateYEv
void MoreInfo::doShaperCalibrateY()
{
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=Y", true, APIType_0, false, true);
}

// ADDRESS: FIRMWAREEXE 0x0008fc40
// SYMBOL: _ZN8MoreInfo15on_Home_clickedEv
void MoreInfo::on_Home_clicked()
{
    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Homing, please wait."));
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    m_serial->sendGcodeCmd("G28", true, APIType_0, false, false);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0008feac
// SYMBOL: _ZN8MoreInfo21on_filter0Fan_clickedEv
void MoreInfo::on_filter0Fan_clicked()
{
    if (m_filter0Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter0Fan = !m_filter0Fan;
}

// ADDRESS: FIRMWAREEXE 0x0008ffa0
// SYMBOL: _ZN8MoreInfo21on_filter1Fan_clickedEv
void MoreInfo::on_filter1Fan_clicked()
{
    if (m_filter1Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter1Fan = !m_filter1Fan;
}

// ADDRESS: FIRMWAREEXE 0x000900a8
// SYMBOL: _ZN8MoreInfo18on_startXY_clickedEv
void MoreInfo::on_startXY_clicked()
{
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE", true, APIType_0, false, true);
}

// ADDRESS: FIRMWAREEXE 0x0009011c
// SYMBOL: _ZN8MoreInfo19on_filament_clickedEv
void MoreInfo::on_filament_clicked()
{
    QString str = m_serial->sendGcodeCmd("QUERY_FILAMENT_SENSOR SENSOR=e0_sensor", true, APIType_0, false, false);
    ui->textEdit->append("eSensor ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x000903fc
// SYMBOL: _ZN8MoreInfo21on_filter_inc_clickedEv
void MoreInfo::on_filter_inc_clicked()
{
    int val = ui->filter_val->text().toInt();
    ui->filter_val->setText(QString().number(val + 10));
}

// ADDRESS: FIRMWAREEXE 0x000904c4
// SYMBOL: _ZN8MoreInfo21on_filter_dec_clickedEv
void MoreInfo::on_filter_dec_clicked()
{
    int val = ui->filter_val->text().toInt();
    ui->filter_val->setText(QString().number(val - 10));
}

// ADDRESS: FIRMWAREEXE 0x0009079c
// SYMBOL: _ZN8MoreInfo14on_pid_clickedEv
void MoreInfo::on_pid_clicked()
{
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090868
// SYMBOL: _ZN8MoreInfo18on_pid_inc_clickedEv
void MoreInfo::on_pid_inc_clicked()
{
    int val = ui->pid_val->text().toInt();
    ui->pid_val->setText(QString().number(val + 5));
}

// ADDRESS: FIRMWAREEXE 0x00090930
// SYMBOL: _ZN8MoreInfo18on_pid_dec_clickedEv
void MoreInfo::on_pid_dec_clicked()
{
    int val = ui->pid_val->text().toInt();
    ui->pid_val->setText(QString().number(val - 5));
}

// ADDRESS: FIRMWAREEXE 0x00090a20
// SYMBOL: _ZN8MoreInfo21pthreadDoPidCalibrateEv
void MoreInfo::pthreadDoPidCalibrate()
{
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
    sig_pidComplete();
}

// ADDRESS: FIRMWAREEXE 0x00090bd0
// SYMBOL: _ZN8MoreInfo20on_setOffset_clickedEv
void MoreInfo::on_setOffset_clicked()
{
    QString str = m_serial->sendGcodeCmd("Z_OFFSET_APPLY_PROBE", true, APIType_0, false, false);
    ui->textEdit->append("Z_OFFSET_APPLY_PROBE ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090c9c
// SYMBOL: _ZN8MoreInfo18on_offset1_clickedEv
void MoreInfo::on_offset1_clicked()
{
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=1.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=1.0 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090d68
// SYMBOL: _ZN8MoreInfo18on_offset2_clickedEv
void MoreInfo::on_offset2_clicked()
{
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=2.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=2.0 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090e34
// SYMBOL: _ZN8MoreInfo18on_offset3_clickedEv
void MoreInfo::on_offset3_clicked()
{
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=3.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=3.0 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090f00
// SYMBOL: _ZN8MoreInfo25on_h_nozzle_inc_t_clickedEv
void MoreInfo::on_h_nozzle_inc_t_clicked()
{
    int val = ui->h_nozzle_t->text().toInt();
    ui->h_nozzle_t->setText(QString().number(val + 5));
}

// ADDRESS: FIRMWAREEXE 0x00090fc4
// SYMBOL: _ZN8MoreInfo25on_h_nozzle_dec_t_clickedEv
void MoreInfo::on_h_nozzle_dec_t_clicked()
{
    int val = ui->h_nozzle_t->text().toInt();
    ui->h_nozzle_t->setText(QString().number(val - 5));
}

// ADDRESS: FIRMWAREEXE 0x00091088
// SYMBOL: _ZN8MoreInfo25on_h_nozzle_start_clickedEv
void MoreInfo::on_h_nozzle_start_clicked()
{
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
}

// ADDRESS: FIRMWAREEXE 0x00091144
// SYMBOL: _ZN8MoreInfo24on_h_nozzle_stop_clickedEv
void MoreInfo::on_h_nozzle_stop_clicked()
{
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(0);
}

// ADDRESS: FIRMWAREEXE 0x000911c0
// SYMBOL: _ZN8MoreInfo18on_tempInc_clickedEv
void MoreInfo::on_tempInc_clicked()
{
    int val = ui->temp_val->text().toInt();
    ui->temp_val->setText(QString().number(val + 5));
}

// ADDRESS: FIRMWAREEXE 0x00091288
// SYMBOL: _ZN8MoreInfo18on_tempDec_clickedEv
void MoreInfo::on_tempDec_clicked()
{
    int val = ui->temp_val->text().toInt();
    ui->temp_val->setText(QString().number(val - 5));
}

// --- MachineInfo (machineinfo.cpp, VA 0x0019c4a4-0x0019fc54) ---

// ADDRESS: FIRMWAREEXE 0x0019c4a4
// SYMBOL: _ZN11MachineInfo20on_btnUpdate_pressedEv
void MachineInfo::on_btnUpdate_pressed()
{
    ui->btnUpdate->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUpdate2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUpdateIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c574
// SYMBOL: _ZN11MachineInfo21on_btnUpdate_releasedEv
void MachineInfo::on_btnUpdate_released()
{
    ui->btnUpdate->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUpdate2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUpdateIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c808
// SYMBOL: _ZN11MachineInfo18on_btnLogs_pressedEv
void MachineInfo::on_btnLogs_pressed()
{
    ui->btnLogs->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLogsIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c89c
// SYMBOL: _ZN11MachineInfo19on_btnLogs_releasedEv
void MachineInfo::on_btnLogs_released()
{
    ui->btnLogs->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLogsIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c930
// SYMBOL: _ZN11MachineInfo20on_btnUpload_pressedEv
void MachineInfo::on_btnUpload_pressed()
{
    ui->btnUpload->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUploadIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c9c4
// SYMBOL: _ZN11MachineInfo21on_btnUpload_releasedEv
void MachineInfo::on_btnUpload_released()
{
    ui->btnUpload->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUploadIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d020
// SYMBOL: _ZN11MachineInfo18on_btnName_pressedEv
void MachineInfo::on_btnName_pressed()
{
    ui->btnName->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnName2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnNameIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d0ec
// SYMBOL: _ZN11MachineInfo19on_btnName_releasedEv
void MachineInfo::on_btnName_released()
{
    ui->btnName->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnName2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnNameIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d394
// SYMBOL: _ZN11MachineInfo21on_btnLicense_pressedEv
void MachineInfo::on_btnLicense_pressed()
{
    ui->btnLicense->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLicenseIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d428
// SYMBOL: _ZN11MachineInfo22on_btnLicense_releasedEv
void MachineInfo::on_btnLicense_released()
{
    ui->btnLicense->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLicenseIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d4bc
// SYMBOL: _ZN11MachineInfo22on_btnLanguage_pressedEv
void MachineInfo::on_btnLanguage_pressed()
{
    ui->btnLanguage->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLanguage2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLanguageIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d58c
// SYMBOL: _ZN11MachineInfo23on_btnLanguage_releasedEv
void MachineInfo::on_btnLanguage_released()
{
    ui->btnLanguage->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLanguage2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLanguageIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d6bc
// SYMBOL: _ZN11MachineInfo20on_btnWeight_pressedEv
void MachineInfo::on_btnWeight_pressed()
{
    ui->btnWeight->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnWeightIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d750
// SYMBOL: _ZN11MachineInfo21on_btnWeight_releasedEv
void MachineInfo::on_btnWeight_released()
{
    ui->btnWeight->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnWeightIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d944
// SYMBOL: _ZN11MachineInfo22on_btnAdmReset_pressedEv
void MachineInfo::on_btnAdmReset_pressed()
{
    ui->btnAdmReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnAdmResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d9d4
// SYMBOL: _ZN11MachineInfo23on_btnAdmReset_releasedEv
void MachineInfo::on_btnAdmReset_released()
{
    ui->btnAdmReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnAdmResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019da64
// SYMBOL: _ZN11MachineInfo19on_btnReset_pressedEv
void MachineInfo::on_btnReset_pressed()
{
    ui->btnReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019daf8
// SYMBOL: _ZN11MachineInfo20on_btnReset_releasedEv
void MachineInfo::on_btnReset_released()
{
    ui->btnReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019ea64
// SYMBOL: _ZN11MachineInfo14updatePowerOffEv
void MachineInfo::updatePowerOff()
{
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x0019ebd4
// SYMBOL: _ZN11MachineInfo19on_btnPower_clickedEv
void MachineInfo::on_btnPower_clicked()
{
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setPowerStatus(false);
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setPowerStatus(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019eecc
// SYMBOL: _ZN11MachineInfo18on_btnSale_pressedEv
void MachineInfo::on_btnSale_pressed()
{
    ui->btnSale->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnSaleIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019ef60
// SYMBOL: _ZN11MachineInfo19on_btnSale_releasedEv
void MachineInfo::on_btnSale_released()
{
    ui->btnSale->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnSaleIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f02c
// SYMBOL: _ZN11MachineInfo22on_btnMaintain_pressedEv
void MachineInfo::on_btnMaintain_pressed()
{
    ui->btnMaintain->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnMaintainIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f0c0
// SYMBOL: _ZN11MachineInfo23on_btnMaintain_releasedEv
void MachineInfo::on_btnMaintain_released()
{
    ui->btnMaintain->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnMaintainIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f154
// SYMBOL: _ZN11MachineInfo19on_btnSound_clickedEv
void MachineInfo::on_btnSound_clicked()
{
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setBuzzerStatus(false);
    } else {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setBuzzerStatus(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019f2e0
// SYMBOL: _ZN11MachineInfo15on_left_clickedEv
void MachineInfo::on_left_clicked()
{
    ui->left->setEnabled(false);
    ui->pageBtn->setText("1/2");
    ui->right->setEnabled(true);
    ui->frame1->move(20, 65);
    ui->frame2->move(370, 65);
    ui->frame3->move(20, 65);
    ui->frame4->move(370, 65);
    ui->frame1->show();
    ui->frame2->show();
    ui->frame3->hide();
    ui->frame4->hide();
}

// ADDRESS: FIRMWAREEXE 0x0019f3d0
// SYMBOL: _ZN11MachineInfo16on_right_clickedEv
void MachineInfo::on_right_clicked()
{
    ui->left->setEnabled(true);
    ui->pageBtn->setText("2/2");
    ui->right->setEnabled(false);
    ui->frame1->move(20, 65);
    ui->frame2->move(370, 65);
    ui->frame3->move(20, 65);
    ui->frame4->move(370, 65);
    ui->frame1->hide();
    ui->frame2->hide();
    ui->frame3->show();
    ui->frame4->show();
}

// ADDRESS: FIRMWAREEXE 0x0019f500
// SYMBOL: _ZN11MachineInfo21on_btnAccount_pressedEv
void MachineInfo::on_btnAccount_pressed()
{
    ui->btnAccount->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnAccountIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f590
// SYMBOL: _ZN11MachineInfo22on_btnAccount_releasedEv
void MachineInfo::on_btnAccount_released()
{
    ui->btnAccount->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnAccountIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f620
// SYMBOL: _ZN11MachineInfo19on_btnLocal_pressedEv
void MachineInfo::on_btnLocal_pressed()
{
    ui->btnLocal->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLocal2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLocalIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f6f0
// SYMBOL: _ZN11MachineInfo20on_btnLocal_releasedEv
void MachineInfo::on_btnLocal_released()
{
    ui->btnLocal->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLocal2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLocalIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f964
// SYMBOL: _ZN11MachineInfo26on_btnExtruderType_pressedEv
void MachineInfo::on_btnExtruderType_pressed()
{
    ui->btnExtruderType->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnExtruderType2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnExtruderTypeIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019fa34
// SYMBOL: _ZN11MachineInfo27on_btnExtruderType_releasedEv
void MachineInfo::on_btnExtruderType_released()
{
    ui->btnExtruderType->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnExtruderType2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnExtruderTypeIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019fc54
// SYMBOL: _ZN11MachineInfo17on_btnLcd_clickedEv
void MachineInfo::on_btnLcd_clicked()
{
    if (getConfigFile()->configFile()->getLcdProtect()) {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setLcdProtect(false);
    } else {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setLcdProtect(true);
    }
}

