#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cctype>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <deque>
#include <queue>
#include <memory>

// TU layout: consolidated -O2 UI core (MainWindow, MoreInfo,
// MachineInfo, buzzerPlay, GuiderWifi), class blocks in VA order:
// MainWindow 0x00044a88..0x000589b4, MoreInfo 0x0008edb4..0x000901e8,
// MachineInfo 0x0019c134,
// buzzerPlay 0x001a8f30..0x001a97f8, GuiderWifi 0x00237600.
// All 30 rows: -O2 -std=gnu++11 -ffunction-sections (rebrew-functions.toml). MainWindow::guiderPrintResult / showCloudDownloadProgress
// / setPrinterStatus remain bound to ff_batch8_ui_extra.cpp in
// rebrew-functions.toml (definitions consolidated here, anchors omitted
// to avoid duplicate-VA binding; rehome via `rebrew source rehome`).

// ============================================================
// Qt & common stubs
// ============================================================

enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2
};

class QDebug {
public:
    void *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *s);
};

template <typename Enum>
class QFlags {
    int i;
public:
    inline QFlags(const QFlags &f) : i(f.i) {}
    inline QFlags(Enum f) : i(f) {}
    inline QFlags(int f = 0) : i(f) {}
};

namespace Qt {
enum CaseSensitivity {
    CaseInsensitive = 0,
    CaseSensitive = 1
};
enum AlignmentFlag {
    AlignNone = 0
};
typedef QFlags<AlignmentFlag> Alignment;
}

class QString {
public:
    struct Data;
    Data *d;
    static Data *fromAscii_helper(const char *str, int size = -1);
    static QString fromAscii(const char *str, int size = -1);
    inline QString(const char *ch) : d(fromAscii_helper(ch)) {}
    QString();
    QString(const QString &other);
    ~QString();
    QString &operator=(const QString &other);
    QString &append(const QString &s);
    inline QString &operator+=(const QString &s) { return append(s); }
    int indexOf(const QString &s, int from = 0, Qt::CaseSensitivity cs = Qt::CaseSensitive) const;
    inline bool contains(const QString &s, Qt::CaseSensitivity cs = Qt::CaseSensitive) const {
        return indexOf(s, 0, cs) != -1;
    }
};

inline const QString operator+(const char *s1, const QString &s2)
{
    QString t(QString::fromAscii(s1));
    t += s2;
    return t;
}

class QPoint {
public:
    int xp;
    int yp;
    QPoint(int xpos, int ypos) : xp(xpos), yp(ypos) {}
};

// Qt 4.8.6 QMetaObject is 16B (superdata/stringdata/data/extradata);
// stock _ZN<cls>16staticMetaObjectE symbols are size 16 in .rodata.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    enum Call { InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
                ResetProperty = 3, QueryPropertyDesignable = 4,
                QueryPropertyScriptable = 5, QueryPropertyStored = 6,
                QueryPropertyEditable = 7, QueryPropertyUser = 8 };
    QString tr(const char *s, const char *c) const;
};

class QEventLoop {
public:
    enum ProcessEventsFlag {
        AllEvents = 0x00
    };
    typedef QFlags<ProcessEventsFlag> ProcessEventsFlags;
};

class QCoreApplication {
public:
    static void processEvents(QEventLoop::ProcessEventsFlags flags = QEventLoop::AllEvents);
};

class QObject {
public:
    void *d_ptr;
    QObject(QObject *parent = 0);
    virtual ~QObject();
};

class QThread : public QObject {
public:
    void start();
};

