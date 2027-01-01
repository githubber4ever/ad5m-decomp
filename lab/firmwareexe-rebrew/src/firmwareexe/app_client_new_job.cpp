#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

#include <cstdint>
#include <cstdlib>
#include <mutex>
#include <pthread.h>
#include <string>
#include <unistd.h>

namespace ffsdk {
class Mutex {
    pthread_mutex_t native_;
public:
    void lock();
    void unlock();
};
}

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_Downloading = 14,
    Machine_Status_15 = 15,
    Machine_Status_CloudLoading = 16
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    Machine_Status getMainMachineStatus();
    void setMainMachineStatus(Machine_Status status);
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
};

class AppNetworkManager {
public:
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCallback)(void *, double, double, double, double), void *context);
};

void *appDownloadFileThread(void *argument);
int appDownloadProgress(void *context, double, double, double, double);

class AppClient : public QObject {
    friend void *appDownloadFileThread(void *argument);
    uint8_t pad08[0x198 - sizeof(QObject)];
    std::string m_requestJobId;
    std::string m_requestFilePath;
    std::string m_requestFileName;
    std::string m_requestThumbPath;
    std::string m_requestDigest;
    bool m_printNow;
    bool m_leveling;
    uint8_t pad1ae[0x26a - 0x1ae];
    bool m_isDownloading;
    uint8_t pad26b[0x2d4 - 0x26b];
    int m_downloadProgress;
    int m_downloadState;
    uint8_t pad2dc[0x364 - 0x2dc];
    ffsdk::Mutex m_newJobMutex;
    uint8_t pad37c[0x3f4 - 0x37c];
    AppNetworkManager *m_netMgr;
    uint8_t pad3f8[0x424 - 0x3f8];
    std::string m_storageUrl;

public:
    int reportPrintJobReturn(const std::string &id, const std::string &result, const std::string &error);
    void setJobID(std::string id);
    void getPrintingInfo(AppPrintingInfo &info);
    void setPrintingInfo(AppPrintingInfo &info);
    void startPrintFile(QString path, bool printNow, bool leveling);
    void reportJobDownload(const std::string &id, const std::string &status,
                           int percentage, const std::string &error);
    void emitCloudDownloadProgressShow(QString title, QString message);
    void emitCloudDownloadErrorDialogShow(QString title, QString message);
    void sig_cloudDownloadProgressClose();
    int doNewjob(std::string id, std::string filepath, std::string filename,
                 std::string thumbPath, std::string digest, bool printNow, bool leveling);
};

static bool isJobFileName(const std::string &name)
{
    return !name.empty() && name != "." && name != ".." &&
           name.find_first_of("/\\") == std::string::npos && name.find('\0') == std::string::npos;
}

// Draft for 0x001be2d0.
int AppClient::doNewjob(std::string id, std::string filepath, std::string filename,
                        std::string thumbPath, std::string digest, bool printNow, bool leveling)
{
    std::unique_lock<ffsdk::Mutex> lock(m_newJobMutex);
    qDebug() << "../source/app/appClient.cpp" << __func__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog)
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();

    const Machine_Status state = MainWindow::instMainWindow->getMainMachineStatus();
    if (m_isDownloading || (state != Machine_Status_Idle && state != Machine_Status_15 && state != Machine_Status_CloudLoading)) {
        qDebug() << __func__ << " m_isDownloading: " << m_isDownloading << " or is not ready";
        reportPrintJobReturn(id, "failed", "E0001");
        return -1;
    }
    if (filepath.empty() && !filename.empty() && !isJobFileName(filename)) {
        reportPrintJobReturn(id, "failed", "E0001");
        return -1;
    }

    m_isDownloading = true;
    qDebug() << __func__ << " id: " << QString().fromStdString(id);
    qDebug() << __func__ << " filename: " << QString().fromStdString(filename);

    m_requestJobId = id;
    setJobID(id);
    m_requestFilePath = filepath;
    m_requestFileName = filename;
    m_requestThumbPath = thumbPath;
    m_requestDigest = digest;
    m_printNow = printNow;
    m_leveling = leveling;
    m_storageUrl = filepath;

    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = thumbPath;
    setPrintingInfo(info);
    m_downloadProgress = 0;
    m_downloadState = 0;

    if (!filepath.empty() || filename.empty()) {
        pthread_attr_t attributes;
        pthread_attr_init(&attributes);
        pthread_attr_setstacksize(&attributes, 0x800000);
        pthread_t thread;
        if (pthread_create(&thread, &attributes, appDownloadFileThread, this) != 0) {
            qCritical() << "../source/app/appClient.cpp" << __func__ << "create pthread error";
            pthread_attr_destroy(&attributes);
            m_isDownloading = false;
            lock.unlock();
            return -1;
        }
        size_t stackSize;
        pthread_attr_getstacksize(&attributes, &stackSize);
        pthread_attr_destroy(&attributes);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "pthread size: " << stackSize;
        pthread_detach(thread);
        lock.unlock();
        return 0;
    }

    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    const QString filePath = QString("/data") + "/" + QString().fromStdString(filename);
    startPrintFile(filePath, printNow, leveling);
    m_isDownloading = false;
    reportPrintJobReturn(id, "success", "");
    lock.unlock();
    return 0;
}

// Draft for 0x001beafc. Use QFile for cleanup of the user-named output.
void *appDownloadFileThread(void *argument)
{
    AppClient *client = static_cast<AppClient *>(argument);
    std::unique_lock<ffsdk::Mutex> lock(client->m_newJobMutex);
    const std::string jobId = client->m_requestJobId;
    const std::string url = client->m_requestFilePath;
    const std::string filename = client->m_requestFileName;
    const bool printNow = client->m_printNow;
    const bool leveling = client->m_leveling;
    lock.unlock();

    const auto finishDownload = [&] {
        const std::lock_guard<ffsdk::Mutex> guard(client->m_newJobMutex);
        client->m_isDownloading = false;
    };

    std::system("echo 3 > /proc/sys/vm/drop_caches");
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Downloading);
    if (url.empty() || !isJobFileName(filename)) {
        client->emitCloudDownloadErrorDialogShow(QString(), QObject::tr("Fail to download model"));
        client->reportJobDownload(jobId, "failed", 0, "E0002");
        finishDownload();
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        return nullptr;
    }

    const std::string destination = QString("/data").toStdString() + "/" + filename;
    const QString destinationPath = QString::fromStdString(destination);
    qDebug() << __func__ << "save disk: " << destinationPath;
    client->reportJobDownload(jobId, "downloading", 0, "");
    client->emitCloudDownloadProgressShow(QString::fromStdString(filename),
                                          QObject::tr("Cloud tasks downloading..."));

    if (client->m_netMgr->download(url, destination, appDownloadProgress, client) >= 0) {
        sync();
        client->reportJobDownload(jobId, "success", 100, "");
        finishDownload();
        client->sig_cloudDownloadProgressClose();
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        client->startPrintFile(destinationPath, printNow, leveling);
        client->reportPrintJobReturn(jobId, "success", "");
        qCritical() << "App download: " << destinationPath << "\n";
    } else {
        QFile::remove(destinationPath);
        client->sig_cloudDownloadProgressClose();
        client->emitCloudDownloadErrorDialogShow(QString(), QObject::tr("Fail to download model"));
        client->reportJobDownload(jobId, "failed", 0, "E0003");
        finishDownload();
        std::system("echo 3 > /proc/sys/vm/drop_caches");
    }
    return nullptr;
}
