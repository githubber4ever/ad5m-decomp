#include <QtCore/QMetaObject>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QFrame>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPalette>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
// Whole-TU recombination of mainWindow.cpp (wave 91)
// Targets (ONLY these 2 carry UNPROMOTED tags):
//   1.  0x00056670 (1700 B) _ZN10MainWindow19updateStatusBarInfoEv
//   2.  0x00049d04 (2106 B) _ZN10MainWindow18checkRocoveryPrintEv
//
// Selected already-matched / prior MainWindow methods from tu_mainwindow_w82.cpp
// are included as // CONTEXT-ONLY (zero ADDRESS/UNPROMOTED tags) in original VA
// order so GCC 4.9.4's TU-level ipa-inline & .part.* cloning match stock.

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <cstdlib>
#include <functional>
#include <string>
#include <vector>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QMainWindow>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <QtCore/QMetaType>
#include <QtCore/QMutexLocker>
#include <QtCore/QTranslator>

enum APIType { API_TYPE_0 = 0 };
bool qStringComparisonHelper(const QString &text, const char *ascii);
void deleteLevelPrintData();

// Prime .rodata .LANCHOR0+0 so __func__/__FUNCTION__ pool via ldr [pc].
static const char *__attribute__((used)) s_tu_main_window_w67_anchor() { return __func__; }

extern "C" {
typedef void CURL;
typedef int CURLcode;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
void curl_global_cleanup(void);
}

enum Icon_Type {
    Icon_Warn = 1,
    ICON_1 = 1,
    ICON_WARN = 1
};

enum Machine_Status {
    Machine_Status_Idle = 0
};

enum Move_Mode {
    Move_Mode_Default = 0,
    MOVE_MODE_0 = 0
};

enum NetworkType {
    NetworkType_Default = 0,
    NET_NONE = 0,
    NET_WIFI = 1,
    NET_ETH = 2,
    NET_HOTSPOT = 3
};

enum ExtruderType {
    ExtruderType_Default = 0,
    EXT_0 = 0
};

enum Language_Type {
    Language_Default = 0,
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ARABIC = 7,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

namespace Print {
extern void *instPrint;
}

namespace ffsdk {

class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *mutex);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                T *p = new T();
                T *old = m_instance;
                m_instance = p;
                if (old) {
                    delete old;
                }
            }
        }
        return m_instance;
    }

    static T *m_instance;
    static Mutex m_mutex;
};

template <typename T> T *Singleton<T>::m_instance = 0;
template <typename T> Mutex Singleton<T>::m_mutex;

struct FileInfo {
    int type;
    int field_04;
    int field_08;
    std::string path;
    std::string name;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out, const std::string &path,
                         bool a, bool b, bool c, const std::string &d,
                         const std::vector<std::string> &suffix);
    static bool removeDir(const std::string &path, bool a);
    static bool exists(const std::string &path);
    static bool mkdir(const std::string &path);
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb);
};

class Zip {
public:
    static int uncompress(const std::string &zipPath, const std::string &dstDir,
                          const std::string &password);
};

} // namespace ffsdk

struct MFConfig {
    int id;
    QString s0;
    QString s1;
    MFConfig() : id(0) {}
};

extern void read3mfConfig(QString path, QMap<int, MFConfig> &out);

class Config {
public:
    std::string getPrinterName();
    std::string getPlatformAppUrl();
    void setPrinterLanguage(std::string lang);
    bool getWifiHotspotStatus();
    bool getWifiStationStatus();
    bool getEthernetStatus();
    bool getCheckAppFrist();
    std::string getPrinterLanguage();
    bool getLanModeStatus();
    bool getNetworkManualStatus();
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class GlobalDomainManager {
public:
    void requestRefreshNow();
    void start();
};

class SerialObject {
public:
    void goHome();
    float getNozzleRightRealTemp();
    float getBedRealTemp();
    float getNozzleRightTargetTemp();
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool, bool);
    void setRightNozzleTemp(int temp);
};

struct AppRegInfo;
class AppClient : public QObject {
public:
    bool m_isCnt;                       // +0x008
    uint8_t pad09[0x2fc - 0x009];
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    unsigned long m_tid;                // +0x300
    AppClient(const AppRegInfo &info, const std::string &url, int retryCount);
    void uploadFileList();
    void fastUpdateStatus();
    void startAppClient();
    void closeFromQrencode();
    void clearJobId();
    std::string getJobId();
    void reportJobUnzip(const std::string &jobId, const std::string &status);
};

class OrcaServer {
public:
    void setLanMode(bool enabled);
};

class CameraFacade : public QObject {
public:
    bool getCameraRunning();
    int openCamera();
    void setRtmpStreamStatus(bool status);
    CameraFacade();
    virtual ~CameraFacade();
    uint8_t pad[0xa0 - sizeof(QObject)];
    bool getCameraErrorStatus();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];

    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent);
    void setLabelText(Icon_Type type, QString text);
    static QString tr(const char *m) { return staticMetaObject.tr(m, 0); }
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];

    SelectDialog(Icon_Type type, QString text, QString yesText, QString noText, QWidget *parent);
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
    uint8_t pad[0x1c - sizeof(QDialog)];

    OneLableDialog(QString text, QWidget *parent);
    void setLabelText(QString text);
};

struct PrintContinueConfig {
    PrintContinueConfig();
    ~PrintContinueConfig();
    QString status;          // +0x00
    QString file;            // +0x04
    QString s1;              // +0x08
    QString s2;              // +0x0c
    int i0;                  // +0x10
    float zOffset;           // +0x14
    float i2;                // +0x18
    int speedPrinting;       // +0x1c
    int i3;                  // +0x20
    int nozzleRightTemp;     // +0x24
    int i5;                  // +0x28
    int i6;                  // +0x2c
    int i7;                  // +0x30
    QString sE8;             // +0x34
    QString coolLeftFan;     // +0x38
    QString coolRightFan;    // +0x3c
    QString chamberFan;      // +0x40
    QString clearFan;        // +0x44
    QString zAdjustPrinting; // +0x48
    int i8;                  // +0x4c
    QString s3;              // +0x50
    QString s4;              // +0x54
    QString s5;              // +0x58
    QString s6;              // +0x5c
    int i9;                  // +0x60
    int i10;                 // +0x64
    QString excludeObjects;  // +0x68
};

class CPowerSavingModeFile {
public:
    int getPowerSavingMode(PrintContinueConfig &cfg);
    int setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

class CloudDownLoadProgress : public QDialog {
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    uint8_t pad[0x24 - sizeof(QDialog)];
    CloudDownLoadProgress(QString title, QString msg, QWidget *parent = 0);
    void setMax(int max);
};

enum MainWindowBarType {
    Bar_Usb = 0,
    Bar_Wifi = 1,
    Bar_Eth = 2,
    Bar_Hotspot = 3,
    Bar_FlashCloud = 4,
    Bar_PrinterOS = 5,
    Bar_PolarCloud = 6,
    Bar_Camera = 7
};

struct MainWindowBar {
    int type;
    MainWindowBar(int t = 0) : type(t) {}
    bool operator==(const MainWindowBar &other) const { return type == other.type; }
};
// extern template class QList<MainWindowBar>;

extern QString ICON_PATH;
extern QString getEtcMacAddress();

struct PrinterInfo {
    std::string field_00;   // +0x00
    std::string field_04;   // +0x04
    std::string pid;        // +0x08
    std::string sub_pid;    // +0x0c
    std::string sn;         // +0x10
    std::string mac;        // +0x14
    std::string name;       // +0x18
    std::string size;       // +0x1c
    int field_20;           // +0x20
    int field_24;           // +0x24
    std::string fw_ver;     // +0x28
    std::string field_2c;   // +0x2c
    int field_30;           // +0x30
};

class CameraRun {
public:
    uint8_t data[0x8];
    bool m_isCameraOpen;    // +0x08 (MainWindow +0x208)
    ~CameraRun();
};

class LcdDisplay {
public:
    uint8_t data[0x3];
    ~LcdDisplay();
};

class MainWidget {
public:
    uint8_t pad[4];
};

class PrinterStatusManager {
public:
    uint8_t pad[4];
};

class Ui_MainWindow {
public:
    QWidget *centralWidget; // +0x0
    QWidget *guiderWidget; // +0x4
    QToolButton *Next; // +0x8
    QWidget *languageWidget; // +0xc
    QToolButton *btnChinese; // +0x10
    QToolButton *btnEnglish; // +0x14
    QToolButton *btnJapanese; // +0x18
    QToolButton *btnGerman; // +0x1c
    QToolButton *btnFrence; // +0x20
    QToolButton *btnSpanish; // +0x24
    QToolButton *btnKorean; // +0x28
    QToolButton *btnItaliano; // +0x2c
    QToolButton *btnPortuguese; // +0x30
    QToolButton *btnTurkish; // +0x34
    QToolButton *btnRussian; // +0x38
    QToolButton *btnChineseTra; // +0x3c
    QToolButton *btnPolish; // +0x40
    QPushButton *drop; // +0x44
    QLabel *selectLan; // +0x48
    QWidget *mainWidget; // +0x4c
    QWidget *gridLayoutWidget; // +0x50
    QGridLayout *gridLayout; // +0x54
    QWidget *widgetbar; // +0x58
    QLabel *printerName; // +0x5c
    QToolButton *top_wifi; // +0x60
    QToolButton *top_bed; // +0x64
    QToolButton *top_R; // +0x68
    QToolButton *top_usb; // +0x6c
    QToolButton *top_cloud; // +0x70
    QToolButton *top_camera; // +0x74
    QToolButton *paValue; // +0x78
    QPushButton *pushButton; // +0x7c
    QPushButton *memInfo; // +0x80
    QWidget *widgetBtn; // +0x84
    QToolButton *home; // +0x88
    QToolButton *settings; // +0x8c
    QToolButton *filament; // +0x90
    QToolButton *calibration; // +0x94
    QToolButton *build; // +0x98
    QToolButton *info; // +0x9c

