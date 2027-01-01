#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <cstdlib>
#include <string>
#include <unistd.h>

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_Downloading = 14,
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
};

struct AppDownloadInfo {
    std::string jobId;
    std::string filepath;
    std::string filename;
    std::string thumbPath;
    std::string digest;
    bool printNow;
    bool leveling;
    AppDownloadInfo(const AppDownloadInfo &o)
        : jobId(o.jobId), filepath(o.filepath), filename(o.filename),
          thumbPath(o.thumbPath), digest(o.digest),
          printNow(o.printNow), leveling(o.leveling) {}
    ~AppDownloadInfo();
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
    AppDownloadInfo m_downloadInfo;
    uint8_t pad1b0[0x3f4 - 0x1b0];
    AppNetworkManager *m_netMgr;

public:
    int reportPrintJobReturn(const std::string &id, const std::string &result, const std::string &error);
    void startPrintFile(QString path, bool printNow, bool leveling);
    void reportJobDownload(const std::string &id, const std::string &status,
                           int percentage, const std::string &error);
    void emitCloudDownloadProgressShow(QString title, QString message);
    void emitCloudDownloadErrorDialogShow(QString title, QString message);
    void sig_cloudDownloadProgressClose();
};

static const char *__attribute__((used)) s_rodata_anchor_dft() { return __func__; }

// Draft for 0x001beafc (_Z21appDownloadFileThreadPv)
void *appDownloadFileThread(void *argument)
{
    AppClient *client = static_cast<AppClient *>(argument);
    AppDownloadInfo info = client->m_downloadInfo;

    std::system("echo 3 > /proc/sys/vm/drop_caches");
    std::string destination = QString("/data").toStdString() + "/" + info.filename;
    qDebug() << __func__ << "url: " << QString::fromStdString(info.filepath);
    qDebug() << __func__ << "save disk: " << QString::fromStdString(destination);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Downloading);
    if (info.filepath.empty()) {
        client->emitCloudDownloadErrorDialogShow(QString(), QObject::tr("Fail to download model"));
        client->reportJobDownload(info.jobId, "failed", 0, "E0002");
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        return nullptr;
    }

    client->reportJobDownload(info.jobId, "downloading", 0, "");
    client->emitCloudDownloadProgressShow(QString::fromStdString(info.filename),
                                          QObject::tr("Cloud tasks downloading..."));

    if (client->m_netMgr->download(info.filepath, destination, appDownloadProgress, client) >= 0) {
        sync();
        client->reportJobDownload(info.jobId, "success", 100, "");
        client->sig_cloudDownloadProgressClose();
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        client->startPrintFile(QString::fromStdString(destination), info.printNow, info.leveling);
        client->reportPrintJobReturn(info.jobId, "success", "");
        qCritical() << "App download: " << QString::fromStdString(destination) << "\n";
    } else {
        std::string cmd = "rm -f " + destination;
        std::system(cmd.c_str());
        client->sig_cloudDownloadProgressClose();
        client->emitCloudDownloadErrorDialogShow(QString(), QObject::tr("Fail to download model"));
        client->reportJobDownload(info.jobId, "failed", 0, "E0003");
        std::system("echo 3 > /proc/sys/vm/drop_caches");
    }
    return nullptr;
}
