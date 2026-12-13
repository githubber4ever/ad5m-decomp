// Consolidated 2026-12-13: printer_dialogs.cpp UnloadFilament /
// GuiderLevelPrint / GuiderWifi slots merged here by VA among siblings
// (see printer_dialogs.cpp header). -O2 Qt flags unchanged.
#include <QtCore/QCoreApplication>
#include <QtCore/QEvent>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>
#include <QtGui/QTextEdit>
#include <QtGui/QWidget>
#include <list>
#include <memory>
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
class Mutex {};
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

struct FanInfo {
    bool f0;
    bool f1;
    bool chamberFan;
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
};

class CameraFacade : public QObject {
public:
    uint8_t pad[0xa0 - sizeof(QObject)];
    CameraFacade();
    virtual ~CameraFacade();
    void clearCameraStreamer();
};

namespace WIFINAMESPACE {
struct wifi_ap_t {
    uint8_t data[4];
};
struct WifiInfo {
    uint8_t data[4];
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

// Stock TUs each own a file-local ICON_PATH (_ZL9ICON_PATH, 4B in
// .bss, e.g. NetworkStatic @0x6a203c / NetworkEth @0x6a2014; no global
// _Z9ICON_PATH exists). Keep this TU's copy file-local, not extern.
static QString ICON_PATH;

class SerialObject {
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

namespace ffupserver {
enum PackageType {
    PackageType_0 = 0,
    PackageType_1 = 1,
    PackageType_2 = 2,
    PackageType_3 = 3
};
} // namespace ffupserver

class UpdateManager {
public:
    void startInstallUpdatePackets();
    void getCurrentPacketDownloadProgress(ffupserver::PackageType &type, int &progress);
    void versionDetail(const QString &version, int &major, int &minor, int &patch);
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow (ff_batch9_qwidget_thunks.cpp)
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1b0 - 0x14];
    WIFINAMESPACE::Wifi *m_wifi;    // 0x1b0
    uint8_t pad_1b4[0x2e4 - 0x1b4];
    UpdateManager *m_updateManager; // 0x2e4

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

class Keyboard : public QDialog { // _ZTI8Keyboard base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static Keyboard *instKeyboard;
    uint8_t pad_14[0xc8 - 0x14];
    Keyboard(bool a, QString title, QString content, bool b, bool c, int d, int e, QString f, QWidget *parent = 0);
};

class GuiderQrencode : public QDialog { // _ZTI14GuiderQrencode base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static GuiderQrencode *instGuiderQrencode;
    uint8_t pad_14[0x18 - 0x14];
    GuiderQrencode(QWidget *parent = 0);
};

class Print : public QDialog { // _ZTI5Print base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp, print_ui.cpp)
public:
    static Print *instPrint;
};

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    uint8_t pad_14[0x28 - 0x14];
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString text);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static SelectDialog *instSelectDialog;
    uint8_t pad_14[0x18 - 0x14];
    SelectDialog(Icon_Type type, QString msg, QString okText, QString cancelText, QWidget *parent = 0);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static ConfirmDialog *instConfirmDialog;
    uint8_t pad_14[0x18 - 0x14];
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
    uint8_t pad_00[0x1c];
    QLabel *label_1c; // 0x1c
};

struct CloudSliceProgressDialog {
    uint8_t pad_00[0x08];
    QLabel *label_08;          // 0x08
    QProgressBar *progressBar; // 0x0c
};

struct GuiderFilament {
    QLabel *label_00;      // 0x00
    QWidget *w_04;         // 0x04
    QWidget *w_08;         // 0x08
    QWidget *w_0c;         // 0x0c
    QLabel *label_10;      // 0x10
    QPushButton *btn_14;   // 0x14
    QWidget *w_18;         // 0x18
    QWidget *w_1c;         // 0x1c
    uint8_t pad_20[0x2c - 0x20];
    QWidget *w_2c;         // 0x2c
    QWidget *w_30;         // 0x30
    uint8_t pad_34[0x38 - 0x34];
    QPushButton *btn_38;   // 0x38
};

struct License {
    uint8_t pad_00[0x04];
    QTextEdit *textEdit; // 0x04
};

struct CloudDownLoadProgress {
    uint8_t pad_00[0x04];
    QProgressBar *progressBar; // 0x04
    uint8_t pad_08[0x10 - 0x08];
    QLabel *label_10; // 0x10
};

struct FlashConfig {
    uint8_t pad_00[0x14];
    QLabel *label_14; // 0x14
    QLabel *label_18; // 0x18
};

struct UpdateMainDialog {
    QWidget *w_00; // 0x00
    QLabel *label_04; // 0x04
    QProgressBar *progressBar_08; // 0x08
    QWidget *w_0c; // 0x0c
    QWidget *w_10; // 0x10
    QWidget *w_14; // 0x14
    QWidget *w_18; // 0x18
    QWidget *w_1c; // 0x1c
    QWidget *w_20; // 0x20
    uint8_t pad_24[0x34 - 0x24];
    QWidget *w_34; // 0x34
    uint8_t pad_38[0x3c - 0x38];
    QLabel *label_3c; // 0x3c
};

struct NetworkStatic {
    uint8_t pad_00[0x04];
    QLabel *label_04;    // 0x04
    QLabel *label_08;    // 0x08
    QLabel *label_0c;    // 0x0c
    QLabel *label_10;    // 0x10
    QLabel *label_14;    // 0x14
    QLabel *label_18;    // 0x18
    QLabel *label_1c;    // 0x1c
    QLabel *label_20;    // 0x20
    uint8_t pad_24[0x28 - 0x24];
    QPushButton *btn_28; // 0x28
};

struct NetworkEth {
    uint8_t pad_00[0x04];
    QLabel *label_04;    // 0x04
    uint8_t pad_08[0x10 - 0x08];
    QPushButton *btn_10; // 0x10
    QPushButton *btn_14; // 0x14
};

struct GuiderLevelPrint {
    QWidget *w_00;    // 0x00
    uint8_t pad_04[0x08 - 0x04];
    QWidget *w_08;    // 0x08
    uint8_t pad_0c[0x20 - 0x0c];
    QWidget *w_20;    // 0x20
    QLabel *label_24; // 0x24
    QLabel *label_28; // 0x28
    uint8_t pad_2c[0x30 - 0x2c];
    QLabel *w_30;     // 0x30
    QWidget *w_34;    // 0x34
    QWidget *w_38;    // 0x38
    QLabel *w_3c;     // 0x3c
    QWidget *w_40;    // 0x40
    QLabel *w_44;     // 0x44
    uint8_t pad_48[0x4c - 0x48];
    QWidget *w_4c;    // 0x4c
    QLabel *w_50;     // 0x50
};

struct LoadFilament {
    uint8_t pad_00[0x08];
    QWidget *w_08;       // 0x08
    QLabel *label_0c;    // 0x0c
    QPushButton *w_10;   // 0x10
    QPushButton *btn_14; // 0x14
    QWidget *w_18;       // 0x18
    uint8_t pad_1c[0x28 - 0x1c];
    QWidget *w_28;       // 0x28
};

struct UnloadFilament {
    uint8_t pad_00[0x08];
    QWidget *w_08;       // 0x08
    QLabel *label_0c;    // 0x0c
    QWidget *w_10;       // 0x10
    QPushButton *btn_14; // 0x14
    QWidget *w_18;       // 0x18
    QWidget *w_1c;       // 0x1c
    QWidget *w_20;       // 0x20
    uint8_t pad_24[0x4c - 0x24];
    QWidget *w_4c;       // 0x4c
};

struct ChangeFilament {
    uint8_t pad_00[0x08];
    QWidget *w_08;       // 0x08
    QLabel *label_0c;    // 0x0c
    QPushButton *w_10;   // 0x10
    QPushButton *btn_14; // 0x14
    QWidget *w_18;       // 0x18
    uint8_t pad_1c[0x28 - 0x1c];
    QWidget *w_28;       // 0x28
};

struct SetFanDialog {
    uint8_t pad_00[0x04];
    QLabel *label_04; // 0x04
};

struct GuiderWifi {
    uint8_t pad_00[0x34];
    QWidget *w_34; // 0x34
};

struct WaitTempArrive {
    uint8_t pad_00[0x0c];
    QLabel *label_0c; // 0x0c
};

struct Home {
    uint8_t pad_00[0x5c];
    QPushButton *btn_5c; // 0x5c
    QLabel *label_60;    // 0x60
    uint8_t pad_64[0x6c - 0x64];
    QLabel *label_6c;    // 0x6c
    QLabel *label_70;    // 0x70
    QLabel *label_74;    // 0x74
    uint8_t pad_78[0x7c - 0x78];
    QLabel *label_7c;    // 0x7c
    uint8_t pad_80[0x84 - 0x80];
    QLabel *label_84;    // 0x84
    uint8_t pad_88[0x90 - 0x88];
    QLabel *label_90;    // 0x90
    uint8_t pad_94[0x98 - 0x94];
    QLabel *label_98;    // 0x98
    uint8_t pad_9c[0xa0 - 0x9c];
    QLabel *label_a0;    // 0xa0
    uint8_t pad_a4[0xac - 0xa4];
    QLabel *label_ac;    // 0xac
    uint8_t pad_b0[0xb4 - 0xb0];
    QLabel *label_b4;    // 0xb4
};

} // namespace Ui

