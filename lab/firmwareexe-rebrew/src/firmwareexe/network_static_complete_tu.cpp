#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QEvent>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

class Config {
public:
    bool getNetworkManualStatus();
    void setNetworkManualStatus(bool status);
    std::string getNetworkIp();
    std::string getNetworkGateway();
    std::string getNetworkNetmask();
    std::string getNetworkDns();
    void setNetworkIp(const std::string &ip);
    void setNetworkGateway(const std::string &gateway);
    void setNetworkNetmask(const std::string &netmask);
    void setNetworkDns(const std::string &dns);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    int getNetworkType();
    void setMainNetworkIp(std::string ip);
    void checkWifiSuccess(QString name);
    void connectEthSuccess();
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    Keyboard(bool hidePasswd, QString initText, QString text, bool notEmpty, bool checkLength,
             int minLength, int maxLength, QString hint, QWidget *parent = 0);
private:
    uint8_t pad[0xc8 - sizeof(QDialog)];
};

class Ui_NetworkStatic {
public:
    QWidget *network_static_widget;
    QLabel *labelIp;
    QLabel *labelDns;
    QLabel *editIp;
    QLabel *editDns;
    QLabel *labelNetmask;
    QLabel *editGateway;
    QLabel *editNetmask;
    QLabel *labelGateway;
    QPushButton *help;
    QToolButton *switchStatic;
    QLabel *label;
    QPushButton *title;

    void setupUi(QDialog *NetworkStatic);

    void retranslateUi(QDialog *NetworkStatic) {
        NetworkStatic->setWindowTitle(QString());
        labelIp->setText(QApplication::translate("NetworkStatic", "IP Address:", 0, QApplication::UnicodeUTF8));
        labelDns->setText(QApplication::translate("NetworkStatic", "Dns server:", 0, QApplication::UnicodeUTF8));
        editIp->setText(QString());
        editDns->setText(QString());
        labelNetmask->setText(QApplication::translate("NetworkStatic", "Netmask:", 0, QApplication::UnicodeUTF8));
        editGateway->setText(QString());
        editNetmask->setText(QString());
        labelGateway->setText(QApplication::translate("NetworkStatic", "Gateway:", 0, QApplication::UnicodeUTF8));
        help->setText(QApplication::translate("NetworkStatic", "?", 0, QApplication::UnicodeUTF8));
        switchStatic->setText(QString());
        label->setText(QString());
        title->setText(QApplication::translate("NetworkStatic", "Configure IPV4", 0, QApplication::UnicodeUTF8));
    }
};

class NetworkStatic : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static NetworkStatic *instNetworkStatic;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit NetworkStatic(QWidget *parent = 0);
    virtual ~NetworkStatic();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual bool eventFilter(QObject *obj, QEvent *event);

    void setDisableInput();
    void setEnableInput();
    void setConnectStatus(bool status);
    void openStaticSetting();
    void closeWaitMovieDialog();
    void closeStaticSetting();
    void on_switchStatic_clicked();
    void doCloseStaticSetting();
    void receiveData(QString data);
    void doOpenStaticSetting();

private:
    Ui_NetworkStatic *ui; // +0x14
    bool m_isStatic;      // +0x18
    int m_editIndex;      // +0x1c
    bool m_manualStatus;  // +0x20
};

NetworkStatic *NetworkStatic::instNetworkStatic = 0;

void NetworkStatic::setDisableInput()
{
    m_isStatic = false;
    ui->editDns->setEnabled(false);
    ui->editGateway->setEnabled(false);
    ui->editIp->setEnabled(false);
    ui->editNetmask->setEnabled(false);
    ui->editDns->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editGateway->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editNetmask->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkIp()));
    ui->editGateway->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway()));
    ui->editNetmask->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask()));
    ui->editDns->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()));
}

void NetworkStatic::setEnableInput()
{
    m_isStatic = true;
    ui->editDns->setEnabled(true);
    ui->editGateway->setEnabled(true);
    ui->editIp->setEnabled(true);
    ui->editNetmask->setEnabled(true);
    ui->editDns->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editGateway->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editNetmask->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkIp()));
    ui->editGateway->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway()));
    ui->editNetmask->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask()));
    ui->editDns->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()));
}

