// Draft for 0x0004ccd4 _ZN10MainWindow8startAppEv
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

#include <cstdint>
#include <string>

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
};

class Config {
public:
    std::string getPrinterSerialNumber();
    std::string getPrinterName();
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
QString getEtcMacAddress();

class GlobalDomainManager {
public:
    void start();
};

class AppClient : public QObject {
    unsigned char padToDomainManager[0x2fc - sizeof(QObject)];

public:
    GlobalDomainManager *m_domainMgr;

private:
    unsigned char tail[0x448 - 0x300];

public:
    AppClient(const AppRegInfo &info, const std::string &url, int retryCount);
    ~AppClient();
};

class MainWindow : public QMainWindow {
    unsigned char padToAppClient[0x144 - sizeof(QMainWindow)];
    AppClient *m_appClient;

public:
    QString mcuVersion();
    void startApp();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_sa() { return __func__; }

void MainWindow::startApp()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    const std::string serialNumber = getConfigFile()->configFile()->getPrinterSerialNumber();
    std::string registrationSerial;
    if (serialNumber == "123456") {
        registrationSerial = "abcdefg";
    } else {
        registrationSerial = serialNumber;
    }

    AppRegInfo info;
    info.s04 = getConfigFile()->configFile()->getPrinterName();
    info.s08 = "2B71";
    info.s0c = "0024";
    info.s10 = registrationSerial;
    info.s14 = getEtcMacAddress().toStdString();
    info.s18 = "Adventurer 5M Pro";
    info.s1c = "220X220X220";
    info.i28 = 1;
    info.i2c = 0;
    info.s30 = (QString("5.2.0 20261110").section(" ", 0, 0) + "-" + mcuVersion()).toStdString();
    info.s34 = "";
    info.s24 = "";
    info.s20 = "";
    info.s60 = "";
    info.s78 = "";
    info.s7c = "";

    const std::string platformUrl = getConfigFile()->configFile()->getPlatformAppUrl();
    m_appClient = new AppClient(info, platformUrl, 10);
    connect(m_appClient, "2sig_cloudDownloadProgressShow(QString,QString,bool)", this, "1appProgressShow(QString,QString,bool)");
    connect(m_appClient, "2sig_cloudDownloadProgressClose()", this, "1cloudProgressClose()");
    connect(m_appClient, "2sig_cloudDownloadErrorDialogShow(Icon_Type,QString)", this, "1dialogOneButtonShow(Icon_Type,QString)");
    connect(m_appClient, "2sig_cloudstartprint(QString,bool,bool,bool)", this, "1slot_ThreadM23(QString,bool,bool,bool)");
    connect(m_appClient, "2tellMainFlashUserName()", this, "1doChangeUserName()");
    connect(m_appClient, "2tellMainFlashUserThum()", this, "1doChangeUserThum()");
    connect(m_appClient, "2tellMainClearUserThum()", this, "1doClearUserThum()");
    connect(m_appClient, "2tellMainExistOut()", this, "1doExistOut()");
    connect(m_appClient, "2tellMainFlashMachineInfo()", this, "1doMainFlashMachineInfo()");
    connect(m_appClient, "2tellMainDisconnect()", this, "1doMainAppDisconnect()");
    connect(m_appClient, "2emitRetryTimes(int)", this, "1doRetryTimes(int)");
    connect(m_appClient, "2tellMainRegTimeOut()", this, "1doRegTimeOut()");
    connect(m_appClient, "2tellMainConnect()", this, "1doMainNimConnected()");
    connect(m_appClient, "2tellMainNimLoginFailed()", this, "1doMainNimLoginFailed()");
    connect(m_appClient, "2systemNoticeMsg(QString,QString)", this, "1slotsystemNoticeMsg(QString,QString)");
    connect(m_appClient, "2privateNoticeMsg(QString,QString,QString)", this, "1slotPrivateNoticeMsg(QString,QString,QString)");
    connect(m_appClient, "2tellMainDisconnectFailed()", this, "1doMainAppDisconnectFailed()");
    connect(m_appClient, "2sigConnectLost()", this, "1slotConnectLost()");
    connect(m_appClient, "2emitCloudSliceQueueStart(std::string,int)", this, "1doCloudSliceQueueStart(std::string,int)");
    connect(m_appClient, "2emitCloudSliceStart(std::string)", this, "1doCloudSliceStart(std::string)");
    connect(m_appClient, "2emitCloudSliceQueueUpdate(int)", this, "1doCloudSliceQueueUpdate(int)");
    connect(m_appClient, "2emitCloudSliceProgressUpdate(int)", this, "1doCloudSliceProgressUpdate(int)");
    connect(m_appClient, "2emitCloudSliceCancelQueue()", this, "1doCloudSliceCancelQueue()");
    connect(m_appClient, "2emitCloudSliceCancelSlice(std::string)", this, "1doCloudSliceCancelSlice(std::string)");
    connect(m_appClient, "2emitCloudSliceEnd()", this, "1doCloudSliceEnd()");
    connect(m_appClient, "2emitCloudSliceCompleted()", this, "1doCloudSliceCompleted()");
    if (m_appClient->m_domainMgr) {
        m_appClient->m_domainMgr->start();
    }
}
