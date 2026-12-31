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

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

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

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
} // namespace ffsdk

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
    bool b0;
    bool b1;
    bool chamberFan;
    bool b3;
    bool light;
    bool loopFanOn;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn;
    bool b11;
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
};
static_assert(sizeof(FanRunInfo) == 0x24, "FanRunInfo size");

namespace std {
template <>
struct default_delete<FanRunInfo> {
    void operator()(FanRunInfo *p) const {
        delete p;
    }
};
} // namespace std

class Config {
public:
    void setInternalFilter(bool val);
    void setExternalFilter(bool val);
    int getGuideStatus();
    bool getInternalFilter();
    bool getExternalFilter();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance();
};
template <typename T> Mutex Singleton<T>::m_mutex;
template <typename T> std::unique_ptr<T> Singleton<T>::m_instance;
template <typename T>
inline T *Singleton<T>::instance()
{
    if (!Singleton<T>::m_instance) {
        MutexLocker locker(&Singleton<T>::m_mutex);
        if (!Singleton<T>::m_instance) {
            Singleton<T>::m_instance.reset(new T());
        }
    }
    return Singleton<T>::m_instance.get();
}
template FanRunInfo *Singleton<FanRunInfo>::instance();
} // namespace ffsdk


struct PrintContinueConfig;

class AppClient {
public:
    std::string getJobId();
    std::string getPrintThumUrl();
};

class CPowerSavingModeFile {
public:
    void getPowerSavingMode(PrintContinueConfig &cfg);
    void setPowerSavingMode(PrintContinueConfig cfg);
};
CPowerSavingModeFile *PowerSavingModeFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getBedRealTemp();
    QString getErrorCode();
    void setErrorCode(QString code);
    QString getPrintFileName();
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

struct RecoveryPrintInfo {
    int m_i158;
    QString m_s15c;
    QString m_s160;
    QString m_s164;
    QString m_s168;
    QString m_s16c;
    QString m_recoveryZ;
    bool m_b174;
    bool m_b175;
    bool m_b176;
    bool m_b177;
    bool m_b178;
    bool m_b179;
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
    float m_ia0;                        // +0xa0
    float m_ia4;                        // +0xa4
    int m_ia8;                          // +0xa8
    QString m_strAc;                    // +0xac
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
    RecoveryPrintInfo m_rpi;            // +0x158 (36B -> +0x17c)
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
    void setCoolRightFanValue(float value);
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

    void slot_bedMeshInfo(QString);
    void setShutDown();
    void setChamberFanControl(float val);
    void setCoolLeftFanControl(float val);
    void setCoolRightFanControl(float val);
    void setClearFanControl(bool enable);
    void setttingClearFan(bool enable);
    void stopBuild();
    void sendG28Status(bool status);
    void closeRealPthread();
    void startRecvPthread();
    void doApiAsyncRecv();
    void setRecvId(int id);
    int getRecvId();
    void setRightFilamentDetect(bool enable);
    void setSaveConfig(bool enable);
    void setConnectFlashPrint(bool connected);
    bool getE0Filament();
    void setTemperatureStr(QString str);
    void setAsynGcodeAdjustSpeed(QString cmd);
    void setAsynGcodeAdjustZ(QString cmd);
    void setAsynGcodeAdjustRightCoolFan(QString cmd, QString val);
    void setAsynGcodeAdjustChamberFan(QString cmd, QString val);
    void setIsPrinting(bool printing);
    bool isPrinting();
    void setCanPoweroff(bool enable);
    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s);
    void setCurrentPrintFilamentLength(float len);
    float getCurrentPrintFilamentLength();
    bool getHomedStatus();
    void apiClientClose();
    void apiClientOpen();
    void hostHappendError();
    void setRecoveryPrintSize(int size);
    int getRecoveryPrintSize();
    float getCoolRightFanValue();
    void setRealPrintSpeed(int speed);
    int getRealPrintSpeed();
    void printFileTemperature(int temp);
    void setzAdjustPrinting(QString val);
    void setSpeedPrinting(int speed);
    void doCalibrationBeforePrinting();
    void doDelayCmd(QString cmd);
    QString cmdProbeCalibration();
    QString cmdBedCalibration();
    QString cmdShaperCalibration();
    void cmdPidCalibration();
    void setNozzleHeat(int temp);
    void printNow();
    void sigDelayCmd(QString cmd);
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
    void printHappendError();
    void serialPrint(QString path, bool isRecovery);
    bool printFile(const QString &fileName, bool isRecovery);

};

static_assert(offsetof(SerialObject, m_requestId) == 0x20, "m_requestId");
static_assert(offsetof(SerialObject, m_powerCfg) == 0xb4, "m_powerCfg");
static_assert(offsetof(SerialObject, m_powerCfgMutex) == 0x120, "m_powerCfgMutex");
static_assert(offsetof(SerialObject, m_rpi) == 0x158, "m_rpi");
static_assert(offsetof(SerialObject, m_nozzleRightRealTemp) == 0x198, "m_nozzleRightRealTemp");
static_assert(offsetof(SerialObject, m_vsInfo) == 0x1b4, "m_vsInfo");
static_assert(offsetof(SerialObject, m_layerHeight) == 0x1e0, "m_layerHeight");
static_assert(sizeof(SerialObject) == 0x1e4, "SerialObject size mismatch");

namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
} // namespace mqtt
QString SerialObject::m_dev;

// --- 0x000b5500..0x000b5860 ---
void SerialObject::slot_bedMeshInfo(QString)
{
}

void SerialObject::setShutDown()
{
}

void SerialObject::setChamberFanControl(float val)
{
    m_chamberFanEnabled = true;
    QString tmp;
    m_powerCfg.chamberFan = tmp.number(val);
}

void SerialObject::setCoolLeftFanControl(float val)
{
    m_coolLeftFanEnabled = true;
    QString tmp;
    m_powerCfg.coolLeftFan = tmp.number(val);
}

void SerialObject::setCoolRightFanControl(float val)
{
    m_coolRightFanEnabled = true;
    QString tmp;
    m_powerCfg.coolRightFan = tmp.number(val);
}

void SerialObject::setClearFanControl(bool enable)
{
    m_clearFanEnabled = true;
    if (enable) {
        m_powerCfg.clearFan = "1.0";
    } else {
        m_powerCfg.clearFan = "0.0";
    }
}

void SerialObject::setttingClearFan(bool enable)
{
    if (enable) {
        clearFanValue(100.0f);
        m_powerCfg.clearFan = "1.0";
    } else {
        clearFanValue(0.0f);
        m_powerCfg.clearFan = "0.0";
    }
}

void SerialObject::stopBuild()
{
    m_stopBuild = true;
}

void SerialObject::sendG28Status(bool status)
{
    m_sendG28Status = status;
}

void SerialObject::closeRealPthread()
{
    if (m_realPthread != 0) {
        pthread_cancel(m_realPthread);
        pthread_join(m_realPthread, 0);
        m_realPthread = 0;
    }
}

void SerialObject::startRecvPthread()
{
}

void *pthreadAsyncRecv(void *)
{
    return 0;
}

void SerialObject::doApiAsyncRecv()
{
}

void SerialObject::setRecvId(int id)
{
    m_recvIdMutex.lock();
    m_recvId = id;
    m_recvIdMutex.unlock();
}

int SerialObject::getRecvId()
{
    m_recvIdMutex.lock();
    int ret = m_recvId;
    m_recvIdMutex.unlock();
    return ret;
}

void SerialObject::setRightFilamentDetect(bool enable)
{
    m_rightFilamentDetect = enable;
}

void SerialObject::setSaveConfig(bool enable)
{
    m_saveConfig = enable;
}

void SerialObject::setConnectFlashPrint(bool connected)
{
    m_connectFlashPrint = connected;
}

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
// --- 0x000b76ac..0x000b76c8 ---
void SerialObject::setRecoveryPrintSize(int size)
{
    m_recoveryMutex.lock();
    m_recoveryPrintSize = size;
    m_recoveryMutex.unlock();
}

int SerialObject::getRecoveryPrintSize()
{
    m_recoveryMutex.lock();
    int ret = m_recoveryPrintSize;
    m_recoveryMutex.unlock();
    return ret;
}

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
// --- 0x000b59f4..0x000b5d44 ---
bool SerialObject::getE0Filament()
{
    m_e0Mutex.lock();
    bool ret = m_isE0Filament;
    m_e0Mutex.unlock();
    return ret;
}

void SerialObject::setTemperatureStr(QString str)
{
    QMutexLocker locker(&m_temperatureMutex);
    m_temperatureStr = str;
}

float SerialObject::getNozzleRightRealTemp()
{
    QMutexLocker locker(&m_mutex2c);
    return m_nozzleRightRealTemp;
}

float SerialObject::getNozzleRightTargetTemp()
{
    QMutexLocker locker(&m_mutex2c);
    return m_nozzleRightTargetTemp;
}

