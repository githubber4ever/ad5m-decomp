// Draft for 0x000d95f0 (_ZN13WIFINAMESPACE11Wifi_MoniteEPv)
#include <errno.h>
#include <poll.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_wm() { return __func__; }

namespace WIFINAMESPACE {

class Wifi : public QObject {
public:
    std::string m_08;      // +0x08
    std::string m_0c;      // +0x0c
    bool m_wifiStaRunning; // +0x10
    bool m_wifiApRunning;  // +0x11
    bool m_dhcpTimeout;    // +0x12
    bool m_13;             // +0x13
    pthread_t m_wifiThread;// +0x14
    int m_18;              // +0x18
    bool m_1c;             // +0x1c
    QString m_20;          // +0x20
    QString m_24;          // +0x24

    int HotPointManager();
    QString getCurConnect();
    QString getDisConnect();
    int wifiAutoConnect();
    void removeSsid(QString ssid);
    void send_evt_delay_start();
    void send_evt_wificonnecting(QString ssid);
    void send_evt_wifidisconnect(QString ssid);
    void send_evt_wificonnect_failed(QString ssid);
    void send_evt_wificonnect_success(QString ssid);
};

void *Wifi_Monite(void *arg)
{
    Wifi *wifi = (Wifi *)arg;
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;

    FILE *fp = popen("wpa_cli -a /bin/wifi_reconnect -i wlan0", "r");
    if (!fp) {
        qDebug("wpa_cli -a /bin/wifi_reconnect -i wlan0  exec error\n");
        return NULL;
    }

    int fd = fileno(fp);
    struct pollfd pfd;
    char buf[1024];
    int timeoutCount = 0;
    bool authFailed = false;
    QString curSsid;

    while (1) {
        pthread_testcancel();
        pfd.fd = fd;
        pfd.events = POLLIN;
        pfd.revents = 0;

        int ret = poll(&pfd, 1, 5000);
        if (ret == 0) {
            if (timeoutCount > 0) {
                ++timeoutCount;
                if (timeoutCount > 6) {
                    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << " connect time out";
                    wifi->send_evt_wificonnect_failed(curSsid);
                    wifi->HotPointManager();
                    qDebug() << __FUNCTION__ << "ssid:" << curSsid << "authFailed:" << authFailed;
                    wifi->removeSsid(curSsid);
                    wifi->wifiAutoConnect();
                    timeoutCount = 0;
                    authFailed = false;
                }
            }
            continue;
        }
        if (ret < 0) {
            qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "poll error." << errno;
            continue;
        }

        if (pfd.revents & POLLIN) {
            memset(buf, 0, sizeof(buf));
            int n = read(fd, buf, sizeof(buf) - 1);
            if (n <= 0) {
                qDebug("popen read failed\n");
                continue;
            }
            qDebug("buf=%s", buf);

            if (strstr(buf, "connection established")) {
                wifi->send_evt_delay_start();
                QString ssid = wifi->getCurConnect();
                curSsid = ssid;
                wifi->send_evt_wificonnecting(ssid);
                timeoutCount = 1;
                authFailed = false;

                if (system("udhcpc -i wlan0") == 0) {
                    sync();
                    wifi->send_evt_wificonnect_success(wifi->getCurConnect());
                    timeoutCount = 0;
                } else {
                    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << " connection established is error";
                    wifi->send_evt_wificonnect_failed(curSsid);
                    if (curSsid == wifi->m_20) {
                        wifi->wifiAutoConnect();
                    }
                    timeoutCount = 0;
                }
            } else if (strstr(buf, "connection lost")) {
                wifi->send_evt_wifidisconnect(wifi->getDisConnect());
            }
        }
    }
    return NULL;
}

} // namespace WIFINAMESPACE
