// Dialogs TU (class-grouped consolidation): bodies grouped by owning
// class (section headers below give each class VA range; NetworkEth
// is one class block in VA order -- bound slots first, then the
// unbound ~NetworkEth/ctor/setupUi at their .symtab VAs -- and the
// bound anchors overall read VA-ascending);
// VA contiguity per class verified in firmwareExe .symtab. The 53
// bound anchors read VA-ascending (Home 0x00060c3c .. GuiderWifi moc
// 0x00271890, moc block 0x0026b038..0x00271890 at TU end after the
// last app body 0x0026494c). Three further NetworkEth bodies here
// (~NetworkEth @0x0010bdd8 432B, NetworkEth ctor @0x0010bfac 2038B,
// Ui_NetworkEth::setupUi @0x0010c7a4 2350B WEAK) carry no ADDRESS
// anchor: no rebrew-functions.toml row names those VAs yet, and an
// anchor on an unbound VA yields an invalid size of 0 (cf. c5bd7781);
// they stay unanchored until the metadata lane registers SIZE.
// All 53 bound functions share -O2 Qt flags (-ffunction-sections + Qt 4.8.6
// headers, see rebrew-functions.toml); do not merge -O0 TUs here
// (-O0 ffsdk/ffupserver/OSS TUs keep their own files). SerialObject
// 0xb6628/0xb6670 stay in ff_batch8_settings_ui.cpp/ff_batch7_extra.cpp
// (default -O2 stub TU, not staged-Qt TU) pending rehome. Original
// per-class TUs (e.g. guiderFilament.cpp, networkEth.cpp) are
// consolidated here into one rebrew TU; bindings stay per-VA in
// rebrew-functions.toml, so no VA moves files between TUs.
// Consolidation audit: sibling Guider* app bodies (ff_batch9_*),
// moc blocks (ff_batch9_moc*), -O0 ffsdk TUs (ff_batch8_*_o0), and
// flashforge_ui.cpp residuals stay in their own TUs — rejoining
// needs rebinding file= entries in rebrew-functions.toml (outside
// this lane's writable scope) and must not merge -O0 with -O2.
// NetworkEth moc @0x26aeb8: bound anchor + EXACT verdict stay in
// ff_batch9_moc14.cpp (default -O2, no -ffunction-sections) -- this
// TU's flags do not reproduce 0x26aeb8 bytes (`rebrew test --va`
// STUB, IPA clone renumbering). The former unanchored duplicate
// copy here was removed 2026-12-14 (see moc block); NetworkStatic
// moc @0x26b038 remains bound here (RELOC 118/118B).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (53 FUNCTION/RELOC first-party Qt-dialog
// bodies; Qt 4.8.6 is DT_NEEDED, its weak/inline instantiations are
// sourceless LIBRARY elsewhere, never FUNCTION here); toolchain-
// archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC,
// libqrencode 79/-O2 with version defines -- all already LIBRARY)
// touch none of this TU's VAs. Do not hand-edit toml.
#include <QtCore/QCoreApplication>
#include <QtCore/QEvent>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QProgressBar>
#include <QtGui/QTextEdit>
#include <QtGui/QWidget>
#include <QtGui/QApplication>
#include <QtGui/QPalette>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtCore/QTextStream>
#include <QtCore/QDebug>
#include <list>
#include <memory>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

enum APIType {
    APIType_0 = 0,
    APIType_1 = 1,
    APIType_5 = 5
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum NetworkType {
    NetworkType_0 = 0
};

namespace ffsdk {
// Stock Singleton<T>::m_mutex is 24B OBJECT GLOBAL sec 26 (.bss), e.g.
// _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE @0x6a189c size 24 and
// _ZN5ffsdk9SingletonI12CameraFacadeE7m_mutexE @0x6a18b8 size 24:
// one pthread_mutex_t (24B ARM32), as in ff_batch10_camera.cpp. An
// empty class would size this TU's static at 1B.
class Mutex {
public:
    pthread_mutex_t m_pthreadMutex;
};
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;

    static T *instance()
    {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
};
} // namespace ffsdk

// Canonical 12-bool FanRunInfo head per ff_batch7_extra.cpp /
// serial_object.cpp (getFanInfo() returns this): chamberFan +0x02
// (used below), light +0x04, tvocFanOn +0x0a evidenced; rest opaque.
struct FanInfo {
    bool b0;
    bool b1;
    bool chamberFan;
    bool b3;
    bool light;
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn;
    bool b11;
};

// Canonical FanRunInfo layout per ff_batch7_extra.cpp /
// ff_batch10_net_cloud.cpp / serial_object.cpp: the 12 bools above
// are FanRunInfo's own head (getFanInfo() @0x184b70 locks the mutex
// at this+12 then returns this, so FanInfo* is this object's head),
// followed by ffsdk::Mutex at +0x0c (24B pthread_mutex_t, sizeof
// 0x24 total -- same size as the former raw pad, so the
// Singleton<FanRunInfo>::instance() `new FanRunInfo()` allocation
// below is unchanged).
namespace Ui {
struct WaitMovieDialog;
struct SelectDialog;
struct ConfirmDialog;
struct GuiderWifi;
} // namespace Ui

// Stock Ui_NetworkEth (@0x10c7a4) is a class (not Ui:: struct):
// _ZN13Ui_NetworkEth7setupUiEP7QDialog. Slots follow setupUi ctor
// PLT: +0x00 heatWidget QWidget, +0x04 description QLabel,
// +0x08 title QPushButton, +0x0c label QLabel, +0x10
// connectStatus QToolButton, +0x14 switchEth QToolButton. The
// Ui::NetworkEth struct above is the pointer-access stub for the
// already-matched style bodies; this class owns setupUi.
class QToolButton;
class Ui_NetworkEth {
public:
    QWidget *heatWidget;        // +0x00
    QLabel *description;        // +0x04
    QPushButton *title;         // +0x08
    QLabel *label;              // +0x0c
    QToolButton *connectStatus; // +0x10
    QToolButton *switchEth;     // +0x14
    void setupUi(QDialog *);
    inline void retranslateUi(QDialog *);
};


class FanRunInfo {
public:
    bool b0;
    bool b1;
    bool chamberFan; // +0x02
    bool b3;
    bool light;      // +0x04
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn;  // +0x0a
    bool b11;
    ffsdk::Mutex m_mutex; // +0x0c (24B -> sizeof 0x24)
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
};

class CameraFacade : public QObject {
public:
    // _ZN12CameraFacade16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3e5e20; superdata QObject SMO.
    static const QMetaObject staticMetaObject;
    // _ZN12CameraFacade25staticMetaObjectExtraDataE @0x3e5f38 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    uint8_t pad[0xa0 - sizeof(QObject)];
    CameraFacade();
    virtual ~CameraFacade();
    void clearCameraStreamer();
};

namespace WIFINAMESPACE {
// Canonical wifi_ap_t / WifiInfo per printer_dialogs.cpp /
// ff_batch11_print_wifi.cpp / wifi_info.cpp (sizes 0x14 / 0x24);
// typed layout only here (no ctor/dtor anchored in this TU).
struct wifi_ap_t {
    std::string ssid; // +0x00
    uint8_t pad_04[0x08];
    std::string s_1; // +0x0c
    std::string s_2; // +0x10 (sizeof 0x14)
};
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };
struct WifiInfo {
    QString m_ssid;                        // +0x00
    QString m_password;                    // +0x04
    QString m_identity;                    // +0x08
    eap_method m_eapMethod;                // +0x0c
    eap_phase_authentication m_eapPhase2;  // +0x10
    WifiLockFlag m_locked;                 // +0x14
    WifiSignalLevel m_signalLevel;         // +0x18
    WI_FI_key_mgmt m_wifiMgmt;             // +0x1c
    QString m_connect;                     // +0x20 (sizeof 0x24)
};
class Wifi {
public:
    void wifiApStop();
    void wifiStaStop();
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
    void scan(std::list<wifi_ap_t> &list);
};
} // namespace WIFINAMESPACE

#include <QtGui/QAbstractButton>
#include <QtGui/QIcon>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QMovie>

// Stock: no global _Z9ICON_PATH; each original TU owns a file-local
// _ZL9ICON_PATH (OBJECT LOCAL, size 4, sec 26/.bss; 173 copies in
// firmwareExe .symtab). Keep this TU's copy file-local, matching
// ff_batch11_moreinfo.cpp/kb_temp/print_wifi/settings_ui.cpp.
static QString ICON_PATH;

// _ZTI12SerialObject @0x3d820c base _ZTI7QObject @0x6a14d8 (8B .bss);
// _ZTV12SerialObject 56B @0x3d8218; SMO _ZN12SerialObject16staticMetaObjectE
// 16B @0x3d7bc0 (.rodata). QObject-derived as in main_window.cpp /
// ff_batch11_mainwindow.cpp / classes/SerialObject.h; this TU only
// dereferences m_serial* pointers, so the base is codegen-neutral.
class SerialObject : public QObject {
public:
    void setNozzleHeat(int temp);
    void setSaveConfig(bool flag);
    void setCanPoweroff(bool flag);
    int apiClientOpen();
    void homeManager(bool x, bool y, bool z);
    QString cmdShaperCalibration();
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};

enum Filament_Type {
    Filament_Type_0 = 0,
    Filament_Type_1 = 1,
    Filament_Type_2 = 2,
    Filament_Type_3 = 3,
    Filament_Type_4 = 4,
    Filament_Type_5 = 5,
    Filament_Type_6 = 6,
    Filament_Type_7 = 7,
    Filament_Type_8 = 8,
    Filament_Type_9 = 9,
    Filament_Type_10 = 10,
    Filament_Type_11 = 11,
    Filament_Type_12 = 12
};

class Config {
public:
    std::string getFlashCloudRegCode();
    std::string getFlashCloudAccount();
    std::string getNetworkIp();
    std::string getNetworkGateway();
    std::string getNetworkNetmask();
    std::string getNetworkDns();
    Filament_Type getFilamentType();
    void setFilamentType(int type);
    void setFilament(std::string name);
    bool getEthernetStatus();
    void setEthernetStatus(bool flag);
    void setWifiStationStatus(bool flag);
    void setWifiHotspotStatus(bool flag);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
void getNetworkIp(std::string eth, std::string &ip);

namespace ffupserver {
enum PackageType {
    PackageType_0 = 0,
    PackageType_1 = 1,
    PackageType_2 = 2,
    PackageType_3 = 3
};
} // namespace ffupserver

// _ZTI13UpdateManager @0x3de018 base _ZTI7QObject @0x6a14d8 (8B .bss);
// SMO _ZN13UpdateManager16staticMetaObjectE 16B @0x3ddf28 (.rodata);
// see classes/UpdateManager.h. Pointer-only use here (m_updateManager
// +0x2e4), so the QObject base is codegen-neutral.
class UpdateManager : public QObject {
public:
    void startInstallUpdatePackets();
    void getCurrentPacketDownloadProgress(ffupserver::PackageType &type, int &progress);
    void versionDetail(const QString &version, int &major, int &minor, int &patch);
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
    // _ZN10MainWindow16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3d2c20; superdata QMainWindow SMO.
    static const QMetaObject staticMetaObject;
    // _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static MainWindow *instMainWindow;
    // Canonical interior per main_window.cpp/ff_batch11_mainwindow.cpp
    // MainWindow (+0x14 m_serial .. +0x2e8 m_language). Only
    // m_wifi/m_updateManager/m_networkIp are accessed here, but every
    // slot below is pointer/word-sized at the canonical offset (ctor
    // member-init order has no observable effect: MainWindow is only
    // dereferenced through instMainWindow in this TU), so spelling the
    // interior is layout-identical and codegen-neutral. Field types
    // copied verbatim from canonical ff_batch11_mainwindow.cpp
    // (m_printerStatusManager as canonical 4B PrinterStatusManager
    // class there; m_updateMgr +0x2e4 per ff_batch8_ui_dialogs.cpp).
    uint8_t pad_14[0x1b0 - 0x14];
    WIFINAMESPACE::Wifi *m_wifi;    // 0x1b0
    uint8_t pad_1b4[0x1d8 - 0x1b4];
    QString m_networkIp;            // 0x1d8 (main_window.cpp)
    uint8_t pad_1dc[0x2e0 - 0x1dc];
    void *m_flashClient;            // 0x2e0 (ff_batch11_mainwindow.cpp FlashClient*)
    UpdateManager *m_updateManager; // 0x2e4 (m_updateMgr in ff_batch8_ui_dialogs.cpp)