class QTimer : public QObject {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

struct QWidgetData {
    uint32_t winid;
    uint32_t widget_attributes;
};

class QWidget : public QObject {
public:
    uint8_t qwidget_pad[0x08];
    QWidgetData *data; // +0x10, total QWidget size 0x14
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34 (slot 13)
    inline void show() { setVisible(true); }
    inline void hide() { setVisible(false); }
    inline bool isEnabled() const { return !(data->widget_attributes & 1); }
    void move(const QPoint &p);
    inline void move(int x, int y) { move(QPoint(x, y)); }
    void setEnabled(bool enabled);
    void setStyleSheet(const QString &styleSheet);
    void update();
    void repaint();
    bool close();
};

class QTextEdit : public QWidget {
public:
    void append(const QString &text);
};

class QLineEdit : public QWidget {
public:
    QString text() const;
};

// Stock _ZTI bases (firmwareExe .symtab/.rodata): dialog classes below
// derive QDialog (_ZTI7QDialog @0x6a17f0, 12B) and MainWindow derives
// QMainWindow (_ZTI11QMainWindow @0x6a12f8, 12B); verified per-class ZTI
// base words (Print/MachineInfo/MoreInfo/GuiderPrintState/WaitMovie/
// Confirm/ShowFileList/Settings/Filament/Home/MoreInfo all -> QDialog,
// MainWindow -> QMainWindow). QDialog/QMainWindow add no data members
// here, so member offsets below (QWidget size 0x14 + pads) are unchanged.
class QDialog : public QWidget {
public:
    void *qt_metacast(const char *_clname);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QMainWindow : public QWidget {
public:
    void *qt_metacast(const char *_clname);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
};

class QMovie : public QObject {
public:
    enum MovieState {
        NotRunning = 0,
        Paused = 1,
        Running = 2
    };
    void setFileName(const QString &fileName);
    MovieState state() const;
    void start();
    void stop();
};

class QLabel : public QWidget {
public:
    void setText(const QString &text);
    void setMovie(QMovie *movie);
};

// Minimal QPushButton stub (QWidget-derived, no data members):
// Ui::MainWindow drop/btn* slots are QPushButton in stock
// Ui_MainWindow::setupUi @0x5e304 (QPushButton ctor PLT); this TU
// only calls setText/setStyleSheet/setVisible/isEnabled on them.
class QPushButton : public QWidget {
public:
    void setText(const QString &text);
};

class QLayout : public QObject {
public:
    void update();
};

class QStackedWidget : public QWidget {};

class QGridLayout : public QLayout {
public:
    void addWidget(QWidget *w, int row, int column, Qt::Alignment alignment = 0);
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    void lock();
    void unlock();
};
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

class Config {
public:
    void setGuideStatus(bool status);
    void setInternalFilter(bool enabled);
    void setExternalFilter(bool enabled);
    bool getAutoCalibratonEveryPrint();
};

class GetConfigFile {
public:
    // Stock singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8,
    // .bss sec26, 4B OBJECT; ctor @0xf8358 stores Config* at +0,
    // configFile() @0xf8374 loads [this+0] (cf. ff_batch9_config_str.cpp).
    Config *m_cfg; // +0x00
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

// getFanInfo() @0x184b70 returns this (FanRunInfo head), so these
// offsets are FanRunInfo +0x00..: ctor/initFanInfo clear
// +0,+1,+2,+3,+5,+6,+7,+8,+9,+11, leaving +4/+10 settable
// (ff_batch10_o0_sdk_o2.cpp/flashforge_ui.cpp). Prior spelling put
// tvocFanOn at +0x05 (b5) and truncated at +0x05.
struct FanInfoData {
    bool b0;
    bool b1;
    bool b2;
    bool b3;
    bool ledOn;     // +0x04 (canonical name light, ff_batch10_o0_sdk_o2.cpp)
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn; // +0x0a
    bool b11;
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    void initFanInfo();
    FanInfoData *getFanInfo();
};

// Stock singleton storage is ffsdk::Singleton<FanRunInfo> (no
// _ZN10FanRunInfo7m_mutexE/10m_instanceE in .symtab): m_mutex 24B
// @0x6a189c, m_instance 4B @0x6a18b4, instance() @0xcc92d. main_window.cpp
// initFanRunInfo calls Singleton<FanRunInfo>::instance()->initFanInfo().
namespace ffsdk {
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

    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};
} // namespace ffsdk

class PolarClient {
public:
    void setPolarPrinterJobId(std::string jobId);
    void sendPauseStatus();
    void sendIdleStatus();
    void getCurrentDownloadProgress(int &progress);
};

class GuiderPrintState : public QDialog {
public:
    uint8_t gps_pad[0x04]; // total 0x18 = 24B
    GuiderPrintState(QWidget *parent, bool flag);
    void setLabelText(QString text);
    static GuiderPrintState *instGuiderPrintState;
};

class WaitMovieDialog : public QDialog {
public:
    uint8_t wmd_pad[0x14]; // total 0x28 = 40B
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    static WaitMovieDialog *instWaitMovieDialog;
};

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1
};

class ConfirmDialog : public QDialog {
public:
    uint8_t cd_pad[0x04]; // total 0x18 = 24B
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    static ConfirmDialog *instConfirmDialog;
};

enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};

class ShowFileList : public QDialog {
public:
    uint8_t sfl_pad[0xc8]; // total 0xdc = 220B
    ShowFileList(ShowFilesFromWhere where, QWidget *parent = 0);
    static ShowFileList *instShowFileList;
};

class Settings : public QDialog {
public:
    uint8_t set_pad[0x1e4]; // total 0x1f8 = 504B
    Settings(QWidget *parent = 0);
    void appDoCircleFanControl(std::string inner, std::string outer);
    void appDoCalibration(std::string a, std::string b);
    static Settings *instSettings;
};

class Filament : public QDialog {
public:
    uint8_t fil_pad[0x08]; // total 0x1c = 28B
    Filament(QWidget *parent = 0);
    static Filament *instFilament;
};

class Home : public QDialog {
public:
    uint8_t home_pad[0x14]; // total 0x28 = 40B
    Home(QWidget *parent = 0);
    static Home *instHome;
};

namespace Ui {
class MachineInfo;
}

class MachineInfo : public QDialog {
public:
    Ui::MachineInfo *ui;   // +0x14
    uint8_t mi_pad[0x08];  // total 0x20 = 32B
    MachineInfo(QWidget *parent = 0);
    static MachineInfo *instMachineInfo;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void initWidget();
    void doTranslationLabel();
};

class Print;

enum APIType {
    API_TYPE_0 = 0
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType api, bool b1, bool b2);
    void openInternalLoopFan();
    void openExternalLoopFan();
    void closeLoopFan();
    float getBedRealTemp();
    void setPlatformHeat(int temp);
    bool checkLevelPinStatus();
    QString cmdBedCalibration();
    void homeManager(bool x, bool y, bool z);
};

enum MainWidget {
    MAIN_WIDGET_HOME = 0,
    MAIN_WIDGET_BUILD = 1
};

