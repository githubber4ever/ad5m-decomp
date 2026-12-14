#include <string>
#include <stdint.h>
// TU boundary (consolidation review): generated moc_AppClient unit,
// already class-owned in one file. Verified contiguous in
// firmwareExe .symtab (nm -S): metaObject 0x26e190 (0x14 B, tracked
// in moc_meta_object.cpp), signal/slot emitters 0x26e1a4..0x26e74e
// (this TU, indices 0..53), qt_static_metacall 0x26e750 (0x16fe B,
// tracked elsewhere), qt_metacast 0x26fe70/qt_metacall 0x26fe9c
// after sig_excludeObjectsCmd (moc_metacast/moc_metacall.cpp).
// sig_excludeObjectsCmd 0x26fe50 (index 53) follows
// qt_static_metacall in VA but shares this
// emitter flag set (-O2, no Qt -I; local stubs below), so it stays
// here rather than joining the metacall TU without rebinding its
// file= row in rebrew-functions.toml (outside this lane's writable
// scope). Bodies stay in VA/index order. Never merge with -O0
// ffsdk TUs or non-moc AppClient bodies (ff_batch8_ui_dialogs.cpp
// AppClient 0x1b1dbc.. uses real QString/QByteArray stubs --
// different TU context despite -O2).

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp/ff_batch9_moc02.cpp);
// stub fallback preserves EXACT/RELOC matches under the default
// no-Qt cflags recorded in rebrew-functions.toml. Real QString is
// a single Data* (4B, ARM32), matching the stub layout.
// NOTE (corrected 2026-12-14): a staged Qt tree DOES exist in
// this worktree (build/upstream-libs/qt-4.8.6/include); the stub
// arm is selected because recorded cflags carry no Qt -I.
// Consolidation re-verified 2026-12-14: emitters 0..52 here
// (0x26e1a4..0x26e730) + sig_excludeObjectsCmd index 53
// (0x26fe50, file= here); metaObject 0x26e190->moc_meta_object,
// qt_metacast 0x26fe70->moc_metacast, qt_metacall
// 0x26fe9c->moc_metacall. qt_static_metacall 0x26e750 (0x16feB)
// has NO file= row in rebrew-functions.toml (tracked elsewhere
// claim above is stale: no source definition found; needs a
// new binding -- outside this lane's writable scope).
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#else
class QObject {};
struct QMetaObject {
    // Binary staticMetaObject objects are 16B .rodata (moc_meta_object.cpp:
    // {superdata, stringdata, data, extradata}; ff_batch9_moc03.cpp
    // _ZN11FlashConfig16staticMetaObjectE sz16). Empty stub was 1B;
    // sized so &staticMetaObject has true object type -- codegen-neutral
    // here (only its address passes to activate()).
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
// Minimal QString stub (4B) preserves offsets/mangling.
class QString {
public:
    void *d;
    QString(const QString &);
    ~QString();
};
#endif
// ff_batch11_print_wifi.cpp/orca_server.cpp: Icon_Type_Error=1,
// Icon_Type_Success=2, no zero enumerator named.
enum Icon_Type { Icon_Type_Error = 1, Icon_Type_Success = 2 };

// Param names below are qt_meta_data_AppClient @0x3e4498 field1
// (parameter-names string) per method record in
// qt_meta_stringdata_AppClient @0x3e3780: action/times/video/
// name,avatar/status/rename/level,vibration/off,timeout/
// internal,external/bed,right,left,chamber/
// id,filepath,filename,thumbPath,md5,printNow,leveling/
// id,action/zoffset,speed,chamber,coolling/ret/
// ,isLocalPrint,isPrintNow,isLevel for cloudstartprint p2..p4/
// sliceTaskId,queueNumber/sliceTaskId/queueNumber/progress/
// sliceTaskId/status. Empty-name params (,, / '' in meta) keep
// _tN. Renames are codegen-neutral (names only; mangling uses types).
class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_printAction(std::string action);
    void sig_printStateClear(std::string action);
    void sig_regSuccess();
    void emitRetryTimes(int times);
    void emitStartCheckMd5();
    void emitEndCheckMd5();
    void emitStateControl(std::string video);
    void emitRemoveFromServer();
    void emitChangeUserInfo(std::string name, std::string avatar);
    void emitCameraControl(std::string video);
    void emitLightControl(std::string status);
    void emitReName(std::string rename);
    void emitCalibration(std::string level, std::string vibration);
    void emitPowerOff(std::string off, int timeout);
    void emitCircleFanControl(std::string internal, std::string external);
    void emitTemperatureControl(int bed, int right, int left, int chamber);
    void emitNewjob(std::string id, std::string filepath, std::string filename, std::string thumbPath, std::string md5, bool printNow, bool leveling);
    void emitPrintAction(std::string id, std::string action);
    void emitPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void emitLocalFileUpdate();
    void emitUpdateDetail();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressValue(int _t1);
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_cloudstartprint(QString _t1, bool isLocalPrint, bool isPrintNow, bool isLevel);
    void sig_DownloadUserSuccess();
    void sig_DownloadUserFail();
    void sigGetUserInfoResult(int ret);
    void tellMainFlashUserName();
    void tellMainFlashUserThum();
    void tellMainClearUserThum();
    void tellMainExistOut();
    void tellMainFlashMachineInfo();
    void tellExistOutFinished();
    void tellMainDisconnect();
    void tellMainDisconnectFailed();
    void tellMainConnect();
    void tellMainNimLoginFailed();
    void tellMainRegTimeOut();
    void systemNoticeMsg(QString _t1, QString _t2);
    void privateNoticeMsg(QString _t1, QString _t2, QString _t3);
    void sigConnectLost();
    void emitCloudSliceQueueStart(std::string sliceTaskId, int queueNumber);
    void emitCloudSliceStart(std::string sliceTaskId);
    void emitCloudSliceQueueUpdate(int queueNumber);
    void emitCloudSliceProgressUpdate(int progress);
    void emitCloudSliceCancelQueue();
    void emitCloudSliceCancelSlice(std::string sliceTaskId);
    void emitCloudSliceEnd();
    void emitCloudSliceCompleted();
    void emitCloudSliceTaskSame(std::string sliceTaskId);
    void emitCloudSliceStartDeviceRet(std::string sliceTaskId, std::string status);
    void sig_excludeObjectsCmd(std::string _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026e1a4
void AppClient::sig_printAction(std::string action)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&action)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e1c4
void AppClient::sig_printStateClear(std::string action)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&action)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e1e4
void AppClient::sig_regSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e1f4
void AppClient::emitRetryTimes(int times)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&times)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e218
void AppClient::emitStartCheckMd5()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e228
void AppClient::emitEndCheckMd5()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e238
void AppClient::emitStateControl(std::string video)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&video)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e258
void AppClient::emitRemoveFromServer()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e268
void AppClient::emitChangeUserInfo(std::string name, std::string avatar)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&name)), const_cast<void*>(reinterpret_cast<const void*>(&avatar)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e288
void AppClient::emitCameraControl(std::string video)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&video)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e2a8
void AppClient::emitLightControl(std::string status)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&status)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e2c8
void AppClient::emitReName(std::string rename)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&rename)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e2e8
void AppClient::emitCalibration(std::string level, std::string vibration)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&level)), const_cast<void*>(reinterpret_cast<const void*>(&vibration)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e308
void AppClient::emitPowerOff(std::string off, int timeout)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&off)), const_cast<void*>(reinterpret_cast<const void*>(&timeout)) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e32c
void AppClient::emitCircleFanControl(std::string internal, std::string external)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&internal)), const_cast<void*>(reinterpret_cast<const void*>(&external)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e34c
void AppClient::emitTemperatureControl(int bed, int right, int left, int chamber)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&bed)), const_cast<void*>(reinterpret_cast<const void*>(&right)), const_cast<void*>(reinterpret_cast<const void*>(&left)), const_cast<void*>(reinterpret_cast<const void*>(&chamber)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e384
void AppClient::emitNewjob(std::string id, std::string filepath, std::string filename, std::string thumbPath, std::string md5, bool printNow, bool leveling)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&id)), const_cast<void*>(reinterpret_cast<const void*>(&filepath)), const_cast<void*>(reinterpret_cast<const void*>(&filename)), const_cast<void*>(reinterpret_cast<const void*>(&thumbPath)), const_cast<void*>(reinterpret_cast<const void*>(&md5)), const_cast<void*>(reinterpret_cast<const void*>(&printNow)), const_cast<void*>(reinterpret_cast<const void*>(&leveling)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e3b8
void AppClient::emitPrintAction(std::string id, std::string action)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&id)), const_cast<void*>(reinterpret_cast<const void*>(&action)) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e3d8
void AppClient::emitPrintSetControl(float zoffset, int speed, int chamber, int coolling)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&zoffset)), const_cast<void*>(reinterpret_cast<const void*>(&speed)), const_cast<void*>(reinterpret_cast<const void*>(&chamber)), const_cast<void*>(reinterpret_cast<const void*>(&coolling)) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e410
void AppClient::emitLocalFileUpdate()
{
    QMetaObject::activate(this, &staticMetaObject, 19, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e420
void AppClient::emitUpdateDetail()
{
    QMetaObject::activate(this, &staticMetaObject, 20, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e430
void AppClient::sig_cloudDownloadProgressClose()
{
    QMetaObject::activate(this, &staticMetaObject, 21, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e440
void AppClient::sig_cloudDownloadProgressValue(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 22, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e464
void AppClient::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 23, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e490
void AppClient::sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 24, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e4b4
void AppClient::sig_cloudstartprint(QString _t1, bool isLocalPrint, bool isPrintNow, bool isLevel)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&isLocalPrint)), const_cast<void*>(reinterpret_cast<const void*>(&isPrintNow)), const_cast<void*>(reinterpret_cast<const void*>(&isLevel)) };
    QMetaObject::activate(this, &staticMetaObject, 25, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e4ec
void AppClient::sig_DownloadUserSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 26, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e4fc
void AppClient::sig_DownloadUserFail()
{
    QMetaObject::activate(this, &staticMetaObject, 27, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e50c
void AppClient::sigGetUserInfoResult(int ret)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&ret)) };
    QMetaObject::activate(this, &staticMetaObject, 28, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e530
void AppClient::tellMainFlashUserName()
{
    QMetaObject::activate(this, &staticMetaObject, 29, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e540
void AppClient::tellMainFlashUserThum()
{
    QMetaObject::activate(this, &staticMetaObject, 30, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e550
void AppClient::tellMainClearUserThum()
{
    QMetaObject::activate(this, &staticMetaObject, 31, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e560
void AppClient::tellMainExistOut()
{
    QMetaObject::activate(this, &staticMetaObject, 32, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e570
void AppClient::tellMainFlashMachineInfo()
{
    QMetaObject::activate(this, &staticMetaObject, 33, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e580
void AppClient::tellExistOutFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 34, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e590
void AppClient::tellMainDisconnect()
{
    QMetaObject::activate(this, &staticMetaObject, 35, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5a0
void AppClient::tellMainDisconnectFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 36, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5b0
void AppClient::tellMainConnect()
{
    QMetaObject::activate(this, &staticMetaObject, 37, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5c0
void AppClient::tellMainNimLoginFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 38, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5d0
void AppClient::tellMainRegTimeOut()
{
    QMetaObject::activate(this, &staticMetaObject, 39, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5e0
void AppClient::systemNoticeMsg(QString _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 40, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e600
void AppClient::privateNoticeMsg(QString _t1, QString _t2, QString _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 41, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e624
void AppClient::sigConnectLost()
{
    QMetaObject::activate(this, &staticMetaObject, 42, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e634
void AppClient::emitCloudSliceQueueStart(std::string sliceTaskId, int queueNumber)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)), const_cast<void*>(reinterpret_cast<const void*>(&queueNumber)) };
    QMetaObject::activate(this, &staticMetaObject, 43, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e658
void AppClient::emitCloudSliceStart(std::string sliceTaskId)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)) };
    QMetaObject::activate(this, &staticMetaObject, 44, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e678
void AppClient::emitCloudSliceQueueUpdate(int queueNumber)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&queueNumber)) };
    QMetaObject::activate(this, &staticMetaObject, 45, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e69c
void AppClient::emitCloudSliceProgressUpdate(int progress)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&progress)) };
    QMetaObject::activate(this, &staticMetaObject, 46, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e6c0
void AppClient::emitCloudSliceCancelQueue()
{
    QMetaObject::activate(this, &staticMetaObject, 47, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e6d0
void AppClient::emitCloudSliceCancelSlice(std::string sliceTaskId)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)) };
    QMetaObject::activate(this, &staticMetaObject, 48, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e6f0
void AppClient::emitCloudSliceEnd()
{
    QMetaObject::activate(this, &staticMetaObject, 49, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e700
void AppClient::emitCloudSliceCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 50, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e710
void AppClient::emitCloudSliceTaskSame(std::string sliceTaskId)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)) };
    QMetaObject::activate(this, &staticMetaObject, 51, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e730
void AppClient::emitCloudSliceStartDeviceRet(std::string sliceTaskId, std::string status)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)), const_cast<void*>(reinterpret_cast<const void*>(&status)) };
    QMetaObject::activate(this, &staticMetaObject, 52, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026fe50
void AppClient::sig_excludeObjectsCmd(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 53, _a);
}
