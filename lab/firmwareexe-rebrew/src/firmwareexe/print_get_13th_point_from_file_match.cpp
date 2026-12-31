// Batch 36 real-VA-ordered Print uic-TU draft (zero __asm__, zero ADDRESS/SYMBOL tags)
// Batch 34 uic-TU draft for Print (Ui_Print setupUi + retranslateUi + 35 Print methods)
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QImage>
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

#include <cctype>
#include <cmath>
#include <cstdio>
static const QString ICON_PATH = ":/res/icon/";
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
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
#include <QtCore/QRegExp>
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
    Value &operator[](int index);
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
        uint32_t token_[3];
        std::string message_;
        uint32_t extra_;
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
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
private:
    uint32_t pad[6];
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
    API_TYPE_0 = 0, DefaultApi = 0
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
    Machine_Status_6 = 6, Printing = 5,
    Machine_Status_13 = 13
};

enum Move_Mode {
    Move_Mode_0 = 0,
    Move_Mode_1 = 1,
    Move_Mode_2 = 2,
    Move_Mode_5 = 5, MOVE_MODE_5 = 5, PrintMove = 4
};

struct FanInfo {
    bool pad00;
    bool isRightCoolFanOpen;
    bool isChamberFanOpen;
    bool isFanOpen;
    union { bool isLedOpen; bool light; };
    bool isTvocFanOpen;
};

class FanRunInfo {
public:
    uint32_t pad00[9];
    FanRunInfo();
    ~FanRunInfo();
    static FanRunInfo *getInstance();
    FanInfo &getFanInfo();
};

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    union { int m_f18; int u5; }; // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    union { int m_f28; int u9; }; // +0x28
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
    float getLevelPrintPointZ();
    bool getCheckZFrist();
    bool getAutoCalibratonEveryPrint();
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
    void setFilamentCumulative(float v);
    void updateFileModifyTime(const std::string &path);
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

class FlashClient : public QObject {
public:
    void doCmdPause();
    void doCmdResume();
    void doCmdCancel();
    void completePrint();
    void idlePrint();
    void startPrint(QString path);
};

class PolarClient : public QObject {
public:
    void sendPauseStatus();
    void sendResumeStatus();
    void sendCancelStatus();
    void sendCompleteStatus();
    void sendIdleStatus();
    void sendPrintingStatus(QString path);
};

class AppClient : public QObject {
public:
    void appFastUpdateStatus();
    void clearPrintThum();
    void setJobID(std::string id);
    void setRecoveryThum(QString thum);
    void setLocalPrintId(QString previewPath, QString fileName);
};

struct EXCLUDE_OBJECT;
class DrawWidget : public QWidget {
public:
    static DrawWidget *instDrawWidget;
    DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent = 0);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    bool getHomeCompleted();
    uint32_t pad14[(0x144 - sizeof(QMainWindow)) / 4];
    AppClient *m_appClient;         // +0x144
    QObject *m_orcaServer;             // +0x148
    uint32_t pad14c[(0x2d0 - 0x14c) / 4];
    QObject *m_serverListener;         // +0x2d0
    uint32_t pad2d4[(0x2d8 - 0x2d4) / 4];
    PolarClient *m_polarClient;     // +0x2d8
    uint32_t pad2dc[(0x2e0 - 0x2dc) / 4];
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
    float getNozzleRightRealTemp();
    float getBedTargetTemp();
    void setOpenLed(bool open);
    void setprintFileIsGxFile(bool isGx);
    void mainUploadFileList();
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    SelectDialog(Icon_Type icon, QString msg, QString yes, QString no, QWidget *parent = 0);
    void setLabelText(QString msg);
    uint32_t m_pad14;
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
    uint32_t pad14;
};

class CompletePrintDialog : public QDialog {
public:
    static CompletePrintDialog *instCompletePrintDialog;
    CompletePrintDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    void setStateClear();
    uint32_t pad14;
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class ResumeDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ResumeDialog *instResumeDialog;
    ResumeDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    uint32_t pad14;
};
class SetTempDialog : public QDialog {
public:
    static SetTempDialog *instSetTempDialog;
    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
};
class RecoveryProgressDialog : public QDialog {
public:
    static RecoveryProgressDialog *instRecoveryProgressDialog;
    RecoveryProgressDialog(QString text, QWidget *parent = 0);
    void setMax(int v);
    void setValue(int v);
};

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint32_t pad14[2];
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    AutoCloseDialog(QString text, int time = 2, QWidget *parent = 0);
    void setLabelText(QString text);
    uint32_t pad14[2];
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    uint32_t pad14;
};

class UncompressPrint : public QDialog {
public:
    static UncompressPrint *instUncompressPrint;
    UncompressPrint(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint32_t pad14[5];
};

extern void *pthreadUncompressPrint(void *arg);
extern void *pthreadPreparation(void *arg);
extern void *autoCalibrationThread(void *arg);
extern void *startPrintThread(void *arg);
extern QString ParseXYZEFField(QString line, QString field);
extern QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

class CloudDecompressingDialog {
public:
    static void closeDialog();
    static void showDialog();
};

struct EXCLUDE_OBJECT;
class SerialObject : public QObject {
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
    QString getRecoveryExcludeObjects();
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
    void endM114(QString file);
    void setM114(QString file);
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
    bool checkLevelPinStatus();
    QString cmdProbeCalibration();
    QString cmdBedCalibration();
    bool getHomedStatus();
    void closeDataWidget();
    void startPrintPthread(QString path, bool isRecovery, bool levelPrint, int platerId);
    static SerialObject *getInstance(const QString &port, int baud);
    int getRecoveryPrintSize();
    void setRecoveryExcludeObjects(QString s);
    void setAsynGcodeAdjustSpeed(QString cmd);
    void setSpeedPrinting(int speed);
    void resumeBuild();
    void setLayerHeight(float h);
};

namespace Ui {
class Print {
public:
    union { QWidget *widget_00; QWidget *widgetCalData; }; // +0x00
    QWidget *dataWidget;                                    // +0x04
    union { QLabel *label_min; QLabel *min; };              // +0x08
    union { QLabel *label_max; QLabel *max; };              // +0x0c
    union { QLabel *label_10; QLabel *dataInfo; };          // +0x10
    union { QWidget *widget_14; QToolButton *dataCancel; }; // +0x14
    union { QWidget *widget_18; QToolButton *dataReply; };  // +0x18
    QWidget *widget;                                        // +0x1c
    QLabel *point4;                                         // +0x20
    QLabel *point5;                                         // +0x24
    QLabel *point1;                                         // +0x28
    QLabel *point3;                                         // +0x2c
    QLabel *point2;                                         // +0x30
    QLabel *point9;                                         // +0x34
    QLabel *point6;                                         // +0x38
    QLabel *point10;                                        // +0x3c
    QLabel *point8;                                         // +0x40
    QLabel *point7;                                         // +0x44
    QLabel *point11;                                        // +0x48
    QLabel *point12;                                        // +0x4c
    QLabel *point13;                                        // +0x50
    QLabel *point14;                                        // +0x54
    QLabel *point15;                                        // +0x58
    QLabel *point18;                                        // +0x5c
    QLabel *point17;                                        // +0x60
    QLabel *point19;                                        // +0x64
    QLabel *point16;                                        // +0x68
    QLabel *point20;                                        // +0x6c
    QLabel *point23;                                        // +0x70
    QLabel *point25;                                        // +0x74
    QLabel *point24;                                        // +0x78
    QLabel *point21;                                        // +0x7c
    QLabel *point22;                                        // +0x80
    QLabel *labelValueShow;                                 // +0x84
    QLabel *labelRealStep;                                  // +0x88
    QLabel *labelStepTotal;                                 // +0x8c
    QLabel *labelValue;                                     // +0x90
    QLabel *autoWarn;                                       // +0x94
    QLabel *before;                                         // +0x98
    QLabel *end;                                            // +0x9c
    QLabel *set;                                            // +0xa0
    union { QWidget *widget_a4; QWidget *widgetAllPrint; }; // +0xa4
    QWidget *widgetPrint;                                   // +0xa8
    QLabel *fileName;                                       // +0xac
    union { QPushButton *btn_pause; QToolButton *pause; };  // +0xb0
    union { QPushButton *btn_stop; QToolButton *stop; };    // +0xb4
    QLabel *thumbnail;                                      // +0xb8
    union { QPushButton *btn_resume; QToolButton *resume; };// +0xbc
    QProgressBar *progressBar;                              // +0xc0
    union { QLabel *label_state; QLabel *status; };         // +0xc4
    union { QLabel *label_progress; QLabel *showProgress; };// +0xc8
    union { QLabel *label_time; QLabel *buildTimelabel; };  // +0xcc
    union { QToolButton *btn_d0; QToolButton *exclude; };   // +0xd0
    union { QWidget *widget_d4; QWidget *framePrePrint; };  // +0xd4
    QLabel *prePrint;                                       // +0xd8
    QToolButton *step1;                                     // +0xdc
    QToolButton *step2;                                     // +0xe0
    QToolButton *step3;                                     // +0xe4
    QToolButton *step4;                                     // +0xe8
    QLabel *line;                                           // +0xec
    union { QLabel *step1_tip; QLabel *w_f0; };             // +0xf0
    union { QLabel *step2_tip; QLabel *w_f4; };             // +0xf4
    union { QLabel *step3_tip; QLabel *w_f8; };             // +0xf8
    union { QLabel *step4_tip; QLabel *w_fc; };             // +0xfc
    QLabel *line2;                                          // +0x100
    QLabel *line3;                                          // +0x104
    QWidget *widgetADMPRO;                                  // +0x108
    QToolButton *platform;                                  // +0x10c
    QToolButton *extruderL;                                 // +0x110
    union { QToolButton *led; QToolButton *btn_led; };      // +0x114
    union { QWidget *widget_118; QToolButton *info; };      // +0x118
    union { QLabel *tvocLabel; QLabel *fan; };              // +0x11c
    QLabel *extruderT;                                      // +0x120
    QLabel *bedT;                                           // +0x124
    QWidget *widgetADM;                                     // +0x128
    QToolButton *platformAdm;                               // +0x12c
    QToolButton *extruderAdm;                               // +0x130
    union { QWidget *widget_134; QToolButton *infoAdm; };   // +0x134
    QLabel *bedTAdm;                                        // +0x138
    QLabel *extruderTAdm;                                   // +0x13c
    union { QWidget *widget_140; QWidget *widgetTwo; };     // +0x140
    union { QWidget *widget_144; QWidget *framePrint; };    // +0x144
    QToolButton *detail;                                    // +0x148
    QWidget *onePage;                                       // +0x14c
    union { QLabel *label_speed; QLabel *labelSpeed; };     // +0x150
    QLabel *labelFill;                                      // +0x154
    QToolButton *speedInc;                                  // +0x158
    QLabel *showZ;                                          // +0x15c
    QLabel *showFilamentType;                               // +0x160
    QLabel *labelLayerTotal;                                // +0x164
    QLabel *showLayerTotal;                                 // +0x168
    QToolButton *speedDec;                                  // +0x16c
    QToolButton *zDec;                                      // +0x170
    QLabel *showFill;                                       // +0x174
    QLabel *labelZ;                                         // +0x178
    QToolButton *zInc;                                      // +0x17c
    QLabel *labelRealSpeed;                                 // +0x180
    QLabel *showSpeed;                                      // +0x184
    QLabel *labelFilamentType;                              // +0x188
    QLabel *showRealSpeed;                                  // +0x18c
    QToolButton *coolRightFanInc;                           // +0x190
    QToolButton *coolRightFanDec;                           // +0x194
    QLabel *coolRightFan;                                   // +0x198
    union { QLabel *label_rightCoolFan; QLabel *labelCoolRightFan; }; // +0x19c
    QLabel *chamberFan;                                     // +0x1a0
    QToolButton *chamberDec;                                // +0x1a4
    QToolButton *chamberInc;                                // +0x1a8
    union { QLabel *label_chamberFan; QLabel *labelChamberFan; }; // +0x1ac
    QToolButton *back;                                      // +0x1b0
    QLabel *label;                                          // +0x1b4
    void setupUi(QDialog *Print);
};
} // namespace Ui

struct EXCLUDE_OBJECT {
    std::string name;      // +0x00
    bool flag04;           // +0x04
    struct { int f08, f0c; } fields; // +0x08
    bool flag10;           // +0x10
    std::string path;      // +0x14
};

template <> void QList<EXCLUDE_OBJECT>::clear();

#include <cstddef>
class Print : public QDialog {
public:
    static Print *instPrint;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    QTimer *m_recoveryTimer;        // +0x14
    union { bool m_probeDone; bool m_bedMeshDone; }; // +0x18
    union { bool m_bedMeshFlag; bool m_probeActive; }; // +0x19
    union { float m_probeZ; float m_bedZ; }; // +0x1c
    union { bool m_isPrepError; bool m_preparationFailed; }; // +0x20
    QString m_s24;                  // +0x24
    bool m_flag28;                  // +0x28
    Ui::Print *ui;                  // +0x2c
    bool m_isCancel;                // +0x30
    union { int m_34; int m_platerId; }; // +0x34
    ffsdk::Mutex m_mutex;           // +0x38
    QMutex m_mutex50;               // +0x50
    QString m_printFilePath;        // +0x54
    QString m_file58;               // +0x58
    QString m_file5c;               // +0x5c
    SerialObject *m_serial;         // +0x60
    union { bool m_b64; bool m_flag_64; }; // +0x64
    bool m_prepared;                // +0x65
    bool m_66;                      // +0x66
    pthread_mutex_t m_startMutex;   // +0x68
    pthread_mutex_t m_qtMutex;      // +0x80
    union { bool m_isHeatBed; bool m_flag98; }; // +0x98
    union { bool m_detailShown; bool m_showDetails; }; // +0x99
    union { bool m_isRecovery; bool m_recovery; }; // +0x9a
    union { bool m_9b; bool m_levelRecovery; }; // +0x9b
    union { bool m_9c; bool m_levelComplete; }; // +0x9c
    union { bool m_localPrint; bool m_isLocalPrint; }; // +0x9d
    int m_step;                     // +0xa0
    bool m_dataCancel;              // +0xa4
    bool m_flaga5;                  // +0xa5
    union { bool m_a6; bool m_autoCalibClose_a6; }; // +0xa6
    union { bool m_a7; bool m_autoCalibClose_a7; }; // +0xa7
    union { bool m_a8; bool m_autoCalibClose_a8; }; // +0xa8
    bool m_a9;                      // +0xa9
    union { bool m_aa; bool m_flagAA; }; // +0xaa
    union { bool m_ab; bool m_isCanceled; bool m_cancelPreparation; }; // +0xab
    bool m_ac;                      // +0xac
    bool m_ad;                      // +0xad
    QMovie *m_tvocMovie;            // +0xb0
    bool m_bB4;                     // +0xb4
    bool m_bB5;                     // +0xb5
    union { int m_b8; int m_speed; }; // +0xb8
    float m_zOffset;                // +0xbc
    union { float m_zOffsetBase; float m_zAdjust; float m_heatBedExtra; }; // +0xc0
    int m_buildTime;                // +0xc4
    int m_totalTime;                // +0xc8
    uint32_t padcc;
    float m_layerHeight;            // +0xd0
    int m_fieldD4;                  // +0xd4
    union { int m_totalLayers; int m_layerCount; }; // +0xd8
    QString m_sdc;                  // +0xdc
    float m_filamentLength;         // +0xe0
    float m_filamentWeight;         // +0xe4
    union { int m_pauseNozzleTemp; int m_nozzleTarget; }; // +0xe8
    int m_ec;                       // +0xec
    union { int m_pauseBedTemp; int m_bedTarget; }; // +0xf0
    int m_f4;                       // +0xf4
    int m_minCounter;               // +0xf8
    bool m_showRemaining;           // +0xfc
    union { float m_progress; int m_progressValue; }; // +0x100
    union { bool m_isLocal; bool m_isPrint; }; // +0x104
    QString m_s108;                 // +0x108
    QString m_filamentType;         // +0x10c
    union { Enum_Print_State m_printState; Enum_Print_State m_printStatus; }; // +0x110
    union { int m_printMode; int m_int114; }; // +0x114
    union { int m_118; SetTempType m_tempType; }; // +0x118
    QLabel *m_meshLabels[25];       // +0x11c
    union { float m_levelData[25][3]; float m_mesh[25][3]; float m_bedMesh[25][3]; }; // +0x180
    uint32_t pad2ac[(0x3cc - (0x180 + sizeof(float) * 75)) / 4];
    union { int m_meshRow; int m_bedRow; }; // +0x3cc
    union { bool m_dataReply; int m_meshColumn; int m_bedCol; }; // +0x3d0
    union { QTimer *m_powerOffTimer; QTimer *m_completeTimer; }; // +0x3d4
    float m_coolLeftFan;            // +0x3d8
    union { float m_rightCoolFan; float m_coolFan; }; // +0x3dc
    bool m_coolFanFlag0;            // +0x3e0
    bool m_coolFanFlag;             // +0x3e1
    float m_chamberFan;             // +0x3e4
    bool m_chamberFanFlag;          // +0x3e8
    bool m_flag3e9;                 // +0x3e9
    PrintSetInfo m_printSetInfo;    // +0x3ec
    QList<EXCLUDE_OBJECT> m_excludeList; // +0x424
    bool m_hasRecoveryExclude;      // +0x428