struct CameraOpArg {
    class MainWindow *mw;
    bool isOpen; // matches defining TU ff_batch7_extra.cpp cameraOpThread (a->isOpen)
};
extern void *cameraOpThread(void *arg);

namespace Ui {
class MainWindow {
public:
    // Canonical Ui::MainWindow (Ui_MainWindow::setupUi @0x5e304:
    // setObjectName at each str [r4,#off]; retranslateUi @0x5dd6c:
    // ldr [r5,#off] + setText). Renamed: w_00->centralWidget (+0x00),
    // w04->guiderWidget (+0x04), w_08->btnNext08 (+0x08, QPushButton),
    // w_0c->languageWidget (+0x0c), btnSkip44->drop (+0x44,
    // QPushButton ctor, objectName "drop", text "Skip"),
    // label48->selectLan (+0x48, QLabel ctor, "Select the language"),
    // w4c->mainWidget (+0x4c), w_50->gridLayoutWidget (+0x50),
    // w58->widgetbar (+0x58), stacked5c->printerName (+0x5c, QLabel;
    // no QStackedWidget ctor in setupUi), pad_60->top_wifi/top_bed/
    // top_R/top_usb/top_cloud/top_camera (+0x60..+0x74, QLabel),
    // labelIp->paValue (+0x78), labelRetry->pushButton (+0x7c),
    // labelMem->memInfo (+0x80), w84->widgetBtn (+0x84),
    // btnHome->home/btnSettings->settings/btnFilament->filament/
    // btnCalibration->calibration/btnBuild->build/btnInfo->info
    // (+0x88..+0x9c, QPushButton). Language btn* are QPushButton
    // (setupUi ctor PLT); only setText/setStyleSheet used here.
    QWidget *centralWidget;   // +0x00
    QWidget *guiderWidget;    // +0x04
    QPushButton *btnNext08;   // +0x08
    QWidget *languageWidget;  // +0x0c
    QPushButton *btnChinese;    // +0x10
    QPushButton *btnEnglish;    // +0x14
    QPushButton *btnJapanese;   // +0x18
    QPushButton *btnGerman;     // +0x1c
    QPushButton *btnFrence;     // +0x20
    QPushButton *btnSpanish;    // +0x24
    QPushButton *btnKorean;     // +0x28
    QPushButton *btnItaliano;   // +0x2c
    QPushButton *btnPortuguese; // +0x30
    QPushButton *btnTurkish;    // +0x34
    QPushButton *btnRussian;    // +0x38
    QPushButton *btnChineseTra; // +0x3c
    QPushButton *btnPolish;     // +0x40
    QPushButton *drop; // +0x44
    QLabel *selectLan;               // +0x48
    QWidget *mainWidget;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout; // +0x54
    QWidget *widgetbar;
    QLabel *printerName; // +0x5c
    QLabel *top_wifi;    // +0x60
    QLabel *top_bed;     // +0x64
    QLabel *top_R;       // +0x68
    QLabel *top_usb;     // +0x6c
    QLabel *top_cloud;   // +0x70
    QLabel *top_camera;  // +0x74
    QLabel *paValue;         // +0x78
    QLabel *pushButton;      // +0x7c
    QLabel *memInfo;         // +0x80
    QWidget *widgetBtn;            // +0x84
    QPushButton *home;        // +0x88
    QPushButton *settings;    // +0x8c
    QPushButton *filament;    // +0x90
    QPushButton *calibration; // +0x94
    QPushButton *build;       // +0x98
    QPushButton *info;        // +0x9c
};

class MoreInfo {
public:
    uint8_t pad_00[0x08];
    QTextEdit *textEdit;   // +0x08
    // Canonical Ui::MoreInfo inter-field widgets (ff_batch11_moreinfo.cpp,
    // real Qt types there; QLineEdit here): offsets evidenced there.
    uint8_t pad_0c[0x64 - 0x0c];
    QLineEdit *h_nozzle_t;    // +0x64
    uint8_t pad_68[0xa4 - 0x68];
    QLineEdit *lineEdit;      // +0xa4
    uint8_t pad_a8[0xac - 0xa8];
    QTextEdit *textEdit2;     // +0xac
    uint8_t pad_b0[0x104 - 0xb0];
    QLineEdit *bed_val;       // +0x104
    QLineEdit *bed_t;         // +0x108
    uint8_t pad_10c[0x130 - 0x10c];
    QLineEdit *nozzle_val;    // +0x130
    QLineEdit *nozzle_t;      // +0x134
    uint8_t pad_138[0x140 - 0x138];
    QLabel *tempLabel;        // +0x140
    uint8_t pad_144[0x160 - 0x144];
    QLineEdit *xy_val; // +0x160 (canonical Ui::MoreInfo::xy_val, ff_batch11_moreinfo.cpp)
};

class MachineInfo {
public:
    // Offsets/types as previously declared; widget names below are the
    // Ui::MachineInfo names at identical offsets in
    // ff_batch11_moreinfo.cpp (doTranslationLabel sets text on the
    // old names, so names are kept here where they differ).
    // btnSound +0x0c has no ff_batch11 counterpart (gap before
    // btnSoundSwitch +0x10); kept as-is.
    uint8_t pad_00[0x0c];
    QAbstractButton *btnSound;          // +0x0c
    uint8_t pad_10[0x08];
    QAbstractButton *btnFilamentDetect; // +0x18
    uint8_t pad_1c[0x08];
    QAbstractButton *btnAutoShutdown;   // +0x24
    uint8_t pad_28[0x08];
    QAbstractButton *btnLanguage;       // +0x30 (= ff_batch11 btnLanguage)
    uint8_t pad_34[0x0c];
    QAbstractButton *btnLcdProtect;     // +0x40 (cf. btnLcdSwitch +0x44 there)
    uint8_t pad_44[0x08];
    QAbstractButton *btnFactoryReset2;  // +0x4c (cf. btnAdmReset +0x4c there)
    uint8_t pad_50[0x0c];
    QAbstractButton *btnName;           // +0x5c (= ff_batch11 btnName)
    uint8_t pad_60[0x0c];
    QAbstractButton *btnFirmwareUpdate; // +0x6c (cf. btnUpdate +0x6c there)
    uint8_t pad_70[0x0c];
    QAbstractButton *btnMyAccount;      // +0x7c (cf. btnAccount +0x7c there)
    uint8_t pad_80[0x08];
    QAbstractButton *btnPrinterPos;     // +0x88 (cf. btnLocal +0x88 there)
    uint8_t pad_8c[0x0c];
    QAbstractButton *btnNozzleModel;    // +0x98 (cf. btnExtruderType +0x98 there)
    uint8_t pad_9c[0x08];
    QAbstractButton *btnMachineInfo;    // +0xa4
    uint8_t pad_a8[0x18];
    QAbstractButton *btnFactoryReset;   // +0xc0 (cf. btnReset +0xc0 there)
    uint8_t pad_c4[0x08];
    QAbstractButton *btnAfterSales;     // +0xcc (cf. btnSale +0xcc there)
    uint8_t pad_d0[0x08];
    QAbstractButton *btnMaintenance;    // +0xd8 (cf. btnMaintain +0xd8 there)
    uint8_t pad_dc[0x08];
    QAbstractButton *btnLicense;        // +0xe4 (= ff_batch11 btnLicense)
    uint8_t pad_e8[0x08];
    QAbstractButton *btnCopyLogs;       // +0xf0 (cf. btnLogs +0xf0 there)
    uint8_t pad_f4[0x0c];
    QAbstractButton *btnLevelSensor;    // +0x100 (cf. btnWeight +0x100 there)
    uint8_t pad_104[0x08];
    QAbstractButton *btnUploadLogs;     // +0x10c (cf. btnUpload +0x108 there)
};

class GuiderWifi {
public:
    uint8_t pad_00[0x34];
    QWidget *w34; // +0x34 (printer_dialogs.cpp Ui_GuiderWifi::w34)
};

class Print {
public:
    uint8_t pad_00[0xe8];
    QWidget *stepIcon_e8;  // +0xe8
    uint8_t pad_ec[0x04];
    QLabel *stepLabel1;    // +0xf0
    QLabel *stepLabel2;    // +0xf4
    QLabel *stepLabel3;    // +0xf8
    QLabel *stepLabel4;    // +0xfc
    uint8_t pad_100[0x04];
    QWidget *stepLine_104; // +0x104
    uint8_t pad_108[0x0c];
    QWidget *btnLed;       // +0x114
    uint8_t pad_118[0x04];
    QLabel *tvocLabel;     // +0x11c
};
}

