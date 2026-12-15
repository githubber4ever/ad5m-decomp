// OrcaServer cohesive TU (27 anchored bodies, 27 toml-bound
// rows, -O2): impl subset 0x001e8204-0x001e82b8 (doReName/
// setUploadProgress/setCurrentDownloadProgress/
// getCurrentDownloadProgress) + doLightControl @0x001e7fdc and
// getStatusString @0x001e82d8 (source-recovered unanchored
// near-miss bodies below; SIZE registration pending toml lane)
// + moc signals/
// metaObject 0x00270378-0x00270628 + qt_static_metacall
// 0x00270660 + metacast/metacall 0x002714ac/0x002714d8
// (moc_orcaServer.cpp STT_FILE). qt_meta_stringdata_OrcaServer
// ties signals to metaObject; kept as one class-owned TU (impl +
// moc in original neighbouring TUs, merged -O2 only; splitting
// needs toml rebind outside this lane's scope).
// Attribution: first-party moc/app output (not library rows). All
// 27 toml-bound rows here are kind="FUNCTION" (RELOC), including
// qt_static_metacall @0x00270660 (3658B RELOC, Qt-include cflags),
// bound via `rebrew source register` on this file; do not retag
// as LIBRARY -- symbol
// _ZN10OrcaServer18qt_static_metacallE... is first-party moc
// output (GLOBAL HIDDEN FUNC, moc_orcaServer.cpp), not a Qt
// 4.8.6 template (Qt is DT_NEEDED).
// Qt 4.8.6 is
// DT_NEEDED; no Qt library rows in this TU.
// Consolidation re-verified 2026-12-15: impl cluster (0x1e7fdc..
// 0x1e82d8) and moc cluster (0x270378..0x2714d8) stay in this one
// class-owned TU (-O2 both, toml-verified); splitting moc_* rows
// to ff_batch9_moc03.cpp needs toml rehome (outside lane scope).
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <string>

// Canonical per ff_batch11_print_wifi.cpp / moc_app_client.cpp
// (Icon_Type_Error=1, Icon_Type_Success=2); this TU's signal emitter
// only forwards the value, so spelling cannot alter its codegen.
// No zero enumerator named (moc_app_client.cpp canonical):
// Icon_Type_Error=1, Icon_Type_Success=2 only.
enum Icon_Type {
    Icon_Type_Error = 1,
    Icon_Type_Success = 2
};

// Real Qt 4.8.6 headers when built with the Qt include path
// (__has_include pattern as ff_batch9_free_funcs.cpp); stub fallback
// below reproduces the exact refcount sequences under the default
// no-Qt cflags recorded in rebrew-functions.toml. Qt 4.8.6
// qstring.h:725,880 copy-ctor/dtor inline the QBasicAtomicInt
// ref/deref ldrex/strex loops (Data.ref at +0; free() on
// deref-to-zero). Out-of-line declaration compiled
// qt_static_metacall 174B short: stock inlines the refcount
// sequence at every QString-by-value dispatch case
// (e.g. sig_cloudstartprint @0x270628).
// Only <QtCore/QString> is taken from real Qt here: the
// QMetaObject/QObject stubs below are layout-critical moc stubs
// (vtable slot order, 16B staticMetaObject) and must stay minimal.
// The no-Qt QBasicAtomicInt fallback below uses __atomic_*_fetch
// builtins (no inline asm), which Linaro 4.9.4 expands to the same
// ldrex/strex loop at -O2; verified RELOC-identical for this TU.
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#else
struct QBasicAtomicInt {
    volatile int _q_value;
    bool ref() {
        return __atomic_add_fetch(&_q_value, 1, __ATOMIC_RELAXED) != 0;
    }
    bool deref() {
        return __atomic_sub_fetch(&_q_value, 1, __ATOMIC_RELAXED) != 0;
    }
};
class QString {
public:
    struct Data {
        QBasicAtomicInt ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
    };
    Data *d;
    QString(const QString &other) : d(other.d) { d->ref.ref(); }
    QString(const char *ch);
    ~QString() { if (!d->ref.deref()) free(d); }
    static void free(Data *dd);
    static Data *fromAscii_helper(const char *, int);
};
#endif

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

