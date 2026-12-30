#include <memory>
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

#include <arpa/inet.h>
#include <fcntl.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <QtCore/QString>
static const QString ICON_PATH = ":/res/icon/";
#include <cstdlib>
#include <iostream>
#include <functional>
#include <string>
#include <vector>

#include <QtCore/QCoreApplication>
#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QThread>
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

enum APIType { API_TYPE_0 = 0,
    APIType_0 = 0,
    APIType_1 = 1 };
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
    ICON_WARN = 1,
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

enum Machine_Status {
    Machine_Status_Default = 0,
    Machine_Status_0 = 0,
    Machine_Status_Idle = 0, Machine_Status_CloudLoading = 12, Machine_Status_1 = 1, Machine_Status_5 = 5, Machine_Status_10 = 10, Machine_Status_15 = 15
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
    NET_HOTSPOT = 3, NETWORK_TYPE_0 = 0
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
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }

    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};

template <typename T> std::unique_ptr<T> Singleton<T>::m_instance;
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
    static bool remove(const std::string &path);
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
    bool getBuzzerStatus();
    std::string getPrinterOsCode();
    std::string getUserName();
    bool getFlashCloudStatus();
    bool getPolarCloudStatus();
    bool getLcdProtect();
    bool getRightFilamentDetect();
    bool getNetworkUdhcpcStatus();
    void setLedStatus(bool v);
    void setCheckAppFrist(bool v);
    void setCameraStatus(bool v);
    bool getCameraStatus();
    bool getCameraVideoStatus();
    void setGuideStatus(bool v);
    void updateFileModifyTime(const std::string &s);
    void setUserInfo(std::string a, std::string b);
    void setExternalFilter(bool v);
    void setInternalFilter(bool v);
    bool getGuideStatus();
    void setEthernetStatus(bool v);
    void setWifiHotspotStatus(bool v);
    void setWifiStationStatus(bool v);
    void setPrinterName(const std::string &s);
    std::string getPrinterName();
    std::string getPlatformAppUrl();
    void setPrinterLanguage(const std::string &lang);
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
    int start();
};

class SerialObject : public QObject {
public:
    void connectRecv();
    void initPrinterFan();
    void startM105();
    void startRecvPthread();
    void setRightFilamentDetect(bool v);
    static SerialObject *getInstance(const char *p, int n);
    int getWeightValue();
    int getTvocValue();
    int getBedTargetTemp();
    bool getHomedStatus();
    void closeLoopFan();
    void openExternalLoopFan();
    void openInternalLoopFan();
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
    uint8_t pad304[0x448 - 0x304];
    AppClient(const AppRegInfo &info, const std::string &url, int retryCount);
    void uploadFileList();
    void fastUpdateStatus();
    void appFastUpdateStatus();
    void changePrinterName();
    void updatePrivateMessage(std::string a, std::string b);
    void appStartRegister();
    void nimStopFromMain(bool v);
    void uploadOssFileList();
    void sendCloudSliceStartDeviceRet(std::string a, std::string b);
    void doCloudSliceCancel(std::string a, std::string b);
    void doDeviceSliceCancel();
    int getCurrentDownloadProgress(int &p);
    bool getAppConnection();
    void setDelayVideoInfo();
    void startAppClient();
    void closeFromQrencode();
    void clearJobId();
    std::string getJobId();
    void reportJobUnzip(const std::string &jobId, const std::string &status);
    void uploadDelayVideo(QString file);
};

class OrcaServer : public QObject {
public:
    void initIPAddress(QString ip);
    int startOrcaServer();
    void stopServer();
    int getCurrentDownloadProgress(int &p);
    void setLanMode(bool enabled);
};

class CameraControl {
public:
    void suspendForEncode(bool suspend);
};

class CameraFacade : public QObject {
public:
    bool getCameraRunning();
    int openCamera();
    void setRtmpStreamStatus(bool status);
    void startShotPictureThread();
    void closeCamera();
    CameraFacade();
    virtual ~CameraFacade();
    uint8_t pad[0x9c - sizeof(QObject)];
    CameraControl *m_control;
    bool getCameraErrorStatus();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];

    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
    static QString tr(const char *m) { return staticMetaObject.tr(m, 0); }
};

class SelectDialog : public QDialog {
public:
    void setLabelText(QString a);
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
    CloudTaskLoadingDialog(QWidget *parent = 0);
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

class CloudDownLoadProgress : public QDialog {
public:
    void setValue(int val);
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

// ICON_PATH defined before <iostream>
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
    CameraRun();
    bool detectingCameraDevices();
    uint8_t data[0x8];
    bool m_isCameraOpen;    // +0x08 (MainWindow +0x208)
    ~CameraRun();
};

class LcdDisplay {
public:
    LcdDisplay();
    void initLcdDisplay();
    void setLcdDisplayLevel(int level);
    uint8_t data[0x3];
    ~LcdDisplay();
};

static const char *const LANG_STYLE_BLUE = "";
static const char *const LANG_STYLE_GRAY = "";
enum { SHOW_FILES_LOCAL = 0 };
enum MainWidgetType { MAIN_WIDGET_HOME=0, MainWidget_0=0, MAIN_WIDGET_BUILD=1, MAIN_WIDGET_SETTINGS=2, MAIN_WIDGET_FILAMENT=3, MAIN_WIDGET_CALIBRATION=4, MAIN_WIDGET_INFO=5 };
class MainWidget {
public:
    int v;
    MainWidget() {}
    MainWidget(int x) : v(x) {}
    MainWidget &operator=(int x) { v = x; return *this; }
    operator int() const { return v; }
    bool operator!=(int x) const { return v != x; }
    bool operator==(int x) const { return v == x; }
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
class HotPlug : public QObject {
public:
    HotPlug(QObject *parent = 0);
    void start();
};
class ServerListener : public QObject {
public:
    void setPrinterName(std::string name);
    void changePrinterName(std::string name);
    void startMultiCase(std::string ip);
    void stopMultiCase();
    void setBindStatus(bool v);
    void setListener(void *p);
    int start();
    void polarCloudStart();
};
class FlashClient : public QObject {
public:
    FlashClient();
    int getCurrentDownloadProgress(int &p);
    void mustStopConnect();
    void setPolarPrinterJobId(std::string s);
    void polarCloudStop();
    void idlePrint();
    void sendIdleStatus();
    void sendPauseStatus();
    void setPrinterBusy();
    void setPrinterReady();
    void cloudRun();
    bool m_connected;
    int start();
    void polarCloudStart();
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
    void changeUIForWIFIDisconnect();
    void close();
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
    int i00;
    int forceUpdate;
    int i08;
    std::string s0c;
    std::string s10;
    std::string s14;
    std::string s18;
    std::string s1c;
};
struct PackageUpdateInfo {
    int code;
    std::string s04;
    std::string s08;
    std::vector<PackageInfo> pkgs;
};
}



class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
    LcdProtect(QWidget *parent = 0);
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

class MachineInfo : public QDialog {
public:
    static QTranslator *translator;
    static MachineInfo *instMachineInfo;
    MachineInfo(QWidget *parent = 0);
    void updatePrinterName();
    void updatePowerOff();
};

class RTMPControl : public QObject {
    uint8_t pad[1144 - sizeof(QObject)];
public:
    RTMPControl();
    virtual ~RTMPControl();
    void setStreamUrl(QString url);
    int connectRtmp();
    void X264Init();
    bool sendVideoByRtmp(unsigned char *data, int type, int len);
};

QString getEtcMacAddress();
bool ethInsertStatus();


#include <atomic>
extern "C" int curl_global_init(long flags);
void restartWifiDevice();

class buzzerPlay {
public:
    enum TuneId { StartupTune = 7 };
    static buzzerPlay *getInstance(std::string name);
    void start();
    void play(TuneId t);
};


struct FanRunInfo { uint8_t d[0x20]; ~FanRunInfo(); void initFanInfo();
    struct FanInfo { bool light; };
    FanInfo *getFanInfo(); };
class QrencodeApp : public QDialog {
public:
    static QrencodeApp *instQrencodeApp;
    void setText(QString s);
    void disconnectFromApp();
    void connectLost();
    void changePrinterName();
    void showExistOutFailed();
    void showExistOut();
    void showNoNetwork();
    void clearUserThum();
    void showUserName(bool b);
    void registerTimeOut();
    void showUserThum(bool b);
};


class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad[0x1c - sizeof(QDialog)];
    AutoCloseDialog(QString text, int ms, QWidget *parent = 0);
};
class Scanner : public QDialog {
public:
    static Scanner *instScanner;
    Scanner(QString text, QWidget *parent = 0);
};

class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
    UncompressDialog(QString a, QWidget *parent = 0);
    void setLabelText(QString a);
};
class CloudSliceQueueDialog : public QDialog {
public:
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
    CloudSliceQueueDialog(QWidget *parent = 0);
    void setQueueNumber(int n);
};
class CloudSliceProgressDialog : public QDialog {
public:
    static CloudSliceProgressDialog *instCloudSliceProgressDialog;
    CloudSliceProgressDialog(QWidget *parent = 0);
    void setProgressValue(int v);
};
class PreBuild : public QDialog {
public:
    static PreBuild *instPreBuild;
    void flashCopyButton(bool v);
};
class ShowFileList : public QDialog {
public:
    static ShowFileList *instShowFileList;
    ShowFileList(int mode, QWidget *parent = 0);
    void flashUDiskFileList(bool v);
};
class GuiderPrintState : public QDialog {
public:
    static GuiderPrintState *instGuiderPrintState;
    GuiderPrintState(QWidget *parent, bool b);
    void setLabelText(QString s);
};
class PolarClient : public QObject {
public:
    uint8_t pad08[0x24 - sizeof(QObject)];
    bool m_connected; // +0x24
    PolarClient(QObject *parent = 0);
    void start();
    void sendPolarCameraVideo(QString path);
};
class CloudDecompressingDialog : public QDialog {
public:
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    CloudDecompressingDialog(QWidget *parent = 0);
    static void closeDialog();
};



class ChangeFilament : public QDialog { public: static ChangeFilament *instChangeFilament; };
class ClearFilament : public QDialog { public: static ClearFilament *instClearFilament; };
class Filament : public QDialog { public: static Filament *instFilament; Filament(QWidget *parent = 0); };

class FlashConfig : public QDialog { public: static FlashConfig *instFlashConfig; };
class LoadFilament : public QDialog { public: static LoadFilament *instLoadFilament; };
class PlayCameraVideo : public QDialog { public: static PlayCameraVideo *instPlayCameraVideo; };
class PolarConfig : public QDialog { public: static PolarConfig *instPolarConfig; };
class ShowBigPicture : public QDialog { public: static ShowBigPicture *instShowBigPicture; };
class ShowCameraPicture : public QDialog { public: static ShowCameraPicture *instShowCameraPicture; };

class NetworkEth : public QDialog { public: static NetworkEth *instNetworkEth; };
class NetworkHot : public QDialog { public: static NetworkHot *instNetworkHot; };
class NetworkMode : public QDialog { public: static NetworkMode *instNetworkMode; };
class NetworkStatic : public QDialog { public: static NetworkStatic *instNetworkStatic; };

class GuiderStart : public QDialog {
public:
    static GuiderStart *instGuiderStart;
    GuiderStart(QWidget *parent = 0);
};
class GuiderDialog : public QDialog {
public:
    static GuiderDialog *instGuiderDialog;
};
class GuiderQrencode : public QDialog {
public:
    static GuiderQrencode *instGuiderQrencode;
    void showUserInfo();
    void showUserName(bool b);
    void registerTimeOut();
    void showUserThum(bool b);
    void showExistOut();
};
class ErrorDialog : public QDialog {
public:
    static ErrorDialog *instErrorDialog;
    ErrorDialog(Icon_Type a, QString b, QString c, QWidget *parent = 0);
    void show();
    void setLabelText(Icon_Type a, QString b);
};
class Settings : public QDialog {
public:
    static Settings *instSettings;
    Settings(QWidget *parent = 0);
    void showLoopFanStatus();
    void appDoCircleFanControl(std::string a, std::string b);
    void appDoCalibration(std::string a, std::string b);
    void changeCameraPage(bool b);
    void updateCameraPage(bool b);
};
class Home : public QDialog {
public:
    static Home *instHome;
    Home(QWidget *parent = 0);
    void updateLedStatus();
};