    QString getMainNetworkIp();
    void setMainNetworkIp(std::string ip);
    void setNetworkType(NetworkType type);
    void startConnectEth();
    void setPrinterStatus(bool a, bool b);
    void setOperationFilament(bool flag);
    bool getHomeCompleted();
    bool getOpenLed();
    float getNozzleRightRealTemp();
    float getBedRealTemp();
    void showPrintWidget(QString path, bool a, bool b, int c);
    void guiderCompleteGoMain();
    void mainAppFastUpdateStatus();
};

class Keyboard : public QDialog { // _ZTI8Keyboard base _ZTI7QDialog
public:
    // _ZN8Keyboard16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3d9770; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN8Keyboard25staticMetaObjectExtraDataE @0x3d9fb0 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static Keyboard *instKeyboard;
    uint8_t pad_14[0xc8 - 0x14];
    Keyboard(bool a, QString title, QString content, bool b, bool c, int d, int e, QString f, QWidget *parent = 0);
};

class GuiderQrencode : public QWidget {
public:
    // _ZN14GuiderQrencode16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3e6a48; superdata QWidget SMO.
    static const QMetaObject staticMetaObject;
    // _ZN14GuiderQrencode25staticMetaObjectExtraDataE @0x3e6c84 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static GuiderQrencode *instGuiderQrencode;
    uint8_t pad_14[0x18 - 0x14];
    GuiderQrencode(QWidget *parent = 0);
};

class Print : public QDialog { // _ZTI5Print base _ZTI7QDialog
public:
    // _ZN5Print16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3dcca8; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN5Print25staticMetaObjectExtraDataE @0x3dde40 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static Print *instPrint;
};

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog
public:
    // _ZN15WaitMovieDialog16staticMetaObjectE: OBJECT GLOBAL sec
    // 15 (.rodata), size 16 @0x3d89d8; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN15WaitMovieDialog25staticMetaObjectExtraDataE @0x3d8b60 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // ui +0x14 per ff_batch11_moreinfo.cpp canonical (ctor
    // @0xd2320 str [r4,#20] after new 12B Ui @0xd233c); tail
    // +0x18..+0x28 unaccessed here. Former pad_14 kept offsets.
    Ui::WaitMovieDialog *ui; // +0x14 (canonical UiWaitMovieDialog view, ff_batch11_moreinfo.cpp; unaccessed here)
    uint8_t pad_18[0x28 - 0x18];
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString text);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN12SelectDialog25staticMetaObjectExtraDataE @0x3d8590 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static SelectDialog *instSelectDialog;
    // ui +0x14 per ff_batch11_mainwindow.cpp canonical (ctor
    // @0xcf34c str [r4,#20] after new 20B Ui; sizeof 0x18).
    Ui::SelectDialog *ui; // +0x14 (canonical ff_batch11_mainwindow.cpp; unaccessed here)
    SelectDialog(Icon_Type type, QString msg, QString okText, QString cancelText, QWidget *parent = 0);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN13ConfirmDialog25staticMetaObjectExtraDataE @0x3d8760 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static ConfirmDialog *instConfirmDialog;
    // ui +0x14: same 0x18 shape as SelectDialog (ctor @0xd06ac
    // new Ui str [r4,#20], per ff_batch11_dialogs canonical head).
    Ui::ConfirmDialog *ui; // +0x14 (canonical ff_batch11_kb_temp.cpp; unaccessed here)
    ConfirmDialog(Icon_Type type, QString msg, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString msg);
};

