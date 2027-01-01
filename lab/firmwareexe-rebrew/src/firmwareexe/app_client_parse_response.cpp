#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <deque>
#include <string>

// Forward declarations matching stock ABI.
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
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isArray() const;
    unsigned int size() const;
    int asInt() const;
    int64_t asInt64() const;
    float asFloat() const;
    bool asBool() const;
    std::string asString() const;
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

namespace ffsdk {
class Mutex {
public:
    uint8_t data[0x18];
};
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};
} // namespace ffsdk

class Config {
public:
    int64_t getCmdLastMsgId();
};
class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
};

class MqttManager {
public:
    void sendTeamDataMsg(const std::string &msg);
};

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient : public QObject {
public:
    uint8_t pad08[0x250 - sizeof(QObject)];
    ffsdk::Mutex m_cmdMutex;           // +0x250
    uint8_t pad268[0x298 - 0x268];
    MqttManager *m_mqttMgr;            // +0x298
    uint8_t pad29c[0x2fc - 0x29c];
    GlobalDomainManager *m_domainMgr;  // +0x2fc
    uint8_t pad300[0x3cc - 0x300];
    std::string m_sliceTaskId;         // +0x3cc
    std::string m_sliceStatus;         // +0x3d0
    uint8_t pad3d4[0x3d8 - 0x3d4];
    int64_t m_sliceTimestamp;          // +0x3d8
    uint8_t pad3e0[0x420 - 0x3e0];
    std::string m_deviceSN;            // +0x420

    void ackCmdResult(const std::string &msgId, const std::string &cmdId,
                      const std::string &status, const std::string &errCode,
                      const std::string &errMsg);
    void setSliceTaskId(std::string taskId);
    void appStartPostStatus();
    void createUploadLogPthread();
    void emitNewjob(std::string id, std::string filepath, std::string filename,
                    std::string thumbPath, std::string md5, bool printNow, bool leveling);
    void emitReName(std::string name);
    void emitPowerOff(std::string mode, int afterTime);
    void emitCalibration(std::string leveling, std::string vibration);
    void emitPrintAction(std::string jobId, std::string action);
    void emitLightControl(std::string status);
    void emitStateControl(std::string status);
    void emitUpdateDetail();
    void emitCameraControl(std::string status);
    void emitCloudSliceEnd();
    void emitChangeUserInfo(std::string name, std::string avatar);
    void emitCloudSliceStart(std::string sliceTaskId);
    void emitPrintSetControl(float zOffset, int speed, int chamberFan, int coolingFan);
    void emitCircleFanControl(std::string internal, std::string external);
    void emitRemoveFromServer();
    void sig_excludeObjectsCmd(std::string objects);
    void emitCloudSliceTaskSame(std::string sliceTaskId);
    void emitTemperatureControl(int platform, int rightNozzle, int leftNozzle, int chamber);
    void emitCloudSliceCompleted();
    void emitCloudSliceQueueStart(std::string sliceTaskId, int queueNumber);
    void emitCloudSliceCancelSlice(std::string sliceTaskId);
    void emitCloudSliceQueueUpdate(int queueNumber);
    void emitCloudSliceProgressUpdate(int progress);
    void emitCloudSliceStartDeviceRet(std::string taskId, std::string ret);

    void parseResponse(std::string msg, std::string src);
};

static const char *__attribute__((used)) s_rodata_anchor_pr() { return __func__; }

