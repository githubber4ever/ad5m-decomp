// TU boundary (consolidation review): -O2 Qt TUs consolidated by class
// cluster in VA order: FlashClient/PolarClient/AppClient emit slots
// (0x00102a2c-0x00102ab8), SerialObject cmds/temps/fans
// (0x000bb3a0-0x000bda50), AppClient slots (0x001b1264-0x001b1d2c),
// GlobalDomainManager (0x001ded40-0x001df420), SerialObject power/print
// (0x001d5964+), HttpCmdManager (0x001dedfc range). All share the -O2
// Qt-include flags recorded in rebrew-functions.toml; do not merge -O0
// ffsdk/OSS TUs here. AppClient::appFastUpdateStatus (0x001b11a0) belongs
// to the AppClient VA cluster but stays bound in ff_batch9_app_o2b.cpp
// until rebind can discover .cpp sources (see that file header).
// Definition order below is load-bearing within this TU (verified:
// reordering blocks, even moving the unrelated setDeviceInfo block
// earlier, flips AppClient::getIpAddress 0x001b1cb0 RELOC->SIZE_MISMATCH
// via in-TU inline expansion); keep the class-cluster order as-is.
// GlobalDomainManager::setDeviceInfo (0x001ded40) therefore stays at
// the tail after HttpCmdManager::getRequestInfo, with _b11_qba_pad.

#include <QtCore/QString>
#include <QtCore/QMutex>
#include <QtCore/QFileInfo>
#include <stdint.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include <string>

enum Machine_Status {
    Machine_Status_Idle = 0
};

enum Icon_Type {
    Icon_Type_Error = 1
};

enum APIType {
    APIType_Default = 0
};

struct PrintContinueConfig {
    // Config object sits at SerialObject+0xb4 (serial_object.cpp flat
    // layout): int store @Serial+0xd0 = config+0x1c (setSpeedPrinting),
    // QString stores @Serial+0xec/+0xf0/+0xf4/+0xf8 = config
    // +0x38/+0x3c/+0x40/+0x44, QString @Serial+0xfc = config+0x48
    // (setzAdjustPrinting), m_str @config+0x68 = Serial+0x11c.
    uint8_t pad0[0x1c];
    int m_speedPrinting; // +0x1c
    uint8_t pad1[0x38 - 0x20];
    QString m_coolLeftFan;  // +0x38
    QString m_coolRightFan; // +0x3c
    QString m_chamberFan;   // +0x40
    QString m_clearFan;     // +0x44
    QString m_zAdjustPrinting; // +0x48
    uint8_t pad2[0x68 - 0x4c];
    QString m_str; // +0x68
};

