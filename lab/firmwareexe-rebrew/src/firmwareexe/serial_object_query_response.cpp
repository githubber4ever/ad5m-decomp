#include <cstdint>
#include <deque>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
    alignas(double) uint8_t data[0x18];

public:
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    Value &operator[](const char *key);
    Value &operator[](int index);
    bool isObject() const;
    bool isArray() const;
    bool isMember(const char *key) const;
    unsigned int size() const;
    float asFloat() const;
    int asInt() const;
    bool asBool() const;
    std::string asString() const;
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

struct FanInfo {
    bool coolLeftFan;
    bool coolRightFan;
    bool chamberFan;
    bool clearFan;
};

class FanRunInfo {
public:
    FanInfo *getFanInfo();
};

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance();
};
} // namespace ffsdk

enum APIType {
    API_TYPE_0 = 0
};


struct QueryRecoveryConfig {
    uint8_t pad00[8];
    QString currentPosition;
    QString previousPosition;
    uint8_t pad10[0x10];
    int nozzleTemperature;
    int targetNozzleTemperature;
    int platformTemperature;
    uint8_t pad2c[0x3c - 0x2c];
    QString rightFan;
    QString chamberFan;
    uint8_t pad44[0x58 - 0x44];
    QString extruderMode;
    uint8_t pad5c[8];
    int filePosition;
    uint8_t pad68[4];
};

struct VirtualSdcardInfo {
    bool paused;
    bool active;
    std::string state;
    float progress;
    int fileSize;
    int filePosition;
};

class SerialObject : public QObject {
    uint8_t pad08[0x19 - sizeof(QObject)];
    bool m_canPoweroff;
    uint8_t pad1a[0x3c - 0x1a];
    QMutex m_printingMutex;
    QMutex m_filamentLenMutex;
    uint8_t pad44[0x54 - 0x44];
    float m_currentPrintFilamentLength;
    uint8_t pad58[4];
    bool m_printFlag;
    uint8_t pad5d[0x72 - 0x5d];
    bool m_buildPaused;
    uint8_t pad73[4];
    bool m_isPrinting;
    uint8_t pad78[2];
    bool m_rightFilamentDetect;
    uint8_t pad7b[0x88 - 0x7b];
    int m_realPrintSpeed;
    QMutex m_realPrintSpeedMutex;
    float m_lastProgress;
    float m_filamentReported;
    float m_zRealValue;
    float m_eRealValue;
    uint8_t pada0[0x10];
    bool m_saveRecoveryConfig;
    uint8_t padb1[3];
    QueryRecoveryConfig m_powerCfg;
    uint8_t pad120[0x1c];
    int m_filamentMisses;
    uint8_t pad140[0x58];
    float m_nozzleRightRealTemp;
    float m_nozzleRightTargetTemp;
    float m_bedRealTemp;
    float m_bedTargetTemp;
    float m_weightValue;
    float m_tvocValue;
    uint8_t pad1b0[4];
    VirtualSdcardInfo m_vsInfo;
    QMutex m_vsMutex;
    float m_rightFan;
    float m_chamberFan;
    uint8_t pad1d4[4];
    int m_lastPrintSpeed;
    uint8_t pad1dc[4];
    float m_layerHeight;

public:
    void setHomedStatus(std::string status);
    void sendPrintPersent(float progress, bool printFlag);
    void coolRightFanValue(float speed);
    void chamberFanValue(float speed);
    QString sendGcodeCmd(QString command, bool wait, APIType api, bool, bool);
    void powerOff();
    void printRealLayer(int layer);
    void savePowerCfgFile();
    void filamentTotal(float length);
    void setE0Filament(bool present);
    void doQueryResponse(QString response);
};