class FlashClient {
public:
    void setPrinterBusy();
    void setPrinterReady();
    void getCurrentDownloadProgress(int &progress);
};

class AppClient {
public:
    void getCurrentDownloadProgress(int &progress);
};

class OrcaServer {
public:
    void getCurrentDownloadProgress(int &progress);
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog @0x6a17f0
public:
    void setValue(int val);
    // Stock storage (_ZN21CloudDownLoadProgress25instCloudDownLoadProgressE
    // @0x6a20e4, .bss, 4B); showCloudDownloadProgress loads 0x6a20e4.
    // No g_cloudDownloadProgress symbol exists in .symtab.
    static CloudDownLoadProgress *instCloudDownLoadProgress;
};

enum Machine_Status {
    MS_IDLE = 0,
    MS_BUSY = 1,
    MS_PAUSED = 10
};

class Print : public QDialog {
public:
    // Canonical Print layout (ff_batch11_print_wifi.cpp / print_ui.cpp):
    // ui +0x2c, m_serial +0x60, m_autoCalibEveryPrint +0x98 (initPrintStep
    // strb/ldrb [this+0x98] @0x12f350/0x12f39c), m_detailShown +0x99
    // (on_detail_clicked ldrb/strb [this+0x99] @0x130c88; not used in this TU).
    uint8_t pr_pad0[0x18];
    Ui::Print *ui;             // +0x2c
    uint8_t pr_pad0b[0x30];
    SerialObject *m_serial;    // +0x60
    uint8_t pr_pad1[0x34];
    bool m_autoCalibEveryPrint; // +0x98
    uint8_t pr_pad1b[0x0d];
    // +0xa6/+0xa7/+0xa8 are doAutoCalibrationComplete's OR-branch flags
    // (ldrb [this+0xa6]/[+0xa8]/[+0xa7] @0x13432c; doAutoCalibration
    // strb [this+0xa7] @0x12fb8e, [this+0xa6] @0x12fc38; ctor zeroes all).
    // Prior m_calibError/m_levelPinFail names had no attesting access.
    bool m_autoCalibClose_a6;  // +0xa6
    bool m_autoCalibClose_a7;  // +0xa7
    bool m_autoCalibClose_a8;  // +0xa8
    uint8_t pr_pad2[0x07];
    // checkTvocFan @0x12f140: [this+0xb0] QMovie* setFileName(green gif
    // @0x12f19a when tvoc>0x1d and +0xb5 clear; orange gif @0x12f272 when
    // tvoc<=0x1d and +0xb4 clear), then +0xb4/+0xb5 updated. So +0xb4 is
    // set on the orange path and +0xb5 on the green path.
    QMovie *m_tvocMovie;       // +0xb0
    bool m_tvocOrangeShown;    // +0xb4 (set on orange path @0x12f2d2)
    bool m_tvocGreenShown;     // +0xb5 (set on green path @0x12f1f8)
    static Print *instPrint;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void sig_autoCalibrationComplete();
    std::string trim(const std::string &str);
    std::string removeCommentPrefix(const std::string &line);
    void checkTvocFan();
    void initPrintStep();
    void doAutoCalibration();
};

