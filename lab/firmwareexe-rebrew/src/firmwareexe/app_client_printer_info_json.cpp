#include <cstdint>
#include <cstring>
#include <deque>
#include <string>

#include <QtCore/QObject>
#include <QtCore/QString>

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
    Value(unsigned long long value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    bool isMember(const char *key) const;
    int asInt() const;
    float asFloat() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    std::string write(const Value &root) override;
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

struct GcodeFileInfo {
    int f00;
    int f04;
    int f08;
    int arr1[4];
    float arr2[4];
    float f2c;
    QString s30;
    QString s34;
    QString s38;
};

class PrintList {
public:
    static PrintList *getInstance();
    GcodeFileInfo getFileInfo(QString filePath);
};

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x1aa];
    bool m_cameraExist;
    QString getPrintFileName();
};

class SerialObject;

class AppClient : public QObject {
    uint8_t pad[0x2c8 - sizeof(QObject)];
    std::string m_strUploadStatus;
    uint8_t pad2cc[0x37c - 0x2cc];
    SerialObject *m_serial;

public:
    Json::Value getGcodeDetail(GcodeFileInfo info);
    Json::Value getIndepMatlInfo();
    Json::Value getExcludeObjects();
    bool checkNeedUploadStatus(std::string status);
    int printerInfoTojson(const AppPostStatus &status, std::string &output);
};

unsigned long long getDeviceCapability();

// ADDRESS: FIRMWAREEXE 0x001b424c
// SYMBOL: _ZN9AppClient17printerInfoTojsonERK13AppPostStatusRSs
int AppClient::printerInfoTojson(const AppPostStatus &status, std::string &output)
{
    Json::Value root;
    Json::Value data;
    const AppPrintingInfo &printing = status.printingInfo;
    data["moveCtrl"] = 1;
    data["extrudeCtrl"] = 1;
    data["nozzleCount"] = status.i78;
    data["nozzleStyle"] = status.i7c;
    data["measure"] = status.s28;
    data["sn"] = status.s08;
    data["mac"] = status.s0c;
    data["printerName"] = status.s00;
    data["deviceID"] = status.s04;
    data["pid"] = status.s10;
    data["authToken"] = status.s14;
    data["status"] = status.s18;
    data["errorCode"] = status.s1c;
    data["firmwareVersion"] = status.s24;
    data["capability"] = getDeviceCapability();
    data["ipAddress"] = status.s2c;
    data["door"] = status.s30;
    data["light"] = status.s34;
    data["language"] = status.s94;
    data["rightFilament"] = status.i40;
    data["leftFilament"] = status.i44;
    data["cumulativeFilament"] = static_cast<double>(QString().number(status.i48, 'f', 2).toFloat());
    data["cumulativePrintTime"] = status.i4c;
    data["cumulativePrintTimeSecond"] = status.i50;
    data["stream"] = status.s38;
    data["hlsStream"] = status.s3c;
    data["rightTemperature"] = status.i54;
    data["leftTemperature"] = status.i58;
    data["rightTargetTemperature"] = status.i5c;
    data["leftTargetTemperature"] = status.i60;
    data["platformCurTemperature"] = status.i64;
    data["platformTargetTemperature"] = status.i68;
    data["remainMemory"] = static_cast<double>(QString().number(status.i8c, 'f', 2).toFloat());
    data["nozzleModel"] = status.s90;
    data["delayClose"] = status.sa4;
    data["delayTime"] = status.iac;
    data["internal"] = status.s98;
    data["external"] = status.s9c;
    data["location"] = status.sa0;
    data["tvoc"] = status.i74;
    data["polarRegisterCode"] = status.s80;
    data["flashRegisterCode"] = status.s84;
    data["actualDuration"] = printing.u11;
    data["duration"] = printing.u1;
    data["estimateLengthLeft"] = static_cast<double>(printing.u13);
    data["estimateLengthRight"] = static_cast<double>(printing.u12);
    data["estimateTime"] = printing.u10;
    data["fileName"] = printing.s3;
    data["filePath"] = printing.s1;
    data["jobID"] = printing.s0;
    data["progress"] = static_cast<double>(printing.u0);
    data["thumbnailPath"] = printing.thumUrl;
    data["printLayer"] = printing.u2;
    data["targetLayer"] = printing.u3;
    data["currentSpeed"] = printing.u4;
    data["entiretySpeed"] = printing.u5;
    data["fillingAmount"] = printing.u6;
    data["chamberFan"] = printing.u8;
    data["coolingFan"] = printing.u9;
    data["zAxisCompensation"] = static_cast<double>(printing.u7);
    data["rightFilamentType"] = printing.s4;
    data["leftFilamentType"] = printing.s5;
    data["modelWeight"] = static_cast<double>(printing.u14);
    data["chamberTemp"] = status.i6c;
    data["chamberTargetTemp"] = status.i70;

    if (MainWindow::instMainWindow) {
        data["camera"] = MainWindow::instMainWindow->m_cameraExist ? 1 : 2;
    } else {
        data["camera"] = 0;
    }
    if (m_serial) {
        data["indepMatlInfo"] = getIndepMatlInfo();
    } else {
        data["indepMatlInfo"] = Json::Value(Json::nullValue);
    }
    data["excludeObjectEnable"] = status.b104;
    data["excludeGcodeEnable"] = status.b105;
    data["excludeObjects"] = getExcludeObjects();
    if (Print::instPrint && MainWindow::instMainWindow) {
        const GcodeFileInfo info = PrintList::getInstance()->getFileInfo(
            MainWindow::instMainWindow->getPrintFileName());
        data["FileDetail"] = getGcodeDetail(info);
    } else {
        data["FileDetail"] = Json::Value(Json::nullValue);
    }

    Json::Value payload;
    payload["data"] = data;
    payload["action_type"] = "device_status";
    root["eventType"] = "device_action";
    root["payload"] = payload;
    Json::FastWriter writer;
    std::string serialized = writer.write(root);
    output.swap(serialized);
    return 0;
}


