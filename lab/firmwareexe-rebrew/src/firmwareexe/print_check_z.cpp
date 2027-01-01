#include <stdint.h>
#include <unistd.h>
#include <cmath>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>

class Config {
public:
    float getLevelPrintPointZ();
    bool getCheckZFrist();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

enum APIType { API_TYPE_0 = 0 };

class SerialObject {
public:
    QString sendGcodeCmd(QString, bool, APIType, bool, bool);
    bool waitArriveTemperature(bool, bool, bool);
    bool checkLevelPinStatus();
    QString cmdProbeCalibration();
    void setAsynGcodeAdjustZ(QString);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
};

class Print : public QDialog {
public:
    void checkZ();
    double get13thPointFromFile(const std::string &path);

    uint8_t reserved14[4];
    bool m_probeDone;
    bool m_probeActive;
    uint8_t reserved1a[2];
    float m_probeZ;
    uint8_t reserved20[0x60 - 0x20];
    SerialObject *m_serial;
    uint8_t reserved64[0xab - 0x64];
    bool m_ab;
    uint8_t reservedac[0xe8 - 0xac];
    int m_pauseNozzleTemp;
    uint8_t reservedec[4];
    int m_pauseBedTemp;
};

static inline bool probeFailed(const QString &response)
{
    return response.contains("No trigger")
        || response.contains("Probe triggered prior to movement")
        || response.contains("Endstop x still triggered")
        || response.contains("Endstop y still triggered")
        || response.contains("Endstop z still triggered")
        || response.contains("!!");
}

// Draft for 0x0013dd20. Logging and temporary lifetimes differ from stock.
void Print::checkZ()
{
    m_probeDone = false;
    m_probeActive = true;
    if (m_ab) {
        return;
    }
    m_serial->setPlatformHeat(m_pauseBedTemp);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    sleep(1);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
        if (m_ab) {
            return;
        }
    }
    m_serial->setRightNozzleTemp(m_pauseNozzleTemp);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
        if (m_ab) {
            return;
        }
    }
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    const bool pinReady = m_serial->checkLevelPinStatus();
    qDebug() << __func__ << "checkLevelPinStatus:" << pinReady;
    if (!pinReady) {
        return;
    }
    const QString probe = m_serial->cmdProbeCalibration();
    if (probeFailed(probe)) {
        return;
    }
    do {
        sleep(1);
    } while (!m_probeDone);
    m_probeDone = false;
    m_probeActive = false;
    qDebug() << __func__ << "probe calibrate z: " << m_probeZ;
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
    if (m_ab) {
        return;
    }
    m_serial->sendGcodeCmd("M106 P0 S255", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_TYPE_0, false, false);
    const float cleaningZ = m_probeZ + 0.15;
    m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(cleaningZ) + " F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z" + QString().number(static_cast<float>(cleaningZ - 0.1)) + " F3000", true, API_TYPE_0, false, false);
    m_serial->setRightNozzleTemp(140);
    sleep(2);
    do {
        if (m_serial->waitArriveTemperature(false, true, false)) {
            m_serial->sendGcodeCmd("M106 S0", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 X0 Y0 F30000", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            if (!m_ab) {
                m_probeActive = true;
                if (m_serial->checkLevelPinStatus()) {
                    const QString secondProbe = m_serial->cmdProbeCalibration();
                    if (!probeFailed(secondProbe)) {
                        do {
                            sleep(1);
                        } while (!m_probeDone);
                        m_probeDone = false;
                        m_probeActive = false;
                        m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
                        float savedZ = getConfigFile()->configFile()->getLevelPrintPointZ();
                        bool savedZValid = true;
                        if (getConfigFile()->configFile()->getCheckZFrist()) {
                            savedZ = get13thPointFromFile("/opt/config/printer.cfg") - 0.25;
                            savedZValid = !std::isnan(savedZ);
                        }
                        if (savedZValid) {
                            const float diff = m_probeZ - savedZ;
                            qDebug() << __func__ << "probe calibrate z: " << m_probeZ << "diffZ:" << diff << "saveZ:" << savedZ;
                            if (diff <= 2.0f && diff >= -0.5f) {
                                m_serial->setAsynGcodeAdjustZ("SET_GCODE_OFFSET Z=" + QString().number(diff, 'f', 3) + " MOVE=1");
                            }
                        }
                    }
                }
            }
            break;
        }
        sleep(1);
    } while (!m_ab);
}