namespace Ui {

struct CloudSliceQueueDialog {
    uint8_t pad_00[0x0c];
    QLabel *label_0c; // 0x0c
};

struct ProgressDialog {
    uint8_t pad_00[0x04];
    QProgressBar *progressBar; // 0x04
};

struct SetParameter {
    uint8_t pad_00[0x08];
    QWidget *cancel;       // 0x08 "cancel" (Ui_SetParameter::setupUi @0x1288b0)
    QWidget *ok;       // 0x0c "ok" (setupUi @0x1288b0)
    QWidget *label;    // 0x10 "label" (setupUi @0x1288b0)
    QWidget *decrease;    // 0x14 "decrease" (setupUi @0x1288b0)
    QWidget *increase;    // 0x18 "increase" (setupUi @0x1288b0)
    QLabel *value; // 0x1c
};

struct CloudSliceProgressDialog {
    uint8_t pad_00[0x08];
    QLabel *label_progress;          // 0x08
    QProgressBar *progressBar; // 0x0c
};

struct GuiderFilament {
    QLabel *title;      // 0x00
    QWidget *drop;         // 0x04
    QWidget *heatWidget;         // 0x08
    QWidget *cancel;         // 0x0c
    QLabel *stepMsg;      // 0x10
    QPushButton *filamentType;   // 0x14
    QWidget *load;         // 0x18
    QWidget *labelImage;         // 0x1c
    QWidget *step1;         // 0x20 "step1" (Ui_GuiderFilament::setupUi @0x18ef14)
    QWidget *step2;         // 0x24 "step2" (setupUi @0x18ef14)
    QWidget *step3;         // 0x28 "step3" (setupUi @0x18ef14)
    QWidget *back;         // 0x2c
    QWidget *completeWidget;         // 0x30
    QWidget *completeMsg;         // 0x34 "completeMsg" (setupUi @0x18ef14)
    QPushButton *filamentType2;   // 0x38
};

struct License {
    uint8_t pad_00[0x04];
    QTextEdit *plainTextEdit; // 0x04
};

struct CloudDownLoadProgress {
    uint8_t pad_00[0x04];
    QProgressBar *progressBar; // 0x04
    QLabel *label; // 0x08 "label" (Ui_CloudDownLoadProgress::setupUi @0x12e5fc)
    QLabel *title;       // 0x0c "title" (setupUi @0x12e5fc)
    QLabel *progressNum; // 0x10 "progressNum" (setupUi @0x12e5fc)
};

struct FlashConfig {
    uint8_t pad_00[0x0c];
    QLabel *labelName; // 0x0c "labelName" (Ui_FlashConfig::setupUi @0x12308c)
    QWidget *title;       // 0x10 "title" (setupUi @0x12308c)
    QLabel *password; // 0x14
    QLabel *name; // 0x18
};

struct UpdateMainDialog {
    QWidget *widgetMain; // 0x00
    QLabel *labelMessage; // 0x04
    QProgressBar *progressBar; // 0x08
    QWidget *btnRecord; // 0x0c
    QWidget *btnNo; // 0x10
    QWidget *btnUpdate; // 0x14
    QWidget *btnUpdateForce; // 0x18
    QWidget *btnLogs; // 0x1c
    QWidget *widgetComplete; // 0x20 "widgetComplete" (Ui_UpdateMainDialog::setupUi @0x183844)
    QWidget *title;       // 0x24 "title" (setupUi @0x183844)
    QWidget *restart;    // 0x28 "restart" (setupUi @0x183844)
    QWidget *completeTip; // 0x2c "completeTip" (setupUi @0x183844)
    QWidget *icon;       // 0x30 "icon" (setupUi @0x183844)
    QWidget *widgetSearch; // 0x34
    QLabel *labelWait; // 0x38 "labelWait" (setupUi @0x183844)
    QLabel *searchTip; // 0x3c
};

struct NetworkStatic {
    uint8_t pad_00[0x04];
    QLabel *labelIp;    // 0x04
    QLabel *labelDns;    // 0x08
    QLabel *editIp;    // 0x0c "editIp" (Ui_NetworkStatic::setupUi @0x115400; QLabel spelling kept, see body)
    QLabel *editDns; // +0x10 "editDns" (QLabel spelling kept, see body)    // 0x10
    QLabel *labelNetmask;    // 0x14
    QLabel *editGateway; // +0x18 "editGateway" slot    // 0x18
    QLabel *editNetmask; // +0x1c "editNetmask" slot    // 0x1c
    QLabel *labelGateway;    // 0x20 "labelGateway"
    QWidget *help;    // 0x24 "help" (setupUi @0x115400)
    QPushButton *switchStatic; // 0x28
};

struct NetworkEth {
    uint8_t pad_00[0x04];
    QLabel *description;    // 0x04
    QWidget *title;    // 0x08 "title" (Ui_NetworkEth::setupUi @0x10c7a4)
    QWidget *label;    // 0x0c "label" (setupUi @0x10c7a4)
    QPushButton *connectStatus; // 0x10
    QPushButton *switchEth; // 0x14
};

struct GuiderLevelPrint {
    uint8_t pad_00[0x08];
    QWidget *warnWidget;    // 0x08
    QWidget *warnRed;    // 0x0c "warnRed" (Ui_GuiderLevelPrint::setupUi @0x195f2c)
    QWidget *warn;    // 0x10 "warn" (setupUi @0x195f2c)
    QWidget *zAutoStop;    // 0x14 "zAutoStop" (setupUi @0x195f2c)
    QWidget *zAutoAgain;    // 0x18 "zAutoAgain" (setupUi @0x195f2c)
    QWidget *back;    // 0x1c "back" (setupUi @0x195f2c)
    QWidget *calibrateWidget;    // 0x20
    QLabel *remain; // 0x24
    QLabel *stepTip; // 0x28
    QWidget *framePrePrint;    // 0x2c "framePrePrint" (setupUi @0x195f2c)
    QLabel *step2_tip;     // 0x30
    QWidget *step1;    // 0x34
    QWidget *step3;    // 0x38
    QLabel *step3_tip;     // 0x3c
    QWidget *step2;    // 0x40
    QLabel *step1_tip;     // 0x44
    QWidget *line;    // 0x48 "line" (setupUi @0x195f2c)
    QWidget *step4;    // 0x4c
    QLabel *step4_tip;     // 0x50
};

struct LoadFilament {
    uint8_t pad_00[0x08];
    QWidget *close;       // 0x08
    QLabel *description;    // 0x0c
    QPushButton *showFilamentType;   // 0x10
    QPushButton *start; // 0x14
    QWidget *labelImage;       // 0x18
    QWidget *step1;       // 0x1c "step1" (Ui_LoadFilament::setupUi @0x11bdf0)
    QWidget *step2;       // 0x20 "step2" (setupUi @0x11bdf0)
    QWidget *step3;       // 0x24 "step3" (setupUi @0x11bdf0)
    QWidget *again;       // 0x28
};

struct UnloadFilament {
    uint8_t pad_00[0x08];
    QWidget *close;       // 0x08
    QLabel *description;    // 0x0c
    QWidget *showFilamentType;       // 0x10
    QPushButton *start; // 0x14
    QWidget *labelImage;       // 0x18
    QWidget *tipFilament;       // 0x1c
    QWidget *filamentWidget;       // 0x20
    QPushButton *btnPA_CF;    // 0x24 "btnPA_CF" (Ui_UnloadFilament::setupUi @0x120768)
    QPushButton *btnPETG;    // 0x28 "btnPETG" (setupUi @0x120768)
    QPushButton *btnPA;    // 0x2c "btnPA" (setupUi @0x120768)
    QPushButton *btnPAHT;    // 0x30 "btnPAHT" (setupUi @0x120768)
    QPushButton *btnPLA;    // 0x34 "btnPLA" (setupUi @0x120768)
    QPushButton *btnPET_CF;    // 0x38 "btnPET_CF" (setupUi @0x120768)
    QPushButton *btnPETG_CF;    // 0x3c "btnPETG_CF" (setupUi @0x120768)
    QPushButton *btnPLA_CF;    // 0x40 "btnPLA_CF" (setupUi @0x120768)
    QPushButton *btnABS;    // 0x44 "btnABS" (setupUi @0x120768)
    QWidget *defineType;    // 0x48 "defineType" (setupUi @0x120768)
    QWidget *step;       // 0x4c
};

struct ChangeFilament {
    uint8_t pad_00[0x08];
    QWidget *close;       // 0x08
    QLabel *description;    // 0x0c
    QPushButton *showFilamentType;   // 0x10
    QPushButton *start; // 0x14
    QWidget *labelImage;       // 0x18
    QWidget *step1;       // 0x1c "step1" (Ui_ChangeFilament::setupUi @0x1a6f34)
    QWidget *step2;       // 0x20 "step2" (setupUi @0x1a6f34)
    QWidget *step3;       // 0x24 "step3" (setupUi @0x1a6f34)
    QWidget *again;       // 0x28
};

struct SetFanDialog {
    uint8_t pad_00[0x04];
    QLabel *labelChamberFan; // 0x04
};

struct WaitTempArrive {
    uint8_t pad_00[0x08];
    QWidget *close;       // 0x08 "close" (Ui_WaitTempArrive::setupUi @0x17fe68)
    QLabel *label; // 0x0c
};

struct Home { // Ui_Home::setupUi @0x65780 objectNames; ctor PLT per slot
    // Canonical full Ui_Home per ff_batch7_ui2.cpp (setupUi @0x65780
    // store+setObjectName per slot): former pad_00[0x5c] hid
    // +0x00..+0x58, trailing pads hid volume/mac/printerModel/
    // serialNo/timeUsage/filamentUsage/polar/flash. All slots are
    // 4B pointers, so back/label_20 offsets (accessed in
    // doTranslationLabel below) are unchanged.
    QWidget *widgetOne;       // +0x00 "widgetOne" (QWidgetC1)
    QWidget *widgetIdle;      // +0x04 "widgetIdle" (QWidgetC1)
    QToolButton *btnMachine;  // +0x08 "btnMachine" (QToolButtonC1)
    QLabel *btnMachineName;   // +0x0c "btnMachineName" (QLabelC1)
    QPushButton *fileList;    // +0x10 "fileList" (QPushButtonC1)
    QPushButton *remove;      // +0x14 "remove" (QPushButtonC1)
    QPushButton *ossInfo;     // +0x18 "ossInfo" (QPushButtonC1)
    QWidget *widgetADMPRO;    // +0x1c "widgetADMPRO" (QWidgetC1)
    QToolButton *platform;    // +0x20 "platform" (QToolButtonC1)
    QToolButton *extruderL;   // +0x24 "extruderL" (QToolButtonC1)
    QToolButton *led;         // +0x28 "led" (QToolButtonC1)
    QToolButton *info;        // +0x2c "info" (QToolButtonC1)
    QLabel *fan;              // +0x30 "fan" (QLabelC1)
    QLabel *extruderT;        // +0x34 "extruderT" (QLabelC1)
    QLabel *bedT;             // +0x38 "bedT" (QLabelC1)
    QWidget *widgetADM;       // +0x3c "widgetADM" (QWidgetC1)
    QToolButton *platformAdm; // +0x40 "platformAdm" (QToolButtonC1)
    QToolButton *extruderAdm; // +0x44 "extruderAdm" (QToolButtonC1)
    QToolButton *infoAdm;     // +0x48 "infoAdm" (QToolButtonC1)
    QLabel *extruderTAdm;     // +0x4c "extruderTAdm" (QLabelC1)
    QLabel *bedTAdm;          // +0x50 "bedTAdm" (QLabelC1)
    QWidget *widgetTwo;       // +0x54 "widgetTwo" (QWidgetC1)
    QWidget *widget_9;        // +0x58 "widget_9" (QWidgetC1)
    QToolButton *back;        // +0x5c "back" (QToolButtonC1, was mistyped QPushButton*)
    QLabel *label_3;          // +0x60 "label_3"
    QLabel *ipAddress;        // +0x64 "ipAddress" (Ui_Home::setupUi @0x65780)
    QLabel *firmwareVersion;  // +0x68 "firmwareVersion" (setupUi @0x65780)
    QLabel *label_15;         // +0x6c "label_15"
    QLabel *label_7;          // +0x70 "label_7"
    QLabel *label_5;          // +0x74 "label_5"
    QLabel *ram;              // +0x78 "ram" (setupUi @0x65780)
    QLabel *label_14;         // +0x7c "label_14"
    QLabel *volume;           // +0x80 "volume" (QLabelC1)
    QLabel *label_9;          // +0x84 "label_9"
    QLabel *mac;              // +0x88 "mac" (QLabelC1)
    QLabel *printerModel;     // +0x8c "printerModel" (QLabelC1)
    QLabel *label_16;         // +0x90 "label_16"
    QLabel *serialNo;         // +0x94 "serialNo" (QLabelC1)
    QLabel *label_17;         // +0x98 "label_17"
    QLabel *timeUsage;        // +0x9c "timeUsage" (QLabelC1)
    QLabel *label_18;         // +0xa0 "label_18"
    QLabel *filamentUsage;    // +0xa4 "filamentUsage" (QLabelC1)
    QLabel *polar;            // +0xa8 "polar" (QLabelC1)
    QLabel *label_19;         // +0xac "label_19"
    QLabel *flash;            // +0xb0 "flash" (QLabelC1)
    QLabel *label_20;         // +0xb4 "label_20"
};

} // namespace Ui

class QTableWidgetItem;

class GuiderLevelPrint : public QDialog { // _ZTI16GuiderLevelPrint base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    // _ZN16GuiderLevelPrint25staticMetaObjectExtraDataE @0x3e1280 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::GuiderLevelPrint *ui; // 0x14
    SerialObject *m_serial;   // 0x18
    // Typed slots inside the former pad_1c blob, per ctor @0x193b20
    // (add.w r1,r4,#0x12c zero loop @0x193c98..0x193cb0 stores three
    // floats per 12B point from +0x1c to +0x148; str.w [r4,#0x148]/
    // [#0x14c] @0x193c9e zero the counts; new QTimer stored
    // [r4,#0x150] @0x193dc6) and preAutoCalibration @0x1906e4 (same
    // zero loop @0x1906ec..0x190704, then ldr.w [r4,#0x150] passed to
    // QTimer::isActive/start(1000)); identical view already in
    // ff_batch8_ui_dialogs.cpp GuiderLevelPrint. Offsets unchanged:
    // the point block ends at +0x148 where the counts began.
    struct Point {
        float x, y, z;
    };
    Point m_points[25];       // 0x1c..0x148 (25*12B)
    int m_cnt1;               // 0x148
    int m_cnt2;               // 0x14c
    QTimer *m_timer;          // 0x150
    int m_remainTime;         // 0x154
    int m_levelingFlag158;    // 0x158 (zeroed in doStartLeveling @0x1904d4; no meta/UI name evidence)

    // Signals per qt_meta_data_GuiderLevelPrint @0x3e0f24 (560B,
    // methodCount 25, signalCount 5): indices 0-4 match
    // moc_ui_signals.cpp activate() bodies; previously only 3/4
    // were declared, so indices 0-2 had no declaration in this TU.
    void sig_doAutoCalibrationMesh(QString info);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_saveCfg();
    void doStartShaper();
    void saveCfg();
    void doZCalibrationShowUI();
    void preTestShaper();
    void completeTestShaper();
    void doStartLeveling();
    void doSaveCfg();
    void showBedMeshInfo(QString info);
    void goLoadFilament();
    void homeFirst();
    void preAutoCalibration();
    void doAutoCalibration();
    void slot_doAutoCalibrationMesh(QString mesh);
    void startSavePrinter();
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void startTestShaper();
    void doRecommendX();
    void doRecommendY();
    void on_back_clicked();
    void on_drop_clicked();
    void doRemainTime();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN21CloudSliceQueueDialog25staticMetaObjectExtraDataE @0x3e7df0 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::CloudSliceQueueDialog *ui; // 0x14
    bool m_closed;                 // 0x18 (set in closeEvent, ff_batch7_ui2.cpp)

    // Stock _ZTV slot 32 override (word 34; defined ff_batch7_ui2.cpp);
    // declared virtual so this TU's class shape matches stock ZTV.
    virtual void closeEvent(QCloseEvent *e);
    void sig_cancelQueue();
    void setQueueNumber(int num);
    void on_btn_cancel_clicked();
};

class ProgressDialog : public QDialog { // _ZTI14ProgressDialog base _ZTI7QDialog
public:
    // _ZN14ProgressDialog16staticMetaObjectE: OBJECT GLOBAL sec
    // 15 (.rodata), size 16 @0x3d8b68; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN14ProgressDialog25staticMetaObjectExtraDataE @0x3d8d18 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    Ui::ProgressDialog *ui; // 0x14
    int m_max;              // 0x18

    void setValue(int value);
};

class SetParameter : public QDialog { // _ZTI12SetParameter base _ZTI7QDialog
public:
    // _ZN12SetParameter16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3dc868; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN12SetParameter25staticMetaObjectExtraDataE @0x3dcab8 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    Ui::SetParameter *ui; // 0x14
    int m_max;            // 0x18
    int m_min;            // 0x1c
    int m_cur;            // 0x20

    void on_decrease_clicked();
    void on_increase_clicked();
};

class CloudSliceProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN24CloudSliceProgressDialog25staticMetaObjectExtraDataE @0x3e7fe8 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::CloudSliceProgressDialog *ui; // 0x14
    bool m_closed;                    // 0x18 (set in closeEvent, ff_batch7_ui2.cpp)

    // Stock _ZTV slot 32 override (word 34; defined ff_batch7_ui2.cpp);
    // declared virtual so this TU's class shape matches stock ZTV.
    virtual void closeEvent(QCloseEvent *e);
    void sig_cancelSlice();
    void setProgressValue(int value);
    void on_btn_cancel_clicked();
};

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    // _ZN14GuiderFilament25staticMetaObjectExtraDataE @0x3e0d08 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::GuiderFilament *ui; // 0x14
    QTimer *m_timer;        // 0x18
    SerialObject *m_serial; // 0x1c
    int m_targetTemp;       // 0x20
    int m_retryCount;       // 0x24 (doLoadProgress @0x18debc: ++,[+0x24]>2; cf. Load)
    int m_elapsedSec;       // 0x28 (doLoadProgress @0x18debc: ++/s; cf. Load)
    bool m_isIdle;          // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;            // 0x34
    int m_stateCountdown;     // 0x38 (showFilamentType @0x18d6e2 per-type 40/70; doLoadProgress @0x18e4dc: --, <=0 -> 0/state=5)
    int m_extrudeAmount;    // 0x3c (showFilamentType @0x18d5a4 per-type; doLoadProgress @0x18e098 loads +0x3c)

    void initWidget();
    void on_cancel_clicked();
    void on_print_clicked();
    void on_load_clicked();
    void showFilamentType(Filament_Type type);
};

class License : public QDialog { // _ZTI7License base _ZTI7QDialog
public:
    // _ZN7License16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3e17d0; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN7License25staticMetaObjectExtraDataE @0x3e19e0 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    Ui::License *ui; // 0x14
    QFile m_file;    // 0x18
    bool m_flag;     // 0x20

    void initWidget();
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog
public:
    // _ZN21CloudDownLoadProgress16staticMetaObjectE: OBJECT
    // GLOBAL sec 15 (.rodata), size 16 @0x3dcac0; superdata
    // QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN21CloudDownLoadProgress25staticMetaObjectExtraDataE @0x3dcca0 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    Ui::CloudDownLoadProgress *ui; // 0x14
    uint8_t pad_18[0x20 - 0x18];
    int m_max; // 0x20

    // Stock _ZTV slot 32 override (word 34; defined ff_batch7_ui2.cpp);
    // declared virtual so this TU's class shape matches stock ZTV.
    virtual void closeEvent(QCloseEvent *e);
    void setValue(int value);
};

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    // _ZN10GuiderWifi25staticMetaObjectExtraDataE @0x3e6a40 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    // Canonical typed interior per printer_dialogs.cpp /
    // ff_batch8_final_o2.cpp GuiderWifi (ui +0x14; apList +0x28
    // std::list<wifi_ap_t> 8B; connectedSsid +0x38 QString;
    // wifiInfo +0x3c 0x24B -> +0x60; wifi +0x64 doInitWifi
    // @0x237600; isScanning +0x68 endInitWiFiListAndShow
    // @0x237820; pageIndex/pageSize/showListCount +0x6c/+0x70/
    // +0x74 ctor str 7 @0x23a310, getShowList @0x239b0a;
    // isConnecting +0x78). Former pad_14[0x64] kept same offsets;
    // no access to interior in this TU except m_isConnecting.
    uint8_t pad_14[0x14 - 0x14];
    Ui::GuiderWifi *ui; // +0x14 (canonical printer_dialogs.cpp; unaccessed here)
    uint8_t pad_18[0x28 - 0x18];
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList; // +0x28 (8B -> +0x30)
    uint8_t pad_30[0x38 - 0x30];
    QString m_connectedSsid;                      // +0x38
    WIFINAMESPACE::WifiInfo m_wifiInfo;           // +0x3c (0x24B -> +0x60)
    uint8_t pad_60[0x64 - 0x60];
    WIFINAMESPACE::Wifi *m_wifi;                  // +0x64
    bool m_isScanning;                            // +0x68
    uint8_t pad_69[0x03];
    int m_pageIndex;                              // +0x6c
    int m_pageSize;                               // +0x70
    int m_showListCount;                          // +0x74
    bool m_isConnecting;                          // +0x78

    // Signal per qt_meta_data_GuiderWifi @0x3e66fc (540B,
    // methodCount 24, signalCount 1): index 0 is
    // sig_hideOneLableDialog(), activate() in moc_ui_signals.cpp
    // (@0x271a94). Previously undeclared in this TU.
    void sig_hideOneLableDialog();
    void openOneLabelDialog(QString text);
    void closeMovieDialog();
    void changeUIForWIFIConnected(QString ssid = "");
    void changeUIForWIFIConnectFailed(QString msg);
    void changeUIForWIFIConnecting();
    void getInitWIFIList();
    void itemClicked(QTableWidgetItem *item);
    void itemDoClicked(QTableWidgetItem *item);
    void itemDoubleClicked(QTableWidgetItem *item);
    void on_down_pressed();
    void on_up_pressed();
    void on_switchWifi_clicked();
    void receiveData(QString data);
    void closeKeyboard();
    void handleReceiveData();
    void timerOut();
    void hideOneLableDialog();
    void connectedEapWifi();
    void enableSwitch();
    void startSearchWifi();
    void slot_connected();
    void doInitWifi();
    void on_drop_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class NetworkStatic : public QDialog { // _ZTI13NetworkStatic base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    // _ZN13NetworkStatic25staticMetaObjectExtraDataE @0x3daec8 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::NetworkStatic *ui; // 0x14
    bool m_inputEnabled;   // 0x18
    uint8_t pad_19[0x1c - 0x19];
    int m_editType;        // 0x1c

    // Stock _ZTV13NetworkStatic slot 6 (word 8) is NetworkStatic::eventFilter
    // (QObject/QDialog virtual override); declaring it non-virtual here
    // would emit it in no vtable slot if this TU ever defines it.
    virtual bool eventFilter(QObject *watched, QEvent *event);
    void setDisableInput();
    void setEnableInput();
    void openStaticSetting();
    void setConnectStatus(bool status);
    void on_switchStatic_clicked();
    void doCloseStaticSetting();
    void receiveData(QString data);
    void doOpenStaticSetting();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class WaitTempArrive : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN14WaitTempArrive25staticMetaObjectExtraDataE @0x3df8d0 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::WaitTempArrive *ui; // 0x14
    SerialObject *m_serial; // 0x18

    void on_close_clicked();
    void slot_move();
    void slot_timer();
};

class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN16UpdateMainDialog25staticMetaObjectExtraDataE @0x3dff08 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    // Canonical interior per ff_batch8_ui_dialogs.cpp UpdateMainDialog
    // (ctor _ZN16UpdateMainDialogC1EbbP7QWidget @0x183300: m_serial
    // str +0x14, QMovie new/C1 str +0x18, bool arg1 strb +0x1c, arg2
    // strb +0x1d, ui new str +0x20, gates strb +0x24/+0x25, QTimer
    // new str +0x28, m_first strb +0x2c). Pointer/bool slots split
    // former pad_14/pad_1e at identical offsets; this TU accesses
    // ui/m_isForce/m_timer only (timer at canonical +0x28), so
    // -O2 codegen is unchanged.
    uint8_t pad_1c[0x1c - 0x14];
    bool m_field1c;               // +0x1c (ctor bool arg1; no meta/UI name evidence)
    bool m_isForce;               // +0x1d (ctor arg2; updateBtn ldrb [this,#0x1d] @0x181b0c)
    uint8_t pad_1e[0x20 - 0x1e];
    Ui::UpdateMainDialog *ui;     // +0x20
    bool m_showProgressBar;       // +0x24 (updateProcess sig_showProgressBar gate)
    bool m_findNewFirmware;       // +0x25 (updateProcess sig_findNewFirmware gate)
    uint8_t pad_26[0x28 - 0x26];
    QTimer *m_timer;              // +0x28 (ctor str +0x28)
    bool m_first;                 // +0x2c (ctor strb +0x2c)

    void on_btnUpdate_clicked();
    void updateBtn(bool show);
    void updateProgress();
};

class NetworkEth : public QDialog { // _ZTI10NetworkEth base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    // _ZN10NetworkEth25staticMetaObjectExtraDataE @0x3daa38 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static NetworkEth *instNetworkEth; // 0x6a2024
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui_NetworkEth *ui; // 0x14
    QTimer *m_timer;    // 0x18
    NetworkEth(QWidget *parent = 0);
    virtual ~NetworkEth();

    void connectedStyle(QString ip);
    void notConnectedStyle();
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class FlashConfig : public QWidget {
public:
    // _ZN11FlashConfig16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3dc000; superdata QWidget SMO.
    static const QMetaObject staticMetaObject;
    // _ZN11FlashConfig25staticMetaObjectExtraDataE @0x3dc1f4 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    Ui::FlashConfig *ui; // 0x14

    void setRegisterCode();
    void printerNameChange();
};

class LoadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    // _ZN12LoadFilament25staticMetaObjectExtraDataE @0x3db9fc 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::LoadFilament *ui;       // 0x14
    QTimer *m_timer;            // 0x18
    SerialObject *m_serial;     // 0x1c
    int m_targetTemp;           // 0x20
    int m_retryCount;           // 0x24 (doLoadProgress @0x11ad54: ++,[+0x24]>2)
    int m_elapsedSec;           // 0x28 (doLoadProgress @0x11ad54: ++/s, >0x190/>0x258)
    bool m_isIdle;              // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;                // 0x34
    int m_stateCountdown;     // 0x38 (initWidget=40 @0x11abb8; doLoadProgress @0x11b334: --, <=0 -> 0/state=5)
    int m_extrudeAmount;        // 0x3c (showFilamentType @0x11a638 =0x12c; "G1 E.. F.." @0x11ae46)
    Filament_Type m_filType;    // 0x40

    void showFilamentType(Filament_Type type, bool flag);
    void initWidget();
    void moveCenter();
    void closeWidget();
    void on_start_clicked();
};

class UnloadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    // _ZN14UnloadFilament25staticMetaObjectExtraDataE @0x3dbe74 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::UnloadFilament *ui; // 0x14
    QTimer *m_timer;        // 0x18
    SerialObject *m_serial; // 0x1c
    int m_targetTemp;       // 0x20
    int m_retryCount;       // 0x24 (doLoadProgress @0x11e91c: ++,[+0x24]>2; cf. Load)
    int m_elapsedSec;       // 0x28 (doLoadProgress @0x11e91c: ++/s; cf. Load)
    bool m_isIdle;          // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;            // 0x34

    void moveCenter();
    void closeWidget();
    void on_start_clicked();
};

class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    // _ZN14ChangeFilament25staticMetaObjectExtraDataE @0x3e2ecc 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::ChangeFilament *ui;     // 0x14
    QTimer *m_timer;            // 0x18
    SerialObject *m_serial;     // 0x1c
    int m_targetTemp;           // 0x20
    int m_retryCount;           // 0x24 (doLoadProgress @0x1a5ee4: ++,[+0x24]>2)
    int m_elapsedSec;           // 0x28 (doLoadProgress @0x1a5ee4: ++/s, >0x190/>0x258)
    bool m_isIdle;              // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    Filament_Type m_filType;    // 0x34
    int m_state;                // 0x38
    int m_extrudeAmount;        // 0x3c (showFilamentType @0x1a5940 per-type; cf. Load @0x11a638)
    int m_feedRate;             // 0x40 (showFilamentType @0x1a5930 =0x12c; doLoadProgress @0x1a5fd6 "G1 E300 F"+this)

    void showFilamentType(Filament_Type type, bool flag);
    void initWidget();
    void moveCenter();
    void closeWidget();
    void on_start_clicked();
};

