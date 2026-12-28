#include <atomic>
#include <pthread.h>
#include <unistd.h>

#include <QtCore/QDebug>

namespace WIFINAMESPACE {
class Wifi {
public:
    void checkAndSetWifiCountry();
};
}

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char reserved[0x1b0];
    WIFINAMESPACE::Wifi *m_wifi;
};

class AppClient {
public:
    char reserved[0x26c];
    std::atomic<bool> m_regStop;
    std::atomic<bool> m_regReset;
    int appRegisterPrinter();
    void registerTimeOut();
};

static const char *__attribute__((used)) registrationLogAnchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001bbd94
// SYMBOL: _Z12appRegThreadPv
void *appRegThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    qDebug() << __FUNCTION__ << "注册线程启动";
    int retryCount = 0;
    bool timedOut = false;
    while (!client->m_regStop.load()) {
        if (client->appRegisterPrinter() >= 0) {
            qDebug() << __FUNCTION__ << "注册成功，线程退出";
            if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_wifi) {
                MainWindow::instMainWindow->m_wifi->checkAndSetWifiCountry();
            }
            break;
        }
        const int delaySteps = retryCount < 31 ? 50 : 600;
        retryCount++;
        if (retryCount > 30 && !timedOut) {
            // Keep the one-time timeout out of the retry loop fallthrough.
        timeout: __attribute__((cold));
            timedOut = true;
            client->registerTimeOut();
        }
        for (int i = 0; i < delaySteps && !client->m_regStop.load(); i++) {
            usleep(100000);
            if (client->m_regReset.load()) {
                retryCount = 0;
                timedOut = false;
                client->m_regReset.store(false);
            }
        }
    }
    client->m_regReset.store(false);
    client->m_regStop.store(false);
    pthread_exit(nullptr);
}
