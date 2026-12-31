#include <QtCore/QString>
static const QString ICON_PATH = ":/res/icon/";
#include <QtCore/QByteArray>
#include <QtCore/QProcess>
#include <poll.h>
#include <cerrno>
#include <iostream>
#include <sstream>
#include <QtCore/QDebug>
#include <QtCore/QRegExp>
#include <QtCore/QStringList>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>

#include <fstream>
#include <list>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <unistd.h>

extern "C" {
typedef void CURL;
int curl_global_init(long flags);
CURL *curl_easy_init(void);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
}

namespace mqtt {
static const std::string VERSION_STR = "";
static const std::string COPYRIGHT = "";
}

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainJustNetworkIp(std::string ip);
};
QString strToUtf_8(const QString &s);
void restartWifiDevice();
namespace WIFINAMESPACE {
static bool __attribute__((noinline)) isCountryKeyLine(const std::string &line);
static size_t wifiCountryWriteCb(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    if (!userdata)
        return 0;
    size_t total = size * nmemb;
    static_cast<std::string *>(userdata)->append(static_cast<const char *>(ptr), total);
    return total;
}

void *Wifi_Monite(void *arg);
static int waitWlanReady(const std::string &iface, int timeoutMs = 10000, int intervalMs = 100);
static bool runWpaScanRounds(const std::string &iface, int maxRounds = 3);
void *pthreadScanWifi(void *arg);
void *pthreadWifiNoNetMonitor(void *arg);

enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_PEAP = 0, EAP_TTLS = 1 };
enum eap_phase_authentication { EAP_PHASE2_NONE = 0, EAP_PHASE2_PAP = 1, EAP_PHASE2_MSCHAP = 2, EAP_PHASE2_MSCHAPV2 = 3, EAP_PHASE2_GTC = 4 };
enum WI_FI_key_mgmt { KEY_MGMT_NONE = 0, KEY_MGMT_EAP = 4 };

class WifiInfo {
public:
    QString m_ssid;
    QString m_password;
    QString m_identity;
    eap_method m_eapMethod;
    eap_phase_authentication m_eapPhase2;
    WifiLockFlag m_locked;
    WifiSignalLevel m_signalLevel;
    WI_FI_key_mgmt m_wifiMgmt;
    QString m_connect;

    WifiInfo();
    WifiInfo(QString ssid, WifiLockFlag locked, WifiSignalLevel signal, WI_FI_key_mgmt mgmt);
    ~WifiInfo();
    WifiInfo &operator=(const WifiInfo &other);
    QString ssid() const;
    QString password() const;
    QString identity() const;
    QString connect() const;
    WI_FI_key_mgmt wifiMgmt() const;
    eap_method eapMethod() const;
    eap_phase_authentication eapPhsae2() const;
};

struct wifi_ap_t {
    std::string ssid;
    int id;
    int quality;
    std::string s_1;
    std::string s_2;
};
struct compare_dbm {
    bool operator()(const wifi_ap_t &a, const wifi_ap_t &b) const { return a.quality > b.quality; }
};

class Wifi : public QObject {
    Q_OBJECT
public:
    std::string m_08;                  // +0x08
    std::string m_0c;                  // +0x0c
    bool m_wifiStaRunning;             // +0x10
    bool m_wifiApRunning;              // +0x11
    bool m_dhcpTimeout;                // +0x12
    bool m_connectionFinished;                         // +0x13
    pthread_t m_wifiThread;            // +0x14
    int m_connectTimeout;                          // +0x18
    bool m_authFailed;                         // +0x1c
    QString m_requestedSsid;                      // +0x20
    QString m_currentSsid;                      // +0x24
    QList<wifi_ap_t> m_savedList;      // +0x28
    QTimer *m_wifiTimer;               // +0x2c
    QMutex m_mutex;                    // +0x30
    std::list<wifi_ap_t> m_scanResult; // +0x34
    QMutex m_3c;                       // +0x3c
    QMutex m_40;                       // +0x40
    bool m_44;                         // +0x44
    bool m_45;                         // +0x45
    bool m_46;                         // +0x46

    Wifi(const std::string &s1, const std::string &s2, QObject *parent = 0);
    ~Wifi();

    bool wifiApStop();
    bool wifiApConfig(std::string ssid, std::string psword);
    bool wifiStaStop();
    bool wifiApStart();
    bool startWifiPthread();
    int HotPointManager();
    QString getCurConnect();
    int wifiAutoConnect();
    static int exec_cmd_get_output(const std::string &cmd, std::string &output);
    static int ping_net_address(const std::string &addr);
    int setCountry(const std::string &country);
    int writeCountryToConfig(const std::string &country);
    std::string getCountry();
    bool wifiStaStart();
    std::string getUrlCountry();
    void startWifiNoNetMonitor();
    void checkAndSetWifiCountry();
    void doWifiNoNetMonitor();
    void removeOldSsid();
    int removeSsid(QString ssid);
    void parseScanResults(const QString &output, std::list<wifi_ap_t> &results);
    int scan(std::list<wifi_ap_t> &aps);
    void getScanResult(std::list<wifi_ap_t> &result);
    int wifiConnect(WifiInfo &info);
    std::string getConfigCountry();
    QString getDisConnect();
    void send_evt_delay_start();
    void send_evt_wificonnecting(QString ssid);
    void send_evt_wificonnect_failed(QString ssid);
    void send_evt_wifidisconnect(QString ssid);
    void send_evt_wificonnect_success(QString ssid);
    int wpaScanResults(std::list<wifi_ap_t> &result);
    int scan();

public slots:
    void slt_dhcp_check();

signals:
    void evt_wificonnecting(QString ssid);
    void evt_wificonnect_success(QString ssid);
    void evt_wificonnect_failed(QString ssid);
    void evt_wifidisconnect(QString ssid);
    void evt_delay_start();
    void emitScanFinished(int count);
    void sigWifiNoNet(bool noNet);
};

} // namespace WIFINAMESPACE