class SetFanDialog : public QDialog { // _ZTI12SetFanDialog base _ZTI7QDialog
public:
    // _ZN12SetFanDialog16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3e19e8; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN12SetFanDialog25staticMetaObjectExtraDataE @0x3e1c20 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    Ui::SetFanDialog *ui;   // 0x14
    uint8_t pad_18[0x1c - 0x18];
    float m_chamberSpeed;   // 0x1c
    SerialObject *m_serial; // 0x20

    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
};

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture base _ZTI7QDialog
public:
    // _ZN14ShowBigPicture16staticMetaObjectE: OBJECT GLOBAL sec
    // 15 (.rodata), size 16 @0x3decc0; superdata QDialog SMO.
    static const QMetaObject staticMetaObject;
    // _ZN14ShowBigPicture25staticMetaObjectExtraDataE @0x3def60 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void oneButtonDialogShow(Icon_Type type, QString text);
};

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    // _ZN4Home25staticMetaObjectExtraDataE @0x3d4cc0 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::Home *ui; // 0x14

    bool checkNozzleTemperature();
    bool checkBedTemperature();
    void doTranslationLabel();
};

class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN9ClientAPI25staticMetaObjectExtraDataE @0x3ddf20 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;

    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog
public:
    // _ZN11PolarConfig16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3de068 (superdata QDialog). Present in
    // stock moc_polarConfig, missing here unlike Scanner et al.
    static const QMetaObject staticMetaObject;
    // _ZN11PolarConfig25staticMetaObjectExtraDataE @0x3de318 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Stock _ZTV11PolarConfig slot 6 (word 8) override (QObject/QDialog
    // eventFilter); virtual decl keeps this TU's class shape at stock.
    virtual bool eventFilter(QObject *watched, QEvent *event);
    void polarSwitch();
    void on_save_clicked();
    void disconnectedPolarCloud();
    void connectedPolarCloud();
    void receiveData(QString data);
    void on_polarSelectShowBtn_clicked();
    void slot_disconnectDialog();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class Scanner : public QDialog { // _ZTI7Scanner base _ZTI7QDialog
public:
    // _ZN7Scanner16staticMetaObjectE @0x3e00c8 (16B .rodata);
    // qt_meta_data_Scanner @0x3e014c (160B, 5 methods, 1 signal):
    // index 0 is sig_showScanStr(QString), activate() in
    // moc_ui_signals.cpp. Previously undeclared in this TU.
    static const QMetaObject staticMetaObject;
    // _ZN7Scanner25staticMetaObjectExtraDataE @0x3e0310 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;

    void sig_showScanStr(QString str);
    void on_clear_pressed();
    void on_ok_pressed();
    void showScanStr(QString str);
    void on_lineEdit_pressed();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ================================================================
// Home (0x00060c3c-0x00060c3c, 1 function)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x00060c3c
// SYMBOL: _ZN4Home18doTranslationLabelEv
void Home::doTranslationLabel()
{
    ui->label_18->setText(tr("Filament Usage:"));
    ui->label_17->setText(tr("Printing Time:"));
    ui->label_7->setText(tr("IP-Address:"));
    ui->label_9->setText(tr("MAC:"));
    ui->label_16->setText(tr("Serial No:"));
    ui->label_3->setText(tr("Printer Model:"));
    ui->label_5->setText(tr("Build Volume:"));
    ui->label_7->setText(tr("Printer Name:"));
    ui->label_15->setText(tr("Firmware Version:"));
    ui->label_14->setText(tr("Remaining RAM:"));
    ui->label_19->setText(tr("Polar Code:"));
    ui->label_20->setText(tr("Flash Code:"));
    ui->back->setText(tr("Printer Info"));
}


// ================================================================
// NetworkEth (0x0010b5b4-0x0010c7a4, 4 bound functions + unbound
// ~NetworkEth/NetworkEth ctor/Ui_NetworkEth::setupUi; one class
// block in VA order, see TU header)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0010b5b4
// SYMBOL: _ZN10NetworkEth14connectedStyleE7QString
void NetworkEth::connectedStyle(QString ip)
{
    ui->connectStatus->setStyleSheet("border:0px;color:#FFFFFF;font:20px;");
    ui->connectStatus->setIcon(QIcon(ICON_PATH + "settings/network/cicrle_green.png"));
    ui->description->setStyleSheet("color: #FFFFFF;font: 18px;");
    ui->connectStatus->setText(tr("Connected"));
    ui->description->setText(tr("IP Address: ") + ip);
}

// ADDRESS: FIRMWAREEXE 0x0010b7b8
// SYMBOL: _ZN10NetworkEth17notConnectedStyleEv
void NetworkEth::notConnectedStyle()
{
    ui->connectStatus->setStyleSheet("border:0px;color:#BBBBBB;font:20px;");
    ui->connectStatus->setIcon(QIcon(ICON_PATH + "settings/network/cicrle.png"));
    ui->description->setStyleSheet("color: #8EA2BF;font: 18px;");
    ui->connectStatus->setText(tr("No connection"));
    ui->description->setText(tr("Please plug the network cable into the\nethernet socket on the back of the printer."));
}

// ADDRESS: FIRMWAREEXE 0x0010b974
// SYMBOL: _ZN10NetworkEth21changeConnectedStatusEv
void NetworkEth::changeConnectedStatus()
{
    if (MainWindow::instMainWindow->getMainNetworkIp().length() > 5 &&
        MainWindow::instMainWindow->getMainNetworkIp().length() <= 15) {
        connectedStyle(MainWindow::instMainWindow->getMainNetworkIp().trimmed());
    } else {
        notConnectedStyle();
    }
}

// ADDRESS: FIRMWAREEXE 0x0010ba64
// SYMBOL: _ZN10NetworkEth20on_switchEth_clickedEv
void NetworkEth::on_switchEth_clicked()
{
    ffsdk::Singleton<CameraFacade>::instance()->clearCameraStreamer();
    if (getConfigFile()->configFile()->getEthernetStatus()) {
        getConfigFile()->configFile()->setEthernetStatus(false);
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        system("killall udhcpc");
        system("ipaddr flush dev eth0");
        m_timer->stop();
        notConnectedStyle();
        MainWindow::instMainWindow->setMainNetworkIp("");
        ui->switchEth->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    } else {
        system("ipaddr flush dev wlan0");
        system("ipaddr flush dev eth0");
        getConfigFile()->configFile()->setWifiStationStatus(false);
        getConfigFile()->configFile()->setWifiHotspotStatus(false);
        getConfigFile()->configFile()->setEthernetStatus(true);
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        MainWindow::instMainWindow->setMainNetworkIp("");
        MainWindow::instMainWindow->m_wifi->wifiApStop();
        MainWindow::instMainWindow->m_wifi->wifiStaStop();
        MainWindow::instMainWindow->startConnectEth();
        if (!m_timer->isActive()) {
            m_timer->start();
        }
        ui->switchEth->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    }
}

// ~NetworkEth @0x0010bdd8 (432B, _ZN10NetworkEthD1Ev, no ADDRESS
// anchor: unbound, cf. TU header).
NetworkEth::~NetworkEth()
{
    qDebug() << "../source/UI/networkEth.cpp" << "~NetworkEth";
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instNetworkEth = 0;
    delete ui;
}

// NetworkEth ctor @0x0010bfac (2038B, _ZN10NetworkEthC1EP7QWidget,
// no ADDRESS anchor: unbound, cf. TU header).
NetworkEth::NetworkEth(QWidget *parent) : QDialog(parent), ui(new Ui_NetworkEth)
{
    qDebug() << "../source/UI/networkEth.cpp" << "NetworkEth";
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    instNetworkEth = this;
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(changeConnectedStatus()));
    m_timer->setInterval(1000);
    if (getConfigFile()->configFile()->getEthernetStatus()) {
        std::string ip;
        getNetworkIp("eth0", ip);
        qDebug() << "../source/UI/networkEth.cpp" << " getNetworkIp: " << '"' << QString::fromAscii(ip.data(), ip.size()) << '"';
        if ((int)ip.size() > 6) {
            connectedStyle(QString::fromAscii(ip.data(), ip.size()));
        } else {
            MainWindow::instMainWindow->setMainNetworkIp("");
            notConnectedStyle();
        }
        ui->switchEth->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        notConnectedStyle();
        ui->switchEth->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

// Ui_NetworkEth::retranslateUi (helper called by setupUi below; no
// standalone .symtab symbol in firmwareExe -- inlined into
// setupUi @0x0010c7a4 in stock, so no ADDRESS anchor).
void Ui_NetworkEth::retranslateUi(QDialog *NetworkEth)
{
    NetworkEth->setWindowTitle(QApplication::translate("NetworkEth", "Dialog", 0, QApplication::UnicodeUTF8));
    description->setText(QApplication::translate("NetworkEth", "Please plug the network cable into the \nethernet socket on the back of the printer.", 0, QApplication::UnicodeUTF8));
    title->setText(QApplication::translate("NetworkEth", "Ethernet", 0, QApplication::UnicodeUTF8));
    label->setText(QString());
    connectStatus->setText(QApplication::translate("NetworkEth", "  No connection", 0, QApplication::UnicodeUTF8));
    switchEth->setText(QString());
}

// Ui_NetworkEth::setupUi @0x0010c7a4 (2350B WEAK,
// _ZN13Ui_NetworkEth7setupUiEP7QDialog, no ADDRESS anchor: unbound,
// cf. TU header).
void Ui_NetworkEth::setupUi(QDialog *NetworkEth)
{
    if (NetworkEth->objectName().isEmpty())
        NetworkEth->setObjectName(QString::fromUtf8("NetworkEth"));
    NetworkEth->resize(443, 353);
    NetworkEth->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    heatWidget = new QWidget(NetworkEth);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(3, 3, 435, 353));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    description = new QLabel(heatWidget);
    description->setObjectName(QString::fromUtf8("description"));
    description->setGeometry(QRect(15, 150, 411, 211));
    {
        QPalette palette;
        QBrush brush1(QColor(142, 162, 191, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush1);
        QBrush brush2(QColor(48, 48, 48, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush2);
        palette.setBrush(QPalette::Active, QPalette::Text, brush1);
        palette.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
        palette.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        description->setPalette(palette);
        QFont font;
        font.setWeight(50);
        font.setStyle(QFont::StyleNormal);
        font.setWeight(50);
        description->setFont(font);
    }
    description->setStyleSheet(QString::fromUtf8("color: #8EA2BF;\nfont: 18px;"));
    description->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignTop);
    description->setWordWrap(true);
    title = new QPushButton(heatWidget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));
    label = new QLabel(heatWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    connectStatus = new QToolButton(heatWidget);
    connectStatus->setObjectName(QString::fromUtf8("connectStatus"));
    connectStatus->setGeometry(QRect(14, 80, 290, 51));
    connectStatus->setStyleSheet(QString::fromUtf8("border:0px;\ncolor:#BBBBBB;\nfont:20px;"));
    {
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/res/icon/settings/network/cicrle.png"), QSize(), QIcon::Normal, QIcon::Off);
        connectStatus->setIcon(icon);
    }
    connectStatus->setIconSize(QSize(28, 28));
    connectStatus->setToolButtonStyle(Qt::ToolButtonIconOnly);
    switchEth = new QToolButton(heatWidget);
    switchEth->setObjectName(QString::fromUtf8("switchEth"));
    switchEth->setGeometry(QRect(290, 0, 131, 64));
    switchEth->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    {
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
        switchEth->setIcon(icon);
    }
    switchEth->setIconSize(QSize(120, 64));
    retranslateUi(NetworkEth);
    QMetaObject::connectSlotsByName(NetworkEth);
}

// ================================================================
// NetworkStatic (0x0011185c-0x00112664, 4 functions; moc 0x0026b038 at TU end)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0011185c
// SYMBOL: _ZN13NetworkStatic15setDisableInputEv
void NetworkStatic::setDisableInput()
{
    m_inputEnabled = false;
    ui->editDns->setEnabled(false);
    ui->editGateway->setEnabled(false);
    ui->editIp->setEnabled(false);
    ui->editNetmask->setEnabled(false);
    ui->editDns->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editGateway->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editNetmask->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkIp()));
    ui->editGateway->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway()));
    ui->editNetmask->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask()));
    ui->editDns->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()));
}