// Qt 4.8.6 QObjectData (third_party/qt qobject.h:87-112): vptr +0x00,
// q_ptr +0x04, parent +0x08, QList children +0x0c (4B), flags +0x10,
// postedEvents +0x14, metaObject +0x18. Only metaObject is read here
// (OrcaServer::metaObject @0x270378); naming the head slots keeps
// +0x18 evidenced instead of an opaque pad (all 4B slots).
struct QObjectData {
    virtual ~QObjectData();
    QObject *q_ptr;      // +0x04
    QObject *parent;     // +0x08
    void *children;      // +0x0c QList<QObject*> (single Data* on ARM32)
    uint32_t flags;      // +0x10 bitfields (isWidget etc.)
    int postedEvents;    // +0x14
    QMetaObject *metaObject; // +0x18
};

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();

    QObjectData *d_ptr;
};

/* Binary _ZL29qt_meta_stringdata_OrcaServer @0x3e5420, 1255B
 * (.rodata sec15): classname + 29 method signatures/tags in
 * qt_meta_data_OrcaServer order (19 signals, indices 0-18). */
static const char qt_meta_stringdata_OrcaServer[1255] =
    "OrcaServer\0"
    "\0"
    "action\0"
    "sig_printStateClear(std::string)\0"
    "sig_printAction(std::string)\0"
    "sig_regSuccess()\0"
    "video\0"
    "emitStateControl(std::string)\0"
    "name,avatar\0"
    "emitChangeUserInfo(std::string,std::string)\0"
    "emitCameraControl(std::string)\0"
    "status\0"
    "emitLightControl(std::string)\0"
    "rename\0"
    "emitReName(std::string)\0"
    "level,vibration\0"
    "emitCalibration(std::string,std::string)\0"
    "off,timeout\0"
    "emitPowerOff(std::string,int)\0"
    "internal,external\0"
    "emitCircleFanControl(std::string,std::string)\0"
    "bed,right,left,chamber\0"
    "emitTemperatureControl(int,int,int,int)\0"
    "id,action\0"
    "emitPrintAction(std::string,std::string)\0"
    "zoffset,speed,chamber,coolling\0"
    "emitPrintSetControl(float,int,int,int)\0"
    "sig_notifyWanBind()\0"
    "sig_cloudDownloadProgressClose()\0"
    ",,\0"
    "sig_cloudDownloadProgressShow(QString,QString,bool)\0"
    ",\0"
    "sig_cloudDownloadErrorDialogShow(Icon_Type,QString)\0"
    "path,isLocal,isPrintNow,isLevel\0"
    "sig_cloudstartprint(QString,bool,bool,bool)\0"
    "state\0"
    "doStateControl(std::string)\0"
    "doLightControl(std::string)\0"
    "doReName(std::string)\0"
    "doCalibration(std::string,std::string)\0"
    "doPowerOff(std::string,int)\0"
    "doCircleFanControl(std::string,std::string)\0"
    "doTemperatureControl(int,int,int,int)\0"
    "doPrintAction(std::string,std::string)\0"
    "doPrintSetControl(float,int,int,int)\0"
    "doCameraControl(std::string)\0"
    "doChangeUserInfo(std::string,std::string)\0"
    // No trailing "\0" literal: the array initializer's implicit
    // terminator supplies the final empty-string NUL. With it the
    // object is 1256B; binary _ZL29qt_meta_stringdata_OrcaServer
    // @0x3e5420 is 1255B .rodata (.symtab), bytes identical.
;