void *pthreadCheckKlipperStart(void *);
void *pthreadMainUncompress(void *);
void *pthreadUpdateMainwindow(void *);
void *threadSnapShotVideo(void *);
class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static MainWindow *instMainWindow;

    virtual ~MainWindow();

    SerialObject *m_serial;                // +0x14
    QString m_videoFile;                   // +0x18
    std::atomic<bool> readyFlag;         // +0x1c
    uint8_t pad_1d[0x03];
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
    float m_field1c4;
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
    uint8_t pad_2d4[0x04];
    PolarClient *m_polarClient;            // +0x2d8
    uint8_t pad_2dc[0x04];
    FlashClient *m_flashClient;            // +0x2e0
    UpdateManager *m_updateManager;        // +0x2e4
    Language_Type m_language;              // +0x2e8

    // Helper declarations used by targets and context methods
    void sigCameraOpFinished(bool isOpen, bool ok);
    void openVideoStream();
    void closeVideoStream();
    bool getNetworkConnectStatus();
    void emitEndUncompress(QString, bool, bool, bool);
    void checkEthHotPlug();
    void memInfo();
    void dropCaches();
    bool getWifiNoNetStatus();
    void setWifiNoNetStatus(bool v);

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
    void changeMainwindow(MainWidget w);
    void guiderCompleteGoMain();
    void setPaValue(QString pa, QString st);
    void slotClose();
    void slotPrivateNoticeMsg(QString a, QString b, QString c);
    void slotsystemNoticeMsg(QString a, QString b);
    void doMainAppDisconnectFailed();
    void mainDoCircleFanControl(std::string a, std::string b);
    void mainDoCalibration(std::string a, std::string b);
    void on_paValue_clicked();
    void printerOSAllocRegCodeSuccessful();
    bool detectMcu();
    bool detectTmpPrinter();
    void doPowerOff();
    void doShowSerialError(QString a, QString b, bool c);
    void firstMainShow();
    void initSerialObject();
    void initTimer();
    void sig_errorCancelPrint();
    int setPrintFilamentStatus(bool v);
    int setPrintProgressValue(float v);
    int setprintFileIsGxFile(bool v);
    void connectWifiFailed(QString s);
    void doExistOut();
    void startFlashPrint();
    void doStartOrcaServer();
    void orcaStartDownload(QString a, QString b, bool c);
    void ensureAiliLiveStarted();
    void mainCloseAppClient(bool v);
    void connectWifiDisconnect(QString s);
    void closeCamera();
    void connectEthSuccess();
    void cloudProgressShow(QString a, QString b, bool c);
    void startPthreadMainUncompress(bool b);
    void slot_ethNotifyEvent(QString s, dev_action_t a);
    void slot_usbNotifyEvent(QString s, dev_action_t a, QString p);
    void setOpenLed(bool v);
    void checkSendCmd();
    void on_home_clicked();
    void printFinishShowHome();
    void doCloudSliceQueueStart(std::string a, int b);
    void doCloudSliceStart(std::string a);
    void doCloudSliceCancelSlice(std::string a);
    void doErrorKlipper(QString msg);
    QString getErrorCode();
    void mainClostHostpod();
    void setMainJustNetworkIp(std::string ip);
    void doRetryTimes(int times);
    void doDebugMemInfo(int mem);
    void doGuiderTranlate();
    QString getPrintFileName();
    void readyKlipper();
    void doReadyKlipper();
    void lowerLcdDisplay();
    void showLcdProtect();
    void higherLcdDisplay();
    void doMainFlashMachineInfo();
    void doChangeUserName();
    void doChangeUserThum();
    void doClearUserThum();
    void doRegTimeOut();
    void delayNotifyWanBind();
    void doMainNimLoginFailed();
    void doMainNimConnected();
    void stopOrcaServer();
    void slotFacadeOpenFinish(bool isCnt);
    void doMainAppDisconnect();
    void doFacadeStopStreamer();
    void doCameraErrorReopen();
    void doCloseCameraSync();
    void slot_connected();
    void startConnectEth();
    void printerOSRegisterSuccessful();
    void cloudConnectedSuccessful();
    void cloudProgressClose();
    void slot_disconnected();
    void clearAgoState();
    void slot_cameraNotifyEvent(dev_action_t action);
    void doMemInfoMin();
    void createPrintVideo(QString file);
    void slotWifiNoNet(bool noNet);
    void doShowHome();
    void doPintBuildToMain();
    void doPrintPauseToMain();
    void setEnableWhenWaitMovie(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void guiderPrintWidget();
    void uncompressFinishedPrint(QString file, bool b1, bool b2, int idx);
    void doCloudSliceQueueUpdate(int num);
    void doCloudSliceProgressUpdate(int progress);
    void doDeviceCancelSlice();
    void doCloudSliceEnd();
    void doCloudSliceCompleted();
    void guiderDropPrintLevel();
    void setLocalPrintJobId(std::string jobId);
    void on_btnChinese_pressed();
    void on_btnEnglish_pressed();
    void on_btnJapanese_pressed();
    void on_btnGerman_pressed();
    void on_btnFrence_pressed();
    void on_btnSpanish_pressed();
    void on_btnKorean_pressed();
    void on_btnItaliano_pressed();
    void on_btnPortuguese_pressed();
    void on_btnTurkish_pressed();
    void on_btnRussian_pressed();
    void on_btnChineseTra_pressed();
    void on_btnPolish_pressed();
    void guiderCompleteGoBuild();
    void guiderPrintResult(bool ok);
    void showCloudDownloadProgress();
    void startOpenShotPicture();
    void startCamera();
    void on_Next_clicked();
    void showGuiderStart();
    void errorKlipper(QString msg);
    void startOrcaServerAlwayOpen();
    void emitUncompressFinishedPrint(QString a, bool b, bool c, int d);
    void doSetCameraStatus(bool b);
    void emitOpenCameraError();
    void sig_insertEthernet();
    void sig_usbUnmount();
    void sig_updateLedStatus();
    void emitMemInfoMin();
    void ethNotifyEvent(QString s, dev_action_t a);
    void initClearEthStatus();
    void initFilamentDetect();
    void initLed();
    void setPrinterStatus(bool a, bool b);
    void showGuiderWidget();
    void showMainwindow();
    void startHotPlug();
    void startPolarCloud();
    void startPrinterOs();
    void startPthread();
    void sig_showHome();
    void emitErrorKlipper(QString s);
    void emitReadyKlipper();
    void emitShowLcdProtect();
    void setStateLocked(int s);
    static void *facadeOpenStreamer(void *);
    static void *facadeStopStreamer(void *);
    static void *cameraHappendError(void *);
    static void *ntpSyncThread(void *arg);
    void setPrinterStatusManager(PrinterStatusManager s);
    void closeFileListWidget();
    void closeHomeWidget();
    void showMainIcon(MainWidget w);
    void closeCloudSliceWidget();
    void closeFilamentWidget();
    void closeInfoWidget();
    void closeSettingsWidget();
    void startNtpSyncAfterNetwork();
    int doOpenCameraSync();
    void doShowOpenCameraError();
    void dialogOneButtonShow(Icon_Type t, QString s);
    void slotEndUncompress(QString a, bool b, bool c, bool d);
    void slot_ThreadM23(QString a, bool b, bool c, bool d);
    void doSetMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    MainWindow(QWidget *parent = 0);
    void setErrorCode(QString code);
    void testPrint();
    void initFanRunInfo();
    int getNozzleRightRealTemp();
    int getNozzleRightTargetTemp();
    int getWeightValue();
    int getTvocValue();
    int getBedRealTemp();
    int getBedTargetTemp();
    void mainAppFastUpdateStatus();
    void slotConnectLost();
    void doFacadeOpenFinish(bool ok);
    bool sendRtmpH264Frame(unsigned char *data, int len);
    void cameraOpFinished(bool a, bool b);
    void dialogUpdateProcess(int val);
    void slot_changePrinterName();
    void slot_getShotPictureFromFlash();
    bool getHomeCompleted();
    void doUpdateLedStatus();
    PrinterStatusManager getPrinterStatusManager();
    void updateMainwindow();
    void clearNimLog();
    void resetPrintStatus();
    void updatePrinterName();
    void getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6);
    void on_top_bed_clicked();
    void on_top_bed_pressed();
    void on_top_bed_released();
    void setPrintFileName(QString name);
    void setPrinterName();
    void actionVideoStream(std::string action);
    void checkWifiSuccess(QString ssid);
    bool syncSystemTimeByNtpClient();
    void showScanner();
    void on_build_clicked();
    void on_settings_clicked();
    void on_filament_clicked();
    void on_calibration_clicked();
    void on_info_clicked();
    void on_drop_clicked();
    void on_btnChineseTra_clicked();
    void on_btnRussian_clicked();
    void on_btnTurkish_clicked();
    void on_btnPortuguese_clicked();
    void on_btnItaliano_clicked();
    void on_btnChinese_clicked();
    void on_btnEnglish_clicked();
    void on_btnJapanese_clicked();
    void on_btnGerman_clicked();
    void on_btnFrence_clicked();
    void on_btnSpanish_clicked();
    void on_btnKorean_clicked();
    void on_btnPolish_clicked();
};

MainWindow *MainWindow::instMainWindow = 0;
namespace mqtt {
static const std::string VERSION_STR = "";
static const std::string COPYRIGHT = "";
}

// CONTEXT-ONLY (0x00044910)

extern template void std::vector<std::string>::emplace_back<std::string>(std::string &&);



// COPY-VA 0x00044910

extern template void std::vector<std::string>::emplace_back<std::string>(std::string &&);

static size_t timezoneWriteCb(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    if (!userp) return 0;
    static_cast<std::string *>(userp)->append(static_cast<char *>(contents), realsize);
    return realsize;
}


// COPY-VA 0x00044910
extern template void std::vector<std::string>::emplace_back<std::string>(std::string &&);


// COPY-VA 0x00044910
void MainWindow::mainUploadFileList() {
    if (m_appClient) {
        m_appClient->uploadFileList();
    }
}

// COPY-VA 0x00044918
void MainWindow::errorKlipper(QString msg)
{
    emitErrorKlipper(msg);
}

// COPY-VA 0x00044968
void MainWindow::doErrorKlipper(QString msg)
{
    OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
    OneLableDialog::instOneLableDialog->show();
}

// COPY-VA 0x000449dc
void MainWindow::testPrint()
{
}

// COPY-VA 0x000449e0
void MainWindow::guiderPrintResult(bool ok)
{
    ui->mainWidget->setVisible(false);
    ui->guiderWidget->setVisible(true);
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->setVisible(false);
    ui->selectLan->setVisible(false);
    ui->Next->setVisible(false);
    if (!GuiderPrintState::instGuiderPrintState) {
        GuiderPrintState::instGuiderPrintState = new GuiderPrintState(reinterpret_cast<QWidget *>(this), ok);
    }
    GuiderPrintState::instGuiderPrintState->setVisible(true);
}

// COPY-VA 0x00044a88
void MainWindow::guiderDropPrintLevel()
{
    ui->mainWidget->hide();
    ui->guiderWidget->show();
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->hide();
    ui->selectLan->hide();
    ui->Next->hide();
    if (!GuiderPrintState::instGuiderPrintState) {
        GuiderPrintState::instGuiderPrintState = new GuiderPrintState(this, false);
    }
    GuiderPrintState::instGuiderPrintState->setLabelText(tr("Guider have been completed."));
    GuiderPrintState::instGuiderPrintState->show();
}

// COPY-VA 0x00044b60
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

// COPY-VA 0x00044c74
void MainWindow::goHome() {
    if (m_serial) {
        m_serial->goHome();
    }
}

// COPY-VA 0x00044c98
void MainWindow::stopRealPthread() {
    if (m_timer) {
        m_timer->stop();
    }
}

// COPY-VA 0x00044cb0
void MainWindow::initFanRunInfo()
{
    m_fanRunInit = true;
    ffsdk::Singleton<FanRunInfo>::instance()->initFanInfo();
}

// COPY-VA 0x00044d1c
void MainWindow::setPaValue(QString pa, QString st) {
    ui->paValue->setText("PA:" + pa + " ST:" + st);
    update();
}

// COPY-VA 0x00044e48
QString MainWindow::getErrorCode()
{
    QString code;
    m_errorCodeMutex.lock();
    code = m_errorCodeStr;
    m_errorCodeMutex.unlock();
    return code;
}

// COPY-VA 0x00044e94
void MainWindow::resetIsError() {
    m_isError = false;
    m_errorCode = 0;
}

// COPY-VA 0x00044ea0
int MainWindow::setPrintTimeUsed(int sec) {
    m_printTimeUsed = sec;
    return sec;
}

// COPY-VA 0x00044ea8
void MainWindow::setPrintBuildTime(int sec) {
    m_printBuildTime = sec;
}

// COPY-VA 0x00044eb0
void MainWindow::setPrinterName() {
    std::string name = getConfigFile()->configFile()->getPrinterName();
    QFontMetrics fm(ui->printerName->font());
    QString elided = fm.elidedText(QString().fromStdString(name), Qt::ElideRight, ui->printerName->width());
    ui->printerName->setText(elided);
    if (m_serverListener != NULL) {
        m_serverListener->changePrinterName(name);
    }
    if (m_appClient != NULL) {
        m_appClient->changePrinterName();
    }
    if (MachineInfo::instMachineInfo != NULL) {
        MachineInfo::instMachineInfo->updatePrinterName();
    }
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->changePrinterName();
    }
}

// COPY-VA 0x00045024
void MainWindow::setWifiNoNetStatus(bool status)
{
    QMutexLocker locker(&m_wifiNoNetMutex);
    m_wifiNoNetStatus = status;
}

// COPY-VA 0x000450a8
bool MainWindow::getWifiNoNetStatus()
{
    QMutexLocker locker(&m_wifiNoNetMutex);
    return m_wifiNoNetStatus;
}

// COPY-VA 0x0004512c
int MainWindow::getNozzleRightRealTemp()
{
    return m_serial->getNozzleRightRealTemp();
}

// COPY-VA 0x00045134
int MainWindow::getNozzleRightTargetTemp()
{
    return m_serial->getNozzleRightTargetTemp();
}

// COPY-VA 0x0004513c
int MainWindow::getWeightValue()
{
    return m_serial->getWeightValue();
}

// COPY-VA 0x00045144
int MainWindow::getTvocValue()
{
    return m_serial->getTvocValue();
}

// COPY-VA 0x0004514c
int MainWindow::getBedRealTemp()
{
    return m_serial->getBedRealTemp();
}

// COPY-VA 0x00045154
int MainWindow::getBedTargetTemp()
{
    return m_serial->getBedTargetTemp();
}

// COPY-VA 0x0004515c
void MainWindow::mainAppFastUpdateStatus()
{
    if (m_appClient) {
        m_appClient->appFastUpdateStatus();
    }
}

// COPY-VA 0x00045168
int MainWindow::getMainMachineStatus() {
    m_statusMutex.lock();
    int st = (int)m_machineStatus;
    m_statusMutex.unlock();
    return st;
}

// COPY-VA 0x00045184
void MainWindow::setMoveMode(Move_Mode mode) {
    m_moveMutex.lock();
    m_moveMode = mode;
    m_moveMutex.unlock();
}

// COPY-VA 0x000451a4
Move_Mode MainWindow::getMoveMode() {
    m_moveMutex.lock();
    Move_Mode mode = m_moveMode;
    m_moveMutex.unlock();
    return mode;
}

// COPY-VA 0x000451c0
void MainWindow::slotConnectLost()
{
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->connectLost();
    }
}

// COPY-VA 0x000451d4
void MainWindow::slotsystemNoticeMsg(QString title, QString msg) {
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_4, title + "\n" + msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_4, title + "\n" + msg, ConfirmDialog::staticMetaObject.tr("Ok", 0), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
}

// COPY-VA 0x000453ac
void MainWindow::slotPrivateNoticeMsg(QString title, QString type, QString msg) {
    m_str_1f0 = title;
    m_str_1ec = type;
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_4, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_4, msg, tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
    connect(ConfirmDialog::instConfirmDialog, SIGNAL(sigClose()), this, SLOT(slotClose()));
}

// COPY-VA 0x000454b4
void MainWindow::slotClose() {
    disconnect(ConfirmDialog::instConfirmDialog, SIGNAL(sigClose()), this, SLOT(slotClose()));
    if (m_appClient != NULL) {
        m_appClient->updatePrivateMessage(m_str_1f0.toStdString(), m_str_1ec.toStdString());
        m_str_1f0 = "";
        m_str_1ec = "";
    }
}

// COPY-VA 0x0004561c
void MainWindow::mainStartAppClient() {
    if (m_appClient) {
        m_appClient->startAppClient();
    }
}

// COPY-VA 0x00045628
void MainWindow::mainAppCloseFromQrencode() {
    if (m_appClient) {
        m_appClient->closeFromQrencode();
    }
}

// COPY-VA 0x0004563c
void MainWindow::doMainAppDisconnectFailed() {
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->showExistOutFailed();
    }
    QString msg = tr("Unbinding failed");
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_3, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_3, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// COPY-VA 0x00045764
void MainWindow::doFacadeOpenFinish(bool ok)
{
    emitFacadeOpenFinish(ok);
}

// COPY-VA 0x00045768
bool MainWindow::sendRtmpH264Frame(unsigned char *data, int len)
{
    m_rtmpMutex.lock();
    bool ret = false;
    if (data && len > 0) {
        if (m_rtmpControl) {
            ret = m_rtmpControl->sendVideoByRtmp(data, 0, len);
        }
    }
    m_rtmpMutex.unlock();
    return ret;
}

// COPY-VA 0x000457ac
void MainWindow::cameraOpFinished(bool a, bool b)
{
    sigCameraOpFinished(a, b);
}

// COPY-VA 0x000457b0
bool MainWindow::isCameraOpBusy() {
    pthread_mutex_lock(&m_camMutex);
    bool busy = m_camBusy;
    pthread_mutex_unlock(&m_camMutex);
    return busy;
}

// COPY-VA 0x000457cc
void MainWindow::cameraOpenDelay() {
    m_cameraOpenDelay = false;
}

// COPY-VA 0x000457d4
void MainWindow::startOpenShotPicture()
{
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
}

// COPY-VA 0x0004583c
void MainWindow::startPolarCloud()
{
    m_flashClient = new FlashClient();
    m_timer = reinterpret_cast<QTimer*>(new QThread());
    m_flashClient->moveToThread(reinterpret_cast<QThread*>(m_timer));
    m_timer->start(QThread::NormalPriority);
}

// COPY-VA 0x00045888
void MainWindow::dialogUpdateProcess(int val)
{
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->setValue(val);
    }
}

// COPY-VA 0x0004589c
void MainWindow::slot_changePrinterName()
{
    instMainWindow->setPrinterName();
}

// COPY-VA 0x000458ac
void MainWindow::hideDynamicWaitingDialog() {
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
    }
}

// COPY-VA 0x000458c4
void MainWindow::setLocalPrintJobId(std::string jobId)
{
    if (m_flashClient) {
        m_flashClient->setPolarPrinterJobId(jobId);
    }
}