    void sig_preparationFinished();
    void sig_autoCalibrationComplete();
    void initPrintStep();
    void showDetailWidget(bool visible);
    void deleteLevelPrintData();
    void preHeatingPrint();
    void homePrintLayer(int layer);
    int getProgressValue();
    void doClearFanValue(float v);
    void doCoolRightFanValue(float value);
    void homePrintLeftExtruder();
    void homePrintRightExtruder();
    void completeDialogClose();
    void printCompleteConfirm();
    void printCompleteNext();
    void printCompleteClose();
    void on_detail_clicked();
    void on_speedDec_clicked();
    void on_speedInc_clicked();
    void on_extruderL_clicked();
    void on_platform_clicked();
    void doOpenRecoveryProgressDialog(int max);
    void doCloseRecoveryProgressDialog();
    void getRecoveryProgress();
    void on_extruderAdm_clicked();
    void on_platformAdm_clicked();
    void on_back_clicked();
    void on_info_clicked();
    void on_infoAdm_clicked();
    void on_led_clicked();
    void updateLedStatus();
    void on_exclude_clicked();
    void slot_beforeM114(QString file);
    void on_zDec_clicked();
    void on_zInc_clicked();
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan);
    void on_coolRightFanDec_clicked();
    void on_coolRightFanInc_clicked();
    void doAutoCalibrationComplete();
    void filamentTotalCount(float file);
    void completeDialogNext();
    Print(QString path, bool isLocalPrint, bool isPrint, int platerId, QWidget *parent);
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
    void endM114(QString file);
    void setM114(QString file);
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
    double get13thPointFromFile(const std::string &path);
    void checkZ();
    void doPreparation();
    void connectOrcaServer(bool enable);
    void doTranslationLabel();
    void doAutoCalibration();
    bool checkBedMeshMapValue();
};

// Pre-ctor Print methods (0x0012f024..0x0012fdb0) — completing 127/127 print.cpp methods
void Print::connectOrcaServer(bool enable)
{
    if (enable) {
        if (MainWindow::instMainWindow->m_orcaServer) {
            QObject::connect(MainWindow::instMainWindow->m_orcaServer, "2sig_printAction(std::string)", this, "1doAppPrintAction(std::string)");
            QObject::connect(MainWindow::instMainWindow->m_orcaServer, "2sig_printStateClear(std::string)", this, "1doPrintStateClear(std::string)");
        }
    } else {
        if (MainWindow::instMainWindow->m_orcaServer) {
            QObject::disconnect(MainWindow::instMainWindow->m_orcaServer, "2sig_printAction(std::string)", this, "1doAppPrintAction(std::string)");
            QObject::disconnect(MainWindow::instMainWindow->m_orcaServer, "2sig_printStateClear(std::string)", this, "1doPrintStateClear(std::string)");
        }
    }
}

void Print::doTranslationLabel()
{
    ui->back->setText(tr("Details"));
}

void Print::initPrintStep()
{
    m_flag98 = getConfigFile()->configFile()->getAutoCalibratonEveryPrint();
    ui->step1_tip->setText(tr("Homing"));
    ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    if (m_flag98) {
        ui->step2_tip->setText(tr("Calibration"));
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step3_tip->setText(tr("Move to start position"));
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step4_tip->setText(tr("Preheating"));
        ui->step4_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->line3->show();
        ui->step4->show();
        ui->step4_tip->show();
    } else {
        ui->step2_tip->setText(tr("Move to start position"));
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step3_tip->setText(tr("Preheating"));
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->line3->hide();
        ui->step4->hide();
        ui->step4_tip->hide();
    }
}

