#include <functional>
#include <QtCore/QFile>
#include <cstdlib>
#include <unistd.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <iostream>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

// Prime .rodata .LANCHOR0+0 so __func__ / __FUNCTION__ pool via ldr [pc].
static const char *__attribute__((used)) s_tu_flash_client_w66_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_Error = 3
};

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

struct StatusRspData {
    std::string s18;       // +0x00 (StatusRsp +0x18)
    std::string s1c;       // +0x04 (+0x1c)
    std::string s20;       // +0x08 (+0x20)
    std::string s24;       // +0x0c (+0x24)
    std::string s28;       // +0x10 (+0x28)
    float w2c;             // +0x14 (+0x2c)
    int w30;               // +0x18 (+0x30)
    int w34;               // +0x1c (+0x34)
};

struct StatusRsp {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string s2;        // +0x08
    int w0c;               // +0x0c
    std::string s10;       // +0x10
    std::string s14;       // +0x14
    StatusRspData data;    // +0x18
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

namespace ffsdk { class FileManager { public: static int copy(const std::string &src, const std::string &dst, const std::function<void(int, int)> &cb); }; }
class Config {
public:
    void setFlashCloudAccount(const std::string &account);
    std::string getFlashCloudRegCode();
    void setFlashCloudRegCode(const std::string &code);
    std::string getFlashCloudAccount();
    bool getCameraStatus();
    float getFilamentCumulative();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();
extern QString getEtcMacAddress();
void *cloudRegThread(void *arg);
void notify(void *arg, StatusRsp *rsp);
extern void *threadDownloadFile(void *arg);
void snapShotPicture(void *arg, std::string &picPath);

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint32_t pad_00[0x130 / 4];
    int m_cloudStatus; // +0x130
    uint32_t pad_134[(0x1b8 - 0x134) / 4];
    int m_i1b8;        // +0x1b8
    int m_i1bc;        // +0x1bc
    bool m_b1c0;       // +0x1c0
    float m_f1c4;      // +0x1c4
    bool m_b1c8;       // +0x1c8

    void setMainMachineStatus(Machine_Status status);
    int getMainMachineStatus();
    QString getMainNetworkIp();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    int getPrinterStatusManager();
};

class CloudClient {
public:
    uint32_t pad[0x1a4 / 4];
    CloudClient(const std::string &url, int a, long b);
    ~CloudClient();
    int run();
    int stop();
    int setStatus(const PrinterStatus &st);
    int setNotify(void (*cb)(void *, StatusRsp *), void *user);
    int setSnapshotGenerateCB(void (*cb)(void *, std::string &), void *user);
    int getConnectionStatus(bool &connected);
    int changeStatus(const PrinterStatus &st);
    int registerPrinter(PrinterInfo &info);
    int download(const std::string &url, const std::string &savePath, int (*progressCb)(void *, double, double, double, double), void *userData);
};

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];

    bool m_isStart;                // +0x08
    bool m_isRegistered;           // +0x09
    std::string m_url;             // +0x0c
    CloudClient *m_cloudClient;    // +0x10
    std::string m_dataPath;        // +0x14
    pthread_t m_printThread;       // +0x18
    pthread_t m_regThread;         // +0x1c
    PrinterInfo m_printerInfo;     // +0x20..+0x4f
    PrinterStatus m_status;        // +0x50..+0xdf
    int m_downloadProgress;        // +0xe0
    pthread_mutex_t m_statusMutex; // +0xe4
    pthread_mutex_t m_dlMutex;     // +0xfc

    FlashClient(const PrinterInfo &info, const std::string &url);
    virtual ~FlashClient();

    static void *monitorThread(void *arg);
    static void notifyCallback(void *user, StatusRsp *rsp);

    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString, QString, bool);
    void sig_cloudDownloadErrorDialogShow(Icon_Type, QString);
    void sig_cloudregister_success();
    void sig_cloudregister_code();
    void sig_cloudstartprint(QString path, bool b1, bool b2, bool b3);
    void sig_printAction(std::string);
    void sig_printernameorauthtokenchange();
    void sig_getShotFromFlash();

    void delaySetStatus();
    void emitGetRegisterCode();
    void emitCloudDownloadProgressClose();
    void emitCloudDownloadProgressShow(QString a, QString b);
    void emitCloudDownloadErrorDialogShow(QString, QString msg);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void getShotFromFlash();
    int start();
    int machineStatusMonitor();
    void cloudRun();
    void startPrintFile(QString path);
    void emitSigCloseCamera();
    void emitSigOpenCamera();
    int setStatus();
    PrinterStatus *getStatus();
    int setPrinterBusy();
    int setPrinterReady();
    int doDownloadFile(StatusRsp *rsp);
    int changeStatus();
    int doCmdPause();
    void emitCloudRegisterSuccess();
    int completePrint();
    int doCmdResume();
    void startPrint(QString filePath);
    int doCmdCancel();
    void changePrintStatus(StatusRsp rsp);
    void emitCloudPrintCancel();
    void emitCloudPrintResume();
    void emitCloudPrintPause();
    int idlePrint();
    int cancelthreadPrint();
    void clouldStop();
    void handleError(int errorCode);
};

