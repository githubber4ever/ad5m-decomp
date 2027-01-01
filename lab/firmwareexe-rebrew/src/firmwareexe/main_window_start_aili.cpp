// Draft for 0x0004f4b4 (_ZN10MainWindow13startAiliLiveEv)
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) s_rodata_anchor_sal() { return __func__; }

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow : public QMainWindow {
public:
    uint8_t pad[0x15c - sizeof(QMainWindow)];
    QString m_pushUrl;       // +0x15c
    QString m_streamAddr;    // +0x160
    QString m_hlsStreamAddr; // +0x164
    QMutex m_ailiMutex;      // +0x168

    void startAiliLive();
};

void MainWindow::startAiliLive() {
    QString model = "Adventurer5Mpro";
    std::string serial = getConfigFile()->configFile()->getPrinterSerialNumber();
    if (serial.empty()) {
        qCritical() << __func__ << 2131 << "serial number empty, skip";
        return;
    }
    QMutexLocker locker(&m_ailiMutex);
    m_pushUrl = "rtmp://livepush.flashforge.com/" + model + "/" + QString::fromStdString(serial);
    m_streamAddr = "rtmp://liveplay.flashforge.com/" + model + "/" + QString::fromStdString(serial);
    m_hlsStreamAddr = "http://liveplay.flashforge.com/" + model + "/" + QString::fromStdString(serial) + ".m3u8";
    qDebug() << "../source/mainWindow.cpp" << __func__ << "pushUrl: " << m_pushUrl;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "hlsUrl: " << m_hlsStreamAddr;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "playUrl: " << m_streamAddr;
}