void Print::initFanControl()
{
    m_coolLeftFan = 0.0f;
    m_rightCoolFan = 0.0f;
    m_coolFanFlag0 = false;
    m_coolFanFlag = false;
    m_chamberFan = 0.0f;
    m_chamberFanFlag = false;
    m_flag3e9 = false;
    ui->widgetADMPRO->setVisible(true);
    ui->widgetADM->setVisible(false);
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isLedOpen) {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
    } else {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
    }
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isFanOpen) {
        ui->tvocLabel->setStyleSheet("background-image: url(:/res/icon/home/fan_c.png);border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
    } else {
        ui->tvocLabel->setStyleSheet("background-image: url(:/res/icon/home/fan.png);border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
    }
}

void Print::showDetailWidget(bool show)
{
    if (show) {
        ui->zDec->setVisible(true);
        ui->zInc->setVisible(true);
        ui->speedDec->setVisible(true);
        ui->speedInc->setVisible(true);
        ui->coolRightFanDec->setVisible(true);
        ui->coolRightFanInc->setVisible(true);
        ui->labelSpeed->setAlignment(Qt::AlignCenter);
        ui->labelZ->setAlignment(Qt::AlignCenter);
        ui->labelCoolRightFan->setAlignment(Qt::AlignCenter);
        ui->detail->setIcon(QIcon(ICON_PATH + "home/detail_ok.png"));
        ui->chamberDec->setVisible(true);
        ui->chamberInc->setVisible(true);
        ui->chamberFan->setVisible(true);
        ui->labelChamberFan->setVisible(true);
        ui->labelChamberFan->setAlignment(Qt::AlignCenter);
        update();
    } else {
        ui->zDec->setVisible(false);
        ui->zInc->setVisible(false);
        ui->speedDec->setVisible(false);
        ui->speedInc->setVisible(false);
        ui->chamberDec->setVisible(false);
        ui->chamberInc->setVisible(false);
        ui->coolRightFanDec->setVisible(false);
        ui->coolRightFanInc->setVisible(false);
        ui->labelSpeed->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->labelZ->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->labelChamberFan->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->labelCoolRightFan->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        ui->detail->setIcon(QIcon(ICON_PATH + "home/detail.png"));
        update();
    }
}

void Print::doAutoCalibration()
{
    float bedTemp = m_serial->getBedRealTemp();
    m_serial->setPlatformHeat((int)(bedTemp - 2.0f));
    m_serial->sendGcodeCmd(QString("G1 X-100 Y-100 F12000"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("G1 Z5 F3000"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    sleep(2);
    if (!m_serial->checkLevelPinStatus()) {
        m_a7 = true;
        m_serial->sendGcodeCmd(QString("G1 Z200 F3000"), true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
        m_serial->setPlatformHeat(0);
        emit sig_autoCalibrationComplete();
        return;
    }
    QString res = m_serial->cmdBedCalibration();
    if (res.contains("No trigger") || res.contains("!!")) {
        m_a6 = true;
    }
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("BED_MESH_PROFILE LOAD=default"), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd(QString("G1 Z200 F3000"), true, API_TYPE_0, false, false);
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd(QString("M400"), true, API_TYPE_0, false, false);
    m_serial->setPlatformHeat(0);
    emit sig_autoCalibrationComplete();
}

bool Print::checkBedMeshMapValue()
{
    if (m_levelData[8][0] - m_levelData[0][0] > 1.5f) {
        ui->label_10->setText(tr("The offset >1.5 may affect printing") + "\n" + tr("Please calibration again."));
        m_a8 = true;
    } else if (m_levelData[0][0] > 5.0f) {
        ui->label_10->setText(tr("The offset value is too bigger.") + "\n" + tr("Please calibration again."));
        m_a8 = true;
    } else {
        ui->label_10->setText(tr("Calibration completed.\nStart printing in 5 seconds."));
        m_a8 = false;
    }
    return m_a8;
}

// Draft for 0x00133078 (_ZN5PrintD2Ev)
// Pre-ctor Print methods (0x0012ffc4..0x00131df4)
void Print::preHeatingPrint()
{
    MainWindow::instMainWindow->setMoveMode(MOVE_MODE_5);
    ui->status->setText(tr("- Pre-Heating -"));
    if (m_isHeatBed) {
        ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    } else {
        ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    }
    m_ad = false;
    m_serial->setPlatformHeat(m_pauseBedTemp);
    m_zOffset -= m_heatBedExtra;
    if (m_pauseBedTemp > 79) {
        m_heatBedExtra = 0.025f;
    } else {
        m_heatBedExtra = 0.0f;
    }
    m_zOffset += m_heatBedExtra;
    QTimer::singleShot(3000, this, SLOT(preHeatingPrintDo()));
}

void Print::getPrintSetInfo(PrintSetInfo &info)
{
    m_mutex.lock();
    info = m_printSetInfo;
    m_mutex.unlock();
}

void Print::setPrintSetInfo(PrintSetInfo &info)
{
    m_mutex50.lock();
    m_printSetInfo = info;
    m_mutex50.unlock();
}

void Print::homePrintLayer(int layer)
{
    if (m_totalLayers == 0) {
        ui->labelLayerTotal->setText(QString().number(layer));
    } else {
        if (layer >= m_totalLayers) {
            layer = m_totalLayers;
        }
        ui->labelLayerTotal->setText(QString().number(layer) + "/" + QString().number(m_totalLayers));
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_layer = layer;
    setPrintSetInfo(info);
}

int Print::getProgressValue()
{
    return m_progressValue;
}

void Print::doClearFanValue(float)
{
}

void Print::doCoolRightFanValue(float value)
{
    m_coolFan = value;
    ui->labelCoolRightFan->setText(QString().number((int)(value * 100.0f)) + "%");
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.u9 = (int)(m_coolFan * 100.0f);
    setPrintSetInfo(info);
    update();
}

void Print::homePrintLeftExtruder()
{
    ui->status->setText(tr("- Printing -"));
}

void Print::homePrintRightExtruder()
{
    ui->status->setText(tr("- Printing -"));
}

void Print::completeDialogClose()
{
    if (m_completeTimer) {
        m_completeTimer->stop();
    }
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    close();
}

void Print::printCompleteConfirm()
{
}

void Print::printCompleteNext()
{
}

void Print::printCompleteClose()
{
}

void Print::on_detail_clicked()
{
    if (m_detailShown) {
        m_detailShown = false;
        showDetailWidget(false);
    } else {
        m_detailShown = true;
        showDetailWidget(true);
    }
}

void Print::resetSpeed()
{
    if (m_speed <= 50) {
        m_speed = 50;
    } else if (m_speed >= 150) {
        m_speed = 150;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.u5 = m_speed;
    setPrintSetInfo(info);
    ui->labelSpeed->setText(QString().number(m_speed) + "%");
    m_serial->setAsynGcodeAdjustSpeed("M220 S" + QString().number(m_speed));
    m_serial->setSpeedPrinting(m_speed);
    update();
}

void Print::on_speedDec_clicked()
{
    m_speed -= 10;
    resetSpeed();
}

void Print::on_speedInc_clicked()
{
    m_speed += 10;
    resetSpeed();
}

void Print::on_extruderL_clicked()
{
    if (m_prepared) {
        m_tempType = TEMP_EXTRUDER_L;
        if (!SetTempDialog::instSetTempDialog) {
            int temp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
            SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
            SetTempDialog::instSetTempDialog->setVisible(true);
            QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
        }
    } else {
        QString text = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(text, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}

void Print::on_platform_clicked()
{
    if (m_prepared) {
        m_tempType = TEMP_PLATFORM;
        if (!SetTempDialog::instSetTempDialog) {
            int temp = (int)MainWindow::instMainWindow->getBedTargetTemp();
            SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
            SetTempDialog::instSetTempDialog->setVisible(true);
            QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
        }
    } else {
        QString text = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(text, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->setVisible(true);
    }
}

void Print::doOpenRecoveryProgressDialog(int max)
{
    QString msg = tr("Searching the line.") + "\n" + tr("Please wait...");
    if (RecoveryProgressDialog::instRecoveryProgressDialog != 0) {
        return;
    }
    RecoveryProgressDialog::instRecoveryProgressDialog = new RecoveryProgressDialog(msg, 0);
    RecoveryProgressDialog::instRecoveryProgressDialog->setMax(max);
    RecoveryProgressDialog::instRecoveryProgressDialog->setValue(1);
    RecoveryProgressDialog::instRecoveryProgressDialog->setVisible(true);
    QCoreApplication::processEvents();
    if (!m_recoveryTimer->isActive()) {
        m_recoveryTimer->start(1000);
    }
}

void Print::doCloseRecoveryProgressDialog()
{
    if (m_recoveryTimer) {
        m_recoveryTimer->stop();
    }
    if (RecoveryProgressDialog::instRecoveryProgressDialog) {
        RecoveryProgressDialog::instRecoveryProgressDialog->close();
        RecoveryProgressDialog::instRecoveryProgressDialog = 0;
    }
}

void Print::getRecoveryProgress()
{
    if (RecoveryProgressDialog::instRecoveryProgressDialog) {
        RecoveryProgressDialog::instRecoveryProgressDialog->setValue(m_serial->getRecoveryPrintSize());
    }
}

void Print::on_extruderAdm_clicked()
{
    on_extruderL_clicked();
}

void Print::on_platformAdm_clicked()
{
    on_platform_clicked();
}

void Print::on_back_clicked()
{
    ui->widgetTwo->setVisible(false);
}

void Print::on_info_clicked()
{
    if (!m_prepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
    } else {
        ui->widgetTwo->show();
    }
}

void Print::on_infoAdm_clicked()
{
    if (!m_prepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
    } else {
        ui->widgetTwo->show();
    }
}

void Print::on_led_clicked()
{
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isLedOpen) {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, API_TYPE_0, false, false);
    } else {
        ui->btn_led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, API_TYPE_0, false, false);
    }
    ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isLedOpen = !ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isLedOpen;
    MainWindow::instMainWindow->setOpenLed(ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isLedOpen);
}

void Print::updateLedStatus()
{
    if (ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().light) {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led_c.png);");
    } else {
        ui->led->setStyleSheet("border:none;background-color: #343434;border-bottom:0px;border-left:0px;border-right:0px;border-top:0px;border-bottom-left-radius:0px;border-bottom-right-radius:0px;background-image: url(:/res/icon/home/led.png);");
    }
    update();
}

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

QString Print::getPrintFilePathName()
{
    QString suffix = m_file58.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        return m_printFilePath;
    }
    return m_file58;
}

void Print::on_exclude_clicked()
{
    DrawWidget::instDrawWidget = new DrawWidget(m_excludeList, 0);
    DrawWidget::instDrawWidget->show();
}

// Print::Print (0x00131e64)
Print::Print(QString path, bool isLocalPrint, bool isPrint, int platerId, QWidget *parent)
    : QDialog(parent), ui(new Ui::Print)
{
    qCritical() << "../source/UI/print.cpp" << "Print" << " platerId:" << platerId;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    QPoint origin(0, 0);
    move(origin);
    initFanControl();
    instPrint = this;
    m_platerId = platerId;
    m_zOffset = 0;
    m_zAdjust = 0;
    m_isLocalPrint = isLocalPrint;
    m_b64 = false;
    m_prepared = false;
    m_showRemaining = false;
    m_66 = false;
    m_isCancel = false;
    m_minCounter = 0;
    m_totalTime = 0;
    m_buildTime = 0;
    m_meshRow = 0;
    m_meshColumn = 0;
    m_isRecovery = false;
    m_hasRecoveryExclude = false;
    m_9c = false;
    m_ec = 0;
    m_pauseNozzleTemp = 0;
    m_pauseBedTemp = 0;
    m_f4 = 0;
    m_a6 = false;
    m_a9 = false;
    m_a8 = false;
    m_a7 = false;
    m_printState = Print_State_None;
    m_118 = 0;
    m_dataCancel = false;
    m_flaga5 = false;
    m_ab = false;
    m_b8 = 100;
    m_ac = false;
    m_flag3e9 = false;
    m_aa = false;
    m_flag98 = false;
    m_probeDone = false;
    m_bedMeshFlag = false;
    m_ad = false;
    m_flag28 = false;
    m_int114 = 0;
    m_isPrint = isPrint;
    m_bB4 = true;
    m_bB5 = true;
    MainWindow::instMainWindow->setMoveMode(PrintMove);
    MainWindow::instMainWindow->setMainMachineStatus(Printing);
    ui->labelSpeed->setText("100%");
    ui->labelZ->setText("0.0mm");
    m_printFilePath = path;
    pthread_mutex_init(&m_startMutex, nullptr);
    pthread_mutex_init(&m_qtMutex, nullptr);
    m_serial = SerialObject::getInstance("", 202);
    ui->thumbnail->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    m_showDetails = false;
    ui->widgetCalData->setVisible(false);
    ui->widgetAllPrint->setVisible(true);
    ui->dataCancel->setVisible(false);
    ui->dataReply->setVisible(false);
    ui->dataInfo->setText("");
    ui->widgetTwo->setVisible(false);
    ui->widgetTwo->move(QPoint(0, 0));
    m_step = 6;
    ui->framePrint->setVisible(true);
    ui->framePrePrint->setVisible(false);
    ui->stop->setEnabled(false);
    ui->pause->setEnabled(false);
    MainWindow::instMainWindow->setPrintFileName(m_printFilePath);
    MainWindow::instMainWindow->setPrintTimeUsed(0);
    MainWindow::instMainWindow->setPrintBuildTime(0);
    MainWindow::instMainWindow->setPrintProgressValue(0);
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    initPrintStep();
    QLabel *lp0 = ui->point1;
    QLabel *lp1 = ui->point2;
    QLabel *lp2 = ui->point3;
    m_meshLabels[1] = lp1;
    m_meshLabels[0] = lp0;
    m_meshLabels[2] = lp2;
    m_meshLabels[3] = ui->point4;
    m_meshLabels[4] = ui->point5;
    m_meshLabels[5] = ui->point6;
    m_meshLabels[6] = ui->point7;
    m_meshLabels[7] = ui->point8;
    m_meshLabels[8] = ui->point9;
    m_meshLabels[9] = ui->point10;
    m_meshLabels[10] = ui->point11;
    m_meshLabels[11] = ui->point12;
    m_meshLabels[12] = ui->point13;
    m_meshLabels[13] = ui->point14;
    m_meshLabels[14] = ui->point15;
    m_meshLabels[15] = ui->point16;
    m_meshLabels[16] = ui->point17;
    m_meshLabels[17] = ui->point18;
    m_meshLabels[18] = ui->point19;
    m_meshLabels[19] = ui->point20;
    m_meshLabels[20] = ui->point21;
    m_meshLabels[21] = ui->point22;
    m_meshLabels[22] = ui->point23;
    m_meshLabels[23] = ui->point24;
    m_meshLabels[24] = ui->point25;

    m_excludeList.clear();
    for (int i = 0; i < 25; ++i) {
        m_levelData[i][0] = 0;
        m_levelData[i][1] = 0;
        m_levelData[i][2] = 0;
    }
    ui->before->setVisible(false);
    ui->end->setVisible(false);
    ui->set->setVisible(false);
    showDetailWidget(m_showDetails);
    connect(m_serial, SIGNAL(sendPrintPersent(float,bool)), this, SLOT(showPrintProgress(float,bool)));
    connect(m_serial, SIGNAL(printCancel()), this, SLOT(homePrintCancel()));
    connect(m_serial, SIGNAL(printCompleted()), this, SLOT(homePrintCompleted()));
    connect(m_serial, SIGNAL(printHappendError()), this, SLOT(homePrintHappendError()));
    connect(m_serial, SIGNAL(printPause()), this, SLOT(homePrintPause()));
    connect(m_serial, SIGNAL(printStartSendGcode()), this, SLOT(homePrintStartSendGcode()));
    connect(m_serial, SIGNAL(printGcodeLoaded()), this, SLOT(homeGcodeLoadedDoRecoveryExclude()));
    connect(m_serial, SIGNAL(printPauseFinish()), this, SLOT(homePrintPauseFinish()));
    connect(m_serial, SIGNAL(printResume()), this, SLOT(homePrintResume()));
    connect(m_serial, SIGNAL(printResumeFinish(bool)), this, SLOT(homePrintResumeFinish(bool)));
    connect(m_serial, SIGNAL(printLeftExtruder()), this, SLOT(homePrintLeftExtruder()));
    connect(m_serial, SIGNAL(printRightExtruder()), this, SLOT(homePrintRightExtruder()));
    connect(m_serial, SIGNAL(printRealLayer(int)), this, SLOT(homePrintLayer(int)));
    connect(m_serial, SIGNAL(printRealSpeed(int)), this, SLOT(homePrintRealSpeed(int)));
    connect(m_serial, SIGNAL(filamentTotal(float)), this, SLOT(filamentTotalCount(float)));
    connect(m_serial, SIGNAL(readM25()), this, SLOT(on_pause_clicked()));
    connect(m_serial, SIGNAL(openRecoveryProgressDialog(int)), this, SLOT(doOpenRecoveryProgressDialog(int)));
    connect(m_serial, SIGNAL(closeRecoveryProgressDialog()), this, SLOT(doCloseRecoveryProgressDialog()));
    connect(m_serial, SIGNAL(coolLeftFanValue(float)), this, SLOT(doCoolLeftFanValue(float)));
    connect(m_serial, SIGNAL(coolRightFanValue(float)), this, SLOT(doCoolRightFanValue(float)));
    connect(m_serial, SIGNAL(chamberFanValue(float)), this, SLOT(doChamberFanValue(float)));
    connect(m_serial, SIGNAL(clearFanValue(float)), this, SLOT(doClearFanValue(float)));
    connect(this, SIGNAL(beforeM114(QString)), this, SLOT(slot_beforeM114(QString)));
    connect(this, SIGNAL(endM114(QString)), this, SLOT(slot_endM114(QString)));
    connect(this, SIGNAL(setM114(QString)), this, SLOT(slot_setM114(QString)));
    connect(this, SIGNAL(closeDataWidget()), this, SLOT(slot_closeDataWidget()));
    connect(this, SIGNAL(noFilament(ExtruderType)), this, SLOT(doNoFilament(ExtruderType)));
    connect(this, SIGNAL(sig_autoCalibrationComplete()), this, SLOT(doAutoCalibrationComplete()));
    connect(this, SIGNAL(sig_preparationFinished()), this, SLOT(slot_preparationFinished()));
    connect(this, SIGNAL(sig_endUncompress(int)), this, SLOT(doEndUncompress(int)));
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showBedMeshInfo(QString)));

    ui->exclude->setVisible(false);
    m_recoveryTimer = new QTimer;
    m_recoveryTimer->stop();
    connect(m_recoveryTimer, SIGNAL(timeout()), this, SLOT(getRecoveryProgress()));
    m_powerOffTimer = new QTimer;
    m_powerOffTimer->stop();
    connect(m_powerOffTimer, SIGNAL(timeout()), this, SLOT(printCompletedPowerOff()));

    if (MainWindow::instMainWindow->m_flashClient) {
        MainWindow::instMainWindow->m_flashClient->startPrint(m_printFilePath);
        connect(MainWindow::instMainWindow->m_flashClient, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(m_serial, SIGNAL(printResume()), MainWindow::instMainWindow->m_flashClient, SLOT(doCmdResume()));
    }
    if (MainWindow::instMainWindow->m_polarClient) {
        MainWindow::instMainWindow->m_polarClient->sendPrintingStatus(m_printFilePath);
        connect(MainWindow::instMainWindow->m_polarClient, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(m_serial, SIGNAL(printResume()), MainWindow::instMainWindow->m_polarClient, SLOT(sendResumeStatus()));
    }
    if (MainWindow::instMainWindow->m_serverListener) {
        connect(MainWindow::instMainWindow->m_serverListener, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(MainWindow::instMainWindow->m_serverListener, SIGNAL(sig_printSpeed(int)), this, SLOT(doFlashPrintSetSpeed(int)));
    }
    if (MainWindow::instMainWindow->m_appClient) {
        connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sig_printStateClear(std::string)),
                this, SLOT(doPrintStateClear(std::string)));
        connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sig_excludeObjectsCmd(std::string)),
                this, SLOT(doAppExcludeObjects(std::string)));
    }
    if (MainWindow::instMainWindow->m_orcaServer) {
        connect(MainWindow::instMainWindow->m_orcaServer, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(MainWindow::instMainWindow->m_orcaServer, SIGNAL(sig_printStateClear(std::string)),
                this, SLOT(doPrintStateClear(std::string)));
    }
    connect(MainWindow::instMainWindow, SIGNAL(sig_errorCancelPrint()), m_serial, SLOT(hostHappendError()));
    connect(this, SIGNAL(printPauseToMain()), MainWindow::instMainWindow, SLOT(doPrintPauseToMain()));
    connect(this, SIGNAL(printBuildToMain()), MainWindow::instMainWindow, SLOT(doPintBuildToMain()));
    connect(this, SIGNAL(setMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)),
            MainWindow::instMainWindow, SLOT(doSetMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)));

    m_serial->setRightNozzleTemp(0);
    m_serial->setPlatformHeat(0);
    m_serial->sendGcodeCmd("G90", true, DefaultApi, false, false);
    m_serial->sendGcodeCmd("M82", true, DefaultApi, false, false);
    m_flag3e9 = false;
    printBuildToMain();
    ui->stop->setStyleSheet("background-image: url(:/res/icon/home/stop_d.png);border:0px;");
    ui->pause->setStyleSheet("background-image: url(:/res/icon/home/paused_d.png);border:0px;");
    ui->stop->setEnabled(false);
    ui->pause->setEnabled(false);
    ui->info->setEnabled(true);
    ui->infoAdm->setEnabled(true);

    PrintContinueConfig recovery;
    PowerSavingModeFile().getPowerSavingMode(recovery);
    qDebug() << "../source/UI/print.cpp" << "Print" << "powerOff: " << recovery.powerFlag;
    if (recovery.powerFlag == "ON") {
        m_isRecovery = true;
        if (recovery.levelPrint == "ON") {
            m_9b = true;
        } else {
            m_9b = false;
        }
    } else {
        m_isRecovery = false;
        m_9b = false;
    }

    m_tvocMovie = new QMovie;
    m_tvocMovie->stop();
    ui->widgetADMPRO->setVisible(true);
    ui->widgetADM->setVisible(false);
    ui->chamberDec->setVisible(false);
    ui->chamberFan->setVisible(true);
    ui->chamberInc->setVisible(false);
    ui->labelChamberFan->setVisible(true);
    ui->labelChamberFan->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->status->setText(tr("- Ready -"));
    m_zAdjust = 0;
    m_zOffset = getConfigFile()->configFile()->getzProbeOffset();
    ui->labelZ->setText(QString().number(m_zOffset, 'f', 3) + "mm");
    PrintSetInfo info;
    info.m_s0.assign("");
    info.m_f1c = 0;
    info.m_zOffset = m_zOffset;
    info.m_progress = 0;
    info.m_f2c = 0;
    info.m_f10 = 0;
    info.m_layer = 0;
    info.m_f14 = 0;
    info.m_chamberFan = 0;
    info.m_f28 = 0;
    info.m_f18 = 100;
    setPrintSetInfo(info);
    checkLevelEachPrint();
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = nullptr;
        QCoreApplication::processEvents();
    }
}


