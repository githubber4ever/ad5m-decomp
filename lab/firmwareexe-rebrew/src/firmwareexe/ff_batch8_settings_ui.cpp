#include <stdint.h>
#include <stddef.h>
#include <string>

// Canonical Qt 4.8.6 layout stubs for this TU, cross-checked against
// QMetaObject supers (_ZN<..>16staticMetaObjectE), Ui_*::setupUi
// setObjectName stores, and the asm offsets consumed below:
// MainWindow:QMainWindow; Home/Print/ShowFileList/SetTempDialog/
// NetworkWifi/NetworkEth/NetworkHot/NetworkStatic/NetworkMode/
// CloudDecompressingDialog(Settings):QDialog; SerialObject:QObject.
// Ui_MainWindow (Ui::MainWindow offsets shared with
// ff_batch10_ui_core/ff_batch11_mainwindow): +0x04 guiderWidget
// (setupUi @0x5e305 setObjectName "guiderWidget", QWidget ctor;
// ff_batch11_mainwindow.cpp), +0x08 btnNext08 ("Next" setText in
// doGuiderTranlate), +0x44 btnSkip44 ("Skip"), +0x48 selectLan
// (setupUi setObjectName "selectLan", QLabel ctor; "Select the
// language" setText), +0x4c mainWidget (setupUi setObjectName
// "mainWidget", QWidget ctor). showGuiderWidget asm @0x46b6c loads
// ui+0x4c/+0x04/+0x44/+0x48/+0x08 in that spelling; only
// setVisible/move are called here, so QWidget* suffices (sibling
// TUs narrow btnNext08/btnSkip44 to QPushButton*, selectLan to
// QLabel* where setText/codegen needs it).
// Ui_Settings: +0x64 "tabNetwork" (QTabWidget*, parent of every
// network page). See ff_batch9_moc14.cpp (NetworkEth moc).

