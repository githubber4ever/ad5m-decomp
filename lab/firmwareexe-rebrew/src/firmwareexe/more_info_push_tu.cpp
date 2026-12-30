#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QStringList>
#include <QtGui/QApplication>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QScrollBar>
// Whole-TU recombination of moreInfo.cpp (0x0008ca3c..0x000930e8).
// Already-matched methods are included as CONTEXT-ONLY (no ADDRESS:/UNPROMOTED: tags).
// Target unmatched functions (7):
//   0x00091978 (612B) MoreInfo::slot_checkBedTemperature()
//   0x00091bdc (608B) MoreInfo::slot_checkNozzleTemperature()
//   0x00092554 (748B) MoreInfo::doPidStart()
//   0x00092840 (760B) MoreInfo::on_startX_clicked()
//   0x00092b38 (760B) MoreInfo::on_startY_clicked()
//   0x00092e30 (696B) MoreInfo::MoreInfo(QWidget*)
//   0x000930e8 (660B) MoreInfo::on_zOffset_clicked()

#include <iostream>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QGroupBox>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include "../../include/classes/WaitMovieDialog.h"

static const char *s_moreinfo_file() {
    return "../source/UI/moreInfo.cpp";
}

enum APIType {
    APIType_0 = 0,
    APIType_1 = 1,
    APIType_5 = 5,
};

enum IconType {
    Icon_Type_1 = 1,
};

struct FanInfo {
    bool b0;           // 0x00
    bool b1;           // 0x01
    char pad_02[0x04];
    bool chamberFan;   // 0x06
};

class FanRunInfo {
public:
    FanInfo *getFanInfo();
};

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance();
};
} // namespace ffsdk

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(IconType icon, const QString &msg, const QString &btn, QWidget *parent = 0);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad_00[0x1f0];
    bool m_usbInserted; // placeholder offset; only accessed in CONTEXT-ONLY methods
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool getHomeCompleted();
};

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &portName, int baudRate);
    void setSaveConfig(bool flag);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    void homeManager(bool x, bool y, bool z);
    int apiClientOpen();
    QString getTemperatureStr();
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType api = APIType_0, bool flag1 = false, bool flag2 = false);
};

class Config {
public:
    bool getUpdateTestEnv();
    void setUpdateTestEnv(bool val);
    bool getManualEnvLock();
    void setManualEnvLock(bool val);
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *m_cfg;
    Config *configFile();
};

GetConfigFile *getConfigFile();

void *pthreadShaperX(void *arg);
void *pthreadShaperY(void *arg);
void *pthreadPIDCalibrate(void *arg);

class Ui_MoreInfo {
public:
    QTabWidget *tabWidget; // +0x0
    QWidget *debug; // +0x4
    QTextEdit *textEdit; // +0x8
    QPushButton *restart; // +0xc
    QPushButton *M112; // +0x10
    QPushButton *restart2; // +0x14
    QPushButton *chamberFan; // +0x18
    QPushButton *clearScreen; // +0x1c
    QPushButton *extruderHeaterFan; // +0x20
    QPushButton *saveconfig; // +0x24
    QPushButton *filter0Fan; // +0x28
    QPushButton *filter1Fan; // +0x2c
    QPushButton *filament; // +0x30
    QPushButton *pcbFan; // +0x34
    QPushButton *servo; // +0x38
    QPushButton *pid; // +0x3c
    QPushButton *switchEnv; // +0x40
    QPushButton *envLock; // +0x44
    QPushButton *zOffset; // +0x48
    QPushButton *setOffset; // +0x4c
    QPushButton *offset1; // +0x50
    QPushButton *offset2; // +0x54
    QPushButton *offset3; // +0x58
    QGroupBox *box_extruderTest_2; // +0x5c
    QToolButton *h_nozzle_start; // +0x60
    QLineEdit *h_nozzle_value; // +0x64
    QToolButton *h_nozzle_dec_t; // +0x68
    QToolButton *h_nozzle_inc_t; // +0x6c
    QToolButton *h_nozzle_stop; // +0x70
    QWidget *manual; // +0x74
    QPushButton *btn0; // +0x78
    QPushButton *btn1; // +0x7c
    QPushButton *btn3; // +0x80
    QPushButton *btn2; // +0x84
    QPushButton *btn5; // +0x88
    QPushButton *btn4; // +0x8c
    QPushButton *btnPoint; // +0x90
    QPushButton *btn8; // +0x94
    QPushButton *btn7; // +0x98
    QPushButton *btn6; // +0x9c
    QPushButton *btn9; // +0xa0
    QLineEdit *cmdlineEdit; // +0xa4
    QLabel *cmdLabel; // +0xa8
    QTextEdit *textEditManual; // +0xac
    QPushButton *remove; // +0xb0
    QPushButton *negative; // +0xb4
    QPushButton *send; // +0xb8
    QPushButton *btnSpace; // +0xbc
    QPushButton *btnE; // +0xc0
    QPushButton *btnF; // +0xc4
    QPushButton *btnM; // +0xc8
    QPushButton *btnG; // +0xcc
    QPushButton *btnS; // +0xd0
    QPushButton *btnT; // +0xd4
    QPushButton *btnY; // +0xd8
    QPushButton *btnX; // +0xdc
    QPushButton *btnZ; // +0xe0
    QWidget *test; // +0xe4
    QGroupBox *box_platformTest; // +0xe8
    QLabel *bed_tip; // +0xec
    QToolButton *bed_start; // +0xf0
    QLabel *bed_count; // +0xf4
    QToolButton *bed_stop; // +0xf8
    QToolButton *bed_dec; // +0xfc
    QToolButton *bed_inc; // +0x100
    QLineEdit *bed_value; // +0x104
    QLineEdit *bed_value_t; // +0x108
    QToolButton *bed_dec_t; // +0x10c
    QToolButton *bed_inc_t; // +0x110
    QGroupBox *box_extruderTest; // +0x114
    QLabel *nozzle_tip; // +0x118
    QToolButton *nozzle_start; // +0x11c
    QLabel *nozzle_count; // +0x120
    QToolButton *nozzle_stop; // +0x124
    QToolButton *nozzle_dec; // +0x128
    QToolButton *nozzle_inc; // +0x12c
    QLineEdit *nozzle_value; // +0x130
    QLineEdit *nozzle_value_t; // +0x134
    QToolButton *nozzle_dec_t; // +0x138
    QToolButton *nozzle_inc_t; // +0x13c
    QLabel *temperature; // +0x140
    QGroupBox *box_changeCfg; // +0x144
    QPushButton *getCfg; // +0x148
    QPushButton *putCfg; // +0x14c
    QGroupBox *box_XYTest; // +0x150
    QPushButton *xyStart; // +0x154
    QLabel *xyTip; // +0x158
    QLabel *xyCount; // +0x15c
    QLineEdit *xyValue; // +0x160
    QToolButton *xyDec; // +0x164
    QToolButton *xyInc; // +0x168
    QPushButton *xyStop; // +0x16c
    QGroupBox *box_ZTest; // +0x170
    QPushButton *zStart; // +0x174
    QLabel *zTip; // +0x178
    QLabel *zCount; // +0x17c
    QLineEdit *zValue; // +0x180
    QToolButton *zDec; // +0x184
    QToolButton *zInc; // +0x188
    QPushButton *zStop; // +0x18c
    QGroupBox *box_filterFan; // +0x190
    QPushButton *internelFan; // +0x194
    QPushButton *external; // +0x198
    QLineEdit *filter_value; // +0x19c
    QToolButton *filter_inc; // +0x1a0
    QToolButton *filter_dec; // +0x1a4
    QGroupBox *box_PID; // +0x1a8
    QPushButton *pidStart; // +0x1ac
    QPushButton *pidSave; // +0x1b0
    QLineEdit *pid_value; // +0x1b4
    QToolButton *pid_inc; // +0x1b8
    QToolButton *pid_dec; // +0x1bc
    QGroupBox *tempTest; // +0x1c0
    QPushButton *tempStart; // +0x1c4
    QLineEdit *tempValue; // +0x1c8
    QToolButton *tempDec; // +0x1cc
    QToolButton *tempInc; // +0x1d0
    QPushButton *tempStop; // +0x1d4
    QToolButton *home; // +0x1d8
    QWidget *Shaper; // +0x1dc
    QToolButton *startX; // +0x1e0
    QTextEdit *textEditShaper; // +0x1e4
    QToolButton *startY; // +0x1e8
    QToolButton *setX; // +0x1ec
    QToolButton *setY; // +0x1f0
    QLineEdit *lineEditX; // +0x1f4
    QLineEdit *lineEditY; // +0x1f8
    QToolButton *Home; // +0x1fc
    QToolButton *startXY; // +0x200
    QToolButton *close; // +0x204

    void setupUi(QDialog *MoreInfo);
    void retranslateUi(QDialog *MoreInfo);
};


namespace Ui { struct MoreInfo : Ui_MoreInfo {}; }


typedef char UiMoreInfo_size_must_be_0x208[sizeof(Ui::MoreInfo) == 0x208 ? 1 : -1];

class MoreInfo : public QDialog {
    Q_OBJECT
public:
    Ui::MoreInfo *ui;          // 0x14
    SerialObject *m_serial;    // 0x18
    bool m_chamberFanOn;       // 0x1c
    bool m_extruderHeaterFanOff; // 0x1d
    bool m_testPin;            // 0x1e
    bool m_filter0Fan;         // 0x1f
    bool m_filter1Fan;         // 0x20
    bool m_pcbFanOn;           // 0x21
    bool m_field22;            // 0x22
    bool m_xyStop;             // 0x23
    bool m_zStop;              // 0x24
    uint8_t pad_25[3];         // 0x25..0x27
    int m_servoAngle;          // 0x28

