// Complete stock-VA-ordered real TU for MqttManager.cpp (0x0003d1c8..0x00042e40)
// Real-TU draft for open MqttManager functions (0x0003d688, 0x0003e488, 0x0003ee7c, 0x00040234, 0x000412e0, 0x00041fe0)
#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <pthread.h>
#include <stddef.h>
#include <stdexcept>
#include <stdint.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QPair>
#include <QtCore/QString>

static const std::string PAHO_VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string PAHO_COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
static const QString ICON_PATH = ":/res/icon/";

#include <mqtt/async_client.h>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_mqtt_w73_rodata_anchor() { return __func__; }


namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    alignas(8) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator[](const char *key);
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

class AppNetworkManager {
public:
    uint8_t pad[0x20];
    explicit AppNetworkManager(long timeout = 10);
    ~AppNetworkManager();
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
};

class Config {
public:
    std::string getPrinterLanguage();
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

struct MqttMgrRegInfo {
    std::string server;        // +0x00
    std::string sn;            // +0x04
    std::string mqttPassword;  // +0x08
    std::string mqttName;      // +0x0c
    std::string gTopic;        // +0x10
    std::string pTopic;        // +0x14
    std::string deviceId;      // +0x18
    std::string s7;            // +0x1c
    std::string s8;            // +0x20
    std::string s9;            // +0x24
};

class MqttManager : public QObject {
public:
    mqtt::async_client *m_client;  // +0x08
    mqtt::callback *m_callback;    // +0x0c
    bool m_connected;              // +0x10
    bool m_stopConnect;            // +0x11
    bool m_b12;                    // +0x12
    uint8_t m_pad13;               // +0x13
    MqttMgrRegInfo m_regInfo;      // +0x14 (40B -> +0x3c)
    QMutex m_clientMutex;          // +0x3c
    QMutex m_regMutex;             // +0x40

    class MqttCallback : public mqtt::callback {
    public:
        explicit MqttCallback(MqttManager *mgr) : m_manager(mgr) {}
        virtual ~MqttCallback() {}
        virtual void connection_lost(const std::string &cause);
        virtual void message_arrived(std::shared_ptr<const mqtt::message> msg);
        virtual void delivery_complete(mqtt::delivery_token_ptr tok);
        MqttManager *m_manager; // +0x04
    };

    explicit MqttManager(QObject *parent = 0);
    virtual ~MqttManager();

    MqttMgrRegInfo getRegInfo();
    bool getMqttCntStatus();
    mqtt::connect_options buildConnectOptions();
    void setRegInfo(const MqttMgrRegInfo &info);
    void startConnectMqttAsync();
    bool sendTeamDataMsg(const std::string &msg);
    int mqttInit(const std::string &server, const std::string &clientId);
    bool subscribeTopics();
    void onReconnectedSuccess();
    void onConnected(const std::string &cause);
    void mqttLogin();
    void mqttLogout();
    void doConnectMqttInThread();
    static void *connectMqttThreadFunc(void *arg);
    void handleRecvMsg(const std::string &topic, const std::string &payload);
    int getMqttConnectInfo();
    void stopConnectMqtt();