float SerialObject::getWeightValue()
{
    QMutexLocker locker(&m_mutex2c);
    return m_weightValue;
}

float SerialObject::getTvocValue()
{
    QMutexLocker locker(&m_mutex2c);
    return m_tvocValue;
}

float SerialObject::getBedRealTemp()
{
    QMutexLocker locker(&m_mutex2c);
    return m_bedRealTemp;
}

float SerialObject::getBedTargetTemp()
{
    QMutexLocker locker(&m_mutex2c);
    return m_bedTargetTemp;
}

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

// --- 0x000b6478..0x000b6758 ---
void SerialObject::setAsynGcodeAdjustSpeed(QString cmd)
{
    m_rpi.m_b174 = false;
    sigDelayCmd(cmd);
}

void SerialObject::setAsynGcodeAdjustZ(QString cmd)
{
    m_rpi.m_b175 = false;
    sigDelayCmd(cmd);
}

void SerialObject::setAsynGcodeAdjustRightCoolFan(QString cmd, QString val)
{
    m_rpi.m_b177 = false;
    m_powerCfg.coolRightFan = val;
    sigDelayCmd(cmd);
}

void SerialObject::setAsynGcodeAdjustChamberFan(QString cmd, QString val)
{
    m_rpi.m_b178 = false;
    m_powerCfg.chamberFan = val;
    sigDelayCmd(cmd);
}

void SerialObject::setIsPrinting(bool printing)
{
    m_printingMutex.lock();
    m_isPrinting = printing;
    m_printingMutex.unlock();
}

bool SerialObject::isPrinting()
{
    m_printingMutex.lock();
    bool ret = m_isPrinting;
    m_printingMutex.unlock();
    return ret;
}

void SerialObject::setCanPoweroff(bool enable)
{
    m_canPoweroff = enable;
}

void SerialObject::setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s)
{
    m_vsMutex.lock();
    m_vsInfo.active = b2;
    m_vsInfo.progress = f1;
    m_vsInfo.fileSize = i1;
    m_vsInfo.filePosition = i2;
    m_vsInfo.paused = b1;
    m_vsInfo.state = s;
    m_vsMutex.unlock();
}

void SerialObject::getVSInfoFilament(VirtualSdcardInfo &out)
{
    m_vsMutex.lock();
    out.paused = m_vsInfo.paused;
    out.active = m_vsInfo.active;
    out.state = m_vsInfo.state;
    out.progress = m_vsInfo.progress;
    out.fileSize = m_vsInfo.fileSize;
    out.filePosition = m_vsInfo.filePosition;
    m_vsMutex.unlock();
}

void SerialObject::setCurrentPrintFilamentLength(float len)
{
    m_filamentLenMutex.lock();
    m_currentPrintFilamentLength = len;
    m_filamentLenMutex.unlock();
}

float SerialObject::getCurrentPrintFilamentLength()
{
    m_filamentLenMutex.lock();
    float ret = m_currentPrintFilamentLength;
    m_filamentLenMutex.unlock();
    return ret;
}

void SerialObject::setHomedStatus(std::string status)
{
    m_homedMutex.lock();
    if (status.compare("xyz") == 0)
        m_flag1b0 = true;
    else
        m_flag1b0 = false;
    m_homedMutex.unlock();
}

bool SerialObject::getHomedStatus()
{
    m_homedMutex.lock();
    bool ret = m_flag1b0;
    m_homedMutex.unlock();
    return ret;
}

void SerialObject::apiClientClose()
{
    m_clientApi->clientClose();
}

void SerialObject::apiClientOpen()
{
    m_clientApi->clientOpen();
}

void SerialObject::hostHappendError()
{
    m_hostHappendError = true;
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

// --- 0x000b7840..0x000b78c0 ---
void SerialObject::setCoolRightFanValue(float val)
{
    m_coolRightFanMutex.lock();
    m_coolRightFanValue = val;
    m_coolRightFanMutex.unlock();
}

float SerialObject::getCoolRightFanValue()
{
    m_coolRightFanMutex.lock();
    float ret = m_coolRightFanValue;
    m_coolRightFanMutex.unlock();
    return ret;
}

void SerialObject::setRealPrintSpeed(int speed)
{
    m_realPrintSpeedMutex.lock();
    m_realPrintSpeed = speed;
    m_realPrintSpeedMutex.unlock();
}

int SerialObject::getRealPrintSpeed()
{
    m_realPrintSpeedMutex.lock();
    int ret = m_realPrintSpeed;
    m_realPrintSpeedMutex.unlock();
    return ret;
}

void SerialObject::printFileTemperature(int temp)
{
    m_printFileTemperature = temp;
}

void SerialObject::loadPowerCfgFile()
{
    QMutexLocker locker(&m_powerCfgMutex);
    PowerSavingModeFile()->getPowerSavingMode(m_powerCfg);
    m_powerStr = m_powerCfg.status;
}

void SerialObject::savePowerCfgFile()
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerCfg.excludeObjects = m_powerStr;
    PowerSavingModeFile()->setPowerSavingMode(m_powerCfg);
}

// --- 0x000b7c38..0x000b7c4c ---
void SerialObject::setzAdjustPrinting(QString val)
{
    m_powerCfg.zAdjustPrinting = val;
    savePowerCfgFile();
}

