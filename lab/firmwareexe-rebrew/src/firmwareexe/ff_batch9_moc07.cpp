// moc_guiderStart.cpp: GuiderStart meta-object TU (qt_static_metacall
// for on_Next_clicked/on_back_clicked/on_drop_clicked; qt_metacall
// 0x0026d408 itself is anchored in moc_metacall.cpp, not here).
// Base is QDialog, proven by firmwareExe .symtab/.rodata (not sibling
// spelling): _ZTI11GuiderStart @0x3e08cc (12B, .rodata) base pointer =
// _ZTI7QDialog @0x6a17f0 (12B, .bss, R_ARM_COPY from libQtGui);
// GuiderStart::staticMetaObject @0x3e07f0 (16B) superdata = QDialog
// staticMetaObject @0x6a14c8; _ZTV11GuiderStart @0x3e08d8 (264B)
// slots metaObject/qt_metacast/qt_metacall/D1/D0 =
// 0x26d3a9/0x26d3dd/0x26d409/0x18c609/0x18c7b1 (word dump + .symtab;
// qt_metacall sym VA 0x26d408 Thumb, word 0x26d409).
// qt_meta_stringdata_GuiderStart @0x3e0800 (68B) =
// "GuiderStart\0\0on_Next_clicked()\0on_back_clicked()\0on_drop_clicked()\0\0";
// qt_meta_data_GuiderStart @0x3e0844 (120B): revision 6, methodCount 3,
// matching the slot indices 0..2 and _id<3/_id-=3 below. Sibling TUs
// (ff_batch7_ui2.cpp:566, printer_dialogs.cpp:757) now agree on
// QDialog; do not respell any of them as QWidget or this chain away
// from QDialog without re-running rebrew test (moc07
// qt_static_metacall is EXACT/.part.0 RELOC here; qt_metacall
// 0x26d408 lives in moc_metacall.cpp as RELOC).
// Consolidation note: both halves plain -O2. Folding this TU into
// moc_metacall.cpp needs a rebrew rebind of the two anchored rows
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (2 FUNCTION first-party moc rows);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.
// Re-verified 2026-12-15 (rebrew 6.154.0, --dry-run --json):
// minizip zip.c 44/-O0, unzip.c 34/-O0, ioapi.c 16/-O0, tinyxml2.cpp
// 357/-O0 -fPIC, jsoncpp.cpp 1189/-O0 -fPIC, paho-mqtt-cpp
// async_client.cpp 86/-O3 -fPIC -std=gnu++11 -- all already
// LIBRARY, 0 new; none touch this TU's VAs. Qt 4.8.6 is DT_NEEDED
// (moc stubs declaration-only), never LIBRARY here.
// (moc_metacall.cpp outside this pass's owned files), so keep split.
// The stock moc_guiderStart TU (STT_FILE moc_guiderStart.cpp,
// readelf-verified 2026-12-14: metaObject @0x0026d3a8 through
// qt_metacall @0x0026d408, stringdata @0x3e0800, data @0x3e0844)
// is VA-contiguous @0x0026d3a8..0x0026d408
// (metaObject @0x0026d3a8 in moc_meta_object.cpp, qt_static_metacall
// .part.0 @0x0026d3bc + wrapper @0x0026d3d4 here, qt_metacast
// @0x0026d3dc in moc_metacast.cpp, qt_metacall @0x0026d408 in
// moc_metacall.cpp); the four-file split above is a bindings
// constraint, not the original TU boundary.
// Consolidation re-verified 2026-12-15 (rebrew 6.154.0): short-name
// rehome of 0x0026d3bc to moc_metacall.cpp:qt_static_metacall now
// dry-runs, but moc_metacall.cpp is outside this lane's writable
// scope and its qt_metacall block uses the load-bearing
// __builtin_expect + part0-shim spelling (NEAR_MATCHING there vs
// RELOC split, per note below); keep split, do not fold here.
// Qt 4.8.6 QMetaObject is 16B (superdata/stringdata/data/extradata
// per polar_flash_client.cpp/settings_ui.cpp); the former enum-only
// stub had no layout. No data member is touched here, so offsets
// cannot move; this only types the shared layout correctly.
// Real Qt 4.8.6 headers when built with the Qt include path (moc15
// pattern); stub fallback preserves EXACT/.part.0 RELOC under the
// plain -O2 rows (no Qt -I). Stub Call enumerators are
// qobjectdefs.h:448-459 in order.
#include <stdint.h>
#include <stddef.h>
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#define moc07_STUBS 0
#else
#define moc07_STUBS 1
struct QMetaObject {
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
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
};
// Binary SMO objects are 16B (e.g. _ZN11GuiderStart16staticMetaObjectE
// @0x3e07f0 16B .rodata); pin the stub so a future field edit cannot
// silently change sizeof. Compile-time only, codegen-neutral.
// ILP32-only: LP64 hosts widen pointers to 8B (sizeof 32).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char GuiderStart_QMetaObjectSizeCheck[(sizeof(QMetaObject) == 16) ? 1 : -1];
#endif
#endif

// _ZTV11GuiderStart @0x3e08d8 (264B .rodata): primary slots
// [0, _ZTI, metaObject@0x26d3a9, qt_metacast@0x26d3dd,
// qt_metacall@0x26d409, D1@0x18c609, D0@0x18c7b1, ...QWidget...]
// then secondary (offset -8) [_ZThn8 D1/D0, ...]. Declaring only
// qt_metacall emitted a 12B vtable with qt_metacall in the
// metaObject slot; the chain below mirrors polar_flash_client.cpp
// QObject order (metaObject/qt_metacast/qt_metacall/~QObject).
#if moc07_STUBS
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