class MainWindow : public QMainWindow {
public:
    SerialObject *m_serial;        // +0x14
    uint8_t mw_pad00[0x10];
    int m_machineStatus;         // +0x28 (main_window.cpp m_machineStatus)
    uint8_t mw_pad01[0x34];
    ffsdk::Mutex m_statusMutex;  // +0x60 (size 0x18; main_window.cpp m_statusMutex)
    ffsdk::Mutex m_calMutex;     // +0x78 (size 0x18; ff_batch11_mainwindow.cpp m_calMutex)
    int m_printerState;            // +0x90
    ffsdk::Mutex m_stateMutex;     // +0x94 (size 0x18)
    uint8_t mw_pad02a[0x84];
    int m_cloudState;            // +0x130 (polar_flash_client.cpp/ff_batch9_config_str.cpp m_cloudState)
    int m_downloadProgress;        // +0x134
    bool m_appDownloading;         // +0x138
    uint8_t mw_pad02b[0x0b];
    AppClient *m_appClient;        // +0x144
    OrcaServer *m_orcaServer;      // +0x148
    bool m_orcaDownloading;        // +0x14c
    uint8_t mw_pad02c[0x27];
    pthread_mutex_t m_cameraMutex; // +0x174 (size 0x18)
    bool m_cameraBusy;             // +0x18c
    uint8_t mw_pad0b[0x0b];
    Ui::MainWindow *ui;            // +0x198
    MainWidget m_curWidget;        // +0x19c
    uint8_t mw_pad0c[0x09];
    bool m_usbMounted;             // +0x1a9
    uint8_t mw_pad1[0x26];
    bool m_fanRunInit;           // +0x1d0 (main_window.cpp m_fanRunInit; initFanRunInfo sets it)
    uint8_t mw_pad4[0x9b];
    pthread_mutex_t m_mutex26c;    // +0x26c
    uint8_t mw_pad5[0x54];
    PolarClient *m_polarClient;    // +0x2d8
    QThread *m_polarThread;      // +0x2dc (ff_batch7_extra.cpp m_polarThread, startPolarCloud)
    FlashClient *m_flashClient;  // +0x2e0

    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    float getTvocValue();
    void setOpenLed(bool open);
    void on_settings_clicked();
    void showMainIcon(MainWidget w);
    void closeHomeWidget();
    void closeFileListWidget();
    void closeSettingsWidget();
    void closeFilamentWidget();
    void closeInfoWidget();
    void changeMainwindow(MainWidget w);
    void sigCameraOpFinished(bool isOpen, bool ok);
    void initFanRunInfo();
    void setStateLocked(int s) {
        m_stateMutex.lock();
        m_printerState = s;
        m_stateMutex.unlock();
    }
    void setMainMachineStatus(Machine_Status status);
    void setPrinterStatus(bool busy, bool paused);
    void showCloudDownloadProgress();
    void guiderPrintResult(bool ok);
    void setLocalPrintJobId(std::string jobId);
    void guiderDropPrintLevel();
    void guiderCompleteGoBuild();
    int openCamera();
    void mainDoCircleFanControl(std::string inner, std::string outer);
    void mainDoCalibration(std::string a, std::string b);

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
};

