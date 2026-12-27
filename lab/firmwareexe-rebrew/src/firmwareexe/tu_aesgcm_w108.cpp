#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <functional>
#include <iostream>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

extern "C" unsigned char *MD5(const unsigned char *d, size_t n, unsigned char *md);

// Prime .rodata .LANCHOR0+0 so __func__ / __FUNCTION__ pool via ldr [pc].
static const char *__attribute__((used)) s_tu_flash_w107_rodata_anchor() { return __func__; }

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_Busy = 1
};

struct PrinterInfo {
    std::string s00;       // +0x00 (registrationCode)
    std::string s04;       // +0x04 (printerName)
    std::string s08;       // +0x08
    std::string s0c;       // +0x0c
    std::string s10;       // +0x10 (sn)
    std::string s14;       // +0x14
    std::string s18;       // +0x18 (printerType)
    std::string s1c;       // +0x1c (measure)
    int w20;               // +0x20
    int w24;               // +0x24
    std::string s28;       // +0x28 (firmwareVersion)
    std::string s2c;       // +0x2c (authToken)
};

struct StatusRsp {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string s2;        // +0x08
    int w0c;               // +0x0c
    std::string s10;       // +0x10
    std::string s14;       // +0x14
    std::string s18;       // +0x18
    std::string s1c;       // +0x1c
    std::string s20;       // +0x20
    std::string s24;       // +0x24
    std::string s28;       // +0x28
    float w2c;             // +0x2c
    int w30;               // +0x30
    int w34;               // +0x34
};

struct StatusDetail {
    std::string printerName;       // +0x00 (PrinterStatus +0x1c, FlashClient +0x6c)
    std::string registrationCode;  // +0x04 (+0x20, +0x70)
    std::string firmwareVersion;   // +0x08 (+0x24, +0x74)
    std::string printerType;       // +0x0c (+0x28, +0x78)
    std::string measure;           // +0x10 (+0x2c, +0x7c)
    std::string ipAddress;         // +0x14 (+0x30, +0x80)
    int door;                      // +0x18 (+0x34, +0x84)
    int filament;                  // +0x1c (+0x38, +0x88)
    float cumulativeFilament;      // +0x20 (+0x3c, +0x8c)
    std::string jobId;             // +0x24 (+0x40, +0x90)
    std::string jobStatus;         // +0x28 (+0x44, +0x94)
    int jobErrorCode;              // +0x2c (+0x48, +0x98)
    std::string gcodePath;         // +0x30 (+0x4c, +0x9c)
    std::string gcodeName;         // +0x34 (+0x50, +0xa0)
    std::string tmpModel;          // +0x38 (+0x54, +0xa4)
    std::string support;           // +0x3c (+0x58, +0xa8)
    float printProgress;           // +0x40 (+0x5c, +0xac)
    int duration;                  // +0x44 (+0x60, +0xb0)
    int curTemps[2];               // +0x48 (+0x64, +0xb4)
    int targetTemps[2];            // +0x50 (+0x6c, +0xbc)
    int platformCurTemp;           // +0x58 (+0x74, +0xc4)
    int platformTargetTemp;        // +0x5c (+0x78, +0xc8)
    float downloadProgress;        // +0x60 (+0x7c, +0xcc)
    float estimateTime;            // +0x64 (+0x80, +0xd0)
    float estimateLengthRight;     // +0x68 (+0x84, +0xd4)
    float estimateLengthLeft;      // +0x6c (+0x88, +0xd8)
};

struct PrinterStatus {
    std::string registrationCode;  // +0x00 (FlashClient +0x50)
    std::string sn;                // +0x04 (+0x54)
    std::string mac;               // +0x08 (+0x58)
    std::string authToken;         // +0x0c (+0x5c)
    std::string status;            // +0x10 (+0x60)
    int errorCode;                 // +0x14 (+0x64)
    std::string message;           // +0x18 (+0x68)
    StatusDetail detail;           // +0x1c (+0x6c)
    std::string snapshot;          // +0x8c (+0xdc)
};

namespace ffsdk {
class FileManager {
public:
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &cb);
};
} // namespace ffsdk

class Config {
public:
    bool getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();
extern QString getEtcMacAddress();
extern void *threadDownloadFile(void *arg);

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    int getMainMachineStatus();
    QString getMainNetworkIp();
};

class CloudClient {
public:
    void setStatus(const PrinterStatus &st);
    void setNotify(void (*cb)(void *, StatusRsp *), void *user);
    void setSnapshotGenerateCB(void (*cb)(void *, std::string &), void *user);
    void getConnectionStatus(bool &connected);
};

class FlashClient : public QObject {
public:
    bool m_isStart;                // +0x08
    bool m_isRegistered;           // +0x09
    uint8_t m_pad0a[2];            // +0x0a..+0x0b
    std::string m_url;             // +0x0c
    CloudClient *m_cloudClient;    // +0x10
    std::string m_dataPath;        // +0x14
    pthread_t m_printThread;       // +0x18
    pthread_t m_regThread;         // +0x1c
    PrinterInfo m_printerInfo;     // +0x20..+0x4f
    PrinterStatus m_status;        // +0x50..+0xdf

    static void notifyCallback(void *user, StatusRsp *rsp);

    PrinterStatus *getStatus();
    int doDownloadFile(StatusRsp *rsp);
    void cloudRun();
    void machineStatusMonitor();
};

struct DownloadFileCtx {
    uint8_t pad_00[0x10];          // +0x00..+0x0f
    FlashClient *client;           // +0x10
    StatusRsp rsp;                 // +0x14..+0x4b
};

extern DownloadFileCtx g_downloadFileCtx;

class AesGcmUtil {
public:
    static QString generateSign(const QString &key, long long timestamp, const QString &secret);
};

