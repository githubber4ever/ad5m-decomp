#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include <sys/socket.h>
#include <sys/vfs.h>
#include <atomic>
#include <deque>
#include <fstream>
#include <functional>
#include <list>
#include <map>
#include <string>
#include <vector>

#include "httplib_v0142.h"

#include <QtCore/QBuffer>
#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtGui/QImage>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].


namespace ffsdk {
class Mutex;
class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};
template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static T *m_instance;
    static inline T *instance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                T *tmp = new T();
                T *old = m_instance;
                m_instance = tmp;
                delete old;
            }
        }
        return m_instance;
    }
};
template <typename T> Mutex Singleton<T>::m_mutex;
template <typename T> T *Singleton<T>::m_instance = 0;
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

struct FileInfo {
    int type;           // +0x00 (1 == regular file)
    uint32_t field_04;  // +0x04
    uint32_t field_08;  // +0x08
    std::string path;   // +0x0c
    std::string name;   // +0x10
};

class FileManager {
public:
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb = std::function<void(int, int)>());
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &out,
                         const std::string &dir,
                         bool a, bool b, bool c,
                         const std::string &filter,
                         const std::vector<std::string> &suffixes);
};
} // namespace ffsdk

struct compare_character_time_orca {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.field_04 > b.field_04;
    }
};

struct GcodeFileInfo {
    int printingTime;          // +0x00
    int gcodeToolCnt;          // +0x04
    int useMatlStation;        // +0x08
    uint8_t pad_0c[0x10];      // +0x0c..0x1b
    float filamentWeight;      // +0x1c
    uint8_t pad_20[0x0c];      // +0x20..0x2b
    float totalFilamentWeight; // +0x2c
    QString fileName;          // +0x30
    QString materialColor;     // +0x34
    QString materialName;      // +0x38
};

class PrintList {
public:
    static PrintList *getInstance();
    bool getFileIfsEnable(QString fileName);
    QString getFileSlotId(QString fileName);
    GcodeFileInfo getFileInfoOrParse(const QString &filePath);
};

enum APIType { APIType_0 = 0 };

struct PrintSetInfo {
    std::string s_0;             // +0x00
    int u0;                      // +0x04
    int u1;                      // +0x08
    int printLayer;              // +0x0c
    int targetPrintLayer;        // +0x10
    int currentPrintSpeed;       // +0x14
    int printSpeedAdjust;        // +0x18
    int fillAmount;              // +0x1c
    float zAxisCompensation;     // +0x20
    int chamberFanSpeed;         // +0x24
    int coolingFanSpeed;         // +0x28
    float estimatedRightWeight;  // +0x2c
    std::string rightFilamentType; // +0x30
    std::string leftFilamentType;  // +0x34
};
enum Icon_Type { Icon_Type_Error = 1 };
extern int g_orcaBusyFlag;
class FanRunInfo {
public:
    bool b0, b1, chamberFan, b3, light, b5, b6, b7, b8, b9, tvocFanOn, b11;
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
};

class Config {
public:
    std::string getExtruderTypeInfo();
    bool getInternalFilter();
    std::string getPrinterLocalName();
    std::string getPrinterName();
    bool getExternalFilter();
    bool getPowerStatus();
    int getPowerDelayTime();
    int getPrinterTotalTime();
    float getFilamentCumulative();
    std::string getPolarCloudSerialNo();
    std::string getFlashCloudRegCode();
    bool getCameraStatus();
    void updateFileModifyTime(const std::string &s);
    void setPrinterName(const std::string &name);
    std::string getPrinterSerialNumber();
    void setPowerStatus(bool on);
    void setPowerDelayTime(int time);
    std::string getLanModeCode();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
QString getEtcMacAddress();
QImage readFileGetImage(const QString &filePath, int width, int height, bool flag);

class SerialObject : public QObject {
public:
    float getCurrentPrintFilamentLength();
    static SerialObject *getInstance(const QString &name, int port);
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
};

class MainWindow {
public:
    float getBedRealTemp();
    float getBedTargetTemp();
    QString getMainNetworkIp();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getTvocValue();
    int getWeightValue();
    int getPrintTimeUsed();
    int getPrintBuildTime();
    bool getOpenLed();
    QString getErrorCode();
    uint8_t pad_mw_0[440];
    int m_printDuration;
    int m_estimatedTotalSec;
    bool m_isPrinting;
    uint8_t pad_mw_1c1[3];
    float m_printProgress;
    static MainWindow *instMainWindow;
    void setOpenLed(bool open);
    void setPrinterName();
    int getMainMachineStatus();
    void doMainFlashMachineInfo();
    void mainDoCircleFanControl(std::string a, std::string b);
    void mainDoCalibration(std::string a, std::string b);
    QString getPrintFileName();
};

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class Print {
public:
    static Print *instPrint;
    void mainDoPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void getPrintSetInfo(PrintSetInfo &info);
};

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    struct ObjectValues;
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
    };
    union {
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
    Value(int value);
    Value(unsigned int value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isArray() const;
    bool isString() const;
    bool isInt() const;
    bool isBool() const;
    bool isDouble() const;
    unsigned int size() const;
    int asInt() const;
    unsigned int asUInt() const;
    bool asBool() const;
    float asFloat() const;
    double asDouble() const;
    std::string asString() const;
};

class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
    FastWriter();
    std::string write(const Value &root);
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
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
    bool good() const;
};
} // namespace Json

extern QString ICON_PATH;