void SerialObject::setSpeedPrinting(int speed)
{
    m_powerCfg.speedPrinting = speed;
    savePowerCfgFile();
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
    m_filamentMisses = 0;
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
    m_ia4 = 0.0f;
    m_ia0 = 0.0f;
    m_zRealValue = 0;
    m_eRealValue = 0;
    m_filamentReported = 0;
    m_ia8 = 0;
    m_realPthread = 0;
    m_chamberFanEnabled = false;
    m_coolLeftFanEnabled = false;
    m_coolRightFanEnabled = false;
    m_clearFanEnabled = false;
    m_rpi.m_i158 = 0;
    m_rpi.m_s168 = "0.0";
    m_rpi.m_s15c = "0.0";
    m_rpi.m_s160 = "0.0";
    m_rpi.m_s164 = "0.0";
    m_rpi.m_s16c = "0.0";
    m_rpi.m_b174 = false;
    m_rpi.m_b175 = false;
    m_rpi.m_b176 = false;
    m_rpi.m_b177 = false;
    m_rpi.m_b178 = false;
    m_rpi.m_b179 = false;
    m_s17c = "";
    m_s180 = "";
    m_s184 = "";
    m_s188 = "";
    m_s18c = "";
    m_s190 = "";
    m_str58 = "";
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
// --- 0x000b8968..0x000b8b60 ---
SerialObject::~SerialObject()
{
}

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
    qCritical() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << " " << 445 << "close serial device";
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
        ifs.read(reinterpret_cast<char *>(&header), sizeof(header));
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
        replies = QString().fromStdString(packet).split("\x03");
        pending = true;
        for (int index = 0; index < replies.size(); ++index) {
            Json::Value root;
            const std::string reply = replies.at(index).trimmed().toStdString();
            if (!Json::Reader().parse(reply, root, true)) {
                qDebug() << __func__ << "Json::Reader().parse error";
                continue;
            } else if (root.isObject()) {
                if (root.isMember("key")) {
                    if (root["key"].asInt() == 99999999) {
                        if (root.isMember("params")) {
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
                    }
                }
                if (root.isMember("id")) {
                    const int id = root["id"].asInt();
                    if (id == m_requestId) {
                        if (original == "M114" || original.contains("G28")) {
                            response = positionResponse.toStdString();
                        }
                        pending = false;
                        continue;
                    } else if (id == 98888888) {
                        sigQueryResponse(QString().fromStdString(reply));
                        pending = false;
                        continue;
                    }
                }
            } else {
                QString id = "\"id\":" + QString().number(m_requestId);
                if (QString().fromStdString(reply).contains(id)
                    || QString().fromStdString(reply).contains("98888888")) {
                    pending = false;
                    continue;
                } else {
                    qWarning() << __func__ << "root is not object ";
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
// --- 0x000bb3a0..0x000bb474 ---
void SerialObject::doCalibrationBeforePrinting()
{
    sendGcodeCmd("PROBE_CALIBRATE", true, API_TYPE_0, false, false);
    sendGcodeCmd("Z_OFFSET_APPLY_PROBE", true, API_TYPE_0, false, false);
}

void SerialObject::doDelayCmd(QString cmd)
{
    sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
}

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
// --- 0x000bb7f0..0x000bb940 ---
QString SerialObject::cmdProbeCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("PROBE_CALIBRATE", true, API_TYPE_0, false, false);
    m_sendG28Status = false;
    return res;
}

QString SerialObject::cmdBedCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("BED_MESH_CALIBRATE", true, API_TYPE_0, false, true);
    m_sendG28Status = false;
    return res;
}

QString SerialObject::cmdShaperCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("SHAPER_CALIBRATE", true, API_TYPE_0, false, true);
    m_sendG28Status = false;
    return res;
}

void SerialObject::cmdPidCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=260", true, API_TYPE_0, false, true);
    m_sendG28Status = false;
}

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
bool SerialObject::homeManager(bool homeX, bool homeY, bool homeZ)
{
    QString xResponse;
    QString yResponse;
    QString zResponse;
    m_sendG28Status = true;
    for (int attempt = 0; attempt < 5; ++attempt) {
        bool ok = false;
        if (homeZ) {
            zResponse = sendGcodeCmd("G28 Z", true, API_TYPE_0, false, false);
            if (zResponse.contains("!!")) {
                qDebug() << __func__ << "zStr: " << zResponse << " try: " << attempt;
                continue;
            }
            ok = true;
        }
        if (homeX) {
            xResponse = sendGcodeCmd("G28 X", true, API_TYPE_0, false, false);
            if (xResponse.contains("!!")) {
                qDebug() << __func__ << "xStr: " << xResponse << " try: " << attempt;
                continue;
            }
            ok = true;
        }
        if (homeY) {
            yResponse = sendGcodeCmd("G28 Y", true, API_TYPE_0, false, false);
            if (yResponse.contains("!!")) {
                qDebug() << __func__ << "yStr: " << yResponse << " try: " << attempt;
                continue;
            }
            ok = true;
        }
        if (ok) {
            break;
        }
    }
    sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_sendG28Status = false;

    if ((zResponse.contains("triggered after retract") || zResponse.contains("!! No trigger") || zResponse.contains("timeout during")) && homeZ) {
        if (zResponse.contains("triggered after retract")) {
            showSerialError(
                "E0014: " + staticMetaObject.tr("Endstop z still triggered after retract.", 0), "E0014", true);
        } else if (zResponse.contains("!! No trigger")) {
            showSerialError(
                "E0014: " + staticMetaObject.tr("No trigger on probe.\nplease check level sensor.", 0), "E0014", true);
        } else if (zResponse.contains("timeout during")) {
            showSerialError("E0014: " + staticMetaObject.tr("Timeout during homing z.", 0), "E0014", true);
        } else {
            showSerialError("E0014: " + staticMetaObject.tr("Z-Axis go home error.", 0), "E0014", true);
        }
        return false;
    }

    // Stock selects the error category from the Z response for all axes.
    if ((yResponse.contains("triggered after retract") || yResponse.contains("!! No trigger") || yResponse.contains("timeout during")) && homeY) {
        if (zResponse.contains("triggered after retract")) {
            showSerialError(
                "E0013: " + staticMetaObject.tr("Endstop y still triggered after retract.", 0), "E0013", true);
        } else if (zResponse.contains("!! No trigger")) {
            showSerialError(
                "E0013: " + staticMetaObject.tr("No trigger on probe.\nplease check level sensor.", 0), "E0013", true);
        } else if (zResponse.contains("timeout during")) {
            showSerialError("E0013: " + staticMetaObject.tr("Timeout during homing y.", 0), "E0013", true);
        } else {
            showSerialError("E0013: " + staticMetaObject.tr("Y-Axis go home error.", 0), "E0013", true);
        }
        return false;
    }

    if ((xResponse.contains("triggered after retract") || xResponse.contains("!! No trigger") || xResponse.contains("timeout during")) && homeX) {
        if (zResponse.contains("triggered after retract")) {
            showSerialError(
                "E0012: " + staticMetaObject.tr("Endstop x still triggered after retract.", 0), "E0012", true);
        } else if (zResponse.contains("!! No trigger")) {
            showSerialError("E0012: " + staticMetaObject.tr("No trigger on probe.\nplease check level sensor.", 0), "E0012", true);
        } else if (zResponse.contains("timeout during")) {
            showSerialError("E0012: " + staticMetaObject.tr("Timeout during homing x.", 0), "E0012", true);
        } else {
            showSerialError("E0012: " + staticMetaObject.tr("X-Axis go home error.", 0), "E0012", true);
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
    m_rpi.m_i158 = 0;
    m_rpi.m_s168 = "0.0";
    m_rpi.m_s15c = "0.0";
    m_rpi.m_s160 = "0.0";
    m_rpi.m_s164 = "0.0";
    m_rpi.m_s16c = "0.0";
    m_rpi.m_b174 = false;
    m_rpi.m_b175 = false;
    m_rpi.m_b176 = false;
    m_rpi.m_b177 = false;
    m_rpi.m_b178 = false;
    m_rpi.m_b179 = false;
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
// --- 0x000bd690 ---
void *pthreadM105(void *arg)
{
    SerialObject *obj = static_cast<SerialObject *>(arg);
    qCritical() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    while (true) {
        obj->hostHeartCheckTemperature();
        sleep(1);
    }
}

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
// --- 0x000bda4c..0x000bda50 ---
void SerialObject::setNozzleHeat(int temp)
{
    setRightNozzleTemp(temp);
}

void SerialObject::pausePrintDo()
{
    setRightNozzleTemp(0);
    sendGcodeCmd("M106 S0 T0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, API_TYPE_0, false, false);
}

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
    if (m_powerCfg.targetNozzleTemperature > 10) {
        setRightNozzleTemp(m_powerCfg.targetNozzleTemperature);
    } else {
        setRightNozzleTemp(m_printFileTemperature);
    }
    setPlatformHeat(m_powerCfg.platformTemperature);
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
    if (!Json::Reader().parse(document, root)) {
        qDebug() << __func__ << "parse register response data error\n";
    } else if (root.isObject()) {
        if (root.isMember("result") && root.isMember("id")) {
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

        setVSInfoFilament(paused, active, progress, fileSize, filePosition, printState);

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
            if (isPrinting() && !m_buildPaused) {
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
                m_powerCfg.i10 = filePosition;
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
        }
    } else {
        qDebug() << __func__ << " json is not object";
    }
}

// --- from serial_object_api_response.cpp ---
// ADDRESS: FIRMWAREEXE 0x000bef98
// SYMBOL: _ZN12SerialObject13doApiResponseE7QString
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

    if (m_b17) {
        if (!line.contains("action:paused")) {
        } else {
            m_b17 = false;
        }
    }
    if (m_stopBuild) {
        if (line.contains("action:cancel")) {
            m_b73 = true;
        }
    }

    if (isPrinting() && m_lastProgress >= 0.4) {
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
        const double rawX = saved.at(0).toDouble();
        const double rawY = saved.at(1).toDouble();
        const double rawZ = saved.at(2).toDouble();
        const double savedX = QString().number(rawX, 'f', 3).toDouble();
        const double savedY = QString().number(rawY, 'f', 3).toDouble();
        recoveryZ = QString().number(rawZ, 'f', 3).toDouble();
        QString formattedX = QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "");
        QString formattedY = QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
        if (savedX < 1.0 && savedX > -1.0) {
            formattedX.replace("0.", ".");
        }
        if (savedY < 1.0 && savedY > -1.0) {
            formattedY.replace("0.", ".");
        }

        recoveryXY = "X" + QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "") + " Y" + QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
        qDebug() << __func__ << " gCodePowerStr: " << recoveryXY << " gz: " << recoveryZ;
    }

    if (header) {
        file.seek(static_cast<uint32_t>(header->gcodeStart));
    }

    int rows = 0;
    int belowLine = 0;
    bool found = false;
    int stableLine = 0;
    bool stableZ = false;
    int sameZCount = 0;
    double previousZ = 0;

    while (!file.atEnd()) {
        ++rows;
        line = file.readLine().trimmed();
        if (recovery && !found) {
            if (line.mid(0, 1) == ";") continue;

        if (line.contains("G1") || line.contains("G0") || line.contains("G2") || line.contains("G3")) {
            if (line.contains("X")) {
                x = ParseXYZEFField(line, "X");
                m_rpi.m_s15c = x;
            }
            if (line.contains("Y")) {
                y = ParseXYZEFField(line, "Y");
                m_rpi.m_s160 = y;
            }
            if (line.contains("Z")) {
                z = ParseXYZEFField(line, "Z");
                m_rpi.m_s164 = z;
            }
            if (line.contains("E")) {
                e = ParseXYZEFField(line, "E");
                m_rpi.m_s168 = e;
            }
            if (line.contains("F")) {
                feed = ParseXYZEFField(line, "F");
                m_rpi.m_s16c = feed;
            }
        }

        const QString lineZText = QString().number(z.toDouble(), 'f', 2);
        const QString savedZText = QString().number(recoveryZ, 'f', 2);
        const double lineZ = lineZText.toDouble();
        lineXY = "X" + QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, "") + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
        if (lineXY == recoveryXY) {
            if (lineZText == savedZText) {
                m_rpi.m_i158 = rows;
                m_rpi.m_recoveryZ = lineZText;
                qDebug() << __func__ << "gz=checkz recovery find line: " << rows;
                found = true;
            } else if (lineZ - recoveryZ > 0.09) {
                m_rpi.m_i158 = rows;
                m_rpi.m_recoveryZ = savedZText;
                qDebug() << __func__ << "gz!=checkz recovery find line: " << rows;
                found = true;
            }
        }

        if (recoveryZ > lineZText.toDouble() && !stableZ) {
            belowLine = rows;
        }
        if (lineZText.toDouble() - recoveryZ >= 0.0
            && lineZText.toDouble() - recoveryZ < 0.3 && !stableZ) {
            if (previousZ != lineZText.toDouble()) {
                previousZ = lineZText.toDouble();
                sameZCount = 0;
                stableZ = false;
            } else {
                if (++sameZCount >= 10) {
                    sameZCount = 0;
                    stableLine = rows;
                    stableZ = true;
                } else {
                    stableZ = false;
                }
            }
            qDebug() << __func__ << " find eoffset and maxz: " << stableLine
                     << " find: " << found;
        }
        }
    }

    if (!found) {
        if (stableLine == 0) {
            m_rpi.m_i158 = belowLine;
        } else if (stableLine > belowLine) {
            m_rpi.m_i158 = stableLine;
        } else {
            m_rpi.m_i158 = belowLine;
        }
        qDebug() << __func__ << "isFind = false; minz/maxz: " << belowLine << "/" << stableLine
                 << " result: " << m_rpi.m_i158 << " line: " << rows;
    }
    if (m_rpi.m_i158 <= 0) {
        m_rpi.m_i158 = 0;
    }
    qDebug() << "File lines: " << rows;
    return rows;
}

// --- from serial_object_open_print_fan_tu.cpp ---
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
            m_powerCfg.coolRightFan = "0.0";
        }
        break;
    case 1:
        if (!m_coolLeftFanEnabled) {
            coolLeftFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = false;
            m_powerCfg.coolLeftFan = "0.0";
        }
        break;
    case 101:
        if (!m_chamberFanEnabled) {
            chamberFanValue(0.0f);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0.0", true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            m_powerCfg.chamberFan = "0.0";
        }
        break;
    case 102:
        if (!m_clearFanEnabled) {
            clearFanValue(0.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
            m_powerCfg.clearFan = "0.0";
        }
        break;
    default:
        break;
    }
}