// COPY-ADDR: FIRMWAREEXE 0x000d3c78
// COPY-SYM: _ZN13WIFINAMESPACE4WifiD2Ev

QString strToUtf_8(const QString &s);
void restartWifiDevice();
namespace WIFINAMESPACE {
static bool __attribute__((noinline)) isCountryKeyLine(const std::string &line)
{
    const size_t pos = line.find("country=");
    if (pos == std::string::npos)
        return false;
    for (size_t i = 0; i < pos; ++i) {
        if (line[i] != ' ' && line[i] != '\t')
            return false;
    }
    return true;
}


std::string WIFINAMESPACE::Wifi::getConfigCountry()
{
    std::ifstream ifs("/etc/wpa_supplicant.conf");
    if (!ifs.is_open()) {
        return "";
    }
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!isCountryKeyLine(line)) {
            continue;
        }
        size_t pos = line.find("country=");
        std::string val = line.substr(pos + 8);
        while (!val.empty() && (val[val.size() - 1] == ' ' || val[val.size() - 1] == '\t')) {
            val.erase(val.size() - 1, 1);
        }
        return val;
    }
    return "";
}

// COPY-ADDR: FIRMWAREEXE 0x000d7e78
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi10getCountryEv

WIFINAMESPACE::Wifi::~Wifi()
{
}

// COPY-ADDR: FIRMWAREEXE 0x000d3d9c
// COPY-SYM: _ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject
WIFINAMESPACE::Wifi::Wifi(const std::string &s1, const std::string &s2, QObject *parent)
    : QObject(parent),
      m_08(s1),
      m_0c(s2),
      m_wifiStaRunning(false),
      m_wifiApRunning(false),
      m_dhcpTimeout(true),
      m_connectionFinished(true),
      m_connectTimeout(-1),
      m_authFailed(false)
{
    m_44 = false;
    m_46 = false;
    m_wifiThread = 0;
    m_45 = true;
    m_scanResult.clear();
    m_wifiTimer = new QTimer(0);
    m_wifiTimer->setInterval(30000);
    connect(m_wifiTimer, SIGNAL(timeout()), this, SLOT(slt_dhcp_check()));
    connect(this, SIGNAL(evt_delay_start()), m_wifiTimer, SLOT(start()), Qt::QueuedConnection);
}

// COPY-ADDR: FIRMWAREEXE 0x000d42a4
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi12wifiApConfigESsSs
bool WIFINAMESPACE::Wifi::wifiApConfig(std::string ssid, std::string psword)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "ssid:" << QString::fromStdString(ssid);
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "psword:" << QString::fromStdString(psword);
    system("sed -i '/ssid=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa_passphrase=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa_key_mgmt=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa_pairwise=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wep_key0=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wep_default_key=/d'  /etc/rtl_hostapd_2G.conf");
    sync();
    system("echo -e '\n' >> /etc/rtl_hostapd_2G.conf");
    sync();
    char cmd[128];
    memset(cmd, 0, sizeof(cmd));
    sprintf(cmd, "echo ssid=%s >> /etc/rtl_hostapd_2G.conf", ssid.c_str());
    system(cmd);
    sync();
    memset(cmd, 0, sizeof(cmd));
    if (psword != "" && psword.size() >= 8) {
        sprintf(cmd, "echo wpa_passphrase='%s' >> /etc/rtl_hostapd_2G.conf", psword.c_str());
        system(cmd);
        system("echo  wpa=2 >> /etc/rtl_hostapd_2G.conf");
        system("echo  wpa_key_mgmt=WPA-PSK >> /etc/rtl_hostapd_2G.conf");
        system("echo  wpa_pairwise=CCMP >> /etc/rtl_hostapd_2G.conf");
        sync();
    }
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000d472c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi11wifiApStartEv
bool WIFINAMESPACE::Wifi::wifiApStart()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 211 << "WifiApRunning=" << m_wifiApRunning;
    if (!m_wifiApRunning) {
        if (m_wifiStaRunning) {
            wifiStaStop();
        }
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 219;
        system("ifconfig wlan0 down");
        system("ifconfig wlan0 up");
        system("sleep 2");
        system("ifconfig wlan0 192.168.0.240");
        system("mkdir -p /var/lib/misc/");
        system("touch /var/lib/misc/udhcpd.leases");
        system("udhcpd -I 192.168.0.240");
        system("grep -q '^country_code=' /etc/rtl_hostapd_2G.conf || echo 'country_code=CN' >> /etc/rtl_hostapd_2G.conf");
        system("hostapd -B /etc/rtl_hostapd_2G.conf");
        system("sleep 1");
        sync();
        m_wifiApRunning = true;
    }
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000d4914
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi16startWifiPthreadEv
bool WIFINAMESPACE::Wifi::startWifiPthread()
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    int ret = pthread_create(&tid, &attr, pthreadScanWifi, this);
    if (ret != 0) {
        qCritical() << "../source/common/Wifi.cpp" << __FUNCTION__ << "create pthread error";
        return false;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000d6f04
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi13getCurConnectEv
QString WIFINAMESPACE::Wifi::getCurConnect()
{
    HotPointManager();
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[CURRENT]") != std::string::npos) {
            qDebug() << __FUNCTION__ << QString::fromStdString(m_savedList.at(i).ssid);
            return QString::fromStdString(m_savedList.at(i).ssid);
        }
    }
    return "";
}

