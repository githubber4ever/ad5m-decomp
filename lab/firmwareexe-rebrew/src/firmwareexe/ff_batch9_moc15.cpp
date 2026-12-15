// First-party moc output (not a Qt-template library binding): rows
// bound here are first-party rows in rebrew-functions.toml; the
// Qt 4.8.6 moc generator output for NetworkMode, upstream
// headers staged in build/upstream-libs/qt-4.8.6/include.
// TU layout: moc_NetworkMode qt_static_metacall (+.part.1 IPA split)
// 0x00270304/0x0027031c, -O2 (project-default cflags; no per-row pin
// in rebrew-functions.toml). Single-class moc cluster; qt_metacall
// lives in moc_metacall.cpp - keep moc units separate.
// Original moc_networkMode.cpp TU (.symtab FILE symbol) spans
// 0x2702f0 metaObject .. 0x270350 qt_metacall contiguously, verified
// in firmwareExe .symtab (nm -S): metaObject 0x2702f0 (0x14 B),
// qt_static_metacall.part.1 0x270304 (0x18 B, local t),
// qt_static_metacall 0x27031c (0x08 B), qt_metacast 0x270324
// (0x2c B), qt_metacall 0x270350 (0x26 B). The cross-method moc
// split (moc_meta_object/moc_metacast/moc_metacall) is the verified
// per-symbol layout in rebrew-functions.toml; only the two
// qt_static_metacall VAs anchored below are bound by this TU.
// The unanchored qt_metacall definition at TU bottom is untracked
// here (tracked copy owns 0x00270350 in moc_metacall.cpp); it is
// load-bearing only as the IPA caller that produces the .part.1
// split (see its own comment) -- removing it loses .part.1.
// Consolidation blocked by file scope: merging this moc fragment into
// moc_metacall.cpp (qt_metacall 0x00270350 owner), or into the
// metaObject owner moc_meta_object.cpp (0x002702f0) / qt_metacast owner
// moc_metacast.cpp (0x00270324), requires editing those out-of-scope
// files, so the split is kept. The dialog slots bind elsewhere:
// enableSwitch 0x001e68a0 and on_reflash_clicked 0x001e68ac in
// ff_batch7_ui.cpp (-O2 project-default; its NetworkMode view there
// declares createPrintId() but defines it nowhere -- createPrintId
// @0x001e63a0 has no toml row or body), while slot 0
// on_switchMode_clicked @0x001e6540 (862B; .part.1 case 0 branches
// there @0x270310) has no binding or definition in any TU yet --
// decompiling it is first-party-matching work, not a TU move, so it
// cannot be folded in here. Declaration-only NetworkMode views also
// exist in settings_ui.cpp (pad + instNetworkMode, ctor declared) and,
// header-comment only, ff_batch8_settings_ui.cpp (no NetworkMode
// declaration or body there). Consolidation re-verified 2026-12-15
// (lane 15, re-probed, rebrew 6.154.0): no function can move between
// these files without editing the out-of-scope owners and rebinding
// in rebrew-functions.toml. Probe: same-file `rebrew source rehome
// 0x00270304=src/firmwareexe/ff_batch9_moc15.cpp --dry-run` is
// refused (`does not define NetworkMode::qt_static_metacall`);
// explicit-name form for 0x0027031c
// (...:_ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv)
// is refused identically (the .part.1 VA's name form parses as a
// path), confirming rehome cannot resolve the C++ qualified
// definition even to its current file; `rebrew source binding
// rebind 0x0027031c src/firmwareexe/ff_batch9_moc15.cpp --dry-run`
// refuses .cpp replacements (`outside the target/shared source
// discovery roots`; C control in lib_batch7_paho_mqtt.c binds),
// so the split is retained.
// STT_FILE audit 2026-12-15: tu-coverage.txt moc_networkMode.cpp
// (5/6, 282B) is the sole stock TU for both anchored VAs
// (0x270304/0x27031c, -O2 project-default, no per-row pin) --
// already the class-owned moc fragment; the remaining moc trio
// VAs live in out-of-scope moc_meta_object/moc_metacast/
// moc_metacall.cpp owners (see above), so no further in-scope
// consolidation exists for this TU.
//
// Qt meta-object evidence (.symtab): _ZTI11NetworkMode @0x3e52f4
// (12B, .rodata) base pointer == _ZTI7QDialog @0x6a17f0, and
// _ZN11NetworkMode16staticMetaObjectE @0x3e5210 superdata ==
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, so NetworkMode's
// immediate base is QDialog (not QWidget/QObject as the moc_*.cpp
// stubs declare). Stock qt_metacall (0x270350, in moc_metacall.cpp)
// calls QDialog::qt_metacall via PLT GOT 0x69edec
// (_ZN7QDialog11qt_metacall... UND), creates the extra _ZThn8_
// secondary vtable header at _ZTV11NetworkMode+0xec (offset-to-top
// -8 @+0xec, _ZTI @+0xf0, _ZThn8_N11NetworkModeD1/D0 @+0xf4/+0xf8)
// proving QDialog:QWidget at +8.
// qt_meta_data_NetworkMode @0x3e526c (120B): methods=3 @off14,
// all flags 0x08 (private slot), stringdata @0x3e5220 (74B) ids
// 0=on_switchMode_clicked(), 1=on_reflash_clicked(), 2=enableSwitch()
// -- matching qt_static_metacall switch below. Using QWidget as
// direct base (previous) made _ZTI base and staticMetaObject super
// wrong and dropped the QDialog layer from the dispatch chain.
// _ZTV11NetworkMode @0x3e5300 (264B, .rodata): header words
// [0, _ZTI11NetworkMode], primary AP slots 0..2 =
// metaObject/qt_metacast/qt_metacall @0x2702f0/0x270324/0x270350,
// D2/D0 @0x1e68b0/0x1e6a58 at AP slots 3/4, QWidget/QDialog slots
// from slot 5; secondary QPaintDevice AP at +0xec (above):
// offset-to-top -8, _ZTI, _ZThn8_D1 @0x1e6a50, _ZThn8_D0 @0x1e6a6c.
// _ZTS11NetworkMode @0x3e52e4 (14B, .rodata) = "11NetworkMode".
// staticMetaObjectExtraData @0x3e5408 (8B, GLOBAL HIDDEN) =
// {0, qt_static_metacall@0x27031c} (word1 == 0x27031d Thumb).

