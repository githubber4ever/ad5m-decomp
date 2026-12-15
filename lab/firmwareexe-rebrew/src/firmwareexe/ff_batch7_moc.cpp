#include <string>
#include <vector>
#include <pthread.h>
#include <stdint.h>

// Attribution: all 47 anchors here are first-party moc FUNCTION
// (Qt 4.8.6-generated moc code for FlashForge classes); no QtCore/
// QtGui LIBRARY rows are bound in this TU — Qt itself is DT_NEEDED.
// 45 are toml-bound to this file; NetworkHot/ExtruderTypeInfo
// metacalls below (@0x0026af2c/0x002701c8) are file-less RELOC
// verdicts pending toml-owner rebind (see TU boundary below).
// Real Qt 4.8.6 headers when built with the Qt include path
// (__has_include pattern as moc_serial_object.cpp); stub fallback
// below reproduces the exact moc codegen under the default no-Qt
// cflags recorded in rebrew-functions.toml. Stock QMetaObject is 16B
// (superdata/stringdata/data/extraData); every staticMetaObject is
// 16B .rodata (e.g. SerialObject @0x3d7bc0, NetworkHot @0x3daa40).
// TU boundary: this file is the consolidated moc TU (all -O2,
// no Qt include needed under recorded cflags). SerialObject
// signals stay in moc_serial_object.cpp (own moc_SerialObject.cpp
// unit, 29 signals @0x268dd0..0x2696bc, VA-disjoint from the
// 0x268c6c PrintList block here); NetworkHot/ExtruderTypeInfo
// metacalls (ex ff_batch9_free_funcs.cpp, with their inline
// QString stub hoisted above NetworkHot) sit at their VA slots
// (0x0026af2c / 0x002701c8) and are proven RELOC (`--no-promote`,
// 140/170B) under this TU's cflags, without perturbing
// SetTempDialog .part.0 numbering (first-position block above).
// Consolidation re-verified 2026-12-15 (rebrew 6.154.0): 47/47
// anchors EXACT+RELOC; both metacalls RELOC-NORMALIZED MATCH via
// explicit --va/--size/--symbol tests. `source rehome` refuses
// them ("no function row" -- verdict-only rows) and `source
// binding rebind` refuses this .cpp ("outside the target/shared
// source discovery roots"), so file= stays with the toml lane.
#if defined(__has_include) && __has_include(<QtCore/QObject>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtGui/QDialog>) && __has_include(<QtGui/QApplication>)
#include <QtCore/QObject>
#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QApplication>
#else
struct QMetaObject {
    // Stock Qt 4.8.6 qobjectdefs.h QMetaObject::d (16B, cf.
    // _ZN13ConfirmDialog16staticMetaObjectE @0x3d8598): typed
    // superdata/stringdata/data/extradata, full Call enum. Former
    // const void* fields + truncated enum were size-identical
    // (16B) so codegen was unaffected; spell stock types so this
    // stub matches ff_batch9_moc04.cpp/mqtt_update_mgr.cpp.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extradata;          // +0x0c
    enum Call {
        InvokeMetaMethod = 0,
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
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

// Stock Qt 4.8.6 QObject (qobject.h): vptr@+0x00, d_ptr@+0x04.
// Virtual order now matches _ZTV7QObject / every derived
// _ZTV in firmwareExe (e.g. _ZTV17GlobalApplication @0x3e3300:
// [+0,TI,metaObject,qt_metacast,qt_metacall,D1,D0,event,...]):
// metaObject slot 0, qt_metacast slot 1, qt_metacall slot 2,
// D1 slot 3, D0 slot 4. Previously dtor-first put D1/D0 at
// slots 0/1 (qt_metacall coincidentally still slot 2). Bodies
// here call bases by qualified name (direct calls), so slot
// order does not change their codegen; verified by rebrew test.
// Derived bases below verified vs _ZTI base slots (.rodata):
// QDialog/QWidget/QObject as declared. QApplication stub below is
// NOT the stock chain (stock: QApplication->QGuiApplication->
// QCoreApplication->QObject; _ZTI12QApplication is 12B .bss
// @0x6a1438 in the Qt lib, _ZTI17GlobalApplication @0x3e32f4 base
// = _ZTI12QApplication): only the qt_metacall slot reachable from
// GlobalApplication::qt_metacall matters here, and stock calls it
// via PLT direct call (@0x26e05a blx 0x314b8), not a vtable slot.
class QObjectData;
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *name);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    QObjectData *d_ptr; // +0x04 (Qt 4.8.6 qobject.h; was void*, same 4B slot)
};