    void sigMqttConnected();
    void sigMqttDisconnected();
    void sigMqttLoginFailed();
    void sigLogouted();
    void sigUpdateMsg();
    void sigPrivateNoticeMsg(std::string id, std::string notifyChannel, std::string content);
    void sigSystemNoticeMsg(std::string title, std::string content);
    void sigNimRecvMsg(const std::string &msg);
    void sigMqttConnectLost();
};

// ===========================================================================
// CONTEXT-ONLY already-matched methods (no ADDRESS/UNPROMOTED tags!)
// ===========================================================================


// CTX-VA: 0x0003d1c8
void MqttManager::MqttCallback::delivery_complete(mqtt::delivery_token_ptr tok) {
    (void)tok;
}

// CTX-VA: 0x0003d478
MqttMgrRegInfo MqttManager::getRegInfo() {
    QMutexLocker locker(&m_regMutex);
    return m_regInfo;
}

// CTX-VA: 0x0003d660
bool MqttManager::getMqttCntStatus() {
    return m_client && m_client->is_connected();
}

// CTX-VA: 0x0003d688
mqtt::connect_options MqttManager::buildConnectOptions() {
    mqtt::connect_options connOpts(0);
    connOpts.set_mqtt_version(5);
    connOpts.set_keep_alive_interval(15);
    connOpts.set_automatic_reconnect(1, 30);
    connOpts.set_connect_timeout(10);
    connOpts.set_clean_start(false);

    MqttMgrRegInfo info = getRegInfo();
    if (!info.mqttName.empty()) {
        mqtt::string_ref userName(info.mqttName);
        connOpts.set_user_name(userName);
    }
    if (!info.mqttPassword.empty()) {
        mqtt::binary_ref password(info.mqttPassword);
        connOpts.set_password(password);
    }

    mqtt::properties props;
    props.add(mqtt::property(mqtt::property::SESSION_EXPIRY_INTERVAL, 3600));
    connOpts.set_properties(props);
    return mqtt::connect_options(connOpts);
}


// CTX-VA: 0x0003dcc4
MqttManager::MqttManager(QObject *parent)
    : QObject(parent), m_client(0), m_callback(0), m_connected(false), m_stopConnect(false), m_b12(false) {
    qCritical() << __FUNCTION__ << "Initialize MQTT manager";
    m_regInfo = MqttMgrRegInfo();
}

// CTX-VA: 0x0003ded4
MqttManager::~MqttManager() {
    qDebug() << __FUNCTION__ << "Destroy MQTT manager";
    if (m_client) {
        if (m_client->is_connected()) {
            try {
                m_client->disconnect();
                qCritical() << "MQTT connection disconnected";
            } catch (const std::exception &e) {
                qCritical() << "Disconnect exception:" << e.what();
            } catch (...) {
                qCritical() << "Unknown exception during disconnect";
            }
        }
        delete m_client;
        m_client = nullptr;
    }
    delete m_callback;
    m_callback = nullptr;
}

// CTX-VA: 0x0003e488
void MqttManager::setRegInfo(const MqttMgrRegInfo &info) {
    {
        QMutexLocker locker(&m_clientMutex);
        m_connected = false;
    }
    QMutexLocker locker(&m_regMutex);
    m_regInfo = info;
    qCritical() << "Update MQTT connection config:"
                << "\n  Server: " << QString::fromStdString(m_regInfo.server)
                << "\n  SN: " << QString::fromStdString(m_regInfo.sn)
                << "\n  MqttPassword: " << QString::fromStdString(m_regInfo.mqttPassword)
                << "\n  MqttName: " << QString::fromStdString(m_regInfo.mqttName)
                << "\n  gTopic: " << QString::fromStdString(m_regInfo.gTopic)
                << "\n  pTopic: " << QString::fromStdString(m_regInfo.pTopic)
                << "\n  DeviceID: " << QString::fromStdString(m_regInfo.deviceId);
}

// CTX-VA: 0x0003e980
void MqttManager::startConnectMqttAsync() {
    {
        QMutexLocker locker(&m_clientMutex);
        m_stopConnect = false;
    }
    if (m_client && m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT already connected, skip";
        return;
    }
    {
        QMutexLocker locker(&m_clientMutex);
        if (m_connected) {
            qCritical() << __FUNCTION__ << "MQTT already initialized, skip";
            return;
        }
        if (m_b12) {
            qCritical() << __FUNCTION__ << "MQTT connect thread already running, skip";
            return;
        }
        m_b12 = true;
    }
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&tid, &attr, connectMqttThreadFunc, this);
    if (ret != 0) {
        qCritical() << __FUNCTION__ << "create MQTT connect thread error";
        QMutexLocker locker(&m_clientMutex);
        m_b12 = false;
        pthread_attr_destroy(&attr);
        emit sigMqttLoginFailed();
    } else {
        pthread_detach(tid);
        pthread_attr_destroy(&attr);
    }
}

// 2388B stock body = 2388B code with 8B-aligned ldrd literal pool at 4 mod 8 (stock 0x3ee7c).
// Preceding startConnectMqttAsync ends 0 mod 8 here; this TU-local pad anchor
// (cf. ff_batch7_net.cpp, print_ui.cpp) aligns entry to 4 mod 8.
__attribute__((used, noinline)) static void mqtt_team_data_pad4() {}