class OrcaServer : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    httplib::Server m_httpServer;       // +0x08..0x198
    QString m_ipAddress;                // +0x198
    QString m_qs_19c;                   // +0x19c
    bool m_bool_1a0;                    // +0x1a0
    bool m_isLanMode;                   // +0x1a1
    uint8_t pad_1a2[2];                 // +0x1a2..0x1a4
    pthread_t m_threadId;               // +0x1a4
    SerialObject *m_serial;             // +0x1a8
    std::string m_printerSerialNumber;  // +0x1ac
    std::string m_str_1b0;              // +0x1b0
    std::string m_etcMacAddress;        // +0x1b4
    ffsdk::Mutex m_mutex_1b8;           // +0x1b8
    ffsdk::Mutex m_mutex_1d0;           // +0x1d0
    ffsdk::Mutex m_mutex_1e8;           // +0x1e8
    ffsdk::Mutex m_mutex_200;           // +0x200
    int m_downloadProgress;             // +0x218
    ffsdk::Mutex m_progressMutex;       // +0x21c

    OrcaServer();
    virtual ~OrcaServer();

    void sig_printStateClear(std::string _t1);
    void sig_printAction(std::string _t1);
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadErrorDialogShow(Icon_Type t, QString s);
    void sig_cloudDownloadProgressShow(QString a, QString b, bool c);
    void sig_notifyWanBind();
    void sig_cloudstartprint(QString filePath, bool a, bool b, bool c);
    void emitLightControl(std::string status);
    void emitCircleFanControl(std::string internal, std::string external);
    void emitTemperatureControl(int bed, int right, int left, int chamber);
    void emitPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void emitPrintAction(std::string id, std::string action);
    void emitPowerOff(std::string off, int timeout);
    void emitReName(std::string name);
    void emitCalibration(std::string leveling, std::string vibration);
    void emitCameraControl(std::string action);
    void emitChangeUserInfo(std::string name, std::string avatar);
    void emitStateControl(std::string state);

    void doOrcaServer();
    void doLightControl(std::string status);
    void doReName(std::string name);
    void setUploadProgress(int cur, int total);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    std::string getStatusString();
    void setLanMode(bool lan);
    void stopServer();
    void startOrcaServer();
    void initIPAddress(QString ip);
    void doTemperatureControl(int bed, int right, int left, int chamber);
    void doPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void doPrintAction(std::string id, std::string action);
    void doPowerOff(std::string off, int timeout);
    void doStateControl(std::string state);
    void doCameraControl(std::string action);
    void doCircleFanControl(std::string a, std::string b);
    void doCalibration(std::string a, std::string b);
    void doChangeUserInfo(std::string name, std::string avatar);
    float getDiskFree();
    Json::Value getGcodeListDetail(GcodeFileInfo info);

    bool check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool flag);
    void request_check_code(const httplib::Request &req, httplib::Response &res);
    void request_control(const httplib::Request &req, httplib::Response &res);
    void request_product(const httplib::Request &req, httplib::Response &res);
    void request_get_thum(const httplib::Request &req, httplib::Response &res);
    void request_gcode_list(const httplib::Request &req, httplib::Response &res);
    void request_notifyWanBind(const httplib::Request &req, httplib::Response &res);
    void request_detail(const httplib::Request &req, httplib::Response &res);
    void request_print_gcode(const httplib::Request &req, httplib::Response &res);
    void request_upload_gcode(const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &reader);
    void request_gcode_thumb(const httplib::Request &req, httplib::Response &res);
};

void *orcaListenThread(void *arg);

// CONTEXT-ONLY (0x001e7fdc)
void OrcaServer::doLightControl(std::string status) {
    if (status.compare("open") == 0) {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
    } else if (status.compare("close") == 0) {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, APIType_0, false, false);
    }
}

// CONTEXT-ONLY (0x001e80e4)
void OrcaServer::doCircleFanControl(std::string a, std::string b) {
    MainWindow::instMainWindow->mainDoCircleFanControl(a, b);
}

// CONTEXT-ONLY (0x001e8174)
void OrcaServer::doCalibration(std::string a, std::string b) {
    MainWindow::instMainWindow->mainDoCalibration(a, b);
}

// CONTEXT-ONLY (0x001e8204)
void OrcaServer::doReName(std::string name) {
    getConfigFile()->configFile()->setPrinterName(name);
    MainWindow::instMainWindow->setPrinterName();
}

// CONTEXT-ONLY (0x001e8228)
void OrcaServer::setUploadProgress(int cur, int total) {
    m_progressMutex.lock();
    m_downloadProgress = static_cast<int>(static_cast<float>(cur) / static_cast<float>(total) * 100.0f);
    m_progressMutex.unlock();
}

// CONTEXT-ONLY (0x001e8298)
void OrcaServer::setCurrentDownloadProgress(int val) {
    m_progressMutex.lock();
    m_downloadProgress = val;
    m_progressMutex.unlock();
}

// CONTEXT-ONLY (0x001e82b8)
void OrcaServer::getCurrentDownloadProgress(int &val) {
    m_progressMutex.lock();
    val = m_downloadProgress;
    m_progressMutex.unlock();
}

// CONTEXT-ONLY (0x001e8484)
OrcaServer::OrcaServer()
    : QObject(0) {
    m_serial = SerialObject::getInstance(QString(""), 202);
    m_qs_19c = "";
    m_bool_1a0 = false;
    m_threadId = 0;
    m_isLanMode = false;
    m_printerSerialNumber = getConfigFile()->configFile()->getPrinterSerialNumber();
    m_str_1b0 = QString("5.2.0 20261110").section(QString(" "), 0, 0).toStdString();
    m_etcMacAddress = getEtcMacAddress().toStdString();
    connect(this, SIGNAL(emitLightControl(std::string)), this, SLOT(doLightControl(std::string)));
    connect(this, SIGNAL(emitCalibration(std::string,std::string)), this, SLOT(doCalibration(std::string,std::string)));
    connect(this, SIGNAL(emitReName(std::string)), this, SLOT(doReName(std::string)));
    connect(this, SIGNAL(emitCircleFanControl(std::string,std::string)), this, SLOT(doCircleFanControl(std::string,std::string)));
    connect(this, SIGNAL(emitTemperatureControl(int,int,int,int)), this, SLOT(doTemperatureControl(int,int,int,int)));
    connect(this, SIGNAL(emitPrintAction(std::string,std::string)), this, SLOT(doPrintAction(std::string,std::string)));
    connect(this, SIGNAL(emitPrintSetControl(float,int,int,int)), this, SLOT(doPrintSetControl(float,int,int,int)));
    connect(this, SIGNAL(emitCameraControl(std::string)), this, SLOT(doCameraControl(std::string)));
    connect(this, SIGNAL(emitPowerOff(std::string,int)), this, SLOT(doPowerOff(std::string,int)));
    connect(this, SIGNAL(emitChangeUserInfo(std::string,std::string)), this, SLOT(doChangeUserInfo(std::string,std::string)));
    connect(this, SIGNAL(emitStateControl(std::string)), this, SLOT(doStateControl(std::string)));
}

// CONTEXT-ONLY (0x001e8b38)
OrcaServer::~OrcaServer() {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
}

// CONTEXT-ONLY (0x001e8c88)
void OrcaServer::setLanMode(bool lan) {
    m_isLanMode = lan;
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " m_isLanMode: " << m_isLanMode;
}

