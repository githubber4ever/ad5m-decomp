// TU layout (consolidated): moc_filament.cpp -O2 generated meta-object
// TU (firmwareExe .symtab STT_FILE moc_filament.cpp): qt_static_metacall
// .part.0 0x00268194 + full symbol 0x002681ac, adjacent pair. The full
// moc unit also emitted metaObject 0x00268180 (moc_meta_object.cpp),
// qt_metacast 0x002681b4 (moc_metacast.cpp) and qt_metacall 0x002681e0
// (moc_metacall.cpp); those canonical homes are outside this TU and must
// not be duplicated here (same boundary as ff_batch9_moc04.cpp). Filament
// dialog slots live in ff_batch7_ui.cpp (on_load/unload/clear_clicked),
// with setOperationFilament in flashforge_ui.cpp.
// Canonical layout: include/classes/Filament.h (QDialog head 0x14,
// Ui::Filament* ui +0x14 alias; stock setupUi is
// ::Ui_Filament::setupUi @0x8c3bc; moc trio slots 0-2 per _ZTV8Filament).
// Flags per toml (default -O2). Bodies unchanged; keep moc separated
// from the dialog TU.
// Consolidation re-probed 2026-12-15 (rebrew 6.154.0, --dry-run):
// identical copy at moc_filament.cpp + `source rehome
// 0x268194/0x2681ac=moc_filament.cpp` refuses "does not define
// Filament::qt_static_metacall"; whole-file `--from
// ff_batch9_moc02.cpp --to moc_filament.cpp` refuses identically;
// :NAME (mangled/demangled) forms split on `::` in PATH:NAME.
// Keep both anchors here exactly once until rehome learns C++
// method definitions (cf. ff_batch9_utils_app.cpp qrc probe).
// LIBRARY re-audit 2026-12-15 (lane 28): libstdc++.a 5/170B and
// libgcc.a 0 --dry-runs touch neither anchored VA; both rows stay
// FUNCTION (moc-generated). Qt 4.8.6 is DT_NEEDED, never LIBRARY here.
// Attribution (2026-12-14, re-verified 2026-12-15): both anchored rows are first-party
// FUNCTION (moc-generated), never LIBRARY. Qt 4.8.6 is DT_NEEDED;
// its weak/template helpers are LIBRARY candidates for match-lib
// only and must not be anchored here.

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp/ff_batch9_free_funcs.cpp);
// stub fallback preserves EXACT/RELOC matches under the default no-Qt
// cflags recorded in rebrew-functions.toml. Real Q_OBJECT declares
// virtual int qt_metacall(QMetaObject::Call, int, void **) on QObject,
// QWidget and QDialog (qobjectdefs.h), so the stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN8Filament16staticMetaObjectE
    // @0x3d6020 OBJECT 16B .rodata = {superdata
    // _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata
    // _ZL27qt_meta_stringdata_Filament @0x3d6030 (68B), data
    // _ZL21qt_meta_data_Filament @0x3d6074 (120B), extraData @0x3d6210}
    // (ff_batch9_moc05.cpp canonical spelling; see Filament note below).
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extraData;          // +0x0c
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order.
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
};

