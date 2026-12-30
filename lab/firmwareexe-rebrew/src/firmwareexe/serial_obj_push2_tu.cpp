// Complete real-TU reconstruction draft for serialObject.cpp
#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <deque>
#include <fstream>
#include <memory>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>

static const char *__attribute__((used)) s_serial_obj_complete_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_1 = 1,
    API_TYPE_2 = 2,
    API_TYPE_3 = 3,
    API_TYPE_4 = 4,
    API_TYPE_5 = 5
};

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
    alignas(double) uint8_t data[0x18];

public:
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator[](const char *key);
    Value &operator[](int index);
    bool isObject() const;
    bool isArray() const;
    bool isMember(const char *key) const;
    unsigned int size() const;
    float asFloat() const;
    int asInt() const;
    bool asBool() const;
    std::string asString() const;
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

struct GXFileHeader {
    uint8_t pad00[0x18];
    int gcodeStart; // +0x18
    uint8_t pad1c[0x3c - 0x1c];
};

struct FanInfo {
    bool coolLeftFan;  // +0x00
    bool coolRightFan; // +0x01
    bool chamberFan;   // +0x02
    bool clearFan;     // +0x03
    bool b4;           // +0x04
    bool b5;           // +0x05
};

class FanRunInfo {
public:
    FanInfo *getFanInfo();
};

class ConfigData {
public:
    void setInternalFilter(bool val);
    void setExternalFilter(bool val);
    int getGuideStatus();
};

class ConfigFile {
public:
    ConfigData *configFile();
};

ConfigFile *getConfigFile();

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance();
};
} // namespace ffsdk


struct PrintContinueConfig;

class AppClient {
public:
    std::string getJobId();
    std::string getPrintThumUrl();
};

class PowerSavingFile {
public:
    void getPowerSavingMode(PrintContinueConfig &cfg);
    void setPowerSavingMode(const PrintContinueConfig &cfg);
};
PowerSavingFile *PowerSavingModeFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getBedRealTemp();
    QString getErrorCode();
    void setErrorCode(QString code);
    uint8_t pad_mw[0x150];
    AppClient *m_appClient;
};

class ClientAPI : public QObject {
public:
    ClientAPI();
    virtual ~ClientAPI();
    int clientOpen();
    void clientClose();
    int clientSend(std::string data);
    int clientRecv(std::string &data, int id, bool flag, int timeout);
    uint8_t pad[24];
};

class Serial {
public:
    Serial(const std::string &port, const std::string &frameEnd, const std::string &lineEnd);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Serial();
    int open();
    unsigned char pad04[0xac - 0x04];
};

struct PrintContinueConfig {
    QString status;              // +0x00 (+0xb4)
    QString file;                // +0x04 (+0xb8)
    QString currentPosition;     // +0x08 (+0xbc)
    QString previousPosition;    // +0x0c (+0xc0)
    int i0;                      // +0x10 (+0xc4)
    float i1;                    // +0x14 (+0xc8)
    float i2;                    // +0x18 (+0xcc)
    int speedPrinting;           // +0x1c (+0xd0)
    int nozzleTemperature;       // +0x20 (+0xd4)
    int targetNozzleTemperature; // +0x24 (+0xd8)
    int platformTemperature;     // +0x28 (+0xdc)
    int i6;                      // +0x2c (+0xe0)
    int i7;                      // +0x30 (+0xe4)
    QString sE8;                 // +0x34 (+0xe8)
    QString coolLeftFan;         // +0x38 (+0xec)
    QString coolRightFan;        // +0x3c (+0xf0)
    QString chamberFan;          // +0x40 (+0xf4)
    QString clearFan;            // +0x44 (+0xf8)
    QString zAdjustPrinting;     // +0x48 (+0xfc)
    int i8;                      // +0x4c (+0x100)
    QString s3;                  // +0x50 (+0x104)
    QString s4;                  // +0x54 (+0x108)
    QString extruderMode;        // +0x58 (+0x10c)
    QString s6;                  // +0x5c (+0x110)
    int filePosition;            // +0x60 (+0x114)
    int i10;                     // +0x64 (+0x118)
    QString excludeObjects;      // +0x68 (+0x11c)
};

struct VirtualSdcardInfo {
    bool paused;
    bool active;
    std::string state;
    float progress;
    int fileSize;
    int filePosition;
};

QString ParseXYZEFField(QString cmd, QString field);
void *pthreadM105(void *arg);
void *printPthread(void *arg);
void deleteLevelPrintData();

class SerialObject : public QObject {
    Q_OBJECT
public:
    static QString m_dev;

    QMutex m_recoveryMutex;             // +0x08
    QStringList m_list0c;               // +0x0c
    QStringList m_list10;               // +0x10
    bool m_b14;                         // +0x14
    bool m_b15;                         // +0x15
    bool m_b16;                         // +0x16
    bool m_b17;                         // +0x17
    bool m_b18;                         // +0x18
    bool m_canPoweroff;                 // +0x19
    uint8_t pad1a[2];                   // +0x1a
    QString m_str1c;                    // +0x1c
    int m_requestId;                    // +0x20
    QMutex m_commandMutex;              // +0x24
    QMutex m_temperatureMutex;          // +0x28
    QMutex m_mutex2c;                   // +0x2c
    QMutex m_waitTempMutex;             // +0x30
    QMutex m_e0Mutex;                   // +0x34
    QMutex m_homedMutex;                // +0x38
    QMutex m_printingMutex;             // +0x3c
    QMutex m_filamentLenMutex;          // +0x40
    QString m_temperatureStr;           // +0x44
    QString m_printFile;                // +0x48
    int m_recoveryPrintSize;            // +0x4c
    int m_i50;                          // +0x50
    float m_currentPrintFilamentLength; // +0x54
    QString m_str58;                    // +0x58
    bool m_printFlag;                   // +0x5c
    bool m_isLevelBeforePrint;          // +0x5d
    uint8_t pad5e[2];                   // +0x5e
    pthread_t m_realPthread;            // +0x60
    int m_recvId;                       // +0x64
    QMutex m_recvIdMutex;               // +0x68
    ClientAPI *m_clientApi;             // +0x6c
    bool m_hostHappendError;            // +0x70
    bool m_stopBuild;                   // +0x71
    bool m_buildPaused;                 // +0x72
    bool m_b73;                         // +0x73
    bool m_sendG28Status;               // +0x74
    bool m_saveConfig;                  // +0x75
    bool m_connectFlashPrint;           // +0x76
    bool m_isPrinting;                  // +0x77
    bool m_b78;                         // +0x78
    bool m_isE0Filament;                // +0x79
    bool m_rightFilamentDetect;         // +0x7a
    bool m_b7b;                         // +0x7b
    bool m_coolLeftFanEnabled;          // +0x7c
    bool m_coolRightFanEnabled;         // +0x7d
    bool m_chamberFanEnabled;           // +0x7e
    bool m_clearFanEnabled;             // +0x7f
    float m_coolRightFanValue;          // +0x80
    QMutex m_coolRightFanMutex;         // +0x84
    int m_realPrintSpeed;               // +0x88
    QMutex m_realPrintSpeedMutex;       // +0x8c
    float m_lastProgress;               // +0x90
    float m_filamentReported;           // +0x94
    float m_zRealValue;                 // +0x98
    float m_eRealValue;                 // +0x9c
    int m_ia0;                          // +0xa0
    int m_ia4;                          // +0xa4
    int m_ia8;                          // +0xa8
    uint8_t padac[4];                   // +0xac
    bool m_saveRecoveryConfig;          // +0xb0
    uint8_t padb1[3];                   // +0xb1
    PrintContinueConfig m_powerCfg;     // +0xb4 (108B -> +0x120)
    QMutex m_powerCfgMutex;             // +0x120
    QString m_powerStr;                 // +0x124
    int m_i128;                         // +0x128
    int m_i12c;                         // +0x12c
    int m_i130;                         // +0x130
    int m_i134;                         // +0x134
    int m_i138;                         // +0x138
    int m_filamentMisses;               // +0x13c
    int m_printFileTemperature;         // +0x140
    int m_i144;                         // +0x144
    int m_i148;                         // +0x148
    int m_i14c;                         // +0x14c
    int m_i150;                         // +0x150
    bool m_flag154;                     // +0x154
    bool m_b155;                        // +0x155
    bool m_b156;                        // +0x156
    bool m_b157;                        // +0x157
    int m_i158;                         // +0x158
    QString m_s15c;                     // +0x15c
    QString m_s160;                     // +0x160
    QString m_s164;                     // +0x164
    QString m_s168;                     // +0x168
    QString m_s16c;                     // +0x16c
    QString m_recoveryZ;                // +0x170
    bool m_b174;                        // +0x174
    bool m_b175;                        // +0x175
    bool m_b176;                        // +0x176
    bool m_b177;                        // +0x177
    bool m_b178;                        // +0x178
    bool m_b179;                        // +0x179
    uint8_t pad17a[2];                  // +0x17a
    QString m_s17c;                     // +0x17c
    QString m_s180;                     // +0x180
    QString m_s184;                     // +0x184
    QString m_s188;                     // +0x188
    QString m_s18c;                     // +0x18c
    QString m_s190;                     // +0x190
    bool m_flag194;                     // +0x194
    bool m_isCompletePrint;             // +0x195
    uint8_t pad196[2];                  // +0x196
    float m_nozzleRightRealTemp;        // +0x198
    float m_nozzleRightTargetTemp;      // +0x19c
    float m_bedRealTemp;                // +0x1a0
    float m_bedTargetTemp;              // +0x1a4
    float m_weightValue;                // +0x1a8
    float m_tvocValue;                  // +0x1ac
    bool m_flag1b0;                     // +0x1b0
    uint8_t pad1b1[3];                  // +0x1b1
    VirtualSdcardInfo m_vsInfo;         // +0x1b4
    QMutex m_vsMutex;                   // +0x1c8
    float m_rightFan;                   // +0x1cc
    float m_chamberFan;                 // +0x1d0
    bool m_b1d4;                        // +0x1d4
    uint8_t pad1d5[3];                  // +0x1d5
    int m_lastPrintSpeed;               // +0x1d8
    int m_i1dc;                         // +0x1dc
    float m_layerHeight;                // +0x1e0