void NetworkStatic::setConnectStatus(bool status)
{
    if (status) {
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        setDisableInput();
    } else {
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        setEnableInput();
    }
}

bool NetworkStatic::eventFilter(QObject *obj, QEvent *event)
{
    if (!m_isStatic) {
        return false;
    }
    QString title("");
    QString text("");
    if (obj == ui->editIp) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 6;
        text = ui->labelIp->text();
        title = ui->editIp->text();
    } else if (obj == ui->editGateway) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 7;
        text = ui->labelGateway->text();
        title = ui->editGateway->text();
    } else if (obj == ui->editNetmask) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 9;
        text = ui->labelNetmask->text();
        title = ui->editNetmask->text();
    } else if (obj == ui->editDns) {
        if (event->type() != QEvent::MouseButtonPress) {
            return false;
        }
        m_editIndex = 8;
        text = ui->labelDns->text();
        title = ui->editDns->text();
    } else {
        return true;
    }

    const int editIndex = m_editIndex;
    if (Keyboard::instKeyboard == nullptr) {
        Keyboard::instKeyboard = new Keyboard(false, title, text, editIndex != 8, false, 0, 30, "", nullptr);
        connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
        Keyboard::instKeyboard->setVisible(true);
    }
    return true;
}

void NetworkStatic::openStaticSetting()
{
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Please wait..."));
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Please wait..."), 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    QTimer::singleShot(100, this, "1doOpenStaticSetting()");
}

void NetworkStatic::closeWaitMovieDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

NetworkStatic::~NetworkStatic()
{
    qCritical() << "../source/UI/networkStatic.cpp" << "~NetworkStatic";
    if (instNetworkStatic) {
        instNetworkStatic = 0;
        delete ui;
    }
}

void NetworkStatic::closeStaticSetting()
{
    qDebug() << "../source/UI/networkStatic.cpp" << __FUNCTION__;
    ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    if (WaitMovieDialog::instWaitMovieDialog == nullptr) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(staticMetaObject.tr("Please wait...", 0));
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(staticMetaObject.tr("Please wait...", 0));
    }
    WaitMovieDialog::instWaitMovieDialog->setVisible(true);
    repaint();
    QApplication::processEvents();
    QTimer::singleShot(100, this, SLOT(doCloseStaticSetting()));
}

void NetworkStatic::on_switchStatic_clicked()
{
    if (getConfigFile()->configFile()->getNetworkManualStatus()) {
        closeStaticSetting();
        setEnableInput();
    } else {
        openStaticSetting();
    }
}

NetworkStatic::NetworkStatic(QWidget *parent) :
    QDialog(parent),
    ui(new Ui_NetworkStatic)
{
    qCritical() << "../source/UI/networkStatic.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    m_isStatic = false;
    m_editIndex = 0;
    instNetworkStatic = this;
    ui->editIp->installEventFilter(this);
    ui->editGateway->installEventFilter(this);
    ui->editNetmask->installEventFilter(this);
    ui->editDns->installEventFilter(this);
    ui->help->setVisible(false);
    m_manualStatus = getConfigFile()->configFile()->getNetworkManualStatus();
    if (m_manualStatus) {
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        setDisableInput();
    } else {
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        setEnableInput();
    }
}

void NetworkStatic::doCloseStaticSetting()
{
    system("killall udhcpc");
    getConfigFile()->configFile()->setNetworkManualStatus(false);
    if (MainWindow::instMainWindow->getNetworkType() == 1) {
        qDebug() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << "Network Wifi";
        system("ipaddr flush dev wlan0");
        sleep(1);
        QProcess::startDetached("udhcpc -i wlan0");
        setConnectStatus(false);
        MainWindow::instMainWindow->checkWifiSuccess("");
        sleep(3);
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
    } else if (MainWindow::instMainWindow->getNetworkType() == 2) {
        qDebug() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << "Network Eth";
        system("ipaddr flush dev eth0");
        sleep(1);
        QProcess::startDetached("udhcpc -i eth0 -p /var/run/udhcpc.pid");
        setConnectStatus(false);
        MainWindow::instMainWindow->connectEthSuccess();
        sleep(3);
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
    } else {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
    }
}