// Stock _ZTV10OrcaServer @0x3e5bb8 (56B = 0x38, 12 slots + 2 header,
// .rodata): offset-to-top 0, _ZTI10OrcaServer @0x3e5bac (12B, base
// _ZTI7QObject), then slots metaObject/qt_metacast/qt_metacall/D1/D0
// followed by the inherited QObject event/eventFilter/... slots.
// This TU's QObject stub (~QObject declared last) emits only the
// first 5 slots in the same order (local vtable 0x1c incl header,
// _ZTI10OrcaServer 0xc); do not reorder virtuals.
// staticMetaObject @0x3e5410 (16B) = {&QObject::staticMetaObject
// 0x6a14b8, stringdata 0x3e5420 (1255B), data 0x3e5908 (660B, 30
// methods/19 signals), extradata 0x3e5bf0}; activate indices 0-18
// below match qt_meta_data_* method order exactly.
// Sole-owner decl-only types for the impl bodies below
// (ffsdk::Mutex layout, Config/GetConfigFile for doReName,
// QPaintDevice/QWidget/QMainWindow/MainWindow singleton,
// APIType for SerialObject::sendGcodeCmd) grouped here with
// the SerialObject/ErrorDialog/HttplibServerBytes stubs
// directly above OrcaServer; moved verbatim (codegen-neutral
// decls only, bodies below unchanged, toml unchanged).
namespace ffsdk {
// Canonical layout per ffsdk.cpp:295: one pthread_mutex_t (0x18 on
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

// Binary: _ZTI10MainWindow base is _ZTI11QMainWindow (ff_batch9_qwidget_thunks.cpp,
// ff_batch10_ui_core.cpp; ff_batch11_mainwindow.cpp reads m_serial at
// +0x14 through the QWidget part); doReName only calls
// setPrinterName() on the singleton, so the base cannot alter it.
// QWidget head per ff_batch7_ui.cpp (real Qt 4.8.6 shape):
// QObject 8B + QPaintDevice 8B at +8 + QWidgetData *data at +0x10,
// sizeof 0x14; named head replaces the opaque pad[0x14].
class QPaintDevice {
public:
    uint16_t painters; // protected ushort painters (qpaintdevice.h:109)
    virtual ~QPaintDevice();
};

class QWidget : public QObject, public QPaintDevice {
public:
    void *data; // +0x10 QWidgetData* (qwidget.h private `data`)
};

class QMainWindow : public QWidget {
};

enum APIType { APIType_0 = 0 };

class MainWindow : public QMainWindow {
public:
    // Binary singleton _ZN10MainWindow14instMainWindowE @0x6a1878
    // (.bss sec26, 4B OBJECT): doReName loads it (movw 0x1878/movt 0x6a).
    // No g_mainWindow symbol exists in firmwareExe .symtab.
    static MainWindow *instMainWindow;
    void setPrinterName();
    void setOpenLed(bool open);
    int getMainMachineStatus();
};


// Sole-owner decl-only types used by this TU's bodies, grouped
// with the class layout (consolidation, codegen-neutral: no
// member/vtable emission; only the OrcaServer bodies below
// reference them):
// - SerialObject: ctor @0x1e8484 stores SerialObject::getInstance()
//   (0xb8d60, fromAscii @0x3a7d10) at +0x1a8 and doLightControl/
//   doCircleFanControl @0x1e7fdc deref it (+0x14 QString arg).
// - ErrorDialog: binary singleton _ZN11ErrorDialog15instErrorDialogE
//   @0x6a24d0 (.bss, 4B OBJECT); getStatusString @0x1e82d8 loads it
//   and tests for null only (no member deref).
// Canonical RTTI bases (_ZTI12SerialObject base _ZTI7QObject,
// _ZTI11ErrorDialog base _ZTI7QDialog; include/classes/
// SerialObject.h / ErrorDialog.h). Pointer-only here (m_serial
// +0x1a8 deref of the non-virtual sendGcodeCmd
// _ZN12SerialObject12sendGcodeCmdE7QStringb7APITypebb @0xba024,
// and instErrorDialog @0x6a24d0 null test only): the bases add
// no member accessed in this TU, so no offset/codegen change.
class SerialObject : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
};

class QDialog : public QWidget {
};

class ErrorDialog : public QDialog {
public:
    static ErrorDialog *instErrorDialog;
};

