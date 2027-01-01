// Draft for 0x00045948 _ZN10MainWindow21findTheLatestFirmwareEv
#include <QtCore/QCoreApplication>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

#include <cstdint>
#include <string>
#include <time.h>
#include <vector>

enum Icon_Type {
    ICON_0 = 0,
    ICON_1 = 1
};

namespace ffupserver {
enum PackageType { PKG_KERNEL = 0, PKG_CONTROL = 1, PKG_LIBRARY = 2, PKG_SOFTWARE = 3 };
struct PackageInfo {
    PackageType type;
    int forceUpdate;
    time_t buildTime;
    std::string ver;
    std::string md5;
    std::string url;
    std::string changelistZhCN;
    std::string changelistEn;
};
struct PackageUpdateInfo {
    int code;
    std::string msg;
    std::string sessionId;
    std::vector<PackageInfo> pkgs;
};
} // namespace ffupserver

class Config {
public:
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class ConfirmDialog : public QDialog {
    uint8_t pad[0x18 - sizeof(QDialog)];
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class Print : public QWidget {
public:
    static Print *instPrint;
};

class UpdateFirmwareDialog : public QDialog {
    uint8_t pad[0x2c - sizeof(QDialog)];
public:
    static UpdateFirmwareDialog *instUpdateFirmwareDialog;
    UpdateFirmwareDialog(QString title, QString msg, QString yesText, QString noText, QWidget *parent = 0);
    void setDescription(QString desc);
    void setForeUpgrade(bool force);
};

class UpdateMainDialog : public QDialog {
    uint8_t pad[0x30 - sizeof(QDialog)];
public:
    static UpdateMainDialog *instUpdateMainDialog;
    UpdateMainDialog(bool b1, bool b2, QWidget *parent = 0);
};

class UpdateManager {
public:
    void getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
    QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isZh);
};

class MainWindow : public QMainWindow {
    uint8_t pad[0x2e4 - sizeof(QMainWindow)];
public:
    static const QMetaObject staticMetaObject;
    static MainWindow *instMainWindow;
    UpdateManager *m_updateManager;

    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void findTheLatestFirmware();
};

void MainWindow::findTheLatestFirmware()
{
    if (Print::instPrint != 0) {
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(
                ICON_1,
                tr("A new version is found.\nYou can update after the print is complete"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_1,
                tr("A new version is found.\nYou can update after the print is complete"),
                ConfirmDialog::staticMetaObject.tr("Ok", 0),
                0);
            ConfirmDialog::instConfirmDialog->show();
        }
        return;
    }
    if (UpdateFirmwareDialog::instUpdateFirmwareDialog != 0) {
        return;
    }

    ffupserver::PackageUpdateInfo info;
    info.code = 0;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);

    QString desc = "";
    bool forceUpgrade = false;
    if (info.pkgs.size() == 0) {
        desc = tr("No update record found!");
    } else {
        const bool isZh = (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn");
        desc = MainWindow::instMainWindow->m_updateManager->buildUpdateDescription(info, isZh);
        for (size_t i = 0; i < info.pkgs.size(); ++i) {
            if (info.pkgs[i].forceUpdate == 1) {
                forceUpgrade = true;
            }
        }
    }

    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }

    UpdateFirmwareDialog::instUpdateFirmwareDialog = new UpdateFirmwareDialog(
        tr("Confirm"),
        tr("There is a new firmware version.\nUpdate it ?"),
        tr("Yes"),
        tr("No"),
        0);
    UpdateFirmwareDialog::instUpdateFirmwareDialog->setDescription(desc);
    UpdateFirmwareDialog::instUpdateFirmwareDialog->setForeUpgrade(forceUpgrade);
    const int res = UpdateFirmwareDialog::instUpdateFirmwareDialog->exec();
    QCoreApplication::processEvents();
    if (res == QDialog::Accepted) {
        if (UpdateMainDialog::instUpdateMainDialog == 0) {
            UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(true, forceUpgrade, 0);
            UpdateMainDialog::instUpdateMainDialog->show();
        }
    }
}