// CONTEXT-ONLY (0x001e8d54)
void OrcaServer::stopServer() {
    if (m_threadId != 0) {
        pthread_cancel(m_threadId);
        pthread_join(m_threadId, NULL);
        qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "...stopServer thread....";
        m_threadId = 0;
    }
    m_isLanMode = false;
    usleep(100000);
    m_httpServer.stop();
}

// CONTEXT-ONLY (0x001e8e88)
void OrcaServer::startOrcaServer() {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&m_threadId, &attr, orcaListenThread, this) != 0) {
        qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(m_threadId);
}

// CONTEXT-ONLY
// CONTEXT-SYMBOL
void OrcaServer::doOrcaServer() {
    m_bool_1a0 = true;
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << m_ipAddress;

    m_httpServer.set_keep_alive_max_count(1);
    m_httpServer.set_keep_alive_timeout(10);
    m_httpServer.set_read_timeout(5, 0);
    m_httpServer.set_write_timeout(5, 0);
    m_httpServer.set_idle_interval(0, 100000);

    m_httpServer.Post("/checkCode", [this](const httplib::Request &req, httplib::Response &res) {
        request_check_code(req, res);
    });
    m_httpServer.Post("/detail", [this](const httplib::Request &req, httplib::Response &res) {
        request_detail(req, res);
    });
    m_httpServer.Post("/product", [this](const httplib::Request &req, httplib::Response &res) {
        request_product(req, res);
    });
    m_httpServer.Post("/uploadGcode", [this](const httplib::Request &req, httplib::Response &res, const httplib::ContentReader &reader) {
        request_upload_gcode(req, res, reader);
    });
    m_httpServer.Post("/control", [this](const httplib::Request &req, httplib::Response &res) {
        request_control(req, res);
    });
    m_httpServer.Post("/gcodeList", [this](const httplib::Request &req, httplib::Response &res) {
        request_gcode_list(req, res);
    });
    m_httpServer.Post("/gcodeThumb", [this](const httplib::Request &req, httplib::Response &res) {
        request_gcode_thumb(req, res);
    });
    m_httpServer.Post("/printGcode", [this](const httplib::Request &req, httplib::Response &res) {
        request_print_gcode(req, res);
    });
    m_httpServer.Get("/getThum", [this](const httplib::Request &req, httplib::Response &res) {
        request_get_thum(req, res);
    });
    m_httpServer.Post("/notifyWanBind", [this](const httplib::Request &req, httplib::Response &res) {
        request_notifyWanBind(req, res);
    });
    m_httpServer.set_logger([](const httplib::Request &, const httplib::Response &) {});

    bool ret = m_httpServer.listen(m_ipAddress.toStdString(), 8898);
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "m_httpSvr.listen: " << ret;
}

// CONTEXT-ONLY (0x001e9944)
void *orcaListenThread(void *arg) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    ((OrcaServer *)arg)->doOrcaServer();
    return NULL;
}

// CONTEXT-ONLY (0x001e99cc)
void OrcaServer::initIPAddress(QString ip) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << ip;
    m_ipAddress = ip;
}

// CONTEXT-ONLY (0x001e9a7c)
bool OrcaServer::check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool isHeader) {
    (void)res;
    std::string body = "";
    if (isHeader) {
        body = req.get_header_value("jsonData");
    } else {
        body = req.body;
    }
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "req: " << QString().fromStdString(body);
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    std::string sn;
    std::string checkCode;
    if (QString().fromStdString(body).indexOf("page not found") != -1 || body.empty()) {
        out["code"] = -1;
        out["message"] = "Parameters is error";
        return false;
    }
    if (reader.parse(body, root)) {
        bool ret = false;
        if (root.isMember("serialNumber") && root.isMember("checkCode")) {
            if (root["serialNumber"].isString()) {
                sn = root["serialNumber"].asString();
            }
            if (root["checkCode"].isString()) {
                checkCode = root["checkCode"].asString();
            }
            std::string lanCode = getConfigFile()->configFile()->getLanModeCode();
            if (sn != m_printerSerialNumber) {
                out["code"] = 1;
                out["message"] = "SN is different";
                ret = false;
            } else if (checkCode != lanCode) {
                out["code"] = 1;
                out["message"] = "Access code is different";
                ret = false;
            } else {
                out["code"] = 0;
                out["message"] = "Success";
                ret = true;
            }
        } else {
            out["code"] = -1;
            out["message"] = "Parameters is error";
            ret = false;
        }
        Json::FastWriter writer;
        errMsg = writer.write(out);
        return ret;
    } else {
        out["code"] = -1;
        out["message"] = "Parameters is error";
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "parse json error ";
        return false;
    }
}

// CONTEXT-ONLY (0x001ea1cc)
// COPY-DRAFT (0x001e82d8)
std::string OrcaServer::getStatusString()
{
    if (ErrorDialog::instErrorDialog)
        return "error";
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 5: case 7: status = "printing"; break;
    default: status = "ready"; break;
    case 0: case 11: case 12: status = "ready"; break;
    case 6: status = "heating"; break;
    case 16: status = "sending"; break;
    case 8: status = "error"; break;
    case 9: status = "cancel"; break;
    case 10: status = "calibrate_doing"; break;
    case 13: status = "completed"; break;
    case 3: status = "pausing"; break;
    case 4: status = "canceling"; break;
    case 2: status = "pause"; break;
    case 14: status = "downloading"; break;
    case 15: status = "cloud_slicing"; break;
    case 17: status = "unzipping"; break;
    case 1: status = "busy"; break;
    }
    return status;
}