class QTableWidgetItem;

class GuiderLevelPrint : public QDialog { // _ZTI16GuiderLevelPrint base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    static GuiderLevelPrint *instGuiderLevelPrint;
    GuiderLevelPrint(QWidget *parent = 0);

    Ui::GuiderLevelPrint *ui; // 0x14
    SerialObject *m_serial;   // 0x18
    uint8_t pad_1c[0x154 - 0x1c];
    int m_remainTime;         // 0x154
    int m_field158;           // 0x158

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
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::CloudSliceQueueDialog *ui; // 0x14
    bool m_closed;                 // 0x18 (set in closeEvent, ff_batch7_ui2.cpp)

    void sig_cancelQueue();
    void setQueueNumber(int num);
    void on_btn_cancel_clicked();
};

class ProgressDialog : public QDialog { // _ZThn8_N14ProgressDialogD* thunk (ff_batch9_qwidget_thunks.cpp)
public:
    Ui::ProgressDialog *ui; // 0x14
    int m_max;              // 0x18

    void setValue(int value);
    void setMax(int max);
};

class SetParameter : public QDialog { // _ZTI12SetParameter base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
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
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::CloudSliceProgressDialog *ui; // 0x14
    bool m_closed;                    // 0x18 (set in closeEvent, ff_batch7_ui2.cpp)

    void sig_cancelSlice();
    void setProgressValue(int value);
    void on_btn_cancel_clicked();
};

// Singleton stubs for cross-dialog navigation from the consolidated
// printer_dialogs.cpp slots below (firmwareExe .symtab statics:
// SelectFilament::instSelectFilament @0x6a2068, CustomTemp::
// instCustomTemp @0x6a2190, GuiderStart::instGuiderStart @0x6a2214,
// GuiderFilament::instGuiderFilament @0x6a2228,
// GuiderLevelPrint::instGuiderLevelPrint @0x6a223c; each 4B .bss).
class SelectFilament : public QWidget {
public:
    uint8_t pad0[0x08];
    SelectFilament(QWidget *parent = 0);
    static SelectFilament *instSelectFilament;
};

