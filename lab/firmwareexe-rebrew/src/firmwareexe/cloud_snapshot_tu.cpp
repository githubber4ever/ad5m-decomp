// Draft for 0x0010a090 (_Z15snapShotPicturePvRSs)
#include <stdint.h>
#include <unistd.h>

#include <functional>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_ssp() { return __func__; }

struct PrinterInfo {
    std::string s00;
    std::string s04;
    std::string s08;
    std::string s0c;
    std::string s10;
    std::string s14;
    std::string s18;
    std::string s1c;
    int w20;
    int w24;
    std::string s28;
    std::string s2c;
};

class Config {
public:
    bool getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

namespace ffsdk {
class FileManager {
public:
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &cb);
};
} // namespace ffsdk

class CloudClient {
public:
    void getConnectionStatus(bool &status);
};

class FlashClient : public QObject {
public:
    bool m_isStart;             // +0x08
    bool m_isRegistered;        // +0x09
    uint8_t m_pad0a[2];         // +0x0a..+0x0b
    std::string m_url;          // +0x0c
    CloudClient *m_cloudClient; // +0x10
    std::string m_dataPath;     // +0x14
    pthread_t m_printThread;    // +0x18
    pthread_t m_regThread;      // +0x1c
    PrinterInfo m_printerInfo;  // +0x20..+0x4f
};

void snapShotPicture(void *arg, std::string &picPath) {
    qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    FlashClient *client = (FlashClient *)arg;
    bool bCamera = getConfigFile()->configFile()->getCameraStatus();
    bool bConnected;
    client->m_cloudClient->getConnectionStatus(bConnected);
    if (bConnected && bCamera) {
        std::string srcPath = QString("/data/camera").toStdString() + "/camera.jpg";
        QString dstPath = "/data/camera/cloud/cloud.jpg";
        QFile dstFile(dstPath);
        if (dstFile.exists()) {
            dstFile.remove();
            sync();
        }

        int ret;
        int retry = 5;
        do {
            ret = ffsdk::FileManager::copy(srcPath, dstPath.toStdString(), std::function<void(int, int)>());
            if (ret == 0)
                break;
        } while (--retry != 0);

        picPath = dstPath.toStdString();
        qDebug() << __FUNCTION__ << "ffsdk::FileManager::copy: " << ret;
        qDebug() << "flashprint shot picture: " << QString().fromStdString(picPath);
    }
}
