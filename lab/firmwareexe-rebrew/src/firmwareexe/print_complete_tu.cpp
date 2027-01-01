// Batch 36 real-VA-ordered Print uic-TU draft (zero __asm__, zero ADDRESS/SYMBOL tags)
// Batch 34 uic-TU draft for Print (Ui_Print setupUi + retranslateUi + 35 Print methods)
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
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
#include <QtGui/QSizePolicy>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <pthread.h>
#include <stdint.h>
#include <string>
#include <unistd.h>
#include <vector>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QMovie>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator[](unsigned int index);
    Value &operator[](const char *key);
    unsigned int size() const;
    bool isObject() const;
    bool isArray() const;
    bool isMember(const char *key) const;
    std::string asString() const;
    float asFloat() const;
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
} // namespace Json

namespace ffsdk {
class Mutex {
public:
    ~Mutex();
    void lock();
    void unlock();
private:
    uint8_t pad[0x18];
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
    static T *getInstance() {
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

template <typename T>
Mutex Singleton<T>::m_mutex;
template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

class FileManager {
public:
    static bool exists(const std::string &path);
    static void removeDir(const std::string &path, bool recursive);
    static bool mkdir(const std::string &path);
    static int copy(const std::string &src, const std::string &dst, const std::function<void(int, int)> &cb = std::function<void(int, int)>());
};

class Zip {
public:
    static int uncompress(const std::string &zipPath, const std::string &outDir, const std::string &pwd);
};
} // namespace ffsdk

enum Enum_Print_State {
    Print_State_None = 0,
    Print_State_Heating = 1,
    Print_State_Play = 2,
    PRINT_STATE_2 = 2, PRINT_STATE_4 = 4, PRINT_STATE_5 = 5, PRINT_STATE_6 = 6, Print_State_Pause = 3,
    Print_State_Paused = 4,
    Print_State_Resuming = 5,
    Print_State_Stop = 6,
    Print_State_Complete = 7
};

enum APIType {
    API_TYPE_0 = 0
};

enum SetTempType { TEMP_EXTRUDER_R = 1, TEMP_EXTRUDER_L = 2, TEMP_PLATFORM = 3 };
enum ExtruderType { Extruder_Left = 0, Extruder_Right = 1,
    EXTRUDER_1 = 1,
    EXTRUDER_2 = 2
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1, ICON_TYPE_1 = 1,
    Icon_Type_2 = 2
};

enum Machine_Status {
    Machine_Status_0 = 0,
    Machine_Status_1 = 1,
    Machine_Status_2 = 2,
    Machine_Status_3 = 3,
    Machine_Status_Paused = 2, Machine_Status_5 = 5,
    Machine_Status_4 = 4,
    Machine_Status_9 = 9,
    Machine_Status_13 = 13
};

enum Move_Mode {
    Move_Mode_0 = 0,
    Move_Mode_1 = 1,
    Move_Mode_2 = 2
};

struct FanInfo {
    uint8_t pad00;
    bool isRightCoolFanOpen;
    bool isChamberFanOpen;
    bool isFanOpen;
    bool isLedOpen;
    bool isTvocFanOpen;
};

class FanRunInfo {
public:
    uint8_t pad00[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo &getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    float m_f2c;             // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

struct PrintContinueConfig {
    QString powerFlag;
    QString fileName;
    QString position;
    QString position2;
    int lineNum;
    float zOffset;
    float eOffset;
    int speedOffset;
    int nozzleLeftTemp;
    int nozzleRightTemp;
    int bedTemp;
    int chamberTemp;
    int extruderUsed;
    QString polarId;
    QString leftFan;
    QString rightFan;
    QString chamberFan;
    QString clearFan;
    QString zAdjust;
    int gcodeTime;
    QString appJobId;
    QString appThum;
    QString absolute_extrude;
    QString levelPrint;
    int platerId;
    int filePos;
    QString excludeObjects;
};

class CPowerSavingModeFile {
public:
    int getPowerSavingMode(PrintContinueConfig &cfg);
    int setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

struct MFConfig {
    int f00;
    QString s04;
    QString s08;
};

void read3mfConfig(QString filePath, QMap<int, MFConfig> &configMap);

class Config {
public:
    void setPrinterTotalTime(int t);
    bool getRightFilamentDetect();
    int getCameraVideoStatus();
    int getCameraStatus();
    float getzProbeOffset();
    void setzProbeOffset(float val);
    bool getBuzzerStatus();
    bool getPowerStatus();
    int getPowerDelayTime();
    bool getGuideStatus();
    void setGuideStatus(bool v);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class buzzerPlay {
public:
    enum TuneId {
        TUNE_0 = 0,
        TUNE_1 = 1
    };
    static buzzerPlay *getInstance(std::string dev);
    void start();
    void play(TuneId id);
};

enum PrinterStatusManager { PRINTER_STATUS_3 = 3,
    PrinterStatusManager_0 = 0,
    PrinterStatusManager_1 = 1,
    PrinterStatusManager_3 = 3,
    PrinterStatusManager_6 = 6
};

class FlashClient {
public:
    void doCmdPause();
    void doCmdResume();
    void doCmdCancel();
    void completePrint();
    void idlePrint();
};

class PolarClient {
public:
    void sendPauseStatus();
    void sendResumeStatus();
    void sendCancelStatus();
    void sendCompleteStatus();
    void sendIdleStatus();
};

class AppClient {
public:
    void appFastUpdateStatus();
    void clearPrintThum();
};

class DrawWidget : public QWidget {
public:
    static DrawWidget *instDrawWidget;
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad14[0x144 - sizeof(QMainWindow)];
    AppClient *m_appClient;         // +0x144
    uint8_t pad148[0x2d8 - 0x148];
    PolarClient *m_polarClient;     // +0x2d8
    uint8_t pad2dc[0x2e0 - 0x2dc];
    FlashClient *m_flashClient;     // +0x2e0
    float getTvocValue();
    void mainClearAppJobId();
    void setPrintFileName(QString name);
    int setPrintTimeUsed(int t);
    void setPrintBuildTime(int t);
    void setPrintProgressValue(float value);
    void setPrintFilamentStatus(bool status);
    void setMainMachineStatus(Machine_Status status);
    void setMoveMode(Move_Mode mode);
    void setPrinterStatusManager(PrinterStatusManager mgr);
    void setExtruderType(ExtruderType type);
    void createPrintVideo(QString path);
    QString getPrintFileName();
    void printFinishShowHome();
    void checkFirmwareVersion();
    void resetIsError();
};

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type icon, QString msg, QString yes, QString no, QWidget *parent = 0);
    void setLabelText(QString msg);
};
class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
    ProgressDialog(QString msg, QWidget *parent = 0);
    void setValue(int v);
    void setLabelText(QString msg);
};
class CancelDialog : public QDialog {
public:
    static CancelDialog *instCancelDialog;
    CancelDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    void setStateClear();
    uint8_t pad14[0x18 - 0x14];
};

class CompletePrintDialog : public QDialog {
public:
    static CompletePrintDialog *instCompletePrintDialog;
    CompletePrintDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    void setStateClear();
    uint8_t pad14[0x18 - 0x14];
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class ResumeDialog : public QDialog {
public:
    static ResumeDialog *instResumeDialog;
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x1c - 0x14];
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    AutoCloseDialog(QString text, int time = 2, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x1c - 0x14];
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    uint8_t pad14[0x18 - 0x14];
};

class UncompressPrint : public QDialog {
public:
    static UncompressPrint *instUncompressPrint;
    UncompressPrint(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x28 - 0x14];
};

extern void *pthreadUncompressPrint(void *arg);

class CloudDecompressingDialog {
public:
    static void closeDialog();
    static void showDialog();
};

struct EXCLUDE_OBJECT;
class SerialObject {
public:
    bool getE0Filament();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool waitArriveTemperature(bool b1, bool b2, bool b3);
    int getRealPrintSpeed();
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void setRightNozzleTemp(int temp);
    void setNozzleHeat(int temp);
    void printFileTemperature(int temp);
    void setCurrentPrintFilamentLength(float len);
    void clearRecoveryExcludeObjects();
    void stopBuild();
    void initPrint(bool b = false);
    QString getTemperatureStr();
    void homeManager(bool b1, bool b2, bool b3);
    void setLeftNozzleTemp(int temp);
    QList<EXCLUDE_OBJECT> getRecoveryExcludeObjects();
    void setPlatformHeat(int temp);
    void pauseBuild();
    void setAsynGcodeAdjustZ(QString cmd);
    void setzAdjustPrinting(QString val);
    void setChamberFanControl(float val);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString speed);
    void setCoolRightFanControl(float val);
    void setAsynGcodeAdjustRightCoolFan(QString cmd, QString speed);
    void openInternalLoopFan();
    void openExternalLoopFan();
    void closeLoopFan();
    void slot_endM114(QString file);
    void slot_setM114(QString file);
    void slot_closeDataWidget();
    void doCoolLeftFanValue(float value);
    void closePrintPthread(unsigned long threadId);
    void homePrintPause();
    void homePrintPauseFinish();
    void homePrintResume();
    void homePrintResumeFinish(bool flag);
    void printCompletedPowerOff();
    void doNoFilament(ExtruderType type);
    void doFlashPrintSetSpeed(int speed);
    void getTempValue(int value);
    void restoreRecoveryExcludeObjects();
    void homeGcodeLoadedDoRecoveryExclude();
    void endUncompress(int ret);
    void homePrintHappendError();
    void slot_preparationFinished();
    void preHeatingPrintDo();
    void on_dataCancel_clicked();
    void hideDataWidget();
    void on_stop_clicked();
    void doPrintFileDetailMsg();
    void startAutoCalibrationThread();
    void preStartPrint();
    void resetZcheck(bool b1, bool b2, bool b3);
    void showBedMeshInfo(QString info);
    void guiderPrintSaveValue();
    void sig_endUncompress(int ret);
    void resetSpeed();
    void startPrintThread();
    void closeDataWidget();
    void startPrintPthread(QString path, bool isRecovery, bool levelPrint, int platerId);
};

namespace Ui {
class Print {
public:
    union { QWidget *widget_00; QWidget *widgetCalData; }; // +0x00
    uint8_t pad04[0x04];
    QLabel *label_min;              // +0x08
    QLabel *label_max;              // +0x0c
    QLabel *label_10;               // +0x10
    QWidget *widget_14;             // +0x14
    QWidget *widget_18;             // +0x18
    uint8_t pad1c[0x9c - 0x1c];
    QLabel *end;                    // +0x9c
    QLabel *set;                    // +0xa0
    union { QWidget *widget_a4; QWidget *widgetAllPrint; }; // +0xa4
    uint8_t pada8[0xb0 - 0xa8];
    QPushButton *btn_pause;         // +0xb0
    QPushButton *btn_stop;          // +0xb4
    uint8_t padb8[0xbc - 0xb8];
    QPushButton *btn_resume;        // +0xbc
    QProgressBar *progressBar;      // +0xc0
    QLabel *label_state;            // +0xc4
    QLabel *label_progress;         // +0xc8
    QLabel *label_time;             // +0xcc
    QToolButton *btn_d0;            // +0xd0
    union { QWidget *widget_d4; QWidget *framePrePrint; }; // +0xd4
    uint8_t padd8[0x10c - 0xd8];
    QToolButton *platform;          // +0x10c
    QToolButton *extruderL;         // +0x110
    uint8_t pad114[0x118 - 0x114];
    QWidget *widget_118;            // +0x118
    QLabel *tvocLabel;              // +0x11c
    QLabel *extruderT;              // +0x120
    QLabel *bedT;                   // +0x124
    uint8_t pad128[0x12c - 0x128];
    QToolButton *platformAdm;       // +0x12c
    QToolButton *extruderAdm;       // +0x130
    QWidget *widget_134;            // +0x134
    QLabel *bedTAdm;                // +0x138
    QLabel *extruderTAdm;           // +0x13c
    QWidget *widget_140;            // +0x140
    union { QWidget *widget_144; QWidget *framePrint; }; // +0x144
    uint8_t pad148[0x150 - 0x148];
    QLabel *label_speed;            // +0x150
    uint8_t pad154[0x178 - 0x154];
    QLabel *labelZ;                 // +0x178
    uint8_t pad17c[0x180 - 0x17c];
    QLabel *labelRealSpeed;         // +0x180
    uint8_t pad184[0x19c - 0x184];
    QLabel *label_rightCoolFan;     // +0x19c
    QPushButton *exclude;           // +0x1a0
    uint8_t pad1a4[0x1ac - 0x1a4];
    QLabel *label_chamberFan;       // +0x1ac
    uint8_t pad1b0[0x1f0 - 0x1b0];
    QLabel *labelLayerTotal;        // +0x1f0
};
} // namespace Ui

struct EXCLUDE_OBJECT {
    std::string name;      // +0x00
    bool flag04;           // +0x04
    struct { int f08, f0c; } fields; // +0x08
    bool flag10;           // +0x10
    std::string path;      // +0x14
    EXCLUDE_OBJECT() : fields{} {}
};

template <> void QList<EXCLUDE_OBJECT>::clear();

class Print : public QDialog {
public:
    static Print *instPrint;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad14[0x19 - sizeof(QDialog)];
    bool m_bedMeshFlag;             // +0x19
    uint8_t pad1a[0x20 - 0x1a];
    bool m_isPrepError;             // +0x20
    uint8_t pad21[0x24 - 0x21];
    QString m_s24;                  // +0x24
    uint8_t pad28[0x2c - 0x28];
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    uint8_t pad31[0x34 - 0x31];
    int m_34;                       // +0x34
    ffsdk::Mutex m_mutex;           // +0x38
    QMutex m_mutex50;               // +0x50
    QString m_printFilePath;        // +0x54
    QString m_file58;               // +0x58
    QString m_file5c;               // +0x5c
    SerialObject *m_serial;         // +0x60
    union { bool m_b64; bool m_flag_64; }; // +0x64
    bool m_prepared;                // +0x65
    bool m_66;                      // +0x66
    uint8_t pad67;
    pthread_mutex_t m_startMutex;   // +0x68
    QMutex m_qtMutex;               // +0x80
    uint8_t pad84[0x9a - 0x80 - sizeof(QMutex)];
    bool m_isRecovery;              // +0x9a
    bool m_9b;                      // +0x9b
    bool m_9c;                      // +0x9c
    uint8_t pad9d[0xa4 - 0x9d];
    bool m_dataCancel;              // +0xa4
    uint8_t pada5[0xa6 - 0xa5];
    union { bool m_a6; bool m_autoCalibClose_a6; }; // +0xa6
    union { bool m_a7; bool m_autoCalibClose_a7; }; // +0xa7
    union { bool m_a8; bool m_autoCalibClose_a8; }; // +0xa8
    bool m_a9;                      // +0xa9
    union { bool m_aa; bool m_flagAA; }; // +0xaa
    union { bool m_ab; bool m_isCanceled; }; // +0xab
    bool m_ac;                      // +0xac
    bool m_ad;                      // +0xad
    uint8_t padae[0xb0 - 0xae];
    QMovie *m_tvocMovie;            // +0xb0
    bool m_bB4;                     // +0xb4
    bool m_bB5;                     // +0xb5
    uint8_t padb6[0xb8 - 0xb6];
    union { int m_b8; int m_speed; }; // +0xb8
    float m_zOffset;                // +0xbc
    float m_zOffsetBase;            // +0xc0
    int m_buildTime;                // +0xc4
    int m_totalTime;                // +0xc8
    uint8_t padcc[0xdc - 0xcc];
    QString m_sdc;                  // +0xdc
    uint8_t pade0[0xe8 - 0xe0];
    int m_pauseNozzleTemp;          // +0xe8
    int m_ec;                       // +0xec
    int m_pauseBedTemp;             // +0xf0
    int m_f4;                       // +0xf4
    int m_minCounter;               // +0xf8
    bool m_showRemaining;           // +0xfc
    uint8_t padfd[0x100 - 0xfd];
    float m_progress;               // +0x100
    bool m_isLocal;                 // +0x104
    uint8_t pad105[0x108 - 0x105];
    QString m_s108;                 // +0x108
    QString m_filamentType;         // +0x10c
    union { Enum_Print_State m_printState; Enum_Print_State m_printStatus; }; // +0x110
    union { int m_printMode; int m_int114; }; // +0x114
    int m_118;                      // +0x118
    uint8_t pad11c[0x180 - 0x11c];
    float m_levelData[25][3];       // +0x180
    uint8_t pad2ac[0x3d0 - (0x180 + sizeof(float) * 75)];
    bool m_dataReply;               // +0x3d0
    uint8_t pad3d1[0x3d4 - 0x3d1];
    QTimer *m_powerOffTimer;        // +0x3d4
    float m_coolLeftFan;            // +0x3d8
    float m_rightCoolFan;           // +0x3dc
    uint8_t pad3e0[0x3e4 - 0x3e0];
    float m_chamberFan;             // +0x3e4
    struct ExcludeView {
        int *begin;
        size_t size() const { return reinterpret_cast<uintptr_t>(begin); }
    } m_exclude;                    // +0x3e8
    std::string m_str3ec;           // +0x3ec
    uint8_t pad3f0[0x41c - 0x3f0];
    std::string m_str41c;           // +0x41c
    std::string m_str420;           // +0x420
    QList<EXCLUDE_OBJECT> m_excludeList; // +0x424
    bool m_hasRecoveryExclude;      // +0x428