#include <stdint.h>
#include <stddef.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc02/moc10 in this batch); stub fallback
// preserves EXACT/RELOC matches under the default no-Qt cflags in
// rebrew-functions.toml. Stub QMetaObject::Call enumerators are
// qobjectdefs.h:448-459 in order (moc02 spelling); the 16B
// superdata/stringdata/data/extradata layout is qobjectdefs.h:468-473
// (binary _ZN11NetworkMode16staticMetaObjectE @0x3e5210, 16B).
// Stubs mirror sibling moc TUs' QObject (metaObject, qt_metacast,
// qt_metacall; no ~QObject -- declaring ~QObject here, inline or
// declared-only, made GCC 4.9 IPA emit qt_metacall between .part.1
// and the wrapper: wrapper->.part.1 distance 0x40 vs stock 0x18,
// wrapper byte 4 f0->dc, EXACT->NEAR_MATCHING; re-verified
// 2026-12-14) plus the QWidget/QDialog qt_metacall overrides the
// stock qt_metacall dispatches to. This TU defines only
// qt_static_metacall (+ untracked qt_metacall below); key
// function qt_metacall is defined in moc_metacall.cpp, but GCC
// still emits a truncated 20B stub _ZTV11NetworkMode here
// (slots metaObject/qt_metacast/qt_metacall only, vs stock
// 264B @0x3e5300 with D1/D0 at +0x14/+0x18) -- load-bearing
// tradeoff: adding the D1/D0 slots breaks the 8B wrapper.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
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
    const uint32_t *data;
    const void *extradata;
};