// httplib::Server subobject footprint: OrcaServer dtor @0x1e8c32
// calls _ZN7httplib6ServerD1Ev(this+8), and that dtor's last
// member touches stay below Server+0x190, ending exactly where
// OrcaServer's own QString pair starts (+0x198). Only the byte
// extent is modelled here; Server internals are library-owned.
struct HttplibServerBytes {
    uint8_t bytes[0x190];
};

class OrcaServer : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN10OrcaServer25staticMetaObjectExtraDataE @0x3e5bf0 8B GLOBAL
    // HIDDEN .rodata (SMO word3 extradata={0, qt_static_metacall
    // @0x270661 Thumb}; .symtab OBJECT 8 sec15). Real Qt 4.8.6 type
    // is QMetaObjectExtraData {objects*, static_metacall} (8B ARM32;
    // ff_batch9_moc03.cpp/moc_show_camera_picture.cpp precedent) --
    // a lone `const void*` would type it 4B. Decl-only here
    // (definition lives in the moc TU), so this is size-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;

    // Ctor/dtor-verified decomposition (@0x1e8484 ctor, @0x1e8b38
    // dtor): QObject 8B, then httplib::Server at +0x08 (dtor
    // Server::~Server(this+8) @0x1e8c32, ctor zero-init of its
    // handler maps/vectors @0x1e84d6..), then the members below.
    // QString pair: initIPAddress(QString) @0x1e99cc passes
    // this+0x198 to QString ops (@0x1e9a50); ctor stores the
    // empty rep @0x6a1598 at +0x198/+0x19c with refcount incref
    // (@0x1e8624/@0x1e863a) and assigns +0x19c (@0x1e86ee).
    // +0x1a0 bool zeroed in ctor (@0x1e86fa); +0x1a1 is the
    // setLanMode(bool) store (@0x1e8c8e strb [r6,#417]); +0x1a4
    // int zeroed (@0x1e86fe). SerialObject* from getInstance
    // store @0x1e86b6. Three std::string at +0x1ac/+0x1b0/+0x1b4:
    // ctor stores empty-rep-minus-12 @0x6a12ac (@0x1e865a..62),
    // assigns getPrinterSerialNumber() result (Config::
    // getPrinterSerialNumber @0xeec7c via getConfigFile()
    // @0xf8300/configFile() @0xf8374) to this+0x1ac (@0x1e8728),
    // a formatted literal-pair string to this+0x1b0 (@0x1e87b8),
    // and getEtcMacAddress() result (@0xa21ec) to this+0x1b4
    // (@0x1e8828), and
    // dtor _M_dispose's each @0x1e8bd0..ec. Five ffsdk::Mutex
    // contiguous at 0x18 spacing (24B pthread_mutex_t): ctor
    // @0x278e00 inits at +0x1b8/@0x1e8672/+0x1e8/+0x200/+0x21c,
    // dtor destroys in reverse @0x1e8ba8..bcc -- no inter-mutex
    // pad exists. Progress pair pinned at +0x218/+0x21c.
    HttplibServerBytes m_httpServer; // +0x08..0x198 (httplib::Server)
    QString m_ipAddress;             // +0x198 (initIPAddress target @0x1e99cc/@0x1e9a50)
    QString m_qs_19c;                // +0x19c (ctor assign @0x1e86ee)
    bool m_bool_1a0;                 // +0x1a0 (ctor zero @0x1e86fa)
    bool m_lanMode;                  // +0x1a1 (setLanMode @0x1e8c8e)
    uint8_t pad_1a2[2];              // +0x1a2..0x1a4
    int m_int_1a4;                   // +0x1a4 (ctor zero @0x1e86fe)
    SerialObject *m_serial;          // +0x1a8 (getInstance store @0x1e86b6)
    std::string m_printerSerialNumber; // +0x1ac (getPrinterSerialNumber assign @0x1e8728)
    std::string m_str_1b0;           // +0x1b0 (formatted literal-pair assign @0x1e87b8)
    std::string m_etcMacAddress;     // +0x1b4 (getEtcMacAddress assign @0x1e8828)
    ffsdk::Mutex m_mutex_1b8;        // +0x1b8
    ffsdk::Mutex m_mutex_1d0;        // +0x1d0
    ffsdk::Mutex m_mutex_1e8;        // +0x1e8
    ffsdk::Mutex m_mutex_200;        // +0x200
    int m_downloadProgress;          // +0x218
    ffsdk::Mutex m_progressMutex;    // +0x21c

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void doReName(std::string name);
    // qt_meta_data_OrcaServer @0x3e5908 (30 methods, 19 signals):
    // slots 19..29 in meta order (see qt_static_metacall below).
    // Bodies are unmatched elsewhere (doOrcaServer TU), declared
    // here only for the moc dispatch signature.
    void doStateControl(std::string _t1);
    void doLightControl(std::string _t1);
    void doCalibration(std::string _t1, std::string _t2);
    void doPowerOff(std::string _t1, int _t2);
    void doCircleFanControl(std::string _t1, std::string _t2);
    void doTemperatureControl(int _t1, int _t2, int _t3, int _t4);
    void doPrintAction(std::string _t1, std::string _t2);
    void doPrintSetControl(float _t1, int _t2, int _t3, int _t4);
    void doCameraControl(std::string _t1);
    void doChangeUserInfo(std::string _t1, std::string _t2);
    std::string getStatusString();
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

