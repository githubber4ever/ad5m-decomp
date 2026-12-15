#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <memory>

// TU layout (consolidation review): this file groups, under one
// -O2 -std=gnu++11 flag set (rebrew-functions.toml), two disjoint
// clusters that stock emitted elsewhere -- (a) the weak
// ffsdk::Singleton<CameraFacade>::instance instantiation
// (0x00060998, FUNCTION not LIBRARY; explicit instantiation
// section immediately below its class stubs) and (b) the two
// MainWindow methods startOpenShotPicture (0x000457d4) /
// startCamera (0x00055754) (anchored section at file end, VA
// order). Not one original TU: VAs are disjoint and non-contiguous
// in firmwareExe (0x457d4 sits in the mainWindow.cpp STT_FILE
// cluster; 0x55754 sits between slot_cameraNotifyEvent and
// slot_usbNotifyEvent there; 0x60998 is a weak instantiation
// emitted wherever first used). The two MainWindow methods stay
// grouped together below (they call into the Singleton cluster)
// and the Singleton instantiation stays in its own section;
// folding either cluster into the class-owned main_window.cpp /
// mainwindow.cpp TU needs a toml-owner rehome plus edits to that
// target file (outside this lane's writable scope), so both
// bindings stay here until such a lane rehomes them; do not
// duplicate bodies into the target (duplicate-VA definition).
// Consolidation re-verified 2026-12-13, re-verified 2026-12-14,
// re-verified lane-16 2026-12-14 (rebrew 6.154.0): duplicating both
// bodies into main_window.cpp under its -O2 -ffunction-sections Qt
// cflags matches RELOC (104B/13 relocs, 128B/17 relocs). Qualified/
// mangled rehome still refuses, but the short-name form now dry-runs
// as a same-file no-op (0x457d4=this-file:startOpenShotPicture);
// `source binding rebind` still refuses .cpp targets ("replacement is
// outside the target/shared source discovery roots"). A real move
// writes rebrew-functions.toml and edits main_window.cpp -- both
// outside this lane's writable scope. Keep both bindings here until a
// toml-scoped lane rehomes them; do not duplicate bodies.
// Consolidation re-verified 2026-12-14 lane-17, re-verified
// 2026-12-15 lane-17 (rebrew 6.154.0):
// `source rehome 0x000457d4=src/firmwareexe/ff_batch8_singletons.cpp
// :startOpenShotPicture --dry-run` = same-file no-op
// (changed=false); qualified form still refuses ("does not define
// MainWindow::startOpenShotPicture"). Whole-file test: 3/3 RELOC
// (104B/13, 128B/17, 96B/11). No move taken in this lane.
// Library-attribution audit 2026-12-14 lane-16, re-verified
// 2026-12-14 (lane-16 repeat): all 3 bound rows here are
// FUNCTION/RELOC, zero LIBRARY -- correct. The weak
// Singleton<CameraFacade>::instance @0x00060998 is a first-party
// template instantiation (explicit instantiation below, no ADDRESS
// anchor by design), not a third-party LIBRARY weak symbol;
// std::unique_ptr/reset helpers it calls stay UND/sourceless.
// Whole-file test: 3/3 RELOC (104B/13, 128B/17, 96B/11 relocs),
// re-verified 2026-12-15 (this run, --no-promote).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (3 file= FUNCTION/RELOC rows above);
// toolchain probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream dry-runs
// zlib 29/-O3, libqrencode 32, librtmp 56, paho-mqtt-c
// 156/-O3 -fPIC -- all already LIBRARY) touch none of this TU's
// VAs. Do not hand-edit toml.

