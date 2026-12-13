#include <stdint.h>
#include <pthread.h>
#include <string>

// Minimal Qt 4.8.6 stubs (4B on ARM32, matching real QString/QMutex size).
// Real headers cannot be used here: offsets below are absolute from object
// base (pad0 covers QObject base 8B); batch11 TUs use staged Qt headers only
// where QMutexLocker/atomic sequences must match byte-exactly.
// Canonical SerialObject layout (reconciled 2026-12-13): this TU is the
// stub-codegen view; ff_batch11_serial_app.cpp (staged Qt, same offsets)
// and ff_batch11_qt_core.cpp supply the field names/types for pad regions
// split below. Every offset was verified against `rebrew binary asm show`
// of the owning function (see per-field VA comments); stub-used fields keep
// their original offsets/types/names, so this TU's codegen is unchanged.
// A shared header for all SerialObject TUs is NOT possible yet: stub and
// staged-Qt views must keep separate declarations (QMutexLocker/atomic
// sequences differ), and batch TUs are owned by other lanes.
class QString {
public:
    void *d;
    QString(const QString &other);
    ~QString();
    QString &operator=(const QString &other);
};

class QMutex {
public:
    void *d;
    void lock();
    void unlock();
};

class ClientAPI {
public:
    void clientClose();
    void clientOpen();
};

// VirtualSdcardInfo as recovered in ff_batch7_extra.cpp
// (SerialObject::getVSInfoFilament) / ff_batch8_settings_ui.cpp
// (SerialObject::setVSInfoFilament): 20B at SerialObject+0x1b4.
// b0/b1 at +0x1b4/+0x1b5, name/string at +0x1b8, f8/float at +0x1bc,
// i12/int at +0x1c0, i16/int at +0x1c4, shared mutex at +0x1c8.
struct VirtualSdcardInfo {
    bool b0;                 // +0x00
    bool b1;                 // +0x01
    uint8_t pad[2];          // +0x02
    std::string name;        // +0x04 (4B pre-C++11 ABI)
    float f8;                // +0x08
    int i12;                 // +0x0c
    int i16;                 // +0x10
};