bool AppClient::checkNeedUploadStatus(std::string status)
{
    if (m_strUploadStatus.empty()) {
        m_strUploadStatus = status;
        return true;
    }
    if (m_strUploadStatus == status) {
        return false;
    }

    Json::Reader oldReader;
    Json::Value oldStatus;
    if (!oldReader.parse(m_strUploadStatus, oldStatus)) {
        m_strUploadStatus = status;
        return false;
    }

    Json::Reader newReader;
    Json::Value newStatus;
    if (!newReader.parse(status, newStatus)) {
        return false;
    }

    m_strUploadStatus = status;
    if (!oldStatus.isMember("payload") || !newStatus.isMember("payload")) {
        return false;
    }

    const bool sameName = [](const std::string &oldName, const std::string &newName) {
        return oldName.size() == newName.size()
            && std::memcmp(oldName.data(), newName.data(), oldName.size()) == 0;
    }(oldStatus["payload"]["data"]["printerName"].asString(),
      newStatus["payload"]["data"]["printerName"].asString());
    if (!sameName) {
        return true;
    }
    if (oldStatus["payload"]["data"]["deviceID"].asString() != newStatus["payload"]["data"]["deviceID"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["status"].asString() != newStatus["payload"]["data"]["status"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["nozzleModel"].asString() != newStatus["payload"]["data"]["nozzleModel"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["jobID"].asString() != newStatus["payload"]["data"]["jobID"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["location"].asString() != newStatus["payload"]["data"]["location"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["errorCode"].asString() != newStatus["payload"]["data"]["errorCode"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["language"].asString() != newStatus["payload"]["data"]["language"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["modelWeight"].asFloat() != newStatus["payload"]["data"]["modelWeight"].asFloat()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["rightFilamentType"].asString() != newStatus["payload"]["data"]["rightFilamentType"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["LeftFilamentType"].asString() != newStatus["payload"]["data"]["LeftFilamentType"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["delayClose"].asString() != newStatus["payload"]["data"]["delayClose"].asString()) {
        return true;
    }
    const int oldTime = oldStatus["payload"]["data"]["delayTime"].asInt();
    return oldTime != newStatus["payload"]["data"]["delayTime"].asInt();
}