void NetworkStatic::receiveData(QString data)
{
    qCritical() << "../source/UI/networkStatic.cpp" << __func__ << "ip: " << data;
    struct in_addr addr;
    if (m_editIndex != 8) {
        if (!inet_aton(data.toStdString().c_str(), &addr) || data.split('.').size() != 4) {
            qDebug() << " ip not ok";
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Invalid address."),
                ConfirmDialog::tr("Ok"),
                0);
            ConfirmDialog::instConfirmDialog->show();
            repaint();
            QCoreApplication::processEvents();
            return;
        }
    }
    if (m_editIndex == 6) {
        ui->editIp->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkIp(data.trimmed().toStdString());
    } else if (m_editIndex == 7) {
        ui->editGateway->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkGateway(data.trimmed().toStdString());
    } else if (m_editIndex == 9) {
        ui->editNetmask->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkNetmask(data.trimmed().toStdString());
    } else if (m_editIndex == 8) {
        ui->editDns->setText(data.trimmed());
        getConfigFile()->configFile()->setNetworkDns(data.trimmed().toStdString());
    }
}

void NetworkStatic::doOpenStaticSetting()
{
    if (MainWindow::instMainWindow->getNetworkType() != 1 &&
        MainWindow::instMainWindow->getNetworkType() != 2) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Please connect the network first."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setNetworkManualStatus(false);
        setEnableInput();
        return;
    }

    if (ui->editGateway->text().isEmpty()) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Gateway is null."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    if (ui->editIp->text().isEmpty()) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Ip Address is null."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    if (ui->editNetmask->text().isEmpty()) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN,
            tr("Netmask is null."),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    QString cmd;
    if (MainWindow::instMainWindow->getNetworkType() == 1) {
        system("ipaddr flush dev wlan0");
        cmd = "ifconfig wlan0 " + ui->editIp->text() + " netmask " + ui->editNetmask->text();
    } else if (MainWindow::instMainWindow->getNetworkType() == 2) {
        system("ipaddr flush dev eth0");
        cmd = "ifconfig eth0 " + ui->editIp->text() + " netmask " + ui->editNetmask->text();
    }

    int ret = system(cmd.toStdString().c_str());
    qDebug() << __FUNCTION__ << " cmd: " << cmd;
    if (WIFSIGNALED(ret) && (WTERMSIG(ret) == SIGINT || WTERMSIG(ret) == SIGQUIT)) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        qCritical() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << " set network error";
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Set ip or netmask error."),
                ConfirmDialog::tr("Ok"),
                0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(
                ICON_WARN,
                tr("Set ip or netmask error."));
        }
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    sleep(1);
    cmd = "route add default gw " + ui->editGateway->text();
    ret = system(cmd.toStdString().c_str());
    qDebug() << __FUNCTION__ << " cmd: " << cmd;
    if (WIFSIGNALED(ret) && (WTERMSIG(ret) == SIGINT || WTERMSIG(ret) == SIGQUIT)) {
        if (WaitMovieDialog::instWaitMovieDialog != 0) {
            WaitMovieDialog::instWaitMovieDialog->close();
            WaitMovieDialog::instWaitMovieDialog = 0;
        }
        qCritical() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << " set network error";
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_WARN,
                tr("Set gateway error."),
                ConfirmDialog::tr("Ok"),
                0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(
                ICON_WARN,
                tr("Set gateway error."));
        }
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        return;
    }

    if (!ui->editDns->text().isEmpty()) {
        QString strDns = "nameserver " + ui->editDns->text();
        QFile file("/etc/resolv.conf");
        if (!file.open(QIODevice::ReadWrite)) {
            qCritical() << "../source/UI/networkStatic.cpp" << __FUNCTION__ << "file open error";
        } else {
            bool found = false;
            QString line;
            while (!file.atEnd()) {
                line = file.readLine().trimmed();
                qDebug() << "  line after = " << line;
                if (line == strDns) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                file.write(strDns.toStdString().c_str());
            }
        }
        file.close();
    }

    getConfigFile()->configFile()->setNetworkManualStatus(true);
    setConnectStatus(true);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(
        ICON_OK,
        tr("Set successful."),
        ConfirmDialog::tr("Ok"),
        0);
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
    MainWindow::instMainWindow->setMainNetworkIp(getConfigFile()->configFile()->getNetworkIp());
    ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    setDisableInput();
}