namespace mqtt {
static const std::string VERSION_STR("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");
}
Print *Print::instPrint = nullptr;

Print::~Print()
{
    qCritical() << "../source/UI/print.cpp" << __FUNCTION__;
    pthread_mutex_destroy(&m_startMutex);
    pthread_mutex_destroy(reinterpret_cast<pthread_mutex_t *>(&m_qtMutex));
    Print::instPrint = 0;
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    QString fileName = MainWindow::instMainWindow->getPrintFileName();
    QFileInfo fileInfo(fileName);
    fileName = fileInfo.completeBaseName().trimmed();
    if (fileName.contains(" ")) {
        fileName.replace(" ", "\\ ");
    }
    QString cmd = "rm /data/" + fileName + ".bmp";
    system(cmd.toStdString().c_str());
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








void Print::startAutoCalibrationThread()
{
    m_bedRow = 0;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    ui->w_f0->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
    ui->w_f4->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    if (pthread_create(&tid, &attr, autoCalibrationThread, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

void Print::preStartPrint()
{
    ui->btn_stop->setStyleSheet("background-image: url(:/res/icon/home/stop.png);border:0px;");
    ui->btn_pause->setStyleSheet("background-image: url(:/res/icon/home/paused.png);border:0px;");
    ui->btn_stop->setEnabled(true);
    ui->btn_pause->setEnabled(true);
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    if (pthread_create(&tid, &attr, ::startPrintThread, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// CONTEXT-ONLY: FIRMWAREEXE 0x00133acc
void Print::getBedMeshMapValue()
{
    QString response = m_serial->sendGcodeCmd("BED_MESH_MAP", true, API_TYPE_0, false, false);
    response = response.replace("mesh_map_output", "").trimmed();
    response = response.replace("ok", "").trimmed();
    qDebug() << __func__ << "bed_mesh_map: " << response;

    Json::Value root;
    float zValues[25] = {};
    if (!Json::Reader().parse(response.toStdString(), root)) {
        qDebug() << __func__ << "parse register response data error\n";
    } else {
        if (root.isObject()) {
            Json::Value zPositions = root["z_positions"];
            int count = 0;
            for (unsigned int row = 0; row < zPositions.size(); ++row) {
                for (unsigned int column = 0; column < 5; ++column) {
                    qDebug() << "arrayNum" << zPositions[row][column].asFloat();
                    if (count >= 25)
                        break;
                    zValues[count] = zPositions[row][column].asFloat();
                    ++count;
                }
            }
        }

        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 25 - i - 1; ++j) {
                if (zValues[j] > zValues[j + 1]) {
                    float tmp = zValues[j];
                    zValues[j] = zValues[j + 1];
                    zValues[j + 1] = tmp;
                }
            }
        }
        ui->label_min->setText(tr("Min: ") + QString().number(zValues[0]));
        ui->label_max->setText(tr("Max: ") + QString().number(zValues[24]));
    }
}



void Print::resetZcheck(bool b1, bool b2, bool b3)
{
    if (!b1) {
        if (OneLableDialog::instOneLableDialog != 0) {
            OneLableDialog::instOneLableDialog->close();
            OneLableDialog::instOneLableDialog = 0;
        }
        QTimer::singleShot(10, this, "1preHeatingPrint()");
        return;
    }
    sleep(1);
    getBedMeshMapValue();
    QString m114 = m_serial->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    emit endM114(m114);
    double z = ParseXYZEFField(m114, "Z:").toDouble();
    m_serial->sendGcodeCmd("G92 Z" + QString().number(z - 0.25, 'f', 2), true, API_TYPE_0, false, false);
    QString m114_2 = m_serial->sendGcodeCmd(QString("M114"), true, API_TYPE_0, false, false);
    emit setM114(m114_2);
    m_step = 6;
    if (b3) {
        if (OneLableDialog::instOneLableDialog != 0) {
            OneLableDialog::instOneLableDialog->close();
            OneLableDialog::instOneLableDialog = 0;
        }
        QTimer::singleShot(10, this, "1preHeatingPrint()");
    }
    if (b2) {
        QTimer::singleShot(10, this, "1hideDataWidget()");
    }
}

void Print::doAutoCalibrationComplete()
{
    if (m_autoCalibClose_a6 || m_autoCalibClose_a8 || m_autoCalibClose_a7) {
        closeDataWidget();
        QTimer::singleShot(10, this, "1hideDataWidget()");
    } else {
        resetZcheck(true, true, false);
    }
}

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
        if (temp.contains("ok T:0", Qt::CaseInsensitive)) {
            if (cnt == 60) {
                break;
            }
        } else {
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









void Print::startPrint()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "start print";
    m_serial->initPrint(m_isRecovery);
    m_serial->printFileTemperature(m_pauseNozzleTemp);
    QTimer::singleShot(3000, this, SLOT(delayStartPrint()));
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
        pthread_mutex_lock(&m_qtMutex);
        m_buildTime++;
        pthread_mutex_unlock(&m_qtMutex);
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






void Print::showBedMeshInfo(QString bedInfo)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "bedInfo: " << bedInfo;
    if (bedInfo.contains("z=")) {
        float z = bedInfo.section(QRegExp("[=/]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
        if (m_bedMeshFlag) {
            m_bedZ = z;
            m_bedMeshDone = true;
        } else if (m_bedRow <= 24) {
            m_bedMesh[m_bedRow][m_bedCol] = z;
            m_bedCol++;
            if (m_bedCol > 2) {
                m_bedCol = 0;
                m_bedRow++;
            }
        } else {
            return;
        }
    }
    update();
}

void Print::slot_beforeM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->before->setText(file);
    update();
}

void Print::slot_endM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->end->setText(file);
    update();
}





void Print::slot_setM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->set->setText(file);
    update();
}





void Print::slot_closeDataWidget()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    ui->widgetAllPrint->show();
    ui->widgetCalData->hide();
    ui->framePrePrint->hide();
    ui->framePrint->show();
}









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
        qDebug() << __func__ << "unPath: " << unPath;
        if (!QDir(unPath).exists()) {
            ffsdk::FileManager::mkdir(QString(unPath).toStdString());
            sync();
            int retry = 3;
            while (retry > 0) {
                qDebug() << __func__ << "m_fileName: " << m_printFilePath;
                qDebug() << __func__ << "unPath: " << unPath;
                int ret = ffsdk::Zip::uncompress(m_printFilePath.toStdString(), unPath.toStdString(), "");
                if (ret < 0) {
                    qCritical() << __func__ << "uncompress error";
                    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
                    retry--;
                } else {
                    qCritical() << __func__ << "compress success";
                    break;
                }
            }
            if (retry == 0) {
                return -1;
            }
        } else {
            qCritical() << __func__ << "unPath is exists";
        }

        QMap<int, MFConfig> configMap;
        read3mfConfig(unPath + "/Metadata/model_settings.config", configMap);
        for (int i = 0; i < configMap.size(); i++) {
            MFConfig cfg = configMap.value(i);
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
        qDebug() << __func__ << "print 3mf filaName: " << m_file58;
        qDebug() << __func__ << "print 3mf thumName: " << m_file5c;
    }
    sync();
    return 0;
}








// CONTEXT-ONLY (0x00136930 _ZN5Print15doEndUncompressEi)
void Print::doEndUncompress(int ret)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "ret: " << ret;
    if (!m_isLocal) {
        CloudDecompressingDialog::closeDialog();
    }
    if (UncompressPrint::instUncompressPrint) {
        UncompressPrint::instUncompressPrint->setVisible(false);
        UncompressPrint::instUncompressPrint->close();
        UncompressPrint::instUncompressPrint = 0;
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "UncompressPrint::instUncompressPrint will close";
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
    QString baseName = fi.completeBaseName().trimmed();
    if (baseName.contains(QString(" "))) {
        baseName.replace(QString(" "), QString(" "));
    }
    QString dir = QString("/data/camera/jpeg") + QString("/") + baseName;
    if (!ffsdk::FileManager::exists(dir.toStdString())) {
        ffsdk::FileManager::mkdir(dir.toStdString());
    } else {
        if (m_isRecovery) {
            qDebug() << "../source/UI/print.cpp" << "Recovery Print Not removeDir";
            return;
        }
        ffsdk::FileManager::removeDir(dir.toStdString(), false);
        sync();
        ffsdk::FileManager::mkdir(dir.toStdString());
        sync();
    }
    qCritical() << "../source/UI/print.cpp" << __func__
                << "create video folder:" << dir << "\n";
}














// Clean-room QString wrapper without __asm__.
struct ImagePath {
    QString value;
    explicit ImagePath(const char *path) : value(path) {}
};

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





void Print::doCoolLeftFanValue(float value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    m_coolLeftFan = value;
}






void Print::filamentTotalCount(float file)
{
    qDebug() << __FUNCTION__ << "filament total: " << file;
    getConfigFile()->configFile()->setFilamentCumulative(file);
}

void Print::closePrintPthread(unsigned long threadId)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "threadId: " << threadId;
    if (threadId != 0) {
        pthread_cancel(threadId);
        pthread_join(threadId, 0);
    }
}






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






void Print::homePrintPauseFinish()
{
    if (m_printState == 6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    ui->label_state->setText(tr("- Paused -"));
    if (OneLableDialog::instOneLableDialog != 0) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    m_printState = Print_State_Paused;
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Paused);
    emit printPauseToMain();
}

void Print::homePrintResume()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (m_printState == 6 || m_isCancel) {
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << " has been cancel";
        return;
    }
    ui->label_state->setText(tr("- Pre-Heating -"));
}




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