class CustomTemp : public QWidget {
public:
    uint8_t pad0[0x0c];
    CustomTemp(QWidget *parent = 0);
    static CustomTemp *instCustomTemp;
};

class GuiderStart : public QWidget {
public:
    uint8_t pad0[0x00];
    GuiderStart(QWidget *parent = 0);
    static GuiderStart *instGuiderStart;
};

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::GuiderFilament *ui; // 0x14
    QTimer *m_timer;        // 0x18
    SerialObject *m_serial; // 0x1c
    int m_targetTemp;       // 0x20
    int m_field24;          // 0x24
    int m_field28;          // 0x28
    bool m_isIdle;          // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;            // 0x34
    int m_field38;          // 0x38
    int m_field3c;          // 0x3c

    static GuiderFilament *instGuiderFilament;
    GuiderFilament(QWidget *parent = 0);

    void initWidget();
    void on_cancel_clicked();
    void on_print_clicked();
    void on_load_clicked();
    void showFilamentType(Filament_Type type);
};

class License : public QDialog { // _ZTI7License base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    Ui::License *ui; // 0x14
    QFile m_file;    // 0x18
    bool m_flag;     // 0x20

    void initWidget();
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    Ui::CloudDownLoadProgress *ui; // 0x14
    uint8_t pad_18[0x20 - 0x18];
    int m_max; // 0x20

    void setValue(int value);
};

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::GuiderWifi *ui;                          // 0x14
    uint8_t pad_18[0x28 - 0x18];
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList; // +0x28 (8B -> 0x30)
    uint8_t pad_30[0x38 - 0x30];
    QString m_connectedSsid;                      // +0x38
    WIFINAMESPACE::WifiInfo m_wifiInfo;           // +0x3c (4B -> 0x40)
    uint8_t pad_40[0x64 - 0x40];
    WIFINAMESPACE::Wifi *m_wifi;                  // +0x64
    bool m_isScanning;                            // +0x68
    uint8_t pad_69[0x6c - 0x69];
    int m_pageIndex; // +0x6c
    uint8_t pad_70[0x78 - 0x70];
    bool m_isConnected; // 0x78 (printer_dialogs name for ff m_isConnecting slot)

    void sig_hideOneLableDialog();
    void closeOneLabelDialog();
    void endInitWiFiListAndShow();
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
    void startInitWiFiList();
    void getWIFIList();
    void getShowList(int page);
    void on_drop_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class NetworkStatic : public QDialog { // _ZTI13NetworkStatic base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::NetworkStatic *ui; // 0x14
    bool m_inputEnabled;   // 0x18
    uint8_t pad_19[0x1c - 0x19];
    int m_editType;        // 0x1c

    bool eventFilter(QObject *watched, QEvent *event);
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
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad_14[0x1d - 0x14];
    bool m_isForce;               // 0x1d
    uint8_t pad_1e[0x20 - 0x1e];
    Ui::UpdateMainDialog *ui;     // 0x20

    void on_btnUpdate_clicked();
    void updateBtn(bool show);
    void updateProgress();
};

class NetworkEth : public QDialog { // _ZTI10NetworkEth base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::NetworkEth *ui; // 0x14
    QTimer *m_timer;    // 0x18

    void connectedStyle(QString ip);
    void notConnectedStyle();
    void changeConnectedStatus();
    void on_switchEth_clicked();
};

class FlashConfig : public QWidget {
public:
    Ui::FlashConfig *ui; // 0x14

    void setRegisterCode();
    void printerNameChange();
};

class LoadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::LoadFilament *ui;       // 0x14
    QTimer *m_timer;            // 0x18
    SerialObject *m_serial;     // 0x1c
    int m_targetTemp;           // 0x20
    int m_field24;              // 0x24
    int m_field28;              // 0x28
    bool m_isIdle;              // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;                // 0x34
    int m_field38;              // 0x38
    int m_field3c;              // 0x3c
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
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::UnloadFilament *ui; // 0x14
    QTimer *m_timer;        // 0x18
    SerialObject *m_serial; // 0x1c
    int m_targetTemp;       // 0x20
    int m_field24;          // 0x24
    int m_field28;          // 0x28
    bool m_isIdle;          // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;            // 0x34

    void moveCenter();
    void closeWidget();
    void showFilamentType(Filament_Type type);
    void on_start_clicked();
    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnPA_clicked();
    void on_btnPAHT_clicked();
    void on_btnPA_CF_clicked();
    void on_btnPET_CF_clicked();
    void on_defineType_clicked();
    void getTempValue(int temp);
};

class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    Ui::ChangeFilament *ui;     // 0x14
    QTimer *m_timer;            // 0x18
    SerialObject *m_serial;     // 0x1c
    int m_targetTemp;           // 0x20
    int m_field24;              // 0x24
    int m_field28;              // 0x28
    bool m_isIdle;              // 0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    Filament_Type m_filType;    // 0x34
    int m_state;                // 0x38
    int m_field3c;              // 0x3c
    int m_field40;              // 0x40

    void showFilamentType(Filament_Type type, bool flag);
    void initWidget();
    void moveCenter();
    void closeWidget();
    void on_start_clicked();
};

