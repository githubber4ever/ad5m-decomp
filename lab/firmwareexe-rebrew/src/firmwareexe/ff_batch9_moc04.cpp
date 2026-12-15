// Consolidation note: this is the WaitTempArrive slice of the batch9
// moc series (moc01..moc26, each one moc_<Class>.cpp unit). The full
// original moc unit also emitted metaObject @0x26ce54 (moc_meta_object.cpp),
// qt_metacast @0x26ce88 (moc_metacast.cpp) and qt_metacall @0x26ceb4
// (moc_metacall.cpp); those canonical homes are outside this TU and
// must not be duplicated here. Kept as the moc04 TU-local pair
// (qt_static_metacall .part.0 @0x26ce68 + full @0x26ce80, adjacent in
// .symtab between metaObject and qt_metacast).
// TU: ff_batch9_moc04.cpp — moc_WaitTempArrive.cpp cluster (batch9 moc
// series moc01..moc26): qt_static_metacall .part.0 + full symbol only.
// WaitTempArrive::qt_metacall's canonical body is in moc_metacall.cpp
// (0x26ceb4, __builtin_expect variant); the qt_metacall body below is
// the moc04 TU-local copy emitted alongside qt_static_metacall in the
// original moc unit (dropping it breaks the .part.0 clone codegen of
// the anchored pair above - verified by rebrew test). metaObject/
// qt_metacast live in moc_meta_object.cpp
// / moc_metacast.cpp. All -O2; do not merge -O0 units here.
// Consolidation review: .symtab confirms one original moc_WaitTempArrive
// unit emits metaObject @0x26ce54, qt_static_metacall .part.0 @0x26ce68,
// qt_static_metacall @0x26ce80, qt_metacast @0x26ce88, qt_metacall @0x26ceb4
// contiguously (CustomTemp qt_metacall @0x26ce28 precedes). Only the
// static pair is bound to this TU in rebrew-functions.toml; the other
// three keep their canonical moc_* homes (see header) and must not be
// duplicated here. Kept separate as the single-class moc TU.
#include <stdint.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/moc03/moc10.cpp);
// stub fallback below preserves EXACT/RELOC matches under the
// default no-Qt cflags recorded in rebrew-functions.toml. Real
// Q_OBJECT declares metaObject/qt_metacast/qt_metacall in stock
// slot order on QObject/QWidget/QDialog (qobjectdefs.h), so the
// stub signatures match; no TU body touches members, so base
// completeness does not affect qt_static_metacall codegen.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN14WaitTempArrive16staticMetaObjectE
    // @0x3df6e0 OBJECT GLOBAL sec15 (.rodata) size 16 =
    // {superdata _ZN7QDialog16staticMetaObjectE @0x6a14c8,
    //  stringdata _ZL33qt_meta_stringdata_WaitTempArrive @0x3df6f0 (61B),
    //  data _ZL27qt_meta_data_WaitTempArrive @0x3df730 (120B),
    //  extraData _ZN14WaitTempArrive25staticMetaObjectExtraDataE
    //  @0x3df8d0 (8B)}; cf. ff_batch9_moc02.cpp/moc03/moc05 and
    // ff_batch9_utils_app.cpp PrintList stubs. The former empty
    // stub understated sizeof(QMetaObject) (0 vs 16B) for the
    // staticMetaObject decl below.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extradata;          // +0x0c
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order
    // (third_party/qt corelib/kernel/qobjectdefs.h): InvokeMetaMethod,
    // ReadProperty, WriteProperty, ResetProperty,
    // QueryPropertyDesignable, QueryPropertyScriptable,
    // QueryPropertyStored, QueryPropertyEditable, QueryPropertyUser,
    // CreateInstance. Only InvokeMetaMethod (0) is dispatched in
    // qt_static_metacall below; spelling the full enum keeps the
    // stub faithful to stock without changing codegen.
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
    // Stock head: vptr@+0x00, d_ptr@+0x04 (Qt 4.8.6 qobject.h;
    // cf. ff_batch9_moc03.cpp). Former stub omitted d_ptr, so
    // WaitTempArrive::ui below sat at +0x04 here vs stock/canonical
    // +0x14 (ff_batch11_dialogs.cpp:962) -- no member is accessed
    // in this TU, so codegen was unaffected either way. Still no
    // virtual dtor (moc02/moc05 precedent): declaring one makes
    // GCC emit local D1/D0 thunks and shifts the .part.0 split.
    void *d_ptr; // +0x04 (QObjectData*)
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Stock slot order (_ZTV14WaitTempArrive @0x3df7c8 264B .rodata:
// slot0 metaObject 0x26ce54, slot1 qt_metacast 0x26ce88, slot2
// qt_metacall 0x26ceb4, slot3 D1 0x17fa24, slot4 D0 0x17fbcc):
// metaObject/qt_metacast precede qt_metacall. TI _ZTI14WaitTempArrive
// @0x3df7bc 12B base _ZTI7QDialog @0x6a17f0; SMO
// _ZN14WaitTempArrive16staticMetaObjectE @0x3df6e0 16B (super
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata @0x3df6f0 61B,
// qt_meta_data @0x3df730 120B: 3 methods, 0 signals -- matches
// switch/qt_metacall subtract-3 below); no dtor here so this TU
// emits no D1/D0 and tested codegen is unaffected.

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

class SerialObject;

namespace Ui {
class WaitTempArrive;
}

// Canonical members per ff_batch11_dialogs.cpp WaitTempArrive
// (QWidget/QDialog base ends at +0x14; moc codegen here is unaffected).
// Slot order reconciled: ff_batch11_dialogs.cpp declares slot_move
// before slot_timer as source members, but meta order governs the
// moc indices below (case 1=slot_timer, case 2=slot_move).
// _ZL33qt_meta_stringdata_WaitTempArrive @0x3df6f0 (.rodata, 61B) =
// "WaitTempArrive\0\0on_close_clicked()\0slot_timer()\0slot_move()\0\0"
// _ZL27qt_meta_data_WaitTempArrive @0x3df730 (.rodata, 120B): revision 6,
// 3 methods (0 signals), signalCount 0. Slot local indices 0-2 below
// (on_close_clicked, slot_timer, slot_move) match qt_meta_data_*
// offsets 16,35,48. staticMetaObject
// (_ZN14WaitTempArrive16staticMetaObjectE @0x3df6e0, 16B) =
// {&QDialog::staticMetaObject 0x6a14c8, stringdata, data,
//  _ZN14WaitTempArrive25staticMetaObjectExtraDataE @0x3df8d0 (8B)}.
// _ZTV14WaitTempArrive @0x3df7c8 (264B, .rodata) / _ZTI14WaitTempArrive
// @0x3df7bc (12B, base _ZTI7QDialog @0x6a17f0 at TI word+8): this
// TU's minimal declaration (QObject stub metaObject/qt_metacast/
// qt_metacall, no dtor) emits a 20B _ZTV (8B offset-to-top+TI
// header + 3 entries) and 12B _ZTI (verified with
// arm-linux-gnueabi-nm) — NOT the stock 264B vtable (64 function
// entries after the 8B header: metaObject/qt_metacast/qt_metacall,
// D1/D0 at slots 3-4, then QWidget/QDialog slots). The stock 264B
// vtable is produced by the real Qt declares in the canonical
// WaitTempArrive TU, not by ff_batch11_dialogs.cpp (whose
// WaitTempArrive declares no virtuals and emits no _ZTV here).
// Expanding this moc stub to the full QWidget virtual order would
// change qt_metacall vtable-slot codegen; keep minimal.
// Stub-head note: with d_ptr above, this TU's QDialog head is 8B
// (stock QWidget head 0x14 incl. QPaintDevice secondary base +
// QWidgetData*), so ui/m_serial sit at stub +0x08/+0x0c here vs
// canonical +0x14/+0x18 (ff_batch11_dialogs.cpp:962-963). No member
// is accessed in this TU, so tested codegen is identical either
// way; adding the polymorphic secondary base to reach +0x14
// shifts the wrapper->.part.0 branch (probe-verified NEAR_MATCH
// 7/8B), so the minimal stub stays. Do not "fix" offsets here
// without re-testing the pair.
class WaitTempArrive : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN14WaitTempArrive25staticMetaObjectExtraDataE @0x3df8d0,
    // 8B OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x26ce81}; SMO word4 points here.
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h; cf.
    // ff_batch9_moc03.cpp / classes/WaitTempArrive.h) -- former
    // void*const[2] misstated both words. Declared-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Canonical offsets/names per ff_batch11_dialogs.cpp:712-713
    // (ui@0x14, m_serial@0x18); slot source order there is
    // slot_move before slot_timer, meta order below governs
    // qt_static_metacall indices (see header comment). Adding
    // `tr()` here (dialogs:707) would emit no code in this TU but
    // is omitted to keep the 20B stub vtable byte-identical.
    Ui::WaitTempArrive *ui; // +0x14
    SerialObject *m_serial; // +0x18

    void on_close_clicked();
    void slot_timer();
    void slot_move();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // Stock _ZTV14WaitTempArrive @0x3df7c8 slots 2/3 (after 8B
    // header) are WaitTempArrive::metaObject @0x26ce55 /
    // qt_metacast @0x26ce89, defined in moc_meta_object.cpp /
    // moc_metacast.cpp. Declaring the overrides here (undef
    // bodies, not duplicated) keeps this TU's emitted vtable
    // relocs on those symbols instead of QDialog::metaObject/
    // qt_metacast (verified in compiled .o relocs). No member
    // is accessed here, so qt_static_metacall/qt_metacall
    // codegen is unchanged.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026ce68
// SYMBOL: _ZN14WaitTempArrive18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026ce80
// SYMBOL: _ZN14WaitTempArrive18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void WaitTempArrive::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        WaitTempArrive *_t = static_cast<WaitTempArrive *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->slot_timer(); break;
        case 2: _t->slot_move(); break;
        default: ;
        }
    }
    (void)_a;
}
int WaitTempArrive::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