    void sig_preparationFinished();
    std::string trim(const std::string &str);
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void collectPrintImage(int progress, bool flag);
    void showPrintState(Enum_Print_State state);
    void printPauseToMain();
    void doCancelPrint();
    void on_resume_clicked();
    void startPrint();
    void noFilament(ExtruderType type);
    void startPthreadUncompress();
    virtual ~Print();
    void getPrintFileDetailMsg(QString path);
    void initFanControl();

    void doPrintStateClear(std::string state);
    void checkTvocFan();
    void checkLevelEachPrint();
    void preparationFinished();
    void on_dataReply_clicked();
    QString getLayerValue();
    void homePrintRealSpeed(int speed);
    void delayPauseStatus();
    void homePrintStartSendGcode();
    void cancelDialogClose();
    void delayResumeStatus();
    std::string removeCommentPrefix(const std::string &line);
    void getTemperature();
    void doEndUncompress(int ret);
    void makeJpgDir();
    void showPrintProgress(float progress, bool flag);
    void doChamberFanValue(float value);
    void on_pause_clicked();
    void resetZOffset();
    void resetChamberFan();
    void resetCoollingFan();
    void sig_endUncompress(int ret);
    void resetSpeed();
    void startPrintThread();
    void closeDataWidget();
    void printBuildToMain();
    void slot_endM114(QString file);
    void slot_setM114(QString file);
    void slot_closeDataWidget();
    void doCoolLeftFanValue(float value);
    void closePrintPthread(unsigned long threadId);
    void homePrintPause();
    void homePrintPauseFinish();
    void homePrintResume();
    void homePrintResumeFinish(bool flag);
    void printCompletedPowerOff();
    void doNoFilament(ExtruderType type);
    void doFlashPrintSetSpeed(int speed);
    void getTempValue(int value);
    void restoreRecoveryExcludeObjects();
    void homeGcodeLoadedDoRecoveryExclude();
    void endUncompress(int ret);
    void homePrintHappendError();
    void slot_preparationFinished();
    void preHeatingPrintDo();
    void on_dataCancel_clicked();
    void hideDataWidget();
    void on_stop_clicked();
    void doPrintFileDetailMsg();
    void startAutoCalibrationThread();
    void preStartPrint();
    void resetZcheck(bool b1, bool b2, bool b3);
    void showBedMeshInfo(QString info);
    void guiderPrintSaveValue();
    void saveLevelPrintData();
    void clearLevelPrintData();
    void setMainWindowButtonEnable(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void homePrintCancel();
    void doAppPrintAction(std::string action);
    void homePrintCompleted();
    void initWidget();
    QString getPrintFilePathName();
    void delayStartPrint();
    int do3MfPrintFile();
    void getBedMeshMapValue();
    void continuePrint();
    void saveExcludeObjectsToRecovery();
    void updateExcludeList(QList<EXCLUDE_OBJECT> list);
    void doAppExcludeObjects(std::string objectJsonStr);
};

// Draft for 0x00133078 (_ZN5PrintD2Ev)
Print::~Print()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    pthread_mutex_destroy(&m_startMutex);
    pthread_mutex_destroy(reinterpret_cast<pthread_mutex_t *>(&m_qtMutex));
    Print::instPrint = 0;
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    QString baseName = QFileInfo(MainWindow::instMainWindow->getPrintFileName()).completeBaseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", "\\ ");
    }
    system(("rm /data/" + baseName + ".bmp").toStdString().c_str());
    m_isCancel = false;
    m_prepared = false;
    m_printState = Print_State_None;
    m_serial->printFileTemperature(0);
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600", true, API_TYPE_0, false, false);
    m_serial->setCurrentPrintFilamentLength(0.0f);
    if (m_powerOffTimer) {
        m_powerOffTimer->stop();
        delete m_powerOffTimer;
        m_powerOffTimer = 0;
    }
    if (DrawWidget::instDrawWidget) {
        DrawWidget::instDrawWidget->close();
        DrawWidget::instDrawWidget = 0;
    }
    if (m_tvocMovie) {
        m_tvocMovie->stop();
        delete m_tvocMovie;
        m_tvocMovie = 0;
    }
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    MainWindow::instMainWindow->setMoveMode(Move_Mode_0);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_0);
    MainWindow::instMainWindow->m_flashClient->idlePrint();
    MainWindow::instMainWindow->m_polarClient->sendIdleStatus();
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_0);
    MainWindow::instMainWindow->m_appClient->clearPrintThum();
    MainWindow::instMainWindow->setPrintFileName("");
    MainWindow::instMainWindow->setPrintTimeUsed(0);
    MainWindow::instMainWindow->setPrintBuildTime(0);
    MainWindow::instMainWindow->setPrintProgressValue(0.0f);
    MainWindow::instMainWindow->printFinishShowHome();
    if (getConfigFile()->configFile()->getGuideStatus()) {
        getConfigFile()->configFile()->setGuideStatus(false);
        MainWindow::instMainWindow->checkFirmwareVersion();
    }
    delete ui;
}








// CONTEXT-ONLY: FIRMWAREEXE 0x00133acc
// CONTEXT-UNPROMOTED_SYMBOL: _ZN5Print18getBedMeshMapValueEv
void Print::getBedMeshMapValue()
{
    QString response = m_serial->sendGcodeCmd("BED_MESH_MAP", true, API_TYPE_0, false, false);
    response = response.replace("mesh_map_output", "").trimmed();
    response = response.replace("ok", "").trimmed();
    qDebug() << __func__ << "bed_mesh_map: " << response;

    Json::Value root;
    float zValues[25] = {};
    bool parsed;
    {
        Json::Reader reader;
        parsed = reader.parse(response.toStdString(), root);
    }
    if (!parsed) {
        qDebug() << __func__ << "parse register response data error\n";
        return;
    }

    if (root.isObject()) {
        Json::Value zPositions = root["z_positions"];
        int count = 0;
        for (unsigned int row = 0; row < zPositions.size(); ++row) {
            float *next = zValues + count;
            for (unsigned int column = 0; column < 5; ++column) {
                qDebug() << "arrayNum" << zPositions[row][column].asFloat();
                if (count == 25)
                    break;
                *next++ = zPositions[row][column].asFloat();
                ++count;
            }
        }
    }

    for (int end = 24; end >= 0; --end) {
        float *current = zValues;
        for (int i = 0; i < end; ++i, ++current) {
            const float left = current[0];
            const float right = current[1];
            if (left > right) {
                current[0] = right;
                current[1] = left;
            }
        }
    }
    ui->label_min->setText(tr("Min: ") + QString().number(zValues[0]));
    ui->label_max->setText(tr("Max: ") + QString().number(zValues[24]));
}



// CTX-copy from print_w15.cpp (0x0013436c)
void Print::guiderPrintSaveValue()
{
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE SAVE=MESH_DATA"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE REMOVE=default"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("SAVE_CONFIG"), true, API_TYPE_0, false, false);
    sleep(5);
    int cnt = 0;
    while (true) {
        QString temp = m_serial->getTemperatureStr();
        cnt++;
        qDebug() << __FUNCTION__ << "temp: " << temp;
        bool ok = temp.contains("ok T:0", Qt::CaseInsensitive);
        if (!ok || cnt == 60) {
            break;
        }
        sleep(1);
    }
    sleep(1);
    sync();
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE LOAD=MESH_DATA"), true, API_TYPE_0, false, false);
    sleep(1);
    sync();
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
}









// CONTEXT-ONLY (0x00134800 _ZN5Print14getTemperatureEv)
void Print::getTemperature()
{
    int curExt = m_serial->getNozzleRightRealTemp();
    int tarExt = m_serial->getNozzleRightTargetTemp();
    int curBed = m_serial->getBedRealTemp();
    int tarBed = m_serial->getBedTargetTemp();

    if (tarExt == 0) {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        if (ui->extruderTAdm->isVisible() || ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(false);
            ui->extruderT->setVisible(false);
        }
    } else {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        ui->extruderTAdm->setText(QString().number(tarExt) + "℃");
        ui->extruderT->setText(QString().number(tarExt) + "℃");
        if (!ui->extruderTAdm->isVisible() || !ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(true);
            ui->extruderT->setVisible(true);
        }
    }

    if (tarBed == 0) {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        if (ui->bedTAdm->isVisible() || ui->bedT->isVisible()) {
            ui->bedT->setVisible(false);
            ui->bedTAdm->setVisible(false);
        }
    } else {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        ui->bedTAdm->setText(QString().number(tarBed) + "℃");
        ui->bedT->setText(QString().number(tarBed) + "℃");
        if (!ui->bedTAdm->isVisible() || !ui->bedT->isVisible()) {
            ui->bedT->setVisible(true);
            ui->bedTAdm->setVisible(true);
        }
    }

    checkTvocFan();
    homePrintRealSpeed(m_serial->getRealPrintSpeed());

    if (m_aa && (curBed - tarBed) <= 6) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0");
        m_aa = false;
    }

    if (m_printState == 2) {
        m_qtMutex.lock();
        m_buildTime++;
        m_qtMutex.unlock();
        MainWindow::instMainWindow->setPrintBuildTime(m_buildTime);

        m_minCounter++;
        if (m_minCounter >= 60) {
            m_minCounter = 0;
            getConfigFile()->configFile()->setPrinterTotalTime(1);
        }

        if (m_showRemaining) {
            int rem = m_totalTime * (1.0 - m_progress);
            ui->label_time->setText(staticMetaObject.tr("Remaining: ", 0) +
                                    QString::number(rem / 3600) + "h " +
                                    QString::number((rem % 3600) / 60) + "min");
        } else {
            ui->label_time->setText(staticMetaObject.tr("Printing: ", 0) +
                                    QString::number(m_buildTime / 3600) + "h " +
                                    QString::number((m_buildTime % 3600) / 60) + "min");
        }

        if (!m_serial->getE0Filament() && getConfigFile()->configFile()->getRightFilamentDetect()) {
            noFilament(EXTRUDER_2);
            sleep(1);
        }
    }

    if (m_printMode == 1 && !m_ac) {
        if (m_serial->waitArriveTemperature(false, false, true) && !m_ad) {
            m_ad = true;
            if (m_isRecovery) {
                m_serial->setRightNozzleTemp(m_pauseNozzleTemp - 40);
            } else {
                m_serial->setRightNozzleTemp(m_pauseNozzleTemp);
            }
            sleep(1);
            QCoreApplication::processEvents();
            sleep(1);
            QCoreApplication::processEvents();
        }
        if (m_serial->waitArriveTemperature(false, true, false) && m_ad) {
            m_printMode = 2;
            startPrint();
        }
    }

    QTimer::singleShot(1000, this, SLOT(getTemperature()));
}






// CTX-copy from print_methods_w4.cpp (0x001357ac)
void Print::slot_endM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->end->setText(file);
    update();
}





// CTX-copy from print_methods_w4.cpp (0x001358e8)
void Print::slot_setM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->set->setText(file);
    update();
}





// CTX-copy from print_methods_w4.cpp (0x00135a24)
void Print::slot_closeDataWidget()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    ui->widgetAllPrint->show();
    ui->widgetCalData->hide();
    ui->framePrePrint->hide();
    ui->framePrint->show();
}









// CTX-copy from print_w25.cpp (0x00135b60)
void Print::startPthreadUncompress()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (!m_isLocal) {
        CloudDecompressingDialog::showDialog();
    } else {
        QString msg = tr("Extracting file,please wait...");
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setLabelText(msg);
        } else {
            UncompressPrint::instUncompressPrint = new UncompressPrint(msg, 0);
        }
        UncompressPrint::instUncompressPrint->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompressPrint, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setVisible(false);
            UncompressPrint::instUncompressPrint->close();
            UncompressPrint::instUncompressPrint = nullptr;
        }
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}








// CONTEXT-ONLY (0x00135f54 _ZN5Print14do3MfPrintFileEv)
int Print::do3MfPrintFile()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        QString unPath = QString("/data/3mf/model") + "/" + QFileInfo(m_printFilePath).completeBaseName();
        qDebug() << "../source/UI/print.cpp" << __func__ << "unPath: " << unPath;
        if (!QDir(unPath).exists()) {
            ffsdk::FileManager::mkdir(unPath.toStdString());
            sync();
            int retry = 3;
            while (retry > 0) {
                qDebug() << "../source/UI/print.cpp" << __func__ << "m_fileName: " << m_printFilePath;
                qDebug() << "../source/UI/print.cpp" << __func__ << "unPath: " << unPath;
                int ret = ffsdk::Zip::uncompress(m_printFilePath.toStdString(), unPath.toStdString(), "");
                if (ret >= 0) {
                    qCritical() << "../source/UI/print.cpp" << __func__ << "compress success";
                    break;
                }
                qCritical() << "../source/UI/print.cpp" << __func__ << "uncompress error";
                ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
                retry--;
            }
            if (retry == 0) {
                return -1;
            }
        } else {
            qCritical() << "../source/UI/print.cpp" << __func__ << "unPath is exists";
        }

        QMap<int, MFConfig> configMap;
        read3mfConfig(unPath + "/Metadata/model_settings.config", configMap);
        for (int i = 0; i < configMap.size(); i++) {
            MFConfig cfg = configMap[i];
            if (m_34 == -1) {
                if (!cfg.s04.isEmpty() && !cfg.s08.isEmpty()) {
                    m_file58 = unPath + "/" + cfg.s04;
                    m_file5c = unPath + "/" + cfg.s08;
                    break;
                }
            } else if (m_34 == cfg.f00) {
                m_file58 = unPath + "/" + cfg.s04;
                m_file5c = unPath + "/" + cfg.s08;
                break;
            }
        }
        sync();
        qDebug() << "../source/UI/print.cpp" << __func__ << "print 3mf filaName: " << m_file58;
        qDebug() << "../source/UI/print.cpp" << __func__ << "print 3mf thumName: " << m_file5c;
    }
    sync();
    return 0;
}








// CONTEXT-ONLY (0x00136930 _ZN5Print15doEndUncompressEi)
void Print::doEndUncompress(int ret)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "ret: " << ret;
    if (m_isLocal) {
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setVisible(false);
            UncompressPrint::instUncompressPrint->close();
            UncompressPrint::instUncompressPrint = 0;
            qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "UncompressPrint::instUncompressPrint will close";
        }
    } else {
        CloudDecompressingDialog::closeDialog();
    }
    repaint();
    QCoreApplication::processEvents();
    if (ret < 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("File error"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
        close();
    }
    QTimer::singleShot(100, this, "1doPrintFileDetailMsg()");
}