    void setupUi(QMainWindow *MainWindow);
    void retranslateUi(QMainWindow *MainWindow);
};
class RTMPControl;
class HotPlug;
class ServerListener;
class FlashClient : public QObject {
public:
    FlashClient(const PrinterInfo &info, const std::string &url);
    uint8_t pad[0x114 - sizeof(QObject)];
};

struct current_version {
    std::string s_0;
    std::string s_1;
    std::string s_2;
    std::string s_3;
    std::string s_4;
};

namespace ffupserver { struct PackageUpdateInfo; }
class UpdateManager : public QObject {
    char reserved[0xe4 - sizeof(QObject)];
public:
    UpdateManager();
    void getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
    QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isZh);
    void checkUpdate(current_version &ver);
    void startCheckUpdatePthread();
};

class NetworkWifi {
public:
    static NetworkWifi *instNetworkWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
    void changeUIForWIFIConnected(QString ssid);
};

class GuiderWifi {
public:
    static GuiderWifi *instGuiderWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
    void changeUIForWIFIConnected(QString ssid);
};

namespace WIFINAMESPACE {
class Wifi : public QObject {
    char reserved[0x48 - sizeof(QObject)];
public:
    Wifi(const std::string &, const std::string &, QObject *);
    void wifiApStart();
    void wifiStaStart();
    void wifiAutoConnect();
    QString getCurConnect();
    void startWifiNoNetMonitor();
    void writeCountryToConfig(const std::string &country);
    void setCountry(const std::string &country);
    void checkAndSetWifiCountry();
};
}

extern void getNetworkIp(std::string iface, std::string &ip);
extern bool setNetworkStaticIp(QString iface);

class MainWindow;

struct CameraOpArg {
    MainWindow *mw;
    bool open;
};

void *cameraOpThread(void *arg);


enum dev_action_t { DEV_ADD, DEV_REMOVE };
enum Filament_Type { Filament_Type_0 };

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
};

namespace ffupserver {
struct PackageInfo {
    int pad0[10];
    int forceUpdate;
};
struct PackageUpdateInfo {
    int code;
    std::vector<PackageInfo> pkgs;
};
}



class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class UpdateFirmwareDialog : public QDialog {
public:
    static UpdateFirmwareDialog *instUpdateFirmwareDialog;
    UpdateFirmwareDialog(QString, QString, QString, QString, QWidget *parent = 0);
    void setDescription(QString desc);
    void setForeUpgrade(bool force);
};

class UpdateMainDialog : public QDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
    UpdateMainDialog(bool b1, bool b2, QWidget *parent = 0);
};

class MachineInfo {
public:
    static QTranslator *translator;
};

class RTMPControl : public QObject {
    uint8_t pad[1144 - sizeof(QObject)];
public:
    RTMPControl();
    virtual ~RTMPControl();
    void setStreamUrl(QString url);
    int connectRtmp();
    void X264Init();
};

QString getEtcMacAddress();
bool ethInsertStatus();

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static MainWindow *instMainWindow;

    virtual ~MainWindow();

    SerialObject *m_serial;                // +0x14
    QString m_videoFile;                   // +0x18
    uint8_t pad_1c[0x04];
    QString m_uncompressFile;              // +0x20
    bool m_uncompressA;                    // +0x24
    bool m_uncompressB;                    // +0x25
    bool m_uncompressC;                    // +0x26
    uint8_t pad_27[0x01];
    Machine_Status m_machineStatus;        // +0x28
    ffsdk::Mutex m_fileNameMutex;          // +0x2c
    ffsdk::Mutex m_mtx_44;                 // +0x44
    QString m_printFileName;               // +0x5c
    ffsdk::Mutex m_statusMutex;            // +0x60
    ffsdk::Mutex m_calMutex;               // +0x78
    Move_Mode m_moveMode;                  // +0x90
    ffsdk::Mutex m_moveMutex;              // +0x94
    pthread_mutex_t m_pmtx_ac;             // +0xac
    QString m_errorCodeStr;                // +0xc4
    QMutex m_errorCodeMutex;               // +0xc8
    ffsdk::Mutex m_streamMutex;            // +0xcc
    ffsdk::Mutex m_orcaMutex;              // +0xe4
    uint8_t pad_fc[0x100 - 0xfc];
    PrinterInfo m_printerInfo;             // +0x100..+0x134
    int m_cloudProgressCount;              // +0x134
    bool m_cloudProgressVisible;           // +0x138
    uint8_t pad0e4[0x03];
    QTimer *m_cloudProgressTimer;          // +0x13c
    bool m_wanBindFlag;                    // +0x140
    uint8_t pad0f[0x03];
    AppClient *m_appClient;                // +0x144
    OrcaServer *m_orcaServer;              // +0x148
    bool m_orcaDownloading;                // +0x14c
    bool m_cameraOpenDelay;                // +0x14d
    uint8_t pad0g1[0x02];
    QTimer *m_videoTimer;                  // +0x150
    int m_videoTimeCount;                  // +0x154
    bool m_videoOpen;                      // +0x158
    uint8_t pad0h[0x03];
    QString m_pushUrl;                     // +0x15c
    QString m_streamAddr;                  // +0x160
    QString m_hlsStreamAddr;               // +0x164
    QMutex m_ailiMutex;                    // +0x168
    RTMPControl *m_rtmpControl;            // +0x16c
    QMutex m_rtmpMutex;                    // +0x170
    pthread_mutex_t m_camMutex;            // +0x174
    bool m_camBusy;                        // +0x18c
    uint8_t pad1b[3];
    int m_field190;
    bool m_field194;
    uint8_t pad1b2[3];
    Ui_MainWindow *ui;                     // +0x198
    MainWidget m_mainWidget;               // +0x19c
    bool m_isError;                        // +0x1a0
    uint8_t pad3[0x03];
    int m_errorCode;                       // +0x1a4
    bool m_printStatus;                    // +0x1a8
    bool m_b_1a9;                          // +0x1a9
    bool m_cameraExist;                    // +0x1aa
    uint8_t pad4b[0x01];
    HotPlug *m_hotPlug;                    // +0x1ac
    WIFINAMESPACE::Wifi *m_wifi;           // +0x1b0
    NetworkType m_networkType;             // +0x1b4
    int m_printBuildTime;                  // +0x1b8
    int m_printTimeUsed;                   // +0x1bc
    bool m_field1c0;
    uint8_t pad5_1c1[3];
    int m_field1c4;
    bool m_field1c8;
    uint8_t pad5_1c9[3];
    int m_readyKlipperFlag;                // +0x1cc
    bool m_fanRunInit;                     // +0x1d0
    bool m_isRecoveryPrint;                // +0x1d1
    bool m_opFilament;                     // +0x1d2
    uint8_t pad5a[0x01];
    PrinterStatusManager m_printerStatusManager; // +0x1d4
    QString m_networkIp;                   // +0x1d8
    QTimer *m_timer;                       // +0x1dc
    int m_wifiFailCount;                   // +0x1e0
    bool m_wifi_disconnect;                // +0x1e4
    uint8_t pad5c[0x03];
    QString m_wifiSsid;                    // +0x1e8
    QString m_str_1ec;                     // +0x1ec
    QString m_str_1f0;                     // +0x1f0
    pthread_t m_ntpThread;                 // +0x1f4
    bool m_ntpSyncStarted;                 // +0x1f8
    uint8_t pad5d2[0x01];
    bool m_wifiNoNetStatus;                // +0x1fa
    uint8_t pad5d3[0x01];
    QMutex m_wifiNoNetMutex;               // +0x1fc
    CameraRun m_cameraRun;                 // +0x200
    LcdDisplay m_lcdDisplay;               // +0x209
    pthread_mutex_t m_netMutex;            // +0x20c
    pthread_mutex_t m_ipMutex;             // +0x224
    pthread_mutex_t m_psMutex;             // +0x23c
    pthread_mutex_t m_extMutex;            // +0x254
    pthread_mutex_t m_pageMutex;           // +0x26c
    ExtruderType m_extruderType;           // +0x284
    pthread_mutex_t m_homeMutex;           // +0x288
    pthread_mutex_t m_ledMutex;            // +0x2a0
    bool m_openLed;                        // +0x2b8
    uint8_t pad_2b9[0x2bc - 0x2b9];
    QList<MainWindowBar> m_bars;           // +0x2bc
    QAbstractButton *m_barLabels[4];       // +0x2c0..+0x2d0
    ServerListener *m_serverListener;      // +0x2d0
    uint8_t pad_2d4[0x2e0 - 0x2d4];
    FlashClient *m_flashClient;            // +0x2e0
    UpdateManager *m_updateManager;        // +0x2e4
    Language_Type m_language;              // +0x2e8

    // Helper declarations used by targets and context methods
    void sigCameraOpFinished(bool isOpen, bool ok);
    void closeVideoStream();
    bool getNetworkConnectStatus();
    void emitEndUncompress(QString, bool, bool, bool);
    void checkEthHotPlug();
    void memInfo();
    void dropCaches();
    bool getWifiNoNetStatus();

    // Context-only matched methods
    void mainUploadFileList();
    void goHome();
    void stopRealPthread();
    void resetIsError();
    int setPrintTimeUsed(int sec);
    void setPrintBuildTime(int sec);
    int getMainMachineStatus();
    void setMoveMode(Move_Mode mode);
    Move_Mode getMoveMode();
    void mainStartAppClient();
    void mainAppCloseFromQrencode();
    bool isCameraOpBusy();
    void cameraOpenDelay();
    void hideDynamicWaitingDialog();
    void mainClearAppJobId();
    NetworkType getNetworkType();
    void setNetworkType(NetworkType t);
    void setExtruderType(ExtruderType t);
    static QString tr(const char *message) { return staticMetaObject.tr(message, 0); }
    void setOperationFilament(bool v);
    void guiderInitLanguage();
    void recoveryPrintHeating();
    void showPrintWidget(QString file, bool level, bool recovery, int fileType);
    bool getOpenLed();

    // Context-only methods (from wave 67 / wave 82)
    void checkAppTip();
    void checkWifiDisconnect();
    QString mcuVersion();
    void doNotifyWanBind();
    std::string getUrlTimezone();
    bool setSystemTimezone(const std::string &tz);
    void doVideoTimeOut();
    int openCamera();
    void showDynamicWaitingDialog(QString text);
    void appProgressShow(QString title, QString msg, bool showTimer);
    void mainEndUncompress(QString path, bool a, bool b, bool c);
    QString getMainNetworkIp();
    void setMainNetworkIp(std::string ip);
    void connectNetworkDo();
    QString getLatestVersionNumber(QString &dir);
    void checkFirmwareVersion();
    void connectWifiSuccess();

    // 2 Wave 91 targets (+ startFlashCloud context-only)
    void checkRocoveryPrint();
    void startFlashCloud();
    void setMainMachineStatus(Machine_Status status);
    void mainStartUncompress();
    void updateStatusBarInfo();
    void findTheLatestFirmware();
    void startApp();
    void startAiliLive();
    int doFacadeOpenStreamer();
    void emitFacadeOpenFinish(bool ok);
    void initMainWindow();
    void chooseLanguage(Language_Type language);
    void guiderTranlate();
};

