#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QString>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
    static bool mkdir(const std::string &path);
};
} // namespace ffsdk

enum Icon_Type {
    IconWarn = 1,
    IconInfo = 2
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type type, QString text, QString okText, QWidget *parent);
    void setLabelText(Icon_Type type, QString text);
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type type, QString text, QString yesText, QString noText, QWidget *parent);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString text, QWidget *parent);
};

class Config {
public:
    bool getFlashCloudStatus();
    std::string getPrinterSerialNumber();
    void setBuzzerStatus(bool v);
    void setFlashCloudStatus(bool v);
    void setFlashCloudRegCode(const std::string &v);
    void setFlashCloudAccount(const std::string &v);
    void setRightFilamentDetect(bool v);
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
    void setPrinterName(const std::string &v);
    void setPrinterLocalName(const std::string &v);
    void setPrinterLanguage(const std::string &v);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class SerialObject {
public:
    void setRightFilamentDetect(bool v);
};

class PolarClient {
public:
    uint8_t pad00[0x24];
    bool m_flag24; // +0x24
    bool m_flag25; // +0x25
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
} // namespace WIFINAMESPACE

class MainWindow {
public:
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    void mainAppCloseFromQrencode();
    void closeCamera();

    uint8_t pad00[0x144];
    AppClient *m_appClient; // +0x144
    uint8_t pad148[0x1b0 - 0x148];
    WIFINAMESPACE::Wifi *m_wifi; // +0x1b0
    uint8_t pad1b4[0x2d8 - 0x1b4];
    PolarClient *m_polarClient; // +0x2d8
    uint8_t pad2dc[0x2e0 - 0x2dc];
    FlashClient *m_flashClient; // +0x2e0
};

class MachineInfo : public QDialog {
    Q_OBJECT

public:
    static QTranslator *translator;
    void on_btnReset_clicked();
    void translationLabel();

    uint8_t pad14[0x18 - sizeof(QDialog)];
    SerialObject *m_serial; // +0x18
};

static_assert(__builtin_offsetof(MachineInfo, m_serial) == 0x18, "m_serial offset");
static_assert(__builtin_offsetof(PolarClient, m_flag24) == 0x24, "m_flag24 offset");
static_assert(__builtin_offsetof(PolarClient, m_flag25) == 0x25, "m_flag25 offset");
static_assert(__builtin_offsetof(MainWindow, m_appClient) == 0x144, "m_appClient offset");
static_assert(__builtin_offsetof(MainWindow, m_wifi) == 0x1b0, "m_wifi offset");
static_assert(__builtin_offsetof(MainWindow, m_polarClient) == 0x2d8, "m_polarClient offset");
static_assert(__builtin_offsetof(MainWindow, m_flashClient) == 0x2e0, "m_flashClient offset");

// Draft for 0x0019db8c (_ZN11MachineInfo19on_btnReset_clickedEv)
void MachineInfo::on_btnReset_clicked()
{
    if (Print::instPrint) {
        QString msg = tr("Printing now.\nPlease try again later.");
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(IconWarn, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(IconWarn, msg, tr("Ok"), nullptr);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }
    if (SelectDialog::instSelectDialog) {
        return;
    }
    QString tip = tr("Factory Reset\n\nThis operation will clear all data and\nrestore all settings. Continue or not?");
    SelectDialog::instSelectDialog = new SelectDialog(IconWarn, tip, tr("Yes"), tr("No"), nullptr);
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
            IconInfo, tr("The equipment has been restored\nto factory settings."), tr("Ok"), nullptr);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
}
