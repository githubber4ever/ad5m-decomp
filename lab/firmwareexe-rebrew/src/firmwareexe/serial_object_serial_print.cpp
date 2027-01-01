#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_serial_print_rodata_anchor() { return __func__; }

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

class AppClient {
public:
    std::string getJobId();
    std::string getPrintThumUrl();
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad00[0x144 - sizeof(QWidget)];
    AppClient *m_appClient; // +0x144
    QString getPrintFileName();
};

struct VirtualSdcardInfo {
    bool paused;
    bool active;
    std::string state;
    float progress;
    int fileSize;
    int filePosition;
};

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
    uint8_t pad0c[0x18 - 0x0c];
    bool m_b18;                     // +0x18
    uint8_t pad19[0x20 - 0x19];
    int m_i20;                      // +0x20
    uint8_t pad24[0x3c - 0x24];
    QMutex m_printingMutex;         // +0x3c
    uint8_t pad40[0x50 - 0x40];
    int m_i50;                      // +0x50
    uint8_t pad54[0x71 - 0x54];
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
    uint8_t pad174[0x1b4 - 0x174];
    bool m_isCompletePrint;         // +0x1b4

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void savePowerCfgFile();
    void getVSInfoFilament(VirtualSdcardInfo &info);
    void waitArriveTemperature(bool b1, bool b2, bool b3);
    void printGcodeLoaded();
    void printPause();
    int getNozzleRightTargetTemp();
    int getBedTargetTemp();
    void pausePrintDo();
    void printPauseFinish();
    void printResume();
    void resumePrintPreHeating();
    void printResumeFinish(bool ok);
    void powerSavingParamClear();
    void closeLoopFan();
    void initPrinterFan();
    int getRecoveryPrintSeekFromFile(QString fileName, int savedPosition);
    int getRecoveryPrintSeek(QString fileName);
    void coolRightFanValue(float value);
    void chamberFanValue(float value);
    void readM25();
    void deletePrinterData();
    void sendPrintPersent(float progress, bool flag);
    void printCompleted();
    void printCancel();
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void printStartSendGcode();
    void printHappendError();
    void serialPrint(QString path, bool isRecovery);
};