// COPY-ADDR: FIRMWAREEXE 0x000d7060
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi15wifiAutoConnectEv
int WIFINAMESPACE::Wifi::wifiAutoConnect()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 930;
    if (!m_wifiStaRunning) {
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 932 << "-1";
        return -1;
    }
    HotPointManager();
    if (!m_currentSsid.isEmpty()) {
        for (int i = 0; i < m_savedList.size(); ++i) {
            if (QString::fromStdString(m_savedList.at(i).ssid) == m_currentSsid) {
                char cmd[128];
                snprintf(cmd, sizeof(cmd), "wpa_cli -i wlan0 select_network %d", m_savedList.at(i).id);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "wpa_cli -i wlan0 save_config");
                system(cmd);
                break;
            }
        }
    }
    sync();
    return 0;
}

// COPY-ADDR: FIRMWAREEXE 0x000d736c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi16ping_net_addressERKSs
int WIFINAMESPACE::Wifi::ping_net_address(const std::string &addr)
{
    if (addr.empty()) {
        return -1;
    }
    char cmd[192];
    snprintf(cmd, sizeof(cmd), "/bin/ping -c 2 -W 1 %s | grep packets", addr.c_str());
    std::string output;
    if (exec_cmd_get_output(cmd, output) != 0) {
        return -1;
    }
    if (output.find("0%") != std::string::npos && output.find("100%") == std::string::npos) {
        return 0;
    }
    return -1;
}

// COPY-ADDR: FIRMWAREEXE 0x000d74a8
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi10setCountryERKSs
int WIFINAMESPACE::Wifi::setCountry(const std::string &country)
{
    if (country.size() != 2 || country[0] < 'A' || country[0] > 'Z' || country[1] < 'A' || country[1] > 'Z') {
        qDebug() << __FUNCTION__ << 996 << "invalid country code:" << QString::fromStdString(country);
        return -1;
    }
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s set country %s", m_0c.c_str(), country.c_str());
    qDebug() << __FUNCTION__ << 1002 << "cmd:" << cmd;
    int ret = system(cmd);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << 1006 << "set country failed, ret:" << ret;
        return -1;
    }
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s save_config", m_0c.c_str());
    ret = system(cmd);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << 1014 << "save_config failed, ret:" << ret;
        return -1;
    }
    sync();
    qDebug() << __FUNCTION__ << 1018 << "set country:" << QString::fromStdString(country);
    return 0;
}

// COPY-ADDR: FIRMWAREEXE 0x000d77b4
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi20writeCountryToConfigERKSs
int WIFINAMESPACE::Wifi::writeCountryToConfig(const std::string &country)
{
    if (country.size() != 2 || country[0] < 'A' || country[0] > 'Z' || country[1] < 'A' || country[1] > 'Z') {
        qDebug() << __FUNCTION__ << 1044 << "invalid country code:" << QString::fromStdString(country);
        return -1;
    }
    std::string confPath = "/etc/wpa_supplicant.conf";
    std::string content;
    bool found = false;
    {
        std::ifstream ifs(confPath);
        if (ifs.is_open()) {
            std::string line;
            while (std::getline(ifs, line)) {
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                if (isCountryKeyLine(line)) {
                    content += "country=" + country + "\n";
                    found = true;
                } else {
                    content += line + "\n";
                }
            }
        }
    }
    if (!found) {
        if (!content.empty() && content.back() != '\n') {
            content += "\n";
        }
        content += "country=" + country + "\n";
    }
    std::ofstream ofs(confPath, std::ios::out | std::ios::trunc);
    if (!ofs.is_open()) {
        qDebug() << __FUNCTION__ << 1081 << "open conf failed:" << QString::fromStdString(confPath);
        return -1;
    }
    ofs << content;
    ofs.close();
    sync();
    qDebug() << __FUNCTION__ << 1087 << "write country to conf:" << QString::fromStdString(country);
    return 0;
}

