#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <iostream>
#include <pthread.h>
#include <stdint.h>
#include <string>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_flash_client_notify_rodata_anchor() { return __func__; }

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

struct StatusRsp {
    std::string s0;        // +0x00
    std::string s1;        // +0x04 (token)
    std::string s2;        // +0x08 (name)
    int w0c;               // +0x0c (code)
    std::string s10;       // +0x10 (message)
    std::string s14;       // +0x14 (action)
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
    std::string printerName;       // +0x00 (PrinterStatus +0x1c)
    std::string registrationCode;
    std::string firmwareVersion;
    std::string printerType;
    std::string measure;
    std::string ipAddress;
    int door;
    int filament;
    float cumulativeFilament;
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
    std::string registrationCode;  // +0x00
    std::string sn;                // +0x04
    std::string mac;               // +0x08
    std::string authToken;         // +0x0c
    std::string status;            // +0x10
    int errorCode;                 // +0x14
    std::string message;           // +0x18
    StatusDetail detail;           // +0x1c
    std::string snapshot;          // +0x8c
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad_00[0x130];
    int m_cloudConnected;          // +0x130
};

class CloudClient {
public:
    void getConnectionStatus(bool &connected);
};

class FlashClient : public QObject {
public:
    bool m_isStart;
    bool m_isRegistered;
    uint8_t m_pad0a[2];
    std::string m_url;
    CloudClient *m_cloudClient;    // +0x10

    PrinterStatus *getStatus();
    void changePrintStatus(StatusRsp rsp);
    int doDownloadFile(StatusRsp *rsp);
    void emitCloudPrintPause();
    void emitCloudPrintResume();
    void emitCloudPrintCancel();
    void emitSigOpenCamera();
    void emitSigCloseCamera();
};

// Draft for 0x00107db8 (_Z6notifyPvP9StatusRsp)
void notify(void *arg, StatusRsp *rsp)
{
    FlashClient *client = (FlashClient *)arg;
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    StatusRsp status = *rsp;
    PrinterStatus *cur = client->getStatus();
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__
                << "token: " << QString::fromStdString(status.s1);
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__
                << "name: " << QString::fromStdString(status.s2);
    if (cur->authToken != status.s1 || cur->detail.printerName != status.s2) {
        client->changePrintStatus(status);
    }
    bool connected;
    client->m_cloudClient->getConnectionStatus(connected);
    if (!connected) {
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "cloud disconnected";
        MainWindow::instMainWindow->m_cloudConnected = 0;
    } else {
        MainWindow::instMainWindow->m_cloudConnected = 1;
    }
    if (status.w0c != 200) {
        std::cout << "cloud error: " << status.s10 << std::endl;
    } else if (status.s14 == "newjob") {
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
}