typedef char rebrew_assert_PrinterInfo_0x30[(sizeof(PrinterInfo) == 0x30) ? 1 : -1];
typedef char rebrew_assert_StatusRsp_0x38[(sizeof(StatusRsp) == 0x38) ? 1 : -1];
typedef char rebrew_assert_StatusDetail_0x70[(sizeof(StatusDetail) == 0x70) ? 1 : -1];
typedef char rebrew_assert_PrinterStatus_0x90[(sizeof(PrinterStatus) == 0x90) ? 1 : -1];
typedef char rebrew_assert_FlashClient_sizeof_0x114[(sizeof(FlashClient) == 0x114) ? 1 : -1];

struct ThreadArg {
    FlashClient *client;
    StatusRsp rsp;
};

struct BssAnchor {
    uint32_t pad[3];
    ThreadArg arg;
};

ThreadArg g_arg;

// CONTEXT-ONLY: 0x00102140 (matched in flash_client_w4.cpp)

// COPY-ADDR: FIRMWAREEXE 0x001020f0
int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded,
                     double totalToUpload, double nowUploaded)
{
    (void)totalToUpload;
    (void)nowUploaded;
    if (totalToDownload > 1.0) {
        FlashClient *ctx = static_cast<FlashClient *>(ptr);
        pthread_mutex_lock(&ctx->m_dlMutex);
        ctx->m_downloadProgress = static_cast<int>(static_cast<float>(nowDownloaded / totalToDownload) * 100.0f);
        pthread_mutex_unlock(&ctx->m_dlMutex);
    }
    return 0;
}

void FlashClient::delaySetStatus()
{
    pthread_mutex_lock(&m_statusMutex);
    PrinterStatus st = m_status;
    pthread_mutex_unlock(&m_statusMutex);
    m_cloudClient->setStatus(st);
}

// CONTEXT-ONLY: 0x00102a08 (matched in polar_flash_client.cpp)
void FlashClient::emitGetRegisterCode()
{
    sig_cloudregister_code();
}

// CONTEXT-ONLY: 0x00102a0c (matched in polar_flash_client.cpp)
void FlashClient::emitCloudDownloadProgressClose()
{
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadProgressClose();
}

// CONTEXT-ONLY: 0x00102a2c (matched in ff_batch11_serial_app.cpp)
void FlashClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// CONTEXT-ONLY: 0x00102ab8 (matched in ff_batch11_serial_app.cpp)
void FlashClient::emitCloudDownloadErrorDialogShow(QString, QString msg)
{
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadErrorDialogShow(Icon_Type_Error, msg);
}

// CONTEXT-ONLY: 0x00102b20 (matched in polar_flash_client.cpp)
void FlashClient::setCurrentDownloadProgress(int val)
{
    pthread_mutex_lock(&m_dlMutex);
    m_downloadProgress = val;
    pthread_mutex_unlock(&m_dlMutex);
}

// CONTEXT-ONLY: 0x00102b40 (matched in polar_flash_client.cpp)
void FlashClient::getCurrentDownloadProgress(int &val)
{
    pthread_mutex_lock(&m_dlMutex);
    val = m_downloadProgress;
    pthread_mutex_unlock(&m_dlMutex);
}

// CONTEXT-ONLY: 0x00102b60 (matched in polar_flash_client.cpp)
void FlashClient::getShotFromFlash()
{
    sig_getShotFromFlash();
}