// COPY-ADDR: FIRMWAREEXE 0x000d81c4
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi12wifiStaStartEv
bool WIFINAMESPACE::Wifi::wifiStaStart()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 286 << "WifiStaRunning=" << m_wifiStaRunning;
    if (!m_wifiStaRunning) {
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 290;
        if (m_wifiApRunning) {
            wifiApStop();
        }
        system("ipaddr flush dev eth0");
        system("ifconfig wlan0 down");
        system("killall wpa_supplicant");
        system("killall udhcpc");
        system("ifconfig wlan0 up");
        system("wpa_supplicant -d -Dnl80211 -iwlan0 -c/etc/wpa_supplicant.conf -B");
        sync();
        sleep(1);
        if (getCountry().empty()) {
            setCountry("CN");
        }
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 0x400000);
        int ret = pthread_create(&m_wifiThread, &attr, Wifi_Monite, this);
        if (ret != 0) {
            qCritical() << "../source/common/Wifi.cpp" << __FUNCTION__ << "create pthread error";
            pthread_attr_destroy(&attr);
            return false;
        }
        size_t stacksize;
        pthread_attr_getstacksize(&attr, &stacksize);
        pthread_attr_destroy(&attr);
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
        pthread_detach(m_wifiThread);
        m_wifiStaRunning = true;
    }
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000d855c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi13getUrlCountryEv
std::string WIFINAMESPACE::Wifi::getUrlCountry()
{
    static bool curlInit = false;
    if (!curlInit) {
        curl_global_init(3);
        curlInit = true;
    }
    CURL *curl = curl_easy_init();
    if (!curl) {
        qDebug() << __FUNCTION__ << 1168 << "curl_easy_init failed";
        return "";
    }
    std::string response;
    curl_easy_setopt(curl, 10002, "https://ipinfo.io/country");
    curl_easy_setopt(curl, 13, 5L);
    curl_easy_setopt(curl, 78, 3L);
    curl_easy_setopt(curl, 64, 0L);
    curl_easy_setopt(curl, 81, 0L);
    curl_easy_setopt(curl, 20011, wifiCountryWriteCb);
    curl_easy_setopt(curl, 10001, &response);
    int res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    if (res != 0) {
        qDebug() << __FUNCTION__ << 1184 << "request ipinfo failed, res:" << res;
        return "";
    }
    while (!response.empty() && (response.back() == '\n' || response.back() == '\r' || response.back() == ' ')) {
        response.pop_back();
    }
    if (response.size() == 2 && response[0] >= 'A' && response[0] <= 'Z' && response[1] >= 'A' && response[1] <= 'Z') {
        qDebug() << __FUNCTION__ << 1197 << "detected country:" << QString::fromStdString(response);
        return response;
    }
    qDebug() << __FUNCTION__ << 1201 << "invalid country:" << QString::fromStdString(response);
    return "";
}

// COPY-ADDR: FIRMWAREEXE 0x000d8908
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi21startWifiNoNetMonitorEv
void WIFINAMESPACE::Wifi::startWifiNoNetMonitor()
{
    QMutexLocker locker(&m_40);
    if (m_44) {
        return;
    }
    pthread_t tid = 0;
    int ret = pthread_create(&tid, NULL, pthreadWifiNoNetMonitor, this);
    if (ret != 0) {
        qCritical() << __FUNCTION__ << 1253 << "create wifi no-net monitor pthread error, ret:" << ret;
        return;
    }
    m_44 = true;
    pthread_detach(tid);
}

// COPY-ADDR: FIRMWAREEXE 0x000d8acc
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi18doWifiNoNetMonitorEv
void WIFINAMESPACE::Wifi::doWifiNoNetMonitor()
{
    qDebug() << __FUNCTION__ << 1269 << "enter";
    while (true) {
        pthread_testcancel();
        if (!m_wifiStaRunning) {
            sleep(10);
            continue;
        }
        QString ssid = getCurConnect();
        if (ssid.isEmpty()) {
            sleep(10);
            continue;
        }
        bool netOk = (ping_net_address("8.8.8.8") == 0);
        qDebug() << __FUNCTION__ << 1289 << "ssid:" << ssid << " netOk:" << netOk;
        if (m_45 || m_46 != netOk) {
            m_46 = netOk;
            m_45 = false;
            emit sigWifiNoNet(!netOk);
        }
        static bool countryChecked = false;
        if (netOk && !countryChecked) {
            std::string current = getCountry();
            std::string urlCountry = getUrlCountry();
            qDebug() << __FUNCTION__ << 1302 << "current:" << QString::fromStdString(current) << " urlCountry:" << QString::fromStdString(urlCountry);
            if (urlCountry.empty()) {
                qDebug() << __FUNCTION__ << 1307 << "get url country empty, retry next time";
            } else if (current != urlCountry) {
                int ret = setCountry(urlCountry);
                qDebug() << __FUNCTION__ << 1310 << "setCountry ret:" << ret;
                if (ret == 0) {
                    countryChecked = true;
                } else {
                    qDebug() << __FUNCTION__ << 1314 << "set country failed, retry next time";
                }
            } else {
                qDebug() << __FUNCTION__ << 1317 << "country same, no need set";
                countryChecked = true;
            }
        }
        sleep(10);
    }
}

// COPY-ADDR: FIRMWAREEXE 0x000d91a8
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi13removeOldSsidEv
void WIFINAMESPACE::Wifi::removeOldSsid()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[DISABLED]") != std::string::npos) {
            char cmd[128];
            snprintf(cmd, sizeof(cmd), "wpa_cli disable_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, sizeof(cmd), "wpa_cli remove_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, sizeof(cmd), "wpa_cli save_config\n");
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
        }
    }
}

// COPY-ADDR: FIRMWAREEXE 0x000db41c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi4scanEv
// ADDRESS: FIRMWAREEXE 0x000d525c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi4scanERSt4listINS_9wifi_ap_tESaIS2_EE
int WIFINAMESPACE::Wifi::scan()
{
    QMutexLocker locker(&m_mutex);
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    m_scanResult.clear();
    std::string pidOut;
    if (exec_cmd_get_output("pidof wpa_supplicant", pidOut) != 0 || pidOut.empty()) {
        system("killall wpa_supplicant 2>/dev/null");
        system("wpa_supplicant -B -Dnl80211 -iwlan0 -c/etc/wpa_supplicant.conf");
        sleep(1);
        qDebug() << __FUNCTION__ << 511 << "wpa_supplicant started";
    }
    if (wpaScanResults(m_scanResult) != 0) {
        qCritical() << __FUNCTION__ << 515 << "wpa scan failed";
        emit emitScanFinished(-1);
        return -1;
    }
    emit emitScanFinished(m_scanResult.size());
    return 0;
}

