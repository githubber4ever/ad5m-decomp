#include <string>
#include <stdint.h>
#include <stdlib.h>
// TU boundary (consolidation review): generated moc_AppClient unit,
// already class-owned in one file. Verified contiguous in
// firmwareExe .symtab (nm -S): metaObject 0x26e190 (0x14 B, tracked
// in moc_meta_object.cpp), signal/slot emitters 0x26e1a4..0x26e730
// (this TU, indices 0..52), qt_static_metacall 0x26e750 (0x16fe B,
// anchored in this TU below), qt_metacast 0x26fe70/qt_metacall 0x26fe9c
// after sig_excludeObjectsCmd (moc_metacast/moc_metacall.cpp).
// sig_excludeObjectsCmd 0x26fe50 (index 53) follows
// qt_static_metacall (0x26e750) in VA but shares this
// emitter flag set (-O2, no Qt -I; local stubs below), so it stays
// here rather than joining the metacall TU without rebinding its
// file= row in rebrew-functions.toml (outside this lane's writable
// scope). Bodies stay in strict VA order: emitters 0..52
// (0x26e1a4..0x26e730), qt_static_metacall (0x26e750), then
// sig_excludeObjectsCmd (0x26fe50). Never merge with -O0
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
// Consolidation re-verified 2026-12-14, re-verified lane-16
// 2026-12-14: emitters 0..52 here (0x26e1a4..0x26e730) +
// sig_excludeObjectsCmd index 53 (0x26fe50, file= here);
// metaObject 0x26e190->moc_meta_object, qt_metacast
// 0x26fe70->moc_metacast, qt_metacall 0x26fe9c->moc_metacall.
// qt_static_metacall 0x26e750 (0x16feB) anchored below; its toml row
// is sourceless (size/status only) so rehome refuses ("no function
// row" query form) and `binding rebind` refuses .cpp targets
// (.c-only discovery). Already class-owned as moc_app_client.cpp;
// no merge, no VA moved.
// Re-probed 2026-12-15 (scoped lane): qt_metacast 0x26fe70 (next
// VA after sig_excludeObjectsCmd 0x26fe50, same -O2) cannot anchor
// here without a toml rehome preserving the qualified name;
// short-name rehome corrupts name/symbol to qt_metacast/
// _qt_metacast and test skips the row, `binding rebind` refuses
// .cpp (verified ff_batch9_moc10.cpp 0x26d9c0, reverted). Stays in
// moc_metacast.cpp; no VA moved.
// Library-attribution audit 2026-12-14 lane-16, re-verified
// 2026-12-14 (lane-16 repeat): 54 bound rows here are all
// FUNCTION/RELOC (first-party AppClient moc emitters +
// sig_excludeObjectsCmd), zero LIBRARY -- correct; no third-party
// symbol is defined here (QMetaObject::activate/QObject slots are
// UND/declared-only). qt_static_metacall 0x26e750 below is likewise
// first-party FUNCTION once bound, not LIBRARY (generated moc for
// AppClient, stock moc_AppClient.cpp); its toml row is still a
// sourceless RELOC stub (no kind/file/name, verification only) --
// binding it FUNCTION needs the same toml-scoped register as the
// ff_batch11_mainwindow.cpp unbound 22, pending there, not a
// LIBRARY mis-tag. Whole-file test: all defined symbols RELOC,
// incl. qt_static_metacall 5886B/608 relocs, re-verified this run.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (54 file= FUNCTION/RELOC rows; the
// qt_static_metacall row stays kind-less sourceless per above);
// toolchain probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream dry-runs
// zlib 29/-O3, libqrencode 32, librtmp 56, paho-mqtt-c
// 156/-O3 -fPIC -- all already LIBRARY) touch none of this TU's
// VAs. Do not hand-edit toml.
// Consolidation lane 2026-12-15 (lane-16, rebrew 6.154.0):
// verified this run: 55 anchored bodies strict VA order
// 0x26e1a4..0x26fe50 (54 emitters/sig_* + qt_static_metacall +
// sig_excludeObjectsCmd), zero duplicate VAs vs scoped TUs;
// whole-file test passes. Added missing format=3 // SYMBOL:
// lines to the 53 emitters + sig_excludeObjectsCmd (54 toml
// symbols verbatim; this TU previously carried SYMBOL only on
// qt_static_metacall, unlike sibling moc_serial_object.cpp) --
// comment-only, bodies/flags/bindings unchanged. Folding
// qt_metacast/qt_metacall in still needs toml-owner rehome
// (dry-run above corrupts name); no VA moved.
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#else
class QObject;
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
    // Nested Call enum mirrors Qt 4.8.6 qobjectdefs.h (InvokeMetaMethod=0);
    // needed so AppClient::qt_static_metacall declaration/definition use
    // the stock mangled type _ZN11QMetaObject4CallE under the stub arm.
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QEvent;
class QTimerEvent;
class QChildEvent;
// Stock Qt 4.8.6 vtable order (moc_meta_object.cpp canonical stub;
// binary _ZTV9AppClient @0x3e4c70 56B = 14 words: offset-to-top,
// _ZTI9AppClient, then slot0 metaObject 0x26e191, slot1 qt_metacast
// 0x26fe71, slot2 qt_metacall 0x26fe9d, slot3 D1 0x1b5ff5, slot4 D0
// 0x1b66a5, slot5 event (UND _ZN7QObject5eventEP6QEvent, PLT
// 0x317e4), slot6 eventFilter (UND ...11eventFilterEPS_P6QEvent),
// slot7 timerEvent (UND ...10timerEventEP11QTimerEvent), slot8
// childEvent (UND ...10childEventEP11QChildEvent), slot9 customEvent
// (UND ...11customEventEP6QEvent), slot10 connectNotify (UND
// ...13connectNotifyEPKc), slot11 disconnectNotify (UND
// ...16disconnectNotifyEPKc) -- all QObject slots via PLT).
// Empty stub gave AppClient no vtable at all; the 4-virtual stub
// emitted a 24B vtable (slots 5-11 missing). Declaring the inherited
// slots (no overrides here) keeps D1/+0x0c, D0/+0x10 and total 56B
// exact; declarations only (key function metaObject is defined in
// moc_meta_object.cpp, so no vtable is emitted in this TU),
// preserving activate/static_metacall codegen. Event-slot parameter
// types match .symtab UND names as in ff_batch8_singletons.cpp.
struct QObjectData;
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    // Real Qt 4.8.6 qobject.h: QScopedPointer<QObjectData> d_ptr
    // +0x04 (4B ptr-sized wrapper; QObjectData* here, same offset/size
    // as ff_batch9_moc10.cpp canonical stub). Declared-only: no code
    // in this TU touches d_ptr, so codegen is unchanged. Formerly
    // omitted, understating QObject as 4B (vptr only) vs stock 8B.
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04
};
// QString stub (4B) preserves offsets/mangling; inline copy/dtor
// mirror Qt 4.8.6 qstring.h:725,880 and qatomic_armv6.h/QBasicAtomicInt
// (bool ref/deref, free(Data*) on last ref) so qt_static_metacall
// QString cases inline like stock (verified asm 0x26eeda:
// ldrex/add/strex ref, deref+free on exit) instead of external
// ctor/dtor calls. The ldrex loop below is Qt's own qatomic_armv6
// spelling kept only in this no-Qt stub arm; the preferred arm
// above includes real Qt headers (zero inline asm) when the Qt
// include path is present. Hygiene exception, verified
// 2026-12-15: including <QtCore/QBasicAtomicInt> here (recorded
// cflags carry no Qt -I, so the stub arm is selected) collapses
// qt_static_metacall to 475/5886B SIZE_MISMATCH; keep the asm
// loop until the toml-owning lane rebinds this TU to Qt flags.
struct QBasicAtomicInt {
    volatile int _q_value;
    bool ref() __attribute__((always_inline)) {
        register int newValue;
        register int result;
        asm volatile("0:\n"
                     "ldrex %[newValue], [%[_q_value]]\n"
                     "add %[newValue], %[newValue], #1\n"
                     "strex %[result], %[newValue], [%[_q_value]]\n"
                     "teq %[result], #0\n"
                     "bne 0b\n"
                     : [newValue] "=&r" (newValue),
                       [result] "=&r" (result),
                       "+m" (_q_value)
                     : [_q_value] "r" (&_q_value)
                     : "cc", "memory");
        return newValue != 0;
    }
    bool deref() __attribute__((always_inline)) {
        register int newValue;
        register int result;
        asm volatile("0:\n"
                     "ldrex %[newValue], [%[_q_value]]\n"
                     "sub %[newValue], %[newValue], #1\n"
                     "strex %[result], %[newValue], [%[_q_value]]\n"
                     "teq %[result], #0\n"
                     "bne 0b\n"
                     : [newValue] "=&r" (newValue),
                       [result] "=&r" (result),
                       "+m" (_q_value)
                     : [_q_value] "r" (&_q_value)
                     : "cc", "memory");
        return newValue != 0;
    }
};
class QString {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc, size;
        void *data;
    };
    Data *d;
    QString(const QString &other) : d(other.d) { d->ref.ref(); }
    ~QString() { if (!d->ref.deref()) free(d); }