// 0x000449e0 MainWindow::guiderPrintResult is bound in rebrew-functions.toml to
// ff_batch8_ui_extra.cpp; definition consolidated here (see ui_extra header note).
// Anchor intentionally omitted here to avoid binding conflict; rehome via
// `rebrew source rehome` when toml edit is in scope.
void MainWindow::guiderPrintResult(bool ok)
{
    ui->mainWidget->setVisible(false);
    ui->guiderWidget->setVisible(true);
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->setVisible(false);
    ui->selectLan->setVisible(false);
    ui->btnNext08->setVisible(false);
    if (!GuiderPrintState::instGuiderPrintState) {
        GuiderPrintState::instGuiderPrintState = new GuiderPrintState(this, ok);
    }
    GuiderPrintState::instGuiderPrintState->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00044a88
// SYMBOL: _ZN10MainWindow20guiderDropPrintLevelEv
void MainWindow::guiderDropPrintLevel()
{
    ui->mainWidget->hide();
    ui->guiderWidget->show();
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->hide();
    ui->selectLan->hide();
    ui->btnNext08->hide();
    if (!GuiderPrintState::instGuiderPrintState) {
        GuiderPrintState::instGuiderPrintState = new GuiderPrintState(this, false);
    }
    GuiderPrintState::instGuiderPrintState->setLabelText(tr("Guider have been completed."));
    GuiderPrintState::instGuiderPrintState->show();
}

// ADDRESS: FIRMWAREEXE 0x000458c4
// SYMBOL: _ZN10MainWindow18setLocalPrintJobIdESs
void MainWindow::setLocalPrintJobId(std::string jobId)
{
    if (m_polarClient) {
        m_polarClient->setPolarPrinterJobId(jobId);
    }
}

// 0x000460a0 MainWindow::showCloudDownloadProgress bound to ff_batch8_ui_extra.cpp
// in toml; definition consolidated here. Anchor omitted pending rehome (see above).
void MainWindow::showCloudDownloadProgress()
{
    int progress = 0;
    if (m_appDownloading) {
        m_appClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_orcaDownloading) {
        m_orcaServer->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_cloudState == 1) {
        m_flashClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_cloudState == 3) {
        m_polarClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->setValue(m_downloadProgress);
    }
}

static const char *LANG_STYLE_GRAY = "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;";
static const char *LANG_STYLE_BLUE = "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;";

// ADDRESS: FIRMWAREEXE 0x00046bec
// SYMBOL: _ZN10MainWindow21on_btnChinese_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x00046e0c
// SYMBOL: _ZN10MainWindow21on_btnEnglish_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004702c
// SYMBOL: _ZN10MainWindow22on_btnJapanese_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004724c
// SYMBOL: _ZN10MainWindow20on_btnGerman_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004746c
// SYMBOL: _ZN10MainWindow20on_btnFrence_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004768c
// SYMBOL: _ZN10MainWindow21on_btnSpanish_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x000478ac
// SYMBOL: _ZN10MainWindow20on_btnKorean_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x00047acc
// SYMBOL: _ZN10MainWindow22on_btnItaliano_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x00047cec
// SYMBOL: _ZN10MainWindow24on_btnPortuguese_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x00047f0c
// SYMBOL: _ZN10MainWindow21on_btnTurkish_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004812c
// SYMBOL: _ZN10MainWindow21on_btnRussian_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004834c
// SYMBOL: _ZN10MainWindow24on_btnChineseTra_pressedEv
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

// ADDRESS: FIRMWAREEXE 0x0004856c
// SYMBOL: _ZN10MainWindow20on_btnPolish_pressedEv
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

// 0x0004bd98 MainWindow::setPrinterStatus bound to ff_batch8_ui_extra.cpp in
// toml; definition consolidated here. Anchor omitted pending rehome (see above).
void MainWindow::setPrinterStatus(bool busy, bool paused)
{
    if (busy) {
        setStateLocked(2);
        if (paused) {
            setMainMachineStatus(MS_PAUSED);
        } else {
            setMainMachineStatus(MS_BUSY);
        }
        m_flashClient->setPrinterBusy();
        m_polarClient->sendPauseStatus();
    } else {
        setMainMachineStatus(MS_IDLE);
        setStateLocked(0);
        m_flashClient->setPrinterReady();
        m_polarClient->sendIdleStatus();
    }
}

void __attribute__((used)) _qdebug_func_anchor()
{
    QDebug(QtDebugMsg) << __func__;
}

// ADDRESS: FIRMWAREEXE 0x00057ce8
// SYMBOL: _ZN10MainWindow12showMainIconE10MainWidget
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

// ADDRESS: FIRMWAREEXE 0x00058778
// SYMBOL: _ZN10MainWindow16changeMainwindowE10MainWidget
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
            reinterpret_cast<QWidget *>(Print::instPrint)->show();
            ui->gridLayout->addWidget(reinterpret_cast<QWidget *>(Print::instPrint), 1, 1);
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
            reinterpret_cast<QWidget *>(Print::instPrint)->hide();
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
            reinterpret_cast<QWidget *>(Print::instPrint)->hide();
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
            reinterpret_cast<QWidget *>(Print::instPrint)->hide();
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
            reinterpret_cast<QWidget *>(Print::instPrint)->hide();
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
            reinterpret_cast<QWidget *>(Print::instPrint)->show();
            ui->gridLayout->addWidget(reinterpret_cast<QWidget *>(Print::instPrint), 1, 1);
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

// ADDRESS: FIRMWAREEXE 0x000589b4
// SYMBOL: _ZN10MainWindow21guiderCompleteGoBuildEv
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
    pthread_mutex_lock(&m_mutex26c);
    if (m_curWidget != MAIN_WIDGET_BUILD) {
        m_curWidget = MAIN_WIDGET_BUILD;
        changeMainwindow(MAIN_WIDGET_BUILD);
        update();
    }
    pthread_mutex_unlock(&m_mutex26c);
}

// ============================================================
// MoreInfo
// ============================================================

class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;            // +0x14
    SerialObject *m_serial;      // +0x18
    uint8_t mi_pad0[0x01];
    bool m_extruderHeaterFanOff; // +0x1d
    bool m_testPin;              // +0x1e (ff_batch11_moreinfo.cpp canonical bool block)
    bool m_filter0Fan;           // +0x1f
    bool m_filter1Fan;           // +0x20
    bool m_pcbFanOn;             // +0x21
    uint8_t mi_pad2[0x01];
    bool m_xyStop;               // +0x23
    bool m_zStop;                // +0x24 (ff_batch11_moreinfo.cpp/flashforge_ui.cpp m_zStop)

    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void on_pcbFan_clicked();
    void on_putCfg_clicked();
    void on_getCfg_clicked();
    void on_extruderHeaterFan_clicked();
    void on_xyStart_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0008edb4
