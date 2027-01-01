#include <stdint.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_serial_print_file_rodata_anchor() { return __func__; }

enum APIType { API_TYPE_0 = 0 };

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

class Config {
public:
    int getGuideStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
QString ParseXYZEFField(QString cmd, QString field);

struct GXFileHeader {
    uint8_t pad00[0x18];
    int gcodeStart;
    uint8_t pad1c[0x3c - 0x1c];
};

struct PrintContinueConfig {
    QString status;          // +0x00 (+0xb4)
    QString file;            // +0x04 (+0xb8)
    QString s1;              // +0x08 (+0xbc)
    QString s2;              // +0x0c (+0xc0)
    int i0;                  // +0x10 (+0xc4)
    float i1;                // +0x14 (+0xc8)
    float i2;                // +0x18 (+0xcc)
    int speedPrinting;       // +0x1c (+0xd0)
    int i3;                  // +0x20 (+0xd4)
    int i4;                  // +0x24 (+0xd8)
    int i5;                  // +0x28 (+0xdc)
    int i6;                  // +0x2c (+0xe0)
    int i7;                  // +0x30 (+0xe4)
    QString sE8;             // +0x34 (+0xe8)
    QString coolLeftFan;     // +0x38 (+0xec)
    QString coolRightFan;    // +0x3c (+0xf0)
    QString chamberFan;      // +0x40 (+0xf4)
    QString clearFan;        // +0x44 (+0xf8)
    QString zAdjustPrinting; // +0x48 (+0xfc)
    int i8;                  // +0x4c (+0x100)
    QString s3;              // +0x50 (+0x104)
    QString s4;              // +0x54 (+0x108)
    QString s5;              // +0x58 (+0x10c)
    QString s6;              // +0x5c (+0x110)
    int i9;                  // +0x60 (+0x114)
    int i10;                 // +0x64 (+0x118)
    QString excludeObjects;  // +0x68 (+0x11c)
};

class SerialObject : public QObject {
public:
    QMutex m_recoveryMutex;         // +0x08
    uint8_t pad0c[0x71 - 0x0c];
    bool m_stopBuild;               // +0x71
    bool m_buildPaused;             // +0x72
    uint8_t pad73[0x77 - 0x73];
    bool m_isPrinting;              // +0x77
    uint8_t pad78[0xb4 - 0x78];
    PrintContinueConfig m_powerCfg; // +0xb4
    uint8_t pad120[0x15c - 0x120];
    QString m_s15c;                 // +0x15c
    QString m_s160;                 // +0x160
    QString m_s164;                 // +0x164
    QString m_s168;                 // +0x168
    QString m_s16c;                 // +0x16c
    QString m_recoveryZ;            // +0x170

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    int seekNumOfRowsOfFile(QFile &file, GXFileHeader *header, bool recovery);
    void waitArriveTemperature(bool b1, bool b2, bool b3);
    void printStartSendGcode();
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void printFile(const QString &fileName, bool isRecovery);
};

// Draft for 0x000c9054 (_ZN12SerialObject9printFileERK7QStringb)
void SerialObject::printFile(const QString &fileName, bool isRecovery)
{
    qDebug() << __FUNCTION__ << "path: " << fileName;
    QString line("");
    QString x("");
    QString y("");
    QString z("");
    QString e("");
    QString f("");

    QFileInfo info(fileName);
    QFile file(fileName);
    bool isGx = (info.suffix() == "gx");
    GXFileHeader header = {};
    int wholeRows = 0;

    if (isGx) {
        qDebug() << __FUNCTION__ << "is Gx";
        if (file.open(QIODevice::ReadOnly)) {
            wholeRows = seekNumOfRowsOfFile(file, &header, isRecovery);
            file.close();
        }
        qDebug() << __FUNCTION__ << "Gx open again";
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << __FUNCTION__ << "QFile Gx opened error";
            return;
        }
        qDebug() << __FUNCTION__ << "Whole rows: " << wholeRows;
    } else if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    if (isRecovery) {
        sendGcodeCmd(QString("M106 S") + m_powerCfg.coolRightFan + " T0");
        sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=") + m_powerCfg.chamberFan);
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;

        setRightNozzleTemp(static_cast<int>(m_powerCfg.i1));
        setPlatformHeat(static_cast<int>(m_powerCfg.i2));
        waitArriveTemperature(true, true, false);

        sendGcodeCmd(QString("G92 E") + m_s168);
        sendGcodeCmd(QString("G1 E") + m_s168 + " F800");
        double rx = m_s15c.toDouble();
        double ry = m_s160.toDouble();
        double rz = m_recoveryZ.toDouble();
        sendGcodeCmd(QString("G1 X") + QString::number(rx, 'f', 3) + " Y" + QString::number(ry, 'f', 3) + " F2000");
        qDebug() << __FUNCTION__ << "recovery first move x/y: " << rx << ry;
        sendGcodeCmd(QString("G1 Z") + QString::number(rz, 'f', 2) + " F2000");
        qDebug() << __FUNCTION__ << "recovery first move z: " << rz;
        sendGcodeCmd("M400");

        QString zOffsetCmd = QString("SET_GCODE_OFFSET Z=") + m_powerCfg.zAdjustPrinting + " MOVE=1";
        qDebug() << __FUNCTION__ << "recovery zoffset: " << zOffsetCmd;
        sendGcodeCmd(zOffsetCmd);

        QString speedCmd = QString("M220 S") + QString::number(m_powerCfg.speedPrinting);
        qDebug() << __FUNCTION__ << "recovery speedCmd: " << speedCmd;
        sendGcodeCmd(speedCmd);
    } else {
        printStartSendGcode();
    }