// SetFanDialog derives directly from QDialog in firmwareExe
// (_ZTI12SetFanDialog base typeinfo = _ZTI7QDialog, and qt_metacall
// calls QDialog::qt_metacall; Ui_SetFanDialog::setupUi takes QDialog*).
// QDialog adds no storage over QWidget (both 0x14 with Qt 4.8.6), so
// ui stays at +0x14 (on_chamberDec_clicked loads [this+20]).
class SetFanDialog : public QDialog {
public:
    Ui::SetFanDialog *ui;   // 0x14
    uint8_t pad_18[0x1c - 0x18];
    float m_chamberSpeed;   // 0x1c
    SerialObject *m_serial; // 0x20

    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
};

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    void oneButtonDialogShow(Icon_Type type, QString text);
};

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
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

    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    void polarSwitch();
    void on_save_clicked();
    void disconnectedPolarCloud();
    void connectedPolarCloud();
    void receiveData(QString data);
    void on_polarSelectShowBtn_clicked();
    void slot_disconnectDialog();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class Scanner : public QDialog { // _ZTI7Scanner base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;

    void on_clear_pressed();
    void on_ok_pressed();
    void showScanStr(QString str);
    void on_lineEdit_pressed();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x001901a8
// SYMBOL: _ZN16GuiderLevelPrint15doStartLevelingEv
void GuiderLevelPrint::doStartLeveling()
{
    m_serial->setCanPoweroff(false);
    ui->w_20->show();
    ui->w_08->hide();
    ui->w_34->setStyleSheet("background-image: url(:/res/icon/home/step1.png);");
    ui->w_40->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->w_38->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->w_4c->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->w_44->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->w_30->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->w_3c->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->w_50->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->w_44->setText(tr("Homing"));
    ui->w_30->setText(tr("Leveling"));
    ui->w_3c->setText(tr("Vibration"));
    ui->w_50->setText(tr("Completed"));
    ui->w_4c->show();
    ui->w_50->show();
    m_remainTime = 490;
    m_field158 = 0;
    ui->label_24->setText("");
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
    ui->w_34->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_40->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_38->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_4c->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_44->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_30->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_3c->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_50->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->label_28->setText(tr("Completed") + " !");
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

// Moved from printer_dialogs.cpp (was anchor 0x0x00191704; rehome pending, toml out of scope)
// Symbol: _ZN16GuiderLevelPrint20on_zAutoStop_clickedEv
void GuiderLevelPrint::on_zAutoStop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0019174c; rehome pending, toml out of scope)
// Symbol: _ZN16GuiderLevelPrint21on_zAutoAgain_clickedEv
void GuiderLevelPrint::on_zAutoAgain_clicked()
{
    ui->w_20->setVisible(true);
    ui->w_08->setVisible(false);
    ui->w_00->setVisible(false);
    QTimer::singleShot(10, this, "1doAutoCalibration()");
}

// ADDRESS: FIRMWAREEXE 0x00191788
// SYMBOL: _ZN16GuiderLevelPrint13preTestShaperEv
void GuiderLevelPrint::preTestShaper()
{
    ui->w_34->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_40->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_38->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->w_4c->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->w_44->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_30->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_3c->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->w_50->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    QTimer::singleShot(50, this, "1startTestShaper()");
}

// ADDRESS: FIRMWAREEXE 0x00191998
// SYMBOL: _ZN16GuiderLevelPrint18completeTestShaperEv
void GuiderLevelPrint::completeTestShaper()
{
    ui->w_34->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_40->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_38->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w_4c->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->w_44->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_30->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_3c->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w_50->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    QTimer::singleShot(500, this, "1startSavePrinter()");
}

// ADDRESS: FIRMWAREEXE 0x00191ba0
// SYMBOL: _ZN16GuiderLevelPrint13doStartShaperEv
void GuiderLevelPrint::doStartShaper()
{
    m_serial->cmdShaperCalibration();
    sig_shapeComplete();
}

// Moved from printer_dialogs.cpp (was anchor 0x0x00191be0; rehome pending, toml out of scope)
// Symbol: _ZN16GuiderLevelPrint15on_back_clickedEv
void GuiderLevelPrint::on_back_clicked()
{
    if (!GuiderStart::instGuiderStart) {
        GuiderStart::instGuiderStart = new GuiderStart(0);
    }
    GuiderStart::instGuiderStart->setVisible(true);
    close();
}

// Moved from printer_dialogs.cpp (was anchor 0x0x00191c24; rehome pending, toml out of scope)
// Symbol: _ZN16GuiderLevelPrint15on_drop_clickedEv
void GuiderLevelPrint::on_drop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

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

// ADDRESS: FIRMWAREEXE 0x000d2a5c
// SYMBOL: _ZN14ProgressDialog8setValueEi
void ProgressDialog::setValue(int value)
{
    int percent;
    if (value < m_max) {
        percent = (int)((float)value / (float)m_max * 100.0f);
        if (percent <= 0)
            return;
    } else {
        percent = (value == m_max) ? 100 : 1;
    }
    ui->progressBar->setValue(percent);
    ui->progressBar->repaint();
}

// qDebug() stream clone matching stock ProgressDialog::setMax codegen
// (heap Stream, fromAscii temporaries streamed without quotes, maybeSpace
// separators; cf. QDebug clone in ff_batch11_mainwindow.cpp).
class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline ~QDebug() {
        if (!--stream->ref) {
            if (stream->message_output) {
                qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
            }
            delete stream;
        }
    }
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << t; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

// ADDRESS: FIRMWAREEXE 0x000d2ab4
// SYMBOL: _ZN14ProgressDialog6setMaxEi
void ProgressDialog::setMax(int max)
{
    qDebug() << QString::fromAscii("../source/dialog/progressdialog.cpp") << QString::fromAscii("setMax") << max;
    m_max = max;
}

// ADDRESS: FIRMWAREEXE 0x00128298
// SYMBOL: _ZN12SetParameter19on_decrease_clickedEv
void SetParameter::on_decrease_clicked()
{
    m_cur--;
    if (m_cur <= m_min) {
        m_cur = m_min;
    }
    ui->label_1c->setText(QString().number(m_cur));
}

// ADDRESS: FIRMWAREEXE 0x0012832c
// SYMBOL: _ZN12SetParameter19on_increase_clickedEv
void SetParameter::on_increase_clicked()
{
    m_cur++;
    if (m_cur >= m_max) {
        m_cur = m_max;
    }
    ui->label_1c->setText(QString().number(m_cur));
}

// ADDRESS: FIRMWAREEXE 0x002648a8
// SYMBOL: _ZN24CloudSliceProgressDialog16setProgressValueEi
void CloudSliceProgressDialog::setProgressValue(int value)
{
    value = qBound(0, value, 100);
    ui->progressBar->setValue(value);
    ui->label_08->setText(QString("%1%").arg(value));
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

// ADDRESS: FIRMWAREEXE 0x0018d238
// SYMBOL: _ZN14GuiderFilament10initWidgetEv
void GuiderFilament::initWidget()
{
    ui->w_30->hide();
    ui->w_08->show();
    ui->btn_14->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#000000;font-weight:bold;border-radius:10px;");
    ui->btn_14->setEnabled(false);
    ui->label_00->setText(tr("Load the filament"));
    ui->label_10->setText(tr("Please load the filament according to the instructions below. \nClick [Load]"));
    ui->label_10->setStyleSheet("color: #FFFFFF;font: 20px;");
    m_isIdle = false;
    m_field24 = 0;
    m_field28 = 0;
    m_targetTemp = 220;
    m_field38 = 40;
    m_timer->stop();
    m_state = 0;
    ui->btn_14->setText("PLA");
    ui->btn_38->setText("PLA");
    ui->w_18->show();
    ui->w_0c->hide();
    ui->w_04->show();
    ui->w_1c->setStyleSheet("background-image: url(:/res/icon/filament/loadStepPro.png);background-repeat: no-repeat;color:#FFFFFF");
}

// ADDRESS: FIRMWAREEXE 0x0018d4ac
// SYMBOL: _ZN14GuiderFilament16showFilamentTypeE13Filament_Type
void GuiderFilament::showFilamentType(Filament_Type type)
{
    switch (type) {
    case Filament_Type_1:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PLA");
        break;
    case Filament_Type_2:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PLA-CF");
        break;
    case Filament_Type_3:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("ABS");
        break;
    case Filament_Type_4:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PETG");
        break;
    case Filament_Type_5:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PETG-CF");
        break;
    case Filament_Type_6:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PA");
        break;
    case Filament_Type_7:
        m_field3c = 120;
        m_field38 = 70;
        ui->btn_14->setText("TPU");
        break;
    case Filament_Type_8:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PC");
        break;
    case Filament_Type_9:
        ui->btn_14->setText("PAHT");
        break;
    case Filament_Type_11:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PET-CF");
        break;
    case Filament_Type_10:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText("PA-CF");
        break;
    case Filament_Type_12:
        m_field3c = 300;
        m_field38 = 40;
        ui->btn_14->setText(tr("Custom"));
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
    ui->w_18->hide();
    ui->w_0c->show();
    m_serial->setNozzleHeat(m_targetTemp);
    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    m_state = 1;
    ui->w_2c->hide();
    ui->w_04->hide();
    ui->btn_14->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#000000;font-weight:bold;border-radius:10px;");
    ui->btn_14->setEnabled(false);
    int temp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
    ui->label_10->setStyleSheet("color: #FFFFFF;font: 20px;");
    ui->label_10->setText(tr("Preheating...   ") + QString::number(temp) + "/" + QString::number(m_targetTemp) + "\xe2\x84\x83");
}

// ADDRESS: FIRMWAREEXE 0x0018dc00
// SYMBOL: _ZN14GuiderFilament17on_cancel_clickedEv
void GuiderFilament::on_cancel_clicked()
{
    m_state = 0;
    ui->label_10->setText(tr(""));
    ui->label_10->setStyleSheet("color: #FFFFFF;font: 20px;");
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

// ADDRESS: FIRMWAREEXE 0x00199418
// SYMBOL: _ZN7License10initWidgetEv
void License::initWidget()
{
    QFont font = ui->textEdit->font();
    font.setPointSize(15);
    ui->textEdit->setFont(font);
    ui->textEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_flag = true;
    m_file.setFileName(":/res/icon/info/licenses.txt");
    if (m_file.exists()) {
        m_file.open(QIODevice::ReadOnly | QIODevice::Text);
        QTimer::singleShot(1, this, "1showLicenses()");
    }
}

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
    ui->label_10->setText(QString("%1%").arg(percent));
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0023773c; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi19closeOneLabelDialogEv
void GuiderWifi::closeOneLabelDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        QWidget *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        w->hide();
    }
}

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

// Moved from printer_dialogs.cpp (was anchor 0x0x00237820; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi22endInitWiFiListAndShowEv
void GuiderWifi::endInitWiFiListAndShow()
{
    sig_hideOneLableDialog();
    m_isScanning = false;
}

// Moved from printer_dialogs.cpp (was anchor 0x0x00237830; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi13closeKeyboardEv
void GuiderWifi::closeKeyboard()
{
    ui->w_34->setEnabled(true);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0023783c; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi12enableSwitchEv
void GuiderWifi::enableSwitch()
{
    ui->w_34->setEnabled(true);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x00237b80; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi24changeUIForWIFIConnectedE7QString
void GuiderWifi::changeUIForWIFIConnected(QString ssid)
{
    m_connectedSsid = ssid;
    m_isConnected = true;
    QTimer::singleShot(1000, this, "1on_drop_clicked()");
}

// Moved from printer_dialogs.cpp (was anchor 0x0x00237ba8; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi15on_drop_clickedEv
void GuiderWifi::on_drop_clicked()
{
    if (!GuiderLevelPrint::instGuiderLevelPrint) {
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    }
    GuiderLevelPrint::instGuiderLevelPrint->setVisible(true);
    close();
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0023817c; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi16connectedEapWifiEv
void GuiderWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_wifiInfo);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0023b348; rehome pending, toml out of scope)
// Symbol: _ZN10GuiderWifi17startInitWiFiListEv
void GuiderWifi::startInitWiFiList()
{
    m_wifi->scan(m_apList);
    getWIFIList();
    getShowList(m_pageIndex);
}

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

// ADDRESS: FIRMWAREEXE 0x0011185c
// SYMBOL: _ZN13NetworkStatic15setDisableInputEv
void NetworkStatic::setDisableInput()
{
    m_inputEnabled = false;
    ui->label_10->setEnabled(false);
    ui->label_18->setEnabled(false);
    ui->label_0c->setEnabled(false);
    ui->label_1c->setEnabled(false);
    ui->label_10->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_18->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_0c->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_1c->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #2E2E2E;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_0c->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkIp()));
    ui->label_18->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway()));
    ui->label_1c->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask()));
    ui->label_10->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()));
}