MainWindow *MainWindow::instMainWindow = 0;
QString ICON_PATH;

// CONTEXT-ONLY (0x00044910)
void MainWindow::mainUploadFileList() {
    if (m_appClient) {
        m_appClient->uploadFileList();
    }
}

// CTX-UNPROMOTED: FIRMWAREEXE 0x00044b60
// CTX-UNPROMOTED_SYMBOL: _ZN10MainWindow11checkAppTipEv
void MainWindow::checkAppTip() {
    if (!getConfigFile()->configFile()->getCheckAppFrist()) {
        return;
    }
    QString tip = MainWindow::staticMetaObject.tr(
        "Please upgrade the slicer software to version V1.7.3 or later.", 0);
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Warn, tip);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            Icon_Warn,
            tip,
            ConfirmDialog::staticMetaObject.tr("Ok", 0),
            0);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
}

// CONTEXT-ONLY (0x00044c74)
void MainWindow::goHome() {
    if (m_serial) {
        m_serial->goHome();
    }
}

// CONTEXT-ONLY (0x00044c98)
void MainWindow::stopRealPthread() {
    if (m_timer) {
        m_timer->stop();
    }
}

// CONTEXT-ONLY (0x00044e94)
void MainWindow::resetIsError() {
    m_isError = false;
    m_errorCode = 0;
}

// CONTEXT-ONLY (0x00044ea0)
int MainWindow::setPrintTimeUsed(int sec) {
    m_printTimeUsed = sec;
    return sec;
}

// CONTEXT-ONLY (0x00044ea8)
void MainWindow::setPrintBuildTime(int sec) {
    m_printBuildTime = sec;
}

// CONTEXT-ONLY (0x00045168)
int MainWindow::getMainMachineStatus() {
    m_statusMutex.lock();
    int st = (int)m_machineStatus;
    m_statusMutex.unlock();
    return st;
}

// CONTEXT-ONLY (0x00045184)
void MainWindow::setMoveMode(Move_Mode mode) {
    m_moveMutex.lock();
    m_moveMode = mode;
    m_moveMutex.unlock();
}

// CONTEXT-ONLY (0x000451a4)
Move_Mode MainWindow::getMoveMode() {
    m_moveMutex.lock();
    Move_Mode mode = m_moveMode;
    m_moveMutex.unlock();
    return mode;
}

// CONTEXT-ONLY (0x0004561c)
void MainWindow::mainStartAppClient() {
    if (m_appClient) {
        m_appClient->startAppClient();
    }
}

// CONTEXT-ONLY (0x00045628)
void MainWindow::mainAppCloseFromQrencode() {
    if (m_appClient) {
        m_appClient->closeFromQrencode();
    }
}

// CONTEXT-ONLY (0x000457b0)
bool MainWindow::isCameraOpBusy() {
    pthread_mutex_lock(&m_camMutex);
    bool busy = m_camBusy;
    pthread_mutex_unlock(&m_camMutex);
    return busy;
}

// CONTEXT-ONLY (0x000457cc)
void MainWindow::cameraOpenDelay() {
    m_cameraOpenDelay = false;
}

// CONTEXT-ONLY (0x000458ac)
void MainWindow::hideDynamicWaitingDialog() {
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
    }
}

// CONTEXT-ONLY (0x00046138)
void MainWindow::mainClearAppJobId() {
    if (m_appClient) {
        m_appClient->clearJobId();
    }
}

// CONTEXT-ONLY (0x00046190)
bool MainWindow::getOpenLed() {
    pthread_mutex_lock(&m_ledMutex);
    bool open = m_openLed;
    pthread_mutex_unlock(&m_ledMutex);
    return open;
}

// CONTEXT-ONLY (0x000461ac)
void MainWindow::setNetworkType(NetworkType t) {
    pthread_mutex_lock(&m_netMutex);
    m_networkType = t;
    pthread_mutex_unlock(&m_netMutex);
}

// CONTEXT-ONLY (0x000461cc)
NetworkType MainWindow::getNetworkType() {
    pthread_mutex_lock(&m_netMutex);
    NetworkType t = m_networkType;
    pthread_mutex_unlock(&m_netMutex);
    return t;
}

// CONTEXT-ONLY (0x000464d4)
void MainWindow::setExtruderType(ExtruderType t) {
    pthread_mutex_lock(&m_extMutex);
    m_extruderType = t;
    pthread_mutex_unlock(&m_extMutex);
}

// CONTEXT-ONLY (0x000465a8)
void MainWindow::setOperationFilament(bool v) {
    m_opFilament = v;
}

// COPY-DRAFT (0x00046658)
void MainWindow::guiderInitLanguage()
{
    const QString language = static_cast<const QString &>(
        QString().fromStdString(getConfigFile()->configFile()->getPrinterLanguage()));
    if (language == "chinese-cn") {
        ui->btnChinese->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "english") {
        ui->btnEnglish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "german") {
        ui->btnGerman->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "spanish") {
        ui->btnSpanish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "french") {
        ui->btnFrence->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "japanese")) {
        ui->btnJapanese->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "korean") {
        ui->btnKorean->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "italiano")) {
        ui->btnItaliano->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "portuguese")) {
        ui->btnPortuguese->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "turkish")) {
        ui->btnTurkish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "russian")) {
        ui->btnRussian->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "chinese-tra")) {
        ui->btnChineseTra->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "polish")) {
        ui->btnPolish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    }
}


// CONTEXT-ONLY (0x00048ee8)
MainWindow::~MainWindow() {
    curl_global_cleanup();
    pthread_mutex_destroy(&m_netMutex);
    pthread_mutex_destroy(&m_ipMutex);
    pthread_mutex_destroy(&m_psMutex);
    pthread_mutex_destroy(&m_extMutex);
    pthread_mutex_destroy(&m_homeMutex);
    pthread_mutex_destroy(&m_ledMutex);
    pthread_mutex_destroy(&m_pmtx_ac);
    pthread_mutex_destroy(&m_camMutex);
    pthread_mutex_destroy(&m_pageMutex);
    delete reinterpret_cast<char *>(ui);
}

// CONTEXT-ONLY (0x00049d04)
void MainWindow::checkRocoveryPrint() {
    qDebug() << "../source/mainWindow.cpp" << __func__;

    float nozzleTemp = m_serial->getNozzleRightRealTemp();
    float bedTemp = m_serial->getBedRealTemp();

    if ((int)nozzleTemp < -10) {
        QString msg = "E0015: " + MainWindow::staticMetaObject.tr("Extruder temperature error !", 0);
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Warn, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Warn, QString(msg), ConfirmDialog::staticMetaObject.tr("Ok", 0), nullptr);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }

    if ((int)bedTemp < -10) {
        QString msg = "E0016: " + MainWindow::staticMetaObject.tr("Platform temperature error !", 0);
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Warn, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Warn, QString(msg), ConfirmDialog::staticMetaObject.tr("Ok", 0), nullptr);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }

    PrintContinueConfig cfg;
    PowerSavingModeFile().getPowerSavingMode(cfg);
    int targetNozzleTemp = cfg.nozzleRightTemp;

    if (cfg.status == "ON") {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Warn,
            MainWindow::staticMetaObject.tr("Do you want to recovery print ?", 0),
            SelectDialog::staticMetaObject.tr("Yes", 0),
            SelectDialog::staticMetaObject.tr("No", 0),
            0);
        if (SelectDialog::instSelectDialog->exec() == QDialog::Accepted) {
            m_isRecoveryPrint = true;
        } else {
            cfg.status = "OFF";
            PowerSavingModeFile().setPowerSavingMode(cfg);
            m_isRecoveryPrint = false;
        }
        QString msg = MainWindow::staticMetaObject.tr("Please wait the temperature.", 0);
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->setLabelText(msg);
        } else {
            OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
        }
        OneLableDialog::instOneLableDialog->setVisible(true);
        m_serial->setRightNozzleTemp(targetNozzleTemp - 20);
        QTimer::singleShot(100, this, SLOT(recoveryPrintHeating()));
    }
}

