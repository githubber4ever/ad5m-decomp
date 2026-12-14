#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <unwind.h>
#include <string>

// ============================================================
// TU layout (all -O2; do not merge the moc block into
// ff_batch7_moc.cpp): distinct original TUs retained in one file
// only until rehome, each block self-contained below in VA order
// within its own cluster:
//   qrc_language.cpp    0x272360..0x2723c3  qInit/qCleanupResources_language
//   <libgcc unwind>     0x0cd2e8            unwindCallback (static)
//   <thread helper>     0x0bd690            pthreadM105
//   popen.cpp fragment  0x15be60            vpclose (vpopen in own TU)
//   moc_NetworkHot /
//   moc_ExtruderTypeInfo 0x26af2c / 0x2701c8 qt_static_metacall (QString stub, see below)
// The moc metacalls stay here, not in ff_batch7_moc.cpp: they need
// the inline QString ref()/deref() stub below to reproduce stock
// refcount sequences, which ff_batch7_moc.cpp does not provide.
// Keep the qrc_language VA block contiguous; bindings name this file.
// Registered RELOC (140/140B, 170/170B) via promoting rebrew test.
// Attribution: qInit/qCleanupResources_language and the
// __dest_class__ dtor in this TU are stock Qt 4.8.6 rcc-generated code
// (qrc_language.cpp, LIBRARY in upstream terms); their
// rebrew-functions.toml rows are kind="FUNCTION" (mistagged, must be
// retagged LIBRARY by toml owner; byte matching unaffected).
// unwindCallback @0xcd2e8 is libgcc/eglibc _Unwind helper code
// (LIBRARY upstream), likewise row kind="FUNCTION" (mistagged).
// `library bind-source` refuses .cpp (C-only) and `library adopt`
// needs a stock-archive match, so neither CLI retags these rows;
// `source binding rebind` errors "outside discovery roots" on this
// file. Retag needs a toml-capable CLI verb. All other rows are
// first-party FUNCTION (see DEPENDENCIES.md s.1), including the
// NetworkHot/ExtruderTypeInfo qt_static_metacall rows @0x0026af2c/
// @0x002701c8 (first-party moc fragments, RELOC 140B/170B); their
// toml rows are file-less verdicts (size/status only). Bind only via
// `orphans drop <va>` + `source register` + single-VA
// `rebrew test --va/--symbol/--size` restore (naked register drops
// SIZE and breaks file test; register also derives demangled
// "_Class::qt_static_metacall" symbols, cf. SetTempDialog rows in
// ff_batch7_moc.cpp, so do not re-register blindly).
// Verified via `rebrew match-lib --dry-run`: archives fully bound
// (libstdc++ 5, libgcc/libsupc++ 0 new); sourceless candidates not
// yet in toml: eglibc 5 (__libc_csu_init/fini, __stat/__fstat/stat64)
// and paho.mqtt.c 25 (MQTTProtocol_*/MQTTPacket_send_*/MQTTPersistence_*).
// Apply requires toml owner (`match-lib --apply`); no binding change.
// ============================================================

extern bool qRegisterResourceData(int version, const unsigned char *tree,
                                  const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree,
                                    const unsigned char *name, const unsigned char *data);

// Stock rcc lang set is LOCAL .rodata (.symtab sec15 OBJECT LOCAL:
// _ZL16qt_resource_data @0x597e28 size 0x7267a (468602; previously
// misread as decimal 468858 = 0x7277a), _ZL16qt_resource_name
// @0x60a4a4 size 664, _ZL18qt_resource_struct @0x60a73c size 238).
// The res set shares these three mangled names as distinct LOCAL
// symbols (@0x3e8330/0x593a88/0x596554, ff_batch9_utils_app.cpp);
// VA distinguishes the two sets in .symtab.
// No qt_resource_*_lang globals exist in .symtab and no other TU
// references these names, so keep them TU-local (mirrors res set in
// ff_batch9_utils_app.cpp): external linkage invented GLOBAL
// _Z23qt_resource_data_lang etc. absent from firmwareExe.
static const unsigned char qt_resource_data_lang[468602] = { 1 };
static const unsigned char qt_resource_name_lang[664] = { 4 };
static const unsigned char qt_resource_struct_lang[238] = { 5 };