namespace ffsdk {

// ffsdk::Mutex is 0x18 bytes: Singleton<T>::m_mutex is 24B in .bss
// (main_window.cpp: _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE
// 24B @0x6a189c). Canonical member is the wrapped pthread_mutex_t
// (ffsdk.cpp _ZN5ffsdk5MutexC1Ev pthread_mutex_init(&m_mutex);
// ff_batch10_camera.cpp / ff_batch11_dialogs.cpp same spelling);
// prior `storage[0x18]` was the only non-canonical name. Only
// MutexLocker touches it here, via lock/unlock calls whose bodies
// live elsewhere, so the rename is codegen-neutral in this TU.
class Mutex {
public:
    pthread_mutex_t m_mutex;
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static T *instance()
    {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }

    // Stock mangled names verified in firmwareExe .symtab:
    // _ZN5ffsdk9SingletonI12CameraFacadeE10m_instanceE 4B @0x6a18d0
    // (.bss) and _ZN5ffsdk9SingletonI12CameraFacadeE7m_mutexE 24B
    // @0x6a18b8 (.bss); Singleton<T>::m_mutex/m_instance unanimous in
    // ff_batch11_mainwindow/ff_batch11_dialogs/ff_batch11_print_wifi/
    // main_window. `s_*` here emitted wrong .bss symbols.
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};

} // namespace ffsdk

// Canonical spelling (ff_batch11_mainwindow.cpp, printer_dialogs.cpp):
// DEV_REMOVE=1 is the second enumerator evidenced by
// HotPlug::cameraNotifyEvent / MainWindow::slot_cameraNotifyEvent
// (mangled dev_action_t param). Only DEV_ADD is used in this TU, so
// adding the enumerator is codegen-neutral here.
enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1
};

// CameraFacade is a QObject-derived class with staticMetaObject +
// metaObject/qt_metacast/qt_metacall (moc_meta_object/moc_metacall/
// moc_ui_signals, ff_batch8_final_o2 D1, ff_batch9_final_o2/f
// f_batch11_mainwindow ctor at sizeof 0xa0). The previous local
// declaration (pad[0x9c] + invented v0/v1/v2, no QObject base) made
// _ZTV12CameraFacade/_ZTI12CameraFacade layout wrong: sizeof was
// 0xa0 only by accident, D1/D0 slots (+0x0c/+0x10) assume QObject's
// metaObject/qt_metacast/qt_metacall precede ~CameraFacade.
// QObject stub mirrors moc_meta_object.cpp: virtuals in order
// metaObject, qt_metacast, qt_metacall, ~QObject (D1 then D0),
// then QObject's event slots. Stock _ZTV12CameraFacade @0x3e5f00
// is 56B (14 words: offset-to-top, RTTI _ZTI12CameraFacade, then
// metaObject/qt_metacast/qt_metacall/D1/D0/event/eventFilter/
// timerEvent/childEvent/customEvent/connectNotify/
// disconnectNotify -- all QObject slots via PLT except the five
// CameraFacade overrides); _ZTI12CameraFacade @0x3e5ef0 base ==
// _ZTI7QObject, staticMetaObject super == QObject. The previous
// 4-virtual stub emitted a 24B vtable, shifting every slot after
// D0. Declaring the inherited slots (no overrides here) keeps
// D1/+0x0c, D0/+0x10 and total 56B exact. pad keeps
// total sizeof == 0xa0 as in ff_batch11_mainwindow/dialogs.
// Global ::QMetaObject (not detail::) is canonical: stock mangling
// _ZN7QObject11qt_metacallEN11QMetaObject4CallEiPPv and
// _ZNK12CameraFacade10metaObjectEv use global QMetaObject, as in
// moc_meta_object.cpp/moc_metacall.cpp/ff_batch9_moc16.cpp. The
// detail:: spelling here mangled qt_metacall's Call parameter into a
// different nested name (declared-only in this TU, so codegen-neutral;
// corrected so any future definition matches stock). Event slots use
// real Qt 4.8.6 parameter types (QTimerEvent/QChildEvent) matching
// .symtab _ZN7QObject10timerEventEP11QTimerEvent and
// _ZN7QObject10childEventEP11QChildEvent UND entries; void* here
// mangled to different names. All declared-only in this TU.
struct QMetaObject {
    // Full Qt 4.8.6 qobjectdefs.h Call (InvokeMetaMethod=0 ..
    // CreateInstance; moc_app_client.cpp stub arm spelling) so any
    // future qt_metacall definition here mangles/compares as stock;
    // declared-only in this TU, codegen-neutral.
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};
class QEvent;
class QObject;
class QTimerEvent;
class QChildEvent;
// Qt 4.8.6 QObjectData (qobject.h; moc_meta_object.cpp spelling):
// vptr +0x00, q_ptr +0x04, parent +0x08, children +0x0c (4B Qt4
// QList), flags word +0x10, postedEvents +0x14, metaObject +0x18.
// Only the metaObject pointer type is touched via d_ptr in the moc
// TUs; typed fields keep offsets identical to the reserved[] pad.
struct QObjectData {
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    uint32_t flags;          // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};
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
    QObjectData *d_ptr; // +0x04 (QScopedPointer<QObjectData> in Qt 4.8.6)
};

