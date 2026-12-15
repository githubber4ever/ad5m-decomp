#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <string>

// Real Qt 4.8.6 atomic header must precede QString::Data below: its
// inline ref()/deref() (qatomic_armv6.h ldrex/add.w/strex/teq.w) is
// the stock qstring.h path (@0x15fdfc/@0x164b44/@0x164bec). The old
// gate required POLAR_QT_ATOMIC_INCLUDE_OK, defined nowhere, and the
// include sat after QString, so the Qt path never compiled. When
// the Qt include path is absent the TU-local asm fallback below
// (identical loop shape) is used unchanged.
#if defined(__has_include) && __has_include(<QtCore/QBasicAtomicInt>)
#include <QtCore/QBasicAtomicInt>
#define POLAR_QT_ATOMIC 1
#else
#define POLAR_QT_ATOMIC 0
#endif

// TU layout: consolidated -O2 client/listener TUs, class-owned
// sections in per-class VA order (global VA order would interleave
// the three distinct original -O2 units): ServerListener
// 0x000f9a48..0x0026a920 (ServerListener.cpp body + moc_ServerListener
// VA 0x0026a4ac+), FlashClient 0x00102a08..0x0026ae64 (FlashClient.cpp
// body + moc_FlashClient VA 0x0026a950+), PolarClient
// 0x0015ef00..0x0026ca28 (PolarClient.cpp body + moc_PolarClient
// VA 0x0026c43c+). Provenance: .symtab STT_FILE + ARM mapping symbols
// (metadata/tu-coverage.txt: ServerListener.cpp 13/66, FlashClient.cpp
// 13/49, PolarClient.cpp 46/133 funcs; moc_* 14/16 each -- the two
// unmatched per moc TU are _GLOBAL__sub_I_ + qt_static_metacall in
// skeletons/moc_*.cpp, whose bodies sit unanchored in the moc range
// below: no toml row exists at 0x0026a5bc/0x0026aa2c/0x0026c558, so
// anchoring them here would need a toml row first, not an anchor).
// All 66 rows: -O2 (rebrew-functions.toml); moc methods kept with
// their owning class in this file. Do not merge -O0 ffsdk TUs here.
// Not consolidated further here: ~ServerListener D0 @0x000ffc48
// stays anchored in ff_batch7_dtors.cpp and its non-virtual
// thunks @0x000ffc40/@0x000ffc5c in ff_batch10_small.cpp (this TU
// defines no destructor); moving either needs a rebrew rehome of
// those rows plus flag unification. D1/D2 @0x000ffb60 (224B body)
// and FlashClient/PolarClient D1/D2 have no toml row or anchor in
// any TU (unbound symtab only), so they cannot be rehomed here.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0, symtab),
// VA position corrected 2026-12-15 (in-file only, bodies unchanged):
// class sections are VA-ordered within each class (body range
// then moc range 0x0026a4ac+/0x0026a950+/0x0026c43c+); each
// qt_static_metacall body is unanchored and sits in true stock
// VA position mid-signals (ServerListener @0x0026a5bc between
// sig_dialogOneButtonShow @0x0026a598 and sig_showMemoryList
// @0x0026a89c; FlashClient @0x0026aa2c between sig_cloudstartprint
// @0x0026a9f4 and sig_downloadfile @0x0026add4; PolarClient
// @0x0026c558 between sig_cloudDownloadErrorDialogShow @0x0026c534
// and sig_emitShotPic @0x0026c9dc), not after qt_metacast.
// Anchors (69 incl. 3 unbound: mustStopConnect 0x0015fdfc,
// OnOpened 0x00164b44, OnFailed 0x00164bec) unique; inline asm is
// only the no-Qt fallback ldrex/strex refcount loops below (Qt path
// uses the real QBasicAtomicInt::ref()). Remaining ServerListener/
// FlashClient/PolarClient rows outside this file stay put (toml
// file=, same -O2 base but different exact cflags, do not merge):
// ~ServerListener D0 0x000ffc48 + ~FlashClient 0x00103a48 +
// ~PolarClient 0x0015fbf0 in ff_batch7_dtors.cpp (bare -O2, matches
// this TU exactly, but the destination file is outside this lane's
// writable scope and a rehome writes rebrew-functions.toml, which
// only rebrew may write); non-virtual dtor thunks 0x000ffc40/
// 0x000ffc5c in ff_batch10_small.cpp (-O2 -std=gnu++11
// -ffunction-sections) and cmdReceived/dataReceived thunks
// 0x001020a0/0x000fff28 in ff_batch9_qwidget_thunks.cpp (bare -O2);
// FlashClient emit* 0x00102a2c/0x00102ab8 + PolarClient
// emitCloudDownloadProgressShow 0x0015ef3c in
// ff_batch11_serial_app.cpp (-O2 -std=gnu++11 -ffunction-sections
// + staged Qt includes); PolarClient sendCancelStatus 0x00168bfc in
// ff_batch9_config_str.cpp (-O2 -std=gnu++11 -ffunction-sections
// --param max-inline-insns-single=9). Short-name `source rehome`
// dry-runs for C++ methods but a real rehome writes the toml
// (never hand-edit it); see ff_batch7_app.cpp header. Keep split.

// Canonical names per ErrorDialog.h / ff_batch11_dialogs.cpp
// (Icon_Type_0=0/1/2, ctor mangling E9Icon_Type) and
// main_window.cpp / ServerListener.h (Machine_Status_Idle=0,
// Machine_Status_CloudLoading=16). Former ICON_NONE/MACHINE_IDLE
// matched only this TU's stub; enumerator names do not mangle,
// values unchanged, so codegen is identical.
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};

struct StatusRsp;

// DownLoadFile (slot_checkNetwork passes +0x08 as this to
// abortDownloadFile @0x16792e); layout unused in this TU.
class DownLoadFile {
public:
    void abortDownloadFile(bool flag);
};

class QString {
public:
    // _ZN7QString11shared_nullE: OBJECT GLOBAL @0x6a1598, .bss sec26,
    // 20B (qstring.h Data: ref/alloc/size/data/bitfields/array[1]).
    // mustStopConnect/OnOpened/OnFailed load 0x6a1598 via MOVW/MOVT
    // (@0x15fe1c/@0x164b44/@0x164bec) for QDebug Buffer init -- the
    // stock COPY-reloc target, not a TU-local static. Decl only
    // here: definition (QtCore) owns the storage, cf.
    // ff_batch9_config_str.cpp `static Data shared_null`.
    struct Data {
        int ref; // QBasicAtomicInt (4B); int spelling matches ff_batch9_config_str.cpp
        int alloc;
        int size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
        inline void ref_atomic_ref() {
#if POLAR_QT_ATOMIC
            // QBasicAtomicInt::ref() on the same 4B word; int<->atomic
            // cast keeps the ldrex/add.w/strex/teq.w shape stock.
            reinterpret_cast<QBasicAtomicInt *>(&ref)->ref();
#else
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
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            (void)newValue;
#endif
        }
        inline bool deref_atomic() {
#if POLAR_QT_ATOMIC
            return reinterpret_cast<QBasicAtomicInt *>(&ref)->deref();
#else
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
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            return newValue != 0;
#endif
        }
    };
    static Data shared_null;
    typedef char shared_null_size_must_be_20B[(sizeof(shared_null) == 20) ? 1 : -1];
    Data *d;
    // Real Qt 4.8.6 qstring.h:725,880 inline copy/dtor (ldrex/add.w
    // ref, ldrex/sub.w deref + free(Data*) @0x31c44 PLT). Stock
    // metacall bodies inline both (cf. GuiderLevelPrint @0x26d504);
    // out-of-line decls emitted bl _ZN7QStringC1Ev/_ZN7QStringD1Ev
    // instead, sizing every qt_static_metacall ~40% short. d typed
    // Data* (was void*): all d uses in this TU are Data casts.
    QString(const QString &other) : d(other.d) { d->ref_atomic_ref(); }
    __attribute__((always_inline)) ~QString() { if (!d->deref_atomic()) free(d); }
    static void free(Data *data);
};

// PolarClient.cpp TU qDebug stub (stock evidence: operator new(24),
// QTextStream(&buffer at +8, WriteOnly), type store 2 at +16, out-of-line
// QDebug::operator<<(const char*), inline operator<<(int) via
// QTextStream + maybeSpace). Type 2 = QtCriticalMsg, so bodies call
// qCritical(). The buffer shared-null atomic goes through
// QString::Data::ref_atomic_ref() in both paths (real Qt
// QBasicAtomicInt::ref() when present, else its ldrex/add.w/strex/teq.w
// loop there — single spelling in this TU; __atomic_fetch_add would
// emit narrow adds/cmp absent in target @0x15fdfc/@0x164b44/@0x164bec).
// Second qCritical arg in target is
// __func__ (_ZZN11PolarClient15mustStopConnectEvE8__func__
// @0x3b6880 etc., ldr [pc] pool load), not a string literal.
#if !POLAR_QT_ATOMIC
enum QtMsgType { QtDebugMsg = 0, QtWarningMsg = 1, QtCriticalMsg = 2, QtFatalMsg = 3, QtSystemMsg = 2 };
template <typename Enum>
class QFlags {
    int i;
public:
    typedef Enum enum_type;
    inline QFlags() : i(0) {}
    inline QFlags(Enum f) : i(f) {}
    inline QFlags(const QFlags &f) : i(f.i) {}
    inline QFlags &operator=(const QFlags &f) { i = f.i; return *this; }
    inline operator int() const { return i; }
};
#endif
class QIODevice {
public:
    enum OpenModeFlag { NotOpen = 0, ReadOnly = 1, WriteOnly = 2, ReadWrite = 3, Append = 4, Truncate = 8, Text = 0x10, Unbuffered = 0x20 };
    typedef QFlags<OpenModeFlag> OpenMode;
};
class QTextStream {
    void *m_device;
    void *m_string;
public:
    QTextStream(QString *s, QFlags<QIODevice::OpenModeFlag> m);
    ~QTextStream();
    QTextStream &operator<<(char c);
    QTextStream &operator<<(int i);
};
class QDebug {
    struct Buffer {
        void *d;
        Buffer() : d(&QString::shared_null) {
            static_cast<QString::Data *>(d)->ref_atomic_ref();
        }
    };
    struct Stream {
        QTextStream ts;
        Buffer buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
        Stream(QtMsgType t) : ts(reinterpret_cast<QString *>(&buffer), QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
};
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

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

// Qt 4.8.6 QObjectData (qobject.h:90-108; canonical spelling in
// ff_batch8_singletons.cpp/ff_batch9_moc16.cpp): vptr +0x00,
// q_ptr +0x04, parent +0x08, children +0x0c (4B Qt4 QList),
// flags word +0x10, postedEvents +0x14, metaObject +0x18.
// Stock metaObject() @0x26a4ac/@0x26a950/@0x26c43c loads
// [d_ptr,#24] exactly, so typed fields keep offset +0x18
// identical to the former pad[0x18] (no codegen change).
struct QObjectData {
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    uint32_t flags;          // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
    // Stock _ZTV11FlashClient @0x3da820 (56B) / _ZTV11PolarClient
    // @0x3de8b8 (56B) / primary _ZTV14ServerListener @0x3da2f8:
    // slots after D1/D0 are QObject::event@0x317e4,
    // eventFilter@0x313c4, timerEvent@0x2f490, childEvent@0x2f04c,
    // customEvent@0x2f728, connectNotify@0x2fe9c,
    // disconnectNotify@0x31cc8 (.symtab UND _ZN7QObject...).
    // Without these the stub emitted 28B Flash/Polar vtables and
    // a 68B ServerListener vtable (vs stock 56B/96B), shifting
    // cmdReceived/dataReceived out of their stock slots.
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);

