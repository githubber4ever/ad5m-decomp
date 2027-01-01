// Draft for 0x0003e488 (_ZN11MqttManager10setRegInfoERK14MqttMgrRegInfo)
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_msri() { return __func__; }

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
    void *m_client;                // +0x08
    void *m_callback;              // +0x0c
    bool m_connected;              // +0x10
    bool m_stopConnect;            // +0x11
    bool m_b12;                    // +0x12
    uint8_t m_pad13;               // +0x13
    MqttMgrRegInfo m_regInfo;      // +0x14 (40B -> +0x3c)
    QMutex m_clientMutex;          // +0x3c
    QMutex m_regMutex;             // +0x40

    void setRegInfo(const MqttMgrRegInfo &info);
};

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