// COPY-VA 0x00045948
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

// COPY-VA 0x00045ec4
void MainWindow::printerOSAllocRegCodeSuccessful() {
    std::string code = getConfigFile()->configFile()->getPrinterOsCode();
    QString text = tr("Please re-register the printer\nwith the registration code:") + "\n" + QString().fromStdString(code);
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_2, text);
        ConfirmDialog::instConfirmDialog->show();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_2, text, ConfirmDialog::staticMetaObject.tr("Ok", 0), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
}

// COPY-VA 0x000460a0
void MainWindow::showCloudDownloadProgress()
{
    int progress = 0;
    if (m_orcaDownloading) {
        m_appClient->getCurrentDownloadProgress(progress);
        if (m_cloudProgressCount > progress)
            return;
        m_cloudProgressCount = progress;
    } else if (m_orcaDownloading) {
        m_orcaServer->getCurrentDownloadProgress(progress);
        if (m_cloudProgressCount > progress)
            return;
        m_cloudProgressCount = progress;
    } else if (m_cloudProgressCount == 1) {
        m_flashClient->getCurrentDownloadProgress(progress);
        if (m_cloudProgressCount > progress)
            return;
        m_cloudProgressCount = progress;
    } else if (m_cloudProgressCount == 3) {
        m_flashClient->getCurrentDownloadProgress(progress);
        if (m_cloudProgressCount > progress)
            return;
        m_cloudProgressCount = progress;
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->setValue(m_cloudProgressCount);
    }
}

// COPY-VA 0x00046138
void MainWindow::mainClearAppJobId() {
    if (m_appClient) {
        m_appClient->clearJobId();
    }
}

// COPY-VA 0x00046144
void MainWindow::slot_getShotPictureFromFlash()
{
}

// COPY-VA 0x00046148
bool MainWindow::getHomeCompleted()
{
    pthread_mutex_lock(&m_homeMutex);
    bool ret = m_serial->getHomedStatus();
    pthread_mutex_unlock(&m_homeMutex);
    return ret;
}

// COPY-VA 0x00046168
void MainWindow::doUpdateLedStatus()
{
    if (Home::instHome) {
        Home::instHome->updateLedStatus();
    }
    if (Print::instPrint) {
        static_cast<Home *>(Print::instPrint)->updateLedStatus();
    }
}

// COPY-VA 0x00046190
bool MainWindow::getOpenLed() {
    pthread_mutex_lock(&m_ledMutex);
    bool open = m_openLed;
    pthread_mutex_unlock(&m_ledMutex);
    return open;
}

// COPY-VA 0x000461ac
void MainWindow::setNetworkType(NetworkType t) {
    pthread_mutex_lock(&m_netMutex);
    m_networkType = t;
    pthread_mutex_unlock(&m_netMutex);
}

// COPY-VA 0x000461cc
NetworkType MainWindow::getNetworkType() {
    pthread_mutex_lock(&m_netMutex);
    NetworkType t = m_networkType;
    pthread_mutex_unlock(&m_netMutex);
    return t;
}

// COPY-VA 0x000461e8
PrinterStatusManager MainWindow::getPrinterStatusManager()
{
    pthread_mutex_lock(&m_psMutex);
    PrinterStatusManager ret = m_printerStatusManager;
    pthread_mutex_unlock(&m_psMutex);
    return ret;
}

// COPY-VA 0x00046204
void MainWindow::mainClostHostpod()
{
    pthread_mutex_lock(&m_ipMutex);
    m_networkIp = "";
    m_networkType = NETWORK_TYPE_0;
    ui->paValue->setText(m_networkIp);
    pthread_mutex_unlock(&m_ipMutex);
}

// COPY-VA 0x0004626c
void MainWindow::setMainJustNetworkIp(std::string ip)
{
    QString str;
    m_networkIp = str.fromStdString(ip);
}

// COPY-VA 0x000462ec
QString MainWindow::getMainNetworkIp()
{
    QString ip;
    pthread_mutex_lock(&m_ipMutex);
    ip = m_networkIp;
    pthread_mutex_unlock(&m_ipMutex);
    return ip;
}

// COPY-VA 0x00046338
bool MainWindow::getNetworkConnectStatus()
{
    QString ip = getMainNetworkIp().trimmed();
    return !ip.isEmpty() && ip != "192.168.0.240";
}

// COPY-VA 0x00046418
void MainWindow::doRetryTimes(int times)
{
    ui->pushButton->setText(QString().number(times));
    if (!getMainNetworkIp().isEmpty()) {
        if (m_appClient) {
            m_appClient->appStartRegister();
        }
    }
}

// COPY-VA 0x000464d4
void MainWindow::setExtruderType(ExtruderType t) {
    pthread_mutex_lock(&m_extMutex);
    m_extruderType = t;
    pthread_mutex_unlock(&m_extMutex);
}

// COPY-VA 0x000464f4
void MainWindow::updateMainwindow()
{
}

// COPY-VA 0x000464f8
void MainWindow::doDebugMemInfo(int mem)
{
    ui->memInfo->setText(QString().number(mem));
}

// COPY-VA 0x00046580
void MainWindow::clearNimLog()
{
    if (!Print::instPrint) {
        system("/opt/freecach.sh");
    }
}

// COPY-VA 0x0004659c
void MainWindow::resetPrintStatus()
{
    m_printStatus = false;
}

// COPY-VA 0x000465a4
void MainWindow::updatePrinterName()
{
}

// COPY-VA 0x000465a8
void MainWindow::setOperationFilament(bool v) {
    m_opFilament = v;
}

// COPY-VA 0x000465c0
void MainWindow::getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6)
{
    b1 = ui->home->isEnabled();
    b2 = ui->build->isEnabled();
    b3 = ui->settings->isEnabled();
    b4 = ui->filament->isEnabled();
    b5 = ui->calibration->isEnabled();
    b6 = ui->info->isEnabled();
}

// COPY-VA 0x0004664c
void MainWindow::on_top_bed_clicked()
{
}

// COPY-VA 0x00046650
void MainWindow::on_top_bed_pressed()
{
}

// COPY-VA 0x00046654
void MainWindow::on_top_bed_released()
{
}

// COPY-ADDR: FIRMWAREEXE 0x00046658
// COPY-SYM: _ZN10MainWindow18guiderInitLanguageEv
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

// COPY-VA 0x00046b6c
void MainWindow::showGuiderWidget()
{
    ui->mainWidget->setVisible(false);
    ui->guiderWidget->setVisible(true);
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->setVisible(false);
    ui->selectLan->setVisible(true);
    ui->Next->setVisible(true);
    guiderInitLanguage();
    update();
}

// COPY-VA 0x00046bec
void MainWindow::on_btnChinese_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x00046e0c
void MainWindow::on_btnEnglish_pressed()
{
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnEnglish->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004702c
void MainWindow::on_btnJapanese_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004724c
void MainWindow::on_btnGerman_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004746c
void MainWindow::on_btnFrence_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004768c
void MainWindow::on_btnSpanish_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x000478ac
void MainWindow::on_btnKorean_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x00047acc
void MainWindow::on_btnItaliano_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x00047cec
void MainWindow::on_btnPortuguese_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x00047f0c
void MainWindow::on_btnTurkish_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004812c
void MainWindow::on_btnRussian_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004834c
void MainWindow::on_btnChineseTra_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// COPY-VA 0x0004856c
void MainWindow::on_btnPolish_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_BLUE);
}

// COPY-VA 0x0004878c
void MainWindow::on_Next_clicked()
{
    ui->guiderWidget->setVisible(false);
    ui->drop->setVisible(false); // +0x44 "drop" (was btnSkip44)
    ui->selectLan->setVisible(false);
    ui->Next->setVisible(false);
    QTimer::singleShot(10, this, "1showGuiderStart()");
    update();
}

// COPY-VA 0x000487e4
void MainWindow::showGuiderStart()
{
    if (!GuiderStart::instGuiderStart)
        GuiderStart::instGuiderStart = new GuiderStart(0);
    GuiderStart::instGuiderStart->setVisible(true);
}

// COPY-VA 0x00048820
void MainWindow::doGuiderTranlate()
{
    ui->selectLan->setText(tr("Select the language"));
    ui->drop->setText(tr("Skip"));
    ui->Next->setText(tr("Next"));
}

// COPY-VA 0x00048900
void MainWindow::on_paValue_clicked() {
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying config,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying config,please wait..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    curl_global_cleanup();
    curl_global_init(3);
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = NULL;
    }
    repaint();
    QCoreApplication::processEvents();
}

// COPY-VA 0x000489f0
void MainWindow::mainDoCircleFanControl(std::string internal, std::string external) {
    if (internal == "open") {
        getConfigFile()->configFile()->setInternalFilter(true);
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->openInternalLoopFan();
    }
    if (external == "open") {
        getConfigFile()->configFile()->setInternalFilter(false);
        getConfigFile()->configFile()->setExternalFilter(true);
        m_serial->openExternalLoopFan();
    }
    if (internal == "close" && external == "close") {
        getConfigFile()->configFile()->setInternalFilter(false);
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->closeLoopFan();
    }
    if (Settings::instSettings != NULL) {
        Settings::instSettings->appDoCircleFanControl(internal, external);
    }
}

// COPY-VA 0x00048b34
QString MainWindow::getPrintFileName()
{
    QString name;
    m_fileNameMutex.lock();
    name = m_printFileName;
    m_fileNameMutex.unlock();
    return name;
}

// COPY-VA 0x00048b80
void MainWindow::setPrintFileName(QString name)
{
    m_fileNameMutex.lock();
    m_printFileName = name;
    m_fileNameMutex.unlock();
}

// COPY-VA 0x00048ba4
QString MainWindow::getLatestVersionNumber(QString &dirPath)
{
    QString latest("1.0.0");
    QDir dir(dirPath);
    if (dir.exists()) {
        dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
        const QStringList entries = dir.entryList();
        const int count = entries.size();
        for (int i = 0; i < count; ++i) {
            const QString name = entries.at(i);
            if (name.count(".") != 2)
                continue;
            const int current = latest.section(".", 0, 0).toInt() * 100
                + latest.section(".", 1, 1).toInt() * 10
                + latest.section(".", 2, 2).toInt();
            const int candidate = name.section(".", 0, 0).toInt() * 100
                + name.section(".", 1, 1).toInt() * 10
                + name.section(".", 2, 2).toInt();
            if (current < candidate)
                latest = name;
        }
    }
    return latest;
}

// COPY-VA 0x00048ee8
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

// COPY-VA 0x0004914c
void MainWindow::firstMainShow()
{
    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Initialization..."), 0);
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();

    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadCheckKlipperStart, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << "firstMainShow" << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// COPY-VA 0x00049280
bool MainWindow::detectMcu() {
    std::string cmd = "/bin/ls /dev/tty*board";
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        return true;
    }
    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            return false;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);
    QString out = QString().fromStdString(result);
    qDebug() << __FUNCTION__ << out;
    bool ret = false;
    if (out.contains("ttyboard") && out.contains("ttyeboard")) {
        ret = true;
    }
    return ret;
}

// COPY-VA 0x00049494
bool MainWindow::detectTmpPrinter() {
    std::string cmd = "/bin/ls /tmp/printer";
    FILE *fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        return true;
    }
    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            return false;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);
    QString out = QString().fromStdString(result);
    qDebug() << __FUNCTION__ << out;
    bool ret = false;
    if (out.contains("printer")) {
        ret = true;
    }
    return ret;
}

// COPY-VA 0x00049674
void MainWindow::readyKlipper()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    emitReadyKlipper();
}

// COPY-VA 0x00049764
void MainWindow::doReadyKlipper()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_readyKlipperFlag = 0;
    m_serial = SerialObject::getInstance("/tmp/printer", 202);
    QTimer::singleShot(1000, this, SLOT(checkSendCmd()));
}

// COPY-VA 0x00049840
void MainWindow::lowerLcdDisplay()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    emitShowLcdProtect();
}

// COPY-VA 0x00049910
void MainWindow::showLcdProtect()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (getConfigFile()->configFile()->getLcdProtect()) {
        if (!LcdProtect::instLcdProtect) {
            LcdProtect::instLcdProtect = new LcdProtect(this);
            LcdProtect::instLcdProtect->setWindowModality(Qt::WindowModal);
            LcdProtect::instLcdProtect->setModal(true);
            LcdProtect::instLcdProtect->show();
            QCoreApplication::processEvents();
        }
    } else {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "lcd protect close";
    }
}

// COPY-VA 0x00049a4c
void MainWindow::higherLcdDisplay()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// COPY-VA 0x00049b14
void MainWindow::doPowerOff()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    QString tip = tr("Do you want to turn off the printer ?");
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->setLabelText(tip);
    } else {
        SelectDialog::instSelectDialog = new SelectDialog(Icon_Type_1, tip, SelectDialog::tr("Yes"), SelectDialog::tr("No"), 0);
    }
    int ret = SelectDialog::instSelectDialog->exec();
    QCoreApplication::processEvents();
    if (ret == 1) {
        m_serial->sendGcodeCmd("SET_PIN PIN=power_off VALUE=0", true, APIType_0, false, false);
    }
}

// COPY-VA 0x00049d04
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

// COPY-VA 0x0004a540
void MainWindow::initTimer()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
    ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
    ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
    ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
    ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
    ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateStatusBarInfo()));
    m_timer->start(1000);
    m_cloudProgressTimer = new QTimer(this);
    connect(m_cloudProgressTimer, SIGNAL(timeout()), this, SLOT(showCloudDownloadProgress()));
    m_cloudProgressTimer->stop();
    m_serial->startM105();
    QTimer::singleShot(1000, this, SLOT(startCamera()));
    connect(this, SIGNAL(guiderTranlate()), this, SLOT(doGuiderTranlate()));
}

// COPY-VA 0x0004a774
void MainWindow::initFilamentDetect()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        m_serial->setRightFilamentDetect(true);
    } else {
        m_serial->setRightFilamentDetect(false);
    }
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0", true, APIType_0, false, false);
}

// COPY-VA 0x0004a884
void MainWindow::initClearEthStatus()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (ethInsertStatus()) {
        qDebug() << "../source/mainWindow.cpp" << __func__;
        system("killall udhcpc");
        system("ifconfig eth0 down");
        sleep(1);
        system("ifconfig eth0 up");
        sleep(1);
        system("ipaddr flush dev eth0");
        sleep(1);
    }
    system("rm /data/camera/*.jpg");
}

// COPY-VA 0x0004a9b0
void MainWindow::initSerialObject()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_isError = false;
    m_errorCode = 0;
    m_serial->connectRecv();
    m_serial->startRecvPthread();
    m_serial->sendGcodeCmd("", true, APIType_1, false, false);
    m_serial->initPrinterFan();
    connect(m_serial, SIGNAL(showSerialError(QString,QString,bool)), this, SLOT(doShowSerialError(QString,QString,bool)));
    connect(m_serial, SIGNAL(powerOff()), this, SLOT(doPowerOff()));
    connect(m_serial, SIGNAL(getPaValue(QString,QString)), this, SLOT(setPaValue(QString,QString)));
}

// COPY-VA 0x0004aae8
void MainWindow::setErrorCode(QString code)
{
    m_errorCodeMutex.lock();
    qDebug() << __func__ << "code: " << code;
    m_errorCodeStr = code;
    m_errorCodeMutex.unlock();
}