// ADDRESS: FIRMWAREEXE 0x0003ee7c
// SYMBOL: _ZN11MqttManager15sendTeamDataMsgERKSs
bool MqttManager::sendTeamDataMsg(const std::string &msg) {
    if (msg.empty()) {
        qCritical() << __FUNCTION__ << "Empty message, ignore";
        return false;
    }
    QMutexLocker locker(&m_clientMutex);
    if (!m_client || !m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT not connected, message discarded";
        return false;
    }
    MqttMgrRegInfo info = getRegInfo();
    if (info.gTopic.empty()) {
        qCritical() << __FUNCTION__ << "Publish topic is empty, send failed";
        return false;
    }
    try {
        qCritical() << __FUNCTION__ << "Send topic:" << QString::fromStdString(info.gTopic)
                    << "content:" << QString::fromStdString(msg);
        auto pubmsg = mqtt::make_message(info.gTopic, msg, 1, false);
        if (m_client) {
            auto tok = m_client->publish(pubmsg);
            if (tok && !tok->wait_for(std::chrono::seconds(2))) {
                qCritical() << __FUNCTION__ << "MQTT publish timeout";
                return false;
            }
        }
        return true;
    } catch (const mqtt::exception &e) {
        qCritical() << __FUNCTION__ << "MQTT send exception:" << e.what()
                    << "Error code:"
                    << static_cast<int>(e.get_reason_code());
        return false;
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Send exception:" << e.what();
        return false;
    } catch (...) {
        qCritical() << __FUNCTION__ << "Unknown exception";
        return false;
    }
    return true;
}


// CTX-VA: 0x0003f7d0
int MqttManager::mqttInit(const std::string &server, const std::string &clientId) {
    if (server.empty() || clientId.empty()) {
        return -1;
    }

    if (m_client) {
        delete m_client;
        m_client = nullptr;
    }
    if (m_callback) {
        delete m_callback;
        m_callback = nullptr;
    }

    try {
        qCritical() << __FUNCTION__ << "Initialize MQTT client"
                    << "\n  Server: " << QString::fromStdString(server)
                    << "\n  ClientID: " << QString::fromStdString(clientId);

        mqtt::create_options opts;
        opts.set_max_buffered_messages(1000);

        m_client = new mqtt::async_client(server, clientId, opts, nullptr);
        m_callback = new MqttCallback(this);
        m_client->set_callback(*m_callback);
        m_client->set_connected_handler([this](const std::string &cause) {
            qCritical() << "MQTT Reconnected: " << QString::fromStdString(cause);
            QMetaObject::invokeMethod(this, "onReconnectedSuccess", Qt::QueuedConnection);
        });
        return 1;
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Client creation exception:" << e.what();
        delete m_client;
        m_client = nullptr;
        delete m_callback;
        m_callback = nullptr;
        return -1;
    } catch (...) {
        qCritical() << __FUNCTION__ << "Unknown exception during client creation";
        delete m_client;
        m_client = nullptr;
        delete m_callback;
        m_callback = nullptr;
        return -1;
    }
}

// CTX-VA: 0x0003fdb0
bool MqttManager::subscribeTopics() {
    if (!m_client || !m_client->is_connected()) {
        return false;
    }
    qCritical() << __FUNCTION__ << "subscribeTopics";
    QList<QPair<std::string, int>> topics;
    if (!m_regInfo.gTopic.empty()) {
        topics.append(qMakePair(m_regInfo.gTopic, 1));
    }
    if (!m_regInfo.pTopic.empty()) {
        topics.append(qMakePair(m_regInfo.pTopic, 1));
    }
    if (!m_regInfo.s8.empty()) {
        topics.append(qMakePair(m_regInfo.s8, 1));
    }
    if (!m_regInfo.s7.empty()) {
        topics.append(qMakePair(m_regInfo.s7, 1));
    }
    try {
        for (int i = 0; i < topics.size(); ++i) {
            std::string topic = topics.at(i).first;
            m_client->subscribe(topic, topics.at(i).second);
        }
        qCritical() << __FUNCTION__ << "All topics subscription completed";
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Topic subscription exception:" << e.what();
        return false;
    }
    return true;
}

// CTX-VA: 0x00040220
void MqttManager::onReconnectedSuccess() {
    subscribeTopics();
    emit sigMqttConnected();
}

// CTX-VA: 0x00040234
void MqttManager::mqttLogin() {
    if (m_client && m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT already connected, no need to login again";
        return;
    }

    try {
        mqtt::connect_options connOpts = buildConnectOptions();
        auto tok = m_client->connect(connOpts);
        tok->wait_for(std::chrono::seconds(10));
        if (!m_client || !m_client->is_connected()) {
            qCritical() << __FUNCTION__ << "MQTT connection timeout/failed";
            emit sigMqttDisconnected();
            return;
        }
        qCritical() << __FUNCTION__ << "MQTT connection ok";
    } catch (const mqtt::exception &e) {
        qCritical() << __FUNCTION__ << "MQTT connect error:" << e.what()
                    << " code:"
                    << static_cast<int>(e.get_reason_code());
        emit sigMqttDisconnected();
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Connect exception:" << e.what();
        emit sigMqttDisconnected();
    } catch (...) {
        qCritical() << __FUNCTION__ << "Unknown connect error";
        emit sigMqttDisconnected();
    }
}