bool WIFINAMESPACE::Wifi::wifiApStop()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 239 << "WifiApRunning=" << m_wifiApRunning;
    if (m_wifiApRunning) {
        system("killall hostapd");
        system("killall udhcpd");
        system("ifconfig wlan0 down");
        sync();
        m_wifiApRunning = false;
    }
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000d9308
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi10removeSsidE7QString

bool WIFINAMESPACE::Wifi::wifiStaStop()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 327 << "WifiStaRunning=" << m_wifiStaRunning;
    if (m_wifiStaRunning) {
        if (m_wifiThread) {
            pthread_cancel(m_wifiThread);
            pthread_join(m_wifiThread, NULL);
            m_wifiThread = 0;
        }
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread cancel";
        system("killall wpa_supplicant");
        system("killall wpa_cli");
        system("killall udhcpc");
        sync();
        m_wifiStaRunning = false;
    }
    return true;
}

// COPY-ADDR: removeSsid (0x000d9308/744) - out-of-line QDebug ctor/operator<< in full TU

int WIFINAMESPACE::Wifi::removeSsid(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after hotPointManager";
    for (int i = 0; i < m_savedList.size(); ++i) {
        QString cur = QString::fromStdString(m_savedList.at(i).ssid);
        qDebug() << __FUNCTION__ << cur << " will remove: " << ssid << " utf8: " << strToUtf_8(cur);
        if (cur == ssid) {
            char cmd[128];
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

// COPY-ADDR: FIRMWAREEXE 0x000d393c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi16getConfigCountryEv

QString WIFINAMESPACE::Wifi::getDisConnect()
{
    QString ssid;
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[CURRENT]", 0, 9) != std::string::npos) {
            ssid = QString::fromAscii(m_savedList.at(i).ssid.data(), m_savedList.at(i).ssid.size());
            break;
        }
    }
    HotPointManager();
    return ssid;
}

// COPY-ADDR: FIRMWAREEXE 0x000d628c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi20send_evt_delay_startEv
void WIFINAMESPACE::Wifi::send_evt_delay_start()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    emit evt_delay_start();
}

// COPY-ADDR: FIRMWAREEXE 0x000d3fe4
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi14slt_dhcp_checkEv
void WIFINAMESPACE::Wifi::slt_dhcp_check()
{
    qDebug() << "../source/common/Wifi.cpp" << "slt_dhcp_check";
    m_dhcpTimeout = true;
    system("killall udhcpc");
    sync();
    m_wifiTimer->stop();
}

// COPY-ADDR: FIRMWAREEXE 0x000d5ea0
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi23send_evt_wificonnectingE7QString
void WIFINAMESPACE::Wifi::send_evt_wificonnecting(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << ssid;
}

// COPY-ADDR: FIRMWAREEXE 0x000d6140
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi27send_evt_wificonnect_failedE7QString
void WIFINAMESPACE::Wifi::send_evt_wificonnect_failed(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    emit evt_wificonnect_failed(ssid);
}

// COPY-ADDR: FIRMWAREEXE 0x000d6394
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi23send_evt_wifidisconnectE7QString
void WIFINAMESPACE::Wifi::send_evt_wifidisconnect(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << ssid;
    emit evt_wifidisconnect(ssid);
}

// COPY-ADDR: FIRMWAREEXE 0x000d5fcc
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi28send_evt_wificonnect_successE7QString
void WIFINAMESPACE::Wifi::send_evt_wificonnect_success(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << ssid;
    sleep(3);
    emit evt_wificonnect_success(ssid);
}

// COPY-ADDR: wifiApStop (0x000d4104/416) - mixed inline/out-of-line QDebug::operator<<

} // close ns if needed
// COPY-ADDR: FIRMWAREEXE 0x000d7e78
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi10getCountryEv
std::string WIFINAMESPACE::Wifi::getCountry()
{
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s get country", m_0c.c_str());
    std::string output;
    if (exec_cmd_get_output(cmd, output) != 0) {
        return "";
    }
    std::string line;
    std::istringstream iss(output);
    if (std::getline(iss, line, '\n')) {
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
            line.pop_back();
        }
    }
    if (line.empty() || line == "FAIL") {
        return "";
    }
    qDebug() << __FUNCTION__ << 1140 << "country:" << QString::fromStdString(line);
    return line;
}