// CONTEXT-ONLY: 0x00102b64 (matched in flash_client_ctor_w19.cpp)
FlashClient::FlashClient(const PrinterInfo &info, const std::string &url)
    : m_url(url), m_dataPath("/data"), m_printerInfo(info)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << "FlashClient" << " cloudseverurl " << QString::fromStdString(m_url);
    m_cloudClient = new CloudClient(m_url, 10, 10);
    pthread_mutex_init(&m_statusMutex, NULL);
    pthread_mutex_init(&m_dlMutex, NULL);
    m_printThread = 0;
    m_regThread = 0;
    m_isStart = false;
    m_isRegistered = false;
}

// CONTEXT-ONLY: 0x00103a48 (matched in ff_batch7_dtors.cpp)
FlashClient::~FlashClient()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_cloudClient) {
        delete m_cloudClient;
    }
    pthread_mutex_destroy(&m_statusMutex);
    pthread_mutex_destroy(&m_dlMutex);
}

// CTX-UNPROMOTED: FIRMWAREEXE 0x00103a5c
// CTX-UNPROMOTED_SYMBOL: _ZN11FlashClient5startEv
int FlashClient::start()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "tidReg: " << m_regThread
                << " m_printerConnectedStatus" << m_isStart;
    if (m_regThread != 0) {
        return 0;
    }
    if (m_isStart) {
        return 0;
    }
    std::string regCode = getConfigFile()->configFile()->getFlashCloudRegCode();
    if (regCode != "") {
        std::cout << "read RegistrationCode from lcoal file: " << regCode << std::endl;
        m_printerInfo.s00 = regCode;
    }
    pthread_attr_t attr;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&m_regThread, &attr, cloudRegThread, this);
    if (ret != 0) {
        qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return -1;
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(m_regThread);
    qDebug() << "../source/cloud/FlashClient.cpp" << __func__ << "pthread size: " << stacksize;
    return ret;
}

// CONTEXT-ONLY: 0x00104858 (matched in flashclient_w47.cpp)

// COPY-ADDR: FIRMWAREEXE 0x00103e90
int FlashClient::changeStatus()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    pthread_mutex_lock(&m_statusMutex);
    PrinterStatus status = m_status;
    pthread_mutex_unlock(&m_statusMutex);
    m_cloudClient->changeStatus(status);
    return 0;
}

int FlashClient::machineStatusMonitor()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    m_cloudClient->run();
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 4 * 1024 * 1024);
    int ret = pthread_create(&m_printThread, &attr, monitorThread, this);
    if (ret == 0) {
        size_t stacksize;
        pthread_attr_getstacksize(&attr, &stacksize);
        pthread_attr_destroy(&attr);
        qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
        pthread_detach(m_printThread);
    } else {
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        ret = -1;
    }
    return ret;
}

// CTX-UNPROMOTED: FIRMWAREEXE 0x00104b74
// CTX-UNPROMOTED_SYMBOL: _ZN11FlashClient8cloudRunEv
void FlashClient::cloudRun()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        return;
    }
    m_isStart = true;
    m_cloudClient->setNotify(&notify, this);
    m_status.registrationCode = m_printerInfo.s00;
    m_status.sn = m_printerInfo.s10;
    m_status.mac = getEtcMacAddress().toStdString();
    m_status.authToken = m_printerInfo.s2c;
    qDebug() << __func__ << "token: " << QString().fromStdString(m_printerInfo.s2c);
    int st = MainWindow::instMainWindow->getMainMachineStatus();
    switch (st) {
    case 2:
        m_status.status = "busy";
        break;
    case 7:
        m_status.status = "busy";
        break;
    case 0:
        m_status.status = "ready";
        break;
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

// CONTEXT-ONLY: 0x00105064 (matched in flash_client_w10.cpp)
void FlashClient::startPrintFile(QString path)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "signal start cloud print";
    sync();
    sig_cloudstartprint(path, true, true, false);
}

// CONTEXT-ONLY: 0x00105210 (matched in flash_client_w4.cpp)
void FlashClient::emitSigCloseCamera()
{
    qCritical() << __FILE__ << __func__;
}

// CONTEXT-ONLY: 0x0010539c (matched in flash_client_w4.cpp)
void FlashClient::emitSigOpenCamera()
{
    qCritical() << __FILE__ << __func__;
}

// CONTEXT-ONLY: 0x00105528 (matched in flash_client_w4.cpp)
int FlashClient::setStatus()
{
    qCritical() << __FILE__ << __func__;
    QTimer::singleShot(2000, this, SLOT(delaySetStatus()));
    return 0;
}

