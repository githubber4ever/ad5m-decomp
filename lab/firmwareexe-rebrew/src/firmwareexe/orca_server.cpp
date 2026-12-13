#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <string>

enum Icon_Type {
    ICON_NONE = 0
};

class QString {
public:
    void *d;
    QString(const QString &other);
    ~QString();
};

class QObject;

struct QMetaObject {
    enum Call {
        InvokeMetaMethod,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

struct QObjectData {
    uint8_t pad[0x18];
    QMetaObject *metaObject;
};

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();

    QObjectData *d_ptr;
};

namespace ffsdk {
// Canonical layout per ffsdk.cpp:162: one pthread_mutex_t (0x18 on
// ARM32). Replaces opaque pad[0x24] (no member follows m_progressMutex
// in OrcaServer, so +0x21c and every lock offset are unchanged).
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
}

class Config {
public:
    void setPrinterName(const std::string &name);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow {
public:
    void setPrinterName();
};

extern MainWindow *g_mainWindow;

static const char qt_meta_stringdata_OrcaServer[] = "OrcaServer\0";

class OrcaServer : public QObject {
public:
    static const QMetaObject staticMetaObject;

    uint8_t pad0[0x210];
    int m_downloadProgress;     // +0x218
    ffsdk::Mutex m_progressMutex; // +0x21c

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void doReName(std::string name);
    void setUploadProgress(int cur, int total);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);

    void sig_printStateClear(std::string _t1);
    void sig_printAction(std::string _t1);
    void sig_regSuccess();
    void emitStateControl(std::string _t1);
    void emitChangeUserInfo(std::string _t1, std::string _t2);
    void emitCameraControl(std::string _t1);
    void emitLightControl(std::string _t1);
    void emitReName(std::string _t1);
    void emitCalibration(std::string _t1, std::string _t2);
    void emitPowerOff(std::string _t1, int _t2);
    void emitCircleFanControl(std::string _t1, std::string _t2);
    void emitTemperatureControl(int _t1, int _t2, int _t3, int _t4);
    void emitPrintAction(std::string _t1, std::string _t2);
    void emitPrintSetControl(float _t1, int _t2, int _t3, int _t4);
    void sig_notifyWanBind();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
};

// ADDRESS: FIRMWAREEXE 0x001e8204
// SYMBOL: _ZN10OrcaServer8doReNameESs
void OrcaServer::doReName(std::string name)
{
    getConfigFile()->configFile()->setPrinterName(name);
    g_mainWindow->setPrinterName();
}

// ADDRESS: FIRMWAREEXE 0x001e8228
// SYMBOL: _ZN10OrcaServer17setUploadProgressEii
void OrcaServer::setUploadProgress(int cur, int total)
{
    m_progressMutex.lock();
    m_downloadProgress = (int)((float)cur / (float)total * 100.0f);
    m_progressMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001e8298
// SYMBOL: _ZN10OrcaServer26setCurrentDownloadProgressEi
void OrcaServer::setCurrentDownloadProgress(int val)
{
    m_progressMutex.lock();
    m_downloadProgress = val;
    m_progressMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001e82b8
// SYMBOL: _ZN10OrcaServer26getCurrentDownloadProgressERi
void OrcaServer::getCurrentDownloadProgress(int &val)
{
    m_progressMutex.lock();
    val = m_downloadProgress;
    m_progressMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x00270378
// SYMBOL: _ZNK10OrcaServer10metaObjectEv
const QMetaObject *OrcaServer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x002703d4
// SYMBOL: _ZN10OrcaServer19sig_printStateClearESs
void OrcaServer::sig_printStateClear(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x002703f4
// SYMBOL: _ZN10OrcaServer15sig_printActionESs
void OrcaServer::sig_printAction(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270414
// SYMBOL: _ZN10OrcaServer14sig_regSuccessEv
void OrcaServer::sig_regSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x00270424
// SYMBOL: _ZN10OrcaServer16emitStateControlESs
void OrcaServer::emitStateControl(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270444
// SYMBOL: _ZN10OrcaServer18emitChangeUserInfoESsSs
void OrcaServer::emitChangeUserInfo(std::string _t1, std::string _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270464
// SYMBOL: _ZN10OrcaServer17emitCameraControlESs
void OrcaServer::emitCameraControl(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270484
// SYMBOL: _ZN10OrcaServer16emitLightControlESs
void OrcaServer::emitLightControl(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// ADDRESS: FIRMWAREEXE 0x002704a4
// SYMBOL: _ZN10OrcaServer10emitReNameESs
void OrcaServer::emitReName(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// ADDRESS: FIRMWAREEXE 0x002704c4
// SYMBOL: _ZN10OrcaServer15emitCalibrationESsSs
void OrcaServer::emitCalibration(std::string _t1, std::string _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x002704e4
// SYMBOL: _ZN10OrcaServer12emitPowerOffESsi
void OrcaServer::emitPowerOff(std::string _t1, int _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270508
// SYMBOL: _ZN10OrcaServer20emitCircleFanControlESsSs
void OrcaServer::emitCircleFanControl(std::string _t1, std::string _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270528
// SYMBOL: _ZN10OrcaServer22emitTemperatureControlEiiii
void OrcaServer::emitTemperatureControl(int _t1, int _t2, int _t3, int _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270560
// SYMBOL: _ZN10OrcaServer15emitPrintActionESsSs
void OrcaServer::emitPrintAction(std::string _t1, std::string _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270580
// SYMBOL: _ZN10OrcaServer19emitPrintSetControlEfiii
void OrcaServer::emitPrintSetControl(float _t1, int _t2, int _t3, int _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// ADDRESS: FIRMWAREEXE 0x002705b8
// SYMBOL: _ZN10OrcaServer17sig_notifyWanBindEv
void OrcaServer::sig_notifyWanBind()
{
    QMetaObject::activate(this, &staticMetaObject, 14, 0);
}

// ADDRESS: FIRMWAREEXE 0x002705c8
// SYMBOL: _ZN10OrcaServer30sig_cloudDownloadProgressCloseEv
void OrcaServer::sig_cloudDownloadProgressClose()
{
    QMetaObject::activate(this, &staticMetaObject, 15, 0);
}

// ADDRESS: FIRMWAREEXE 0x002705d8
// SYMBOL: _ZN10OrcaServer29sig_cloudDownloadProgressShowE7QStringS0_b
void OrcaServer::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270604
// SYMBOL: _ZN10OrcaServer32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
void OrcaServer::sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}

// ADDRESS: FIRMWAREEXE 0x00270628
// SYMBOL: _ZN10OrcaServer19sig_cloudstartprintE7QStringbbb
void OrcaServer::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// ADDRESS: FIRMWAREEXE 0x002714ac
// SYMBOL: _ZN10OrcaServer11qt_metacastEPKc
void *OrcaServer::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_OrcaServer))
        return static_cast<void*>(const_cast<OrcaServer*>(this));
    return QObject::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x002714d8
// SYMBOL: _ZN10OrcaServer11qt_metacallEN11QMetaObject4CallEiPPv
int OrcaServer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 30)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 30;
    }
    return _id;
}