// ADDRESS: FIRMWAREEXE 0x00111cf0
// SYMBOL: _ZN13NetworkStatic14setEnableInputEv
void NetworkStatic::setEnableInput()
{
    m_inputEnabled = true;
    ui->label_10->setEnabled(true);
    ui->label_18->setEnabled(true);
    ui->label_0c->setEnabled(true);
    ui->label_1c->setEnabled(true);
    ui->label_10->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_18->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_0c->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_1c->setStyleSheet("QLabel{border:0px solid #FFFFFF;background-color: #000000;color: #FFFFFF;font: 24px;border-radius:5px;}");
    ui->label_0c->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkIp()));
    ui->label_18->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway()));
    ui->label_1c->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask()));
    ui->label_10->setText(QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()));
}

// ADDRESS: FIRMWAREEXE 0x00112184
// SYMBOL: _ZN13NetworkStatic16setConnectStatusEb
void NetworkStatic::setConnectStatus(bool status)
{
    if (status) {
        ui->btn_28->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        setDisableInput();
    } else {
        ui->btn_28->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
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

// ADDRESS: FIRMWAREEXE 0x001818c0
// SYMBOL: _ZN16UpdateMainDialog14updateProgressEv
void UpdateMainDialog::updateProgress()
{
    int progress;
    ffupserver::PackageType type;
    MainWindow::instMainWindow->m_updateManager->getCurrentPacketDownloadProgress(type, progress);
    switch (type) {
    case ffupserver::PackageType_0:
        ui->label_04->setText(tr("kernel downloading..."));
        break;
    case ffupserver::PackageType_1:
        ui->label_04->setText(tr("control downloading..."));
        break;
    case ffupserver::PackageType_2:
        ui->label_04->setText(tr("library downloading..."));
        break;
    case ffupserver::PackageType_3:
        ui->label_04->setText(tr("software downloading..."));
        break;
    default:
        break;
    }
    ui->progressBar_08->setValue(progress);
    QCoreApplication::processEvents();
    ui->w_10->hide();
    ui->w_0c->hide();
    ui->w_14->hide();
    ui->w_1c->hide();
    ui->w_18->hide();
    ui->w_34->hide();
    ui->w_20->hide();
    ui->w_00->show();
}

// ADDRESS: FIRMWAREEXE 0x00181b04
// SYMBOL: _ZN16UpdateMainDialog9updateBtnEb
void UpdateMainDialog::updateBtn(bool show)
{
    ui->w_14->setVisible(show & !m_isForce);
    ui->w_10->setVisible(show & !m_isForce);
    ui->w_0c->setVisible(show & !m_isForce);
    ui->w_1c->setVisible(show & m_isForce);
    ui->w_18->setVisible(show & m_isForce);
    if (m_isForce) {
        ui->label_04->setText(tr("There is a new firmware version.\nUpdate it"));
    } else {
        ui->label_04->setText(tr("There is a new firmware version.\nUpdate it ?"));
    }
}

// ADDRESS: FIRMWAREEXE 0x001823dc
// SYMBOL: _ZN16UpdateMainDialog20on_btnUpdate_clickedEv
void UpdateMainDialog::on_btnUpdate_clicked()
{
    ui->w_00->hide();
    ui->w_34->show();
    ui->w_20->hide();
    ui->label_3c->setText(tr("Installing..."));
    ui->w_10->hide();
    ui->w_14->hide();
    ui->w_0c->hide();
    ui->w_1c->hide();
    ui->w_18->hide();
    update();
    repaint();
    QCoreApplication::processEvents();
    sleep(3);
    MainWindow::instMainWindow->m_updateManager->startInstallUpdatePackets();
}

// ADDRESS: FIRMWAREEXE 0x0010b5b4
// SYMBOL: _ZN10NetworkEth14connectedStyleE7QString
void NetworkEth::connectedStyle(QString ip)
{
    ui->btn_10->setStyleSheet("border:0px;color:#FFFFFF;font:20px;");
    ui->btn_10->setIcon(QIcon(ICON_PATH + "settings/network/cicrle_green.png"));
    ui->label_04->setStyleSheet("color: #FFFFFF;font: 18px;");
    ui->btn_10->setText(tr("Connected"));
    ui->label_04->setText(tr("IP Address: ") + ip);
}

// ADDRESS: FIRMWAREEXE 0x0010b7b8
// SYMBOL: _ZN10NetworkEth17notConnectedStyleEv
void NetworkEth::notConnectedStyle()
{
    ui->btn_10->setStyleSheet("border:0px;color:#BBBBBB;font:20px;");
    ui->btn_10->setIcon(QIcon(ICON_PATH + "settings/network/cicrle.png"));
    ui->label_04->setStyleSheet("color: #8EA2BF;font: 18px;");
    ui->btn_10->setText(tr("No connection"));
    ui->label_04->setText(tr("Please plug the network cable into the\nethernet socket on the back of the printer."));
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
        ui->btn_14->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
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
        ui->btn_14->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    }
}

// ADDRESS: FIRMWAREEXE 0x0012212c
// SYMBOL: _ZN11FlashConfig17printerNameChangeEv
void FlashConfig::printerNameChange()
{
    ui->label_18->setText(
        QString::fromStdString(getConfigFile()->configFile()->getFlashCloudAccount()).trimmed());
    ui->label_14->setText(
        QString::fromStdString(getConfigFile()->configFile()->getFlashCloudRegCode()).trimmed());
}

// ADDRESS: FIRMWAREEXE 0x001222e0
// SYMBOL: _ZN11FlashConfig15setRegisterCodeEv
void FlashConfig::setRegisterCode()
{
    ui->label_14->setText(
        QString::fromStdString(getConfigFile()->configFile()->getFlashCloudRegCode()).trimmed());
    update();
}

// ADDRESS: FIRMWAREEXE 0x0011ab64
// SYMBOL: _ZN12LoadFilament10initWidgetEv
void LoadFilament::initWidget()
{
    ui->w_10->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#3993FA;font-weight:bold;border-radius:10px;");
    ui->w_10->setEnabled(true);
    m_targetTemp = 220;
    m_field38 = 40;
    m_isIdle = false;
    m_field24 = 0;
    m_field28 = 0;
    m_filType = getConfigFile()->configFile()->getFilamentType();
    m_field3c = 300;
    m_timer->stop();
    m_state = 0;
    showFilamentType(m_filType, false);
    ui->w_08->hide();
    ui->btn_14->show();
    ui->w_28->hide();
    ui->label_0c->setStyleSheet("color: #FFFFFF;font: 18px;");
    ui->label_0c->setText(tr("Please load the filament according to the instructions \nbelow.  Click [Load]"));
    m_serial->setNozzleHeat(0);
    m_serial->sendGcodeCmd("M82", true, APIType_0, false, false);
    ui->w_18->setStyleSheet("background-image: url(:/res/icon/filament/loadStepPro.png);background-repeat: no-repeat;color:#FFFFFF");
}

// ADDRESS: FIRMWAREEXE 0x0011b55c
// SYMBOL: _ZN12LoadFilament16on_start_clickedEv
void LoadFilament::on_start_clicked()
{
    if (m_state == 0) {
        ui->w_10->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#3E3E3E;font-weight:bold;border-radius:10px;");
        ui->w_10->setEnabled(false);
        ui->w_08->show();
        ui->btn_14->hide();
        ui->btn_14->setText(tr("Start"));
        ui->w_28->hide();
        m_serial->setNozzleHeat(m_targetTemp);
        m_state = 1;
        ui->label_0c->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->label_0c->setText(tr("Heating, please wait..."));
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        MainWindow::instMainWindow->setOperationFilament(true);
        QTimer::singleShot(50, this, "1moveCenter()");
    } else if (m_state == 2) {
        m_state = 3;
        ui->w_08->hide();
        ui->btn_14->hide();
        ui->label_0c->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->label_0c->setText(tr("Loading, please wait..."));
    } else if (m_state == 5) {
        closeWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x0011b3e0
// SYMBOL: _ZN12LoadFilament11closeWidgetEv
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
        if (Print::instPrint != 0) {
            initWidget();
        } else {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
            initWidget();
        }
        return;
    }
    m_timer->stop();
    m_serial->setNozzleHeat(0);
    if (Print::instPrint != 0) {
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    } else {
        MainWindow::instMainWindow->setPrinterStatus(false, false);
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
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
        ui->w_10->setEnabled(false);
        ui->w_08->show();
        ui->btn_14->hide();
        ui->btn_14->setText(tr("Start"));
        ui->w_1c->hide();
        ui->label_0c->show();
        ui->w_10->show();
        ui->w_20->hide();
        ui->w_18->show();
        ui->w_4c->show();
        m_serial->setNozzleHeat(m_targetTemp);
        m_state = 1;
        ui->label_0c->setStyleSheet("color: #ED516D;font: 20px;");
        ui->label_0c->setText(tr("Heating, please wait..."));
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        QTimer::singleShot(50, this, "1moveCenter()");
    } else if (m_state == 2) {
        m_state = 3;
        ui->w_08->hide();
        ui->btn_14->hide();
        ui->label_0c->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->label_0c->setText(tr("Please press the extruder \nand put out fast."));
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

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f6a4; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament16on_close_clickedEv
void UnloadFilament::on_close_clicked()
{
    closeWidget();
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f6a8; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament27on_showFilamentType_clickedEv
void UnloadFilament::on_showFilamentType_clicked()
{
    if (!SelectFilament::instSelectFilament) {
        SelectFilament::instSelectFilament = new SelectFilament(0);
        SelectFilament::instSelectFilament->setVisible(true);
        QObject::connect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                         this, "1confirmType(Filament_Type,int)");
    }
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f704; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament11confirmTypeE13Filament_Typei
void UnloadFilament::confirmType(Filament_Type type, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                        this, "1confirmType(Filament_Type,int)");
    showFilamentType(type);
    m_targetTemp = temp;
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f738; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament17on_btnPLA_clickedEv
void UnloadFilament::on_btnPLA_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_Type_1);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f744; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament20on_btnPLA_CF_clickedEv
void UnloadFilament::on_btnPLA_CF_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_Type_2);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f750; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament17on_btnABS_clickedEv
void UnloadFilament::on_btnABS_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_Type_3);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f75c; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament18on_btnPETG_clickedEv
void UnloadFilament::on_btnPETG_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_Type_4);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f768; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament21on_btnPETG_CF_clickedEv
void UnloadFilament::on_btnPETG_CF_clicked()
{
    m_targetTemp = 250;
    showFilamentType(Filament_Type_5);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f774; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament16on_btnPA_clickedEv
void UnloadFilament::on_btnPA_clicked()
{
    m_targetTemp = 260;
    showFilamentType(Filament_Type_6);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f780; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament18on_btnPAHT_clickedEv
void UnloadFilament::on_btnPAHT_clicked()
{
    m_targetTemp = 280;
    showFilamentType(Filament_Type_9);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f78c; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament19on_btnPA_CF_clickedEv
void UnloadFilament::on_btnPA_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_Type_10);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f798; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament20on_btnPET_CF_clickedEv
void UnloadFilament::on_btnPET_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_Type_11);
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f7a4; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament21on_defineType_clickedEv
void UnloadFilament::on_defineType_clicked()
{
    if (!CustomTemp::instCustomTemp) {
        CustomTemp::instCustomTemp = new CustomTemp(0);
        CustomTemp::instCustomTemp->setVisible(true);
        QObject::connect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                         this, "1getTempValue(int)");
    }
}

