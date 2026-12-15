#ifndef REBREW_SCAFFOLD_SERIALOBJECT_H
#define REBREW_SCAFFOLD_SERIALOBJECT_H

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QMutex>
#include <pthread.h>
#include <stdint.h>
#include <string>

enum APIType { APIType_Default = 0 }; // canonical serial_object.cpp/ff_batch11_serial_app.cpp

class ClientAPI;
class QFile;
struct GXFileHeader;
// 20B, m_vsInfo +0x1b4..0x1c8 (canonical serial_object.cpp
// setVSInfoFilament @0xb6628 / getVSInfoFilament @0xb6670:
// b0/b1 bools, name std::string, f8 float, i12/i16 ints).
struct VirtualSdcardInfo {
    bool b0;                 // +0x00
    bool b1;                 // +0x01
    uint8_t pad_02[2];       // +0x02..0x04
    std::string name;        // +0x04 (4B ARM32 std::string rep)
    float f8;                // +0x08
    int i12;                 // +0x0c
    int i16;                 // +0x10
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d820c) & vtable (_ZTV @ 0x003d8218)
class SerialObject : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d7bc0, super=QObject)
public:
    // _ZN12SerialObject5m_devE @0x6a19c0 4B .bss sec26 GLOBAL OBJECT:
    // static QString (one rep pointer on ARM32 Qt4), not a pointer
    // (serial_object.cpp/ff_batch11_moreinfo.cpp canonical).
    static QString m_dev;
    static const QMetaObject staticMetaObject; // _ZN12SerialObject16staticMetaObjectE @0x3d7bc0 16B .rodata
    static const void *const staticMetaObjectExtraData[2]; // _ZN12SerialObject25staticMetaObjectExtraDataE @0x3d8250 8B .rodata sec15 {0,qt_static_metacall@0x268fad} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    // Verified layout (canonical serial_object.cpp; offsets
    // evidenced per-member there, sizeof 0x1e4):
    QMutex m_recoveryMutex;         // +0x08
    uint8_t pad0b[0x0d];
    bool m_canPoweroff;             // +0x19
    uint8_t pad1a[0x0e];            // +0x1a..0x28
    QMutex m_temperatureMutex;      // +0x28
    QMutex m_mutex;                 // +0x2c
    uint8_t pad1b2[0x04];           // +0x30..0x34
    QMutex m_e0Mutex;               // +0x34
    QMutex m_homedMutex;            // +0x38
    QMutex m_printingMutex;         // +0x3c
    QMutex m_filamentLenMutex;      // +0x40
    QString m_temperatureStr;       // +0x44
    uint8_t pad1c2[0x04];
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
    bool m_buildPaused;             // +0x72
    uint8_t pad2[0x01];
    bool m_sendG28Status;           // +0x74
    bool m_saveConfig;              // +0x75
    bool m_connectFlashPrint;       // +0x76
    bool m_isPrinting;              // +0x77
    uint8_t pad3[0x01];
    bool m_e0Filament;              // +0x79
    bool m_rightFilamentDetect;     // +0x7a
    uint8_t pad3b[0x01];
    bool m_coolLeftFanEnabled;      // +0x7c
    bool m_coolRightFanEnabled;     // +0x7d
    bool m_chamberFanEnabled;       // +0x7e
    bool m_clearFanEnabled;         // +0x7f
    float m_coolRightFanValue;      // +0x80
    QMutex m_coolRightFanMutex;     // +0x84
    int m_realPrintSpeed;           // +0x88
    QMutex m_realPrintSpeedMutex;   // +0x8c
    uint8_t pad3c[0x24];            // +0x90..0xb4
    uint8_t padPower0a[0x1c];       // +0xb4..0xd0
    int m_speedPrinting;            // +0xd0
    uint8_t padPower0b[0x18];       // +0xd4..0xec
    QString m_powerCfgCoolLeftFan;  // +0xec
    QString m_coolRightFan;         // +0xf0
    QString m_chamberFan;           // +0xf4
    QString m_powerCfgClearFan;     // +0xf8
    QString m_zAdjustPrinting;      // +0xfc
    uint8_t padPower1[0x1c];        // +0x100..0x11c
    QString m_powerCfgStr;          // +0x11c
    QMutex m_powerCfgMutex;         // +0x120
    QString m_powerStr;             // +0x124
    uint8_t pad4[0x18];             // +0x128..0x140
    int m_printFileTemperature;     // +0x140
    uint8_t pad5a[0x30];            // +0x144..0x174
    bool m_flagSpeed;               // +0x174
    bool m_flagZ;                   // +0x175
    bool m_pad176;                  // +0x176
    bool m_flagRightCoolFan;        // +0x177
    bool m_flagChamberFan;          // +0x178
    uint8_t pad5b2[0x1f];           // +0x179..0x198
    int m_nozzleRightRealTemp;      // +0x198
    int m_nozzleRightTargetTemp;    // +0x19c
    int m_bedRealTemp;              // +0x1a0
    int m_bedTargetTemp;            // +0x1a4
    int m_weightValue;              // +0x1a8
    int m_tvocValue;                // +0x1ac
    bool m_homedStatus;             // +0x1b0
    uint8_t pad5b[0x03];
    VirtualSdcardInfo m_vsInfo;     // +0x1b4 (20B)
    QMutex m_vsMutex;               // +0x1c8
    uint8_t pad5c[0x14];            // +0x1cc..0x1e0
    float m_layerHeight;            // +0x1e0
    SerialObject(); // _ZN12SerialObjectC1Ev/C2Ev @0x000b81b8
    virtual ~SerialObject(); // _ZN12SerialObjectD1Ev/D2Ev @0x000b8968, D0 @0x000b8b60
    static SerialObject *getInstance(const QString &dev, int id); // _ZN12SerialObject11getInstanceERK7QStringi @0x000b8d60
    void slot_bedMeshInfo(QString info); // @0x000b5500 (serial_object.cpp)
    void setShutDown(); // @0x000b5504
    void setChamberFanControl(float val); // @0x000b5508 (ff_batch11_serial_app.cpp)
    void setCoolLeftFanControl(float val); // @0x000b5598
    void setCoolRightFanControl(float val); // @0x000b5628
    void setClearFanControl(bool enable); // @0x000b56b8
    void setttingClearFan(bool enable); // @0x000b5744 (stock spelling)
    void stopBuild(); // @0x000b57dc
    void sendG28Status(bool status); // @0x000b57e4
    void closeRealPthread(); // @0x000b57ec
    void startRecvPthread(); // @0x000b580c
    void doApiAsyncRecv(); // @0x000b5814
    void setRecvId(int id); // @0x000b5818
    int getRecvId(); // @0x000b5834
    void setRightFilamentDetect(bool enable); // @0x000b5850
    void setSaveConfig(bool enable); // @0x000b5858
    void setConnectFlashPrint(bool connected); // @0x000b5860
    void setE0Filament(bool enable); // @0x000b5868
    bool getE0Filament(); // @0x000b59f4
    void setTemperatureStr(QString str); // @0x000b5a10
    int getNozzleRightRealTemp(); // @0x000b5ab0 (ff_batch11_serial_app.cpp)
    int getNozzleRightTargetTemp(); // @0x000b5b34
    int getWeightValue(); // @0x000b5bb8
    int getTvocValue(); // @0x000b5c3c
    int getBedRealTemp(); // @0x000b5cc0
    int getBedTargetTemp(); // @0x000b5d44
    QString getTemperatureStr(); // @0x000b5dc8 (ff_batch11_moreinfo.cpp decl)
    void setAsynGcodeAdjustSpeed(QString val); // @0x000b6478
    void setAsynGcodeAdjustZ(QString val); // @0x000b64cc
    void setAsynGcodeAdjustRightCoolFan(QString a, QString b); // @0x000b6520
    void setAsynGcodeAdjustChamberFan(QString a, QString b); // @0x000b6584
    void setIsPrinting(bool printing); // @0x000b65e8
    bool isPrinting(); // @0x000b6608
    void setCanPoweroff(bool enable); // @0x000b6624
    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s); // @0x000b6628
    void getVSInfoFilament(VirtualSdcardInfo &out); // @0x000b6670
    void setCurrentPrintFilamentLength(float len); // @0x000b66b4
    float getCurrentPrintFilamentLength(); // @0x000b66d0
    // TU provenance (consolidation, re-verified 2026-12-15): STT_FILE
    // SerialObject.cpp -> serialobject.cpp, all -O2 (31 movable + 36
    // already-home per cpp_elf_import.py consolidate); already-home
    // bodies stay in serial_object.cpp, movable in
    // ff_batch11_serial_app.cpp/ff_batch11_qt_core.cpp/ff_batch7_app.cpp
    // et al. until .cpp rehome preserves qualified names (see
    // ff_batch7_app.cpp). moc_SerialObject/moc_serial_object stay
    // separate. No move taken.
    void setHomedStatus(std::string status); // @0x000b66ec (ff_batch7_app.cpp bound)
    bool getHomedStatus(); // @0x000b672c
    void apiClientClose(); // @0x000b6748
    void apiClientOpen(); // @0x000b6750
    void hostHappendError(); // @0x000b6758 (stock spelling)
    void checkResponseError(QString info); // @0x000b6760
    void setRecoveryPrintSize(int size); // @0x000b76ac
    int getRecoveryPrintSize(); // @0x000b76c8
    void waitArriveTemperature(bool a, bool b, bool c); // @0x000b76e4
    void setCoolRightFanValue(float val); // @0x000b7840
    float getCoolRightFanValue(); // @0x000b7860
    void setRealPrintSpeed(int speed); // @0x000b787c
    int getRealPrintSpeed(); // @0x000b789c
    void printFileTemperature(int temp); // @0x000b78b8
    void loadPowerCfgFile(); // @0x000b78c0
    void savePowerCfgFile(); // @0x000b796c
    void setzAdjustPrinting(QString val); // @0x000b7c38
    void setSpeedPrinting(int speed); // @0x000b7c4c
    void getRecoveryExcludeObjects(); // @0x000b7c54 (return unevidenced in canonical TUs; decl-only)
    void clearRecoveryExcludeObjects(); // @0x000b7eb0
    void powerSavingParamClear(); // @0x000b7fbc
    void clientOpen(); // @0x000b8b74
    void serialClose(); // @0x000b8eb8
    void serialOpen(const QString &dev); // @0x000b9080
    void startM105(); // @0x000b93f0
    void startPrintPthread(QString file, bool b1, bool b2, int n); // @0x000b96e4
    void testReadPrint(QString file, bool flag); // @0x000b9ad4
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3); // @0x000ba024 (serial_object.cpp)
    void initPrinterFan(); // @0x000bb17c
    void doCalibrationBeforePrinting(); // @0x000bb3a0
    void doDelayCmd(QString cmd); // @0x000bb474 (ff_batch11_serial_app.cpp)
    void setLeftNozzleTemp(int temp); // @0x000bb4e8
    QString cmdProbeCalibration(); // @0x000bb7f0 (ff_batch11_serial_app.cpp)
    QString cmdBedCalibration(); // @0x000bb860
    QString cmdShaperCalibration(); // @0x000bb8d0
    void cmdPidCalibration(); // @0x000bb940
    void checkLevelPinStatus(); // _ZN12SerialObject19checkLevelPinStatusEv @0x000bb9c0 (void; bool spelling in ff_batch10_ui_core.cpp is a phantom -- see ff_batch9_final_o2.cpp)
    void openExternalLoopFan(); // @0x000bbc28
    void openInternalLoopFan(); // @0x000bbdd4
    void closeLoopFan(); // @0x000bbf80
    void homeManager(bool a, bool b, bool c); // @0x000bc12c
    void initPrint(bool flag); // @0x000bcf2c
    void hostHeartCheckTemperature(); // @0x000bd3f0
    void setRightNozzleTemp(int temp); // @0x000bd6d4
    void setNozzleHeat(int temp); // @0x000bda4c
    void pausePrintDo(); // @0x000bda50 (ff_batch11_serial_app.cpp)
    void setPlatformHeat(int temp); // @0x000bdb28
    void resumePrintPreHeating(); // @0x000bde10
    void doQueryResponse(QString resp); // @0x000be024
    void doApiResponse(QString resp); // @0x000bef98
    void seekNumOfRowsOfFile(QFile &file, GXFileHeader *hdr, bool flag); // @0x000bf5dc (return unevidenced; decl-only)
    void openPrintFan(QString name); // @0x000c0a44
    void closePrintFan(QString name); // @0x000c12d0
    void setRecoveryExcludeObjects(const QString &name); // @0x000c1788
    void resumeBuild(); // @0x000c1d10
    void pauseBuild(); // @0x000c1eac
    void setLayerHeight(float val); // @0x000c2048
    void connectRecv(); // @0x000c21f8
    void deletePrinterData(); // @0x000c23f4
    void getRecoveryPrintSeekFromFile(QString file, int n); // @0x000c2648 (decl-only)
    void getRecoveryPrintSeek(QString file); // @0x000c44a0 (decl-only)
    void serialPrint(QString cmd, bool flag); // @0x000c62e4 (decl-only)
    void printNow(); // @0x000c8ce8
    void printFile(const QString &file, bool flag); // @0x000c9054 (decl-only)
    void sendPrintPersent(float pct, bool flag); // @0x00268dd0
    void showSerialError(QString a, QString b, bool flag); // @0x00268dfc
    void printCancel(); // @0x00268e28
    void printStartSendGcode(); // @0x00268e38
    void printGcodeLoaded(); // @0x00268e48
    void printCompleted(); // @0x00268e58
    void printHappendError(); // @0x00268e68
    void printPause(); // @0x00268e78
    void printPauseFinish(); // @0x00268e88
    void printResume(); // @0x00268e98
    void printResumeFinish(bool flag); // @0x00268ea8
    void printRightExtruder(); // @0x00268ed0
    void printLeftExtruder(); // @0x00268ee0
    void printRealLayer(int n); // @0x00268ef0
    void printRealSpeed(int n); // @0x00268f14
    void bedMeshInfo(QString info); // @0x00268f38
    void filamentTotal(float total); // @0x00268f58
    void powerOff(); // @0x00268f7c
    void getPaValue(QString a, QString b); // @0x00268f8c
    void coolLeftFanValue(float val); // @0x00269598
    void coolRightFanValue(float val); // @0x002695bc
    void chamberFanValue(float val); // @0x002695e0
    void clearFanValue(float val); // @0x00269604 (moc_serial_object.cpp)
    void sigApiResponse(QString resp); // @0x00269628
    void sigQueryResponse(QString resp); // @0x00269648
    void readM25(); // @0x00269668
    void sigDelayCmd(QString cmd); // @0x00269678
    void openRecoveryProgressDialog(int n); // @0x00269698
    void closeRecoveryProgressDialog(); // @0x002696bc
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x00268fac
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sendPrintPersent(float,bool)
    //   signal: showSerialError(QString,QString,bool)
    //   signal: printCancel()
    //   signal: printStartSendGcode()
    //   signal: printGcodeLoaded()
    //   signal: printCompleted()
    //   signal: printHappendError()
    //   signal: printPause()
    //   signal: printPauseFinish()
    //   signal: printResume()
    //   signal: printResumeFinish(bool)
    //   signal: printRightExtruder()
    //   signal: printLeftExtruder()
    //   signal: printRealLayer(int)
    //   signal: printRealSpeed(int)
    //   signal: bedMeshInfo(QString)
    //   signal: filamentTotal(float)
    //   signal: powerOff()
    //   signal: getPaValue(QString,QString)
    //   signal: coolLeftFanValue(float)
    //   signal: coolRightFanValue(float)
    //   signal: chamberFanValue(float)
    //   signal: clearFanValue(float)
    //   signal: sigApiResponse(QString)
    //   signal: sigQueryResponse(QString)
    //   signal: readM25()
    //   signal: sigDelayCmd(QString)
    //   signal: openRecoveryProgressDialog(int)
    //   signal: closeRecoveryProgressDialog()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   slot_bedMeshInfo(QString)
    //   slot:   hostHappendError()
    //   slot:   doApiResponse(QString)
    //   slot:   doQueryResponse(QString)
    //   slot:   doDelayCmd(QString)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268dbc: SerialObject::metaObject() const
    // slot[ 1] @ 0x002696cc: SerialObject::qt_metacast(char const*)
    // slot[ 2] @ 0x002696f8: SerialObject::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000b8968: SerialObject::~SerialObject()
    // slot[ 4] @ 0x000b8b60: SerialObject::~SerialObject()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x000b5500 (2 B) _ZN12SerialObject16slot_bedMeshInfoE7QString
    //   SerialObject::slot_bedMeshInfo(QString);
    // 0x000b5504 (2 B) _ZN12SerialObject11setShutDownEv
    //   SerialObject::setShutDown();
    // 0x000b5508 (144 B) _ZN12SerialObject20setChamberFanControlEf
    //   SerialObject::setChamberFanControl(float);
    // 0x000b5598 (144 B) _ZN12SerialObject21setCoolLeftFanControlEf
    //   SerialObject::setCoolLeftFanControl(float);
    // 0x000b5628 (144 B) _ZN12SerialObject22setCoolRightFanControlEf
    //   SerialObject::setCoolRightFanControl(float);
    // 0x000b56b8 (140 B) _ZN12SerialObject18setClearFanControlEb
    //   SerialObject::setClearFanControl(bool);
    // 0x000b5744 (150 B) _ZN12SerialObject16setttingClearFanEb
    //   SerialObject::setttingClearFan(bool);
    // 0x000b57dc (8 B) _ZN12SerialObject9stopBuildEv
    //   SerialObject::stopBuild();
    // 0x000b57e4 (6 B) _ZN12SerialObject13sendG28StatusEb
    //   SerialObject::sendG28Status(bool);
    // 0x000b57ec (30 B) _ZN12SerialObject16closeRealPthreadEv
    //   SerialObject::closeRealPthread();
    // 0x000b580c (2 B) _ZN12SerialObject16startRecvPthreadEv
    //   SerialObject::startRecvPthread();
    // 0x000b5814 (2 B) _ZN12SerialObject14doApiAsyncRecvEv
    //   SerialObject::doApiAsyncRecv();
    // 0x000b5818 (28 B) _ZN12SerialObject9setRecvIdEi
    //   SerialObject::setRecvId(int);
    // 0x000b5834 (26 B) _ZN12SerialObject9getRecvIdEv
    //   SerialObject::getRecvId();
    // 0x000b5850 (6 B) _ZN12SerialObject22setRightFilamentDetectEb
    //   SerialObject::setRightFilamentDetect(bool);
    // 0x000b5858 (6 B) _ZN12SerialObject13setSaveConfigEb
    //   SerialObject::setSaveConfig(bool);
    // 0x000b5860 (6 B) _ZN12SerialObject20setConnectFlashPrintEb
    //   SerialObject::setConnectFlashPrint(bool);
    // 0x000b5868 (394 B) _ZN12SerialObject13setE0FilamentEb
    //   SerialObject::setE0Filament(bool);
    // 0x000b59f4 (28 B) _ZN12SerialObject13getE0FilamentEv
    //   SerialObject::getE0Filament();
    // 0x000b5a10 (158 B) _ZN12SerialObject17setTemperatureStrE7QString
    //   SerialObject::setTemperatureStr(QString);
    // 0x000b5ab0 (130 B) _ZN12SerialObject22getNozzleRightRealTempEv
    //   SerialObject::getNozzleRightRealTemp();
    // 0x000b5b34 (130 B) _ZN12SerialObject24getNozzleRightTargetTempEv
    //   SerialObject::getNozzleRightTargetTemp();
    // 0x000b5bb8 (130 B) _ZN12SerialObject14getWeightValueEv
    //   SerialObject::getWeightValue();
    // 0x000b5c3c (130 B) _ZN12SerialObject12getTvocValueEv
    //   SerialObject::getTvocValue();
    // 0x000b5cc0 (130 B) _ZN12SerialObject14getBedRealTempEv
    //   SerialObject::getBedRealTemp();
    // 0x000b5d44 (130 B) _ZN12SerialObject16getBedTargetTempEv
    //   SerialObject::getBedTargetTemp();
    // 0x000b5dc8 (1712 B) _ZN12SerialObject17getTemperatureStrEv
    //   SerialObject::getTemperatureStr();
    // 0x000b6478 (84 B) _ZN12SerialObject23setAsynGcodeAdjustSpeedE7QString
    //   SerialObject::setAsynGcodeAdjustSpeed(QString);
    // 0x000b64cc (84 B) _ZN12SerialObject19setAsynGcodeAdjustZE7QString
    //   SerialObject::setAsynGcodeAdjustZ(QString);
    // 0x000b6520 (98 B) _ZN12SerialObject30setAsynGcodeAdjustRightCoolFanE7QStringS0_
    //   SerialObject::setAsynGcodeAdjustRightCoolFan(QString, QString);
    // 0x000b6584 (98 B) _ZN12SerialObject28setAsynGcodeAdjustChamberFanE7QStringS0_
    //   SerialObject::setAsynGcodeAdjustChamberFan(QString, QString);
    // 0x000b65e8 (30 B) _ZN12SerialObject13setIsPrintingEb
    //   SerialObject::setIsPrinting(bool);
    // 0x000b6608 (28 B) _ZN12SerialObject10isPrintingEv
    //   SerialObject::isPrinting();
    // 0x000b6624 (4 B) _ZN12SerialObject14setCanPoweroffEb
    //   SerialObject::setCanPoweroff(bool);
    // 0x000b6628 (72 B) _ZN12SerialObject17setVSInfoFilamentEbbfiiSs
    //   SerialObject::setVSInfoFilament(bool, bool, float, int, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x000b6670 (66 B) _ZN12SerialObject17getVSInfoFilamentER17VirtualSdcardInfo
    //   SerialObject::getVSInfoFilament(VirtualSdcardInfo&);
    // 0x000b66b4 (28 B) _ZN12SerialObject29setCurrentPrintFilamentLengthEf
    //   SerialObject::setCurrentPrintFilamentLength(float);
    // 0x000b66d0 (26 B) _ZN12SerialObject29getCurrentPrintFilamentLengthEv
    //   SerialObject::getCurrentPrintFilamentLength();
    // 0x000b66ec (64 B) _ZN12SerialObject14setHomedStatusESs
    //   SerialObject::setHomedStatus(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x000b672c (28 B) _ZN12SerialObject14getHomedStatusEv
    //   SerialObject::getHomedStatus();
    // 0x000b6748 (6 B) _ZN12SerialObject14apiClientCloseEv
    //   SerialObject::apiClientClose();
    // 0x000b6750 (6 B) _ZN12SerialObject13apiClientOpenEv
    //   SerialObject::apiClientOpen();
    // 0x000b6758 (8 B) _ZN12SerialObject16hostHappendErrorEv
    //   SerialObject::hostHappendError();
    // 0x000b6760 (3914 B) _ZN12SerialObject18checkResponseErrorE7QString
    //   SerialObject::checkResponseError(QString);
    // 0x000b76ac (28 B) _ZN12SerialObject20setRecoveryPrintSizeEi
    //   SerialObject::setRecoveryPrintSize(int);
    // 0x000b76c8 (26 B) _ZN12SerialObject20getRecoveryPrintSizeEv
    //   SerialObject::getRecoveryPrintSize();
    // 0x000b76e4 (346 B) _ZN12SerialObject21waitArriveTemperatureEbbb
    //   SerialObject::waitArriveTemperature(bool, bool, bool);
    // 0x000b7840 (30 B) _ZN12SerialObject20setCoolRightFanValueEf
    //   SerialObject::setCoolRightFanValue(float);
    // 0x000b7860 (28 B) _ZN12SerialObject20getCoolRightFanValueEv
    //   SerialObject::getCoolRightFanValue();
    // 0x000b787c (30 B) _ZN12SerialObject17setRealPrintSpeedEi
    //   SerialObject::setRealPrintSpeed(int);
    // 0x000b789c (28 B) _ZN12SerialObject17getRealPrintSpeedEv
    //   SerialObject::getRealPrintSpeed();
    // 0x000b78b8 (6 B) _ZN12SerialObject20printFileTemperatureEi
    //   SerialObject::printFileTemperature(int);
    // 0x000b78c0 (172 B) _ZN12SerialObject16loadPowerCfgFileEv
    //   SerialObject::loadPowerCfgFile();
    // 0x000b796c (714 B) _ZN12SerialObject16savePowerCfgFileEv
    //   SerialObject::savePowerCfgFile();
    // 0x000b7c38 (20 B) _ZN12SerialObject18setzAdjustPrintingE7QString
    //   SerialObject::setzAdjustPrinting(QString);
    // 0x000b7c4c (8 B) _ZN12SerialObject16setSpeedPrintingEi
    //   SerialObject::setSpeedPrinting(int);
    // 0x000b7c54 (602 B) _ZN12SerialObject25getRecoveryExcludeObjectsEv
    //   SerialObject::getRecoveryExcludeObjects();
    // 0x000b7eb0 (266 B) _ZN12SerialObject27clearRecoveryExcludeObjectsEv
    //   SerialObject::clearRecoveryExcludeObjects();
    // 0x000b7fbc (508 B) _ZN12SerialObject21powerSavingParamClearEv
    //   SerialObject::powerSavingParamClear();
    // 0x000b81b8 (1968 B) _ZN12SerialObjectC1Ev
    //   SerialObject::SerialObject();
    // 0x000b81b8 (1968 B) _ZN12SerialObjectC2Ev
    //   SerialObject::SerialObject();
    // 0x000b8968 (504 B) _ZN12SerialObjectD2Ev
    //   SerialObject::~SerialObject();
    // 0x000b8968 (504 B) _ZN12SerialObjectD1Ev
    //   SerialObject::~SerialObject();
    // 0x000b8b60 (18 B) _ZN12SerialObjectD0Ev
    //   SerialObject::~SerialObject();
    // 0x000b8b74 (490 B) _ZN12SerialObject10clientOpenEv
    //   SerialObject::clientOpen();
    // 0x000b8d60 (344 B) _ZN12SerialObject11getInstanceERK7QStringi
    //   SerialObject::getInstance(QString const&, int);
    // 0x000b8eb8 (456 B) _ZN12SerialObject11serialCloseEv
    //   SerialObject::serialClose();
    // 0x000b9080 (880 B) _ZN12SerialObject10serialOpenERK7QString
    //   SerialObject::serialOpen(QString const&);
    // 0x000b93f0 (756 B) _ZN12SerialObject9startM105Ev
    //   SerialObject::startM105();
    // 0x000b96e4 (1008 B) _ZN12SerialObject17startPrintPthreadE7QStringbbi
    //   SerialObject::startPrintPthread(QString, bool, bool, int);
    // 0x000b9ad4 (1360 B) _ZN12SerialObject13testReadPrintE7QStringb
    //   SerialObject::testReadPrint(QString, bool);
    // 0x000ba024 (4440 B) _ZN12SerialObject12sendGcodeCmdE7QStringb7APITypebb
    //   SerialObject::sendGcodeCmd(QString, bool, APIType, bool, bool);
    // 0x000bb17c (546 B) _ZN12SerialObject14initPrinterFanEv
    //   SerialObject::initPrinterFan();
    // 0x000bb3a0 (210 B) _ZN12SerialObject27doCalibrationBeforePrintingEv
    //   SerialObject::doCalibrationBeforePrinting();
    // 0x000bb474 (116 B) _ZN12SerialObject10doDelayCmdE7QString
    //   SerialObject::doDelayCmd(QString);
    // 0x000bb4e8 (774 B) _ZN12SerialObject17setLeftNozzleTempEi
    //   SerialObject::setLeftNozzleTemp(int);
    // 0x000bb7f0 (112 B) _ZN12SerialObject19cmdProbeCalibrationEv
    //   SerialObject::cmdProbeCalibration();
    // 0x000bb860 (112 B) _ZN12SerialObject17cmdBedCalibrationEv
    //   SerialObject::cmdBedCalibration();
    // 0x000bb8d0 (112 B) _ZN12SerialObject20cmdShaperCalibrationEv
    //   SerialObject::cmdShaperCalibration();
    // 0x000bb940 (126 B) _ZN12SerialObject17cmdPidCalibrationEv
    //   SerialObject::cmdPidCalibration();
    // 0x000bb9c0 (616 B) _ZN12SerialObject19checkLevelPinStatusEv
    //   SerialObject::checkLevelPinStatus();
    // 0x000bbc28 (426 B) _ZN12SerialObject19openExternalLoopFanEv
    //   SerialObject::openExternalLoopFan();
    // 0x000bbdd4 (426 B) _ZN12SerialObject19openInternalLoopFanEv
    //   SerialObject::openInternalLoopFan();
    // 0x000bbf80 (426 B) _ZN12SerialObject12closeLoopFanEv
    //   SerialObject::closeLoopFan();
    // 0x000bc12c (3582 B) _ZN12SerialObject11homeManagerEbbb
    //   SerialObject::homeManager(bool, bool, bool);
    // 0x000bcf2c (1218 B) _ZN12SerialObject9initPrintEb
    //   SerialObject::initPrint(bool);
    // 0x000bd3f0 (672 B) _ZN12SerialObject25hostHeartCheckTemperatureEv
    //   SerialObject::hostHeartCheckTemperature();
    // 0x000bd6d4 (888 B) _ZN12SerialObject18setRightNozzleTempEi
    //   SerialObject::setRightNozzleTemp(int);
    // 0x000bda4c (4 B) _ZN12SerialObject13setNozzleHeatEi
    //   SerialObject::setNozzleHeat(int);
    // 0x000bda50 (216 B) _ZN12SerialObject12pausePrintDoEv
    //   SerialObject::pausePrintDo();
    // 0x000bdb28 (744 B) _ZN12SerialObject15setPlatformHeatEi
    //   SerialObject::setPlatformHeat(int);
    // 0x000bde10 (532 B) _ZN12SerialObject21resumePrintPreHeatingEv
    //   SerialObject::resumePrintPreHeating();
    // 0x000be024 (3956 B) _ZN12SerialObject15doQueryResponseE7QString
    //   SerialObject::doQueryResponse(QString);
    // 0x000bef98 (1604 B) _ZN12SerialObject13doApiResponseE7QString
    //   SerialObject::doApiResponse(QString);
    // 0x000bf5dc (5224 B) _ZN12SerialObject19seekNumOfRowsOfFileER5QFileP12GXFileHeaderb
    //   SerialObject::seekNumOfRowsOfFile(QFile&, GXFileHeader*, bool);
    // 0x000c0a44 (2186 B) _ZN12SerialObject12openPrintFanE7QString
    //   SerialObject::openPrintFan(QString);
    // 0x000c12d0 (1206 B) _ZN12SerialObject13closePrintFanE7QString
    //   SerialObject::closePrintFan(QString);
    // 0x000c1788 (1416 B) _ZN12SerialObject25setRecoveryExcludeObjectsERK7QString
    //   SerialObject::setRecoveryExcludeObjects(QString const&);
    // 0x000c1d10 (412 B) _ZN12SerialObject11resumeBuildEv
    //   SerialObject::resumeBuild();
    // 0x000c1eac (412 B) _ZN12SerialObject10pauseBuildEv
    //   SerialObject::pauseBuild();
    // 0x000c2048 (432 B) _ZN12SerialObject14setLayerHeightEf
    //   SerialObject::setLayerHeight(float);
    // 0x000c21f8 (508 B) _ZN12SerialObject11connectRecvEv
    //   SerialObject::connectRecv();
    // 0x000c23f4 (596 B) _ZN12SerialObject17deletePrinterDataEv
    //   SerialObject::deletePrinterData();
    // 0x000c2648 (7768 B) _ZN12SerialObject28getRecoveryPrintSeekFromFileE7QStringi
    //   SerialObject::getRecoveryPrintSeekFromFile(QString, int);
    // 0x000c44a0 (7746 B) _ZN12SerialObject20getRecoveryPrintSeekE7QString
    //   SerialObject::getRecoveryPrintSeek(QString);
    // 0x000c62e4 (10754 B) _ZN12SerialObject11serialPrintE7QStringb
    //   SerialObject::serialPrint(QString, bool);
    // 0x000c8ce8 (472 B) _ZN12SerialObject8printNowEv
    //   SerialObject::printNow();
    // 0x000c9054 (14346 B) _ZN12SerialObject9printFileERK7QStringb
    //   SerialObject::printFile(QString const&, bool);
    // 0x00268dbc (20 B) _ZNK12SerialObject10metaObjectEv
    //   SerialObject::metaObject() const;
    // 0x00268dd0 (44 B) _ZN12SerialObject16sendPrintPersentEfb
    //   SerialObject::sendPrintPersent(float, bool);
    // 0x00268dfc (42 B) _ZN12SerialObject15showSerialErrorE7QStringS0_b
    //   SerialObject::showSerialError(QString, QString, bool);
    // 0x00268e28 (16 B) _ZN12SerialObject11printCancelEv
    //   SerialObject::printCancel();
    // 0x00268e38 (16 B) _ZN12SerialObject19printStartSendGcodeEv
    //   SerialObject::printStartSendGcode();
    // 0x00268e48 (16 B) _ZN12SerialObject16printGcodeLoadedEv
    //   SerialObject::printGcodeLoaded();
    // 0x00268e58 (16 B) _ZN12SerialObject14printCompletedEv
    //   SerialObject::printCompleted();
    // 0x00268e68 (16 B) _ZN12SerialObject17printHappendErrorEv
    //   SerialObject::printHappendError();
    // 0x00268e78 (16 B) _ZN12SerialObject10printPauseEv
    //   SerialObject::printPause();
    // 0x00268e88 (16 B) _ZN12SerialObject16printPauseFinishEv
    //   SerialObject::printPauseFinish();
    // 0x00268e98 (16 B) _ZN12SerialObject11printResumeEv
    //   SerialObject::printResume();
    // 0x00268ea8 (38 B) _ZN12SerialObject17printResumeFinishEb
    //   SerialObject::printResumeFinish(bool);
    // 0x00268ed0 (16 B) _ZN12SerialObject18printRightExtruderEv
    //   SerialObject::printRightExtruder();
    // 0x00268ee0 (16 B) _ZN12SerialObject17printLeftExtruderEv
    //   SerialObject::printLeftExtruder();
    // 0x00268ef0 (34 B) _ZN12SerialObject14printRealLayerEi
    //   SerialObject::printRealLayer(int);
    // 0x00268f14 (34 B) _ZN12SerialObject14printRealSpeedEi
    //   SerialObject::printRealSpeed(int);
    // 0x00268f38 (30 B) _ZN12SerialObject11bedMeshInfoE7QString
    //   SerialObject::bedMeshInfo(QString);
    // 0x00268f58 (34 B) _ZN12SerialObject13filamentTotalEf
    //   SerialObject::filamentTotal(float);
    // 0x00268f7c (16 B) _ZN12SerialObject8powerOffEv
    //   SerialObject::powerOff();
    // 0x00268f8c (32 B) _ZN12SerialObject10getPaValueE7QStringS0_
    //   SerialObject::getPaValue(QString, QString);
    // 0x00268fac (1516 B) _ZN12SerialObject18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   SerialObject::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269598 (34 B) _ZN12SerialObject16coolLeftFanValueEf
    //   SerialObject::coolLeftFanValue(float);
    // 0x002695bc (34 B) _ZN12SerialObject17coolRightFanValueEf
    //   SerialObject::coolRightFanValue(float);
    // 0x002695e0 (34 B) _ZN12SerialObject15chamberFanValueEf
    //   SerialObject::chamberFanValue(float);
    // 0x00269604 (34 B) _ZN12SerialObject13clearFanValueEf
    //   SerialObject::clearFanValue(float);
    // 0x00269628 (30 B) _ZN12SerialObject14sigApiResponseE7QString
    //   SerialObject::sigApiResponse(QString);
    // 0x00269648 (30 B) _ZN12SerialObject16sigQueryResponseE7QString
    //   SerialObject::sigQueryResponse(QString);
    // 0x00269668 (16 B) _ZN12SerialObject7readM25Ev
    //   SerialObject::readM25();
    // 0x00269678 (30 B) _ZN12SerialObject11sigDelayCmdE7QString
    //   SerialObject::sigDelayCmd(QString);
    // 0x00269698 (34 B) _ZN12SerialObject26openRecoveryProgressDialogEi
    //   SerialObject::openRecoveryProgressDialog(int);
    // 0x002696bc (16 B) _ZN12SerialObject27closeRecoveryProgressDialogEv
    //   SerialObject::closeRecoveryProgressDialog();
    // 0x002696cc (44 B) _ZN12SerialObject11qt_metacastEPKc
    //   SerialObject::qt_metacast(char const*);
    // 0x002696f8 (48 B) _ZN12SerialObject11qt_metacallEN11QMetaObject4CallEiPPv
    //   SerialObject::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char so_assert_qobject_end[(sizeof(QObject) == 0x08) ? 1 : -1];