    int row = 0;
    while (!file.atEnd() && !m_stopBuild) {
        if (m_buildPaused) {
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000");
            sendGcodeCmd("PAUSE");
            qDebug() << __FUNCTION__ << " Pause pos " << "z:" << m_s164 << "e:" << m_s168;
            sendGcodeCmd("G1 X108 Y108 F3000");
            while (m_buildPaused && !m_stopBuild) {
                sleep(1);
            }
            if (!m_stopBuild) {
                sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
                sendGcodeCmd("RESUME");
            }
        }

        line = QString(file.readLine()).trimmed();
        ++row;
        if (line.isEmpty() || line.startsWith(";")) {
            if (line.contains(";layer:") || line.contains(";LAYER_CHANGE")) {
                qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << " update layer";
            }
            continue;
        }

        if (line.contains("G0") || line.contains("G1") || line.contains("G2") || line.contains("G3")) {
            if (line.contains("X")) x = ParseXYZEFField(line, "X");
            if (line.contains("Y")) y = ParseXYZEFField(line, "Y");
            if (line.contains("Z")) z = ParseXYZEFField(line, "Z");
            if (line.contains("E")) e = ParseXYZEFField(line, "E");
            if (line.contains("F")) f = ParseXYZEFField(line, "F");
        }
        if (line.contains("M104")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M104 S") + QString::number(s) + (line.contains("T1") ? " T1" : " T0"));
        } else if (line.contains("M109")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M109 S") + QString::number(s));
            waitArriveTemperature(true, false, false);
        } else if (line.contains("M140")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M140 S") + QString::number(s));
        } else if (line.contains("M190")) {
            int s = ParseXYZEFField(line, "S").toInt();
            sendGcodeCmd(QString("M190 S") + QString::number(s));
            waitArriveTemperature(false, true, false);
        } else if (line.contains("M25")) {
            m_buildPaused = true;
        } else if (line.contains("M18") || line.contains("M84")) {
            sendGcodeCmd(line);
        } else if (line.contains("G28") || line.contains("G91") || line.contains("G92")) {
            sendGcodeCmd(line);
        } else if (line.contains("M106") || line.contains("M107") || line.contains("M73")) {
            sendGcodeCmd(line);
        } else {
            sendGcodeCmd(line);
        }
        usleep(1000);
    }

    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115");
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0");
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=165");
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1");
    file.close();
}
