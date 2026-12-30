#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdlib>
#include <list>
#include <string>
#include <unistd.h>

void restartWifiDevice();

namespace WIFINAMESPACE {

int waitWlanReady(const std::string &interfaceName)
    __asm__("_ZN13WIFINAMESPACEL13waitWlanReadyERKSsii.constprop.63");
bool runWpaScanRounds(const std::string &interfaceName)
    __asm__("_ZN13WIFINAMESPACEL16runWpaScanRoundsERKSsi.constprop.64");

struct wifi_ap_t {
    std::string ssid;
    int id;
    int quality;
    std::string s_1;
    std::string s_2;
};

class Wifi : public QObject {
    std::string m_08;
    std::string m_interfaceName;

public:
    int wpaScanResults(std::list<wifi_ap_t> &results);
    static int exec_cmd_get_output(const std::string &cmd, std::string &output);
    void parseScanResults(const QString &output, std::list<wifi_ap_t> &results);
};

static const char *__attribute__((used)) s_rodata_anchor_wsr() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000dad30
// SYMBOL: _ZN13WIFINAMESPACE4Wifi14wpaScanResultsERSt4listINS_9wifi_ap_tESaIS2_EE
int Wifi::wpaScanResults(std::list<wifi_ap_t> &results)
{
    results.clear();
    const std::string interfaceName = m_interfaceName.empty() ? "wlan0" : m_interfaceName;
    const int readiness = waitWlanReady(interfaceName);
    if (readiness != 0) {
        if (readiness == 1) {
            qWarning() << __func__ << 539 << "wlan0 iface missing, restart wifi device and retry";
            restartWifiDevice();
        } else {
            qWarning() << __func__ << 543 << "wpa_supplicant not responding, restart it and retry";
            std::system("killall wpa_supplicant 2>/dev/null");
            sleep(1);
            std::system(("wpa_supplicant -B -Dnl80211 -i" + interfaceName
                         + " -c/etc/wpa_supplicant.conf").c_str());
        }
        sleep(1);
        if (waitWlanReady(interfaceName) != 0) {
            qWarning() << __func__ << 551 << "wlan0 still not ready after recovery, scan aborted";
            return 0;
        }
    }

    const bool scanned = runWpaScanRounds(interfaceName);
    std::string output;
    const std::string command = "wpa_cli -i " + interfaceName + " scan_results";
    if (scanned) {
        if (exec_cmd_get_output(command, output) != 0) {
            qWarning() << __func__ << 564 << "read scan_results failed";
        }
    } else {
        qWarning() << __func__ << 570 << "all scan rounds failed, wifi device restart needed";
    }

    parseScanResults(QString::fromUtf8(output.c_str()), results);
    qDebug() << __func__ << 573 << "scan results size:" << results.size();
    if (results.empty()) {
        qWarning() << __func__ << 577 << "scan empty, restart wifi device and rescan";
        restartWifiDevice();
        std::system("ifconfig wlan0 down");
        std::system("ifconfig wlan0 up");
        sleep(2);
        runWpaScanRounds(interfaceName);
        output.clear();
        if (exec_cmd_get_output(command, output) != 0) {
            qWarning() << __func__ << 585 << "read scan_results failed after restart";
        }
        results.clear();
        parseScanResults(QString::fromUtf8(output.c_str()), results);
        qDebug() << __func__ << 589 << "scan results size after restart:" << results.size();
    }
    return 0;
}

} // namespace WIFINAMESPACE