    QObjectData *d_ptr;
};

// Real Qt 4.8.6 QMutex (qmutex.h:60,98): 4B, single QMutexData *d
// on ARM32. Stub spellings in sibling TUs (ff_batch7_extra.cpp
// fallback) use the same single-void* `d` word; spelling it here
// lets PolarClient::m_clientMutex below use the real type instead
// of a TU-local QMutexStorage shadow. No method of QMutex is
// called in this TU (ctor/D1 sites are in the unanchored ctor
// TU), so lock/unlock decls are inert.
class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
private:
    QMutexData *d; // qmutex.h:98 QMutexData *d (4B; was void*)
};

class QTimer : public QObject {
public:
    // Real Qt 4.8.6 layout (qtimer.h:103-105; machine_info.cpp /
    // ff_batch7_extra.cpp canonical): QObject 8B head, then
    // id/inter/del ints + single/nulltimer bitfields at +0x14.
    // Only isActive()/start() are touched here
    // (PolarClient::checkTheNetworkStatus via m_networkTimer +0xf8:
    // ldr [r0,#8] cmp #0 blt -> start @0x15f004; isActive() inline
    // is id >= 0, qtimer.h:69). inter/del/single/nulltimer are
    // never accessed in this TU, so spelling them changes no
    // codegen (declaring the base also keeps sizeof(QTimer)==0x18).
    int id;    // +0x08 (isActive() tests id >= 0)
    int inter; // +0x0c
    int del;   // +0x10
    unsigned int single : 1;    // +0x14 bit 0
    unsigned int nulltimer : 1; // +0x14 bit 1

    bool isActive() const { return id >= 0; }
    void start();
};

class MainWindow {
public:
    uint8_t pad0[0x130];
    int m_cloudState; // +0x130
    uint8_t pad1[0x5c];
    int m_polarState; // +0x190

    void setMainMachineStatus(Machine_Status status);
    // _ZN10MainWindow14instMainWindowE: OBJECT GLOBAL @0x6a1878,
    // .bss sec26, size 4 (MainWindow*). Decl only here (all TUs
    // declare the same 4B pointer type; no void*/other-size
    // spelling exists in .symtab); definition owned by the
    // MainWindow TU (stock _GLOBAL__sub_I_...instMainWindowE
    // @0x358f1, 390B).
    static MainWindow *instMainWindow;
};

namespace ffsdk {
// Canonical member type per ffsdk.cpp Mutex (pthread_mutex_t, 24B on
// ARM32); lock/unlock pass &m_mutex (0x278e38/0x278e74 from
// ServerListener @0xc8 via add.w), identical size/offsets to the
// former uint8_t[0x18].
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    void lock();
    void unlock();
};

// Consolidated 2026-12-15: CommServer::CommListener decl hoisted here
// from the ServerListener section below (single ffsdk decl prelude
// for this TU; ServerListener bodies unchanged, codegen identical).
struct DeviceEvent;
class CommServer {
public:
    class CommListener {
    public:
        // _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8 (.rodata,
        // 32B): [offset-to-top, _ZTI@0x60ab18, D1=0, D0=0,
        // cmdReceived@0x2723f0, __cxa_pure_virtual, deviceEvent,
        // cmd_default]. dataReceived is pure (matching ffsdk.cpp /
        // ff_batch8_ffsdk.cpp); a non-pure decl here emitted a
        // concrete slot in this TU's ServerListener correction.
        // Canonical m_a/m_b (include/classes/ffsdk_CommServer_CommListener.h,
        // sizeof 0x0c): base ctor @0x2723c4 stores vptr+0, 0@+4, 0@+8.
        // In ServerListener (secondary base @+0x08) these land at
        // +0x0c/+0x10, formerly spelled as ServerListener words.
        // _ZN5ffsdk10CommServer12CommListener16MachineStatusMsgE
        // @0x6a07c0 / ...13MotionModeMsgE @0x6a07e0: OBJECT GLOBAL
        // .data sec25, 32B each = 8x const char* (.symtab-verified,
        // cf. ffsdk.cpp). Decl only here (ServerListener secondary
        // base is vptr-only, so statics add no instance size).
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &type, int code, const std::string &param, std::string &resp, bool &closed);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &ev);
        virtual int cmd_default(const std::string &type, int code, const std::string &param, std::string &resp);
        void *m_a; // +0x04 (ctor @0x2723c4 zero-store; name unattested)
        void *m_b; // +0x08 (ctor @0x2723c4 zero-store; name unattested)
    };
};
}

// Canonical layout per ff_batch9_dtors_extra.cpp/ff_batch7_net.cpp
// OrcaMulticast (verified vs ctor _ZN13OrcaMulticastC1ERKSstttttththS1_
// @0x210d9c: strh @+0x10..0x1e, strb @+0x20/+0x21, byte 1 @+0x22,
// Mutex(this+0x24), tid/fds zeroed +0x3c..+0x4c, m_status +0x50
// getter ldr @0x20fed4). Was method-only (sizeof 1): this TU only
// calls through OrcaMulticast* (+0x80), so spelling members is
// codegen-neutral here (no member access / allocation in TU).
class OrcaMulticast {
public:
    // Empty enum per canonical include/classes/ServerListener.h:
    // statusCode compares 1/2/3 with 0 fallthrough, but no
    // enumerator names survive in qt_meta/.symtab; the former
    // STATUS_NONE=0 was invented. Int-sized empty enum keeps
    // m_status @+0x50 width 4B.
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00
    std::string s1;               // +0x04
    std::string s2;               // +0x08
    std::string s3;               // +0x0c
    uint16_t m_u16_10;            // +0x10 (ctor strh @0x210ddc)
    uint16_t m_mcastSock;         // +0x12 (mcastSock ldrh @0x215c60)
    uint16_t m_bcastSock;         // +0x14 (bcastSock ldrh @0x212a66)
    uint16_t m_u16_16;            // +0x16 (ctor strh @0x210df4)
    uint16_t m_u16_18;            // +0x18 (ctor strh @0x210df8)
    uint16_t m_u16_1a;            // +0x1a (ctor strh @0x210dfc)
    uint16_t m_u16_1c;            // +0x1c (ctor strh @0x210dfe, dup arg)
    uint16_t m_u16_1e;            // +0x1e (ctor strh @0x210e00, dup arg)
    uint8_t m_connectMode;        // +0x20 (getConnectMode ldrb @0x20fe64)
    uint8_t m_bindStatus;         // +0x21 (getBindStatus ldrb @0x20fe84)
    uint8_t pad22[2];             // +0x22..+0x23 alignment to m_mutex
    mutable ffsdk::Mutex m_mutex; // +0x24 (MutexLocker(this+0x24); 0x18 -> +0x3c)
    pthread_t m_tid;              // +0x3c (stop: ldr @0x20ff48)
    int m_fd1;                    // +0x40 (stop)
    int m_fd2;                    // +0x44 (stop)
    int m_fd3;                    // +0x48 (stop)
    int m_fd4;                    // +0x4c (stop)
    ConnectStatus m_status;       // +0x50 (status: ldr @0x20fed4)
    void setPrinterName(const std::string &name);
    void setStatus(ConnectStatus status);
    void setConnectMode(unsigned char mode);
    void setBindStatus(unsigned char status);
};

// =========================================================================
// ServerListener (serverlistener.cpp + moc_serverlistener.cpp, moc VA 0x0026a4ac+)
// =========================================================================