// COPY-VA 0x0004abac
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui_MainWindow)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    ui->setupUi(this);
    move(0, 0);
    curl_global_init(3);
    restartWifiDevice();
    Home::instHome = nullptr;

    m_orcaServer = nullptr;
    m_appClient = nullptr;
    m_flashClient = 0;
    m_rtmpControl = 0;
    m_field194 = false;
    m_cameraOpenDelay = false;
    m_camBusy = false;
    m_cloudProgressVisible = false;
    m_orcaDownloading = false;
    m_wifi_disconnect = false;
    m_wifiNoNetStatus = false;
    m_wanBindFlag = false;
    m_videoOpen = false;
    m_readyKlipperFlag = 0;
    m_isRecoveryPrint = false;
    readyFlag.store(false);
    m_opFilament = false;
    m_cameraExist = true;
    m_printFileName = "";
    m_str_1ec = "";
    m_str_1f0 = "";
    m_ntpThread = 0;
    m_ntpSyncStarted = false;
    pad5d2[0] = 0;
    m_streamAddr = "";
    m_hlsStreamAddr = "";
    m_pushUrl = "";

    ui->widgetbar->hide();
    ui->widgetBtn->hide();
    ui->drop->hide();
    if (getConfigFile()->configFile()->getGuideStatus()) {
        getConfigFile()->configFile()->setWifiHotspotStatus(false);
        getConfigFile()->configFile()->setWifiStationStatus(false);
        getConfigFile()->configFile()->setEthernetStatus(false);
    }
    ui->pushButton->setText("0");
    ui->pushButton->hide();
    ui->paValue->hide();
    ui->memInfo->hide();

    if (QFile("/usr/sbin/telnetd").exists())
        std::system("mv /usr/sbin/telnetd /usr/sbin/myBin");
    sync();
    setErrorCode("");
    m_machineStatus = static_cast<Machine_Status>(0);
    m_lcdDisplay.initLcdDisplay();
    m_lcdDisplay.setLcdDisplayLevel(0);
    buzzerPlay *buzzer = buzzerPlay::getInstance("pwm6");
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzer->start();
        buzzer->play(buzzerPlay::StartupTune);
    }
    const QString name = QString().fromStdString(getConfigFile()->configFile()->getPrinterName());
    if (name.contains("Creator"))
        getConfigFile()->configFile()->setPrinterName("Adventurer 5M Pro");

    std::system("rm /root/*.png");
    std::system("rm /root/*.jpg");
    std::system("rm /root/*.bmp");
    std::system("rm /data/logFiles/meminfo.log.main.*");
    std::system("rm /data/logFiles/meminfo.log.timeout.*");
    std::system("rm /data/logFiles/dmesg.log.main.*");
    std::system("rm /data/logFiles/dmesg.log.timeout.*");

    m_videoTimer = new QTimer(nullptr);
    connect(m_videoTimer, SIGNAL(timeout()), this, SLOT(doVideoTimeOut()));
    m_videoTimer->stop();
    m_videoTimeCount = 0;
    connect(reinterpret_cast<QObject *>(ffsdk::Singleton<CameraFacade>::instance()),
            SIGNAL(sig_mainCameraStatus(bool)), this, SLOT(doSetCameraStatus(bool)));
    connect(reinterpret_cast<QObject *>(ffsdk::Singleton<CameraFacade>::instance()),
            SIGNAL(sig_cameraHappendError()), this, SLOT(doCameraErrorReopen()));
    connect(this, SIGNAL(emitReadyKlipper()), this, SLOT(doReadyKlipper()));
    connect(this, SIGNAL(emitErrorKlipper(QString)), this, SLOT(doErrorKlipper(QString)));
    connect(this, SIGNAL(emitFacadeOpenFinish(bool)), this, SLOT(slotFacadeOpenFinish(bool)));
    connect(this, SIGNAL(emitOpenCameraError()), this, SLOT(doShowOpenCameraError()));
    connect(this, SIGNAL(sig_updateLedStatus()), this, SLOT(doUpdateLedStatus()));
    connect(this, SIGNAL(emitMemInfoMin()), this, SLOT(doMemInfoMin()));
    connect(this, SIGNAL(emitDebugMemInfo(int)), this, SLOT(doDebugMemInfo(int)));
    connect(this, SIGNAL(emitShowLcdProtect()), this, SLOT(showLcdProtect()));
    QTimer::singleShot(50, this, SLOT(showScanner()));
}

// COPY-VA 0x0004b484
void MainWindow::doShowSerialError(QString msg, QString code, bool force) {
    qDebug() << __FUNCTION__ << "error: " << msg << " m_isError: " << m_isError << " m_errorCode:" << m_errorCode;
    if (m_isError) {
        return;
    }
    if (Print::instPrint != NULL) {
        if (!force && code == "E0011") {
            m_errorCode++;
            if (m_errorCode <= 4) {
                return;
            }
        }
        m_isError = true;
        m_errorCode = 0;
        setErrorCode(code);
        QString text = msg;
        if (ErrorDialog::instErrorDialog == NULL) {
            ErrorDialog::instErrorDialog = new ErrorDialog(Icon_Type_1, text, MainWindow::staticMetaObject.tr("Ok", 0));
        } else {
            ErrorDialog::instErrorDialog->setLabelText(Icon_Type_1, text);
        }
        ErrorDialog::instErrorDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        if (Print::instPrint != NULL) {
            sig_errorCancelPrint();
        }
    }
}

// COPY-VA 0x0004b754
int MainWindow::setprintFileIsGxFile(bool isGx) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << isGx;
    m_printStatus = isGx;
    return 0;
}

// COPY-VA 0x0004b854
int MainWindow::setPrintProgressValue(float value) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << value;
    m_printBuildTime = value;
    return 0;
}

// COPY-VA 0x0004b944
int MainWindow::setPrintFilamentStatus(bool status) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << status;
    m_printStatus = status;
    return 0;
}

// COPY-VA 0x0004ba48
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
             << "m_wifi_disconnect: " << m_wifi_disconnect;
}

// COPY-VA 0x0004bb60
void MainWindow::connectWifiFailed(QString ssid) {
    qDebug() << __FUNCTION__ << "ssid: " << ssid;
    m_wifi_disconnect = 0;
    m_networkIp = "";
    m_wifi_disconnect = false;
    setWifiNoNetStatus(false);
    if (NetworkWifi::instNetworkWifi != NULL) {
        NetworkWifi::instNetworkWifi->changeUIForWIFIConnectFailed(ssid);
    }
    if (GuiderWifi::instGuiderWifi != NULL) {
        GuiderWifi::instGuiderWifi->changeUIForWIFIConnectFailed(ssid);
    }
}

// COPY-VA 0x0004bca8
void MainWindow::setMainMachineStatus(Machine_Status status) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_statusMutex.lock();
    m_machineStatus = status;
    if (m_appClient != NULL) {
        m_appClient->appFastUpdateStatus();
    }
    m_statusMutex.unlock();
}

// COPY-VA 0x0004bd98
void MainWindow::setPrinterStatus(bool busy, bool paused)
{
    if (busy) {
        instMainWindow->setStateLocked(2);
        if (paused) {
            instMainWindow->setMainMachineStatus(Machine_Status_10);
        } else {
            instMainWindow->setMainMachineStatus(Machine_Status_1);
        }
        instMainWindow->m_flashClient->setPrinterBusy();
        instMainWindow->m_flashClient->sendPauseStatus();
    } else {
        instMainWindow->setMainMachineStatus(Machine_Status_Idle);
        instMainWindow->setStateLocked(0);
        instMainWindow->m_flashClient->setPrinterReady();
        instMainWindow->m_flashClient->sendIdleStatus();
    }
}

// COPY-VA 0x0004be28
void MainWindow::startHotPlug()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_hotPlug = new HotPlug(0);
    connect(m_hotPlug, SIGNAL(usbNotifyEvent(QString, dev_action_t, QString)),
            this, SLOT(slot_usbNotifyEvent(QString, dev_action_t, QString)));
    connect(m_hotPlug, SIGNAL(cameraNotifyEvent(dev_action_t)),
            this, SLOT(slot_cameraNotifyEvent(dev_action_t)));
    m_hotPlug->start();
    connect(this, SIGNAL(ethNotifyEvent(QString, dev_action_t)),
            this, SLOT(slot_ethNotifyEvent(QString, dev_action_t)));
}

// COPY-VA 0x0004bf20
void MainWindow::startFlashPrint() {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    struct in_addr addr;
    addr.s_addr = INADDR_ANY;
    std::string ip(inet_ntoa(addr));
    qDebug("ip = %s\n", ip.c_str());
    m_serverListener = new ServerListener(); // ffsdk::NetworkServer(ip, 8899, false, 4096)
    if (m_serverListener->start() != 0) {
        qCritical("start network server fail!\n");
    }
    m_serverListener = new ServerListener();
    connect(m_serverListener, SIGNAL(sig_cloudDownloadProgressClose()),
            this, SLOT(cloudProgressClose()));
    connect(m_serverListener, SIGNAL(sig_fileTransferProcessUpdated(int)),
            this, SLOT(dialogUpdateProcess(int)));
    connect(m_serverListener, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
            this, SLOT(cloudProgressShow(QString,QString,bool)));
    connect(m_serverListener, SIGNAL(sig_dialogOneButtonShow(Icon_Type,QString)),
            this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
    connect(m_serverListener, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
            this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
    connect(m_serverListener, SIGNAL(sig_M601()),
            this, SLOT(slot_connected()));
    connect(m_serverListener, SIGNAL(sig_M602()),
            this, SLOT(slot_disconnected()));
    connect(m_serverListener, SIGNAL(sig_changePrinterName()),
            this, SLOT(slot_changePrinterName()));
    m_serverListener->setListener(m_serverListener);
    sleep(3);
}

// COPY-VA 0x0004c14c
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

// COPY-VA 0x0004c7f8
// ADDRESS: FIRMWAREEXE 0x0004c7f8
// SYMBOL: _ZN10MainWindow10mcuVersionEv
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

// COPY-VA 0x0004ccd4
// ADDRESS: FIRMWAREEXE 0x0004ccd4
// SYMBOL: _ZN10MainWindow8startAppEv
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

// COPY-VA 0x0004d6d0
void MainWindow::doMainFlashMachineInfo()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (MachineInfo::instMachineInfo) {
        MachineInfo::instMachineInfo->updatePowerOff();
    }
}

// COPY-VA 0x0004d7a8
void MainWindow::doChangeUserName()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (m_appClient->getAppConnection()) {
        if (QrencodeApp::instQrencodeApp) {
            QrencodeApp::instQrencodeApp->showUserName(true);
        }
        if (GuiderQrencode::instGuiderQrencode) {
            GuiderQrencode::instGuiderQrencode->showUserName(true);
        }
    } else {
        qWarning() << "../source/mainWindow.cpp" << __func__ << " disconnect appclient";
    }
}

// COPY-VA 0x0004d8bc
void MainWindow::doChangeUserThum()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (m_appClient->getAppConnection()) {
        if (QrencodeApp::instQrencodeApp) {
            QrencodeApp::instQrencodeApp->showUserThum(true);
        }
        if (GuiderQrencode::instGuiderQrencode) {
            GuiderQrencode::instGuiderQrencode->showUserThum(true);
        }
    } else {
        qWarning() << "../source/mainWindow.cpp" << __func__ << " disconnect appclient";
    }
}

// COPY-VA 0x0004d9d0
void MainWindow::doClearUserThum()
{
    // Stock: QDebug << QLatin1String(__func__) << 1672 (Stream.type
    // +0x10 = 0, alloc +0xc = 1, size +0x10-file slot = 0); the
    // __func__ conversion via fromAscii is the only QString temp,
    // with no "../source/mainWindow.cpp" literal in this body.
    qDebug() << QLatin1String(__func__) << 1672;
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->clearUserThum();
    }
}

// COPY-VA 0x0004daa8
void MainWindow::doRegTimeOut()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (GuiderQrencode::instGuiderQrencode) {
        GuiderQrencode::instGuiderQrencode->registerTimeOut();
    }
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->registerTimeOut();
    }
    m_wanBindFlag = false;
}

// COPY-VA 0x0004db98
void MainWindow::doExistOut() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (!getConfigFile()->configFile()->getUserName().empty()) {
        getConfigFile()->configFile()->setUserInfo("", "");
    }
    if (m_serverListener != NULL) {
        m_serverListener->setBindStatus(0);
    }
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->showExistOut();
    }
    if (GuiderQrencode::instGuiderQrencode != NULL) {
        GuiderQrencode::instGuiderQrencode->showExistOut();
    }
    if (m_appClient != NULL && m_appClient->m_domainMgr != NULL) {
        m_appClient->m_domainMgr->requestRefreshNow();
    }
}

// COPY-VA 0x0004dd30
void MainWindow::startOrcaServerAlwayOpen()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_orcaMutex.lock();
    if (m_orcaServer) {
        disconnect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
                   this, SLOT(orcaStartDownload(QString,QString,bool)));
        disconnect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressClose()),
                   this, SLOT(cloudProgressClose()));
        disconnect(m_orcaServer, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
                   this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
        disconnect(m_orcaServer, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)),
                   this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
        disconnect(m_orcaServer, SIGNAL(sig_notifyWanBind()),
                   this, SLOT(doNotifyWanBind()));
        if (Print::instPrint) {
            static_cast<Home *>(Print::instPrint)->updateLedStatus(); // connectOrcaServer
        }
        m_orcaServer->stopServer();
        delete m_orcaServer;
        m_orcaServer = 0;
    }
    m_orcaMutex.unlock();
    QTimer::singleShot(1000, this, SLOT(doStartOrcaServer()));
}

// COPY-VA 0x0004de84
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

// COPY-VA 0x0004e04c
void MainWindow::delayNotifyWanBind()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (!m_appClient->getAppConnection()) {
        if (m_appClient) {
            m_appClient->appStartRegister();
        }
    }
}

// COPY-VA 0x0004e12c
void MainWindow::doMainNimLoginFailed()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (m_wanBindFlag) {
        AppClient *client = m_appClient;
        m_wanBindFlag = false;
        if (client) {
            client->appStartRegister();
        }
    }
}

// COPY-VA 0x0004e20c
void MainWindow::doMainNimConnected()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_wanBindFlag = false;
    if (getConfigFile()->configFile()->getCheckAppFrist()) {
        getConfigFile()->configFile()->setCheckAppFrist(false);
    }
}

// COPY-VA 0x0004e2b0
void MainWindow::doStartOrcaServer() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_orcaMutex.lock();
    QString ip = getMainNetworkIp();
    if (!ip.isEmpty()) {
        m_orcaServer = new OrcaServer();
        m_orcaServer->setLanMode(getConfigFile()->configFile()->getLanModeStatus());
        m_orcaServer->initIPAddress(ip);
        m_orcaServer->startOrcaServer();
        connect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
                this, SLOT(orcaStartDownload(QString,QString,bool)));
        connect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressClose()),
                this, SLOT(cloudProgressClose()));
        connect(m_orcaServer, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)),
                this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
        connect(m_orcaServer, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
                this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
        connect(m_orcaServer, SIGNAL(sig_notifyWanBind()),
                this, SLOT(doNotifyWanBind()));
        if (Print::instPrint != NULL) {
            static_cast<Home *>(Print::instPrint)->updateLedStatus(); // connectOrcaServer
        }
    }
    m_orcaMutex.unlock();
}

// COPY-VA 0x0004e470
void MainWindow::orcaStartDownload(QString a, QString b, bool startTimer) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress == NULL && getNetworkConnectStatus() != 0) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(a, b, NULL);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        m_cloudProgressVisible = 0;
        m_cloudProgressVisible = false;
        m_orcaDownloading = true;
        if (startTimer && !m_cloudProgressTimer->isActive()) {
            m_cloudProgressTimer->start(1000);
        }
    }
}