    SerialObject();
    ~SerialObject();
    static SerialObject *getInstance(const QString &dev, int type);
    static ClientAPI *clientOpen();

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    void setHomedStatus(std::string status);
    void sendPrintPersent(float progress, bool printFlag);
    void coolRightFanValue(float speed);
    void setCoolRightFanValue(float value)
    {
        m_coolRightFanMutex.lock();
        m_coolRightFanValue = value;
        m_coolRightFanMutex.unlock();
    }
    void coolLeftFanValue(float val);
    void chamberFanValue(float val);
    void clearFanValue(float val);
    void powerOff();
    void printRealLayer(int layer);
    void filamentTotal(float length);
    void showSerialError(QString msg, QString code, bool show);
    bool checkResponseError(QString response);
    void bedMeshInfo(QString info);
    void sigApiResponse(QString response);
    void sigQueryResponse(QString response);
    void openRecoveryProgressDialog(int size);
    void closeRecoveryProgressDialog();

    void setE0Filament(bool flag);
    bool waitArriveTemperature(bool wait, bool checkNozzle, bool checkBed);
    void loadPowerCfgFile();
    void savePowerCfgFile();
    void clearRecoveryExcludeObjects();
    void powerSavingParamClear();
    void serialClose();
    Serial *serialOpen(const QString &port);
    void startM105();
    void startPrintPthread(QString file, bool printFlag, bool isLevelBeforePrint, int i50);
    void testReadPrint(QString fileName, bool flag);
    QString sendGcodeCmd(QString command, bool wait = true, APIType api = API_TYPE_0, bool = false, bool receiveFlag = false);
    void getVSInfoFilament(VirtualSdcardInfo &out);
    void pausePrintDo();
    void initPrinterFan();
    void setLeftNozzleTemp(int temp);
    bool checkLevelPinStatus();
    void openExternalLoopFan();
    void openInternalLoopFan();
    void closeLoopFan();
    bool homeManager(bool x, bool y, bool z);
    void initPrint(bool isRecovery);
    bool hostHeartCheckTemperature();
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void resumePrintPreHeating();
    void doQueryResponse(QString response);
    void doApiResponse(QString response);
    int seekNumOfRowsOfFile(QFile &file, GXFileHeader *header, bool recovery);
    void openPrintFan(QString cmd);
    void closePrintFan(QString cmd);
    void resumeBuild();
    void pauseBuild();
    void setLayerHeight(float val);
    void connectRecv();
    void deletePrinterData();
    int getRecoveryPrintSeekFromFile(QString fileName, int savedPosition);
    int getRecoveryPrintSeek(QString fileName);
    float getTvocValue();
    float getWeightValue();
    QString getTemperatureStr();
    QString getRecoveryExcludeObjects();
    void setRecoveryExcludeObjects(const QString &excludeObjects);
    void printStartSendGcode();
    void printGcodeLoaded();
    void printPause();
    void printPauseFinish();
    void readM25();
    void printResume();
    void printResumeFinish(bool ok);
    void printCancel();
    void printCompleted();
    void serialPrint(QString path, bool isRecovery);
    void printFile(const QString &fileName, bool isRecovery);

};

static_assert(offsetof(SerialObject, m_requestId) == 0x20, "m_requestId");
static_assert(offsetof(SerialObject, m_powerCfg) == 0xb4, "m_powerCfg");
static_assert(offsetof(SerialObject, m_powerCfgMutex) == 0x120, "m_powerCfgMutex");
static_assert(offsetof(SerialObject, m_i158) == 0x158, "m_i158");
static_assert(offsetof(SerialObject, m_nozzleRightRealTemp) == 0x198, "m_nozzleRightRealTemp");
static_assert(offsetof(SerialObject, m_vsInfo) == 0x1b4, "m_vsInfo");
static_assert(offsetof(SerialObject, m_layerHeight) == 0x1e0, "m_layerHeight");
static_assert(sizeof(SerialObject) == 0x1e4, "SerialObject size mismatch");

QString SerialObject::m_dev;

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::setE0Filament(bool flag)
{
    m_e0Mutex.lock();
    m_isE0Filament = flag;
    QString err = MainWindow::instMainWindow->getErrorCode();
    if (flag) {
        if (err == "E0113") {
            MainWindow::instMainWindow->setErrorCode("");
        }
    } else {
        if (err == "") {
            MainWindow::instMainWindow->setErrorCode("E0113");
        }
    }
    m_e0Mutex.unlock();
}

// --- from serial_obj_start_m105_tu.cpp ---
bool SerialObject::waitArriveTemperature(bool wait, bool checkNozzle, bool checkBed)
{
    (void)wait;
    QMutexLocker locker(&m_waitTempMutex);
    if (checkNozzle && !checkBed) {
        float real = getNozzleRightRealTemp();
        int t = (int)getNozzleRightTargetTemp();
        if (t == 0)
            return false;
        if (t >= 30) {
            int diff = (int)real - t;
            return (diff >= -2 && diff <= 5);
        }
        return true;
    } else if (!checkNozzle && checkBed) {
        float real = getBedRealTemp();
        int t = (int)getBedTargetTemp();
        if (t >= 10) {
            int diff = (int)real - t;
            return (diff >= -2 && diff <= 5);
        }
        return true;
    } else if (checkNozzle && checkBed) {
        float nr = getNozzleRightRealTemp();
        int nt = (int)getNozzleRightTargetTemp();
        float br = getBedRealTemp();
        int bt = (int)getBedTargetTemp();
        bool nOk = false;
        if (nt != 0) {
            if (nt < 30)
                nOk = true;
            else {
                int diff = (int)nr - nt;
                nOk = (diff >= -2 && diff <= 5);
            }
        }
        bool bOk = false;
        if (bt < 10)
            bOk = true;
        else {
            int diff = (int)br - bt;
            bOk = (diff >= -2 && diff <= 5);
        }
        return nOk && bOk;
    }
    return false;
}


// --- 0x000b5dc8..0x000b81b8 ---
QString SerialObject::getTemperatureStr()
{
    QMutexLocker locker(&m_temperatureMutex);
    QString str;
    float nozzleReal = getNozzleRightRealTemp();
    float nozzleTarget = getNozzleRightTargetTemp();
    float bedReal = getBedRealTemp();
    float bedTarget = getBedTargetTemp();
    float tvoc = getTvocValue();
    float weight = getWeightValue();
    str = "ok B:" + QString().number(bedReal) + "/" + QString().number(bedTarget) +
          " T0:" + QString().number(nozzleReal) + "/" + QString().number(nozzleTarget) +
          " V:" + QString().number(tvoc) + "/0" +
          " W:" + QString().number(weight) + "/0";
    return str;
}