// --- 0x000c1788 ---
#line 2952 "../source/serial/SerialObject.cpp"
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
#line 2338 "src/firmwareexe/serial_obj_push6_tu.cpp"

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
        int headerSize = 60;
        char header[headerSize];
        int readLen = headerFile.read(header, headerSize);
        if (readLen >= headerSize) {
            GXFileHeader *gxHeader = reinterpret_cast<GXFileHeader *>(header);
            position = gxHeader->gcodeStart;
        }
        headerFile.close();
    }

    const QStringList saved = m_powerCfg.currentPosition.split(",");
    double savedX = saved.at(0).toDouble();
    double savedY = saved.at(1).toDouble();
    double savedZ = saved.at(2).toDouble();
    savedX = QString().number(savedX, 'f', 3).toDouble();
    savedY = QString().number(savedY, 'f', 3).toDouble();
    savedZ = QString().number(savedZ, 'f', 3).toDouble();
    QString savedXText = QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "");
    QString savedYText = QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
    if (savedX < 1.0 && savedX > -1.0) {
        savedXText.replace("0.", ".");
    }
    if (savedY < 1.0 && savedY > -1.0) {
        savedYText.replace("0.", ".");
    }
    savedXY = "X" + QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "")
            + " Y" + QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
    qDebug() << __func__ << " gCodePowerStr: " << savedXY << " gz: " << savedZ;

    QFile file(fileName);
    int resumePosition = -1;
    if (file.open(QIODevice::ReadOnly)) {
        file.seek(seekPosition);
        QStringList recentLines;
        recentLines.clear();
        bool found = false;
        bool foundZMarker = false;
        while (!file.atEnd()) {
            if (m_stopBuild) {
                resumePosition = -1;
                break;
            }
            line = file.readLine();
            qDebug() << __func__ << "gcode_cmd: " << line;
            recentLines.prepend(line);
            if (recentLines.size() > 9000) {
                recentLines.clear();
            }
            position += line.size();
            line = line.trimmed();

            if (line.contains(";Z:")) {
                const QString layerZ = line.split(";Z:").last();
                m_rpi.m_recoveryZ = layerZ;
                m_rpi.m_s164 = layerZ;
                qDebug() << __func__ << "strGcodez: " << layerZ;
                foundZMarker = true;
            }
            if (line.mid(0, 1) == ";") {
                continue;
            }

            if (line.contains("G1") || line.contains("G0") || line.contains("G2")
                || line.contains("G3") || line.contains("G92")) {
                if (line.contains("X")) {
                    x = ParseXYZEFField(line, "X");
                    m_rpi.m_s15c = x;
                }
                if (line.contains("Y")) {
                    y = ParseXYZEFField(line, "Y");
                    m_rpi.m_s160 = y;
                }
                if (line.contains("E")) {
                    e = ParseXYZEFField(line, "E");
                    m_rpi.m_s168 = e;
                }
                if (line.contains("F")) {
                    feed = ParseXYZEFField(line, "F");
                    m_rpi.m_s16c = feed;
                }
                lineXY = "X" + QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, "")
                       + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
                qDebug() << __func__ << "gCodePowerStr: " << savedXY << " gcodeStr:" << lineXY
                         << " strGcodez: " << markerZ << "gcode_e:" << e;
            }
            if (lineXY == savedXY) {
                qDebug() << __func__ << "realSize: " << position;
                resumePosition = position;
                found = true;
            }
            if (position > savedPosition + 0x80) {
                if (found) {
                    int rowsToScan;
                    if (position > savedPosition && feed.toInt() > 6000) {
                        rowsToScan = 30;
                    } else {
                        rowsToScan = 5;
                    }
                    qDebug() << __func__ << "size: " << rowsToScan << "gcode_f:" << feed;
                    int backtrack = 0;
                    for (int i = 0; i < recentLines.size(); ++i) {
                        if (recentLines.at(i).contains("G1") && recentLines.at(i).contains("X") && recentLines.at(i).contains("Y")) {
                            x = ParseXYZEFField(recentLines.at(i), "X");
                            x.trimmed().swap(m_rpi.m_s15c);
                            y = ParseXYZEFField(recentLines.at(i), "Y");
                            y.trimmed().swap(m_rpi.m_s160);
                        }
                        if (recentLines.at(i).contains("G1") && recentLines.at(i).contains("E")) {
                            e = ParseXYZEFField(recentLines.at(i), "E");
                            m_rpi.m_s168 = e;
                        }
                        qDebug() << __func__ << "i: " << i << "gLenStr.at(i)" << recentLines.at(i) << "gcode_e:" << e;
                        if (recentLines.at(i).contains("G1") && recentLines.at(i).contains("Z") && !recentLines.at(i).contains("X") && !recentLines.at(i).contains("Y")) {
                            break;
                        }
                        if (i > rowsToScan) {
                            break;
                        }
                        backtrack += recentLines.at(i).size();
                    }
                    resumePosition -= backtrack;
                    qDebug() << __func__ << "realSize: " << position << "seekSize:" << seekPosition
                             << "gLen:" << backtrack;
                } else {
                    resumePosition = savedPosition;
                }
                if (!foundZMarker) {
                    QString().number(savedZ, 'f', 2).swap(m_rpi.m_s164);
                    m_rpi.m_recoveryZ = m_rpi.m_s164;
                }
                break;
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
    m_recoveryPrintSize = 0;
    QString line("");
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
        int headerSize = 60;
        char header[headerSize];
        int readLen = headerFile.read(header, headerSize);
        if (readLen >= headerSize) {
            GXFileHeader *gxHeader = reinterpret_cast<GXFileHeader *>(header);
            position = gxHeader->gcodeStart;
        }
        headerFile.close();
    }

    const int savedPosition = m_powerCfg.i10;
    const QStringList primary = m_powerCfg.currentPosition.split(",");
    const double rawPrimaryX = primary.at(0).toDouble();
    const double rawPrimaryY = primary.at(1).toDouble();
    const double rawPrimaryZ = primary.at(2).toDouble();
    const double primaryX = QString().number(rawPrimaryX, 'f', 3).toDouble();
    const double primaryY = QString().number(rawPrimaryY, 'f', 3).toDouble();
    const double primaryZ = QString().number(rawPrimaryZ, 'f', 3).toDouble();
    QString primaryXText = QString("%1").arg(primaryX, 0, 'f', 3).replace(trailingZeros, "");
    QString primaryYText = QString("%1").arg(primaryY, 0, 'f', 3).replace(trailingZeros, "");
    if (primaryX < 1.0 && primaryX > -1.0) {
        primaryXText.replace("0.", ".");
    }
    if (primaryY < 1.0 && primaryY > -1.0) {
        primaryYText.replace("0.", ".");
    }
    primaryXY = "X" + QString("%1").arg(primaryX, 0, 'f', 3).replace(trailingZeros, "") + " Y" + QString("%1").arg(primaryY, 0, 'f', 3).replace(trailingZeros, "");
    qDebug() << __func__ << " gCodePowerStr: " << primaryXY << " gz: " << primaryZ;

    const QStringList secondary = m_powerCfg.previousPosition.split(",");
    const double rawSecondaryX = secondary.at(0).toDouble();
    const double rawSecondaryY = secondary.at(1).toDouble();
    const double rawSecondaryZ = secondary.at(2).toDouble();
    const double secondaryX = QString().number(rawSecondaryX, 'f', 3).toDouble();
    const double secondaryY = QString().number(rawSecondaryY, 'f', 3).toDouble();
    const double secondaryZ = QString().number(rawSecondaryZ, 'f', 3).toDouble();
    QString secondaryXText = QString("%1").arg(secondaryX, 0, 'f', 3).replace(trailingZeros, "");
    QString secondaryYText = QString("%1").arg(secondaryY, 0, 'f', 3).replace(trailingZeros, "");
    if (secondaryX < 1.0 && secondaryX > -1.0) {
        secondaryXText.replace("0.", ".");
    }
    if (secondaryY < 1.0 && secondaryY > -1.0) {
        secondaryYText.replace("0.", ".");
    }
    secondaryXY = "X" + QString("%1").arg(secondaryX, 0, 'f', 3).replace(trailingZeros, "") + " Y" + QString("%1").arg(secondaryY, 0, 'f', 3).replace(trailingZeros, "");
    qDebug() << __func__ << " gCodePowerStr2: " << secondaryXY << " gz2: " << secondaryZ;

    int primaryPosition = 0;
    int secondaryPosition = 0;
    bool foundPrimary = false;
    bool foundSecondary = false;
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly)) {
        file.seek(position);
        while (true) {
            if (file.atEnd()) break;
            if (m_stopBuild) {
                break;
            }
            line = file.readLine();
            position += line.size();
            m_recoveryMutex.lock();
            m_recoveryPrintSize = position;
            m_recoveryMutex.unlock();
            line = line.trimmed();
            if (line.mid(0, 1) == ";") {
                continue;
            }

            if (line.contains("G1") || line.contains("G0") || line.contains("G2") || line.contains("G3")) {
                if (line.contains("X")) {
                    x = ParseXYZEFField(line, "X");
                    m_rpi.m_s15c = x;
                }
                if (line.contains("Y")) {
                    y = ParseXYZEFField(line, "Y");
                    m_rpi.m_s160 = y;
                }
                if (line.contains("Z")) {
                    z = ParseXYZEFField(line, "Z");
                    m_rpi.m_s164 = z;
                }
                if (line.contains("E")) {
                    e = ParseXYZEFField(line, "E");
                    m_rpi.m_s168 = e;
                }
                if (line.contains("F")) {
                    feed = ParseXYZEFField(line, "F");
                    m_rpi.m_s16c = feed;
                }
            }

            const QString lineZText = QString().number(z.toDouble(), 'f', 2);
            const QString primaryZText = QString().number(primaryZ, 'f', 2);
            const QString secondaryZText = QString().number(secondaryZ, 'f', 2);
            const double lineZ = lineZText.toDouble();
            const double lineZ2 = lineZText.toDouble();
            lineXY = "X" + QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, "")
                   + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
            if (lineXY == secondaryXY) {
                if (lineZText == secondaryZText) {
                    m_rpi.m_recoveryZ = lineZText;
                    qDebug() << __func__ << "gz2=checkz2 recovery find line";
                    foundSecondary = true;
                    secondaryPosition = position;
                    break;
                }
                if (lineZ2 - secondaryZ > 0.09) {
                    m_rpi.m_recoveryZ = secondaryZText;
                    qDebug() << __func__ << "gz2!=checkz2 recovery find line ";
                    foundSecondary = true;
                    secondaryPosition = position;
                    break;
                }
            }
            if (lineXY == primaryXY) {
                if (lineZText == primaryZText) {
                    m_rpi.m_recoveryZ = lineZText;
                    qDebug() << __func__ << "gz=checkz recovery find line";
                    foundPrimary = true;
                    primaryPosition = position;
                    break;
                }
                if (lineZ - primaryZ > 0.09) {
                    m_rpi.m_recoveryZ = primaryZText;
                    qDebug() << __func__ << "gz!=checkz recovery find line ";
                    foundPrimary = true;
                    primaryPosition = position;
                    break;
                }
            }
            if (position >= savedPosition) {
                m_rpi.m_recoveryZ = lineZText;
                break;
            }
        }
    }
    file.close();
    sync();
    closeRecoveryProgressDialog();
    m_recoveryPrintSize = 0;

    int resumePosition = savedPosition;
    if (foundSecondary) {
        resumePosition = foundPrimary ? primaryPosition : secondaryPosition;
    } else if (foundPrimary) {
        resumePosition = primaryPosition;
    }
    qDebug() << __func__ << " find1:" << foundPrimary << " find2:" << foundSecondary
             << " size1:" << primaryPosition << " size2:" << secondaryPosition
             << " realSize:" << resumePosition;
    return resumePosition;
}

