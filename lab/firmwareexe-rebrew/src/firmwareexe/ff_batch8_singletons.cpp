#include <stdint.h>
#include <stddef.h>
#include <memory>

// TU layout: ffsdk::Singleton<CameraFacade>::instance (0x00060998) +
// MainWindow::startOpenShotPicture (0x000457d4) / startCamera (0x00055754),
// all -O2 (rebrew-functions.toml). Not one original TU: VAs are disjoint
// (MainWindow cluster lives in main_window.cpp; do not merge further
// without the reference binary). Kept as the Singleton<CameraFacade>
// instantiation cluster that the two MainWindow methods call into.

namespace ffsdk {

// ffsdk::Mutex is 0x18 bytes: Singleton<T>::m_mutex is 24B in .bss
// (main_window.cpp: _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE
// 24B @0x6a189c). Only MutexLocker touches it, via lock/unlock
// calls whose bodies live elsewhere; storage stays opaque bytes
// here (do not name invented fields without binary evidence).
class Mutex {
public:
    uint8_t storage[0x18];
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
    enum Call { InvokeMetaMethod = 0 };
};
class QEvent;
class QTimerEvent;
class QChildEvent;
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
    void *d_ptr;
};

class CameraFacade : public QObject {
public:
    // pad_08: bytes after QObject (vptr+d_ptr, 8B in this stub) up to
    // the stock sizeof 0xa0 (ff_batch11_mainwindow.cpp /
    // ff_batch11_dialogs.cpp pad[0xa0-sizeof(QObject)], ctor VA
    // evidenced there). Named by offset, not opaque `pad`.
    uint8_t pad_08[0xa0 - sizeof(QObject)];
    CameraFacade();
    virtual ~CameraFacade();
    void startShotPictureThread();
};

// Offset/size guards: fail at compile time if the stub QObject above
// drifts from the stock 0xa0 total (holds for any pointer size: the
// pad expression absorbs vptr+d_ptr).
static_assert(sizeof(CameraFacade) == 0xa0, "CameraFacade sizeof 0xa0");

// 0x00060998 (ffsdk::Singleton<CameraFacade>::instance; explicit
// instantiation is not a definition, so no ADDRESS anchor here -
// anchor lives in rebrew-functions.toml)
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
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow {
public:
    void openCamera();
    void slot_cameraNotifyEvent(dev_action_t act);
    void startOpenShotPicture();
    void startCamera();
};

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