// COPY-ADDRESS: FIRMWAREEXE 0x0004ba48
// CTX-SYMBOL: _ZN10MainWindow19checkWifiDisconnectEv
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
             << "m_wifi_disconnect: " << m_wifi_disconnect;
}

// CONTEXT-ONLY (matched in wave 90)
void MainWindow::startFlashCloud() {
    qCritical() << "../source/mainWindow.cpp" << __func__;

    std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
    std::string useSn;
    if (sn == "123456") {
        useSn = "abcdefg";
    } else {
        useSn = sn;
    }

    m_printerInfo.field_30 = 0;
    m_printerInfo.field_00 = "";
    m_printerInfo.field_04 = "";
    m_printerInfo.pid = "2B71";
    m_printerInfo.sub_pid = "0024";
    m_printerInfo.sn = useSn;
    m_printerInfo.mac = getEtcMacAddress().toStdString();
    m_printerInfo.name = "Adventurer 5M Pro";
    m_printerInfo.size = "220X220X220";
    m_printerInfo.field_20 = 1;
    m_printerInfo.field_24 = 1;
    m_printerInfo.fw_ver = QString("5.2.0 20261110").section(" ", 0, 0).toStdString();
    m_printerInfo.field_2c = "";

    std::string url = "https://cloud.sz3dp.com";
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud url: " << QString().fromStdString(url);
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud MAC:" << QString().fromStdString(m_printerInfo.mac);
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud SN:" << QString().fromStdString(m_printerInfo.sn);
    qCritical() << "../source/mainWindow.cpp" << __func__
                << "flashCloud PID:" << QString().fromStdString(m_printerInfo.sub_pid);

    m_flashClient = new FlashClient(m_printerInfo, url);
    connect(m_flashClient, SIGNAL(sig_cloudregister_success()),
            this, SLOT(cloudConnectedSuccessful()));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
            this, SLOT(cloudProgressShow(QString,QString,bool)));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadProgressClose()),
            this, SLOT(cloudProgressClose()));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)),
            this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
    connect(m_flashClient, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
            this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
    connect(m_flashClient, SIGNAL(sig_getShotFromFlash()),
            this, SLOT(slot_getShotPictureFromFlash()));
}

extern template void std::vector<std::string>::emplace_back<std::string>(std::string &&);

// CONTEXT-ONLY (0x0004c7f8)
QString MainWindow::mcuVersion() {
    qCritical() << "../source/mainWindow.cpp" << __func__;

    std::vector<ffsdk::FileInfo> files;
    std::vector<std::string> suffix;
    suffix.emplace_back(std::string(".xz"));

    QString ver("0.0.0");
    QString fileName;

    if (ffsdk::FileManager::entryList(files, "/opt/PROGRAM/control",
                                      false, false, false, "",
                                      std::vector<std::string>()) == 0) {
        for (size_t i = 0; i < files.size(); ++i) {
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(files[i].path));
            qDebug() << __func__ << "fileName:" << fileName;
            if (files[i].type == 2) {
                ver = fileName;
            }
        }
    } else {
        ver = "0.0.0";
    }

    qCritical() << "../source/mainWindow.cpp" << __func__ << "end";
    return ver;
}

// CTX-UNPROMOTED: FIRMWAREEXE 0x0004de84
// CTX-UNPROMOTED_SYMBOL: _ZN10MainWindow15doNotifyWanBindEv
void MainWindow::doNotifyWanBind() {
    qDebug() << __func__ << 1740;
    m_wanBindFlag = false;
    if (!getConfigFile()->configFile()->getLanModeStatus()) {
        m_wanBindFlag = true;
        if (m_orcaServer) {
            m_orcaServer->setLanMode(false);
        }
        if (m_appClient && m_appClient->m_domainMgr) {
            m_appClient->m_domainMgr->requestRefreshNow();
        }
        unsigned long tid = m_appClient->m_tid;
        bool isCnt = m_appClient->m_isCnt;
        qDebug() << __func__ << 1755 << "get tid: " << tid << " isCnt: " << isCnt;
        if (tid == 0 && !isCnt) {
            QTimer::singleShot(2000, this, SLOT(delayNotifyWanBind()));
        }
    }
}

static size_t timezoneWriteCb(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    if (!userp) {
        return 0;
    }
    static_cast<std::string *>(userp)->append(static_cast<char *>(contents), realsize);
    return realsize;
}

// CONTEXT-ONLY (0x0004e6f0)
std::string MainWindow::getUrlTimezone() {
    CURL *curl = curl_easy_init();
    if (!curl) {
#line 1947
        qDebug() << __FUNCTION__ << __LINE__ << "curl_easy_init failed";
        return "";
    }

    std::string response;
    curl_easy_setopt(curl, 10002, "https://ipinfo.io/timezone");
    curl_easy_setopt(curl, 13, 5L);
    curl_easy_setopt(curl, 78, 3L);
    curl_easy_setopt(curl, 64, 0L);
    curl_easy_setopt(curl, 81, 0L);
    curl_easy_setopt(curl, 20011, timezoneWriteCb);
    curl_easy_setopt(curl, 10001, &response);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != 0) {
#line 1963
        qDebug() << __FUNCTION__ << __LINE__ << "request ipinfo failed, res:" << (int)res;
        return "";
    }

    while (!response.empty() &&
           (response.back() == '\n' || response.back() == '\r' || response.back() == ' ')) {
        response.pop_back();
    }

    if (response.empty()) {
        return "";
    }

    for (size_t i = 0; i < response.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(response[i]);
        bool valid = (c >= 'A' && c <= 'Z') ||
                     (c >= 'a' && c <= 'z') ||
                     (c >= '0' && c <= '9') ||
                     c == '/' || c == '_' || c == '-';
        if (!valid) {
#line 1980
            qDebug() << __FUNCTION__ << __LINE__ << "invalid timezone:" << QString::fromStdString(response);
            return "";
        }
    }

#line 1985
    qDebug() << __FUNCTION__ << __LINE__ << "detected timezone:" << QString::fromStdString(response);
    return response;
}

// CONTEXT-ONLY (0x0004ea40)
bool MainWindow::setSystemTimezone(const std::string &tz) {
    if (tz.empty()) {
        return false;
    }

    std::string zonePath = "/usr/share/zoneinfo/" + tz;
    if (!QFile::exists(QString::fromStdString(zonePath))) {
#line 2003
        qCritical() << __func__ << __LINE__ << "zoneinfo not exist:" << QString::fromStdString(zonePath);
        return false;
    }

    std::string cmd = "ln -sf " + zonePath + " /etc/localtime";
    int ret = system(cmd.c_str());
    if (ret != 0) {
#line 2011
        qCritical() << __func__ << __LINE__ << "set timezone failed, ret:" << ret;
        return false;
    }

    setenv("TZ", tz.c_str(), 1);
    tzset();
#line 2019
    qCritical() << __func__ << __LINE__ << "timezone set success:" << QString::fromStdString(tz);
    return true;
}

// CTX-UNPROMOTED: FIRMWAREEXE 0x00051a1c
// CTX-UNPROMOTED_SYMBOL: _ZN10MainWindow14doVideoTimeOutEv
void MainWindow::doVideoTimeOut() {
    bool error = ffsdk::Singleton<CameraFacade>::instance()->getCameraErrorStatus();
    qDebug() << "../source/mainWindow.cpp" << __func__
             << "m_videoOpen: " << m_videoOpen
             << " timeCount: " << m_videoTimeCount
             << " error: " << error;
    m_videoTimeCount++;
    if (m_videoOpen) {
        if (!error) {
            if (m_videoTimeCount >= 270) {
                qDebug() << "../source/mainWindow.cpp" << __func__
                         << "time out will closeVideoStream";
                closeVideoStream();
            }
        } else {
            qDebug() << "../source/mainWindow.cpp" << __func__
                     << "camera error will closeVideoStream";
            closeVideoStream();
        }
    } else {
        m_videoTimer->stop();
        m_videoTimeCount = 0;
    }
}

// CONTEXT-ONLY (0x00051c28)
int MainWindow::openCamera() {
    pthread_mutex_lock(&m_camMutex);
    bool busy = m_camBusy;
    pthread_mutex_unlock(&m_camMutex);
    if (busy) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                 << "camera op busy, ignore";
        sigCameraOpFinished(true, false);
        return -1;
    }

    pthread_mutex_lock(&m_camMutex);
    m_camBusy = true;
    pthread_mutex_unlock(&m_camMutex);

    CameraOpArg *arg = new CameraOpArg;
    arg->mw = this;
    arg->open = true;

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);

    pthread_t tid = 0;
    if (pthread_create(&tid, &attr, cameraOpThread, arg) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                    << "create pthread error";
        delete arg;
        pthread_mutex_lock(&m_camMutex);
        m_camBusy = false;
        pthread_mutex_unlock(&m_camMutex);
        return -1;
    }

    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    return 0;
}

// CONTEXT-ONLY (0x00052710)
void MainWindow::showDynamicWaitingDialog(QString text) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
}

// CONTEXT-ONLY (0x0005286c)
void MainWindow::checkFirmwareVersion() {
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (getMainNetworkIp().isEmpty()) {
        return;
    }

    current_version cur;
    QString kernelPath = QString("/opt/PROGRAM/") + QString("kernel/");
    QString controlPath = QString("/opt/PROGRAM/") + QString("control/");
    QString libraryPath = QString("/opt/PROGRAM/") + QString("library/");

    QString kernelVer = getLatestVersionNumber(kernelPath);
    QString controlVer = getLatestVersionNumber(controlPath);
    QString libraryVer = getLatestVersionNumber(libraryPath);

    cur.s_0 = getConfigFile()->configFile()->getPrinterSerialNumber();
    cur.s_1 = kernelVer.toStdString();
    cur.s_2 = controlVer.toStdString();
    cur.s_3 = libraryVer.toStdString();
    cur.s_4 = QString("5.2.0 20261110").section(' ', 0, 0).trimmed().toStdString();

    m_updateManager->checkUpdate(cur);
    m_updateManager->startCheckUpdatePthread();
}