// Stock: QDialog derives QWidget; QWidget : QObject+QPaintDevice
// (qwidget.h:150, sole member QWidgetData* data qwidget.h:815).
// Stub below keeps only the QObject primary chain reachable from
// these moc bodies (no QPaintDevice member accessed here; _ZThn8_
// thunks live in ff_batch9_qwidget_thunks.cpp). _ZTI7QDialog 12B,
// _ZTI7QWidget 32B; QWidget::qt_metacall UND. Mirrors moc_metacall.cpp.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QApplication : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// Filament_Type enumerators 0..12 canonical per
// language_filament_ui.cpp / printer_dialogs.cpp
// (Filament_None=0, Filament_PLA=1..Filament_Custom=12;
// GuiderFilament::showFilamentType ff_batch11_dialogs.cpp sets
// PLA/PLA-CF/ABS/PETG/PETG-CF/PA/TPU/PC/PAHT/PA-CF/PET-CF/Custom
// per case 1..12). Only the type identity matters in this moc TU
// (confirmType dispatch loads _a[1] as Filament_Type); values
// unchanged. Enumerator names canonical per printer_dialogs.cpp /
// language_filament_ui.cpp (Filament_None=0..Filament_Custom=12).
enum Filament_Type {
    Filament_None = 0,
    Filament_PLA = 1,
    Filament_PLA_CF = 2,
    Filament_ABS = 3,
    Filament_PETG = 4,
    Filament_PETG_CF = 5,
    Filament_PA = 6,
    Filament_TPU = 7,
    Filament_PC = 8,
    Filament_PAHT = 9,
    Filament_PA_CF = 10,
    Filament_PET_CF = 11,
    Filament_Custom = 12
};

/* No qt_static_metacall_part0 extern here: no such symbol exists in
 * firmwareExe .symtab (stock clones are LOCAL
 * _ZN<cls>18qt_static_metacall...part.N) and this TU never calls it
 * (moc_metacall.cpp declares its own). Dead declaration removed. */

// Qt resource tables (qt_resource_*_res/_lang) are defined in
// ff_batch9_utils_app.cpp / ff_batch9_free_funcs.cpp with stock .rodata
// sizes; this moc TU does not reference them.

// TU layout: one class block per moc unit, VA-sorted by first
// ADDRESS anchor (consolidated from interleaved ff_batch7_moc sections;
// NetworkHot/ExtruderTypeInfo ex-EOF blocks now at VA slots).
// qt_static_metacall precedes its qt_metacall caller within each block
// so the -O2 IPA .part split matches stock; do not separate pairs.
// Exception: SetTempDialog (ex ff_batch9_moc25.cpp, consolidated here)
// sits first, not at its 0x0026b120 VA slot: GCC numbers IPA .part
// clones in TU order, and only the first split position reproduces
// stock _ZN13SetTempDialog18qt_static_metacall...part.0 (later slots
// yield .part.1/.part.8). Its qt_metacall caller body is present only
// to trigger that split; the 0x0026b234 binding stays in
// moc_metacall.cpp, so the caller carries no ADDRESS anchor here.
// Toml rows @0x0026b120/@0x0026b1d4 carry demangled symbol
// "_SetTempDialog::qt_static_metacall" (register artifact, both
// rows identical) vs mangled SYMBOL anchors below; file test passes
// via ADDRESS+SYMBOL anchors. Correct symbols are mangled
// _ZN13SetTempDialog18qt_static_metacall...ppv[.part.0] (see below)
// — toml owner to fix via CLI, do not re-register blindly.