    static MoreInfo *instMoreInfo;

    explicit MoreInfo(QWidget *parent = 0);
    ~MoreInfo();

    void sig_pidComplete();

    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void slot_temp();
    void showInputShaperInfo(QString info);
    void on_restart_clicked();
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
    void on_send_clicked();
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
    void on_nozzle_inc_t_clicked();
    void on_nozzle_dec_t_clicked();
    void on_nozzle_inc_clicked();
    void on_nozzle_dec_clicked();
    void on_nozzle_start_clicked();
    void on_nozzle_stop_clicked();
    void on_getCfg_clicked();
    void on_putCfg_clicked();
    void on_xyInc_clicked();
    void on_xyDec_clicked();
    void on_xyStart_clicked();
    void on_xyStop_clicked();
    void slot_xyTest();
    void on_zInc_clicked();
    void on_zDec_clicked();
    void on_zStart_clicked();
    void on_zStop_clicked();
    void slot_zTest();
    void on_setX_clicked();
    void on_setY_clicked();
    void doShaperCalibrateX();
    void doShaperCalibrateY();
    void on_Home_clicked();
    void on_close_clicked();
    void on_saveconfig_clicked();
    void on_filter0Fan_clicked();
    void on_filter1Fan_clicked();
    void on_home_clicked();
    void on_startXY_clicked();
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
    void pthreadDoPidCalibrate();
    void slot_pidComplete();
    void on_pidSave_clicked();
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
    void on_switchEnv_clicked();
    void on_envLock_clicked();
    void slot_checkBedTemperature();
    void slot_checkNozzleTemperature();
    void doPidStart();
    void on_startX_clicked();
    void on_startY_clicked();
    void on_zOffset_clicked();
};

typedef char MoreInfo_size_must_be_0x2c[sizeof(MoreInfo) == 0x2c ? 1 : -1];
typedef char MoreInfo_m_servoAngle_must_be_0x28[(offsetof(MoreInfo, m_servoAngle) == 0x28) ? 1 : -1];

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
} // namespace mqtt

MoreInfo *MoreInfo::instMoreInfo = 0;

// =========================================================================
// CONTEXT-ONLY matched methods in original VA order (0x0008ca3c..0x0009166c)
// =========================================================================

// CONTEXT-ONLY 0x0008ca3c
void MoreInfo::updateEnvButtonText() {
    if (getConfigFile()->configFile()->getUpdateTestEnv()) {
        ui->switchEnv->setText("ENV: TEST");
        ui->switchEnv->setStyleSheet("color:#ED516D;border:1px solid;border-color:#ED516D;font:12px;");
    } else {
        ui->switchEnv->setText("ENV: RELEASE");
        ui->switchEnv->setStyleSheet("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;");
    }
}

// CONTEXT-ONLY 0x0008cb00
void MoreInfo::updateEnvLockButtonText() {
    if (getConfigFile()->configFile()->getManualEnvLock()) {
        ui->envLock->setText("LOCK: ON");
        ui->envLock->setStyleSheet("color:#ED516D;border:1px solid;border-color:#ED516D;font:12px;");
    } else {
        ui->envLock->setText("LOCK: OFF");
        ui->envLock->setStyleSheet("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;");
    }
}

// CONTEXT-ONLY 0x0008cbc4
void MoreInfo::slot_temp() {
    ui->textEdit->append(m_serial->getTemperatureStr().trimmed());
    ui->temperature->setText(m_serial->getTemperatureStr().trimmed());
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
}

// CONTEXT-ONLY 0x0008cca0
void MoreInfo::on_restart_clicked() {
    m_serial->setSaveConfig(true);
    sleep(2);
    QString cmd = "FIRMWARE_RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    sleep(10);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("");
    m_serial->setSaveConfig(false);
    ui->textEdit->append(cmd + "->" + str);
}

// CONTEXT-ONLY 0x0008ce1c..0x0008dddc
void MoreInfo::on_btn0_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "0"); }
void MoreInfo::on_btn1_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "1"); }
void MoreInfo::on_btn2_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "2"); }
void MoreInfo::on_btn3_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "3"); }
void MoreInfo::on_btn4_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "4"); }
void MoreInfo::on_btn5_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "5"); }
void MoreInfo::on_btn6_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "6"); }
void MoreInfo::on_btn7_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "7"); }
void MoreInfo::on_btn8_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "8"); }
void MoreInfo::on_btn9_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "9"); }
void MoreInfo::on_btnPoint_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "."); }
void MoreInfo::on_negative_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "-"); }
void MoreInfo::on_btnG_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "G"); }
void MoreInfo::on_btnM_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "M"); }
void MoreInfo::on_btnE_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "E"); }
void MoreInfo::on_btnF_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "F"); }
void MoreInfo::on_btnS_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "S"); }
void MoreInfo::on_btnT_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "T"); }
void MoreInfo::on_btnX_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "X"); }
void MoreInfo::on_btnY_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "Y"); }
void MoreInfo::on_btnZ_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + "Z"); }
void MoreInfo::on_btnSpace_clicked() { ui->cmdlineEdit->setText(ui->cmdlineEdit->text() + " "); }

// CONTEXT-ONLY 0x0008de9c
void MoreInfo::on_remove_clicked() {
    QString str = ui->cmdlineEdit->text();
    str = str.left(str.length() - 1);
    ui->cmdlineEdit->setText(str);
}

// CONTEXT-ONLY 0x0008df14
void MoreInfo::on_send_clicked() {
    QString cmd = ui->cmdlineEdit->text();
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEditManual->append(cmd + "->" + str);
}

// CONTEXT-ONLY 0x0008e00c
void MoreInfo::on_M112_clicked() {
    QString str = m_serial->sendGcodeCmd("M112", true, APIType_0, false, false);
    ui->textEditManual->append("M112 ->" + str);
}

// CONTEXT-ONLY 0x0008e0d8
void MoreInfo::on_restart2_clicked() {
    QString cmd = "RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append(cmd + "->" + str);
}

// CONTEXT-ONLY 0x0008e1e8
void MoreInfo::on_chamberFan_clicked() {
    if (m_chamberFanOn) {
        m_chamberFanOn = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=1");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
    } else {
        m_chamberFanOn = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    }
}

// CONTEXT-ONLY 0x0008e3b4
void MoreInfo::on_clearScreen_clicked() {
    ui->textEdit->clear();
}

