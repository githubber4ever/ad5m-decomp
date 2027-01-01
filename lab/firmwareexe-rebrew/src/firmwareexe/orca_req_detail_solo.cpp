// Draft for 0x001eee9c (_ZN10OrcaServer14request_detailERKN7httplib7RequestERNS0_8ResponseE)

#include <cstdint>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_ord()
{
    return __func__;
}

static void __attribute__((used)) _ctx_str_dispose(std::string &a, std::string &b)
{
    std::string t1(a);
    std::string t2(b);
    t1.assign("");
    t2.assign("");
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
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static T *m_instance;
    static inline T *instance()
    {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance = new T();
            }
        }
        return m_instance;
    }
};
} // namespace ffsdk

class FanRunInfo {
public:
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
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
};

class Config {
public:
    std::string getExtruderTypeInfo();
    std::string getPrinterName();
    std::string getPrinterLocalName();
    bool getInternalFilter();
    bool getExternalFilter();
    bool getPowerStatus();
    int getPowerDelayTime();
    int getPrinterTotalTime();
    float getFilamentCumulative();
    std::string getPolarCloudSerialNo();
    std::string getFlashCloudRegCode();
    bool getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int type);
    float getCurrentPrintFilamentLength();
};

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

class Print {
public:
    static Print *instPrint;
    void getPrintSetInfo(PrintSetInfo &info);
};

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x1b8];
    int m_printDuration;      // +0x1b8
    int m_estimatedTotalSec;  // +0x1bc
    bool m_isPrinting;        // +0x1c0
    uint8_t pad_1c1[3];
    float m_printProgress;    // +0x1c4

    QString getMainNetworkIp();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    float getTvocValue();
    QString getErrorCode();
    QString getPrintFileName();
};

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
    alignas(double) uint8_t storage[0x18];

public:
    Value(ValueType type = nullValue);
    Value(int value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    bool isString() const;
};

class Reader {
    uint8_t storage[0x74];

public:
    Reader();
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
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
    virtual ~FastWriter() {}
    std::string write(const Value &root);
};
} // namespace Json

namespace httplib {
struct Request {
    uint8_t pad_00[0x20];
    std::string body; // +0x20
};

struct Response {
    void set_content(const char *s, size_t n, const std::string &content_type);
    void set_content(const std::string &s, const std::string &content_type)
    {
        set_content(s.data(), s.size(), content_type);
    }
};
} // namespace httplib

class OrcaServer : public QObject {
public:
    uint8_t pad_08[0x198 - 0x08];
    QString m_ipAddr;                  // +0x198
    uint8_t pad_19c[0x1ac - 0x19c];
    std::string m_printerSerialNumber; // +0x1ac
    std::string m_firmwareVersion;     // +0x1b0
    std::string m_etcMacAddress;       // +0x1b4
    ffsdk::Mutex m_mutex_1b8;          // +0x1b8

    bool check_sn_access(const httplib::Request &req, httplib::Response &res,
                         std::string &outBody, bool flag);
    float getDiskFree();
    std::string getStatusString();
    void request_detail(const httplib::Request &req, httplib::Response &res);
};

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
        detail["firmwareVersion"] = m_firmwareVersion;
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
        if (ErrorDialog::instErrorDialog != nullptr) {
            detail["errorCode"] = errCode;
        } else if (errCode == "E0113") {
            detail["errorCode"] = errCode;
        } else {
            detail["errorCode"] = "";
        }

        detail["status"] = getStatusString();

        if (getConfigFile()->configFile()->getCameraStatus() && !m_ipAddr.isEmpty()) {
            QString streamUrl = "http://" + m_ipAddr + ":8080" + "/?action=stream";
            detail["cameraStreamUrl"] = streamUrl.toStdString();
        } else {
            detail["cameraStreamUrl"] = "";
        }

        detail["camera"] = getConfigFile()->configFile()->getCameraStatus();

        if (Print::instPrint != nullptr) {
            QString fileName = QFileInfo(MainWindow::instMainWindow->getPrintFileName()).fileName();
            QString baseName = QFileInfo(fileName).completeBaseName().trimmed();
            QString thumbPath = "/data/" + baseName + ".bmp";
            if (QFile(thumbPath).exists()) {
                QString thumbUrl = "http://" + m_ipAddr + ":" + QString().number(8898) + "/getThum";
                detail["printFileThumbUrl"] = thumbUrl.toStdString();
            } else {
                detail["printFileThumbUrl"] = "";
            }
            detail["printFileName"] = fileName.toStdString();

            if (MainWindow::instMainWindow->m_isPrinting) {
                float totalSec = static_cast<float>(MainWindow::instMainWindow->m_estimatedTotalSec);
                detail["estimatedTime"] = static_cast<double>(totalSec) * (1.0 - static_cast<double>(MainWindow::instMainWindow->m_printProgress));
            } else {
                detail["estimatedTime"] = 0;
            }
            detail["printDuration"] = MainWindow::instMainWindow->m_printDuration;
            detail["printProgress"] = static_cast<double>(MainWindow::instMainWindow->m_printProgress);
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
