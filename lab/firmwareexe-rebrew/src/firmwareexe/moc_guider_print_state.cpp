// moc_guider_print_state.cpp: GuiderPrintState meta-object TU
// (qt_static_metacall + qt_metacall bridge for
// on_home_clicked/on_again_clicked). Original .symtab:
// .part.0 @0x26d79c (16B, LOCAL) + HIDDEN wrapper @0x26d7ac (8B);
// qt_metacall @0x26d7e0 is file= bound in moc_metacast.cpp (outside
// this lane's writable scope), not anchored here.
// Consolidation verdict (verified by rebrew test on this TU):
// class-owned moc unit; the unanchored qt_metacall body below is
// load-bearing despite duplicating the bound copy in
// moc_metacast.cpp — removing it makes qt_static_metacall unused, so
// GCC drops/.part.0-clones it and both anchors fail EXTRACT_ERROR/
// SIZE_MISMATCH. Keep as-is until both anchors rehome together.
// Attribution: both anchored rows (qt_static_metacall.part.0
// 0x26d79c RELOC + qt_static_metacall 0x26d7ac EXACT) are
// first-party moc FUNCTION (Qt 4.8.6-generated code for the
// FlashForge GuiderPrintState class), never LIBRARY; the
// unanchored qt_metacall bridge below is not a separate row.
// Sibling ff_batch9_moc20.cpp (GuiderFilament) likewise stays separate.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0, dry-run):
// cluster mates now have bodies below (metaObject, qt_metacast,
// qt_metacall; typed QObjectData stub arm, proven
// moc_meta_object/moc_metacast shapes), so bare-name and `:bind`
// rehome dry-runs to this file PASS for metaObject 0x0026d788
// (bound in moc_meta_object.cpp), qt_metacall 0x0026d7e0 via
// `:qt_metacall` and qt_metacast 0x0026d7b4 via `:qt_metacast`
// (both bound in moc_metacast.cpp); plain qualified rehome still
// refuses "does not define GuiderPrintState::qt_metacall" /
// "::qt_metacast" and same-file rehome of the anchored
// qt_static_metacall rows refuses "does not define
// GuiderPrintState::qt_static_metacall" (rebrew keys these C++
// methods by qualified stored name, unlike ff_batch9_moc17.cpp's
// bare "qt_metacall" row). qt_metacast below now reloc-matches
// stock @0x26d7b4 (44B ldr-pool) via the Padding anchor after
// it; it stays unanchored here (bound in moc_metacast.cpp).
// Executing any rehome writes
// rebrew-functions.toml (outside this lane's writable scope), so
// none was executed here. HAND OFF after rehome: delete duplicate
// metaObject in moc_meta_object.cpp and qt_metacall/qt_metacast
// in moc_metacast.cpp; keep anchored qt_static_metacall here.
// LIBRARY audit 2026-12-14 (rebrew 6.154.0, --dry-run only): self
// match-lib 5 (1 EXACT / 4 RELOC, 130B) -- metaObject, qt_metacast,
// qt_metacall and the static_metacall pair, all already FUNCTION
// rows (moc-generated first-party, never LIBRARY); bare-VA rehome
// of 0x0026d79c refuses ("does not define
// GuiderPrintState::qt_static_metacall" -- no anchor names it).
// Unanchored bodies verify only with explicit --va/--size/--symbol
// test (metaObject 20B, qt_metacast 44B, qt_metacall 42B, all
// RELOC-NORMALIZED MATCH) -- never as LIBRARY anchors here.
// AUTO_FIX consolidation (this lane, in-file only): all five
// moc_guiderPrintState cluster bodies live here in stock VA
// order (metaObject @0x26d788, qt_static_metacall.part.0
// @0x26d79c, wrapper @0x26d7ac, qt_metacast @0x26d7b4,
// qt_metacall @0x26d7e0); only the .part.0/wrapper pair is
// anchored (file=-bound here), the other three stay unanchored
// load-bearing copies (bound in moc_meta_object/moc_metacast.cpp)
// until a toml-writing lane rehomes+deletes donors together.
// Re-verified this lane: anchored pair EXACT 8B + RELOC 16B;
// unanchored trio RELOC-NORMALIZED MATCH 20B/44B/42B via explicit
// --va/--size/--symbol tests. No cross-file TU merge; sibling
// ff_batch9_moc20.cpp (GuiderFilament) stays separate.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, this lane,
// --dry-run only): self match-lib 5 (1 EXACT / 4 RELOC, 130B)
// unchanged -- all 5 already FUNCTION (moc-generated first-party,
// never LIBRARY); bare-VA rehome of 0x0026d79c still refuses.
// Attribution unchanged: anchored pair FUNCTION, 0 LIBRARY here.
#include <stdint.h>
#include <string.h>
// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/ff_batch9_moc17.cpp);
// stub fallback preserves RELOC/EXACT matches under the default
// no-Qt cflags recorded in rebrew-functions.toml for 0x26d79c/
// 0x26d7ac (-O2, no Qt -I: __has_include falls through to the stub).
// Do not add a Qt -I to the recorded cflags without re-verifying
// both anchors.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Binary evidence (firmwareExe .symtab/.rodata sec15):
    // _ZN16GuiderPrintState16staticMetaObjectE @0x3e1288 16B =
    // {superdata=_ZN7QDialog16staticMetaObjectE @0x6a14c8,
    // stringdata @0x3e1298 56B, data=qt_meta_data @0x3e12d0 100B,
    // extradata=staticMetaObjectExtraData @0x3e1460={0,qt_static_metacall}}.
    // Real Qt 4.8.6 QMetaObject (qobjectdefs.h:463-473) nests the
    // four words in an anonymous struct d {superdata,stringdata,
    // data,extradata}; the stub spells those words d_superdata and
    // siblings here (moc_meta_object.cpp spells the same words
    // d_superdata/d_stringdata/d_data/d_extradata). Codegen-neutral
    // in this TU: only QMetaObject::Call + pointers are used, and
    // no .d member is accessed.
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
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    // Real Qt 4.8.6 QObject (qobject.h:320): QScopedPointer<
    // QObjectData> d_ptr @+0x04, typed per moc_meta_object.cpp
    // above (metaObject body below dereferences it; same 4B slot).
    QObjectData *d_ptr; // +0x04
};
// Stock slot order (_ZTV16GuiderPrintState @0x3e1358 264B .rodata:
// slot0 metaObject 0x26d788, slot1 qt_metacast 0x26d7b4, slot2
// qt_metacall 0x26d7e0, slot3 D1 0x1973ac, slot4 D0 0x197554):
// metaObject/qt_metacast precede qt_metacall. TI _ZTI16GuiderPrintState
// @0x3e1348 12B = {__si_class_type_info vtable address-point 0x6a1508,
// _ZTS16GuiderPrintState @0x3e1334 19B "16GuiderPrintState", base
// _ZTI7QDialog @0x6a17f0 .bss 12B}; SMO
// _ZN16GuiderPrintState16staticMetaObjectE @0x3e1288 16B (super
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata @0x3e1298 56B,
// qt_meta_data @0x3e12d0 100B: 2 methods, 0 signals -- matches
// switch/qt_metacall subtract-2 below). virtual ~QObject()/
// ~GuiderPrintState() + metaObject/qt_metacast overrides below
// place D1/D0 at slots 3/4 per _ZTV16GuiderPrintState; verified
// by rebrew test on this TU (EXACT 8/8 + RELOC 16/16).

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
    // (QDialog)==0x14. Codegen-neutral in this TU.
    void *qpaintdevice_vptr2; // +0x08 QPaintDevice vptr (stub spelling)
    QWidgetData *data; // +0x10 (completes real QWidget @0x14)
    // Q_OBJECT (Qt 4.8.6 qobjectdefs.h:157-168) redeclares all three
    // moc virtuals on every QObject-derived class; declaring only
    // qt_metacall here left metaObject/qt_metacast inherited-only.
    // Slots stay 0/1/2 (first declared on QObject), so this is
    // codegen-identical; it matches ff_batch9_moc17.cpp's stub chain
    // and _ZTV16GuiderPrintState @0x3e1358 slot0 metaObject 0x26d788,
    // slot1 qt_metacast 0x26d7b4, slot2 qt_metacall 0x26d7e0.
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