QString strToUtf_8(const QString &s);
void restartWifiDevice();
namespace WIFINAMESPACE {
// COPY-ADDR: FIRMWAREEXE 0x000d4a6c
// COPY-SYM: _ZN13WIFINAMESPACE4Wifi16parseScanResultsERK7QStringRSt4listINS_9wifi_ap_tESaIS4_EE
void Wifi::parseScanResults(const QString &output, std::list<wifi_ap_t> &results)
{
    results.clear();
    if (output.isEmpty()) {
        qWarning() << __func__ << 600 << "scan_results empty";
        return;
    }

    const QStringList lines = output.split(QChar('\n'));
    for (auto entry = lines.constBegin(); entry != lines.constEnd(); ++entry) {
        QString line = *entry;
        if (line.endsWith(QChar('\r')))
            line.chop(1);

        const QString trimmed = line.trimmed();
        if (trimmed.isEmpty() || trimmed.startsWith(">") || trimmed.startsWith("<"))
            continue;
        if (trimmed.startsWith("bssid / frequency"))
            continue;

        const int flagsStart = line.indexOf(QChar('['));
        if (flagsStart <= 0)
            continue;

        const QString prefix = line.left(flagsStart).trimmed();
        const QStringList fields = prefix.split(QRegExp("\\s+"));
        if (fields.size() < 3)
            continue;

        const int dbm = fields.at(2).toInt();
        QRegExp flagsPattern("(\\[[^\\]]*\\])+");
        const int flagsLength = flagsPattern.indexIn(line, flagsStart) == flagsStart
            ? flagsPattern.matchedLength() : 0;
        const QString flags = line.mid(flagsStart, flagsLength);
        QString ssid = line.mid(flagsStart + flagsLength);
        if (ssid.startsWith(QChar('\t')))
            ssid = ssid.mid(1);

        if (ssid.trimmed().isEmpty() || ssid.contains("\\x00"))
            continue;

        wifi_ap_t ap;
        ap.ssid = strToUtf_8(ssid).toStdString();
        ap.quality = static_cast<int>(static_cast<unsigned>(dbm) + 100u);
        if (ap.quality < 0)
            ap.quality = 0;
        else if (ap.quality > 100)
            ap.quality = 100;
        if (flags.contains("EAP") || flags.contains("802.1X"))
            ap.s_1.assign("802.1X", 6);
        else if (flags.contains("WPA2"))
            ap.s_1.assign("WPA2", 4);
        else if (flags.contains("WPA"))
            ap.s_1 = "WPA";
        else
            ap.s_1 = "none";

        qDebug() << __func__ << 677 << "SSid:" << QString::fromStdString(ap.ssid)
                 << " quality:" << ap.quality << " auth:" << QString::fromStdString(ap.s_1);
        results.push_back(ap);
    }

    results.sort(compare_dbm());
    std::list<wifi_ap_t> unique;
    for (const wifi_ap_t &ap : results) {
        auto existing = unique.begin();
        for (; existing != unique.end(); ++existing) {
            if (existing->ssid == ap.ssid)
                break;
        }
        if (__builtin_expect(existing == unique.end(), true))
            unique.push_back(ap);
    }
    results.assign(unique.begin(), unique.end());
}

void Wifi::getScanResult(std::list<wifi_ap_t> &result)
{
    QMutexLocker locker(&m_mutex);
    result = m_scanResult;
}

int Wifi::scan(std::list<wifi_ap_t> &aps)
{
    QMutexLocker locker(&m_mutex);
    qDebug() << "../source/common/Wifi.cpp" << __func__;

    QString result;
    result.clear();
    aps.clear();

    unsigned int ret = access(m_08.c_str(), X_OK);
    if (ret != 0) {
        qCritical() << "../source/common/Wifi.cpp" << __func__ << 717;
        return -1;
    }

    char cmd[256];
    char buf[4096];
    for (int retry = 0; retry < 3; ++retry) {
        bzero(cmd, sizeof(cmd));
        bzero(buf, sizeof(buf));
        sprintf(cmd, "%s %s scan", m_08.c_str(), m_0c.c_str());
        FILE *fp = popen(cmd, "r");
        if (!fp) {
            qCritical() << "../source/common/Wifi.cpp" << __func__ << 730;
            return -2;
        }
        while (!feof(fp)) {
            size_t n = fread(buf, 1, sizeof(buf), fp);
            if (ferror(fp)) {
                qCritical() << "../source/common/Wifi.cpp" << __func__ << 737;
                return -3;
            }
            buf[n] = '\0';
            result += buf;
        }
        pclose(fp);
        if (!result.isEmpty())
            break;
        sleep(1);
    }

    QStringList cells = result.split(QRegExp("Cell \\d+"), QString::SkipEmptyParts);
    QRegExp rxEssid("ESSID:\\s*\"(.+)\"\n");
    QRegExp rxSignal("Signal level=\\s*([\\.\\-\\d]+)");
    QRegExp rxAuth("Authentication Suites[^:]*:\\s*([^\\n]+)");
    QRegExp rxEap("(802.1X)");

    QString ssid;
    for (QStringList::const_iterator cit = cells.constBegin(); cit != cells.constEnd(); ++cit) {
        wifi_ap_t ap;
        const QString &cell = *cit;
        if (rxEssid.indexIn(cell) == -1) continue;
        ssid = rxEssid.cap(1);
        if (ssid == QString("")) continue;
        {
            {
                ap.ssid = strToUtf_8(ssid).toStdString();
                if (rxSignal.indexIn(cell) != -1)
                    ap.quality = rxSignal.cap(1).toInt();
                else
                    ap.quality = 30;
                if (rxEap.indexIn(cell) != -1)
                    ap.s_1 = rxEap.cap(1).trimmed().toStdString();
                else if (rxAuth.indexIn(cell) != -1)
                    ap.s_1 = rxAuth.cap(1).trimmed().toStdString();
                else
                    ap.s_1 = "none";

                qDebug() << "../source/common/Wifi.cpp"
                         << "SSid:" << QString().fromStdString(ap.ssid)
                         << " dbm:" << ap.quality
                         << "auth : " << QString::fromStdString(ap.s_1);
                aps.push_back(ap);
            }
        }
    }

    aps.sort(compare_dbm());

    std::list<wifi_ap_t> uniqueAps;
    wifi_ap_t ap2;
    uniqueAps.clear();
    for (std::list<wifi_ap_t>::iterator it = aps.begin(); it != aps.end(); ++it) {
        QString curSsid(it->ssid.c_str());
        bool exists = false;
        for (std::list<wifi_ap_t>::iterator it2 = uniqueAps.begin(); it2 != uniqueAps.end(); ++it2) {
            QString s(it2->ssid.c_str());
            if (s == curSsid) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            ap2.ssid = it->ssid;
            ap2.quality = it->quality;
            ap2.s_1 = it->s_1;
            uniqueAps.push_back(ap2);
        }
    }
    aps.clear();
    aps.assign(uniqueAps.begin(), uniqueAps.end());

    qDebug() << __func__ << "wifi aps.size: " << aps.size();
    if (aps.size() == 0) {
        restartWifiDevice();
        system("ifconfig wlan0 down");
        system("ifconfig wlan0 up");
        qDebug() << "../source/common/Wifi.cpp" << __func__ << "scan is empty";
    } else {
        qDebug() << "../source/common/Wifi.cpp" << __func__ << "scan is not empty";
    }
    return ret;
}


// UNPROMOTED-CTX: keep QMutex::unlockInline and list helpers out-of-line.

// ADDRESS: FIRMWAREEXE 0x000d6504
// SYMBOL: _ZN13WIFINAMESPACE4Wifi15HotPointManagerEv
int Wifi::HotPointManager()
{
    QMutexLocker locker(&m_3c);
#line 874
    qDebug() << "../source/common/Wifi.cpp" << __func__ << __LINE__ << "WifiStaRunning=" << m_wifiStaRunning;
    if (!m_wifiStaRunning)
        return -1;

    FILE *fp = popen("wpa_cli list_networks", "r");
    if (!fp) {
        std::cout << "popen error: " << strerror(errno) << std::endl;
        return -2;
    }

    char buf[4096];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            std::cout << "fread error: " << strerror(errno) << std::endl;
            return -3;
        }
        buf[n] = '\0';
    }
    pclose(fp);

    m_savedList.clear();

    std::string line;
    std::istringstream iss(buf);
    while (std::getline(iss, line, '\n')) {
        if (line.empty() || line.at(0) < '0' || line.at(0) > '9') continue;
        QStringList fields = QString::fromStdString(line).split('\t', QString::KeepEmptyParts);
        if (fields.size() <= 3) continue;
        {
            {
                wifi_ap_t ap;
                ap.ssid = strToUtf_8(fields.at(1)).toStdString();
                ap.s_2 = fields.last().trimmed().toStdString();
                ap.id = fields.at(0).trimmed().toInt();
                m_savedList.append(ap);
                if (QString::fromStdString(ap.ssid) == m_requestedSsid &&
                    ap.s_2.find("TEMP-DISABLED") != std::string::npos) {
                    m_authFailed = true;
                }
#line 925
                qDebug() << __func__ << __LINE__
                         << QString().fromStdString(ap.ssid)
                         << QString().fromStdString(ap.s_2);
            }
        }
    }
    return 0;
}