// TU layout: -O2 Qt UI TU (RELOC rows, default project cflags).
// Original TUs (.symtab FILE symbols, VA-contiguous FUNC ranges):
// mainWindow.cpp (MainWindow::showGuiderWidget 0x00046b6c), home.cpp
// (Home::* 0x00062180/0x00062204), showFileList.cpp (ShowFileList::*
// 0x00067ce0..), settings.cpp (Settings::showNetwork* 0x00075ef0..),
// SerialObject.cpp (SerialObject::setVSInfoFilament 0x000b6628),
// networkWifi.cpp (NetworkWifi::connectedEapWifi 0x000e09e4),
// print.cpp (Print::* 0x0012f024..), nimManager.cpp
// (NimManager::registerNimCallBack 0x00254f44),
// uncompressPrint.cpp (CloudDecompressingDialog::closeDialog
// 0x00265d3c). All share -O2 Qt flags (never merge -O0 ffsdk TUs).
// Definitions VA-ordered within each class block (see bodies below).
// Consolidation blocked by file scope: Settings::showNetwork* here
// belong in settings_ui.cpp (rest of Settings, same -O2, contiguous
// 0x00075xxx-0x0007bxxx block) and its moc twin NetworkEth
// qt_static_metacall in ff_batch9_moc14.cpp; both targets are outside
// this run's allowed paths, so no cross-file move is possible without
// a rebrew rebind of files this run may not edit. Bodies below are
// already grouped/class-owned within this TU; do not merge -O0 here.

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    // Binary _ZTV10NetworkEth/_ZTV24CloudDecompressingDialog first slots
    // (address point): metaObject, qt_metacast, qt_metacall, ~QObject D1,
    // D0, then event/eventFilter/timerEvent/childEvent/customEvent/
    // connectNotify/disconnectNotify/devType, with (QDialog::)setVisible
    // at vptr+0x34 (slot 13). Declaring ~QObject first (previous stub)
    // put qt_metacall/setVisible callers at the right offsets by luck
    // (13 slots either way) but with the wrong slot identities.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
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
    // Slots 5..12 in the binary tables above; setVisible stays slot 13
    // (vptr+0x34), matching _ZN7QDialog10setVisibleEb in _ZTV10NetworkEth.
    virtual bool event(void *e);
    virtual bool eventFilter(QObject *watched, void *event);
    virtual void timerEvent(void *e);
    virtual void childEvent(void *e);
    virtual void customEvent(void *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
    virtual void setVisible(bool visible); // vptr +0x34
    bool close();
    void update();
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QMainWindow : public QWidget {
};

class QTabWidget : public QWidget {
public:
    void addTab(QWidget *page, const QString &label);
};


// TU layout (class-owned clusters): CloudDecompressingDialog, NetworkWifi,
// SerialObject, ShowFileList, MainWindow/Print, Home, Settings
// (network sub-pages), NimManager. Class bodies stay TU-local because
// their mangled signatures are already pinned by rebrew verdicts.

// ============================================================
// CloudDecompressingDialog::closeDialog
// ============================================================

class CloudDecompressingDialog : public QDialog {
public:
    // firmwareExe .symtab: _ZN24CloudDecompressingDialog28instCloudDecompressingDialogE
    // @0x6a25c8, 4B OBJECT GLOBAL sec26 (.bss); _ZTI base == _ZTI7QDialog.
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    static void closeDialog();
};

// ADDRESS: FIRMWAREEXE 0x00265d3c
void CloudDecompressingDialog::closeDialog()
{
    if (instCloudDecompressingDialog) {
        instCloudDecompressingDialog->close();
        instCloudDecompressingDialog = 0;
        QCoreApplication::processEvents();
    }
}

// ============================================================
// NetworkWifi::connectedEapWifi
// ============================================================

namespace WIFINAMESPACE {
// Canonical WifiInfo layout (wifi_info.cpp, ff_batch11_print_wifi.cpp):
// QString m_ssid +0x00, m_password +0x04, m_identity +0x08,
// eap_method +0x0c, eap_phase_authentication +0x10, WifiLockFlag
// +0x14, WifiSignalLevel +0x18, WI_FI_key_mgmt +0x1c, m_connect
// +0x20; sizeof 0x24 on ARM32 (ptr-sized QString stub). Previous
// pad[0x20] truncated m_connect and put m_wifi at +0x5c, not +0x64.
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };

class WifiInfo {
public:
    ::QString m_ssid;                      // +0x00
    ::QString m_password;                  // +0x04
    ::QString m_identity;                  // +0x08
    eap_method m_eapMethod;              // +0x0c
    eap_phase_authentication m_eapPhase2;// +0x10
    WifiLockFlag m_locked;               // +0x14
    WifiSignalLevel m_signalLevel;       // +0x18
    WI_FI_key_mgmt m_wifiMgmt;           // +0x1c
    ::QString m_connect;                   // +0x20
};
class Wifi {
public:
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
};
}

class NetworkWifi : public QDialog {
public:
    // .symtab _ZN11NetworkWifi15instNetworkWifiE @0x6a1e2c, 4B sec26 (.bss).
    static NetworkWifi *instNetworkWifi;
    uint8_t pad0[0x04]; // object starts at +0x04 (vptr); pad tracks absolute offset
    uint8_t pad0b[0x34];
    WIFINAMESPACE::WifiInfo m_info; // +0x3c (sizeof 0x24 -> +0x60)
    uint8_t pad1[0x04];
    WIFINAMESPACE::Wifi *m_wifi;    // +0x64 (connectedEapWifi asm)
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

// Layout proven by setVSInfoFilament @0xb6628 / getVSInfoFilament
// @0xb6670 (ff_batch7_extra.cpp, serial_object.cpp): mutex lock at
// this+0x1c8, strb b1->+0x1b5, strb b0->+0x1b4, string assign at
// this+0x1b8, f8->+0x1bc, i12->+0x1c0, i16->+0x1c4. Member names
// b0/b1/f8/i12/i16 are the sibling-TU spellings (no public-name
// evidence in metaObject/.symtab for this plain struct; kept).
struct VirtualSdcardInfo {
    bool b0;                  // +0x00 (strb [this+0x1b4])
    bool b1;                  // +0x01 (strb [this+0x1b5])
    uint8_t pad[2];           // +0x02
    std::string name;         // +0x04 (assign at this+0x1b8)
    float f8;                 // +0x08 (str [this+0x1bc])
    int i12;                  // +0x0c (str [this+0x1c0])
    int i16;                  // +0x10 (str [this+0x1c4])
};
class SerialObject : public QObject {
public:
    uint8_t pad0[0x1b0]; // +0x04..+0x1b3 after QObject vptr
    VirtualSdcardInfo m_vsInfo; // +0x1b4 (20B -> +0x1c8; ff_batch7_extra.cpp)
    QMutex m_vsMutex;           // +0x1c8 (canonical spelling: ff_batch7_extra.cpp getVSInfoFilament, serial_object.cpp)

    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s);
};