class SerialObject {
public:
    uint8_t pad0[0x08];              // QObject base (vptr + d_ptr)
    QMutex m_recoveryMutex;         // +0x08
    uint8_t pad0b[0x0d];
    bool m_canPoweroff;             // +0x19
    uint8_t pad1a[0x0e];            // +0x1a..0x27
    // ff_batch11_serial_app.cpp: setTemperatureStr (0xb5a10) locks +0x28;
    // temp getters (0xb5ab0..) lock +0x2c via QMutexLocker.
    QMutex m_temperatureMutex;      // +0x28 (0xb5a10 adds r4,r0,#0x28)
    QMutex m_mutex;                 // +0x2c (0xb5ab0 adds r5,r0,#0x2c)
    uint8_t pad1b2[0x04];           // +0x30..0x33
    QMutex m_e0Mutex;               // +0x34
    QMutex m_homedMutex;            // +0x38
    QMutex m_printingMutex;         // +0x3c
    QMutex m_filamentLenMutex;      // +0x40
    // ff_batch11_serial_app.cpp: setTemperatureStr stores QString at +0x44
    // (0xb5a52 add.w r0,r5,#0x44; blx QString::operator=).
    QString m_temperatureStr;       // +0x44
    uint8_t pad1c2[0x04];           // +0x48..0x4b
    int m_recoveryPrintSize;        // +0x4c
    uint8_t pad1c[0x04];
    float m_currentPrintFilamentLength; // +0x54
    uint8_t pad1d[0x08];
    pthread_t m_realPthread;        // +0x60
    int m_recvId;                   // +0x64
    QMutex m_recvIdMutex;           // +0x68
    ClientAPI *m_clientApi;         // +0x6c
    bool m_hostHappendError;        // +0x70
    bool m_stopBuild;               // +0x71
    uint8_t pad2[0x02];
    bool m_sendG28Status;           // +0x74
    bool m_saveConfig;              // +0x75
    bool m_connectFlashPrint;       // +0x76
    bool m_isPrinting;              // +0x77
    uint8_t pad3[0x01];
    bool m_e0Filament;              // +0x79
    bool m_rightFilamentDetect;     // +0x7a
    uint8_t pad3b[0x01];            // +0x7b
    // ff_batch11_serial_app.cpp fan setters: strb.w [r0,#0x7c/7d/7e/7f].
    bool m_coolLeftFanEnabled;      // +0x7c (0xb5598)
    bool m_coolRightFanEnabled;     // +0x7d (0xb5628)
    bool m_chamberFanEnabled;       // +0x7e (0xb5508)
    bool m_clearFanEnabled;         // +0x7f (0xb56b8)
    float m_coolRightFanValue;      // +0x80
    QMutex m_coolRightFanMutex;     // +0x84
    int m_realPrintSpeed;           // +0x88
    QMutex m_realPrintSpeedMutex;   // +0x8c
    uint8_t pad3c[0x24];            // +0x90..0xb3
    // PrintContinueConfig sub-fields (ff_batch11_serial_app.cpp): config
    // object at +0xb4 (loadPowerCfgFile 0xb7904 add.w r1,r4,#0xb4);
    // QString stores at +0xec (0xb55d8), +0xf0 (0xb5668), +0xf4, +0xf8
    // (0xb56d8). Stub-used m_speedPrinting/m_zAdjustPrinting sit inside
    // this span at +0xd0/+0xfc, so fields stay flat (no nested struct).
    // +0xf0/+0xf4 are m_rightCoolFan/m_chamberFan in ff_batch11_qt_core.cpp.
    uint8_t padPower0a[0x1c];       // +0xb4..0xcf (PrintContinueConfig pad0)
    int m_speedPrinting;            // +0xd0
    uint8_t padPower0b[0x18];       // +0xd4..0xeb
    QString m_powerCfgCoolLeftFan;  // +0xec (m_powerCfg.m_coolLeftFan)
    QString m_coolRightFan;         // +0xf0 (m_powerCfg.m_coolRightFan)
    QString m_chamberFan;           // +0xf4 (m_powerCfg.m_chamberFan)
    QString m_powerCfgClearFan;     // +0xf8 (m_powerCfg.m_clearFan)
    QString m_zAdjustPrinting;      // +0xfc
    uint8_t padPower1[0x1c];        // +0x100..0x11b
    QString m_powerCfgStr;          // +0x11c (m_powerCfg.m_str; 0xb790c)
    QMutex m_powerCfgMutex;         // +0x120 (0xb78c2 adds r5,r0,#0x120)
    QString m_powerStr;             // +0x124 (0xb7910 add.w r0,r4,#0x124)
    uint8_t pad4[0x18];             // +0x128..0x13f
    int m_printFileTemperature;     // +0x140
    uint8_t pad5a[0x30];            // +0x144..0x173
    // ff_batch11_qt_core.cpp async-adjust flags: strb.w [r0,#0x174]
    // (0xb6482), #0x177 (0xb652c); +0x176 is named pad2 there.
    bool m_flagSpeed;               // +0x174
    bool m_flagZ;                   // +0x175
    bool m_pad176;                  // +0x176
    bool m_flagRightCoolFan;        // +0x177
    bool m_flagChamberFan;          // +0x178
    uint8_t pad5b2[0x1f];           // +0x179..0x197
    // ff_batch11_serial_app.cpp temp getters under m_mutex (+0x2c):
    // ldr.w [r4,#0x198/19c/1a0/1a4/1a8/1ac].
    int m_nozzleRightRealTemp;      // +0x198 (0xb5ae8)
    int m_nozzleRightTargetTemp;    // +0x19c (0xb5b6c)
    int m_bedRealTemp;              // +0x1a0 (0xb5cf8)
    int m_bedTargetTemp;            // +0x1a4 (0xb5d7c)
    int m_weightValue;              // +0x1a8 (0xb5bf0)
    int m_tvocValue;                // +0x1ac (0xb5c74)
    bool m_homedStatus;             // +0x1b0
    uint8_t pad5b[0x03];
    VirtualSdcardInfo m_vsInfo;     // +0x1b4 (20B -> 0x1c8)
    QMutex m_vsMutex;               // +0x1c8

