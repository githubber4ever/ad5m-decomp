#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <string>
#include <unistd.h>

class DownLoadFile {
public:
    int downloadSaveToFile(const std::string &url, const std::string &filePath,
                           int (*progress)(void *, double, double, double, double), void *user);
};

class PolarClient : public QObject {
public:
    DownLoadFile *m_downloadFile; // +0x08

    void emitCloudDownloadProgressClose();
    void sendPrintingStatus(QString status);
    void file_download_completed(QString filePath);
    void emitCloudErrorDialogShow(QString title, QString msg);
};

struct ThreadDownloadFileArg {
    PolarClient *client;
    std::string url;
    std::string filePath;
};

static int downloadProgress(void *clientp, double dltotal, double dlnow, double ultotal, double ulnow);

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_tdf() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001688fc
// SYMBOL: _ZL18threadDownloadFilePv
static void *__attribute__((used)) threadDownloadFile(void *arg)
{
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__;
    ThreadDownloadFileArg param = *static_cast<ThreadDownloadFileArg *>(arg);
    PolarClient *client = param.client;
    std::string url = param.url;
    std::string filePath = param.filePath;
    if (client == nullptr)
        return nullptr;
    if (client->m_downloadFile == nullptr) {
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << "downLoadFile is NULL";
        return nullptr;
    }
    if (client->m_downloadFile->downloadSaveToFile(url, filePath, downloadProgress, client) != 0) {
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << "download error";
        unlink(filePath.c_str());
        client->emitCloudDownloadProgressClose();
        client->emitCloudErrorDialogShow("", QObject::tr("Fail to download model"));
        return nullptr;
    }
    sync();
    client->emitCloudDownloadProgressClose();
    client->sendPrintingStatus("");
    client->file_download_completed(QString::fromStdString(filePath));
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << "download successful";
    return nullptr;
}

static int downloadProgress(void *, double, double, double, double)
{
    return 0;
}

static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_6(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_7(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
