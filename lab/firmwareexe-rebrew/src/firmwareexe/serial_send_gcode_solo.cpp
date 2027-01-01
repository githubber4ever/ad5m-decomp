// Draft for 0x000ba024 (_ZN12SerialObject12sendGcodeCmdE7QStringb7APITypebb)

#include <cstdint>
#include <deque>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QStringList>

namespace Json {
enum ValueType { nullValue };

class Value {
    alignas(double) uint8_t storage[0x18];

public:
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator[](const char *key);
    bool isObject() const;
    bool isMember(const char *key) const;
    int asInt() const;
    std::string asString() const;
};

class Reader {
    struct ErrorInfo {
        uint8_t token[0x0c];
        std::string message;
        uint8_t extra[0x04];
    };

    std::deque<Value *> nodes;
    std::deque<ErrorInfo> errors;
    std::string document;
    const char *begin;
    const char *end;
    const char *current;
    const char *lastValueEnd;
    Value *lastValue;
    std::string commentsBefore;
    bool features[4];
    bool collectComments;

public:
    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments);
};
} // namespace Json

class ClientAPI {
public:
    int clientSend(std::string data);
    int clientRecv(std::string &data, int id, bool flag, int timeout);
    void clientClose();
};

enum APIType {
    API_TYPE_0,
    API_TYPE_1,
    API_TYPE_2,
    API_TYPE_3,
    API_TYPE_4,
    API_TYPE_5
};

class SerialObject : public QObject {
    uint8_t pad08[0x20 - sizeof(QObject)];
    int m_requestId;
    QMutex m_commandMutex;
    uint8_t pad28[0x6c - 0x28];
    ClientAPI *m_clientApi;

public:
    QString sendGcodeCmd(QString command, bool wait, APIType api, bool, bool receiveFlag);
    void sigApiResponse(QString response);
    void sigQueryResponse(QString response);
};

static const char *__attribute__((used)) s_rodata_anchor_sgc()
{
    return __func__;
}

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
        replies = QString().fromStdString(packet).split("\x03", QString::SkipEmptyParts);
        if (replies.isEmpty()) {
            pending = true;
            continue;
        }
        pending = true;
        for (int index = 0; index < replies.size(); ++index) {
            Json::Value root;
            const std::string reply = replies.at(index).trimmed().toStdString();
            if (!Json::Reader().parse(reply, root, true)) {
                qDebug() << __func__ << "Json::Reader().parse error";
                pending = false;
                continue;
            }
            if (!root.isObject()) {
                QString id = QString("\"id\":").append(QString().number(m_requestId));
                if (QString().fromStdString(reply).contains(id)
                    || QString().fromStdString(reply).contains("98888888")) {
                    pending = false;
                } else {
                    qWarning() << __func__ << "root is not object ";
                }
                continue;
            }
            if (root.isMember("key") && root["key"].asInt() == 99999999
                && root.isMember("params")) {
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
            if (root.isMember("id")) {
                const int id = root["id"].asInt();
                if (id == m_requestId) {
                    if (original == "M114" || original.contains("G28")) {
                        response = positionResponse.toStdString();
                    }
                    pending = false;
                } else if (id == 98888888) {
                    sigQueryResponse(QString().fromStdString(reply));
                    pending = false;
                }
            }
        }
    } while (pending);

    m_commandMutex.unlock();
    return QString().fromStdString(response);
}