// COPY-VA 0x0004e5c8
void MainWindow::stopOrcaServer()
{
    qDebug() << __func__ << 1901;
    if (m_appClient) {
        m_appClient->appStartRegister();
    }
    bool lanMode = getConfigFile()->configFile()->getLanModeStatus();
    if (m_orcaServer) {
        m_orcaServer->setLanMode(lanMode);
    } else {
        qDebug() << __func__ << 1907 << " no m_orcaServer";
    }
}

// COPY-VA 0x0004e6f0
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
        char c = response[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '/' || c == '_' || c == '-')) {
#line 1980
            qDebug() << __FUNCTION__ << __LINE__ << "invalid timezone:" << QString::fromStdString(response);
            return "";
        }
    }

#line 1985
    qDebug() << __FUNCTION__ << __LINE__ << "detected timezone:" << QString::fromStdString(response);
    return response;
}

// COPY-VA 0x0004ea40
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

// COPY-VA 0x0004edd4
bool MainWindow::syncSystemTimeByNtpClient()
{
    int attempt = 0;
    do {
        qDebug() << "\n======== NTP 对时 第" << ++attempt << "次尝试 ========";
        const QDateTime before = QDateTime::currentDateTime();
        qDebug() << "对时前:" << before.toString("yyyy-MM-dd hh:mm:ss");
        std::system("/opt/ntpclient -s -h pool.ntp.org -p 123");
        sleep(1);
        const QDateTime after = QDateTime::currentDateTime();
        qDebug() << "对时后:" << after.toString("yyyy-MM-dd hh:mm:ss");

        if (after.isValid() && after.date().year() >= 2021) {
            qDebug() << "✅ NTP 对时【真正成功】！";
            if (!pad5d2[0]) {
                const std::string timezone = getUrlTimezone();
                if (!timezone.empty()) {
                    if (setSystemTimezone(timezone)) {
                        pad5d2[0] = true;
                        qDebug() << __func__ << 2062 << "timezone set success:" << QString::fromStdString(timezone);
                    } else {
                        qDebug() << __func__ << 2064 << "timezone set failed:" << QString::fromStdString(timezone);
                    }
                } else {
                    qDebug() << __func__ << 2067 << "get timezone from ipinfo failed";
                }
            }
            return true;
        }

        qDebug() << "❌ 本次失败，等待重试...";
        usleep(2000000);
    } while (attempt != 5);

    qDebug() << "\n❌ NTP 全部" << 5 << "次重试均失败！";
    return false;
}

// COPY-VA 0x0004f280
void *MainWindow::ntpSyncThread(void *arg)
{
    MainWindow *self = static_cast<MainWindow *>(arg);
    if (!self) {
        qCritical() << __func__ << 2091 << "self is NULL";
        return 0;
    }
    bool ok = self->syncSystemTimeByNtpClient();
    qDebug() << __func__ << 2095 << "ntp sync result:" << ok;
    return 0;
}

// COPY-VA 0x0004f3cc
void MainWindow::startNtpSyncAfterNetwork()
{
    if (m_ntpSyncStarted) {
        return;
    }
    m_ntpSyncStarted = true;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&m_ntpThread, &attr, ntpSyncThread, this) != 0) {
        qCritical() << __func__ << 2115 << "create ntp sync pthread error";
        m_ntpSyncStarted = false;
    }
    pthread_attr_destroy(&attr);
}

// COPY-VA 0x0004f4b4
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

// COPY-VA 0x0004fad0
void MainWindow::ensureAiliLiveStarted() {
    QMutexLocker locker(&m_ailiMutex);
    bool empty = m_pushUrl.isEmpty();
    locker.unlock();
    if (empty) {
#line 2154
        qDebug() << __FUNCTION__ << __LINE__ << "push url empty, start aili live";
        startAiliLive();
    } else {
#line 2157
        qDebug() << __FUNCTION__ << __LINE__ << "push url already exist";
    }
    if (m_appClient != NULL) {
        m_appClient->appStartRegister();
    }
}

// COPY-VA 0x0004fc84
void MainWindow::openVideoStream()
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    size_t stacksize;
    if (pthread_create(&pid, &attr, facadeOpenStreamer, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
}

// COPY-VA 0x0004fd50
void MainWindow::slotFacadeOpenFinish(bool isCnt)
{
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isCnt: " << isCnt;
    m_videoTimer->stop();
    m_videoTimeCount = 0;
    if (isCnt && !m_videoTimer->isActive()) {
        m_videoTimer->start(1000);
    }
}

// COPY-VA 0x0004fe30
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

// COPY-VA 0x000502e0
void MainWindow::closeVideoStream()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_videoTimer->stop();
    m_videoTimeCount = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    size_t stacksize;
    if (pthread_create(&pid, &attr, facadeStopStreamer, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
}

// COPY-VA 0x00050424
void MainWindow::actionVideoStream(std::string action)
{
    if (action == "open") {
        if (!m_videoOpen) {
            openVideoStream();
        }
    } else if (action == "close") {
        closeVideoStream();
    }
}

// COPY-VA 0x00050468
void MainWindow::mainCloseAppClient(bool notNetwork) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    m_wanBindFlag = false;
    if (m_videoOpen) {
        closeVideoStream();
    }
    if (m_appClient != NULL) {
        m_appClient->nimStopFromMain(notNetwork);
    }
}

// COPY-VA 0x00050558
void MainWindow::setMainNetworkIp(std::string ip) {
    pthread_mutex_lock(&m_ipMutex);
    pthread_mutex_lock(&m_netMutex);
    int val = m_wifiFailCount;
    pthread_mutex_unlock(&m_netMutex);
    if (val == 1 || val == 3) {
        if (m_serverListener != NULL) {
            m_serverListener->startMultiCase("wlan0");
        }
    } else if (val == 2) {
        if (m_serverListener != NULL) {
            m_serverListener->startMultiCase("eth0");
        }
    } else if (val == 4) {
        if (m_serverListener != NULL) {
            m_serverListener->startMultiCase("eth0");
        }
    } else if (val == 0) {
        m_networkIp = "";
        if (m_serverListener != NULL) {
            m_serverListener->stopMultiCase();
        }
    }
    m_networkIp = QString().fromStdString(ip);
    ui->memInfo->setText(m_networkIp);
    if (!m_networkIp.isEmpty()) {
        startOrcaServerAlwayOpen();
    }
    if (m_networkIp.isEmpty() || m_networkIp == "192.168.0.240") {
        mainCloseAppClient(true);
    }
    pthread_mutex_unlock(&m_ipMutex);
}

// COPY-VA 0x00050788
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
    m_field1c4 = 0.0f;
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

// COPY-VA 0x00051358
void MainWindow::connectWifiDisconnect(QString ssid) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "SSID: " << ssid;
    m_wifi_disconnect = 0;
    pthread_mutex_lock(&m_netMutex);
    m_wifiFailCount = 0;
    pthread_mutex_unlock(&m_netMutex);
    m_wifi_disconnect = true;
    setWifiNoNetStatus(false);
    MainWindow::instMainWindow->setMainNetworkIp("");
    system("ipaddr flush dev wlan0");
    if (NetworkWifi::instNetworkWifi != NULL) {
        NetworkWifi::instNetworkWifi->changeUIForWIFIDisconnect();
    }
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->showNoNetwork();
    }
}

// COPY-VA 0x000514b4
void MainWindow::doMainAppDisconnect()
{
    qDebug() << "../source/mainWindow.cpp" << __func__ << "will closeVideoStream. m_videoOpen: " << m_videoOpen;
    if (m_videoOpen) {
        closeVideoStream();
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->close();
    }
    CloudDecompressingDialog::closeDialog();
}

// COPY-VA 0x000515d0
void MainWindow::doFacadeStopStreamer()
{
    m_streamMutex.lock();
    qDebug() << "../source/mainWindow.cpp" << __func__ << " start";
    if (!m_videoOpen) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "m_videoOpen: " << m_videoOpen << " will return";
        m_streamMutex.unlock();
        return;
    }
    m_videoOpen = false;
    if (m_rtmpControl) {
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
        sleep(3);
        m_rtmpMutex.lock();
        if (m_rtmpControl) {
            delete m_rtmpControl;
            m_rtmpControl = 0;
        }
        m_rtmpMutex.unlock();
    }
    system("echo 3 > /proc/sys/vm/drop_caches");
    sleep(2);
    qDebug() << "../source/mainWindow.cpp" << __func__ << " end";
    m_streamMutex.unlock();
}

// COPY-VA 0x0005183c
void MainWindow::doCameraErrorReopen()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    size_t stacksize;
    if (pthread_create(&pid, &attr, cameraHappendError, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
}

// COPY-VA 0x00051974
void MainWindow::doSetCameraStatus(bool status)
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_cameraExist = status;
    getConfigFile()->configFile()->setCameraStatus(status);
    if (Settings::instSettings) {
        Settings::instSettings->changeCameraPage(m_cameraExist);
    }
}

// COPY-VA 0x00051a1c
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

// COPY-VA 0x00051c28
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

// COPY-VA 0x00051d48
void MainWindow::closeCamera()
{
    pthread_mutex_lock(&m_camMutex);
    bool busy = m_camBusy;
    pthread_mutex_unlock(&m_camMutex);
    if (busy) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "camera op busy, ignore";
        sigCameraOpFinished(false, true);
        return;
    }
    pthread_mutex_lock(&m_camMutex);
    m_camBusy = true;
    pthread_mutex_unlock(&m_camMutex);

    CameraOpArg *arg = new CameraOpArg;
    arg->mw = this;
    arg->open = false;

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    pthread_t tid = 0;
    if (pthread_create(&tid, &attr, cameraOpThread, arg) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
        delete arg;
        pthread_mutex_lock(&m_camMutex);
        m_camBusy = false;
        pthread_mutex_unlock(&m_camMutex);
        return;
    }
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// COPY-VA 0x00051ef4
int MainWindow::doOpenCameraSync()
{
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "m_camBusy: " << m_camBusy;
    int ret = m_cameraRun.detectingCameraDevices();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << " detectingCameraDevices: " << ret;
    if (ret < 0) {
        doSetCameraStatus(false);
        emitOpenCameraError();
        return 0;
    }
    bool running = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "running: " << running;
    if (running) {
        return 0;
    }
    int openRet = ffsdk::Singleton<CameraFacade>::instance()->openCamera();
    if (openRet >= 0 && m_videoOpen && m_rtmpControl) {
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(true);
    }
    return openRet;
}

// COPY-VA 0x0005219c
void MainWindow::doShowOpenCameraError() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Open camera error."));
        ConfirmDialog::instConfirmDialog->show();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Open camera error."), ConfirmDialog::tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
    repaint();
    QCoreApplication::processEvents();
}

// COPY-VA 0x000522d8
void MainWindow::doCloseCameraSync()
{
    bool isRunning = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isRunning:" << isRunning;
    if (!isRunning) {
        return;
    }
    doSetCameraStatus(false);
    ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
    ffsdk::Singleton<CameraFacade>::instance()->closeCamera();
}

// COPY-VA 0x00052580
void MainWindow::startPrinterOs()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// COPY-VA 0x00052648
void MainWindow::slot_connected()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// COPY-VA 0x00052710
void MainWindow::showDynamicWaitingDialog(QString text) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
}

// COPY-VA 0x0005286c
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

// COPY-VA 0x00052d8c
void MainWindow::connectNetworkDo()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (getMainNetworkIp().isEmpty()) {
        return;
    }
    startNtpSyncAfterNetwork();
    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        if (m_flashClient->start() < 0) {
            std::cout << "Start printer failure" << std::endl;
            delete m_flashClient;
            return;
        }
    }
    if (getConfigFile()->configFile()->getPolarCloudStatus()) {
        m_flashClient->polarCloudStart();
    }
    connect(m_flashClient, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)), this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)), this, SLOT(cloudProgressShow(QString,QString,bool)));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadProgressClose()), this, SLOT(cloudProgressClose()));
    connect(m_flashClient, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)), this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
    connect(m_flashClient, SIGNAL(sig_start_Register(QString)), this, SLOT(showDynamicWaitingDialog(QString)));
    connect(m_flashClient, SIGNAL(sig_error_close_polarcloud()), this, SLOT(hideDynamicWaitingDialog()));
    connect(m_flashClient, SIGNAL(sig_conneted_polarcloud()), this, SLOT(hideDynamicWaitingDialog()));
    if (!getConfigFile()->configFile()->getLanModeStatus()) {
        if (m_appClient) {
            if (m_appClient->m_domainMgr) {
                m_appClient->m_domainMgr->requestRefreshNow();
            }
        }
        startAiliLive();
        if (m_appClient) {
            m_appClient->appStartRegister();
        }
    }
    if (!getConfigFile()->configFile()->getGuideStatus()) {
        checkFirmwareVersion();
    }
}

// COPY-VA 0x00052fa8
void MainWindow::connectEthSuccess() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    std::string ip;
    m_wifi_disconnect++;
    if (m_wifi_disconnect >= 50) {
        m_networkIp = "";
        return;
    }
    getNetworkIp("eth0", ip);
    if (ip.size() == 0) {
        QTimer::singleShot(1000, this, SLOT(connectEthSuccess()));
        return;
    }
    m_wifi_disconnect = 0;
    pthread_mutex_lock(&m_netMutex);
    m_wifiFailCount = 2;
    pthread_mutex_unlock(&m_netMutex);
    if (getConfigFile()->configFile()->getNetworkManualStatus()) {
        if (setNetworkStaticIp("eth0")) {
            getNetworkIp("eth0", ip);
        }
    }
    setMainNetworkIp(ip);
    connectNetworkDo();
}

// COPY-VA 0x000531b8
void MainWindow::startConnectEth()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_wifiFailCount = 0;
    QProcess::startDetached("udhcpc -i eth0 -p /var/run/udhcpc.pid");
    connectEthSuccess();
}

// COPY-VA 0x00053284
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

// COPY-VA 0x000536a8
void MainWindow::checkWifiSuccess(QString ssid)
{
    m_wifiFailCount = 0;
    m_wifiSsid = ssid;
    connectWifiSuccess();
}

// COPY-VA 0x000536c4
void MainWindow::printerOSRegisterSuccessful()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// COPY-VA 0x0005378c
void MainWindow::cloudConnectedSuccessful()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical(),
    // not qDebug() (type 0). File/func inserts unchanged.
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        m_flashClient->cloudRun();
        m_cloudProgressCount = 1;
    }
}

// COPY-VA 0x00053874
void MainWindow::cloudProgressShow(QString a, QString b, bool startTimer) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress == NULL && getNetworkConnectStatus() != 0) {
        CloudDownLoadProgress::instCloudDownLoadProgress = new CloudDownLoadProgress(a, b, NULL);
        CloudDownLoadProgress::instCloudDownLoadProgress->setMax(100);
        CloudDownLoadProgress::instCloudDownLoadProgress->show();
        m_cloudProgressVisible = 0;
        m_cloudProgressVisible = false;
        m_orcaDownloading = false;
        if (startTimer && !m_cloudProgressTimer->isActive()) {
            m_cloudProgressTimer->start(1000);
        }
        repaint();
        update();
        QCoreApplication::processEvents();
    }
}

// COPY-VA 0x000539e4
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

// COPY-VA 0x00053bfc
void MainWindow::cloudProgressClose()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
    m_orcaDownloading = false;
    m_orcaDownloading = false;
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        if (m_cloudProgressTimer) {
            m_cloudProgressTimer->stop();
        }
        CloudDownLoadProgress::instCloudDownLoadProgress->close();
        CloudDownLoadProgress::instCloudDownLoadProgress = 0;
    }
}

// COPY-VA 0x00053cf4
void MainWindow::slot_disconnected()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
    cloudProgressClose();
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
}