class CPowerSavingModeFile {
public:
    // Stock singleton _ZZ19PowerSavingModeFilevE19PowerSavingModeFile
    // @0x6a20d8, OBJECT .bss, size 12 (guard @0x6a20d4, size 4); ctor
    // initializes member at this+8. Empty class here would be size 1.
    uint8_t pad0[12];
    void getPowerSavingMode(PrintContinueConfig &cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

class MainWindow {
public:
    uint8_t pad0[0x130];
    int m_polarStatus;
    uint8_t pad1[0x160 - 0x134];
    QString m_streamAddr;
    QString m_hlsStreamAddr;

    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    QString getMainNetworkIp();
};

class FlashClient {
public:
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void sig_cloudDownloadErrorDialogShow(Icon_Type icon, QString msg);
    void emitCloudDownloadProgressShow(QString a, QString b);
    void emitCloudDownloadErrorDialogShow(QString a, QString msg);
};

class PolarClient {
public:
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void emitCloudDownloadProgressShow(QString a, QString b);
};

class HttpCmdManager {
public:
    uint8_t pad0[0x08];
    bool m_stop;        // +0x08 (ff_batch10_net_cloud.cpp HttpCmdManager)
    volatile bool m_mqttOnline; // +0x09 (ff_batch11_print_wifi.cpp:
    // volatile so isMqttOnline emits ldrb+uxtb; getRequestInfo reads it
    // only via m_s24/m_s28/m_s2c below)
    // +0x0a..0x13 is pthread_t m_thread (+0x0c) + m_threadStarted (+0x10)
    // in ff_batch10_net_cloud.cpp; opaque here (no body in this TU).
    uint8_t pad0b[0x14 - 0x0a];
    QMutex m_mutex;     // +0x14
    // Ack vector occupies +0x18..+0x24 in ff_batch10_net_cloud.cpp
    // (std::vector<AckItem> m_acks, 12B); pad here keeps offsets.
    uint8_t pad1[0x24 - 0x18];
    // +0x24/+0x28/+0x2c strings returned by getRequestInfo; offsets match
    // ff_batch10_net_cloud.cpp HttpCmdManager (m_s24/m_s28/m_s2c there too —
    // no evidenced names in repo, kept offset-named to avoid guessing).
    std::string m_s24; // +0x24
    std::string m_s28; // +0x28
    std::string m_s2c; // +0x2c

    bool isMqttOnline();
    bool getRequestInfo(std::string &a, std::string &b, std::string &c);
};

class GlobalDomainManager {
public:
    uint8_t pad0[0x08];
    bool m_stop; // +0x08 (ff_batch10_net_cloud.cpp GlobalDomainManager)
    uint8_t pad0b[0x14 - 0x09];
    QMutex m_mutex; // +0x14
    // +0x18 is a fourth std::string in ff_batch10_net_cloud.cpp
    // (m_s18, unused there); pad here keeps m_deviceId at +0x1c.
    uint8_t pad1[0x1c - 0x18];
    std::string m_deviceId;   // +0x1c
    std::string m_deviceType; // +0x20
    std::string m_checkCode;  // +0x24
    std::string m_apiDomain;  // +0x28 (region_domains m_domains there)
    uint8_t pad1b[0x3c - 0x2c];
    bool m_forceRefresh;      // +0x3c (sleepUntilDue ldrb [r4,#0x3c])
    // +0x3d m_b3d, +0x3e m_fastRefresh, +0x40 m_failCount in
    // ff_batch10_net_cloud.cpp; opaque here (sleepUntilDue touches none).
    uint8_t pad1c[0x48 - 0x3d];
    uint64_t m_nextRefreshMs; // +0x48
    uint64_t m_rngState;      // +0x50
    int m_emptyDataCount;     // +0x58

    void resetEmptyDataCount();
    bool isLanded();
    std::string getApiDomain();
    void setDeviceInfo(const std::string &a, const std::string &b, const std::string &c);
    void sleepUntilDue();
};

class AppClient {
public:
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void systemNoticeMsg(QString a, QString b);
    void emitCloudDownloadProgressShow(QString a, QString b);
    void slotSystemNoticeMsg(std::string a, std::string b);
    std::string getIpAddress();
    std::string getStreamAddress();
    std::string getHlsStreamAddress();
    void deleteLogFile(QString path);
};

class SerialObject {
public:
    uint8_t pad0[0x28];
    QMutex m_temperatureMutex; // +0x28 (setTemperatureStr adds r4,r0,#0x28)
    QMutex m_mutex;            // +0x2c (temp getters add r5,r0,#0x2c)
    uint8_t pad1[0x44 - 0x30];
    QString m_temperatureStr;  // +0x44 (setTemperatureStr add.w r0,r5,#0x44)
    uint8_t pad1b[0x74 - 0x48];
    bool m_sendG28Status;      // +0x74
    uint8_t pad2[0x7c - 0x75];
    bool m_coolLeftFanEnabled;  // +0x7c (setCoolLeftFanControl strb)
    bool m_coolRightFanEnabled; // +0x7d
    bool m_chamberFanEnabled;   // +0x7e (setChamberFanControl strb [r0,#0x7e])
    bool m_clearFanEnabled;     // +0x7f
    uint8_t pad3[0xb4 - 0x80];
    PrintContinueConfig m_powerCfg; // +0xb4 (loadPowerCfgFile add.w r1,r4,#0xb4)
    QMutex m_powerCfgMutex;         // +0x120 (config 0x6cB -> 0x120)
    QString m_powerStr;             // +0x124 (loadPowerCfgFile add.w r0,r4,#0x124)
    uint8_t pad4[0x198 - 0x128];
    int m_nozzleRightRealTemp;  // +0x198
    int m_nozzleRightTargetTemp; // +0x19c
    int m_bedRealTemp;          // +0x1a0
    int m_bedTargetTemp;        // +0x1a4
    int m_weightValue;          // +0x1a8
    int m_tvocValue;            // +0x1ac

    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void clearFanValue(float val);

    void doDelayCmd(QString cmd);
    QString cmdProbeCalibration();
    QString cmdBedCalibration();
    QString cmdShaperCalibration();
    void cmdPidCalibration();

    int getNozzleRightRealTemp();
    int getNozzleRightTargetTemp();
    int getWeightValue();
    int getTvocValue();
    int getBedRealTemp();
    int getBedTargetTemp();

    void setChamberFanControl(float val);
    void setCoolLeftFanControl(float val);
    void setCoolRightFanControl(float val);
    void setClearFanControl(bool enable);
    void setttingClearFan(bool enable);
    void setTemperatureStr(QString str);
    void loadPowerCfgFile();
    void doCalibrationBeforePrinting();
    void setRightNozzleTemp(int temp);
    void pausePrintDo();
};

// ADDRESS: FIRMWAREEXE 0x00102a2c
// SYMBOL: _ZN11FlashClient29emitCloudDownloadProgressShowE7QStringS0_
void FlashClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// ADDRESS: FIRMWAREEXE 0x00102ab8
// SYMBOL: _ZN11FlashClient32emitCloudDownloadErrorDialogShowE7QStringS0_
void FlashClient::emitCloudDownloadErrorDialogShow(QString, QString msg)
{
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadErrorDialogShow(Icon_Type_Error, msg);
}

// ADDRESS: FIRMWAREEXE 0x0015ef3c
// SYMBOL: _ZN11PolarClient29emitCloudDownloadProgressShowE7QStringS0_
void PolarClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// ADDRESS: FIRMWAREEXE 0x001b1b00
// SYMBOL: _ZN9AppClient29emitCloudDownloadProgressShowE7QStringS0_
void AppClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// ADDRESS: FIRMWAREEXE 0x000bb474
// SYMBOL: _ZN12SerialObject10doDelayCmdE7QString
void SerialObject::doDelayCmd(QString cmd)
{
    sendGcodeCmd(cmd, true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x000bb7f0
// SYMBOL: _ZN12SerialObject19cmdProbeCalibrationEv
QString SerialObject::cmdProbeCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("probe_cal", true, APIType_Default, false, false);
    m_sendG28Status = false;
    return res;
}

// ADDRESS: FIRMWAREEXE 0x000bb860
// SYMBOL: _ZN12SerialObject17cmdBedCalibrationEv
QString SerialObject::cmdBedCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("bed_cal", true, APIType_Default, false, true);
    m_sendG28Status = false;
    return res;
}

// ADDRESS: FIRMWAREEXE 0x000bb8d0
// SYMBOL: _ZN12SerialObject20cmdShaperCalibrationEv
QString SerialObject::cmdShaperCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("shaper_cal", true, APIType_Default, false, true);
    m_sendG28Status = false;
    return res;
}

// ADDRESS: FIRMWAREEXE 0x000bb940
// SYMBOL: _ZN12SerialObject17cmdPidCalibrationEv
void SerialObject::cmdPidCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("pid_cal", true, APIType_Default, false, true);
    m_sendG28Status = false;
}