    void slot_bedMeshInfo(QString info);
    void setShutDown();
    void stopBuild();
    void sendG28Status(bool status);
    void closeRealPthread();
    void startRecvPthread();
    void doApiAsyncRecv();
    void setRecvId(int id);
    int getRecvId();
    void setRightFilamentDetect(bool enable);
    void setSaveConfig(bool enable);
    void setConnectFlashPrint(bool connected);
    bool getE0Filament();
    void setIsPrinting(bool printing);
    bool isPrinting();
    void setCanPoweroff(bool enable);
    void setCurrentPrintFilamentLength(float len);
    float getCurrentPrintFilamentLength();
    bool getHomedStatus();
    void apiClientClose();
    void apiClientOpen();
    void hostHappendError();
    void setRecoveryPrintSize(int size);
    int getRecoveryPrintSize();
    void setCoolRightFanValue(float val);
    float getCoolRightFanValue();
    void setRealPrintSpeed(int speed);
    int getRealPrintSpeed();
    void printFileTemperature(int temp);
    void savePowerCfgFile();
    void setzAdjustPrinting(QString val);
    void setSpeedPrinting(int speed);
    void setRightNozzleTemp(int temp);
    void setNozzleHeat(int temp);
    // Consolidated from batch7/batch8 (same default -O2 flags as this TU;
    // see consolidation note below). Definitions intentionally NOT duplicated
    // here while their TOML rows still bind ff_batch7_app.cpp /
    // ff_batch7_extra.cpp / ff_batch8_settings_ui.cpp -- rehome those rows
    // and delete the batch bodies in a follow-up that may edit those files.
    void setHomedStatus(std::string status);
    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s);
    void getVSInfoFilament(VirtualSdcardInfo &out);
};

// ADDRESS: FIRMWAREEXE 0x000b5500
void SerialObject::slot_bedMeshInfo(QString)
{
}

// ADDRESS: FIRMWAREEXE 0x000b5504
void SerialObject::setShutDown()
{
}

// ADDRESS: FIRMWAREEXE 0x000b57dc
void SerialObject::stopBuild()
{
    m_stopBuild = true;
}

// ADDRESS: FIRMWAREEXE 0x000b57e4
void SerialObject::sendG28Status(bool status)
{
    m_sendG28Status = status;
}

