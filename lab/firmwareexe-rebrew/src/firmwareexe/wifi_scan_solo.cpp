// Draft for 0x000d525c (_ZN13WIFINAMESPACE4Wifi4scanERSt4listINS_9wifi_ap_tESaIS2_EE)

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <string>
#include <strings.h>
#include <unistd.h>

extern QString strToUtf_8(const QString &s);
extern void restartWifiDevice();

namespace WIFINAMESPACE {

struct wifi_ap_t {
    std::string ssid;
    int id;
    int dbm;
    std::string auth;
    std::string flags;
};

struct compare_dbm {
    bool operator()(const wifi_ap_t &a, const wifi_ap_t &b) const {
        return a.dbm > b.dbm;
    }
};

static const char *__attribute__((used)) s_rodata_anchor_scan() {
    return __func__;
}

class Wifi {
    unsigned char pad00[0x08];
    const char *m_iwlistCmd;
    const char *m_iface;
    unsigned char pad10[0x30 - 0x10];
    QMutex m_mutex;

public:
    int scan(std::list<wifi_ap_t> &aps);
};

int Wifi::scan(std::list<wifi_ap_t> &aps)
{
    QMutexLocker locker(&m_mutex);
    qDebug() << "../source/common/Wifi.cpp" << __func__;

    QString result;
    result.clear();
    aps.clear();

    int ret = access(m_iwlistCmd, X_OK);
    if (ret != 0) {
        qCritical() << "../source/common/Wifi.cpp" << __func__ << 717;
        return -1;
    }

    char cmd[256];
    char buf[4096];
    for (int retry = 0; retry < 3; ++retry) {
        bzero(cmd, sizeof(cmd));
        bzero(buf, sizeof(buf));
        sprintf(cmd, "%s %s scan", m_iwlistCmd, m_iface);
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
    wifi_ap_t ap;
    for (int i = 0; i < cells.size(); ++i) {
        const QString &cell = cells.at(i);
        if (rxEssid.indexIn(cell) != -1) {
            ssid = rxEssid.cap(1);
            if (ssid != QString("")) {
                ap.ssid = strToUtf_8(ssid).toStdString();
                if (rxSignal.indexIn(cell) != -1)
                    ap.dbm = rxSignal.cap(1).toInt();
                else
                    ap.dbm = 30;
                if (rxEap.indexIn(cell) != -1)
                    ap.auth = rxEap.cap(1).trimmed().toStdString();
                else if (rxAuth.indexIn(cell) != -1)
                    ap.auth = rxAuth.cap(1).trimmed().toStdString();
                else
                    ap.auth = "none";

                qDebug() << "../source/common/Wifi.cpp"
                         << "SSid:" << QString().fromStdString(ap.ssid)
                         << " dbm:" << ap.dbm
                         << "auth : " << QString::fromStdString(ap.auth);
                aps.push_back(ap);
            }
        }
    }

    aps.sort(compare_dbm());

    std::list<wifi_ap_t> uniqueAps;
    uniqueAps.clear();
    for (std::list<wifi_ap_t>::iterator it = aps.begin(); it != aps.end(); ++it) {
        bool exists = false;
        for (std::list<wifi_ap_t>::iterator it2 = uniqueAps.begin(); it2 != uniqueAps.end(); ++it2) {
            if (QString(it2->ssid.c_str()) == QString(it->ssid.c_str())) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            ap.ssid = it->ssid;
            ap.dbm = it->dbm;
            ap.auth = it->auth;
            uniqueAps.push_back(ap);
        }
    }
    aps.clear();
    aps.assign(uniqueAps.begin(), uniqueAps.end());

    qDebug() << __func__ << "wifi aps.size: " << aps.size();
    if (!aps.empty()) {
        qDebug() << "../source/common/Wifi.cpp" << __func__ << "scan is not empty";
    } else {
        restartWifiDevice();
        system("ifconfig wlan0 down");
        system("ifconfig wlan0 up");
        qDebug() << "../source/common/Wifi.cpp" << __func__ << "scan is empty";
    }
    return ret;
}

} // namespace WIFINAMESPACE

extern template QList<QString>::~QList();
extern template void std::list<WIFINAMESPACE::wifi_ap_t>::sort(WIFINAMESPACE::compare_dbm);


// UNPROMOTED-CTX: keep QMutex::unlockInline and list helpers out-of-line.
void _ctx_scan_helpers(std::list<WIFINAMESPACE::wifi_ap_t> &a, QMutex &m)
{
    a.sort(WIFINAMESPACE::compare_dbm());
    QMutexLocker locker(&m);
}