bool SerialObject::checkResponseError(QString response)
{
    if (response == "// Klipper state: Shutdown") {
        return false;
    }

    QString message("");
    if (response.contains("Lost communication with MCU 'eboard'", Qt::CaseInsensitive)) {
        message = "E0002: " + staticMetaObject.tr("Lost communication with MCU eboard", 0);
        showSerialError(message, "E0002", false);
    } else if (response.contains("Move queue overflow", Qt::CaseInsensitive)) {
        message = "E0017: " + staticMetaObject.tr("Move queue overflow", 0);
        showSerialError(message, "E0017", false);
    } else if (response.contains("reports error: GSTAT", Qt::CaseInsensitive)) {
        message = "E0003: " + staticMetaObject.tr("TMC reports error:GSTAT", 0);
        showSerialError(message, "E0003", false);
    } else if (response.contains("Unable to read tmc", Qt::CaseInsensitive)) {
        message = "E0004: " + staticMetaObject.tr("Unable to read tmc", 0);
        showSerialError(message, "E0004", false);
    } else if (response.contains("mcu 'eboard': Unable to connect", Qt::CaseInsensitive)) {
        message = "E0005: " + staticMetaObject.tr("mcu eboard: Unable to connect", 0);
        showSerialError(message, "E0005", false);
    } else if (response.contains("Extrude below minimum temp", Qt::CaseInsensitive)) {
        message = "E0006: " + staticMetaObject.tr("Nozzle temperature error.", 0);
        showSerialError(message, "E0006", false);
    } else if (response.contains("extruder not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0007: " + staticMetaObject.tr("Extruder not heating at expected.\nPlease check extruder.", 0);
        showSerialError(message, "E0007", false);
    } else if (response.contains("extruder1 not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0008: " + staticMetaObject.tr("Extruder not heating at expected.\nPlease check extruder.", 0);
        showSerialError(message, "E0008", false);
    } else if (response.contains("heater_bed not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0009: " + staticMetaObject.tr("Platform not heating at expected.\nPlease check platform.", 0);
        showSerialError(message, "E0009", false);
    } else if (response.contains("chamber_heater not heating at expected rate", Qt::CaseInsensitive)) {
        message = "E0010: " + staticMetaObject.tr("chamber not heating at expected.\nPlease check chamber.", 0);
        showSerialError(message, "E0010", false);
    } else if (response.contains("Timer too close", Qt::CaseInsensitive)) {
        message = "E0011: " + staticMetaObject.tr("Host error, please restart !", 0);
        showSerialError(message, "E0011", false);
    } else if (response.contains("Exception in priming_handler")) {
        message = "E0116: " + staticMetaObject.tr("Exception in priming_handler.\nPlease copy the logs!", 0);
        showSerialError(message, "E0116", false);
    } else if (response.contains("Exception in flush_handler", Qt::CaseInsensitive)) {
        message = "E0117: " + staticMetaObject.tr("Exception in flush_handler.\nPlease copy the logs!", 0);
        showSerialError(message, "E0117", false);
    } else if (response.contains("Internal error on command", Qt::CaseInsensitive)
               && !response.contains("G1") && !response.contains("M")) {
        message = "E0118: " + staticMetaObject.tr("Internal error on command.\nPlease copy the logs!", 0);
        showSerialError(message, "E0118", false);
    } else if (response.contains("Missed scheduling of next", Qt::CaseInsensitive)) {
        message = "E0119: " + staticMetaObject.tr("Timing error.\nPlease copy the logs!", 0);
        showSerialError(message, "E0119", false);
    } else if (response.contains("shutdown: ADC out of range", Qt::CaseInsensitive)) {
        if (response.contains("eboard", Qt::CaseInsensitive)) {
            message = "E0122: " + staticMetaObject.tr("Extruder temperature error !", 0);
            showSerialError(message, "E0122", false);
        } else {
            message = "E0123: " + staticMetaObject.tr("Platform temperature error !", 0);
            showSerialError(message, "E0123", false);
        }
    } else if (response.contains("RESTART") || response.contains("FIRMWARE_RESTART")) {
        message = "E0120: " + staticMetaObject.tr("Restarted.\nPlease copy the logs!", 0);
        showSerialError(message, "E0120", false);
    } else {
        return false;
    }
    return true;
}

void SerialObject::savePowerCfgFile()
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerCfg.excludeObjects = m_powerStr;
    PowerSavingModeFile()->setPowerSavingMode(m_powerCfg);
}

QString SerialObject::getRecoveryExcludeObjects()
{
    QMutexLocker locker(&m_powerCfgMutex);
    PrintContinueConfig cfg;
    PowerSavingModeFile()->getPowerSavingMode(cfg);
    return cfg.excludeObjects;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::clearRecoveryExcludeObjects()
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerStr = "";
    m_powerCfg.excludeObjects = "";
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::powerSavingParamClear()
{
    loadPowerCfgFile();
    m_powerCfg.status = "OFF";
    m_powerCfg.file = "";
    m_powerCfg.currentPosition = "";
    m_powerCfg.previousPosition = "";
    m_powerCfg.speedPrinting = 100;
    m_powerCfg.i1 = 0.0f;
    m_powerCfg.i2 = 0.0f;
    m_powerCfg.nozzleTemperature = 0;
    m_powerCfg.targetNozzleTemperature = 0;
    m_powerCfg.i6 = 0;
    m_powerCfg.platformTemperature = 0;
    m_powerCfg.i7 = 0;
    m_powerCfg.i0 = 0;
    m_powerCfg.i10 = 0;
    m_powerCfg.coolLeftFan = "0.0";
    m_powerCfg.coolRightFan = "0.0";
    m_powerCfg.chamberFan = "0.0";
    m_powerCfg.clearFan = "0.0";
    m_powerCfg.zAdjustPrinting = "0.0";
    m_powerCfg.s3 = "";
    m_powerCfg.s4 = "";
    m_powerCfg.extruderMode = "M82";
    m_powerCfg.i8 = 0;
    m_powerCfg.s6 = "OFF";
    m_powerCfg.filePosition = -1;
    clearRecoveryExcludeObjects();
    savePowerCfgFile();
}


// --- 0x000b81b8 ---
SerialObject::SerialObject()
{
    m_chamberFan = -1.0f;
    m_rightFan = -1.0f;
    m_b1d4 = false;
    m_i50 = -1;
    m_canPoweroff = true;
    m_isE0Filament = true;
    m_layerHeight = 0.0f;
    m_i1dc = 0;
    m_lastPrintSpeed = 0;
    m_b18 = false;
    m_printFileTemperature = 0;
    m_connectFlashPrint = false;
    m_stopBuild = false;
    m_buildPaused = false;
    m_sendG28Status = false;
    m_saveConfig = false;
    m_isPrinting = false;
    m_b17 = false;
    m_b73 = false;
    m_hostHappendError = false;
    m_b78 = false;
    m_rightFilamentDetect = false;
    m_i130 = 0;
    m_i128 = 0;
    m_i134 = 0;
    m_i12c = 0;
    m_i138 = 0;
    m_printFileTemperature = 0;
    m_recoveryPrintSize = 0;
    m_i144 = 0;
    m_i148 = 0;
    m_i14c = 0;
    m_i150 = 0;
    m_flag154 = false;
    m_b155 = false;
    m_b156 = false;
    m_b157 = false;
    m_saveRecoveryConfig = false;
    m_ia4 = 0;
    m_ia0 = 0;
    m_zRealValue = 0;
    m_eRealValue = 0;
    m_filamentReported = 0;
    m_ia8 = 0;
    m_realPthread = 0;
    m_chamberFanEnabled = false;
    m_coolLeftFanEnabled = false;
    m_coolRightFanEnabled = false;
    m_clearFanEnabled = false;
    m_i158 = 0;
    m_s168 = QString::fromAscii("0.0");
    m_s15c = QString::fromAscii("0.0");
    m_s160 = QString::fromAscii("0.0");
    m_s164 = QString::fromAscii("0.0");
    m_s16c = QString::fromAscii("0.0");
    m_b174 = false;
    m_b175 = false;
    m_b176 = false;
    m_b177 = false;
    m_b178 = false;
    m_b179 = false;
    m_s17c = QString::fromAscii("");
    m_s180 = QString::fromAscii("");
    m_s184 = QString::fromAscii("");
    m_s188 = QString::fromAscii("");
    m_s18c = QString::fromAscii("");
    m_s190 = QString::fromAscii("");
    m_str58 = QString::fromAscii("");
    m_requestId = 1;
    m_recvId = 1;
    m_coolRightFanValue = 0;
    m_b7b = false;
    m_realPrintSpeed = 0;
    m_flag1b0 = false;
    m_flag194 = false;
    m_printFlag = false;
    m_isLevelBeforePrint = false;
}

// --- from serial_obj_start_m105_tu.cpp ---
ClientAPI *SerialObject::clientOpen()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << "clientApi";
    ClientAPI *api = new ClientAPI();
    if (api->clientOpen() >= 0) {
        return api;
    }
    qDebug() << __FUNCTION__ << "clientApi clientOpen error";
    delete api;
    return NULL;
}

// --- from serial_obj_start_m105_tu.cpp ---
SerialObject *SerialObject::getInstance(const QString &dev, int)
{
    static SerialObject instance;
    static QMutex mutex;
    if (instance.m_clientApi == 0) {
        QMutexLocker locker(&mutex);
        if (instance.m_clientApi == 0) {
            instance.m_clientApi = instance.clientOpen();
            m_dev = dev;
        }
    }
    return &instance;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::serialClose()
{
    qCritical() << "../source/serial/SerialObject.cpp" << __func__;
}

// --- from serial_obj_start_m105_tu.cpp ---
Serial *SerialObject::serialOpen(const QString &port)
{
    qCritical() << "../source/serial/SerialObject.cpp" << __func__ << " " << 456 << "new a serial device";
    Serial *serial = new Serial(port.toStdString(), "~", "\n");
    if (serial->open() < 0) {
        delete serial;
        return 0;
    }
    return serial;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::startM105()
{
    pthread_attr_t attr;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&m_realPthread, &attr, pthreadM105, this) != 0) {
        qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/serial/SerialObject.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(m_realPthread);
}

// --- from serial_object_w25.cpp ---
void SerialObject::startPrintPthread(QString file, bool printFlag, bool isLevelBeforePrint, int i50)
{
    m_printFile = file;
    m_printFlag = printFlag;
    m_isLevelBeforePrint = isLevelBeforePrint;
    m_i50 = i50;
    qDebug() << __func__ << "recovery status: " << m_printFlag;
    qDebug() << __func__ << "recovery status m_isLevelBeforePrint: " << m_isLevelBeforePrint;
    pthread_attr_t attr;
    size_t stacksize;
    pthread_t tid;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x800000);
    if (pthread_create(&tid, &attr, printPthread, this) != 0) {
        qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// --- from serial_obj_test_read_solo.cpp ---
void SerialObject::testReadPrint(QString fileName, bool)
{
    QFileInfo fileInfo(fileName);
    std::ifstream ifs;
    m_b14 = false;
    std::string line;
    m_list0c.clear();
    m_b16 = false;
    m_b15 = false;
    if (fileInfo.suffix() == "gx") {
        ifs.open(fileName.toStdString(), std::ios::in | std::ios::binary);
        if (!ifs) {
            return;
        }
        GXFileHeader header;
        if (!ifs.read(reinterpret_cast<char *>(&header), sizeof(header))) {
            return;
        }
        ifs.close();
        ifs.open(fileName.toStdString().c_str(), std::ios::in);
        if (!ifs) {
            return;
        }
        ifs.seekg(static_cast<uint32_t>(header.gcodeStart), std::ios::beg);
    } else {
        ifs.open(fileName.toStdString(), std::ios::in | std::ios::binary);
    }
    while (std::getline(ifs, line)) {
        m_list0c.append(QString(line.c_str()).trimmed());
        if (m_list0c.size() == 400) {
            m_b14 = true;
            qDebug() << __func__ << " length = 400";
            while (!m_b16) {
                usleep(1000);
            }
            m_list0c.clear();
            m_b16 = false;
        }
    }
    m_b15 = true;
}

// --- from serial_send_gcode_solo.cpp ---
QString SerialObject::sendGcodeCmd(QString command, bool wait, APIType api, bool,
                                   bool receiveFlag)
{
    m_commandMutex.lock();
    std::string packet("OK");
    std::string response("");
    QString original;
    QString positionResponse;
    original = command;

    if (++m_requestId > 888888887) {
        m_requestId = 1;
    }
    int timeout = 60;
    switch (api) {
    case API_TYPE_0:
        command = "{\"id\":" + QString().number(m_requestId)
                + ",\"method\":\"gcode/script\",\"params\":{\"script\":\""
                + command + "\"}}\x03";
        break;
    case API_TYPE_1:
        command = "{\"id\": " + QString().number(m_requestId)
                + ", \"method\": \"gcode/subscribe_output\", \"params\": {\"response_template\":{\"key\": 99999999}}}\x03";
        break;
    case API_TYPE_2:
        command = "{\"id\": " + QString().number(m_requestId)
                + ",\"method\": \"gcode/restart\"}\x03";
        break;
    case API_TYPE_3:
        command = "{\"id\": 98888888, \"method\": \"objects/query\", \"params\": {\"objects\": {"
                  "\"virtual_sdcard\": [\"is_active\",\"progress\",\"file_position\",\"file_size\"],"
                  "\"pause_resume\":[\"is_paused\"],\"fan_generic fanM106\": [\"speed\"],"
                  "\"fan_generic chamber_fan\": [\"speed\"],\"print_stats\": [\"filament_used\",\"state\"],"
                  "\"toolhead\": [\"homed_axes\"],\"gcode_move\":[\"gcode_position\",\"speed\",\"absolute_extrude\"],"
                  "\"webhooks\": [\"state\"], \"filament_switch_sensor e0_sensor\": [\"filament_detected\"],"
                  "\"extruder\": [\"temperature\",\"target\"],\"heater_bed\":[\"temperature\",\"target\"],"
                  "\"temperature_sensor weightValue\":[\"temperature\"],\"temperature_sensor tvocValue\":[\"temperature\"],"
                  "\"gcode_button btn_power\":[\"state\"]}}}\x03";
        timeout = 5;
        break;
    case API_TYPE_4:
        command = "{\"id\": " + QString().number(m_requestId)
                + ", \"method\": \"gcode/firmware_restart\"}\x03";
        break;
    case API_TYPE_5:
        command = "{\"id\":" + QString().number(m_requestId)
                + ",\"method\":\"gcode/script\",\"params\":{\"script\":\""
                + command + "\"}}\x03";
        break;
    default:
        command = "{\"id\":" + QString().number(m_requestId)
                + ",\"method\":\"gcode/script\",\"params\":{\"script\":\""
                + command + "\"}}\x03";
        break;
    }

    m_clientApi->clientSend(command.toStdString());
    if (!wait) {
        m_commandMutex.unlock();
        return QString("");
    }
    if (api == API_TYPE_4 || api == API_TYPE_5) {
        m_clientApi->clientClose();
        m_commandMutex.unlock();
        return QString("");
    }

    bool pending = true;
    do {
        m_clientApi->clientRecv(packet, m_requestId, receiveFlag, timeout);
        QStringList replies;
        replies.clear();
        replies = QString().fromStdString(packet).split("\x03", QString::SkipEmptyParts);
        if (replies.isEmpty()) {
            pending = true;
            continue;
        }
        pending = true;
        for (int index = 0; index < replies.size(); ++index) {
            Json::Value root;
            const std::string reply = replies.at(index).trimmed().toStdString();
            if (!Json::Reader().parse(reply, root, true)) {
                qDebug() << __func__ << "Json::Reader().parse error";
                pending = false;
                continue;
            }
            if (!root.isObject()) {
                QString id = QString("\"id\":").append(QString().number(m_requestId));
                if (QString().fromStdString(reply).contains(id)
                    || QString().fromStdString(reply).contains("98888888")) {
                    pending = false;
                } else {
                    qWarning() << __func__ << "root is not object ";
                }
                continue;
            }
            if (root.isMember("key") && root["key"].asInt() == 99999999
                && root.isMember("params")) {
                Json::Value params = root["params"];
                response = params["response"].asString();
                sigApiResponse(QString().fromStdString(response));
                if (original == "M114") {
                    if (QString().fromStdString(response).contains("X:")
                        && QString().fromStdString(response).contains("Y:")
                        && QString().fromStdString(response).contains("Z:")) {
                        positionResponse = QString().fromStdString(response);
                    }
                } else if (original.contains("G28")) {
                    positionResponse = QString().fromStdString(response);
                }
            }
            if (root.isMember("id")) {
                const int id = root["id"].asInt();
                if (id == m_requestId) {
                    if (original == "M114" || original.contains("G28")) {
                        response = positionResponse.toStdString();
                    }
                    pending = false;
                } else if (id == 98888888) {
                    sigQueryResponse(QString().fromStdString(reply));
                    pending = false;
                }
            }
        }
    } while (pending);

    m_commandMutex.unlock();
    return QString().fromStdString(response);
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::initPrinterFan()
{
    sendGcodeCmd("M106 S0 T0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::setLeftNozzleTemp(int temp)
{
    if (m_saveRecoveryConfig) {
        m_flag154 = false;
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T1", false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T1", false, API_TYPE_0, false, false);
    }
}

// --- from serial_obj_start_m105_tu.cpp ---
bool SerialObject::checkLevelPinStatus()
{
    sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false);
    for (int i = 0; i < 10; ++i) {
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false).trimmed();
        if (m_b7b) {
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=0", true, API_TYPE_0, false, false);
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=1", true, API_TYPE_0, false, false);
            m_b7b = false;
            return true;
        }
        sleep(1);
    }
    return false;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::openExternalLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=165", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, API_TYPE_0, false, false);
    getConfigFile()->configFile()->setInternalFilter(false);
    getConfigFile()->configFile()->setExternalFilter(true);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = true;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::openInternalLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, API_TYPE_0, false, false);
    getConfigFile()->configFile()->setInternalFilter(true);
    getConfigFile()->configFile()->setExternalFilter(false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = true;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::closeLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, API_TYPE_0, false, false);
    getConfigFile()->configFile()->setInternalFilter(false);
    getConfigFile()->configFile()->setExternalFilter(false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = false;
}

// --- from serial_home_manager_tu.cpp ---
bool SerialObject::homeManager(bool x, bool y, bool z)
{
    QString xStr;
    QString yStr;
    QString zStr;
    m_sendG28Status = true;
    for (int i = 0; i < 5; ++i) {
        bool ok = false;
        if (z) {
            zStr = sendGcodeCmd("G28 Z", true, API_TYPE_0, false, false);
            if (zStr.indexOf("!!") == -1) {
                ok = true;
            } else {
                qDebug() << __FUNCTION__ << "zStr: " << zStr << " try: " << i;
            }
        }
        if (x) {
            xStr = sendGcodeCmd("G28 X", true, API_TYPE_0, false, false);
            if (xStr.indexOf("!!") != -1) {
                qDebug() << __FUNCTION__ << "xStr: " << xStr << " try: " << i;
            }
        }
        if (y) {
            yStr = sendGcodeCmd("G28 Y", true, API_TYPE_0, false, false);
            if (yStr.indexOf("!!") != -1) {
                qDebug() << __FUNCTION__ << "yStr: " << yStr << " try: " << i;
            }
        }
        if (ok) {
            break;
        }
    }
    sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_sendG28Status = false;

    if (zStr.indexOf("triggered after retract") == -1
        && zStr.indexOf("!! No trigger") == -1
        && zStr.indexOf("timeout during") == -1) {
        z = false;
    }
    if (z) {
        if (zStr.indexOf("triggered after retract") != -1) {
            showSerialError("E0014: " + tr("Endstop z still triggered after retract."), "E0014", true);
        } else if (zStr.indexOf("!! No trigger") != -1) {
            showSerialError("E0014: " + tr("No trigger on probe.\nplease check level sensor."), "E0014", true);
        } else if (zStr.indexOf("timeout during") != -1) {
            showSerialError("E0014: " + tr("Timeout during homing z."), "E0014", true);
        } else {
            showSerialError("E0014: " + tr("Z-Axis go home error."), "E0014", true);
        }
        return false;
    }
    if (yStr.indexOf("triggered after retract") == -1
        && yStr.indexOf("!! No trigger") == -1
        && yStr.indexOf("timeout during") == -1) {
        y = false;
    }
    if (y) {
        if (yStr.indexOf("triggered after retract") != -1) {
            showSerialError("E0013: " + tr("Endstop y still triggered after retract."), "E0013", true);
        } else if (yStr.indexOf("!! No trigger") != -1) {
            showSerialError("E0013: " + tr("No trigger on probe.\nplease check level sensor."), "E0013", true);
        } else if (yStr.indexOf("timeout during") != -1) {
            showSerialError("E0013: " + tr("Timeout during homing y."), "E0013", true);
        } else {
            showSerialError("E0013: " + tr("Y-Axis go home error."), "E0013", true);
        }
        return false;
    }
    if (xStr.indexOf("triggered after retract") == -1
        && xStr.indexOf("!! No trigger") == -1
        && xStr.indexOf("timeout during") == -1) {
        x = false;
    }
    if (x) {
        if (xStr.indexOf("triggered after retract") != -1) {
            showSerialError("E0012: " + tr("Endstop x still triggered after retract."), "E0012", true);
        } else if (xStr.indexOf("!! No trigger") != -1) {
            showSerialError("E0012: " + tr("No trigger on probe.\nplease check level sensor."), "E0012", true);
        } else if (xStr.indexOf("timeout during") != -1) {
            showSerialError("E0012: " + tr("Timeout during homing x."), "E0012", true);
        } else {
            showSerialError("E0012: " + tr("X-Axis go home error."), "E0012", true);
        }
        return false;
    }
    return true;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::initPrint(bool isResume)
{
    qDebug() << "../source/serial/SerialObject.cpp" << __func__;
    m_chamberFan = -1.0f;
    m_rightFan = -1.0f;
    m_lastProgress = 0;
    m_b1d4 = false;
    m_i1dc = 0;
    m_lastPrintSpeed = 0;
    m_printFileTemperature = 0;
    m_stopBuild = false;
    m_buildPaused = false;
    m_hostHappendError = false;
    m_printingMutex.lock();
    m_isPrinting = false;
    m_printingMutex.unlock();
    m_i130 = 0;
    m_i128 = 0;
    m_i134 = 0;
    m_i12c = 0;
    m_saveRecoveryConfig = false;
    m_i144 = 0;
    m_i148 = 0;
    m_i14c = 0;
    m_i150 = 0;
    m_flag154 = false;
    m_b155 = false;
    m_b156 = false;
    m_b157 = false;
    m_chamberFanEnabled = false;
    m_coolLeftFanEnabled = false;
    m_coolRightFanEnabled = false;
    m_clearFanEnabled = false;
    m_i158 = 0;
    m_s168 = "0.0";
    m_s15c = "0.0";
    m_s160 = "0.0";
    m_s164 = "0.0";
    m_s16c = "0.0";
    m_b174 = false;
    m_b175 = false;
    m_b176 = false;
    m_b177 = false;
    m_b178 = false;
    m_b179 = false;
    m_s17c = "";
    m_s180 = "";
    m_s184 = "";
    m_s188 = "";
    m_s18c = "";
    m_s190 = "";
    m_ia4 = 0;
    m_ia0 = 0;
    m_filamentReported = 0;
    m_zRealValue = 0;
    m_eRealValue = 0;
    m_ia8 = 0;
    initPrinterFan();
    m_filamentLenMutex.lock();
    m_currentPrintFilamentLength = 0;
    m_filamentLenMutex.unlock();
    sendGcodeCmd("CLEAR_PAUSE", true, API_TYPE_0, false, false);
    if (isResume) {
        loadPowerCfgFile();
        qDebug() << "power.position: " << m_powerCfg.currentPosition;
        qDebug() << "power.position2: " << m_powerCfg.previousPosition;
    } else {
        powerSavingParamClear();
    }
}

// --- from serial_obj_start_m105_tu.cpp ---
// ADDRESS: FIRMWAREEXE 0x000bd3f0
// SYMBOL: _ZN12SerialObject25hostHeartCheckTemperatureEv
bool SerialObject::hostHeartCheckTemperature()
{
    if (m_sendG28Status) {
        qWarning() << __func__ << " m_isG28 = " << m_sendG28Status;
        return false;
    }
    if (m_saveConfig) {
        qWarning() << __func__ << " m_isSaveConfig = " << m_saveConfig;
        return false;
    }
    sendGcodeCmd("", true, API_TYPE_3, false, false);
    return false;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::setRightNozzleTemp(int temp)
{
    if (MainWindow::instMainWindow->getNozzleRightRealTemp() < -10.0f) {
        qDebug() << "../source/serial/SerialObject.cpp" << __func__ << " nozzle temp < -10";
        sendGcodeCmd("M104 S0 T0", false, API_TYPE_0, false, false);
        return;
    }
    if (m_saveRecoveryConfig) {
        m_b155 = false;
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T0", false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T0", false, API_TYPE_0, false, false);
    }
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::setPlatformHeat(int temp)
{
    if (MainWindow::instMainWindow->getBedRealTemp() < -10.0f) {
        qDebug() << "../source/serial/SerialObject.cpp" << __func__ << " nozzle temp < -10";
        sendGcodeCmd("M140 S0", false, API_TYPE_0, false, false);
        return;
    }
    if (m_saveRecoveryConfig) {
        m_b156 = false;
        QString str;
        sendGcodeCmd("M140 S" + QString::number(temp), false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M140 S" + QString::number(temp), false, API_TYPE_0, false, false);
    }
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::resumePrintPreHeating()
{
    if (m_powerCfg.i0 > 10) {
        setRightNozzleTemp(m_powerCfg.i0);
    } else {
        setRightNozzleTemp(m_printFileTemperature);
    }
    setPlatformHeat(m_powerCfg.nozzleTemperature);
    {
        QString str;
        sendGcodeCmd("M106 S" + QString::number(m_powerCfg.coolRightFan.toFloat() * 255.0f) + " T0", true, API_TYPE_0, false, false);
    }
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + m_powerCfg.chamberFan, true, API_TYPE_0, false, false);
}

// --- from serial_obj_query_resp_solo.cpp ---
void SerialObject::doQueryResponse(QString response)
{
    Json::Value root;
    const std::string document = response.toStdString();
    bool parsed;
    {
        Json::Reader reader;
        parsed = reader.parse(document, root);
    }
    if (parsed && root.isObject()) {
        if (!root.isMember("result") || !root.isMember("id")) {
            return;
        }
        Json::Value result(root["result"]);
        result["eventtime"].asFloat();
        Json::Value status(result["status"]);
        Json::Value move(status["gcode_move"]);
        Json::Value position(move["gcode_position"]);
        const int speed = move["speed"].asInt();
        const bool absoluteExtrude = move["absolute_extrude"].asBool();
        Json::Value webhooks(status["webhooks"]);
        const std::string webhookState = webhooks["state"].asString();
        Json::Value printStats(status["print_stats"]);
        const std::string printState = printStats["state"].asString();
        const float filamentUsed = printStats["filament_used"].asFloat();
        Json::Value toolhead(status["toolhead"]);
        const std::string homedAxes = toolhead["homed_axes"].asString();
        setHomedStatus(homedAxes);
        Json::Value filament(status["filament_switch_sensor e0_sensor"]);
        const bool filamentDetected = filament["filament_detected"].asBool();
        Json::Value extruder(status["extruder"]);
        const float nozzleTemperature = extruder["temperature"].asFloat();
        m_nozzleRightTargetTemp = extruder["target"].asFloat();
        m_nozzleRightRealTemp = nozzleTemperature;
        Json::Value bed(status["heater_bed"]);
        const float bedTemperature = bed["temperature"].asFloat();
        m_bedTargetTemp = bed["target"].asFloat();
        m_bedRealTemp = bedTemperature;
        Json::Value weight(status["temperature_sensor weightValue"]);
        m_weightValue = weight["temperature"].asFloat();
        Json::Value sdcard(status["virtual_sdcard"]);
        const float progress = sdcard["progress"].asFloat();
        const int fileSize = sdcard["file_size"].asInt();
        const int filePosition = sdcard["file_position"].asInt();
        const bool active = sdcard["is_active"].asBool();
        Json::Value pause(status["pause_resume"]);
        const bool paused = pause["is_paused"].asBool();

        if (printState == "printing") {
            if (static_cast<double>(progress - m_lastProgress) > 0.01) {
                m_lastProgress = progress;
                sendPrintPersent(progress, m_printFlag);
            }
            if (m_lastPrintSpeed != speed) {
                m_lastPrintSpeed = speed;
                m_realPrintSpeedMutex.lock();
                m_realPrintSpeed = speed;
                m_realPrintSpeedMutex.unlock();
            }
        }

        {
            const std::string state(printState);
            m_vsMutex.lock();
            m_vsInfo.active = active;
            m_vsInfo.progress = progress;
            m_vsInfo.fileSize = fileSize;
            m_vsInfo.filePosition = filePosition;
            m_vsInfo.paused = paused;
            m_vsInfo.state = state;
            m_vsMutex.unlock();
        }

        Json::Value rightFan(status["fan_generic fanM106"]);
        const float rightSpeed = QString().number(rightFan["speed"].asFloat(), 'f', 2).toFloat();
        if (m_rightFan != rightSpeed) {
            m_rightFan = rightSpeed;
            coolRightFanValue(rightSpeed);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
        }
        Json::Value chamberFan(status["fan_generic chamber_fan"]);
        const float chamberSpeed = QString().number(chamberFan["speed"].asFloat(), 'f', 2).toFloat();
        if (m_chamberFan != chamberSpeed) {
            m_chamberFan = chamberSpeed;
            chamberFanValue(chamberSpeed);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
        }
        Json::Value tvoc(status["temperature_sensor tvocValue"]);
        m_tvocValue = tvoc["temperature"].asFloat();

        if (m_canPoweroff) {
            Json::Value button(status["gcode_button btn_power"]);
            const std::string buttonState = button["state"].asString();
            if (QString().fromStdString(buttonState).contains("PRESSED")) {
                sendGcodeCmd("SET_PIN PIN=clear_power_off VALUE=1", true, API_TYPE_0, false, false);
                sendGcodeCmd("SET_PIN PIN=clear_power_off VALUE=0", true, API_TYPE_0, false, false);
                powerOff();
            }
        }

        if (position.isArray() && position.size() == 4) {
            m_printingMutex.lock();
            const bool isPrinting = m_isPrinting;
            m_printingMutex.unlock();
            if (isPrinting && !m_buildPaused) {
                m_eRealValue = position[3].asFloat();
                const float z = position[2].asFloat();
                if (z > 0 && z != m_zRealValue) {
                    m_zRealValue = z;
                    if (m_layerHeight == 0) {
                        printRealLayer(1);
                    } else {
                        const int layer = static_cast<int>(z / m_layerHeight);
                        qDebug() << __func__ << "m_zRealValue: " << m_zRealValue
                                 << " m_layerHeight" << m_layerHeight << " layer: " << layer;
                        printRealLayer(layer + 1);
                    }
                }
            }

            if (m_saveRecoveryConfig) {
                QString().number(m_chamberFan, 'f', 2).swap(m_powerCfg.chamberFan);
                QString().number(m_rightFan, 'f', 2).swap(m_powerCfg.coolRightFan);
                m_powerCfg.platformTemperature = static_cast<int>(m_bedTargetTemp);
                m_powerCfg.targetNozzleTemperature = static_cast<int>(m_nozzleRightTargetTemp);
                m_powerCfg.nozzleTemperature = m_powerCfg.targetNozzleTemperature;
                m_powerCfg.filePosition = filePosition;
                if (absoluteExtrude) {
                    m_powerCfg.extruderMode = "M82";
                } else {
                    m_powerCfg.extruderMode = "M83";
                }
                m_powerCfg.previousPosition = m_powerCfg.currentPosition;
                m_powerCfg.currentPosition = QString().number(position[0].asFloat(), 'g', 6) + ","
                                           + QString().number(position[1].asFloat(), 'g', 6) + ","
                                           + QString().number(position[2].asFloat(), 'g', 6) + ","
                                           + QString().number(position[3].asFloat(), 'g', 6);
                savePowerCfgFile();

                m_filamentLenMutex.lock();
                m_currentPrintFilamentLength = filamentUsed;
                m_filamentLenMutex.unlock();
                const float delta = filamentUsed - m_filamentReported;
                if (delta >= 50.0f) {
                    m_filamentReported = filamentUsed;
                    filamentTotal(delta);
                }
            }
        }

        if (m_rightFilamentDetect) {
            if (filamentDetected) {
                m_filamentMisses = 0;
                setE0Filament(true);
            } else if (++m_filamentMisses > 3) {
                setE0Filament(false);
                m_filamentMisses = 0;
            }
        } else {
            m_filamentMisses = 0;
            setE0Filament(true);
        }
    } else if (parsed) {
        qDebug() << __func__ << " json is not object";
    } else {
        qDebug() << __func__ << "parse register response data error\n";
    }
}

// --- from serial_object_api_response.cpp ---
void SerialObject::doApiResponse(QString response)
{
    checkResponseError(response);
    QString line = response;
    if (line.contains("check_level_pin")) {
        if (line.contains("PRESSED")) {
            m_b7b = true;
        }
    } else if (line.contains("probe at") && line.contains("z=")) {
        bedMeshInfo(line);
    } else if (line.contains("Calculating the best", Qt::CaseInsensitive) &&
               line.contains("for x axis", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Calculating the best", Qt::CaseInsensitive) &&
               line.contains("for y axis", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Recommended", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Done printing file")) {
        m_b18 = true;
    }

    if (line.contains("B:") && line.contains("T0:") && line.contains("V:")) {
        bedMeshInfo(line);
        m_str1c = line;
    } else {
        m_str1c = "";
    }

    if (m_b17 && line.contains("action:paused")) {
        m_b17 = false;
    }
    if (m_stopBuild && line.contains("action:cancel")) {
        m_b73 = true;
    }

    m_printingMutex.lock();
    bool isPrinting = m_isPrinting;
    m_printingMutex.unlock();

    if (isPrinting && m_lastProgress >= 0.4) {
        if (line.contains("timeout during homing")) {
            qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "timeout during homing";
            m_sendG28Status = true;
            sendGcodeCmd("G28", true, API_TYPE_0, false, false);
            sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_sendG28Status = false;
            m_b18 = true;
        } else if (line.contains("!! No trigger")) {
            m_b18 = true;
        }
    }
}

// --- from serial_seek_rows_solo.cpp ---
int SerialObject::seekNumOfRowsOfFile(QFile &file, GXFileHeader *header, bool recovery)
{
    qDebug() << __func__;
    QString x("");
    QString y("");
    QString e("");
    QString z("");
    QString feed("");
    QString recoveryXY("");
    QString lineXY;
    QString line;
    QRegExp trailingZeros;
    trailingZeros.setPattern("(\\.){0,1}0+$");

    double recoveryZ = 0;
    if (recovery) {
        const QStringList saved = m_powerCfg.currentPosition.split(",");
        const double savedX = QString().number(saved.at(0).toDouble(), 'f', 3).toDouble();
        const double savedY = QString().number(saved.at(1).toDouble(), 'f', 3).toDouble();
        recoveryZ = QString().number(saved.at(2).toDouble(), 'f', 3).toDouble();
        QString formattedX = QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "");
        QString formattedY = QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
        if (savedX < 1.0 && savedX > -1.0) {
            formattedX.replace("0.", ".");
        }
        if (savedY < 1.0 && savedY > -1.0) {
            formattedY.replace("0.", ".");
        }

        recoveryXY = "X" + QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "")
                   + " Y" + QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
        qDebug() << __func__ << " gCodePowerStr: " << recoveryXY << " gz: " << recoveryZ;
    }

    if (header) {
        file.seek(static_cast<uint32_t>(header->gcodeStart));
    }

    int rows = 0;
    int belowLine = 0;
    int stableLine = 0;
    int sameZCount = 0;
    double previousZ = 0;
    bool stableZ = false;
    bool found = false;

    while (!file.atEnd()) {
        ++rows;
        {
            const QByteArray rawLine = file.readLine();
            const QByteArray trimmed = rawLine.trimmed();
            line = QString::fromAscii(trimmed.constData(), qstrnlen(trimmed.constData(), trimmed.size()));
        }
        if (!recovery || found || line.mid(0, 1) == ";") {
            continue;
        }

        if (line.contains("G1") || line.contains("G0") || line.contains("G2") || line.contains("G3")) {
            if (line.contains("X")) {
                x = ParseXYZEFField(line, "X");
                m_s15c = x;
            }
            if (line.contains("Y")) {
                y = ParseXYZEFField(line, "Y");
                m_s160 = y;
            }
            if (line.contains("Z")) {
                z = ParseXYZEFField(line, "Z");
                m_s164 = z;
            }
            if (line.contains("E")) {
                e = ParseXYZEFField(line, "E");
                m_s168 = e;
            }
            if (line.contains("F")) {
                feed = ParseXYZEFField(line, "F");
                m_s16c = feed;
            }
        }

        const QString lineZText = QString().number(z.toDouble(), 'f', 2);
        const QString savedZText = QString().number(recoveryZ, 'f', 2);
        const double lineZ = lineZText.toDouble();
        lineXY = QString::fromAscii("X").append(QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, ""))
               + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
        if (lineXY == recoveryXY) {
            if (lineZText == savedZText) {
                m_i158 = rows;
                m_recoveryZ = lineZText;
                qDebug() << __func__ << "gz=checkz recovery find line: " << rows;
                found = true;
            } else if (lineZ - recoveryZ > 0.09) {
                m_i158 = rows;
                m_recoveryZ = savedZText;
                qDebug() << __func__ << "gz!=checkz recovery find line: " << rows;
                found = true;
            }
        }

        if (recoveryZ > lineZText.toDouble() && !stableZ) {
            belowLine = rows;
        }
        if (lineZText.toDouble() - recoveryZ >= 0.0
            && lineZText.toDouble() - recoveryZ < 0.3 && !stableZ) {
            if (previousZ == lineZText.toDouble()) {
                stableZ = ++sameZCount >= 10;
                if (stableZ) {
                    sameZCount = 0;
                    stableLine = rows;
                }
            } else {
                previousZ = lineZText.toDouble();
                sameZCount = 0;
            }
            qDebug() << __func__ << " find eoffset and maxz: " << stableLine
                     << " find: " << found;
        }
    }

    if (!found) {
        m_i158 = stableLine ? qMax(stableLine, belowLine) : belowLine;
        qDebug() << __func__ << "isFind = false; minz/maxz: " << belowLine << "/" << stableLine
                 << " result: " << m_i158 << " line: " << rows;
    }
    if (m_i158 <= 0) {
        m_i158 = 0;
    }
    qDebug() << "File lines: " << rows;
    return rows;
}

// --- from serial_object_open_print_fan_tu.cpp ---
// COPY-ADDR: FIRMWAREEXE 0x000c0a44
// COPY-SYM: _ZN12SerialObject12openPrintFanE7QString
void SerialObject::openPrintFan(QString cmd)
{
    int s = 255;
    if (cmd.contains("S")) {
        s = ParseXYZEFField(cmd, "S").trimmed().toInt();
    }
    int index = 0;
    if (cmd.contains("T")) {
        index = ParseXYZEFField(cmd, "T").trimmed().toInt();
    }
    if (cmd.contains("P")) {
        index = ParseXYZEFField(cmd, "P").trimmed().toInt();
    }
    qDebug() << __func__ << "S: " << s << " Index: " << index;
    switch (index) {
    case 0:
        if (!m_coolRightFanEnabled) {
            coolRightFanValue(QString().number((float)s / 255.0f, 'f', 2).toFloat());
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
            m_powerCfg.coolRightFan = QString().number((float)s / 255.0f, 'f', 2);
        }
        break;
    case 1:
        if (!m_coolLeftFanEnabled) {
            coolLeftFanValue(QString().number((float)s / 255.0f, 'f', 2).toFloat());
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = true;
            m_powerCfg.coolLeftFan = QString().number((float)s / 255.0f, 'f', 2);
        }
        break;
    case 2:
        if (!m_chamberFanEnabled) {
            chamberFanValue(QString().number((float)s / 255.0f, 'f', 2).toFloat());
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number((float)s / 255.0f, 'f', 2), true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
            m_powerCfg.chamberFan = QString().number((float)s / 255.0f, 'f', 2);
        }
        break;
    case 101:
        if (!m_chamberFanEnabled) {
            chamberFanValue(QString().number((float)s / 255.0f, 'f', 2).toFloat());
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number((float)s / 255.0f, 'f', 2), true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
            m_powerCfg.chamberFan = QString().number((float)s / 255.0f, 'f', 2);
        }
        break;
    case 102:
        if (!m_clearFanEnabled) {
            clearFanValue(100.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = true;
            m_powerCfg.clearFan = "1.0";
        }
        break;
    default:
        break;
    }
}

// --- from serial_obj_close_fan_tu.cpp ---
void SerialObject::closePrintFan(QString cmd)
{
    qDebug() << __func__ << " M107";
    int p = 0;
    if (cmd.contains("T")) {
        p = ParseXYZEFField(cmd, "T").trimmed().toInt();
    }
    if (cmd.contains("P")) {
        p = ParseXYZEFField(cmd, "P").trimmed().toInt();
    }
    switch (p) {
    case 0:
        if (!m_coolRightFanEnabled) {
            setCoolRightFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = false;
            m_powerCfg.coolRightFan = QString::fromAscii("0.0");
        }
        break;
    case 1:
        if (!m_coolLeftFanEnabled) {
            coolLeftFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = false;
            m_powerCfg.coolLeftFan = QString::fromAscii("0.0");
        }
        break;
    case 101:
        if (!m_chamberFanEnabled) {
            chamberFanValue(0.0f);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0.0", true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            m_powerCfg.chamberFan = QString::fromAscii("0.0");
        }
        break;
    case 102:
        if (!m_clearFanEnabled) {
            clearFanValue(0.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
            m_powerCfg.clearFan = QString::fromAscii("0.0");
        }
        break;
    default:
        break;
    }
}


// --- 0x000c1788 ---
void SerialObject::setRecoveryExcludeObjects(const QString &excludeObjects)
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerStr = excludeObjects;
    PrintContinueConfig cfg;
    PowerSavingModeFile()->getPowerSavingMode(cfg);
    cfg.excludeObjects = excludeObjects;
    PowerSavingModeFile()->setPowerSavingMode(cfg);
    qDebug() << __func__ << __LINE__ << " excludeObjects: " << excludeObjects;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::resumeBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = false;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::pauseBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = true;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::setLayerHeight(float val)
{
    qDebug() << __FUNCTION__ << "height: " << val;
    m_layerHeight = val;
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::connectRecv()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    connect(m_clientApi, "2sig_bedMesh(QString)", this, "1slot_bedMeshInfo(QString)");
    connect(this, "2sigApiResponse(QString)", this, "1doApiResponse(QString)");
    connect(this, "2sigQueryResponse(QString)", this, "1doQueryResponse(QString)");
    connect(this, "2sigDelayCmd(QString)", this, "1doDelayCmd(QString)");
}

// --- from serial_obj_start_m105_tu.cpp ---
void SerialObject::deletePrinterData()
{
    qDebug() << __FUNCTION__ << "m_printFlag: " << m_printFlag << "m_isLevelBeforePrint:" << m_isLevelBeforePrint;
    sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
    if (m_printFlag && m_isLevelBeforePrint) {
        deleteLevelPrintData();
    }
    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }
}

// --- from serial_object_w25.cpp ---
int SerialObject::getRecoveryPrintSeekFromFile(QString fileName, int savedPosition)
{
    const int seekPosition = savedPosition >= 0x2000 ? savedPosition - 0x2000 : 0;
    int position = seekPosition;
    QString line("");
    QString x("0.0");
    QString y("0.0");
    QString e("0.0");
    QString markerZ("0.0");
    QString feed("0.0");
    QString savedXY("");
    QString lineXY;
    QRegExp trailingZeros;
    trailingZeros.setPattern("(\\.){0,1}0+$");

    const QString extension = fileName.split("/").last().split(QChar('.')).last().trimmed();
    if (extension == "gx") {
        QFile headerFile(fileName);
        headerFile.open(QIODevice::ReadOnly);
        GXFileHeader header;
        if (headerFile.read(reinterpret_cast<char *>(&header), sizeof(header))
            >= static_cast<qint64>(sizeof(header))) {
            position = header.gcodeStart;
        }
        headerFile.close();
    }

    const auto formatCoordinate = [&trailingZeros](double value) {
        return QString("%1").arg(value, 0, 'f', 3).replace(trailingZeros, "");
    };
    const auto formatXY = [&formatCoordinate](double coordX, double coordY) {
        return "X" + formatCoordinate(coordX) + " Y" + formatCoordinate(coordY);
    };
    const QStringList saved = m_powerCfg.currentPosition.split(",");
    const double savedX = QString().number(saved.value(0).toDouble(), 'f', 3).toDouble();
    const double savedY = QString().number(saved.value(1).toDouble(), 'f', 3).toDouble();
    const double savedZ = QString().number(saved.value(2).toDouble(), 'f', 3).toDouble();
    QString savedXText = formatCoordinate(savedX);
    QString savedYText = formatCoordinate(savedY);
    if (savedX < 1.0 && savedX > -1.0) {
        savedXText.replace("0.", ".");
    }
    if (savedY < 1.0 && savedY > -1.0) {
        savedYText.replace("0.", ".");
    }
    savedXY = formatXY(savedX, savedY);
    qDebug() << __func__ << " gCodePowerStr: " << savedXY << " gz: " << savedZ;

    QFile file(fileName);
    int resumePosition = -1;
    if (file.open(QIODevice::ReadOnly)) {
        file.seek(seekPosition);
        QStringList recentLines;
        recentLines.clear();
        bool found = false;
        bool foundZMarker = false;
        bool reachedLimit = false;
        while (!file.atEnd()) {
            if (m_stopBuild) {
                resumePosition = -1;
                break;
            }
            {
                const QByteArray raw = file.readLine();
                QString::fromAscii(raw.constData(), qstrnlen(raw.constData(), raw.size())).swap(line);
            }
            qDebug() << __func__ << "gcode_cmd: " << line;
            recentLines.prepend(line);
            if (recentLines.size() > 9000) {
                recentLines.clear();
            }
            position += line.size();
            line.trimmed().swap(line);

            if (line.contains(";Z:")) {
                const QString layerZ = line.split(";Z:").last();
                m_recoveryZ = layerZ;
                m_s164 = layerZ;
                qDebug() << __func__ << "strGcodez: " << layerZ;
                foundZMarker = true;
            }
            if (line.mid(0, 1) == ";") {
                continue;
            }

            if (line.contains("G1") || line.contains("G0") || line.contains("G2")
                || line.contains("G3") || line.contains("G92")) {
                if (line.contains("X")) {
                    ParseXYZEFField(line, "X").swap(x);
                    m_s15c = x;
                }
                if (line.contains("Y")) {
                    ParseXYZEFField(line, "Y").swap(y);
                    m_s160 = y;
                }
                if (line.contains("E")) {
                    ParseXYZEFField(line, "E").swap(e);
                    m_s168 = e;
                }
                if (line.contains("F")) {
                    ParseXYZEFField(line, "F").swap(feed);
                    m_s16c = feed;
                }
                lineXY = formatXY(x.toDouble(), y.toDouble());
                qDebug() << __func__ << "gCodePowerStr: " << savedXY << " gcodeStr:" << lineXY
                         << " strGcodez: " << markerZ << "gcode_e:" << e;
            }
            if (lineXY == savedXY) {
                qDebug() << __func__ << "realSize: " << position;
                resumePosition = position;
                found = true;
            }
            if (static_cast<qint64>(position) > static_cast<qint64>(savedPosition) + 0x80) {
                reachedLimit = true;
                break;
            }
        }

        if (reachedLimit) {
            if (found) {
                const int rowsToScan = (position <= savedPosition || feed.toInt() <= 6000) ? 5 : 30;
                qDebug() << __func__ << "size: " << rowsToScan << "gcode_f:" << feed;
                int backtrack = 0;
                for (int i = 0; i + 1 < recentLines.size(); ++i) {
                    const QString &previous = recentLines.at(i + 1);
                    const bool move = previous.contains("G1");
                    const bool hasX = previous.contains("X");
                    const bool hasY = previous.contains("Y");
                    if (move && hasX && hasY) {
                        ParseXYZEFField(previous, "X").swap(x);
                        ParseXYZEFField(previous, "Y").swap(y);
                        x.trimmed().swap(m_s15c);
                        y.trimmed().swap(m_s160);
                    }
                    if (move && previous.contains("E")) {
                        ParseXYZEFField(previous, "E").swap(e);
                        m_s168 = e;
                    }
                    qDebug() << __func__ << "i: " << i << "gLenStr.at(i)" << previous << "gcode_e:" << e;
                    if ((move && previous.contains("Z") && !hasX && !hasY) || i > rowsToScan) {
                        break;
                    }
                    backtrack += previous.size();
                }
                resumePosition -= backtrack;
                qDebug() << __func__ << "realSize: " << position << "seekSize:" << seekPosition
                         << "gLen:" << backtrack;
            } else {
                resumePosition = savedPosition;
            }
            if (!foundZMarker) {
                QString().number(savedZ, 'f', 2).swap(m_s164);
                m_recoveryZ = m_s164;
            }
        }
    }

    file.close();
    sync();
    return resumePosition;
}

// --- from serial_object_w25.cpp ---
int SerialObject::getRecoveryPrintSeek(QString fileName)
{
    QString line;
    QString x("0.0");
    QString y("0.0");
    QString e("0.0");
    QString z("0.0");
    QString feed("0.0");
    QString primaryXY("");
    QString secondaryXY("");
    QString lineXY;
    QRegExp trailingZeros;
    trailingZeros.setPattern("(\\.){0,1}0+$");

    openRecoveryProgressDialog(QFileInfo(fileName).size());
    const QString extension = fileName.split("/").last().split(QChar('.')).last().trimmed();
    int position = 0;
    if (extension == "gx") {
        QFile headerFile(fileName);
        headerFile.open(QIODevice::ReadOnly);
        GXFileHeader header;
        if (headerFile.read(reinterpret_cast<char *>(&header), sizeof(header)) >= static_cast<qint64>(sizeof(header))) {
            position = header.gcodeStart;
        }
        headerFile.close();
    }

    const int savedPosition = m_powerCfg.i10;
    const auto formatCoordinate = [&trailingZeros](double value) {
        return QString("%1").arg(value, 0, 'f', 3).replace(trailingZeros, "");
    };
    const auto formatXY = [&formatCoordinate](double coordX, double coordY) {
        return "X" + formatCoordinate(coordX) + " Y" + formatCoordinate(coordY);
    };
    const auto roundCoordinate = [](const QString &coordinate) {
        return QString().number(coordinate.toDouble(), 'f', 3).toDouble();
    };

    const QStringList primary = m_powerCfg.currentPosition.split(",");
    const double primaryX = roundCoordinate(primary.value(0));
    const double primaryY = roundCoordinate(primary.value(1));
    const double primaryZ = roundCoordinate(primary.value(2));
    QString primaryXText = formatCoordinate(primaryX);
    QString primaryYText = formatCoordinate(primaryY);
    if (primaryX < 1.0 && primaryX > -1.0) {
        primaryXText.replace("0.", ".");
    }
    if (primaryY < 1.0 && primaryY > -1.0) {
        primaryYText.replace("0.", ".");
    }
    primaryXY = formatXY(primaryX, primaryY);
    qDebug() << __func__ << " gCodePowerStr: " << primaryXY << " gz: " << primaryZ;

    const QStringList secondary = m_powerCfg.previousPosition.split(",");
    const double secondaryX = roundCoordinate(secondary.value(0));
    const double secondaryY = roundCoordinate(secondary.value(1));
    const double secondaryZ = roundCoordinate(secondary.value(2));
    QString secondaryXText = formatCoordinate(secondaryX);
    QString secondaryYText = formatCoordinate(secondaryY);
    if (secondaryX < 1.0 && secondaryX > -1.0) {
        secondaryXText.replace("0.", ".");
    }
    if (secondaryY < 1.0 && secondaryY > -1.0) {
        secondaryYText.replace("0.", ".");
    }
    secondaryXY = formatXY(secondaryX, secondaryY);
    qDebug() << __func__ << " gCodePowerStr2: " << secondaryXY << " gz2: " << secondaryZ;

    int primaryPosition = 0;
    int secondaryPosition = 0;
    bool foundPrimary = false;
    bool foundSecondary = false;
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly)) {
        file.seek(position);
        while (!file.atEnd() && !m_stopBuild) {
            {
                const QByteArray raw = file.readLine();
                QString::fromAscii(raw.constData(), qstrnlen(raw.constData(), raw.size())).swap(line);
            }
            position += line.size();
            m_recoveryMutex.lock();
            m_recoveryPrintSize = position;
            m_recoveryMutex.unlock();
            line.trimmed().swap(line);
            if (line.mid(0, 1) == ";") {
                continue;
            }

            if (line.contains("G1") || line.contains("G0") || line.contains("G2") || line.contains("G3")) {
                if (line.contains("X")) {
                    ParseXYZEFField(line, "X").swap(x);
                    m_s15c = x;
                }
                if (line.contains("Y")) {
                    ParseXYZEFField(line, "Y").swap(y);
                    m_s160 = y;
                }
                if (line.contains("Z")) {
                    ParseXYZEFField(line, "Z").swap(z);
                    m_s164 = z;
                }
                if (line.contains("E")) {
                    ParseXYZEFField(line, "E").swap(e);
                    m_s168 = e;
                }
                if (line.contains("F")) {
                    ParseXYZEFField(line, "F").swap(feed);
                    m_s16c = feed;
                }
            }

            const QString lineZText = QString().number(z.toDouble(), 'f', 2);
            const QString primaryZText = QString().number(primaryZ, 'f', 2);
            const QString secondaryZText = QString().number(secondaryZ, 'f', 2);
            const double lineZ = lineZText.toDouble();
            lineXY = formatXY(x.toDouble(), y.toDouble());
            if (lineXY == secondaryXY) {
                if (lineZText == secondaryZText) {
                    m_recoveryZ = lineZText;
                    qDebug() << __func__ << "gz2=checkz2 recovery find line";
                    foundSecondary = true;
                    secondaryPosition = position;
                    break;
                }
                if (lineZ - secondaryZ > 0.09) {
                    m_recoveryZ = secondaryZText;
                    qDebug() << __func__ << "gz2!=checkz2 recovery find line ";
                    foundSecondary = true;
                    secondaryPosition = position;
                    break;
                }
            }
            if (lineXY == primaryXY) {
                if (lineZText == primaryZText) {
                    m_recoveryZ = lineZText;
                    qDebug() << __func__ << "gz=checkz recovery find line";
                    foundPrimary = true;
                    primaryPosition = position;
                    break;
                }
                if (lineZ - primaryZ > 0.09) {
                    m_recoveryZ = primaryZText;
                    qDebug() << __func__ << "gz!=checkz recovery find line ";
                    foundPrimary = true;
                    primaryPosition = position;
                    break;
                }
            }
            if (position >= savedPosition) {
                m_recoveryZ = lineZText;
                break;
            }
        }
    }
    file.close();
    sync();
    closeRecoveryProgressDialog();
    m_recoveryPrintSize = 0;

    const int resumePosition = foundPrimary ? primaryPosition
                             : foundSecondary ? secondaryPosition : savedPosition;
    qDebug() << __func__ << " find1:" << foundPrimary << " find2:" << foundSecondary
             << " size1:" << primaryPosition << " size2:" << secondaryPosition
             << " realSize:" << resumePosition;
    return resumePosition;
}

// --- 0x000c62e4 serialPrint ---
void SerialObject::serialPrint(QString path, bool isRecovery)
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_powerCfg.s3 = QString::fromStdString(MainWindow::instMainWindow->m_appClient->getJobId());
    m_powerCfg.s4 = QString::fromStdString(MainWindow::instMainWindow->m_appClient->getPrintThumUrl());
    m_powerCfg.filePosition = m_i50;
    savePowerCfgFile();

    qDebug() << __FUNCTION__ << " path: " << path << " isRecovery: " << (isRecovery ? "true" : "false");
    m_b18 = false;
    sendGcodeCmd("G92 E0");
    m_printingMutex.lock();
    m_isPrinting = true;
    m_printingMutex.unlock();
    m_requestId = 0;

    sendGcodeCmd("CLEAR_PAUSE");
    sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1");

    int seekNumber = 0;
    QString fileExt = path.split("/").last().split(QChar('.')).last().trimmed();
    if (fileExt == "gx") {
        QFile headerFile(path);
        headerFile.open(QIODevice::ReadOnly);
        GXFileHeader header;
        if (headerFile.read(reinterpret_cast<char *>(&header), sizeof(header)) >= static_cast<qint64>(sizeof(header))) {
            seekNumber = header.gcodeStart;
        }
        headerFile.close();
    }

    if (isRecovery) {
        if (m_powerCfg.i10 > 0) {
            seekNumber = getRecoveryPrintSeekFromFile(path, m_powerCfg.i10);
        } else {
            seekNumber = getRecoveryPrintSeek(path);
        }
        qDebug() << __FUNCTION__ << "recovery seekNumber:" << seekNumber;
        sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000");
        sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=") + m_powerCfg.chamberFan);
        sendGcodeCmd(QString("M106 S") + m_powerCfg.coolRightFan + " T0");
        chamberFanValue(m_powerCfg.chamberFan.toFloat());
        coolRightFanValue(m_powerCfg.coolRightFan.toFloat());
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;

        setRightNozzleTemp(static_cast<int>(m_powerCfg.i1));
        setPlatformHeat(static_cast<int>(m_powerCfg.i2));
        waitArriveTemperature(true, true, false);

        sendGcodeCmd("G90");
        sendGcodeCmd("M114");
        QString m114Z = ParseXYZEFField(m_s164, "Z:");
        qDebug() << __FUNCTION__ << "M114: " << m114Z;

        double targetZ = m_recoveryZ.toDouble();
        double firstMoveZ = targetZ + 10.0;
        sendGcodeCmd(QString("G1 Z") + QString::number(firstMoveZ, 'f', 2) + " F800");
        qDebug() << __FUNCTION__ << "recovery first move z: " << firstMoveZ;

        sendGcodeCmd(QString("G92 E") + m_s168);
        sendGcodeCmd(QString("G1 E") + m_s168 + " F300");

        double rx = m_s15c.toDouble();
        double ry = m_s160.toDouble();
        sendGcodeCmd(QString("G1 X") + QString::number(rx, 'f', 3) + " Y" + QString::number(ry, 'f', 3) + " F12000");
        qDebug() << __FUNCTION__ << "recovery first move x/y: " << rx << ry;
        sendGcodeCmd(QString("G1 Z") + QString::number(targetZ, 'f', 2) + " F900");

        QString speedCmd = QString("M220 S") + QString::number(m_powerCfg.speedPrinting);
        qDebug() << __FUNCTION__ << "recovery speedCmd: " << speedCmd;
        sendGcodeCmd(speedCmd);
    } else {
        printStartSendGcode();
    }

    qDebug() << __FUNCTION__ << "seekNumber: " << seekNumber;
    QString relPath = path;
    relPath.replace("/data/", "");
    sendGcodeCmd("M21");
    sendGcodeCmd(QString("M23 /") + relPath);
    if (seekNumber > 0) {
        sendGcodeCmd(QString("M26 S") + QString::number(seekNumber));
    }
    sendGcodeCmd("M24");
    printGcodeLoaded();

    bool wasPaused = false;
    while (!m_stopBuild) {
        VirtualSdcardInfo info;
        getVSInfoFilament(info);
        if (m_buildPaused && !wasPaused) {
            qDebug() << __FUNCTION__ << "M25 will paused";
            printPause();
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000");
            sendGcodeCmd("M400");
            sendGcodeCmd("M25");
            sendGcodeCmd("SAVE_GCODE_STATE NAME=PAUSE_state");
            int nozzleTemp = getNozzleRightTargetTemp();
            int bedTemp = getBedTargetTemp();
            qDebug() << __FUNCTION__ << " Pause pos " << "z:" << m_s164;
            sendGcodeCmd("G1 X108 Y108 F3000");
            pausePrintDo();
            printPauseFinish();
            readM25();
            wasPaused = true;
            qDebug() << __FUNCTION__ << "resume heat nozzle/bed pause get: " << nozzleTemp << bedTemp;
        } else if (!m_buildPaused && wasPaused) {
            printResume();
            qDebug() << __FUNCTION__ << "resume heat nozzle/bed cfg: " << m_powerCfg.i1 << m_powerCfg.i2;
            resumePrintPreHeating();
            waitArriveTemperature(true, true, false);
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
            sendGcodeCmd("RESTORE_GCODE_STATE NAME=PAUSE_state MOVE=1");
            sendGcodeCmd("M24");
            printResumeFinish(true);
            wasPaused = false;
        }
        if (info.state == "paused") {
            sleep(1);
            continue;
        }
        if (info.state == "cancelled") {
            break;
        }
        usleep(200000);
    }

    if (m_stopBuild) {
        sendGcodeCmd("CANCEL_PRINT");
        printCancel();
    } else {
        printCompleted();
    }

    sendGcodeCmd("M400");
    sendGcodeCmd("G1 X100 Y100 F12000");
    sendGcodeCmd("BED_MESH_CLEAR");
    sendGcodeCmd("SDCARD_RESET_FILE");
    sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0");
    sendGcodeCmd("SET_GCODE_OFFSET Z=0 MOVE=1");
    sendGcodeCmd("M220 S100");
    sendGcodeCmd("M82");
    closeLoopFan();
    initPrinterFan();
    powerSavingParamClear();
    savePowerCfgFile();
    deletePrinterData();

    system("echo 3 > /proc/sys/vm/drop_caches");
    system("dmesg > /data/logFiles/dmesg.complete.log");
    system("cp /proc/meminfo /data/logFiles/meminfo.complete.log");
    sync();

    qDebug() << __FUNCTION__ << "m_isCompletePrint: " << (m_isCompletePrint ? "ON" : "OFF");
    m_printingMutex.lock();
    m_isPrinting = false;
    m_printingMutex.unlock();
    getConfigFile()->configFile()->getGuideStatus();
}

// --- 0x000c9054 printFile ---
void SerialObject::printFile(const QString &fileName, bool isRecovery)
{
    qDebug() << __FUNCTION__ << "path: " << fileName;
    QString line("");
    QString x("");
    QString y("");
    QString z("");
    QString e("");
    QString f("");

    QFileInfo info(fileName);
    QFile file(fileName);
    bool isGx = (info.suffix() == "gx");
    GXFileHeader header = {};
    int wholeRows = 0;

    if (isGx) {
        qDebug() << __FUNCTION__ << "is Gx";
        if (file.open(QIODevice::ReadOnly)) {
            wholeRows = seekNumOfRowsOfFile(file, &header, isRecovery);
            file.close();
        }
        qDebug() << __FUNCTION__ << "Gx open again";
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return;
        }
        qDebug() << __FUNCTION__ << "Whole rows: " << wholeRows;
    } else if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    if (isRecovery) {
        sendGcodeCmd(QString("M106 S") + m_powerCfg.coolRightFan + " T0");
        sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=") + m_powerCfg.chamberFan);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;

        setRightNozzleTemp(static_cast<int>(m_powerCfg.i1));
        setPlatformHeat(static_cast<int>(m_powerCfg.i2));
        waitArriveTemperature(true, true, false);

        sendGcodeCmd(QString("G92 E") + m_s168);
        sendGcodeCmd(QString("G1 E") + m_s168 + " F800");
        double rx = m_s15c.toDouble();
        double ry = m_s160.toDouble();
        double rz = m_recoveryZ.toDouble();
        sendGcodeCmd(QString("G1 X") + QString::number(rx, 'f', 3) + " Y" + QString::number(ry, 'f', 3) + " F2000");
        qDebug() << __FUNCTION__ << "recovery first move x/y: " << rx << ry;
        sendGcodeCmd(QString("G1 Z") + QString::number(rz, 'f', 2) + " F2000");
        qDebug() << __FUNCTION__ << "recovery first move z: " << rz;
        sendGcodeCmd("M400");

        QString zOffsetCmd = QString("SET_GCODE_OFFSET Z=") + m_powerCfg.zAdjustPrinting + " MOVE=1";
        qDebug() << __FUNCTION__ << "recovery zoffset: " << zOffsetCmd;
        sendGcodeCmd(zOffsetCmd);

        QString speedCmd = QString("M220 S") + QString::number(m_powerCfg.speedPrinting);
        qDebug() << __FUNCTION__ << "recovery speedCmd: " << speedCmd;
        sendGcodeCmd(speedCmd);
    } else {
        printStartSendGcode();
    }

    int row = 0;
    while (!file.atEnd() && !m_stopBuild) {
        if (m_buildPaused) {
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000");
            sendGcodeCmd("PAUSE");
            qDebug() << __FUNCTION__ << " Pause pos " << "z:" << m_s164 << "e:" << m_s168;
            sendGcodeCmd("G1 X108 Y108 F3000");
            while (m_buildPaused && !m_stopBuild) {
                sleep(1);
            }
            if (!m_stopBuild) {
                sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
                sendGcodeCmd("RESUME");
            }
        }

        line = QString(file.readLine()).trimmed();
        ++row;
        if (line.isEmpty() || line.startsWith(";")) {
            if (line.contains(";layer:") || line.contains(";LAYER_CHANGE")) {
                qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << " update layer";
            }
            continue;
        }

        if (line.contains("G0") || line.contains("G1") || line.contains("G2") || line.contains("G3")) {
            if (line.contains("X")) x = ParseXYZEFField(line, "X");
            if (line.contains("Y")) y = ParseXYZEFField(line, "Y");
            if (line.contains("Z")) z = ParseXYZEFField(line, "Z");
            if (line.contains("E")) e = ParseXYZEFField(line, "E");
            if (line.contains("F")) f = ParseXYZEFField(line, "F");
        }
        if (line.contains("M104")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M104 S") + QString::number(s) + (line.contains("T1") ? " T1" : " T0"));
        } else if (line.contains("M109")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M109 S") + QString::number(s));
            waitArriveTemperature(true, false, false);
        } else if (line.contains("M140")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M140 S") + QString::number(s));
        } else if (line.contains("M190")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M190 S") + QString::number(s));
            waitArriveTemperature(false, true, false);
        } else if (line.contains("M25")) {
            m_buildPaused = true;
        } else if (line.contains("M18") || line.contains("M84")) {
            sendGcodeCmd(line);
        } else if (line.contains("G28") || line.contains("G91") || line.contains("G92")) {
            sendGcodeCmd(line);
        } else if (line.contains("M106") || line.contains("M107") || line.contains("M73")) {
            sendGcodeCmd(line);
        } else {
            sendGcodeCmd(line);
        }
        usleep(1000);
    }

    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115");
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0");
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=165");
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1");
    file.close();
}