// ADDRESS: FIRMWAREEXE 0x000b6628
void SerialObject::setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s)
{
    m_vsMutex.lock();
    m_vsInfo.b1 = b2;
    m_vsInfo.f8 = f1;
    m_vsInfo.i12 = i1;
    m_vsInfo.i16 = i2;
    m_vsInfo.b0 = b1;
    m_vsInfo.name = s;
    m_vsMutex.unlock();
}

// ============================================================
// ShowFileList::currentRootPath / copyDestRoot
// ============================================================

class ShowFileList : public QDialog {
public:
    uint8_t pad[0x28];
    // +0x2c: ctor stores ShowFilesFromWhere arg here (ff_batch10_ui_core.cpp
    // ShowFileList(ShowFilesFromWhere) / flashforge_app_extra.cpp
    // m_fromWhere spelling; currentRootPath/copyDestRoot asm loads
    // [this+0x2c] and tests 0/1/2). Kept int here: only =1 (LOCAL)
    // is evidenced in-tree, so no enum values are invented for 0/2.
    int m_fromWhere; // +0x2c

    QString currentRootPath();
    QString copyDestRoot();
};

// ADDRESS: FIRMWAREEXE 0x00067ce0
QString ShowFileList::currentRootPath()
{
    if (m_fromWhere == 2)
        return QString("/data");
    if (m_fromWhere == 0)
        return QString("/mnt");
    return QString("/usr/data");
}