// UNPROMOTED-CTX: keep list helpers and QMutex::unlockInline out-of-line as in stock Wifi.cpp TU.

void *Wifi_Monite(void *arg)
{
    Wifi *wifi = static_cast<Wifi *>(arg);
    qDebug() << "../source/common/Wifi.cpp" << __func__;
    FILE *stream = popen("wpa_cli -a /bin/wifi_reconnect -i wlan0", "r");
    if (!stream) {
        qDebug("wpa_cli -a /bin/wifi_reconnect -i wlan0  exec error\n");
        return nullptr;
    }

    const int fd = fileno(stream);
    char buffer[256];
    for (;;) {
        pthread_testcancel();
        pollfd request;
        request.fd = fd;
        request.events = POLLIN;
        request.revents = 0;
        const int result = poll(&request, 1, 1000);

        if (result == 0) {
            if (wifi->m_connectTimeout >= 0 && --wifi->m_connectTimeout == -1) {
                qDebug() << "../source/common/Wifi.cpp" << __func__ << " connect time out";
                wifi->m_connectionFinished = true;
                wifi->send_evt_wificonnect_failed(wifi->m_requestedSsid);
                wifi->HotPointManager();
                const bool authFailed = wifi->m_authFailed;
                qDebug() << __func__ << 95 << "ssid:" << wifi->m_requestedSsid
                            << "authFailed:" << authFailed;
                if (authFailed) {
                    wifi->removeSsid(wifi->m_requestedSsid);
                }
                wifi->wifiAutoConnect();
            }
            continue;
        } else if (__builtin_expect(result > 0, 1)) {
            if (__builtin_expect(!(request.revents & POLLIN), 0)) {
                continue;
            }
        } else {
            qCritical() << "../source/common/Wifi.cpp" << __func__ << 173 << "poll error.";
            continue;
        }

        const ssize_t count = read(fd, buffer, 256);
        if (count < 0) {
            if (errno != EINTR) {
                qDebug("popen read failed\n");
            }
            continue;
        }
        buffer[count] = '\0';
        qDebug("buf=%s", buffer);

        if (__builtin_expect(strstr(buffer, "connection established") != nullptr, 1)) {
            wifi->send_evt_delay_start();
            const QString ssid = wifi->getCurConnect();
            wifi->m_currentSsid = ssid;
            wifi->send_evt_wificonnecting(ssid);
            wifi->m_connectTimeout = -1;
            wifi->m_dhcpTimeout = false;
            std::system("udhcpc -i wlan0");
            sync();

            if (!wifi->m_dhcpTimeout) {
                wifi->send_evt_wificonnect_success(wifi->getCurConnect());
            } else {
                qDebug() << "../source/common/Wifi.cpp" << __func__ << " connection established is error";
                wifi->send_evt_wificonnect_failed(ssid);
                if (wifi->m_currentSsid != ssid) {
                    wifi->wifiAutoConnect();
                }
            }
            wifi->m_connectionFinished = true;
        } else if (strstr(buffer, "connection lost")) {
            wifi->send_evt_wifidisconnect(wifi->getDisConnect());
        }
    }
}