// Draft for 0x000c62e4 (_ZN12SerialObject11serialPrintE7QStringb)
void SerialObject::serialPrint(QString path, bool isRecovery)
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_powerCfg.s3 = QString::fromStdString(MainWindow::instMainWindow->m_appClient->getJobId());
    m_powerCfg.s4 = QString::fromStdString(MainWindow::instMainWindow->m_appClient->getPrintThumUrl());
    m_powerCfg.i9 = m_i50;
    savePowerCfgFile();

    qDebug() << __FUNCTION__ << " path: " << path << " isRecovery: " << (isRecovery ? "true" : "false");
    m_b18 = false;
    sendGcodeCmd("G92 E0");
    m_printingMutex.lock();
    m_isPrinting = true;
    m_printingMutex.unlock();
    m_i20 = 0;

    sendGcodeCmd("CLEAR_PAUSE");
    sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1");

    int seekNumber = 0;
    QString fileExt = path.split("/").last().split(QChar('.')).last().trimmed();
    if (fileExt == "gx") {
        QFile headerFile(path);
        headerFile.open(QIODevice::ReadOnly);
        GXFileHeader header;
        if (headerFile.read(reinterpret_cast<char *>(&header), sizeof(header)) >= static_cast<qint64>(sizeof(header))) {
            seekNumber = header.gcodeStart;
        }
        headerFile.close();
    }

    if (isRecovery) {
        if (m_powerCfg.i10 > 0) {
            seekNumber = getRecoveryPrintSeekFromFile(path, m_powerCfg.i10);
        } else {
            seekNumber = getRecoveryPrintSeek(path);
        }
        qDebug() << __FUNCTION__ << "recovery seekNumber:" << seekNumber;
        sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000");
        sendGcodeCmd(QString("SET_FAN_SPEED FAN=chamber_fan SPEED=") + m_powerCfg.chamberFan);
        sendGcodeCmd(QString("M106 S") + m_powerCfg.coolRightFan + " T0");
        chamberFanValue(m_powerCfg.chamberFan.toFloat());
        coolRightFanValue(m_powerCfg.coolRightFan.toFloat());
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;

        setRightNozzleTemp(static_cast<int>(m_powerCfg.i1));
        setPlatformHeat(static_cast<int>(m_powerCfg.i2));
        waitArriveTemperature(true, true, false);

        sendGcodeCmd("G90");
        sendGcodeCmd("M114");
        QString m114Z = ParseXYZEFField(m_s164, "Z:");
        qDebug() << __FUNCTION__ << "M114: " << m114Z;

        double targetZ = m_recoveryZ.toDouble();
        double firstMoveZ = targetZ + 10.0;
        sendGcodeCmd(QString("G1 Z") + QString::number(firstMoveZ, 'f', 2) + " F800");
        qDebug() << __FUNCTION__ << "recovery first move z: " << firstMoveZ;

        sendGcodeCmd(QString("G92 E") + m_s168);
        sendGcodeCmd(QString("G1 E") + m_s168 + " F300");

        double rx = m_s15c.toDouble();
        double ry = m_s160.toDouble();
        sendGcodeCmd(QString("G1 X") + QString::number(rx, 'f', 3) + " Y" + QString::number(ry, 'f', 3) + " F12000");
        qDebug() << __FUNCTION__ << "recovery first move x/y: " << rx << ry;
        sendGcodeCmd(QString("G1 Z") + QString::number(targetZ, 'f', 2) + " F900");

        QString speedCmd = QString("M220 S") + QString::number(m_powerCfg.speedPrinting);
        qDebug() << __FUNCTION__ << "recovery speedCmd: " << speedCmd;
        sendGcodeCmd(speedCmd);
    } else {
        printStartSendGcode();
    }

    qDebug() << __FUNCTION__ << "seekNumber: " << seekNumber;
    QString relPath = path;
    relPath.replace("/data/", "");
    sendGcodeCmd("M21");
    sendGcodeCmd(QString("M23 /") + relPath);
    if (seekNumber > 0) {
        sendGcodeCmd(QString("M26 S") + QString::number(seekNumber));
    }
    sendGcodeCmd("M24");
    printGcodeLoaded();

    bool wasPaused = false;
    while (!m_stopBuild) {
        VirtualSdcardInfo info;
        getVSInfoFilament(info);
        if (m_buildPaused && !wasPaused) {
            qDebug() << __FUNCTION__ << "M25 will paused";
            printPause();
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000");
            sendGcodeCmd("M400");
            sendGcodeCmd("M25");
            sendGcodeCmd("SAVE_GCODE_STATE NAME=PAUSE_state");
            int nozzleTemp = getNozzleRightTargetTemp();
            int bedTemp = getBedTargetTemp();
            qDebug() << __FUNCTION__ << " Pause pos " << "z:" << m_s164;
            sendGcodeCmd("G1 X108 Y108 F3000");
            pausePrintDo();
            printPauseFinish();
            readM25();
            wasPaused = true;
            qDebug() << __FUNCTION__ << "resume heat nozzle/bed pause get: " << nozzleTemp << bedTemp;
        } else if (!m_buildPaused && wasPaused) {
            printResume();
            qDebug() << __FUNCTION__ << "resume heat nozzle/bed cfg: " << m_powerCfg.i1 << m_powerCfg.i2;
            resumePrintPreHeating();
            waitArriveTemperature(true, true, false);
            sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600");
            sendGcodeCmd("RESTORE_GCODE_STATE NAME=PAUSE_state MOVE=1");
            sendGcodeCmd("M24");
            printResumeFinish(true);
            wasPaused = false;
        }
        if (info.state == "paused") {
            sleep(1);
            continue;
        }
        if (info.state == "cancelled") {
            break;
        }
        usleep(200000);
    }

    if (m_stopBuild) {
        sendGcodeCmd("CANCEL_PRINT");
        printCancel();
    } else {
        printCompleted();
    }

    sendGcodeCmd("M400");
    sendGcodeCmd("G1 X100 Y100 F12000");
    sendGcodeCmd("BED_MESH_CLEAR");
    sendGcodeCmd("SDCARD_RESET_FILE");
    sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0");
    sendGcodeCmd("SET_GCODE_OFFSET Z=0 MOVE=1");
    sendGcodeCmd("M220 S100");
    sendGcodeCmd("M82");
    closeLoopFan();
    initPrinterFan();
    powerSavingParamClear();
    savePowerCfgFile();
    deletePrinterData();

    system("echo 3 > /proc/sys/vm/drop_caches");
    system("dmesg > /data/logFiles/dmesg.complete.log");
    system("cp /proc/meminfo /data/logFiles/meminfo.complete.log");
    sync();

    qDebug() << __FUNCTION__ << "m_isCompletePrint: " << (m_isCompletePrint ? "ON" : "OFF");
    m_printingMutex.lock();
    m_isPrinting = false;
    m_printingMutex.unlock();
    getConfigFile()->configFile()->getGuideStatus();
}