void OrcaServer::request_check_code(const httplib::Request &req, httplib::Response &res) {
    qDebug() << __FUNCTION__ << QString().fromStdString(req.body);
    std::string body = req.body;
    if (QString().fromStdString(body).indexOf("page not found") != -1 || body.empty()) {
        return;
    }
    Json::Reader reader;
    Json::Value root;
    std::string sn;
    std::string checkCode;
    if (!reader.parse(body, root)) {
        return;
    }
    Json::Value out;
    if (root.isMember("serialNumber") && root.isMember("checkCode")) {
        if (root["serialNumber"].isString()) {
            sn = root["serialNumber"].asString();
        }
        if (root["checkCode"].isString()) {
            checkCode = root["checkCode"].asString();
        }
        std::string lanCode = getConfigFile()->configFile()->getLanModeCode();
        if (lanCode == checkCode) {
            out["code"] = 0;
            out["message"] = "Success";
        } else if (sn != m_printerSerialNumber) {
            out["code"] = 1;
            out["message"] = "SN is different";
        } else if (checkCode != lanCode) {
            out["code"] = 1;
            out["message"] = "Access code is different";
        }
    } else {
        out["code"] = -1;
        out["message"] = "Parameters is different";
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
}

// UNPROMOTED: FIRMWAREEXE 0x001ea828
// UNPROMOTED_SYMBOL: _ZN10OrcaServer15request_controlERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_control(const httplib::Request &req, httplib::Response &res) {
    m_mutex_1e8.lock();
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        m_mutex_1e8.unlock();
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(body, root)) {
        qDebug() << __FUNCTION__ << " parse error ";
        m_mutex_1e8.unlock();
        return;
    }
    if (root.isMember("payload")) {
        Json::Value payload;
        payload = root["payload"];
        if (payload.isObject() && payload.isMember("cmd")) {
            std::string cmd = payload["cmd"].asString();
            qDebug() << __FUNCTION__ << " cmd: " << QString().fromStdString(cmd);
            if (cmd.compare("lightControl_cmd") == 0) {
                std::string status = payload["args"]["status"].asString();
                qDebug() << __FUNCTION__ << " status: " << QString().fromStdString(status);
            emit emitLightControl(status);
        }
        if (cmd.compare("circulateCtl_cmd") == 0) {
            std::string internal = payload["args"]["internal"].asString();
            std::string external = payload["args"]["external"].asString();
            emit emitCircleFanControl(internal, external);
        }
        if (cmd.compare("temperatureCtl_cmd") == 0) {
            int platform = -200;
            int rightNozzle = -200;
            int leftNozzle = -200;
            int chamber = -200;
            if (payload["args"].isMember("platform") && payload["args"].isObject()) {
                platform = payload["args"]["platform"].asInt();
                if (platform == -100) platform = 0;
            }
            if (payload["args"].isMember("rightNozzle") && payload["args"].isObject()) {
                rightNozzle = payload["args"]["rightNozzle"].asInt();
                if (rightNozzle == -100) rightNozzle = 0;
            }
            if (payload["args"].isMember("leftNozzle") && payload["args"].isObject()) {
                leftNozzle = payload["args"]["leftNozzle"].asInt();
                if (leftNozzle == -100) leftNozzle = 0;
            }
            if (payload["args"].isMember("chamber") && payload["args"].isObject()) {
                chamber = payload["args"]["chamber"].asInt();
                if (chamber == -100) chamber = 0;
            }
            emit emitTemperatureControl(platform, rightNozzle, leftNozzle, chamber);
        }
        if (cmd.compare("printerCtl_cmd") == 0) {
            float zAxis = -200.0f;
            int speed = -200;
            int chamberFan = -200;
            int coolingFan = -200;
            if (payload["args"].isMember("zAxisCompensation") && payload["args"].isObject()) {
                zAxis = payload["args"]["zAxisCompensation"].asFloat();
                if (zAxis > -190.0f && zAxis < -90.0f) zAxis = 0.0f;
            }
            if (payload["args"].isMember("speed") && payload["args"].isObject()) {
                speed = payload["args"]["speed"].asInt();
                if (speed == -100) speed = 0;
            }
            if (payload["args"].isMember("chamberFan") && payload["args"].isObject()) {
                chamberFan = payload["args"]["chamberFan"].asInt();
                if (chamberFan == -100) chamberFan = 0;
            }
            if (payload["args"].isMember("coolingFan") && payload["args"].isObject()) {
                coolingFan = payload["args"]["coolingFan"].asInt();
                if (coolingFan == -100) coolingFan = 0;
            }
            emit emitPrintSetControl(zAxis, speed, chamberFan, coolingFan);
        }
        if (cmd.compare("jobCtl_cmd") == 0) {
            std::string jobId = payload["args"]["jobID"].asString();
            std::string action = payload["args"]["action"].asString();
            emit emitPrintAction(jobId, action);
        }
        if (cmd.compare("delayClose_cmd") == 0) {
            std::string autoShut = payload["args"]["automaticShutdown"].asString();
            int shutTime = payload["args"]["shutdownAfterTime"].asInt();
            emit emitPowerOff(autoShut, shutTime);
        }
        if (cmd.compare("reName_cmd") == 0) {
            std::string name = payload["args"]["name"].asString();
            emit emitReName(name);
        }
        if (cmd.compare("calibration_cmd") == 0) {
            std::string leveling = payload["args"]["levelingDetection"].asString();
            std::string vibration = payload["args"]["vibrationCompensation"].asString();
            emit emitCalibration(leveling, vibration);
        }
        if (cmd.compare("streamCtrl_cmd") == 0) {
            std::string action = payload["args"]["action"].asString();
            emit emitCameraControl(action);
        }
        if (cmd.compare("userProfile_cmd") == 0) {
            std::string name = payload["args"]["name"].asString();
            std::string avatar = payload["args"]["avatar"].asString();
            emit emitChangeUserInfo(name, avatar);
        }
        if (cmd.compare("stateCtrl_cmd") == 0) {
            std::string status = payload["args"]["action"].asString();
            emit emitStateControl(status);
        }
        }
    }
    Json::Value out;
    out["code"] = 0;
    out["message"] = "Success";
    Json::FastWriter writer;
    std::string str = writer.write(out);
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "data:" << QString().fromStdString(str);
    res.set_content(str, "appliation/json");
    m_mutex_1e8.unlock();
}

// CONTEXT-ONLY (0x001eb7f0)
void OrcaServer::doTemperatureControl(int bed, int right, int left, int chamber) {
    qDebug() << __FUNCTION__ << "bed: " << bed;
    qDebug() << __FUNCTION__ << "right: " << right;
    qDebug() << __FUNCTION__ << "left: " << left;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    if (bed >= 0) {
        m_serial->setPlatformHeat(bed);
    }
    if (right >= 0) {
        m_serial->setNozzleHeat(right);
    }
}

// CONTEXT-ONLY (0x001eba04)
void OrcaServer::doPrintSetControl(float zoffset, int speed, int chamber, int coolling) {
    qDebug() << __FUNCTION__ << "offset: " << zoffset;
    qDebug() << __FUNCTION__ << "speed: " << speed;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    qDebug() << __FUNCTION__ << "cooling: " << coolling;
    if (Print::instPrint != NULL) {
        Print::instPrint->mainDoPrintSetControl(zoffset, speed, chamber, coolling);
    }
}

// CONTEXT-ONLY (0x001ebc14)
void OrcaServer::doPrintAction(std::string id, std::string action) {
    qDebug() << __FUNCTION__ << " id: " << QString().fromStdString(id);
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sig_printAction(action);
}

