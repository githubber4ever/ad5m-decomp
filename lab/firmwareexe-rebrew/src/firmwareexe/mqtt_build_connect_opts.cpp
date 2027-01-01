// Draft for 0x0003d688 (_ZN11MqttManager19buildConnectOptionsEv)
#include <memory>
#include <stdint.h>
#include <string>

#include <QtCore/QMutex>
#include <QtCore/QObject>

static const char *__attribute__((used)) s_rodata_anchor_mbco() { return __func__; }

extern "C" {
struct MQTTProperties {
    int count;
    int max_count;
    int length;
    void *array;
};
void MQTTProperties_free(MQTTProperties *props);
int MQTTProperties_add(MQTTProperties *props, const void *prop);
}

namespace mqtt {
class properties {
    MQTTProperties props_;
public:
    properties();
    properties(const properties &other);
    ~properties() { ::MQTTProperties_free(&props_); }
    const MQTTProperties &c_struct() const { return props_; }
};

class property {
public:
    enum code {
        SESSION_EXPIRY_INTERVAL = 17
    };
    property(code c, int val);
    ~property();
    uint8_t pad[0x14];
};

inline void add_property(MQTTProperties *props, const property &prop) {
    ::MQTTProperties_add(props, &prop);
}

template <typename T>
class buffer_ref {
public:
    std::shared_ptr<const std::basic_string<T>> buf_;
    buffer_ref(const std::basic_string<T> &s)
        : buf_(std::make_shared<std::basic_string<T>>(s)) {}
    buffer_ref(const std::shared_ptr<const std::basic_string<T>> &p)
        : buf_(p) {}
    buffer_ref(const buffer_ref &other) : buf_(other.buf_) {}
    ~buffer_ref() {}
};

typedef buffer_ref<char> string_ref;
typedef buffer_ref<char> binary_ref;

class connect_options {
public:
    uint8_t pad00[0x08];
    int keepAliveInterval; // +0x08
    uint8_t pad0c[0x14];
    int connectTimeout;    // +0x20
    uint8_t pad24[0x198 - 0x24];

    connect_options(int mqttVersion = 0);
    connect_options(const connect_options &other);
    ~connect_options();

    void set_mqtt_version(int ver);
    void set_keep_alive_interval(int to) { keepAliveInterval = to; }
    void set_automatic_reconnect(int minRetryInterval, int maxRetryInterval);
    void set_connect_timeout(int to) { connectTimeout = to; }
    void set_clean_start(bool cleanStart);
    void set_user_name(string_ref userName);
    void set_password(binary_ref password);
    void set_properties(const properties &props);
};
} // namespace mqtt

struct MqttMgrRegInfo {
    std::string server;
    std::string sn;
    std::string mqttPassword;
    std::string mqttName;
    std::string gTopic;
    std::string pTopic;
    std::string deviceId;
    std::string s7;
    std::string s8;
    std::string s9;
};

class MqttManager : public QObject {
public:
    void *m_client;
    void *m_callback;
    bool m_connected;
    bool m_stopConnect;
    bool m_b12;
    uint8_t m_pad13;
    MqttMgrRegInfo m_regInfo;
    QMutex m_clientMutex;
    QMutex m_regMutex;

    MqttMgrRegInfo getRegInfo();
    mqtt::connect_options buildConnectOptions();
};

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
    mqtt::add_property(const_cast<MQTTProperties *>(&props.c_struct()),
                       mqtt::property(mqtt::property::SESSION_EXPIRY_INTERVAL, 3600));
    connOpts.set_properties(props);
    return mqtt::connect_options(connOpts);
}