// --- SetTempDialog (moc) ---
class SetTempDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN13SetTempDialog25staticMetaObjectExtraDataE @0x3db398, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0, qt_static_metacall
    // @0x26b1d5}; SMO word4 points here. Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    inline void sig_sendValue(int _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_cancel_clicked();
    void on_stop_clicked();
    void on_number0_clicked();
    void on_number1_clicked();
    void on_number2_clicked();
    void on_number3_clicked();
    void on_number4_clicked();
    void on_number5_clicked();
    void on_number6_clicked();
    void on_number7_clicked();
    void on_number8_clicked();
    void on_number9_clicked();
    void on_numberDelete_clicked();
    void on_numberClear_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b120
// SYMBOL: _ZN13SetTempDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b1d4
// SYMBOL: _ZN13SetTempDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
__attribute__((section(".text.static"))) void SetTempDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SetTempDialog *_t = static_cast<SetTempDialog *>(_o);
        switch (_id) {
        case 0: _t->sig_sendValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->on_decrease_clicked(); break;
        case 2: _t->on_increase_clicked(); break;
        case 3: _t->on_ok_clicked(); break;
        case 4: _t->on_cancel_clicked(); break;
        case 5: _t->on_stop_clicked(); break;
        case 6: _t->on_number0_clicked(); break;
        case 7: _t->on_number1_clicked(); break;
        case 8: _t->on_number2_clicked(); break;
        case 9: _t->on_number3_clicked(); break;
        case 10: _t->on_number4_clicked(); break;
        case 11: _t->on_number5_clicked(); break;
        case 12: _t->on_number6_clicked(); break;
        case 13: _t->on_number7_clicked(); break;
        case 14: _t->on_number8_clicked(); break;
        case 15: _t->on_number9_clicked(); break;
        case 16: _t->on_numberDelete_clicked(); break;
        case 17: _t->on_numberClear_clicked(); break;
        case 18: _t->on_numberClear_pressed(); break;
        case 19: _t->on_numberClear_released(); break;
        default: ;
        }
    }
}

// Caller in its own section: keeps .part.0/wrapper clones adjacent in
// .text (stock distance), so the wrapper branch offset stays EXACT.
__attribute__((section(".text.caller"))) int SetTempDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 20)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 20;
    }
    return _id;
}

// Canonical lock stubs (Qt 4.8.6 qmutex.h/qreadwritelock.h: single
// Private* d word, 4B ARM32; ctor/dtor out-of-line in Qt). Decl-only
// here: no member of PrintList::m_lock / HttpCmdManager::m_mutex is
// accessed in this moc TU (qt_static_metacall bodies only), so typing
// the slots preserves codegen; d is never dereferenced here.
class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    QMutexData *d;
};
// Forward-only: canonical typed m_net member below (ctor @0x1d5a40
// stores new AppNetworkManager(10) @0x1d3b28 to +0x50; canonical
// ff_batch10_net_cloud.cpp / include/classes/HttpCmdManager.h);
// no method odr-used in this TU.
class AppNetworkManager;
struct QReadWriteLockPrivate;
class QReadWriteLock {
public:
    QReadWriteLock();
    ~QReadWriteLock();
    QReadWriteLockPrivate *d;
};

