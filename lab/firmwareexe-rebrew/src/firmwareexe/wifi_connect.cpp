#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <unistd.h>

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainJustNetworkIp(std::string ip);
};

namespace WIFINAMESPACE {

struct wifi_ap_t {
    std::string ssid;
    int id;
    int signal;
    std::string bssid;
    std::string flags;
};

enum eap_method {
    EAP_PEAP = 0,
    EAP_TTLS = 1
};

enum eap_phase_authentication {
    EAP_PHASE2_NONE = 0,
    EAP_PHASE2_PAP = 1,
    EAP_PHASE2_MSCHAP = 2,
    EAP_PHASE2_MSCHAPV2 = 3,
    EAP_PHASE2_GTC = 4
};

enum WI_FI_key_mgmt {
    KEY_MGMT_NONE = 0,
    KEY_MGMT_EAP = 4
};

class WifiInfo {
public:
    QString ssid() const;
    QString password() const;
    QString identity() const;
    WI_FI_key_mgmt wifiMgmt() const;
    eap_method eapMethod() const;
    eap_phase_authentication eapPhsae2() const;
};

static const char *__attribute__((used)) s_rodata_anchor_wc() {
    return __func__;
}

class Wifi {
    unsigned char pad00[0x10];
    bool m_staRunning;
    unsigned char pad11[0x13 - 0x11];
    bool m_connectionFinished;
    unsigned char pad14[0x18 - 0x14];
    int m_connectTimeout;
    bool m_authFailed;
    unsigned char pad1d[0x20 - 0x1d];
    QString m_requestedSsid;
    QString m_currentSsid;
    QList<wifi_ap_t> m_savedList;

public:
    int HotPointManager();
    QString getCurConnect();
    int wifiConnect(WifiInfo &info);
};

// ADDRESS: FIRMWAREEXE 0x000d9b90
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiConnectERNS_8WifiInfoE
int Wifi::wifiConnect(WifiInfo &info)
{
    if (!m_staRunning)
        return -1;

    MainWindow::instMainWindow->setMainJustNetworkIp("");
    HotPointManager();
    m_currentSsid = getCurConnect();

    char cmd[128];
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).ssid == info.ssid().toStdString()) {
            if (m_savedList.at(i).flags.find("[CURRENT]") != std::string::npos) {
                snprintf(cmd, sizeof(cmd), "wpa_cli disable_network %d", m_savedList.at(i).id);
                qDebug("cmd = %s\n", cmd);
                system(cmd);
                sync();
            }
            snprintf(cmd, sizeof(cmd), "wpa_cli remove_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
        }
    }

    FILE *fp = popen("wpa_cli -i wlan0 add_network", "r");
    char buf[256];
    size_t n = fread(buf, 1, sizeof(buf), fp);
    buf[n] = '\0';
    int num = atoi(buf);
    pclose(fp);

    qDebug() << "../source/common/Wifi.cpp" << __func__ << "num:" << num;

    fp = popen("wpa_cli -i wlan0", "w");
    snprintf(cmd, sizeof(cmd), "set_network %d ssid \"%s\"\n", num, info.ssid().toStdString().c_str());
    qDebug("cmd = %s\n", cmd);
    fwrite(cmd, 1, strlen(cmd), fp);

    snprintf(cmd, sizeof(cmd), "set_network %d scan_ssid 1\n", num);
    qDebug("cmd = %s\n", cmd);
    fwrite(cmd, 1, strlen(cmd), fp);

    switch (info.wifiMgmt()) {
    case KEY_MGMT_NONE:
        qDebug() << "../source/common/Wifi.cpp" << __func__ << "none psk";
        snprintf(cmd, sizeof(cmd), "set_network %d key_mgmt NONE\n", num);
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);
        break;
    case KEY_MGMT_EAP: {
        std::string eap;
        std::string phase2;
        switch (info.eapMethod()) {
        case EAP_PEAP:
            eap = "PEAP";
            break;
        case EAP_TTLS:
            eap = "TTLS";
            break;
        default:
            break;
        }
        switch (info.eapPhsae2()) {
        case EAP_PHASE2_NONE:
            phase2 = "NONE";
            break;
        case EAP_PHASE2_PAP:
            phase2 = "PAP";
            break;
        case EAP_PHASE2_MSCHAP:
            phase2 = "MSCHAP";
            break;
        case EAP_PHASE2_MSCHAPV2:
            phase2 = "MSCHAPV2";
            break;
        case EAP_PHASE2_GTC:
            phase2 = "GTC";
            break;
        default:
            break;
        }
        std::cout << eap << std::endl;
        std::cout << phase2 << std::endl;

        snprintf(cmd, sizeof(cmd), "set_network %d identity \"%s\"\n", num, info.identity().toStdString().c_str());
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        snprintf(cmd, sizeof(cmd), "set_network %d psk \"%s\"\n", num, info.password().toStdString().c_str());
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        snprintf(cmd, sizeof(cmd), "set_network %d eap %s\n", num, eap.c_str());
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        snprintf(cmd, sizeof(cmd), "set_network %d key_mgmt WPA-EAP\n", num);
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        if (info.eapPhsae2() != EAP_PHASE2_NONE) {
            phase2 = "auth=" + phase2;
            snprintf(cmd, sizeof(cmd), "set_network %d phase2 \"%s\"\n", num, phase2.c_str());
            qDebug("cmd = %s\n", cmd);
            fwrite(cmd, 1, strlen(cmd), fp);
        }
        break;
    }
    default:
        snprintf(cmd, sizeof(cmd), "set_network %d psk \"%s\"\n", num, info.password().toStdString().c_str());
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        snprintf(cmd, sizeof(cmd), "set_network %d key_mgmt WPA-PSK WPA-EAP NONE\n", num);
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        snprintf(cmd, sizeof(cmd), "set_network %d pairwise CCMP TKIP\n", num);
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);

        snprintf(cmd, sizeof(cmd), "set_network %d  group CCMP TKIP WEP104 WEP40\n", num);
        qDebug("cmd = %s\n", cmd);
        fwrite(cmd, 1, strlen(cmd), fp);
        break;
    }

    snprintf(cmd, sizeof(cmd), "select_network  %d\n", num);
    qDebug("cmd = %s\n", cmd);
    fwrite(cmd, 1, strlen(cmd), fp);

    snprintf(cmd, sizeof(cmd), "enable_network %d\n", num);
    qDebug("cmd = %s\n", cmd);
    fwrite(cmd, 1, strlen(cmd), fp);

    strcpy(cmd, "save_config\n");
    qDebug("cmd = %s\n", cmd);
    fwrite(cmd, 1, strlen(cmd), fp);

    sync();
    pclose(fp);

    m_authFailed = false;
    m_requestedSsid = info.ssid();
    m_connectionFinished = false;
    m_connectTimeout = 30;
    qDebug("wifiConnect finished");
    return 0;
}

} // namespace WIFINAMESPACE

// UNPROMOTED-CTX: keep std::operator+(const char*, const std::string&) out-of-line
// and model sibling QString usage in Wifi.cpp so ipa-inline matches stock cutoff.
std::string _ctx_wc_concat(const char *prefix, const std::string &s)
{
    return prefix + s;
}

void _ctx_wc_qstr(QString &a, QString &b, QString &c)
{
    QString t1(a);
    QString t2(b);
    QString t3(c);
}
