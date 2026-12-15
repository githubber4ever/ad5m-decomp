// TU boundary (consolidation review): generated moc_home.cpp unit
// (-O2 Qt moc TU for class Home only), VA-contiguous
// 0x00267974..0x00267a42 -- verified in firmwareExe .symtab
// (nm -S): metaObject 0x267974 (0x14 B),
// qt_static_metacall.part.0 0x267988 (0x54 B, local t),
// qt_static_metacall 0x2679dc (0x10 B), qt_metacast 0x2679ec
// (0x2c B), qt_metacall 0x267a18 (0x2a B).
// Currently split: metaObject @0x267974 file= in
// moc_meta_object.cpp, qt_metacast @0x2679ec in moc_metacast.cpp,
// qt_metacall @0x267a18 in moc_metacall.cpp, qt_static_metacall
// (.part.0 @0x267988 + wrapper @0x2679dc) in this file. Rejoining
// needs rebinding those file= entries in rebrew-functions.toml
// (outside this lane's writable scope, never hand-edited here).
// A 2026-12-14 trial showed rebinding alone errors both donor
// TUs on their stale anchors (donor cleanup is their lane), so
// no bind was kept, see header HAND OFF. Corrected 2026-12-14:
// qt_metacast no longer waits on pool codegen -- the unanchored
// Home::qt_metacast body below reloc-matches stock @0x2679ec
// (44B, 3 relocs) via the Padding anchor; only the toml rebind
// (moc_metacast.cpp donor cleanup) remains.
// Keep separated from Home app bodies (moc/app stub vtables differ).
// Layout fidelity (this lane): Home carries Ui_Home *ui @+0x14
// (Home ctor @0x646f0 allocs 184B Ui_Home; ff_batch7_ui2.cpp
// canonical Ui_Home *ui) and owns staticMetaObject below. Real
// Qt 4.8.6 QWidget is 0x14 (QObject d_ptr @+0x04 + QWidgetData*
// data @+0x10, qobject.h:320 / qwidget.h private data), so the
// vptr-only stub chain here is padded with the evidenced
// d_ptr/data/UI members to keep ui at stock +0x14.
// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/ff_batch9_moc10.cpp/
// moc_serial_object.cpp); stub fallback preserves EXACT/RELOC
// matches under the default no-Qt cflags recorded in
// rebrew-functions.toml. Real Q_OBJECT declares virtual
// metaObject/qt_metacast/qt_metacall on QObject, QWidget and
// QDialog (qobjectdefs.h), so the stub signatures match.
// NOTE (corrected 2026-12-14): a staged Qt tree DOES exist in
// this worktree (build/upstream-libs/qt-4.8.6/include); the stub
// arm is selected at verify time because the recorded cflags for
// 0x267988/0x2679dc (-O2, no Qt -I) do not resolve <QtCore/...>,
// so __has_include falls through to the stub. Do not add a Qt -I
// to the recorded cflags without re-verifying both anchors.
// Renaming this file to moc_home.cpp needs file= rebinding
// (outside writable scope); keep the ff_batch9_moc17.cpp name.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0, dry-run):
// same-file rehome of either anchored row still refuses
// "does not define Home::qt_static_metacall" (qualified stored
// name), so the anchored pair stays here by il binding only.
// Cluster mates have bodies below and their dry-runs pass here:
// metaObject 0x00267974 (bound in moc_meta_object.cpp, bare
// name), qt_metacall 0x00267a18 (bound in moc_metacall.cpp,
// bare stored name "qt_metacall"), and qt_metacast 0x002679ec
// via `:qt_metacast` (bound in moc_metacast.cpp; plain
// qualified rehome refuses "does not define Home::qt_metacast").
// Executing any rehome writes rebrew-functions.toml (outside
// this lane's writable scope), so no bind was executed here,
// in one bind with metaObject, or the cluster stays split.
// LIBRARY audit 2026-12-14 (rebrew 6.154.0, --dry-run only): self
// match-lib 5 (1 EXACT / 4 RELOC, 206B) -- metaObject, qt_metacast,
// qt_metacall and the static_metacall pair, all already FUNCTION
// rows (moc-generated first-party, never LIBRARY); bare-VA rehome
// of 0x002679dc refuses ("does not define
// Home::qt_static_metacall" -- no anchor names it). Unanchored
// bodies verify only with explicit --va/--size/--symbol test
// (metaObject 20B, qt_metacast 44B, qt_metacall 42B, all
// RELOC-NORMALIZED MATCH) -- never as LIBRARY anchors here.
// Groundwork added: metaObject body below (stub-arm typed
// QObjectData) reloc-matches stock @0x267974 (20B) via
// `--va 0x267974 --symbol _ZNK4Home10metaObjectEv`.
// qt_metacast body below now also reloc-matches stock
// @0x2679ec (44B ldr-pool) via the Padding anchor before it
// (first string-referencing body gets movw; see Padding note
// below). It stays unanchored here (bound in moc_metacast.cpp,
// outside scope; load-bearing for the rehome scan).
// HAND OFF after rehome of 0x267974 + 0x267a18 here: delete
// duplicate Home metaObject in moc_meta_object.cpp and
// qt_metacall in moc_metacall.cpp; qt_metacast @0x2679ec may
// rehome here with metaObject once the bind is in scope.
// TRIAL 2026-12-14: executing the two rehomes above (bodies
// temporarily anchored here) made `rebrew test
// moc_meta_object.cpp`/`moc_metacall.cpp` error on their stale
// anchors and left the rebound records skipped in this TU
// ("anchor names another function"); toml was restored. Bind
// both only together with deleting those donor bodies/anchors
// in their own files -- do not rebind alone.
// AUTO_FIX consolidation (this lane, in-file only): all five
// moc_home cluster bodies now live here in stock VA order
// (metaObject @0x267974, qt_static_metacall.part.0 @0x267988,
// qt_static_metacall @0x2679dc, qt_metacast @0x2679ec,
// qt_metacall @0x267a18); only the .part.0/wrapper pair is
// anchored (file=-bound here), the other three stay unanchored
// load-bearing copies (bound in moc_meta_object/moc_metacast/
// moc_metacall.cpp) until a toml-writing lane rehomes+deletes
// donors together. Re-verified this lane: anchored pair
// RELOC 84B + EXACT 16B; unanchored trio RELOC-NORMALIZED MATCH
// 20B/44B/42B via explicit --va/--size/--symbol tests.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, this lane,
// --dry-run only): self match-lib 5 (1 EXACT / 4 RELOC, 206B)
// unchanged -- all 5 already FUNCTION (moc-generated first-party,
// never LIBRARY); bare-VA rehome of 0x002679dc still refuses.
// Attribution unchanged: anchored pair FUNCTION, 0 LIBRARY here.
#include <stdint.h>
#include <string.h>
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Binary staticMetaObject objects are 16B .rodata
    // (_ZN4Home16staticMetaObjectE @0x3d4910 sz16 = {superdata,
    // stringdata, data, extradata}); empty stub was 1B. Same 4-word
    // shape as moc_app_client.cpp/moc_metacall.cpp stubs; codegen-
    // neutral here (only QMetaObject::Call + pointers are used).
    // Real Qt 4.8.6 QMetaObject (qobjectdefs.h:463-473) nests the
    // four words in an anonymous struct d {superdata,stringdata,
    // data,extradata}; the stub spells those words d_superdata and
    // siblings here (moc_meta_object.cpp/moc_guider_print_state.cpp
    // spell the same words d_superdata/d_stringdata/d_data/
    // d_extradata; ff_batch9_moc02.cpp's "extraData" is the same
    // +0x0c slot, codegen-neutral).
    const QMetaObject *d_superdata;   // +0x00 QMetaObject::d.superdata
    const char *d_stringdata;         // +0x04 QMetaObject::d.stringdata
    const unsigned int *d_data;       // +0x08 QMetaObject::d.data
    const void *d_extradata;          // +0x0c QMetaObject::d.extradata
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
// Typed QObjectData (moc_meta_object.cpp canonical layout, +0x18
// metaObject) so Home::metaObject below dereferences d_ptr+0x18
// exactly as stock @0x267974 (ldr r2,[r0,#4]; ldr r0,[r2,#24]).
// Stub-arm only; real-Qt arm uses qobject.h's QObjectData.
class QObject;
struct QObjectData {
    void *vptr;              // +0x00
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c
    unsigned int flags;      // +0x10
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};
// Real chain (Qt 4.8.6): _ZTI4Home base == _ZTI7QDialog (0x006a17f0, COPY);
// _ZTV4Home (264B) slots after header: metaObject, qt_metacast,
// qt_metacall, D1, D0, ... Stub previously skipped QWidget, putting
// Home::qt_metacall in slot 0 instead of slot 2 (from vptr).
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    // Real Qt 4.8.6 QObject (qobject.h:320): QScopedPointer<
    // QObjectData> d_ptr @+0x04, typed per moc_meta_object.cpp
    // (was void* while this TU accessed no member; metaObject
    // body below now dereferences it -- same 4B slot, codegen
    // for anchored rows unchanged, verified by rebrew test).
    QObjectData *d_ptr; // +0x04
};
class QWidgetData;
class QWidget : public QObject {
public:
    // Real Qt 4.8.6 QWidget (qwidget.h:150 `: public QObject,
    // public QPaintDevice`, private data @qwidget.h:815): layout
    // vptr0 @+0x00, d_ptr @+0x04, QPaintDevice subobject @+0x08
    // (vptr2 @+0x08, sizeof(QPaintDevice)==8), QWidgetData* data
    // @+0x10; sizeof(QWidget)==sizeof(QDialog)==0x14 (verified
    // against the real Qt headers). Stub chain here is
    // single-inheritance (no QPaintDevice base), so the +0x08
    // QPaintDevice word is spelled explicitly before data --
    // previously data sat at +0x08 overlapping the evidenced
    // secondary-vptr slot and the derived-class pad covered +0x0c
    // instead; either arm now keeps ui at +0x14 with sizeof
    // (QDialog)==0x14. Codegen-neutral in this TU (no member
    // accessed).
    void *qpaintdevice_vptr2; // +0x08 QPaintDevice vptr (stub spelling)
    QWidgetData *data; // +0x10 (completes real QWidget @0x14)
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// Canonical Home::ui type per ff_batch7_ui2.cpp (Ui_Home *
// widgetOne @+0x00, widgetTwo @+0x54; Home ctor @0x646f0 allocs
// 184B Ui_Home, stores [r4,#20] @0x64716). Forward-declared only:
// no member is accessed in this moc TU.
// Tail types per ctor @0x646f0 / getTempValue @0x6275c (sibling
// ff_batch10_ui_core.cpp Home spells the same 0x28 size with
// pad_18/pad_20 left unnamed; the names below are the evidenced
// ones): +0x18 SerialObject* (getInstance store [r4,#24]
// @0x648a4, getTempValue loads [this,#24] for
// setLeftNozzleTemp/setPlatformHeat/setRightNozzleTemp
// @0x628d6/0x6290e/0x62918), +0x1c SetTempType (ctor str 0
// [r4,#28] @0x64884; getTempValue cmp #2/#3/#1 [this,#28]
// @0x628a2-0x628ac = TEMP_EXTRUDER_L/TEMP_PLATFORM per
// ff_batch8_settings_ui.cpp), +0x20 QMovie* (new 8B + QMovie
// ctor store [r4,#32] @0x648e6, start @0x648ea; D1 QMovie::stop
// + vcall slot4 delete @0x623d8-0x623e8), +0x24/+0x25 TVOC
// shown flags per Home.h canonical (m_tvocOrangeShown/
// m_tvocGreenShown; getTemperature entry ldrb +0x24 @0x6171e
// gates green branch, orange pair @0x61ade/@0x61ae6, green
// pair @0x61cfc/@0x61d04 -- same gif pair as Print). Object alloc is 40B
// (0x28, MainWindow sites @0x5895e/0x5897e/0x59904 movs #40);
// no member is accessed in this moc TU, so this is codegen-neutral
// here (only the 0x28 size pin below changes).
class SerialObject;
class QMovie;
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};
struct Ui_Home;

