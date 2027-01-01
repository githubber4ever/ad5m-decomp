// Draft for 0x0015d39c (_ZN11PolarConfig11polarSwitchEv)
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_pcs() { return __func__; }
static const QString ICON_PATH = ":/res/icon/";

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class Config {
public:
    bool getFlashCloudStatus();
    void setFlashCloudStatus(bool status);
    void setPolarCloudStatus(bool status);
    void setPolarCloudAccount(const std::string &account);
    void setPolarCloudPINCode(const std::string &pin);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString text, QWidget *parent = 0);
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type type, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString msg);
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class PolarClient : public QObject {
public:
    void polarCloudStart();
    void mustStopConnect();
    void polarCloudStop();
};

class FlashClient : public QObject {
public:
    void clouldStop();
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    int getNetworkType();
    uint8_t pad[0x2d8 - sizeof(QWidget)];
    PolarClient *m_polarClient;
    uint32_t pad_2dc;
    FlashClient *m_flashClient;
};

namespace Ui {
class PolarConfig {
public:
    void *pad[3];
    QToolButton *polarSelectShowBtn; // +0x0c
};
} // namespace Ui

class PolarConfig : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    void polarSwitch();

private:
    Ui::PolarConfig *ui;    // +0x14
    int m_polarCloudStatus; // +0x18
    int m_inputType;        // +0x1c
    QString m_account;      // +0x20
    QString m_pinCode;      // +0x24
};

void PolarConfig::polarSwitch()
{
    qCritical() << "../source/UI/polarConfig.cpp" << __func__;

    switch (m_polarCloudStatus) {
    case 0:
        m_polarCloudStatus = 1;
        break;
    case 1:
        if (MainWindow::instMainWindow->getNetworkConnectStatus() &&
            MainWindow::instMainWindow->getNetworkType() != 3) {
            m_polarCloudStatus = 0;
        } else {
            if (ConfirmDialog::instConfirmDialog) {
                ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Please connect to\nthe network"));
            } else {
                ConfirmDialog::instConfirmDialog = new ConfirmDialog{
                    Icon_Type_1, tr("Please connect to\nthe network"), ConfirmDialog::tr("Ok"), nullptr};
            }
            ConfirmDialog::instConfirmDialog->show();
            return;
        }
        break;
    default:
        break;
    }

    switch (m_polarCloudStatus) {
    case 0:
        if (getConfigFile()->configFile()->getFlashCloudStatus())
            MainWindow::instMainWindow->m_flashClient->clouldStop();
        getConfigFile()->configFile()->setFlashCloudStatus(false);
        getConfigFile()->configFile()->setPolarCloudAccount(m_account.toStdString());
        getConfigFile()->configFile()->setPolarCloudPINCode(m_pinCode.toStdString());
        getConfigFile()->configFile()->setPolarCloudStatus(true);
        MainWindow::instMainWindow->m_polarClient->polarCloudStart();
        ui->polarSelectShowBtn->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        break;
    case 1:
        MainWindow::instMainWindow->m_polarClient->mustStopConnect();
        MainWindow::instMainWindow->m_polarClient->polarCloudStop();
        getConfigFile()->configFile()->setPolarCloudStatus(false);
        ui->polarSelectShowBtn->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        if (!WaitMovieDialog::instWaitMovieDialog) {
            WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog{tr("Please wait..."), nullptr};
            WaitMovieDialog::instWaitMovieDialog->show();
        }
        QTimer::singleShot(5000, this, SLOT(slot_disconnectDialog()));
        break;
    default:
        break;
    }
}