// ADDRESS: FIRMWAREEXE 0x00272360
// SYMBOL: _Z23qInitResources_languagev
int qInitResources_language()
{
    qRegisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x00272380
// SYMBOL: _Z26qCleanupResources_languagev
int qCleanupResources_language()
{
    qUnregisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
    return 1;
}

struct qCleanupResources_language__dest_class__ {
    ~qCleanupResources_language__dest_class__();
};

// ADDRESS: FIRMWAREEXE 0x002723a0
// SYMBOL: _ZN40qCleanupResources_language__dest_class__D1Ev
qCleanupResources_language__dest_class__::~qCleanupResources_language__dest_class__()
{
    qUnregisterResourceData(0x01, qt_resource_struct_lang, qt_resource_name_lang, qt_resource_data_lang);
}

// ============================================================
// pthreadM105
// ============================================================

enum QtMsgTypeFake { QtDebugMsgFake = 0, QtWarningMsgFake = 1, QtCriticalMsgFake = 2 };
// pthreadM105 uses this fake QDebug (68B orig); real Qt QDebug inlines to 140B.
// Stock Qt 4.8.6 QDebug (qdebug.h:74) is a single `Stream *stream`
// (QDebug::Stream{ QTextStream ts; QString buffer; int ref; ... }).
// Only the pointer is touched via out-of-line ctor/dtor/operator<<
// here, so the pointee stays opaque; naming the nested type keeps
// the layout honest without inlining the 68B Stream construction.
class QDebug {
public:
    struct Stream;
    Stream *stream; // +0x00 (only member, Qt 4.8.6 qdebug.h)
    QDebug(int t);
    ~QDebug();
    QDebug &operator<<(const char *s);
};

// SerialObject : public QObject in moc_serial_object.cpp (29
// signals, staticMetaObject @0x3d7bc0, _ZTI12SerialObject@0x3d820c
// base _ZTI7QObject@0x6a14d8 in firmwareExe .rodata); only this
// slot is called here (pthreadM105 @0xbd690). Base declared for
// layout fidelity (vptr@+0x00, d_ptr@+0x04); the this-pointer
// passes through unchanged, so call-site codegen is unaffected.
// Minimal complete QObject head (vptr@+0x00, d_ptr@+0x04 per
// Qt 4.8.6 qobject.h); moc block below reopens with fuller stub
// in the #else branch - kept separate to preserve its codegen.
class QObject {
public:
    virtual ~QObject();
    void *d_ptr; // +0x04 QObjectData*
};
class SerialObject : public QObject {
public:
    void hostHeartCheckTemperature();
};

// ADDRESS: FIRMWAREEXE 0x000bd690
// SYMBOL: _Z11pthreadM105Pv
void *pthreadM105(void *arg)
{
    SerialObject *obj = static_cast<SerialObject *>(arg);
    QDebug(2) << "pthreadM105" << __FUNCTION__;
    while (true) {
        obj->hostHeartCheckTemperature();
        sleep(1);
    }
}

// ============================================================
// unwindCallback
// ============================================================

struct UnwindState {
    int fd;
    int depth;
};

// ADDRESS: FIRMWAREEXE 0x000cd2e8
// SYMBOL: _ZL14unwindCallbackP15_Unwind_ContextPv
static __attribute__((used)) _Unwind_Reason_Code unwindCallback(_Unwind_Context *context, void *arg)
{
    UnwindState *state = static_cast<UnwindState *>(arg);
    if (state->depth >= 64) {
        return _URC_END_OF_STACK;
    }
    uintptr_t ip = _Unwind_GetIP(context);
    dprintf(state->fd, "  #%02d: 0x%08x\n", state->depth, static_cast<unsigned int>(ip));
    state->depth++;
    return _URC_NO_REASON;
}

// ============================================================
// vpclose (popen.cpp TU fragment; vpopen writer in its own TU)
// ============================================================

// Stock vpopen file-statics are LOCAL .bss in declaration order:
// _ZL7openmax @0x6a210c (4B), _ZL8childpid @0x6a2110 (pid_t*),
// _ZL5maxfd @0x6a2114 (4B) (.symtab sec26 OBJECT LOCAL 4B each; no
// `vpopen_statics` symbol exists). vpclose reads childpid via the
// 0x6a210c base +4, so keep the three as one extern block; the
// block's asm name is the stock base symbol _ZL7openmax, which
// reproduces stock [base+#4] addressing and 88/88B RELOC
// (separate asm-labelled externs compile 86/88B NEAR_MATCHING).
struct VpopenStatics {
    int openmax;
    pid_t *childpid;
    int maxfd;
};
extern VpopenStatics vpopen_statics asm("_ZL7openmax");

// ADDRESS: FIRMWAREEXE 0x0015be60
// SYMBOL: _Z7vpcloseP8_IO_FILE
int vpclose(FILE *fp)
{
    if (vpopen_statics.childpid == 0)
        return -1;
    int fd = fileno(fp);
    pid_t pid = vpopen_statics.childpid[fd];
    if (pid == 0)
        return -1;
    vpopen_statics.childpid[fd] = 0;
    if (fclose(fp) == EOF)
        return -1;
    int stat;
    while (waitpid(pid, &stat, 0) < 0) {
        if (errno != EINTR)
            return -1;
    }
    return stat;
}

// ============================================================
// moc_NetworkHot.cpp / moc_ExtruderTypeInfo.cpp fragments:
// moc qt_static_metacall (QString-signal slots)
// Stub-only (no real Qt headers): the earlier __has_include Qt
// branch never compiled in this TU (the SerialObject/QDebug heads
// above conflict with Qt's QObject/QDebug), and real
// QDialog/QString inlining compiles 160B vs 140B stock for
// NetworkHot (register allocation + cleanup landing pad), so the
// stub below is the byte-matching path under every cflags set.
// Qt 4.8.6 qstring.h: copy ctor = { d(other.d); d->ref.ref(); },
// dtor = { if (!d->ref.deref()) free(d); } with Data{ref,...}
// and QBasicAtomicInt::ref/deref inlined as ldrex/add|sub/strex
// loops (qatomic_armv6.h). Declaring ctor/dtor out-of-line
// compiled 8B short (SIZE_MISMATCH) for both slots.
// ============================================================

// QObject already defined above (SerialObject head); d_ptr word
// there keeps this stub layout-identical.
// Stock QMetaObject is 16B (superdata/stringdata/data/extraData);
// NetworkHot/ExtruderTypeInfo staticMetaObject are 16B .rodata.
struct QMetaObject {
    const void *superdata;
    const void *stringdata;
    const void *data;
    const void *extraData;
    enum Call { InvokeMetaMethod = 0 };
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
struct QBasicAtomicInt {
    volatile int _q_value;
    bool ref() {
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
    bool deref() {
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
    ~QString() { if (!d->ref.deref()) free(d); }
    static void free(Data *dd);
};
class NetworkHot : public QDialog { // _ZTI base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    void on_hidePasswd_pressed();
    void receiveData(QString data);
    void on_switchHot_clicked();
    void doApThreadEnd();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026af2c
// SYMBOL: _ZN10NetworkHot18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkHot::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkHot *_t = static_cast<NetworkHot *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_hidePasswd_pressed(); break;
        case 2: _t->receiveData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->on_switchHot_clicked(); break;
        case 4: _t->doApThreadEnd(); break;
        default: ;
        }
    }
}

class ExtruderTypeInfo : public QDialog { // _ZTI base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    void on_toolButton_clicked();
    void on_btnType1_pressed();
    void on_btnType2_pressed();
    void on_btnType3_pressed();
    void on_btnType4_pressed();
    void on_btnType1_clicked();
    void on_btnType2_clicked();
    void on_btnType3_clicked();
    void on_btnType4_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002701c8
// SYMBOL: _ZN16ExtruderTypeInfo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ExtruderTypeInfo::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ExtruderTypeInfo *_t = static_cast<ExtruderTypeInfo *>(_o);
        switch (_id) {
        case 0: {
            QString _t1 = (*reinterpret_cast< QString(*)>(_a[1]));
            void *_a2[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
            QMetaObject::activate(_t, &staticMetaObject, 0, _a2);
        } break;
        case 1: _t->on_toolButton_clicked(); break;
        case 2: _t->on_btnType1_pressed(); break;
        case 3: _t->on_btnType2_pressed(); break;
        case 4: _t->on_btnType3_pressed(); break;
        case 5: _t->on_btnType4_pressed(); break;
        case 6: _t->on_btnType1_clicked(); break;
        case 7: _t->on_btnType2_clicked(); break;
        case 8: _t->on_btnType3_clicked(); break;
        case 9: _t->on_btnType4_clicked(); break;
        default: ;
        }
    }
}