// CONTEXT-ONLY (0x00053284)
void MainWindow::connectWifiSuccess() {
    qDebug() << __func__ << "ip_cound : " << m_wifiFailCount;
    std::string ipAddress;
    m_wifiFailCount++;
    if (m_wifiFailCount > 49) {
        m_networkIp = "";
        pthread_mutex_lock(&m_netMutex);
        m_networkType = NetworkType_Default;
        pthread_mutex_unlock(&m_netMutex);
        if (NetworkWifi::instNetworkWifi) {
            NetworkWifi::instNetworkWifi->changeUIForWIFIConnectFailed(m_wifiSsid);
        }
        if (GuiderWifi::instGuiderWifi) {
            GuiderWifi::instGuiderWifi->changeUIForWIFIConnectFailed(m_wifiSsid);
        }
    } else {
        getNetworkIp("wlan0", ipAddress);
        qDebug() << __func__ << "ipAddress : " << QString().fromStdString(ipAddress);
        if (ipAddress.empty()) {
            QTimer::singleShot(1000, this, SLOT(connectWifiSuccess()));
        } else {
            m_wifiFailCount = 0;
            m_wifi_disconnect = false;
            pthread_mutex_lock(&m_netMutex);
            m_networkType = static_cast<NetworkType>(1);
            pthread_mutex_unlock(&m_netMutex);
            if (getConfigFile()->configFile()->getNetworkManualStatus()) {
                if (setNetworkStaticIp("wlan0")) {
                    getNetworkIp("wlan0", ipAddress);
                }
            }
            setMainNetworkIp(ipAddress);
            if (NetworkWifi::instNetworkWifi) {
                NetworkWifi::instNetworkWifi->changeUIForWIFIConnected(m_wifiSsid);
            }
            if (GuiderWifi::instGuiderWifi) {
                GuiderWifi::instGuiderWifi->changeUIForWIFIConnected(m_wifiSsid);
            }
            connectNetworkDo();
            if (m_wifi) {
                m_wifi->checkAndSetWifiCountry();
            }
        }
    }
}

// CONTEXT-ONLY (0x000539e4)
void MainWindow::appProgressShow(QString title, QString msg, bool showTimer) {
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (showTimer) {
        if (!m_cloudProgressTimer) {
            m_cloudProgressTimer = new QTimer(this);
            disconnect(m_cloudProgressTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
            connect(m_cloudProgressTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
        }
    }
    if (!getNetworkConnectStatus()) {
        return;
    }
    if (!CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(title, msg, this);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        connect(m_appClient, SIGNAL(sig_cloudDownloadProgressValue(int)),
                CloudDownLoadProgress::instCloudDownLoadProgress, SLOT(setValue(int)));
        m_cloudProgressCount = 0;
        m_cloudProgressVisible = true;
    }
    if (showTimer) {
        if (m_cloudProgressTimer && !m_cloudProgressTimer->isActive()) {
            m_cloudProgressTimer->start(1000);
        }
    }
}

// CONTEXT-ONLY (0x000545ac)
void MainWindow::mainEndUncompress(QString path, bool a, bool b, bool c) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    emitEndUncompress(path, a, b, c);
}

// CONTEXT-ONLY (0x00056464)
void *pthreadUpdateMainwindow(void *arg) {
    MainWindow *mw = static_cast<MainWindow *>(arg);
    int sec10 = 1;
    int secFree = 1;
    while (1) {
        mw->checkEthHotPlug();
        if (sec10 % 10 == 0) {
            mw->memInfo();
        }
        if (sec10 >= 300) {
            mw->dropCaches();
            sec10 = 1;
        } else {
            sec10++;
        }
        if (secFree > 43200) {
            if (!Print::instPrint) {
                system("/opt/freecach.sh");
            }
            secFree = 1;
        } else {
            secFree++;
        }
        sleep(1);
    }
}

void MainWindow::mainStartUncompress() {
    qDebug() << "../source/mainWindow.cpp" << __func__;

    m_mtx_44.lock();
    QString filePath = m_uncompressFile;
    bool a = m_uncompressA;
    bool b = m_uncompressB;
    bool c = m_uncompressC;

    if (QFileInfo(filePath).suffix() == "3mf") {
        QString dirPath = QString(b ? "/data/3mf/model" : "/data/3mf/temp") + "/" + QFileInfo(filePath).completeBaseName();
        if (QDir(dirPath).exists()) {
            ffsdk::FileManager::removeDir(dirPath.toStdString(), false);
        }
        sync();
        ffsdk::FileManager::mkdir(dirPath.toStdString());

        QString thumTar = QString("/data/3mf/thum") + "/" + QFileInfo(filePath).fileName() + ".png";
        QString thumSrc;

        int ret = ffsdk::Zip::uncompress(filePath.toStdString(), dirPath.toStdString(), std::string(""));
        if (ret < 0) {
            qWarning() << "../source/mainWindow.cpp" << __func__ << "uncompress error set isPrintNow=false";
            b = false;
        } else {
            setMainMachineStatus(static_cast<Machine_Status>(17));
            m_appClient->reportJobUnzip(m_appClient->getJobId(), "unzipping");

            QMap<int, MFConfig> configMap;
            read3mfConfig(dirPath + "/Metadata/model_settings.config", configMap);
            for (int i = 0; i < configMap.size(); ++i) {
                MFConfig cfg = configMap.value(i);
                if (!cfg.s0.isEmpty() && !cfg.s1.isEmpty()) {
                    thumSrc = dirPath + "/" + cfg.s1;
                    break;
                }
            }

            qDebug() << "../source/mainWindow.cpp" << __func__ << "3mf copy thum src:" << thumSrc;
            qDebug() << "../source/mainWindow.cpp" << __func__ << "3mf copy thum tar:" << thumTar;
            ffsdk::FileManager::copy(thumSrc.toStdString(), thumTar.toStdString(), std::function<void(int, int)>());
            sync();
            if (!b) {
                ffsdk::FileManager::removeDir(QString("/data/3mf/temp").toStdString(), true);
            }
        }
    }

    mainEndUncompress(filePath, a, b, c);
    m_mtx_44.unlock();
}

// CONTEXT-ONLY (0x00056670)
void MainWindow::updateStatusBarInfo() {
    m_bars = QList<MainWindowBar>();
    float nozzleTemp = MainWindow::instMainWindow->m_serial->getNozzleRightRealTemp();
    float bedTemp = MainWindow::instMainWindow->m_serial->getBedRealTemp();

    if ((int)nozzleTemp > 50) {
        ui->top_R->setIcon(QIcon(ICON_PATH + "main/extruder_red.png"));
    } else {
        ui->top_R->setIcon(QIcon(ICON_PATH + "main/extruder_green.png"));
    }

    if ((int)bedTemp > 50) {
        ui->top_bed->setIcon(QIcon(ICON_PATH + "main/bed_red.png"));
    } else {
        ui->top_bed->setIcon(QIcon(ICON_PATH + "main/bed_green.png"));
    }

    if (m_b_1a9) {
        if (!m_bars.contains(MainWindowBar(Bar_Usb))) {
            m_bars.append(MainWindowBar(Bar_Usb));
        }
    }

    if (!getMainNetworkIp().isEmpty()) {
        if (getNetworkType() == 1) {
            if (!m_bars.contains(MainWindowBar(Bar_Wifi))) {
                m_bars.append(MainWindowBar(Bar_Wifi));
            }
        } else if (getNetworkType() == 2) {
            if (!m_bars.contains(MainWindowBar(Bar_Eth))) {
                m_bars.append(MainWindowBar(Bar_Eth));
            }
        } else if (getNetworkType() == 3) {
            if (!m_bars.contains(MainWindowBar(Bar_Hotspot))) {
                m_bars.append(MainWindowBar(Bar_Hotspot));
            }
        }
    }

    if (m_printerInfo.field_30 == 1) {
        if (!m_bars.contains(MainWindowBar(Bar_FlashCloud))) {
            m_bars.append(MainWindowBar(Bar_FlashCloud));
        }
    } else if (m_printerInfo.field_30 == 2) {
        if (!m_bars.contains(MainWindowBar(Bar_PrinterOS))) {
            m_bars.append(MainWindowBar(Bar_PrinterOS));
        }
    } else if (m_printerInfo.field_30 == 3) {
        if (!m_bars.contains(MainWindowBar(Bar_PolarCloud))) {
            m_bars.append(MainWindowBar(Bar_PolarCloud));
        }
    }

    if (m_cameraRun.m_isCameraOpen) {
        if (!m_bars.contains(MainWindowBar(Bar_Camera))) {
            m_bars.append(MainWindowBar(Bar_Camera));
        }
    }

    ui->top_wifi->setVisible(false);
    ui->top_usb->setVisible(false);
    ui->top_cloud->setVisible(false);
    ui->top_camera->setVisible(false);

    for (int i = 0; i < m_bars.size(); ++i) {
        switch (m_bars.at(i).type) {
        case Bar_Usb:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/usb.png"));
            break;
        case Bar_Wifi:
            if (getWifiNoNetStatus()) {
                m_barLabels[i]->setIcon(QIcon(ICON_PATH + "network/no_net.png"));
            } else {
                m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/wifi.png"));
            }
            break;
        case Bar_Eth:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/eth.png"));
            break;
        case Bar_Hotspot:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/hotspot.png"));
            break;
        case Bar_FlashCloud:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/flashcloud.png"));
            break;
        case Bar_PrinterOS:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/printeros.png"));
            break;
        case Bar_PolarCloud:
            qDebug() << __func__ << "polarcloud.png";
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/polarcloud.png"));
            break;
        case Bar_Camera:
            m_barLabels[i]->setIcon(QIcon(ICON_PATH + "main/camera.png"));
            break;
        default:
            break;
        }
        m_barLabels[i]->setVisible(true);
    }
}


// COPY-DRAFT (0x0005a888)
void MainWindow::recoveryPrintHeating()
{
    const int realTemp = m_serial->getNozzleRightRealTemp();
    const int targetTemp = m_serial->getNozzleRightTargetTemp();
    const QString label = tr("Please wait the temperature.") + "\n" + tr("Extruder: ")
                          + QString().number(realTemp) + " / " + QString().number(targetTemp);
    if (OneLableDialog::instOneLableDialog)
        OneLableDialog::instOneLableDialog->setLabelText(label);
    update();

    if (targetTemp != 0 && realTemp >= targetTemp - 2) {
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E-1 F1000", true, API_TYPE_0, false, false);
        m_serial->setRightNozzleTemp(0);
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->close();
            OneLableDialog::instOneLableDialog = 0;
        }

        if (m_isRecoveryPrint) {
            PrintContinueConfig cfg;
            PowerSavingModeFile().getPowerSavingMode(cfg);
            const bool levelPrint = cfg.s5 == "ON";
            showPrintWidget(cfg.file, levelPrint, true, cfg.i9);
        } else {
            PrintContinueConfig cfg;
            PowerSavingModeFile().getPowerSavingMode(cfg);
            qDebug() << "../source/mainWindow.cpp" << __func__ << "powerOff: " << cfg.status;
            if (cfg.s5 == "ON")
                deleteLevelPrintData();
            sync();

            const QString homing = tr("Go Homing...");
            if (WaitMovieDialog::instWaitMovieDialog)
                WaitMovieDialog::instWaitMovieDialog->setLabelText(homing);
            else
                WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(homing);
            WaitMovieDialog::instWaitMovieDialog->setVisible(true);
            repaint();
            QCoreApplication::processEvents();
            QTimer::singleShot(20, this, SLOT(goHome()));
        }
        m_isRecoveryPrint = false;
    } else {
        QTimer::singleShot(1000, this, SLOT(recoveryPrintHeating()));
    }
}