// COPY-VA 0x00053dd4
void MainWindow::dialogOneButtonShow(Icon_Type icon, QString msg) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(icon, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(icon, QString(msg), ConfirmDialog::tr("Ok"), NULL);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// COPY-VA 0x00053f2c
void MainWindow::startPthreadMainUncompress(bool isPrintNow)
{
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isPrintNow: " << isPrintNow;
    if (isPrintNow) {
        QString msg = tr("Extracting file,please wait...");
        if (!UncompressDialog::instUncompressDialog) {
            UncompressDialog::instUncompressDialog = new UncompressDialog(msg, 0);
        } else {
            UncompressDialog::instUncompressDialog->setLabelText(msg);
        }
        UncompressDialog::instUncompressDialog->show();
        repaint();
        QCoreApplication::processEvents();
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadMainUncompress, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
        if (UncompressDialog::instUncompressDialog) {
            UncompressDialog::instUncompressDialog->hide();
            UncompressDialog::instUncompressDialog->close();
            UncompressDialog::instUncompressDialog = 0;
        }
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/mainWindow.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// COPY-VA 0x000541fc
void MainWindow::slot_ThreadM23(QString fileListPath, bool isLocalPrint, bool isPrint, bool isLevel) {
    qDebug() << __FUNCTION__ << "fileListPath: " << fileListPath;
    qDebug() << __FUNCTION__ << "isLocalPrint: " << isLocalPrint << "isPrint: " << isPrint << " isLevel: " << isLevel;
    if (!QFile(fileListPath).exists()) {
        QString msg = MainWindow::staticMetaObject.tr("File does not exist", 0);
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::staticMetaObject.tr("Ok", 0), nullptr);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        return;
    }
    getConfigFile()->configFile()->updateFileModifyTime(fileListPath.toStdString());
    m_uncompressFile = fileListPath;
    m_uncompressB = isLocalPrint;
    m_uncompressA = isLevel;
    m_uncompressC = isPrint;
    system("echo 3 > /proc/sys/vm/drop_caches");
    if (!isPrint) {
        m_appClient->uploadOssFileList();
    }
    if (getMainMachineStatus() == 14 || getMainMachineStatus() == 0) {
        startPthreadMainUncompress(isPrint);
    }
}

// COPY-VA 0x000545ac
void MainWindow::mainEndUncompress(QString path, bool a, bool b, bool c) {
    qDebug() << "../source/mainWindow.cpp" << __func__;
    emitEndUncompress(path, a, b, c);
}

// COPY-VA 0x000546dc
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

// COPY-VA 0x00054f38
void MainWindow::slotEndUncompress(QString filePath, bool isLocalPrint, bool isPrintNow, bool isLevel)
{
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "filePath: " << filePath;
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "isLocalPrint: " << isLocalPrint;
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "isPrintNow: " << isPrintNow;
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "isLevel: " << isLevel;
    if (UncompressDialog::instUncompressDialog) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "UncompressDialog::instUncompressDialog will close";
        UncompressDialog::instUncompressDialog->setVisible(false);
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
    if (!isPrintNow) {
        setMainMachineStatus(Machine_Status_0);
        return;
    }
    setMainMachineStatus(Machine_Status_5);
    emitUncompressFinishedPrint(filePath, isLevel, isLocalPrint, -1);
}

// COPY-VA 0x000552a4
void MainWindow::clearAgoState()
{
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->close();
        SelectDialog::instSelectDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (UncompressDialog::instUncompressDialog) {
        UncompressDialog::instUncompressDialog->hide();
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
        qDebug() << "../source/mainWindow.cpp" << __func__ << "UncompressDialog::instUncompressDialog will close";
    }
}

// COPY-VA 0x000553a0
void MainWindow::slot_ethNotifyEvent(QString dev, dev_action_t action) {
    (void)dev;
    if (action == DEV_ADD) {
        qDebug() << __FUNCTION__ << " DEV ADD ETH";
        pad_fc[0] = true;
        if (GuiderDialog::instGuiderDialog != NULL) {
            GuiderDialog::instGuiderDialog->close();
            GuiderDialog::instGuiderDialog = NULL;
            QCoreApplication::processEvents();
        }
        sig_insertEthernet();
        if (getConfigFile()->configFile()->getEthernetStatus()) {
            system("killall udhcpc");
            system("ipaddr flush dev wlan0");
            system("ipaddr flush dev eth0");
            if (ethInsertStatus() && getConfigFile()->configFile()->getNetworkUdhcpcStatus()) {
                m_wifi_disconnect = 0;
                QProcess::startDetached("udhcpc -i eth0 -p /var/run/udhcpc.pid");
                connectEthSuccess();
            }
        }
    } else if (action == DEV_REMOVE) {
        qDebug() << __FUNCTION__ << " DEV REMOVE ETH";
        pad_fc[0] = false;
        system("killall udhcpc");
        system("ipaddr flush dev eth0");
        setMainNetworkIp("");
        if (m_flashClient->m_connected) {
            m_flashClient->mustStopConnect();
            m_flashClient->polarCloudStop();
        }
    } else {
        qDebug() << __FUNCTION__ << " DEV OTHER ETH";
        pad_fc[0] = false;
    }
}

// COPY-VA 0x00055618
void MainWindow::slot_cameraNotifyEvent(dev_action_t action)
{
    if (action == DEV_ADD) {
        m_cameraExist = true;
        ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
    } else {
        m_cameraExist = false;
    }
    if (Settings::instSettings) {
        Settings::instSettings->updateCameraPage(m_cameraExist);
    }
    qDebug() << __func__ << "m_cameraExist: " << m_cameraExist;
}

// COPY-VA 0x00055754
void MainWindow::startCamera()
{
    if (getConfigFile()->configFile()->getCameraStatus()) {
        openCamera();
    }
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
    slot_cameraNotifyEvent(DEV_ADD);
}

// COPY-VA 0x000557d4
void MainWindow::slot_usbNotifyEvent(QString dev, dev_action_t action, QString path) {
    (void)dev;
    (void)path;
    if (action == DEV_ADD) {
        qDebug() << __FUNCTION__ << " DEV ADD USB";
        pad_fc[1] = true;
        if (GuiderDialog::instGuiderDialog != NULL) {
            GuiderDialog::instGuiderDialog->close();
            GuiderDialog::instGuiderDialog = NULL;
            QCoreApplication::processEvents();
        }
        if (ShowFileList::instShowFileList != NULL) {
            ShowFileList::instShowFileList->flashUDiskFileList(true);
        }
        if (PreBuild::instPreBuild != NULL) {
            PreBuild::instPreBuild->flashCopyButton(true);
        }
    } else if (action == DEV_REMOVE) {
        qDebug() << __FUNCTION__ << " DEV REMOVE USB";
        pad_fc[1] = false;
        sig_usbUnmount();
        ffsdk::FileManager::removeDir(QString("/data/3mf/usb/thum").toStdString(), true);
        sync();
        if (ShowFileList::instShowFileList != NULL) {
            ShowFileList::instShowFileList->flashUDiskFileList(false);
        }
    } else {
        qDebug() << __FUNCTION__ << " DEV ERROR USB";
        pad_fc[1] = false;
    }
}

// COPY-VA 0x00055a30
void MainWindow::setOpenLed(bool open)
{
    pthread_mutex_lock(&m_ledMutex);
    m_openLed = open;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "m_isLedOpen:" << m_openLed;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light = m_openLed;
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isOpenLed:" << ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light;
    getConfigFile()->configFile()->setLedStatus(m_openLed);
    sig_updateLedStatus();
    pthread_mutex_unlock(&m_ledMutex);
}

// COPY-VA 0x00055c80
void MainWindow::initLed()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    setOpenLed(true);
    m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
}

// COPY-VA 0x00055d78
void MainWindow::setPrinterStatusManager(PrinterStatusManager status)
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    pthread_mutex_lock(&m_psMutex);
    m_printerStatusManager = status;
    pthread_mutex_unlock(&m_psMutex);
}

// COPY-VA 0x00055e5c
void MainWindow::startPthread()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_t pid = 0;
    if (pthread_create(&pid, 0, pthreadUpdateMainwindow, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
}

// COPY-VA 0x00055f5c
void MainWindow::checkEthHotPlug()
{
    int fd = open("/sys/class/net/eth0/carrier", O_RDONLY);
    char ch;
    if (read(fd, &ch, 1) >= 0 && ch == '1') {
        pad_fc[2] = true;
    } else {
        pad_fc[2] = false;
    }
    ::close(fd);
    if (pad_fc[2] != pad_fc[3]) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "eth: " << ch;
        pad_fc[3] = pad_fc[2];
        if (pad_fc[2]) {
            ethNotifyEvent("Eth", DEV_ADD);
        } else {
            ethNotifyEvent("Eth", DEV_REMOVE);
        }
    }
}

// COPY-VA 0x000560b0
void MainWindow::memInfo() {
    FILE *fp = popen("cat /proc/meminfo | grep MemAvailable | awk '{print $2}'", "r");
    if (fp == NULL) {
        qWarning() << "../source/mainWindow.cpp" << __FUNCTION__ << "popen file error";
        return;
    }
    char buf[10] = {0};
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << " MemAvailable :" << QString(buf).trimmed() << m_fanRunInit;
    sync();
    if (QString(buf).trimmed().toInt(0, 10) <= 6000 && !m_fanRunInit) {
        m_fanRunInit = true;
        emitMemInfoMin();
    }
}

// COPY-VA 0x000562bc
void MainWindow::doMemInfoMin()
{
    // Stock QDebug::Stream.type at +0x10 is 1 (QtWarningMsg) and
    // the flag/alloc slots at +0xc/+0x10 are both stored 1 (unlike
    // the type-0/type-2 bodies, where +0x10 holds 0/2): the two
    // const char* inserts (QDebuglsEPKc) precede the QString
    // temporary built from "../source/mainWindow.cpp" (movw 0xa244/
    // movt 0x39, fromAscii r2=0xffffffff) that feeds the QTextStream
    // -- i.e. qWarning() is constructed with the file string as its
    // first streamed operand via QLatin1String, then __func__ and
    // the message follow as const char*.
    qWarning() << QLatin1String("../source/mainWindow.cpp") << __func__ << "memory is limit";
}

// COPY-VA 0x00056390
void MainWindow::dropCaches()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    system("echo 3 > /proc/sys/vm/drop_caches");
}

// COPY-VA 0x000564ec
void MainWindow::createPrintVideo(QString file)
{
    if (!getConfigFile()->configFile()->getCameraStatus() || !getConfigFile()->configFile()->getCameraVideoStatus()) {
        return;
    }
    m_videoFile = file;
    m_appClient->setDelayVideoInfo();
    pthread_attr_t attr;
    pthread_t pid = 0;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    if (pthread_create(&pid, &attr, threadSnapShotVideo, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/mainWindow.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(pid);
}

// COPY-VA 0x00056670
void MainWindow::updateStatusBarInfo() {
    m_bars.clear();
    int nozzleTemp = MainWindow::instMainWindow->m_serial->getNozzleRightRealTemp();
    int bedTemp = MainWindow::instMainWindow->m_serial->getBedRealTemp();

    if (nozzleTemp > 50) {
        ui->top_R->setIcon(QIcon(ICON_PATH + "main/extruder_red.png"));
    } else {
        ui->top_R->setIcon(QIcon(ICON_PATH + "main/extruder_green.png"));
    }

    if (bedTemp > 50) {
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

// COPY-VA 0x00056d14
void MainWindow::slotWifiNoNet(bool noNet)
{
    setWifiNoNetStatus(noNet);
    qDebug() << __func__ << 1305 << "noNet:" << noNet;
    updateStatusBarInfo();
}

// COPY-VA 0x00056de8
void MainWindow::showScanner() {
    constexpr size_t readSize = 20;
    constexpr size_t commandSize = 64;
    QString eventPath;
    for (int i = 1; i < 8; ++i) {
        char buffer[readSize + commandSize];
        // The read terminator can reuse the first command byte after popen.
        char *cmd = buffer + readSize;
        sprintf(cmd, "cat /sys/class/input/event%d/device/name", i);
        FILE *fp = popen(cmd, "r");
        if (__builtin_expect(fp == nullptr, 0)) {
            qWarning() << "../source/mainWindow.cpp" << __FUNCTION__ << "popen file error";
            continue;
        }
        char *buf = buffer;
        memset(buf, 0, readSize);
        while (!feof(fp)) {
            size_t n = fread(buf, 1, readSize, fp);
            if (ferror(fp)) {
                std::cout << "fread error: " << strerror(errno) << std::endl;
            }
            buf[n] = '\0';
        }
        pclose(fp);
        qDebug() << "input device name:" << QString(buf).trimmed();
        {
            const QString deviceName(buf);
            if (!deviceName.contains(QString("Barcode Reader")) &&
                !deviceName.contains(QString("HID"))) {
                continue;
            }
            eventPath = "/dev/input/event" + QString("%1").number(i);
        }
        Scanner::instScanner = new Scanner(eventPath, 0);
        Scanner::instScanner->QDialog::exec();
        break;
    }
    QTimer::singleShot(10, this, "1firstMainShow()");
}

// COPY-VA 0x00057188
void MainWindow::doSetMainWindowButtonEnable(bool isHome, bool isFileList, bool isSetting, bool isFilament, bool isCalibration, bool isInfo)
{
    qDebug() << "../source/mainWindow.cpp" << __func__
             << "isHome:" << isHome
             << " isFileList" << isFileList
             << "isSetting:" << isSetting
             << "isFilament:" << isFilament
             << " isCalibration:" << isCalibration
             << "isInfo:" << isInfo;
    ui->home->setEnabled(isHome);
    ui->build->setEnabled(isFileList);
    ui->settings->setEnabled(isSetting);
    ui->filament->setEnabled(isFilament);
    ui->calibration->setEnabled(isCalibration);
    ui->info->setEnabled(isInfo);

    if (isHome) {
        if (m_mainWidget == MAIN_WIDGET_HOME) {
            ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
        } else {
            ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        }
    } else {
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_d.png);}");
    }

    if (isFileList) {
        if (m_mainWidget == MAIN_WIDGET_BUILD) {
            ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build_c.png);}");
        } else {
            ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        }
    } else {
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build_d.png);}");
    }

    if (isSetting) {
        if (m_mainWidget == MAIN_WIDGET_SETTINGS) {
            ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings_c.png);}");
        } else {
            ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        }
    } else {
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings_d.png);}");
    }

    if (isFilament) {
        if (m_mainWidget == MAIN_WIDGET_FILAMENT) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_c.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        }
    } else {
        ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
    }

    if (isCalibration) {
        if (m_mainWidget == MAIN_WIDGET_CALIBRATION) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_c.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        }
    } else {
        ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
    }

    if (isInfo) {
        if (m_mainWidget == MAIN_WIDGET_INFO) {
            ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info_c.png);}");
        } else {
            ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        }
    } else {
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info_d.png);}");
    }

    update();
}

// COPY-VA 0x00057754
void MainWindow::closeHomeWidget()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (Home::instHome) {
        ui->gridLayout->removeWidget(Home::instHome);
        Home::instHome->close();
        Home::instHome = 0;
    }
}

// COPY-VA 0x00057840
void MainWindow::closeFileListWidget()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (PreBuild::instPreBuild) {
        PreBuild::instPreBuild->close();
        PreBuild::instPreBuild = 0;
    }
    if (ShowFileList::instShowFileList) {
        ui->gridLayout->removeWidget(ShowFileList::instShowFileList);
        ShowFileList::instShowFileList->close();
        ShowFileList::instShowFileList = 0;
    }
}