// ADDRESS: FIRMWAREEXE 0x000b5ab0
// SYMBOL: _ZN12SerialObject22getNozzleRightRealTempEv
int SerialObject::getNozzleRightRealTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_nozzleRightRealTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5b34
// SYMBOL: _ZN12SerialObject24getNozzleRightTargetTempEv
int SerialObject::getNozzleRightTargetTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_nozzleRightTargetTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5bb8
// SYMBOL: _ZN12SerialObject14getWeightValueEv
int SerialObject::getWeightValue()
{
    QMutexLocker locker(&m_mutex);
    return m_weightValue;
}

// ADDRESS: FIRMWAREEXE 0x000b5c3c
// SYMBOL: _ZN12SerialObject12getTvocValueEv
int SerialObject::getTvocValue()
{
    QMutexLocker locker(&m_mutex);
    return m_tvocValue;
}

// ADDRESS: FIRMWAREEXE 0x000b5cc0
// SYMBOL: _ZN12SerialObject14getBedRealTempEv
int SerialObject::getBedRealTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_bedRealTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5d44
// SYMBOL: _ZN12SerialObject16getBedTargetTempEv
int SerialObject::getBedTargetTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_bedTargetTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5508
// SYMBOL: _ZN12SerialObject20setChamberFanControlEf
void SerialObject::setChamberFanControl(float val)
{
    m_chamberFanEnabled = true;
    QString tmp;
    m_powerCfg.m_chamberFan = tmp.number(val);
}