void Print::printCompletedPowerOff()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
    m_serial->sendGcodeCmd("SET_PIN PIN=power_off VALUE=0", true, API_TYPE_0, false, false);
}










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
        ui->btn_pause->setVisible(false);
        m_ac = true;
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



void Print::on_resume_clicked()
{
    ffsdk::MutexLocker locker(&m_mutex);
    showPrintState(m_printState);
    if (m_printMode == 0 || m_printState != PRINT_STATE_4) {
        return;
    }
    bool filament = m_serial->getE0Filament();
    QString msg("");
    if (!filament) {
        msg = tr("Not detected the filament.");
        if (!ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
            ConfirmDialog::instConfirmDialog->setVisible(true);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
            ConfirmDialog::instConfirmDialog->setVisible(true);
        }
        return;
    }
    m_printState = PRINT_STATE_5;
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    QString waitMsg = tr("Resume print. \n Heating,please wait...");
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->setLabelText(Icon_Type_1, waitMsg);
    } else {
        ResumeDialog::instResumeDialog = new ResumeDialog(Icon_Type_1, QString(waitMsg), ResumeDialog::tr("Ok"), 0);
    }
    ResumeDialog::instResumeDialog->setVisible(true);
    repaint();
    QCoreApplication::processEvents();
    printBuildToMain();
    m_ab = false;
    m_ac = false;
    MainWindow::instMainWindow->setMoveMode(Move_Mode_5);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_6);
    ui->btn_pause->setVisible(true);
    ui->btn_resume->setVisible(false);
    QTimer::singleShot(500, this, "1delayResumeStatus()");
    if (m_printMode == 1) {
        m_serial->setRightNozzleTemp(m_pauseNozzleTemp);
        m_serial->setPlatformHeat(m_pauseBedTemp);
        ui->label_state->setText(tr("- Pre-Heating -"));
        return;
    }
    m_serial->resumeBuild();
}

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
    if (m_zOffset <= -5.0f) {
        m_zOffset = -5.0f;
    }
    if (m_zOffset >= 5.0f) {
        m_zOffset = 5.0f;
    }
    m_serial->setAsynGcodeAdjustZ(
        "SET_GCODE_OFFSET Z=" + QString().number(m_zOffset, 'f', 3) + " MOVE=1");
    qDebug() << __func__ << "send offset : " << m_zOffset << " adjust: " << m_zOffsetBase;
    if (m_zOffset > 0.0f && m_zOffset < 0.009999) {
        m_zOffset = 0.0f;
    }
    if (m_zOffset > -0.00999 && m_zOffset < 0.0f) {
        m_zOffset = 0.0f;
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_zOffset = m_zOffset - m_zOffsetBase;
    setPrintSetInfo(info);
    ui->labelZ->setText(QString().number(m_zOffset - m_zOffsetBase, 'f', 3) + "mm");
    m_serial->setzAdjustPrinting(QString().number(m_zOffset - m_zOffsetBase, 'f', 3));
    getConfigFile()->configFile()->setzProbeOffset(m_zOffset - m_zOffsetBase);
    update();
}








// CONTEXT-ONLY (0x0013a510 _ZN5Print15resetChamberFanEv)
void Print::on_zDec_clicked()
{
    m_zOffset = m_zOffset - 0.01;
    resetZOffset();
}

void Print::on_zInc_clicked()
{
    m_zOffset = m_zOffset + 0.01;
    resetZOffset();
}

void Print::resetChamberFan()
{
    if (m_chamberFan < 0.1) {
        m_chamberFan = 0.0f;
    }
    if (m_chamberFan >= 1.0f) {
        m_chamberFan = 1.0f;
    }
    qDebug() << __func__ << "chamberFan:" << m_chamberFan;
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_chamberFan = static_cast<int>(m_chamberFan * 100.0f);
    setPrintSetInfo(info);
    m_serial->setChamberFanControl(m_chamberFan);
    ui->label_chamberFan->setText(QString().number(static_cast<int>(m_chamberFan * 100.0f)) + "%");
    m_serial->setAsynGcodeAdjustChamberFan(
        "SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number(m_chamberFan),
        QString().number(m_chamberFan));
    if (m_chamberFan > 0.0f) {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isChamberFanOpen = true;
    } else {
        ffsdk::Singleton<FanRunInfo>::getInstance()->getFanInfo().isChamberFanOpen = false;
    }
    update();
}








// Exception cleanup blocks still differ in order.
void Print::on_chamberDec_clicked()
{
    m_chamberFanFlag = true;
    m_chamberFan = m_chamberFan - 0.099;
    resetChamberFan();
}

void Print::on_chamberInc_clicked()
{
    m_chamberFanFlag = true;
    m_chamberFan = m_chamberFan + 0.1;
    resetChamberFan();
}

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









void Print::mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan)
{
    if (zOff >= -5.0f && zOff <= 5.0f) {
        m_zOffset = m_zOffsetBase + zOff;
        resetZOffset();
    }
    if (speed >= 0) {
        m_speed = speed;
        resetSpeed();
    }
    if (chamberFan >= 0) {
        m_chamberFan = (float)chamberFan / 100.0f;
        resetChamberFan();
    }
    if (coolFan >= 0) {
        m_coolFan = (float)coolFan / 100.0f;
        resetCoollingFan();
    }
}

void Print::on_coolRightFanDec_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = static_cast<float>(m_coolFan - 0.099);
    resetCoollingFan();
}

void Print::on_coolRightFanInc_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = m_coolFan + 0.1;
    resetCoollingFan();
}

void Print::getTempValue(int value)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "value: " << value;
    switch (m_tempType) {
    case TEMP_EXTRUDER_L:
        m_serial->setRightNozzleTemp(value);
        break;
    case TEMP_PLATFORM:
        m_serial->setPlatformHeat(value);
        break;
    case TEMP_EXTRUDER_R:
        m_serial->setLeftNozzleTemp(value);
        break;
    default:
        break;
    }
    disconnect(SetTempDialog::instSetTempDialog, SIGNAL(sig_sendValue(int)), this, SLOT(getTempValue(int)));
}

void Print::saveExcludeObjectsToRecovery()
{
    if (!m_serial) {
        return;
    }
    QStringList names;
    for (int i = 0; i < m_excludeList.size(); ++i) {
        if (!m_excludeList.at(i).flag10) {
            continue;
        }
        QString name = QString().fromStdString(m_excludeList.at(i).name).trimmed();
        if (name.isEmpty() || name.contains(",") || name.contains("\r") || name.contains("\n")) {
#line 3567 "../source/UI/print.cpp"
            qWarning() << __FUNCTION__ << __LINE__ << " invalid exclude object name: " << name;
            continue;
        }
        names.append(name);
    }
    m_serial->setRecoveryExcludeObjects(names.join(","));
#line 3573 "../source/UI/print.cpp"
    qDebug() << __FUNCTION__ << __LINE__ << " dumpExcludeObjects: " << names.join(",");
}