// CONTEXT-ONLY (0x001ebdf4)
void OrcaServer::doPowerOff(std::string off, int timeout) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "cmd: " << QString().fromStdString(off) << "  time: " << timeout;
    if (off.compare("open") == 0) {
        getConfigFile()->configFile()->setPowerStatus(true);
        getConfigFile()->configFile()->setPowerDelayTime(timeout);
    } else if (off.compare("close") == 0) {
        getConfigFile()->configFile()->setPowerStatus(false);
    }
    MainWindow::instMainWindow->doMainFlashMachineInfo();
}

// CONTEXT-ONLY (0x001ebf74)
void OrcaServer::doStateControl(std::string state) {
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(state);
    sig_printStateClear(state);
}

// CONTEXT-ONLY (0x001ec0d4)
void OrcaServer::doCameraControl(std::string action) {
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sync();
    system("echo 3 > /proc/sys/vm/drop_caches");
}

// CONTEXT-ONLY (0x001ec1fc)
void OrcaServer::doChangeUserInfo(std::string name, std::string avatar) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "name: " << QString().fromStdString(name);
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "thum: " << QString().fromStdString(avatar);
}

// CONTEXT-ONLY (0x001ec3b0)
void OrcaServer::request_product(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(body, root)) {
        return;
    }
    Json::Value out;
    Json::Value product;
    if (root.isMember("serialNumber") && root["serialNumber"].isString() &&
        root.isMember("checkCode") && root["checkCode"].isString()) {
        product["nozzleTempCtrlState"] = 1;
        product["chamberTempCtrlState"] = 0;
        product["platformTempCtrlState"] = 1;
        product["lightCtrlState"] = 1;
        product["internalFanCtrlState"] = 1;
        product["externalFanCtrlState"] = 1;
        out["code"] = 0;
        out["message"] = "Success";
        out["product"] = product;
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
}

// CONTEXT-ONLY (0x001ecd40)
void OrcaServer::request_get_thum(const httplib::Request &req, httplib::Response &res) {
    (void)req;
    m_mutex_200.lock();
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    if (Print::instPrint) {
        QString filePath = MainWindow::instMainWindow->getPrintFileName();
        if (filePath.isEmpty()) {
            Json::Value out;
            out["code"] = -1;
            out["message"] = "thumbnail error";
            Json::FastWriter writer;
            std::string str = writer.write(out);
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
            res.set_content(str, "appliation/json");
            m_mutex_200.unlock();
            return;
        }
        QString fileName = QFileInfo(filePath).fileName();
        QString baseName = QFileInfo(fileName).completeBaseName().trimmed();
        QString bmpPath = "/data/" + baseName + ".bmp";
        QString disposition = "inline; filename=" + baseName + ".bmp";
        std::string bmpPathStr = bmpPath.toStdString();
        std::ifstream ifs(bmpPathStr, std::ios::binary);
        if (ifs) {
            ifs.seekg(0, std::ios::end);
            size_t length = ifs.tellg();
            ifs.seekg(0, std::ios::beg);
            std::vector<char> buffer(length);
            ifs.read(buffer.data(), length);
            ifs.close();
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "length: " << length;
            res.set_header("Content-Type", "image/bmp");
            res.set_header("Content-Disposition", disposition.toStdString());
            res.set_content(buffer.data(), length, "image/bmp");
        } else {
            Json::Value out;
            out["code"] = -1;
            out["message"] = "thumbnail error";
            Json::FastWriter writer;
            std::string str = writer.write(out);
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
            res.set_content(str, "appliation/json");
        }
    } else {
        Json::Value out;
        out["code"] = -1;
        out["message"] = "thumbnail error";
        Json::FastWriter writer;
        std::string str = writer.write(out);
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
        res.set_content(str, "appliation/json");
    }
    m_mutex_200.unlock();
}

// CONTEXT-ONLY (0x001ed888)
float OrcaServer::getDiskFree() {
    struct statfs diskInfo;
    if (statfs("/data", &diskInfo) < 0) {
        qDebug() << "check space failed";
    }
    return (float)((long long)diskInfo.f_bavail * (long long)diskInfo.f_bsize) / (1024.0f * 1024.0f * 1024.0f);
}

// UNPROMOTED: FIRMWAREEXE 0x001ed92c
// UNPROMOTED_SYMBOL: _ZN10OrcaServer18getGcodeListDetailE13GcodeFileInfo
Json::Value OrcaServer::getGcodeListDetail(GcodeFileInfo info) {
    Json::Value detail;
    detail["gcodeFileName"] = ffsdk::FileManager::fileName(info.fileName.toStdString());
    detail["printingTime"] = info.printingTime;
    detail["totalFilamentWeight"] = (double)info.totalFilamentWeight;
    qDebug() << __FUNCTION__ << 1140 << "file:" << info.fileName
             << "printingTime:" << info.printingTime
             << "totalFilamentWeight:" << info.totalFilamentWeight;

    Json::Value toolDatas(Json::arrayValue);
    bool ifsEnable = PrintList::getInstance()->getFileIfsEnable(info.fileName);
    detail["useMatlStation"] = (info.gcodeToolCnt > 0 && ifsEnable);
    detail["gcodeToolCnt"] = info.gcodeToolCnt;

    Json::Value tool(Json::nullValue);
    QString slotIds = PrintList::getInstance()->getFileSlotId(info.fileName);
    for (int i = 0; i < 1; ++i) {
        if (info.useMatlStation & (1 << i)) {
            std::string matColor = info.materialColor.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
            std::string matName = info.materialName.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
            QString slot = slotIds.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed();
            tool["toolId"] = 0;
            tool["slotId"] = slot.toInt();
            tool["materialName"] = matName;
            tool["materialColor"] = matColor;
            tool["filamentWeight"] = (double)info.filamentWeight;
            toolDatas[i] = tool;
            qDebug() << __FUNCTION__ << 1166 << "i:" << i << "count:" << 0 << "filamentWeight:" << info.filamentWeight;
        }
    }
    detail["gcodeToolDatas"] = toolDatas;
    return detail;
}