void Ui_NetworkStatic::setupUi(QDialog *NetworkStatic) {
    if (NetworkStatic->objectName().isEmpty())
        NetworkStatic->setObjectName(QString::fromUtf8("NetworkStatic"));
    NetworkStatic->resize(443, 353);
    NetworkStatic->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    network_static_widget = new QWidget(NetworkStatic);
    network_static_widget->setObjectName(QString::fromUtf8("network_static_widget"));
    network_static_widget->setGeometry(QRect(3, 3, 435, 353));
    network_static_widget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    labelIp = new QLabel(network_static_widget);
    labelIp->setObjectName(QString::fromUtf8("labelIp"));
    labelIp->setGeometry(QRect(17, 80, 200, 48));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(48, 48, 48, 255));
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
    labelIp->setPalette(palette);
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    labelIp->setFont(font);
    labelIp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    labelDns = new QLabel(network_static_widget);
    labelDns->setObjectName(QString::fromUtf8("labelDns"));
    labelDns->setGeometry(QRect(17, 260, 200, 48));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelDns->setPalette(palette1);
    labelDns->setFont(font);
    labelDns->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    editIp = new QLabel(network_static_widget);
    editIp->setObjectName(QString::fromUtf8("editIp"));
    editIp->setGeometry(QRect(217, 80, 200, 48));
    editIp->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    editDns = new QLabel(network_static_widget);
    editDns->setObjectName(QString::fromUtf8("editDns"));
    editDns->setGeometry(QRect(217, 260, 200, 48));
    editDns->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelNetmask = new QLabel(network_static_widget);
    labelNetmask->setObjectName(QString::fromUtf8("labelNetmask"));
    labelNetmask->setGeometry(QRect(16, 140, 200, 48));
    QPalette palette2;
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelNetmask->setPalette(palette2);
    labelNetmask->setFont(font);
    labelNetmask->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    editGateway = new QLabel(network_static_widget);
    editGateway->setObjectName(QString::fromUtf8("editGateway"));
    editGateway->setGeometry(QRect(217, 200, 200, 48));
    editGateway->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    editNetmask = new QLabel(network_static_widget);
    editNetmask->setObjectName(QString::fromUtf8("editNetmask"));
    editNetmask->setGeometry(QRect(217, 140, 200, 48));
    editNetmask->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color: #000000;\ncolor: #FFFFFF;\nfont: 24px;\nborder-radius:5px;"));
    labelGateway = new QLabel(network_static_widget);
    labelGateway->setObjectName(QString::fromUtf8("labelGateway"));
    labelGateway->setGeometry(QRect(16, 200, 200, 48));
    QPalette palette3;
    palette3.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette3.setBrush(QPalette::Active, QPalette::Text, brush);
    palette3.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette3.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    labelGateway->setPalette(palette3);
    labelGateway->setFont(font);
    labelGateway->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;"));
    help = new QPushButton(network_static_widget);
    help->setObjectName(QString::fromUtf8("help"));
    help->setGeometry(QRect(500, 410, 41, 41));
    help->setStyleSheet(QString::fromUtf8("font:20px;color:#FFFFFF"));
    switchStatic = new QToolButton(network_static_widget);
    switchStatic->setObjectName(QString::fromUtf8("switchStatic"));
    switchStatic->setGeometry(QRect(290, 0, 131, 64));
    switchStatic->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchStatic->setIcon(icon);
    switchStatic->setIconSize(QSize(120, 64));
    label = new QLabel(network_static_widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    title = new QPushButton(network_static_widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));

    retranslateUi(NetworkStatic);

    QMetaObject::connectSlotsByName(NetworkStatic);
}