// CONTEXT-ONLY: 0x001056c8 (matched in flash_client_w4.cpp)
PrinterStatus *FlashClient::getStatus()
{
    qCritical() << __FILE__ << __func__;
    pthread_mutex_lock(&m_statusMutex);
    pthread_mutex_unlock(&m_statusMutex);
    return &m_status;
}

// CONTEXT-ONLY: 0x00105868 (matched in flash_client_w4.cpp)
int FlashClient::setPrinterBusy()
{
    qCritical() << __FILE__ << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->status == "ready") {
            st->status = "busy";
            setStatus();
        }
    }
    return 0;
}

// CONTEXT-ONLY: 0x00105a34 (matched in flash_client_w4.cpp)
int FlashClient::setPrinterReady()
{
    qCritical() << __FILE__ << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->status == "busy") {
            st->status = "ready";
            setStatus();
        }
    }
    return 0;
}

// CTX-UNPROMOTED: FIRMWAREEXE 0x00105c00
// CTX-UNPROMOTED_SYMBOL: _ZN11FlashClient14doDownloadFileEP9StatusRsp
int FlashClient::doDownloadFile(StatusRsp *rsp)
{
    PrinterStatus *info = getStatus();
    g_arg.client = this;
    g_arg.rsp = *rsp;
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Busy);
    std::cout << "printer's status is " << info->status << std::endl;
    if (info->status != "ready") {
        std::cout << "printer's status is not ready" << std::endl;
        return -1;
    }

    pthread_attr_t attr;
    pthread_t tid;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    int ret = pthread_create(&tid, &attr, threadDownloadFile, &g_arg);
    if (ret != 0) {
        qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return -1;
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/cloud/FlashClient.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
    return ret;
}

// CONTEXT-ONLY: 0x00105f98 (matched in thread_print_w63.cpp)
void *threadPrint(void *arg)
{
    FlashClient *client = (FlashClient *)arg;
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "start";
    PrinterStatus *status = client->getStatus();
    float filament = getConfigFile()->configFile()->getFilamentCumulative();
    float progress = 0.0f;
    bool first = true;
    while (true) {
        pthread_testcancel();
        status = client->getStatus();
        if (MainWindow::instMainWindow->getPrinterStatusManager() == 1) {
            bool isPrinting = MainWindow::instMainWindow->m_b1c0;
            float totalTime = MainWindow::instMainWindow->m_f1c4;
            if (isPrinting) {
                progress = (float)(MainWindow::instMainWindow->m_i1bc / 60);
            } else if ((double)totalTime > 0.0001) {
                progress = (float)MainWindow::instMainWindow->m_i1b8 / totalTime / 60.0f;
            }
            status->detail.duration = (int)((double)progress * (1.0 - (double)totalTime));
            status->detail.printProgress = totalTime;
            status->detail.estimateTime = progress;
            status->detail.cumulativeFilament = getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f;
            first = false;
        } else {
            if (!first) {
                sleep(5);
                filament = getConfigFile()->configFile()->getFilamentCumulative();
            }
            first = true;
            status->detail.printProgress = 0.0f;
            status->detail.estimateTime = 0.0f;
            status->detail.duration = 0;
            status->detail.cumulativeFilament = filament / 1000.0f;
        }
        if (Print::instPrint) {
            if (MainWindow::instMainWindow->m_b1c8)
                status->detail.filament = 1;
            else
                status->detail.filament = 0;
        } else {
            status->detail.filament = 0;
        }
        status->detail.curTemps[0] = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
        status->detail.curTemps[1] = 0;
        status->detail.targetTemps[0] = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
        status->detail.targetTemps[1] = 0;
        status->detail.platformCurTemp = (int)MainWindow::instMainWindow->getBedRealTemp();
        status->detail.platformTargetTemp = (int)MainWindow::instMainWindow->getBedTargetTemp();
        client->changeStatus();
        sleep(10);
    }
}

// CONTEXT-ONLY: 0x00106184 (matched in flash_client_w4.cpp)
int FlashClient::doCmdPause()
{
    qCritical() << __FILE__ << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->detail.jobStatus != "paused") {
            st->detail.jobStatus = "paused";
            st->errorCode = 0;
            st->message = "";
            setStatus();
        }
    }
    return 0;
}