// ADDRESS: FIRMWAREEXE 0x00067d2c
QString ShowFileList::copyDestRoot()
{
    if (m_fromWhere == 1)
        return QString("/mnt");
    if (m_fromWhere == 0)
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

class MainWindow : public QMainWindow {
public:
    struct Ui {
        QWidget *w_00;         // +0x00 centralWidget (Ui::MainWindow)
        QWidget *guiderWidget; // +0x04 "guiderWidget" (setupUi @0x5e305)
        QWidget *btnNext08;    // +0x08 btnNext08 "Next" (doGuiderTranlate setText)
        void *pad0c[14];       // +0x0c..0x43 language buttons et al.
        QWidget *btnSkip44;    // +0x44 btnSkip44 "Skip" (doGuiderTranlate setText)
        QWidget *selectLan;    // +0x48 "selectLan" (setupUi QLabel ctor; "Select the language")
        QWidget *mainWidget;   // +0x4c "mainWidget" (setupUi QWidget ctor)
    };
    uint8_t pad0[0x144];
    OrcaServer *m_orcaServer; // +0x148
    uint8_t pad1[0x4c];
    Ui *ui;                   // +0x198

    // float: binary Home handlers call __aeabi_f2iz (PLT 0x32120) on the
    // result before SetTempDialog ctor (asm 0x621ae/0x62232).
    float getNozzleRightTargetTemp();
    float getBedTargetTemp();
    // firmwareExe .symtab: _ZN10MainWindow14instMainWindowE @0x6a1878,
    // 4B OBJECT GLOBAL sec26 (.bss). No g_mainWindow symbol exists.
    static MainWindow *instMainWindow;
    void guiderInitLanguage();
    void showGuiderWidget();
};


// ADDRESS: FIRMWAREEXE 0x00046b6c
void MainWindow::showGuiderWidget()
{
    ui->mainWidget->setVisible(false);
    ui->guiderWidget->setVisible(true);
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->btnSkip44->setVisible(false);
    ui->selectLan->setVisible(true);
    ui->btnNext08->setVisible(true);
    guiderInitLanguage();
    update();
}

class Print : public QDialog {
public:
    uint8_t pad0[0x4c];
    QMutex m_mutex;               // +0x50
    uint8_t pad1[0x398];
    PrintSetInfo m_printSetInfo;  // +0x3ec

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void connectOrcaServer(bool enable);
};

// ADDRESS: FIRMWAREEXE 0x0012f024
void Print::connectOrcaServer(bool enable)
{
    if (enable) {
        if (MainWindow::instMainWindow->m_orcaServer) {
            QObject::connect(MainWindow::instMainWindow->m_orcaServer, "2sendPrintFile(std::string)", this, "1doAppPrintAction(std::string)");
            QObject::connect(MainWindow::instMainWindow->m_orcaServer, "2sendPrintStateClear(std::string)", this, "1doPrintStateClear(std::string)");
        }
    } else {
        if (MainWindow::instMainWindow->m_orcaServer) {
            QObject::disconnect(MainWindow::instMainWindow->m_orcaServer, "2sendPrintFile(std::string)", this, "1doAppPrintAction(std::string)");
            QObject::disconnect(MainWindow::instMainWindow->m_orcaServer, "2sendPrintStateClear(std::string)", this, "1doPrintStateClear(std::string)");
        }
    }
}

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

// ============================================================
// Home::on_extruderL_clicked / on_platform_clicked
// ============================================================

enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

class SetTempDialog : public QDialog {
public:
    uint8_t pad[0x20];
    // firmwareExe .symtab: _ZN13SetTempDialog17instSetTempDialogE @0x6a2054,
    // 4B OBJECT GLOBAL sec26 (.bss); ctor _ZN13SetTempDialogC1E11SetTempTypeiP7QWidget.
    static SetTempDialog *instSetTempDialog;
    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
};

class Home : public QDialog {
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
    if (!SetTempDialog::instSetTempDialog) {
        int temp = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
        SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
        SetTempDialog::instSetTempDialog->setVisible(true);
        QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x00062204
void Home::on_platform_clicked()
{
    if (!checkNozzleTemperature())
        return;
    m_tempType = TEMP_PLATFORM;
    if (!SetTempDialog::instSetTempDialog) {
        int temp = (int)MainWindow::instMainWindow->getBedTargetTemp();
        SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
        SetTempDialog::instSetTempDialog->setVisible(true);
        QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ============================================================
// Settings::showNetworkWifi / Eth / Hotspot / Static / Mode
// ============================================================

class NetworkEth : public QDialog {
public:
    uint8_t pad[0x18];
    // .symtab _ZN10NetworkEth14instNetworkEthE @0x6a2024, 4B sec26 (.bss).
    static NetworkEth *instNetworkEth;
    NetworkEth(QWidget *parent = 0);
};

class NetworkHot : public QDialog {
public:
    uint8_t pad[0x34];
    // .symtab _ZN10NetworkHot14instNetworkHotE @0x6a2038, 4B sec26 (.bss).
    static NetworkHot *instNetworkHot;
    NetworkHot(QWidget *parent = 0);
};

class NetworkStatic : public QDialog {
public:
    uint8_t pad[0x20];
    // .symtab _ZN13NetworkStatic17instNetworkStaticE @0x6a204c, 4B sec26 (.bss).
    static NetworkStatic *instNetworkStatic;
    NetworkStatic(QWidget *parent = 0);
};

class NetworkMode : public QDialog {
public:
    uint8_t pad[0x14];
    // .symtab _ZN11NetworkMode15instNetworkModeE @0x6a239c, 4B sec26 (.bss).
    static NetworkMode *instNetworkMode;
    NetworkMode(QWidget *parent = 0);
};
// NetworkWifi singleton: .symtab _ZN11NetworkWifi15instNetworkWifiE
// @0x6a1e2c, 4B sec26 (.bss) (declared on NetworkWifi above).

class Settings : public QDialog {
public:
    struct Ui {
        void *pad[25];
        QTabWidget *tabNetwork; // +0x64 "tabNetwork" (Ui_Settings::setupUi)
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
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi = new NetworkWifi(ui->tabNetwork);
        NetworkWifi::instNetworkWifi->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00075f88
void Settings::showNetworkEth()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkEth::instNetworkEth) {
        NetworkEth::instNetworkEth = new NetworkEth(ui->tabNetwork);
        NetworkEth::instNetworkEth->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007601c
void Settings::showNetworkHotspot()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkHot::instNetworkHot) {
        NetworkHot::instNetworkHot = new NetworkHot(ui->tabNetwork);
        NetworkHot::instNetworkHot->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x000760b0
void Settings::showNetworkStatic()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkStatic::instNetworkStatic) {
        NetworkStatic::instNetworkStatic = new NetworkStatic(ui->tabNetwork);
        NetworkStatic::instNetworkStatic->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x000781d4
void Settings::showNetworkMode()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (!NetworkMode::instNetworkMode) {
        NetworkMode::instNetworkMode = new NetworkMode(ui->tabNetwork);
        NetworkMode::instNetworkMode->setVisible(true);
        update();
    }
}

// ============================================================
// NimManager::registerNimCallBack
// ============================================================

// Real symbols in firmwareExe .symtab (no nim_reg_cb*/nim_cb* exist):
// registers are extern "C" nim_talk_reg_receive_cb, nim_talk_reg_ack_cb,
// nim_data_sync_reg_complete_cb, nim_client_reg_disconnect_cb,
// nim_client_reg_auto_relogin_cb, nim_client_reg_kickout_cb,
// nim_client_reg_multispot_login_notify_cb,
// nim_subscribe_event_reg_batch_push_event_cb (tail call),
// nim_subscribe_event_reg_push_event_cb. Callbacks are mangled free
// functions NimReceiveMsgCB/NimSendMsgCB/NimSyncDataCB/NimDisconnectCB/
// NimAutoReloginCB/NimKickOutCB/NimMultispotCB/NimSubscribeBathPushCB/
// NimSubscribePushCB — declared with their real signatures so the
// relocations name the binary's symbols (registerNimCallBack @0x254f44).
extern "C" {
void nim_talk_reg_receive_cb(const char *, void (*)(const char *, const char *, const void *), void *);
void nim_talk_reg_ack_cb(const char *, void (*)(const char *, const void *), void *);
void nim_data_sync_reg_complete_cb(void (*)(int, int, const char *, const void *), void *);
void nim_client_reg_disconnect_cb(const char *, void (*)(const char *, const void *), void *);
void nim_client_reg_auto_relogin_cb(const char *, void (*)(const char *, const void *), void *);
void nim_client_reg_kickout_cb(const char *, void (*)(const char *, const void *), void *);
void nim_client_reg_multispot_login_notify_cb(const char *, void (*)(const char *, const void *), void *);
void nim_subscribe_event_reg_batch_push_event_cb(const char *, void (*)(int, const char *, const char *, const void *), void *);
void nim_subscribe_event_reg_push_event_cb(const char *, void (*)(int, const char *, const char *, const void *), void *);
}
void NimReceiveMsgCB(const char *, const char *, const void *);
void NimSendMsgCB(const char *, const void *);
void NimSyncDataCB(int, int, const char *, const void *);
void NimDisconnectCB(const char *, const void *);
void NimAutoReloginCB(const char *, const void *);
void NimKickOutCB(const char *, const void *);
void NimMultispotCB(const char *, const void *);
void NimSubscribeBathPushCB(int, const char *, const char *, const void *);
void NimSubscribePushCB(int, const char *, const char *, const void *);

class NimManager {
public:
    void registerNimCallBack();
};

// ADDRESS: FIRMWAREEXE 0x00254f44
void NimManager::registerNimCallBack()
{
    nim_talk_reg_receive_cb(0, NimReceiveMsgCB, this);
    nim_talk_reg_ack_cb(0, NimSendMsgCB, this);
    nim_data_sync_reg_complete_cb(NimSyncDataCB, this);
    nim_client_reg_disconnect_cb(0, NimDisconnectCB, this);
    nim_client_reg_auto_relogin_cb(0, NimAutoReloginCB, this);
    nim_client_reg_kickout_cb(0, NimKickOutCB, this);
    nim_client_reg_multispot_login_notify_cb(0, NimMultispotCB, this);
    nim_subscribe_event_reg_batch_push_event_cb(0, NimSubscribeBathPushCB, this);
    nim_subscribe_event_reg_push_event_cb(0, NimSubscribePushCB, this);
}
