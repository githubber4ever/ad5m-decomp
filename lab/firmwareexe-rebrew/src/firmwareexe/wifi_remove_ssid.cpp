#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>
#include <string>
#include <unistd.h>

extern QString strToUtf_8(const QString &str);

static const char *__attribute__((used)) s_rodata_anchor_rss()
{
    return __func__;
}

namespace WIFINAMESPACE {

struct wifi_ap_t {
    std::string ssid;
    int id;
    int quality;
    std::string s_1;
    std::string s_2;
};

class Wifi : public QObject {
public:
    uint8_t pad_08[0x28 - sizeof(QObject)];
    QList<wifi_ap_t> m_savedList; // +0x28

    void HotPointManager();
    int removeSsid(QString ssid);
};

} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x000d9308
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10removeSsidE7QString
int WIFINAMESPACE::Wifi::removeSsid(QString ssid)
{
    char cmd[128];
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after hotPointManager";
    for (int i = 0; i < m_savedList.size(); ++i) {
        QString cur = QString::fromStdString(m_savedList.at(i).ssid);
        qDebug() << __FUNCTION__ << cur << " will remove: " << ssid << " utf8: " << strToUtf_8(cur);
        if (cur == ssid) {
            snprintf(cmd, 128, "wpa_cli disable_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, 128, "wpa_cli remove_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            strcpy(cmd, "wpa_cli save_config\n");
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            break;
        }
    }
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after for";
    return 0;
}
