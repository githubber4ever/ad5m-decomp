#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <cstdint>
#include <deque>
#include <mutex>
#include <pthread.h>
#include <string>

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    Value &append(Value &&value);
    bool isNull() const;
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
};

class Writer {
public:
    virtual ~Writer();
};

class FastWriter : public Writer {
public:
    FastWriter();
    std::string write(const Value &root);
private:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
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

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo() {}
    AppRegInfo(const AppRegInfo &other);
    ~AppRegInfo();
};

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
};

struct AppPostStatus {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c;
    std::string s20, s24, s28, s2c, s30, s34, s38, s3c;
    int i40, i44;
    float i48;
    int i4c, i50, i54, i58, i5c;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    std::string s80, s84;
    int i88;
    float i8c;
    std::string s90, s94, s98, s9c, sa0, sa4, sa8;
    int iac;
    AppPrintingInfo printingInfo;
    bool b104, b105;
    ~AppPostStatus();
};

namespace ffsdk {
class Mutex {
    pthread_mutex_t native_;
public:
    void lock();
    void unlock();
};
}

class Config {
public:
    std::string getPrinterLanguage();
    int getPrinterTotalTime();
    bool getPowerStatus();
    int getPowerDelayTime();
    std::string getPrinterLocalName();
    std::string getPolarCloudSerialNo();
    std::string getFlashCloudRegCode();
    std::string getExtruderTypeInfo();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    QString getErrorCode();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    float getTvocValue();
};

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

struct EXCLUDE_OBJECT {
    std::string name;
    uint8_t pad_04[0x0c];
    bool excluded;
};

class Print {
    uint8_t pad00[0x110];
public:
    static Print *instPrint;
    enum State { Playing = 2, Paused = 4 };
    State m_printState;
    uint8_t pad114[0x424 - 0x114];
    QList<EXCLUDE_OBJECT> m_excludeObjects;
};

class MqttManager {
public:
    void sendTeamDataMsg(const std::string &message);
};

class AppClient : public QObject {
    uint8_t pad08[0x298 - sizeof(QObject)];
    MqttManager *m_mqttManager;
    uint8_t pad29c[0x2cc - 0x29c];
    std::string m_previousStatus;
    uint8_t pad2d0[0x34c - 0x2d0];
    ffsdk::Mutex m_statusMutex;
    uint8_t pad364[0x440 - 0x364];
    bool m_connected;

public:
    void getAppRegInfo(AppRegInfo &info);
    void getAppPostStatus(AppPostStatus &status);
    void setAppPostStatus(AppPostStatus &status);
    void getPrintingInfo(AppPrintingInfo &info);
    std::string getIpAddress();
    std::string getStatusString();
    std::string getStreamAddress();
    std::string getHlsStreamAddress();
    std::string getLightStatus();
    float getCumulativeFilament();
    std::string getInternalStatus();
    std::string getExternalStatus();
    float getDiskFree();
    int printerInfoTojson(const AppPostStatus &status, std::string &output);
    bool checkNeedUploadStatus(std::string status);
    bool doUploadStatus(std::string status);
    int appStartPostStatus();
};

static_assert(sizeof(AppRegInfo) == 0x80, "registration layout");
static_assert(sizeof(AppPostStatus) == 0x108, "status layout");