// --- 0x000c62e4 serialPrint ---
void SerialObject::serialPrint(QString path, bool isRecovery)
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_powerCfg.s3 = QString().fromStdString(MainWindow::instMainWindow->m_appClient->getJobId());
    m_powerCfg.s4 = QString().fromStdString(MainWindow::instMainWindow->m_appClient->getPrintThumUrl());
    m_powerCfg.filePosition = m_i50;
    savePowerCfgFile();

    qDebug() << __FUNCTION__ << " path: " << path << " isRecovery: " << isRecovery;
    m_b18 = false;
    QString relPath;
    VirtualSdcardInfo info;
    sendGcodeCmd("G92 E0");
    m_printingMutex.lock();
    m_isPrinting = true;
    m_printingMutex.unlock();
    m_requestId = 1;
    m_recvIdMutex.lock();
    m_recvId = 1;
    m_recvIdMutex.unlock();
    sleep(2);
    QFileInfo fileInfo(m_printFile);
    (void)fileInfo;

    sendGcodeCmd("CLEAR_PAUSE");
    sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1");

    int seekNumber = 0;
    if (isRecovery) {
        if (m_powerCfg.i10 > 0) {
            seekNumber = getRecoveryPrintSeekFromFile(m_printFile, m_powerCfg.i10);
        } else {
            seekNumber = getRecoveryPrintSeek(m_printFile);
        }
        qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << "recovery seekNumber:" << seekNumber;
    } else if (m_isLevelBeforePrint) {
        sendGcodeCmd("G92 E0");
    }
    {
        QString fileExt = m_printFile.split("/").last().split(QChar('.')).last().trimmed();
        if (fileExt == "gx") {
            QFile headerFile(m_printFile);
            headerFile.open(QIODevice::ReadOnly);
            int headerSize = 60;
            char header[headerSize];
            int readLen = headerFile.read(header, headerSize);
            if (readLen >= headerSize) {
                GXFileHeader *gxHeader = reinterpret_cast<GXFileHeader *>(header);
                seekNumber = gxHeader->gcodeStart;
            }
            headerFile.close();
        }
    }
    if (!m_stopBuild) {
        qDebug() << __FUNCTION__ << "seekNumber: " << seekNumber;
        relPath = m_printFile.replace("/data/", "");
        m_lastProgress = 0.0f;
        sendGcodeCmd("M21");
        sendGcodeCmd("M23 /" + relPath);
        if (seekNumber > 0) {
            sendGcodeCmd("M26 S" + QString().number(seekNumber));
        }
        if (isRecovery) {
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000");
            printStartSendGcode();
            setPlatformHeat(m_powerCfg.platformTemperature);
            setRightNozzleTemp(m_powerCfg.targetNozzleTemperature);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + m_powerCfg.chamberFan);
            coolRightFanValue(m_powerCfg.coolRightFan.toFloat());
            chamberFanValue(m_powerCfg.chamberFan.toFloat());
            if (m_powerCfg.coolRightFan.toFloat() > 0.0f) {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
            } else {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = false;
            }
            if (m_powerCfg.chamberFan.toFloat() > 0.0f) {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
            } else {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            }
            sleep(1);
            while (!m_stopBuild) {
                if (m_powerCfg.platformTemperature != 0) {
                    if (waitArriveTemperature(false, true, true)) break;
                } else {
                    if (waitArriveTemperature(false, true, false)) break;
                }
                sleep(1);
            }

            sendGcodeCmd("G90");
            sendGcodeCmd("G1 Z" + QString("%1").number(m_rpi.m_s164.toDouble() + 10.0, 'f', 5) + " F800");
            sendGcodeCmd("M400");
            sendGcodeCmd("G92 E" + QString("%1").number(m_rpi.m_s168.toDouble(), 'f', 5));
            sendGcodeCmd("G1 E" + QString("%1").number(m_rpi.m_s168.toDouble() + 80.0, 'f', 5) + " F300");
            sendGcodeCmd("M400");
            sendGcodeCmd("M106 S" + QString().number(m_powerCfg.coolRightFan.toFloat() * 255.0f) + " T0");
            sendGcodeCmd("M400");
            sleep(1);
            sleep(1);
            sleep(1);
            sendGcodeCmd("G92 E" + QString("%1").number(m_rpi.m_s168.toDouble(), 'f', 5));
            sendGcodeCmd("G1 E" + QString("%1").number(m_rpi.m_s168.toDouble() - 3.0, 'f', 5) + " F1000");
            sendGcodeCmd("M400");
            sendGcodeCmd("G92 E" + QString("%1").number(m_rpi.m_s168.toDouble(), 'f', 5));

            m_zRealValue = m_rpi.m_s164.toFloat();
            QString moveXY = "G1 X" + m_rpi.m_s15c + " Y" + m_rpi.m_s160 + " F12000";
            QString moveZ = "G1 Z" + m_rpi.m_s164 + " F900";
            qDebug() << "recovery first move x/y: " << moveXY;
            qDebug() << "recovery first move z: " << moveZ;
            sendGcodeCmd(moveXY);
            sendGcodeCmd("M400");
            sendGcodeCmd(moveZ);
            sendGcodeCmd("M400");

            sendGcodeCmd("G92 E" + QString("%1").number(m_rpi.m_s168.toDouble(), 'f', 5));
            sendGcodeCmd("G1 E" + QString("%1").number(m_rpi.m_s168.toDouble() + 0.5, 'f', 5) + " F1000");
            sendGcodeCmd("M400");
            sendGcodeCmd("G92 E" + QString("%1").number(m_rpi.m_s168.toDouble(), 'f', 5));

            (void)m_powerCfg.zAdjustPrinting.toFloat();
            QString speedCmd = "M220 S" + QString().number(m_powerCfg.speedPrinting);
            sendGcodeCmd(speedCmd);
            qDebug() << "recovery speedCmd: " << speedCmd;
            QString mode = m_powerCfg.extruderMode;
            sendGcodeCmd(mode);
            sendGcodeCmd("M106 S" + QString().number(m_powerCfg.coolRightFan.toFloat() * 255.0f) + " T0");
            qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << "absolute_extrude: " << mode;
            m_saveRecoveryConfig = true;
            sendGcodeCmd("G90");
            sendGcodeCmd(moveXY);
            sendGcodeCmd("M400");
            m_saveRecoveryConfig = true;
            isRecovery = false;
        }
    }
    sendGcodeCmd("M24");
    if (!isRecovery) {
        if (!getConfigFile()->configFile()->getGuideStatus()) {
            m_powerCfg.status = "ON";
            m_powerCfg.file = MainWindow::instMainWindow->getPrintFileName();
            if (m_isLevelBeforePrint) {
                m_powerCfg.s6 = "ON";
            } else {
                m_powerCfg.s6 = "OFF";
            }
            m_saveRecoveryConfig = true;
            savePowerCfgFile();
        }
    }
    printStartSendGcode();
    printGcodeLoaded();
    sleep(2);

    bool isComplete = false;
    while (true) {
        while (m_buildPaused) {
            m_saveRecoveryConfig = false;
            printPause();
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000");
            sendGcodeCmd("M400");
            m_i128 = 0;
            m_i12c = static_cast<int>(getNozzleRightTargetTemp());
            m_i130 = static_cast<int>(getBedTargetTemp());
            m_i134 = 0;
            getVSInfoFilament(info);
            if (info.state != "paused") {
                sendGcodeCmd("M25");
            }
            sendGcodeCmd("M400");
            sendGcodeCmd("SAVE_GCODE_STATE NAME=PAUSE_state");
            sendGcodeCmd("G1 X108 Y108 F3000");
            usleep(10000);
            getVSInfoFilament(info);
            if (info.state != "paused") {
                pausePrintDo();
            }
            sleep(2);
            QString pauseZStr = QString().number(m_zRealValue);
            qDebug() << __FUNCTION__ << " Pause pos " << "z:" << pauseZStr;
            double pauseZ = 220.5;
            if (pauseZStr.toDouble() <= 50.0) {
                pauseZ = 100.0;
            } else if (pauseZStr.toDouble() > 50.0 && pauseZStr.toDouble() <= 100.0) {
                pauseZ = 150.0;
            } else if (pauseZStr.toDouble() > 100.0 && pauseZStr.toDouble() <= 150.0) {
                pauseZ = 200.0;
            }
            sendGcodeCmd("G1 Z" + QString().number(pauseZ, 'g', 6));
            sleep(2);
            printPauseFinish();
            while (m_buildPaused && !m_stopBuild) {
                usleep(200000);
            }
            if (m_stopBuild) {
                break;
            }
            printResume();
            qDebug() << __FUNCTION__ << "resume heat nozzle/bed cfg: " << m_powerCfg.targetNozzleTemperature << m_powerCfg.platformTemperature;
            qDebug() << __FUNCTION__ << "resume heat nozzle/bed pause get: " << m_i12c << m_i130;
            resumePrintPreHeating();
            sleep(3);
            while (!m_stopBuild) {
                if (m_powerCfg.platformTemperature != 0) {
                    if (waitArriveTemperature(false, true, true)) break;
                } else {
                    if (waitArriveTemperature(false, true, false)) break;
                }
                sleep(1);
            }
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
            sendGcodeCmd("RESTORE_GCODE_STATE NAME=PAUSE_state MOVE=1");
            sendGcodeCmd("M400");
            sendGcodeCmd("CLEAR_PAUSE");
            sendGcodeCmd("M24");
            while (!m_stopBuild) {
                getVSInfoFilament(info);
                if (info.state != "paused") {
                    break;
                }
                sleep(1);
            }
            m_saveRecoveryConfig = true;
            printResumeFinish(m_b78);
        }
        if (!m_buildPaused) {
            getVSInfoFilament(info);
            if (info.state == "paused") {
                qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << "M25 will paused";
                readM25();
                while (!m_buildPaused) {
                    usleep(10000);
                }
            }
        }
        if (m_stopBuild) {
            m_b73 = false;
            sendGcodeCmd("CANCEL_PRINT");
            while (!m_b73) {
                getVSInfoFilament(info);
                if (info.state == "cancelled") {
                    break;
                }
                usleep(200000);
            }
            isComplete = false;
            break;
        }
        if (m_hostHappendError) {
            sendGcodeCmd("CANCEL_PRINT");
            printHappendError();
            break;
        }
        if (m_b18) {
            qDebug() << __FUNCTION__ << "m_isCompletePrint: " << m_b18;
            isComplete = true;
            break;
        }
        sleep(1);
    }

    system("echo 3 > /proc/sys/vm/drop_caches");
    sync();
    QString dmesgCmd("dmesg > /data/logFiles/dmesg.complete.log");
    QString meminfoCmd("cp /proc/meminfo /data/logFiles/meminfo.complete.log");
    system(dmesgCmd.toStdString().c_str());
    system(meminfoCmd.toStdString().c_str());
    sendGcodeCmd("M400");
    sendGcodeCmd("G90");
    sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
    m_printingMutex.lock();
    m_isPrinting = false;
    m_printingMutex.unlock();
    sleep(2);
    m_b17 = false;
    m_b73 = false;
    m_zRealValue = 0.0f;
    m_eRealValue = 0.0f;
    m_saveRecoveryConfig = false;
    m_printFlag = false;
    m_b18 = false;
    m_isLevelBeforePrint = false;
    powerSavingParamClear();
    setRightNozzleTemp(0);
    setPlatformHeat(0);
    closeLoopFan();
    initPrinterFan();
    sendGcodeCmd("M220 S100");
    sendGcodeCmd("M400");
    QString m114Rsp = sendGcodeCmd("M114", true, API_TYPE_0, false, true);
    qDebug() << __FUNCTION__ << "M114: " << m114Rsp;
    QString m114Z = ParseXYZEFField(m114Rsp, "Z:");
    double endZ = m114Z.toDouble();
    double liftZ;
    if (endZ <= 50.0) {
        liftZ = 100.0;
    } else if (endZ > 50.0 && endZ <= 100.0) {
        liftZ = 150.0;
    } else if (endZ > 100.0 && endZ <= 150.0) {
        liftZ = 200.0;
    } else {
        liftZ = 220.0;
    }
    sendGcodeCmd("G1 Z" + QString().number(liftZ, 'g', 6) + " F2000");
    sendGcodeCmd("G1 X100 Y100 F12000");
    sendGcodeCmd("M400");
    sendGcodeCmd("G92 E0");
    sendGcodeCmd("BED_MESH_CLEAR");
    sendGcodeCmd("CLEAR_PAUSE");
    sendGcodeCmd("SDCARD_RESET_FILE");
    sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0");
    sendGcodeCmd("SET_GCODE_OFFSET Z=0 MOVE=1");
    sendGcodeCmd("G90");
    sendGcodeCmd("M82");
    deletePrinterData();
    m_requestId = 1;
    m_recvIdMutex.lock();
    m_recvId = 1;
    m_recvIdMutex.unlock();
    system("echo 3 > /proc/sys/vm/drop_caches");

    if (m_hostHappendError) {
        sendGcodeCmd("CANCEL_PRINT");
        printHappendError();
    } else if (isComplete) {
        sendPrintPersent(1.0f, m_printFlag);
        printCompleted();
    } else {
        printCancel();
    }
}