class CameraControl;

class CameraFacade : public QObject {
public:
    // _ZN12CameraFacade16staticMetaObjectE: OBJECT GLOBAL sec15
    // (.rodata) 16B @0x3e5e20, superdata _ZN7QObject16staticMetaObjectE @0x6a14b8 (.bss; _ZTI7QObject is @0x6a14d8),
    // stringdata _ZL31qt_meta_stringdata_CameraFacade 74B @0x3e5e30,
    // data _ZL25qt_meta_data_CameraFacade 100B @0x3e5e7c (canonical
    // moc_meta_object.cpp/ff_batch11_dialogs.cpp spelling; declared
    // only here -- no use in this TU, codegen-neutral).
    static const QMetaObject staticMetaObject;
    // _ZN12CameraFacade25staticMetaObjectExtraDataE @0x3e5f38 8B HIDDEN .rodata (SMO word3; paired with SMO @0x3e5e20 16B).
    // Real Qt4.8.6 QMetaObjectExtraData {objects*,static_metacall} 8B
    // (qobjectdefs.h:478); binary words {0,0x2715f5} match. Canonical
    // struct spelling (ff_batch9_moc16.cpp); prior void*const[2] 8B untyped.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall}
    // Member map verified against the stock ctor
    // _ZN12CameraFacadeC1Ev @0x230e60 (ffsdk::Mutex ctors at
    // +0x08/+0x20/+0x38/+0x50/+0x68/+0x80, `strb 0,[r4,#0x9b]`,
    // `str new CameraControl,[r4,#0x9c]`, mutex+0x68 locked around
    // `strb 0,[r4,#0x98]`) and D1 @0x23153c (same six Mutex dtors in
    // reverse, m_control delete at +0x9c). Names m_openMutex/
    // m_runningMutex/m_cameraRunning/m_control are camera_ui.cpp's
    // (accessors lock +0x20/+0x68 around the +0x98 byte).
    // m_shotMutex (+0x38): ffsdk::MutexLocker(&this+0x38) for the
    // whole doShotPicture @0x231f18 body (MutexLockerC1 @0x231f26).
    // m_shotThreadMutex (+0x80): MutexLocker(&this+0x80) in
    // startShotPictureThread @0x231a08 guarding the +0x9b flag
    // (checked @0x231a18, set 1 @0x231bf2 before thread spawn).
    // +0x08/+0x50 Mutexes have no locker in any CameraFacade method
    // (verified: no `add.w r?,this,#0x08/#0x50` locker in any of the
    // 15 CameraFacade methods in firmwareExe; ctor/D1 only). No
    // binary evidence names them; spelled m_mutex0/m_mutex3 per
    // camera_ui.cpp canonical (renamed from pad_mtx0/pad_mtx3,
    // same offsets -- a pure rename, no semantic name guessed);
    // types/offsets are the verified part (24B
    // ffsdk::Mutex at +0x08/+0x50, ctor @0x230e76/@0x230e94, D1
    // reverse-order dtors). The named neighbours m_shotMutex/
    // m_shotThreadMutex (this file) cover the other four slots.
    // Total sizeof stays 0xa0 (ff_batch11_mainwindow.cpp /
    // ff_batch11_dialogs.cpp pad[0xa0-sizeof(QObject)]).
    ffsdk::Mutex m_mutex0;         // +0x08 (unnamed Mutex slot)
    ffsdk::Mutex m_openMutex;      // +0x20 (24B -> 0x38, camera_ui.cpp)
    ffsdk::Mutex m_shotMutex;      // +0x38 (doShotPicture MutexLocker)
    ffsdk::Mutex m_mutex3;         // +0x50 (unnamed Mutex slot)
    ffsdk::Mutex m_runningMutex;   // +0x68 (24B -> 0x80, camera_ui.cpp)
    ffsdk::Mutex m_shotThreadMutex; // +0x80 (startShotPictureThread MutexLocker)
    bool m_cameraRunning;          // +0x98 (ctor strb under m_runningMutex)
    uint8_t pad_99[0x02];          // +0x99..+0x9a
    bool m_shotThreadStarted;      // +0x9b (ctor strb 0 @0x230eb0; startShotPictureThread sets 1 under m_shotThreadMutex)
    CameraControl *m_control;      // +0x9c (ctor stores new CameraControl)
    CameraFacade();
    virtual ~CameraFacade();
    void startShotPictureThread();
    // Qt4 signals per staticMetaObject (_ZL31qt_meta_stringdata_
    // CameraFacade @0x3e5e30 74B; data @0x3e5e7c 100B): bodies
    // _ZN12CameraFacade20sig_mainCameraStatusEb @0x271639 (38B),
    // _ZN12CameraFacade22sig_cameraHappendErrorEv @0x271661 (16B).
    void sig_mainCameraStatus(bool);
    void sig_cameraHappendError();
};