class QWidget : public QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif // moc07_STUBS

struct Ui_GuiderStart;

class GuiderStart : public QDialog {
public:
    // Stock layout (.symtab/.text): GuiderStart ctor @0x18c7cc stores
    // the Ui_GuiderStart allocation at [this+0x14] (@0x18c7f0) and
    // _Znwj sizes are 24B (@0x48800 caller, @0x18c7e2 ui alloc);
    // real Qt 4.8.6 QDialog ends @+0x14, stub QDialog is vptr-only.
    // Pad keeps ui at +0x14 and sizeof 0x18 under either arm
    // (moc_guider_print_state.cpp precedent); no member is accessed
    // in this moc TU, so anchored bodies cannot move. Guarded size:
    // LP64 hosts widen real-Qt QDialog past 0x14, where the bare
    // subtraction underflows; the ternary keeps the host parseable
    // while the ARM32 (ILP32) size stays byte-identical.
    uint8_t pad_qdialog[(sizeof(QDialog) < 0x14) ? (0x14 - sizeof(QDialog)) : 0];
    Ui_GuiderStart *ui; // +0x14
    // firmwareExe .symtab sec26 (.bss) 4B OBJECT
    // _ZN11GuiderStart15instGuiderStartE @0x6a2214 (canonical
    // ff_batch7_app.cpp spelling); declaration only here, no
    // definition (sole definition lives in its owner TU).
    static GuiderStart *instGuiderStart;
    void on_Next_clicked();
    void on_back_clicked();
    void on_drop_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // _ZTV11GuiderStart @0x3e08d8 (264B): slots 0-4 are these
    // overrides (metaObject/qt_metacast/qt_metacall/D1/D0), then
    // QWidget/QDialog slots follow; declaration-only here (bodies
    // in moc_meta_object/moc_metacast/moc_metacall + dtor TU) so
    // virtual offsets match without emitting a second vtable.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~GuiderStart();
    // _ZN11GuiderStart16staticMetaObjectE @0x3e07f0 (16B .rodata:
    // superdata QDialog::staticMetaObject @0x6a14c8, stringdata
    // _ZL30qt_meta_stringdata_GuiderStart @0x3e0800 68B, data
    // _ZL24qt_meta_data_GuiderStart @0x3e0844 120B rev6
    // methodCount=3, extradata
    // _ZN11GuiderStart25staticMetaObjectExtraDataE @0x3e09e0 8B;
    // _ZTI11GuiderStart @0x3e08cc 12B .rodata base
    // _ZTI7QDialog @0x6a17f0 12B .bss copy, name
    // _ZTS11GuiderStart @0x3e08bc 14B); declaration-only,
    // sole definition in moc_meta_object.cpp.
    static const QMetaObject staticMetaObject;
};
// Layout pins: ui must stay at +0x14 and sizeof at 0x18 under both
// stub (sizeof(QDialog)==4) and real-Qt (0x14) arms. ILP32-only:
// LP64 hosts widen the vptr/pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char gs_assert_ui[(offsetof(GuiderStart, ui) == 0x14) ? 1 : -1];
typedef char gs_assert_size[(sizeof(GuiderStart) == 0x18) ? 1 : -1];
// Global-size pins vs .symtab: SMO @0x3e07f0 16B .rodata sec15,
// instGuiderStart @0x6a2214 4B .bss sec26 (_ZN11GuiderStart15instGuiderStartE).
typedef char gs_assert_smo[(sizeof(GuiderStart::staticMetaObject) == 16) ? 1 : -1];
typedef char gs_assert_inst[(sizeof(GuiderStart::instGuiderStart) == 4) ? 1 : -1];
#endif
// ADDRESS: FIRMWAREEXE 0x0026d3bc
// SYMBOL: _ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d3d4
// SYMBOL: _ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderStart::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderStart *_t = static_cast<GuiderStart *>(_o);
        switch (_id) {
        case 0: _t->on_Next_clicked(); break;
        case 1: _t->on_back_clicked(); break;
        case 2: _t->on_drop_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// Unanchored caller (cf. ff_batch9_moc06.cpp DelayDialog): GCC 4.9.4 only
// partial-inlines qt_static_metacall into .part.0 (24B) + 8B wrapper
// when a same-TU qt_metacall calls it; declaration-only left a single
// 26B body (EXTRACT_ERROR/SIZE_MISMATCH). Stock dispatcher anchor
// 0x0026d408 stays in moc_metacall.cpp; no ADDRESS anchor here.
// Consolidation re-verified 2026-12-14: stock moc_guiderStart TU is
// VA-contiguous @0x0026d3a8..0x0026d408+38B (metaObject in
// moc_meta_object.cpp, qt_metacast in moc_metacast.cpp), all plain
// -O2. Folding qt_metacall here via `rebrew source rehome` moves the
// toml binding but the row name `qt_metacall` then extracts as
// `_qt_metacall` (EXTRACT_ERROR) and this plain-call body measures
// NEAR_MATCHING 37/38B vs RELOC in moc_metacall.cpp, whose
// __builtin_expect + qt_static_metacall_part0 shim spelling is
// load-bearing. Keep split until rebrew keys C++ methods by symbol.
int GuiderStart::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