// COPY-DRAFT (0x00045948)
void MainWindow::findTheLatestFirmware()
{
    if (Print::instPrint != 0) {
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(
                ICON_1,
                tr("A new version is found.\nYou can update after the print is complete"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                ICON_1,
                tr("A new version is found.\nYou can update after the print is complete"),
                ConfirmDialog::staticMetaObject.tr("Ok", 0),
                0);
            ConfirmDialog::instConfirmDialog->show();
        }
        return;
    }
    if (UpdateFirmwareDialog::instUpdateFirmwareDialog != 0) {
        return;
    }

    ffupserver::PackageUpdateInfo info;
    info.code = 0;
    MainWindow::instMainWindow->m_updateManager->getPackageUpdateInfo(info);

    QString desc = "";
    bool forceUpgrade = false;
    if (info.pkgs.size() == 0) {
        desc = tr("No update record found!");
    } else {
        const bool isZh = (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn");
        desc = MainWindow::instMainWindow->m_updateManager->buildUpdateDescription(info, isZh);
        for (size_t i = 0; i < info.pkgs.size(); ++i) {
            if (info.pkgs[i].forceUpdate == 1) {
                forceUpgrade = true;
            }
        }
    }

    if (LcdProtect::instLcdProtect != 0) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }

    UpdateFirmwareDialog::instUpdateFirmwareDialog = new UpdateFirmwareDialog(
        tr("Confirm"),
        tr("There is a new firmware version.\nUpdate it ?"),
        tr("Yes"),
        tr("No"),
        0);
    UpdateFirmwareDialog::instUpdateFirmwareDialog->setDescription(desc);
    UpdateFirmwareDialog::instUpdateFirmwareDialog->setForeUpgrade(forceUpgrade);
    const int res = UpdateFirmwareDialog::instUpdateFirmwareDialog->exec();
    QCoreApplication::processEvents();
    if (res == QDialog::Accepted) {
        if (UpdateMainDialog::instUpdateMainDialog == 0) {
            UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(true, forceUpgrade, 0);
            UpdateMainDialog::instUpdateMainDialog->show();
        }
    }
}


// COPY-DRAFT (0x0004ccd4)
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


// COPY-DRAFT (0x0004f4b4)
void MainWindow::startAiliLive() {
    QString model = "Adventurer5Mpro";
    std::string serial = getConfigFile()->configFile()->getPrinterSerialNumber();
    if (serial.empty()) {
        qCritical() << __func__ << 2131 << "serial number empty, skip";
        return;
    }
    QMutexLocker locker(&m_ailiMutex);
    m_pushUrl = "rtmp://livepush.flashforge.com/" + model + "/" + QString::fromStdString(serial);
    m_streamAddr = "rtmp://liveplay.flashforge.com/" + model + "/" + QString::fromStdString(serial);
    m_hlsStreamAddr = "http://liveplay.flashforge.com/" + model + "/" + QString::fromStdString(serial) + ".m3u8";
    qDebug() << "../source/mainWindow.cpp" << __func__ << "pushUrl: " << m_pushUrl;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "hlsUrl: " << m_hlsStreamAddr;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "playUrl: " << m_streamAddr;
}


// ADDRESS: FIRMWAREEXE 0x0004fe30
// SYMBOL: _ZN10MainWindow20doFacadeOpenStreamerEv
int MainWindow::doFacadeOpenStreamer()
{
    m_streamMutex.lock();
    qDebug() << "../source/mainWindow.cpp" << __func__ << " start";

    const bool running = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    qDebug() << "../source/mainWindow.cpp" << __func__ << "running: " << running;
    if (!running) {
        if (ffsdk::Singleton<CameraFacade>::instance()->openCamera() < 0) {
            emitFacadeOpenFinish(false);
            ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
            qDebug() << "../source/mainWindow.cpp" << __func__ << "openCamera error";
            m_streamMutex.unlock();
            return -1;
        }
    }

    if (m_videoOpen) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "m_videoOpen: " << m_videoOpen << " will return";
        m_streamMutex.unlock();
        return 0;
    }

    QString url;
    {
        QMutexLocker locker(&m_ailiMutex);
        url = m_pushUrl;
    }

    if (url.isEmpty()) {
        qCritical() << __func__ << 2291 << "push url empty, abort";
        m_streamMutex.unlock();
        return -1;
    }

    int result;
    for (int attempts = 5; attempts != 0; --attempts) {
        m_rtmpControl = new RTMPControl();
        m_rtmpControl->setStreamUrl(url);
        result = m_rtmpControl->connectRtmp();
        if (result >= 0) {
            m_rtmpControl->X264Init();
            m_videoOpen = true;
            break;
        }

        delete m_rtmpControl;
        m_rtmpControl = 0;
        m_videoOpen = false;
        sleep(1);
    }

    if (m_videoOpen) {
        emitFacadeOpenFinish(true);
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(true);
    } else {
        emitFacadeOpenFinish(false);
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
    }
    sleep(3);
    qDebug() << "../source/mainWindow.cpp" << __func__ << " end";
    m_streamMutex.unlock();
    return result;
}


