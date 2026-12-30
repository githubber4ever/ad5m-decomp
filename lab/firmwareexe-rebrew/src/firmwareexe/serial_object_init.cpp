#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cstdint>
#include <pthread.h>
#include <string>

class ClientAPI;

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

struct RecoveryPrintInfo {
    int m_i158;
    QString m_str15c;
    QString m_str160;
    QString m_str164;
    QString m_str168;
    QString m_str16c;
    QString m_str170;

    ~RecoveryPrintInfo();
};

struct VirtualSdcardInfo {
    bool b0;
    bool b1;
    uint8_t pad_02[2];
    std::string name;
    float f8;
    int i12;
    int i16;
};

class SerialObject : public QObject {
public:
    QMutex m_recoveryMutex;         // +0x08
    QStringList m_list0c;           // +0x0c
    QStringList m_list10;           // +0x10
    uint8_t pad14[3];               // +0x14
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
    ClientAPI *m_clientApi;         // +0x6c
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
    QMutex m_powerCfgMutex;         // +0x120
    QString m_powerStr;             // +0x124
    int m_i128;                     // +0x128
    int m_i12c;                     // +0x12c
    int m_i130;                     // +0x130
    int m_i134;                     // +0x134
    int m_i138;                     // +0x138
    int m_i13c;                     // +0x13c
    int m_printFileTemperature;     // +0x140
    int m_i144;                     // +0x144
    int m_i148;                     // +0x148
    int m_i14c;                     // +0x14c
    int m_i150;                     // +0x150
    bool m_flag154;                 // +0x154
    bool m_b155;                    // +0x155
    bool m_b156;                    // +0x156
    bool m_b157;                    // +0x157
    RecoveryPrintInfo m_recoveryInfo; // +0x158
    bool m_flag174;
    bool m_flag175;
    bool m_flag176;
    bool m_flag177;
    bool m_flag178;
    bool m_flag179;
    uint8_t pad17a[2];
    QString m_str17c;
    QString m_str180;
    QString m_str184;
    QString m_str188;
    QString m_str18c;
    QString m_str190;
    bool m_flag194;
    uint8_t pad195[0x1b0 - 0x195];
    bool m_flag1b0;
    uint8_t pad1b1[3];
    VirtualSdcardInfo m_vsInfo;
    QMutex m_vsMutex;
    float m_f1cc;
    float m_f1d0;
    bool m_flag1d4;
    uint8_t pad1d5[3];
    int m_i1d8;
    int m_i1dc;
    float m_layerHeight;

    SerialObject();
    ~SerialObject();
};

// ADDRESS: FIRMWAREEXE 0x000b81b8
// SYMBOL: _ZN12SerialObjectC2Ev
// DEMANGLED: SerialObject::SerialObject()
SerialObject::SerialObject()
{
    m_f1d0 = -1.0f;
    m_f1cc = -1.0f;
    m_flag1d4 = false;
    m_i50 = -1;
    m_canPoweroff = true;
    m_e0Filament = true;
    m_layerHeight = 0.0f;
    m_i1dc = 0;
    m_i1d8 = 0;
    m_b18 = false;
    m_printFileTemperature = 0;
    m_connectFlashPrint = false;
    m_stopBuild = false;
    m_buildPaused = false;
    m_sendG28Status = false;
    m_saveConfig = false;
    m_isPrinting = false;
    m_b17 = false;
    m_b73 = false;
    m_hostHappendError = false;
    m_b78 = false;
    m_rightFilamentDetect = false;
    m_i130 = 0;
    m_i128 = 0;
    m_i134 = 0;
    m_i12c = 0;
    m_i138 = 0;
    m_i13c = 0;
    m_recoveryPrintSize = 0;
    m_i144 = 0;
    m_i148 = 0;
    m_i14c = 0;
    m_i150 = 0;
    m_flag154 = false;
    m_b155 = false;
    m_b156 = false;
    m_b157 = false;
    m_flagB0 = false;
    m_fa4 = 0;
    m_fa0 = 0;
    m_f98 = 0;
    m_f9c = 0;
    m_f94 = 0;
    m_ia8 = 0;
    m_realPthread = 0;
    m_chamberFanEnabled = false;
    m_coolLeftFanEnabled = false;
    m_coolRightFanEnabled = false;
    m_clearFanEnabled = false;
    m_recoveryInfo.m_i158 = 0;
    m_recoveryInfo.m_str168 = QString::fromAscii("0.0");
    m_recoveryInfo.m_str15c = QString::fromAscii("0.0");
    m_recoveryInfo.m_str160 = QString::fromAscii("0.0");
    m_recoveryInfo.m_str164 = QString::fromAscii("0.0");
    m_recoveryInfo.m_str16c = QString::fromAscii("0.0");
    m_flag174 = false;
    m_flag175 = false;
    m_flag176 = false;
    m_flag177 = false;
    m_flag178 = false;
    m_flag179 = false;
    m_str17c = QString::fromAscii("");
    m_str180 = QString::fromAscii("");
    m_str184 = QString::fromAscii("");
    m_str188 = QString::fromAscii("");
    m_str18c = QString::fromAscii("");
    m_str190 = QString::fromAscii("");
    m_str58 = QString::fromAscii("");
    m_i20 = 1;
    m_recvId = 1;
    m_coolRightFanValue = 0;
    m_b7b = false;
    m_realPrintSpeed = 0;
    m_flag1b0 = false;
    m_flag194 = false;
    m_printFlag = false;
    m_isLevelBeforePrint = false;
}

// Keep the shared string disposal path out of line.
[[gnu::used]] static std::string appendStringContext(std::string &dest, const char *text) {
    std::string local(text);
    dest += local;
    return dest;
}
