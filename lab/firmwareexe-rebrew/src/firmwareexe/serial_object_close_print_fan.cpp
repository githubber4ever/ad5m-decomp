#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_rodata_anchor_cpf() { return __func__; }

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_3 = 3
};

struct FanInfo {
    bool coolLeftFan;  // +0x00
    bool coolRightFan; // +0x01
    bool chamberFan;   // +0x02
    bool clearFan;     // +0x03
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

QString ParseXYZEFField(QString cmd, QString field);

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
    QStringList m_list0c;           // +0x0c
    QStringList m_list10;           // +0x10
    bool m_b14;                     // +0x14
    bool m_b15;                     // +0x15
    bool m_b16;                     // +0x16
    bool m_b17;                     // +0x17
    bool m_b18;                     // +0x18
    bool m_canPoweroff;             // +0x19
    uint8_t pad1a[2];               // +0x1a
    QString m_str1c;                // +0x1c
    int m_i20;                      // +0x20
    QMutex m_mutex24;               // +0x24
    QMutex m_temperatureMutex;      // +0x28
    QMutex m_mutex;                 // +0x2c
    QMutex m_waitTempMutex;         // +0x30
    QMutex m_e0Mutex;               // +0x34
    QMutex m_homedMutex;            // +0x38
    QMutex m_printingMutex;         // +0x3c
    QMutex m_filamentLenMutex;      // +0x40
    QString m_temperatureStr;       // +0x44
    QString m_printFile;            // +0x48
    int m_recoveryPrintSize;        // +0x4c
    int m_i50;                      // +0x50
    float m_currentPrintFilamentLength; // +0x54
    QString m_str58;                // +0x58
    bool m_printFlag;               // +0x5c
    bool m_isLevelBeforePrint;      // +0x5d
    uint8_t pad5e[2];               // +0x5e
    pthread_t m_realPthread;        // +0x60
    int m_recvId;                   // +0x64
    QMutex m_recvIdMutex;           // +0x68
    void *m_clientApi;              // +0x6c
    bool m_hostHappendError;        // +0x70
    bool m_stopBuild;               // +0x71
    bool m_buildPaused;             // +0x72
    bool m_b73;                     // +0x73
    bool m_sendG28Status;           // +0x74
    bool m_saveConfig;              // +0x75
    bool m_connectFlashPrint;       // +0x76
    bool m_isPrinting;              // +0x77
    bool m_b78;                     // +0x78
    bool m_e0Filament;              // +0x79
    bool m_rightFilamentDetect;     // +0x7a
    bool m_b7b;                     // +0x7b
    bool m_coolLeftFanEnabled;      // +0x7c
    bool m_coolRightFanEnabled;     // +0x7d
    bool m_chamberFanEnabled;       // +0x7e
    bool m_clearFanEnabled;         // +0x7f
    float m_coolRightFanValue;      // +0x80
    QMutex m_coolRightFanMutex;     // +0x84
    int m_realPrintSpeed;           // +0x88
    QMutex m_realPrintSpeedMutex;   // +0x8c
    int m_i90;                      // +0x90
    float m_f94;                    // +0x94
    float m_f98;                    // +0x98
    float m_f9c;                    // +0x9c
    float m_fa0;                    // +0xa0
    float m_fa4;                    // +0xa4
    int m_ia8;                      // +0xa8
    QString m_strAc;                // +0xac
    bool m_flagB0;                  // +0xb0
    uint8_t padB1[3];               // +0xb1
    PrintContinueConfig m_powerCfg; // +0xb4 (108B -> +0x120)

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void coolLeftFanValue(float value);
    void chamberFanValue(float value);
    void clearFanValue(float value);

    void setCoolRightFanValue(float value)
    {
        m_coolRightFanMutex.lock();
        m_coolRightFanValue = value;
        m_coolRightFanMutex.unlock();
    }

    void closePrintFan(QString cmd);
};

// Draft for 0x000c12d0 (_ZN12SerialObject13closePrintFanE7QString)
void SerialObject::closePrintFan(QString cmd)
{
    qDebug() << __func__ << " M107";
    int p = 0;
    if (cmd.contains("T")) {
        p = ParseXYZEFField(cmd, "T").trimmed().toInt();
    }
    if (cmd.contains("P")) {
        p = ParseXYZEFField(cmd, "P").trimmed().toInt();
    }
    switch (p) {
    case 0:
        if (!m_coolRightFanEnabled) {
            setCoolRightFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = false;
            m_powerCfg.coolRightFan = QString::fromAscii("0.0");
        }
        break;
    case 1:
        if (!m_coolLeftFanEnabled) {
            coolLeftFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = false;
            m_powerCfg.coolLeftFan = QString::fromAscii("0.0");
        }
        break;
    case 101:
        if (!m_chamberFanEnabled) {
            chamberFanValue(0.0f);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0.0", true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            m_powerCfg.chamberFan = QString::fromAscii("0.0");
        }
        break;
    case 102:
        if (!m_clearFanEnabled) {
            clearFanValue(0.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
            m_powerCfg.clearFan = QString::fromAscii("0.0");
        }
        break;
    default:
        break;
    }
}