// CONTEXT-ONLY
// CONTEXT-SYMBOL
void OrcaServer::request_gcode_list(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(body, root)) {
        return;
    }
    Json::Value out;
    Json::Value gcodeList;
    Json::Value gcodeListDetail;
    std::vector<ffsdk::FileInfo> files;
    QString dataDir = "/data";
    std::vector<std::string> suffixes;
    suffixes.push_back(".g");
    suffixes.push_back(".gx");
    suffixes.push_back(".gcode");
    suffixes.push_back(".3mf");
    if (ffsdk::FileManager::entryList(files, dataDir.toStdString(), false, true, true, "", suffixes) != 0) {
        qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "ffsdk::FileManager::entryList error";
        return;
    }
    std::list<ffsdk::FileInfo> fileList;
    for (size_t i = 0; i < files.size(); ++i) {
        fileList.push_back(files[i]);
    }
    files.clear();
    fileList.sort(compare_character_time_orca());
    fileList.reverse();
    for (auto it = fileList.begin(); it != fileList.end(); ++it) {
        files.push_back(*it);
    }
    fileList.clear();

    int count = (int)files.size();
    if (count >= 10) {
        count = 10;
    }
    QString fileName;
    QString fullPath;
    int idx = 0;
    for (int i = 0; i < count; ++i) {
        if (files[i].type == 1) {
            fullPath = QString().fromStdString(files[i].path);
            fileName = QString().fromStdString(ffsdk::FileManager::fileName(files[i].path));
            gcodeList.append(fileName.toStdString());
            gcodeListDetail[idx] = getGcodeListDetail(PrintList::getInstance()->getFileInfoOrParse(fullPath));
            ++idx;
        }
    }
    out["code"] = 0;
    out["message"] = "Success";
    out["gcodeList"] = gcodeList;
    out["gcodeListDetail"] = gcodeListDetail;
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
}