// COPY-DRAFT (0x00050788)
void MainWindow::initMainWindow()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    ui->gridLayout->setGeometry(QRect(110, 70, 910, 530));
    ui->calibration->setVisible(false);
    ui->info->setVisible(true);
    system("rm /data/camera/jpeg/*.jpg");

    m_field194 = false;
    m_printStatus = false;
    instMainWindow = this;
    m_networkIp = "";
    m_wifiFailCount = 0;
    auto *bar0 = ui->top_wifi;
    auto *bar1 = ui->top_usb;
    auto *bar2 = ui->top_cloud;
    auto *bar3 = ui->top_camera;
    m_barLabels[0] = bar0;
    m_b_1a9 = false;
    m_openLed = false;
    m_cameraRun.m_isCameraOpen = false;
    m_field1c0 = false;
    m_printBuildTime = 0;
    m_printTimeUsed = 0;
    m_field1c8 = false;
    m_moveMode = MOVE_MODE_0;
    m_field190 = 0;
    m_networkType = NET_NONE;
    m_printerStatusManager = PrinterStatusManager{};
    m_extruderType = EXT_0;
    m_barLabels[2] = bar1;
    m_barLabels[3] = bar3;
    pad_fc[0] = 0;
    pad_fc[1] = 0;
    m_barLabels[1] = bar2;
    m_field1c4 = 0;
    m_wifiSsid = "";
    ui->top_wifi->setVisible(false);
    ui->top_cloud->setVisible(false);
    ui->top_usb->setVisible(false);
    ui->top_camera->setVisible(false);

    if (!ffsdk::FileManager::exists(QString("/data/camera").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/uploadThumbnail").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/uploadThumbnail").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/jpeg").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/jpeg").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/jpeg-video").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/jpeg-video").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/video").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/video").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/cloud").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/cloud").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/model").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/model").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/temp").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/temp").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/thum").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/thum").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/usb").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/usb").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/usb/thum").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/usb/thum").toStdString());
        sync();
    }

    m_updateManager = new UpdateManager;
    connect(m_updateManager, SIGNAL(sig_findNewVersion()), this, SLOT(findTheLatestFirmware()));
    pthread_mutex_init(&m_homeMutex, nullptr);
    pthread_mutex_init(&m_netMutex, nullptr);
    pthread_mutex_init(&m_ipMutex, nullptr);
    pthread_mutex_init(&m_psMutex, nullptr);
    pthread_mutex_init(&m_extMutex, nullptr);
    pthread_mutex_init(&m_pageMutex, nullptr);
    pthread_mutex_init(&m_ledMutex, nullptr);
    pthread_mutex_init(&m_pmtx_ac, nullptr);
    pthread_mutex_init(&m_camMutex, nullptr);
    qRegisterMetaType<dev_action_t>("dev_action_t");
    qRegisterMetaType<Filament_Type>("Filament_Type");
    qRegisterMetaType<ExtruderType>("ExtruderType");
    qRegisterMetaType<Icon_Type>("Icon_Type");
    qRegisterMetaType<std::string>("std::string");

    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_wifi = new WIFINAMESPACE::Wifi{"/sbin/iwlist", "wlan0", nullptr};
    connect(m_wifi, SIGNAL(evt_wificonnect_success(QString)), this, SLOT(checkWifiSuccess(QString)));
    connect(m_wifi, SIGNAL(evt_wificonnect_failed(QString)), this, SLOT(connectWifiFailed(QString)));
    connect(m_wifi, SIGNAL(evt_wifidisconnect(QString)), this, SLOT(connectWifiDisconnect(QString)));
    connect(m_wifi, SIGNAL(sigWifiNoNet(bool)), this, SLOT(slotWifiNoNet(bool)));
    connect(this, SIGNAL(sig_showHome()), this, SLOT(doShowHome()));
    connect(this, SIGNAL(emitEndUncompress(QString,bool,bool,bool)),
            this, SLOT(slotEndUncompress(QString,bool,bool,bool)));
    connect(this, SIGNAL(emitUncompressFinishedPrint(QString,bool,bool,int)),
            this, SLOT(uncompressFinishedPrint(QString,bool,bool,int)));

    if (getConfigFile()->configFile()->getWifiHotspotStatus()) {
        m_wifi->wifiApStart();
        m_networkType = NET_HOTSPOT;
        m_networkIp = "192.168.0.240";
        setMainNetworkIp(m_networkIp.toStdString());
    } else if (getConfigFile()->configFile()->getWifiStationStatus()) {
        m_wifi->wifiStaStart();
        m_wifi->wifiAutoConnect();
        const QString connection = m_wifi->getCurConnect().trimmed();
        m_wifiSsid = connection;
        m_networkType = NET_WIFI;
        m_wifiFailCount = 0;
        qCritical() << "../source/mainWindow.cpp" << __func__ << "start WIFI";
    } else if (getConfigFile()->configFile()->getEthernetStatus()) {
        system("ifconfig eth0 up");
        sleep(1);
        if (ethInsertStatus())
            pad_fc[0] = 1;
        m_networkType = NET_ETH;
        qCritical() << "../source/mainWindow.cpp" << __func__ << "start ethetnet";
    } else {
        m_networkType = NET_NONE;
    }
    if (m_wifi)
        m_wifi->startWifiNoNetMonitor();
}