// CONTEXT-ONLY (0x00136cbc _ZN5Print10makeJpgDirEv)
void Print::makeJpgDir()
{
    QFileInfo fi(m_printFilePath);
    QString baseName = fi.baseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", " ");
    }
    QString dir = QString("/data/camera/jpeg") + "/" + baseName;
    if (ffsdk::FileManager::exists(dir.toStdString())) {
        if (m_isRecovery) {
            qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Recovery Print Not removeDir";
        } else {
            ffsdk::FileManager::removeDir(dir.toStdString(), true);
            if (!ffsdk::FileManager::mkdir(dir.toStdString())) {
                qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create video folder:" << dir << "\n";
            }
        }
    } else {
        ffsdk::FileManager::mkdir(dir.toStdString());
    }
}














// Clean-room QString wrapper without __asm__.
struct ImagePath {
    QString value;
    explicit ImagePath(const char *path) : value(path) {}
};

// CTX-ADDRESS: FIRMWAREEXE 0x001371b4
// CTX-SYMBOL: _ZN5Print17collectPrintImageEib
void Print::collectPrintImage(int progress, bool flag)
{
    if (flag) {
        return;
    }
    QString filePath;
    QString targetPath;
    QFileInfo fileInfo(m_printFilePath);
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    QString baseName = fileInfo.completeBaseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", " ");
    }
    targetPath = QString("/data/camera/jpeg") + QString("/") + baseName;
    if (!ffsdk::FileManager::exists(targetPath.toStdString())) {
        ffsdk::FileManager::mkdir(targetPath.toStdString());
        sync();
    }
    targetPath = QString("/data/camera/jpeg") + QString("/") + baseName + "/" + baseName + "_";
    sprintf(buf, "%s%03d%s", targetPath.toStdString().c_str(), progress, ".jpg");
    filePath = QString("/data/camera") + "/camera.jpg";
    int ret = 0;
    for (int i = 0; i < 5; i++) {
        ret = ffsdk::FileManager::copy(filePath.toStdString(), ImagePath(buf).value.toStdString());
        if (ret == 0) {
            break;
        }
    }
    qDebug() << __func__ << " filePath : " << filePath;
    qDebug() << __func__ << " targetPath: " << QString(buf);
    if (ret != 0) {
        qWarning() << __func__ << 2300 << "collect frame failed after 5 retries, ret:" << ret << "src:" << filePath << "dst:" << QString(buf);
    }
}








// CONTEXT-ONLY (0x001379bc _ZN5Print17showPrintProgressEfb)
void Print::showPrintProgress(float progress, bool flag)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "progress: " << progress;
    if (progress > 0.99) {
        m_progress = 1.0f;
    } else {
        m_progress = progress;
    }
    MainWindow::instMainWindow->setPrintProgressValue(m_progress);
    int pct = (int)(m_progress * 100.0f);
    if (pct < 1) {
        pct = 1;
    }
    ui->progressBar->setValue(pct);
    ui->label_progress->setText(QString().number(pct) + "%");
    if (getConfigFile()->configFile()->getCameraVideoStatus()
        && getConfigFile()->configFile()->getCameraStatus()) {
        collectPrintImage(pct, flag);
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_progress = m_progress;
    setPrintSetInfo(info);
    update();
}








// CONTEXT-ONLY (0x00137d74 _ZN5Print17doChamberFanValueEf)
void Print::doChamberFanValue(float value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    m_chamberFan = value;
    ui->label_chamberFan->setText(QString().number((int)(value * 100.0f)) + "%");
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = (int)(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    update();
}





// CTX-copy from print_methods_w4.cpp (0x001380b8)
void Print::doCoolLeftFanValue(float value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    m_coolLeftFan = value;
}






// CTX-copy from print_methods_w4.cpp (0x00138350)
void Print::closePrintPthread(unsigned long threadId)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "threadId: " << threadId;
    if (threadId != 0) {
        pthread_cancel(threadId);
        pthread_join(threadId, 0);
    }
}






// CTX-copy from print_w25.cpp (0x001384cc)
void Print::homePrintPause()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == Print_State_Stop || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    m_printState = Print_State_Pause;
    QString msg = tr("Pause...");
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->setLabelText(msg);
    } else {
        OneLableDialog::instOneLableDialog = new OneLableDialog(msg);
        OneLableDialog::instOneLableDialog->setVisible(true);
    }
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_3);
    QTimer::singleShot(500, this, "1delayPauseStatus()");
}






// CTX-copy from print_w13.cpp (0x001389f8)
void Print::homePrintResume()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == 6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    ui->label_state->setText(tr("- Pre-Heating -"));
}




// CTX-copy from print_w15.cpp (0x00138ca0)
void Print::homePrintResumeFinish(bool ok)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == PRINT_STATE_6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    if (ok) {
        ui->label_state->setText(tr("- Printing -"));
    } else {
        ui->label_state->setText(tr("- Printing -"));
    }
    m_printState = PRINT_STATE_2;
    MainWindow::instMainWindow->setMoveMode(Move_Mode_2);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_5);
    printBuildToMain();
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    update();
}






// CTX-copy from print_methods_w4.cpp (0x00138fb0)
void Print::printCompletedPowerOff()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    m_serial->sendGcodeCmd("SET_PIN PIN=power_off VALUE=0", true, API_TYPE_0, false, false);
}










// CTX-copy from print_w20.cpp (0x00139204)
void Print::showPrintState(Enum_Print_State state)
{
    switch (state) {
    case Print_State_None:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_None";
        break;
    case Print_State_Heating:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Heating";
        break;
    case Print_State_Play:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Play";
        break;
    case Print_State_Pause:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Pause";
        break;
    case Print_State_Paused:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Paused";
        break;
    case Print_State_Resuming:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Resuming";
        break;
    case Print_State_Stop:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Stop";
        break;
    case Print_State_Complete:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "Print_State_Complete";
        break;
    default:
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "default";
        break;
    }
}









// CONTEXT-ONLY (0x00139620 _ZN5Print16on_pause_clickedEv)
void Print::on_pause_clicked()
{
    ffsdk::MutexLocker locker(&m_mutex);
    showPrintState(m_printState);
    if (m_prepared) {
        if (m_printMode == 0) {
            return;
        }
        if (m_printState == Print_State_Pause || m_printState == Print_State_Paused
            || m_printState == Print_State_Stop || m_printState == Print_State_Complete) {
            return;
        }
        if (m_printMode == 2 && m_printState == Print_State_Resuming) {
            return;
        }
        if (!ui->btn_pause->isEnabled()) {
            return;
        }
        m_ac = true;
        ui->btn_pause->setVisible(false);
        ui->btn_resume->setVisible(true);
        m_printState = Print_State_Pause;
        MainWindow::instMainWindow->setMoveMode(Move_Mode_1);
        MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_3);
        if (m_printMode == 1) {
            int nozzleTemp = (int)m_serial->getNozzleRightTargetTemp();
            int bedTemp = (int)m_serial->getBedTargetTemp();
            if (nozzleTemp > 50) {
                m_pauseNozzleTemp = nozzleTemp;
            }
            if (bedTemp > 20) {
                m_pauseBedTemp = bedTemp;
            }
            m_serial->setRightNozzleTemp(0);
            m_serial->setPlatformHeat(0);
            QString msg = tr("Paused");
            if (AutoCloseDialog::instAutoCloseDialog) {
                AutoCloseDialog::instAutoCloseDialog->setLabelText(msg);
            } else {
                AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
            }
            AutoCloseDialog::instAutoCloseDialog->setVisible(true);
            QTimer::singleShot(500, this, "1delayPauseStatus()");
            ui->label_state->setText(tr("- Paused -"));
            MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_2);
            printPauseToMain();
            m_printState = Print_State_Paused;
        } else {
            QString msg = tr("Pause...");
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(msg);
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
                OneLableDialog::instOneLableDialog->setVisible(true);
            }
            m_serial->pauseBuild();
        }
    } else {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}



// CTX-copy from print_w12.cpp (0x0013995c)
void Print::doNoFilament(ExtruderType type)
{
    if (m_printState == 3 || m_printState == 4) {
        return;
    }
    QString msg = "";
    if (type == Extruder_Left) {
        msg = tr("Left extruder");
    } else if (type == Extruder_Right) {
        msg = tr("Right extruder");
    }
    msg = tr("Not detected the filament.");
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
    MainWindow::instMainWindow->setPrintFilamentStatus(true);
    on_pause_clicked();
}



// CTX-copy from print_methods_w4.cpp (0x00139e18)
void Print::doFlashPrintSetSpeed(int speed)
{
    qDebug() << __FUNCTION__ << "speed: " << speed;
    m_speed = speed;
    resetSpeed();
}








// CONTEXT-ONLY (0x00139f3c _ZN5Print12resetZOffsetEv)
void Print::resetZOffset()
{
    qDebug() << "../source/UI/print.cpp" << __func__ << "==================" << m_zOffset;
    if (m_zOffset < -5.0f) {
        m_zOffset = -5.0f;
    } else if (m_zOffset > 5.0f) {
        m_zOffset = 5.0f;
    }
    m_serial->setAsynGcodeAdjustZ(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1");
    qDebug() << __func__ << "send offset : " << m_zOffset << " adjust: " << m_zOffsetBase;
    if (m_zOffset > 0 && m_zOffset < 0.009999) {
        m_zOffset = 0;
    } else if (m_zOffset > -0.00999 && m_zOffset < 0) {
        m_zOffset = 0;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_zOffset = m_zOffset + m_zOffsetBase;
    setPrintSetInfo(info);
    ui->labelZ->setText(QString().number(m_zOffset + m_zOffsetBase, 'f', 3) + "mm");
    m_serial->setzAdjustPrinting(QString().number(m_zOffset + m_zOffsetBase, 'f', 3));
    getConfigFile()->configFile()->setzProbeOffset(m_zOffset + m_zOffsetBase);
    update();
}








// CONTEXT-ONLY (0x0013a510 _ZN5Print15resetChamberFanEv)
void Print::resetChamberFan()
{
    if (m_chamberFan < 0.1) {
        m_chamberFan = 0.0f;
    } else if (m_chamberFan >= 1.0f) {
        m_chamberFan = 1.0f;
    }
    qDebug() << __FUNCTION__ << "chamberFan:" << m_chamberFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = (int)(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setChamberFanControl(m_chamberFan);
    ui->label_chamberFan->setText(QString().number((int)(m_chamberFan * 100.0f)) + "%");
    {
        const QString speed = QString().number(m_chamberFan);
        QString command = QString::fromAscii("SET_FAN_SPEED FAN=chamber_fan SPEED=");
        command.append(speed);
        const QString value = QString().number(m_chamberFan);
        m_serial->setAsynGcodeAdjustChamberFan(command, value);
    }
    if (m_chamberFan > 0.0f) {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isChamberFanOpen = true;
    } else {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isChamberFanOpen = false;
    }
    update();
}








// Exception cleanup blocks still differ in order.
// CTX-UNPROMOTED: FIRMWAREEXE 0x0013aa88
// CTX-UNPROMOTED_SYMBOL: _ZN5Print16resetCoollingFanEv
void Print::resetCoollingFan()
{
    if (m_rightCoolFan < 0.1) {
        m_rightCoolFan = 0.0f;
    } else if (m_rightCoolFan >= 1.0f) {
        m_rightCoolFan = 1.0f;
    }
    qDebug() << __func__ << "rightCoolFan:" << m_rightCoolFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_f28 = static_cast<int>(m_rightCoolFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setCoolRightFanControl(m_rightCoolFan);
    ui->label_rightCoolFan->setText(QString().number(static_cast<int>(m_rightCoolFan * 100.0f)) + "%");
    const QString command = "M106 S" + QString().number(m_rightCoolFan * 255.0f) + " T0";
    m_serial->setAsynGcodeAdjustRightCoolFan(command, QString().number(m_rightCoolFan));
    if (m_rightCoolFan > 0.0f) {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isRightCoolFanOpen = true;
    } else {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isRightCoolFanOpen = false;
    }
    update();
}








// CTX-UNPROMOTED: FIRMWAREEXE 0x0013bbd4
// CTX-UNPROMOTED_SYMBOL: _ZN5Print17updateExcludeListE5QListI14EXCLUDE_OBJECTE
// CTX-ADDRESS: FIRMWAREEXE 0x0013bbd4
// CTX-SYMBOL: _ZN5Print17updateExcludeListE5QListI14EXCLUDE_OBJECTE
void Print::updateExcludeList(QList<EXCLUDE_OBJECT> list)
{
    m_excludeList.clear();
    m_excludeList = list;
    for (int i = 0; i < m_excludeList.size(); i++) {
        const EXCLUDE_OBJECT &entry = m_excludeList.at(i);
        const bool flag04 = entry.flag04;
        const bool flag10 = entry.flag10;
        const std::string name = entry.name;
        qDebug() << QString().fromStdString(name) << flag04 << flag10;
        if (static_cast<unsigned>(flag04) > static_cast<unsigned>(flag10)) {
            EXCLUDE_OBJECT newObj;
            newObj.fields = m_excludeList.at(i).fields;
            newObj.flag04 = flag04;
            newObj.name = name;
            newObj.flag10 = true;
            newObj.path = m_excludeList.at(i).path;
            m_excludeList.removeAt(i);
            m_excludeList.insert(i, newObj);
            QString cmd = "EXCLUDE_OBJECT NAME=" + QString().fromStdString(name);
            QString response = m_serial->sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            qDebug() << "../source/UI/print.cpp" << __func__ << "cmd: " << cmd;
            qDebug() << "../source/UI/print.cpp" << __func__ << "response: " << response;
        }
    }
    saveExcludeObjectsToRecovery();
    ui->btn_d0->setStyleSheet("QToolButton{\nbackground-image: url(:/res/icon/dump/buildDump_c.png);\nborder:none;\n}");
    if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_appClient) {
        MainWindow::instMainWindow->m_appClient->appFastUpdateStatus();
    }
}









void Print::doAppExcludeObjects(std::string objectJsonStr)
{
    qDebug() << "../source/UI/print.cpp" << __func__
             << "objectJsonStr: " << QString::fromStdString(objectJsonStr);
    if (m_printState != Print_State_Play && m_printState != Print_State_Paused) {
        qDebug() << "print state not play or paused, exclude object not allowed";
        return;
    }

    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(objectJsonStr, root, true)) {
        qWarning() << __func__ << "parse JSON fail";
        return;
    }
    if (!root.isMember("objects") || !root["objects"].isArray()) {
        qWarning() << __func__ << "no objects array";
        return;
    }

    Json::Value objects = root["objects"];
    const unsigned int count = objects.size();
    if (count == 0) {
        return;
    }

    std::vector<std::string> names;
    for (unsigned int index = 0; index < count; ++index) {
        names.emplace_back(objects[index].asString());
        qDebug() << __func__ << "exclude object: "
                    << QString::fromStdString(objects[index].asString());
    }

    for (int index = 0; index < m_excludeList.size(); ++index) {
        const EXCLUDE_OBJECT &entry = m_excludeList.at(index);
        const std::string name = entry.name;
        for (const std::string &requested : names) {
            if (name != requested) {
                continue;
            }
            if (!entry.flag10 && !name.empty()
                && name.find_first_of(" \t\r\n") == std::string::npos
                && name.find('\0') == std::string::npos) {
                EXCLUDE_OBJECT excluded;
                excluded.fields = entry.fields;
                excluded.flag04 = true;
                excluded.name = name;
                excluded.flag10 = true;
                excluded.path = entry.path;
                m_excludeList.removeAt(index);
                m_excludeList.insert(index, excluded);
                QString command = QString::fromAscii("EXCLUDE_OBJECT NAME=")
                                      .append(QString::fromStdString(name));
                m_serial->sendGcodeCmd(command, true, API_TYPE_0, false, false);
                qDebug() << "../source/UI/print.cpp" << __func__
                            << "exclude gcode sent: " << command;
            }
            break;
        }
    }

    saveExcludeObjectsToRecovery();
    ui->btn_d0->setStyleSheet("QToolButton{\nbackground-image: url(:/res/icon/dump/buildDump_c.png);\nborder:none;\n}");
    if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_appClient) {
        MainWindow::instMainWindow->m_appClient->appFastUpdateStatus();
    }
}



// CTX-copy from print_methods_w5.cpp (0x0013e9cc)
void Print::endUncompress(int ret)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    emit sig_endUncompress(ret);
}