// Moved from printer_dialogs.cpp (was anchor 0x0x0011f800; rehome pending, toml out of scope)
// Symbol: _ZN14UnloadFilament12getTempValueEi
void UnloadFilament::getTempValue(int temp)
{
    m_targetTemp = temp;
    showFilamentType(Filament_Type_12);
    QObject::disconnect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                        this, "1getTempValue(int)");
}

// ADDRESS: FIRMWAREEXE 0x001a5d68
// SYMBOL: _ZN14ChangeFilament10initWidgetEv
void ChangeFilament::initWidget()
{
    ui->w_10->setStyleSheet("color:#FFFFFF;font:20px;border:none;background-color:#3993FA;font-weight:bold;border-radius:10px;");
    ui->w_10->setEnabled(true);
    m_targetTemp = 220;
    m_field3c = 40;
    m_isIdle = false;
    m_field24 = 0;
    m_field28 = 0;
    m_filType = getConfigFile()->configFile()->getFilamentType();
    m_field40 = 300;
    m_timer->stop();
    m_state = 0;
    showFilamentType(m_filType, false);
    ui->w_08->hide();
    ui->btn_14->show();
    ui->w_28->hide();
    ui->label_0c->setStyleSheet("color: #FFFFFF;font: 18px;");
    ui->label_0c->setText(tr("Select the filament and load it according to the \ninstructions below.  Click [Start]"));
    m_serial->setNozzleHeat(0);
    ui->w_18->setStyleSheet("background-image: url(:/res/icon/filament/changeFilamentPro.png);background-repeat: no-repeat;color:#FFFFFF");
}