// _ZL33qt_meta_stringdata_ServerListener @0x3d9fc8 (.rodata, 443B):
// full moc string table (methods 0-10 signals, 11-12 slots per
// qt_meta_data_ServerListener @0x3da184 header word13 signalCount=11,
// word4 methodCount=13; method flags 0x05 signals 0-10, 0x0a slots
// 11-12 -- verified from .rodata words at 0x3da1b8+). Only the
// class-name prefix is named here; qt_metacast compares against
// it, so trailing strings need no TU-local copy. QMetaObject
// layout (16B .rodata sec15 @0x3d9fb8): {super _ZN7QObject16staticMetaObjectE
// @0x6a14b8 (.bss), stringdata @0x3d9fc8, data @0x3da184,
// extradata _ZN14ServerListener25staticMetaObjectExtraDataE @0x3da358}.
// _ZTI14ServerListener @0x3da2d8 is 32B (not 12B): single
// __vmi_class_type_info (vtable @0x6a1270, so word0=0x6a1278 is
// vtable+8, not a base): name _ZTS14ServerListener @0x3da2c4 (17B),
// flags=0, base_count=2, bases _ZTI7QObject @0x6a14d8 (8B .bss
// sec26, offset 0) + _ZTIN5ffsdk10CommServer12CommListenerE
// @0x60ab18 (8B .rodata, offset -8) (multiple inheritance
// QObject+CommListener; primary vtable @0x3da2f8 96B).
static const char qt_meta_stringdata_ServerListener[] =
    "\x53\x65\x72\x76\x65\x72\x4c\x69\x73\x74\x65\x6e\x65\x72\x00\x00\x2c\x69\x73\x4c"
    "\x6f\x63\x61\x6c\x50\x72\x69\x6e\x74\x2c\x69\x73\x50\x72\x69\x6e\x74\x4e\x6f\x77"
    "\x2c\x69\x73\x4c\x65\x76\x65\x6c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x73\x74"
    "\x61\x72\x74\x70\x72\x69\x6e\x74\x28\x51\x53\x74\x72\x69\x6e\x67\x2c\x62\x6f\x6f"
    "\x6c\x2c\x62\x6f\x6f\x6c\x2c\x62\x6f\x6f\x6c\x29\x00\x61\x63\x74\x69\x6f\x6e\x00"
    "\x73\x69\x67\x5f\x70\x72\x69\x6e\x74\x41\x63\x74\x69\x6f\x6e\x28\x73\x74\x64\x3a"
    "\x3a\x73\x74\x72\x69\x6e\x67\x29\x00\x73\x70\x65\x65\x64\x00\x73\x69\x67\x5f\x70"
    "\x72\x69\x6e\x74\x53\x70\x65\x65\x64\x28\x69\x6e\x74\x29\x00\x73\x69\x67\x5f\x4d"
    "\x36\x30\x31\x28\x29\x00\x73\x69\x67\x5f\x4d\x36\x30\x32\x28\x29\x00\x73\x69\x67"
    "\x5f\x63\x6c\x6f\x75\x64\x44\x6f\x77\x6e\x6c\x6f\x61\x64\x50\x72\x6f\x67\x72\x65"
    "\x73\x73\x43\x6c\x6f\x73\x65\x28\x29\x00\x2c\x2c\x00\x73\x69\x67\x5f\x63\x6c\x6f"
    "\x75\x64\x44\x6f\x77\x6e\x6c\x6f\x61\x64\x50\x72\x6f\x67\x72\x65\x73\x73\x53\x68"
    "\x6f\x77\x28\x51\x53\x74\x72\x69\x6e\x67\x2c\x51\x53\x74\x72\x69\x6e\x67\x2c\x62"
    "\x6f\x6f\x6c\x29\x00\x2c\x00\x73\x69\x67\x5f\x64\x69\x61\x6c\x6f\x67\x4f\x6e\x65"
    "\x42\x75\x74\x74\x6f\x6e\x53\x68\x6f\x77\x28\x49\x63\x6f\x6e\x5f\x54\x79\x70\x65"
    "\x2c\x51\x53\x74\x72\x69\x6e\x67\x29\x00\x73\x69\x67\x5f\x73\x68\x6f\x77\x4d\x65"
    "\x6d\x6f\x72\x79\x4c\x69\x73\x74\x28\x29\x00\x70\x65\x72\x63\x65\x6e\x74\x00\x73"
    "\x69\x67\x5f\x66\x69\x6c\x65\x54\x72\x61\x6e\x73\x66\x65\x72\x50\x72\x6f\x63\x65"
    "\x73\x73\x55\x70\x64\x61\x74\x65\x64\x28\x69\x6e\x74\x29\x00\x73\x69\x67\x5f\x63"
    "\x68\x61\x6e\x67\x65\x50\x72\x69\x6e\x74\x65\x72\x4e\x61\x6d\x65\x28\x29\x00\x73"
    "\x6c\x6f\x74\x5f\x63\x68\x65\x63\x6b\x53\x65\x6e\x64\x46\x69\x6c\x65\x28\x29\x00"
    "\x73\x6c\x6f\x74\x5f\x63\x68\x65\x63\x6b\x48\x65\x61\x72\x74\x42\x65\x61\x74\x28"
    "\x29\x00"
    ;
static const uint32_t qt_meta_data_ServerListener[] = {
    6, 0, 0, 0, 13, 14, 0, 0,
    0, 0, 0, 0, 0, 11, 49, 16,
    15, 15, 5, 100, 93, 15, 15, 5,
    135, 129, 15, 15, 5, 155, 15, 15,
    15, 5, 166, 15, 15, 15, 5, 177,
    15, 15, 15, 5, 213, 210, 15, 15,
    5, 267, 265, 15, 15, 5, 310, 15,
    15, 15, 5, 339, 331, 15, 15, 5,
    375, 15, 15, 15, 5, 399, 15, 15,
    15, 10, 420, 15, 15, 15, 10, 0,
};
typedef char qt_meta_stringdata_ServerListener_size_must_be_443B[(sizeof(qt_meta_stringdata_ServerListener) == 443) ? 1 : -1];
typedef char qt_meta_data_ServerListener_size_must_be_320B[(sizeof(qt_meta_data_ServerListener) == 320) ? 1 : -1];

// Canonical Qt 4.8.6 QFile head: QFile : QIODevice : QObject
// (qfile.h) is 8B on ARM32 (vptr +0x00, d_ptr +0x04 inherited from
// QObject; cf. License m_file@+0x18 with m_flag@+0x20 in
// ff_batch7_ui2.cpp/ff_batch9_moc09.cpp). Stock ServerListener
// ctor calls QFile::QFile() on this+0xa8 (@0xfa820) and D1 calls
// QFile::close()/~QFile() on the same slot; the following QTimer*
// stores land at +0xb4, so the 4B tail word after the 8B QFile
// head is a ServerListener member (pad_after_file below), not
// part of QFile -- the former opaque[12] folded it into QFile.
// QIODevice intermediate is omitted here (TU-local enum stub
// above only supplies OpenModeFlag); deriving QObject directly
// keeps the 8B head identical. No QFile member is accessed in
// this TU, so codegen is unchanged.
class QFile : public QObject {
public:
    QFile();
    ~QFile();
    void close();
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h), not void*const[2];
    // decl-only. Canonical per License.h / moc_serial_object.cpp.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} // _ZN14ServerListener25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3da358 (SMO word3)
    // Layout recovered from ServerListener ctor @0xfa7e4 disassembly
    // (bases: QObject 8B + CommListener vptr @+0x08, members @+0x0c;
    // PLT identities via .rel.plt GOT resolution):
    // +0x0c/+0x10 CommListener words (base ctor @0x2723c4 stores
    // 0@+4/+8 relative, see CommListener note above);
    // +0x14..+0x78 const char* slots, each ctor-stored with a distinct
    // .rodata state-name literal (READY @0x3ae33c fa92c, BUILDING_FROM_SD
    // @0x3ae344, PAUSED/CANCELING/BUILDING/HEATING/... fa9xx-fa964);
    // no ctor store observed for +0x54/+0x58 (slots kept in array).
    // NOTE overlap: ctor also stores a literal ptr word at +0x7c
    // (fa93a, same READY ptr as +0x14) where the anchored
    // set/getMulticaseCntStatus bodies prove a bool (strb/ldrb
    // @0xfa770/@0xfa78e, initOrcaMulticast zeroes byte @0xf99c8).
    // Bool spelling kept (anchored bodies); array ends at +0x7b.
    const char *m_statusNames[26];  // +0x14..+0x7b
    bool m_multicastCntStatus;      // +0x7c
    uint8_t pad1[0x03];             // +0x7d..+0x7f
    OrcaMulticast *m_multicast;     // +0x80
    std::string m_printerName;      // +0x84 (assign @0xfa7ac PLT _ZNSs6assign)
    std::string m_string88;         // +0x88 (empty-rep store @fa7e2,
                                    // inline string dtor in D1 @0xffb60)
    uint32_t m_word8c;              // +0x8c (no ctor store observed)
    void *m_pair90[2];              // +0x90..+0x97 (strd 0,0 @fa806)
    void *m_pair98[2];              // +0x98..+0x9f (strd 0,0 @fa81c)
    void *m_pairA0[2];              // +0xa0..+0xa7 (strd 0,0 @faa1a)
    QFile m_file;                   // +0xa8..+0xaf (8B QObject head; ctor/close/dtor)
    uint32_t m_sendFileCount;       // +0xb0 (slot_checkSendFile @0xfff30: ldr/str/add @0x1000d0..0x1000e0, zeroed @0x10019a; was pad_after_file)
    QTimer *m_checkSendFileTimer;   // +0xb4 (ctor new QTimer @0xfaa3c, connect timeout()->slot_checkSendFile() @0xfaa64, strings 0x39a678/0x3ae46c; slot_checkSendFile stop @0x100132)
    QTimer *m_checkHeartBeatTimer;  // +0xb8 (ctor new QTimer @0xfaa76, connect timeout()->slot_checkHeartBeat() @0xfaa9e, strings 0x39a678/0x3ae484, setInterval 1000 @0xfaaa2; slot_checkHeartBeat stop @0xfacb6)
    int m_heatBeatValue;            // +0xbc
    int m_heatBeatLastValue;        // +0xc0 (ctor str 0 @faa10; slot_checkHeartBeat: str last @0xfacd4, compare vs m_heatBeatValue @0xfa7a/fab7a; was m_wordC0)
    int m_heatBeatRepeatCount;      // +0xc4 (ctor str 0 @faa14; slot_checkHeartBeat ++ @0xfab84, >10 reset path @0xfab86, cleared @0xfacd8; was m_wordC4)
    ffsdk::Mutex m_heatBeatMutex;   // +0xc8 (size 0x18 -> 0xe0)
    ffsdk::Mutex m_multicastMutex;  // +0xe0 (-> +0xf8)
    // Tail evidenced by ctor stores past +0xf8 (faa2a strb 0 @+0x110,
    // faa18 str 0 @+0x114, faa30 QString::fromAscii_helper store
    // @+0x118, PLT 0x2fce4); +0xf8..+0x10f has no store in dumped
    // ctor ranges, kept as gap. TU defines no ServerListener ctor,
    // so spelling the tail emits no ctor calls here.
    uint8_t padF8[0x18];            // +0xf8..+0x10f
    bool m_flag110;                 // +0x110
    uint8_t pad111[0x03];           // +0x111..+0x113
    uint32_t m_word114;             // +0x114
    QString m_qstring118;           // +0x118

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void setHeatBeatValue();
    int getHeatBeatValue();
    void setMulticaseCntStatus(bool status);
    bool getMulticaseCntStatus();
    void changePrinterName(std::string name);
    void setMulticaseStatus(OrcaMulticast::ConnectStatus status);
    void setConnectMode(unsigned char mode);
    void setBindStatus(unsigned char status);
    virtual void cmdReceived(const std::string &type, int code, const std::string &param, std::string &resp, bool &closed);
    virtual void dataReceived(const char *data, int len, bool &ok);

    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_printAction(std::string _t1);
    void sig_printSpeed(int _t1);
    void sig_M601();
    void sig_M602();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_dialogOneButtonShow(Icon_Type _t1, QString _t2);
    void sig_showMemoryList();
    void sig_fileTransferProcessUpdated(int _t1);
    void sig_changePrinterName();
    void slot_checkSendFile();
    void slot_checkHeartBeat();
};

