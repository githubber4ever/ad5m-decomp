#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtGui/QDialog>

#include <cstdint>

static const char *__attribute__((used)) s_rodata_anchor_ecwl()
{
    return __func__;
}

namespace WIFINAMESPACE {

enum WifiSignalLevel {
    SIGNAL_LEVEL_0 = 0,
    SIGNAL_LEVEL_1 = 1,
    SIGNAL_LEVEL_2 = 2,
    SIGNAL_LEVEL_3 = 3
};

enum WifiLockFlag {
    LOCK_FLAG_0 = 0,
    LOCK_FLAG_1 = 1
};

enum WI_FI_key_mgmt {
    KEY_MGMT_0 = 0,
    KEY_MGMT_1 = 1,
    KEY_MGMT_2 = 2
};

class WifiInfo {
    uint8_t pad[0x24];

public:
    WifiInfo(QString ssid, WifiLockFlag lock, WifiSignalLevel signal, WI_FI_key_mgmt mgmt);
    QString ssid() const;
    void setConnect(QString status);
};

} // namespace WIFINAMESPACE

class NetworkWifi : public QDialog {
public:
    uint8_t pad_14[0x18 - sizeof(QDialog)];
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18; // +0x18
    uint8_t pad_1c[0x38 - 0x1c];
    QString m_ssid38; // +0x38

    void ensureConnectedWifiListed();
};

// ADDRESS: FIRMWAREEXE 0x000de260
// SYMBOL: _ZN11NetworkWifi25ensureConnectedWifiListedEv
void NetworkWifi::ensureConnectedWifiListed()
{
#line 344 "../source/UI/networkWifi.cpp"
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "connectedSSID:" << m_ssid38;
    if (m_ssid38.isEmpty()) {
        return;
    }

    int foundIndex = -1;
    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        if (m_wifiInfoList18.at(i) && m_wifiInfoList18.at(i)->ssid() == m_ssid38) {
            foundIndex = i;
            break;
        }
    }
    if (foundIndex > 0) {
        m_wifiInfoList18.move(foundIndex, 0);
    } else if (foundIndex < 0) {
        WIFINAMESPACE::WifiInfo *info = new WIFINAMESPACE::WifiInfo(
            m_ssid38,
            WIFINAMESPACE::LOCK_FLAG_1,
            WIFINAMESPACE::SIGNAL_LEVEL_3,
            WIFINAMESPACE::KEY_MGMT_2);
        info->setConnect("connected");
        m_wifiInfoList18.insert(0, info);
    }
}