// CONTEXT-ONLY (0x0013eb80 _ZN5Print18saveLevelPrintDataEv)
void Print::saveLevelPrintData()
{
    QString points[25];
    for (int i = 0; i < 25; i++) {
        float avg = (m_levelData[i][0] + m_levelData[i][1] + m_levelData[i][2]) / 3.0 + 0.25;
        points[i] = QString().number(avg, 'f', 6);
    }

    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }

    QStringList list;
    list.append("#*#\n");
    list.append("#*# [bed_mesh default]\n");
    list.append("#*# version = 1\n");
    list.append("#*# points =\n");
    list.append("#*#       " + points[0] + ", " + points[1] + ", " + points[2] + ", " + points[3] + ", " + points[4] + "\n");
    list.append("#*#       " + points[9] + ", " + points[8] + ", " + points[7] + ", " + points[6] + ", " + points[5] + "\n");
    list.append("#*#       " + points[10] + ", " + points[11] + ", " + points[12] + ", " + points[13] + ", " + points[14] + "\n");
    list.append("#*#       " + points[19] + ", " + points[18] + ", " + points[17] + ", " + points[16] + ", " + points[15] + "\n");
    list.append("#*#       " + points[20] + ", " + points[21] + ", " + points[22] + ", " + points[23] + ", " + points[24] + "\n");
    list.append("#*# x_count = 5\n");
    list.append("#*# y_count = 5\n");
    list.append("#*# mesh_x_pps = 3\n");
    list.append("#*# mesh_y_pps = 3\n");
    list.append("#*# algo = bicubic\n");
    list.append("#*# tension = 0.20000000000000001\n");
    list.append("#*# min_x = -105.0\n");
    list.append("#*# max_x = 105.0\n");
    list.append("#*# min_y = -105.0\n");
    list.append("#*# max_y = 105.0\n");
    list.append("#*#\n");

    file.open(QIODevice::ReadWrite | QIODevice::Truncate);
    for (int i = 0; i < list.size(); i++) {
        file.write(list.at(i).toStdString().c_str());
    }
    sync();
    file.close();
}








// CONTEXT-ONLY (0x00140c88 _ZN5Print15delayStartPrintEv)
void Print::delayStartPrint()
{
    pthread_mutex_lock(&m_startMutex);
    if (m_b64) {
        pthread_mutex_unlock(&m_startMutex);
        return;
    }

    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused.png);border:0px;");
    ui->btn_stop->setEnabled(true);
    ui->btn_pause->setEnabled(true);

    PrintContinueConfig config;
    PowerSavingModeFile().getPowerSavingMode(config);
    qDebug() << "../source/UI/print.cpp" << __func__ << "powerOff: " << config.powerFlag;
    if (config.powerFlag == "ON") {
        m_isRecovery = true;
        ui->labelZ->setText(config.zAdjust + "mm");
        ui->label_speed->setText(QString().number(config.speedOffset) + "%");
        m_b8 = config.speedOffset;
        m_zOffset = config.zAdjust.toFloat(0) + m_zOffsetBase;
        if (config.levelPrint == "ON") {
            m_9c = true;
        }
        if (m_showRemaining) {
            m_buildTime = config.gcodeTime;
        } else {
            m_buildTime = 0;
        }
    } else {
        m_buildTime = 0;
        m_isRecovery = false;
    }

    MainWindow::instMainWindow->setMoveMode((Move_Mode)2);
    MainWindow::instMainWindow->setMainMachineStatus((Machine_Status)5);
    ui->label_state->setText(tr("- Printing -"));
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_1);
    m_b64 = true;
    m_minCounter = 0;
    m_printState = Print_State_Heating;
    ui->widget_d4->setVisible(false);
    ui->widget_144->setVisible(true);

    if (getConfigFile()->configFile()->getCameraVideoStatus() &&
        getConfigFile()->configFile()->getCameraStatus()) {
        makeJpgDir();
        collectPrintImage(0, m_isRecovery);
    }

    if (m_filamentType.contains("ABS", Qt::CaseInsensitive) || m_filamentType.contains("ASA", Qt::CaseInsensitive)) {
        m_serial->openInternalLoopFan();
    } else if (m_filamentType == "None") {
        m_serial->closeLoopFan();
    } else {
        m_serial->openExternalLoopFan();
    }

    QString actualPrintName = getPrintFilePathName();
    qDebug() << __func__ << "actualPrintName: " << actualPrintName;
    QFile file(actualPrintName);
    file.close();
    sync();

    m_serial->sendGcodeCmd(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1",
        true, API_TYPE_0, false, false);
    qDebug() << __func__ << "send offset : " << m_zOffset << " adjust: " << m_zOffsetBase;
    m_serial->setzAdjustPrinting(QString().number(m_zOffset - m_zOffsetBase, 'f', 3));
    m_serial->startPrintPthread(actualPrintName, m_isRecovery, m_9c, m_34);

    pthread_mutex_unlock(&m_startMutex);
}








// CONTEXT-ONLY (0x00141a94 _ZN5Print15homePrintCancelEv)
void Print::homePrintCancel()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    clearLevelPrintData();
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzerPlay::getInstance("pwm6")->start();
        buzzerPlay::getInstance("pwm6")->play(buzzerPlay::TUNE_1);
    }
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    setMainWindowButtonEnable(true, true, true, true, true, true);
    QString msg;
    if (m_a7) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
    } else if (m_a6) {
        msg = tr("Level probe no trigger.\nPlease check the level probe.");
    } else if (m_a8) {
        msg = tr("Calibration data is error!\nMax-Min>1.5mm\nPlease clear platform and extruder.\nThen try again.");
    } else if (m_a9) {
        msg = tr("Print file out of range.");
    } else {
        msg = tr("Printing cancelled.");
    }
    MainWindow::instMainWindow->m_flashClient->doCmdCancel();
    MainWindow::instMainWindow->m_polarClient->sendCancelStatus();
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_3);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_9);
    m_printState = Print_State_Stop;
    m_b64 = false;
    m_prepared = false;
    MainWindow::instMainWindow->setExtruderType(EXTRUDER_1);
    if (CancelDialog::instCancelDialog) {
        CancelDialog::instCancelDialog->setLabelText(Icon_Type_1, msg);
    } else {
        CancelDialog::instCancelDialog = new CancelDialog(Icon_Type_1, msg, tr("Ok"), 0);
    }
    connect(CancelDialog::instCancelDialog, SIGNAL(sig_close()), this, SLOT(cancelDialogClose()));
    CancelDialog::instCancelDialog->setVisible(true);
    close();
    QCoreApplication::processEvents();
}




// CTX-copy from print_methods_w5.cpp (0x00142388)
void Print::on_dataCancel_clicked()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    m_dataCancel = true;
    homePrintCancel();
}




// CTX-copy from print_methods_w5.cpp (0x00142520)
void Print::hideDataWidget()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_autoCalibClose_a6 || m_autoCalibClose_a8 || m_autoCalibClose_a7) {
        on_dataCancel_clicked();
    } else {
        QTimer::singleShot(20, this, SLOT(preHeatingPrint()));
    }
}









// Draft for 0x001426dc (_ZN5Print13doCancelPrintEv)
void Print::doCancelPrint()
{
    m_mutex.lock();
    showPrintState(m_printState);
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    if (!m_prepared) {
        m_ab = true;
        if (m_printState == Print_State_Stop) {
            m_mutex.unlock();
            return;
        }
        m_printState = Print_State_Stop;
        QString msg = tr("Cancel printing...");
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->setLabelText(msg);
        } else {
            OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
        }
        OneLableDialog::instOneLableDialog->setVisible(true);
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "!readyWork";
        m_mutex.unlock();
        return;
    }
    if (m_printMode == 0 || m_printState == Print_State_Stop || m_printState == Print_State_Complete) {
        m_mutex.unlock();
        return;
    }
    m_ab = true;
    m_printState = Print_State_Stop;
    m_serial->setNozzleHeat(0);
    m_serial->setPlatformHeat(0);
    PrintContinueConfig cfg;
    PowerSavingModeFile().getPowerSavingMode(cfg);
    cfg.powerFlag = "OFF";
    cfg.gcodeTime = 0;
    cfg.levelPrint = "OFF";
    cfg.excludeObjects = "";
    PowerSavingModeFile().setPowerSavingMode(cfg);
    if (m_serial) {
        m_serial->clearRecoveryExcludeObjects();
    }
    QString msg = tr("Cancel printing...");
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->setLabelText(msg);
    } else {
        OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
    }
    OneLableDialog::instOneLableDialog->setVisible(true);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_4);
    if (m_printMode == 1) {
        qDebug() << __FUNCTION__ << "PRINT_FILE_NO_SEND";
        m_printMode = 0;
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 Z200 F2000", true, API_TYPE_0, false, false);
        m_mutex.unlock();
        homePrintCancel();
        return;
    }
    qDebug() << __FUNCTION__ << "!PRINT_FILE_NO_SEND " << m_printMode;
    m_printState = Print_State_Stop;
    m_serial->stopBuild();
    m_mutex.unlock();
}










// CONTEXT-ONLY (0x00142f6c _ZN5Print16doAppPrintActionESs)
void Print::doAppPrintAction(std::string action)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "action: " << QString::fromStdString(action);
    showPrintState(m_printState);
    if (m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "has cancel ignore command ";
        return;
    }

    if (action == "cancel") {
        if (m_printState == Print_State_Stop || m_printState == Print_State_Complete) {
            return;
        }
        m_isCancel = true;
        doCancelPrint();
    } else if (action == "continue") {
        if (m_printState == Print_State_Paused) {
            on_resume_clicked();
        }
    } else if (action == "pause") {
        if (m_printState == Print_State_Stop || m_printState == Print_State_Complete ||
            m_printState == Print_State_Pause || m_printState == Print_State_Paused) {
            return;
        }
        on_pause_clicked();
    }
}





// CTX-copy from print_w28.cpp (0x00143234)
void Print::on_stop_clicked()
{
    m_mutex.lock();
    showPrintState(m_printState);
    if (m_printState == Print_State_Stop || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "has cancel";
        m_mutex.unlock();
        return;
    }
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    if (!m_prepared) {
        QString msg = tr("Are you sure cancel the print ?");
        if (SelectDialog::instSelectDialog) {
            SelectDialog::instSelectDialog->setLabelText(QString(msg));
        } else {
            SelectDialog::instSelectDialog = new SelectDialog(
                Icon_Type_1, QString(msg), QObject::tr("Yes"), QObject::tr("No"), 0);
        }
        m_mutex.unlock();
        int ret = SelectDialog::instSelectDialog->exec();
        QCoreApplication::processEvents();
        if (ret == QDialog::Accepted) {
            m_printState = Print_State_Stop;
            m_ab = true;
            m_isCancel = true;
            QString cancelMsg = tr("Cancel printing...");
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(cancelMsg);
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(cancelMsg, 0);
            }
            OneLableDialog::instOneLableDialog->setVisible(true);
            m_mutex.unlock();
        }
        m_mutex.unlock();
    } else {
        m_mutex.unlock();
        QString msg = tr("Are you sure cancel the print ?");
        if (SelectDialog::instSelectDialog) {
            SelectDialog::instSelectDialog->setLabelText(QString(msg));
        } else {
            SelectDialog::instSelectDialog = new SelectDialog(
                Icon_Type_1, QString(msg), QObject::tr("Yes"), QObject::tr("No"), 0);
        }
        int ret = SelectDialog::instSelectDialog->exec();
        QCoreApplication::processEvents();
        if (ret == QDialog::Accepted) {
            m_isCancel = true;
            doCancelPrint();
        }
    }
}









// CONTEXT-ONLY (0x00143738 _ZN5Print18homePrintCompletedEv)
void Print::homePrintCompleted()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    clearLevelPrintData();
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzerPlay::getInstance("pwm6")->start();
        buzzerPlay::getInstance("pwm6")->play(buzzerPlay::TUNE_1);
    }
    if (getConfigFile()->configFile()->getPowerStatus()) {
        int delayMin = getConfigFile()->configFile()->getPowerDelayTime();
        if (m_powerOffTimer && m_powerOffTimer->timerId() < 0) {
            m_powerOffTimer->setInterval(delayMin * 60000);
            m_powerOffTimer->start();
        }
    }
    MainWindow::instMainWindow->setMoveMode(Move_Mode_1);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_13);
    m_printState = Print_State_Complete;
    MainWindow::instMainWindow->setExtruderType(EXTRUDER_1);
    MainWindow::instMainWindow->setPrintProgressValue(1.0f);
    MainWindow::instMainWindow->m_flashClient->completePrint();
    MainWindow::instMainWindow->m_polarClient->sendCompleteStatus();
    if (getConfigFile()->configFile()->getCameraVideoStatus() &&
        getConfigFile()->configFile()->getCameraStatus()) {
        collectPrintImage(100, false);
    }
    MainWindow::instMainWindow->setPrinterStatusManager(PrinterStatusManager_6);
    MainWindow::instMainWindow->createPrintVideo(m_printFilePath);
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    qDebug() << "../source/UI/print.cpp" << __func__ << " show CompletePrintDialog";
    QString msg = tr("Printing completed.") + "\n" + tr("Time used: ") +
                  QString::number(m_buildTime / 3600) + "h" +
                  QString::number((m_buildTime % 3600) / 60) + "min";
    if (CompletePrintDialog::instCompletePrintDialog) {
        CompletePrintDialog::instCompletePrintDialog->setLabelText(Icon_Type_2, msg);
    } else {
        CompletePrintDialog::instCompletePrintDialog = new CompletePrintDialog(Icon_Type_2, msg, tr("Ok"), 0);
    }
    connect(CompletePrintDialog::instCompletePrintDialog, SIGNAL(sig_next()), this, SLOT(completeDialogNext()));
    connect(CompletePrintDialog::instCompletePrintDialog, SIGNAL(sig_close()), this, SLOT(completeDialogClose()));
    CompletePrintDialog::instCompletePrintDialog->setVisible(true);
    close();
    QCoreApplication::processEvents();
}








// CONTEXT-ONLY (0x00146fe8 _ZN5Print10initWidgetEv)
void Print::initWidget()
{
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    QString temp;
    if (suffix == "3mf") {
        startPthreadUncompress();
    } else {
        temp = m_printFilePath;
        getPrintFileDetailMsg(temp);
    }
}








// CTX-ADDRESS: FIRMWAREEXE 0x0014731c
// CTX-SYMBOL: _ZN5Print13continuePrintEv
void Print::continuePrint()
{
    initFanControl();
    if (m_powerOffTimer) {
        m_powerOffTimer->stop();
    }
    showPrintProgress(0.0f, false);
    qCritical() << "../source/UI/print.cpp" << __func__ << "clear jobID from continuePrint";
    MainWindow::instMainWindow->mainClearAppJobId();
    m_isRecovery = false;
    m_zOffsetBase = 0.0f;
    m_9b = false;
    m_b64 = false;
    m_prepared = false;
    m_showRemaining = false;
    m_isCancel = false;
    m_ab = false;
    m_ac = false;
    m_minCounter = 0;
    m_totalTime = 0;
    m_buildTime = 0;
    m_ec = 0;
    m_pauseNozzleTemp = 0;
    m_pauseBedTemp = 0;
    m_f4 = 0;
    m_isLocal = true;
    m_66 = true;
    m_zOffset = getConfigFile()->configFile()->getzProbeOffset();
    ui->widget_00->setVisible(false);
    ui->widget_a4->setVisible(true);
    ui->widget_14->setVisible(false);
    ui->widget_18->setVisible(false);
    ui->label_10->setText("");
    ui->widget_140->setVisible(false);
    ui->widget_140->move(0, 0);
    m_printState = Print_State_None;
    m_118 = 0;
    m_printMode = 0;
    MainWindow::instMainWindow->setMoveMode((Move_Mode)4);
    MainWindow::instMainWindow->setMainMachineStatus((Machine_Status)5);
    ui->widget_144->setVisible(true);
    ui->widget_d4->setVisible(false);
    ui->btn_stop->setEnabled(false);
    ui->btn_pause->setEnabled(false);
    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop_d.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused_d.png);border:0px;");
    ui->btn_stop->setEnabled(false);
    ui->btn_pause->setEnabled(false);
    ui->widget_118->setEnabled(true);
    ui->widget_134->setEnabled(true);
    MainWindow::instMainWindow->setPrintFileName(m_printFilePath);
    MainWindow::instMainWindow->setPrintTimeUsed(0);
    MainWindow::instMainWindow->setPrintBuildTime(0);
    MainWindow::instMainWindow->setPrintProgressValue(0.0f);
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    m_serial->setRightNozzleTemp(0);
    m_serial->setPlatformHeat(0);
    m_serial->sendGcodeCmd("G90", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M82", true, API_TYPE_0, false, false);
    PrintSetInfo info;
    info.m_s0 = "";
    info.m_f1c = 0;
    info.m_progress = 0.0f;
    info.m_f2c = 0.0f;
    info.m_zOffset = m_zOffset;
    info.m_f10 = 0;
    info.m_layer = 0;
    info.m_f14 = 0;
    info.m_chamberFan = 0;
    info.m_f28 = 0;
    info.m_f18 = 100;
    setPrintSetInfo(info);
    ui->labelZ->setText(QString().number(m_zOffset, 'f', 3) + "mm");
    QString temp;
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        temp = m_file58;
    } else {
        temp = m_printFilePath;
    }
    getPrintFileDetailMsg(temp);
}