void Print::restoreRecoveryExcludeObjects()
{
    if (!m_serial) {
        return;
    }
    QString raw = m_serial->getRecoveryExcludeObjects();
    if (raw.trimmed().isEmpty()) {
#line 3584 "../source/UI/print.cpp"
        qDebug() << __FUNCTION__ << __LINE__ << " no exclude object record";
        return;
    }
    QStringList names = raw.split(",", QString::KeepEmptyParts, Qt::CaseSensitive);
    int restoreCount = 0;
    for (int i = 0; i < names.size(); ++i) {
        QString name = names.at(i).trimmed();
        if (name.isEmpty()) {
            continue;
        }
        bool found = false;
        for (int j = 0; j < m_excludeList.size(); ++j) {
            if (QString().fromStdString(m_excludeList.at(j).name).trimmed() == name) {
                EXCLUDE_OBJECT obj = m_excludeList.at(j);
                obj.flag04 = true;
                m_excludeList[j] = obj;
                ++restoreCount;
                found = true;
                break;
            }
        }
        if (!found) {
#line 3607 "../source/UI/print.cpp"
            qWarning() << __FUNCTION__ << __LINE__ << " exclude object not found: " << name;
        }
    }
    if (restoreCount > 0) {
        m_hasRecoveryExclude = true;
    }
#line 3614 "../source/UI/print.cpp"
    qDebug() << __FUNCTION__ << __LINE__ << " restoreCount: " << restoreCount;
}

void Print::homeGcodeLoadedDoRecoveryExclude()
{
    if (!m_hasRecoveryExclude)
        return;
    m_hasRecoveryExclude = false;
    updateExcludeList(m_excludeList);
    qDebug() << __FUNCTION__ << 2525 << " recovery exclude objects resent";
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
    const int count = objects.size();
    if (count == 0) {
        return;
    }

    std::vector<std::string> names;
    for (int index = 0; index < count; ++index) {
        names.push_back(objects[index].asString());
        qDebug() << __func__ << "exclude object: "
                 << QString::fromStdString(objects[index].asString());
    }

    for (int index = 0; index < m_excludeList.size(); ++index) {
        std::string name = m_excludeList.at(index).name;
        bool found = false;
        for (unsigned j = 0; j < names.size(); ++j) {
            if (name == names[j]) { found = true; break; }
        }
        if (!found) continue;
        if (m_excludeList.at(index).flag10) continue;
                EXCLUDE_OBJECT excluded;
                excluded.flag04 = true;
                excluded.fields = m_excludeList.at(index).fields;
                excluded.name = name;
                excluded.flag10 = true;
                excluded.path = m_excludeList.at(index).path;
                m_excludeList.removeAt(index);
                m_excludeList.insert(index, excluded);
                QString command = "EXCLUDE_OBJECT NAME=" + QString::fromStdString(name);
                m_serial->sendGcodeCmd(command, true, API_TYPE_0, false, false);
                qDebug() << "../source/UI/print.cpp" << __func__
                            << "exclude gcode sent: " << command;
    }

    saveExcludeObjectsToRecovery();
    ui->btn_d0->setStyleSheet("QToolButton{\nbackground-image: url(:/res/icon/dump/buildDump_c.png);\nborder:none;\n}");
    if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_appClient) {
        MainWindow::instMainWindow->m_appClient->appFastUpdateStatus();
    }
}



// Draft for 0x0013ce6c (_ZN5Print20get13thPointFromFileERKSs)
// ADDRESS: FIRMWAREEXE 0x0013ce6c
// SYMBOL: _ZN5Print20get13thPointFromFileERKSs
double Print::get13thPointFromFile(const std::string &path)
{
    std::vector<std::string> lines;
    std::ifstream file(path);
    if (!file.is_open()) {
        qDebug() << __func__ << "not open file: " << QString::fromStdString(path);
        return std::numeric_limits<double>::quiet_NaN();
    }

    std::string line;
    while (std::getline(file, line))
        lines.push_back(line);
    file.close();

    std::vector<double> points;
    bool inMesh = false;
    bool inPoints = false;
    for (const std::string &raw : lines) {
        const std::string trimmed = trim(raw);
        qDebug() << __func__ << "trimmedLine:" << QString::fromStdString(trimmed);
        if (trimmed.empty())
            continue;

        std::string text = removeCommentPrefix(trimmed);
        qDebug() << __func__ << "trimmedLine:" << QString::fromStdString(text);
        if (text == "[bed_mesh MESH_DATA]") {
            qDebug() << __func__ << "find bed_mesh ok:";
            inMesh = true;
            continue;
        }
        if (inMesh && !text.empty() && text.front() == '[' && text.back() == ']') {
            qDebug() << __func__ << "exit bed_mesh:";
            break;
        }
        if (!inMesh)
            continue;
        if (text.substr(0, 6) == "points") {
            std::cout << "找到 points 字段" << std::endl;
            qDebug() << __func__ << "find points:";
            const std::string::size_type colon = text.find(':');
            if (colon != std::string::npos) {
                std::string values = trim(text.substr(colon + 1));
                for (char &ch : values) {
                    if (ch == ',')
                        ch = ' ';
                }
                std::istringstream stream(values);
                double value;
                while (stream >> value) {
                    points.push_back(value);
                    qDebug() << __func__ << "val:" << value;
                }
            }
            inPoints = true;
            continue;
        } else if (inPoints) {
            std::string values = removeCommentPrefix(trimmed);
            for (char &ch : values) {
                if (ch == ',')
                    ch = ' ';
            }
            std::istringstream stream(values);
            double value;
            while (stream >> value)
                points.push_back(value);
            if (text.substr(0, 7) == "x_count" || text.substr(0, 7) == "y_count") {
                qDebug() << __func__ << "points end";
                inPoints = false;
            }
        }
    }
    qDebug() << __func__ << "getLevel13thPoint points nums:" << points.size();
    return points.size() >= 13 ? points[12] : std::numeric_limits<double>::quiet_NaN();
}


static inline bool probeFailed(const QString &response)
{
    return response.contains("No trigger")
        || response.contains("Probe triggered prior to movement")
        || response.contains("Endstop x still triggered")
        || response.contains("Endstop y still triggered")
        || response.contains("Endstop z still triggered")
        || response.contains("!!");
}

// Draft for 0x0013dd20
void Print::checkZ()
{
    m_probeDone = false;
    m_probeActive = true;
    if (m_ab) {
        return;
    }
    m_serial->setPlatformHeat(m_pauseBedTemp);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    sleep(1);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
        if (m_ab) {
            return;
        }
    }
    m_serial->setRightNozzleTemp(m_pauseNozzleTemp);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
        if (m_ab) {
            return;
        }
    }
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    const bool pinReady = m_serial->checkLevelPinStatus();
    qDebug() << __func__ << "checkLevelPinStatus:" << pinReady;
    if (!pinReady) {
        return;
    }
    const QString probe = m_serial->cmdProbeCalibration();
    if (probe.contains("No trigger") ||
        probe.contains("Probe triggered prior to movement") ||
        probe.contains("Endstop x still triggered") ||
        probe.contains("Endstop y still triggered") ||
        probe.contains("Endstop z still triggered") ||
        probe.contains("!!")) {
        return;
    }
    do {
        sleep(1);
    } while (!m_probeDone);
    m_probeDone = false;
    m_probeActive = false;
    qDebug() << __func__ << "probe calibrate z: " << m_probeZ;
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
    if (m_ab) {
        return;
    }
    m_serial->sendGcodeCmd("M106 P0 S255", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_TYPE_0, false, false);
    const float cleaningZ = m_probeZ + 0.15;
    m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(cleaningZ) + " F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z" + QString().number(static_cast<float>(cleaningZ - 0.1)) + " F3000", true, API_TYPE_0, false, false);
    m_serial->setRightNozzleTemp(140);
    sleep(2);
    do {
        if (m_serial->waitArriveTemperature(false, true, false)) {
            m_serial->sendGcodeCmd("M106 S0", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 X0 Y0 F30000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            if (!m_ab) {
                m_probeActive = true;
                bool pin = m_serial->checkLevelPinStatus();
                if (pin) {
                    const QString secondProbe = m_serial->cmdProbeCalibration();
                    if (secondProbe.contains("No trigger") ||
                        secondProbe.contains("Probe triggered prior to movement") ||
                        secondProbe.contains("Endstop x still triggered") ||
                        secondProbe.contains("Endstop y still triggered") ||
                        secondProbe.contains("Endstop z still triggered") ||
                        QBool(secondProbe.indexOf("!!") != -1)) {
                        return;
                    }
                    do {
                        sleep(1);
                    } while (!m_probeDone);
                    m_probeDone = false;
                    m_probeActive = false;
                    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
                    float savedZ = getConfigFile()->configFile()->getLevelPrintPointZ();
                    if (getConfigFile()->configFile()->getCheckZFrist()) {
                        std::string cfgPath = "/opt/config/printer.cfg";
                        savedZ = get13thPointFromFile(cfgPath) - 0.25;
                        if (std::isnan(savedZ)) {
                            return;
                        }
                    }
                    const float diff = m_probeZ - savedZ;
                    qDebug() << __func__ << "probe calibrate z: " << m_probeZ << "diffZ:" << diff << "saveZ:" << savedZ;
                    if (diff <= 2.0f && diff >= -0.5f) {
                        m_serial->setAsynGcodeAdjustZ("SET_GCODE_OFFSET Z=" + QString().number(diff, 'f', 3) + " MOVE=1");
                    }
                }
            }
            break;
        }
        sleep(1);
    } while (!m_ab);
}


void Print::endUncompress(int ret)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    emit sig_endUncompress(ret);
}








