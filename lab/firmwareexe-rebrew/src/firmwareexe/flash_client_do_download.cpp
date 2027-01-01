#include <QtCore/QDebug>
#include <QtCore/QObject>

#include <cstdint>
#include <iostream>
#include <pthread.h>
#include <string>

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_Busy = 1
};

struct StatusRsp {
    std::string s00; // +0x00
    std::string s04; // +0x04
    std::string s08; // +0x08
    int i0c;         // +0x0c
    std::string s10; // +0x10
    std::string s14; // +0x14
    std::string s18; // +0x18
    std::string s1c; // +0x1c
    std::string s20; // +0x20
    std::string s24; // +0x24
    std::string s28; // +0x28
    int i2c;         // +0x2c
    int i30;         // +0x30
    int i34;         // +0x34
};
static_assert(sizeof(StatusRsp) == 0x38, "StatusRsp size");

struct PrinterStatus {
    uint8_t pad00[0x10];
    std::string status; // +0x10
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
};

class FlashClient : public QObject {
public:
    PrinterStatus *getStatus();
    int doDownloadFile(StatusRsp *rsp);
};

struct DownloadFileCtx {
    uint8_t pad00[0x10];
    FlashClient *client; // +0x10
    StatusRsp rsp;       // +0x14..+0x4b
};

extern DownloadFileCtx g_downloadFileCtx;
extern void *threadDownloadFile(void *arg);

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_fcddf() { return __func__; }

// Draft for 0x00105c00 (_ZN11FlashClient14doDownloadFileEP9StatusRsp)
int FlashClient::doDownloadFile(StatusRsp *rsp)
{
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