// OrcaServer impl subset (orcaServer.cpp TU, -O2; VA order).
// doLightControl @0x001e7fdc (_ZN10OrcaServer14doLightControlESs,
// 262B stock): deliberately unanchored (no ADDRESS/SYMBOL lines, no
// toml row -- registration writes rebrew-functions.toml, outside
// this lane's writable scope). Candidate is 308B (0x134, Qt-include
// cflags): stock inlines the first QString dtor deref loop but calls
// out-of-line QString::~QString (_ZN7QStringD1Ev @0x3ca10) in the
// close branch + the _t1 cleanup landing pad, and emits no landing
// pad for its own outgoing calls; the real Qt 4.8.6 inline dtor used
// here inlines both branches and adds a landing pad (+46B). Forcing
// the out-of-line shape in-source would need a non-inline dtor decl,
// which breaks qt_static_metacall's 3658B RELOC match (it relies on
// the inline refcount sequence in every QString-by-value case) --
// do not "fix" by decl change. Strings verified vs stock .rodata:
// open/close compares + SET_LED ... WHITE=1/0 fromAscii args.
void OrcaServer::doLightControl(std::string _t1)
{
    if (_t1.compare("open") == 0) {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
    } else if (_t1.compare("close") == 0) {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, APIType_0, false, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x001e8204
// SYMBOL: _ZN10OrcaServer8doReNameESs
void OrcaServer::doReName(std::string name)
{
    getConfigFile()->configFile()->setPrinterName(name);
    MainWindow::instMainWindow->setPrinterName();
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

// getStatusString @0x001e82d8 (_ZN10OrcaServer15getStatusStringEv,
// 360B stock incl. 4B literal pool @0x1e843c): deliberately
// unanchored (no ADDRESS/SYMBOL lines, no toml row -- registration
// writes rebrew-functions.toml, outside this lane's writable scope).
// Candidate is 348B (0x15c + pool word): stock constructs each case
// string into a stack temp (add r0,sp,#4) then swaps its pointer
// word into the return slot (str [r4] at +0x60; error branch is the
// converse: direct into the return slot, temp allocator at sp,#4),
// while GCC 4.9.4 here constructs each case directly into the
// return slot (mov r0,r4 per block) and the error branch via temp
// (+return) -- net -12B. Case->string map
// verified instruction-by-instruction vs stock tbb table
// (0x15,0x7d,0x5d,0x4d,0x55,0x09,0x1d,0x09,0x2d,0x35,0x3d,0x15,0x15,
// 0x45,0x65,0x6d,0x25,0x75): 5/7 printing, 8 error, 11/12 ready,
// default (>17) ready -- identical to the switch below; the gap is
// return-value construction shape, not a wrong string.
std::string OrcaServer::getStatusString()
{
    if (ErrorDialog::instErrorDialog)
        return std::string("error");
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 0: return std::string("ready");
    case 1: return std::string("busy");
    case 2: return std::string("pause");
    case 3: return std::string("pausing");
    case 4: return std::string("canceling");
    case 5: return std::string("printing");
    case 6: return std::string("heating");
    case 7: return std::string("printing");
    case 8: return std::string("error");
    case 9: return std::string("cancel");
    case 10: return std::string("calibrate_doing");
    case 11: return std::string("ready");
    case 12: return std::string("ready");
    case 13: return std::string("completed");
    case 14: return std::string("downloading");
    case 15: return std::string("cloud_slicing");
    case 16: return std::string("sending");
    case 17: return std::string("unzipping");
    default: return std::string("ready");
    }
}

// moc_orcaServer.cpp TU (-O2; VA order): metaObject/signals/metacall.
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

// ADDRESS: FIRMWAREEXE 0x00270660
// SYMBOL: _ZN10OrcaServer18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void OrcaServer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        OrcaServer *_t = static_cast<OrcaServer *>(_o);
        switch (_id) {
        case 0: _t->sig_printStateClear((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 1: _t->sig_printAction((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 2: _t->sig_regSuccess(); break;
        case 3: _t->emitStateControl((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 4: _t->emitChangeUserInfo((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 5: _t->emitCameraControl((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 6: _t->emitLightControl((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 7: _t->emitReName((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 8: _t->emitCalibration((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 9: _t->emitPowerOff((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<int*>(_a[2]))); break;
        case 10: _t->emitCircleFanControl((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 11: _t->emitTemperatureControl((*reinterpret_cast<int*>(_a[1])), (*reinterpret_cast<int*>(_a[2])), (*reinterpret_cast<int*>(_a[3])), (*reinterpret_cast<int*>(_a[4]))); break;
        case 12: _t->emitPrintAction((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 13: _t->emitPrintSetControl((*reinterpret_cast<float*>(_a[1])), (*reinterpret_cast<int*>(_a[2])), (*reinterpret_cast<int*>(_a[3])), (*reinterpret_cast<int*>(_a[4]))); break;
        case 14: _t->sig_notifyWanBind(); break;
        case 15: _t->sig_cloudDownloadProgressClose(); break;
        case 16: _t->sig_cloudDownloadProgressShow((*reinterpret_cast<QString*>(_a[1])), (*reinterpret_cast<QString*>(_a[2])), (*reinterpret_cast<bool*>(_a[3]))); break;
        case 17: _t->sig_cloudDownloadErrorDialogShow((*reinterpret_cast<Icon_Type*>(_a[1])), (*reinterpret_cast<QString*>(_a[2]))); break;
        case 18: _t->sig_cloudstartprint((*reinterpret_cast<QString*>(_a[1])), (*reinterpret_cast<bool*>(_a[2])), (*reinterpret_cast<bool*>(_a[3])), (*reinterpret_cast<bool*>(_a[4]))); break;
        case 19: _t->doStateControl((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 20: _t->doLightControl((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 21: _t->doReName((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 22: _t->doCalibration((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 23: _t->doPowerOff((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<int*>(_a[2]))); break;
        case 24: _t->doCircleFanControl((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 25: _t->doTemperatureControl((*reinterpret_cast<int*>(_a[1])), (*reinterpret_cast<int*>(_a[2])), (*reinterpret_cast<int*>(_a[3])), (*reinterpret_cast<int*>(_a[4]))); break;
        case 26: _t->doPrintAction((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        case 27: _t->doPrintSetControl((*reinterpret_cast<float*>(_a[1])), (*reinterpret_cast<int*>(_a[2])), (*reinterpret_cast<int*>(_a[3])), (*reinterpret_cast<int*>(_a[4]))); break;
        case 28: _t->doCameraControl((*reinterpret_cast<std::string*>(_a[1]))); break;
        case 29: _t->doChangeUserInfo((*reinterpret_cast<std::string*>(_a[1])), (*reinterpret_cast<std::string*>(_a[2]))); break;
        default: ;
        }
    }
    (void)_a;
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