class QObject {
public:
    // d_ptr at +0x04 (QObject 8B on ARM32: vptr + d_ptr, moc05
    // canonical stub): the former vptr-only 4B stub understated
    // sizeof(QObject); bodies here touch no members, so
    // qt_static_metacall/qt_metacall codegen is unchanged.
    void *d_ptr; // +0x04
    // Binary slot order per _ZTV8Filament @0x3d6108 (264B .rodata):
    // metaObject @0x268181, qt_metacast @0x2681b5, qt_metacall
    // @0x2681e1, D1 @0x8b495, D0 @0x8b63d, ... (same first slots as
    // _ZTV10NimManager @0x3e7958 / _ZTV11RTMPControl @0x3e5d28, 56B).
    // Declaring only qt_metacall put it at slot 0 and emitted a 12B
    // _ZTV8Filament (verified in compiled .rodata) vs stock 264B;
    // declaring the moc trio puts qt_metacall at slot 2 (+0x08 from
    // vptr), matching ff_batch9_moc05.cpp/nim_manager.cpp stubs. No
    // virtual ~QObject here (moc05 precedent): declaring it makes
    // GCC emit local Filament D1/D0 thunks in this TU, shifting the
    // qt_static_metacall .part.0 split under test. Remaining
    // QWidget/QDialog slots belong to the key-function TU
    // (metaObject @0x268181, moc_meta_object.cpp), not this TU.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QWidget : public QObject {
public:
    // Canonical head per ff_batch9_moc03.cpp/ff_batch9_moc05.cpp
    // (QPaintDevice secondary base 8B at +0x08 + QWidgetData* data
    // at +0x10 -> QDialog head 0x14, Filament ui +0x14). Spelled as
    // pad+data here (no secondary base/virtuals) so this stub's
    // sizeof matches stock without emitting vtable thunks; bodies
    // in this TU touch no members, so codegen is unchanged. Former
    // empty QWidget put any ui member at +0x08, not stock +0x14.
    unsigned char pad08_[0x10 - 0x08]; // +0x08..0x0f (QPaintDevice blob)
    void *data;                  // +0x10 QWidgetData*
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// Stock: _ZTI8Filament @0x3d60f8 (12B) base _ZTI7QDialog; SMO
// _ZN8Filament16staticMetaObjectE @0x3d6020 (16B .rodata) superdata
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata @0x3d6030 (68B),
// data _ZL21qt_meta_data_Filament @0x3d6074 (120B): 3 private-slot
// methods on_load_clicked/on_unload_clicked/on_clear_clicked, 0 signals
// -- matches switch cases 0..2 and qt_metacall subtract constant 3.
// Offset evidence (asm 0x268195): case0->on_load_clicked 0x8bd8d,
// case1->on_unload_clicked 0x8b9f1, case2->on_clear_clicked 0x8c3b9
// (Thumb LSB set on nm VAs; ADDRESS anchors above use even VAs).
// qt_metacall @0x2681e0's canonical toml body is in moc_metacall.cpp
// (RELOC, calls the .part.0 helper); the definition at the bottom of
// this TU is a duplicate kept only because per-file rebrew test
// derives the .part.0 split from it -- removing it breaks this TU's
// two anchored rows (EXTRACT_ERROR/SIZE_MISMATCH, verified). Do not
// "clean it up" without rebinding the moc_metacall.cpp row here.
// qt_metacast @0x2681b4 is defined in moc_metacast.cpp.
// Stub QObject/QWidget/QDialog add no data members at the offsets used
// here (this-pointer only), so declared bases do not affect codegen.
// Singleton _ZN8Filament12instFilamentE @0x6a1920 OBJECT 4B sec26
// .bss (this TU neither reads nor writes it; owning TU declares it).
// Only evidenced data slot is bool m_operationFilament @+0x18
// (flashforge_ui.cpp Filament::setOperationFilament @0x8b490
// strb [this,#0x18], verified; canonical sibling spelling there).
// Must NOT be declared here: moc TU bodies touch only `this` via
// the dispatch below, and adding a member would shift the key-
// function vtable emission in this TU (verified precedent above).
class Filament : public QDialog {
public:
    void on_load_clicked();
    void on_unload_clicked();
    void on_clear_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // Declared before qt_metacall (moc order, as in
    // moc_meta_object.cpp where metaObject is defined): metaObject
    // is the key function, so this TU emits no _ZTV8Filament.
    // Defining qt_metacall here without it made this TU the
    // key-function TU: GCC emitted a truncated 20B _ZTV8Filament
    // (offset+TI+3 slots, .rodata) here vs stock 264B OBJECT
    // .rodata @0x3d6108 (2 header + 57 primary + 2 header + 5 secondary
    // = 64 slots after the primary header; QWidget/
    // QDialog slots precede D1/D0 @0x8b495/0x8b63d), colliding
    // with the canonical vtable from moc_meta_object.cpp at link.
    // Declared-only here; body stays in moc_meta_object.cpp.
    virtual const QMetaObject *metaObject() const;
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00268194
// SYMBOL: _ZN8Filament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x002681ac
// SYMBOL: _ZN8Filament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Filament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Filament *_t = static_cast<Filament *>(_o);
        switch (_id) {
        case 0: _t->on_load_clicked(); break;
        case 1: _t->on_unload_clicked(); break;
        case 2: _t->on_clear_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int Filament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
