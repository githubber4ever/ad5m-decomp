#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <string>

struct StatusRsp;

struct PrinterInfo {
    std::string s00; // +0x00 (FlashClient+0x20)
    std::string s04; // +0x04 (+0x24)
    std::string s08; // +0x08 (+0x28)
    std::string s0c; // +0x0c (+0x2c)
    std::string s10; // +0x10 (+0x30)
    std::string s14; // +0x14 (+0x34)
    std::string s18; // +0x18 (+0x38)
    std::string s1c; // +0x1c (+0x3c)
    std::string s20; // +0x20 (+0x40)
    std::string s24; // +0x24 (+0x44)
    std::string s28; // +0x28 (+0x48)
    std::string s2c; // +0x2c (+0x4c)
};

struct PrinterStatus {
    std::string s00; // +0x00 (FlashClient+0x50)
    std::string s04; // +0x04 (+0x54)
    std::string s08; // +0x08 (+0x58)
    std::string s0c; // +0x0c (+0x5c)
    std::string s10; // +0x10 (+0x60)
    int i14;         // +0x14 (+0x64)
    std::string s18; // +0x18 (+0x68)
    std::string s1c; // +0x1c (+0x6c)
    std::string s20; // +0x20 (+0x70)
    std::string s24; // +0x24 (+0x74)
    std::string s28; // +0x28 (+0x78)
    std::string s2c; // +0x2c (+0x7c)
    std::string s30; // +0x30 (+0x80)
    int i34;         // +0x34 (+0x84)
    int i38;         // +0x38 (+0x88)
    int i3c;         // +0x3c (+0x8c)
    std::string s40; // +0x40 (+0x90)
    std::string s44; // +0x44 (+0x94)
    int i48;         // +0x48 (+0x98)
    std::string s4c; // +0x4c (+0x9c)
    std::string s50; // +0x50 (+0xa0)
    std::string s54; // +0x54 (+0xa4)
    std::string s58; // +0x58 (+0xa8)
    int i5c;         // +0x5c (+0xac)
    int i60;         // +0x60 (+0xb0)
    int i64;         // +0x64 (+0xb4)
    int i68;         // +0x68 (+0xb8)
    int i6c;         // +0x6c (+0xbc)
    int i70;         // +0x70 (+0xc0)
    int i74;         // +0x74 (+0xc4)
    int i78;         // +0x78 (+0xc8)
    int i7c;         // +0x7c (+0xcc)
    int i80;         // +0x80 (+0xd0)
    int i84;         // +0x84 (+0xd4)
    int i88;         // +0x88 (+0xd8)
};

class CloudClient {
public:
    void setNotify(void (*cb)(void *, StatusRsp *), void *user);
    void setStatus(const PrinterStatus &status);
    void setSnapshotGenerateCB(void (*cb)(void *, std::string &), void *user);
};

class FlashClient : public QObject {
public:
    bool m_started;             // +0x08
    uint8_t m_pad09[7];         // +0x09..+0x0f
    CloudClient *m_cloudClient; // +0x10
    uint8_t m_pad14[12];        // +0x14..+0x1f
    PrinterInfo m_info;         // +0x20..+0x4f
    PrinterStatus m_status;     // +0x50..+0xdb

    void cloudRun();
    void machineStatusMonitor();
    static void notifyCallback(void *user, StatusRsp *rsp);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
    QString getMainNetworkIp();
};

extern QString getEtcMacAddress();
extern void snapShotPicture(void *arg, std::string &picPath);

static const char *__attribute__((used)) s_rodata_anchor_fccr() { return __func__; }

// Draft for 0x00104b74 (_ZN11FlashClient8cloudRunEv)
void FlashClient::cloudRun()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_started) {
        return;
    }
    m_started = true;
    m_cloudClient->setNotify(&FlashClient::notifyCallback, this);
    m_status.s00 = m_info.s00;
    m_status.s04 = m_info.s10;
    m_status.s08 = getEtcMacAddress().toStdString();
    m_status.s0c = m_info.s2c;
    qDebug() << __func__ << "token: " << QString::fromStdString(m_info.s2c);
    int st = MainWindow::instMainWindow->getMainMachineStatus();
    if (st == 2 || st == 7) {
        m_status.s10 = "busy";
    } else if (st == 0) {
        m_status.s10 = "ready";
    }
    m_status.i14 = 0;
    m_status.s18 = "";
    QString ip = MainWindow::instMainWindow->getMainNetworkIp();
    if (!ip.isEmpty()) {
        m_status.s30 = MainWindow::instMainWindow->getMainNetworkIp().toStdString();
    }
    m_status.s1c = m_info.s04;
    m_status.s20 = m_info.s00;
    m_status.s24 = m_info.s28;
    m_status.s28 = m_info.s18;
    m_status.s2c = m_info.s1c;
    m_status.i34 = 0;
    m_status.i38 = 0;
    m_status.i3c = 0;
    m_status.s40 = "";
    m_status.s44 = "";
    m_status.i48 = 0;
    m_status.s4c = "";
    m_status.i5c = 0;
    m_status.i60 = 0;
    m_status.i64 = 0;
    m_status.i68 = 0;
    m_status.i6c = 0;
    m_status.i70 = 0;
    m_status.i74 = 0;
    m_status.i78 = 0;
    m_status.i7c = 0;
    m_status.i80 = 0;
    m_status.i84 = 0;
    m_status.i88 = 0;
    m_cloudClient->setStatus(m_status);
    m_cloudClient->setSnapshotGenerateCB(&snapShotPicture, this);
    machineStatusMonitor();
}