// Offset/size guards: fail at compile time if the stub QObject above
// drifts from the stock 0xa0 total. Guarded for LP64 hosts (stock
// target is arm32-thumb; 4B vptr/d_ptr/pointers assumed).
#if !defined(__LP64__) && !defined(_WIN64)
static_assert(sizeof(CameraFacade) == 0xa0, "CameraFacade sizeof 0xa0");
static_assert(sizeof(ffsdk::Mutex) == 0x18, "ffsdk::Mutex sizeof 0x18");
static_assert(offsetof(CameraFacade, m_openMutex) == 0x20, "CameraFacade m_openMutex +0x20");
static_assert(offsetof(CameraFacade, m_runningMutex) == 0x68, "CameraFacade m_runningMutex +0x68");
static_assert(offsetof(CameraFacade, m_shotMutex) == 0x38, "CameraFacade m_shotMutex +0x38");
static_assert(offsetof(CameraFacade, m_shotThreadMutex) == 0x80, "CameraFacade m_shotThreadMutex +0x80");
static_assert(offsetof(CameraFacade, m_mutex0) == 0x08, "CameraFacade m_mutex0 +0x08");
static_assert(offsetof(CameraFacade, m_mutex3) == 0x50, "CameraFacade m_mutex3 +0x50");
static_assert(offsetof(CameraFacade, m_cameraRunning) == 0x98, "CameraFacade m_cameraRunning +0x98");
static_assert(offsetof(CameraFacade, m_shotThreadStarted) == 0x9b, "CameraFacade m_shotThreadStarted +0x9b");
static_assert(offsetof(CameraFacade, m_control) == 0x9c, "CameraFacade m_control +0x9c");
#endif

// ---- Cluster (a): Singleton<CameraFacade> weak instantiation ----
// 0x00060998 (ffsdk::Singleton<CameraFacade>::instanceEv, 96B W;
// explicit instantiation is not a definition, so no ADDRESS anchor
// here -- binding lives in rebrew-functions.toml file= this file).
template CameraFacade *ffsdk::Singleton<CameraFacade>::instance();