typedef char so_assert_recovery[( __builtin_offsetof(SerialObject, m_recoveryMutex) == 0x08) ? 1 : -1];
typedef char so_assert_size[(sizeof(SerialObject) == 0x1e4) ? 1 : -1];
typedef char so_assert_temperature_mutex[( __builtin_offsetof(SerialObject, m_temperatureMutex) == 0x28) ? 1 : -1];
typedef char so_assert_temperature_str[( __builtin_offsetof(SerialObject, m_temperatureStr) == 0x44) ? 1 : -1];
typedef char so_assert_client_api[( __builtin_offsetof(SerialObject, m_clientApi) == 0x6c) ? 1 : -1];
typedef char so_assert_power_cfg_str[( __builtin_offsetof(SerialObject, m_powerCfgStr) == 0x11c) ? 1 : -1];
typedef char so_assert_vs_info[( __builtin_offsetof(SerialObject, m_vsInfo) == 0x1b4) ? 1 : -1];
typedef char so_assert_vs_mutex[( __builtin_offsetof(SerialObject, m_vsMutex) == 0x1c8) ? 1 : -1];
typedef char so_assert_layer_height[( __builtin_offsetof(SerialObject, m_layerHeight) == 0x1e0) ? 1 : -1];
typedef char so_assert_vsd_size[(sizeof(VirtualSdcardInfo) == 20) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_SERIALOBJECT_H
