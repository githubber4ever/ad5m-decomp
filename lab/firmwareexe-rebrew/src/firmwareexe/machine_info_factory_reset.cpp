#include <cstdlib>
#include <cstdint>
#include <string>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

enum Icon_Type {
    ICON_WARN = 1,
    ICON_OK = 2
};

class ConfirmDialog : public QDialog {
    uint8_t storage[0x18 - sizeof(QDialog)];

public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type, QString, QString, QWidget *);
    void setLabelText(Icon_Type, QString);
};

class SelectDialog : public QDialog {
    uint8_t storage[0x18 - sizeof(QDialog)];

public:
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type, QString, QString, QString, QWidget *);
};

class WaitMovieDialog : public QDialog {
    uint8_t storage[0x28 - sizeof(QDialog)];

public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString, QWidget *);
};

class Print {
public:
    static Print *instPrint;
};

class SerialObject {
public:
    void setRightFilamentDetect(bool);
};

class Config {
public:
    bool getFlashCloudStatus();
    std::string getPrinterSerialNumber();
    void setPolarCloudAccount(const std::string &);
    void setPolarCloudPINCode(const std::string &);
    void setPolarCloudSerialNo(const std::string &);
    void setPolarCloudStatus(bool);
    void setBuzzerStatus(bool);
    void setFlashCloudStatus(bool);
    void setFlashCloudRegCode(const std::string &);
    void setFlashCloudAccount(const std::string &);
    void setRightFilamentDetect(bool);
    void setCameraStatus(bool);
    void setCameraVideoStatus(bool);
    void setWifiHotspotStatus(bool);
    void setWifiStationStatus(bool);
    void setEthernetStatus(bool);
    void setGuideStatus(bool);
    void setPowerStatus(bool);
    void setLanModeStatus(bool);
    void setLcdProtect(bool);
    void setNetworkManualStatus(bool);
    void setNetworkDns(const std::string &);
    void setNetworkGateway(const std::string &);
    void setNetworkIp(const std::string &);
    void setNetworkNetmask(const std::string &);
    void setPrinterName(const std::string &);
    void setPrinterLocalName(const std::string &);
    void setPrinterLanguage(const std::string &);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &);
    static int mkdir(const std::string &);
};
}

namespace WIFINAMESPACE {
class Wifi {
public:
    bool wifiApConfig(std::string, std::string);
};
}

class AppClient {
public:
    bool getAppConnection();
};

class PolarClient {
public:
    uint8_t storage[0x24];
    bool registered;
    bool unregisterPending;
    void unregisterPrinter();
};

class FlashClient {
public:
    void clouldStop();
};

class MainWindow : public QMainWindow {
    uint8_t storage[0x144 - sizeof(QMainWindow)];

public:
    AppClient *appClient;
    uint8_t pad148[0x1b0 - 0x148];
    WIFINAMESPACE::Wifi *wifi;
    uint8_t pad1b4[0x2d8 - 0x1b4];
    PolarClient *polar;
    uint8_t pad2dc[4];
    FlashClient *flash;
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    void mainAppCloseFromQrencode();
    void closeCamera();
};

class MachineInfo : public QDialog {
    void *ui;
    SerialObject *m_serial;

public:
    static const QMetaObject staticMetaObject;
    static QTranslator *translator;
    void translationLabel();
    void on_btnReset_clicked();
};

static inline __attribute__((always_inline)) void createCameraDirectory(const char *path)
{
    bool exists;
    {
        const QString directory(path);
        const std::string encodedPath = [&directory] {
            const QByteArray encoded = directory.toAscii();
            return std::string(encoded.constData(), encoded.size());
        }();
        exists = ffsdk::FileManager::exists(encodedPath);
    }
    if (!exists) {
        ffsdk::FileManager::mkdir(QString(path).toStdString());
        sync();
    }
}

void MachineInfo::on_btnReset_clicked()
{
    if (Print::instPrint) {
        const QString message = staticMetaObject.tr("Printing now.\nPlease try again later.", 0);
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, message);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN, QString(message), ConfirmDialog::staticMetaObject.tr("Ok", 0), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (SelectDialog::instSelectDialog) {
        return;
    }

    const QString message = staticMetaObject.tr(
        "Factory Reset\n\nThis operation will clear all data and\nrestore all settings. Continue or not?", 0);
    SelectDialog::instSelectDialog = new SelectDialog(
        ICON_WARN, QString(message), staticMetaObject.tr("Yes", 0), staticMetaObject.tr("No", 0), 0);
    const int result = SelectDialog::instSelectDialog->exec();
    QCoreApplication::processEvents();
    if (result != QDialog::Accepted) {
        return;
    }

    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(staticMetaObject.tr("Please wait...", 0), 0);
        WaitMovieDialog::instWaitMovieDialog->show();
        repaint();
        QCoreApplication::processEvents();
    }

    if (MainWindow::instMainWindow->getNetworkConnectStatus()) {
        MainWindow *window = MainWindow::instMainWindow;
        if (window->polar->registered) {
            window->polar->unregisterPrinter();
            for (int remaining = 10; remaining != 0; --remaining) {
                sleep(1);
                window = MainWindow::instMainWindow;
                if (!window->polar->unregisterPending) {
                    getConfigFile()->configFile()->setPolarCloudAccount("");
                    getConfigFile()->configFile()->setPolarCloudPINCode("");
                    getConfigFile()->configFile()->setPolarCloudSerialNo("");
                    window = MainWindow::instMainWindow;
                    break;
                }
            }
        }
        if (window->appClient->getAppConnection()) {
            MainWindow::instMainWindow->mainAppCloseFromQrencode();
        }
    }

    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        MainWindow::instMainWindow->flash->clouldStop();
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
    const QString removeCameraFiles = QString("rm -rf " + QString("/data/camera")).append("/*");
    {
        const std::string command = [&removeCameraFiles] {
            const QByteArray encoded = removeCameraFiles.toAscii();
            return std::string(encoded.constData(), encoded.size());
        }();
        std::system(command.c_str());
    }
    createCameraDirectory("/data/camera");
    createCameraDirectory("/data/camera/jpeg");
    createCameraDirectory("/data/camera/jpeg-video");
    createCameraDirectory("/data/camera/video");

    getConfigFile()->configFile()->setPolarCloudStatus(false);
    const std::string serialNumber = getConfigFile()->configFile()->getPrinterSerialNumber();
    getConfigFile()->configFile()->setPrinterName(serialNumber);
    MainWindow::instMainWindow->wifi->wifiApConfig("Adventurer5M Pro", "12345678");
    getConfigFile()->configFile()->setPrinterLocalName("Group A");
    std::system("create-rsa.sh /opt/");
    std::system("echo \"ctrl_interface=DIR=/var/run/wpa_supplicant\" > /etc/wpa_supplicant.conf");
    usleep(100);
    std::system("echo \"update_config=1\" >> /etc/wpa_supplicant.conf");
    sync();

    getConfigFile()->configFile()->setPrinterLanguage("english");
    const QString languageFile = ":/res/language/firmware_" + QString("english") + ".qm";
    if (translator->load(languageFile)) {
        QCoreApplication::installTranslator(translator);
        translationLabel();
    }
    sleep(1);
    WaitMovieDialog::instWaitMovieDialog->close();

    if (!ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_OK, staticMetaObject.tr("The equipment has been restored\nto factory settings.", 0),
            ConfirmDialog::staticMetaObject.tr("Ok", 0), 0);
        ConfirmDialog::instConfirmDialog->show();
    }
}