// COPY-VA 0x00057940
void MainWindow::closeSettingsWidget()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi->close();
        NetworkWifi::instNetworkWifi = 0;
    }
    if (NetworkEth::instNetworkEth) {
        NetworkEth::instNetworkEth->close();
        NetworkEth::instNetworkEth = 0;
    }
    if (NetworkHot::instNetworkHot) {
        NetworkHot::instNetworkHot->close();
        NetworkHot::instNetworkHot = 0;
    }
    if (NetworkStatic::instNetworkStatic) {
        NetworkStatic::instNetworkStatic->close();
        NetworkStatic::instNetworkStatic = 0;
    }
    if (NetworkMode::instNetworkMode) {
        NetworkMode::instNetworkMode->close();
        NetworkMode::instNetworkMode = 0;
    }
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (ShowCameraPicture::instShowCameraPicture) {
        ShowCameraPicture::instShowCameraPicture->close();
        ShowCameraPicture::instShowCameraPicture = 0;
    }
    if (ShowBigPicture::instShowBigPicture) {
        ShowBigPicture::instShowBigPicture->close();
        ShowBigPicture::instShowBigPicture = 0;
    }
    if (PlayCameraVideo::instPlayCameraVideo) {
        PlayCameraVideo::instPlayCameraVideo->close();
        PlayCameraVideo::instPlayCameraVideo = 0;
    }
    if (Settings::instSettings) {
        ui->gridLayout->removeWidget(Settings::instSettings);
        Settings::instSettings->close();
        Settings::instSettings = 0;
    }
    qDebug() << "../source/mainWindow.cpp" << __func__ << "end";
}

// COPY-VA 0x00057b0c
void MainWindow::closeFilamentWidget()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (LoadFilament::instLoadFilament) {
        LoadFilament::instLoadFilament->close();
        LoadFilament::instLoadFilament = 0;
    }
    if (ChangeFilament::instChangeFilament) {
        ChangeFilament::instChangeFilament->close();
        ChangeFilament::instChangeFilament = 0;
    }
    if (ClearFilament::instClearFilament) {
        ClearFilament::instClearFilament->close();
        ClearFilament::instClearFilament = 0;
    }
    if (Filament::instFilament) {
        ui->gridLayout->removeWidget(Filament::instFilament);
        Filament::instFilament->close();
        Filament::instFilament = 0;
    }
}

// COPY-VA 0x00057be8
void MainWindow::closeInfoWidget()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->close();
        QrencodeApp::instQrencodeApp = 0;
    }
    if (MachineInfo::instMachineInfo) {
        ui->gridLayout->removeWidget(MachineInfo::instMachineInfo);
        MachineInfo::instMachineInfo->close();
        MachineInfo::instMachineInfo = 0;
    }
}

// COPY-VA 0x00057ce8
void MainWindow::showMainIcon(MainWidget w)
{
    switch (w) {
    case 0:
        QDebug(QtDebugMsg) << __func__ << "Main_Home";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 1:
        QDebug(QtDebugMsg) << __func__ << "Main_Build";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build_c.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 2:
        QDebug(QtDebugMsg) << __func__ << "Main_Settings";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings_c.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 3:
        QDebug(QtDebugMsg) << __func__ << "Main_Filament";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_c.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 4:
        QDebug(QtDebugMsg) << __func__ << "Main_Calibration";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            QDebug(QtDebugMsg) << " calibration isEnabled = true";
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_c.png);}");
        } else {
            QDebug(QtDebugMsg) << " calibration isEnabled = false";
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 5:
        QDebug(QtDebugMsg) << __func__ << "Main_Info";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info_c.png);}");
        break;
    default:
        QDebug(QtDebugMsg) << __func__ << "Main_Default";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    }
    update();
}

// COPY-VA 0x00058778
void MainWindow::changeMainwindow(MainWidget w)
{
    showMainIcon(w);
    switch (w) {
    case 0:
        closeFileListWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (Print::instPrint != 0) {
            closeHomeWidget();
            static_cast<QWidget*>(Print::instPrint)->show();
            ui->gridLayout->addWidget(static_cast<QWidget*>(Print::instPrint), 1, 1);
        } else {
            if (!Home::instHome) {
                Home::instHome = new Home(0);
            }
            Home::instHome->show();
            ui->gridLayout->addWidget(Home::instHome, 1, 1);
        }
        break;
    case 1:
        if (Print::instPrint != 0) {
            static_cast<QWidget*>(Print::instPrint)->show();
        }
        closeHomeWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (!ShowFileList::instShowFileList) {
            ShowFileList::instShowFileList = new ShowFileList(SHOW_FILES_LOCAL, 0);
        }
        ShowFileList::instShowFileList->show();
        ui->gridLayout->addWidget(ShowFileList::instShowFileList, 1, 1);
        break;
    case 2:
        if (Print::instPrint != 0) {
            static_cast<QWidget*>(Print::instPrint)->show();
        }
        closeHomeWidget();
        closeFileListWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (!Settings::instSettings) {
            Settings::instSettings = new Settings(0);
        }
        Settings::instSettings->show();
        ui->gridLayout->addWidget(Settings::instSettings, 1, 1);
        break;
    case 3:
        if (Print::instPrint != 0) {
            static_cast<QWidget*>(Print::instPrint)->show();
        }
        closeHomeWidget();
        closeFileListWidget();
        closeSettingsWidget();
        closeInfoWidget();
        if (!Filament::instFilament) {
            Filament::instFilament = new Filament(0);
        }
        Filament::instFilament->show();
        ui->gridLayout->addWidget(Filament::instFilament, 1, 1);
        break;
    case 4:
        break;
    case 5:
        if (Print::instPrint != 0) {
            static_cast<QWidget*>(Print::instPrint)->show();
        }
        closeHomeWidget();
        closeFileListWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        if (!MachineInfo::instMachineInfo) {
            MachineInfo::instMachineInfo = new MachineInfo(0);
        }
        MachineInfo::instMachineInfo->show();
        ui->gridLayout->addWidget(MachineInfo::instMachineInfo, 1, 1);
        break;
    default:
        closeFileListWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (Print::instPrint != 0) {
            closeHomeWidget();
            static_cast<QWidget*>(Print::instPrint)->show();
            ui->gridLayout->addWidget(static_cast<QWidget*>(Print::instPrint), 1, 1);
        } else {
            if (!Home::instHome) {
                Home::instHome = new Home(0);
            }
            Home::instHome->show();
            ui->gridLayout->addWidget(Home::instHome, 1, 1);
        }
        break;
    }
    ui->gridLayout->update();
    update();
}

// COPY-VA 0x000589b4
void MainWindow::guiderCompleteGoBuild()
{
    getConfigFile()->configFile()->setGuideStatus(false);
    ui->widgetbar->show();
    ui->widgetBtn->show();
    ui->mainWidget->show();
    ui->guiderWidget->hide();
    ui->mainWidget->move(0, 0);
    ui->build->show();
    ui->filament->show();
    ui->settings->show();
    ui->info->show();
    ui->calibration->hide();
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_BUILD) {
        m_mainWidget = MAIN_WIDGET_BUILD;
        changeMainwindow(MAIN_WIDGET_BUILD);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00058a94
void MainWindow::on_build_clicked()
{
    if (Print::instPrint && !static_cast<const uint8_t *>(Print::instPrint)[0x65]) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_BUILD) {
        m_mainWidget = MAIN_WIDGET_BUILD;
        changeMainwindow(MAIN_WIDGET_BUILD);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00058bcc
void MainWindow::on_settings_clicked()
{
    if (Print::instPrint && !static_cast<const uint8_t *>(Print::instPrint)[0x65]) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_SETTINGS) {
        m_mainWidget = MAIN_WIDGET_SETTINGS;
        changeMainwindow(MAIN_WIDGET_SETTINGS);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00058d04
void MainWindow::mainDoCalibration(std::string a, std::string b) {
    m_calMutex.lock();
    if (Print::instPrint == NULL) {
        if (MainWindow::instMainWindow->getMainMachineStatus() == 0) {
            on_settings_clicked();
            if (Settings::instSettings != NULL) {
                Settings::instSettings->appDoCalibration(a, b);
            }
        }
    }
    m_calMutex.unlock();
}

// COPY-VA 0x00058e4c
void MainWindow::on_filament_clicked()
{
    if (Print::instPrint && !m_fanRunInit) {
        QString msg = tr("Please pause the print.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_FILAMENT) {
        m_mainWidget = MAIN_WIDGET_FILAMENT;
        changeMainwindow(MAIN_WIDGET_FILAMENT);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00058f14
void MainWindow::on_calibration_clicked()
{
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_CALIBRATION) {
        m_mainWidget = MAIN_WIDGET_CALIBRATION;
        changeMainwindow(MAIN_WIDGET_CALIBRATION);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00058f48
void MainWindow::on_info_clicked()
{
    if (Print::instPrint && !static_cast<const uint8_t *>(Print::instPrint)[0x65]) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_INFO) {
        m_mainWidget = MAIN_WIDGET_INFO;
        changeMainwindow(MAIN_WIDGET_INFO);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00059080
void MainWindow::showMainwindow()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_mutex_lock(&m_pageMutex);
    ui->mainWidget->show();
    ui->guiderWidget->hide();
    ui->mainWidget->move(0, 0);
    ui->widgetbar->show();
    ui->widgetBtn->show();
    ui->build->show();
    ui->filament->show();
    ui->settings->show();
    ui->info->show();
    ui->calibration->hide();
    m_mainWidget = MAIN_WIDGET_HOME;
    changeMainwindow(MAIN_WIDGET_HOME);
    ui->printerName->setFocus(); // @0x5919c: ldr [ui,#0x5c]; movs r1,#7; blx QWidget::setFocus
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x000591c4
void MainWindow::guiderCompleteGoMain()
{
    getConfigFile()->configFile()->setGuideStatus(false);
    showMainwindow();
    if (!getMainNetworkIp().isEmpty()) {
        checkFirmwareVersion();
    }
}

// COPY-VA 0x00059214
void MainWindow::on_drop_clicked()
{
    guiderCompleteGoMain();
}

// COPY-VA 0x00059218
void MainWindow::checkSendCmd()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    initClearEthStatus();
    m_fanRunInit = true;
    ffsdk::Singleton<FanRunInfo>::instance()->initFanInfo();
    startFlashPrint();
    initSerialObject();
    startFlashCloud();
    startPrinterOs();
    startPolarCloud();
    startApp();
    initMainWindow();
    startHotPlug();
    startPthread();
    initFilamentDetect();
    initLed();
    setPrinterName();
    initTimer();
    sleep(3);
    setPrinterStatus(false, false);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (getConfigFile()->configFile()->getGuideStatus()) {
        showGuiderWidget();
    } else {
        showMainwindow();
        QTimer::singleShot(1000, this, SLOT(checkRocoveryPrint()));
    }
}

// COPY-VA 0x000593a0
void MainWindow::on_home_clicked()
{
    if (Print::instPrint && !static_cast<const uint8_t *>(Print::instPrint)[0x65]) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        qDebug() << "../source/mainWindow.cpp" << __func__ << "AutoCloseDialog show 1";
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        qDebug() << "../source/mainWindow.cpp" << __func__ << "AutoCloseDialog show 2";
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    qDebug() << "../source/mainWindow.cpp" << __func__ << (int)m_mainWidget;
    if (m_mainWidget != MAIN_WIDGET_HOME) {
        m_mainWidget = MAIN_WIDGET_HOME;
        changeMainwindow(MAIN_WIDGET_HOME);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x00059654
void MainWindow::printFinishShowHome() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (m_appClient != NULL) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                    << "clear jobID from printFinishShowHome, jobID before clear:"
                    << QString::fromStdString(m_appClient->getJobId());
        m_appClient->clearJobId();
    }
    sig_showHome();
}

// COPY-VA 0x000597d0
void MainWindow::doShowHome()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_mutex_lock(&m_pageMutex);
    ui->calibration->setEnabled(false);
    ui->filament->setEnabled(true);
    ui->widgetbar->show();
    ui->widgetBtn->show();
    ui->mainWidget->show();
    ui->guiderWidget->hide();
    closeFileListWidget();
    closeFilamentWidget();
    closeSettingsWidget();
    closeInfoWidget();
    ui->mainWidget->move(0, 0);
    m_mainWidget = MAIN_WIDGET_HOME;
    showMainIcon(MAIN_WIDGET_HOME);
    if (!Home::instHome) {
        Home::instHome = new Home(0);
    }
    Home::instHome->show();
    ui->gridLayout->addWidget(Home::instHome, 1, 1);
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x0005993c
void MainWindow::doPintBuildToMain()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    m_fanRunInit = false;
}

// COPY-VA 0x00059a0c
void MainWindow::doPrintPauseToMain()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    ui->calibration->setEnabled(false);
    m_fanRunInit = true;
}

// COPY-VA 0x00059aec
void MainWindow::setEnableWhenWaitMovie(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6)
{
    qDebug() << __func__ << b1 << b2 << b3 << b4 << b5 << b6;
    ui->home->setEnabled(b1);
    ui->build->setEnabled(b2);
    ui->settings->setEnabled(b3);
    ui->filament->setEnabled(b4);
    ui->calibration->setEnabled(b5);
    ui->info->setEnabled(b6);
}

// COPY-VA 0x00059ce0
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

// COPY-VA 0x0005a378
void MainWindow::on_btnChineseTra_clicked()
{
    m_language = LANG_CHINESE_TRA;
    chooseLanguage(LANG_CHINESE_TRA);
}

// COPY-VA 0x0005a384
void MainWindow::on_btnRussian_clicked()
{
    m_language = LANG_RUSSIAN;
    chooseLanguage(LANG_RUSSIAN);
}

// COPY-VA 0x0005a390
void MainWindow::on_btnTurkish_clicked()
{
    m_language = LANG_TURKISH;
    chooseLanguage(LANG_TURKISH);
}

// COPY-VA 0x0005a39c
void MainWindow::on_btnPortuguese_clicked()
{
    m_language = LANG_PORTUGUESE;
    chooseLanguage(LANG_PORTUGUESE);
}

// COPY-VA 0x0005a3a8
void MainWindow::on_btnItaliano_clicked()
{
    m_language = LANG_ITALIANO;
    chooseLanguage(LANG_ITALIANO);
}

// COPY-VA 0x0005a3b4
void MainWindow::on_btnChinese_clicked()
{
    m_language = LANG_CHINESE;
    chooseLanguage(LANG_CHINESE);
}

// COPY-VA 0x0005a3c0
void MainWindow::on_btnEnglish_clicked()
{
    m_language = LANG_ENGLISH;
    chooseLanguage(LANG_ENGLISH);
}

// COPY-VA 0x0005a3cc
void MainWindow::on_btnJapanese_clicked()
{
    m_language = LANG_JAPANESE;
    chooseLanguage(LANG_JAPANESE);
}

// COPY-VA 0x0005a3d8
void MainWindow::on_btnGerman_clicked()
{
    m_language = LANG_GERMAN;
    chooseLanguage(LANG_GERMAN);
}

// COPY-VA 0x0005a3e4
void MainWindow::on_btnFrence_clicked()
{
    m_language = LANG_FRENCH;
    chooseLanguage(LANG_FRENCH);
}

// COPY-VA 0x0005a3f0
void MainWindow::on_btnSpanish_clicked()
{
    m_language = LANG_SPANISH;
    chooseLanguage(LANG_SPANISH);
}

// COPY-VA 0x0005a3fc
void MainWindow::on_btnKorean_clicked()
{
    m_language = LANG_KOREAN;
    chooseLanguage(LANG_KOREAN);
}

// COPY-VA 0x0005a408
void MainWindow::on_btnPolish_clicked()
{
    m_language = LANG_POLISH;
    chooseLanguage(LANG_POLISH);
}

// COPY-VA 0x0005a414
void MainWindow::closeCloudSliceWidget()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;
    }
    repaint();
}

// COPY-VA 0x0005a4d8
void MainWindow::showPrintWidget(QString fileName, bool a, bool b, int c) {
    int bedTemp = static_cast<int>(MainWindow::instMainWindow->m_serial->getBedRealTemp());
    int nozzleTemp = static_cast<int>(MainWindow::instMainWindow->m_serial->getNozzleRightRealTemp());
    QString errMsg = "";
    if (bedTemp < -10) {
        errMsg = tr("Platform temperature error !") + "\n";
    }
    if (nozzleTemp < -10) {
        errMsg.append(tr("Extruder temperature error !"));
    }
    if (!errMsg.isEmpty()) {
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, errMsg, tr("Ok"));
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, errMsg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        pthread_mutex_lock(&instMainWindow->m_psMutex);
        MainWindow::instMainWindow->m_printStatus = 0;
        pthread_mutex_unlock(&instMainWindow->m_psMutex);
        MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_0);
        MainWindow::instMainWindow->m_flashClient->idlePrint();
        MainWindow::instMainWindow->m_flashClient->sendIdleStatus();
        MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager{});
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    ui->widgetBtn->setVisible(true);
    ui->home->setVisible(true);
    ui->widgetbar->setVisible(true);
    ui->guiderWidget->setVisible(false);
    ui->widgetbar->move(0, 0);
    m_mainWidget = 0;
    showMainIcon(MainWidget_0);
    closeHomeWidget();
    closeFileListWidget();
    closeSettingsWidget();
    closeFilamentWidget();
    closeInfoWidget();
    closeCloudSliceWidget();
    if (Print::instPrint == NULL) {
        Print::instPrint = new QWidget(0);
        0;
        ui->gridLayout->addWidget(static_cast<QWidget*>(Print::instPrint), 1, 1, 0);
    }
    update();
    pthread_mutex_unlock(&m_pageMutex);
}

// COPY-VA 0x0005a7dc
void MainWindow::guiderPrintWidget()
{
    showMainwindow();
    ui->build->hide();
    ui->filament->hide();
    ui->settings->hide();
    ui->info->hide();
    ui->calibration->hide();
    showPrintWidget("/opt/config/test.gx", false, true, -1);
}

// COPY-VA 0x0005a888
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

// COPY-VA 0x0005ad58
void MainWindow::uncompressFinishedPrint(QString file, bool b1, bool b2, int idx)
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    clearAgoState();
    showPrintWidget(file, b1, b2, idx);
}