// CONTEXT-ONLY: 0x00106368 (matched in flash_client_w4.cpp)
void FlashClient::emitCloudRegisterSuccess()
{
    qCritical() << __FILE__ << __func__;
    m_regThread = 0;
    sig_printernameorauthtokenchange();
    sig_cloudregister_success();
}

// CONTEXT-ONLY: 0x00106c00 (matched in flash_client_w4.cpp)

// COPY-ADDR: FIRMWAREEXE 0x00106504
void *cloudRegThread(void *arg) {
    FlashClient *client = (FlashClient *)arg;
    std::string savedRegCode = getConfigFile()->configFile()->getFlashCloudRegCode();
    while (1) {
        client->m_cloudClient->registerPrinter(client->m_printerInfo);
        qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << 60
                 << "RegistrationCode: " << QString::fromStdString(client->m_printerInfo.s00)
                 << " Save code: " << QString::fromStdString(savedRegCode);
        qDebug() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << 61
                 << "AuthToken: " << QString::fromStdString(client->m_printerInfo.s2c);
        if (!client->m_printerInfo.s00.empty() && savedRegCode != client->m_printerInfo.s00) {
            getConfigFile()->configFile()->setFlashCloudRegCode(client->m_printerInfo.s00);
            client->sig_cloudregister_code();
        }
        if (!client->m_printerInfo.s2c.empty()) {
            break;
        }
        sleep(10);
    }

    {
        std::string cloudAccount = getConfigFile()->configFile()->getFlashCloudAccount();
        qDebug() << "../source/cloud/FlashClient.cpp" << "register flashclient success";
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "RegistrationCode: " << QString::fromStdString(client->m_printerInfo.s00);
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "AuthToken: " << QString::fromStdString(client->m_printerInfo.s2c);
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "printName:" << QString::fromStdString(client->m_printerInfo.s04);
        qDebug() << "../source/cloud/FlashClient.cpp"
                 << "cloud Name:" << QString().fromStdString(cloudAccount);
        if (client->m_printerInfo.s04 != cloudAccount) {
            getConfigFile()->configFile()->setFlashCloudAccount(client->m_printerInfo.s04);
        }
        client->emitCloudRegisterSuccess();
        client->m_isRegistered = true;
    }
    return NULL;
}

int FlashClient::completePrint()
{
    qCritical() << __FILE__ << __func__;
    if (m_isStart) {
        getStatus()->detail.jobStatus = "completed";
        setStatus();
        sleep(1);
        setStatus();
    }
    return 0;
}

// CONTEXT-ONLY: 0x00106dc0 (matched in flash_client_w4.cpp)
int FlashClient::doCmdResume()
{
    qCritical() << __FILE__ << __func__;
    PrinterStatus *st = getStatus();
    if (st->detail.jobStatus != "paused" || !m_isStart) {
        return 0;
    }
    st->detail.jobStatus = "printing";
    st->errorCode = 0;
    st->message = "";
    setStatus();
    return 0;
}

// CTX-ADDRESS: FIRMWAREEXE 0x00106fa4
// CTX-SYMBOL: _ZN11FlashClient10startPrintE7QString
void FlashClient::startPrint(QString filePath)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (m_isStart) {
        PrinterStatus *status = getStatus();
        QFileInfo info(filePath);
        if (status->detail.jobStatus != "printing") {
            status->status = "busy";
            status->detail.jobStatus = "printing";
            status->errorCode = 0;
            status->message = "";
            status->detail.gcodeName = info.fileName().toStdString();
            setStatus();
        }
    }
}

// CONTEXT-ONLY: 0x00107258 (matched in flash_client_w4.cpp)
int FlashClient::doCmdCancel()
{
    qCritical() << __FILE__ << __func__ << m_printThread;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->status == "busy") {
            st->detail.jobStatus = "canceled";
            setStatus();
            st = getStatus();
            st->status = "ready";
            st->detail.jobStatus = "";
            st->errorCode = 0;
            st->message = "";
            st->detail.jobId = "";
            st->detail.gcodePath = "";
            st->detail.gcodeName = "";
            st->detail.duration = 0;
            st->detail.printProgress = 0.0f;
            st->detail.downloadProgress = 0.0f;
            st->detail.estimateTime = 0.0f;
            st->detail.estimateLengthRight = 0.0f;
            st->detail.estimateLengthLeft = 0.0f;
            setStatus();
        }
    }
    return 0;
}

