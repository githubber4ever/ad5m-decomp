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
// rehome of qt_metacall 0x0026d7e0 (bound in moc_metacast.cpp) to
// this file still refuses "does not define
// GuiderPrintState::qt_metacall" despite the bridge body below, so
// the cluster stays split until rebrew keys C++ methods by symbol.
// Same dry-run: metaObject 0x0026d788 (moc_meta_object.cpp) refuses
// "does not define metaObject" and qt_metacast 0x0026d7b4
// (moc_metacast.cpp) refuses "does not define
// GuiderPrintState::qt_metacast" here -- neither body exists in
// this TU. Contrast ff_batch9_moc17.cpp (Home), whose qt_metacall
// row carries the bare stored name "qt_metacall" and therefore
// rehomes to its bridge body in the same dry-run; this TU's
// qt_metacall row carries the qualified stored name, hence the
// refusal. Either rebind writes rebrew-functions.toml (outside
// this lane's writable scope), so none was executed here.
// Groundwork added: metaObject + qt_metacast bodies below
// (typed QObjectData stub arm, proven moc_meta_object/
// moc_metacast shapes) so bare-name rehome dry-runs pass:
// metaObject (@0x26d788, bare) and qt_metacall (@0x26d7e0 via
// :qt_metacall bind, bridge below) rehome here; qt_metacast
// (@0x26d7b4 via :qt_metacast) scans but, as in
// ff_batch9_moc17.cpp, compiles 40B movw vs stock 44B pool in
// this single-string TU, so it stays unanchored. HAND OFF
// after rehome: delete duplicate metaObject in
// moc_meta_object.cpp and qt_metacall in moc_metacast.cpp.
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
    // Real Qt 4.8.6 QWidget (qwidget.h private data): QWidgetData*
    // data @+0x10, right after the QPaintDevice secondary base
    // (vptr2 @+0x08, real QWidget is 0x14: vptr0/d_ptr/data/vptr2).
    // Stub chain here is single-inheritance (vptr-only), so this
    // one word spells the evidenced +0x10 slot; the +0x08 secondary
    // vptr word is covered by the staticMetaObject-adjacent pad in
    // GuiderPrintState below. Codegen-neutral in this TU.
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
// (UiGuiderPrintState { pad_00[0x20]; QLabel *showMessage @+0x20 }
// "showMessage" setupUi @0x1977a8; setLabelText @0x19736c loads
// [ui,#0x20]). Forward-declared here only: no member is accessed in
// this moc TU, and a complete definition would duplicate
// ff_batch7_ui.cpp/ff_batch8_ui_extra.cpp's struct (out of scope).
struct UiGuiderPrintState;

#endif

class GuiderPrintState : public QDialog {
public:
    // Stock _ZN16GuiderPrintState20instGuiderPrintStateE
    // @0x6a2250 (4B .bss sec26, GLOBAL OBJECT;
    // guiderPrintState.cpp _GLOBAL__sub_I). Declared-only here
    // (moc TU accesses no singleton).
    static GuiderPrintState *instGuiderPrintState;
    static const QMetaObject staticMetaObject;
    // Layout (no member accessed in this TU): ff_batch7_ui.cpp
    // canonical GuiderPrintState has UiGuiderPrintState *ui @+0x14
    // and setLabelText loads ui+0x14; stock new(24) in
    // MainWindow::guiderPrintResult @0x449e0 (ctor stores ui at
    // [r4,#20] @0x197598). Real Qt QWidget ends @+0x14 (d_ptr
    // @+0x04, QPaintDevice vptr2 @+0x08, data @+0x10). With real
    // Qt headers sizeof(QDialog)==0x14 and the pad below is 0B;
    // with the stub chain (sizeof(QDialog)==0x10 after d_ptr/data
    // above) it is the single unnamed +0x0c QPaintDevice vptr2
    // word (secondary base at +0x08, see _ZTV secondary group in
    // ff_batch9_moc17.cpp). Either arm keeps ui at +0x14 and
    // sizeof at 24B (0x18).
    uint8_t qpaintdevice_vptr2[0x14 - sizeof(QDialog)];
    UiGuiderPrintState *ui; // +0x14 (complete type in ff_batch7_ui.cpp)
    void on_home_clicked();
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~GuiderPrintState();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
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
// Unanchored consolidation bodies (VA order: metaObject
// @0x26d788 precedes anchored qt_static_metacall; qt_metacast
// @0x26d7b4 + qt_metacall @0x26d7e0 follow it). metaObject is
// the moc_meta_object.cpp shape; qt_metacast is the
// moc_metacast.cpp shape (see header for its 40B-vs-44B pool
// mismatch here). ForceMetaObject emission pattern per
// ff_batch9_moc20.cpp.
static const char qt_meta_stringdata_GuiderPrintState[] = "GuiderPrintState";
template <typename T>
struct ForceMetaObject {
    static const QMetaObject *emit(const T *self) { return self->metaObject(); }
};
template struct ForceMetaObject<GuiderPrintState>;
const QMetaObject *GuiderPrintState::metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
void *GuiderPrintState::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderPrintState))
        return static_cast<void*>(const_cast<GuiderPrintState*>(this));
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