// CONTEXT-ONLY (0x0012f108 _ZN5Print17doPrintStateClearESs)
void Print::doPrintStateClear(std::string state)
{
    if (state.compare("setClearPlatform") == 0) {
        if (CancelDialog::instCancelDialog) {
            CancelDialog::instCancelDialog->setStateClear();
        }
        if (CompletePrintDialog::instCompletePrintDialog) {
            CompletePrintDialog::instCompletePrintDialog->setStateClear();
        }
    }
}








// CONTEXT-ONLY (0x0012f140 _ZN5Print12checkTvocFanEv)
void Print::checkTvocFan()
{
    int tvoc = static_cast<int>(MainWindow::instMainWindow->getTvocValue());
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isTvocFanOpen) {
        if (tvoc < 30) {
            if (m_bB4) {
                m_tvocMovie->stop();
                m_tvocMovie->setFileName(":/res/icon/home/tvoc_green.gif");
                if (m_tvocMovie->state() == QMovie::NotRunning) {
                    ui->tvocLabel->setMovie(m_tvocMovie);
                    m_tvocMovie->start();
                    ui->tvocLabel->setVisible(true);
                    m_bB4 = false;
                    m_bB5 = true;
                }
            }
        } else {
            if (m_bB5) {
                m_tvocMovie->stop();
                m_tvocMovie->setFileName(":/res/icon/home/tvoc_orange.gif");
                if (m_tvocMovie->state() == QMovie::NotRunning) {
                    ui->tvocLabel->setMovie(m_tvocMovie);
                    m_tvocMovie->start();
                    ui->tvocLabel->setVisible(true);
                    m_bB5 = false;
                    m_bB4 = true;
                }
            }
        }
    } else {
        m_bB5 = true;
        m_bB4 = true;
        m_tvocMovie->stop();
        if (tvoc < 30) {
            ui->tvocLabel->setStyleSheet(
                "background-image: url(:/res/icon/home/tvoc_green.png);"
                "background-color: #343434;border:none;"
                "border-bottom-left-radius:15px;border-bottom-right-radius:15px;"
                "border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->tvocLabel->setStyleSheet(
                "background-image: url(:/res/icon/home/tvoc_orange.png);"
                "background-color: #343434;border:none;"
                "border-bottom-left-radius:15px;border-bottom-right-radius:15px;"
                "border-top-left-radius:0px;border-top-right-radius:0px;");
        }
    }
}








// CONTEXT-ONLY (0x0012f5b8 _ZN5Print19checkLevelEachPrintEv)
void Print::checkLevelEachPrint()
{
    QTimer::singleShot(10, this, "1getTemperature()");
    QTimer::singleShot(50, this, "1initWidget()");
}








// CONTEXT-ONLY (0x0012fdac _ZN5Print19preparationFinishedEv)
void Print::preparationFinished()
{
    sig_preparationFinished();
}








// CONTEXT-ONLY (0x00130150 _ZN5Print20on_dataReply_clickedEv)
void Print::on_dataReply_clicked()
{
    m_dataReply = true;
    QTimer::singleShot(10, this, "1preHeatingPrint()");
}








// CONTEXT-ONLY (0x001305b0 _ZN5Print13getLayerValueEv)
QString Print::getLayerValue()
{
    return ui->labelLayerTotal->text();
}








// CONTEXT-ONLY (0x001307fc _ZN5Print18homePrintRealSpeedEi)
void Print::homePrintRealSpeed(int speed)
{
    PrintSetInfo info;
    getPrintSetInfo(info);
    if (m_printMode == Print_State_Play) {
        QLabel *lbl = ui->labelRealSpeed;
        lbl->setText(QString().number(speed / 60) + "mm/s");
        info.m_f14 = speed / 60;
    } else {
        info.m_f14 = 0;
        ui->labelRealSpeed->setText("0mm/s");
    }
    setPrintSetInfo(info);
    update();
}








// CONTEXT-ONLY (0x00130a44 _ZN5Print16delayPauseStatusEv)
void Print::delayPauseStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdPause();
    MainWindow::instMainWindow->m_polarClient->sendPauseStatus();
}








// CONTEXT-ONLY (0x00130a68 _ZN5Print23homePrintStartSendGcodeEv)
void Print::homePrintStartSendGcode()
{
    m_printMode = 2;
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    if (m_exclude.size() > 1) {
        ui->exclude->setVisible(true);
    } else {
        ui->exclude->setVisible(false);
    }
    update();
}








// CONTEXT-ONLY (0x00130b58 _ZN5Print17cancelDialogCloseEv)
void Print::cancelDialogClose()
{
    close();
}








// CONTEXT-ONLY (0x00130c64 _ZN5Print17delayResumeStatusEv)
void Print::delayResumeStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdResume();
    MainWindow::instMainWindow->m_polarClient->sendResumeStatus();
}








// CONTEXT-ONLY (0x00131a08 _ZN5Print19removeCommentPrefixERKSs)
std::string Print::removeCommentPrefix(const std::string &line)
{
    std::string res = line;
    if (res.substr(0, 4) == "#*# ") {
        res = res.substr(4);
    } else if (res.substr(0, 3) == "#*#") {
        res = res.substr(3);
    }
    return trim(res);
}


class Ui_Print {
public:
    QWidget *widgetCalData; // +0x0
    QWidget *dataWidget; // +0x4
    QLabel *min; // +0x8
    QLabel *max; // +0xc
    QLabel *dataInfo; // +0x10
    QToolButton *dataCancel; // +0x14
    QToolButton *dataReply; // +0x18
    QWidget *widget; // +0x1c
    QLabel *point4; // +0x20
    QLabel *point5; // +0x24
    QLabel *point1; // +0x28
    QLabel *point3; // +0x2c
    QLabel *point2; // +0x30
    QLabel *point9; // +0x34
    QLabel *point6; // +0x38
    QLabel *point10; // +0x3c
    QLabel *point8; // +0x40
    QLabel *point7; // +0x44
    QLabel *point11; // +0x48
    QLabel *point12; // +0x4c
    QLabel *point13; // +0x50
    QLabel *point14; // +0x54
    QLabel *point15; // +0x58
    QLabel *point18; // +0x5c
    QLabel *point17; // +0x60
    QLabel *point19; // +0x64
    QLabel *point16; // +0x68
    QLabel *point20; // +0x6c
    QLabel *point23; // +0x70
    QLabel *point25; // +0x74
    QLabel *point24; // +0x78
    QLabel *point21; // +0x7c
    QLabel *point22; // +0x80
    QLabel *labelValueShow; // +0x84
    QLabel *labelRealStep; // +0x88
    QLabel *labelStepTotal; // +0x8c
    QLabel *labelValue; // +0x90
    QLabel *autoWarn; // +0x94
    QLabel *before; // +0x98
    QLabel *end; // +0x9c
    QLabel *set; // +0xa0
    QWidget *widgetAllPrint; // +0xa4
    QWidget *widgetPrint; // +0xa8
    QLabel *fileName; // +0xac
    QToolButton *pause; // +0xb0
    QToolButton *stop; // +0xb4
    QLabel *thumbnail; // +0xb8
    QToolButton *resume; // +0xbc
    QProgressBar *progressBar; // +0xc0
    QLabel *status; // +0xc4
    QLabel *showProgress; // +0xc8
    QLabel *buildTimelabel; // +0xcc
    QToolButton *exclude; // +0xd0
    QFrame *framePrePrint; // +0xd4
    QLabel *prePrint; // +0xd8
    QToolButton *step1; // +0xdc
    QToolButton *step2; // +0xe0
    QToolButton *step3; // +0xe4
    QToolButton *step4; // +0xe8
    QLabel *line; // +0xec
    QLabel *step1_tip; // +0xf0
    QLabel *step2_tip; // +0xf4
    QLabel *step3_tip; // +0xf8
    QLabel *step4_tip; // +0xfc
    QLabel *line2; // +0x100
    QLabel *line3; // +0x104
    QWidget *widgetADMPRO; // +0x108
    QToolButton *platform; // +0x10c
    QToolButton *extruderL; // +0x110
    QToolButton *led; // +0x114
    QToolButton *info; // +0x118
    QLabel *fan; // +0x11c
    QLabel *extruderT; // +0x120
    QLabel *bedT; // +0x124
    QWidget *widgetADM; // +0x128
    QToolButton *platformAdm; // +0x12c
    QToolButton *extruderAdm; // +0x130
    QToolButton *infoAdm; // +0x134
    QLabel *bedTAdm; // +0x138
    QLabel *extruderTAdm; // +0x13c
    QWidget *widgetTwo; // +0x140
    QFrame *framePrint; // +0x144
    QToolButton *detail; // +0x148
    QWidget *onePage; // +0x14c
    QLabel *labelSpeed; // +0x150
    QLabel *labelFill; // +0x154
    QToolButton *speedInc; // +0x158
    QLabel *showZ; // +0x15c
    QLabel *showFilamentType; // +0x160
    QLabel *labelLayerTotal; // +0x164
    QLabel *showLayerTotal; // +0x168
    QToolButton *speedDec; // +0x16c
    QToolButton *zDec; // +0x170
    QLabel *showFill; // +0x174
    QLabel *labelZ; // +0x178
    QToolButton *zInc; // +0x17c
    QLabel *labelRealSpeed; // +0x180
    QLabel *showSpeed; // +0x184
    QLabel *labelFilamentType; // +0x188
    QLabel *showRealSpeed; // +0x18c
    QToolButton *coolRightFanInc; // +0x190
    QToolButton *coolRightFanDec; // +0x194
    QLabel *coolRightFan; // +0x198
    QLabel *labelCoolRightFan; // +0x19c
    QLabel *chamberFan; // +0x1a0
    QToolButton *chamberDec; // +0x1a4
    QToolButton *chamberInc; // +0x1a8
    QLabel *labelChamberFan; // +0x1ac
    QToolButton *back; // +0x1b0
    QLabel *label; // +0x1b4

    void setupUi(QDialog *Print);
    void retranslateUi(QDialog *Print);
};