// CONTEXT-ONLY: 0x001074d0 (matched in flash_client_w4.cpp)
void FlashClient::changePrintStatus(StatusRsp rsp)
{
    qCritical() << __FILE__ << __func__;
    m_status.authToken = rsp.s1;
    m_status.detail.printerName = rsp.s2;
    getConfigFile()->configFile()->setFlashCloudAccount(rsp.s2);
    sig_printernameorauthtokenchange();
}

// CONTEXT-ONLY: 0x0010768c (matched in flash_client_w4.cpp)
void FlashClient::emitCloudPrintCancel()
{
    qCritical() << __FILE__ << __func__ << "signal cloud print cancel";
    sig_printAction("cancel");
}

// CONTEXT-ONLY: 0x001078f0 (matched in flash_client_w4.cpp)
void FlashClient::emitCloudPrintResume()
{
    qCritical() << __FILE__ << __func__ << "signal cloud print resume";
    sig_printAction("continue");
}

// CONTEXT-ONLY: 0x00107b54 (matched in flash_client_w4.cpp)
void FlashClient::emitCloudPrintPause()
{
    qCritical() << __FILE__ << __func__ << "signal cloud print pause";
    sig_printAction("pause");
}

// CONTEXT-ONLY: 0x001089a0 (matched in flash_client_w4.cpp)
// Draft for 0x00107db8 (_Z6notifyPvP9StatusRsp)
// ADDRESS: FIRMWAREEXE 0x00107db8
// SYMBOL: _Z6notifyPvP9StatusRsp
void notify(void *arg, StatusRsp *rsp)
{
    FlashClient *client = (FlashClient *)arg;
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    StatusRsp status = *rsp;
    PrinterStatus *cur = client->getStatus();
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__
                << "token: " << QString().fromStdString(status.s1);
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__
                << "name: " << QString().fromStdString(status.s2);
    if (cur->authToken != status.s1 || cur->detail.printerName != status.s2) {
        client->changePrintStatus(status);
    }
    bool connected;
    client->m_cloudClient->getConnectionStatus(connected);
    if (!connected) {
        qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "cloud disconnected";
        MainWindow::instMainWindow->m_cloudStatus = 0;
    } else {
        MainWindow::instMainWindow->m_cloudStatus = 1;
    }
    if (status.w0c == 200) {
        if (status.s14 == "newjob") {
        client->doDownloadFile(&status);
    } else if (status.s14 == "pause") {
        client->emitCloudPrintPause();
    } else if (status.s14 == "resume") {
        client->emitCloudPrintResume();
    } else if (status.s14 == "cancel") {
        client->emitCloudPrintCancel();
    } else if (status.s14 == "opencamera") {
        client->emitSigOpenCamera();
        } else if (status.s14 == "closecamera") {
            client->emitSigCloseCamera();
        }
    } else {
        std::cout << "cloud error: " << status.s10 << std::endl;
    }
}

int FlashClient::idlePrint()
{
    qCritical() << __FILE__ << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        st->status = "ready";
        st->detail.jobStatus = "";
        st->errorCode = 0;
        st->message = "";
        st->detail.jobId = "";
        st->detail.gcodePath = "";
        st->detail.gcodeName = "";
        st->detail.printProgress = 0.0f;
        st->detail.downloadProgress = 0.0f;
        st->detail.estimateTime = 0.0f;
        st->detail.estimateLengthRight = 0.0f;
        st->detail.estimateLengthLeft = 0.0f;
        st->detail.duration = 0;
        setStatus();
        sleep(1);
        setStatus();
    }
    return 0;
}

// CONTEXT-ONLY: 0x00108bd8 (matched in flash_client_w14.cpp)
int FlashClient::cancelthreadPrint()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (m_printThread != 0) {
        pthread_cancel(m_printThread);
        pthread_join(m_printThread, NULL);
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "...cancelPrintStatusMonitor....";
        m_printThread = 0;
    }
    return 0;
}