// Draft for 0x001c0390. The lock is released on parse failure and payloads stay out of logs.
int AppClient::appStartPostStatus()
{
    if (!m_connected) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << " wifi down: ---------------------";
        return 0;
    }

    std::unique_lock<ffsdk::Mutex> lock(m_statusMutex);
    AppRegInfo registration;
    getAppRegInfo(registration);
    AppPostStatus status;
    getAppPostStatus(status);
    status.s00 = registration.s04;
    status.s04 = registration.s38;
    status.s08 = registration.s10;
    status.s0c = registration.s14;
    status.s10 = QString("0024").toStdString();
    status.s14 = registration.s34;
    status.s24 = registration.s30;
    status.s28 = registration.s1c;
    status.s2c = getIpAddress();
    status.s30.assign("close", 5);
    const std::string errorCode = MainWindow::instMainWindow->getErrorCode().toStdString();
    if (ErrorDialog::instErrorDialog || errorCode == "E0018")
        status.s1c = errorCode;
    else
        status.s1c.assign("");
    status.s18 = getStatusString();
    status.s38 = getStreamAddress();
    status.s3c = getHlsStreamAddress();
    status.s34 = getLightStatus();
    status.i40 = 0;
    status.i44 = 0;
    status.s94 = getConfigFile()->configFile()->getPrinterLanguage();
    status.i4c = getConfigFile()->configFile()->getPrinterTotalTime() / 60;
    status.i50 = static_cast<int>(static_cast<unsigned>(getConfigFile()->configFile()->getPrinterTotalTime()) * 60u);
    status.i48 = getCumulativeFilament();
    status.i54 = static_cast<int>(MainWindow::instMainWindow->getNozzleRightRealTemp());
    status.i58 = static_cast<int>(MainWindow::instMainWindow->getNozzleRightRealTemp());
    status.i5c = static_cast<int>(MainWindow::instMainWindow->getNozzleRightTargetTemp());
    status.i60 = static_cast<int>(MainWindow::instMainWindow->getNozzleRightTargetTemp());
    status.i64 = static_cast<int>(MainWindow::instMainWindow->getBedRealTemp());
    status.i68 = static_cast<int>(MainWindow::instMainWindow->getBedTargetTemp());
    status.s98 = getInternalStatus();
    status.s9c = getExternalStatus();
    const bool powerOn = getConfigFile()->configFile()->getPowerStatus();
    status.sa4.assign(powerOn ? "open" : "close", powerOn ? 4 : 5);
    status.iac = getConfigFile()->configFile()->getPowerDelayTime();
    status.sa0 = getConfigFile()->configFile()->getPrinterLocalName();
    status.i6c = 0;
    status.i70 = 0;
    status.i74 = static_cast<int>(MainWindow::instMainWindow->getTvocValue());
    status.i78 = 1;
    status.i7c = 0;
    status.s80 = getConfigFile()->configFile()->getPolarCloudSerialNo();
    status.s84 = getConfigFile()->configFile()->getFlashCloudRegCode();
    status.i88 = 0;
    status.i8c = getDiskFree();
    status.s90 = getConfigFile()->configFile()->getExtruderTypeInfo();
    status.b104 = true;
    status.b105 = false;
    if (Print::instPrint &&
        (Print::instPrint->m_printState == Print::Playing || Print::instPrint->m_printState == Print::Paused)) {
        QList<EXCLUDE_OBJECT> objects = Print::instPrint->m_excludeObjects;
        status.b105 = objects.end() - objects.begin() >= 2;
    }

    AppPrintingInfo printing;
    getPrintingInfo(printing);
    status.printingInfo = printing;
    qDebug() << "../source/app/appClient.cpp" << __func__ << " status.printingInfo = printingInfo end";
    setAppPostStatus(status);

    std::string request;
    printerInfoTojson(status, request);
    if (checkNeedUploadStatus(request)) {
        Json::Reader reader;
        Json::Value root;
        if (!reader.parse(request, root, true))
            return 0;
        if (root.isMember("payload")) {
            Json::Value data = root["payload"]["data"];
            Json::FastWriter writer;
            const std::string message = writer.write(data);
            for (int attempts = 3; attempts > 0; --attempts) {
                if (doUploadStatus(message))
                    break;
                if (m_mqttManager) {
                    Json::Value event;
                    event["eventType"] = "device_keep_alive";
                    event["deviceID"] = registration.s38;
                    Json::FastWriter w;
                    m_mqttManager->sendTeamDataMsg(w.write(event));
                }
            }
        }
    }

    if (m_mqttManager) {
        if (m_previousStatus != request) {
            m_mqttManager->sendTeamDataMsg(request);
            m_previousStatus = request;
        } else {
            Json::Value event;
            event["eventType"] = "device_keep_alive";
            event["deviceID"] = registration.s38;
            Json::FastWriter w;
            m_mqttManager->sendTeamDataMsg(w.write(event));
        }
    }
    lock.unlock();
    return 0;
}
