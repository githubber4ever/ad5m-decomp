#include <stdint.h>
#include <stddef.h>
#include <string>

// TU layout (class-owned clusters): CloudDecompressingDialog, NetworkWifi,
// SerialObject, ShowFileList, MainWindow/Print, Home, Settings
// (network sub-pages), NimManager. Support-type stubs above are not bodies.

class QObject {
public:
    virtual ~QObject();
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member, int type = 0);
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QCoreApplication {
public:
    struct ProcessEventsFlags {
        int i;
        ProcessEventsFlags(int f = 0) : i(f) {}
    };
    static void processEvents(const ProcessEventsFlags &flags = ProcessEventsFlags());
};

class QMutex {
public:
    void lock();
    void unlock();
};

class QPoint {
public:
    int xp, yp;
    QPoint(int x, int y) : xp(x), yp(y) {}
};

class QString {
public:
    void *d;
    static void *fromAscii_helper(const char *str, int size);
    QString(const char *s) : d(fromAscii_helper(s, -1)) {}
    ~QString();
};

class QWidget : public QObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void update();
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
};

// ============================================================
// CloudDecompressingDialog::closeDialog
// ============================================================

class CloudDecompressingDialog : public QWidget {
public:
    static CloudDecompressingDialog *s_instance;
    static void closeDialog();
};

// ADDRESS: FIRMWAREEXE 0x00265d3c
void CloudDecompressingDialog::closeDialog()
{
    if (s_instance) {
        s_instance->close();
        s_instance = 0;
        QCoreApplication::processEvents();
    }
}

// ============================================================
// NetworkWifi::connectedEapWifi
// ============================================================

namespace WIFINAMESPACE {
class WifiInfo {
public:
    uint8_t pad[0x20];
};
class Wifi {
public:
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
};
}

class NetworkWifi : public QWidget {
public:
    uint8_t pad0[0x38];
    WIFINAMESPACE::WifiInfo m_info; // +0x3c
    uint8_t pad1[0x08];
    WIFINAMESPACE::Wifi *m_wifi;    // +0x64
    uint8_t pad2[0x20];

    NetworkWifi(QWidget *parent = 0);
    void changeUIForWIFIConnecting();
    void connectedEapWifi();
};

// ADDRESS: FIRMWAREEXE 0x000e09e4
void NetworkWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_info);
}

// ============================================================
// SerialObject::setVSInfoFilament
// ============================================================

class SerialObject {
public:
    uint8_t pad0[0x1b4];
    bool m_b1;           // +0x1b4
    bool m_b2;           // +0x1b5
    uint8_t pad1[2];
    std::string m_str;   // +0x1b8
    float m_f1;          // +0x1bc
    int m_i1;            // +0x1c0
    int m_i2;            // +0x1c4
    QMutex m_mutex;      // +0x1c8

    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s);
};

// ADDRESS: FIRMWAREEXE 0x000b6628
void SerialObject::setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s)
{
    m_mutex.lock();
    m_b2 = b2;
    m_f1 = f1;
    m_i1 = i1;
    m_i2 = i2;
    m_b1 = b1;
    m_str = s;
    m_mutex.unlock();
}

// ============================================================
// ShowFileList::currentRootPath / copyDestRoot
// ============================================================

class ShowFileList {
public:
    uint8_t pad[0x2c];
    int m_tab; // +0x2c

    QString currentRootPath();
    QString copyDestRoot();
};

// ADDRESS: FIRMWAREEXE 0x00067ce0
QString ShowFileList::currentRootPath()
{
    if (m_tab == 2)
        return QString("/data");
    if (m_tab == 0)
        return QString("/mnt");
    return QString("/usr/data");
}

// ADDRESS: FIRMWAREEXE 0x00067d2c
QString ShowFileList::copyDestRoot()
{
    if (m_tab == 1)
        return QString("/mnt");
    if (m_tab == 0)
        return QString("/usr/data");
    return QString("");
}

// ============================================================
// Print::getPrintSetInfo / setPrintSetInfo / connectOrcaServer
// ============================================================

struct PrintSetInfo {
    std::string s0;
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10;
    std::string s1;
    std::string s2;
};

class OrcaServer : public QObject {};

class MainWindow : public QWidget {
public:
    struct Ui {
        void *pad0;
        QWidget *w04; // +0x04
        QWidget *w08; // +0x08
        void *pad0c[14];
        QWidget *w44; // +0x44
        QWidget *w48; // +0x48
        QWidget *w4c; // +0x4c
    };
    uint8_t pad0[0x144];
    OrcaServer *m_orcaServer; // +0x148
    uint8_t pad1[0x4c];
    Ui *ui;                   // +0x198