// ADDRESS: FIRMWAREEXE 0x000b5598
// SYMBOL: _ZN12SerialObject21setCoolLeftFanControlEf
void SerialObject::setCoolLeftFanControl(float val)
{
    m_coolLeftFanEnabled = true;
    QString tmp;
    m_powerCfg.m_coolLeftFan = tmp.number(val);
}

// ADDRESS: FIRMWAREEXE 0x000b5628
// SYMBOL: _ZN12SerialObject22setCoolRightFanControlEf
void SerialObject::setCoolRightFanControl(float val)
{
    m_coolRightFanEnabled = true;
    QString tmp;
    m_powerCfg.m_coolRightFan = tmp.number(val);
}

// ADDRESS: FIRMWAREEXE 0x000b56b8
// SYMBOL: _ZN12SerialObject18setClearFanControlEb
void SerialObject::setClearFanControl(bool enable)
{
    m_clearFanEnabled = true;
    if (enable) {
        m_powerCfg.m_clearFan = "on";
    } else {
        m_powerCfg.m_clearFan = "off";
    }
}

// ADDRESS: FIRMWAREEXE 0x000b5744
// SYMBOL: _ZN12SerialObject16setttingClearFanEb
void SerialObject::setttingClearFan(bool enable)
{
    if (enable) {
        clearFanValue(100.0f);
        m_powerCfg.m_clearFan = "on";
    } else {
        clearFanValue(0.0f);
        m_powerCfg.m_clearFan = "off";
    }
}

// ADDRESS: FIRMWAREEXE 0x001b1264
// SYMBOL: _ZN9AppClient19slotSystemNoticeMsgESsSs
void AppClient::slotSystemNoticeMsg(std::string a, std::string b)
{
    systemNoticeMsg(QString::fromStdString(a), QString::fromStdString(b));
}

// ADDRESS: FIRMWAREEXE 0x001b1cb0
// SYMBOL: _ZN9AppClient12getIpAddressEv
std::string AppClient::getIpAddress()
{
    return MainWindow::instMainWindow->getMainNetworkIp().toStdString();
}

// ADDRESS: FIRMWAREEXE 0x001b1d2c
// SYMBOL: _ZN9AppClient16getStreamAddressEv
std::string AppClient::getStreamAddress()
{
    QString s = MainWindow::instMainWindow->m_streamAddr;
    return s.toStdString();
}