class Home : public QDialog {
public:
    // Stock _ZN4Home8instHomeE @0x6a18e4 (4B .bss sec26, GLOBAL
    // OBJECT; home.cpp _GLOBAL__sub_I__ZN4Home8instHomeE).
    // Defined below (sole definition; declared-only in
    // ff_batch10_ui_core/ff_batch11_mainwindow etc.).
    static Home *instHome;
    static const QMetaObject staticMetaObject;
    // _ZN4Home25staticMetaObjectExtraDataE @0x3d4cc0, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x2679dd} (SMO word3; real Qt 4.8.6 QMetaObjectExtraData
    // type as in MoreInfo.h/ff_batch9_moc03.cpp canonical -- lone
    // void* would type it 4B). Decl-only here (moc TU).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // No member is accessed in this TU. Real Qt QWidget ends
    // @+0x14 (d_ptr @+0x04, QPaintDevice vptr2 @+0x08, data
    // @+0x10); both arms now spell that word (real QPaintDevice
    // base / stub qpaintdevice_vptr2 above), so sizeof(QDialog)
    // ==0x14 and the pad below is 0B in either arm. Kept as the
    // evidenced +0x14 anchor if the stub chain changes.
    uint8_t qpaintdevice_vptr2[0x14 - sizeof(QDialog)];
    Ui_Home *ui; // +0x14 (complete type in ff_batch7_ui2.cpp)
    SerialObject *m_serial;  // +0x18 (ctor getInstance store; see block above)
    SetTempType m_tempType;  // +0x1c (ctor str 0; TEMP_EXTRUDER_L=2/TEMP_PLATFORM=3)
    QMovie *m_movie;         // +0x20 (ctor new+QMovie store; D1 stop/delete)
    bool m_tvocOrangeShown;  // +0x24 (Home.h canonical)
    bool m_tvocGreenShown;   // +0x25 (Home.h canonical)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28 alloc)
    void getTemperature();
    void doTranslationLabel();
    void on_info_clicked();
    void on_back_clicked();
    void on_led_clicked();
    void on_infoAdm_clicked();
    void on_platform_clicked();
    void on_extruderL_clicked();
    void getTempValue(int value); // param name "value" @stringdata+163
    void on_platformAdm_clicked();
    void on_extruderAdm_clicked();
    void on_fileList_clicked();
    void on_remove_clicked();
    void on_ossInfo_clicked();
    // Non-slot home.cpp helpers (stock .symtab, Home.h canonical;
    // declared-only here for decl parity with the slot list above --
    // moc TU defines only the qt_static_metacall pair below; bodies
    // live in the home.cpp lane, never anchored in this moc TU):
    // checkNozzleTemperature @0x00061e40, checkBedTemperature
    // @0x00061fe0, updateLedStatus @0x000624a8, mcuVersion
    // @0x000629a8, initWidget @0x000638e0.
    void checkNozzleTemperature();
    void checkBedTemperature();
    void updateLedStatus();
    void mcuVersion();
    void initWidget();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // D1/D0 at slots 3/4 per _ZTV4Home @0x3d4bb8 (D1 0x622cc, D0
    // 0x6248c; see evidence block below): virtual ~Home() required
    // for that order, matching moc_metacall.cpp's Home decl. Was
    // omitted here, placing this TU's qt_metacall slot after a
    // missing dtor pair (inconsistent with the documented vtable).
    virtual ~Home();
    virtual const QMetaObject *metaObject() const;
    // Q_OBJECT redeclaration (Qt 4.8.6 qobjectdefs.h:157-168):
    // Home::qt_metacast @0x2679ec is _ZTV4Home slot1; declaring it
    // here (as moc_guider_print_state.cpp does for GuiderPrintState)
    // keeps slot1 explicit instead of inherited-only. Slot order is
    // fixed by QObject's first declarations (metaObject 0,
    // qt_metacast 1, qt_metacall 2, D1/D0 3/4), so codegen-identical.
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Size pin: stock alloc 40B (0x28, sites in comment above); emits no code.
// ILP32-only (LP64 hosts differ; cf. ff_batch10_ui_core.cpp guards).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char Home_size_must_be_0x28[sizeof(Home) == 0x28 ? 1 : -1];
#endif
// Stock _ZN4Home8instHomeE @0x6a18e4, 4B OBJECT GLOBAL sec26 (.bss):
// zero-init singleton pointer. Sole definition (declared-only in
// ff_batch10_ui_core/ff_batch11_mainwindow/main_window/
// flashforge_app_extra; cf. GuiderPrintState::instGuiderPrintState
// in moc_guider_print_state.cpp).
Home *Home::instHome;
// Unanchored consolidation bodies (unconditional so rebrew's
// textual definition scan sees them; harmless in real-Qt arm):
// moc_home.cpp cluster mates of the anchored qt_static_metacall
// below (@0x267974 metaObject precedes it, @0x2679ec qt_metacast
// follows it, qt_metacall @0x267a18 follows qt_metacast in this
// file). Shapes copied verbatim from moc_meta_object.cpp /
// moc_metacast.cpp / moc_metacall.cpp (their bound homes);
// metaObject matches stock @0x267974 (20B), qt_metacast matches
// @0x2679ec (44B ldr-pool via Padding below), qt_metacall
// 42/42B RELOC -- all verified 2026-12-14; `source rehome`
// dry-runs pass for metaObject/qt_metacall. NOT bound here:
// rebinding strands the donor TUs' anchors (rebrew errors on
// their stale ADDRESS rows); donor cleanup needs a lane owning
// moc_meta_object.cpp/moc_metacast.cpp/moc_metacall.cpp plus
// rebrew-functions.toml (via `rebrew source rehome`, never by
// hand) -- see HAND OFF in header. qt_metacast stays
// unanchored here for the same reason (bound in
// moc_metacast.cpp).
// Verify with `rebrew test --va 0x267974 --size 20 --symbol
// _ZNK4Home10metaObjectEv` (and
// 0x2679ec/_ZN4Home11qt_metacastEPKc) after adding.
// qt_meta_stringdata_Home here is the moc_metacast.cpp spelling
// ("Home" only; stock 301B stringdata @0x3d4920, same first word).
// Home::qt_metacast below reloc-matches stock @0x2679ec
// (44B ldr-pool) via the Padding anchor before it; it stays
// unanchored here (bound in moc_metacast.cpp; see above).
static const char qt_meta_stringdata_Home[] = "Home";
template <typename T>
struct ForceMetaObject {
    static const QMetaObject *emit(const T *self) { return self->metaObject(); }
};
template struct ForceMetaObject<Home>;
const QMetaObject *Home::metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
// ADDRESS: FIRMWAREEXE 0x00267988
// SYMBOL: _ZN4Home18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x002679dc
// SYMBOL: _ZN4Home18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Home::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Home *_t = static_cast<Home *>(_o);
        switch (_id) {
        case 0: _t->getTemperature(); break;
        case 1: _t->doTranslationLabel(); break;
        case 2: _t->on_info_clicked(); break;
        case 3: _t->on_back_clicked(); break;
        case 4: _t->on_led_clicked(); break;
        case 5: _t->on_infoAdm_clicked(); break;
        case 6: _t->on_platform_clicked(); break;
        case 7: _t->on_extruderL_clicked(); break;
        case 8: _t->getTempValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->on_platformAdm_clicked(); break;
        case 10: _t->on_extruderAdm_clicked(); break;
        case 11: _t->on_fileList_clicked(); break;
        case 12: _t->on_remove_clicked(); break;
        case 13: _t->on_ossInfo_clicked(); break;
        default: ;
        }
    }
}
// Home::qt_metacall VA 0x00267a18: candidate rehome from
// moc_metacall.cpp (all-classes qt_metacall TU), dry-run clean,
// RELOC 42/42B here (2026-12-14); not bound yet -- donor anchor
// cleanup is outside this lane (see HAND OFF in header).
// Caller in its own section: keeps .part.0/wrapper clones adjacent in
// .text (stock distance), so the wrapper branch offset stays EXACT (verified).
// Meta-object evidence (firmwareExe .symtab/.rodata sec15):
// qt_meta_stringdata_Home @0x3d4920 301B, qt_meta_data_Home @0x3d4a50 340B
// (rev6, 14 methods at word14): string order Home,getTemperature,
// doTranslationLabel,on_info_clicked,on_back_clicked,on_led_clicked,
// on_infoAdm_clicked,on_platform_clicked,on_extruderL_clicked,
// value/getTempValue(int),on_platformAdm_clicked,on_extruderAdm_clicked,
// on_fileList_clicked,on_remove_clicked,on_ossInfo_clicked -- matches
// cases 0..13 above (getTempValue case 8, param "value" offset 163).
// staticMetaObject @0x3d4910 16B = {QDialog::staticMetaObject 0x6a14c8,
// stringdata, meta_data, &staticMetaObjectExtraData 0x3d4cc0={0,wrapper}}.
// _ZTV4Home @0x3d4bb8 264B: slot0 metaObject 0x267974, slot1 qt_metacast
// 0x2679ec, slot2 qt_metacall 0x267a18, slot3 D1 0x622cc, slot4 D0 0x6248c.
// _ZTI4Home @0x3d4bac 12B = {vtable-for-__si_class_type_info
// (_ZTVN10__cxxabiv120__si_class_type_infoE @0x6a1500 .bss COPY 44B)
// address-point @0x6a1508,
// _ZTS4Home @0x3d4ba4 "4Home", base _ZTI7QDialog @0x6a17f0}: chain below
// correct. _ZTV4Home 264B words[59..65] secondary vptr group:
// offset -8, _ZTI4Home, _ZThn8_N4HomeD1Ev, _ZThn8_N4HomeD0Ev,
// _ZThn8_NK7QWidget7devTypeEv, _ZThn8_NK7QWidget11paintEngineEv,
// _ZThn8_NK7QWidget6metricE... (QWidget secondary vtable).
// Unanchored padding function: absorbs the literal-pool/movw flip
// that Home::qt_metacast below would otherwise trigger as the
// first string-referencing body in this TU (40B movw/movt vs
// stock 44B ldr-pool; same pattern as moc_metacast.cpp Padding).
// Do not remove.
static const char qt_meta_stringdata_Padding[] = "Padding";
class Padding : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};
void *Padding::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Padding))
        return static_cast<void*>(const_cast<Padding*>(this));
    return QObject::qt_metacast(_clname);
}
void *Home::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Home))
        return static_cast<void*>(const_cast<Home*>(this));
    return QObject::qt_metacast(_clname);
}
__attribute__((section(".text.caller"))) int Home::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14) qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}