// Config/GetConfigFile declarations mirror ff_batch11_mainwindow.cpp
// (same extern getConfigFile() symbol); only getCameraStatus() is
// called in this TU (startCamera, 0x00055754).
class Config {
public:
    bool getCameraStatus();
};

class GetConfigFile {
public:
    // Binary: ctor _ZN13GetConfigFileC1Ev @0xf8358 `str r0,[r4,#0]`
    // (Config::getInstance() result at +0), configFile() @0xf8374
    // `ldr r0,[r0,#0]`; singleton _ZZ13getConfigFilevE13getConfigFile
    // 4B @0x6a1fa8 (.bss). Empty class was 1B. Canonical spelling
    // ff_batch8_ui_dialogs.cpp/ff_batch9_polish.cpp/print_ui.cpp.
    // Codegen-neutral here (only the getConfigFile()->configFile()
    // chain is called; m_cfg never accessed directly).
    Config *m_cfg; // +0x00
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

// Stock base chain (moc_meta_object.cpp/main_window.cpp):
// MainWindow:QMainWindow:QWidget:QObject (_ZTI10MainWindow base
// _ZTI11QMainWindow). Prior empty QMainWindow stub made that real
// base unreachable. Empty intermediates add no members (sizeof stays
// the QObject stub 0x08 on arm32); this TU only calls non-virtual
// openCamera/slot_cameraNotifyEvent (no member access/virtual
// call/RTTI), so the chain is codegen-neutral here.
class QWidget : public QObject {
public:
    // Stock slot5 owner for QWidget-derived classes
    // (_ZN7QWidget5eventEP6QEvent; DrawWidget slot5
    // @0x2f33c, MainWindow slot5 QMainWindow::event
    // @0x2ec3c in MainWindow.h). Redeclaration keeps slot5
    // (no new slot); declared-only here (this TU calls only
    // non-virtual MainWindow methods), so codegen-neutral.
    virtual bool event(QEvent *);
};
class QMainWindow : public QWidget {
public:
    // Stock slot5 override for MainWindow (MainWindow.h
    // slot5 @0x2ec3c QMainWindow::event); same slot, no new
    // slot. Declared-only here, codegen-neutral.
    virtual bool event(QEvent *);
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow @0x3d47fc base _ZTI11QMainWindow @0x6a12f8; _ZTV10MainWindow 256B @0x3d4808; staticMetaObject 16B .rodata @0x3d2c20 {super _ZN11QMainWindow16staticMetaObjectE @0x6a1260, _ZL29qt_meta_stringdata_MainWindow 4060B @0x3d2c30, _ZL23qt_meta_data_MainWindow 3040B @0x3d3c0c, extra _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908}; declared-only here (no member access/virtual call/RTTI in this TU)
public:
    static const QMetaObject staticMetaObject;
    // _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908 8B HIDDEN .rodata (SMO word3 extradata={0,0x266895}; paired with SMO @0x3d2c20 16B).
    // Real Qt4.8.6 QMetaObjectExtraData {objects*,static_metacall} 8B
    // (qobjectdefs.h:478); canonical struct spelling (ff_batch9_moc16.cpp).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall}
    void openCamera();
    void slot_cameraNotifyEvent(dev_action_t act);
    void startOpenShotPicture();
    void startCamera();
};

// ---- Cluster (b): MainWindow methods (stock mainWindow.cpp TU) ----
// ADDRESS: FIRMWAREEXE 0x000457d4
// SYMBOL: _ZN10MainWindow20startOpenShotPictureEv
void MainWindow::startOpenShotPicture()
{
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
}

// ADDRESS: FIRMWAREEXE 0x00055754
// SYMBOL: _ZN10MainWindow11startCameraEv
void MainWindow::startCamera()
{
    if (getConfigFile()->configFile()->getCameraStatus()) {
        openCamera();
    }
    ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
    slot_cameraNotifyEvent(DEV_ADD);
}
