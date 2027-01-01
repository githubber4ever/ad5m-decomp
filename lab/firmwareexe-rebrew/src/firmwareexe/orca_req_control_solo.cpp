#include <cstdint>
#include <deque>
#include <string>

#include "httplib_v0142.h"

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_orc() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isObject() const;
    int asInt() const;
    float asFloat() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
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
    std::deque<Value *> nodes_;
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

class OrcaServer : public QObject {
public:
    bool check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool flag);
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
    void request_control(const httplib::Request &req, httplib::Response &res);
};

// Draft for 0x001ea828 (_ZN10OrcaServer15request_controlERKN7httplib7RequestERNS0_8ResponseE)
void OrcaServer::request_control(const httplib::Request &req, httplib::Response &res) {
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
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " parse error ";
        return;
    }
    if (root.isMember("payload") && root["payload"].isObject()) {
        Json::Value payload = root["payload"];
        std::string cmd = payload["cmd"].asString();
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " cmd: " << QString::fromStdString(cmd);
        if (cmd.compare("lightControl_cmd") == 0) {
            std::string status = payload["args"]["status"].asString();
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << " status: " << QString::fromStdString(status);
            emitLightControl(status);
        } else if (cmd.compare("circulateCtl_cmd") == 0) {
            std::string internal = payload["args"]["internal"].asString();
            std::string external = payload["args"]["external"].asString();
            emitCircleFanControl(internal, external);
        } else if (cmd.compare("temperatureCtl_cmd") == 0) {
            int platform = 0;
            int rightNozzle = 0;
            int leftNozzle = 0;
            int chamber = 0;
            if (payload["args"].isMember("platform")) {
                if (payload["args"].isObject()) {
                    platform = payload["args"]["platform"].asInt();
                    if (platform == -100) platform = 0;
                }
            }
            if (payload["args"].isMember("rightNozzle")) {
                if (payload["args"].isObject()) {
                    rightNozzle = payload["args"]["rightNozzle"].asInt();
                    if (rightNozzle == -100) rightNozzle = 0;
                }
            }
            if (payload["args"].isMember("leftNozzle")) {
                if (payload["args"].isObject()) {
                    leftNozzle = payload["args"]["leftNozzle"].asInt();
                    if (leftNozzle == -100) leftNozzle = 0;
                }
            }
            if (payload["args"].isMember("chamber")) {
                if (payload["args"].isObject()) {
                    chamber = payload["args"]["chamber"].asInt();
                    if (chamber == -100) chamber = 0;
                }
            }
            emitTemperatureControl(platform, rightNozzle, leftNozzle, chamber);
        } else if (cmd.compare("printerCtl_cmd") == 0) {
            float zAxis = 0.0f;
            int speed = 0;
            int chamberFan = 0;
            int coolingFan = 0;
            if (payload["args"].isMember("zAxisCompensation")) {
                if (payload["args"].isObject()) {
                    zAxis = payload["args"]["zAxisCompensation"].asFloat();
                    if (zAxis > -190.0f && zAxis < -90.0f) zAxis = 0.0f;
                }
            }
            if (payload["args"].isMember("speed")) {
                if (payload["args"].isObject()) {
                    speed = payload["args"]["speed"].asInt();
                    if (speed == -100) speed = 0;
                }
            }
            if (payload["args"].isMember("chamberFan")) {
                if (payload["args"].isObject()) {
                    chamberFan = payload["args"]["chamberFan"].asInt();
                    if (chamberFan == -100) chamberFan = 0;
                }
            }
            if (payload["args"].isMember("coolingFan")) {
                if (payload["args"].isObject()) {
                    coolingFan = payload["args"]["coolingFan"].asInt();
                    if (coolingFan == -100) coolingFan = 0;
                }
            }
            emitPrintSetControl(zAxis, speed, chamberFan, coolingFan);
        } else if (cmd.compare("jobCtl_cmd") == 0) {
            std::string jobId = payload["args"]["jobID"].asString();
            std::string action = payload["args"]["action"].asString();
            emitPrintAction(jobId, action);
        } else if (cmd.compare("delayClose_cmd") == 0) {
            std::string autoShut = payload["args"]["automaticShutdown"].asString();
            int shutTime = payload["args"]["shutdownAfterTime"].asInt();
            emitPowerOff(autoShut, shutTime);
        } else if (cmd.compare("reName_cmd") == 0) {
            std::string name = payload["args"]["name"].asString();
            emitReName(name);
        } else if (cmd.compare("calibration_cmd") == 0) {
            std::string leveling = payload["args"]["levelingDetection"].asString();
            std::string vibration = payload["args"]["vibrationCompensation"].asString();
            emitCalibration(leveling, vibration);
        } else if (cmd.compare("streamCtrl_cmd") == 0) {
            std::string action = payload["args"]["action"].asString();
            emitCameraControl(action);
        } else if (cmd.compare("userProfile_cmd") == 0) {
            std::string name = payload["args"]["name"].asString();
            std::string avatar = payload["args"]["avatar"].asString();
            emitChangeUserInfo(name, avatar);
        } else if (cmd.compare("stateCtrl_cmd") == 0) {
            std::string status = payload["args"]["status"].asString();
            emitStateControl(status);
        }
    }
    Json::Value out;
    out["code"] = 0;
    out["message"] = "Success";
    Json::FastWriter writer;
    std::string str = writer.write(out);
    res.set_content(str, "appliation/json");
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "data:" << QString::fromStdString(str);
}