// COPY-DRAFT (0x00059ce0)
void MainWindow::chooseLanguage(Language_Type language)
{
    QString name;
    switch (language) {
    case LANG_ENGLISH: name = QString::fromAscii("english"); break;
    case LANG_CHINESE: name = QString::fromAscii("chinese-cn"); break;
    case LANG_GERMAN: name = QString::fromAscii("german"); break;
    case LANG_KOREAN: name = QString::fromAscii("korean"); break;
    case LANG_JAPANESE: name = QString::fromAscii("japanese"); break;
    case LANG_FRENCH: name = QString::fromAscii("french"); break;
    case LANG_SPANISH: name = QString::fromAscii("spanish"); break;
    case LANG_ITALIANO: name = QString::fromAscii("italiano"); break;
    case LANG_PORTUGUESE: name = QString::fromAscii("portuguese"); break;
    case LANG_TURKISH: name = QString::fromAscii("turkish"); break;
    case LANG_RUSSIAN: name = QString::fromAscii("russian"); break;
    case LANG_CHINESE_TRA: name = QString::fromAscii("chinese-tra"); break;
    case LANG_POLISH: name = QString::fromAscii("polish"); break;
    default: break;
    }
    getConfigFile()->configFile()->setPrinterLanguage(name.toStdString());

    std::string country;
    switch (language) {
    case LANG_ENGLISH: country.assign("US", 2); break;
    case LANG_CHINESE:
    case LANG_CHINESE_TRA: country.assign("CN", 2); break;
    case LANG_GERMAN: country.assign("DE", 2); break;
    case LANG_KOREAN: country.assign("KR", 2); break;
    case LANG_JAPANESE: country.assign("JP", 2); break;
    case LANG_FRENCH: country.assign("FR", 2); break;
    case LANG_SPANISH: country.assign("ES", 2); break;
    case LANG_ARABIC: country.assign("SA", 2); break;
    case LANG_ITALIANO: country.assign("IT", 2); break;
    case LANG_PORTUGUESE: country.assign("PT", 2); break;
    case LANG_TURKISH: country.assign("TR", 2); break;
    case LANG_RUSSIAN: country.assign("RU", 2); break;
    case LANG_POLISH: country.assign("PL", 2); break;
    default: country.assign("", 0); break;
    }
    if (m_wifi && !country.empty()) {
        m_wifi->writeCountryToConfig(country);
        m_wifi->setCountry(country);
    }

    const QString qmFilename = ":/res/language/firmware_" + name + ".qm";
    qDebug() << "../source/mainWindow.cpp" << __func__ << "qmFilename=" << qmFilename;

    if (MachineInfo::translator->load(qmFilename)) {
        QCoreApplication::installTranslator(MachineInfo::translator);
        guiderTranlate();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN, tr("Language initialization failed.\nPlease try again!"), ConfirmDialog::tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
}


void Ui_MainWindow::retranslateUi(QMainWindow *MainWindow) {
    MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", 0, QApplication::UnicodeUTF8));
    Next->setText(QApplication::translate("MainWindow", "Next", 0, QApplication::UnicodeUTF8));
    btnChinese->setText(QApplication::translate("MainWindow", "\344\270\255\346\226\207", 0, QApplication::UnicodeUTF8));
    btnEnglish->setText(QApplication::translate("MainWindow", "English", 0, QApplication::UnicodeUTF8));
    btnJapanese->setText(QApplication::translate("MainWindow", "\346\227\245\346\234\254\350\252\236", 0, QApplication::UnicodeUTF8));
    btnGerman->setText(QApplication::translate("MainWindow", "Deutsch", 0, QApplication::UnicodeUTF8));
    btnFrence->setText(QApplication::translate("MainWindow", "Fran\303\247ais", 0, QApplication::UnicodeUTF8));
    btnSpanish->setText(QApplication::translate("MainWindow", "Espa\303\261ol", 0, QApplication::UnicodeUTF8));
    btnKorean->setText(QApplication::translate("MainWindow", "\355\225\234\352\265\255\354\235\270", 0, QApplication::UnicodeUTF8));
    btnItaliano->setText(QApplication::translate("MainWindow", "Italiano", 0, QApplication::UnicodeUTF8));
    btnPortuguese->setText(QApplication::translate("MainWindow", "Portuguese", 0, QApplication::UnicodeUTF8));
    btnTurkish->setText(QApplication::translate("MainWindow", "Turkish", 0, QApplication::UnicodeUTF8));
    btnRussian->setText(QApplication::translate("MainWindow", "Russian", 0, QApplication::UnicodeUTF8));
    btnChineseTra->setText(QApplication::translate("MainWindow", "\347\271\201\344\275\223\344\270\255\346\226\207", 0, QApplication::UnicodeUTF8));
    btnPolish->setText(QApplication::translate("MainWindow", "Polski", 0, QApplication::UnicodeUTF8));
    drop->setText(QApplication::translate("MainWindow", "Skip", 0, QApplication::UnicodeUTF8));
    selectLan->setText(QApplication::translate("MainWindow", "Select the language", 0, QApplication::UnicodeUTF8));
    printerName->setText(QApplication::translate("MainWindow", "FlashForge", 0, QApplication::UnicodeUTF8));
    top_wifi->setText(QString());
    top_bed->setText(QString());
    top_R->setText(QString());
    top_usb->setText(QString());
    top_cloud->setText(QString());
    top_camera->setText(QString());
    paValue->setText(QApplication::translate("MainWindow", "PA:0.000 ST:0.000", 0, QApplication::UnicodeUTF8));
    pushButton->setText(QApplication::translate("MainWindow", "0", 0, QApplication::UnicodeUTF8));
    memInfo->setText(QApplication::translate("MainWindow", "0", 0, QApplication::UnicodeUTF8));
    home->setText(QString());
    settings->setText(QString());
    filament->setText(QString());
    calibration->setText(QString());
    build->setText(QString());
    info->setText(QString());
}

// COPY-ADDR: FIRMWAREEXE 0x0005e304
// COPY-SYM: _ZN13Ui_MainWindow7setupUiEP11QMainWindow
void Ui_MainWindow::setupUi(QMainWindow *MainWindow) {
    if (MainWindow->objectName().isEmpty())
        MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
    MainWindow->resize(800, 960);
    MainWindow->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    centralWidget = new QWidget(MainWindow);
    centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
    centralWidget->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    guiderWidget = new QWidget(centralWidget);
    guiderWidget->setObjectName(QString::fromUtf8("guiderWidget"));
    guiderWidget->setGeometry(QRect(0, 480, 800, 480));
    Next = new QToolButton(guiderWidget);
    Next->setObjectName(QString::fromUtf8("Next"));
    Next->setGeometry(QRect(580, 410, 180, 50));
    Next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    Next->setToolButtonStyle(Qt::ToolButtonIconOnly);
    languageWidget = new QWidget(guiderWidget);
    languageWidget->setObjectName(QString::fromUtf8("languageWidget"));
    languageWidget->setGeometry(QRect(90, 80, 600, 380));
    languageWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    btnChinese = new QToolButton(languageWidget);
    btnChinese->setObjectName(QString::fromUtf8("btnChinese"));
    btnChinese->setGeometry(QRect(30, 15, 160, 60));
    btnChinese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnChinese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnEnglish = new QToolButton(languageWidget);
    btnEnglish->setObjectName(QString::fromUtf8("btnEnglish"));
    btnEnglish->setGeometry(QRect(220, 15, 160, 60));
    btnEnglish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnEnglish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnJapanese = new QToolButton(languageWidget);
    btnJapanese->setObjectName(QString::fromUtf8("btnJapanese"));
    btnJapanese->setGeometry(QRect(410, 15, 160, 60));
    btnJapanese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnJapanese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnGerman = new QToolButton(languageWidget);
    btnGerman->setObjectName(QString::fromUtf8("btnGerman"));
    btnGerman->setGeometry(QRect(30, 90, 160, 60));
    btnGerman->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnGerman->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnFrence = new QToolButton(languageWidget);
    btnFrence->setObjectName(QString::fromUtf8("btnFrence"));
    btnFrence->setGeometry(QRect(220, 90, 160, 60));
    btnFrence->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnFrence->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnSpanish = new QToolButton(languageWidget);
    btnSpanish->setObjectName(QString::fromUtf8("btnSpanish"));
    btnSpanish->setGeometry(QRect(410, 90, 160, 60));
    btnSpanish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnSpanish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnKorean = new QToolButton(languageWidget);
    btnKorean->setObjectName(QString::fromUtf8("btnKorean"));
    btnKorean->setGeometry(QRect(30, 165, 160, 60));
    btnKorean->setLayoutDirection(Qt::LeftToRight);
    btnKorean->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnKorean->setIconSize(QSize(60, 52));
    btnKorean->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnItaliano = new QToolButton(languageWidget);
    btnItaliano->setObjectName(QString::fromUtf8("btnItaliano"));
    btnItaliano->setGeometry(QRect(220, 165, 160, 60));
    btnItaliano->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnItaliano->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPortuguese = new QToolButton(languageWidget);
    btnPortuguese->setObjectName(QString::fromUtf8("btnPortuguese"));
    btnPortuguese->setGeometry(QRect(410, 165, 160, 60));
    btnPortuguese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnPortuguese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnTurkish = new QToolButton(languageWidget);
    btnTurkish->setObjectName(QString::fromUtf8("btnTurkish"));
    btnTurkish->setGeometry(QRect(30, 240, 160, 60));
    btnTurkish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnTurkish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnRussian = new QToolButton(languageWidget);
    btnRussian->setObjectName(QString::fromUtf8("btnRussian"));
    btnRussian->setGeometry(QRect(220, 240, 160, 60));
    btnRussian->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnRussian->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnChineseTra = new QToolButton(languageWidget);
    btnChineseTra->setObjectName(QString::fromUtf8("btnChineseTra"));
    btnChineseTra->setGeometry(QRect(410, 240, 160, 60));
    btnChineseTra->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnChineseTra->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPolish = new QToolButton(languageWidget);
    btnPolish->setObjectName(QString::fromUtf8("btnPolish"));
    btnPolish->setGeometry(QRect(30, 315, 160, 60));
    btnPolish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnPolish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    drop = new QPushButton(guiderWidget);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(570, 20, 201, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#303030;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    selectLan = new QLabel(guiderWidget);
    selectLan->setObjectName(QString::fromUtf8("selectLan"));
    selectLan->setGeometry(QRect(20, 20, 501, 51));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    selectLan->setFont(font);
    selectLan->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    languageWidget->raise();
    drop->raise();
    selectLan->raise();
    Next->raise();
    mainWidget = new QWidget(centralWidget);
    mainWidget->setObjectName(QString::fromUtf8("mainWidget"));
    mainWidget->setGeometry(QRect(0, 0, 800, 480));
    gridLayoutWidget = new QWidget(mainWidget);
    gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
    gridLayoutWidget->setGeometry(QRect(82, 52, 711, 421));
    gridLayout = new QGridLayout(gridLayoutWidget);
    gridLayout->setSpacing(6);
    gridLayout->setContentsMargins(11, 11, 11, 11);
    gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
    gridLayout->setContentsMargins(0, 0, 0, 0);
    widgetbar = new QWidget(mainWidget);
    widgetbar->setObjectName(QString::fromUtf8("widgetbar"));
    widgetbar->setGeometry(QRect(0, 0, 800, 50));
    widgetbar->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    printerName = new QLabel(widgetbar);
    printerName->setObjectName(QString::fromUtf8("printerName"));
    printerName->setGeometry(QRect(9, 0, 211, 50));
    printerName->setStyleSheet(QString::fromUtf8("font:20px;\ncolor: #FFFFFF;"));
    top_wifi = new QToolButton(widgetbar);
    top_wifi->setObjectName(QString::fromUtf8("top_wifi"));
    top_wifi->setGeometry(QRect(632, 0, 50, 50));
    top_wifi->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/main/wifi.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_wifi->setIcon(icon);
    top_wifi->setIconSize(QSize(50, 50));
    top_bed = new QToolButton(widgetbar);
    top_bed->setObjectName(QString::fromUtf8("top_bed"));
    top_bed->setGeometry(QRect(692, 0, 50, 50));
    top_bed->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/main/bed_green.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_bed->setIcon(icon1);
    top_bed->setIconSize(QSize(50, 50));
    top_R = new QToolButton(widgetbar);
    top_R->setObjectName(QString::fromUtf8("top_R"));
    top_R->setGeometry(QRect(740, 0, 50, 50));
    top_R->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/main/extruder_green.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_R->setIcon(icon2);
    top_R->setIconSize(QSize(50, 50));
    top_usb = new QToolButton(widgetbar);
    top_usb->setObjectName(QString::fromUtf8("top_usb"));
    top_usb->setGeometry(QRect(512, 0, 50, 50));
    top_usb->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon3;
    icon3.addFile(QString::fromUtf8(":/res/icon/main/usb.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_usb->setIcon(icon3);
    top_usb->setIconSize(QSize(50, 50));
    top_cloud = new QToolButton(widgetbar);
    top_cloud->setObjectName(QString::fromUtf8("top_cloud"));
    top_cloud->setGeometry(QRect(572, 0, 50, 50));
    top_cloud->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon4;
    icon4.addFile(QString::fromUtf8(":/res/icon/main/printeros.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_cloud->setIcon(icon4);
    top_cloud->setIconSize(QSize(50, 50));
    top_camera = new QToolButton(widgetbar);
    top_camera->setObjectName(QString::fromUtf8("top_camera"));
    top_camera->setGeometry(QRect(452, 0, 50, 50));
    top_camera->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon5;
    icon5.addFile(QString::fromUtf8(":/res/icon/main/camera.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_camera->setIcon(icon5);
    top_camera->setIconSize(QSize(50, 50));
    paValue = new QToolButton(widgetbar);
    paValue->setObjectName(QString::fromUtf8("paValue"));
    paValue->setGeometry(QRect(220, 0, 201, 50));
    paValue->setStyleSheet(QString::fromUtf8("border:none;\nfont:20px;\ncolor: rgb(239, 41, 41);"));
    paValue->setIconSize(QSize(50, 50));
    pushButton = new QPushButton(widgetbar);
    pushButton->setObjectName(QString::fromUtf8("pushButton"));
    pushButton->setGeometry(QRect(140, 5, 80, 21));
    pushButton->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nborder: 0px;"));
    memInfo = new QPushButton(widgetbar);
    memInfo->setObjectName(QString::fromUtf8("memInfo"));
    memInfo->setGeometry(QRect(140, 27, 80, 21));
    memInfo->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nborder: 0px;"));
    widgetBtn = new QWidget(mainWidget);
    widgetBtn->setObjectName(QString::fromUtf8("widgetBtn"));
    widgetBtn->setGeometry(QRect(0, 50, 80, 421));
    widgetBtn->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    home = new QToolButton(widgetBtn);
    home->setObjectName(QString::fromUtf8("home"));
    home->setEnabled(true);
    home->setGeometry(QRect(0, 0, 80, 84));
    home->setFocusPolicy(Qt::NoFocus);
    home->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/home.png);\n\tborder:0px;\n}"));
    settings = new QToolButton(widgetBtn);
    settings->setObjectName(QString::fromUtf8("settings"));
    settings->setEnabled(true);
    settings->setGeometry(QRect(0, 252, 80, 84));
    settings->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/settings.png);\n\tborder:0px;\n}\n"));
    filament = new QToolButton(widgetBtn);
    filament->setObjectName(QString::fromUtf8("filament"));
    filament->setEnabled(true);
    filament->setGeometry(QRect(0, 168, 80, 84));
    filament->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/filament.png);\n\tborder:0px;\n}"));
    calibration = new QToolButton(widgetBtn);
    calibration->setObjectName(QString::fromUtf8("calibration"));
    calibration->setEnabled(true);
    calibration->setGeometry(QRect(0, 336, 80, 84));
    calibration->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/calibration.png);\n\tborder:0px;\n}"));
    build = new QToolButton(widgetBtn);
    build->setObjectName(QString::fromUtf8("build"));
    build->setEnabled(true);
    build->setGeometry(QRect(0, 84, 80, 84));
    build->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tborder:0px;\n\tbackground-image: url(:/res/icon/home/build.png);\n}"));
    info = new QToolButton(widgetBtn);
    info->setObjectName(QString::fromUtf8("info"));
    info->setEnabled(true);
    info->setGeometry(QRect(0, 336, 80, 84));
    info->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/info.png);\n\tborder:0px;\n}"));
    MainWindow->setCentralWidget(centralWidget);
    retranslateUi(MainWindow);
    QMetaObject::connectSlotsByName(MainWindow);
}