// ADDRESS: FIRMWAREEXE 0x0025d334
// SYMBOL: _ZN10AesGcmUtil12generateSignERK7QStringxS2_
QString AesGcmUtil::generateSign(const QString &key, long long timestamp, const QString &secret) {
    QString raw = key + QString::number(timestamp, 10) + secret;
    QByteArray utf8 = raw.toUtf8();
    unsigned char digest[16];
    MD5(reinterpret_cast<const unsigned char *>(utf8.constData()), utf8.size(), digest);
    QString result;
    for (int i = 0; i < 16; ++i) {
        result += QString("%1").arg(digest[i], 2, 16, QChar('0')).toLower();
    }
    return result;
}

// UNPROMOTED: FIRMWAREEXE 0x00105c00
// UNPROMOTED_SYMBOL: _ZN11FlashClient14doDownloadFileEP9StatusRsp
int FlashClient::doDownloadFile(StatusRsp *rsp) {
    PrinterStatus *status = getStatus();
    g_downloadFileCtx.client = this;
    g_downloadFileCtx.rsp = *rsp;
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Busy);
    std::cout << "printer's status is " << status->status << std::endl;
    if (status->status == "ready") {
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 0x800000);
        pthread_t tid;
        int ret = pthread_create(&tid, &attr, threadDownloadFile, &g_downloadFileCtx.client);
        if (ret != 0) {
            qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "create pthread error";
            pthread_attr_destroy(&attr);
            return -1;
        }
        size_t stacksize = 0;
        pthread_attr_getstacksize(&attr, &stacksize);
        pthread_attr_destroy(&attr);
        qDebug() << "../source/cloud/FlashClient.cpp" << __func__ << "pthread size: " << stacksize;
        pthread_detach(tid);
        return ret;
    } else {
        std::cout << "printer's status is not ready" << std::endl;
        return -1;
    }
}

void snapShotPicture(void *arg, std::string &picPath);

// UNPROMOTED: FIRMWAREEXE 0x00104b74
// UNPROMOTED_SYMBOL: _ZN11FlashClient8cloudRunEv
void FlashClient::cloudRun() {
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        return;
    }
    m_isStart = true;
    m_cloudClient->setNotify(&FlashClient::notifyCallback, this);
    m_status.registrationCode = m_printerInfo.s00;
    m_status.sn = m_printerInfo.s10;
    m_status.mac = getEtcMacAddress().toStdString();
    m_status.authToken = m_printerInfo.s2c;
    qDebug() << __func__ << "token: " << QString().fromStdString(m_printerInfo.s2c);
    int st = MainWindow::instMainWindow->getMainMachineStatus();
    if (st == 2 || st == 7) {
        m_status.status = "busy";
    } else if (st == 0) {
        m_status.status = "ready";
    }
    m_status.errorCode = 0;
    m_status.message = "";
    if (!MainWindow::instMainWindow->getMainNetworkIp().isEmpty()) {
        m_status.detail.ipAddress = MainWindow::instMainWindow->getMainNetworkIp().toStdString();
    }
    m_status.detail.printerName = m_printerInfo.s04;
    m_status.detail.registrationCode = m_printerInfo.s00;
    m_status.detail.firmwareVersion = m_printerInfo.s28;
    m_status.detail.printerType = m_printerInfo.s18;
    m_status.detail.measure = m_printerInfo.s1c;
    m_status.detail.door = 0;
    m_status.detail.filament = 0;
    m_status.detail.cumulativeFilament = 0.0f;
    m_status.detail.jobId = "";
    m_status.detail.jobStatus = "";
    m_status.detail.jobErrorCode = 0;
    m_status.detail.gcodePath = "";
    m_status.detail.printProgress = 0.0f;
    m_status.detail.duration = 0;
    m_status.detail.curTemps[0] = 0;
    m_status.detail.curTemps[1] = 0;
    m_status.detail.targetTemps[0] = 0;
    m_status.detail.targetTemps[1] = 0;
    m_status.detail.platformCurTemp = 0;
    m_status.detail.platformTargetTemp = 0;
    m_status.detail.downloadProgress = 0.0f;
    m_status.detail.estimateTime = 0.0f;
    m_status.detail.estimateLengthRight = 0.0f;
    m_status.detail.estimateLengthLeft = 0.0f;
    m_cloudClient->setStatus(m_status);
    m_cloudClient->setSnapshotGenerateCB(&snapShotPicture, this);
    machineStatusMonitor();
}

// UNPROMOTED: FIRMWAREEXE 0x0010a090
// UNPROMOTED_SYMBOL: _Z15snapShotPicturePvRSs
void snapShotPicture(void *arg, std::string &picPath) {
    qDebug() << "../source/cloud/FlashClient.cpp" << __func__;
    FlashClient *client = static_cast<FlashClient *>(arg);
    bool camOn = getConfigFile()->configFile()->getCameraStatus();
    bool connected;
    client->m_cloudClient->getConnectionStatus(connected);
    if (!camOn || !connected) {
        return;
    }
    std::string src = QString("/data/camera").toStdString() + "/camera.jpg";
    QString dst("/data/camera/cloud/cloud.jpg");
    QFile file(dst);
    if (file.exists()) {
        file.remove();
        sync();
    }
    int retry = 5;
    int ret;
    do {
        ret = ffsdk::FileManager::copy(src, dst.toStdString(), std::function<void(int, int)>());
        if (ret == 0) {
            break;
        }
        --retry;
    } while (retry != 0);
    picPath = dst.toStdString();
    qDebug() << __func__ << "ffsdk::FileManager::copy: " << ret;
    qDebug() << "flashprint shot picture: " << QString::fromStdString(picPath);
}