// SYMBOL: _ZN8MoreInfo17on_getCfg_clickedEv
void MoreInfo::on_getCfg_clicked()
{
    if (!MainWindow::instMainWindow->m_usbMounted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying config,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying config,please wait...");
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /opt/config/printer.cfg /media/printer.cfg");
    system("cp /opt/config/printer.base.cfg /media/printer.base.cfg");
    system("cp /opt/config/levelPrint.cfg /media/levelPrint.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x0008ef48
// SYMBOL: _ZN8MoreInfo17on_putCfg_clickedEv
void MoreInfo::on_putCfg_clicked()
{
    if (!MainWindow::instMainWindow->m_usbMounted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying logs,please wait..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /media/printer.cfg /opt/config/printer.cfg");
    system("cp /media/printer.base.cfg /opt/config/printer.base.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x0008f258
// SYMBOL: _ZN8MoreInfo18on_xyStart_clickedEv
void MoreInfo::on_xyStart_clicked()
{
    m_xyStop = false;
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    QTimer::singleShot(1000, this, "1slot_xyTest()");
}

// ADDRESS: FIRMWAREEXE 0x000901e8
// SYMBOL: _ZN8MoreInfo17on_pcbFan_clickedEv
void MoreInfo::on_pcbFan_clicked()
{
    if (m_pcbFanOn) {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0", true, API_TYPE_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    } else {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1", true, API_TYPE_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    }
    m_pcbFanOn = !m_pcbFanOn;
}

// ============================================================
// Print (class defined before MainWindow above for Print::instPrint;
// definitions in VA order)
// ============================================================

// Print::initPrintStep (0x12f334) and Print::trim (0x131960) also live
// in print_ui.cpp (same -O2 Print TU, VA-interleaved there); their
// rebrew-functions.toml bindings name this file, so definitions are
// kept here as well (reviewed 2026-12-13: both compile in
// ff_batch10_ui_core.cpp, no binding conflict since anchors here are
// the toml-bound ones and print_ui.cpp omits anchors for these two).

// ADDRESS: FIRMWAREEXE 0x0012f334
// SYMBOL: _ZN5Print13initPrintStepEv
void Print::initPrintStep()
{
    m_autoCalibEveryPrint = getConfigFile()->configFile()->getAutoCalibratonEveryPrint();
    ui->stepLabel1->setText(tr("Homing"));
    ui->stepLabel1->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    if (m_autoCalibEveryPrint) {
        ui->stepLabel2->setText(tr("Calibration"));
        ui->stepLabel2->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->stepLabel3->setText(tr("Move to start position"));
        ui->stepLabel3->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->stepLabel4->setText(tr("Preheating"));
        ui->stepLabel4->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->stepLine_104->show();
        ui->stepIcon_e8->show();
        ui->stepLabel4->show();
    } else {
        ui->stepLabel2->setText(tr("Move to start position"));
        ui->stepLabel2->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->stepLabel3->setText(tr("Preheating"));
        ui->stepLabel3->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->stepLine_104->hide();
        ui->stepIcon_e8->hide();
        ui->stepLabel4->hide();
    }
}

// ADDRESS: FIRMWAREEXE 0x00131960
// SYMBOL: _ZN5Print4trimERKSs
std::string Print::trim(const std::string &str)
{
    if (str.empty()) {
        return str;
    }
    std::string::const_iterator first = str.begin();
    while (first != str.end() && std::isspace(static_cast<unsigned char>(*first))) {
        ++first;
    }
    std::string::const_iterator last = str.end();
    while ((last - 1) - first > 0 && std::isspace(static_cast<unsigned char>(*(last - 1)))) {
        --last;
    }
    return std::string(first, last);
}


// ============================================================
// MachineInfo
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0019c134
// SYMBOL: _ZN11MachineInfo18doTranslationLabelEv
void MachineInfo::doTranslationLabel()
{
    ui->btnFirmwareUpdate->setText(tr("Firmware update"));
    ui->btnCopyLogs->setText(tr("Copy logs"));
    ui->btnName->setText(tr("Name"));
    ui->btnLanguage->setText(tr("Language"));
    ui->btnFactoryReset->setText(tr("Factory reset"));
    ui->btnMachineInfo->setText(tr("Machine Info"));
    ui->btnLicense->setText(tr("License"));
    ui->btnAutoShutdown->setText(tr("Auto shut down"));
    ui->btnSound->setText(tr("Sound"));
    ui->btnFilamentDetect->setText(tr("Filament detect"));
    ui->btnMaintenance->setText(tr("Maintenance guide"));
    ui->btnAfterSales->setText(tr("After-sales support"));
    ui->btnLevelSensor->setText(tr("Level sensor"));
    ui->btnFactoryReset2->setText(tr("Factory reset"));
    ui->btnMyAccount->setText(tr("My account"));
    ui->btnPrinterPos->setText(tr("Printer position"));
    ui->btnNozzleModel->setText(tr("Nozzle model"));
    ui->btnLcdProtect->setText(tr("LCD Protect"));
    ui->btnUploadLogs->setText(tr("Upload logs"));
    initWidget();
}

// ============================================================
// buzzerPlay
// ============================================================

struct PthreadMutexGuard {
    pthread_mutex_t &m;
    inline explicit PthreadMutexGuard(pthread_mutex_t &mtx) : m(mtx) {
        pthread_mutex_lock(&m);
    }
    inline ~PthreadMutexGuard() {
        pthread_mutex_unlock(&m);
    }
};

class buzzerPlay {
public:
    enum TuneId {
        TUNE_0 = 0
    };

    std::string m_str0;             // +0x00
    std::string m_devPath;          // +0x04
    std::string m_str2;             // +0x08
    std::string m_str3;             // +0x0c
    bool m_isPlaying;               // +0x10
    uint8_t bp_pad2[0x03];
    std::queue<TuneId> m_queue;     // +0x14 (size 0x28)
    pthread_t m_thread;             // +0x3c
    pthread_mutex_t m_mutex;        // +0x40

    buzzerPlay(std::string pwm);
    ~buzzerPlay();
    int play(TuneId id);
    bool stop();
};

void __attribute__((used)) _buzzerPlay_pop_front_helper(std::deque<buzzerPlay::TuneId> &q)
{
    q.pop_front();
    std::deque<buzzerPlay::TuneId> tmp;
    (void)tmp;
}

// ADDRESS: FIRMWAREEXE 0x001a8f30
// SYMBOL: _ZN10buzzerPlay4playENS_6TuneIdE
int buzzerPlay::play(TuneId id)
{
    PthreadMutexGuard lock(m_mutex);
    m_queue.push(id);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001a905c
// SYMBOL: _ZN10buzzerPlayD1Ev
buzzerPlay::~buzzerPlay()
{
}

// ADDRESS: FIRMWAREEXE 0x001a919c
// SYMBOL: _ZN10buzzerPlayC2ESs
buzzerPlay::buzzerPlay(std::string pwm)
    : m_isPlaying(false), m_queue(), m_thread(0)
{
    pthread_mutex_init(&m_mutex, 0);
    if (pwm == "pwm6") {
        m_str0 = "/sys/class/pwm/pwmchip0/export";
        m_devPath = "/sys/class/pwm/pwmchip0/pwm6/enable";
        m_str2 = "/sys/class/pwm/pwmchip0/pwm6/period";
        m_str3 = "/sys/class/pwm/pwmchip0/pwm6/duty_cycle";
    } else if (pwm == "pwm1") {
        m_str0 = "/sys/class/pwm/pwmchip1/export";
        m_devPath = "/sys/class/pwm/pwmchip1/pwm1/enable";
        m_str2 = "/sys/class/pwm/pwmchip1/pwm1/period";
        m_str3 = "/sys/class/pwm/pwmchip1/pwm1/duty_cycle";
    } else if (pwm == "pwm2") {
        m_str0 = "/sys/class/pwm/pwmchip2/export";
        m_devPath = "/sys/class/pwm/pwmchip2/pwm2/enable";
        m_str2 = "/sys/class/pwm/pwmchip2/pwm2/period";
        m_str3 = "/sys/class/pwm/pwmchip2/pwm2/duty_cycle";
    } else if (pwm == "pwm3") {
        m_str0 = "/sys/class/pwm/pwmchip3/export";
        m_devPath = "/sys/class/pwm/pwmchip3/pwm3/enable";
        m_str2 = "/sys/class/pwm/pwmchip3/pwm3/period";
        m_str3 = "/sys/class/pwm/pwmchip3/pwm3/duty_cycle";
    }
}

// ADDRESS: FIRMWAREEXE 0x001a97f8
// SYMBOL: _ZN10buzzerPlay4stopEv
bool buzzerPlay::stop()
{
    PthreadMutexGuard lock(m_mutex);
    while (m_queue.size()) {
        m_queue.pop();
    }
    if (m_isPlaying) {
        m_isPlaying = false;
        int fd = open(m_devPath.c_str(), O_RDWR);
        write(fd, "0", 1);
        pthread_cancel(m_thread);
    }
    return true;
}

// ============================================================
// GuiderWifi
// ============================================================

namespace WIFINAMESPACE {
class Wifi {
public:
    std::string getConfigCountry();
    void writeCountryToConfig(const std::string &country);
};
}

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog @0x6a17f0
public:
    Ui::GuiderWifi *ui;          // +0x14
    uint8_t gw_pad0[0x4c];
    WIFINAMESPACE::Wifi *m_wifi; // +0x64

    void doInitWifi();
};

// ADDRESS: FIRMWAREEXE 0x00237600
// SYMBOL: _ZN10GuiderWifi10doInitWifiEv
void GuiderWifi::doInitWifi()
{
    ui->w34->setEnabled(false);
    std::string country;
    if (m_wifi) {
        country = m_wifi->getConfigCountry();
    }
    system("echo \"ctrl_interface=DIR=/var/run/wpa_supplicant\" > /etc/wpa_supplicant.conf");
    usleep(100);
    system("echo \"update_config=1\" >> /etc/wpa_supplicant.conf");
    if (m_wifi && !country.empty()) {
        m_wifi->writeCountryToConfig(country);
    }
    sync();
    ui->w34->setEnabled(true);
    update();
}