// ADDRESS: FIRMWAREEXE 0x000b57ec
void SerialObject::closeRealPthread()
{
    if (m_realPthread != 0) {
        pthread_cancel(m_realPthread);
        pthread_join(m_realPthread, 0);
        m_realPthread = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x000b580c
void SerialObject::startRecvPthread()
{
}

// ADDRESS: FIRMWAREEXE 0x000b5814
void SerialObject::doApiAsyncRecv()
{
}

// ADDRESS: FIRMWAREEXE 0x000b5818
void SerialObject::setRecvId(int id)
{
    m_recvIdMutex.lock();
    m_recvId = id;
    m_recvIdMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b5834
int SerialObject::getRecvId()
{
    m_recvIdMutex.lock();
    int ret = m_recvId;
    m_recvIdMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b5850
void SerialObject::setRightFilamentDetect(bool enable)
{
    m_rightFilamentDetect = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b5858
void SerialObject::setSaveConfig(bool enable)
{
    m_saveConfig = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b5860
void SerialObject::setConnectFlashPrint(bool connected)
{
    m_connectFlashPrint = connected;
}

// ADDRESS: FIRMWAREEXE 0x000b59f4
bool SerialObject::getE0Filament()
{
    m_e0Mutex.lock();
    bool ret = m_e0Filament;
    m_e0Mutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b65e8
void SerialObject::setIsPrinting(bool printing)
{
    m_printingMutex.lock();
    m_isPrinting = printing;
    m_printingMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b6608
bool SerialObject::isPrinting()
{
    m_printingMutex.lock();
    bool ret = m_isPrinting;
    m_printingMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b6624
void SerialObject::setCanPoweroff(bool enable)
{
    m_canPoweroff = enable;
}

// ADDRESS: FIRMWAREEXE 0x000b66b4
void SerialObject::setCurrentPrintFilamentLength(float len)
{
    m_filamentLenMutex.lock();
    m_currentPrintFilamentLength = len;
    m_filamentLenMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b66d0
float SerialObject::getCurrentPrintFilamentLength()
{
    m_filamentLenMutex.lock();
    float ret = m_currentPrintFilamentLength;
    m_filamentLenMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b672c
bool SerialObject::getHomedStatus()
{
    m_homedMutex.lock();
    bool ret = m_homedStatus;
    m_homedMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b6748
void SerialObject::apiClientClose()
{
    m_clientApi->clientClose();
}

// ADDRESS: FIRMWAREEXE 0x000b6750
void SerialObject::apiClientOpen()
{
    m_clientApi->clientOpen();
}

// ADDRESS: FIRMWAREEXE 0x000b6758
void SerialObject::hostHappendError()
{
    m_hostHappendError = true;
}

// ADDRESS: FIRMWAREEXE 0x000b76ac
void SerialObject::setRecoveryPrintSize(int size)
{
    m_recoveryMutex.lock();
    m_recoveryPrintSize = size;
    m_recoveryMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b76c8
int SerialObject::getRecoveryPrintSize()
{
    m_recoveryMutex.lock();
    int ret = m_recoveryPrintSize;
    m_recoveryMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b7840
void SerialObject::setCoolRightFanValue(float val)
{
    m_coolRightFanMutex.lock();
    m_coolRightFanValue = val;
    m_coolRightFanMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b7860
float SerialObject::getCoolRightFanValue()
{
    m_coolRightFanMutex.lock();
    float ret = m_coolRightFanValue;
    m_coolRightFanMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b787c
void SerialObject::setRealPrintSpeed(int speed)
{
    m_realPrintSpeedMutex.lock();
    m_realPrintSpeed = speed;
    m_realPrintSpeedMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000b789c
int SerialObject::getRealPrintSpeed()
{
    m_realPrintSpeedMutex.lock();
    int ret = m_realPrintSpeed;
    m_realPrintSpeedMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b78b8
void SerialObject::printFileTemperature(int temp)
{
    m_printFileTemperature = temp;
}

// ADDRESS: FIRMWAREEXE 0x000b7c38
void SerialObject::setzAdjustPrinting(QString val)
{
    m_zAdjustPrinting = val;
    savePowerCfgFile();
}

// ADDRESS: FIRMWAREEXE 0x000b7c4c
void SerialObject::setSpeedPrinting(int speed)
{
    m_speedPrinting = speed;
    savePowerCfgFile();
}

// ADDRESS: FIRMWAREEXE 0x000bda4c
void SerialObject::setNozzleHeat(int temp)
{
    setRightNozzleTemp(temp);
}

// --- Consolidation provenance (SerialObject fragmented TUs) ---
// .symtab STT_FILE: single original SerialObject.cpp TU (contiguous
// 0xb5501..0xc9055) + moc_SerialObject.cpp at 0x268dbd (kept separate).
// Fragments outside this TU by VA contiguity, all -O2:
//  (a) default flags (project -O2, minimal stubs) -- consolidated here:
//      0xb6628 setVSInfoFilament      ff_batch8_settings_ui.cpp
//      0xb6670 getVSInfoFilament      ff_batch7_extra.cpp
//      0xb66ec setHomedStatus         ff_batch7_app.cpp
//      Layout unified above (m_vsInfo/m_vsMutex at +0x1b4/+0x1c8,
//      m_homedStatus at +0x1b0). Bodies stay in batch files until their
//      rows are rehomed (rebrew source rehome) in a run scoped to edit
//      those files + rebrew-functions.toml; duplicating ADDRESS bodies
//      here now would duplicate VAs / definitions.
//  (b) staged-Qt-header flags (-O2 -std=gnu++11 -ffunction-sections
//      -I.../qt-4.8.6/include...) -- NOT merged into this stub TU:
//      0xb5508..0xb5d44, 0xb78c0 loadPowerCfgFile, 0xbb3a0..0xbb940
//      ff_batch11_serial_app.cpp; 0xb6478..0xb6584 ff_batch11_qt_core.cpp.
//      QMutexLocker-atomic / QString-number codegen from real Qt headers
//      differs from stub codegen; merging would break EXACT/RELOC.
//  (c) moc signal bodies at 0x268dd1..: moc_serial_object.cpp etc --
//      generated meta-object TU, kept separate by design.