private:
    static void free(Data *data) __attribute__((nothrow));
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
// sliceTaskId/status. Where that meta string is empty/comma-only
// (idx 22-25,40,41,53) the canonical caller spellings below win:
// val (app_client.cpp sig_cloudDownloadProgressValue decl + emit
// caller), a/b/flag + icon/msg + a/b (ff_batch11_serial_app.cpp
// AppClient/FlashClient/PolarClient decls and emit callers;
// ff_batch11_qt_core.cpp icon/msg). Params still _tN (cloudstartprint
// QString p1, privateNoticeMsg, sig_excludeObjectsCmd) are unnamed
// in meta and in every canonical caller found. Renames are
// codegen-neutral (names only; mangling uses types).
class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN9AppClient25staticMetaObjectExtraDataE @0x3e4ca8 8B GLOBAL
    // HIDDEN .rodata sec15 (SMO word3 extradata={0,0x26e751}, i.e.
    // qt_static_metacall @0x26e750 Thumb; paired with SMO @0x3e3770
    // 16B {super _ZN7QObject16staticMetaObjectE @0x6a14b8,
    // _ZL28qt_meta_stringdata_AppClient 3352B @0x3e3780,
    // _ZL22qt_meta_data_AppClient 1980B @0x3e4498}). Declared only
    // here (include/classes/AppClient.h canonical spelling;
    // activate emitters below never reference it, codegen-neutral).
    // Real Qt4.8.6 type QMetaObjectExtraData {objects*,static_metacall}
    // 8B ARM32 (qobjectdefs.h:478); binary words {0,0x26e751} match.
    // Canonical struct spelling (include/classes/AppClient.h,
    // ff_batch9_moc16.cpp); prior void*const[2] was 8B but untyped.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall}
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
    void sig_cloudDownloadProgressValue(int val);
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void sig_cloudDownloadErrorDialogShow(Icon_Type icon, QString msg);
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
    void systemNoticeMsg(QString a, QString b);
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
    void doRemoveFromServer();
    void doRegSuccess();
    void parseResponse(std::string jsonstr, std::string from);
    void slotDomainChanged(std::string apiDomain);
    void slotAccountCleared();
    void slotMqttMsg(std::string jsonstr);
    void slotHttpCmdMsg(std::string jsonstr);
    void doNimConnected();
    void doNimLogoutPre();
    void doNimLogouted();
    void doNimUpdateMsg();
    void slotSystemNoticeMsg(std::string title, std::string content);
    void slotSPrivateNoticeMsg(std::string id, std::string notifyChannel, std::string content);
    void doNimDisconnected();
    void doConnectLost();
    void doNimLoginFailed();
    void doCloudSliceTaskSame(std::string sliceTaskId);
    void doCloudSliceStartDeviceRet(std::string sliceTaskId, std::string status);
    void doCloudSliceCancel(std::string sliceTaskId, std::string status);
    void doDeviceSliceCancel();
    void doStartCheckMd5();
    void doEndCheckMd5();
    void doStateControl(std::string state);
    void doLightControl(std::string status);
    void doReName(std::string rename);
    void doCalibration(std::string level, std::string vibration);
    void doPowerOff(std::string off, int timeout);
    void doCircleFanControl(std::string internal, std::string external);
    void doTemperatureControl(int bed, int right, int left, int chamber);
    int doNewjob(std::string id, std::string filepath, std::string filename, std::string thumbPath, std::string md5, bool printNow, bool leveling);
    void doPrintAction(std::string id, std::string action);
    void doPrintSetControl(float zoffset, int speed, int chamber, int coolling);
    void doCameraControl(std::string video);
    void doDownloadUserSuccess();
    void doDownloadUserFail();
    void doChangeUserInfo(std::string name, std::string avatar);
    void doLocalFileUpdate();
    void threadLocalFileUpdate();
    void setLocalFileUpdateStatus(bool status);
    void slotExistOutFinished();
    void slotCheckExistFromServer();
    void slotCheckLocalPrintId();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e1a4
