#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtGui/QDialog>
#include <QtGui/QTableWidget>
#include <QtGui/QTableWidgetItem>
#include <QtGui/QToolButton>

#include <string>

enum Icon_Type { ICON_INFO = 2 };

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    QString getMainNetworkIp();
    bool getNetworkConnectStatus();
};

class ConfirmDialog : public QDialog {
    char reserved[0x18 - sizeof(QDialog)];

public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;

    ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent);
    static QString tr(const char *text) { return staticMetaObject.tr(text, nullptr); }
};

class Keyboard : public QDialog {
    char reserved[0xc8 - sizeof(QDialog)];

public:
    static Keyboard *instKeyboard;
    Keyboard(bool hidePassword, QString initialText, QString title, bool notEmpty,
             bool checkLength, int minLength, int maxLength, QString hint, QWidget *parent);
};

namespace WIFINAMESPACE {
enum WifiLockFlag { LOCK_FLAG_0, LOCK_FLAG_1 };
enum WI_FI_key_mgmt { KEY_MGMT_4 = 4 };

class alignas(4) WifiInfo {
    char reserved[0x24];

public:
    WifiInfo &operator=(const WifiInfo &other);
    QString ssid() const;
    WifiLockFlag locked() const;
    WI_FI_key_mgmt wifiMgmt() const;
    void setPassword(QString password);
};

class Wifi {
public:
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
};
}

struct NetworkWifiItemUi {
    char padToTable[0x08];
    QTableWidget *tableWidget;
    char padToSwitch[0x24 - 0x0c];
    QToolButton *switchWifi;
};

class NetworkWifi : public QDialog {
    char padToUi[0x14 - sizeof(QDialog)];
    NetworkWifiItemUi *ui;
    char padToDisplayedNetworks[0x04];
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c;
    QTableWidgetItem *m_curItem;
    char padToSsid[0x38 - 0x24];
    QString m_ssid38;
    WIFINAMESPACE::WifiInfo m_info;
    char padToWifi[0x04];
    WIFINAMESPACE::Wifi *m_wifi;
    char padToDialogFlag[0x04];
    bool m_flag6c;
    char padToOtherNetwork[0x80 - 0x6d];
    WIFINAMESPACE::WifiInfo *m_otherWifiInfo;

    void onAddOtherNetworkClicked();
    void changeUIForWIFIConnecting();
    std::string getPasswordBySSID(const std::string &path, const std::string &ssid);

public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *text) { return staticMetaObject.tr(text, nullptr); }
    void itemClicked(QTableWidgetItem *item);
};

// Draft for 0x000e0a10.
void NetworkWifi::itemClicked(QTableWidgetItem *)
{
    if (m_flag6c || !m_curItem)
        return;

    const int row = m_curItem->row();
    if (row < 0 || row >= m_wifiInfoList1c.size())
        return;
    if (m_wifiInfoList1c.at(row) == m_otherWifiInfo) {
        onAddOtherNetworkClicked();
        m_curItem = nullptr;
        return;
    }

    if (auto *table = m_curItem->tableWidget())
        table->setItemSelected(m_curItem, false);
    const int selectedRow = m_curItem->row();
    if (selectedRow < 0 || selectedRow >= m_wifiInfoList1c.size())
        return;
    m_info = *m_wifiInfoList1c.at(selectedRow);
    qDebug() << "../source/UI/networkWifi.cpp" << __func__ << "select ssid:" << m_info.ssid();

    if (m_ssid38 == m_info.ssid() && MainWindow::instMainWindow->getNetworkConnectStatus()) {
        const QString ip = MainWindow::instMainWindow->getMainNetworkIp().trimmed();
        ConfirmDialog::instConfirmDialog = new ConfirmDialog{
            ICON_INFO, tr("SSID has been connected") + "\n\n" + tr("IP: ") + ip,
            ConfirmDialog::tr("Ok"), nullptr};
        ConfirmDialog::instConfirmDialog->setVisible(true);
        m_curItem = nullptr;
        m_flag6c = true;
        return;
    }

    const auto connectSelected = [this] {
        m_wifi->wifiStaStart();
        m_wifi->wifiConnect(m_info);
        if (m_curItem) {
            if (auto *table = m_curItem->tableWidget())
                table->setItemSelected(m_curItem, false);
        }
    };
    const auto showConnecting = [this] {
        m_ssid38 = QString::fromAscii("");
        ui->tableWidget->setItem(0, 3, new QTableWidgetItem(QString(" ")));
        changeUIForWIFIConnecting();
        QCoreApplication::processEvents();
    };
    const int lockRow = m_curItem->row();
    if (lockRow < 0 || lockRow >= m_wifiInfoList1c.size())
        return;
    const WIFINAMESPACE::WifiLockFlag lock = m_wifiInfoList1c.at(lockRow)->locked();
    if (lock == WIFINAMESPACE::LOCK_FLAG_0) {
        showConnecting();
        connectSelected();
    } else if (lock == WIFINAMESPACE::LOCK_FLAG_1) {
        const int managementRow = m_curItem->row();
        if (managementRow < 0 || managementRow >= m_wifiInfoList1c.size())
            return;
        if (m_wifiInfoList1c.at(managementRow)->wifiMgmt() != WIFINAMESPACE::KEY_MGMT_4) {
            const std::string savedPassword = getPasswordBySSID("/etc/wpa_supplicant.conf", m_info.ssid().toStdString());
            if (!QString::fromStdString(savedPassword).isEmpty()) {
                showConnecting();
                m_info.setPassword(QString::fromStdString(savedPassword));
                connectSelected();
            } else {
                if (Keyboard::instKeyboard)
                    return;
                ui->switchWifi->setEnabled(false);
                Keyboard::instKeyboard = new Keyboard{
                    true, QString(""), m_info.ssid(), false, false, 0, 30, QString(""), nullptr};
                connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
                connect(Keyboard::instKeyboard, SIGNAL(backDialog()), this, SLOT(closeKeyboard()));
                Keyboard::instKeyboard->setVisible(true);
            }
        }
    }
    m_flag6c = true;
    m_curItem = nullptr;
}