// ADDRESS: FIRMWAREEXE 0x000f9a48
// SYMBOL: _ZN14ServerListener16setHeatBeatValueEv
void ServerListener::setHeatBeatValue()
{
    m_heatBeatMutex.lock();
    m_heatBeatValue++;
    if (m_heatBeatValue > 9999) {
        m_heatBeatValue = 0;
    }
    m_heatBeatMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f9a74
// SYMBOL: _ZN14ServerListener16getHeatBeatValueEv
int ServerListener::getHeatBeatValue()
{
    m_heatBeatMutex.lock();
    int ret = m_heatBeatValue;
    m_heatBeatMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000fa760
// SYMBOL: _ZN14ServerListener21setMulticaseCntStatusEb
void ServerListener::setMulticaseCntStatus(bool status)
{
    m_multicastMutex.lock();
    m_multicastCntStatus = status;
    m_multicastMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000fa780
// SYMBOL: _ZN14ServerListener21getMulticaseCntStatusEv
bool ServerListener::getMulticaseCntStatus()
{
    m_multicastMutex.lock();
    bool ret = m_multicastCntStatus;
    m_multicastMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000fa79c
// SYMBOL: _ZN14ServerListener17changePrinterNameESs
void ServerListener::changePrinterName(std::string name)
{
    if (m_multicast) {
        m_printerName = name;
        m_multicast->setPrinterName(m_printerName);
    }
}

// ADDRESS: FIRMWAREEXE 0x000fa7c0
// SYMBOL: _ZN14ServerListener18setMulticaseStatusEN13OrcaMulticast13ConnectStatusE
void ServerListener::setMulticaseStatus(OrcaMulticast::ConnectStatus status)
{
    if (m_multicast) {
        m_multicast->setStatus(status);
    }
}

// ADDRESS: FIRMWAREEXE 0x000fa7cc
// SYMBOL: _ZN14ServerListener14setConnectModeEh
void ServerListener::setConnectMode(unsigned char mode)
{
    if (m_multicast) {
        m_multicast->setConnectMode(mode);
    }
}

// ADDRESS: FIRMWAREEXE 0x000fa7d8
// SYMBOL: _ZN14ServerListener13setBindStatusEh
void ServerListener::setBindStatus(unsigned char status)
{
    if (m_multicast) {
        m_multicast->setBindStatus(status);
    }
}

// ADDRESS: FIRMWAREEXE 0x0026a4ac
// SYMBOL: _ZNK14ServerListener10metaObjectEv
const QMetaObject *ServerListener::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026a4c0
// SYMBOL: _ZN14ServerListener19sig_cloudstartprintE7QStringbbb
void ServerListener::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4)
{
    void *_a[] = { 0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a4f8
// SYMBOL: _ZN14ServerListener15sig_printActionESs
void ServerListener::sig_printAction(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a518
// SYMBOL: _ZN14ServerListener14sig_printSpeedEi
void ServerListener::sig_printSpeed(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a53c
// SYMBOL: _ZN14ServerListener8sig_M601Ev
void ServerListener::sig_M601()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a54c
// SYMBOL: _ZN14ServerListener8sig_M602Ev
void ServerListener::sig_M602()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a55c
// SYMBOL: _ZN14ServerListener30sig_cloudDownloadProgressCloseEv
void ServerListener::sig_cloudDownloadProgressClose()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a56c
// SYMBOL: _ZN14ServerListener29sig_cloudDownloadProgressShowE7QStringS0_b
void ServerListener::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a598
// SYMBOL: _ZN14ServerListener23sig_dialogOneButtonShowE9Icon_Type7QString
void ServerListener::sig_dialogOneButtonShow(Icon_Type _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// qt_static_metacall body (stock _ZN14ServerListener18qt_static_metacall
// @0x0026a5bc, .symtab size 0x2de): unanchored here (no ADDRESS/SYMBOL
// row, no rebrew-functions.toml binding); codegen exactness is the
// near-miss lane's, not verified by this file's test.
void ServerListener::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ServerListener *_t = static_cast<ServerListener *>(_o);
        switch (_id) {
        case 0: _t->sig_cloudstartprint((*reinterpret_cast<QString *>(_a[1])), (*reinterpret_cast<bool *>(_a[2])), (*reinterpret_cast<bool *>(_a[3])), (*reinterpret_cast<bool *>(_a[4]))); break;
        case 1: _t->sig_printAction((*reinterpret_cast<std::string *>(_a[1]))); break;
        case 2: _t->sig_printSpeed((*reinterpret_cast<int *>(_a[1]))); break;
        case 3: _t->sig_M601(); break;
        case 4: _t->sig_M602(); break;
        case 5: _t->sig_cloudDownloadProgressClose(); break;
        case 6: _t->sig_cloudDownloadProgressShow((*reinterpret_cast<QString *>(_a[1])), (*reinterpret_cast<QString *>(_a[2])), (*reinterpret_cast<bool *>(_a[3]))); break;
        case 7: _t->sig_dialogOneButtonShow((*reinterpret_cast<Icon_Type *>(_a[1])), (*reinterpret_cast<QString *>(_a[2]))); break;
        case 8: _t->sig_showMemoryList(); break;
        case 9: _t->sig_fileTransferProcessUpdated((*reinterpret_cast<int *>(_a[1]))); break;
        case 10: _t->sig_changePrinterName(); break;
        case 11: _t->slot_checkSendFile(); break;
        case 12: _t->slot_checkHeartBeat(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026a89c
// SYMBOL: _ZN14ServerListener18sig_showMemoryListEv
void ServerListener::sig_showMemoryList()
{
    QMetaObject::activate(this, &staticMetaObject, 8, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a8ac
// SYMBOL: _ZN14ServerListener30sig_fileTransferProcessUpdatedEi
void ServerListener::sig_fileTransferProcessUpdated(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a8d0
// SYMBOL: _ZN14ServerListener21sig_changePrinterNameEv
void ServerListener::sig_changePrinterName()
{
    QMetaObject::activate(this, &staticMetaObject, 10, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a8e0
// SYMBOL: _ZN14ServerListener11qt_metacastEPKc
void *ServerListener::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ServerListener))
        return static_cast<void*>(const_cast<ServerListener*>(this));
    if (!strcmp(_clname, "ffsdk::CommServer::CommListener"))
        return static_cast<ffsdk::CommServer::CommListener*>(const_cast<ServerListener*>(this));
    return QObject::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x0026a920
// SYMBOL: _ZN14ServerListener11qt_metacallEN11QMetaObject4CallEiPPv
int ServerListener::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    return _id;
}

// =========================================================================
// FlashClient (flashclient.cpp + moc_flashclient.cpp, moc VA 0x0026a950+)
// =========================================================================

// _ZL30qt_meta_stringdata_FlashClient @0x3da390 (.rodata, 636B):
// header word4 methodCount=22, word13 signalCount=11 (flags 0x05
// methods 0-10 signals == activate indices 0-10 below, 0x0a slots
// 11-21). SMO _ZN11FlashClient16staticMetaObjectE @0x3da380 (16B):
// {super _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata
// @0x3da390, data _ZL24qt_meta_data_FlashClient @0x3da60c (500B),
// extradata _ZN11FlashClient25staticMetaObjectExtraDataE @0x3da858
// (8B HIDDEN)}; _ZTI11FlashClient @0x3da810 (12B, _ZTS @0x3da800)
// base _ZTI7QObject; _ZTV11FlashClient @0x3da820 (56B).
static const char qt_meta_stringdata_FlashClient[] =
    "\x46\x6c\x61\x73\x68\x43\x6c\x69\x65\x6e\x74\x00\x00\x73\x69\x67\x5f\x63\x6c\x6f"
    "\x75\x64\x44\x6f\x77\x6e\x6c\x6f\x61\x64\x50\x72\x6f\x67\x72\x65\x73\x73\x43\x6c"
    "\x6f\x73\x65\x28\x29\x00\x2c\x2c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x44\x6f"
    "\x77\x6e\x6c\x6f\x61\x64\x50\x72\x6f\x67\x72\x65\x73\x73\x53\x68\x6f\x77\x28\x51"
    "\x53\x74\x72\x69\x6e\x67\x2c\x51\x53\x74\x72\x69\x6e\x67\x2c\x62\x6f\x6f\x6c\x29"
    "\x00\x2c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x44\x6f\x77\x6e\x6c\x6f\x61\x64"
    "\x45\x72\x72\x6f\x72\x44\x69\x61\x6c\x6f\x67\x53\x68\x6f\x77\x28\x49\x63\x6f\x6e"
    "\x5f\x54\x79\x70\x65\x2c\x51\x53\x74\x72\x69\x6e\x67\x29\x00\x73\x69\x67\x5f\x63"
    "\x6c\x6f\x75\x64\x72\x65\x67\x69\x73\x74\x65\x72\x5f\x73\x75\x63\x63\x65\x73\x73"
    "\x28\x29\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x72\x65\x67\x69\x73\x74\x65\x72"
    "\x5f\x66\x61\x69\x6c\x65\x64\x28\x29\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x72"
    "\x65\x67\x69\x73\x74\x65\x72\x5f\x63\x6f\x64\x65\x28\x29\x00\x2c\x69\x73\x4c\x6f"
    "\x63\x61\x6c\x50\x72\x69\x6e\x74\x2c\x69\x73\x50\x72\x69\x6e\x74\x4e\x6f\x77\x2c"
    "\x69\x73\x4c\x65\x76\x65\x6c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x73\x74\x61"
    "\x72\x74\x70\x72\x69\x6e\x74\x28\x51\x53\x74\x72\x69\x6e\x67\x2c\x62\x6f\x6f\x6c"
    "\x2c\x62\x6f\x6f\x6c\x2c\x62\x6f\x6f\x6c\x29\x00\x69\x6e\x74\x00\x72\x73\x70\x00"
    "\x73\x69\x67\x5f\x64\x6f\x77\x6e\x6c\x6f\x61\x64\x66\x69\x6c\x65\x28\x53\x74\x61"
    "\x74\x75\x73\x52\x73\x70\x5f\x74\x2a\x29\x00\x61\x63\x74\x69\x6f\x6e\x00\x73\x69"
    "\x67\x5f\x70\x72\x69\x6e\x74\x41\x63\x74\x69\x6f\x6e\x28\x73\x74\x64\x3a\x3a\x73"
    "\x74\x72\x69\x6e\x67\x29\x00\x73\x69\x67\x5f\x70\x72\x69\x6e\x74\x65\x72\x6e\x61"
    "\x6d\x65\x6f\x72\x61\x75\x74\x68\x74\x6f\x6b\x65\x6e\x63\x68\x61\x6e\x67\x65\x28"
    "\x29\x00\x73\x69\x67\x5f\x67\x65\x74\x53\x68\x6f\x74\x46\x72\x6f\x6d\x46\x6c\x61"
    "\x73\x68\x28\x29\x00\x73\x74\x61\x72\x74\x50\x72\x69\x6e\x74\x28\x51\x53\x74\x72"
    "\x69\x6e\x67\x29\x00\x64\x6f\x43\x6d\x64\x50\x61\x75\x73\x65\x28\x29\x00\x64\x6f"
    "\x43\x6d\x64\x52\x65\x73\x75\x6d\x65\x28\x29\x00\x64\x6f\x43\x6d\x64\x43\x61\x6e"
    "\x63\x65\x6c\x28\x29\x00\x64\x6f\x44\x6f\x77\x6e\x6c\x6f\x61\x64\x46\x69\x6c\x65"
    "\x28\x53\x74\x61\x74\x75\x73\x52\x73\x70\x5f\x74\x2a\x29\x00\x63\x6f\x6d\x70\x6c"
    "\x65\x74\x65\x50\x72\x69\x6e\x74\x28\x29\x00\x69\x64\x6c\x65\x50\x72\x69\x6e\x74"
    "\x28\x29\x00\x63\x61\x6e\x63\x65\x6c\x74\x68\x72\x65\x61\x64\x50\x72\x69\x6e\x74"
    "\x28\x29\x00\x73\x65\x74\x50\x72\x69\x6e\x74\x65\x72\x42\x75\x73\x79\x28\x29\x00"
    "\x73\x65\x74\x50\x72\x69\x6e\x74\x65\x72\x52\x65\x61\x64\x79\x28\x29\x00\x64\x65"
    "\x6c\x61\x79\x53\x65\x74\x53\x74\x61\x74\x75\x73\x28\x29\x00"
    ;
static const uint32_t qt_meta_data_FlashClient[] = {
    6, 0, 0, 0, 22, 14, 0, 0,
    0, 0, 0, 0, 0, 11, 13, 12,
    12, 12, 5, 49, 46, 12, 12, 5,
    103, 101, 12, 12, 5, 155, 12, 12,
    12, 5, 183, 12, 12, 12, 5, 210,
    12, 12, 12, 5, 268, 235, 12, 12,
    5, 320, 316, 312, 12, 5, 358, 351,
    12, 12, 5, 387, 12, 12, 12, 5,
    422, 12, 12, 12, 5, 445, 12, 12,
    12, 10, 465, 12, 312, 12, 10, 478,
    12, 312, 12, 10, 492, 12, 312, 12,
    10, 506, 316, 312, 12, 10, 535, 12,
    312, 12, 10, 551, 12, 312, 12, 10,
    563, 12, 312, 12, 10, 583, 12, 312,
    12, 10, 600, 12, 312, 12, 10, 618,
    12, 12, 12, 10, 0,
};
typedef char qt_meta_stringdata_FlashClient_size_must_be_636B[(sizeof(qt_meta_stringdata_FlashClient) == 636) ? 1 : -1];
typedef char qt_meta_data_FlashClient_size_must_be_500B[(sizeof(qt_meta_data_FlashClient) == 500) ? 1 : -1];

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h), not void*const[2];
    // decl-only. Canonical per License.h / moc_serial_object.cpp.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} // _ZN11FlashClient25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3da858 (SMO word3)
    // Layout from FlashClient ctor @0x102b64 + delaySetStatus
    // @0x102140 disassembly (QObject 8B base; PLT identities via
    // .rel.plt: 0x2e8ac=_ZNSsC1ERKSs string copy ctor,
    // 0x32308=_ZNSsC1EPKcRKSaIcE string const-char* ctor, ctor
    // string slots initialised with empty-rep ptr 0x6a12ac loaded
    // from pool @0x102e70 -- std::string slots, not QString
    // shared_null 0x6a1598):
    // +0x0c string (PrinterInfo+0 copy), +0x14 string ("/data"
    // literal @0x39e2f8), +0x20..+0x4c twelve PrinterInfo string
    // copies, +0x50.. strings accessed by delaySetStatus with raw
    // word gaps at +0x64 (ldr/str raw @0x102182/@0x10218a),
    // +0x84..+0x8c (3 raw words staged @0x1021cc), +0x98 (raw word
    // @0x1021f2); +0xac word zero, +0xb8..+0xd7 memset 32B zero
    // (@0x102c54), +0xdc empty-rep string slot. Gap words (+0x08,
    // +0x10, +0x18, +0x1c, +0xb0, +0xb4, +0xd8) have no ctor store
    // in dumped ranges and stay plain words. TU defines no
    // FlashClient ctor, so spelling emits no ctor calls here.
    uint32_t m_word08;        // +0x08
    std::string m_str_0c;     // +0x0c
    uint32_t m_word10;        // +0x10
    std::string m_str_14;     // +0x14 ("/data")
    uint32_t m_word18;        // +0x18
    uint32_t m_word1c;        // +0x1c
    std::string m_str_20[12]; // +0x20..+0x4f
    std::string m_str_50[5];  // +0x50..+0x63
    uint32_t m_word64;        // +0x64
    std::string m_str_68[7];  // +0x68..+0x83
    uint32_t m_word84;        // +0x84
    uint32_t m_word88;        // +0x88
    uint32_t m_word8c;        // +0x8c
    std::string m_str_90;     // +0x90
    std::string m_str_94;     // +0x94
    uint32_t m_word98;        // +0x98
    std::string m_str_9c;     // +0x9c
    std::string m_str_a0[3];  // +0xa0..+0xab
    uint32_t m_wordAc;        // +0xac
    uint32_t m_wordB0;        // +0xb0
    uint32_t m_wordB4;        // +0xb4
    uint32_t m_wordsB8[8];    // +0xb8..+0xd7 (memset zero)
    uint32_t m_wordD8;        // +0xd8
    std::string m_str_dc;     // +0xdc
    int m_downloadProgress;       // +0xe0
    pthread_mutex_t m_statusMutex; // +0xe4 (ctor pthread_mutex_init
                                    // @0x102db4; getStatus @0x1057ba locks
                                    // this+0xe4, delaySetStatus likewise)
    pthread_mutex_t m_dlMutex;    // +0xfc (ctor pthread_mutex_init
                                    // @0x102dbe; set/getCurrentDownloadProgress
                                    // lock this+0xfc around +0xe0)

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void emitGetRegisterCode();
    void emitCloudDownloadProgressClose();
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void getShotFromFlash();

    __attribute__((noinline)) void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_cloudregister_success();
    void sig_cloudregister_failed();
    __attribute__((noinline)) void sig_cloudregister_code();
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    int sig_downloadfile(StatusRsp *_t1);
    void sig_printAction(std::string _t1);
    void sig_printernameorauthtokenchange();
    __attribute__((noinline)) void sig_getShotFromFlash();

    void startPrint(QString _t1);
    void doCmdPause();
    void doCmdResume();
    void doCmdCancel();
    void doDownloadFile(StatusRsp *_t1);
    void completePrint();
    void idlePrint();
    void cancelthreadPrint();
    void setPrinterBusy();
    void setPrinterReady();
    void delaySetStatus();
};

// ADDRESS: FIRMWAREEXE 0x00102a08
// SYMBOL: _ZN11FlashClient19emitGetRegisterCodeEv
void FlashClient::emitGetRegisterCode()
{
    sig_cloudregister_code();
}

// ADDRESS: FIRMWAREEXE 0x00102a0c
// SYMBOL: _ZN11FlashClient30emitCloudDownloadProgressCloseEv
void FlashClient::emitCloudDownloadProgressClose()
{
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadProgressClose();
}

// ADDRESS: FIRMWAREEXE 0x00102b20
// SYMBOL: _ZN11FlashClient26setCurrentDownloadProgressEi
void FlashClient::setCurrentDownloadProgress(int val)
{
    pthread_mutex_lock(&m_dlMutex);
    m_downloadProgress = val;
    pthread_mutex_unlock(&m_dlMutex);
}

// ADDRESS: FIRMWAREEXE 0x00102b40
// SYMBOL: _ZN11FlashClient26getCurrentDownloadProgressERi
void FlashClient::getCurrentDownloadProgress(int &val)
{
    pthread_mutex_lock(&m_dlMutex);
    val = m_downloadProgress;
    pthread_mutex_unlock(&m_dlMutex);
}

// ADDRESS: FIRMWAREEXE 0x00102b60
// SYMBOL: _ZN11FlashClient16getShotFromFlashEv
void FlashClient::getShotFromFlash()
{
    sig_getShotFromFlash();
}

// ADDRESS: FIRMWAREEXE 0x0026a950
// SYMBOL: _ZNK11FlashClient10metaObjectEv
const QMetaObject *FlashClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026a964
// SYMBOL: _ZN11FlashClient30sig_cloudDownloadProgressCloseEv
void FlashClient::sig_cloudDownloadProgressClose()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a974
// SYMBOL: _ZN11FlashClient29sig_cloudDownloadProgressShowE7QStringS0_b
void FlashClient::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a9a0
// SYMBOL: _ZN11FlashClient32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
void FlashClient::sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026a9c4
// SYMBOL: _ZN11FlashClient25sig_cloudregister_successEv
void FlashClient::sig_cloudregister_success()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a9d4
// SYMBOL: _ZN11FlashClient24sig_cloudregister_failedEv
void FlashClient::sig_cloudregister_failed()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a9e4
// SYMBOL: _ZN11FlashClient22sig_cloudregister_codeEv
void FlashClient::sig_cloudregister_code()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026a9f4
// SYMBOL: _ZN11FlashClient19sig_cloudstartprintE7QStringbbb
void FlashClient::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4)
{
    void *_a[] = { 0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// qt_static_metacall body (stock _ZN11FlashClient18qt_static_metacall
// @0x0026aa2c, .symtab size 0x3a8): unanchored here (no ADDRESS/SYMBOL
// row, no rebrew-functions.toml binding); codegen exactness is the
// near-miss lane's, not verified by this file's test.
void FlashClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        FlashClient *_t = static_cast<FlashClient *>(_o);
        switch (_id) {
        case 0: _t->sig_cloudDownloadProgressClose(); break;
        case 1: _t->sig_cloudDownloadProgressShow((*reinterpret_cast<QString *>(_a[1])), (*reinterpret_cast<QString *>(_a[2])), (*reinterpret_cast<bool *>(_a[3]))); break;
        case 2: _t->sig_cloudDownloadErrorDialogShow((*reinterpret_cast<Icon_Type *>(_a[1])), (*reinterpret_cast<QString *>(_a[2]))); break;
        case 3: _t->sig_cloudregister_success(); break;
        case 4: _t->sig_cloudregister_failed(); break;
        case 5: _t->sig_cloudregister_code(); break;
        case 6: _t->sig_cloudstartprint((*reinterpret_cast<QString *>(_a[1])), (*reinterpret_cast<bool *>(_a[2])), (*reinterpret_cast<bool *>(_a[3])), (*reinterpret_cast<bool *>(_a[4]))); break;
        case 7: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sig_downloadfile((reinterpret_cast<StatusRsp *>(_a[1]))); } break;
        case 8: _t->sig_printAction((*reinterpret_cast<std::string *>(_a[1]))); break;
        case 9: _t->sig_printernameorauthtokenchange(); break;
        case 10: _t->sig_getShotFromFlash(); break;
        case 11: _t->startPrint((*reinterpret_cast<QString *>(_a[1]))); break;
        case 12: _t->doCmdPause(); break;
        case 13: _t->doCmdResume(); break;
        case 14: _t->doCmdCancel(); break;
        case 15: _t->doDownloadFile((reinterpret_cast<StatusRsp *>(_a[1]))); break;
        case 16: _t->completePrint(); break;
        case 17: _t->idlePrint(); break;
        case 18: _t->cancelthreadPrint(); break;
        case 19: _t->setPrinterBusy(); break;
        case 20: _t->setPrinterReady(); break;
        case 21: _t->delaySetStatus(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026add4
// SYMBOL: _ZN11FlashClient16sig_downloadfileEP9StatusRsp
int FlashClient::sig_downloadfile(StatusRsp *_t1)
{
    int _t0;
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(&_t0)), const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
    return _t0;
}

// ADDRESS: FIRMWAREEXE 0x0026adf8
// SYMBOL: _ZN11FlashClient15sig_printActionESs
void FlashClient::sig_printAction(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026ae18
// SYMBOL: _ZN11FlashClient32sig_printernameorauthtokenchangeEv
void FlashClient::sig_printernameorauthtokenchange()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026ae28
// SYMBOL: _ZN11FlashClient20sig_getShotFromFlashEv
void FlashClient::sig_getShotFromFlash()
{
    QMetaObject::activate(this, &staticMetaObject, 10, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026ae38
// SYMBOL: _ZN11FlashClient11qt_metacastEPKc
void *FlashClient::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_FlashClient))
        return static_cast<void*>(const_cast<FlashClient*>(this));
    return QObject::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x0026ae64
// SYMBOL: _ZN11FlashClient11qt_metacallEN11QMetaObject4CallEiPPv
int FlashClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 22)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 22;
    }
    return _id;
}

// =========================================================================
// PolarClient (polarclient.cpp + moc_polarclient.cpp, moc VA 0x0026c43c+)
// =========================================================================

// _ZL30qt_meta_stringdata_PolarClient @0x3de330 (.rodata, 762B):
// header word4 methodCount=28, word13 signalCount=11 (flags 0x05
// methods 0-10 signals == activate indices 0-10 below, 0x0a slots
// 11-27). SMO _ZN11PolarClient16staticMetaObjectE @0x3de320 (16B):
// {super _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata
// @0x3de330, data _ZL24qt_meta_data_PolarClient @0x3de62c (620B),
// extradata _ZN11PolarClient25staticMetaObjectExtraDataE @0x3de8f0
// (8B HIDDEN)}; _ZTI11PolarClient @0x3de8a8 (12B, _ZTS @0x3de898)
// base _ZTI7QObject; _ZTV11PolarClient @0x3de8b8 (56B).
static const char qt_meta_stringdata_PolarClient[] =
    "\x50\x6f\x6c\x61\x72\x43\x6c\x69\x65\x6e\x74\x00\x00\x73\x69\x67\x5f\x52\x65\x67"
    "\x69\x73\x74\x65\x72\x5f\x73\x75\x63\x63\x65\x73\x73\x28\x29\x00\x73\x69\x67\x5f"
    "\x73\x74\x61\x72\x74\x5f\x52\x65\x67\x69\x73\x74\x65\x72\x28\x51\x53\x74\x72\x69"
    "\x6e\x67\x29\x00\x73\x69\x67\x5f\x63\x6f\x6e\x6e\x65\x74\x65\x64\x5f\x70\x6f\x6c"
    "\x61\x72\x63\x6c\x6f\x75\x64\x28\x29\x00\x73\x69\x67\x5f\x65\x72\x72\x6f\x72\x5f"
    "\x63\x6c\x6f\x73\x65\x5f\x70\x6f\x6c\x61\x72\x63\x6c\x6f\x75\x64\x28\x29\x00\x2c"
    "\x69\x73\x4c\x6f\x63\x61\x6c\x50\x72\x69\x6e\x74\x2c\x69\x73\x50\x72\x69\x6e\x74"
    "\x4e\x6f\x77\x2c\x69\x73\x4c\x65\x76\x65\x6c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75"
    "\x64\x73\x74\x61\x72\x74\x70\x72\x69\x6e\x74\x28\x51\x53\x74\x72\x69\x6e\x67\x2c"
    "\x62\x6f\x6f\x6c\x2c\x62\x6f\x6f\x6c\x2c\x62\x6f\x6f\x6c\x29\x00\x61\x63\x74\x69"
    "\x6f\x6e\x00\x73\x69\x67\x5f\x70\x72\x69\x6e\x74\x41\x63\x74\x69\x6f\x6e\x28\x73"
    "\x74\x64\x3a\x3a\x73\x74\x72\x69\x6e\x67\x29\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75"
    "\x64\x44\x6f\x77\x6e\x6c\x6f\x61\x64\x50\x72\x6f\x67\x72\x65\x73\x73\x43\x6c\x6f"
    "\x73\x65\x28\x29\x00\x2c\x2c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x44\x6f\x77"
    "\x6e\x6c\x6f\x61\x64\x50\x72\x6f\x67\x72\x65\x73\x73\x53\x68\x6f\x77\x28\x51\x53"
    "\x74\x72\x69\x6e\x67\x2c\x51\x53\x74\x72\x69\x6e\x67\x2c\x62\x6f\x6f\x6c\x29\x00"
    "\x2c\x00\x73\x69\x67\x5f\x63\x6c\x6f\x75\x64\x44\x6f\x77\x6e\x6c\x6f\x61\x64\x45"
    "\x72\x72\x6f\x72\x44\x69\x61\x6c\x6f\x67\x53\x68\x6f\x77\x28\x49\x63\x6f\x6e\x5f"
    "\x54\x79\x70\x65\x2c\x51\x53\x74\x72\x69\x6e\x67\x29\x00\x73\x69\x67\x5f\x65\x6d"
    "\x69\x74\x53\x68\x6f\x74\x50\x69\x63\x28\x29\x00\x73\x69\x67\x5f\x72\x65\x63\x6f"
    "\x6e\x6e\x65\x63\x74\x28\x29\x00\x70\x6f\x6c\x61\x72\x43\x6c\x6f\x75\x64\x53\x74"
    "\x61\x72\x74\x28\x29\x00\x70\x6f\x6c\x61\x72\x43\x6c\x6f\x75\x64\x53\x74\x6f\x70"
    "\x28\x29\x00\x66\x75\x6e\x63\x5f\x65\x6d\x69\x74\x5f\x63\x6c\x6f\x75\x64\x50\x72"
    "\x69\x6e\x74\x28\x51\x53\x74\x72\x69\x6e\x67\x29\x00\x66\x69\x6c\x65\x5f\x64\x6f"
    "\x77\x6e\x6c\x6f\x61\x64\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64\x28\x51\x53\x74"
    "\x72\x69\x6e\x67\x29\x00\x73\x6c\x6f\x74\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x5f\x63"
    "\x6c\x6f\x75\x64\x28\x29\x00\x73\x74\x61\x74\x75\x73\x55\x70\x64\x61\x74\x65\x28"
    "\x29\x00\x63\x61\x6e\x63\x65\x6c\x53\x74\x61\x74\x75\x73\x55\x70\x64\x61\x74\x65"
    "\x28\x29\x00\x69\x6e\x74\x00\x73\x65\x6e\x64\x50\x72\x69\x6e\x74\x69\x6e\x67\x53"
    "\x74\x61\x74\x75\x73\x28\x51\x53\x74\x72\x69\x6e\x67\x29\x00\x73\x65\x6e\x64\x50"
    "\x61\x75\x73\x65\x53\x74\x61\x74\x75\x73\x28\x29\x00\x73\x65\x6e\x64\x43\x61\x6e"
    "\x63\x65\x6c\x53\x74\x61\x74\x75\x73\x28\x29\x00\x73\x65\x6e\x64\x52\x65\x73\x75"
    "\x6d\x65\x53\x74\x61\x74\x75\x73\x28\x29\x00\x73\x65\x6e\x64\x43\x6f\x6d\x70\x6c"
    "\x65\x74\x65\x53\x74\x61\x74\x75\x73\x28\x29\x00\x73\x65\x6e\x64\x49\x64\x6c\x65"
    "\x53\x74\x61\x74\x75\x73\x28\x29\x00\x73\x6c\x6f\x74\x5f\x63\x68\x65\x63\x6b\x4e"
    "\x65\x74\x77\x6f\x72\x6b\x28\x29\x00\x65\x6d\x69\x74\x53\x68\x6f\x74\x50\x69\x63"
    "\x28\x29\x00\x70\x6f\x6c\x61\x72\x50\x69\x63\x74\x75\x72\x65\x55\x70\x64\x61\x74"
    "\x65\x28\x29\x00\x73\x6c\x6f\x74\x5f\x72\x65\x63\x6f\x6e\x6e\x65\x63\x74\x28\x29"
    "\x00"
    ;
static const uint32_t qt_meta_data_PolarClient[] = {
    6, 0, 0, 0, 28, 14, 0, 0,
    0, 0, 0, 0, 0, 11, 13, 12,
    12, 12, 5, 36, 12, 12, 12, 5,
    64, 12, 12, 12, 5, 90, 12, 12,
    12, 5, 152, 119, 12, 12, 5, 203,
    196, 12, 12, 5, 232, 12, 12, 12,
    5, 268, 265, 12, 12, 5, 322, 320,
    12, 12, 5, 374, 12, 12, 12, 5,
    392, 12, 12, 12, 5, 408, 12, 12,
    12, 10, 426, 12, 12, 12, 10, 443,
    12, 12, 12, 10, 473, 12, 12, 12,
    10, 506, 12, 12, 12, 10, 527, 12,
    12, 12, 10, 542, 12, 12, 12, 10,
    567, 12, 563, 12, 10, 595, 12, 563,
    12, 10, 613, 12, 563, 12, 10, 632,
    12, 563, 12, 10, 651, 12, 563, 12,
    10, 672, 12, 563, 12, 10, 689, 12,
    12, 12, 10, 709, 12, 12, 12, 10,
    723, 12, 12, 12, 10, 744, 12, 12,
    12, 10, 0,
};
typedef char qt_meta_stringdata_PolarClient_size_must_be_762B[(sizeof(qt_meta_stringdata_PolarClient) == 762) ? 1 : -1];
typedef char qt_meta_data_PolarClient_size_must_be_620B[(sizeof(qt_meta_data_PolarClient) == 620) ? 1 : -1];

class PolarClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h), not void*const[2];
    // decl-only. Canonical per License.h / moc_serial_object.cpp.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} // _ZN11PolarClient25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3de8f0 (SMO word3)
    // Head/tail slots typed from PolarClient ctor @0x15f36c (not in
    // this TU): empty-rep stores (0x6a12ac) at +0x10/+0x14/+0x18,
    // +0x30/+0x34/+0x38, +0xa4..+0xe8 (4B step) and +0xf0 mark
    // std::string slots (_ZNSs6assignEPKcj @+0x18); pthread_mutex_init
    // at +0x44/+0x5c/+0x74/+0x8c marks four mutexes; strb @+0x0c/
    // +0x24/+0xec and str @+0x08/+0x20/+0x2c/+0xfc mark scalar slots.
    // No semantic names are evidenced for most slots (ctor
    // @0x15f36c stores only, no metaObject/UI strings name them),
    // so they keep offset names per review rule "never guess".
    // Evidenced exceptions: m_downloadProgress @+0x28
    // (get/setCurrentDownloadProgress str/ldr [r0,#40] @0x15efd8),
    // m_sendingVideo @+0xf4 (set/getSendingVideoFlag strb/ldrb
    // @0x15ef00 guarded by m_videoMutex @+0x44; also
    // ff_batch9_config_str.cpp sendCancelStatus), m_networkTimer
    // @+0xf8 (ctor new QTimer(0x3e8) @0x15f5fc, checkTheNetworkStatus
    // @0x15f004), m_stopFlag @+0x24 (mustStopConnect strb.w
    // [r6,#0x24]=0 @0x15fe62, ctor strb 0 @0x15f480; paired +0x25=1
    // ctor @0x15f47a), m_videoMutex/m_dlMutex (pthread_mutex_init
    // @0x15f41a/@0x15f436, lock/unlock in the flag/progress pairs).
    // +0x1c is a bool (ctor strb [r4,#0x1c]=0 @0x15f488), not pad.
    // Tail (ctor/D1/slot_connect_cloud, beyond m_networkCheckCount):
    // +0x100..+0x10f, size 0x110 (ff_batch7_extra.cpp pad[0x10c]
    // after 8B QObject head). +0x100 is a QMutex (4B in real
    // Qt 4.8.6: single QMutexData *d, qmutex.h -- NOT 8B; the
    // former QMutexStorage{d_ptr,contended} 8B spelling pushed
    // every tail slot +4 and inflated sizeof to 0x114):
    // ctor r0=this+0x100, r1=0,
    // _ZN6QMutexC1ENS_13RecursionModeE @0x15f3de; D1
    // _ZN6QMutexD1Ev(this+0x100) @0x15f8f2. +0x104/+0x108 are a
    // std::shared_ptr pair: ctor str 0 [+0x104]/[+0x108]
    // @0x15f3e6/0x15f3ea, operator new(4) @0x15f3ee then
    // _ZN4ssio6clientC1Ev @0x15f3f4 (UND in firmwareExe) with
    // str [+0x10c] @0x15f3f8 storing the heap object ptr into
    // the shared_ptr's object half (+0x104 is the first half;
    // +0x108 the control half, _Sp_counted_base::_M_release
    // @0x15f8e6 in D1). D1 @0x15f8ce: ldr [+0x10c] (object ptr,
    // ~ssio::client call @0x15f8d6, operator delete @0x15f8dc).
    // slot_connect_cloud @0x160588: ldr [+0x10c]->r5,
    // ldmia (shared_ptr copy from a temp local) then
    // str [+0x104]/str [+0x108] @0x1605ac/0x1605e6 (shared_ptr
    // assign), ldr [+0x104]->r8 passed as socket this
    // (mov r0,r8; socket::on @0x160630). No member name for
    // the pair is evidenced (no metaObject/UI string), so it
    // keeps offset names; _ZN4ssio6client* are UND, so the
    // pair is typed by storage shape only, never by the
    // external class layout. cancelStatusUpdate ldr/str
    // [+0x40] @0x160e4c/0x160e64 is a lock-free word inside
    // pad3c (+0x3c..+0x43), not m_videoMutex (+0x44).
    DownLoadFile *m_downloadFile;    // +0x08 (ctor str 0 @0x15f48a; null-checked
                                     // and passed as this to
                                     // abortDownloadFile @0x16792e in
                                     // slot_checkNetwork)
    bool m_downloadFileFlag;         // +0x0c (ctor strb 0 @0x15f5f6; byte test
                                     // @0x167892 gates that abort call)
    std::string strings_0x10[2];     // +0x10/+0x14 (empty-rep @0x15f384/0x15f388)
    std::string m_printerJobId;      // +0x18 (empty-rep @0x15f38a; assign under
                                     // m_jobMutex in setPolarPrinterJobId
                                     // @0x1625a0: lock this+0x74 @0x162622,
                                     // bl _ZNSs6assign @0x162642 on this+0x18;
                                     // ctor timer-like init @0x15f46e on +0x18)
    bool m_printingFlag;             // +0x1c (ctor strb 0 @0x15f488;
                                     // setPrintingFlag stores here)
    uint8_t pad1d[0x03];             // +0x1d..+0x1f
    int m_currentJobState;           // +0x20 (ctor str 0 @0x15f484; statusUpdate
                                     // stores a status code here, D1 resets it)
    bool m_stopFlag;                 // +0x24 (ctor 0; mustStopConnect 0;
                                     // statusUpdate ldrb test @0x167978)
    bool m_sendFlag;                 // +0x25 (ctor strb 1 @0x15f47a; cleared by
                                     // polarCloudStart @0x15fcb8)
    bool m_cloudStarted;             // +0x26 (strb 0 in polarCloudStart
                                     // @0x15fcb6; no other access evidenced)
    uint8_t pad27;                   // +0x27
    int m_downloadProgress;          // +0x28
    int m_currentPrintState;         // +0x2c (ctor str 0 @0x15f486; statusUpdate
                                     // stores the active print state @0x16843a)
    // +0x30/+0x34/+0x38 (was strings_0x30[3]): empty-rep in ctor
    // @0x15f38c..0x15f390; polarCloudStart assigns Config getters
    // in order: getPolarCloudAccount @0x15fd0e -> +0x30 @0x15fd14,
    // getPolarCloudPINCode @0x15fd38 -> +0x34 @0x15fd3e,
    // getPolarCloudSerialNo @0x15fd5a -> +0x38 @0x15fd60 (each via
    // string assign PLT @0x300c4, r1=this+off); statusUpdate reads
    // +0x38 as ssio key @0x167b34, +0x18 as key @0x16812a.
    std::string m_polarCloudAccount; // +0x30
    std::string m_polarCloudPINCode; // +0x34
    std::string m_polarCloudSerialNo; // +0x38
    int m_timerWord3c;               // +0x3c (word in former pad3c; no
                                     // separate access evidenced)
    QTimer *m_statusTimer;           // +0x40 (cancelStatusUpdate @0x160e48:
                                     // ldr [r0,#0x40] @0x160e4c, stop @0x160e54,
                                     // new QTimer+start @0x160e68, str 0
                                     // @0x160e64; name from cancel/status role)
    pthread_mutex_t m_videoMutex;    // +0x44 (size 0x18 -> 0x5c)
    pthread_mutex_t m_dlMutex;       // +0x5c (size 0x18 -> 0x74)
    pthread_mutex_t m_jobMutex;      // +0x74 (mutex_init @0x15f42c; locks
                                     // m_printerJobId in setPolarPrinterJobId)
    pthread_mutex_t m_mutex_8c;      // +0x8c (mutex_init @0x15f440; no
                                     // lock-site name evidenced yet)
    std::string strings_0xa4[18];    // +0xa4..+0xe8 (empty-rep)
    bool m_sendingVideoFlag;         // +0xec (ctor strb 0 @0x15f5e4; cleared
                                     // under m_videoMutex in
                                     // cancelStatusUpdate @0x160ee4)
    uint8_t pad_ed[0x03];            // +0xed..+0xef
    std::string string_0xf0;         // +0xf0 (empty-rep)
    bool m_sendingVideo;             // +0xf4
    uint8_t pad_f5[0x03];            // +0xf5..+0xf7 (PolarClient.h canonical)
    QTimer *m_networkTimer;          // +0xf8
    int m_networkCheckCount;         // +0xfc (ctor str 0 @0x15f5f8;
                                     // slot_checkNetwork increments it and
                                     // compares against 29 @0x167914)
    // +0x100 tail, shapes only (no semantic member names evidenced):
    // Real QMutex is 4B in Qt 4.8.6 (QMutexData *d only, qmutex.h);
    // the pair at +0x104/+0x108 is std::shared_ptr<ssio::client>
    // storage (_M_ptr/_M_refcount, ctor zero stores @0x15f3e6/
    // 0x15f3ea; ssio::client ctor UND in firmwareExe .symtab, so the
    // pointed-to type stays void* — typing it ssio::client* would
    // imply layout knowledge this TU does not have). The +0x10c
    // word is the ctor heap-object store (@0x15f3f8, D1 ldr
    // @0x15f8ce), kept as its own slot so offsets stay stock.
    struct ClientGroup { // +0x100 sizeof 0x10 (canonical PolarClient.h)
        QMutex m_clientMutex; // +0x100 QMutex (ctor @0x15f3de, D1 @0x15f8f2; 4B, qmutex.h)
        void *sharedPtrObject;  // +0x104 shared_ptr object half (ssio::client*)
        void *sharedPtrControl; // +0x108 shared_ptr control half
        void *m_clientObject;   // +0x10c (heap object ptr store @0x15f3f8)
    } m_client;                 // +0x100, sizeof 0x10 -> total 0x110

    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);

    void unregister();
    void statusUpdate();
    void setPrintingFlag(bool flag);

    void setSendingVideoFlag(bool flag);
    bool getSendingVideoFlag();
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void checkTheNetworkStatus();
    void emitShotPic();
    void mustStopConnect();
    void OnOpened();
    void OnFailed();
    void unregisterPrinter();
    int sendPrintingStatus(QString status);
    int sendPauseStatus();
    int sendResumeStatus();
    int sendCompleteStatus();

    void sig_Register_success();
    void sig_start_Register(QString _t1);
    void sig_conneted_polarcloud();
    void sig_error_close_polarcloud();
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_printAction(std::string _t1);
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    __attribute__((noinline)) void sig_emitShotPic();
    void sig_reconnect();

    void polarCloudStart();
    void polarCloudStop();
    void func_emit_cloudPrint(QString _t1);
    void file_download_completed(QString _t1);
    void slot_connect_cloud();
    void cancelStatusUpdate();
    int sendCancelStatus();
    int sendIdleStatus();
    void slot_checkNetwork();
    void polarPictureUpdate();
    void slot_reconnect();
};

// PolarClient offset pins (ctor @0x15f36c stores; ILP32 only).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char cc_assert_polar_m_client_mutex[(offsetof(PolarClient, m_client.m_clientMutex) == 0x100) ? 1 : -1];
typedef char cc_assert_polar_m_client_object[(offsetof(PolarClient, m_client.m_clientObject) == 0x10c) ? 1 : -1];
typedef char cc_assert_polar_size[(sizeof(PolarClient) == 0x110) ? 1 : -1];
typedef char cc_assert_polar_network_timer[(offsetof(PolarClient, m_networkTimer) == 0xf8) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x0015ef00
// SYMBOL: _ZN11PolarClient19setSendingVideoFlagEb
void PolarClient::setSendingVideoFlag(bool flag)
{
    pthread_mutex_lock(&m_videoMutex);
    m_sendingVideo = flag;
    pthread_mutex_unlock(&m_videoMutex);
}

// ADDRESS: FIRMWAREEXE 0x0015ef20
// SYMBOL: _ZN11PolarClient19getSendingVideoFlagEv
bool PolarClient::getSendingVideoFlag()
{
    pthread_mutex_lock(&m_videoMutex);
    bool ret = m_sendingVideo;
    pthread_mutex_unlock(&m_videoMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0015efc8
// SYMBOL: _ZN11PolarClient26setCurrentDownloadProgressEi
void PolarClient::setCurrentDownloadProgress(int val)
{
    pthread_mutex_lock(&m_dlMutex);
    m_downloadProgress = val;
    pthread_mutex_unlock(&m_dlMutex);
}

// ADDRESS: FIRMWAREEXE 0x0015efe4
// SYMBOL: _ZN11PolarClient26getCurrentDownloadProgressERi
void PolarClient::getCurrentDownloadProgress(int &val)
{
    pthread_mutex_lock(&m_dlMutex);
    val = m_downloadProgress;
    pthread_mutex_unlock(&m_dlMutex);
}

// ADDRESS: FIRMWAREEXE 0x0015f004
// SYMBOL: _ZN11PolarClient21checkTheNetworkStatusEv
void PolarClient::checkTheNetworkStatus()
{
    if (!m_networkTimer->isActive()) {
        m_networkTimer->start();
    }
}

// ADDRESS: FIRMWAREEXE 0x0015f014
// SYMBOL: _ZN11PolarClient11emitShotPicEv
void PolarClient::emitShotPic()
{
    sig_emitShotPic();
}

// ADDRESS: FIRMWAREEXE 0x0015fdfc
// SYMBOL: _ZN11PolarClient15mustStopConnectEv
void PolarClient::mustStopConnect()
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__;
    m_stopFlag = false;
}

// ADDRESS: FIRMWAREEXE 0x00164b40
// SYMBOL: _ZN11PolarClient17unregisterPrinterEv
void PolarClient::unregisterPrinter()
{
    unregister();
}

// ADDRESS: FIRMWAREEXE 0x00164b44
// SYMBOL: _ZN11PolarClient8OnOpenedEv
void PolarClient::OnOpened()
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 1177;
    MainWindow::instMainWindow->m_cloudState = 3;
}

// ADDRESS: FIRMWAREEXE 0x00164bec
// SYMBOL: _ZN11PolarClient8OnFailedEv
void PolarClient::OnFailed()
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 1183;
}

// ADDRESS: FIRMWAREEXE 0x001688cc
// SYMBOL: _ZN11PolarClient18sendPrintingStatusE7QString
int PolarClient::sendPrintingStatus(QString)
{
    MainWindow::instMainWindow->m_polarState = 3;
    if (MainWindow::instMainWindow->m_cloudState == 3) {
        statusUpdate();
    }
    setPrintingFlag(true);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00168bd4
// SYMBOL: _ZN11PolarClient15sendPauseStatusEv
int PolarClient::sendPauseStatus()
{
    MainWindow::instMainWindow->m_polarState = 4;
    if (MainWindow::instMainWindow->m_cloudState == 3) {
        statusUpdate();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00168c90
// SYMBOL: _ZN11PolarClient16sendResumeStatusEv
int PolarClient::sendResumeStatus()
{
    MainWindow::instMainWindow->m_polarState = 3;
    if (MainWindow::instMainWindow->m_cloudState == 3) {
        statusUpdate();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00168cb8
// SYMBOL: _ZN11PolarClient18sendCompleteStatusEv
int PolarClient::sendCompleteStatus()
{
    if (MainWindow::instMainWindow->m_cloudState == 3) {
        MainWindow::instMainWindow->m_polarState = 7;
        statusUpdate();
        sleep(1);
        statusUpdate();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0026c43c
// SYMBOL: _ZNK11PolarClient10metaObjectEv
const QMetaObject *PolarClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026c450
// SYMBOL: _ZN11PolarClient20sig_Register_successEv
void PolarClient::sig_Register_success()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c460
// SYMBOL: _ZN11PolarClient18sig_start_RegisterE7QString
void PolarClient::sig_start_Register(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026c480
// SYMBOL: _ZN11PolarClient23sig_conneted_polarcloudEv
void PolarClient::sig_conneted_polarcloud()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c490
// SYMBOL: _ZN11PolarClient26sig_error_close_polarcloudEv
void PolarClient::sig_error_close_polarcloud()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c4a0
// SYMBOL: _ZN11PolarClient19sig_cloudstartprintE7QStringbbb
void PolarClient::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4)
{
    void *_a[] = { 0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026c4d8
// SYMBOL: _ZN11PolarClient15sig_printActionESs
void PolarClient::sig_printAction(std::string _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026c4f8
// SYMBOL: _ZN11PolarClient30sig_cloudDownloadProgressCloseEv
void PolarClient::sig_cloudDownloadProgressClose()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c508
// SYMBOL: _ZN11PolarClient29sig_cloudDownloadProgressShowE7QStringS0_b
void PolarClient::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026c534
// SYMBOL: _ZN11PolarClient32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
void PolarClient::sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// qt_static_metacall body (stock _ZN11PolarClient18qt_static_metacall
// @0x0026c558, .symtab size 0x482): unanchored here (no ADDRESS/SYMBOL
// row, no rebrew-functions.toml binding); codegen exactness is the
// near-miss lane's, not verified by this file's test.
void PolarClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PolarClient *_t = static_cast<PolarClient *>(_o);
        switch (_id) {
        case 0: _t->sig_Register_success(); break;
        case 1: _t->sig_start_Register((*reinterpret_cast<QString *>(_a[1]))); break;
        case 2: _t->sig_conneted_polarcloud(); break;
        case 3: _t->sig_error_close_polarcloud(); break;
        case 4: _t->sig_cloudstartprint((*reinterpret_cast<QString *>(_a[1])), (*reinterpret_cast<bool *>(_a[2])), (*reinterpret_cast<bool *>(_a[3])), (*reinterpret_cast<bool *>(_a[4]))); break;
        case 5: _t->sig_printAction((*reinterpret_cast<std::string *>(_a[1]))); break;
        case 6: _t->sig_cloudDownloadProgressClose(); break;
        case 7: _t->sig_cloudDownloadProgressShow((*reinterpret_cast<QString *>(_a[1])), (*reinterpret_cast<QString *>(_a[2])), (*reinterpret_cast<bool *>(_a[3]))); break;
        case 8: _t->sig_cloudDownloadErrorDialogShow((*reinterpret_cast<Icon_Type *>(_a[1])), (*reinterpret_cast<QString *>(_a[2]))); break;
        case 9: _t->sig_emitShotPic(); break;
        case 10: _t->sig_reconnect(); break;
        case 11: _t->polarCloudStart(); break;
        case 12: _t->polarCloudStop(); break;
        case 13: _t->func_emit_cloudPrint((*reinterpret_cast<QString *>(_a[1]))); break;
        case 14: _t->file_download_completed((*reinterpret_cast<QString *>(_a[1]))); break;
        case 15: _t->slot_connect_cloud(); break;
        case 16: _t->statusUpdate(); break;
        case 17: _t->cancelStatusUpdate(); break;
        case 18: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sendPrintingStatus((*reinterpret_cast<QString *>(_a[1]))); } break;
        case 19: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sendPauseStatus(); } break;
        case 20: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sendCancelStatus(); } break;
        case 21: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sendResumeStatus(); } break;
        case 22: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sendCompleteStatus(); } break;
        case 23: if (_a[0]) { *reinterpret_cast<int *>(_a[0]) = _t->sendIdleStatus(); } break;
        case 24: _t->slot_checkNetwork(); break;
        case 25: _t->emitShotPic(); break;
        case 26: _t->polarPictureUpdate(); break;
        case 27: _t->slot_reconnect(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026c9dc
// SYMBOL: _ZN11PolarClient15sig_emitShotPicEv
void PolarClient::sig_emitShotPic()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c9ec
// SYMBOL: _ZN11PolarClient13sig_reconnectEv
void PolarClient::sig_reconnect()
{
    QMetaObject::activate(this, &staticMetaObject, 10, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026c9fc
// SYMBOL: _ZN11PolarClient11qt_metacastEPKc
void *PolarClient::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PolarClient))
        return static_cast<void*>(const_cast<PolarClient*>(this));
    return QObject::qt_metacast(_clname);
}

// ADDRESS: FIRMWAREEXE 0x0026ca28
// SYMBOL: _ZN11PolarClient11qt_metacallEN11QMetaObject4CallEiPPv
int PolarClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 28)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    return _id;
}

