// Draft for 0x000d6504 (_ZN13WIFINAMESPACE4Wifi15HotPointManagerEv)

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

extern QString strToUtf_8(const QString &s);

namespace WIFINAMESPACE {

struct wifi_ap_t {
    std::string ssid;
    int id;
    int signal;
    std::string bssid;
    std::string flags;
};

static const char *__attribute__((used)) s_rodata_anchor_hpm() {
    return __func__;
}

class Wifi {
    unsigned char pad00[0x10];
    bool m_staRunning;
    unsigned char pad11[0x1c - 0x11];
    bool m_authFailed;
    unsigned char pad1d[0x20 - 0x1d];
    QString m_requestedSsid;
    unsigned char pad24[0x28 - 0x24];
    QList<wifi_ap_t> m_savedList;
    unsigned char pad2c[0x3c - 0x2c];
    QMutex m_mutex;

public:
    int HotPointManager();
};

int Wifi::HotPointManager()
{
    QMutexLocker locker(&m_mutex);
#line 874
    qDebug() << "../source/common/Wifi.cpp" << __func__ << __LINE__ << "WifiStaRunning=" << m_staRunning;
    if (!m_staRunning)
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

    m_savedList = QList<wifi_ap_t>();

    std::string line;
    std::istringstream iss(buf);
    while (std::getline(iss, line)) {
        if (!line.empty() && line.at(0) >= '0' && line.at(0) <= '9') {
            QStringList fields = QString::fromStdString(line).split('\t', QString::SkipEmptyParts);
            if (fields.size() > 3) {
                wifi_ap_t ap;
                ap.ssid = strToUtf_8(fields.at(1)).toStdString();
                ap.flags = fields.last().trimmed().toStdString();
                ap.id = fields.at(0).trimmed().toInt();
                m_savedList.append(ap);
                if (QString::fromStdString(ap.ssid) == m_requestedSsid &&
                    ap.flags.find("TEMP-DISABLED") != std::string::npos) {
                    m_authFailed = true;
                }
#line 925
                qDebug() << __func__ << __LINE__
                         << QString().fromStdString(ap.ssid)
                         << QString().fromStdString(ap.flags);
            }
        }
    }
    return 0;
}

} // namespace WIFINAMESPACE

// UNPROMOTED-CTX: keep list helpers and QMutex::unlockInline out-of-line as in stock Wifi.cpp TU.
void _ctx_hpm_helpers(QList<WIFINAMESPACE::wifi_ap_t> &l, const WIFINAMESPACE::wifi_ap_t &ap,
                      QStringList &sl, QMutex &m)
{
    l.append(ap);
    QMutexLocker locker(&m);
    (void)sl.last();
}