// SYMBOL: _ZN9AppClient15sig_printActionESs
void AppClient::sig_printAction(std::string action)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&action)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e1c4
// SYMBOL: _ZN9AppClient19sig_printStateClearESs
void AppClient::sig_printStateClear(std::string action)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&action)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e1e4
// SYMBOL: _ZN9AppClient14sig_regSuccessEv
void AppClient::sig_regSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e1f4
// SYMBOL: _ZN9AppClient14emitRetryTimesEi
void AppClient::emitRetryTimes(int times)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&times)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e218
// SYMBOL: _ZN9AppClient17emitStartCheckMd5Ev
void AppClient::emitStartCheckMd5()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e228
// SYMBOL: _ZN9AppClient15emitEndCheckMd5Ev
void AppClient::emitEndCheckMd5()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e238
// SYMBOL: _ZN9AppClient16emitStateControlESs
void AppClient::emitStateControl(std::string video)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&video)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e258
// SYMBOL: _ZN9AppClient20emitRemoveFromServerEv
void AppClient::emitRemoveFromServer()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e268
// SYMBOL: _ZN9AppClient18emitChangeUserInfoESsSs
void AppClient::emitChangeUserInfo(std::string name, std::string avatar)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&name)), const_cast<void*>(reinterpret_cast<const void*>(&avatar)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e288
// SYMBOL: _ZN9AppClient17emitCameraControlESs
void AppClient::emitCameraControl(std::string video)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&video)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e2a8
// SYMBOL: _ZN9AppClient16emitLightControlESs
void AppClient::emitLightControl(std::string status)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&status)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e2c8
// SYMBOL: _ZN9AppClient10emitReNameESs
void AppClient::emitReName(std::string rename)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&rename)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e2e8
// SYMBOL: _ZN9AppClient15emitCalibrationESsSs
void AppClient::emitCalibration(std::string level, std::string vibration)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&level)), const_cast<void*>(reinterpret_cast<const void*>(&vibration)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e308
// SYMBOL: _ZN9AppClient12emitPowerOffESsi
void AppClient::emitPowerOff(std::string off, int timeout)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&off)), const_cast<void*>(reinterpret_cast<const void*>(&timeout)) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e32c
// SYMBOL: _ZN9AppClient20emitCircleFanControlESsSs
void AppClient::emitCircleFanControl(std::string internal, std::string external)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&internal)), const_cast<void*>(reinterpret_cast<const void*>(&external)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e34c
// SYMBOL: _ZN9AppClient22emitTemperatureControlEiiii
void AppClient::emitTemperatureControl(int bed, int right, int left, int chamber)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&bed)), const_cast<void*>(reinterpret_cast<const void*>(&right)), const_cast<void*>(reinterpret_cast<const void*>(&left)), const_cast<void*>(reinterpret_cast<const void*>(&chamber)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e384
// SYMBOL: _ZN9AppClient10emitNewjobESsSsSsSsSsbb
void AppClient::emitNewjob(std::string id, std::string filepath, std::string filename, std::string thumbPath, std::string md5, bool printNow, bool leveling)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&id)), const_cast<void*>(reinterpret_cast<const void*>(&filepath)), const_cast<void*>(reinterpret_cast<const void*>(&filename)), const_cast<void*>(reinterpret_cast<const void*>(&thumbPath)), const_cast<void*>(reinterpret_cast<const void*>(&md5)), const_cast<void*>(reinterpret_cast<const void*>(&printNow)), const_cast<void*>(reinterpret_cast<const void*>(&leveling)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e3b8
// SYMBOL: _ZN9AppClient15emitPrintActionESsSs
void AppClient::emitPrintAction(std::string id, std::string action)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&id)), const_cast<void*>(reinterpret_cast<const void*>(&action)) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e3d8
// SYMBOL: _ZN9AppClient19emitPrintSetControlEfiii
void AppClient::emitPrintSetControl(float zoffset, int speed, int chamber, int coolling)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&zoffset)), const_cast<void*>(reinterpret_cast<const void*>(&speed)), const_cast<void*>(reinterpret_cast<const void*>(&chamber)), const_cast<void*>(reinterpret_cast<const void*>(&coolling)) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e410
// SYMBOL: _ZN9AppClient19emitLocalFileUpdateEv
void AppClient::emitLocalFileUpdate()
{
    QMetaObject::activate(this, &staticMetaObject, 19, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e420
// SYMBOL: _ZN9AppClient16emitUpdateDetailEv
void AppClient::emitUpdateDetail()
{
    QMetaObject::activate(this, &staticMetaObject, 20, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e430
// SYMBOL: _ZN9AppClient30sig_cloudDownloadProgressCloseEv
void AppClient::sig_cloudDownloadProgressClose()
{
    QMetaObject::activate(this, &staticMetaObject, 21, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e440
// SYMBOL: _ZN9AppClient30sig_cloudDownloadProgressValueEi
void AppClient::sig_cloudDownloadProgressValue(int val)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&val)) };
    QMetaObject::activate(this, &staticMetaObject, 22, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e464
// SYMBOL: _ZN9AppClient29sig_cloudDownloadProgressShowE7QStringS0_b
void AppClient::sig_cloudDownloadProgressShow(QString a, QString b, bool flag)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&a)), const_cast<void*>(reinterpret_cast<const void*>(&b)), const_cast<void*>(reinterpret_cast<const void*>(&flag)) };
    QMetaObject::activate(this, &staticMetaObject, 23, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e490
// SYMBOL: _ZN9AppClient32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
void AppClient::sig_cloudDownloadErrorDialogShow(Icon_Type icon, QString msg)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&icon)), const_cast<void*>(reinterpret_cast<const void*>(&msg)) };
    QMetaObject::activate(this, &staticMetaObject, 24, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e4b4
// SYMBOL: _ZN9AppClient19sig_cloudstartprintE7QStringbbb
void AppClient::sig_cloudstartprint(QString _t1, bool isLocalPrint, bool isPrintNow, bool isLevel)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&isLocalPrint)), const_cast<void*>(reinterpret_cast<const void*>(&isPrintNow)), const_cast<void*>(reinterpret_cast<const void*>(&isLevel)) };
    QMetaObject::activate(this, &staticMetaObject, 25, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e4ec
// SYMBOL: _ZN9AppClient23sig_DownloadUserSuccessEv
void AppClient::sig_DownloadUserSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 26, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e4fc
// SYMBOL: _ZN9AppClient20sig_DownloadUserFailEv
void AppClient::sig_DownloadUserFail()
{
    QMetaObject::activate(this, &staticMetaObject, 27, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e50c
// SYMBOL: _ZN9AppClient20sigGetUserInfoResultEi
void AppClient::sigGetUserInfoResult(int ret)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&ret)) };
    QMetaObject::activate(this, &staticMetaObject, 28, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e530
// SYMBOL: _ZN9AppClient21tellMainFlashUserNameEv
void AppClient::tellMainFlashUserName()
{
    QMetaObject::activate(this, &staticMetaObject, 29, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e540
// SYMBOL: _ZN9AppClient21tellMainFlashUserThumEv
void AppClient::tellMainFlashUserThum()
{
    QMetaObject::activate(this, &staticMetaObject, 30, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e550
// SYMBOL: _ZN9AppClient21tellMainClearUserThumEv
void AppClient::tellMainClearUserThum()
{
    QMetaObject::activate(this, &staticMetaObject, 31, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e560
// SYMBOL: _ZN9AppClient16tellMainExistOutEv
void AppClient::tellMainExistOut()
{
    QMetaObject::activate(this, &staticMetaObject, 32, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e570
// SYMBOL: _ZN9AppClient24tellMainFlashMachineInfoEv
void AppClient::tellMainFlashMachineInfo()
{
    QMetaObject::activate(this, &staticMetaObject, 33, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e580
// SYMBOL: _ZN9AppClient20tellExistOutFinishedEv
void AppClient::tellExistOutFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 34, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e590
// SYMBOL: _ZN9AppClient18tellMainDisconnectEv
void AppClient::tellMainDisconnect()
{
    QMetaObject::activate(this, &staticMetaObject, 35, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5a0
// SYMBOL: _ZN9AppClient24tellMainDisconnectFailedEv
void AppClient::tellMainDisconnectFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 36, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5b0
// SYMBOL: _ZN9AppClient15tellMainConnectEv
void AppClient::tellMainConnect()
{
    QMetaObject::activate(this, &staticMetaObject, 37, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5c0
// SYMBOL: _ZN9AppClient22tellMainNimLoginFailedEv
void AppClient::tellMainNimLoginFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 38, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5d0
// SYMBOL: _ZN9AppClient18tellMainRegTimeOutEv
void AppClient::tellMainRegTimeOut()
{
    QMetaObject::activate(this, &staticMetaObject, 39, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e5e0
// SYMBOL: _ZN9AppClient15systemNoticeMsgE7QStringS0_
void AppClient::systemNoticeMsg(QString a, QString b)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&a)), const_cast<void*>(reinterpret_cast<const void*>(&b)) };
    QMetaObject::activate(this, &staticMetaObject, 40, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e600
// SYMBOL: _ZN9AppClient16privateNoticeMsgE7QStringS0_S0_
void AppClient::privateNoticeMsg(QString _t1, QString _t2, QString _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 41, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e624
// SYMBOL: _ZN9AppClient14sigConnectLostEv
void AppClient::sigConnectLost()
{
    QMetaObject::activate(this, &staticMetaObject, 42, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e634
// SYMBOL: _ZN9AppClient24emitCloudSliceQueueStartESsi
void AppClient::emitCloudSliceQueueStart(std::string sliceTaskId, int queueNumber)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)), const_cast<void*>(reinterpret_cast<const void*>(&queueNumber)) };
    QMetaObject::activate(this, &staticMetaObject, 43, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e658
// SYMBOL: _ZN9AppClient19emitCloudSliceStartESs
void AppClient::emitCloudSliceStart(std::string sliceTaskId)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)) };
    QMetaObject::activate(this, &staticMetaObject, 44, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e678
// SYMBOL: _ZN9AppClient25emitCloudSliceQueueUpdateEi
void AppClient::emitCloudSliceQueueUpdate(int queueNumber)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&queueNumber)) };
    QMetaObject::activate(this, &staticMetaObject, 45, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e69c
// SYMBOL: _ZN9AppClient28emitCloudSliceProgressUpdateEi
void AppClient::emitCloudSliceProgressUpdate(int progress)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&progress)) };
    QMetaObject::activate(this, &staticMetaObject, 46, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e6c0
// SYMBOL: _ZN9AppClient25emitCloudSliceCancelQueueEv
void AppClient::emitCloudSliceCancelQueue()
{
    QMetaObject::activate(this, &staticMetaObject, 47, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e6d0
// SYMBOL: _ZN9AppClient25emitCloudSliceCancelSliceESs
void AppClient::emitCloudSliceCancelSlice(std::string sliceTaskId)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)) };
    QMetaObject::activate(this, &staticMetaObject, 48, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e6f0
// SYMBOL: _ZN9AppClient17emitCloudSliceEndEv
void AppClient::emitCloudSliceEnd()
{
    QMetaObject::activate(this, &staticMetaObject, 49, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e700
// SYMBOL: _ZN9AppClient23emitCloudSliceCompletedEv
void AppClient::emitCloudSliceCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 50, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026e710
// SYMBOL: _ZN9AppClient22emitCloudSliceTaskSameESs
void AppClient::emitCloudSliceTaskSame(std::string sliceTaskId)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)) };
    QMetaObject::activate(this, &staticMetaObject, 51, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e730
// SYMBOL: _ZN9AppClient28emitCloudSliceStartDeviceRetESsSs
void AppClient::emitCloudSliceStartDeviceRet(std::string sliceTaskId, std::string status)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&sliceTaskId)), const_cast<void*>(reinterpret_cast<const void*>(&status)) };
    QMetaObject::activate(this, &staticMetaObject, 52, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026e750
// SYMBOL: _ZN9AppClient18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Attribution/binding: toml stub row 0x0026e750 (RELOC, no file/kind/
// name/symbol) has no source binding; this definition byte-matches
// RELOC 5886B/608 relocs (`rebrew test src/firmwareexe/moc_app_client.cpp`). Rebind via
// `source binding rebind` refuses .cpp targets ("replacement is
// outside the target/shared source discovery roots", .c-only) and
// toml is outside this lane's writable scope, so row stays stubbed
// until tooling handles .cpp (same blocker as ff_batch8_singletons.cpp
// / ff_batch9_moc16.cpp headers). First-party FUNCTION, not LIBRARY.
void AppClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        AppClient *_t = static_cast<AppClient *>(_o);
        switch (_id) {
        case 0: _t->sig_printAction((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 1: _t->sig_printStateClear((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 2: _t->sig_regSuccess(); break;
        case 3: _t->emitRetryTimes((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->emitStartCheckMd5(); break;
        case 5: _t->emitEndCheckMd5(); break;
        case 6: _t->emitStateControl((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 7: _t->emitRemoveFromServer(); break;
        case 8: _t->emitChangeUserInfo((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 9: _t->emitCameraControl((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 10: _t->emitLightControl((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 11: _t->emitReName((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 12: _t->emitCalibration((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 13: _t->emitPowerOff((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2]))); break;
        case 14: _t->emitCircleFanControl((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 15: _t->emitTemperatureControl((*reinterpret_cast< int(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2])), (*reinterpret_cast< int(*)>(_a[3])), (*reinterpret_cast< int(*)>(_a[4]))); break;
        case 16: _t->emitNewjob((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2])), (*reinterpret_cast< std::string(*)>(_a[3])), (*reinterpret_cast< std::string(*)>(_a[4])), (*reinterpret_cast< std::string(*)>(_a[5])), (*reinterpret_cast< bool(*)>(_a[6])), (*reinterpret_cast< bool(*)>(_a[7]))); break;
        case 17: _t->emitPrintAction((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 18: _t->emitPrintSetControl((*reinterpret_cast< float(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2])), (*reinterpret_cast< int(*)>(_a[3])), (*reinterpret_cast< int(*)>(_a[4]))); break;
        case 19: _t->emitLocalFileUpdate(); break;
        case 20: _t->emitUpdateDetail(); break;
        case 21: _t->sig_cloudDownloadProgressClose(); break;
        case 22: _t->sig_cloudDownloadProgressValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 23: _t->sig_cloudDownloadProgressShow((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 24: _t->sig_cloudDownloadErrorDialogShow((*reinterpret_cast< Icon_Type(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 25: _t->sig_cloudstartprint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 26: _t->sig_DownloadUserSuccess(); break;
        case 27: _t->sig_DownloadUserFail(); break;
        case 28: _t->sigGetUserInfoResult((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 29: _t->tellMainFlashUserName(); break;
        case 30: _t->tellMainFlashUserThum(); break;
        case 31: _t->tellMainClearUserThum(); break;
        case 32: _t->tellMainExistOut(); break;
        case 33: _t->tellMainFlashMachineInfo(); break;
        case 34: _t->tellExistOutFinished(); break;
        case 35: _t->tellMainDisconnect(); break;
        case 36: _t->tellMainDisconnectFailed(); break;
        case 37: _t->tellMainConnect(); break;
        case 38: _t->tellMainNimLoginFailed(); break;
        case 39: _t->tellMainRegTimeOut(); break;
        case 40: _t->systemNoticeMsg((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 41: _t->privateNoticeMsg((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 42: _t->sigConnectLost(); break;
        case 43: _t->emitCloudSliceQueueStart((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2]))); break;
        case 44: _t->emitCloudSliceStart((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 45: _t->emitCloudSliceQueueUpdate((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 46: _t->emitCloudSliceProgressUpdate((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 47: _t->emitCloudSliceCancelQueue(); break;
        case 48: _t->emitCloudSliceCancelSlice((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 49: _t->emitCloudSliceEnd(); break;
        case 50: _t->emitCloudSliceCompleted(); break;
        case 51: _t->emitCloudSliceTaskSame((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 52: _t->emitCloudSliceStartDeviceRet((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 53: _t->sig_excludeObjectsCmd((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 54: _t->doRemoveFromServer(); break;
        case 55: _t->doRegSuccess(); break;
        case 56: _t->parseResponse((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 57: _t->slotDomainChanged((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 58: _t->slotAccountCleared(); break;
        case 59: _t->slotMqttMsg((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 60: _t->slotHttpCmdMsg((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 61: _t->doNimConnected(); break;
        case 62: _t->doNimLogoutPre(); break;
        case 63: _t->doNimLogouted(); break;
        case 64: _t->doNimUpdateMsg(); break;
        case 65: _t->slotSystemNoticeMsg((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 66: _t->slotSPrivateNoticeMsg((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2])), (*reinterpret_cast< std::string(*)>(_a[3]))); break;
        case 67: _t->doNimDisconnected(); break;
        case 68: _t->doConnectLost(); break;
        case 69: _t->doNimLoginFailed(); break;
        case 70: _t->doCloudSliceTaskSame((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 71: _t->doCloudSliceStartDeviceRet((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 72: _t->doCloudSliceCancel((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 73: _t->doDeviceSliceCancel(); break;
        case 74: _t->doStartCheckMd5(); break;
        case 75: _t->doEndCheckMd5(); break;
        case 76: _t->doStateControl((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 77: _t->doLightControl((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 78: _t->doReName((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 79: _t->doCalibration((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 80: _t->doPowerOff((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2]))); break;
        case 81: _t->doCircleFanControl((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 82: _t->doTemperatureControl((*reinterpret_cast< int(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2])), (*reinterpret_cast< int(*)>(_a[3])), (*reinterpret_cast< int(*)>(_a[4]))); break;
        case 83: { int _r = _t->doNewjob((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2])), (*reinterpret_cast< std::string(*)>(_a[3])), (*reinterpret_cast< std::string(*)>(_a[4])), (*reinterpret_cast< std::string(*)>(_a[5])), (*reinterpret_cast< bool(*)>(_a[6])), (*reinterpret_cast< bool(*)>(_a[7]))); if (_a[0]) *reinterpret_cast<int*>(_a[0]) = _r; } break;
        case 84: _t->doPrintAction((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 85: _t->doPrintSetControl((*reinterpret_cast< float(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2])), (*reinterpret_cast< int(*)>(_a[3])), (*reinterpret_cast< int(*)>(_a[4]))); break;
        case 86: _t->doCameraControl((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 87: _t->doDownloadUserSuccess(); break;
        case 88: _t->doDownloadUserFail(); break;
        case 89: _t->doChangeUserInfo((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< std::string(*)>(_a[2]))); break;
        case 90: _t->doLocalFileUpdate(); break;
        case 91: _t->threadLocalFileUpdate(); break;
        case 92: _t->setLocalFileUpdateStatus((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 93: _t->slotExistOutFinished(); break;
        case 94: _t->slotCheckExistFromServer(); break;
        case 95: _t->slotCheckLocalPrintId(); break;
        default: ;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x0026fe50
// SYMBOL: _ZN9AppClient21sig_excludeObjectsCmdESs
void AppClient::sig_excludeObjectsCmd(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 53, _a);
}
