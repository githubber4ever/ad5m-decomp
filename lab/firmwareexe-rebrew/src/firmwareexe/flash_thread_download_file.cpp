#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <cstdlib>
#include <string>
#include <unistd.h>

struct StatusRspData {
    std::string jobId;
    std::string gcodePath;
    std::string gcodeName;
    std::string tmpModel;
    std::string support;
};

struct StatusRsp {
    std::string registrationCode;
    std::string authToken;
    std::string printerName;
    int errorCode;
    std::string message;
    std::string command;
    StatusRspData data;
    float estimateTime;
    float estimateLengthRight;
    float estimateLengthLeft;
};

struct StatusDetail {
    std::string printerName;
    std::string registrationCode;
    std::string firmwareVersion;
    std::string printerType;
    std::string measure;
    std::string ipAddress;
    int door;
    int filament;
    int cumulativeFilament;
    std::string jobId;
    std::string jobStatus;
    int jobErrorCode;
    std::string gcodePath;
    std::string gcodeName;
    std::string tmpModel;
    std::string support;
    float printProgress;
    int duration;
    int curTemps[2];
    int targetTemps[2];
    int platformCurTemp;
    int platformTargetTemp;
    float downloadProgress;
    float estimateTime;
    float estimateLengthRight;
    float estimateLengthLeft;
};

struct PrinterStatus {
    std::string registrationCode;
    std::string sn;
    std::string mac;
    std::string authToken;
    std::string status;
    int errorCode;
    std::string message;
    StatusDetail detail;
    std::string snapshot;
};

class CloudClient {
public:
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCb)(void *, double, double, double, double), void *userData);
};

class FlashClient : public QObject {
public:
    bool m_isStart;                // +0x08
    bool m_isRegistered;           // +0x09
    uint8_t m_pad0a[2];            // +0x0a..+0x0b
    std::string m_url;             // +0x0c
    CloudClient *m_cloudClient;    // +0x10
    std::string m_downloadDir;     // +0x14

    PrinterStatus &getStatus();
    void setStatus();
    void emitCloudDownloadProgressShow(QString fileName, QString tip);
    void emitCloudDownloadProgressClose();
    void emitCloudDownloadErrorDialogShow(QString title, QString msg);
    void startPrint(QString path);
    void startPrintFile(QString path);
    void handleError(int err);
};

struct ThreadArg {
    FlashClient *client;
    StatusRsp rsp;
};

extern int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded,
                            double totalToUpload, double nowUploaded);

// ADDRESS: FIRMWAREEXE 0x00109304
// SYMBOL: _Z18threadDownloadFilePv
void *threadDownloadFile(void *argPtr)
{
    ThreadArg arg = *static_cast<ThreadArg *>(argPtr);
    FlashClient *client = arg.client;
    CloudClient *cloud = client->m_cloudClient;
    StatusRsp rsp = arg.rsp;
    std::string dir;
    dir = client->m_downloadDir;
    std::string savePath = dir + "/" + rsp.data.gcodeName;

    PrinterStatus &st = client->getStatus();
    st.status = "busy";
    st.detail.jobStatus = "received";
    st.errorCode = 0;
    st.message = "";
    st.detail.jobId = rsp.data.jobId;
    st.detail.gcodePath = rsp.data.gcodePath;
    st.detail.gcodeName = rsp.data.gcodeName;
    st.detail.tmpModel = rsp.data.tmpModel;
    st.detail.support = rsp.data.support;
    st.detail.estimateTime = rsp.estimateTime;
    st.detail.printProgress = 0;
    st.detail.downloadProgress = 0;
    client->setStatus();

    client->getStatus().detail.jobStatus = "downloading";
    client->setStatus();

    client->emitCloudDownloadProgressShow(
        QString::fromStdString(rsp.data.gcodeName),
        QObject::tr("Cloud tasks downloading..."));

    if (cloud->download(rsp.data.gcodePath, savePath, downloadProgress, client) < 0) {
        std::string cmd = "rm " + savePath;
        system(cmd.c_str());
        client->handleError(1);
        client->emitCloudDownloadProgressClose();
        client->emitCloudDownloadErrorDialogShow(
            QString(""),
            QObject::tr("Fail to download model"));
    } else {
        sync();
        client->emitCloudDownloadProgressClose();
        client->startPrint(QString::fromStdString(savePath));
        client->startPrintFile(QString::fromStdString(savePath));
        qCritical() << "flash down: " << QString().fromStdString(savePath) << "\n";
    }
    return 0;
}
