#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <poll.h>
#include <pthread.h>
#include <unistd.h>

namespace WIFINAMESPACE {

class Wifi : public QObject {
    unsigned char padToDhcpTimeout[0x12 - sizeof(QObject)];

public:
    bool m_dhcpTimeout;
    bool m_connectionFinished;
    pthread_t m_wifiThread;
    int m_connectTimeout;
    bool m_authFailed;
    QString m_requestedSsid;
    QString m_currentSsid;

    int HotPointManager();
    int wifiAutoConnect();
    int removeSsid(QString ssid);
    QString getCurConnect();
    QString getDisConnect();
    void send_evt_delay_start();
    void send_evt_wificonnecting(QString ssid);
    void send_evt_wificonnect_success(QString ssid);
    void send_evt_wificonnect_failed(QString ssid);
    void send_evt_wifidisconnect(QString ssid);
};

static const char *__attribute__((used)) s_rodata_anchor_wm() { return __func__; }

// Draft for 0x000d95f0 (_ZN13WIFINAMESPACE11Wifi_MoniteEPv)
// Best verified: NEAR_MATCHING 1114/1440 B (472/472 insns, pref=353/472, exact
// call multiset 87/87) with:
//   -Iinclude/qt_outline_overrides -DREBREW_OUTLINE_QDEBUG_DTOR
//   -DREBREW_OUTLINE_QDEBUG_STR ... -fno-inline-functions-called-once
//   --param=large-unit-insns=100 --param=inline-unit-growth=36
// Remaining diff: 3 maybeSpace() stubs for line-95 qDebug() sit at +0x50a
// instead of +0x43e (before poll error.).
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
        } else if (result > 0) {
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

} // namespace WIFINAMESPACE