int Wifi::wifiConnect(WifiInfo &info)
{
    if (!m_wifiStaRunning)
        return -1;

    MainWindow::instMainWindow->setMainJustNetworkIp("");
    HotPointManager();
    m_currentSsid = getCurConnect();

    char cmd[128];
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).ssid == info.ssid().toStdString()) {
            if (m_savedList.at(i).s_2.find("[CURRENT]") != std::string::npos) {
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


// UNPROMOTED-CTX: keep std::operator+(const char*, const std::string&) out-of-line
// and model sibling QString usage in Wifi.cpp so ipa-inline matches stock cutoff.

static int waitWlanReady(const std::string &iface, int timeoutMs, int intervalMs)
{
    bool ifaceSeen = false;
    for (int waited = 0; waited < timeoutMs; waited += intervalMs) {
        if (access(("/sys/class/net/" + iface).c_str(), F_OK) == 0) {
            ifaceSeen = true;
            std::string cmd = "wpa_cli -i " + iface + " status 2>/dev/null";
            FILE *fp = popen(cmd.c_str(), "r");
            if (fp != nullptr) {
                char buf[256];
                std::string output;
                while (fgets(buf, sizeof(buf), fp) != nullptr)
                    output += buf;
                pclose(fp);
                if (!output.empty()) {
#line 417
                    qDebug() << __func__ << __LINE__ << "wlan ready, waited:" << waited << "ms";
                    return 0;
                }
            }
        }
        usleep(intervalMs * 1000);
    }
#line 425
    qWarning() << __func__ << __LINE__ << "wlan ready timeout:" << QString::fromStdString(iface)
               << "ifaceSeen:" << ifaceSeen;
    return ifaceSeen ? 2 : 1;
}


static bool waitScanResultsEvent(const std::string &iface, int timeoutMs)
{
    QProcess proc;
    QStringList args;
    args << "-i" << QString::fromStdString(iface);
    proc.start("wpa_cli", args);
    if (!proc.waitForStarted(3000)) {
#line 438
        qCritical() << __func__ << __LINE__ << "wpa_cli start failed";
        return false;
    }

    proc.write("scan\n");
    if (!proc.waitForBytesWritten(2000)) {
#line 445
        qCritical() << __func__ << __LINE__ << "write scan failed";
        proc.kill();
        proc.waitForFinished(1000);
        return false;
    }

    QByteArray buf;
    qint64 waited = 0;
    while (waited < timeoutMs) {
        if (proc.waitForReadyRead(200)) {
            buf.append(proc.readAll());
            if (buf.indexOf("CTRL-EVENT-SCAN-RESULTS") != -1) {
#line 458
                qDebug() << __func__ << __LINE__ << "scan results event ok, waited:"
                         << waited << "ms";
                proc.write("quit\n");
                proc.waitForFinished(1000);
                return true;
            }
        }
        waited += 200;
    }

#line 467
    qWarning() << __func__ << __LINE__ << "wait scan results event timeout";
    proc.kill();
    proc.waitForFinished(1000);
    return false;
}

// COPY-ADDR: FIRMWAREEXE 0x000da798
// COPY-SYM: _ZN13WIFINAMESPACEL16runWpaScanRoundsERKSsi.constprop.10
static bool runWpaScanRounds(const std::string &iface, int maxRounds)
{
    bool ok = false;
    for (int round = 0; round < maxRounds; ++round) {
        if (round == 0) {
            std::system(("wpa_cli -i " + iface + " bss_flush 0").c_str());
            sleep(1);
        }
        if (waitScanResultsEvent(iface, 10000)) {
            ok = true;
        } else {
#line 488
            qWarning() << __func__ << __LINE__ << "wait scan event failed, round:" << round;
            if (round < maxRounds - 1)
                sleep(2);
        }
        sleep(1);
    }
    return ok;
}


int Wifi::wpaScanResults(std::list<wifi_ap_t> &results)
{
    results.clear();
    const std::string interfaceName = m_08.empty() ? "wlan0" : m_08;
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

namespace WIFINAMESPACE {
int Wifi::exec_cmd_get_output(const std::string &cmd, std::string &output)
{
    output.clear();
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        qDebug() << __func__ << 964 << "popen failed:" << strerror(errno);
        return -1;
    }
    char buf[256];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf) - 1, fp)) > 0) {
        buf[n] = '\0';
        output += buf;
    }
    int ret = pclose(fp);
    if (ret != 0) {
        qDebug() << __func__ << 977 << "pclose ret:" << ret;
        return -1;
    }
    while (!output.empty() && (output.back() == '\n' || output.back() == '\r')) {
        output.erase(output.size() - 1, 1);
    }
    return 0;
}
void *pthreadWifiNoNetMonitor(void *arg)
{
    if (arg)
        static_cast<Wifi *>(arg)->doWifiNoNetMonitor();
    return nullptr;
}
void *pthreadScanWifi(void *arg)
{
    static_cast<Wifi *>(arg)->scan();
    return nullptr;
}
} // namespace WIFINAMESPACE

void WIFINAMESPACE::Wifi::checkAndSetWifiCountry()
{
    startWifiNoNetMonitor();
}