// ADDRESS: FIRMWAREEXE 0x00111cf0
// SYMBOL: _ZN13NetworkStatic14setEnableInputEv
void NetworkStatic::setEnableInput()
{
    m_inputEnabled = true;
    ui->editDns->setEnabled(true);
    ui->editGateway->setEnabled(true);
    ui->editIp->setEnabled(true);
    ui->editNetmask->setEnabled(true);
    ui->editDns->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editGateway->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editNetmask->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->editIp->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkIp()));
    ui->editGateway->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway()));
    ui->editNetmask->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask()));
    ui->editDns->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()));
}

// ADDRESS: FIRMWAREEXE 0x00112184
// SYMBOL: _ZN13NetworkStatic16setConnectStatusEb
void NetworkStatic::setConnectStatus(bool status)
{
    if (status) {
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        setDisableInput();
    } else {
        ui->switchStatic->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        setEnableInput();
    }
}

// ADDRESS: FIRMWAREEXE 0x00112664
// SYMBOL: _ZN13NetworkStatic17openStaticSettingEv
void NetworkStatic::openStaticSetting()
{
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Please wait..."));
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Please wait..."), 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    QTimer::singleShot(100, this, "1doOpenStaticSetting()");
}

// ================================================================
// LoadFilament (0x0011ab64-0x0011b7ac, 3 bound functions + unbound
// closeWidget candidate @0x0011b3e0 between initWidget/on_start)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0011ab64
// SYMBOL: _ZN12LoadFilament10initWidgetEv
void LoadFilament::initWidget()
{
    ui->showFilamentType->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#3993FA;font-weight:bold;border-radius:10px;");
    ui->showFilamentType->setEnabled(true);
    m_targetTemp = 220;
    m_stateCountdown = 40;
    m_isIdle = false;
    m_retryCount = 0;
    m_elapsedSec = 0;
    m_filType = getConfigFile()->configFile()->getFilamentType();
    m_extrudeAmount = 300;
    m_timer->stop();
    m_state = 0;
    showFilamentType(m_filType, false);
    ui->close->hide();
    ui->start->show();
    ui->again->hide();
    ui->description->setStyleSheet("color: #FFFFFF;font: 18px;");
    ui->description->setText(tr("Please load the filament according to the instructions \nbelow.  Click [Load]"));
    m_serial->setNozzleHeat(0);
    m_serial->sendGcodeCmd("M82", true, APIType_0, false, false);
    ui->labelImage->setStyleSheet("background-image: url(:/res/icon/filament/loadStepPro.png);background-repeat: no-repeat;color:#FFFFFF");
}