// COPY-ADDRESS: FIRMWAREEXE 0x00147a68
// COPY-SYMBOL: _ZN8Ui_Print13retranslateUiEP7QDialog
void Ui_Print::retranslateUi(QDialog *Print) {
    Print->setWindowTitle(QApplication::translate("Print", "Dialog", 0, QApplication::UnicodeUTF8));
    min->setText(QApplication::translate("Print", "Min:", 0, QApplication::UnicodeUTF8));
    max->setText(QApplication::translate("Print", "Max:", 0, QApplication::UnicodeUTF8));
    dataInfo->setText(QApplication::translate("Print", "Calibration completed.\nStart printing in 5 seconds.", 0, QApplication::UnicodeUTF8));
    dataCancel->setText(QApplication::translate("Print", "Cancel", 0, QApplication::UnicodeUTF8));
    dataReply->setText(QApplication::translate("Print", "Continue (5)", 0, QApplication::UnicodeUTF8));
    point4->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point5->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point1->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point3->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point2->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point9->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point6->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point10->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point8->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point7->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point11->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point12->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point13->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point14->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point15->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point18->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point17->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point19->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point16->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point20->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point23->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point25->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point24->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point21->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    point22->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    labelValueShow->setText(QApplication::translate("Print", "0.00", 0, QApplication::UnicodeUTF8));
    labelRealStep->setText(QApplication::translate("Print", "0", 0, QApplication::UnicodeUTF8));
    labelStepTotal->setText(QApplication::translate("Print", "/ 25", 0, QApplication::UnicodeUTF8));
    labelValue->setText(QApplication::translate("Print", "Value(mm):", 0, QApplication::UnicodeUTF8));
    autoWarn->setText(QApplication::translate("Print", "The offset >1.0 may affect printing.", 0, QApplication::UnicodeUTF8));
    before->setText(QApplication::translate("Print", "Min:", 0, QApplication::UnicodeUTF8));
    end->setText(QApplication::translate("Print", "Max:", 0, QApplication::UnicodeUTF8));
    set->setText(QApplication::translate("Print", "Z:", 0, QApplication::UnicodeUTF8));
    fileName->setText(QApplication::translate("Print", "FileName", 0, QApplication::UnicodeUTF8));
    pause->setText(QString());
    stop->setText(QString());
    thumbnail->setText(QString());
    resume->setText(QString());
    progressBar->setFormat(QApplication::translate("Print", "%p%", 0, QApplication::UnicodeUTF8));
    status->setText(QApplication::translate("Print", "- Printing -", 0, QApplication::UnicodeUTF8));
    showProgress->setText(QApplication::translate("Print", "0%", 0, QApplication::UnicodeUTF8));
    buildTimelabel->setText(QApplication::translate("Print", "0h 0min", 0, QApplication::UnicodeUTF8));
    exclude->setText(QString());
    prePrint->setText(QApplication::translate("Print", "Preparing to Print", 0, QApplication::UnicodeUTF8));
    step1->setText(QString());
    step2->setText(QString());
    step3->setText(QString());
    step4->setText(QString());
    line->setText(QApplication::translate("Print", "TextLabel", 0, QApplication::UnicodeUTF8));
    step1_tip->setText(QApplication::translate("Print", "Homing", 0, QApplication::UnicodeUTF8));
    step2_tip->setText(QApplication::translate("Print", "Calibration", 0, QApplication::UnicodeUTF8));
    step3_tip->setText(QApplication::translate("Print", "Set z-Axis offset", 0, QApplication::UnicodeUTF8));
    step4_tip->setText(QApplication::translate("Print", "PreHeating", 0, QApplication::UnicodeUTF8));
    line2->setText(QApplication::translate("Print", "TextLabel", 0, QApplication::UnicodeUTF8));
    line3->setText(QApplication::translate("Print", "TextLabel", 0, QApplication::UnicodeUTF8));
    platform->setText(QString());
    extruderL->setText(QString());
    led->setText(QString());
    info->setText(QString());
    fan->setText(QString());
    extruderT->setText(QApplication::translate("Print", "0", 0, QApplication::UnicodeUTF8));
    bedT->setText(QApplication::translate("Print", "0", 0, QApplication::UnicodeUTF8));
    platformAdm->setText(QString());
    extruderAdm->setText(QString());
    infoAdm->setText(QString());
    bedTAdm->setText(QApplication::translate("Print", "0", 0, QApplication::UnicodeUTF8));
    extruderTAdm->setText(QApplication::translate("Print", "0", 0, QApplication::UnicodeUTF8));
    detail->setText(QString());
    labelSpeed->setText(QApplication::translate("Print", "100%", 0, QApplication::UnicodeUTF8));
    labelFill->setText(QApplication::translate("Print", "0%", 0, QApplication::UnicodeUTF8));
    speedInc->setText(QString());
    showZ->setText(QString());
    showFilamentType->setText(QString());
    labelLayerTotal->setText(QApplication::translate("Print", "0/0", 0, QApplication::UnicodeUTF8));
    showLayerTotal->setText(QString());
    speedDec->setText(QString());
    zDec->setText(QString());
    showFill->setText(QString());
    labelZ->setText(QApplication::translate("Print", "0.000mm", 0, QApplication::UnicodeUTF8));
    zInc->setText(QString());
    labelRealSpeed->setText(QApplication::translate("Print", "0mm/s", 0, QApplication::UnicodeUTF8));
    showSpeed->setText(QString());
    labelFilamentType->setText(QApplication::translate("Print", "PLA", 0, QApplication::UnicodeUTF8));
    showRealSpeed->setText(QString());
    coolRightFanInc->setText(QString());
    coolRightFanDec->setText(QString());
    coolRightFan->setText(QString());
    labelCoolRightFan->setText(QApplication::translate("Print", "0%", 0, QApplication::UnicodeUTF8));
    chamberFan->setText(QString());
    chamberDec->setText(QString());
    chamberInc->setText(QString());
    labelChamberFan->setText(QApplication::translate("Print", "0%", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("Print", "Details", 0, QApplication::UnicodeUTF8));
    label->setText(QString());
}

// COPY-ADDRESS: FIRMWAREEXE 0x00148ec0
// COPY-SYMBOL: _ZN8Ui_Print7setupUiEP7QDialog
void Ui_Print::setupUi(QDialog *Print) {
    if (Print->objectName().isEmpty())
        Print->setObjectName(QString::fromUtf8("Print"));
    Print->resize(720, 850);
    Print->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    widgetCalData = new QWidget(Print);
    widgetCalData->setObjectName(QString::fromUtf8("widgetCalData"));
    widgetCalData->setGeometry(QRect(12, 10, 720, 401));
    widgetCalData->setStyleSheet(QString::fromUtf8("background-color:#121212"));
    dataWidget = new QWidget(widgetCalData);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(7, 0, 701, 381));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px;\nborder-radius:15px;"));
    min = new QLabel(dataWidget);
    min->setObjectName(QString::fromUtf8("min"));
    min->setGeometry(QRect(19, 190, 291, 31));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Active, QPalette::Button, brush);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush);
    palette.setBrush(QPalette::Active, QPalette::Window, brush);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush);
    min->setPalette(palette);
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    min->setFont(font);
    min->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    min->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    max = new QLabel(dataWidget);
    max->setObjectName(QString::fromUtf8("max"));
    max->setGeometry(QRect(19, 220, 291, 41));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush);
    max->setPalette(palette1);
    max->setFont(font);
    max->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    max->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    dataInfo = new QLabel(dataWidget);
    dataInfo->setObjectName(QString::fromUtf8("dataInfo"));
    dataInfo->setGeometry(QRect(19, 120, 281, 71));
    QPalette palette2;
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush);
    dataInfo->setPalette(palette2);
    dataInfo->setFont(font);
    dataInfo->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    dataInfo->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    dataCancel = new QToolButton(dataWidget);
    dataCancel->setObjectName(QString::fromUtf8("dataCancel"));
    dataCancel->setGeometry(QRect(217, 320, 170, 48));
    dataCancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:15px;\nborder:0px;\n}\nQToolButton:pressed{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#DD2A4A;\nborder-radius:15px;\nborder:0px;\n}\nQToolButton:released{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#ED516D;\nborder-radius:15px;\nborder:0px;\n}"));
    dataCancel->setToolButtonStyle(Qt::ToolButtonIconOnly);
    dataReply = new QToolButton(dataWidget);
    dataReply->setObjectName(QString::fromUtf8("dataReply"));
    dataReply->setGeometry(QRect(17, 320, 170, 48));
    dataReply->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:15px;\nborder:0px;\n}"));
    dataReply->setToolButtonStyle(Qt::ToolButtonIconOnly);
    widget = new QWidget(dataWidget);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(320, 10, 371, 221));
    widget->setStyleSheet(QString::fromUtf8("background-color: #1E1E1E;\nborder-radius:15px;"));
    point4 = new QLabel(widget);
    point4->setObjectName(QString::fromUtf8("point4"));
    point4->setGeometry(QRect(235, 170, 70, 30));
    QPalette palette3;
    QBrush brush1(QColor(237, 81, 109, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette3.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    QBrush brush2(QColor(0, 0, 0, 0));
    brush2.setStyle(Qt::SolidPattern);
    palette3.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette3.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette3.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette3.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette3.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette3.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette3.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette3.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette3.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette3.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette3.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette3.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point4->setPalette(palette3);
    point4->setFont(font);
    point4->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point4->setAlignment(Qt::AlignCenter);
    point5 = new QLabel(widget);
    point5->setObjectName(QString::fromUtf8("point5"));
    point5->setGeometry(QRect(310, 170, 70, 30));
    QPalette palette4;
    palette4.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette4.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette4.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette4.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette4.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette4.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette4.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette4.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette4.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette4.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette4.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette4.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette4.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette4.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette4.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette4.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette4.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point5->setPalette(palette4);
    point5->setFont(font);
    point5->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point5->setAlignment(Qt::AlignCenter);
    point1 = new QLabel(widget);
    point1->setObjectName(QString::fromUtf8("point1"));
    point1->setGeometry(QRect(10, 170, 70, 30));
    QPalette palette5;
    palette5.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette5.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette5.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette5.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette5.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette5.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette5.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette5.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette5.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette5.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette5.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette5.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette5.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette5.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette5.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette5.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette5.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point1->setPalette(palette5);
    point1->setFont(font);
    point1->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point1->setAlignment(Qt::AlignCenter);
    point3 = new QLabel(widget);
    point3->setObjectName(QString::fromUtf8("point3"));
    point3->setGeometry(QRect(160, 170, 70, 30));
    QPalette palette6;
    palette6.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette6.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette6.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette6.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette6.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette6.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette6.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette6.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette6.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette6.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette6.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette6.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette6.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette6.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette6.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette6.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette6.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette6.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point3->setPalette(palette6);
    point3->setFont(font);
    point3->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point3->setAlignment(Qt::AlignCenter);
    point2 = new QLabel(widget);
    point2->setObjectName(QString::fromUtf8("point2"));
    point2->setGeometry(QRect(85, 170, 70, 30));
    QPalette palette7;
    palette7.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette7.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette7.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette7.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette7.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette7.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette7.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette7.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette7.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette7.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette7.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette7.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette7.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette7.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette7.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette7.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette7.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette7.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point2->setPalette(palette7);
    point2->setFont(font);
    point2->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point2->setAlignment(Qt::AlignCenter);
    point9 = new QLabel(widget);
    point9->setObjectName(QString::fromUtf8("point9"));
    point9->setGeometry(QRect(85, 130, 70, 30));
    QPalette palette8;
    palette8.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette8.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette8.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette8.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette8.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette8.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette8.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette8.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette8.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette8.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette8.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette8.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette8.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette8.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette8.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette8.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette8.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette8.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point9->setPalette(palette8);
    point9->setFont(font);
    point9->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point9->setAlignment(Qt::AlignCenter);
    point6 = new QLabel(widget);
    point6->setObjectName(QString::fromUtf8("point6"));
    point6->setGeometry(QRect(310, 130, 70, 30));
    QPalette palette9;
    palette9.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette9.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette9.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette9.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette9.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette9.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette9.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette9.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette9.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette9.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette9.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette9.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette9.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette9.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette9.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette9.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette9.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette9.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point6->setPalette(palette9);
    point6->setFont(font);
    point6->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point6->setAlignment(Qt::AlignCenter);
    point10 = new QLabel(widget);
    point10->setObjectName(QString::fromUtf8("point10"));
    point10->setGeometry(QRect(10, 130, 70, 30));
    QPalette palette10;
    palette10.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette10.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette10.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette10.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette10.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette10.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette10.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette10.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette10.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette10.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette10.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette10.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette10.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette10.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette10.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette10.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette10.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette10.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point10->setPalette(palette10);
    point10->setFont(font);
    point10->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point10->setAlignment(Qt::AlignCenter);
    point8 = new QLabel(widget);
    point8->setObjectName(QString::fromUtf8("point8"));
    point8->setGeometry(QRect(160, 130, 70, 30));
    QPalette palette11;
    palette11.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette11.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette11.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette11.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette11.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette11.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette11.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette11.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette11.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette11.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette11.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette11.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette11.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette11.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette11.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette11.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette11.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette11.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point8->setPalette(palette11);
    point8->setFont(font);
    point8->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point8->setAlignment(Qt::AlignCenter);
    point7 = new QLabel(widget);
    point7->setObjectName(QString::fromUtf8("point7"));
    point7->setGeometry(QRect(235, 130, 70, 30));
    QPalette palette12;
    palette12.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette12.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette12.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette12.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette12.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette12.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette12.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette12.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette12.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette12.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette12.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette12.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette12.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette12.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette12.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette12.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette12.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette12.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point7->setPalette(palette12);
    point7->setFont(font);
    point7->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point7->setAlignment(Qt::AlignCenter);
    point11 = new QLabel(widget);
    point11->setObjectName(QString::fromUtf8("point11"));
    point11->setGeometry(QRect(9, 90, 70, 30));
    QPalette palette13;
    palette13.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette13.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette13.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette13.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette13.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette13.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette13.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette13.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette13.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette13.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette13.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette13.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette13.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette13.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette13.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette13.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette13.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette13.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point11->setPalette(palette13);
    point11->setFont(font);
    point11->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nborder:0px;\nborder-radius:0px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point11->setAlignment(Qt::AlignCenter);
    point12 = new QLabel(widget);
    point12->setObjectName(QString::fromUtf8("point12"));
    point12->setGeometry(QRect(84, 90, 70, 30));
    QPalette palette14;
    palette14.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette14.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette14.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette14.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette14.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette14.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette14.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette14.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette14.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette14.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette14.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette14.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette14.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette14.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette14.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette14.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette14.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette14.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point12->setPalette(palette14);
    point12->setFont(font);
    point12->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point12->setAlignment(Qt::AlignCenter);
    point13 = new QLabel(widget);
    point13->setObjectName(QString::fromUtf8("point13"));
    point13->setGeometry(QRect(159, 90, 70, 30));
    QPalette palette15;
    palette15.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette15.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette15.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette15.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette15.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette15.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette15.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette15.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette15.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette15.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette15.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette15.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette15.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette15.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette15.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette15.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette15.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette15.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point13->setPalette(palette15);
    point13->setFont(font);
    point13->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point13->setAlignment(Qt::AlignCenter);
    point14 = new QLabel(widget);
    point14->setObjectName(QString::fromUtf8("point14"));
    point14->setGeometry(QRect(234, 90, 70, 30));
    QPalette palette16;
    palette16.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette16.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette16.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette16.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette16.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette16.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette16.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette16.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette16.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette16.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette16.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette16.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette16.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette16.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette16.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette16.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette16.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette16.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point14->setPalette(palette16);
    point14->setFont(font);
    point14->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point14->setAlignment(Qt::AlignCenter);
    point15 = new QLabel(widget);
    point15->setObjectName(QString::fromUtf8("point15"));
    point15->setGeometry(QRect(309, 90, 70, 30));
    QPalette palette17;
    palette17.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette17.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette17.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette17.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette17.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette17.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette17.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette17.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette17.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette17.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette17.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette17.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette17.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette17.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette17.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette17.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette17.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette17.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point15->setPalette(palette17);
    point15->setFont(font);
    point15->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point15->setAlignment(Qt::AlignCenter);
    point18 = new QLabel(widget);
    point18->setObjectName(QString::fromUtf8("point18"));
    point18->setGeometry(QRect(159, 50, 70, 30));
    QPalette palette18;
    palette18.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette18.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette18.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette18.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette18.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette18.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette18.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette18.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette18.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette18.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette18.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette18.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette18.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette18.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette18.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette18.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette18.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette18.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point18->setPalette(palette18);
    point18->setFont(font);
    point18->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point18->setAlignment(Qt::AlignCenter);
    point17 = new QLabel(widget);
    point17->setObjectName(QString::fromUtf8("point17"));
    point17->setGeometry(QRect(234, 50, 70, 30));
    QPalette palette19;
    palette19.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette19.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette19.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette19.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette19.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette19.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette19.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette19.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette19.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette19.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette19.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette19.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette19.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette19.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette19.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette19.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette19.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette19.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point17->setPalette(palette19);
    point17->setFont(font);
    point17->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point17->setAlignment(Qt::AlignCenter);
    point19 = new QLabel(widget);
    point19->setObjectName(QString::fromUtf8("point19"));
    point19->setGeometry(QRect(84, 50, 70, 30));
    QPalette palette20;
    palette20.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette20.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette20.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette20.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette20.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette20.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette20.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette20.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette20.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette20.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette20.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette20.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette20.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette20.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette20.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette20.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette20.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette20.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point19->setPalette(palette20);
    point19->setFont(font);
    point19->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point19->setAlignment(Qt::AlignCenter);
    point16 = new QLabel(widget);
    point16->setObjectName(QString::fromUtf8("point16"));
    point16->setGeometry(QRect(309, 50, 70, 30));
    QPalette palette21;
    palette21.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette21.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette21.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette21.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette21.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette21.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette21.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette21.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette21.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette21.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette21.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette21.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette21.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette21.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette21.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette21.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette21.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette21.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point16->setPalette(palette21);
    point16->setFont(font);
    point16->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point16->setAlignment(Qt::AlignCenter);
    point20 = new QLabel(widget);
    point20->setObjectName(QString::fromUtf8("point20"));
    point20->setGeometry(QRect(9, 50, 70, 30));
    QPalette palette22;
    palette22.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette22.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette22.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette22.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette22.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette22.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette22.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette22.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette22.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette22.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette22.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette22.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette22.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette22.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette22.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette22.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette22.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette22.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point20->setPalette(palette22);
    point20->setFont(font);
    point20->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point20->setAlignment(Qt::AlignCenter);
    point23 = new QLabel(widget);
    point23->setObjectName(QString::fromUtf8("point23"));
    point23->setGeometry(QRect(157, 10, 70, 30));
    QPalette palette23;
    palette23.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette23.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette23.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette23.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette23.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette23.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette23.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette23.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette23.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette23.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette23.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette23.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette23.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette23.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette23.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette23.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette23.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette23.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point23->setPalette(palette23);
    point23->setFont(font);
    point23->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point23->setAlignment(Qt::AlignCenter);
    point25 = new QLabel(widget);
    point25->setObjectName(QString::fromUtf8("point25"));
    point25->setGeometry(QRect(307, 10, 70, 30));
    QPalette palette24;
    palette24.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette24.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette24.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette24.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette24.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette24.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette24.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette24.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette24.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette24.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette24.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette24.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette24.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette24.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette24.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette24.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette24.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette24.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point25->setPalette(palette24);
    point25->setFont(font);
    point25->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point25->setAlignment(Qt::AlignCenter);
    point24 = new QLabel(widget);
    point24->setObjectName(QString::fromUtf8("point24"));
    point24->setGeometry(QRect(232, 10, 70, 30));
    QPalette palette25;
    palette25.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette25.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette25.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette25.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette25.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette25.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette25.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette25.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette25.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette25.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette25.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette25.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette25.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette25.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette25.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette25.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette25.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette25.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point24->setPalette(palette25);
    point24->setFont(font);
    point24->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point24->setAlignment(Qt::AlignCenter);
    point21 = new QLabel(widget);
    point21->setObjectName(QString::fromUtf8("point21"));
    point21->setGeometry(QRect(7, 10, 70, 30));
    QPalette palette26;
    palette26.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette26.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette26.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette26.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette26.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette26.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette26.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette26.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette26.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette26.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette26.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette26.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette26.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette26.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette26.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette26.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette26.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette26.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point21->setPalette(palette26);
    point21->setFont(font);
    point21->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point21->setAlignment(Qt::AlignCenter);
    point22 = new QLabel(widget);
    point22->setObjectName(QString::fromUtf8("point22"));
    point22->setGeometry(QRect(82, 10, 70, 30));
    QPalette palette27;
    palette27.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette27.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette27.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette27.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette27.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette27.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette27.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette27.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette27.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette27.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette27.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette27.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette27.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette27.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette27.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette27.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette27.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette27.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point22->setPalette(palette27);
    point22->setFont(font);
    point22->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\nbackground-color: #1E1E1E;\nbackground:transparent;\nborder-style: flat;"));
    point22->setAlignment(Qt::AlignCenter);
    labelValueShow = new QLabel(dataWidget);
    labelValueShow->setObjectName(QString::fromUtf8("labelValueShow"));
    labelValueShow->setGeometry(QRect(180, 61, 121, 51));
    QPalette palette28;
    palette28.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette28.setBrush(QPalette::Active, QPalette::Button, brush);
    palette28.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette28.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette28.setBrush(QPalette::Active, QPalette::Base, brush);
    palette28.setBrush(QPalette::Active, QPalette::Window, brush);
    palette28.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette28.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette28.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette28.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette28.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette28.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette28.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette28.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette28.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette28.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette28.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette28.setBrush(QPalette::Disabled, QPalette::Window, brush);
    labelValueShow->setPalette(palette28);
    QFont font1;
    font1.setWeight(75);
    font1.setItalic(false);
    font1.setWeight(75);
    labelValueShow->setFont(font1);
    labelValueShow->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 24px;\nfont-weight:bold;"));
    labelValueShow->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    labelRealStep = new QLabel(dataWidget);
    labelRealStep->setObjectName(QString::fromUtf8("labelRealStep"));
    labelRealStep->setGeometry(QRect(4, 10, 51, 51));
    QPalette palette29;
    QBrush brush3(QColor(57, 147, 250, 255));
    brush3.setStyle(Qt::SolidPattern);
    palette29.setBrush(QPalette::Active, QPalette::WindowText, brush3);
    palette29.setBrush(QPalette::Active, QPalette::Button, brush);
    palette29.setBrush(QPalette::Active, QPalette::Text, brush3);
    palette29.setBrush(QPalette::Active, QPalette::ButtonText, brush3);
    palette29.setBrush(QPalette::Active, QPalette::Base, brush);
    palette29.setBrush(QPalette::Active, QPalette::Window, brush);
    palette29.setBrush(QPalette::Inactive, QPalette::WindowText, brush3);
    palette29.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette29.setBrush(QPalette::Inactive, QPalette::Text, brush3);
    palette29.setBrush(QPalette::Inactive, QPalette::ButtonText, brush3);
    palette29.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette29.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette29.setBrush(QPalette::Disabled, QPalette::WindowText, brush3);
    palette29.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette29.setBrush(QPalette::Disabled, QPalette::Text, brush3);
    palette29.setBrush(QPalette::Disabled, QPalette::ButtonText, brush3);
    palette29.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette29.setBrush(QPalette::Disabled, QPalette::Window, brush);
    labelRealStep->setPalette(palette29);
    labelRealStep->setFont(font1);
    labelRealStep->setStyleSheet(QString::fromUtf8("color: #3993FA;\nfont: 30px;\nfont-weight:bold;"));
    labelRealStep->setAlignment(Qt::AlignCenter);
    labelStepTotal = new QLabel(dataWidget);
    labelStepTotal->setObjectName(QString::fromUtf8("labelStepTotal"));
    labelStepTotal->setGeometry(QRect(74, 10, 81, 51));
    QPalette palette30;
    palette30.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette30.setBrush(QPalette::Active, QPalette::Button, brush);
    palette30.setBrush(QPalette::Active, QPalette::Text, brush);
    palette30.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette30.setBrush(QPalette::Active, QPalette::Base, brush);
    palette30.setBrush(QPalette::Active, QPalette::Window, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::Window, brush);
    labelStepTotal->setPalette(palette30);
    labelStepTotal->setFont(font1);
    labelStepTotal->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 35px;\nfont-weight:bold;"));
    labelStepTotal->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    labelValue = new QLabel(dataWidget);
    labelValue->setObjectName(QString::fromUtf8("labelValue"));
    labelValue->setGeometry(QRect(20, 61, 151, 51));
    QPalette palette31;
    palette31.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette31.setBrush(QPalette::Active, QPalette::Button, brush);
    palette31.setBrush(QPalette::Active, QPalette::Text, brush);
    palette31.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette31.setBrush(QPalette::Active, QPalette::Base, brush);
    palette31.setBrush(QPalette::Active, QPalette::Window, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::Window, brush);
    labelValue->setPalette(palette31);
    labelValue->setFont(font);
    labelValue->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    labelValue->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    autoWarn = new QLabel(dataWidget);
    autoWarn->setObjectName(QString::fromUtf8("autoWarn"));
    autoWarn->setGeometry(QRect(20, 256, 681, 51));
    QPalette palette32;
    palette32.setBrush(QPalette::Active, QPalette::WindowText, brush1);
    palette32.setBrush(QPalette::Active, QPalette::Button, brush);
    palette32.setBrush(QPalette::Active, QPalette::Text, brush1);
    palette32.setBrush(QPalette::Active, QPalette::ButtonText, brush1);
    palette32.setBrush(QPalette::Active, QPalette::Base, brush);
    palette32.setBrush(QPalette::Active, QPalette::Window, brush);
    palette32.setBrush(QPalette::Inactive, QPalette::WindowText, brush1);
    palette32.setBrush(QPalette::Inactive, QPalette::Button, brush);
    palette32.setBrush(QPalette::Inactive, QPalette::Text, brush1);
    palette32.setBrush(QPalette::Inactive, QPalette::ButtonText, brush1);
    palette32.setBrush(QPalette::Inactive, QPalette::Base, brush);
    palette32.setBrush(QPalette::Inactive, QPalette::Window, brush);
    palette32.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
    palette32.setBrush(QPalette::Disabled, QPalette::Button, brush);
    palette32.setBrush(QPalette::Disabled, QPalette::Text, brush1);
    palette32.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
    palette32.setBrush(QPalette::Disabled, QPalette::Base, brush);
    palette32.setBrush(QPalette::Disabled, QPalette::Window, brush);
    autoWarn->setPalette(palette32);
    autoWarn->setFont(font1);
    autoWarn->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 22px;\nfont-weight:bold;"));
    autoWarn->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    before = new QLabel(widgetCalData);
    before->setObjectName(QString::fromUtf8("before"));
    before->setGeometry(QRect(0, 450, 330, 51));
    QPalette palette33;
    palette33.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush4(QColor(18, 18, 18, 255));
    brush4.setStyle(Qt::SolidPattern);
    palette33.setBrush(QPalette::Active, QPalette::Button, brush4);
    palette33.setBrush(QPalette::Active, QPalette::Text, brush);
    palette33.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette33.setBrush(QPalette::Active, QPalette::Base, brush4);
    palette33.setBrush(QPalette::Active, QPalette::Window, brush4);
    palette33.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette33.setBrush(QPalette::Inactive, QPalette::Button, brush4);
    palette33.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette33.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette33.setBrush(QPalette::Inactive, QPalette::Base, brush4);
    palette33.setBrush(QPalette::Inactive, QPalette::Window, brush4);
    palette33.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette33.setBrush(QPalette::Disabled, QPalette::Button, brush4);
    palette33.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette33.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette33.setBrush(QPalette::Disabled, QPalette::Base, brush4);
    palette33.setBrush(QPalette::Disabled, QPalette::Window, brush4);
    before->setPalette(palette33);
    before->setFont(font);
    before->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    before->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    end = new QLabel(widgetCalData);
    end->setObjectName(QString::fromUtf8("end"));
    end->setGeometry(QRect(300, 450, 330, 51));
    QPalette palette34;
    palette34.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette34.setBrush(QPalette::Active, QPalette::Button, brush4);
    palette34.setBrush(QPalette::Active, QPalette::Text, brush);
    palette34.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette34.setBrush(QPalette::Active, QPalette::Base, brush4);
    palette34.setBrush(QPalette::Active, QPalette::Window, brush4);
    palette34.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette34.setBrush(QPalette::Inactive, QPalette::Button, brush4);
    palette34.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette34.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette34.setBrush(QPalette::Inactive, QPalette::Base, brush4);
    palette34.setBrush(QPalette::Inactive, QPalette::Window, brush4);
    palette34.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette34.setBrush(QPalette::Disabled, QPalette::Button, brush4);
    palette34.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette34.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette34.setBrush(QPalette::Disabled, QPalette::Base, brush4);
    palette34.setBrush(QPalette::Disabled, QPalette::Window, brush4);
    end->setPalette(palette34);
    end->setFont(font);
    end->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    end->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    set = new QLabel(widgetCalData);
    set->setObjectName(QString::fromUtf8("set"));
    set->setGeometry(QRect(560, 450, 330, 61));
    QPalette palette35;
    palette35.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette35.setBrush(QPalette::Active, QPalette::Button, brush4);
    palette35.setBrush(QPalette::Active, QPalette::Text, brush);
    palette35.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette35.setBrush(QPalette::Active, QPalette::Base, brush4);
    palette35.setBrush(QPalette::Active, QPalette::Window, brush4);
    palette35.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette35.setBrush(QPalette::Inactive, QPalette::Button, brush4);
    palette35.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette35.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette35.setBrush(QPalette::Inactive, QPalette::Base, brush4);
    palette35.setBrush(QPalette::Inactive, QPalette::Window, brush4);
    palette35.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette35.setBrush(QPalette::Disabled, QPalette::Button, brush4);
    palette35.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette35.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette35.setBrush(QPalette::Disabled, QPalette::Base, brush4);
    palette35.setBrush(QPalette::Disabled, QPalette::Window, brush4);
    set->setPalette(palette35);
    set->setFont(font);
    set->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    set->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    dataWidget->raise();
    set->raise();
    before->raise();
    end->raise();
    widgetAllPrint = new QWidget(Print);
    widgetAllPrint->setObjectName(QString::fromUtf8("widgetAllPrint"));
    widgetAllPrint->setGeometry(QRect(0, 0, 720, 411));
    widgetAllPrint->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    widgetPrint = new QWidget(widgetAllPrint);
    widgetPrint->setObjectName(QString::fromUtf8("widgetPrint"));
    widgetPrint->setGeometry(QRect(7, 10, 581, 401));
    widgetPrint->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder-radius:10px;"));
    fileName = new QLabel(widgetPrint);
    fileName->setObjectName(QString::fromUtf8("fileName"));
    fileName->setGeometry(QRect(18, 6, 540, 41));
    fileName->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#FFFFFF;"));
    fileName->setAlignment(Qt::AlignCenter);
    pause = new QToolButton(widgetPrint);
    pause->setObjectName(QString::fromUtf8("pause"));
    pause->setGeometry(QRect(452, 170, 80, 80));
    pause->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/paused.png);\nborder:0px;"));
    stop = new QToolButton(widgetPrint);
    stop->setObjectName(QString::fromUtf8("stop"));
    stop->setGeometry(QRect(42, 170, 80, 80));
    stop->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/stop.png);\nborder:0px;"));
    thumbnail = new QLabel(widgetPrint);
    thumbnail->setObjectName(QString::fromUtf8("thumbnail"));
    thumbnail->setGeometry(QRect(142, 100, 291, 181));
    thumbnail->setStyleSheet(QString::fromUtf8("background-repeat: no-repeat;\nbackground-position: center;"));
    resume = new QToolButton(widgetPrint);
    resume->setObjectName(QString::fromUtf8("resume"));
    resume->setGeometry(QRect(444, 170, 80, 80));
    resume->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/resume.png);\nborder:0px;"));
    progressBar = new QProgressBar(widgetPrint);
    progressBar->setObjectName(QString::fromUtf8("progressBar"));
    progressBar->setGeometry(QRect(25, 370, 525, 5));
    progressBar->setFont(font);
    progressBar->setStyleSheet(QString::fromUtf8("QProgressBar{\nfont: 20px;\ncolor: rgb(255, 255, 255);\nbackground-color: #37373D;\nborder:0px solid rgb(0,0,0);\nborder-radius:2px;\n} \nQProgressBar::chunk{\nbackground-color: #17E6B3;\nborder-radius:2px\n}"));
    progressBar->setValue(2);
    progressBar->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    progressBar->setTextVisible(false);
    status = new QLabel(widgetPrint);
    status->setObjectName(QString::fromUtf8("status"));
    status->setGeometry(QRect(19, 48, 540, 41));
    status->setStyleSheet(QString::fromUtf8("font:20px;\ncolor:#17E6B3;"));
    status->setAlignment(Qt::AlignCenter);
    showProgress = new QLabel(widgetPrint);
    showProgress->setObjectName(QString::fromUtf8("showProgress"));
    showProgress->setGeometry(QRect(27, 321, 61, 40));
    showProgress->setFont(font);
    showProgress->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;"));
    showProgress->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    buildTimelabel = new QLabel(widgetPrint);
    buildTimelabel->setObjectName(QString::fromUtf8("buildTimelabel"));
    buildTimelabel->setGeometry(QRect(190, 320, 361, 40));
    buildTimelabel->setFont(font);
    buildTimelabel->setStyleSheet(QString::fromUtf8("color: #17E6B3;\nfont: 22px;\n"));
    buildTimelabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    exclude = new QToolButton(widgetPrint);
    exclude->setObjectName(QString::fromUtf8("exclude"));
    exclude->setGeometry(QRect(250, 290, 80, 28));
    exclude->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dump/buildDump.png);\nborder:none;\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dump/buildDump_c.png);\nborder:none;\n}\nQToolButton:released{\nbackground-image: url(:/res/icon/dump/buildDump.png);\nborder:none;\n}"));
    exclude->setIconSize(QSize(72, 72));
    fileName->raise();
    thumbnail->raise();
    resume->raise();
    stop->raise();
    progressBar->raise();
    pause->raise();
    status->raise();
    showProgress->raise();
    buildTimelabel->raise();
    exclude->raise();
    framePrePrint = new QFrame(widgetAllPrint);
    framePrePrint->setObjectName(QString::fromUtf8("framePrePrint"));
    framePrePrint->setGeometry(QRect(800, 10, 271, 400));
    framePrePrint->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;"));
    framePrePrint->setFrameShape(QFrame::StyledPanel);
    framePrePrint->setFrameShadow(QFrame::Raised);
    prePrint = new QLabel(framePrePrint);
    prePrint->setObjectName(QString::fromUtf8("prePrint"));
    prePrint->setGeometry(QRect(12, 30, 301, 51));
    prePrint->setFont(font);
    prePrint->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;"));
    step1 = new QToolButton(framePrePrint);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(29, 120, 28, 28));
    step1->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step1.png);\n}"));
    step2 = new QToolButton(framePrePrint);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(29, 190, 28, 28));
    step2->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step2.png);\ncolor:rgba(255,255,255,95);\n}"));
    step3 = new QToolButton(framePrePrint);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(29, 260, 28, 28));
    step3->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step3.png);\n}"));
    step4 = new QToolButton(framePrePrint);
    step4->setObjectName(QString::fromUtf8("step4"));
    step4->setGeometry(QRect(29, 330, 28, 28));
    step4->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step4.png);\n}"));
    line = new QLabel(framePrePrint);
    line->setObjectName(QString::fromUtf8("line"));
    line->setGeometry(QRect(43, 142, 1, 50));
    line->setStyleSheet(QString::fromUtf8("background-color:#008245;"));
    step1_tip = new QLabel(framePrePrint);
    step1_tip->setObjectName(QString::fromUtf8("step1_tip"));
    step1_tip->setGeometry(QRect(70, 115, 261, 40));
    step1_tip->setFont(font);
    step1_tip->setStyleSheet(QString::fromUtf8("font:18px;\nborder:0px;\ncolor:#FFFFFF;"));
    step2_tip = new QLabel(framePrePrint);
    step2_tip->setObjectName(QString::fromUtf8("step2_tip"));
    step2_tip->setGeometry(QRect(70, 184, 261, 40));
    step2_tip->setFont(font);
    step2_tip->setStyleSheet(QString::fromUtf8("font:18px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step3_tip = new QLabel(framePrePrint);
    step3_tip->setObjectName(QString::fromUtf8("step3_tip"));
    step3_tip->setGeometry(QRect(70, 254, 261, 40));
    step3_tip->setFont(font);
    step3_tip->setStyleSheet(QString::fromUtf8("font:18px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step4_tip = new QLabel(framePrePrint);
    step4_tip->setObjectName(QString::fromUtf8("step4_tip"));
    step4_tip->setGeometry(QRect(70, 324, 261, 40));
    step4_tip->setFont(font1);
    step4_tip->setStyleSheet(QString::fromUtf8("font:18px;\nborder:0px;\ncolor:rgba(255,255,255,95);\nfont-weight:bold;"));
    line2 = new QLabel(framePrePrint);
    line2->setObjectName(QString::fromUtf8("line2"));
    line2->setGeometry(QRect(43, 213, 1, 50));
    line2->setStyleSheet(QString::fromUtf8("background-color:#008245;"));
    line3 = new QLabel(framePrePrint);
    line3->setObjectName(QString::fromUtf8("line3"));
    line3->setGeometry(QRect(43, 283, 1, 50));
    line3->setStyleSheet(QString::fromUtf8("background-color:#008245;"));
    prePrint->raise();
    line->raise();
    step1->raise();
    step1_tip->raise();
    step2_tip->raise();
    step3_tip->raise();
    step4_tip->raise();
    line2->raise();
    step2->raise();
    line3->raise();
    step3->raise();
    step4->raise();
    widgetADMPRO = new QWidget(widgetAllPrint);
    widgetADMPRO->setObjectName(QString::fromUtf8("widgetADMPRO"));
    widgetADMPRO->setGeometry(QRect(595, 8, 120, 411));
    widgetADMPRO->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    platform = new QToolButton(widgetADMPRO);
    platform->setObjectName(QString::fromUtf8("platform"));
    platform->setGeometry(QRect(0, 101, 120, 96));
    platform->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/bedPro.png);\ncolor:#FFFFFF;\nfont:20px;\nborder-radius:10px;\npadding-top:35px;"));
    extruderL = new QToolButton(widgetADMPRO);
    extruderL->setObjectName(QString::fromUtf8("extruderL"));
    extruderL->setGeometry(QRect(0, 0, 120, 96));
    extruderL->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/extruderPro.png);\ncolor:#FFFFFF;\nfont:20px;\nborder-radius:10px;\npadding-top:35px;"));
    led = new QToolButton(widgetADMPRO);
    led->setObjectName(QString::fromUtf8("led"));
    led->setGeometry(QRect(0, 269, 120, 66));
    led->setStyleSheet(QString::fromUtf8("border:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-image: url(:/res/icon/home/led.png);"));
    info = new QToolButton(widgetADMPRO);
    info->setObjectName(QString::fromUtf8("info"));
    info->setGeometry(QRect(0, 202, 120, 66));
    info->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/build/more.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\n}\nQToolButton:pressed {\nbackground-image: url(:/res/icon/build/more_c.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:0px;\n}"));
    fan = new QLabel(widgetADMPRO);
    fan->setObjectName(QString::fromUtf8("fan"));
    fan->setGeometry(QRect(0, 336, 120, 66));
    fan->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/tvoc_green.png);\nbackground-color: #343434;\nborder:none;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;"));
    extruderT = new QLabel(widgetADMPRO);
    extruderT->setObjectName(QString::fromUtf8("extruderT"));
    extruderT->setGeometry(QRect(50, 8, 60, 25));
    extruderT->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    extruderT->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    bedT = new QLabel(widgetADMPRO);
    bedT->setObjectName(QString::fromUtf8("bedT"));
    bedT->setGeometry(QRect(50, 114, 60, 25));
    bedT->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    bedT->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    widgetADM = new QWidget(widgetAllPrint);
    widgetADM->setObjectName(QString::fromUtf8("widgetADM"));
    widgetADM->setGeometry(QRect(595, 8, 120, 411));
    widgetADM->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    platformAdm = new QToolButton(widgetADM);
    platformAdm->setObjectName(QString::fromUtf8("platformAdm"));
    platformAdm->setGeometry(QRect(0, 136, 120, 130));
    platformAdm->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/bedADM.png);\ncolor:#FFFFFF;\nfont:22px;\nborder-radius:10px;\npadding-top:35px;"));
    extruderAdm = new QToolButton(widgetADM);
    extruderAdm->setObjectName(QString::fromUtf8("extruderAdm"));
    extruderAdm->setGeometry(QRect(0, 0, 120, 130));
    extruderAdm->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/extruderADM.png);\ncolor:#FFFFFF;\nfont:22px;\nborder-radius:10px;\npadding-top:35px;"));
    infoAdm = new QToolButton(widgetADM);
    infoAdm->setObjectName(QString::fromUtf8("infoAdm"));
    infoAdm->setGeometry(QRect(0, 270, 120, 130));
    infoAdm->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/build/morePro.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\n}\nQToolButton:pressed\n{\nbackground-image: url(:/res/icon/build/morePro_c.png);\nborder:none;\nbackground-color: #343434;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nborder-top-left-radius:10px;\nborder-top-right-radius:10px;\nborder-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\n}"));
    bedTAdm = new QLabel(widgetADM);
    bedTAdm->setObjectName(QString::fromUtf8("bedTAdm"));
    bedTAdm->setGeometry(QRect(50, 150, 60, 25));
    bedTAdm->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    bedTAdm->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    extruderTAdm = new QLabel(widgetADM);
    extruderTAdm->setObjectName(QString::fromUtf8("extruderTAdm"));
    extruderTAdm->setGeometry(QRect(50, 10, 60, 25));
    extruderTAdm->setStyleSheet(QString::fromUtf8("color:#BBBBBB;background-color:303030;font:16px;"));
    extruderTAdm->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
    widgetTwo = new QWidget(Print);
    widgetTwo->setObjectName(QString::fromUtf8("widgetTwo"));
    widgetTwo->setGeometry(QRect(1, 430, 720, 415));
    widgetTwo->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    framePrint = new QFrame(widgetTwo);
    framePrint->setObjectName(QString::fromUtf8("framePrint"));
    framePrint->setGeometry(QRect(10, 10, 711, 401));
    framePrint->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;"));
    framePrint->setFrameShape(QFrame::StyledPanel);
    framePrint->setFrameShadow(QFrame::Raised);
    detail = new QToolButton(framePrint);
    detail->setObjectName(QString::fromUtf8("detail"));
    detail->setGeometry(QRect(610, 2, 81, 51));
    detail->setStyleSheet(QString::fromUtf8("border:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/home/detail.png"), QSize(), QIcon::Normal, QIcon::Off);
    detail->setIcon(icon);
    detail->setIconSize(QSize(80, 80));
    onePage = new QWidget(framePrint);
    onePage->setObjectName(QString::fromUtf8("onePage"));
    onePage->setGeometry(QRect(10, 70, 651, 301));
    onePage->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    labelSpeed = new QLabel(onePage);
    labelSpeed->setObjectName(QString::fromUtf8("labelSpeed"));
    labelSpeed->setGeometry(QRect(90, 129, 181, 50));
    labelSpeed->setFont(font);
    labelSpeed->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    labelSpeed->setAlignment(Qt::AlignCenter);
    labelFill = new QLabel(onePage);
    labelFill->setObjectName(QString::fromUtf8("labelFill"));
    labelFill->setGeometry(QRect(420, 60, 180, 50));
    labelFill->setFont(font);
    labelFill->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    speedInc = new QToolButton(onePage);
    speedInc->setObjectName(QString::fromUtf8("speedInc"));
    speedInc->setGeometry(QRect(228, 127, 60, 61));
    speedInc->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    showZ = new QLabel(onePage);
    showZ->setObjectName(QString::fromUtf8("showZ"));
    showZ->setGeometry(QRect(0, 200, 60, 50));
    showZ->setFont(font);
    showZ->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/detail_z.png);\nborder:0px;"));
    showFilamentType = new QLabel(onePage);
    showFilamentType->setObjectName(QString::fromUtf8("showFilamentType"));
    showFilamentType->setGeometry(QRect(0, 2, 60, 50));
    showFilamentType->setFont(font);
    showFilamentType->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/detail_filament.png);\nborder:0px;"));
    labelLayerTotal = new QLabel(onePage);
    labelLayerTotal->setObjectName(QString::fromUtf8("labelLayerTotal"));
    labelLayerTotal->setGeometry(QRect(420, -5, 180, 50));
    labelLayerTotal->setFont(font);
    labelLayerTotal->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    showLayerTotal = new QLabel(onePage);
    showLayerTotal->setObjectName(QString::fromUtf8("showLayerTotal"));
    showLayerTotal->setGeometry(QRect(334, -5, 60, 50));
    showLayerTotal->setFont(font);
    showLayerTotal->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/detail_layer.png);\nborder:0px;"));
    speedDec = new QToolButton(onePage);
    speedDec->setObjectName(QString::fromUtf8("speedDec"));
    speedDec->setGeometry(QRect(72, 125, 60, 61));
    speedDec->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    zDec = new QToolButton(onePage);
    zDec->setObjectName(QString::fromUtf8("zDec"));
    zDec->setGeometry(QRect(72, 200, 60, 61));
    zDec->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/calibration/zup.png);\n}"));
    showFill = new QLabel(onePage);
    showFill->setObjectName(QString::fromUtf8("showFill"));
    showFill->setGeometry(QRect(334, 54, 60, 50));
    showFill->setFont(font);
    showFill->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/detail_fill.png);\nborder:0px;"));
    labelZ = new QLabel(onePage);
    labelZ->setObjectName(QString::fromUtf8("labelZ"));
    labelZ->setGeometry(QRect(90, 200, 181, 50));
    labelZ->setFont(font);
    labelZ->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    labelZ->setAlignment(Qt::AlignCenter);
    zInc = new QToolButton(onePage);
    zInc->setObjectName(QString::fromUtf8("zInc"));
    zInc->setGeometry(QRect(228, 200, 60, 61));
    zInc->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/calibration/zdown.png);\n}"));
    labelRealSpeed = new QLabel(onePage);
    labelRealSpeed->setObjectName(QString::fromUtf8("labelRealSpeed"));
    labelRealSpeed->setGeometry(QRect(90, 60, 221, 50));
    labelRealSpeed->setFont(font);
    labelRealSpeed->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    showSpeed = new QLabel(onePage);
    showSpeed->setObjectName(QString::fromUtf8("showSpeed"));
    showSpeed->setGeometry(QRect(0, 125, 60, 50));
    showSpeed->setFont(font);
    showSpeed->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/detail_speed.png);\nborder:0px;"));
    labelFilamentType = new QLabel(onePage);
    labelFilamentType->setObjectName(QString::fromUtf8("labelFilamentType"));
    labelFilamentType->setGeometry(QRect(90, 7, 241, 50));
    labelFilamentType->setFont(font);
    labelFilamentType->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    showRealSpeed = new QLabel(onePage);
    showRealSpeed->setObjectName(QString::fromUtf8("showRealSpeed"));
    showRealSpeed->setGeometry(QRect(2, 59, 60, 50));
    showRealSpeed->setFont(font);
    showRealSpeed->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/home/detail_speed2.png);\nborder:0px;"));
    coolRightFanInc = new QToolButton(onePage);
    coolRightFanInc->setObjectName(QString::fromUtf8("coolRightFanInc"));
    coolRightFanInc->setGeometry(QRect(550, 130, 60, 60));
    coolRightFanInc->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    coolRightFanDec = new QToolButton(onePage);
    coolRightFanDec->setObjectName(QString::fromUtf8("coolRightFanDec"));
    coolRightFanDec->setGeometry(QRect(404, 130, 60, 60));
    coolRightFanDec->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    coolRightFan = new QLabel(onePage);
    coolRightFan->setObjectName(QString::fromUtf8("coolRightFan"));
    coolRightFan->setGeometry(QRect(330, 130, 80, 60));
    coolRightFan->setFont(font);
    coolRightFan->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/build/fanR.png);\nborder:0px;"));
    labelCoolRightFan = new QLabel(onePage);
    labelCoolRightFan->setObjectName(QString::fromUtf8("labelCoolRightFan"));
    labelCoolRightFan->setGeometry(QRect(420, 130, 170, 60));
    labelCoolRightFan->setFont(font);
    labelCoolRightFan->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;\nborder:0px;"));
    labelCoolRightFan->setAlignment(Qt::AlignCenter);
    chamberFan = new QLabel(onePage);
    chamberFan->setObjectName(QString::fromUtf8("chamberFan"));
    chamberFan->setGeometry(QRect(330, 200, 80, 60));
    chamberFan->setFont(font);
    chamberFan->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/build/chamberFan.png);\nborder:0px;"));
    chamberDec = new QToolButton(onePage);
    chamberDec->setObjectName(QString::fromUtf8("chamberDec"));
    chamberDec->setGeometry(QRect(404, 200, 60, 60));
    chamberDec->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    chamberInc = new QToolButton(onePage);
    chamberInc->setObjectName(QString::fromUtf8("chamberInc"));
    chamberInc->setGeometry(QRect(550, 200, 60, 60));
    chamberInc->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    labelChamberFan = new QLabel(onePage);
    labelChamberFan->setObjectName(QString::fromUtf8("labelChamberFan"));
    labelChamberFan->setGeometry(QRect(420, 200, 170, 60));
    labelChamberFan->setFont(font);
    labelChamberFan->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 22px;\nborder:0px;"));
    labelChamberFan->setAlignment(Qt::AlignCenter);
    labelChamberFan->raise();
    labelCoolRightFan->raise();
    labelSpeed->raise();
    labelFill->raise();
    speedInc->raise();
    showZ->raise();
    showFilamentType->raise();
    labelLayerTotal->raise();
    showLayerTotal->raise();
    speedDec->raise();
    showFill->raise();
    labelZ->raise();
    zInc->raise();
    labelRealSpeed->raise();
    showSpeed->raise();
    labelFilamentType->raise();
    showRealSpeed->raise();
    zDec->raise();
    coolRightFanInc->raise();
    coolRightFanDec->raise();
    coolRightFan->raise();
    chamberFan->raise();
    chamberDec->raise();
    chamberInc->raise();
    back = new QToolButton(framePrint);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(0, 0, 291, 61));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nbackground-color:#3E3E3E;\nborder-radius:0px;\nmargin-left:-20px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon1);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    label = new QLabel(framePrint);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(2, 60, 693, 1));
    label->setStyleSheet(QString::fromUtf8("border:1px solid rgb(85, 87, 83);"));
    onePage->raise();
    back->raise();
    detail->raise();
    label->raise();
    retranslateUi(Print);
    QMetaObject::connectSlotsByName(Print);
}

