#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QFrame>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QLineEdit>
#include <QtGui/QPalette>
#include <QtGui/QProgressBar>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_mi_push2() { return __func__; }

static const QString ICON_PATH = ":/res/icon/";
void *pthreadCopyLogfiles(void *);

void *pthreadUploadLogfiles(void *);

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ARABIC = 7,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int port);
    void setRightFilamentDetect(bool on);
};


namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
    static bool mkdir(const std::string &path);
};
}
class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    uint32_t m_pad_sel;
    SelectDialog(Icon_Type type, QString text, QString yesText, QString noText, QWidget *parent);
};
class PolarClient {
public:
    uint8_t pad00[0x24];
    bool m_flag24;
    bool m_flag25;
    void unregisterPrinter();
};
class AppClient {
public:
    bool getAppConnection();
    bool logFileUpload(QString path);
};
class FlashClient {
public:
    void clouldStop();
};
namespace WIFINAMESPACE {
class Wifi {
public:
    int wifiApConfig(std::string ssid, std::string pwd);
};
}

class Config {
public:
    bool getRightFilamentDetect();
    void setRightFilamentDetect(bool on);
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    void setPrinterLocalName(const std::string &name);
    std::string getPrinterSerialNumber();
    void setPrinterLanguage(const std::string &lang);
    bool getBuzzerStatus();
    bool getPowerStatus();
    bool getLcdProtect();
    bool getFlashCloudStatus();
    std::string getExtruderTypeInfo();
    void setExtruderTypeInfo(const std::string &v);
    std::string getPrinterLocalName();
    std::string getPrinterLanguage();
    void setBuzzerStatus(bool v);
    void setFlashCloudStatus(bool v);
    void setFlashCloudRegCode(const std::string &v);
    void setFlashCloudAccount(const std::string &v);
    void setCameraStatus(bool v);
    void setCameraVideoStatus(bool v);
    void setWifiHotspotStatus(bool v);
    void setWifiStationStatus(bool v);
    void setEthernetStatus(bool v);
    void setGuideStatus(bool v);
    void setPowerStatus(bool v);
    void setLanModeStatus(bool v);
    void setLcdProtect(bool v);
    void setNetworkManualStatus(bool v);
    void setNetworkDns(const std::string &v);
    void setNetworkGateway(const std::string &v);
    void setNetworkIp(const std::string &v);
    void setNetworkNetmask(const std::string &v);
    void setPolarCloudStatus(bool v);
    void setPolarCloudAccount(const std::string &v);
    void setPolarCloudPINCode(const std::string &v);
    void setPolarCloudSerialNo(const std::string &v);

};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class UpdateManager;

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x144 - 0x14];
    AppClient *m_appClient;
    uint8_t pad_148[0x1a9 - 0x148];
    bool m_bUsbExist;
    uint8_t pad_1aa[0x1b0 - 0x1aa];
    WIFINAMESPACE::Wifi *m_wifi;
    uint8_t pad_1b4[0x2d8 - 0x1b4];
    PolarClient *m_polarClient;
    uint8_t pad_2dc[0x2e0 - 0x2dc];
    FlashClient *m_flashClient;
    UpdateManager *m_updateManager;
    void setPrinterName();
    QString getMainNetworkIp();
    void mainAppFastUpdateStatus();
    bool getNetworkConnectStatus();
    void mainAppCloseFromQrencode();
    void closeCamera();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class Language : public QDialog {
public:
    static Language *instLanguage;
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    Keyboard(bool a, QString text, QString title, bool b, bool c, int minL, int maxL, QString d, QWidget *parent = 0);
};

class WeightAdjust : public QDialog {
public:
    static WeightAdjust *instWeightAdjust;
    explicit WeightAdjust(QWidget *parent = 0);
};
class ExtruderTypeInfo : public QDialog {
public:
    static ExtruderTypeInfo *instExtruderTypeInfo;
};
class KeyboardFull : public QDialog {
public:
    // Note: machine_info_full_tu has Keyboard
};


namespace ffupserver {
struct PackageInfo {
    uint32_t word0;
    int flag;
    uint32_t words[6];
};
struct PackageUpdateInfo {
    uint32_t status;
    std::string a;
    std::string b;
    std::vector<PackageInfo> packages;
    ~PackageUpdateInfo();
};
}

class UpdateManager {
public:
    bool getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
};

class UpdateMainDialog : public QDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
    uint8_t pad_14[0x30 - sizeof(QDialog)];
    UpdateMainDialog(bool a, bool b, QWidget *parent = 0);
};

class Ui_MachineInfo {
public:
    QWidget *widgetTwo;
    QWidget *page2;
    QWidget *soundWidget;
    QPushButton *btnSound;
    QToolButton *btnSoundSwitch;
    QWidget *filamentWidget;
    QPushButton *btnFilament;
    QToolButton *btnFilamentSwitch;
    QWidget *powerWidget;
    QPushButton *btnPower;
    QToolButton *btnPowerSwitch;
    QWidget *languageWidget;
    QPushButton *btnLanguage;
    QPushButton *btnLanguageIcon;
    QPushButton *btnLanguage2;
    QWidget *lcdWidget;
    QPushButton *btnLcd;
    QToolButton *btnLcdSwitch;
    QWidget *AdmResetWidget;
    QPushButton *btnAdmReset;
    QPushButton *btnAdmResetIcon;
    QWidget *page1;
    QWidget *nameWidget;
    union {
        QPushButton *btnName;
        QLabel *labelName;
    };
    QPushButton *btnNameIcon;
    QPushButton *btnName2;
    QWidget *updateWidget;
    QPushButton *btnUpdate;
    QPushButton *btnUpdateIcon;
    QPushButton *btnUpdate2;
    QWidget *accountWidget;
    QPushButton *btnAccount;
    QPushButton *btnAccountIcon;
    QWidget *localWidget;
    QPushButton *btnLocal;
    QPushButton *btnLocalIcon;
    QPushButton *btnLocal2;
    QWidget *extruderTypeWidget;
    QPushButton *btnExtruderType;
    QPushButton *btnExtruderTypeIcon;
    QPushButton *btnExtruderType2;
    QPushButton *back;
    QLabel *title_2;
    QToolButton *left;
    QToolButton *right;
    QToolButton *labelPage;
    QWidget *page3;
    QWidget *resetWidget;
    QPushButton *btnReset;
    QPushButton *btnResetIcon;
    QWidget *saletWidget;
    QPushButton *btnSale;
    QPushButton *btnSaletIcon;
    QWidget *maintainWidget;
    QPushButton *btnMaintain;
    QPushButton *btnMaintainIcon;
    QWidget *licenseWidget;
    QPushButton *btnLicense;
    QPushButton *btnLicenseIcon;
    QWidget *logWidget;
    QPushButton *btnLogs;
    QPushButton *btnLogsIcon;
    QWidget *page4;
    QWidget *weightWidget;
    QPushButton *btnWeight;
    QPushButton *btnWeightIcon;
    QWidget *uploadWidget;
    QPushButton *btnUpload;
    QPushButton *btnUploadIcon;
    void setupUi(QDialog *MachineInfo);
    void retranslateUi(QDialog *MachineInfo);
};

class MachineInfo : public QDialog {
public:
    static MachineInfo *instMachineInfo;
    static QTranslator *translator;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    Ui_MachineInfo *ui;     // +0x14
    SerialObject *m_serial; // +0x18
    QTimer *m_backTimer;    // +0x1c