// CTX-VA: 0x000406ec
void MqttManager::mqttLogout() {
    QMutexLocker locker(&m_clientMutex);
    if (!m_client || !m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT not connected, no need to logout";
        return;
    }

    try {
        qCritical() << __FUNCTION__ << "Execute MQTT logout";
        auto tok = m_client->disconnect();
        if (tok) {
            tok->wait_for(std::chrono::seconds(5));
        }
        emit sigLogouted();
    } catch (const mqtt::exception &e) {
        qCritical() << __FUNCTION__ << "Logout exception:" << e.what();
    }
}

// CTX-VA: 0x00040c88
void MqttManager::doConnectMqttInThread() {
    qCritical() << __FUNCTION__ << "MQTT connect thread start";
    MqttMgrRegInfo info = getRegInfo();
    std::string serverUri = "tcp://" + info.server;
    std::string clientId = "device_" + info.sn;

    bool isInit;
    {
        QMutexLocker locker(&m_clientMutex);
        isInit = m_connected;
    }
    if (isInit) {
        qCritical() << __FUNCTION__ << "MQTT already initialized, skip";
        QMutexLocker locker(&m_clientMutex);
        m_b12 = false;
        return;
    }

    int ret = mqttInit(serverUri, clientId);
    if (ret < 0) {
        qCritical() << __FUNCTION__ << "MQTT client initialization failed";
        {
            QMutexLocker locker(&m_clientMutex);
            m_b12 = false;
        }
        emit sigMqttLoginFailed();
        return;
    }

    {
        QMutexLocker locker(&m_clientMutex);
        m_connected = true;
    }

    mqttLogin();

    bool needLogout;
    {
        QMutexLocker locker(&m_clientMutex);
        needLogout = m_stopConnect;
    }
    if (needLogout) {
        qCritical() << __FUNCTION__ << "logout requested during connecting, logout now";
        mqttLogout();
    }

    {
        QMutexLocker locker(&m_clientMutex);
        m_b12 = false;
    }
}

// CTX-VA: 0x000412d4
void *MqttManager::connectMqttThreadFunc(void *arg) {
    ((MqttManager *)arg)->doConnectMqttInThread();
    return 0;
}

// CTX-VA: 0x000412e0
void MqttManager::handleRecvMsg(const std::string &topic, const std::string &payload) {
    qCritical() << __FUNCTION__
                << "\n===== Received MQTT message ====="
                << "\n  Topic: " << QString::fromStdString(topic)
                << "\n  Content: " << QString::fromStdString(payload);

    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(payload, root)) {
        qCritical() << __FUNCTION__ << "JSON parsing failed";
        return;
    }

    if (root.isMember("cmd") && root["cmd"].asString() == "deviceUpdateDetail_cmd" &&
        root.isMember("args") && root["args"].isObject()) {
        qCritical() << __FUNCTION__ << "Received device update command, emit update signal";
        emit sigUpdateMsg();
        return;
    }

    if (root.isMember("eventType") && root["eventType"].asString() == "private_notice_message" &&
        root.isMember("payload") && root["payload"].isObject()) {
        qCritical() << __FUNCTION__ << "Received private_notice_message";
        std::string id = root["payload"]["id"].asString();
        std::string notifyChannel = root["payload"]["notifyChannel"].asString();
        std::string content = root["payload"]["content"]["en"].asString();
        if (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn") {
            content = root["payload"]["content"]["zh"].asString();
        }
        emit sigPrivateNoticeMsg(id, notifyChannel, content);
        return;
    }

    if (root.isMember("eventType") && root["eventType"].asString() == "system_notice_message" &&
        root.isMember("payload") && root["payload"].isObject()) {
        qCritical() << __FUNCTION__ << "Received system_notice_message";
        std::string title = root["payload"]["title"]["en"].asString();
        std::string content = root["payload"]["content"]["en"].asString();
        if (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn") {
            title = root["payload"]["title"]["zh"].asString();
            content = root["payload"]["content"]["zh"].asString();
        }
        emit sigSystemNoticeMsg(title, content);
        return;
    }

    std::string senderId;
    if (root.isMember("deviceID") && root["deviceID"].isString()) {
        senderId = root["deviceID"].asString();
    } else if (root.isMember("deviceId") && root["deviceId"].isString()) {
        senderId = root["deviceId"].asString();
    } else if (root.isMember("payload") && root["payload"].isObject() &&
               root["payload"]["data"].isObject() &&
               root["payload"]["data"].isMember("deviceID")) {
        senderId = root["payload"]["data"]["deviceID"].asString();
    }

    std::string myDeviceId = getRegInfo().deviceId;
    if (!senderId.empty() && senderId == myDeviceId) {
        qCritical() << __FUNCTION__ << "Ignore self-sent message (DeviceID:"
                    << QString::fromStdString(myDeviceId) << ")";
        return;
    }

    emit sigNimRecvMsg(payload);
}