// CTX-ADDRESS: FIRMWAREEXE 0x00108ec0
// CTX-SYMBOL: _ZN11FlashClient10clouldStopEv
void FlashClient::clouldStop()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (!m_isRegistered && m_regThread != 0) {
        pthread_cancel(m_regThread);
        pthread_join(m_regThread, NULL);
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "...cancelRegistrionPthread....";
        m_regThread = 0;
    }
    if (m_isStart) {
        cancelthreadPrint();
        m_cloudClient->stop();
        MainWindow::instMainWindow->m_cloudStatus = 0;
        m_isStart = false;
    }
}

// CONTEXT-ONLY: 0x001090f8 (matched in flash_client_w7.cpp)
void FlashClient::handleError(int errorCode)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (!m_isStart) {
        return;
    }
    PrinterStatus *st = getStatus();
    st->detail.jobStatus = "error";
    st->detail.jobErrorCode = errorCode;
    switch (errorCode) {
    case 1:
        st->message = "download model failure";
        break;
    case 2:
        st->message = "gcode invalid";
        break;
    case 3:
        st->message = "model is too large";
        cancelthreadPrint();
        break;
    default:
        break;
    }
    setStatus();

    st = getStatus();
    st->status = "ready";
    st->detail.jobStatus = "";
    st->errorCode = 0;
    st->message = "";
    st->detail.jobErrorCode = 0;
    st->detail.jobId = "";
    st->detail.gcodePath = "";
    st->detail.gcodeName = "";
    st->detail.printProgress = 0.0f;
    st->detail.duration = 0;
    st->detail.curTemps[0] = 0;
    st->detail.curTemps[1] = 0;
    st->detail.targetTemps[0] = 0;
    st->detail.targetTemps[1] = 0;
    st->detail.platformCurTemp = 0;
    st->detail.platformTargetTemp = 0;
    st->detail.downloadProgress = 0.0f;
    setStatus();
}


// COPY-ADDR: FIRMWAREEXE 0x00109304
// COPY-SYM: _Z18threadDownloadFilePv
extern int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded, double totalToUpload, double nowUploaded);
void *threadDownloadFile(void *argPtr)
{
    ThreadArg arg = *static_cast<ThreadArg *>(argPtr);
    FlashClient *client = arg.client;
    CloudClient *cloud = client->m_cloudClient;
    StatusRsp rsp = arg.rsp;
    std::string dir;
    dir = client->m_dataPath;
    std::string savePath = dir + "/" + rsp.data.s20;

    PrinterStatus &st = *client->getStatus();
    st.status = "busy";
    st.detail.jobStatus = "received";
    st.errorCode = 0;
    st.message = "";
    st.detail.jobId = rsp.data.s18;
    st.detail.gcodePath = rsp.data.s1c;
    st.detail.gcodeName = rsp.data.s20;
    st.detail.tmpModel = rsp.data.s24;
    st.detail.support = rsp.data.s28;
    st.detail.estimateTime = rsp.data.w2c;
    st.detail.printProgress = 0;
    st.detail.downloadProgress = 0;
    client->setStatus();

    client->getStatus()->detail.jobStatus = "downloading";
    client->setStatus();

    client->emitCloudDownloadProgressShow(
        QString::fromStdString(rsp.data.s20),
        QObject::tr("Cloud tasks downloading..."));

    if (cloud->download(rsp.data.s1c, savePath, downloadProgress, client) < 0) {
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

// COPY-ADDR: FIRMWAREEXE 0x0010a090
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

        int ret = -1;
        for (int i = 0; i < 5; ++i) {
            ret = ffsdk::FileManager::copy(srcPath, dstPath.toStdString(), std::function<void(int, int)>());
            if (ret == 0) break;
        }

        picPath = dstPath.toStdString();
        qDebug() << __FUNCTION__ << "ffsdk::FileManager::copy: " << ret;
        qDebug() << "flashprint shot picture: " << QString().fromStdString(picPath);
    }
}

static_assert(offsetof(MainWindow, m_cloudStatus) == 0x130, "m_cloudStatus");
static_assert(offsetof(MainWindow, m_i1b8) == 0x1b8, "m_i1b8");
static_assert(offsetof(MainWindow, m_f1c4) == 0x1c4, "m_f1c4");
static_assert(offsetof(MainWindow, m_b1c8) == 0x1c8, "m_b1c8");
static_assert(sizeof(CloudClient) == 0x1a4, "CloudClient");
static_assert(offsetof(FlashClient, m_url) == 0x0c, "m_url");
static_assert(offsetof(FlashClient, m_cloudClient) == 0x10, "m_cloudClient");