    explicit MachineInfo(QWidget *parent = 0);
    virtual ~MachineInfo();
    void initWidget();
    void translationLabel();
    void updatePrinterName();
    void on_btnUpdate_clicked();
    void deleteLogFile(QString path);
    void on_btnFilament_clicked();
    void on_btnReset_clicked();
    void slot_copyFailed();
    void slot_copySuccessful();
    void slot_uploadFailed();
    void slot_uploadSuccessful();
    void on_btnName_clicked();
    void on_btnWeight_clicked();
    void on_btnSale_clicked();
    void doTranslationLabel();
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
    void sig_copySuccessful();
    void sig_copyFailed();
    void sig_uploadSuccessful();
    void sig_uploadFailed();
    void on_btnLcd_clicked();
    void on_btnLocal_clicked();
    void chooseExtruderInfo(QString info);
    void on_btnUpload_clicked();
    QString getMediaLogCount();
    void chooseLanguage(Language_Type type);
    void on_btnLogs_clicked();
    void receiveData(QString data);
    void receiveLocal(QString data);
    bool pingCheckNetwork(std::string cmd);
};

QTranslator *MachineInfo::translator = 0;
MachineInfo *MachineInfo::instMachineInfo = 0;

// Stock VA order:
// 0. 0x0019b590 initWidget (2,528 B)
// COPY-ADDR: FIRMWAREEXE 0x0019b590
// COPY-SYM: _ZN11MachineInfo10initWidgetEv
void MachineInfo::initWidget()
{
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getLcdProtect()) {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }

    const QString name = QString().fromStdString(getConfigFile()->configFile()->getPrinterName()).trimmed();
    QString elidedName;
    QFontMetrics nameMetrics(ui->btnName2->font());
    elidedName = nameMetrics.elidedText(name, Qt::ElideRight, ui->btnName2->width());
    ui->btnName2->setText(elidedName);

    const QString extruder = QString().fromStdString(getConfigFile()->configFile()->getExtruderTypeInfo()).trimmed();
    QString elidedExtruder;
    QFontMetrics extruderMetrics(ui->btnExtruderType2->font());
    elidedExtruder = extruderMetrics.elidedText(extruder, Qt::ElideRight, ui->btnExtruderType2->width());
    ui->btnExtruderType2->setText(elidedExtruder);

    const QString location = QString().fromStdString(getConfigFile()->configFile()->getPrinterLocalName()).trimmed();
    QString elidedLocation;
    QFontMetrics locationMetrics(ui->btnLocal2->font());
    elidedLocation = locationMetrics.elidedText(location, Qt::ElideRight, ui->btnLocal2->width());
    ui->btnLocal2->setText(elidedLocation);

    const QString version = QString("5.2.0 20261110").section(QChar(' '), 0, 0).trimmed();
    ui->btnUpdate2->setText(version);

    const QString language = static_cast<const QString &>(QString().fromStdString(getConfigFile()->configFile()->getPrinterLanguage()));
    if (language == "chinese-cn") {
        ui->btnLanguage2->setText("中文");
    } else if (language == "english") {
        ui->btnLanguage2->setText("English");
    } else if (language == "german") {
        ui->btnLanguage2->setText("Deutsch");
    } else if (language == "spanish") {
        ui->btnLanguage2->setText("Español");
    } else if (language == "french") {
        ui->btnLanguage2->setText("Français");
    } else if (language == "japanese") {
        ui->btnLanguage2->setText("日本語");
    } else if (language == "korean") {
        ui->btnLanguage2->setText("한국인");
    } else if (language == "italiano") {
        ui->btnLanguage2->setText("Italiano");
    } else if (language == "portuguese") {
        ui->btnLanguage2->setText("Portuguese");
    } else if (language == "turkish") {
        ui->btnLanguage2->setText("Turkish");
    } else if (language == "russian") {
        ui->btnLanguage2->setText("Russian");
    } else if (language == "chinese-tra") {
        ui->btnLanguage2->setText("繁体中文");
    } else if (language == "polish") {
        ui->btnLanguage2->setText("Polski");
    }
    ui->AdmResetWidget->hide();
    ui->weightWidget->hide();
    MainWindow::instMainWindow->mainAppFastUpdateStatus();
}


// 1. 0x0019bf70 updatePrinterName
void MachineInfo::updatePrinterName() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterName());
    QString elided;
    {
        QString tmp;
        elided = tmp;
    }
    elided = ui->labelName->fontMetrics().elidedText(name, Qt::ElideRight, ui->labelName->width());
    ui->labelName->setText(elided);
}

void MachineInfo::doTranslationLabel()
{
    ui->btnUpdate->setText(tr("Firmware update"));
    ui->btnLogs->setText(tr("Copy logs"));
    ui->btnName->setText(tr("Name"));
    ui->btnLanguage->setText(tr("Language"));
    ui->btnReset->setText(tr("Factory reset"));
    ui->back->setText(tr("Machine Info"));
    ui->btnLicense->setText(tr("License"));
    ui->btnPower->setText(tr("Auto shut down"));
    ui->btnSound->setText(tr("Sound"));
    ui->btnFilament->setText(tr("Filament detect"));
    ui->btnMaintain->setText(tr("Maintenance guide"));
    ui->btnSale->setText(tr("After-sales support"));
    ui->btnWeight->setText(tr("Level sensor"));
    ui->btnAdmReset->setText(tr("Factory reset"));
    ui->btnAccount->setText(tr("My account"));
    ui->btnLocal->setText(tr("Printer position"));
    ui->btnExtruderType->setText(tr("Nozzle model"));
    ui->btnLcd->setText(tr("LCD Protect"));
    ui->btnUpload->setText(tr("Upload logs"));
    initWidget();
}