struct QObjectData; // Qt 4.8.6 qobject.h: global ::QObjectData (moc16 spelling)

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    QObjectData *d_ptr;
};

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// _b9_seed: load-bearing IPA seed, pins the .part.1 clone numbering.
// _b9_dummy0/1 externs removed: no such symbols in firmwareExe
// .symtab (grep count 0); they emitted undefined _Z10_b9_dummy0v/1v
// with no binary counterpart (cf. ff_batch9_moc13.cpp/moc14.cpp).
// _b9_seed/_b9_seed_caller retained: removing them renumbers the
// qt_static_metacall IPA clone (.part.1 -> .part.0 in Linaro GCC
// 4.9.4) and drops the wrapper's symbol name.
static void _b9_seed(int c, int id) { (void)c; (void)id; }
namespace Ui {
// Ui_NetworkMode::setupUi @0x1e6f34 stores in order (canonical
// ff_batch7_ui.cpp UiNetworkMode + include/classes/NetworkMode.h:
// 8 pointer slots, 32B alloc in ctor @0x1e6a9a, sizeof 0x20).
// switchMode is QToolButton* (ctor PLT 0x2efc8; enableSwitch
// @0x1e68a0 loads [ui,#0x10] setEnabled). Slots after switchMode
// (title_2/code/reflash, all QPushButton per setupUi) complete
// the Ui; this TU only names the ui pointer, so spelling them
// (pointer-only, never dereferenced here) cannot change codegen.
// Widget classes are pointer-only here.
class QWidget;
class QLabel;
class QPushButton;
class QToolButton;
struct NetworkMode {
    QWidget *heatWidget;     // +0x00 "heatWidget"
    QLabel *description;     // +0x04 "description"
    QPushButton *title;      // +0x08 "title"
    QLabel *label;           // +0x0c "label"
    QToolButton *switchMode; // +0x10 "switchMode"
    QPushButton *title_2;    // +0x14 "title_2" (setupUi @0x1e6f34)
    QPushButton *code;       // +0x18 "code"
    QPushButton *reflash;    // +0x1c "reflash" (sizeof Ui == 0x20)
};
}

