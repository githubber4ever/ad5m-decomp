#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

#include <cstdlib>
#include <string>
#include <unistd.h>

// Keep the log function name in the read-only data pool.
static const char *__attribute__((used)) ntpLogAnchor() { return __func__; }

class MainWindow : public QMainWindow {
    unsigned char padToTimezoneFlag[0x1f9 - sizeof(QMainWindow)];
    bool m_timezoneSet;

public:
    std::string getUrlTimezone();
    bool setSystemTimezone(const std::string &timezone);
    bool syncSystemTimeByNtpClient();
};

// ADDRESS: FIRMWAREEXE 0x0004edd4
// SYMBOL: _ZN10MainWindow25syncSystemTimeByNtpClientEv
// DEMANGLED: MainWindow::syncSystemTimeByNtpClient()
bool MainWindow::syncSystemTimeByNtpClient()
{
    int attempt = 0;
    do {
        qDebug() << "\n======== NTP 对时 第" << ++attempt << "次尝试 ========";
        const QDateTime before = QDateTime::currentDateTime();
        qDebug() << "对时前:" << before.toString("yyyy-MM-dd hh:mm:ss");
        std::system("/opt/ntpclient -s -h pool.ntp.org -p 123");
        sleep(1);
        const QDateTime after = QDateTime::currentDateTime();
        qDebug() << "对时后:" << after.toString("yyyy-MM-dd hh:mm:ss");

        if (after.isValid() && after.date().year() >= 2021) {
            qDebug() << "✅ NTP 对时【真正成功】！";
            if (!m_timezoneSet) {
                const std::string timezone = getUrlTimezone();
                if (!timezone.empty()) {
                    if (setSystemTimezone(timezone)) {
                        m_timezoneSet = true;
                        qDebug() << __func__ << 2062 << "timezone set success:" << QString::fromStdString(timezone);
                    } else {
                        qDebug() << __func__ << 2064 << "timezone set failed:" << QString::fromStdString(timezone);
                    }
                } else {
                    qDebug() << __func__ << 2067 << "get timezone from ipinfo failed";
                }
            }
            return true;
        }

        qDebug() << "❌ 本次失败，等待重试...";
        usleep(2000000);
    } while (attempt != 5);

    qDebug() << "\n❌ NTP 全部" << 5 << "次重试均失败！";
    return false;
}