// CTX-VA: 0x00041fe0
int MqttManager::getMqttConnectInfo() {
    MqttMgrRegInfo regInfo = getRegInfo();
    Json::Value root;

    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("clientId: device_" + regInfo.sn);
    headers.push_back("clientType: device");
    headers.push_back("authToken: " + regInfo.s9);

    std::string rsp;
    std::string url = getConfigFile()->configFile()->getPlatformAppUrl()
                      + "/api/v2/external/truck/device/mqtt/config";
    qDebug() << __FUNCTION__ << "url: " << QString::fromStdString(url);
    qDebug() << __FUNCTION__ << "mqttRegInfo.SN: " << QString::fromStdString(regInfo.sn);
    qDebug() << __FUNCTION__ << "mqttRegInfo.AuthToken: " << QString::fromStdString(regInfo.s9);

    AppNetworkManager net(10);
    int ret = net.get(url, headers, rsp);
    qDebug() << __FUNCTION__ << "mqttInfo rsp: " << QString::fromStdString(rsp);

    if (ret != 0) {
        qDebug() << __FUNCTION__ << "app mqttInfo printer failed";
        return -1;
    }
    if (QString::fromStdString(rsp).contains("page not found") || rsp.empty()) {
        return -1;
    }

    Json::Reader reader;
    if (!reader.parse(rsp, root)) {
        return -1;
    }

    if (root.isMember("code") && root["code"].isInt()) {
        if (root["code"].asInt() != 0) {
            if (root.isMember("msg") && root["msg"].isString()) {
                std::string msg = root["msg"].asString();
            }
            return -1;
        }
    }

    Json::Value data;
    if (root.isMember("data") && root["data"].isObject()) {
        data = root["data"];
    }
    if (data.isMember("server") && data["server"].isString()) {
        regInfo.server = data["server"].asString();
    }
    if (data.isMember("mqttPassword") && data["mqttPassword"].isString()) {
        regInfo.mqttPassword = data["mqttPassword"].asString();
    }
    if (data.isMember("mqttName") && data["mqttName"].isString()) {
        regInfo.mqttName = data["mqttName"].asString();
    }
    if (data.isMember("gTopic") && data["gTopic"].isString()) {
        regInfo.gTopic = data["gTopic"].asString();
    }
    if (data.isMember("pTopic") && data["pTopic"].isString()) {
        regInfo.pTopic = data["pTopic"].asString();
    }
    if (!regInfo.server.empty() && !regInfo.sn.empty() &&
        !regInfo.mqttPassword.empty() && !regInfo.mqttName.empty()) {
        setRegInfo(regInfo);
    }
    return 0;
}

// CTX-VA: 0x00042a1c
void MqttManager::MqttCallback::connection_lost(const std::string &cause) {
    qCritical() << __FUNCTION__
                << "\n===== MQTT connection lost ====="
                << "\n  Cause: "
                << (cause.empty() ? QString("Unknown") : QString::fromStdString(cause));
    emit m_manager->sigMqttConnectLost();
}

// CTX-VA: 0x00042bf0
void MqttManager::MqttCallback::message_arrived(std::shared_ptr<const mqtt::message> msg) {
    if (!msg || !m_manager) {
        qCritical() << __FUNCTION__ << "Invalid message/manager instance";
        return;
    }
    m_manager->handleRecvMsg(msg->get_topic(), msg->to_string());
}

// CTX-VA: 0x00042e40
void MqttManager::stopConnectMqtt() {
    qCritical() << __FUNCTION__ << "Stop MQTT connection actively";
    m_stopConnect = true;
    mqttLogout();
}