// Canonical GuiderPrintState::ui type per ff_batch7_ui.cpp
// (stock ::Ui_GuiderPrintState, _ZN19Ui_GuiderPrintState7setupUiEP7QDialog
// @0x1977a8; setLabelText @0x19736c loads showMessage at ui+0x20;
// canonical include/classes/GuiderPrintState.h). Forward-declared
// here only: no member is accessed in this moc TU, and a complete
// definition would duplicate ff_batch7_ui.cpp/ff_batch8_ui_extra.cpp's
// struct (out of scope). The former `UiGuiderPrintState` spelling
// named a distinct type, incompatible with ::Ui_GuiderPrintState*.
struct Ui_GuiderPrintState;

#endif

// Real-Qt arm: ::Ui_GuiderPrintState is likewise only forward-declared
// (same incomplete-pointer use; see include/classes/GuiderPrintState.h).
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
struct Ui_GuiderPrintState;
#endif

class GuiderPrintState : public QDialog {
public:
    // Stock _ZN16GuiderPrintState20instGuiderPrintStateE
    // @0x6a2250 (4B .bss sec26, GLOBAL OBJECT;
    // guiderPrintState.cpp _GLOBAL__sub_I). Defined below
    // (sole definition; cf. GuiderQrencode inst in
    // ff_batch9_moc11.cpp) so ff_batch10_ui_core/
    // ff_batch8_ui_extra users resolve. Zero-init .bss.
    static GuiderPrintState *instGuiderPrintState;
    static const QMetaObject staticMetaObject;
    // _ZN16GuiderPrintState25staticMetaObjectExtraDataE @0x3e1460,
    // 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0,
    // qt_static_metacall @0x26d7ad} (SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h/ff_batch9_moc03.cpp
    // canonical -- lone void* would type it 4B). Decl-only here (moc TU).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Layout (no member accessed in this TU): ff_batch7_ui.cpp
    // canonical GuiderPrintState has ::Ui_GuiderPrintState *ui @+0x14
    // and setLabelText loads ui+0x14; stock new(24) in
    // MainWindow::guiderPrintResult @0x449e0 (ctor stores ui at
    // [r4,#20] @0x197598). Real Qt QWidget ends @+0x14 (d_ptr
    // @+0x04, QPaintDevice vptr2 @+0x08, data @+0x10). Both arms
    // now spell that word (real QPaintDevice base / stub
    // qpaintdevice_vptr2 above), so sizeof(QDialog)==0x14 and the
    // pad below is 0B in either arm (see _ZTV secondary group in
    // ff_batch9_moc17.cpp). Either arm keeps ui at +0x14 and
    // sizeof at 24B (0x18).
    uint8_t qpaintdevice_vptr2[0x14 - sizeof(QDialog)];
    ::Ui_GuiderPrintState *ui; // +0x14 (complete type in ff_batch7_ui.cpp)
    void on_home_clicked();
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~GuiderPrintState();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Size pin: stock alloc 24B (0x18, movs #24 @0x44a68/0x44b36 new
// sites; ui tail @+0x14, ctor stores only ui [r4,#20] @0x197598);
// same assert shape as ff_batch10_ui_core.cpp GuiderPrintState.
// Both stub (sizeof(QDialog)==0x14 via qpaintdevice_vptr2+data)
// and real-Qt (0x14) arms keep ui at +0x14, so the pin holds
// either way; emits no code.
// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char GuiderPrintState_size_must_be_0x18[sizeof(GuiderPrintState) == 0x18 ? 1 : -1];
#endif
// Stock _ZN16GuiderPrintState20instGuiderPrintStateE @0x6a2250, 4B
// OBJECT GLOBAL sec26 (.bss): zero-init singleton pointer. Sole
// definition (declared-only in ff_batch8_ui_extra/ff_batch10_ui_core/
// ff_batch7_ui2; cf. GuiderQrencode::instGuiderQrencode in
// ff_batch9_moc11.cpp).
GuiderPrintState *GuiderPrintState::instGuiderPrintState;
// Unanchored consolidation bodies in stock VA order (trial
// 2026-12-15: metaObject @0x26d788 moved before the anchored
// qt_static_metacall pair, matching moc_home/ff_batch9_moc17.cpp
// ordering; qt_metacast @0x26d7b4 + qt_metacall @0x26d7e0 follow
// it). metaObject is the moc_meta_object.cpp shape; qt_metacast
// is the moc_metacast.cpp shape, pool-flipped by the Padding
// anchor after it. ForceMetaObject emission pattern per
// ff_batch9_moc20.cpp. If the anchored pair regresses (branch
// distance/literal pool), revert this reorder: source order was
// qt_static_metacall, metaObject, qt_metacast, Padding,
// qt_metacall, verified EXACT 8B + RELOC 16B.
// Verified 2026-12-15: reordered TU still EXACT 8B + RELOC 16B;
// unanchored trio still RELOC-NORMALIZED MATCH via explicit
// --va/--size/--symbol tests (metaObject 20B @0x26d788,
// qt_metacast 44B @0x26d7b4, qt_metacall 42B @0x26d7e0).
static const char qt_meta_stringdata_GuiderPrintState[] = "GuiderPrintState";
template <typename T>
struct ForceMetaObject {
    static const QMetaObject *emit(const T *self) { return self->metaObject(); }
};
template struct ForceMetaObject<GuiderPrintState>;
const QMetaObject *GuiderPrintState::metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
// ADDRESS: FIRMWAREEXE 0x0026d79c
// SYMBOL: _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d7ac
// SYMBOL: _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderPrintState::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderPrintState *_t = static_cast<GuiderPrintState *>(_o);
        switch (_id) {
        case 0: _t->on_home_clicked(); break;
        case 1: _t->on_again_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
void *GuiderPrintState::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderPrintState))
        return static_cast<void*>(const_cast<GuiderPrintState*>(this));
    return QObject::qt_metacast(_clname);
}
// Unanchored padding function: its second referenced string flips
// GuiderPrintState::qt_metacast above from 40B movw/movt to stock
// 44B ldr-pool (same pattern as moc_metacast.cpp Padding). Own
// section keeps .text layout (qt_metacall -> qt_static_metacall
// distance) unchanged. Do not remove.
static const char qt_meta_stringdata_Padding[] = "Padding";
class Padding : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};
__attribute__((section(".text.padding"))) void *Padding::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Padding))
        return static_cast<void*>(const_cast<Padding*>(this));
    return QObject::qt_metacast(_clname);
}
int GuiderPrintState::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