// CONTEXT-ONLY (0x001ee96c)
void OrcaServer::request_notifyWanBind(const httplib::Request &req, httplib::Response &res) {
    qCritical() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << QString().fromStdString(req.body);
    std::string body = req.body;
    if (QString().fromStdString(body).contains("page not found") || body.empty()) {
        return;
    }
    Json::Reader reader;
    Json::Value root;
    std::string sn;
    if (reader.parse(body, root)) {
        Json::Value rsp;
        if (root.isMember("serialNumber")) {
            if (root["serialNumber"].isString()) {
                sn = root["serialNumber"].asString();
            }
            if (sn == m_printerSerialNumber) {
                rsp["code"] = 0;
                rsp["message"] = "Success";
                sig_notifyWanBind();
            } else {
                rsp["code"] = -1;
                rsp["message"] = "SN is different";
            }
        } else {
            rsp["code"] = -1;
            rsp["message"] = "SN is different";
        }
        Json::FastWriter writer;
        std::string out = writer.write(rsp);
        res.set_content(out.c_str(), out.size(), "appliation/json");
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001f0b30
// UNPROMOTED_SYMBOL: _ZN10OrcaServer19request_print_gcodeERKN7httplib7RequestERNS0_8ResponseE
void OrcaServer::request_print_gcode(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    if (!reader.parse(body, root)) {
        return;
    }
    std::string fileName;
    bool isLevel = false;
    if (root.isMember("fileName") && root.isMember("levelingBeforePrint")) {
        if (root["fileName"].isString()) {
            fileName = root["fileName"].asString();
        }
        if (root["levelingBeforePrint"].isBool()) {
            isLevel = root["levelingBeforePrint"].asBool();
        }
        qDebug() << "../source/httplib/orcaServer.cpp" << "fileName:" << QString().fromStdString(fileName);
        qDebug() << "../source/httplib/orcaServer.cpp" << "isLevel:" << (isLevel ? "true" : "false");
        QString filePath = QString("/data") + "/" + QString().fromStdString(fileName);
        if (MainWindow::instMainWindow->getMainMachineStatus() != 0) {
            out["code"] = 2;
            out["message"] = "Printer is Busy.";
        } else {
            QFile file(filePath);
            if (!file.exists()) {
                out["code"] = 3;
                out["message"] = "File does not exist.";
            } else {
                out["code"] = 0;
                out["message"] = "Success";
                emit sig_cloudstartprint(filePath, false, true, isLevel);
            }
        }
    } else {
        out["code"] = -1;
        out["message"] = "Parameter is error.";
    }
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
}

// CONTEXT-ONLY (0x001f2600)
// COPY-DRAFT (0x001eee9c)
void OrcaServer::request_detail(const httplib::Request &req, httplib::Response &res)
{
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__;
    m_mutex_1b8.lock();

    std::string errBody;
    if (!check_sn_access(req, res, errBody, false)) {
        res.set_content(errBody, "appliation/json");
        m_mutex_1b8.unlock();
        return;
    }

    std::string body = req.body;
    Json::Reader reader;
    Json::Value reqRoot;
    if (!reader.parse(body, reqRoot, true)) {
        m_mutex_1b8.unlock();
        return;
    }

    Json::Value respRoot;
    Json::Value detail;
    if (reqRoot.isMember("serialNumber") && reqRoot["serialNumber"].isString() &&
        reqRoot.isMember("checkCode") && reqRoot["checkCode"].isString()) {
        detail["nozzleCnt"] = 1;
        detail["nozzleStyle"] = 0;
        detail["measure"] = "220X220X220";
        detail["nozzleModel"] = getConfigFile()->configFile()->getExtruderTypeInfo();
        detail["firmwareVersion"] = m_str_1b0;
        detail["macAddr"] = m_etcMacAddress;
        detail["pid"] = QString("0024").toInt(0, 16);
        detail["ipAddr"] = MainWindow::instMainWindow->getMainNetworkIp().toStdString();
        detail["name"] = getConfigFile()->configFile()->getPrinterName();
        detail["location"] = getConfigFile()->configFile()->getPrinterLocalName();
        detail["rightTemp"] = static_cast<double>(MainWindow::instMainWindow->getNozzleRightRealTemp());
        detail["leftTemp"] = 0;
        detail["rightTargetTemp"] = static_cast<double>(MainWindow::instMainWindow->getNozzleRightTargetTemp());
        detail["leftTargetTemp"] = 0;
        detail["platTemp"] = static_cast<double>(MainWindow::instMainWindow->getBedRealTemp());
        detail["platTargetTemp"] = static_cast<double>(MainWindow::instMainWindow->getBedTargetTemp());
        detail["chamberTemp"] = 0;
        detail["chamberTargetTemp"] = 0;
        detail["internalFanStatus"] = getConfigFile()->configFile()->getInternalFilter() ? "open" : "close";
        detail["externalFanStatus"] = getConfigFile()->configFile()->getExternalFilter() ? "open" : "close";
        detail["doorStatus"] = "close";
        detail["lightStatus"] = ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light ? "open" : "close";
        detail["autoShutdown"] = getConfigFile()->configFile()->getPowerStatus() ? "open" : "close";
        detail["autoShutdownTime"] = getConfigFile()->configFile()->getPowerDelayTime();
        detail["tvoc"] = static_cast<int>(MainWindow::instMainWindow->getTvocValue());
        detail["cumulativePrintTime"] = getConfigFile()->configFile()->getPrinterTotalTime();
        detail["cumulativeFilament"] = static_cast<double>(getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f);
        detail["remainingDiskSpace"] = static_cast<double>(getDiskFree());
        detail["polarRegisterCode"] = getConfigFile()->configFile()->getPolarCloudSerialNo();
        detail["flashRegisterCode"] = getConfigFile()->configFile()->getFlashCloudRegCode();

        std::string errCode = MainWindow::instMainWindow->getErrorCode().toStdString();
        if (ErrorDialog::instErrorDialog == nullptr) {
            if (errCode != "E0113") {
                detail["errorCode"] = "";
            } else {
                detail["errorCode"] = errCode;
            }
        } else {
            detail["errorCode"] = errCode;
        }

        detail["status"] = getStatusString();

        if (getConfigFile()->configFile()->getCameraStatus() && !m_ipAddress.isEmpty()) {
            QString streamUrl = "http://" + m_ipAddress + ":8080" + "/?action=stream";
            detail["cameraStreamUrl"] = streamUrl.toStdString();
        } else {
            detail["cameraStreamUrl"] = "";
        }

        detail["camera"] = getConfigFile()->configFile()->getCameraStatus();

        if (Print::instPrint != nullptr) {
            QString fileName = QFileInfo(MainWindow::instMainWindow->getPrintFileName()).fileName();
            QString thumbPath = "/data/" + QFileInfo(fileName).completeBaseName().trimmed() + ".bmp";
            if (!QFile(thumbPath).exists()) {
                detail["printFileThumbUrl"] = "";
            } else {
                QString thumbUrl = "http://" + m_ipAddress + ":" + QString().number(8898) + "/getThum";
                detail["printFileThumbUrl"] = thumbUrl.toStdString();
            }
            detail["printFileName"] = fileName.toStdString();

            float progress = MainWindow::instMainWindow->m_printProgress;
            if (MainWindow::instMainWindow->m_isPrinting) {
                float totalSec = static_cast<float>(MainWindow::instMainWindow->m_estimatedTotalSec);
                detail["estimatedTime"] = static_cast<double>(totalSec) * (1.0 - static_cast<double>(progress));
            } else {
                detail["estimatedTime"] = 0;
            }
            detail["printDuration"] = MainWindow::instMainWindow->m_printDuration;
            detail["printProgress"] = static_cast<double>(progress);
            detail["estimatedRightLen"] = static_cast<double>(SerialObject::getInstance(QString(""), 202)->getCurrentPrintFilamentLength());
            detail["estimatedLeftLen"] = 0;

            PrintSetInfo info;
            Print::instPrint->getPrintSetInfo(info);
            detail["printLayer"] = info.printLayer;
            detail["targetPrintLayer"] = info.targetPrintLayer;
            detail["currentPrintSpeed"] = info.currentPrintSpeed;
            detail["printSpeedAdjust"] = info.printSpeedAdjust;
            detail["fillAmount"] = info.fillAmount;
            detail["chamberFanSpeed"] = info.chamberFanSpeed;
            detail["coolingFanSpeed"] = info.coolingFanSpeed;
            detail["zAxisCompensation"] = static_cast<double>(QString().number(static_cast<double>(info.zAxisCompensation), 'f', 3).toFloat());
            detail["rightFilamentType"] = info.rightFilamentType;
            detail["leftFilamentType"] = info.leftFilamentType;
            detail["estimatedRightWeight"] = static_cast<double>(info.estimatedRightWeight);
            detail["estimatedLeftWeight"] = 0.0;
        } else {
            detail["printFileName"] = "";
            detail["printFileThumbUrl"] = "";
            detail["estimatedTime"] = 0.0;
            detail["printDuration"] = 0;
            detail["printProgress"] = 0.0;
            detail["estimatedRightLen"] = 0;
            detail["estimatedLeftLen"] = 0;
            detail["printLayer"] = 0;
            detail["targetPrintLayer"] = 0;
            detail["currentPrintSpeed"] = 0;
            detail["printSpeedAdjust"] = 0.0;
            detail["fillAmount"] = 0;
            detail["chamberFanSpeed"] = 0;
            detail["coolingFanSpeed"] = 0;
            detail["zAxisCompensation"] = 0.0;
            detail["rightFilamentType"] = "";
            detail["leftFilamentType"] = "";
            detail["estimatedRightWeight"] = 0.0;
            detail["estimatedLeftWeight"] = 0.0;
        }

        respRoot["code"] = 0;
        respRoot["message"] = "Success";
        respRoot["detail"] = detail;
    }

    Json::FastWriter writer;
    std::string data = writer.write(respRoot);
    res.set_content(data, "appliation/json");
    qDebug() << __func__ << "data: " << QString().fromStdString(data);
    m_mutex_1b8.unlock();
}

// COPY-DRAFT (0x001f1320)
void OrcaServer::request_upload_gcode(const httplib::Request &req, httplib::Response &res,
                                      const httplib::ContentReader &content_reader)
{
    m_mutex_1d0.lock();
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__;
    system("echo 3 > /proc/sys/vm/drop_caches");

    if (g_orcaBusyFlag != 0) {
        Json::Value root;
        root["code"] = 2;
        root["message"] = "Printer is busy";
        Json::FastWriter writer;
        std::string data = writer.write(root);
        qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "finished " << "data:"
                 << QString().fromStdString(data);
        res.set_content(data, "appliation/json");
        m_mutex_1d0.unlock();
        return;
    }

    std::string serialNumber = req.get_header_value("serialNumber", 0);
    std::string checkCode = req.get_header_value("checkCode", 0);
    int fileSize = QString().fromStdString(req.get_header_value("fileSize", 0)).toInt();
    std::string printNowStr = req.get_header_value("printNow", 0);
    std::string levelingStr = req.get_header_value("levelingBeforePrint", 0);

    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "serialNumber: "
             << QString().fromStdString(serialNumber);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "checkCode: "
             << QString().fromStdString(checkCode);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "fileSize: " << fileSize;
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "printNow: "
             << QString().fromStdString(printNowStr);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "levelingBeforePrint: "
             << QString().fromStdString(levelingStr);

    bool printNow = (printNowStr == "true");
    bool levelingBeforePrint = (levelingStr == "true");
    bool hasError = false;
    Json::Value root;
    std::string localCode = getConfigFile()->configFile()->getLanModeCode();

    if (serialNumber != m_printerSerialNumber) {
        root["code"] = 1;
        root["message"] = "SN is different";
        hasError = true;
    } else if (checkCode != localCode) {
        root["code"] = 1;
        root["message"] = "Access code is different";
        hasError = true;
    } else if (fileSize == 0) {
        root["code"] = -1;
        root["message"] = "File size is 0";
        hasError = true;
    } else if (printNow && g_orcaBusyFlag != 0) {
        root["code"] = 2;
        root["message"] = "Printer is busy";
        hasError = true;
    } else {
        root["code"] = 0;
        root["message"] = "Success";
        hasError = false;
    }

    qDebug() << __func__ << "serialNumber: " << QString().fromStdString(serialNumber)
             << " checkCode: " << QString().fromStdString(checkCode)
             << " localCode: " << QString().fromStdString(localCode);
    qDebug() << __func__ << "fileSize: " << fileSize
             << " printNow: " << QString().fromStdString(printNowStr)
             << " beforePrint: " << QString().fromStdString(levelingStr);

    if (req.is_multipart_form_data()) {
        int receivedBytes = 0;
        httplib::MultipartFormDataItems files;
        QFile file;
        QString fileName("");
        QString filePath("");
        QString fileDir("");

        auto onHeader = [&hasError, &files, &filePath, &fileDir, this, &fileName, &file](
                            const httplib::MultipartFormData &item) -> bool {
            if (hasError) {
                return true;
            }
            files.push_back(item);
            filePath = QString().fromStdString(item.filename);
            fileDir = QString().fromStdString(item.name);
            qDebug() << __FUNCTION__
                     << "upload filename: " << filePath << " name:" << fileDir;
            qDebug() << __FUNCTION__
                     << "upload actual filename: " << QFileInfo(filePath).fileName();
            if (fileDir == "gcodeFile") {
                emit sig_cloudDownloadProgressShow(QFileInfo(filePath).fileName(),
                                                   tr("Cloud tasks downloading..."), true);
                fileName = QString("/data/") + QFileInfo(filePath).fileName();
                file.setFileName(fileName);
                if (file.exists()) {
                    file.remove();
                    sync();
                }
                file.open(QIODevice::WriteOnly | QIODevice::Truncate);
                return true;
            }
            return true;
        };

        auto onData = [&hasError, &receivedBytes, &file, &fileSize, this](
                          const char *data, size_t len) -> bool {
            if (!hasError) {
                receivedBytes += len;
                file.write(data, len);
                setUploadProgress(receivedBytes, fileSize);
            }
            return true;
        };

        content_reader(onHeader, onData);
        file.close();
        sync();
        system("echo 3 > /proc/sys/vm/drop_caches");

        if (!hasError) {
            if (receivedBytes == fileSize) {
                root["code"] = 0;
                root["message"] = "Success";
                qDebug() << "../source/httplib/orcaServer.cpp" << __func__
                         << "multipart_form_data upload file sucessful ";
                sig_cloudDownloadProgressClose();
                getConfigFile()->configFile()->updateFileModifyTime(fileName.toStdString());
                sig_cloudstartprint(fileName, false, printNow, levelingBeforePrint);
            } else {
                file.remove();
                sync();
                sig_cloudDownloadProgressClose();
                sig_cloudDownloadErrorDialogShow(Icon_Type_Error, tr("Fail to download model"));
                root["code"] = -1;
                root["message"] = "Send file error";
                qDebug() << "../source/httplib/orcaServer.cpp" << __func__
                         << "multipart_form_data upload file failed ";
            }
        }
    } else {
        root["code"] = -1;
        root["message"] = "Content-type is error";
    }

    Json::FastWriter writer;
    std::string data = writer.write(root);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "finished " << "data:"
             << QString().fromStdString(data);
    res.set_content(data, "appliation/json");
    m_mutex_1d0.unlock();
}

void OrcaServer::request_gcode_thumb(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    if (!reader.parse(body, root)) {
        return;
    }
    QString fileName;
    QString suffix;
    QString thumPath;
    if (root.isMember("fileName") && root["fileName"].isString()) {
        fileName = QString().fromStdString(root["fileName"].asString());
        suffix = QFileInfo(fileName).suffix();
        if (suffix == "3mf") {
            QString pngPath = QString("/data/3mf/thum") + "/" + QFileInfo(fileName).fileName() + ".png";
            if (!QFile(pngPath).exists()) {
                pngPath = ICON_PATH + "G_File.png";
            }
            thumPath = QString("/data/uploadThumbnail") + "/" + QFileInfo(fileName).completeBaseName().trimmed() + ".png";
            ffsdk::FileManager::copy(pngPath.toStdString(), thumPath.toStdString(), std::function<void(int, int)>());
        } else {
            QString gcodePath = QString("/data") + "/" + fileName;
            QImage img = readFileGetImage(gcodePath, 140, 110, true);
            thumPath = QString("/data/uploadThumbnail") + "/" + QFileInfo(fileName).completeBaseName().trimmed() + ".bmp";
            if (!img.isNull()) {
                img.save(thumPath);
                qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "gcode image";
            } else {
                QFile file;
                file.copy(ICON_PATH + "G_File.bmp", thumPath);
                qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "gcode image error, go default image";
            }
        }
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "fileName: " << fileName;
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "fileName thum: " << thumPath;
        QImage image(thumPath);
        QByteArray ba;
        QBuffer buffer(&ba);
        if (buffer.open(QIODevice::WriteOnly)) {
            if (QFileInfo(thumPath).suffix() == "png") {
                image.save(&buffer, "PNG");
            } else if (QFileInfo(thumPath).suffix() == "bmp") {
                image.save(&buffer, "BMP");
            }
            QString base64 = QString(ba.toBase64());
            out["code"] = 0;
            out["message"] = "Success";
            out["imageData"] = base64.toStdString();
        } else {
            out["code"] = -1;
            out["message"] = "File does not exist";
            out["imageData"] = "";
        }
        Json::FastWriter writer;
        std::string str = writer.write(out);
        res.set_content(str, "appliation/json");
        qDebug() << __FUNCTION__ << "data: " << QString().fromStdString(str);
    }
}
