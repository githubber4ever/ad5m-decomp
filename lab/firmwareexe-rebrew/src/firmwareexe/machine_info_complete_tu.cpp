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

static const char *__attribute__((used)) s_rodata_anchor_mi_complete() { return __func__; }

extern QString resPath;
extern void *pthreadCopyLogfiles(void *);
extern void *pthreadUploadLogs(void *);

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
    QWidget *title_2;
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
    void setupUi(QDialog *w);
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

MachineInfo *MachineInfo::instMachineInfo = 0;

// Stock VA order:
// 0. 0x0019b590 initWidget (2,528 B)
void MachineInfo::initWidget()
{
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        ui->btnSoundSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
    } else {
        ui->btnSoundSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getLcdProtect()) {
        ui->btnLcdSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
    } else {
        ui->btnLcdSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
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



// 3b. 0x0019db8c on_btnReset_clicked (3,500 B)
void MachineInfo::on_btnReset_clicked()
{
    if (Print::instPrint) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, msg, tr("Ok"), nullptr);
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
    SelectDialog::instSelectDialog = nullptr;
    QCoreApplication::processEvents();
    if (res != QDialog::Accepted) {
        return;
    }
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
    if (!ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_OK, tr("The equipment has been restored\nto factory settings."), tr("Ok"), nullptr);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
}


// 4. 0x0019e93c on_btnFilament_clicked
void MachineInfo::on_btnFilament_clicked() {
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/off.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(false);
        m_serial->setRightFilamentDetect(false);
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(resPath + "settings/network/on.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(true);
        m_serial->setRightFilamentDetect(true);
    }
}

// 5. 0x0019edcc on_btnSale_clicked
void MachineInfo::on_btnSale_clicked() {
    if (ConfirmDialog::instConfirmDialog != 0) {
        return;
    }
    QString msg = tr("FlashForge after-sales Email:\nsupport@flashforge.com");
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_NONE, QString(msg), ConfirmDialog::tr("Ok"), 0);
    ConfirmDialog::instConfirmDialog->show();
}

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
void MachineInfo::on_btnUpload_clicked() {
    if (MainWindow::instMainWindow->getMainNetworkIp().trimmed().isEmpty()) {
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tr("Please connect to\nthe network"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, tr("Please connect to\nthe network"), tr("Ok"), NULL);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Uploading logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Uploading logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 256 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadUploadLogs, this);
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
void MachineInfo::chooseLanguage(Language_Type type) {
    QString lang;
    switch (type) {
    case LANG_ENGLISH: lang = "english"; break;
    case LANG_CHINESE: lang = "chinese-cn"; break;
    case LANG_GERMAN: lang = "german"; break;
    case LANG_KOREAN: lang = "korean"; break;
    case LANG_JAPANESE: lang = "japanese"; break;
    case LANG_FRENCH: lang = "french"; break;
    case LANG_SPANISH: lang = "spanish"; break;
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

static void __attribute__((used)) ctx_setPrinterName(QString s) {
    getConfigFile()->configFile()->setPrinterName(s.toStdString());
}