// COPY-VA 0x0005ae38
void MainWindow::doCloudSliceQueueStart(std::string sliceTaskId, int queueNumber) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                << "sliceTaskId:" << QString::fromStdString(sliceTaskId)
                << "queueNumber:" << queueNumber;
    if (getMainMachineStatus() == Machine_Status_15) {
        if (CloudSliceProgressDialog::instCloudSliceProgressDialog != NULL) {
            CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        }
        if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
            CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        }
        setMainMachineStatus(Machine_Status_0);
    }
    if (getMainMachineStatus() == Machine_Status_0) {
        if (CloudSliceQueueDialog::instCloudSliceQueueDialog == NULL) {
            CloudSliceQueueDialog::instCloudSliceQueueDialog = new CloudSliceQueueDialog(this);
            connect(CloudSliceQueueDialog::instCloudSliceQueueDialog, SIGNAL(sig_cancelQueue()), this, SLOT(doDeviceCancelSlice()));
            CloudSliceQueueDialog::instCloudSliceQueueDialog->setQueueNumber(queueNumber);
            CloudSliceQueueDialog::instCloudSliceQueueDialog->show();
        }
        setMainMachineStatus(Machine_Status_15);
        repaint();
    }
}

// COPY-VA 0x0005afec
void MainWindow::doCloudSliceStart(std::string sliceTaskId) {
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                << "sliceTaskId:" << QString::fromStdString(sliceTaskId);
    int status = getMainMachineStatus();
    if (status == Machine_Status_15 || status == Machine_Status_0) {
        if (CloudSliceQueueDialog::instCloudSliceQueueDialog != NULL) {
            CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        }
        if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
            CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        }
        if (CloudSliceProgressDialog::instCloudSliceProgressDialog == NULL) {
            CloudSliceProgressDialog::instCloudSliceProgressDialog = new CloudSliceProgressDialog(this);
            connect(CloudSliceProgressDialog::instCloudSliceProgressDialog, SIGNAL(sig_cancelSlice()),
                    this, SLOT(doDeviceCancelSlice()));
            CloudSliceProgressDialog::instCloudSliceProgressDialog->setProgressValue(0);
            CloudSliceProgressDialog::instCloudSliceProgressDialog->show();
            m_appClient->sendCloudSliceStartDeviceRet(sliceTaskId, "success");
            setMainMachineStatus(Machine_Status_15);
        }
        repaint();
    } else {
#line 5467
        qDebug() << __FUNCTION__ << __LINE__ << "ignore slice start, machineStatus:" << status;
    }
}

// COPY-VA 0x0005b284
void MainWindow::doCloudSliceQueueUpdate(int num)
{
    qCritical() << "../source/mainWindow.cpp" << __func__ << "queueNumber:" << num;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->setQueueNumber(num);
    }
}

// COPY-VA 0x0005b33c
void MainWindow::doCloudSliceProgressUpdate(int progress)
{
    qCritical() << "../source/mainWindow.cpp" << __func__ << "progress:" << progress;
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->setProgressValue(progress);
    }
}

// COPY-VA 0x0005b3f4
void MainWindow::doCloudSliceCancelSlice(std::string sliceTaskId) {
#line 5519
    qCritical() << __FUNCTION__ << __LINE__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    if (m_appClient != NULL) {
        m_appClient->doCloudSliceCancel(sliceTaskId, "success");
    }
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog != NULL) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = NULL;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog != NULL) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = NULL;
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "CloudSliceProgressDialog closed";
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog != NULL) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = NULL;
    }
    repaint();
    setMainMachineStatus(Machine_Status_0);
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "status set to READY";
}

// COPY-VA 0x0005b6a0
void MainWindow::doDeviceCancelSlice()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (m_appClient) {
        m_appClient->doDeviceSliceCancel();
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;
    }
    repaint();
    setMainMachineStatus(Machine_Status_Idle);
}

// COPY-VA 0x0005b760
void MainWindow::doCloudSliceEnd()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;
    }
    repaint();
    setMainMachineStatus(Machine_Status_Idle);
}

// COPY-VA 0x0005b82c
void MainWindow::doCloudSliceCompleted()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (!CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = new CloudTaskLoadingDialog(this);
    }
    CloudTaskLoadingDialog::instCloudTaskLoadingDialog->show();
    repaint();
    setMainMachineStatus(Machine_Status_CloudLoading);
}

QString shellQuote(const QString &str);

// Draft for 0x0005b914 (_Z19threadSnapShotVideoPv)
void *threadSnapShotVideo(void *arg)
{
    MainWindow *win = static_cast<MainWindow *>(arg);
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "get snapshot camera";
    pthread_mutex_lock(&win->m_pmtx_ac);

    QString snapName = win->m_videoFile;
    QFileInfo info(snapName);
    QString baseName = info.completeBaseName().trimmed();
    QString rawName = info.completeBaseName().trimmed();

    bool wasRunning = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    CameraControl *control = nullptr;
    if (wasRunning) {
        control = ffsdk::Singleton<CameraFacade>::instance()->m_control;
        if (control) {
            control->suspendForEncode(true);
        }
    }

    system("echo 3 > /proc/sys/vm/drop_caches");
    sync();
    sleep(2);

    QString cmd = "rm " + QString("/data/camera/jpeg-video") + "/* -rf";
    int ret = system(cmd.toStdString().c_str());
    sync();
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "ret : " << ret
                << "delete old picture: " << cmd;
    sleep(1);

    QString srcDir = QString("/data/camera/jpeg") + "/" + rawName;
    QDir sDir(srcDir);
    QStringList filter;
    filter.append("*.jpg");
    int srcJpgCount = sDir.entryList(filter, QDir::Files, QDir::Name).size();
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "srcJpgCount : " << srcJpgCount
                << "dir: " << srcDir;

    QString cpErrLog = QString("/data/camera/jpeg-video") + "/../cp_err.log";
    cmd = "cp " + shellQuote(QString("/data/camera/jpeg") + "/" + rawName) + "/* "
        + shellQuote(QString("/data/camera/jpeg-video") + "/")
        + " -rf 2>" + shellQuote(cpErrLog);
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(1);
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "ret : " << ret
                << "copy picture: " << cmd;

    {
        QFile errFile(cpErrLog);
        if (errFile.open(QIODevice::ReadOnly)) {
            QByteArray data = errFile.readAll();
            errFile.close();
            if (!data.isEmpty()) {
                qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                            << "cp stderr: " << QString::fromUtf8(data.constData(), data.size());
            }
        }
        ffsdk::FileManager::remove(cpErrLog.toStdString());
    }

    QDir dstDir(QString("/data/camera/jpeg-video"));
    QStringList dstFilter;
    dstFilter.append("*.jpg");
    int dstJpgCount = dstDir.entryList(dstFilter, QDir::Files, QDir::Name).size();
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "dstJpgCount : " << dstJpgCount;

    cmd = "cd " + QString("/data/camera/jpeg-video")
        + " && a=0; for f in *.jpg; do mv \"$f\" \"$(printf 'timelapse_%03d.jpg' $a)\"; a=$((a+1)); done";
    system(cmd.toStdString().c_str());
    sync();

    QString ffmpegErrLog = QString("/data/camera/jpeg-video") + "/../ffmpeg_err.log";
    cmd = "/opt/ffmpeg-4.0.2/bin/ffmpeg -nostdin -y -loglevel error -f image2 -framerate 15 -i '"
        + QString("/data/camera/jpeg-video")
        + "/timelapse_%03d.jpg' -an -c:v libx264 -bf 0 -preset ultrafast -tune zerolatency -crf 22 -threads 1 -x264-params sync-lookahead=0:ref=1 -pix_fmt yuv420p '"
        + QString("/data/camera/video") + "/timelapse_tmp.mp4' 2>" + shellQuote(ffmpegErrLog);
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(1);
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "ret : " << ret
                << "create video cmd: " << cmd;

    {
        QFile errFile(ffmpegErrLog);
        if (errFile.open(QIODevice::ReadOnly)) {
            QByteArray data = errFile.readAll();
            errFile.close();
            if (!data.isEmpty()) {
                qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                            << "ffmpeg stderr: " << QString::fromUtf8(data.constData(), data.size());
            }
        }
        ffsdk::FileManager::remove(ffmpegErrLog.toStdString());
    }

    QString tmpMp4 = QString("/data/camera/video") + "/timelapse_tmp.mp4";
    QString finalMp4 = QString("/data/camera/video") + "/" + baseName + ".mp4";

    if (ret != 0) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                    << "create video failed, delete broken mp4: " << tmpMp4;
        ffsdk::FileManager::remove(tmpMp4.toStdString());
        ffsdk::FileManager::remove((QString("/data/camera/video") + "/" + baseName + ".bmp").toStdString());
        sync();
    } else {
        cmd = "mv -f " + shellQuote(tmpMp4) + " " + shellQuote(finalMp4);
        if (system(cmd.toStdString().c_str()) != 0) {
            qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                        << "rename video failed, try cp: " << finalMp4;
            cmd = "cp -f " + shellQuote(tmpMp4) + " " + shellQuote(finalMp4);
            int cpRet = system(cmd.toStdString().c_str());
            sync();
            if (cpRet != 0) {
                qCritical() << "../source/mainWindow.cpp" << __FUNCTION__
                            << "cp video also failed, keep tmp: " << tmpMp4;
            } else {
                ffsdk::FileManager::remove(tmpMp4.toStdString());
                sync();
            }
        }
        sync();
    }

    QFile videoFile(finalMp4);
    if (videoFile.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(finalMp4.toStdString());
        sync();
        sleep(1);
        win->m_appClient->uploadDelayVideo(finalMp4);
        if (win->m_polarClient->m_connected) {
            win->m_polarClient->sendPolarCameraVideo(QString("/data/camera/video") + "/" + rawName + ".mp4");
        }
    } else {
        qCritical() << finalMp4 << " file not exist";
    }

    QString iconSrc = "/data/" + baseName + ".bmp";
    QString iconDst = QString("/data/camera/video") + "/" + baseName + ".bmp";
    QFileInfo srcInfo(iconSrc);
    qDebug() << __FUNCTION__ << 3665 << "video icon source:" << iconSrc
             << "exists:" << (srcInfo.exists() ? "true" : "false")
             << "size:" << QString::number(srcInfo.size(), 10);
    if (!srcInfo.exists() || srcInfo.size() <= 0) {
        qCritical() << __FUNCTION__ << 3669 << "video icon source check failed:" << iconSrc;
    } else {
        cmd = "cp " + shellQuote(iconSrc) + " " + shellQuote(iconDst);
        qDebug() << __FUNCTION__ << 3674 << "videoIcon copy cmd:" << cmd;
        ret = system(cmd.toStdString().c_str());
        sync();
        QFileInfo dstInfo(iconDst);
        qDebug() << __FUNCTION__ << 3679 << "video icon copy result:" << ret
                 << "target:" << iconDst
                 << "exists:" << (dstInfo.exists() ? "true" : "false")
                 << "size:" << QString::number(dstInfo.size(), 10);
        if (!dstInfo.exists() || dstInfo.size() <= 0) {
            qCritical() << __FUNCTION__ << 3684 << "video icon copy check failed:" << iconDst;
        }
    }

    QDir picDir(srcDir);
    if (picDir.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(srcDir.toStdString());
        sync();
        sleep(1);
    } else {
        qCritical() << srcDir << " folder not exist";
    }

    std::vector<ffsdk::FileInfo> jpgDirs;
    std::vector<std::string> jpgSuffix;
    jpgSuffix.emplace_back(std::string(".jpg"));
    if (ffsdk::FileManager::entryList(jpgDirs, QString("/data/camera/jpeg").toStdString(), false, false, true, "", jpgSuffix) == 0) {
        if (jpgDirs.size() > 11) {
            for (size_t i = 11; i < jpgDirs.size(); ++i) {
                QString dirPath = QString("/data/camera/jpeg") + "/" + QString::fromStdString(jpgDirs[i].name);
                ffsdk::FileManager::removeDir(dirPath.toStdString(), true);
                qCritical() << "removeDir : " << dirPath;
                sync();
            }
        }
        sync();
    } else {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "entrylist error";
    }
    jpgDirs.clear();

    std::vector<ffsdk::FileInfo> videoFiles;
    std::vector<std::string> videoSuffix;
    videoSuffix.emplace_back(std::string(".avi"));
    videoSuffix.emplace_back(std::string(".mp4"));
    if (ffsdk::FileManager::entryList(videoFiles, QString("/data/camera/video").toStdString(), false, false, true, "", videoSuffix) == 0) {
        if (videoFiles.size() > 20) {
            for (size_t i = 20; i < videoFiles.size(); ++i) {
                QString videoPrefix = QString("/data/camera/video") + "/";
                QString name = QString::fromStdString(videoFiles[i].name);
                QFileInfo vi(name);
                QString removePath = videoPrefix + name;
                QString removeBmp = videoPrefix + vi.completeBaseName().trimmed() + ".bmp";
                ffsdk::FileManager::remove(removePath.toStdString());
                sync();
                ffsdk::FileManager::remove(removeBmp.toStdString());
                qCritical() << "removeVideo : " << QString().fromStdString(videoFiles[i].name);
            }
        }
        sync();
    } else {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "entrylist error";
    }
    videoFiles.clear();

    if (control) {
        control->suspendForEncode(false);
    }
    system("echo 3 > /proc/sys/vm/drop_caches");

    pthread_mutex_unlock(&win->m_pmtx_ac);
    return 0;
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