// CONTEXT-ONLY 0x0008e3bc
void MoreInfo::on_extruderHeaterFan_clicked() {
    if (m_extruderHeaterFanOff) {
        m_extruderHeaterFanOff = false;
        m_serial->sendGcodeCmd("M106 S255 T0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = true;
    } else {
        m_extruderHeaterFanOff = true;
        m_serial->sendGcodeCmd("M106 S0 T0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = false;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = false;
    }
}

// CONTEXT-ONLY 0x0008e5ac
void MoreInfo::on_testPin_clicked() {
    if (m_testPin) {
        m_testPin = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=1", true, APIType_0, false, false);
    } else {
        m_testPin = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=0", true, APIType_0, false, false);
    }
}

// CONTEXT-ONLY 0x0008e6a4..0x0008ea28
void MoreInfo::on_bed_inc_t_clicked() {
    int val = ui->bed_value_t->text().toInt();
    ui->bed_value_t->setText(QString().number(val + 1));
}
void MoreInfo::on_bed_dec_t_clicked() {
    int val = ui->bed_value_t->text().toInt();
    ui->bed_value_t->setText(QString().number(val - 1));
}
void MoreInfo::on_bed_inc_clicked() {
    int val = ui->bed_value->text().toInt();
    ui->bed_value->setText(QString().number(val + 1));
}
void MoreInfo::on_bed_dec_clicked() {
    int val = ui->bed_value->text().toInt();
    ui->bed_value->setText(QString().number(val - 1));
}
void MoreInfo::on_bed_start_clicked() {
    m_serial->setPlatformHeat(ui->bed_value_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}
void MoreInfo::on_bed_stop_clicked() {}

// CONTEXT-ONLY 0x0008ea2c..0x0008edb0
void MoreInfo::on_nozzle_inc_t_clicked() {
    int val = ui->nozzle_value_t->text().toInt();
    ui->nozzle_value_t->setText(QString().number(val + 1));
}
void MoreInfo::on_nozzle_dec_t_clicked() {
    int val = ui->nozzle_value_t->text().toInt();
    ui->nozzle_value_t->setText(QString().number(val - 1));
}
void MoreInfo::on_nozzle_inc_clicked() {
    int val = ui->nozzle_value->text().toInt();
    ui->nozzle_value->setText(QString().number(val + 1));
}
void MoreInfo::on_nozzle_dec_clicked() {
    int val = ui->nozzle_value->text().toInt();
    ui->nozzle_value->setText(QString().number(val - 1));
}
void MoreInfo::on_nozzle_start_clicked() {
    m_serial->setNozzleHeat(ui->nozzle_value_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}
void MoreInfo::on_nozzle_stop_clicked() {}

// CONTEXT-ONLY 0x0008edb4
void MoreInfo::on_getCfg_clicked() {
    if (!MainWindow::instMainWindow->m_usbInserted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying config,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying config,please wait...");
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /opt/config/printer.cfg /media/printer.cfg");
    system("cp /opt/config/printer.base.cfg /media/printer.base.cfg");
    system("cp /opt/config/levelPrint.cfg /media/levelPrint.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY 0x0008ef48
void MoreInfo::on_putCfg_clicked() {
    if (!MainWindow::instMainWindow->m_usbInserted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying logs,please wait..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /media/printer.cfg /opt/config/printer.cfg");
    system("cp /media/printer.base.cfg /opt/config/printer.base.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY 0x0008f0c8..0x0008f530
void MoreInfo::on_xyInc_clicked() {
    int val = ui->xyValue->text().toInt();
    ui->xyValue->setText(QString().number(val + 100));
}
void MoreInfo::on_xyDec_clicked() {
    int val = ui->xyValue->text().toInt();
    ui->xyValue->setText(QString().number(val - 100));
}
void MoreInfo::on_xyStart_clicked() {
    m_xyStop = false;
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xyValue->text(), true, APIType_0, false, false);
    QTimer::singleShot(1000, this, "1slot_xyTest()");
}
void MoreInfo::on_xyStop_clicked() { m_xyStop = true; }
void MoreInfo::slot_xyTest() {
    if (m_xyStop)
        return;
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    int val = ui->xyCount->text().toInt();
    ui->xyCount->setText(QString().number(val + 1));
    QTimer::singleShot(100, this, "1on_xyStart_clicked()");
    update();
}

// CONTEXT-ONLY 0x0008f608..0x0008f878
void MoreInfo::on_zInc_clicked() {
    int val = ui->zValue->text().toInt();
    ui->zValue->setText(QString().number(val + 50));
}
void MoreInfo::on_zDec_clicked() {
    int val = ui->zValue->text().toInt();
    ui->zValue->setText(QString().number(val - 50));
}
void MoreInfo::on_zStart_clicked() {
    m_zStop = false;
    m_serial->sendGcodeCmd("G1 Z0 F" + ui->zValue->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 Z220 F" + ui->zValue->text(), true, APIType_0, false, false);
    QTimer::singleShot(1000, this, "1slot_zTest()");
}
void MoreInfo::on_zStop_clicked() { m_zStop = true; }
void MoreInfo::slot_zTest() {
    if (m_zStop)
        return;
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    int val = ui->zCount->text().toInt();
    ui->zCount->setText(QString().number(val + 1));
    QTimer::singleShot(100, this, "1on_zStart_clicked()");
    update();
}

// CONTEXT-ONLY 0x0008f950..0x0008fc40
void MoreInfo::on_setX_clicked() {
    QString cmd = "SET_INPUT_SHAPER " + ui->lineEditX->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->textEditShaper->append(ret);
}
void MoreInfo::on_setY_clicked() {
    QString cmd = "SET_INPUT_SHAPER " + ui->lineEditY->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->textEditShaper->append(ret);
}
void MoreInfo::doShaperCalibrateX() {
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=X", true, APIType_0, false, true);
}
void *pthreadShaperX(void *arg) {
    static_cast<MoreInfo *>(arg)->doShaperCalibrateX();
    return 0;
}
void MoreInfo::doShaperCalibrateY() {
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=Y", true, APIType_0, false, true);
}
void *pthreadShaperY(void *arg) {
    static_cast<MoreInfo *>(arg)->doShaperCalibrateY();
    return 0;
}
void MoreInfo::on_Home_clicked() {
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

// CONTEXT-ONLY 0x0008fd44..0x0009079c
void MoreInfo::on_close_clicked() { close(); }
void MoreInfo::on_saveconfig_clicked() {
    QString cmd = "SAVE_CONFIG";
    m_serial->setSaveConfig(true);
    sleep(2);
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append(cmd + "->" + str);
    sleep(13);
    m_serial->apiClientOpen();
    m_serial->sendGcodeCmd("");
    m_serial->setSaveConfig(false);
    sync();
}
void MoreInfo::on_filter0Fan_clicked() {
    if (m_filter0Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter0Fan = !m_filter0Fan;
}
void MoreInfo::on_filter1Fan_clicked() {
    if (m_filter1Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter1Fan = !m_filter1Fan;
}
void MoreInfo::on_home_clicked() { m_serial->homeManager(true, true, true); }
void MoreInfo::on_startXY_clicked() {
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE", true, APIType_0, false, true);
}
void MoreInfo::on_filament_clicked() {
    QString str = m_serial->sendGcodeCmd("QUERY_FILAMENT_SENSOR SENSOR=e0_sensor", true, APIType_0, false, false);
    ui->textEdit->append("eSensor ->" + str);
}
void MoreInfo::on_pcbFan_clicked() {
    if (m_pcbFanOn) {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0", true, APIType_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    } else {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1", true, APIType_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    }
    m_pcbFanOn = !m_pcbFanOn;
}
void MoreInfo::on_servo_clicked() {
    if (m_servoAngle > 270) {
        m_servoAngle = 10;
    }
    QString cmd = (QString(), "SET_SERVO SERVO=my_servo ANGLE=" + QString::number(m_servoAngle));
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append("PCB Fan ->" + str);
    m_servoAngle += 10;
}
void MoreInfo::on_filter_inc_clicked() {
    int val = ui->filter_value->text().toInt();
    ui->filter_value->setText(QString().number(val + 10));
}
void MoreInfo::on_filter_dec_clicked() {
    int val = ui->filter_value->text().toInt();
    ui->filter_value->setText(QString().number(val - 10));
}
void MoreInfo::on_internelFan_clicked() {
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_value->text();
    m_serial->sendGcodeCmd(cmd);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
}
void MoreInfo::on_external_clicked() {
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_value->text();
    m_serial->sendGcodeCmd(cmd);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
}

// CONTEXT-ONLY 0x0009079c..0x00091354
void MoreInfo::on_pid_clicked() {
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
}
void MoreInfo::on_pid_inc_clicked() {
    int val = ui->pid_value->text().toInt();
    ui->pid_value->setText(QString().number(val + 5));
}
void MoreInfo::on_pid_dec_clicked() {
    int val = ui->pid_value->text().toInt();
    ui->pid_value->setText(QString().number(val - 5));
}
void MoreInfo::on_pidStart_clicked() {
    ui->pidSave->setVisible(false);
    QTimer::singleShot(50, this, "1doPidStart()");
}
void MoreInfo::pthreadDoPidCalibrate() {
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
    sig_pidComplete();
}
void *pthreadPIDCalibrate(void *arg) {
    static_cast<MoreInfo *>(arg)->pthreadDoPidCalibrate();
    return 0;
}
void MoreInfo::slot_pidComplete() {
    ui->pidSave->setVisible(true);
}
void MoreInfo::on_pidSave_clicked() {
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, APIType_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, APIType_1, false, false);
    m_serial->setSaveConfig(false);
    ui->pidSave->setVisible(false);
    sync();
}
void MoreInfo::on_setOffset_clicked() {
    QString str = m_serial->sendGcodeCmd("Z_OFFSET_APPLY_PROBE", true, APIType_0, false, false);
    ui->textEdit->append("Z_OFFSET_APPLY_PROBE ->" + str);
}
void MoreInfo::on_offset1_clicked() {
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=1.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=1.0 ->" + str);
}
void MoreInfo::on_offset2_clicked() {
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=2.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=2.0 ->" + str);
}
void MoreInfo::on_offset3_clicked() {
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=3.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=3.0 ->" + str);
}
void MoreInfo::on_h_nozzle_inc_t_clicked() {
    int val = ui->h_nozzle_value->text().toInt();
    ui->h_nozzle_value->setText(QString().number(val + 5));
}
void MoreInfo::on_h_nozzle_dec_t_clicked() {
    int val = ui->h_nozzle_value->text().toInt();
    ui->h_nozzle_value->setText(QString().number(val - 5));
}
void MoreInfo::on_h_nozzle_start_clicked() {
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(ui->nozzle_value_t->text().toInt());
}
void MoreInfo::on_h_nozzle_stop_clicked() {
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(0);
}
void MoreInfo::on_tempInc_clicked() {
    int val = ui->tempValue->text().toInt();
    ui->tempValue->setText(QString().number(val + 5));
}
void MoreInfo::on_tempDec_clicked() {
    int val = ui->tempValue->text().toInt();
    ui->tempValue->setText(QString().number(val - 5));
}
void MoreInfo::on_tempStart_clicked() {}
void MoreInfo::on_tempStop_clicked() { m_serial->setNozzleHeat(0); }

// CONTEXT-ONLY 0x0009135c
void MoreInfo::on_switchEnv_clicked() {
    bool testEnv = !getConfigFile()->configFile()->getUpdateTestEnv();
    getConfigFile()->configFile()->setUpdateTestEnv(testEnv);
    updateEnvButtonText();
    QString env = testEnv ? "TEST" : "RELEASE";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    ui->textEdit->append("Switch env -> " + env + " (" + url + "), reboot to take effect");
    qCritical() << __FUNCTION__ << 'Y' << "switch env to" << env;
}

// CONTEXT-ONLY 0x0009166c
void MoreInfo::on_envLock_clicked() {
    bool locked = !getConfigFile()->configFile()->getManualEnvLock();
    getConfigFile()->configFile()->setManualEnvLock(locked);
    updateEnvLockButtonText();
    QString state = locked ? "ON (keep appUrl)" : "OFF (auto region)";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    ui->textEdit->append("Env lock -> " + state + " (" + url + ")");
    qCritical() << __FUNCTION__ << 't' << "env lock to" << state;
}

// =========================================================================
// UNPROMOTED TARGETS (7 functions, VA order 0x00091978..0x000930e8)
// =========================================================================

// COPY-ADDR: FIRMWAREEXE 0x00091978
// COPY-SYM: _ZN8MoreInfo24slot_checkBedTemperatureEv
void MoreInfo::slot_checkBedTemperature() {
    float realTemp = MainWindow::instMainWindow->getBedRealTemp();
    float targetTemp = MainWindow::instMainWindow->getBedTargetTemp();
    if (targetTemp < 1.0f) {
        if (realTemp <= ui->bed_value->text().toInt()) {
            m_serial->setPlatformHeat(ui->bed_value_t->text().toInt());
            sleep(1);
        }
    } else {
        if (!(realTemp >= targetTemp)) {
            QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
            return;
        }
        m_serial->setPlatformHeat(0);
        sleep(5);
        int count = ui->bed_count->text().toInt();
        count++;
        qDebug() << s_moreinfo_file() << __FUNCTION__ << "count: " << count;
        ui->bed_count->setText(QString().number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}

// COPY-ADDR: FIRMWAREEXE 0x00091bdc
// COPY-SYM: _ZN8MoreInfo27slot_checkNozzleTemperatureEv
void MoreInfo::slot_checkNozzleTemperature() {
    int realTemp = MainWindow::instMainWindow->getNozzleRightRealTemp();
    int targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    if (targetTemp < 1.0) {
        if (realTemp <= ui->nozzle_value->text().toInt()) {
            m_serial->setNozzleHeat(ui->nozzle_value_t->text().toInt());
            sleep(1);
        }
    } else {
        if (!(realTemp >= targetTemp)) {
            QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
            return;
        }
        m_serial->setNozzleHeat(0);
        sleep(5);
        int count = ui->nozzle_count->text().toInt();
        count++;
        qDebug() << s_moreinfo_file() << __FUNCTION__ << "count: " << count;
        ui->nozzle_count->setText(QString().number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}

// (0x00091e3c showInputShaperInfo omitted unless needed)

// CONTEXT-ONLY 0x000923dc
MoreInfo::~MoreInfo() {
    qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__;
    MoreInfo::instMoreInfo = 0;
    delete ui;
}

// COPY-ADDR: FIRMWAREEXE 0x00092554
// COPY-SYM: _ZN8MoreInfo10doPidStartEv
void MoreInfo::doPidStart() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadPIDCalibrate, this) != 0) {
        qCritical() << "../source/UI/moreInfo.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/moreInfo.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// COPY-ADDR: FIRMWAREEXE 0x00092840
// COPY-SYM: _ZN8MoreInfo17on_startX_clickedEv
void MoreInfo::on_startX_clicked() {
    ui->lineEditX->clear();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadShaperX, this) != 0) {
        qCritical() << s_moreinfo_file() << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << s_moreinfo_file() << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// COPY-ADDR: FIRMWAREEXE 0x00092b38
// COPY-SYM: _ZN8MoreInfo17on_startY_clickedEv
void MoreInfo::on_startY_clicked() {
    ui->lineEditY->clear();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadShaperY, this) != 0) {
        qCritical() << s_moreinfo_file() << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << s_moreinfo_file() << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// COPY-ADDR: FIRMWAREEXE 0x00092e30
// COPY-SYM: _ZN8MoreInfoC1EP7QWidget
MoreInfo::MoreInfo(QWidget *parent)
    : QDialog(parent),
      ui(new Ui::MoreInfo)
{
    qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);

    m_chamberFanOn = true;
    m_extruderHeaterFanOff = true;
    m_testPin = true;
    m_field22 = false;
    m_filter0Fan = false;
    m_filter1Fan = false;
    m_xyStop = false;
    m_zStop = false;
    m_pcbFanOn = false;
    m_servoAngle = 20;

    ui->pid_value->setText("250");
    ui->pidSave->hide();
    updateEnvButtonText();
    updateEnvLockButtonText();

    instMoreInfo = this;
    ui->tabWidget->setCurrentIndex(0);

    m_serial = SerialObject::getInstance("", 202);
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showInputShaperInfo(QString)));
    connect(this, SIGNAL(sig_pidComplete()), this, SLOT(slot_pidComplete()));
}

// COPY-ADDR: FIRMWAREEXE 0x000930e8
// COPY-SYM: _ZN8MoreInfo18on_zOffset_clickedEv
void MoreInfo::on_zOffset_clicked() {
    if (!MainWindow::instMainWindow->getHomeCompleted()) {
        m_serial->homeManager(true, true, true);
    }
    m_serial->sendGcodeCmd("G1 X0 Y0 F6000", true);
    m_serial->sendGcodeCmd("G1 Z10 F3000", true);
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true);
    qDebug() << __FUNCTION__ << ret;
    ui->textEdit->append("PROBE_CALIBRATE ->" + ret);
    m_serial->sendGcodeCmd("ABORT", true);
}


// ADDRESS: FIRMWAREEXE 0x00091e3c
// SYMBOL: _ZN8MoreInfo19showInputShaperInfoE7QString
void MoreInfo::showInputShaperInfo(QString info)
{
    qDebug() << __func__ << info;
    ui->textEditShaper->append(info);
    if (info.contains("Recommended", Qt::CaseInsensitive)) {
        const QStringList fields = info.split(',', QString::KeepEmptyParts, Qt::CaseSensitive);
        if (fields.size() >= 2) {
            QString type = fields.at(0).trimmed();
            type = type.mid(type.indexOf('=') + 1, type.length()).trimmed();
            qDebug() << "type: " << type;

            QString frequency = fields.at(1).trimmed();
            frequency = frequency.mid(frequency.indexOf('=') + 1, frequency.length())
                            .replace("Hz", "").trimmed();
            qDebug() << "Hz: " << frequency;

            if (info.contains("shaper_type_y")) {
                const QString command = "SHAPER_FREQ_Y=" + frequency + " SHAPER_TYPE_Y=" + type;
                ui->lineEditY->setText(command);
            }
            if (info.contains("shaper_type_x")) {
                const QString command = "SHAPER_FREQ_X=" + frequency + " SHAPER_TYPE_X=" + type;
                ui->lineEditX->setText(command);
            }
        } else {
            ui->textEditShaper->append("Recommended ERROR");
        }
    }
}


// COPY-ADDR: FIRMWAREEXE 0x0009337c
// COPY-SYM: _ZN11Ui_MoreInfo13retranslateUiEP7QDialog
void Ui_MoreInfo::retranslateUi(QDialog *MoreInfo) {
    MoreInfo->setWindowTitle(QApplication::translate("MoreInfo", "Dialog", 0, QApplication::UnicodeUTF8));
    restart->setText(QApplication::translate("MoreInfo", "FIRMWARE_RESTART", 0, QApplication::UnicodeUTF8));
    M112->setText(QApplication::translate("MoreInfo", "M112", 0, QApplication::UnicodeUTF8));
    restart2->setText(QApplication::translate("MoreInfo", "RESTART", 0, QApplication::UnicodeUTF8));
    chamberFan->setText(QApplication::translate("MoreInfo", "chamberFan", 0, QApplication::UnicodeUTF8));
    clearScreen->setText(QApplication::translate("MoreInfo", "clear Screen", 0, QApplication::UnicodeUTF8));
    extruderHeaterFan->setText(QApplication::translate("MoreInfo", "heaterFan", 0, QApplication::UnicodeUTF8));
    saveconfig->setText(QApplication::translate("MoreInfo", "Save Config", 0, QApplication::UnicodeUTF8));
    filter0Fan->setText(QApplication::translate("MoreInfo", "filter Fan 0", 0, QApplication::UnicodeUTF8));
    filter1Fan->setText(QApplication::translate("MoreInfo", "filter Fan 1", 0, QApplication::UnicodeUTF8));
    filament->setText(QApplication::translate("MoreInfo", "filament detect", 0, QApplication::UnicodeUTF8));
    pcbFan->setText(QApplication::translate("MoreInfo", "Pcb Fan", 0, QApplication::UnicodeUTF8));
    servo->setText(QApplication::translate("MoreInfo", "Servo", 0, QApplication::UnicodeUTF8));
    pid->setText(QApplication::translate("MoreInfo", "PID", 0, QApplication::UnicodeUTF8));
    switchEnv->setText(QApplication::translate("MoreInfo", "ENV", 0, QApplication::UnicodeUTF8));
    envLock->setText(QApplication::translate("MoreInfo", "ENV LOCK", 0, QApplication::UnicodeUTF8));
    zOffset->setText(QApplication::translate("MoreInfo", "probe_calibration", 0, QApplication::UnicodeUTF8));
    setOffset->setText(QApplication::translate("MoreInfo", "set z offset", 0, QApplication::UnicodeUTF8));
    offset1->setText(QApplication::translate("MoreInfo", "Offset 1", 0, QApplication::UnicodeUTF8));
    offset2->setText(QApplication::translate("MoreInfo", "Offset 2", 0, QApplication::UnicodeUTF8));
    offset3->setText(QApplication::translate("MoreInfo", "Offset 3", 0, QApplication::UnicodeUTF8));
    box_extruderTest_2->setTitle(QApplication::translate("MoreInfo", "Extruder Temperature Test", 0, QApplication::UnicodeUTF8));
    h_nozzle_start->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    h_nozzle_value->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    h_nozzle_value->setText(QApplication::translate("MoreInfo", "250", 0, QApplication::UnicodeUTF8));
    h_nozzle_dec_t->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    h_nozzle_inc_t->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    h_nozzle_stop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(debug), QApplication::translate("MoreInfo", "Debug", 0, QApplication::UnicodeUTF8));
    btn0->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    btn1->setText(QApplication::translate("MoreInfo", "1", 0, QApplication::UnicodeUTF8));
    btn3->setText(QApplication::translate("MoreInfo", "3", 0, QApplication::UnicodeUTF8));
    btn2->setText(QApplication::translate("MoreInfo", "2", 0, QApplication::UnicodeUTF8));
    btn5->setText(QApplication::translate("MoreInfo", "5", 0, QApplication::UnicodeUTF8));
    btn4->setText(QApplication::translate("MoreInfo", "4", 0, QApplication::UnicodeUTF8));
    btnPoint->setText(QApplication::translate("MoreInfo", ".", 0, QApplication::UnicodeUTF8));
    btn8->setText(QApplication::translate("MoreInfo", "8", 0, QApplication::UnicodeUTF8));
    btn7->setText(QApplication::translate("MoreInfo", "7", 0, QApplication::UnicodeUTF8));
    btn6->setText(QApplication::translate("MoreInfo", "6", 0, QApplication::UnicodeUTF8));
    btn9->setText(QApplication::translate("MoreInfo", "9", 0, QApplication::UnicodeUTF8));
    cmdLabel->setText(QApplication::translate("MoreInfo", "Cmd:", 0, QApplication::UnicodeUTF8));
    remove->setText(QApplication::translate("MoreInfo", "Remove", 0, QApplication::UnicodeUTF8));
    negative->setText(QApplication::translate("MoreInfo", "-", 0, QApplication::UnicodeUTF8));
    send->setText(QApplication::translate("MoreInfo", "Send", 0, QApplication::UnicodeUTF8));
    btnSpace->setText(QApplication::translate("MoreInfo", "Space", 0, QApplication::UnicodeUTF8));
    btnE->setText(QApplication::translate("MoreInfo", "E", 0, QApplication::UnicodeUTF8));
    btnF->setText(QApplication::translate("MoreInfo", "F", 0, QApplication::UnicodeUTF8));
    btnM->setText(QApplication::translate("MoreInfo", "M", 0, QApplication::UnicodeUTF8));
    btnG->setText(QApplication::translate("MoreInfo", "G", 0, QApplication::UnicodeUTF8));
    btnS->setText(QApplication::translate("MoreInfo", "S", 0, QApplication::UnicodeUTF8));
    btnT->setText(QApplication::translate("MoreInfo", "T", 0, QApplication::UnicodeUTF8));
    btnY->setText(QApplication::translate("MoreInfo", "Y", 0, QApplication::UnicodeUTF8));
    btnX->setText(QApplication::translate("MoreInfo", "X", 0, QApplication::UnicodeUTF8));
    btnZ->setText(QApplication::translate("MoreInfo", "Z", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(manual), QApplication::translate("MoreInfo", "Manual", 0, QApplication::UnicodeUTF8));
    box_platformTest->setTitle(QApplication::translate("MoreInfo", "Bed Temperature Test", 0, QApplication::UnicodeUTF8));
    bed_tip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    bed_start->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    bed_count->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    bed_stop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    bed_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    bed_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    bed_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    bed_value_t->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    bed_value_t->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    bed_dec_t->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    bed_inc_t->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    box_extruderTest->setTitle(QApplication::translate("MoreInfo", "Extruder Temperature Test", 0, QApplication::UnicodeUTF8));
    nozzle_tip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    nozzle_start->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    nozzle_count->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    nozzle_stop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    nozzle_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    nozzle_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    nozzle_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    nozzle_value_t->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    nozzle_value_t->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    nozzle_dec_t->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    nozzle_inc_t->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    temperature->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    box_changeCfg->setTitle(QApplication::translate("MoreInfo", "Change printer.base.cfg", 0, QApplication::UnicodeUTF8));
    getCfg->setText(QApplication::translate("MoreInfo", "get", 0, QApplication::UnicodeUTF8));
    putCfg->setText(QApplication::translate("MoreInfo", "put", 0, QApplication::UnicodeUTF8));
    box_XYTest->setTitle(QApplication::translate("MoreInfo", "XY-Axis Test", 0, QApplication::UnicodeUTF8));
    xyStart->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    xyTip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    xyCount->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    xyValue->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    xyValue->setText(QApplication::translate("MoreInfo", "20000", 0, QApplication::UnicodeUTF8));
    xyDec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    xyInc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    xyStop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    box_ZTest->setTitle(QApplication::translate("MoreInfo", "Z-Axis Test", 0, QApplication::UnicodeUTF8));
    zStart->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    zTip->setText(QApplication::translate("MoreInfo", "Count:", 0, QApplication::UnicodeUTF8));
    zCount->setText(QApplication::translate("MoreInfo", "0", 0, QApplication::UnicodeUTF8));
    zValue->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    zValue->setText(QApplication::translate("MoreInfo", "2000", 0, QApplication::UnicodeUTF8));
    zDec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    zInc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    zStop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    box_filterFan->setTitle(QApplication::translate("MoreInfo", "Filter fan", 0, QApplication::UnicodeUTF8));
    internelFan->setText(QApplication::translate("MoreInfo", "Internel", 0, QApplication::UnicodeUTF8));
    external->setText(QApplication::translate("MoreInfo", "External", 0, QApplication::UnicodeUTF8));
    filter_value->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    filter_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    filter_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    filter_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    box_PID->setTitle(QApplication::translate("MoreInfo", "PID", 0, QApplication::UnicodeUTF8));
    pidStart->setText(QApplication::translate("MoreInfo", "start", 0, QApplication::UnicodeUTF8));
    pidSave->setText(QApplication::translate("MoreInfo", "save", 0, QApplication::UnicodeUTF8));
    pid_value->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    pid_value->setText(QApplication::translate("MoreInfo", "50", 0, QApplication::UnicodeUTF8));
    pid_inc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    pid_dec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    tempTest->setTitle(QApplication::translate("MoreInfo", "Z-Axis Test", 0, QApplication::UnicodeUTF8));
    tempStart->setText(QApplication::translate("MoreInfo", "Start", 0, QApplication::UnicodeUTF8));
    tempValue->setStyleSheet(QApplication::translate("MoreInfo", "color:#ED516D", 0, QApplication::UnicodeUTF8));
    tempValue->setText(QApplication::translate("MoreInfo", "200", 0, QApplication::UnicodeUTF8));
    tempDec->setText(QApplication::translate("MoreInfo", "--", 0, QApplication::UnicodeUTF8));
    tempInc->setText(QApplication::translate("MoreInfo", "++", 0, QApplication::UnicodeUTF8));
    tempStop->setText(QApplication::translate("MoreInfo", "Stop", 0, QApplication::UnicodeUTF8));
    home->setText(QApplication::translate("MoreInfo", "Home", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(test), QApplication::translate("MoreInfo", "Test", 0, QApplication::UnicodeUTF8));
    startX->setText(QApplication::translate("MoreInfo", "Shaper-X", 0, QApplication::UnicodeUTF8));
    textEditShaper->setHtml(QApplication::translate("MoreInfo", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\np, li { white-space: pre-wrap; }\n</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", 0, QApplication::UnicodeUTF8));
    startY->setText(QApplication::translate("MoreInfo", "Shaper-Y", 0, QApplication::UnicodeUTF8));
    setX->setText(QApplication::translate("MoreInfo", "Set-X", 0, QApplication::UnicodeUTF8));
    setY->setText(QApplication::translate("MoreInfo", "Set-Y", 0, QApplication::UnicodeUTF8));
    lineEditX->setText(QString());
    lineEditY->setText(QString());
    Home->setText(QApplication::translate("MoreInfo", "Home", 0, QApplication::UnicodeUTF8));
    startXY->setText(QApplication::translate("MoreInfo", "Shaper-XY", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(Shaper), QApplication::translate("MoreInfo", "Shaper", 0, QApplication::UnicodeUTF8));
    close->setText(QString());
}

// COPY-ADDR: FIRMWAREEXE 0x000950e8
// COPY-SYM: _ZN11Ui_MoreInfo7setupUiEP7QDialog
void Ui_MoreInfo::setupUi(QDialog *MoreInfo) {
    if (MoreInfo->objectName().isEmpty())
        MoreInfo->setObjectName(QString::fromUtf8("MoreInfo"));
    MoreInfo->resize(800, 480);
    MoreInfo->setStyleSheet(QString::fromUtf8("background-color: #303030"));
    tabWidget = new QTabWidget(MoreInfo);
    tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
    tabWidget->setGeometry(QRect(1, 1, 801, 471));
    tabWidget->setStyleSheet(QString::fromUtf8("QTabBar::tab{width:100px;height:40px;background-color: #303030;border-top-left-radius:5px;border-top-right-radius:5px;padding-left:55px;color:#FFFFFF}\nQTabWidget::pane{ border:none; }\nQTabBar::tab:selected{background-color:#3E3E3E;border-top-left-radius:5px;border-top-right-radius:5px}\nQWidget#tabInfo,#debug,#manual,#test{\n\tbackground-color: #3E3E3E;\n}"));
    tabWidget->setIconSize(QSize(64, 64));
    debug = new QWidget();
    debug->setObjectName(QString::fromUtf8("debug"));
    textEdit = new QTextEdit(debug);
    textEdit->setObjectName(QString::fromUtf8("textEdit"));
    textEdit->setGeometry(QRect(400, 10, 321, 341));
    textEdit->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    restart = new QPushButton(debug);
    restart->setObjectName(QString::fromUtf8("restart"));
    restart->setGeometry(QRect(12, 50, 120, 35));
    restart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    M112 = new QPushButton(debug);
    M112->setObjectName(QString::fromUtf8("M112"));
    M112->setGeometry(QRect(12, 10, 120, 35));
    M112->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    restart2 = new QPushButton(debug);
    restart2->setObjectName(QString::fromUtf8("restart2"));
    restart2->setGeometry(QRect(12, 90, 120, 35));
    restart2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    chamberFan = new QPushButton(debug);
    chamberFan->setObjectName(QString::fromUtf8("chamberFan"));
    chamberFan->setGeometry(QRect(140, 10, 120, 35));
    chamberFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    clearScreen = new QPushButton(debug);
    clearScreen->setObjectName(QString::fromUtf8("clearScreen"));
    clearScreen->setGeometry(QRect(560, 380, 120, 35));
    clearScreen->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    extruderHeaterFan = new QPushButton(debug);
    extruderHeaterFan->setObjectName(QString::fromUtf8("extruderHeaterFan"));
    extruderHeaterFan->setGeometry(QRect(140, 50, 120, 35));
    extruderHeaterFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    saveconfig = new QPushButton(debug);
    saveconfig->setObjectName(QString::fromUtf8("saveconfig"));
    saveconfig->setGeometry(QRect(10, 130, 120, 35));
    saveconfig->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filter0Fan = new QPushButton(debug);
    filter0Fan->setObjectName(QString::fromUtf8("filter0Fan"));
    filter0Fan->setGeometry(QRect(140, 90, 120, 35));
    filter0Fan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filter1Fan = new QPushButton(debug);
    filter1Fan->setObjectName(QString::fromUtf8("filter1Fan"));
    filter1Fan->setGeometry(QRect(140, 130, 120, 35));
    filter1Fan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filament = new QPushButton(debug);
    filament->setObjectName(QString::fromUtf8("filament"));
    filament->setGeometry(QRect(10, 170, 120, 35));
    filament->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pcbFan = new QPushButton(debug);
    pcbFan->setObjectName(QString::fromUtf8("pcbFan"));
    pcbFan->setGeometry(QRect(140, 170, 120, 35));
    pcbFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    servo = new QPushButton(debug);
    servo->setObjectName(QString::fromUtf8("servo"));
    servo->setGeometry(QRect(10, 220, 120, 35));
    servo->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pid = new QPushButton(debug);
    pid->setObjectName(QString::fromUtf8("pid"));
    pid->setGeometry(QRect(270, 130, 120, 35));
    pid->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    switchEnv = new QPushButton(debug);
    switchEnv->setObjectName(QString::fromUtf8("switchEnv"));
    switchEnv->setGeometry(QRect(270, 170, 120, 35));
    switchEnv->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    envLock = new QPushButton(debug);
    envLock->setObjectName(QString::fromUtf8("envLock"));
    envLock->setGeometry(QRect(400, 360, 120, 35));
    envLock->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    zOffset = new QPushButton(debug);
    zOffset->setObjectName(QString::fromUtf8("zOffset"));
    zOffset->setGeometry(QRect(10, 280, 120, 35));
    zOffset->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    setOffset = new QPushButton(debug);
    setOffset->setObjectName(QString::fromUtf8("setOffset"));
    setOffset->setGeometry(QRect(10, 330, 120, 35));
    setOffset->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    offset1 = new QPushButton(debug);
    offset1->setObjectName(QString::fromUtf8("offset1"));
    offset1->setGeometry(QRect(270, 10, 120, 35));
    offset1->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    offset2 = new QPushButton(debug);
    offset2->setObjectName(QString::fromUtf8("offset2"));
    offset2->setGeometry(QRect(270, 50, 120, 35));
    offset2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    offset3 = new QPushButton(debug);
    offset3->setObjectName(QString::fromUtf8("offset3"));
    offset3->setGeometry(QRect(270, 90, 120, 35));
    offset3->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_extruderTest_2 = new QGroupBox(debug);
    box_extruderTest_2->setObjectName(QString::fromUtf8("box_extruderTest_2"));
    box_extruderTest_2->setGeometry(QRect(136, 220, 261, 161));
    box_extruderTest_2->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    h_nozzle_start = new QToolButton(box_extruderTest_2);
    h_nozzle_start->setObjectName(QString::fromUtf8("h_nozzle_start"));
    h_nozzle_start->setGeometry(QRect(20, 100, 101, 51));
    h_nozzle_start->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    h_nozzle_value = new QLineEdit(box_extruderTest_2);
    h_nozzle_value->setObjectName(QString::fromUtf8("h_nozzle_value"));
    h_nozzle_value->setGeometry(QRect(90, 30, 61, 61));
    h_nozzle_value->setAlignment(Qt::AlignCenter);
    h_nozzle_dec_t = new QToolButton(box_extruderTest_2);
    h_nozzle_dec_t->setObjectName(QString::fromUtf8("h_nozzle_dec_t"));
    h_nozzle_dec_t->setGeometry(QRect(160, 30, 81, 61));
    h_nozzle_dec_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    h_nozzle_inc_t = new QToolButton(box_extruderTest_2);
    h_nozzle_inc_t->setObjectName(QString::fromUtf8("h_nozzle_inc_t"));
    h_nozzle_inc_t->setGeometry(QRect(10, 30, 71, 61));
    h_nozzle_inc_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    h_nozzle_stop = new QToolButton(box_extruderTest_2);
    h_nozzle_stop->setObjectName(QString::fromUtf8("h_nozzle_stop"));
    h_nozzle_stop->setGeometry(QRect(130, 100, 101, 51));
    h_nozzle_stop->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    tabWidget->addTab(debug, QString());
    manual = new QWidget();
    manual->setObjectName(QString::fromUtf8("manual"));
    btn0 = new QPushButton(manual);
    btn0->setObjectName(QString::fromUtf8("btn0"));
    btn0->setGeometry(QRect(20, 180, 40, 40));
    btn0->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn1 = new QPushButton(manual);
    btn1->setObjectName(QString::fromUtf8("btn1"));
    btn1->setGeometry(QRect(70, 180, 40, 40));
    btn1->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn3 = new QPushButton(manual);
    btn3->setObjectName(QString::fromUtf8("btn3"));
    btn3->setGeometry(QRect(20, 240, 40, 40));
    btn3->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn2 = new QPushButton(manual);
    btn2->setObjectName(QString::fromUtf8("btn2"));
    btn2->setGeometry(QRect(120, 180, 40, 40));
    btn2->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn5 = new QPushButton(manual);
    btn5->setObjectName(QString::fromUtf8("btn5"));
    btn5->setGeometry(QRect(120, 240, 40, 40));
    btn5->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn4 = new QPushButton(manual);
    btn4->setObjectName(QString::fromUtf8("btn4"));
    btn4->setGeometry(QRect(70, 240, 40, 40));
    btn4->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnPoint = new QPushButton(manual);
    btnPoint->setObjectName(QString::fromUtf8("btnPoint"));
    btnPoint->setGeometry(QRect(170, 180, 40, 40));
    btnPoint->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn8 = new QPushButton(manual);
    btn8->setObjectName(QString::fromUtf8("btn8"));
    btn8->setGeometry(QRect(120, 300, 40, 40));
    btn8->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn7 = new QPushButton(manual);
    btn7->setObjectName(QString::fromUtf8("btn7"));
    btn7->setGeometry(QRect(70, 300, 40, 40));
    btn7->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn6 = new QPushButton(manual);
    btn6->setObjectName(QString::fromUtf8("btn6"));
    btn6->setGeometry(QRect(20, 300, 40, 40));
    btn6->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btn9 = new QPushButton(manual);
    btn9->setObjectName(QString::fromUtf8("btn9"));
    btn9->setGeometry(QRect(170, 300, 40, 40));
    btn9->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    cmdlineEdit = new QLineEdit(manual);
    cmdlineEdit->setObjectName(QString::fromUtf8("cmdlineEdit"));
    cmdlineEdit->setGeometry(QRect(90, 11, 221, 41));
    cmdlineEdit->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    cmdLabel = new QLabel(manual);
    cmdLabel->setObjectName(QString::fromUtf8("cmdLabel"));
    cmdLabel->setGeometry(QRect(16, 10, 61, 41));
    cmdLabel->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF"));
    textEditManual = new QTextEdit(manual);
    textEditManual->setObjectName(QString::fromUtf8("textEditManual"));
    textEditManual->setGeometry(QRect(330, 10, 291, 361));
    textEditManual->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    remove = new QPushButton(manual);
    remove->setObjectName(QString::fromUtf8("remove"));
    remove->setGeometry(QRect(50, 69, 80, 40));
    remove->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    negative = new QPushButton(manual);
    negative->setObjectName(QString::fromUtf8("negative"));
    negative->setGeometry(QRect(170, 240, 40, 40));
    negative->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    send = new QPushButton(manual);
    send->setObjectName(QString::fromUtf8("send"));
    send->setGeometry(QRect(200, 69, 80, 40));
    send->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnSpace = new QPushButton(manual);
    btnSpace->setObjectName(QString::fromUtf8("btnSpace"));
    btnSpace->setGeometry(QRect(270, 240, 40, 40));
    btnSpace->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnE = new QPushButton(manual);
    btnE->setObjectName(QString::fromUtf8("btnE"));
    btnE->setGeometry(QRect(120, 120, 40, 40));
    btnE->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnF = new QPushButton(manual);
    btnF->setObjectName(QString::fromUtf8("btnF"));
    btnF->setGeometry(QRect(170, 120, 40, 40));
    btnF->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnM = new QPushButton(manual);
    btnM->setObjectName(QString::fromUtf8("btnM"));
    btnM->setGeometry(QRect(70, 120, 40, 40));
    btnM->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnG = new QPushButton(manual);
    btnG->setObjectName(QString::fromUtf8("btnG"));
    btnG->setGeometry(QRect(20, 120, 40, 40));
    btnG->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnS = new QPushButton(manual);
    btnS->setObjectName(QString::fromUtf8("btnS"));
    btnS->setGeometry(QRect(220, 120, 40, 40));
    btnS->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnT = new QPushButton(manual);
    btnT->setObjectName(QString::fromUtf8("btnT"));
    btnT->setGeometry(QRect(270, 120, 40, 40));
    btnT->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnY = new QPushButton(manual);
    btnY->setObjectName(QString::fromUtf8("btnY"));
    btnY->setGeometry(QRect(270, 180, 40, 40));
    btnY->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnX = new QPushButton(manual);
    btnX->setObjectName(QString::fromUtf8("btnX"));
    btnX->setGeometry(QRect(220, 180, 40, 40));
    btnX->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    btnZ = new QPushButton(manual);
    btnZ->setObjectName(QString::fromUtf8("btnZ"));
    btnZ->setGeometry(QRect(220, 240, 40, 40));
    btnZ->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;"));
    tabWidget->addTab(manual, QString());
    test = new QWidget();
    test->setObjectName(QString::fromUtf8("test"));
    box_platformTest = new QGroupBox(test);
    box_platformTest->setObjectName(QString::fromUtf8("box_platformTest"));
    box_platformTest->setGeometry(QRect(10, 40, 261, 191));
    box_platformTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_tip = new QLabel(box_platformTest);
    bed_tip->setObjectName(QString::fromUtf8("bed_tip"));
    bed_tip->setGeometry(QRect(10, 138, 61, 51));
    bed_tip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_start = new QToolButton(box_platformTest);
    bed_start->setObjectName(QString::fromUtf8("bed_start"));
    bed_start->setGeometry(QRect(170, 30, 70, 51));
    bed_start->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_count = new QLabel(box_platformTest);
    bed_count->setObjectName(QString::fromUtf8("bed_count"));
    bed_count->setGeometry(QRect(80, 138, 71, 51));
    bed_count->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    bed_count->setAlignment(Qt::AlignCenter);
    bed_stop = new QToolButton(box_platformTest);
    bed_stop->setObjectName(QString::fromUtf8("bed_stop"));
    bed_stop->setGeometry(QRect(170, 80, 70, 51));
    bed_stop->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_dec = new QToolButton(box_platformTest);
    bed_dec->setObjectName(QString::fromUtf8("bed_dec"));
    bed_dec->setGeometry(QRect(120, 80, 50, 50));
    bed_dec->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_inc = new QToolButton(box_platformTest);
    bed_inc->setObjectName(QString::fromUtf8("bed_inc"));
    bed_inc->setGeometry(QRect(10, 80, 50, 50));
    bed_inc->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    bed_value = new QLineEdit(box_platformTest);
    bed_value->setObjectName(QString::fromUtf8("bed_value"));
    bed_value->setGeometry(QRect(65, 80, 50, 50));
    bed_value->setAlignment(Qt::AlignCenter);
    bed_value_t = new QLineEdit(box_platformTest);
    bed_value_t->setObjectName(QString::fromUtf8("bed_value_t"));
    bed_value_t->setGeometry(QRect(65, 30, 50, 50));
    bed_value_t->setAlignment(Qt::AlignCenter);
    bed_dec_t = new QToolButton(box_platformTest);
    bed_dec_t->setObjectName(QString::fromUtf8("bed_dec_t"));
    bed_dec_t->setGeometry(QRect(120, 30, 50, 50));
    bed_dec_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    bed_inc_t = new QToolButton(box_platformTest);
    bed_inc_t->setObjectName(QString::fromUtf8("bed_inc_t"));
    bed_inc_t->setGeometry(QRect(10, 30, 50, 50));
    bed_inc_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    box_extruderTest = new QGroupBox(test);
    box_extruderTest->setObjectName(QString::fromUtf8("box_extruderTest"));
    box_extruderTest->setGeometry(QRect(10, 245, 261, 181));
    box_extruderTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_tip = new QLabel(box_extruderTest);
    nozzle_tip->setObjectName(QString::fromUtf8("nozzle_tip"));
    nozzle_tip->setGeometry(QRect(14, 134, 61, 51));
    nozzle_tip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_start = new QToolButton(box_extruderTest);
    nozzle_start->setObjectName(QString::fromUtf8("nozzle_start"));
    nozzle_start->setGeometry(QRect(160, 30, 71, 51));
    nozzle_start->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_count = new QLabel(box_extruderTest);
    nozzle_count->setObjectName(QString::fromUtf8("nozzle_count"));
    nozzle_count->setGeometry(QRect(74, 134, 81, 51));
    nozzle_count->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    nozzle_count->setAlignment(Qt::AlignCenter);
    nozzle_stop = new QToolButton(box_extruderTest);
    nozzle_stop->setObjectName(QString::fromUtf8("nozzle_stop"));
    nozzle_stop->setGeometry(QRect(160, 80, 71, 51));
    nozzle_stop->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_dec = new QToolButton(box_extruderTest);
    nozzle_dec->setObjectName(QString::fromUtf8("nozzle_dec"));
    nozzle_dec->setGeometry(QRect(113, 80, 50, 50));
    nozzle_dec->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_inc = new QToolButton(box_extruderTest);
    nozzle_inc->setObjectName(QString::fromUtf8("nozzle_inc"));
    nozzle_inc->setGeometry(QRect(10, 80, 50, 50));
    nozzle_inc->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    nozzle_value = new QLineEdit(box_extruderTest);
    nozzle_value->setObjectName(QString::fromUtf8("nozzle_value"));
    nozzle_value->setGeometry(QRect(58, 80, 50, 50));
    nozzle_value->setAlignment(Qt::AlignCenter);
    nozzle_value_t = new QLineEdit(box_extruderTest);
    nozzle_value_t->setObjectName(QString::fromUtf8("nozzle_value_t"));
    nozzle_value_t->setGeometry(QRect(58, 30, 50, 50));
    nozzle_value_t->setAlignment(Qt::AlignCenter);
    nozzle_dec_t = new QToolButton(box_extruderTest);
    nozzle_dec_t->setObjectName(QString::fromUtf8("nozzle_dec_t"));
    nozzle_dec_t->setGeometry(QRect(113, 30, 50, 50));
    nozzle_dec_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    nozzle_inc_t = new QToolButton(box_extruderTest);
    nozzle_inc_t->setObjectName(QString::fromUtf8("nozzle_inc_t"));
    nozzle_inc_t->setGeometry(QRect(10, 30, 50, 50));
    nozzle_inc_t->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    temperature = new QLabel(test);
    temperature->setObjectName(QString::fromUtf8("temperature"));
    temperature->setGeometry(QRect(10, 4, 501, 31));
    temperature->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    temperature->setAlignment(Qt::AlignCenter);
    box_changeCfg = new QGroupBox(test);
    box_changeCfg->setObjectName(QString::fromUtf8("box_changeCfg"));
    box_changeCfg->setGeometry(QRect(280, 40, 231, 121));
    box_changeCfg->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    getCfg = new QPushButton(box_changeCfg);
    getCfg->setObjectName(QString::fromUtf8("getCfg"));
    getCfg->setGeometry(QRect(9, 40, 80, 40));
    getCfg->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    putCfg = new QPushButton(box_changeCfg);
    putCfg->setObjectName(QString::fromUtf8("putCfg"));
    putCfg->setGeometry(QRect(130, 40, 80, 40));
    putCfg->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_XYTest = new QGroupBox(test);
    box_XYTest->setObjectName(QString::fromUtf8("box_XYTest"));
    box_XYTest->setGeometry(QRect(520, 40, 271, 141));
    box_XYTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    xyStart = new QPushButton(box_XYTest);
    xyStart->setObjectName(QString::fromUtf8("xyStart"));
    xyStart->setGeometry(QRect(190, 34, 71, 41));
    xyStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    xyTip = new QLabel(box_XYTest);
    xyTip->setObjectName(QString::fromUtf8("xyTip"));
    xyTip->setGeometry(QRect(20, 90, 61, 51));
    xyTip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    xyCount = new QLabel(box_XYTest);
    xyCount->setObjectName(QString::fromUtf8("xyCount"));
    xyCount->setGeometry(QRect(90, 90, 101, 51));
    xyCount->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    xyCount->setAlignment(Qt::AlignCenter);
    xyValue = new QLineEdit(box_XYTest);
    xyValue->setObjectName(QString::fromUtf8("xyValue"));
    xyValue->setGeometry(QRect(65, 30, 61, 50));
    xyValue->setAlignment(Qt::AlignCenter);
    xyDec = new QToolButton(box_XYTest);
    xyDec->setObjectName(QString::fromUtf8("xyDec"));
    xyDec->setGeometry(QRect(130, 30, 50, 50));
    xyDec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    xyInc = new QToolButton(box_XYTest);
    xyInc->setObjectName(QString::fromUtf8("xyInc"));
    xyInc->setGeometry(QRect(10, 30, 50, 50));
    xyInc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    xyStop = new QPushButton(box_XYTest);
    xyStop->setObjectName(QString::fromUtf8("xyStop"));
    xyStop->setGeometry(QRect(190, 90, 71, 41));
    xyStop->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_ZTest = new QGroupBox(test);
    box_ZTest->setObjectName(QString::fromUtf8("box_ZTest"));
    box_ZTest->setGeometry(QRect(520, 180, 271, 121));
    box_ZTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF;"));
    zStart = new QPushButton(box_ZTest);
    zStart->setObjectName(QString::fromUtf8("zStart"));
    zStart->setGeometry(QRect(190, 30, 71, 41));
    zStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    zTip = new QLabel(box_ZTest);
    zTip->setObjectName(QString::fromUtf8("zTip"));
    zTip->setGeometry(QRect(10, 70, 61, 51));
    zTip->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    zCount = new QLabel(box_ZTest);
    zCount->setObjectName(QString::fromUtf8("zCount"));
    zCount->setGeometry(QRect(80, 80, 101, 41));
    zCount->setStyleSheet(QString::fromUtf8("color:#FFFFFF;font:25px"));
    zCount->setAlignment(Qt::AlignCenter);
    zValue = new QLineEdit(box_ZTest);
    zValue->setObjectName(QString::fromUtf8("zValue"));
    zValue->setGeometry(QRect(65, 30, 61, 50));
    zValue->setAlignment(Qt::AlignCenter);
    zDec = new QToolButton(box_ZTest);
    zDec->setObjectName(QString::fromUtf8("zDec"));
    zDec->setGeometry(QRect(130, 30, 50, 50));
    zDec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    zInc = new QToolButton(box_ZTest);
    zInc->setObjectName(QString::fromUtf8("zInc"));
    zInc->setGeometry(QRect(10, 30, 50, 50));
    zInc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    zStop = new QPushButton(box_ZTest);
    zStop->setObjectName(QString::fromUtf8("zStop"));
    zStop->setGeometry(QRect(190, 80, 71, 41));
    zStop->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    box_filterFan = new QGroupBox(test);
    box_filterFan->setObjectName(QString::fromUtf8("box_filterFan"));
    box_filterFan->setGeometry(QRect(280, 160, 231, 141));
    box_filterFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    internelFan = new QPushButton(box_filterFan);
    internelFan->setObjectName(QString::fromUtf8("internelFan"));
    internelFan->setGeometry(QRect(140, 34, 80, 40));
    internelFan->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    external = new QPushButton(box_filterFan);
    external->setObjectName(QString::fromUtf8("external"));
    external->setGeometry(QRect(140, 84, 80, 40));
    external->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    filter_value = new QLineEdit(box_filterFan);
    filter_value->setObjectName(QString::fromUtf8("filter_value"));
    filter_value->setGeometry(QRect(23, 86, 81, 50));
    filter_value->setAlignment(Qt::AlignCenter);
    filter_inc = new QToolButton(box_filterFan);
    filter_inc->setObjectName(QString::fromUtf8("filter_inc"));
    filter_inc->setGeometry(QRect(10, 30, 50, 50));
    filter_inc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    filter_dec = new QToolButton(box_filterFan);
    filter_dec->setObjectName(QString::fromUtf8("filter_dec"));
    filter_dec->setGeometry(QRect(70, 30, 50, 50));
    filter_dec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    box_PID = new QGroupBox(test);
    box_PID->setObjectName(QString::fromUtf8("box_PID"));
    box_PID->setGeometry(QRect(280, 300, 231, 141));
    box_PID->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    pidStart = new QPushButton(box_PID);
    pidStart->setObjectName(QString::fromUtf8("pidStart"));
    pidStart->setGeometry(QRect(140, 34, 80, 40));
    pidStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pidSave = new QPushButton(box_PID);
    pidSave->setObjectName(QString::fromUtf8("pidSave"));
    pidSave->setGeometry(QRect(140, 84, 80, 40));
    pidSave->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    pid_value = new QLineEdit(box_PID);
    pid_value->setObjectName(QString::fromUtf8("pid_value"));
    pid_value->setGeometry(QRect(23, 86, 81, 50));
    pid_value->setAlignment(Qt::AlignCenter);
    pid_inc = new QToolButton(box_PID);
    pid_inc->setObjectName(QString::fromUtf8("pid_inc"));
    pid_inc->setGeometry(QRect(10, 30, 50, 50));
    pid_inc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    pid_dec = new QToolButton(box_PID);
    pid_dec->setObjectName(QString::fromUtf8("pid_dec"));
    pid_dec->setGeometry(QRect(70, 30, 50, 50));
    pid_dec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    tempTest = new QGroupBox(test);
    tempTest->setObjectName(QString::fromUtf8("tempTest"));
    tempTest->setGeometry(QRect(520, 300, 271, 121));
    tempTest->setStyleSheet(QString::fromUtf8("color:#FFFFFF;"));
    tempStart = new QPushButton(tempTest);
    tempStart->setObjectName(QString::fromUtf8("tempStart"));
    tempStart->setGeometry(QRect(190, 30, 71, 41));
    tempStart->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    tempValue = new QLineEdit(tempTest);
    tempValue->setObjectName(QString::fromUtf8("tempValue"));
    tempValue->setGeometry(QRect(65, 30, 61, 50));
    tempValue->setAlignment(Qt::AlignCenter);
    tempDec = new QToolButton(tempTest);
    tempDec->setObjectName(QString::fromUtf8("tempDec"));
    tempDec->setGeometry(QRect(130, 30, 50, 50));
    tempDec->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    tempInc = new QToolButton(tempTest);
    tempInc->setObjectName(QString::fromUtf8("tempInc"));
    tempInc->setGeometry(QRect(10, 30, 50, 50));
    tempInc->setStyleSheet(QString::fromUtf8("color:#ED516D"));
    tempStop = new QPushButton(tempTest);
    tempStop->setObjectName(QString::fromUtf8("tempStop"));
    tempStop->setGeometry(QRect(190, 80, 71, 41));
    tempStop->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;"));
    home = new QToolButton(test);
    home->setObjectName(QString::fromUtf8("home"));
    home->setGeometry(QRect(530, 0, 121, 41));
    home->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    home->setToolButtonStyle(Qt::ToolButtonIconOnly);
    tabWidget->addTab(test, QString());
    Shaper = new QWidget();
    Shaper->setObjectName(QString::fromUtf8("Shaper"));
    startX = new QToolButton(Shaper);
    startX->setObjectName(QString::fromUtf8("startX"));
    startX->setGeometry(QRect(30, 130, 160, 48));
    startX->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    startX->setToolButtonStyle(Qt::ToolButtonIconOnly);
    textEditShaper = new QTextEdit(Shaper);
    textEditShaper->setObjectName(QString::fromUtf8("textEditShaper"));
    textEditShaper->setGeometry(QRect(390, 10, 321, 361));
    textEditShaper->setStyleSheet(QString::fromUtf8("color:#FFFFFF"));
    startY = new QToolButton(Shaper);
    startY->setObjectName(QString::fromUtf8("startY"));
    startY->setGeometry(QRect(30, 260, 160, 48));
    startY->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    startY->setToolButtonStyle(Qt::ToolButtonIconOnly);
    setX = new QToolButton(Shaper);
    setX->setObjectName(QString::fromUtf8("setX"));
    setX->setGeometry(QRect(210, 130, 160, 48));
    setX->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    setX->setToolButtonStyle(Qt::ToolButtonIconOnly);
    setY = new QToolButton(Shaper);
    setY->setObjectName(QString::fromUtf8("setY"));
    setY->setGeometry(QRect(210, 260, 160, 48));
    setY->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    setY->setToolButtonStyle(Qt::ToolButtonIconOnly);
    lineEditX = new QLineEdit(Shaper);
    lineEditX->setObjectName(QString::fromUtf8("lineEditX"));
    lineEditX->setGeometry(QRect(30, 70, 341, 41));
    lineEditX->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;font:15px"));
    lineEditY = new QLineEdit(Shaper);
    lineEditY->setObjectName(QString::fromUtf8("lineEditY"));
    lineEditY->setGeometry(QRect(30, 210, 341, 41));
    lineEditY->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;font:15px"));
    Home = new QToolButton(Shaper);
    Home->setObjectName(QString::fromUtf8("Home"));
    Home->setGeometry(QRect(120, 10, 160, 48));
    Home->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    Home->setToolButtonStyle(Qt::ToolButtonIconOnly);
    startXY = new QToolButton(Shaper);
    startXY->setObjectName(QString::fromUtf8("startXY"));
    startXY->setGeometry(QRect(30, 360, 160, 48));
    startXY->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    startXY->setToolButtonStyle(Qt::ToolButtonIconOnly);
    tabWidget->addTab(Shaper, QString());
    close = new QToolButton(MoreInfo);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(720, 0, 80, 80));
    close->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/build/close.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/build/close_p.png);\n}"));
    retranslateUi(MoreInfo);
    tabWidget->setCurrentIndex(0);
    QMetaObject::connectSlotsByName(MoreInfo);
}