// CONTEXT-ONLY (0x0013eb80 _ZN5Print18saveLevelPrintDataEv)
void *pthreadUncompressPrint(void *arg)
{
    Print *p = static_cast<Print *>(arg);
    p->endUncompress(p->do3MfPrintFile());
    return 0;
}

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
// Draft for 0x0013f76c
void Print::doPreparation()
{
    QString response;
    m_s24 = "";
    m_preparationFailed = false;
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    int homeAttempt = 0;
    do {
        homeAttempt++;
        m_serial->homeManager(true, true, true);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        sleep(2);
        if (MainWindow::instMainWindow->getHomeCompleted())
            break;
    } while (homeAttempt < 5);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=1800", true, API_TYPE_0, false, false);
    if (m_recovery) {
        if (m_levelRecovery) {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        } else {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=MESH_DATA", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        }
        return;
    }
    if (m_localPrint) {
        sleep(2);
    if (!m_serial->getHomedStatus()) {
        m_serial->homeManager(true, true, true);
    }
    m_probeDone = false;
    m_probeActive = true;
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }
    if (m_bedTarget < 60) {
        m_serial->setPlatformHeat(60);
    } else {
        m_serial->setPlatformHeat(m_bedTarget);
    }
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
    }
    m_serial->setRightNozzleTemp(m_nozzleTarget);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
    }
    if (!m_serial->checkLevelPinStatus()) {
        m_s24 = tr("Level probe can not clear.\nPlease check the level probe.");
        goto preparationFailed;
    }
    sleep(1);
    response = m_serial->cmdProbeCalibration();
    if (response.contains("No trigger")) {
        m_s24 = tr("No trigger on probe.\nplease check level sensor.");
        goto preparationFailed;
    }
    if (response.contains("Probe triggered prior to movement")) {
        m_s24 = tr("Probe triggered prior to movement.\nplease check level sensor.");
        goto preparationFailed;
    }
    if (response.contains("Endstop x still triggered")) {
        m_s24 = tr("Endstop x still triggered after retract.");
        goto preparationFailed;
    }
    if (response.contains("Endstop y still triggered")) {
        m_s24 = tr("Endstop y still triggered after retract.");
        goto preparationFailed;
    }
    if (response.contains("Endstop z still triggered")) {
        m_s24 = tr("Endstop z still triggered after retract.");
        goto preparationFailed;
    }
    if (response.contains("!!")) {
        m_s24 = tr("No trigger on probe.\nplease check level sensor.");
        goto preparationFailed;
    }

    do {
        sleep(1);
    } while (!m_probeDone);
    m_probeDone = false;
    m_probeActive = false;
    qDebug() << __func__ << "probe calibrate z: " << m_probeZ;
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }

    m_serial->sendGcodeCmd("M106 P0 S255", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_TYPE_0, false, false);
    {
        const float probeHeight = m_probeZ + 0.15;
        m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(probeHeight) + " F3000",
                               true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X20 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_TYPE_0, false, false);
        const float finishHeight = probeHeight - 0.1;
        m_serial->sendGcodeCmd("G1 Z" + QString().number(finishHeight) + " F3000",
                               true, API_TYPE_0, false, false);
    }
    m_serial->setRightNozzleTemp(120);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
        if (m_cancelPreparation) {
            break;
        }
    }
    sleep(1);
    if (m_cancelPreparation) {
        goto preparationFailed;
    }

    int attempt = 0;
    do {
        m_meshRow = 0;
        m_meshColumn = 0;
        for (int i = 0; i < 25; ++i) {
            m_mesh[i][0] = 0;
            m_mesh[i][1] = 0;
            m_mesh[i][2] = 0;
        }
        m_serial->sendGcodeCmd("G1 X-20 Y107 F1200", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
        if (!m_serial->checkLevelPinStatus()) {
            m_s24 = tr("Level probe can not clear.\nPlease check the level probe.");
            goto preparationFailed;
        }
        system("echo 3 > /proc/sys/vm/drop_caches");
        sleep(3);
        response = m_serial->cmdBedCalibration();
        if (response.contains("No trigger")) {
            m_s24 = tr("No trigger on probe.\nplease check level sensor.");
            goto preparationFailed;
        }
        if (response.contains("Probe triggered prior to movement")) {
            m_s24 = tr("Probe triggered prior to movement.\nplease check level sensor.");
            goto preparationFailed;
        }
        if (response.contains("!!")) {
            m_s24 = tr("No trigger on probe.\nplease check level sensor.");
            goto preparationFailed;
        }
        if (m_cancelPreparation) {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            goto preparationFailed;
        }

        float heights[25] = {};
        for (int i = 0; i < 25; ++i) {
            heights[i] = (m_mesh[i][0] + m_mesh[i][1] + m_mesh[i][2]) / 3.0f;
            qDebug() << __func__ << "value: " << heights[i];
        }
        QString meshOutput = m_serial->sendGcodeCmd("BED_MESH_OUTPUT PGP=0", true, API_TYPE_0, false, false);
        qDebug() << __func__ << "mesh_output: " << meshOutput;
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 25 - i - 1; ++j) {
                if (heights[j] > heights[j + 1]) {
                    float tmp = heights[j];
                    heights[j] = heights[j + 1];
                    heights[j + 1] = tmp;
                }
            }
        }
        if (heights[0] > 4.0f || heights[24] - heights[0] > 4.0f) {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            if (attempt == 4) {
                m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=MESH_DATA", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("M106 P0 S0", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("G1 Z5 F800", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("G1 X100 Y105 F6000", true, API_TYPE_0, false, false);
                m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
                m_levelComplete = false;
                return;
            }
            attempt++;
            continue;
        } else {
            m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            saveLevelPrintData();
            m_serial->sendGcodeCmd("M106 P0 S0", true, API_TYPE_0, false, false);
            m_levelComplete = true;
            m_serial->sendGcodeCmd("G1 Z5 F800", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 X100 Y105 F6000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            return;
        }
        attempt++;
    } while (attempt < 5);
    return;
    } else {
        checkZ();
        m_serial->sendGcodeCmd("G1 X110 Y110 F6000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("BED_MESH_PROFILE LOAD=MESH_DATA", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 Z50 F3000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        m_levelComplete = false;
        if (m_cancelPreparation) {
            goto preparationFailed;
        }
        return;
    }
preparationFailed:
    m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
    m_serial->setPlatformHeat(0);
    m_serial->setRightNozzleTemp(0);
    m_serial->sendGcodeCmd("M106 S0 T0", true, API_TYPE_0, false, false);
    m_preparationFailed = true;
}


void *pthreadPreparation(void *arg)
{
    Print *p = static_cast<Print *>(arg);
    p->doPreparation();
    p->sig_preparationFinished();
    return 0;
}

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
void Print::clearLevelPrintData()
{
    m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
    qDebug() << __FUNCTION__ << "m_isRecovery: " << m_isRecovery << "m_9b:" << m_9b;
    if (m_isRecovery && m_9b) {
        deleteLevelPrintData();
    }
    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }
}

void Print::homePrintHappendError()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    clearLevelPrintData();
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzerPlay::getInstance("pwm6")->start();
        buzzerPlay::getInstance("pwm6")->play(buzzerPlay::TUNE_1);
    }
    setMainWindowButtonEnable(true, true, true, true, true, true);
    MainWindow::instMainWindow->m_flashClient->doCmdCancel();
    MainWindow::instMainWindow->m_polarClient->sendCancelStatus();
    MainWindow::instMainWindow->setPrinterStatusManager(PRINTER_STATUS_3);
    MainWindow::instMainWindow->resetIsError();
    m_printStatus = Print_State_None;
    m_flag_64 = false;
    m_prepared = false;
    MainWindow::instMainWindow->setExtruderType(EXTRUDER_1);
    close();
}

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




void Print::slot_preparationFinished()
{
    if (m_isCanceled) {
        m_serial->sendGcodeCmd("G1 Z200 F2000");
        homePrintCancel();
        return;
    }
    if (m_isPrepError) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, QString(m_s24), ConfirmDialog::tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        close();
        return;
    }
    QTimer::singleShot(10, this, SLOT(preHeatingPrint()));
}

void Print::preHeatingPrintDo()
{
    closeDataWidget();
    m_int114 = 1;
    if (m_isCanceled) {
        m_serial->sendGcodeCmd("G1 Z200 F2000", true, API_TYPE_0, false, false);
        homePrintCancel();
        return;
    }
    if (m_serial->getBedRealTemp() - m_serial->getBedTargetTemp() >= 10.0f) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=1", true, API_TYPE_0, false, false);
        m_flagAA = true;
    }
    if (m_isHeatBed) {
        ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step4_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    } else {
        ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;");
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    }
    m_prepared = true;
}