// Base is QDialog: _ZTI11NetworkMode base == _ZTI7QDialog and
// staticMetaObject superdata == QDialog::staticMetaObject (see
// header); stub QDialog above mirrors ff_batch8_settings_ui.cpp.
// ui at +0x14: ctor 0x1e6a74 stores Ui_NetworkMode allocation at
// [this,#20] (0x1e6a9a) and passes it to Ui_NetworkMode::setupUi
// (call site 0x1e6b94; Ui_NetworkMode::setupUi @0x001e6f34, which
// stores the switchMode widget at [ui,#16], 0x1e73cc); enableSwitch
// 0x1e68a0 loads [this,#20] then [ui,#16] (switchMode setEnabled).
// Same +0x14 as ff_batch7_ui.cpp
// NetworkMode (`UiNetworkMode *ui; // +0x14`, sizeof 0x18 per
// settings_ui.cpp NetworkMode pad note). Pad sized from
// sizeof(QDialog) (moc_guider_print_state.cpp /
// language_filament_ui.cpp canonical pattern) so ui stays at
// +0x14 and sizeof(NetworkMode)==0x18 under both views: stub
// QDialog 8B (vptr+d_ptr via QObject) -> pad 0x0c, real Qt
// QDialog 0x14 -> pad 0 (zero-size array, GNU extension in
// C++11); fixed-shape pad[0x0c] put ui at +0x20/sizeof 0x24 under
// real Qt, breaking the static_assert below. The 0x0c stub bytes
// are real QWidget storage absent from the stub chain (canonical
// machine_info.cpp chain, same offsets there): +0x08 QPaintDevice
// vptr (secondary vtable at _ZTV11NetworkMode+0xec, ctor stores it
// at [this,#8] 0x1e6a94), +0x0c QPaintDevice painters ushort +
// 2B tail pad, +0x10 QWidgetData *data (qwidget.h). QDialog adds
// no data members, so ui is the first derived member at +0x14
// under both views. Declaration-only in this TU (no use), so
// anchored qt_static_metacall bytes are unaffected (stub pad
// size unchanged at 0x0c).
class NetworkMode : public QDialog {
public:
    // _ZN11NetworkMode16staticMetaObjectE @0x3e5210 (16B .rodata
    // sec15): {super _ZN7QDialog16staticMetaObjectE @0x6a14c8 (.bss),
    // qt_meta_stringdata_NetworkMode @0x3e5220 (74B),
    // qt_meta_data_NetworkMode @0x3e526c (120B),
    // _ZN11NetworkMode25staticMetaObjectExtraDataE @0x3e5408 (8B)}.
    // Declared-only here (qt_metacall below dispatches via
    // qt_static_metacall; no odr-use of the SMO in this TU).
    static const QMetaObject staticMetaObject;
    // _ZN11NetworkMode25staticMetaObjectExtraDataE @0x3e5408 (8B
    // OBJECT GLOBAL HIDDEN .rodata): {0, qt_static_metacall
    // @0x27031c}. Declared-only here, same as SMO above.
    static const void *const staticMetaObjectExtraData[2];
    uint8_t pad0[0x14 - sizeof(QDialog)]; // +0x08..+0x13 QWidget/QPaintDevice storage (see above); 0x0c stub / 0 real Qt
    // Stock singleton: _ZN11NetworkMode15instNetworkModeE @0x6a239c
    // (4B OBJECT GLOBAL sec26, .bss; settings_ui.cpp/ff_batch11_mainwindow.cpp
    // spelling). Declared-only here (no odr-use in this TU, so no
    // symbol emitted; static, no layout effect).
    static NetworkMode *instNetworkMode;
    Ui::NetworkMode *ui;  // +0x14 (ctor 0x1e6a9a store, enableSwitch 0x1e68a0 load)
    // .symtab: C1/C2 @0x1e6a74 (0x4c0 B, `str r0,[r5,#0x14]` ui store
    // above; settings_ui.cpp `NetworkMode(QWidget *parent = 0)`).
    // Declared-only here: ctor body belongs to no moc TU row.
    NetworkMode(QWidget *parent = 0);
    // .symtab: _ZN11NetworkMode13createPrintIdEv @0x1e63a0 (0x19e B);
    // on_reflash_clicked @0x1e68ac (4B) is a tail branch to it
    // (`b.w #0x1e63a0`), ff_batch7_ui.cpp declares it the same way.
    // Declared-only here (no call in this TU).
    void createPrintId();
    void on_switchMode_clicked();
    void on_reflash_clicked();
    void enableSwitch();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Offset pin outside the class (in-class offsetof on incomplete
// type is ill-formed; cf. language_filament_ui.cpp /
// ff_batch9_moc16.cpp sibling guards). 32-bit only: on 64-bit
// hosts pointer alignment shifts ui; stock target is ARM32.
#if __cplusplus >= 201103L && __SIZEOF_POINTER__ == 4
static_assert(offsetof(NetworkMode, ui) == 0x14, "NetworkMode ui +0x14");
static_assert(sizeof(NetworkMode) == 0x18, "NetworkMode sizeof 0x18");
static_assert(offsetof(Ui::NetworkMode, switchMode) == 0x10, "Ui_NetworkMode switchMode +0x10");
static_assert(offsetof(Ui::NetworkMode, heatWidget) == 0x00, "Ui_NetworkMode heatWidget +0x00");
static_assert(offsetof(Ui::NetworkMode, reflash) == 0x1c, "Ui_NetworkMode reflash +0x1c");
static_assert(sizeof(Ui::NetworkMode) == 0x20, "Ui_NetworkMode sizeof 0x20");
#endif
// ADDRESS: FIRMWAREEXE 0x00270304
// SYMBOL: _ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0027031c
// SYMBOL: _ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkMode::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkMode *_t = static_cast<NetworkMode *>(_o);
        switch (_id) {
        case 0: _t->on_switchMode_clicked(); break;
        case 1: _t->on_reflash_clicked(); break;
        case 2: _t->enableSwitch(); break;
        default: ;
        }
    }
    (void)_a;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
// Stock split (moc_networkMode.cpp, .symtab): .part.1 @0x270304 (24B,
// LOCAL) takes (_c in r1, _id in r2) and tails to the three slots; the
// GLOBAL wrapper @0x27031c (8B, HIDDEN) forwards r2->r1 and branches to
// .part.1. qt_metacall @0x270350 calls .part.1 directly. Without an
// in-TU caller of qt_static_metacall, GCC 4.9 -O2 emits no .part.1 clone
// (EXTRACT_ERROR) and the wrapper alone is 26B vs 8B. The in-TU
// qt_metacall below (untracked here; tracked copy lives in
// moc_metacall.cpp @0x270350) gives IPA the call edge that produces the
// split, as in sibling moc13/moc14 TUs (the tracked moc_metacall.cpp
// copy instead dispatches via qt_static_metacall_part0(this, _id)
// under __builtin_expect; the plain call here is the IPA edge this
// TU needs, not a copy of that body).
int NetworkMode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