void SerialObject::doQueryResponse(QString response)
{
    Json::Value root;
    const std::string document = response.toStdString();
    bool parsed;
    {
        Json::Reader reader;
        parsed = reader.parse(document, root);
    }
    if (parsed && root.isObject()) {
        if (!root.isMember("result") || !root.isMember("id")) {
            return;
        }
        Json::Value result(root["result"]);
        result["eventtime"].asFloat();
        Json::Value status(result["status"]);
        Json::Value move(status["gcode_move"]);
        Json::Value position(move["gcode_position"]);
        const int speed = move["speed"].asInt();
        const bool absoluteExtrude = move["absolute_extrude"].asBool();
        Json::Value webhooks(status["webhooks"]);
        const std::string webhookState = webhooks["state"].asString();
        Json::Value printStats(status["print_stats"]);
        const std::string printState = printStats["state"].asString();
        const float filamentUsed = printStats["filament_used"].asFloat();
        Json::Value toolhead(status["toolhead"]);
        const std::string homedAxes = toolhead["homed_axes"].asString();
        setHomedStatus(homedAxes);
        Json::Value filament(status["filament_switch_sensor e0_sensor"]);
        const bool filamentDetected = filament["filament_detected"].asBool();
        Json::Value extruder(status["extruder"]);
        const float nozzleTemperature = extruder["temperature"].asFloat();
        m_nozzleRightTargetTemp = extruder["target"].asFloat();
        m_nozzleRightRealTemp = nozzleTemperature;
        Json::Value bed(status["heater_bed"]);
        const float bedTemperature = bed["temperature"].asFloat();
        m_bedTargetTemp = bed["target"].asFloat();
        m_bedRealTemp = bedTemperature;
        Json::Value weight(status["temperature_sensor weightValue"]);
        m_weightValue = weight["temperature"].asFloat();
        Json::Value sdcard(status["virtual_sdcard"]);
        const float progress = sdcard["progress"].asFloat();
        const int fileSize = sdcard["file_size"].asInt();
        const int filePosition = sdcard["file_position"].asInt();
        const bool active = sdcard["is_active"].asBool();
        Json::Value pause(status["pause_resume"]);
        const bool paused = pause["is_paused"].asBool();

        if (printState == "printing") {
            if (static_cast<double>(progress - m_lastProgress) > 0.01) {
                m_lastProgress = progress;
                sendPrintPersent(progress, m_printFlag);
            }
            if (m_lastPrintSpeed != speed) {
                m_lastPrintSpeed = speed;
                m_realPrintSpeedMutex.lock();
                m_realPrintSpeed = speed;
                m_realPrintSpeedMutex.unlock();
            }
        }

        {
            const std::string state(printState);
            m_vsMutex.lock();
            m_vsInfo.active = active;
            m_vsInfo.progress = progress;
            m_vsInfo.fileSize = fileSize;
            m_vsInfo.filePosition = filePosition;
            m_vsInfo.paused = paused;
            m_vsInfo.state = state;
            m_vsMutex.unlock();
        }

        Json::Value rightFan(status["fan_generic fanM106"]);
        const float rightSpeed = QString().number(rightFan["speed"].asFloat(), 'f', 2).toFloat();
        if (m_rightFan != rightSpeed) {
            m_rightFan = rightSpeed;
            coolRightFanValue(rightSpeed);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
        }
        Json::Value chamberFan(status["fan_generic chamber_fan"]);
        const float chamberSpeed = QString().number(chamberFan["speed"].asFloat(), 'f', 2).toFloat();
        if (m_chamberFan != chamberSpeed) {
            m_chamberFan = chamberSpeed;
            chamberFanValue(chamberSpeed);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
        }
        Json::Value tvoc(status["temperature_sensor tvocValue"]);
        m_tvocValue = tvoc["temperature"].asFloat();

        if (m_canPoweroff) {
            Json::Value button(status["gcode_button btn_power"]);
            const std::string buttonState = button["state"].asString();
            if (QString().fromStdString(buttonState).contains("PRESSED")) {
                sendGcodeCmd("SET_PIN PIN=clear_power_off VALUE=1", true, API_TYPE_0, false, false);
                sendGcodeCmd("SET_PIN PIN=clear_power_off VALUE=0", true, API_TYPE_0, false, false);
                powerOff();
            }
        }

        if (position.isArray() && position.size() == 4) {
            m_printingMutex.lock();
            const bool isPrinting = m_isPrinting;
            m_printingMutex.unlock();
            if (isPrinting && !m_buildPaused) {
                m_eRealValue = position[3].asFloat();
                const float z = position[2].asFloat();
                if (z > 0 && z != m_zRealValue) {
                    m_zRealValue = z;
                    if (m_layerHeight == 0) {
                        printRealLayer(1);
                    } else {
                        const int layer = static_cast<int>(z / m_layerHeight);
                        qDebug() << __func__ << "m_zRealValue: " << m_zRealValue
                                 << " m_layerHeight" << m_layerHeight << " layer: " << layer;
                        printRealLayer(layer + 1);
                    }
                }
            }

            if (m_saveRecoveryConfig) {
                QString().number(m_chamberFan, 'f', 2).swap(m_powerCfg.chamberFan);
                QString().number(m_rightFan, 'f', 2).swap(m_powerCfg.rightFan);
                m_powerCfg.platformTemperature = static_cast<int>(m_bedTargetTemp);
                m_powerCfg.targetNozzleTemperature = static_cast<int>(m_nozzleRightTargetTemp);
                m_powerCfg.nozzleTemperature = m_powerCfg.targetNozzleTemperature;
                m_powerCfg.filePosition = filePosition;
                if (absoluteExtrude) {
                    m_powerCfg.extruderMode = "M82";
                } else {
                    m_powerCfg.extruderMode = "M83";
                }
                m_powerCfg.previousPosition = m_powerCfg.currentPosition;
                m_powerCfg.currentPosition = QString().number(position[0].asFloat(), 'g', 6) + ","
                                           + QString().number(position[1].asFloat(), 'g', 6) + ","
                                           + QString().number(position[2].asFloat(), 'g', 6) + ","
                                           + QString().number(position[3].asFloat(), 'g', 6);
                savePowerCfgFile();

                m_filamentLenMutex.lock();
                m_currentPrintFilamentLength = filamentUsed;
                m_filamentLenMutex.unlock();
                const float delta = filamentUsed - m_filamentReported;
                if (delta >= 50.0f) {
                    m_filamentReported = filamentUsed;
                    filamentTotal(delta);
                }
            }
        }

        if (m_rightFilamentDetect) {
            if (filamentDetected) {
                m_filamentMisses = 0;
                setE0Filament(true);
            } else if (++m_filamentMisses > 3) {
                setE0Filament(false);
                m_filamentMisses = 0;
            }
        } else {
            m_filamentMisses = 0;
            setE0Filament(true);
        }
    } else if (parsed) {
        qDebug() << __func__ << " json is not object";
    } else {
        qDebug() << __func__ << "parse register response data error\n";
    }
}