void MachineInfo::on_btnUpdate_pressed()
{
    ui->btnUpdate->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUpdate2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUpdateIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019c574
// COPY-SYM: _ZN11MachineInfo21on_btnUpdate_releasedEv
void MachineInfo::on_btnUpdate_released()
{
    ui->btnUpdate->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUpdate2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUpdateIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019c808
// COPY-SYM: _ZN11MachineInfo18on_btnLogs_pressedEv

// 2. 0x0019c644 on_btnUpdate_clicked (448 B)
// COPY-ADDR: FIRMWAREEXE 0x0019c644
// COPY-SYM: _ZN11MachineInfo20on_btnUpdate_clickedEv
void MachineInfo::on_btnUpdate_clicked() {
    if (Print::instPrint != 0) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(msg), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (UpdateMainDialog::instUpdateMainDialog != 0) {
        return;
    }
    ffupserver::PackageUpdateInfo info;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);
    bool hasFlag = false;
    if (info.packages.size() > 0) {
        for (size_t i = 0; info.packages.size() > i; ++i) {
            if (info.packages.at(i).flag == 1) {
                hasFlag = true;
            }
        }
    }
    UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(false, hasFlag, 0);
    UpdateMainDialog::instUpdateMainDialog->show();
}

void MachineInfo::on_btnLogs_pressed()
{
    ui->btnLogs->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLogsIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019c89c
// COPY-SYM: _ZN11MachineInfo19on_btnLogs_releasedEv
void MachineInfo::on_btnLogs_released()
{
    ui->btnLogs->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLogsIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019c930
// COPY-SYM: _ZN11MachineInfo20on_btnUpload_pressedEv
void MachineInfo::on_btnUpload_pressed()
{
    ui->uploadWidget->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUploadIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019c9c4
// COPY-SYM: _ZN11MachineInfo21on_btnUpload_releasedEv
void MachineInfo::on_btnUpload_released()
{
    ui->uploadWidget->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUploadIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d020
// COPY-SYM: _ZN11MachineInfo18on_btnName_pressedEv

// 3. 0x0019ca58 deleteLogFile
void MachineInfo::deleteLogFile(QString path) {
    QDir dir(path);
    if (!dir.exists() || dir.count() == 0) {
        return;
    }
    QString cmd = "rm " + path;
    system(cmd.toStdString().c_str());
}

// 0x0019cb90
void MachineInfo::slot_copyFailed() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Fail to copy logs, please try again.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, msg, tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}


// 0x0019ccb4
void MachineInfo::slot_copySuccessful() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Logs copy completed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_OK, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_OK, msg, tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}


// 0x0019cdd8
void MachineInfo::slot_uploadFailed() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Fail to upload logs, please try again.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, msg, tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}


// 0x0019cefc
void MachineInfo::slot_uploadSuccessful() {
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString msg = tr("Logs upload completed.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_OK, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_OK, msg, tr("Confirm"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

void MachineInfo::on_btnName_pressed()
{
    ui->btnName->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnName2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnNameIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d0ec
// COPY-SYM: _ZN11MachineInfo19on_btnName_releasedEv
void MachineInfo::on_btnName_released()
{
    ui->btnName->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnName2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnNameIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d394
// COPY-SYM: _ZN11MachineInfo21on_btnLicense_pressedEv

// 0x0019d1c0
void MachineInfo::on_btnName_clicked() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterName());
    if (Keyboard::instKeyboard != 0) {
        return;
    }
    Keyboard::instKeyboard = new Keyboard(false, name, tr("Name"), true, true, 1, 30, "", 0);
    connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
    Keyboard::instKeyboard->show();
}


void MachineInfo::on_btnLicense_pressed()
{
    ui->btnLicense->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLicenseIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d428
// COPY-SYM: _ZN11MachineInfo22on_btnLicense_releasedEv
void MachineInfo::on_btnLicense_released()
{
    ui->btnLicense->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLicenseIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d4bc
// COPY-SYM: _ZN11MachineInfo22on_btnLanguage_pressedEv
void MachineInfo::on_btnLanguage_pressed()
{
    ui->btnLanguage->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLanguage2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLanguageIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d58c
// COPY-SYM: _ZN11MachineInfo23on_btnLanguage_releasedEv
void MachineInfo::on_btnLanguage_released()
{
    ui->btnLanguage->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLanguage2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLanguageIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d6bc
// COPY-SYM: _ZN11MachineInfo20on_btnWeight_pressedEv
void MachineInfo::on_btnWeight_pressed()
{
    ui->btnWeight->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnWeightIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d750
// COPY-SYM: _ZN11MachineInfo21on_btnWeight_releasedEv
void MachineInfo::on_btnWeight_released()
{
    ui->btnWeight->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnWeightIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d944
// COPY-SYM: _ZN11MachineInfo22on_btnAdmReset_pressedEv

// 0x0019d7e4
void MachineInfo::on_btnWeight_clicked() {
    if (Print::instPrint != 0) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(msg), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WeightAdjust::instWeightAdjust == 0) {
        WeightAdjust::instWeightAdjust = new WeightAdjust(0);
        WeightAdjust::instWeightAdjust->show();
    }
}



void MachineInfo::on_btnAdmReset_pressed()
{
    ui->btnAdmReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnAdmResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019d9d4
// COPY-SYM: _ZN11MachineInfo23on_btnAdmReset_releasedEv
void MachineInfo::on_btnAdmReset_released()
{
    ui->btnAdmReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnAdmResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019da64
// COPY-SYM: _ZN11MachineInfo19on_btnReset_pressedEv
void MachineInfo::on_btnReset_pressed()
{
    ui->btnReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019daf8
// COPY-SYM: _ZN11MachineInfo20on_btnReset_releasedEv
void MachineInfo::on_btnReset_released()
{
    ui->btnReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019ea64
// COPY-SYM: _ZN11MachineInfo14updatePowerOffEv

// 3b. 0x0019db8c on_btnReset_clicked (3,500 B)
// ADDRESS: FIRMWAREEXE 0x0019db8c
// SYMBOL: _ZN11MachineInfo19on_btnReset_clickedEv
void MachineInfo::on_btnReset_clicked()
{
    if (Print::instPrint) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(msg), ConfirmDialog::tr("Ok"), nullptr);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }
    if (SelectDialog::instSelectDialog) {
        return;
    }
    QString tip = tr("Factory Reset\n\nThis operation will clear all data and\nrestore all settings. Continue or not?");
    SelectDialog::instSelectDialog = new SelectDialog(ICON_WARN, tip, tr("Yes"), tr("No"), nullptr);
    int res = SelectDialog::instSelectDialog->exec();
    QCoreApplication::processEvents();
    if (res == QDialog::Accepted) {
        if (!WaitMovieDialog::instWaitMovieDialog) {
            WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Please wait..."), nullptr);
            WaitMovieDialog::instWaitMovieDialog->setVisible(true);
            repaint();
            QCoreApplication::processEvents();
        }
        if (MainWindow::instMainWindow->getNetworkConnectStatus()) {
            if (MainWindow::instMainWindow->m_polarClient->m_flag24) {
                MainWindow::instMainWindow->m_polarClient->unregisterPrinter();
                for (int i = 0; i < 10; ++i) {
                    sleep(1);
                    if (!MainWindow::instMainWindow->m_polarClient->m_flag25) {
                        getConfigFile()->configFile()->setPolarCloudAccount("");
                        getConfigFile()->configFile()->setPolarCloudPINCode("");
                        getConfigFile()->configFile()->setPolarCloudSerialNo("");
                        break;
                    }
                }
            }
            if (MainWindow::instMainWindow->m_appClient->getAppConnection()) {
                MainWindow::instMainWindow->mainAppCloseFromQrencode();
            }
        }
        if (getConfigFile()->configFile()->getFlashCloudStatus()) {
            MainWindow::instMainWindow->m_flashClient->clouldStop();
        }
        getConfigFile()->configFile()->setBuzzerStatus(true);
        getConfigFile()->configFile()->setFlashCloudStatus(false);
        getConfigFile()->configFile()->setFlashCloudRegCode("");
        getConfigFile()->configFile()->setFlashCloudAccount("");
        getConfigFile()->configFile()->setRightFilamentDetect(false);
        m_serial->setRightFilamentDetect(false);
        getConfigFile()->configFile()->setCameraStatus(false);
        getConfigFile()->configFile()->setCameraVideoStatus(false);
        getConfigFile()->configFile()->setWifiHotspotStatus(false);
        getConfigFile()->configFile()->setWifiStationStatus(false);
        getConfigFile()->configFile()->setEthernetStatus(false);
        getConfigFile()->configFile()->setGuideStatus(true);
        getConfigFile()->configFile()->setPowerStatus(false);
        getConfigFile()->configFile()->setLanModeStatus(false);
        getConfigFile()->configFile()->setLcdProtect(false);
        getConfigFile()->configFile()->setNetworkManualStatus(false);
        getConfigFile()->configFile()->setNetworkDns("");
        getConfigFile()->configFile()->setNetworkGateway("");
        getConfigFile()->configFile()->setNetworkIp("");
        getConfigFile()->configFile()->setNetworkNetmask("");
        MainWindow::instMainWindow->closeCamera();
        QString cmd = "rm -rf " + QString("/data/camera") + "/*";
        system(cmd.toStdString().c_str());
        if (!ffsdk::FileManager::exists(QString("/data/camera").toStdString())) {
            ffsdk::FileManager::mkdir(QString("/data/camera").toStdString());
            sync();
        }
        if (!ffsdk::FileManager::exists(QString("/data/camera/jpeg").toStdString())) {
            ffsdk::FileManager::mkdir(QString("/data/camera/jpeg").toStdString());
            sync();
        }
        if (!ffsdk::FileManager::exists(QString("/data/camera/jpeg-video").toStdString())) {
            ffsdk::FileManager::mkdir(QString("/data/camera/jpeg-video").toStdString());
            sync();
        }
        if (!ffsdk::FileManager::exists(QString("/data/camera/video").toStdString())) {
            ffsdk::FileManager::mkdir(QString("/data/camera/video").toStdString());
            sync();
        }
        getConfigFile()->configFile()->setPolarCloudStatus(false);
        std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
        getConfigFile()->configFile()->setPrinterName(sn);
        MainWindow::instMainWindow->m_wifi->wifiApConfig("Adventurer5M Pro", "12345678");
        getConfigFile()->configFile()->setPrinterLocalName("Group A");
        system("create-rsa.sh /opt/");
        system("echo \"ctrl_interface=DIR=/var/run/wpa_supplicant\" > /etc/wpa_supplicant.conf");
        usleep(100);
        system("echo \"update_config=1\" >> /etc/wpa_supplicant.conf");
        sync();
        getConfigFile()->configFile()->setPrinterLanguage("english");
        QString qmPath = ":/res/language/firmware_" + QString("english") + ".qm";
        if (translator->load(qmPath)) {
            QCoreApplication::installTranslator(translator);
            translationLabel();
        }
        sleep(1);
        WaitMovieDialog::instWaitMovieDialog->close();
        if (ConfirmDialog::instConfirmDialog) {
            return;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_OK, tr("The equipment has been restored\nto factory settings."), ConfirmDialog::tr("Ok"), nullptr);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
}


// 4. 0x0019e93c on_btnFilament_clicked
void MachineInfo::on_btnFilament_clicked() {
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(false);
        m_serial->setRightFilamentDetect(false);
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(true);
        m_serial->setRightFilamentDetect(true);
    }
}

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

// COPY-ADDR: FIRMWAREEXE 0x0019f2e0
// COPY-SYM: _ZN11MachineInfo15on_left_clickedEv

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


void MachineInfo::updatePowerOff()
{
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    update();
}

// COPY-ADDR: FIRMWAREEXE 0x0019ebd4
// COPY-SYM: _ZN11MachineInfo19on_btnPower_clickedEv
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

// COPY-ADDR: FIRMWAREEXE 0x0019eecc
// COPY-SYM: _ZN11MachineInfo18on_btnSale_pressedEv

void MachineInfo::on_btnSale_pressed()
{
    ui->btnSale->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnSaletIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019ef60
// COPY-SYM: _ZN11MachineInfo19on_btnSale_releasedEv
void MachineInfo::on_btnSale_released()
{
    ui->btnSale->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnSaletIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f02c
// COPY-SYM: _ZN11MachineInfo22on_btnMaintain_pressedEv
void MachineInfo::on_btnMaintain_pressed()
{
    ui->btnMaintain->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnMaintainIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f0c0
// COPY-SYM: _ZN11MachineInfo23on_btnMaintain_releasedEv
void MachineInfo::on_btnMaintain_released()
{
    ui->btnMaintain->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnMaintainIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f154
// COPY-SYM: _ZN11MachineInfo19on_btnSound_clickedEv

// 5. 0x0019edcc on_btnSale_clicked
void MachineInfo::on_btnSale_clicked() {
    if (ConfirmDialog::instConfirmDialog != 0) {
        return;
    }
    QString msg = tr("FlashForge after-sales Email:\nsupport@flashforge.com");
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_NONE, QString(msg), ConfirmDialog::tr("Ok"), 0);
    ConfirmDialog::instConfirmDialog->show();
}

void MachineInfo::on_left_clicked()
{
    ui->left->setEnabled(false);
    ui->labelPage->setText("1/2");
    ui->right->setEnabled(true);
    ui->page1->move(20, 65);
    ui->page2->move(370, 65);
    ui->page3->move(20, 65);
    ui->page4->move(370, 65);
    ui->page1->show();
    ui->page2->show();
    ui->page3->hide();
    ui->page4->hide();
}

// COPY-ADDR: FIRMWAREEXE 0x0019f3d0
// COPY-SYM: _ZN11MachineInfo16on_right_clickedEv
void MachineInfo::on_right_clicked()
{
    ui->left->setEnabled(true);
    ui->labelPage->setText("2/2");
    ui->right->setEnabled(false);
    ui->page1->move(20, 65);
    ui->page2->move(370, 65);
    ui->page3->move(20, 65);
    ui->page4->move(370, 65);
    ui->page1->hide();
    ui->page2->hide();
    ui->page3->show();
    ui->page4->show();
}

// COPY-ADDR: FIRMWAREEXE 0x0019f500
// COPY-SYM: _ZN11MachineInfo21on_btnAccount_pressedEv
void MachineInfo::on_btnAccount_pressed()
{
    ui->btnAccount->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnAccountIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f590
// COPY-SYM: _ZN11MachineInfo22on_btnAccount_releasedEv
void MachineInfo::on_btnAccount_released()
{
    ui->btnAccount->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnAccountIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f620
// COPY-SYM: _ZN11MachineInfo19on_btnLocal_pressedEv

void MachineInfo::on_btnLocal_pressed()
{
    ui->btnLocal->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLocal2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLocalIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f6f0
// COPY-SYM: _ZN11MachineInfo20on_btnLocal_releasedEv
void MachineInfo::on_btnLocal_released()
{
    ui->btnLocal->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLocal2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLocalIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019f964
// COPY-SYM: _ZN11MachineInfo26on_btnExtruderType_pressedEv

// 0x0019f7c8
void MachineInfo::on_btnLocal_clicked() {
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterLocalName());
    if (Keyboard::instKeyboard != 0) {
        return;
    }
    Keyboard::instKeyboard = new Keyboard(false, name, tr("Printer position"), true, true, 1, 64, "", 0);
    connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveLocal(QString)));
    Keyboard::instKeyboard->show();
}

// 0x0019fb60
void MachineInfo::chooseExtruderInfo(QString info) {
    disconnect(ExtruderTypeInfo::instExtruderTypeInfo, SIGNAL(confirmTypeInfo(QString)),
               this, SLOT(chooseExtruderInfo(QString)));
    getConfigFile()->configFile()->setExtruderTypeInfo(info.toStdString());
    initWidget();
}



void MachineInfo::on_btnExtruderType_pressed()
{
    ui->btnExtruderType->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnExtruderType2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnExtruderTypeIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019fa34
// COPY-SYM: _ZN11MachineInfo27on_btnExtruderType_releasedEv
void MachineInfo::on_btnExtruderType_released()
{
    ui->btnExtruderType->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnExtruderType2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnExtruderTypeIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// COPY-ADDR: FIRMWAREEXE 0x0019fc54
// COPY-SYM: _ZN11MachineInfo17on_btnLcd_clickedEv

// 6. 0x0019fde0 MachineInfo::MachineInfo(QWidget*) (800 B)
MachineInfo::MachineInfo(QWidget *parent)
    : QDialog(parent),
      ui(new Ui_MachineInfo)
{
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instMachineInfo = this;
    m_serial = SerialObject::getInstance("", 202);
    m_backTimer = new QTimer(0);
    m_backTimer->stop();
    connect(m_backTimer, SIGNAL(timeout()), this, SLOT(slot_debug()));
    initWidget();
    connect(this, SIGNAL(translationLabel()), this, SLOT(doTranslationLabel()));
    connect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
    connect(this, SIGNAL(sig_uploadFailed()), this, SLOT(slot_uploadFailed()));
    connect(this, SIGNAL(sig_uploadSuccessful()), this, SLOT(slot_uploadSuccessful()));
    if (Print::instPrint != 0) {
        connect(this, SIGNAL(translationLabel()), Print::instPrint, SLOT(doTranslationLabel()));
    }
    resize(720, 430);
    ui->left->setEnabled(false);
    ui->labelPage->setText("1/2");
    ui->right->setEnabled(true);
    ui->page1->move(20, 65);
    ui->page2->move(370, 65);
    ui->page1->show();
    ui->page2->show();
    ui->page3->hide();
    ui->page4->hide();
}

// 7. 0x001a0100 on_btnUpload_clicked (1,100 B)
// COPY-ADDR: FIRMWAREEXE 0x001a0100
// COPY-SYM: _ZN11MachineInfo20on_btnUpload_clickedEv
void MachineInfo::on_btnUpload_clicked() {
    if (MainWindow::instMainWindow->getMainNetworkIp().trimmed().isEmpty()) {
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, tr("Please connect to\nthe network"), ConfirmDialog::tr("Ok"), NULL);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tr("Please connect to\nthe network"));
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog == NULL) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Uploading logs,please wait..."), NULL);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Uploading logs,please wait...");
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 256 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadUploadLogfiles, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __func__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}

// 8. 0x001a054c getMediaLogCount (1,044 B)
// COPY-ADDR: FIRMWAREEXE 0x001a054c
// COPY-SYM: _ZN11MachineInfo16getMediaLogCountEv
QString MachineInfo::getMediaLogCount() {
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineType = "Adventurer5MPro";
    QString cmd = "ls /media/" + machineType + "-" + sn + "-log-*.zip | wc -l";
    FILE *fp = popen(cmd.toStdString().c_str(), "r");
    if (fp == NULL) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return "0";
    }
    char buf[10] = {0};
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);
    qDebug() << "/media log count:" << QString(buf).trimmed();
    return QString(buf).trimmed();
}

// 9. 0x001a0960 chooseLanguage (1,454 B)
// COPY-ADDR: FIRMWAREEXE 0x001a0960
// COPY-SYM: _ZN11MachineInfo14chooseLanguageE13Language_Type
void MachineInfo::chooseLanguage(Language_Type type) {
    QString lang;
    switch (type) {
    case LANG_CHINESE: lang = "chinese-cn"; break;
    case LANG_ENGLISH: lang = "english"; break;
    case LANG_GERMAN: lang = "german"; break;
    case LANG_SPANISH: lang = "spanish"; break;
    case LANG_FRENCH: lang = "french"; break;
    case LANG_JAPANESE: lang = "japanese"; break;
    case LANG_KOREAN: lang = "korean"; break;
    case LANG_ITALIANO: lang = "italiano"; break;
    case LANG_PORTUGUESE: lang = "portuguese"; break;
    case LANG_TURKISH: lang = "turkish"; break;
    case LANG_RUSSIAN: lang = "russian"; break;
    case LANG_CHINESE_TRA: lang = "chinese-tra"; break;
    case LANG_POLISH: lang = "polish"; break;
    default: break;
    }
    getConfigFile()->configFile()->setPrinterLanguage(lang.toStdString());
    QString qmFilename = ":/res/language/firmware_" + lang + ".qm";
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "qmFilename=" << qmFilename;
    if (translator->load(qmFilename)) {
        QCoreApplication::installTranslator(translator);
        translationLabel();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            MachineInfo::tr("Language initialization failed.\nPlease try again!"),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
    disconnect(Language::instLanguage,
               SIGNAL(confirmLanguage(Language_Type)),
               this,
               SLOT(chooseLanguage(Language_Type)));
    initWidget();
}

// 10. 0x001a0f10 ~MachineInfo
MachineInfo::~MachineInfo() {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__;
    instMachineInfo = 0;
    delete ui;
}

// 11. 0x001a10b4 receiveLocal
void MachineInfo::receiveLocal(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterLocalName(data.trimmed().toStdString());
    initWidget();
}

// 12. 0x001a133c receiveData
void MachineInfo::receiveData(QString data) {
    qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << data;
    getConfigFile()->configFile()->setPrinterName(data.trimmed().toStdString());
    MainWindow::instMainWindow->setPrinterName();
    initWidget();
}

// 13. 0x001a15a8 on_btnLogs_clicked (1,130 B)
// COPY-ADDR: FIRMWAREEXE 0x001a15a8
// COPY-SYM: _ZN11MachineInfo18on_btnLogs_clickedEv
void MachineInfo::on_btnLogs_clicked() {
    if (!MainWindow::instMainWindow->m_bUsbExist) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, tr("Please insert USB Disk !"), tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadCopyLogfiles, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}

// 14. 0x001a1a14 pingCheckNetwork (1,112 B)
// COPY-ADDR: FIRMWAREEXE 0x001a1a14
// COPY-SYM: _ZN11MachineInfo16pingCheckNetworkESs
bool MachineInfo::pingCheckNetwork(std::string cmd) {
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "popen file error";
        return false;
    }
    char buff[2048];
    memset(buff, 0, sizeof(buff));
    fread(buff, 1, sizeof(buff), fp);
    pclose(fp);
    qDebug() << "buff:" << QString(buff);
    QRegExp rx("(\\d+)(% packet loss)");
    if (rx.indexIn(buff, 0) < 0) {
        qWarning() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "reg error ";
        return false;
    }
    int loss = rx.cap(1).toInt(0, 10);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "loss value: " << loss;
    return loss <= 80;
}

void *pthreadUploadLogfiles(void *arg) {
    MachineInfo *self = static_cast<MachineInfo *>(arg);
    self->pingCheckNetwork("ping -c 5 8.8.8.8");
    QString dmesgCmd = "dmesg > /data/logFiles/dmesg.copyLog.log";
    system(dmesgCmd.toStdString().c_str());
    sync();
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString model = "Adventurer5MPro";
    QString zipFile = "/data/" + model + "-" + sn + "-log.zip";
    self->deleteLogFile(zipFile);
    QString zipCmd = "zip -r -P'FFP0286&*%root' /data/" + model + "-" + sn + "-log.zip /data/logFiles/*";
    int ret = system(zipCmd.toStdString().c_str());
    sync();
    sleep(1);
    if (MainWindow::instMainWindow->m_appClient != 0 && ((unsigned)MainWindow::instMainWindow->m_appClient->logFileUpload(zipFile) > (unsigned)(ret == -1))) {
        self->sig_uploadSuccessful();
    } else {
        self->sig_uploadFailed();
    }
    self->deleteLogFile(zipFile);
    return 0;
}


void *pthreadCopyLogfiles(void *arg) {
    MachineInfo *info = (MachineInfo *)arg;
    QString logCount = info->getMediaLogCount();
    info->pingCheckNetwork("ping -c 5 8.8.8.8");
    QString cmdDmesg("dmesg > /data/logFiles/dmesg.copyLog.log");
    system(cmdDmesg.toStdString().c_str());
    sync();
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineType = "Adventurer5MPro";
    QString cmdZip = "zip -r -P'FFP0286&*%root' /media/" + machineType + "-" + sn + "-log-" + logCount + ".zip /data/logFiles/*";
    int ret = system(cmdZip.toStdString().c_str());
    sync();
    sleep(1);
    if (ret != -1) {
        info->sig_copySuccessful();
    } else {
        info->sig_copyFailed();
    }
    return NULL;
}


// 0x001a2778 Ui_MachineInfo::retranslateUi & 0x001a2f70 Ui_MachineInfo::setupUi
void Ui_MachineInfo::retranslateUi(QDialog *MachineInfo) {
    MachineInfo->setWindowTitle(QApplication::translate("MachineInfo", "Dialog", 0, QApplication::UnicodeUTF8));
    btnSound->setText(QApplication::translate("MachineInfo", "Sound", 0, QApplication::UnicodeUTF8));
    btnSoundSwitch->setText(QString());
    btnFilament->setText(QApplication::translate("MachineInfo", "Filament detect", 0, QApplication::UnicodeUTF8));
    btnFilamentSwitch->setText(QString());
    btnPower->setText(QApplication::translate("MachineInfo", "Auto shut down", 0, QApplication::UnicodeUTF8));
    btnPowerSwitch->setText(QString());
    btnLanguage->setText(QApplication::translate("MachineInfo", "Language", 0, QApplication::UnicodeUTF8));
    btnLanguageIcon->setText(QString());
    btnLanguage2->setText(QApplication::translate("MachineInfo", "English", 0, QApplication::UnicodeUTF8));
    btnLcd->setText(QApplication::translate("MachineInfo", "LCD Protect", 0, QApplication::UnicodeUTF8));
    btnLcdSwitch->setText(QString());
    btnAdmReset->setText(QApplication::translate("MachineInfo", "Factory reset", 0, QApplication::UnicodeUTF8));
    btnAdmResetIcon->setText(QString());
    btnName->setText(QApplication::translate("MachineInfo", "Name", 0, QApplication::UnicodeUTF8));
    btnNameIcon->setText(QString());
    btnName2->setText(QApplication::translate("MachineInfo", "Adventurer5M", 0, QApplication::UnicodeUTF8));
    btnUpdate->setText(QApplication::translate("MachineInfo", "Firmware update", 0, QApplication::UnicodeUTF8));
    btnUpdateIcon->setText(QString());
    btnUpdate2->setText(QApplication::translate("MachineInfo", "V2.1.0", 0, QApplication::UnicodeUTF8));
    btnAccount->setText(QApplication::translate("MachineInfo", "My account", 0, QApplication::UnicodeUTF8));
    btnAccountIcon->setText(QString());
    btnLocal->setText(QApplication::translate("MachineInfo", "Printer position", 0, QApplication::UnicodeUTF8));
    btnLocalIcon->setText(QString());
    btnLocal2->setText(QApplication::translate("MachineInfo", "A-1-1", 0, QApplication::UnicodeUTF8));
    btnExtruderType->setText(QApplication::translate("MachineInfo", "Nozzle model", 0, QApplication::UnicodeUTF8));
    btnExtruderTypeIcon->setText(QString());
    btnExtruderType2->setText(QApplication::translate("MachineInfo", "0.4mm", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("MachineInfo", "Machine Info", 0, QApplication::UnicodeUTF8));
    title_2->setText(QApplication::translate("MachineInfo", "Hotspot", 0, QApplication::UnicodeUTF8));
    left->setText(QString());
    right->setText(QString());
    labelPage->setText(QApplication::translate("MachineInfo", "1 / 2", 0, QApplication::UnicodeUTF8));
    btnReset->setText(QApplication::translate("MachineInfo", "Factory reset", 0, QApplication::UnicodeUTF8));
    btnResetIcon->setText(QString());
    btnSale->setText(QApplication::translate("MachineInfo", "After-sales support", 0, QApplication::UnicodeUTF8));
    btnSaletIcon->setText(QString());
    btnMaintain->setText(QApplication::translate("MachineInfo", "Maintenance guide", 0, QApplication::UnicodeUTF8));
    btnMaintainIcon->setText(QString());
    btnLicense->setText(QApplication::translate("MachineInfo", "License", 0, QApplication::UnicodeUTF8));
    btnLicenseIcon->setText(QString());
    btnLogs->setText(QApplication::translate("MachineInfo", "Copy logs", 0, QApplication::UnicodeUTF8));
    btnLogsIcon->setText(QString());
    btnWeight->setText(QApplication::translate("MachineInfo", "Level sensor", 0, QApplication::UnicodeUTF8));
    btnWeightIcon->setText(QString());
    btnUpload->setText(QApplication::translate("MachineInfo", "Upload logs", 0, QApplication::UnicodeUTF8));
    btnUploadIcon->setText(QString());
}

// COPY-ADDR: FIRMWAREEXE 0x001a2f70
// COPY-SYM: _ZN14Ui_MachineInfo7setupUiEP7QDialog
void Ui_MachineInfo::setupUi(QDialog *MachineInfo) {
    if (MachineInfo->objectName().isEmpty())
        MachineInfo->setObjectName(QString::fromUtf8("MachineInfo"));
    MachineInfo->resize(720, 430);
    MachineInfo->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E"));
    widgetTwo = new QWidget(MachineInfo);
    widgetTwo->setObjectName(QString::fromUtf8("widgetTwo"));
    widgetTwo->setGeometry(QRect(0, 0, 791, 424));
    widgetTwo->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E"));
    page2 = new QWidget(widgetTwo);
    page2->setObjectName(QString::fromUtf8("page2"));
    page2->setGeometry(QRect(370, 65, 330, 360));
    page2->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    soundWidget = new QWidget(page2);
    soundWidget->setObjectName(QString::fromUtf8("soundWidget"));
    soundWidget->setGeometry(QRect(10, 10, 320, 68));
    soundWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnSound = new QPushButton(soundWidget);
    btnSound->setObjectName(QString::fromUtf8("btnSound"));
    btnSound->setGeometry(QRect(2, 0, 310, 66));
    btnSound->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnSoundSwitch = new QToolButton(soundWidget);
    btnSoundSwitch->setObjectName(QString::fromUtf8("btnSoundSwitch"));
    btnSoundSwitch->setGeometry(QRect(230, 7, 100, 50));
    btnSoundSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    btnSoundSwitch->setIcon(icon);
    btnSoundSwitch->setIconSize(QSize(100, 50));
    filamentWidget = new QWidget(page2);
    filamentWidget->setObjectName(QString::fromUtf8("filamentWidget"));
    filamentWidget->setGeometry(QRect(10, 80, 320, 68));
    filamentWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnFilament = new QPushButton(filamentWidget);
    btnFilament->setObjectName(QString::fromUtf8("btnFilament"));
    btnFilament->setGeometry(QRect(2, 0, 310, 66));
    btnFilament->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnFilamentSwitch = new QToolButton(filamentWidget);
    btnFilamentSwitch->setObjectName(QString::fromUtf8("btnFilamentSwitch"));
    btnFilamentSwitch->setGeometry(QRect(230, 7, 100, 50));
    btnFilamentSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    btnFilamentSwitch->setIcon(icon);
    btnFilamentSwitch->setIconSize(QSize(100, 50));
    powerWidget = new QWidget(page2);
    powerWidget->setObjectName(QString::fromUtf8("powerWidget"));
    powerWidget->setGeometry(QRect(10, 220, 320, 68));
    powerWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnPower = new QPushButton(powerWidget);
    btnPower->setObjectName(QString::fromUtf8("btnPower"));
    btnPower->setGeometry(QRect(2, 0, 310, 66));
    btnPower->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnPowerSwitch = new QToolButton(powerWidget);
    btnPowerSwitch->setObjectName(QString::fromUtf8("btnPowerSwitch"));
    btnPowerSwitch->setGeometry(QRect(231, 7, 100, 50));
    btnPowerSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    btnPowerSwitch->setIcon(icon);
    btnPowerSwitch->setIconSize(QSize(100, 50));
    languageWidget = new QWidget(page2);
    languageWidget->setObjectName(QString::fromUtf8("languageWidget"));
    languageWidget->setGeometry(QRect(10, 290, 320, 68));
    languageWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLanguage = new QPushButton(languageWidget);
    btnLanguage->setObjectName(QString::fromUtf8("btnLanguage"));
    btnLanguage->setGeometry(QRect(2, 0, 310, 66));
    btnLanguage->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLanguageIcon = new QPushButton(languageWidget);
    btnLanguageIcon->setObjectName(QString::fromUtf8("btnLanguageIcon"));
    btnLanguageIcon->setGeometry(QRect(300, 27, 9, 16));
    btnLanguageIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnLanguage2 = new QPushButton(languageWidget);
    btnLanguage2->setObjectName(QString::fromUtf8("btnLanguage2"));
    btnLanguage2->setGeometry(QRect(148, 1, 141, 66));
    btnLanguage2->setLayoutDirection(Qt::RightToLeft);
    btnLanguage2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnLanguage2->setIconSize(QSize(30, 30));
    lcdWidget = new QWidget(page2);
    lcdWidget->setObjectName(QString::fromUtf8("lcdWidget"));
    lcdWidget->setGeometry(QRect(10, 150, 320, 68));
    lcdWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLcd = new QPushButton(lcdWidget);
    btnLcd->setObjectName(QString::fromUtf8("btnLcd"));
    btnLcd->setGeometry(QRect(2, 0, 310, 66));
    btnLcd->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLcdSwitch = new QToolButton(lcdWidget);
    btnLcdSwitch->setObjectName(QString::fromUtf8("btnLcdSwitch"));
    btnLcdSwitch->setGeometry(QRect(231, 7, 100, 50));
    btnLcdSwitch->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    btnLcdSwitch->setIcon(icon);
    btnLcdSwitch->setIconSize(QSize(100, 50));
    AdmResetWidget = new QWidget(page2);
    AdmResetWidget->setObjectName(QString::fromUtf8("AdmResetWidget"));
    AdmResetWidget->setGeometry(QRect(10, 220, 320, 68));
    AdmResetWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnAdmReset = new QPushButton(AdmResetWidget);
    btnAdmReset->setObjectName(QString::fromUtf8("btnAdmReset"));
    btnAdmReset->setGeometry(QRect(2, 0, 310, 66));
    btnAdmReset->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnAdmResetIcon = new QPushButton(AdmResetWidget);
    btnAdmResetIcon->setObjectName(QString::fromUtf8("btnAdmResetIcon"));
    btnAdmResetIcon->setGeometry(QRect(300, 25, 9, 16));
    btnAdmResetIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    page1 = new QWidget(widgetTwo);
    page1->setObjectName(QString::fromUtf8("page1"));
    page1->setGeometry(QRect(20, 65, 330, 360));
    page1->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:0px;"));
    nameWidget = new QWidget(page1);
    nameWidget->setObjectName(QString::fromUtf8("nameWidget"));
    nameWidget->setGeometry(QRect(10, 10, 320, 68));
    nameWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnName = new QPushButton(nameWidget);
    btnName->setObjectName(QString::fromUtf8("btnName"));
    btnName->setGeometry(QRect(2, 0, 310, 66));
    btnName->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nbackground-color:#3E3E3E;\nborder-radius:5px;\n}\nQPushButton:focus{outline:none;}"));
    btnNameIcon = new QPushButton(nameWidget);
    btnNameIcon->setObjectName(QString::fromUtf8("btnNameIcon"));
    btnNameIcon->setGeometry(QRect(300, 26, 9, 16));
    btnNameIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnName2 = new QPushButton(nameWidget);
    btnName2->setObjectName(QString::fromUtf8("btnName2"));
    btnName2->setGeometry(QRect(147, 1, 141, 66));
    btnName2->setLayoutDirection(Qt::RightToLeft);
    btnName2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnName2->setIconSize(QSize(30, 30));
    updateWidget = new QWidget(page1);
    updateWidget->setObjectName(QString::fromUtf8("updateWidget"));
    updateWidget->setGeometry(QRect(10, 290, 320, 68));
    updateWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnUpdate = new QPushButton(updateWidget);
    btnUpdate->setObjectName(QString::fromUtf8("btnUpdate"));
    btnUpdate->setGeometry(QRect(0, 0, 245, 66));
    btnUpdate->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:17px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnUpdateIcon = new QPushButton(updateWidget);
    btnUpdateIcon->setObjectName(QString::fromUtf8("btnUpdateIcon"));
    btnUpdateIcon->setGeometry(QRect(310, 26, 9, 16));
    btnUpdateIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnUpdate2 = new QPushButton(updateWidget);
    btnUpdate2->setObjectName(QString::fromUtf8("btnUpdate2"));
    btnUpdate2->setGeometry(QRect(240, 1, 61, 66));
    btnUpdate2->setLayoutDirection(Qt::RightToLeft);
    btnUpdate2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnUpdate2->setIconSize(QSize(30, 30));
    btnUpdate2->raise();
    btnUpdateIcon->raise();
    btnUpdate->raise();
    accountWidget = new QWidget(page1);
    accountWidget->setObjectName(QString::fromUtf8("accountWidget"));
    accountWidget->setGeometry(QRect(10, 80, 320, 68));
    accountWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnAccount = new QPushButton(accountWidget);
    btnAccount->setObjectName(QString::fromUtf8("btnAccount"));
    btnAccount->setGeometry(QRect(2, 0, 310, 66));
    btnAccount->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnAccountIcon = new QPushButton(accountWidget);
    btnAccountIcon->setObjectName(QString::fromUtf8("btnAccountIcon"));
    btnAccountIcon->setGeometry(QRect(300, 28, 9, 16));
    btnAccountIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    localWidget = new QWidget(page1);
    localWidget->setObjectName(QString::fromUtf8("localWidget"));
    localWidget->setGeometry(QRect(10, 150, 320, 68));
    localWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLocal = new QPushButton(localWidget);
    btnLocal->setObjectName(QString::fromUtf8("btnLocal"));
    btnLocal->setGeometry(QRect(2, 0, 310, 66));
    btnLocal->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnLocalIcon = new QPushButton(localWidget);
    btnLocalIcon->setObjectName(QString::fromUtf8("btnLocalIcon"));
    btnLocalIcon->setGeometry(QRect(300, 26, 9, 16));
    btnLocalIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnLocal2 = new QPushButton(localWidget);
    btnLocal2->setObjectName(QString::fromUtf8("btnLocal2"));
    btnLocal2->setGeometry(QRect(218, 1, 71, 66));
    btnLocal2->setLayoutDirection(Qt::RightToLeft);
    btnLocal2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnLocal2->setIconSize(QSize(30, 30));
    extruderTypeWidget = new QWidget(page1);
    extruderTypeWidget->setObjectName(QString::fromUtf8("extruderTypeWidget"));
    extruderTypeWidget->setGeometry(QRect(10, 220, 320, 68));
    extruderTypeWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnExtruderType = new QPushButton(extruderTypeWidget);
    btnExtruderType->setObjectName(QString::fromUtf8("btnExtruderType"));
    btnExtruderType->setGeometry(QRect(2, 0, 310, 66));
    btnExtruderType->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\nborder-radius:5px;\nbackground-color:#3E3E3E;\n}\nQPushButton:focus{outline:none;}"));
    btnExtruderTypeIcon = new QPushButton(extruderTypeWidget);
    btnExtruderTypeIcon->setObjectName(QString::fromUtf8("btnExtruderTypeIcon"));
    btnExtruderTypeIcon->setGeometry(QRect(300, 26, 9, 16));
    btnExtruderTypeIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    btnExtruderType2 = new QPushButton(extruderTypeWidget);
    btnExtruderType2->setObjectName(QString::fromUtf8("btnExtruderType2"));
    btnExtruderType2->setGeometry(QRect(208, 1, 81, 66));
    btnExtruderType2->setLayoutDirection(Qt::RightToLeft);
    btnExtruderType2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-color:#3E3E3E;\nborder:0px;\ncolor:#8EA2AF;\nfont:18px;\ntext-align:right;\nborder-radius:5px;\n}\n"));
    btnExtruderType2->setIconSize(QSize(30, 30));
    updateWidget->raise();
    nameWidget->raise();
    accountWidget->raise();
    localWidget->raise();
    extruderTypeWidget->raise();
    back = new QPushButton(widgetTwo);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(10, 10, 692, 51));
    back->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:25px;\nborder:0px;\nborder-bottom:1px solid rgb(85, 87, 83);\nbackground-color:#3E3E3E;\ntext-align:left;\npadding-left:15px;\n}\nQPushButton:focus{outline:none;}"));
    back->setIconSize(QSize(68, 68));
    title_2 = new QLabel(widgetTwo);
    title_2->setObjectName(QString::fromUtf8("title_2"));
    title_2->setGeometry(QRect(360, 60, 1, 360));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(62, 62, 62, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    title_2->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    title_2->setFont(font);
    title_2->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/settings/line.png);"));
    left = new QToolButton(widgetTwo);
    left->setObjectName(QString::fromUtf8("left"));
    left->setGeometry(QRect(460, 0, 120, 60));
    left->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_d.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_e.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_e.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/settings/left_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/left_e.png);\n}"));
    left->setIconSize(QSize(60, 60));
    left->setToolButtonStyle(Qt::ToolButtonIconOnly);
    right = new QToolButton(widgetTwo);
    right->setObjectName(QString::fromUtf8("right"));
    right->setGeometry(QRect(600, 0, 120, 60));
    right->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_d.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_e.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_e.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/settings/right_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/settings/right_e.png);\n}"));
    right->setIconSize(QSize(60, 60));
    right->setToolButtonStyle(Qt::ToolButtonIconOnly);
    labelPage = new QToolButton(widgetTwo);
    labelPage->setObjectName(QString::fromUtf8("labelPage"));
    labelPage->setGeometry(QRect(551, 5, 71, 51));
    labelPage->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color: #3E3E3E;\nborder: 0px;\ncolor:#FFFFFF;\nfont:20px;\n}\n"));
    labelPage->setIconSize(QSize(60, 60));
    labelPage->setToolButtonStyle(Qt::ToolButtonTextOnly);
    page3 = new QWidget(widgetTwo);
    page3->setObjectName(QString::fromUtf8("page3"));
    page3->setGeometry(QRect(20, 65, 330, 360));
    page3->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:0px;"));
    resetWidget = new QWidget(page3);
    resetWidget->setObjectName(QString::fromUtf8("resetWidget"));
    resetWidget->setGeometry(QRect(10, 80, 320, 68));
    resetWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnReset = new QPushButton(resetWidget);
    btnReset->setObjectName(QString::fromUtf8("btnReset"));
    btnReset->setGeometry(QRect(2, 0, 310, 66));
    btnReset->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnResetIcon = new QPushButton(resetWidget);
    btnResetIcon->setObjectName(QString::fromUtf8("btnResetIcon"));
    btnResetIcon->setGeometry(QRect(300, 25, 9, 16));
    btnResetIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    saletWidget = new QWidget(page3);
    saletWidget->setObjectName(QString::fromUtf8("saletWidget"));
    saletWidget->setGeometry(QRect(10, 150, 320, 68));
    saletWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnSale = new QPushButton(saletWidget);
    btnSale->setObjectName(QString::fromUtf8("btnSale"));
    btnSale->setGeometry(QRect(2, 0, 310, 66));
    btnSale->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnSaletIcon = new QPushButton(saletWidget);
    btnSaletIcon->setObjectName(QString::fromUtf8("btnSaletIcon"));
    btnSaletIcon->setGeometry(QRect(300, 26, 9, 16));
    btnSaletIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    maintainWidget = new QWidget(page3);
    maintainWidget->setObjectName(QString::fromUtf8("maintainWidget"));
    maintainWidget->setGeometry(QRect(10, 220, 320, 68));
    maintainWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnMaintain = new QPushButton(maintainWidget);
    btnMaintain->setObjectName(QString::fromUtf8("btnMaintain"));
    btnMaintain->setGeometry(QRect(0, 0, 310, 66));
    btnMaintain->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnMaintainIcon = new QPushButton(maintainWidget);
    btnMaintainIcon->setObjectName(QString::fromUtf8("btnMaintainIcon"));
    btnMaintainIcon->setGeometry(QRect(300, 28, 9, 16));
    btnMaintainIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    licenseWidget = new QWidget(page3);
    licenseWidget->setObjectName(QString::fromUtf8("licenseWidget"));
    licenseWidget->setGeometry(QRect(10, 290, 320, 68));
    licenseWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLicense = new QPushButton(licenseWidget);
    btnLicense->setObjectName(QString::fromUtf8("btnLicense"));
    btnLicense->setGeometry(QRect(2, 0, 310, 66));
    btnLicense->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLicenseIcon = new QPushButton(licenseWidget);
    btnLicenseIcon->setObjectName(QString::fromUtf8("btnLicenseIcon"));
    btnLicenseIcon->setGeometry(QRect(300, 26, 9, 16));
    btnLicenseIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    logWidget = new QWidget(page3);
    logWidget->setObjectName(QString::fromUtf8("logWidget"));
    logWidget->setGeometry(QRect(10, 10, 320, 68));
    logWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnLogs = new QPushButton(logWidget);
    btnLogs->setObjectName(QString::fromUtf8("btnLogs"));
    btnLogs->setGeometry(QRect(2, 0, 310, 66));
    btnLogs->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnLogsIcon = new QPushButton(logWidget);
    btnLogsIcon->setObjectName(QString::fromUtf8("btnLogsIcon"));
    btnLogsIcon->setGeometry(QRect(300, 28, 9, 16));
    btnLogsIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    page4 = new QWidget(widgetTwo);
    page4->setObjectName(QString::fromUtf8("page4"));
    page4->setGeometry(QRect(370, 65, 330, 360));
    page4->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:0px;"));
    weightWidget = new QWidget(page4);
    weightWidget->setObjectName(QString::fromUtf8("weightWidget"));
    weightWidget->setGeometry(QRect(10, 80, 320, 68));
    weightWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnWeight = new QPushButton(weightWidget);
    btnWeight->setObjectName(QString::fromUtf8("btnWeight"));
    btnWeight->setGeometry(QRect(2, 0, 310, 66));
    btnWeight->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnWeightIcon = new QPushButton(weightWidget);
    btnWeightIcon->setObjectName(QString::fromUtf8("btnWeightIcon"));
    btnWeightIcon->setGeometry(QRect(300, 25, 9, 16));
    btnWeightIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    uploadWidget = new QWidget(page4);
    uploadWidget->setObjectName(QString::fromUtf8("uploadWidget"));
    uploadWidget->setGeometry(QRect(10, 10, 320, 68));
    uploadWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;"));
    btnUpload = new QPushButton(uploadWidget);
    btnUpload->setObjectName(QString::fromUtf8("btnUpload"));
    btnUpload->setGeometry(QRect(2, 0, 310, 66));
    btnUpload->setStyleSheet(QString::fromUtf8("QPushButton{\ntext-align:left;\nfont:18px;\ncolor:#FFFFFF;\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    btnUploadIcon = new QPushButton(uploadWidget);
    btnUploadIcon->setObjectName(QString::fromUtf8("btnUploadIcon"));
    btnUploadIcon->setGeometry(QRect(300, 28, 9, 16));
    btnUploadIcon->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-image: url(:/res/icon/info/more.png);"));
    back->raise();
    title_2->raise();
    left->raise();
    right->raise();
    labelPage->raise();
    page4->raise();
    page2->raise();
    page1->raise();
    page3->raise();
    retranslateUi(MachineInfo);
    QMetaObject::connectSlotsByName(MachineInfo);
}