// --- PrintList (moc) ---
class PrintList : public QObject {
public:
    // Canonical layout per include/classes/PrintList.h /
    // ff_batch9_utils_app.cpp (ctor @0xaa764 evidenced above:
    // QReadWriteLockC1(this+8), vector triple zeroed
    // +0x0c/+0x10/+0x14; D1 walks 60B elements).
    static const QMetaObject staticMetaObject;
    // _ZN9PrintList25staticMetaObjectExtraDataE @0x3d7ae0, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0, qt_static_metacall
    // @0x268c6d}; SMO word4 points here. Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    QReadWriteLock m_lock; // +0x08 (Qt 4.8.6, 4B d word)
    // Canonical StrVec triple per include/classes/PrintList.h /
    // ff_batch9_utils_app.cpp (libstdc++ _Vector_base words;
    // ctor @0xaa764 zeroes +0x0c/+0x10/+0x14). Flat m_vecBegin/
    // End/Cap spellings renamed to the stock _M_* names; same
    // 12B span, unaccessed in this moc TU.
    struct StrVec {
        void **_M_start;          // +0x0c
        void **_M_finish;         // +0x10
        void **_M_end_of_storage; // +0x14
    };
    StrVec m_vec; // +0x0c..+0x17 (std::vector<60B element> triple)
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
typedef char PrintList_m_lock_at_0x08[__builtin_offsetof(PrintList, m_lock) == 0x08 ? 1 : -1];
typedef char PrintList_m_vec_at_0x0c[__builtin_offsetof(PrintList, m_vec) == 0x0c ? 1 : -1];
// ADDRESS: FIRMWAREEXE 0x00268c6c
// SYMBOL: _ZN9PrintList18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PrintList::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- ConfirmDialog (moc) ---
class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN13ConfirmDialog25staticMetaObjectExtraDataE @0x3d8760,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x269949}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269948
// SYMBOL: _ZN13ConfirmDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ConfirmDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ConfirmDialog *_t = static_cast<ConfirmDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// --- WaitMovieDialog (moc) ---
class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00269ac4
// SYMBOL: _ZN15WaitMovieDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void WaitMovieDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- ProgressDialog (moc) ---
class ProgressDialog : public QDialog {
public:
    void on_ok_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269b20
// SYMBOL: _ZN14ProgressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ProgressDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ProgressDialog *_t = static_cast<ProgressDialog *>(_o);
        switch (_id) {
        case 0: _t->on_ok_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x00269b58
// SYMBOL: _ZN14ProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
int ProgressDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- OneLableDialog (moc) ---
class OneLableDialog : public QDialog { // _ZTI14OneLableDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026a240
// SYMBOL: _ZN14OneLableDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void OneLableDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// Inline QString stub (ex ff_batch9_free_funcs.cpp EOF block): stub-only
// (no real Qt QString): real QDialog/QString inlining compiles 160B vs
// 140B stock for NetworkHot, so ref/deref stub is required for RELOC.
// This TU's stub QMetaObject/QWidget/QDialog heads above already provide
// the bases; the stub path matches the recorded cflags.
// Qt 4.8.6 qstring.h: copy ctor = { d(other.d); d->ref.ref(); },
// dtor = { if (!d->ref.deref()) free(d); }.
// Stub only: under the __has_include Qt path above, <QtCore/QObject>
// already defines QString/QBasicAtomicInt, so the stub must not
// redefine them (recorded cflags have no Qt -I, stub path unchanged).
#if !(defined(__has_include) && __has_include(<QtCore/QObject>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtGui/QDialog>) && __has_include(<QtGui/QApplication>))
struct QBasicAtomicInt {
    volatile int _q_value;
    // NOTE: __atomic_add/sub_fetch builtins were tried here (as in
    // print_ui.cpp) but Linaro 4.9.4 emits different codegen than
    // the stock ldrex/strex loop in this TU's QString metacall
    // bodies (NetworkHot/ExtruderTypeInfo drop to SIZE_MISMATCH
    // 53/132B, 51/162B under `rebrew test --no-promote`), so the
    // explicit loop is retained for 47/47 EXACT+RELOC. Do not
    // "modernize" without re-verifying both rows.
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
#endif // stub QString (see guard above)

// --- NetworkHot (moc; ex ff_batch9_free_funcs.cpp, distinct moc_networkHot.cpp TU) ---
// VA slot 0x0026af2c between OneLableDialog 0x0026a240 and LoadFilament
// 0x0026b36c; no .part clone, so position cannot perturb SetTempDialog
// .part.0 numbering (first-position block above). Inline QString stub
// in the stub block below is required for RELOC (see stub comment).
class NetworkHot : public QDialog { // _ZTI base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    // _ZN10NetworkHot25staticMetaObjectExtraDataE @0x3dac88, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0, qt_static_metacall
    // @0x26af2d}; SMO word4 points here. Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    // Signal index 0 per qt_meta_data_NetworkHot (apThreadEnd @0x26afb8,
    // _ZN10NetworkHot11apThreadEndEv; emitter in moc_ui_signals.cpp).
    // Decl-only naming the signal slot 0 (case 0 below keeps the stock
    // inline-activate shape; calling it here inlined the emitter and
    // shrank this metacall, verified). Slots remain 1..4 as in stock.
    void apThreadEnd();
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

// --- LoadFilament (moc) ---
class LoadFilament : public QWidget { // _ZTI12LoadFilament base _ZTI7QWidget (ff_batch9_qwidget_thunks.cpp; kept QWidget there)
public:
    void doLoadProgress();
    void closeWidget();
    void on_start_clicked();
    void moveCenter();
    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b36c
// SYMBOL: _ZN12LoadFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void LoadFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LoadFilament *_t = static_cast<LoadFilament *>(_o);
        switch (_id) {
        case 0: _t->closeWidget(); break;
        case 1: _t->doLoadProgress(); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->moveCenter(); break;
        case 4: _t->on_showFilamentType_clicked(); break;
        case 5: _t->confirmType((*reinterpret_cast<Filament_Type *>(_a[1])), (*reinterpret_cast<int *>(_a[2]))); break;
        case 6: _t->on_start_clicked(); break;
        case 7: _t->on_again_clicked(); break;
        default: ;
        }
    }
}

// --- ClearFilament (moc) ---
class ClearFilament : public QWidget { // _ZTI13ClearFilament base _ZTI7QWidget (ff_batch9_qwidget_thunks.cpp; kept QWidget there)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b4f0
// SYMBOL: _ZN13ClearFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ClearFilament::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- CloudDownLoadProgress (moc) ---
class CloudDownLoadProgress : public QDialog {
public:
    void setMax(int v);
    void setValue(int v);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b84c
// SYMBOL: _ZN21CloudDownLoadProgress18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CloudDownLoadProgress::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CloudDownLoadProgress *_t = static_cast<CloudDownLoadProgress *>(_o);
        switch (_id) {
        case 0: _t->setMax((*reinterpret_cast<int *>(_a[1]))); break;
        case 1: _t->setValue((*reinterpret_cast<int *>(_a[1]))); break;
        default: ;
        }
    }
}

// --- ShowFirmwareLogs (moc) ---
class ShowFirmwareLogs : public QDialog {
public:
    void on_back_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d0b4
// SYMBOL: _ZN16ShowFirmwareLogs18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ShowFirmwareLogs::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ShowFirmwareLogs *_t = static_cast<ShowFirmwareLogs *>(_o);
        switch (_id) {
        case 0: _t->on_back_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d0ec
// SYMBOL: _ZN16ShowFirmwareLogs11qt_metacallEN11QMetaObject4CallEiPPv
int ShowFirmwareLogs::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- GuiderComplete (moc) ---
class GuiderComplete : public QDialog {
public:
    void on_home_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d820
// SYMBOL: _ZN14GuiderComplete18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderComplete::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderComplete *_t = static_cast<GuiderComplete *>(_o);
        switch (_id) {
        case 0: _t->on_home_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d858
// SYMBOL: _ZN14GuiderComplete11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderComplete::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- AutoCloseDialog (moc) ---
class AutoCloseDialog : public QDialog {
public:
    void autoClose();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d894
// SYMBOL: _ZN15AutoCloseDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void AutoCloseDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        AutoCloseDialog *_t = static_cast<AutoCloseDialog *>(_o);
        switch (_id) {
        case 0: _t->autoClose(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d8cc
// SYMBOL: _ZN15AutoCloseDialog11qt_metacallEN11QMetaObject4CallEiPPv
int AutoCloseDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- ChangeFilament (moc) ---
class ChangeFilament : public QWidget { // _ZTI14ChangeFilament base _ZTI7QWidget (ff_batch9_qwidget_thunks.cpp; kept QWidget there)
public:
    void doLoadProgress();
    void closeWidget();
    void on_start_clicked();
    void moveCenter();
    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026dea0
// SYMBOL: _ZN14ChangeFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ChangeFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ChangeFilament *_t = static_cast<ChangeFilament *>(_o);
        switch (_id) {
        case 0: _t->closeWidget(); break;
        case 1: _t->doLoadProgress(); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->moveCenter(); break;
        case 4: _t->on_showFilamentType_clicked(); break;
        case 5: _t->confirmType((*reinterpret_cast<Filament_Type *>(_a[1])), (*reinterpret_cast<int *>(_a[2]))); break;
        case 6: _t->on_start_clicked(); break;
        case 7: _t->on_again_clicked(); break;
        default: ;
        }
    }
}

// --- MakeImg (moc) ---
class MakeImg : public QDialog { // _ZTI7MakeImg base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026dfc0
// SYMBOL: _ZN7MakeImg18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MakeImg::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- GlobalApplication (moc) ---
class GlobalApplication : public QApplication {
public:
    void onTimeOut();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e01c
// SYMBOL: _ZN17GlobalApplication18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GlobalApplication::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GlobalApplication *_t = static_cast<GlobalApplication *>(_o);
        switch (_id) {
        case 0: _t->onTimeOut(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026e054
// SYMBOL: _ZN17GlobalApplication11qt_metacallEN11QMetaObject4CallEiPPv
int GlobalApplication::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QApplication::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- LcdProtect (moc) ---
class LcdProtect : public QDialog {
public:
    void on_btnClose_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e090
// SYMBOL: _ZN10LcdProtect18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void LcdProtect::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LcdProtect *_t = static_cast<LcdProtect *>(_o);
        switch (_id) {
        case 0: _t->on_btnClose_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026e0c8
// SYMBOL: _ZN10LcdProtect11qt_metacallEN11QMetaObject4CallEiPPv
int LcdProtect::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- HttpCmdManager (moc) ---
// Canonical layout per ff_batch10_net_cloud.cpp /
// ff_batch11_serial_app.cpp / include/classes/HttpCmdManager.h
// (QObject 8B head; ctor @0x1d5a40, start @0x1dada4 evidenced in
// app_client.cpp note). Declared-only here except sigCmdMsg
// (this TU touches no member, so moc codegen is unchanged).
// m_mutex typed QMutex via the stub above PrintList (4B d word).
class HttpCmdManager : public QObject {
public:
    struct AckItem {
        std::string a; // ackMsg args (AppClient::ackCmdResult forwards 5)
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    static const QMetaObject staticMetaObject;
    // _ZN14HttpCmdManager25staticMetaObjectExtraDataE @0x3e4d98,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x26fee1}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    bool m_stop;                  // +0x08
    volatile bool m_mqttOnline;   // +0x09 (isMqttOnline ldrb+uxtb)
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    uint8_t pad_11[0x14 - 0x11];
    QMutex m_mutex;               // +0x14 (Qt 4.8.6 QMutex, 4B d word)
    std::vector<AckItem> m_acks;  // +0x18 (12B -> +0x24)
    std::string m_baseUrl;        // +0x24 (start arg1 store)
    std::string m_authToken;      // +0x28 (start arg2; updateAuthToken)
    std::string m_clientId;       // +0x2c (start arg3)
    uint64_t m_cmdLastMsgId;      // +0x30 (start 4th arg; Config cursor)
    // Canonical names per include/classes/HttpCmdManager.h:
    // threadLoop @0x1dd80c loads [this,#0x38], subs #1, cmp #600
    // unsigned and clamps to 3; +0x40/+0x48 are ldrd/strd under
    // m_mutex as idle timestamps. Role names; offsets verified.
    uint32_t m_pollIntervalSec;   // +0x38 (ctor 3; threadLoop cmp 0x258)
    uint64_t m_lastPullMs;        // +0x40 (strd/ldrd under m_mutex in threadLoop)
    uint64_t m_lastHeartbeatMs;   // +0x48 (strd/ldrd under m_mutex in threadLoop)
    AppNetworkManager *m_net;     // +0x50 (ctor @0x1d5a40: new(0x20) +
                                  // AppNetworkManager(10) @0x1d3b28 stored
                                  // [this+0x50])

    void sigCmdMsg(std::string _t1);
};
typedef char HttpCmdManager_m_mutex_at_0x14[__builtin_offsetof(HttpCmdManager, m_mutex) == 0x14 ? 1 : -1];
typedef char HttpCmdManager_m_baseUrl_at_0x24[__builtin_offsetof(HttpCmdManager, m_baseUrl) == 0x24 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x0026ffb4
// SYMBOL: _ZN14HttpCmdManager9sigCmdMsgESs
void HttpCmdManager::sigCmdMsg(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- GlobalDomainManager (moc) ---
class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN19GlobalDomainManager25staticMetaObjectExtraDataE
    // @0x3e4ec8, 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x270041}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void sigDomainChanged(std::string _t1);
};

// ADDRESS: FIRMWAREEXE 0x00270128
// SYMBOL: _ZN19GlobalDomainManager16sigDomainChangedESs
void GlobalDomainManager::sigDomainChanged(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- ExtruderTypeInfo (moc; ex ff_batch9_free_funcs.cpp, distinct moc_extruderTypeInfo.cpp TU) ---
// VA slot 0x002701c8 between GlobalDomainManager 0x00270128 and InputCamera
// 0x00271508; no .part clone. Uses inline QString stub hoisted above.
class ExtruderTypeInfo : public QDialog { // _ZTI base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static const QMetaObject staticMetaObject;
    // _ZN16ExtruderTypeInfo25staticMetaObjectExtraDataE @0x3e5208,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x2701c9}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    // Signal index 0 per qt_meta_data_ExtruderTypeInfo (confirmTypeInfo
    // (QString) @0x270274, _ZN16ExtruderTypeInfo15confirmTypeInfoE7QString;
    // emitter in moc_ui_signals.cpp). Decl-only here: case 0 below keeps
    // the stock inline-activate shape, so calling it must not inline
    // the emitter body into this metacall (cf. NetworkHot apThreadEnd).
    void confirmTypeInfo(QString _t1);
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

// --- InputCamera (moc) ---
class InputCamera : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271508
// SYMBOL: _ZN11InputCamera18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void InputCamera::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- RTMPControl (moc) ---
class RTMPControl : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271550
// SYMBOL: _ZN11RTMPControl18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void RTMPControl::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- CameraControl (moc) ---
class CameraControl : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271598
// SYMBOL: _ZN13CameraControl18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CameraControl::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- TestQrencode (moc) ---
class TestQrencode : public QDialog { // _ZTI12TestQrencode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002716cc
// SYMBOL: _ZN12TestQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void TestQrencode::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- CompletePrintDialog (moc) ---
class CompletePrintDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN19CompletePrintDialog25staticMetaObjectExtraDataE
    // @0x3e62e8, 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x271729}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void on_close_clicked();
    void on_next_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271728
// SYMBOL: _ZN19CompletePrintDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CompletePrintDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CompletePrintDialog *_t = static_cast<CompletePrintDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->on_next_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// --- ErrorDialog (moc) ---
class ErrorDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN11ErrorDialog25staticMetaObjectExtraDataE @0x3e64b8, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x2717f1}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002717f0
// SYMBOL: _ZN11ErrorDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ErrorDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ErrorDialog *_t = static_cast<ErrorDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// --- ResumeDialog (moc) ---
class ResumeDialog : public QDialog {
public:
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271c4c
// SYMBOL: _ZN12ResumeDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ResumeDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ResumeDialog *_t = static_cast<ResumeDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x00271c84
// SYMBOL: _ZN12ResumeDialog11qt_metacallEN11QMetaObject4CallEiPPv
int ResumeDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- UncompressDialog (moc) ---
class UncompressDialog : public QDialog { // _ZTI16UncompressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271cac
// SYMBOL: _ZN16UncompressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UncompressDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- UncompressPrint (moc) ---
class UncompressPrint : public QDialog { // _ZTI15UncompressPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271cf4
// SYMBOL: _ZN15UncompressPrint18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UncompressPrint::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- RecoveryProgressDialog (moc) ---
class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271d3c
// SYMBOL: _ZN22RecoveryProgressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void RecoveryProgressDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- CancelDialog (moc) ---
class CancelDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN12CancelDialog25staticMetaObjectExtraDataE @0x3e7780,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x271d99}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271d98
// SYMBOL: _ZN12CancelDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CancelDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CancelDialog *_t = static_cast<CancelDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// --- NimManager (moc) ---
class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // _ZN10NimManager25staticMetaObjectExtraDataE @0x3e7990, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x271e39}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void sigNimRecvMsg(std::string _t1);
};

// ADDRESS: FIRMWAREEXE 0x00271fb4
// SYMBOL: _ZN10NimManager13sigNimRecvMsgESs
void NimManager::sigNimRecvMsg(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// --- WaitMovieBtn (moc) ---
class WaitMovieBtn : public QDialog {
public:
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00272084
// SYMBOL: _ZN12WaitMovieBtn18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void WaitMovieBtn::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        WaitMovieBtn *_t = static_cast<WaitMovieBtn *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x002720bc
// SYMBOL: _ZN12WaitMovieBtn11qt_metacallEN11QMetaObject4CallEiPPv
int WaitMovieBtn::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// --- OssLogUploader (moc) ---
class OssLogUploader : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002720e4
// SYMBOL: _ZN14OssLogUploader18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void OssLogUploader::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- CloudSliceQueueDialog (moc) ---
class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN21CloudSliceQueueDialog25staticMetaObjectExtraDataE
    // @0x3e7df0, 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x272141}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void on_btn_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00272140
// SYMBOL: _ZN21CloudSliceQueueDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CloudSliceQueueDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CloudSliceQueueDialog *_t = static_cast<CloudSliceQueueDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_btn_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// --- CloudSliceProgressDialog (moc) ---
class CloudSliceProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN24CloudSliceProgressDialog25staticMetaObjectExtraDataE
    // @0x3e7fe8, 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x2721e1}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    void on_btn_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002721e0
// SYMBOL: _ZN24CloudSliceProgressDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CloudSliceProgressDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CloudSliceProgressDialog *_t = static_cast<CloudSliceProgressDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_btn_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// --- CloudTaskLoadingDialog (moc) ---
class CloudTaskLoadingDialog : public QDialog { // _ZTI22CloudTaskLoadingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0027226c
// SYMBOL: _ZN22CloudTaskLoadingDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CloudTaskLoadingDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// --- CloudDecompressingDialog (moc) ---
class CloudDecompressingDialog : public QDialog { // _ZTI24CloudDecompressingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE (ff_batch9_qwidget_thunks.cpp)
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002722b4
// SYMBOL: _ZN24CloudDecompressingDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CloudDecompressingDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}