// LoadFilament::closeWidget @0x0011b3e0 (380B candidate; no anchor
// row, see main_window.cpp quartet note on QString dtor inlining).
void LoadFilament::closeWidget()
{
    if (!m_isIdle && m_state != 5) {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Type_1,
            tr("Are you sure to\n cancel load?"),
            SelectDialog::tr("Yes"),
            SelectDialog::tr("No"),
            0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted) {
            return;
        }
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        MainWindow::instMainWindow->setOperationFilament(false);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        initWidget();
    } else {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x0011b55c
// SYMBOL: _ZN12LoadFilament16on_start_clickedEv
void LoadFilament::on_start_clicked()
{
    if (m_state == 0) {
        ui->showFilamentType->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#3E3E3E;font-weight:bold;border-radius:10px;");
        ui->showFilamentType->setEnabled(false);
        ui->close->show();
        ui->start->hide();
        ui->start->setText(tr("Start"));
        ui->again->hide();
        m_serial->setNozzleHeat(m_targetTemp);
        m_state = 1;
        ui->description->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->description->setText(tr("Heating, please wait..."));
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        MainWindow::instMainWindow->setOperationFilament(true);
        QTimer::singleShot(50, this, "1moveCenter()");
    } else if (m_state == 2) {
        m_state = 3;
        ui->close->hide();
        ui->start->hide();
        ui->description->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->description->setText(tr("Loading, please wait..."));
    } else if (m_state == 5) {
        closeWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x0011b7ac
// SYMBOL: _ZN12LoadFilament10moveCenterEv
void LoadFilament::moveCenter()
{
    if (Print::instPrint != 0) {
        m_serial->sendGcodeCmd("G1 X108 Y108 F3000", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("M18", true, APIType_0, false, false);
    }
    if (Print::instPrint == 0) {
        MainWindow::instMainWindow->setPrinterStatus(true, false);
    }
}

// ================================================================
// UnloadFilament (0x0011f234-0x0011f5a4, 3 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0011f234
// SYMBOL: _ZN14UnloadFilament11closeWidgetEv
void UnloadFilament::closeWidget()
{
    if (!m_isIdle && m_state != 5) {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Type_1,
            tr("Are you sure to\n cancel unload?"),
            SelectDialog::tr("Yes"),
            SelectDialog::tr("No"),
            0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted) {
            return;
        }
    }
    m_timer->stop();
    m_serial->setNozzleHeat(0);
    if (Print::instPrint == 0) {
        MainWindow::instMainWindow->setPrinterStatus(false, false);
    }
    close();
}

// ADDRESS: FIRMWAREEXE 0x0011f36c
// SYMBOL: _ZN14UnloadFilament16on_start_clickedEv
void UnloadFilament::on_start_clicked()
{
    if (m_state == 0) {
        ui->showFilamentType->setEnabled(false);
        ui->close->show();
        ui->start->hide();
        ui->start->setText(tr("Start"));
        ui->tipFilament->hide();
        ui->description->show();
        ui->showFilamentType->show();
        ui->filamentWidget->hide();
        ui->labelImage->show();
        ui->step->show();
        m_serial->setNozzleHeat(m_targetTemp);
        m_state = 1;
        ui->description->setStyleSheet("color: #ED516D;font: 20px;");
        ui->description->setText(tr("Heating, please wait..."));
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        QTimer::singleShot(50, this, "1moveCenter()");
    } else if (m_state == 2) {
        m_state = 3;
        ui->close->hide();
        ui->start->hide();
        ui->description->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->description->setText(tr("Please press the extruder \nand put out fast."));
    } else if (m_state == 5) {
        closeWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x0011f5a4
// SYMBOL: _ZN14UnloadFilament10moveCenterEv
void UnloadFilament::moveCenter()
{
    if (Print::instPrint != 0) {
        m_serial->sendGcodeCmd("G1 X108 Y108 F3000", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("M18", true, APIType_0, false, false);
    }
    if (Print::instPrint == 0) {
        MainWindow::instMainWindow->setPrinterStatus(true, false);
    }
}

// ================================================================
// FlashConfig (0x0012212c-0x001222e0, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0012212c
// SYMBOL: _ZN11FlashConfig17printerNameChangeEv
void FlashConfig::printerNameChange()
{
    ui->name->setText(
        QString::fromStdString(getConfigFile()->configFile()->getFlashCloudAccount()).trimmed());
    ui->password->setText(
        QString::fromStdString(getConfigFile()->configFile()->getFlashCloudRegCode()).trimmed());
}

// ADDRESS: FIRMWAREEXE 0x001222e0
// SYMBOL: _ZN11FlashConfig15setRegisterCodeEv
void FlashConfig::setRegisterCode()
{
    ui->password->setText(
        QString::fromStdString(getConfigFile()->configFile()->getFlashCloudRegCode()).trimmed());
    update();
}

// ================================================================
// SetParameter (0x00128298-0x0012832c, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x00128298
// SYMBOL: _ZN12SetParameter19on_decrease_clickedEv
void SetParameter::on_decrease_clicked()
{
    m_cur--;
    if (m_cur <= m_min) {
        m_cur = m_min;
    }
    ui->value->setText(QString().number(m_cur));
}

// ADDRESS: FIRMWAREEXE 0x0012832c
// SYMBOL: _ZN12SetParameter19on_increase_clickedEv
void SetParameter::on_increase_clicked()
{
    m_cur++;
    if (m_cur >= m_max) {
        m_cur = m_max;
    }
    ui->value->setText(QString().number(m_cur));
}

// ================================================================
// CloudDownLoadProgress (0x0012decc-0x0012decc, 1 function)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0012decc
// SYMBOL: _ZN21CloudDownLoadProgress8setValueEi
void CloudDownLoadProgress::setValue(int value)
{
    if (value >= m_max)
        value = m_max;
    if (value < 0)
        value = 0;
    int percent = (int)((float)value / (float)m_max * 100.0f);
    ui->progressBar->setValue(percent);
    ui->progressNum->setText(QString("%1%").arg(percent));
}

// ================================================================
// WaitTempArrive (0x0017f57c-0x0017f944, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0017f57c
// SYMBOL: _ZN14WaitTempArrive9slot_moveEv
void WaitTempArrive::slot_move()
{
    if (!MainWindow::instMainWindow->getHomeCompleted()) {
        m_serial->homeManager(true, true, true);
    }
    m_serial->sendGcodeCmd("G1 Z180 F3000", true, APIType_0, false, false);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=1", true, APIType_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
    QTimer::singleShot(100, this, "1slot_timer()");
}

// ADDRESS: FIRMWAREEXE 0x0017f944
// SYMBOL: _ZN14WaitTempArrive16on_close_clickedEv
void WaitTempArrive::on_close_clicked()
{
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, APIType_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    close();
}

// ================================================================
// UpdateMainDialog (0x001818c0-0x001823dc, 3 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x001818c0
// SYMBOL: _ZN16UpdateMainDialog14updateProgressEv
void UpdateMainDialog::updateProgress()
{
    int progress;
    ffupserver::PackageType type;
    MainWindow::instMainWindow->m_updateManager->getCurrentPacketDownloadProgress(type, progress);
    switch (type) {
    case ffupserver::PackageType_0:
        ui->labelMessage->setText(tr("kernel downloading..."));
        break;
    case ffupserver::PackageType_1:
        ui->labelMessage->setText(tr("control downloading..."));
        break;
    case ffupserver::PackageType_2:
        ui->labelMessage->setText(tr("library downloading..."));
        break;
    case ffupserver::PackageType_3:
        ui->labelMessage->setText(tr("software downloading..."));
        break;
    default:
        break;
    }
    ui->progressBar->setValue(progress);
    QCoreApplication::processEvents();
    ui->btnNo->hide();
    ui->btnRecord->hide();
    ui->btnUpdate->hide();
    ui->btnLogs->hide();
    ui->btnUpdateForce->hide();
    ui->widgetSearch->hide();
    ui->widgetComplete->hide();
    ui->widgetMain->show();
}

// ADDRESS: FIRMWAREEXE 0x00181b04
// SYMBOL: _ZN16UpdateMainDialog9updateBtnEb
void UpdateMainDialog::updateBtn(bool show)
{
    ui->btnUpdate->setVisible(show & !m_isForce);
    ui->btnNo->setVisible(show & !m_isForce);
    ui->btnRecord->setVisible(show & !m_isForce);
    ui->btnLogs->setVisible(show & m_isForce);
    ui->btnUpdateForce->setVisible(show & m_isForce);
    if (m_isForce) {
        ui->labelMessage->setText(tr("There is a new firmware version.\nUpdate it"));
    } else {
        ui->labelMessage->setText(tr("There is a new firmware version.\nUpdate it ?"));
    }
}

// ADDRESS: FIRMWAREEXE 0x001823dc
// SYMBOL: _ZN16UpdateMainDialog20on_btnUpdate_clickedEv
void UpdateMainDialog::on_btnUpdate_clicked()
{
    ui->widgetMain->hide();
    ui->widgetSearch->show();
    ui->widgetComplete->hide();
    ui->searchTip->setText(tr("Installing..."));
    ui->btnNo->hide();
    ui->btnUpdate->hide();
    ui->btnRecord->hide();
    ui->btnLogs->hide();
    ui->btnUpdateForce->hide();
    update();
    repaint();
    QCoreApplication::processEvents();
    sleep(3);
    MainWindow::instMainWindow->m_updateManager->startInstallUpdatePackets();
}

// ================================================================
// GuiderFilament (0x0018d238-0x0018e928, 5 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0018d238
// SYMBOL: _ZN14GuiderFilament10initWidgetEv
void GuiderFilament::initWidget()
{
    ui->completeWidget->hide();
    ui->heatWidget->show();
    ui->filamentType->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#000000;font-weight:bold;border-radius:10px;");
    ui->filamentType->setEnabled(false);
    ui->title->setText(tr("Load the filament"));
    ui->stepMsg->setText(tr("Please load the filament according to the instructions below. \nClick [Load]"));
    ui->stepMsg->setStyleSheet("color: #FFFFFF;font: 20px;");
    m_isIdle = false;
    m_retryCount = 0;
    m_elapsedSec = 0;
    m_targetTemp = 220;
    m_stateCountdown = 40;
    m_timer->stop();
    m_state = 0;
    ui->filamentType->setText("PLA");
    ui->filamentType2->setText("PLA");
    ui->load->show();
    ui->cancel->hide();
    ui->drop->show();
    ui->labelImage->setStyleSheet("background-image: url(:/res/icon/filament/loadStepPro.png);background-repeat: no-repeat;color:#FFFFFF");
}

// ADDRESS: FIRMWAREEXE 0x0018d4ac
// SYMBOL: _ZN14GuiderFilament16showFilamentTypeE13Filament_Type
void GuiderFilament::showFilamentType(Filament_Type type)
{
    switch (type) {
    case Filament_Type_1:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PLA");
        break;
    case Filament_Type_2:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PLA-CF");
        break;
    case Filament_Type_3:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("ABS");
        break;
    case Filament_Type_4:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PETG");
        break;
    case Filament_Type_5:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PETG-CF");
        break;
    case Filament_Type_6:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PA");
        break;
    case Filament_Type_7:
        m_extrudeAmount = 120;
        m_stateCountdown = 70;
        ui->filamentType->setText("TPU");
        break;
    case Filament_Type_8:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PC");
        break;
    case Filament_Type_9:
        ui->filamentType->setText("PAHT");
        break;
    case Filament_Type_11:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PET-CF");
        break;
    case Filament_Type_10:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText("PA-CF");
        break;
    case Filament_Type_12:
        m_extrudeAmount = 300;
        m_stateCountdown = 40;
        ui->filamentType->setText(tr("Custom"));
        break;
    default:
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x0018d8c0
// SYMBOL: _ZN14GuiderFilament15on_load_clickedEv
void GuiderFilament::on_load_clicked()
{
    if (m_state != 0) {
        return;
    }
    ui->load->hide();
    ui->cancel->show();
    m_serial->setNozzleHeat(m_targetTemp);
    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    m_state = 1;
    ui->back->hide(); // +0x2c "back" (Ui_GuiderFilament::setupUi @0x18ef14)
    ui->drop->hide();
    ui->filamentType->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#000000;font-weight:bold;border-radius:10px;");
    ui->filamentType->setEnabled(false);
    int temp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    ui->stepMsg->setStyleSheet("color: #FFFFFF;font: 20px;");
    ui->stepMsg->setText(tr("Preheating...   ") + QString::number(temp) + "/" + QString::number(m_targetTemp) + "\xe2\x84\x83");
}

// ADDRESS: FIRMWAREEXE 0x0018dc00
// SYMBOL: _ZN14GuiderFilament17on_cancel_clickedEv
void GuiderFilament::on_cancel_clicked()
{
    m_state = 0;
    ui->stepMsg->setText(tr(""));
    ui->stepMsg->setStyleSheet("color: #FFFFFF;font: 20px;");
    m_serial->setNozzleHeat(0);
    m_timer->stop();
    initWidget();
}

// ADDRESS: FIRMWAREEXE 0x0018e928
// SYMBOL: _ZN14GuiderFilament16on_print_clickedEv
void GuiderFilament::on_print_clicked()
{
    QString dst = "/data/Cube-PLA-Test.gcode";
    QString src = ":/res/icon/main/Cube-PLA-Test.gcode";
    QFile dstFile(dst);
    dstFile.remove();
    sync();
    QFile srcFile(src);
    int retry = 5;
    while (!srcFile.copy(dst)) {
        retry--;
        if (retry == 0)
            break;
    }
    sync();
    QFile checkFile(dst);
    if (checkFile.exists()) {
        MainWindow::instMainWindow->showPrintWidget(dst, false, true, -1);
    } else {
        MainWindow::instMainWindow->guiderCompleteGoMain();
    }
    close();
}

// ================================================================
// GuiderLevelPrint (0x001901a8-0x00191ba0, 7 functions; moc 0x0026d504 at TU end)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x001901a8
// SYMBOL: _ZN16GuiderLevelPrint15doStartLevelingEv
void GuiderLevelPrint::doStartLeveling()
{
    m_serial->setCanPoweroff(false);
    ui->calibrateWidget->show();
    ui->warnWidget->hide();
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/step1.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step1_tip->setText(tr("Homing"));
    ui->step2_tip->setText(tr("Leveling"));
    ui->step3_tip->setText(tr("Vibration"));
    ui->step4_tip->setText(tr("Completed"));
    ui->step4->show();
    ui->step4_tip->show();
    m_remainTime = 490;
    m_levelingFlag158 = 0;
    ui->remain->setText("");
    QTimer::singleShot(100, this, "1homeFirst()");
}

// ADDRESS: FIRMWAREEXE 0x00190538
// SYMBOL: _ZN16GuiderLevelPrint20doZCalibrationShowUIEv
void GuiderLevelPrint::doZCalibrationShowUI()
{
    m_serial->sendGcodeCmd("G1 Z50 F6000", true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, APIType_0, false, false);
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    QTimer::singleShot(200, this, "1preAutoCalibration()");
}

// ADDRESS: FIRMWAREEXE 0x0019073c
// SYMBOL: _ZN16GuiderLevelPrint9doSaveCfgEv
void GuiderLevelPrint::doSaveCfg()
{
    m_serial->setSaveConfig(false);
    if (MainWindow::instMainWindow->getOpenLed()) {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, APIType_0, false, false);
    }
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->stepTip->setText(tr("Completed") + " !");
    m_serial->setCanPoweroff(true);
    QTimer::singleShot(3000, this, "1goLoadFilament()");
}

// ADDRESS: FIRMWAREEXE 0x00190b18
// SYMBOL: _ZN16GuiderLevelPrint7saveCfgEv
void GuiderLevelPrint::saveCfg()
{
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, APIType_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, APIType_1, false, false);
    m_serial->setSaveConfig(false);
    sync();
    sig_saveCfg();
}

// ADDRESS: FIRMWAREEXE 0x00191788
// SYMBOL: _ZN16GuiderLevelPrint13preTestShaperEv
void GuiderLevelPrint::preTestShaper()
{
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    QTimer::singleShot(50, this, "1startTestShaper()");
}

// ADDRESS: FIRMWAREEXE 0x00191998
// SYMBOL: _ZN16GuiderLevelPrint18completeTestShaperEv
void GuiderLevelPrint::completeTestShaper()
{
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    QTimer::singleShot(500, this, "1startSavePrinter()");
}

// ADDRESS: FIRMWAREEXE 0x00191ba0
// SYMBOL: _ZN16GuiderLevelPrint13doStartShaperEv
void GuiderLevelPrint::doStartShaper()
{
    m_serial->cmdShaperCalibration();
    sig_shapeComplete();
}

// ================================================================
// License (0x00199418-0x00199418, 1 function)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x00199418
// SYMBOL: _ZN7License10initWidgetEv
void License::initWidget()
{
    QFont font = ui->plainTextEdit->font();
    font.setPointSize(15);
    ui->plainTextEdit->setFont(font);
    ui->plainTextEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_flag = true;
    m_file.setFileName(":/res/icon/info/licenses.txt");
    if (m_file.exists()) {
        m_file.open(QIODevice::ReadOnly | QIODevice::Text);
        QTimer::singleShot(1, this, "1showLicenses()");
    }
}

// ================================================================
// SetFanDialog (0x0019a3d8-0x0019a5e0, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x0019a3d8
// SYMBOL: _ZN12SetFanDialog21on_chamberDec_clickedEv
void SetFanDialog::on_chamberDec_clicked()
{
    m_chamberSpeed -= 0.1;
    ui->labelChamberFan->setText(QString().number((int)(m_chamberSpeed * 100.0f)) + "%");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberSpeed),
                           true, APIType_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x0019a5e0
// SYMBOL: _ZN12SetFanDialog21on_chamberInc_clickedEv
void SetFanDialog::on_chamberInc_clicked()
{
    m_chamberSpeed += 0.1;
    ui->labelChamberFan->setText(QString().number((int)(m_chamberSpeed * 100.0f)) + "%");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberSpeed),
                           true, APIType_0, false, false);
}

// ================================================================
// ChangeFilament (0x001a5d68-0x001a68f8, 3 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x001a5d68
// SYMBOL: _ZN14ChangeFilament10initWidgetEv
void ChangeFilament::initWidget()
{
    ui->showFilamentType->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#3993FA;font-weight:bold;border-radius:10px;");
    ui->showFilamentType->setEnabled(true);
    m_targetTemp = 220;
    m_extrudeAmount = 40;
    m_isIdle = false;
    m_retryCount = 0;
    m_elapsedSec = 0;
    m_filType = getConfigFile()->configFile()->getFilamentType();
    m_feedRate = 300;
    m_timer->stop();
    m_state = 0;
    showFilamentType(m_filType, false);
    ui->close->hide();
    ui->start->show();
    ui->again->hide();
    ui->description->setStyleSheet("color: #FFFFFF;font: 18px;");
    ui->description->setText(tr("Select the filament and load it according to the \ninstructions below.  Click [Start]"));
    m_serial->setNozzleHeat(0);
    ui->labelImage->setStyleSheet("background-image: url(:/res/icon/filament/changeFilamentPro.png);background-repeat: no-repeat;color:#FFFFFF");
}

// ADDRESS: FIRMWAREEXE 0x001a66ec
// SYMBOL: _ZN14ChangeFilament16on_start_clickedEv
void ChangeFilament::on_start_clicked()
{
    if (m_state == 0) {
        ui->showFilamentType->setEnabled(false);
        ui->close->show();
        ui->start->hide();
        ui->start->setText(tr("Start"));
        ui->again->hide();
        m_serial->setNozzleHeat(m_targetTemp);
        m_state = 1;
        ui->description->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->description->setText(tr("Heating, please wait..."));
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        MainWindow::instMainWindow->setOperationFilament(true);
        QTimer::singleShot(50, this, "1moveCenter()");
    } else if (m_state == 2) {
        m_state = 3;
        ui->close->hide();
        ui->start->hide();
        ui->description->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->description->setText(tr("Loading, please wait..."));
    } else if (m_state == 5) {
        closeWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x001a68f8
// SYMBOL: _ZN14ChangeFilament10moveCenterEv
void ChangeFilament::moveCenter()
{
    if (Print::instPrint != 0) {
        m_serial->sendGcodeCmd("G1 X108 Y108 F3000", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("M18", true, APIType_0, false, false);
    }
    if (Print::instPrint == 0) {
        MainWindow::instMainWindow->setPrinterStatus(true, false);
    }
}

// ================================================================
// GuiderWifi (0x00237754-0x00237754, 1 function; moc 0x00271890 at TU end)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x00237754
// SYMBOL: _ZN10GuiderWifi18openOneLabelDialogE7QString
void GuiderWifi::openOneLabelDialog(QString text)
{
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    QCoreApplication::processEvents();
    update();
}

// ================================================================
// CloudSliceQueueDialog (0x00263b9c-0x00263be0, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x00263b9c
// SYMBOL: _ZN21CloudSliceQueueDialog14setQueueNumberEi
void CloudSliceQueueDialog::setQueueNumber(int num)
{
    ui->label_0c->setText(QString::number(num));
}

// ADDRESS: FIRMWAREEXE 0x00263be0
// SYMBOL: _ZN21CloudSliceQueueDialog21on_btn_cancel_clickedEv
void CloudSliceQueueDialog::on_btn_cancel_clicked()
{
    SelectDialog *dlg = new SelectDialog(Icon_Type_1, tr("Cancel queue?"), tr("Yes"), tr("No"), 0);
    dlg->setModal(true);
    bool ret = (dlg->exec() == QDialog::Accepted);
    if (!m_closed && ret) {
        sig_cancelQueue();
        close();
    }
}

// ================================================================
// CloudSliceProgressDialog (0x002648a8-0x0026494c, 2 functions)
// ================================================================

// ADDRESS: FIRMWAREEXE 0x002648a8
// SYMBOL: _ZN24CloudSliceProgressDialog16setProgressValueEi
void CloudSliceProgressDialog::setProgressValue(int value)
{
    value = qBound(0, value, 100);
    ui->progressBar->setValue(value);
    ui->label_progress->setText(QString("%1%").arg(value));
}

// ADDRESS: FIRMWAREEXE 0x0026494c
// SYMBOL: _ZN24CloudSliceProgressDialog21on_btn_cancel_clickedEv
void CloudSliceProgressDialog::on_btn_cancel_clicked()
{
    SelectDialog *dlg = new SelectDialog(Icon_Type_1, tr("Cancel slicing?"), tr("Yes"), tr("No"), 0);
    dlg->setModal(true);
    bool ret = (dlg->exec() == QDialog::Accepted);
    if (!m_closed && ret) {
        sig_cancelSlice();
        close();
    }
}

// ================================================================
// moc block (0x0026b038-0x00271890, 5 bound functions; NetworkEth
// moc copy removed, bound in ff_batch9_moc14.cpp; original moc_*.cpp TUs per
// metadata/tu-coverage.txt: moc_networkEth.cpp @0x26aeb8,
// moc_networkStatic.cpp @0x26b038, moc_polarConfig.cpp @0x26c358,
// moc_scanner.cpp @0x26d128, moc_guiderLevelPrint.cpp @0x26d504,
// moc_guiderWifi.cpp @0x00271890). Bound anchors below stay in
// ascending VA order. App bodies for NetworkStatic/
// GuiderLevelPrint/GuiderWifi are above (single VAs 0x0011185c..
// 0x00112664 / 0x001901a8..0x00191ba0 / 0x00237754); PolarConfig/
// Scanner have no app bodies in this TU (moc-only here).
// ================================================================

// --- moc: NetworkEth (consolidated 2026-12-14): unanchored duplicate
// qt_static_metacall/qt_metacall copy removed; the single bound
// definition (0x26aea8 .part.1 + 0x26aeb8 EXACT/RELOC) stays in
// ff_batch9_moc14.cpp under default -O2, where its flags reproduce
// the stock bytes. This TU's -O2 -ffunction-sections + staged-Qt
// flags emit different IPA-clone bytes for 0x26aeb8 (verified via
// rebrew test --va STUB), so anchoring the copy here would steal
// the VA without matching. App bodies for NetworkEth stay above
// (0x10b5b4..0x10ba64); moc_networkEth.cpp is the original TU per
// metadata/tu-coverage.txt. ---

// --- moc: NetworkStatic qt_static_metacall (moc_networkStatic.cpp) ---

// ADDRESS: FIRMWAREEXE 0x0026b038
// SYMBOL: _ZN13NetworkStatic18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkStatic::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkStatic *_t = static_cast<NetworkStatic *>(_o);
        switch (_id) {
        case 0: _t->receiveData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->on_switchStatic_clicked(); break;
        case 2: _t->doOpenStaticSetting(); break;
        case 3: _t->doCloseStaticSetting(); break;
        default: ;
        }
    }
}

// ================================================================
// PolarConfig moc (0x0026c358, 1 function, moc; moc_polarConfig.cpp)
// ================================================================

// --- moc: PolarConfig qt_static_metacall ---

// ADDRESS: FIRMWAREEXE 0x0026c358
// SYMBOL: _ZN11PolarConfig18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PolarConfig::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PolarConfig *_t = static_cast<PolarConfig *>(_o);
        switch (_id) {
        case 0: _t->polarSwitch(); break;
        case 1: _t->on_save_clicked(); break;
        case 2: _t->disconnectedPolarCloud(); break;
        case 3: _t->connectedPolarCloud(); break;
        case 4: _t->receiveData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 5: _t->on_polarSelectShowBtn_clicked(); break;
        case 6: _t->slot_disconnectDialog(); break;
        default: ;
        }
    }
}

// ================================================================
// Scanner moc (0x0026d128, 1 function, moc; moc_scanner.cpp)
// ================================================================

// --- moc: Scanner qt_static_metacall ---

// ADDRESS: FIRMWAREEXE 0x0026d128
// SYMBOL: _ZN7Scanner18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Scanner::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Scanner *_t = static_cast<Scanner *>(_o);
        switch (_id) {
        case 0: {
            QString _t1 = (*reinterpret_cast< QString(*)>(_a[1]));
            void *_a2[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
            QMetaObject::activate(_t, &staticMetaObject, 0, _a2);
        } break;
        case 1: _t->on_clear_pressed(); break;
        case 2: _t->on_ok_pressed(); break;
        case 3: _t->showScanStr((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 4: _t->on_lineEdit_pressed(); break;
        default: ;
        }
    }
}

// ================================================================
// GuiderLevelPrint moc (0x0026d504, 1 function, moc; moc_guiderLevelPrint.cpp)
// ================================================================

// --- moc: GuiderLevelPrint qt_static_metacall ---

// ADDRESS: FIRMWAREEXE 0x0026d504
// SYMBOL: _ZN16GuiderLevelPrint18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderLevelPrint::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderLevelPrint *_t = static_cast<GuiderLevelPrint *>(_o);
        switch (_id) {
        case 0: {
            QString _t1 = (*reinterpret_cast< QString(*)>(_a[1]));
            void *_a2[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
            QMetaObject::activate(_t, &staticMetaObject, 0, _a2);
        } break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: QMetaObject::activate(_t, &staticMetaObject, 2, 0); break;
        case 3: QMetaObject::activate(_t, &staticMetaObject, 3, 0); break;
        case 4: QMetaObject::activate(_t, &staticMetaObject, 4, 0); break;
        case 5: _t->showBedMeshInfo((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 6: _t->doStartLeveling(); break;
        case 7: _t->goLoadFilament(); break;
        case 8: _t->homeFirst(); break;
        case 9: _t->doZCalibrationShowUI(); break;
        case 10: _t->preAutoCalibration(); break;
        case 11: _t->doAutoCalibration(); break;
        case 12: _t->slot_doAutoCalibrationMesh((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 13: _t->startSavePrinter(); break;
        case 14: _t->on_zAutoStop_clicked(); break;
        case 15: _t->on_zAutoAgain_clicked(); break;
        case 16: _t->preTestShaper(); break;
        case 17: _t->startTestShaper(); break;
        case 18: _t->completeTestShaper(); break;
        case 19: _t->doRecommendX(); break;
        case 20: _t->doRecommendY(); break;
        case 21: _t->on_back_clicked(); break;
        case 22: _t->on_drop_clicked(); break;
        case 23: _t->doRemainTime(); break;
        case 24: _t->doSaveCfg(); break;
        default: ;
        }
    }
}

// ================================================================
// GuiderWifi moc (0x00271890, 1 function, moc; moc_guiderWifi.cpp)
// ================================================================

// --- moc: GuiderWifi qt_static_metacall ---

// ADDRESS: FIRMWAREEXE 0x00271890
// SYMBOL: _ZN10GuiderWifi18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderWifi::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderWifi *_t = static_cast<GuiderWifi *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->closeMovieDialog(); break;
        case 2: _t->changeUIForWIFIConnected((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->changeUIForWIFIConnected(); break;
        case 4: _t->changeUIForWIFIConnectFailed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 5: _t->changeUIForWIFIConnecting(); break;
        case 6: _t->getInitWIFIList(); break;
        case 7: _t->itemClicked((*reinterpret_cast< QTableWidgetItem*(*)>(_a[1]))); break;
        case 8: _t->itemDoClicked((*reinterpret_cast< QTableWidgetItem*(*)>(_a[1]))); break;
        case 9: _t->itemDoubleClicked((*reinterpret_cast< QTableWidgetItem*(*)>(_a[1]))); break;
        case 10: _t->on_down_pressed(); break;
        case 11: _t->on_up_pressed(); break;
        case 12: _t->on_switchWifi_clicked(); break;
        case 13: _t->receiveData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 14: _t->closeKeyboard(); break;
        case 15: _t->handleReceiveData(); break;
        case 16: _t->timerOut(); break;
        case 17: _t->hideOneLableDialog(); break;
        case 18: _t->connectedEapWifi(); break;
        case 19: _t->enableSwitch(); break;
        case 20: _t->startSearchWifi(); break;
        case 21: _t->slot_connected(); break;
        case 22: _t->doInitWifi(); break;
        case 23: _t->on_drop_clicked(); break;
        default: ;
        }
    }
}

// ================================================================