void Print::on_dataCancel_clicked()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    m_dataCancel = true;
    homePrintCancel();
}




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
            OneLableDialog::instOneLableDialog = new OneLableDialog(tr("Cancel printing..."), 0);
        }
        OneLableDialog::instOneLableDialog->setVisible(true);
        qDebug() << QString("../source/UI/print.cpp") << __FUNCTION__ << "!readyWork";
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
    if (!OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog = new OneLableDialog(tr("Cancel printing..."), 0);
    } else {
        OneLableDialog::instOneLableDialog->setLabelText(msg);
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
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "action: " << QString().fromStdString(action);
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
                Icon_Type_1, QString(msg), SelectDialog::staticMetaObject.tr("Yes", 0),
                SelectDialog::staticMetaObject.tr("No", 0), nullptr);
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
                OneLableDialog::instOneLableDialog = new OneLableDialog(tr("Cancel printing..."), 0);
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
                Icon_Type_1, QString(msg), SelectDialog::staticMetaObject.tr("Yes", 0),
                SelectDialog::staticMetaObject.tr("No", 0), nullptr);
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
void Print::getPrintFileDetailMsg(QString filePath)
{
    const QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    qDebug() << __func__ << "realPrintFile: " << filePath << " platerID:" << m_platerId;
    system("rm /data/*.bmp");
    getConfigFile()->configFile()->updateFileModifyTime(m_printFilePath.toStdString());

    QString previewPath;
    if (suffix == "3mf") {
        ui->thumbnail->setPixmap(QPixmap(m_file5c).scaled(ui->thumbnail->width(), ui->thumbnail->height(), Qt::KeepAspectRatio));
        previewPath = "/data/" + QFileInfo(m_printFilePath).completeBaseName().trimmed() + ".bmp";
        const QFileInfo thumbnailInfo(m_file5c);
        qDebug() << __func__ << "3mf thumbnail source:" << m_file5c
                 << "exists:" << thumbnailInfo.exists() << "size:" << thumbnailInfo.size();
        const QImage image(m_file5c);
        qDebug() << __func__ << "3mf thumbnail image isNull:" << image.isNull();
        const bool saved = image.save(previewPath, "BMP");
        const QFileInfo previewInfo(previewPath);
        qDebug() << __func__ << "3mf thumbnail save bmp result:" << saved
                 << "exists:" << previewInfo.exists() << "size:" << previewInfo.size();
        if (!saved || !previewInfo.exists() || previewInfo.size() <= 0)
            qCritical() << __func__ << "3mf thumbnail bmp save check failed:" << previewPath;
        sync();
    } else {
        const QPixmap image = readFileGetPixmap(filePath, ui->thumbnail->width(), ui->thumbnail->height(), true);
        previewPath = "/data/" + QFileInfo(m_printFilePath).completeBaseName().trimmed() + ".bmp";
        if (!image.isNull()) {
            ui->thumbnail->setPixmap(image.scaled(ui->thumbnail->width(), ui->thumbnail->height(), Qt::KeepAspectRatio));
            image.save(previewPath);
        } else {
            ui->thumbnail->setPixmap(QPixmap(ICON_PATH + "G_File.png").scaled(ui->thumbnail->width(), ui->thumbnail->height(), Qt::KeepAspectRatio));
            QFile f; f.copy(ICON_PATH + "G_File.bmp", previewPath);
        }
        sync();
    }

    if (m_isLocal) {
        if (m_isRecovery) {
            PrintContinueConfig saved;
            PowerSavingModeFile().getPowerSavingMode(saved);
            MainWindow::instMainWindow->m_appClient->setJobID(saved.appJobId.toStdString());
            MainWindow::instMainWindow->m_appClient->setRecoveryThum(saved.appThum);
        } else {
            MainWindow::instMainWindow->m_appClient->setLocalPrintId(previewPath, QFileInfo(m_printFilePath).fileName());
        }
    }

    m_filamentWeight = 0;
    m_progress = 0;
    m_layerHeight = 0;
    m_pauseBedTemp = 0;
    m_pauseNozzleTemp = 0;
    m_totalTime = 0;
    m_fieldD4 = 0;
    m_sdc = "0";
    m_s108 = "None";
    m_filamentType = "None";
    m_totalLayers = 0;
    m_a9 = false;
    QString line = "";
    m_excludeList.clear();
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    if (suffix == "gx" || suffix == "g3drem") {
        int headerSize = 60;
        char header[headerSize];
        if (static_cast<int>(file.read(header, headerSize)) >= headerSize) {
            uint32_t *hdr = reinterpret_cast<uint32_t *>(header);
            m_totalTime = hdr[7];
            m_filamentLength = static_cast<float>(hdr[8]);
            file.seek(static_cast<int32_t>(hdr[6]));
        }
    }

    int lines = 0;
    bool hasBed = false;
    bool hasRight = false;
    bool hasLeft = false;
    bool hasChamber = false;
    while (!file.atEnd()) {
        line = file.readLine().trimmed();
        ++lines;
        if (line.mid(0, 1) == ";") {
        }
        if (line.contains("EXCLUDE_OBJECT_DEFINE")) {
            EXCLUDE_OBJECT entry;
            entry.fields.f08 = 0;
            entry.fields.f0c = 0;
            const int name = line.indexOf("NAME=");
            const int center = line.indexOf("CENTER=");
            const int polygon = line.indexOf("POLYGON=");
            const QString objectName = line.mid(name + 5, center - name - 6).trimmed();
            const QString objectCenter = line.mid(center + 7, polygon - center - 7).trimmed();
            const QString objectPolygon = line.mid(polygon + 8, line.size() - polygon - 7).trimmed();
            qDebug() << " name: " << objectName;
            qDebug() << " center: " << objectCenter;
            qDebug() << " polygon: " << objectPolygon;
            entry.name = objectName.toStdString();
            entry.flag04 = false;
            entry.flag10 = false;
            entry.fields.f08 = 0;
            entry.fields.f0c = 0;
            entry.path = objectPolygon.toStdString();
            m_excludeList.append(entry);
            continue;
        }
        if ((line.contains("M104") || line.contains("M109")) && line.mid(0, 1) != ";") {
            qDebug() << "../source/UI/print.cpp" << __func__ << "M104/M109 =" << line;
            const int temperature = ParseXYZEFField(line, "S").toInt();
            if (line.contains("T1")) {
                if (hasLeft)
                    continue;
                m_ec = temperature;
                if (m_ec < 0) m_ec = 0;
                if (m_ec > 280) m_ec = 280;
                if (m_ec != 0) hasLeft = true;
            } else {
                if (hasRight)
                    continue;
                m_pauseNozzleTemp = temperature;
                if (m_pauseNozzleTemp < 0) m_pauseNozzleTemp = 0;
                if (m_pauseNozzleTemp > 280) m_pauseNozzleTemp = 280;
                if (m_pauseNozzleTemp != 0) hasRight = true;
            }
        }
        if ((line.contains("M140") || line.contains("M190")) && !hasBed && line.mid(0, 1) != ";") {
            int bedTemp = ParseXYZEFField(line, "S").toInt();
            if (bedTemp < 0) {
                m_pauseBedTemp = 0;
            } else if (bedTemp > 110) {
                m_pauseBedTemp = 110;
                hasBed = true;
            } else {
                m_pauseBedTemp = bedTemp;
                if (bedTemp != 0) hasBed = true;
            }
        }
        if (line.contains("M141") && !hasChamber && line.mid(0, 1) != ";") {
            int chamberTemp = ParseXYZEFField(line, "S").toInt();
            if (chamberTemp < 0) {
                m_f4 = 0;
            } else if (chamberTemp > 70) {
                m_f4 = 70;
                hasChamber = true;
            } else {
                m_f4 = chamberTemp;
                if (chamberTemp != 0) hasChamber = true;
            }
        }
        if (line.contains(";right_extruder_material:", Qt::CaseInsensitive) && !line.contains("start gcode", Qt::CaseInsensitive))
            m_filamentType = line.mid(line.indexOf(':') + 1, line.size() - line.indexOf(':') - 1).trimmed();

        if (line.contains(";layer_count:", Qt::CaseInsensitive) || line.contains("total layer number:", Qt::CaseInsensitive)) {
            m_totalLayers = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();
            ui->labelLayerTotal->setText("0/" + QString().number(m_totalLayers));
        }
        if (line.contains(";layer_height:", Qt::CaseInsensitive) || line.contains(";HEIGHT:", Qt::CaseInsensitive)) {
            m_layerHeight = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            m_serial->setLayerHeight(m_layerHeight);
        }
        if (line.contains("; layer_height =", Qt::CaseInsensitive)) {
            m_layerHeight = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            m_serial->setLayerHeight(m_layerHeight);
        }
        if (line.contains(";fill_density:", Qt::CaseInsensitive))
            m_sdc = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
        if (line.contains("; sparse_infill_density", Qt::CaseInsensitive))
            m_sdc = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();

        if (line.contains("; filament used [mm]", Qt::CaseInsensitive)) {
            const QString value = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (value.contains(',')) {
                const QStringList parts = value.split(',');
                float total = 0.0f;
                for (int index = 0; index < parts.size(); ++index)
                    total += parts.at(index).trimmed().toFloat();
                m_filamentLength = total;
            } else {
                m_filamentLength = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            }
        }
        if (line.contains("; filament used [g]", Qt::CaseInsensitive)) {
            qDebug() << "../source/UI/print.cpp" << __func__ << " [g]: " << line;
            const QString value = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (value.contains(',')) {
                const QStringList parts = value.split(',');
                float total = 0.0f;
                for (int index = 0; index < parts.size(); ++index)
                    total += parts.at(index).trimmed().toFloat();
                m_filamentWeight = total;
            } else {
                m_filamentWeight = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            }
            qDebug() << "../source/UI/print.cpp" << __func__ << "materialWeight [g]: " << m_filamentWeight;
        }
        if (line.contains("estimated printing time", Qt::CaseInsensitive) || line.contains("total estimated time", Qt::CaseInsensitive)) {
            QString duration;
            if (line.contains("estimated printing time", Qt::CaseInsensitive))
                duration = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (line.contains("total estimated time", Qt::CaseInsensitive)) {
                duration = line.mid(line.indexOf("total"), line.size() - line.indexOf("total"));
                duration = duration.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            }
            qDebug() << "printing time: " << duration;
            int hours = 0;
            int minutes = 0;
            int seconds = 0;
            int days = 0;
            const QStringList timeParts = duration.split(" ");
            for (int ti = 0; ti < timeParts.size(); ++ti) {
                if (timeParts.at(ti).contains("d"))
                    days = QString(timeParts.at(ti)).replace("d", "").trimmed().toInt();
                if (timeParts.at(ti).contains("h"))
                    hours = QString(timeParts.at(ti)).replace("h", "").trimmed().toInt();
                if (timeParts.at(ti).contains("m"))
                    minutes = QString(timeParts.at(ti)).replace("m", "").trimmed().toInt();
                if (timeParts.at(ti).contains("s"))
                    seconds = QString(timeParts.at(ti)).replace("s", "").trimmed().toInt();
            }
            int dSec = days * 86400;
            int hSec = hours * 3600;
            int mSec = minutes * 60;
            m_totalTime = dSec + hSec + mSec + seconds;
        }

        if (line.contains("M118") && line.contains("X") && line.contains("Y") && line.contains("Z")) {
            const float x = ParseXYZEFField(line, "X").toFloat();
            const float y = ParseXYZEFField(line, "Y").toFloat();
            const float z = ParseXYZEFField(line, "Z").toFloat();
            if (x > 110.2 || x < -110.2 || y > 110.2 || y < -110.2 || z > 220.2)
                m_a9 = true;
        }
        if (line.contains("Q603")) {
            const float minX = ParseXYZEFField(line, "MINX").toFloat();
            const float maxX = ParseXYZEFField(line, "MAXX").toFloat();
            const float minY = ParseXYZEFField(line, "MINY").toFloat();
            const float maxY = ParseXYZEFField(line, "MAXY").toFloat();
            const float z = ParseXYZEFField(line, "Z").toFloat();
            if (maxX > 110.2 || minX < -110.2 || maxY > 110.2 || minY < -110.2 || z > 220.2)
                m_a9 = true;
        }
        if (lines > 5000) {
            if (m_pauseNozzleTemp == 0) {
                if (lines > 10000) {
                    file.close();
                    break;
                }
            } else {
                file.close();
                break;
            }
        }
    }
    file.close();
    sync();

    if (m_isRecovery)
        restoreRecoveryExcludeObjects();
    else
        m_hasRecoveryExclude = false;

    ui->labelFill->setText(m_sdc);
    QString materialText;
    QString filamentName = m_filamentType;
    QFontMetrics materialMetrics(ui->labelFilamentType->font());
    materialText = materialMetrics.elidedText(filamentName, Qt::ElideRight,
                                              ui->labelFilamentType->width());
    ui->labelFilamentType->setText(materialText);
    if (m_totalTime == 0)
        m_showRemaining = false;
    else
        m_showRemaining = true;
    MainWindow::instMainWindow->setprintFileIsGxFile(m_showRemaining);
    MainWindow::instMainWindow->setPrintTimeUsed(m_totalTime);
    const QFileInfo sourceInfo(m_printFilePath);
    QFontMetrics nameMetrics(ui->fileName->font());
    const QString displayedName = nameMetrics.elidedText(sourceInfo.fileName(), Qt::ElideRight,
                                                         ui->fileName->width());
    ui->fileName->setText(displayedName);
    ui->framePrePrint->hide();
    ui->framePrint->show();
    ui->widgetAllPrint->show();
    ui->widgetCalData->hide();

    PrintSetInfo info;
    info.m_s0 = sourceInfo.fileName().toStdString();
    info.m_progress = 0;
    info.m_f1c = m_sdc.replace("%", "").toInt();
    info.m_f10 = m_totalLayers;
    info.m_f2c = m_filamentWeight;
    info.m_zOffset = m_zOffset;
    info.m_f14 = 0;
    info.m_layer = 0;
    info.m_chamberFan = 0;
    info.m_f28 = 0;
    info.m_f18 = 100;
    info.m_s1 = m_filamentType.toStdString();
    info.m_s2.assign("");
    setPrintSetInfo(info);
    update();
    if (m_a9)
        homePrintCancel();
    else
        QTimer::singleShot(2000, this, SLOT(preStartPrint()));
    MainWindow::instMainWindow->mainUploadFileList();
}

void Print::initWidget()
{
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    QString temp;
    if (suffix == "3mf") {
        startPthreadUncompress();
        return;
    }
    temp = m_printFilePath;
    getPrintFileDetailMsg(temp);
}








void Print::doPrintFileDetailMsg()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    QString filePath = m_printFilePath;
    getPrintFileDetailMsg(filePath);
}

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
    if (m_excludeList.size() > 1) {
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


void Print::completeDialogNext()
{
    continuePrint();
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


// sa(offsetof(Print, m_serial) == 0x60, "m_serial");
// sa(offsetof(Print, m_startMutex) == 0x68, "m_startMutex");
// sa(offsetof(Print, m_qtMutex) == 0x80, "m_qtMutex");
// sa(offsetof(Print, m_isHeatBed) == 0x98, "m_isHeatBed");
// sa(offsetof(Print, m_step) == 0xa0, "m_step");
// sa(offsetof(Print, m_tvocMovie) == 0xb0, "m_tvocMovie");
// sa(offsetof(Print, m_buildTime) == 0xc4, "m_buildTime");
// sa(offsetof(Print, m_layerHeight) == 0xd0, "m_layerHeight");
// sa(offsetof(Print, m_showRemaining) == 0xfc, "m_showRemaining");
// sa(offsetof(Print, m_progress) == 0x100, "m_progress");
// sa(offsetof(Print, m_printState) == 0x110, "m_printState");
// sa(offsetof(Print, m_meshRow) == 0x3cc, "m_meshRow");
// sa(offsetof(Print, m_chamberFan) == 0x3e4, "m_chamberFan");
// sa(offsetof(Print, m_printSetInfo) == 0x3ec, "m_printSetInfo");
// sa(offsetof(Print, m_excludeList) == 0x424, "m_excludeList");
// sa(offsetof(Print, m_hasRecoveryExclude) == 0x428, "m_hasRecoveryExclude");
// sa(offsetof(MainWindow, m_appClient) == 0x144, "m_appClient");
// sa(offsetof(MainWindow, m_flashClient) == 0x2e0, "m_flashClient");

static_assert(sizeof(ffsdk::Mutex) == 0x18, "Mutex");
static_assert(sizeof(FanRunInfo) == 0x24, "FanRunInfo");
static_assert(__builtin_offsetof(Print, m_serial) == 0x60, "m_serial");
static_assert(__builtin_offsetof(Print, m_startMutex) == 0x68, "m_startMutex");
static_assert(__builtin_offsetof(Print, m_qtMutex) == 0x80, "m_qtMutex");
static_assert(__builtin_offsetof(Print, m_isHeatBed) == 0x98, "m_isHeatBed");
static_assert(__builtin_offsetof(Print, m_step) == 0xa0, "m_step");
static_assert(__builtin_offsetof(Print, m_tvocMovie) == 0xb0, "m_tvocMovie");
static_assert(__builtin_offsetof(Print, m_buildTime) == 0xc4, "m_buildTime");
static_assert(__builtin_offsetof(Print, m_layerHeight) == 0xd0, "m_layerHeight");
static_assert(__builtin_offsetof(Print, m_showRemaining) == 0xfc, "m_showRemaining");
static_assert(__builtin_offsetof(Print, m_progress) == 0x100, "m_progress");
static_assert(__builtin_offsetof(Print, m_printState) == 0x110, "m_printState");
static_assert(__builtin_offsetof(Print, m_meshRow) == 0x3cc, "m_meshRow");
static_assert(__builtin_offsetof(Print, m_chamberFan) == 0x3e4, "m_chamberFan");
static_assert(__builtin_offsetof(Print, m_printSetInfo) == 0x3ec, "m_printSetInfo");
static_assert(__builtin_offsetof(Print, m_excludeList) == 0x424, "m_excludeList");
static_assert(__builtin_offsetof(Print, m_hasRecoveryExclude) == 0x428, "m_hasRecoveryExclude");
static_assert(__builtin_offsetof(MainWindow, m_appClient) == 0x144, "m_appClient");
static_assert(__builtin_offsetof(MainWindow, m_flashClient) == 0x2e0, "m_flashClient");