    float getNozzleRightTargetTemp();
    float getBedTargetTemp();
    void guiderInitLanguage();
    void showGuiderWidget();
};

extern MainWindow *g_mainWindow;

// ADDRESS: FIRMWAREEXE 0x00046b6c
void MainWindow::showGuiderWidget()
{
    ui->w4c->setVisible(false);
    ui->w04->setVisible(true);
    ui->w04->move(0, 0);
    ui->w4c->move(0, 0);
    ui->w44->setVisible(false);
    ui->w48->setVisible(true);
    ui->w08->setVisible(true);
    guiderInitLanguage();
    update();
}

class Print : public QWidget {
public:
    uint8_t pad0[0x4c];
    QMutex m_mutex;               // +0x50
    uint8_t pad1[0x398];
    PrintSetInfo m_printSetInfo;  // +0x3ec

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void connectOrcaServer(bool enable);
};

// ADDRESS: FIRMWAREEXE 0x00130168
// SYMBOL: _ZN5Print15getPrintSetInfoER12PrintSetInfo
void Print::getPrintSetInfo(PrintSetInfo &info)
{
    m_mutex.lock();
    info = m_printSetInfo;
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001301e8
// SYMBOL: _ZN5Print15setPrintSetInfoER12PrintSetInfo
void Print::setPrintSetInfo(PrintSetInfo &info)
{
    m_mutex.lock();
    m_printSetInfo = info;
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0012f024
void Print::connectOrcaServer(bool enable)
{
    if (enable) {
        if (g_mainWindow->m_orcaServer) {
            QObject::connect(g_mainWindow->m_orcaServer, "2sig1()", this, "1slot1()");
            QObject::connect(g_mainWindow->m_orcaServer, "2sig2()", this, "1slot2()");
        }
    } else {
        if (g_mainWindow->m_orcaServer) {
            QObject::disconnect(g_mainWindow->m_orcaServer, "2sig1()", this, "1slot1()");
            QObject::disconnect(g_mainWindow->m_orcaServer, "2sig2()", this, "1slot2()");
        }
    }
}

// ============================================================
// Home::on_extruderL_clicked / on_platform_clicked
// ============================================================

enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

class SetTempDialog : public QWidget {
public:
    uint8_t pad[0x20];
    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
};
extern SetTempDialog *g_setTempDialog;

class Home : public QWidget {
public:
    uint8_t pad[0x18];
    SetTempType m_tempType; // +0x1c

    bool checkNozzleTemperature();
    void on_extruderL_clicked();
    void on_platform_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00062180
void Home::on_extruderL_clicked()
{
    if (!checkNozzleTemperature())
        return;
    m_tempType = TEMP_EXTRUDER_L;
    if (!g_setTempDialog) {
        int temp = (int)g_mainWindow->getNozzleRightTargetTemp();
        g_setTempDialog = new SetTempDialog(m_tempType, temp, 0);
        g_setTempDialog->setVisible(true);
        QObject::connect(g_setTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x00062204
void Home::on_platform_clicked()
{
    if (!checkNozzleTemperature())
        return;
    m_tempType = TEMP_PLATFORM;
    if (!g_setTempDialog) {
        int temp = (int)g_mainWindow->getBedTargetTemp();
        g_setTempDialog = new SetTempDialog(m_tempType, temp, 0);
        g_setTempDialog->setVisible(true);
        QObject::connect(g_setTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ============================================================
// Settings::showNetworkWifi / Eth / Hotspot / Static / Mode
// ============================================================

class NetworkEth : public QWidget {
public:
    uint8_t pad[0x18];
    NetworkEth(QWidget *parent = 0);
};

class NetworkHot : public QWidget {
public:
    uint8_t pad[0x34];
    NetworkHot(QWidget *parent = 0);
};

class NetworkStatic : public QWidget {
public:
    uint8_t pad[0x20];
    NetworkStatic(QWidget *parent = 0);
};

class NetworkMode : public QWidget {
public:
    uint8_t pad[0x14];
    NetworkMode(QWidget *parent = 0);
};

extern NetworkWifi *g_netWifi;
extern NetworkEth *g_netEth;
extern NetworkHot *g_netHot;
extern NetworkStatic *g_netStatic;
extern NetworkMode *g_netMode;

class Settings : public QWidget {
public:
    struct Ui {
        void *pad[25];
        QWidget *netContainer; // +0x64
    };
    uint8_t pad[0x14];
    Ui *ui; // +0x18

    void showNetworkWifi();
    void showNetworkEth();
    void showNetworkHotspot();
    void showNetworkStatic();
    void showNetworkMode();
};

// ADDRESS: FIRMWAREEXE 0x00075ef0
void Settings::showNetworkWifi()
{
    if (g_netEth) { g_netEth->close(); g_netEth = 0; }
    if (g_netHot) { g_netHot->close(); g_netHot = 0; }
    if (g_netStatic) { g_netStatic->close(); g_netStatic = 0; }
    if (g_netMode) { g_netMode->close(); g_netMode = 0; }
    if (!g_netWifi) {
        g_netWifi = new NetworkWifi(ui->netContainer);
        g_netWifi->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00075f88
void Settings::showNetworkEth()
{
    if (g_netWifi) { g_netWifi->close(); g_netWifi = 0; }
    if (g_netHot) { g_netHot->close(); g_netHot = 0; }
    if (g_netStatic) { g_netStatic->close(); g_netStatic = 0; }
    if (g_netMode) { g_netMode->close(); g_netMode = 0; }
    if (!g_netEth) {
        g_netEth = new NetworkEth(ui->netContainer);
        g_netEth->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007601c
void Settings::showNetworkHotspot()
{
    if (g_netWifi) { g_netWifi->close(); g_netWifi = 0; }
    if (g_netEth) { g_netEth->close(); g_netEth = 0; }
    if (g_netStatic) { g_netStatic->close(); g_netStatic = 0; }
    if (g_netMode) { g_netMode->close(); g_netMode = 0; }
    if (!g_netHot) {
        g_netHot = new NetworkHot(ui->netContainer);
        g_netHot->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x000760b0
void Settings::showNetworkStatic()
{
    if (g_netWifi) { g_netWifi->close(); g_netWifi = 0; }
    if (g_netEth) { g_netEth->close(); g_netEth = 0; }
    if (g_netHot) { g_netHot->close(); g_netHot = 0; }
    if (g_netMode) { g_netMode->close(); g_netMode = 0; }
    if (!g_netStatic) {
        g_netStatic = new NetworkStatic(ui->netContainer);
        g_netStatic->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x000781d4
void Settings::showNetworkMode()
{
    if (g_netWifi) { g_netWifi->close(); g_netWifi = 0; }
    if (g_netEth) { g_netEth->close(); g_netEth = 0; }
    if (g_netHot) { g_netHot->close(); g_netHot = 0; }
    if (g_netStatic) { g_netStatic->close(); g_netStatic = 0; }
    if (!g_netMode) {
        g_netMode = new NetworkMode(ui->netContainer);
        g_netMode->setVisible(true);
        update();
    }
}

// ============================================================
// NimManager::registerNimCallBack
// ============================================================

extern "C" {
void nim_reg_cb1(const char *, void (*)(void), void *);
void nim_reg_cb2(const char *, void (*)(void), void *);
void nim_reg_cb3(void (*)(void), void *);
void nim_reg_cb4(const char *, void (*)(void), void *);
void nim_reg_cb5(const char *, void (*)(void), void *);
void nim_reg_cb6(const char *, void (*)(void), void *);
void nim_reg_cb7(const char *, void (*)(void), void *);
void nim_reg_cb8(const char *, void (*)(void), void *);
void nim_reg_cb9(const char *, void (*)(void), void *);
void nim_cb1(void);
void nim_cb2(void);
void nim_cb3(void);
void nim_cb4(void);
void nim_cb5(void);
void nim_cb6(void);
void nim_cb7(void);
void nim_cb8(void);
void nim_cb9(void);
}

class NimManager {
public:
    void registerNimCallBack();
};

// ADDRESS: FIRMWAREEXE 0x00254f44
void NimManager::registerNimCallBack()
{
    nim_reg_cb1(0, nim_cb1, this);
    nim_reg_cb2(0, nim_cb2, this);
    nim_reg_cb3(nim_cb3, this);
    nim_reg_cb4(0, nim_cb4, this);
    nim_reg_cb5(0, nim_cb5, this);
    nim_reg_cb6(0, nim_cb6, this);
    nim_reg_cb7(0, nim_cb7, this);
    nim_reg_cb8(0, nim_cb8, this);
    nim_reg_cb9(0, nim_cb9, this);
}