// ADDRESS: FIRMWAREEXE 0x001a66ec
// SYMBOL: _ZN14ChangeFilament16on_start_clickedEv
void ChangeFilament::on_start_clicked()
{
    if (m_state == 0) {
        ui->w_10->setEnabled(false);
        ui->w_08->show();
        ui->btn_14->hide();
        ui->btn_14->setText(tr("Start"));
        ui->w_28->hide();
        m_serial->setNozzleHeat(m_targetTemp);
        m_state = 1;
        ui->label_0c->setStyleSheet("color: #FFFFFF;font: 18px;");
        ui->label_0c->setText(tr("Heating, please wait..."));
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        MainWindow::instMainWindow->setOperationFilament(true);
        QTimer::singleShot(50, this, "1moveCenter()");
    } else if (m_state == 2) {
        m_state = 3;
        ui->w_08->hide();
        ui->btn_14->hide();
        ui->label_0c->setStyleSheet("color: #FFFFFF;font: 20px;");
        ui->label_0c->setText(tr("Loading, please wait..."));
    } else if (m_state == 5) {
        closeWidget();
    }
}

// ADDRESS: FIRMWAREEXE 0x001a6570
// SYMBOL: _ZN14ChangeFilament11closeWidgetEv
void ChangeFilament::closeWidget()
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
        if (Print::instPrint != 0) {
            initWidget();
        } else {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
            initWidget();
        }
        return;
    }
    m_timer->stop();
    m_serial->setNozzleHeat(0);
    if (Print::instPrint != 0) {
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
    } else {
        MainWindow::instMainWindow->setPrinterStatus(false, false);
        MainWindow::instMainWindow->setOperationFilament(false);
        initWidget();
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

// ADDRESS: FIRMWAREEXE 0x00060c3c
// SYMBOL: _ZN4Home18doTranslationLabelEv
void Home::doTranslationLabel()
{
    ui->label_a0->setText(tr("Filament Usage:"));
    ui->label_98->setText(tr("Printing Time:"));
    ui->label_70->setText(tr("IP-Address:"));
    ui->label_84->setText(tr("MAC:"));
    ui->label_90->setText(tr("Serial No:"));
    ui->label_60->setText(tr("Printer Model:"));
    ui->label_74->setText(tr("Build Volume:"));
    ui->label_70->setText(tr("Printer Name:"));
    ui->label_6c->setText(tr("Firmware Version:"));
    ui->label_7c->setText(tr("Remaining RAM:"));
    ui->label_ac->setText(tr("Polar Code:"));
    ui->label_b4->setText(tr("Flash Code:"));
    ui->btn_5c->setText(tr("Printer Info"));
}

// ADDRESS: FIRMWAREEXE 0x0019a3d8
// SYMBOL: _ZN12SetFanDialog21on_chamberDec_clickedEv
void SetFanDialog::on_chamberDec_clicked()
{
    m_chamberSpeed -= 0.1;
    ui->label_04->setText(QString().number((int)(m_chamberSpeed * 100.0f)) + "%");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberSpeed),
                           true, APIType_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x0019a5e0
// SYMBOL: _ZN12SetFanDialog21on_chamberInc_clickedEv
void SetFanDialog::on_chamberInc_clicked()
{
    m_chamberSpeed += 0.1;
    ui->label_04->setText(QString().number((int)(m_chamberSpeed * 100.0f)) + "%");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberSpeed),
                           true, APIType_0, false, false);
}