// --- 0x000c9054 printFile ---
// --- 0x000c8ce8..0x000c8ec0 ---
void SerialObject::printNow()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    serialPrint(m_printFile, m_printFlag);
}

void *printPthread(void *arg)
{
    SerialObject *obj = (SerialObject *)arg;
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    obj->printNow();
    return 0;
}

bool SerialObject::printFile(const QString &fileName, bool isRecovery)
{
    qDebug() << __FUNCTION__ << "path: " << fileName;
    m_lastProgress = 0.0f;
    QString tmpT0("");
    QString tmpT1("");
    QString tmpBed("");
    m_filamentReported = 0.0f;
    m_zRealValue = 0.0f;
    m_eRealValue = 0.0f;
    m_ia4 = 0.0f;
    QString z("");
    QString e("");

    QFileInfo info(fileName);
    QFile file(fileName);
    bool isGx = (info.suffix() == "gx");
    int wholeRows = 0;

    if (isGx) {
        qDebug() << __FUNCTION__ << "is Gx";
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return true;
        }
        int headerSize = 60;
        char header[headerSize];
        int readLen = file.read(header, headerSize);
        GXFileHeader *gxHeader = NULL;
        if (readLen >= headerSize) {
            gxHeader = reinterpret_cast<GXFileHeader *>(header);
        }
        file.close();
        qDebug() << __FUNCTION__ << "Gx open again";
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return true;
        }
        wholeRows = seekNumOfRowsOfFile(file, gxHeader, isRecovery);
        qDebug() << "Whole rows: " << wholeRows;
        file.close();
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return true;
        }
        file.seek(static_cast<uint32_t>(gxHeader->gcodeStart));
    } else {
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return true;
        }
        wholeRows = seekNumOfRowsOfFile(file, NULL, isRecovery);
        qDebug() << "Whole rows: " << wholeRows;
        file.close();
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return true;
        }
    }

    if (!isRecovery) {
        printStartSendGcode();
        if (!getConfigFile()->configFile()->getGuideStatus()) {
            m_powerCfg.status = "ON";
            m_powerCfg.file = fileName;
            if (m_isLevelBeforePrint) {
                m_powerCfg.s6 = "ON";
            } else {
                m_powerCfg.s6 = "OFF";
            }
            m_saveRecoveryConfig = true;
            savePowerCfgFile();
        }
    }

    int row = 0;
    int layer = 0;
    int lastF = 0;
    float prevProgress = 0.0f;
    float recZ = 0.0f;
    bool isRecoveryZ = false;
    while (!file.atEnd()) {
        m_strAc = file.readLine().trimmed();
        ++row;
        if (wholeRows != 0) {
            m_lastProgress = static_cast<float>(row) / static_cast<float>(wholeRows);
        }
        if (m_lastProgress - prevProgress > 0.01) {
            sendPrintPersent(m_lastProgress, isRecovery);
            prevProgress = m_lastProgress;
        }
        if (m_strAc.contains(";layer:", Qt::CaseInsensitive) || m_strAc.contains(";LAYER_CHANGE", Qt::CaseInsensitive)) {
            layer++;
            qCritical() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << " update layer";
            printRealLayer(layer);
        }
        m_strAc = m_strAc.mid(0, m_strAc.indexOf(";")).trimmed();
        if (m_strAc.isEmpty()) {
            continue;
        }
        if (isRecovery) {
            if (m_strAc.contains("G0") || m_strAc.contains("G1") || m_strAc.contains("G2") || m_strAc.contains("G3") || m_strAc.contains("G92 E")) {
                if (m_strAc.contains("X")) m_rpi.m_s15c = ParseXYZEFField(m_strAc, "X");
                if (m_strAc.contains("Y")) m_rpi.m_s160 = ParseXYZEFField(m_strAc, "Y");
                if (m_strAc.contains("Z")) m_rpi.m_s164 = ParseXYZEFField(m_strAc, "Z");
                if (m_strAc.contains("E")) m_rpi.m_s168 = ParseXYZEFField(m_strAc, "E");
                if (m_strAc.contains("F")) m_rpi.m_s16c = ParseXYZEFField(m_strAc, "F");
            }
            if (row != m_rpi.m_i158) {
                continue;
            }
            printStartSendGcode();
            setPlatformHeat(m_powerCfg.platformTemperature);
            setRightNozzleTemp(m_powerCfg.targetNozzleTemperature);
            QString fanCmd = "M106 S" + QString().number(m_powerCfg.coolRightFan.toFloat() * 255.0f) + " T0";
            sendGcodeCmd(fanCmd);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + m_powerCfg.chamberFan);
            coolRightFanValue(m_powerCfg.coolRightFan.toFloat());
            coolLeftFanValue(m_powerCfg.coolLeftFan.toFloat());
            chamberFanValue(m_powerCfg.chamberFan.toFloat());
            clearFanValue(m_powerCfg.clearFan.toFloat());
            if (m_powerCfg.coolRightFan.toFloat() > 0.0f) {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
            } else {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = false;
            }
            if (m_powerCfg.chamberFan.toFloat() > 0.0f) {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
            } else {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            }
            if (m_powerCfg.coolLeftFan.toFloat() > 0.0f) {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = true;
            } else {
                ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = false;
            }
            do {
                sleep(1);
            } while (!waitArriveTemperature(false, true, true));

            sendGcodeCmd("G92 E" + QString().number(m_rpi.m_s168.toFloat(), 'g', 6));
            sendGcodeCmd("G1 E" + QString().number(m_rpi.m_s168.toFloat() + 3.0f, 'g', 6) + " F800");
            QString moveXY = "G1 X" + m_rpi.m_s15c + " Y" + m_rpi.m_s160 + " F2000";
            qDebug() << "recovery first move x/y: " << moveXY;
            sendGcodeCmd(moveXY);
            double zDiff = m_rpi.m_recoveryZ.toDouble() - m_rpi.m_s164.toDouble();
            if (zDiff >= 0.0 && !(zDiff < 0.1)) {
                m_rpi.m_s164 = m_rpi.m_s164;
            } else {
                m_rpi.m_s164 = m_rpi.m_recoveryZ;
            }
            QString moveZ = "G1 X" + m_rpi.m_s15c + " Y" + m_rpi.m_s160 + " Z" + m_rpi.m_s164;
            qDebug() << "recovery first move z: " << moveZ;
            sendGcodeCmd(moveZ);
            sendGcodeCmd("G92 E" + QString("%1").number(m_rpi.m_s168.toDouble(), 'f', 5));
            sendGcodeCmd("G1 E" + QString("%1").number(m_rpi.m_s168.toDouble() + 3.0, 'f', 5) + " F2000");
            sendGcodeCmd("G92 E" + QString().number(m_rpi.m_s168.toFloat(), 'g', 6));
            sendGcodeCmd("M400");

            QString zAdj = m_powerCfg.zAdjustPrinting;
            QString zOffsetCmd = "SET_GCODE_OFFSET Z=" + zAdj + " MOVE=1";
            sendGcodeCmd(zOffsetCmd);
            qDebug() << "recovery zoffset: " << zOffsetCmd;

            QString speedCmd = "M220 S" + QString().number(m_powerCfg.speedPrinting);
            sendGcodeCmd(speedCmd);
            qDebug() << "recovery speedCmd: " << speedCmd;
            m_saveRecoveryConfig = true;
            recZ = m_rpi.m_s164.toFloat();
            isRecoveryZ = true;
            isRecovery = false;
            continue;
        }
        if (m_strAc == "M25") {
            readM25();
            while (!m_buildPaused) {
                usleep(1000);
            }
        }
        if (m_strAc.contains("G1", Qt::CaseInsensitive) || m_strAc.contains("G0", Qt::CaseInsensitive)) {
            if (isRecoveryZ && m_strAc.contains("Z", Qt::CaseInsensitive)) {
                float zVal = ParseXYZEFField(m_strAc, "Z").trimmed().toFloat();
                qDebug() << __FUNCTION__ << "recoveryZaxis :" << recZ << " zBuff: " << zVal;
                if (zVal - recZ >= 0.3) {
                    isRecoveryZ = false;
                }
            }
            if (m_strAc.contains("F", Qt::CaseInsensitive)) {
                QString curF = ParseXYZEFField(m_strAc, "F").trimmed();
                int fVal = curF.toInt();
                if (isRecoveryZ) {
                    QString oldF = "F" + curF;
                    if (m_strAc.contains(oldF)) {
                        m_strAc = m_strAc.replace(oldF, "F3000");
                        fVal = 3000;
                    }
                }
                if (fVal != lastF) {
                    m_realPrintSpeedMutex.lock();
                    m_realPrintSpeed = fVal;
                    m_realPrintSpeedMutex.unlock();
                }
                lastF = fVal;
            }
        }
        if (m_strAc.contains("G0", Qt::CaseInsensitive) || m_strAc.contains("G1", Qt::CaseInsensitive) || m_strAc.contains("G2", Qt::CaseInsensitive) || m_strAc.contains("G3", Qt::CaseInsensitive) || m_strAc.contains("G92", Qt::CaseInsensitive)) {
            if (m_strAc.contains("E", Qt::CaseInsensitive)) {
                e = ParseXYZEFField(m_strAc, "E");
            }
            if (m_strAc.contains("Z", Qt::CaseInsensitive)) {
                z = ParseXYZEFField(m_strAc, "Z");
            }
        }
        if (m_strAc.contains("G28", Qt::CaseInsensitive) || m_strAc.contains("G91", Qt::CaseInsensitive) || m_strAc.contains("M18", Qt::CaseInsensitive) || m_strAc.contains("M84", Qt::CaseInsensitive)) {
            continue;
        }
        if (m_strAc.contains("M104", Qt::CaseInsensitive) || m_strAc.contains("M109", Qt::CaseInsensitive)) {
            if (m_strAc.contains("T1", Qt::CaseInsensitive)) {
                tmpT1 = m_strAc;
                int sVal = ParseXYZEFField(tmpT1, "S").trimmed().toInt();
                if (sVal > 280) {
                    if (m_strAc.contains("M104", Qt::CaseInsensitive)) {
                        m_strAc = "M104 S" + QString().number(280) + " T1";
                    } else if (m_strAc.contains("M109", Qt::CaseInsensitive)) {
                        m_strAc = "M109 S" + QString().number(280) + " T1";
                    }
                    sVal = 280;
                }
                m_powerCfg.nozzleTemperature = sVal;
                m_i128 = sVal;
            } else {
                tmpT0 = m_strAc;
                int sVal = ParseXYZEFField(tmpT0, "S").trimmed().toInt();
                if (sVal > 280) {
                    if (m_strAc.contains("M104", Qt::CaseInsensitive)) {
                        m_strAc = "M104 S" + QString().number(280) + " T0";
                    } else if (m_strAc.contains("M109", Qt::CaseInsensitive)) {
                        m_strAc = "M109 S" + QString().number(280) + " T0";
                    }
                    sVal = 280;
                }
                m_powerCfg.targetNozzleTemperature = sVal;
                m_i12c = sVal;
            }
            if (m_strAc.contains("M109", Qt::CaseInsensitive)) {
                m_strAc.replace("M109", "M104");
                sendGcodeCmd(m_strAc);
                sleep(2);
                qDebug() << __FUNCTION__ << "sleep 2";
                bool waitOk = true;
                while (!waitArriveTemperature(false, true, false)) {
                    if (m_stopBuild || m_buildPaused) {
                        waitOk = false;
                        break;
                    }
                    sleep(1);
                }
                if (waitOk) {
                    m_powerCfg.status = "ON";
                    m_saveRecoveryConfig = true;
                }
                continue;
            }
        }
        if (m_strAc.indexOf("M140", 0, Qt::CaseInsensitive) != -1 || m_strAc.indexOf("M190", 0, Qt::CaseInsensitive) != -1) {
            tmpBed = m_strAc;
            int sVal = ParseXYZEFField(tmpBed, "S").trimmed().toInt();
            if (sVal > 110) {
                if (m_strAc.contains("M140", Qt::CaseInsensitive)) {
                    m_strAc = "M140 S" + QString().number(110);
                } else if (m_strAc.indexOf("M190", 0, Qt::CaseInsensitive) != -1) {
                    m_strAc = "M190 S" + QString().number(110);
                }
                sVal = 110;
            }
            m_powerCfg.platformTemperature = sVal;
            m_i130 = sVal;
            if (m_strAc.contains("M190", Qt::CaseInsensitive)) {
                m_strAc.replace("M190", "M140");
                sendGcodeCmd(m_strAc);
                sleep(2);
                m_powerCfg.platformTemperature = ParseXYZEFField(m_strAc, "S").trimmed().toInt();
                m_i130 = m_powerCfg.platformTemperature;
                while (!waitArriveTemperature(false, false, true)) {
                    if (m_stopBuild || m_buildPaused) {
                        break;
                    }
                    sleep(1);
                }
                continue;
            }
        }
        if (m_strAc.trimmed().contains("M106")) {
            openPrintFan(m_strAc);
            continue;
        }
        if (m_strAc.trimmed().contains("M107")) {
            closePrintFan(m_strAc);
            continue;
        }
        if (m_strAc.trimmed().contains("M73")) {
            continue;
        }
        if (row % 100 == 0) {
            sendGcodeCmd(m_strAc, true, API_TYPE_0, true, false);
        } else {
            sendGcodeCmd(m_strAc, true, API_TYPE_0, false, false);
        }
        if (m_b155) {
            setRightNozzleTemp(m_i148);
            m_b155 = false;
        }
        if (m_b156) {
            setPlatformHeat(m_i14c);
            m_b156 = false;
        }
        if (m_rpi.m_b174) {
            sendGcodeCmd(m_s17c);
            m_rpi.m_b174 = false;
            m_s17c = "";
        }
        if (m_rpi.m_b175) {
            sendGcodeCmd(m_s180);
            m_rpi.m_b175 = false;
            m_s180 = "";
        }
        if (m_flag194) {
            bool intF = getConfigFile()->configFile()->getInternalFilter();
            bool extF = getConfigFile()->configFile()->getExternalFilter();
            if (intF) {
                sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115");
                sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
                sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
            }
            if (extF) {
                sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=165");
                sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1");
                sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
            }
            if (!intF && !extF) {
                sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115");
                sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
                sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0");
            }
            m_flag194 = false;
        }
        if (m_rpi.m_b177) {
            sendGcodeCmd(m_s188);
            m_rpi.m_b177 = false;
            m_s188 = "";
        }
        if (m_rpi.m_b178) {
            sendGcodeCmd(m_s18c);
            m_rpi.m_b178 = false;
            m_s18c = "";
        }
        if (m_buildPaused) {
            m_saveRecoveryConfig = false;
            printPause();
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000");
            sendGcodeCmd("M400");
            m_i128 = 0;
            m_i12c = static_cast<int>(getNozzleRightTargetTemp());
            m_i130 = static_cast<int>(getBedTargetTemp());
            m_i134 = 0;
            sendGcodeCmd("PAUSE");
            sendGcodeCmd("M400");
            sendGcodeCmd("G1 X108 Y108 F3000");
            m_b17 = true;
            do {
                usleep(10000);
            } while (m_b17);
            pausePrintDo();
            sleep(2);
            QString curZ = z;
            QString curE = e;
            qDebug() << __FUNCTION__ << " Pause pos " << "z:" << curZ << "e:" << curE;
            float pauseZ;
            if (curZ.toDouble() <= 50.0) {
                pauseZ = 100.0f;
            } else if (curZ.toDouble() > 50.0 && curZ.toDouble() <= 100.0) {
                pauseZ = 150.0f;
            } else if (curZ.toDouble() > 100.0 && curZ.toDouble() <= 150.0) {
                pauseZ = 200.0f;
            } else {
                pauseZ = 220.5f;
            }
            sendGcodeCmd("G1 E" + QString().number(curE.toFloat() - 5.0f, 'g', 6) + " F2000");
            sendGcodeCmd("G1 Z" + QString().number(pauseZ, 'g', 6));
            sleep(2);
            printPauseFinish();
            while (m_buildPaused && !m_stopBuild) {
                usleep(200000);
            }
            if (!m_stopBuild) {
                printResume();
                resumePrintPreHeating();
                sleep(3);
                while (!m_stopBuild) {
                    if (m_i130 == 0) {
                        if (waitArriveTemperature(false, true, false)) break;
                    } else {
                        if (waitArriveTemperature(false, true, true)) break;
                    }
                    sleep(1);
                }
                m_saveRecoveryConfig = true;
                sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
                sendGcodeCmd("M400");
                sendGcodeCmd("RESUME");
                sendGcodeCmd("G92 E" + QString().number(curE.toFloat() - 7.0f, 'g', 6));
                sendGcodeCmd("G1 E" + curE + " F2000");
                printResumeFinish(m_b78);
            }
        }
        if (m_stopBuild) {
            file.close();
            return false;
        }
        if (m_hostHappendError) {
            qCritical() << __FUNCTION__ << " happendError";
            file.close();
            return false;
        }
    }
    file.close();
    return true;
}