// Draft for 0x001c474c (_ZN9AppClient13parseResponseESsSs)
void AppClient::parseResponse(std::string msg, std::string src)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << QString::fromStdString(msg)
             << QString::fromStdString(src);

    ffsdk::MutexLocker lock(&m_cmdMutex);
    Json::Reader reader;
    Json::Value root;

    if (msg.find("page not found") != std::string::npos) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << " page not found";
        return;
    }

    if (!reader.parse(msg, root, false)) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << " jsonReader error";
        size_t pos = msg.find("\"msgId\"");
        if (pos != std::string::npos) {
            std::string msgId;
            ackCmdResult(msgId, "", "RECEIVED", "PARSE_ERROR", "json parse failed");
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << "parse failed, ack FAILED msgId=" << QString::fromStdString(msgId)
                     << " from=" << QString::fromStdString(src);
        }
        return;
    }

    std::string msgId;
    std::string cmdId;
    int64_t curId = 0;
    if (root.isMember("msgId")) {
        msgId = root["msgId"].asString();
        curId = root["msgId"].asInt64();
    }
    if (root.isMember("cmdId")) {
        cmdId = root["cmdId"].asString();
    }
    if (curId != 0) {
        int64_t lastId = getConfigFile()->configFile()->getCmdLastMsgId();
        if (curId <= lastId) {
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << "out of order: msgId=" << QString::fromStdString(msgId)
                     << " curId=" << curId << " lastId=" << lastId
                     << ", ack FAILED and discard";
            ackCmdResult(msgId, cmdId, "FAILED", "OUT_OF_ORDER",
                         "msgId less than or equal to lastMsgId");
            return;
        }
    }

    bool ackRequired = root.isMember("ackRequired") && root["ackRequired"].asBool();
    if (ackRequired && !msgId.empty()) {
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "cmd valid, ack RECEIVED msgId=" << QString::fromStdString(msgId);
        ackCmdResult(msgId, cmdId, "RECEIVED", "", "");
    }

    std::string cmd = root.isMember("cmd") ? root["cmd"].asString() : "";
    std::string eventType = root.isMember("eventType") ? root["eventType"].asString() : "";
    qDebug() << "../source/app/appClient.cpp" << __func__
             << " cmd: " << QString::fromStdString(cmd)
             << " eventType: " << QString::fromStdString(eventType);

    if (cmd.empty() && eventType.empty()) {
        if (!msgId.empty()) {
            ackCmdResult(msgId, cmdId, "FAILED", "UNKNOWN_CMD", "no cmd or eventType");
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << " no cmd or eventType field, ack FAILED msgId="
                     << QString::fromStdString(msgId);
        }
        return;
    }

    if (cmd == "newJob_cmd") {
        Json::Value jobRouter = root["jobRouter"];
        Json::Value jobInfo = jobRouter["jobInfo"];
        Json::Value args = root["args"];
        if (jobInfo.isArray()) {
            for (unsigned int i = 0; i < jobInfo.size(); ++i) {
                Json::Value item = jobInfo[static_cast<int>(i)];
                emitNewjob(item["jobId"].asString(), item["filepath"].asString(),
                           item["filename"].asString(), item["thumbPath"].asString(),
                           item["fileMd5"].asString(), args["printNow"].asBool(),
                           args["leveling"].asBool());
            }
            ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
        } else {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "jobInfo not array";
            ackCmdResult(msgId, cmdId, "FAILED", "INVALID_MSG", "no jobInfo");
        }
    } else if (eventType == "slice_status_update") {
        Json::Value payload = root["payload"];
        std::string sliceTaskId = payload["sliceTaskId"].asString();
        std::string status = payload["status"].asString();
        Json::Value queueInfo = payload["queueInfo"];
        int waitingCount = queueInfo.isMember("waitingCount") ? queueInfo["waitingCount"].asInt() : 0;
        int progress = payload["sliceProgress"].isMember("percentage")
                           ? payload["sliceProgress"]["percentage"].asInt() : 0;
        int64_t timestamp = payload["timestamp"].asInt64();
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "sliceTaskId:" << QString::fromStdString(sliceTaskId)
                 << "status:" << QString::fromStdString(status)
                 << "waitingCount:" << waitingCount
                 << "progress:" << progress
                 << "timestamp:" << timestamp;

        if (m_sliceStatus == "COMPLETED" || m_sliceStatus == "CANCELED") {
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << "Ignore status after terminal state"
                     << "m_sliceStatus:" << QString::fromStdString(m_sliceStatus);
            return;
        }
        if (timestamp < m_sliceTimestamp) {
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << "Ignore outdated message, current timestamp:" << m_sliceTimestamp
                     << ", new timestamp:" << timestamp;
            return;
        }
        m_sliceTimestamp = timestamp;
        m_sliceStatus = status;
        if (status == "QUEUE") {
            emitCloudSliceQueueUpdate(waitingCount);
        } else if (status == "SLICING") {
            emitCloudSliceProgressUpdate(progress);
        } else if (status == "COMPLETED") {
            emitCloudSliceCompleted();
            m_sliceTaskId = "";
        } else if (status == "CANCELED") {
            emitCloudSliceCancelSlice(sliceTaskId);
            m_sliceTaskId = "";
        } else {
            emitCloudSliceEnd();
        }
    } else if (cmd == "slice_start_cmd") {
        Json::Value args = root["args"];
        std::string sliceTaskId = args["sliceTaskId"].asString();
        if (MainWindow::instMainWindow && MainWindow::instMainWindow->getMainMachineStatus() != 0) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "device busy";
            emitCloudSliceStartDeviceRet(sliceTaskId, "failed");
            ackCmdResult(msgId, cmdId, "FAILED", "DEVICE_BUSY", "device not ready");
            return;
        }
        if (!args.isMember("deviceSN")) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << " no deviceSN";
            ackCmdResult(msgId, cmdId, "FAILED", "INVALID_MSG", "no deviceSN");
            return;
        }
        if (!args["deviceSN"].isArray()) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << " deviceSN is not array";
            ackCmdResult(msgId, cmdId, "FAILED", "INVALID_MSG", "no deviceSN");
            return;
        }
        bool matched = false;
        Json::Value sns = args["deviceSN"];
        for (unsigned int i = 0; i < sns.size(); ++i) {
            if (sns[static_cast<int>(i)].asString() == m_deviceSN) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << " not print this deviceSN";
            return;
        }
        if (sliceTaskId == m_sliceTaskId) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "Ignore same slice task";
            emitCloudSliceTaskSame(sliceTaskId);
            ackCmdResult(msgId, cmdId, "FAILED", "INVALID_MSG", "same slice task");
            return;
        }
        setSliceTaskId(sliceTaskId);
        if (args.isMember("waitingCount")) {
            emitCloudSliceQueueStart(sliceTaskId, args["waitingCount"].asInt());
        } else {
            emitCloudSliceStart(sliceTaskId);
        }
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "slice_cancel_cmd") {
        std::string sliceTaskId = root["args"]["sliceTaskId"].asString();
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "cancel sliceTaskId:" << QString::fromStdString(sliceTaskId);
        setSliceTaskId("");
        m_sliceStatus = "CANCELED";
        emitCloudSliceCancelSlice(sliceTaskId);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "lightControl_cmd") {
        std::string status = root["args"]["status"].asString();
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << " status: " << QString::fromStdString(status);
        emitLightControl(status);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "circulateCtl_cmd") {
        Json::Value args = root["args"];
        emitCircleFanControl(args["internal"].asString(), args["external"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "temperatureCtl_cmd") {
        Json::Value args = root["args"];
        emitTemperatureControl(args["platform"].asInt(), args["rightNozzle"].asInt(),
                               args["leftNozzle"].asInt(), args["chamber"].asInt());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "printerCtl_cmd") {
        Json::Value args = root["args"];
        emitPrintSetControl(args["zAxisCompensation"].asFloat(), args["speed"].asInt(),
                            args["chamberFan"].asInt(), args["coolingFan"].asInt());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "jobCtl_cmd") {
        Json::Value args = root["args"];
        emitPrintAction(args["jobID"].asString(), args["action"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "delayClose_cmd") {
        Json::Value args = root["args"];
        emitPowerOff(args["automaticShutdown"].asString(), args["shutdownAfterTime"].asInt());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "reName_cmd") {
        emitReName(root["args"]["name"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "calibration_cmd") {
        Json::Value args = root["args"];
        emitCalibration(args["levelingDetection"].asString(),
                        args["vibrationCompensation"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "streamCtrl_cmd") {
        emitCameraControl(root["args"]["status"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "userProfile_cmd") {
        Json::Value args = root["args"];
        emitChangeUserInfo(args["name"].asString(), args["avatar"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "deviceUnregister_cmd") {
        emitRemoveFromServer();
    } else if (cmd == "stateCtrl_cmd") {
        emitStateControl(root["args"]["status"].asString());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "deviceUpdateDetail_cmd") {
        emitUpdateDetail();
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "newLocalJob_cmd") {
        Json::Value args = root["args"];
        emitNewjob(args["jobId"].asString(), "", args["fileName"].asString(),
                   "", "", args["printNow"].asBool(), args["leveling"].asBool());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "upload_log_cmd") {
        createUploadLogPthread();
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "excludeObjects_cmd") {
        Json::FastWriter writer;
        Json::Value arr(Json::arrayValue);
        if (root["args"]["objects"].isObject()) {
            arr.append(std::move(root["args"]["objects"]));
        }
        sig_excludeObjectsCmd(writer.write(arr));
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "pull_global_domain_cmd") {
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "pull_global_domain_cmd, msgId=" << QString::fromStdString(msgId);
        if (!m_domainMgr) {
            ackCmdResult(msgId, cmdId, "FAILED", "INTERNAL_ERROR", "domain manager unavailable");
            return;
        }
        m_domainMgr->requestRefreshNow();
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "cmd_ack") {
        if (m_mqttMgr) {
            Json::FastWriter writer;
            m_mqttMgr->sendTeamDataMsg(writer.write(root));
        }
    } else {
        appStartPostStatus();
    }
}