// ADDRESS: FIRMWAREEXE 0x001df420
// SYMBOL: _ZN19GlobalDomainManager19resetEmptyDataCountEv
void GlobalDomainManager::resetEmptyDataCount()
{
    QMutexLocker locker(&m_mutex);
    m_emptyDataCount = 0;
}

// ADDRESS: FIRMWAREEXE 0x001dedfc
// SYMBOL: _ZN19GlobalDomainManager8isLandedEv
bool GlobalDomainManager::isLanded()
{
    QMutexLocker locker(&m_mutex);
    return !m_apiDomain.empty();
}

// ADDRESS: FIRMWAREEXE 0x001defc4
// SYMBOL: _ZN19GlobalDomainManager12getApiDomainEv
std::string GlobalDomainManager::getApiDomain()
{
    QMutexLocker locker(&m_mutex);
    return m_apiDomain;
}

// ADDRESS: FIRMWAREEXE 0x001df15c
// SYMBOL: _ZN19GlobalDomainManager13sleepUntilDueEv
void GlobalDomainManager::sleepUntilDue()
{
    while (!m_stop) {
        {
            QMutexLocker locker(&m_mutex);
            if (m_forceRefresh) {
                return;
            }
            struct timeval tv;
            gettimeofday(&tv, 0);
            uint64_t nowMs = static_cast<uint64_t>(tv.tv_sec) * 1000ULL + (tv.tv_usec / 1000);
            if (nowMs >= m_nextRefreshMs) {
                return;
            }
        }
        usleep(500000);
    }
}

// ADDRESS: FIRMWAREEXE 0x000b5a10
// SYMBOL: _ZN12SerialObject17setTemperatureStrE7QString
void SerialObject::setTemperatureStr(QString str)
{
    QMutexLocker locker(&m_temperatureMutex);
    m_temperatureStr = str;
}

// ADDRESS: FIRMWAREEXE 0x000b78c0
// SYMBOL: _ZN12SerialObject16loadPowerCfgFileEv
void SerialObject::loadPowerCfgFile()
{
    QMutexLocker locker(&m_powerCfgMutex);
    PowerSavingModeFile().getPowerSavingMode(m_powerCfg);
    m_powerStr = m_powerCfg.m_str;
}

// ADDRESS: FIRMWAREEXE 0x000bb3a0
// SYMBOL: _ZN12SerialObject27doCalibrationBeforePrintingEv
void SerialObject::doCalibrationBeforePrinting()
{
    sendGcodeCmd("cmd1", true, APIType_Default, false, false);
    sendGcodeCmd("cmd2", true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x000bda50
// SYMBOL: _ZN12SerialObject12pausePrintDoEv
void SerialObject::pausePrintDo()
{
    setRightNozzleTemp(0);
    sendGcodeCmd("cmd1", true, APIType_Default, false, false);
    sendGcodeCmd("cmd2", true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x001d5964
// SYMBOL: _ZN14HttpCmdManager14getRequestInfoERSsS0_S0_
bool HttpCmdManager::getRequestInfo(std::string &a, std::string &b, std::string &c)
{
    QMutexLocker locker(&m_mutex);
    a = m_s24;
    b = m_s28;
    c = m_s2c;
    return !a.empty() && !b.empty();
}

// ADDRESS: FIRMWAREEXE 0x001ded40
// SYMBOL: _ZN19GlobalDomainManager13setDeviceInfoERKSsS1_S1_
void GlobalDomainManager::setDeviceInfo(const std::string &a, const std::string &b, const std::string &c)
{
    QMutexLocker locker(&m_mutex);
    m_deviceId = a;
    m_deviceType = b;
    m_checkCode = c;
}

std::string _b11_qba_pad(QString s)
{
    return s.toStdString();
}

// AppClient::getHlsStreamAddress (0x001b1dbc) is defined in
// ff_batch8_ui_dialogs.cpp; not redefined here to avoid a duplicate
// ADDRESS definition.
