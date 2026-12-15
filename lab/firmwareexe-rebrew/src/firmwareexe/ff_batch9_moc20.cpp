// TU boundary (consolidation review): moc unit for GuiderFilament
// only: metaObject @0x0026d430/0x14 B + qt_static_metacall (.part.1
// 0x0026d444/0x44 B + full 0x0026d488/0x10 B) under STT_FILE
// moc_guiderFilament.cpp (mapping-symbol TU map,
// tools/cpp_elf_import.py extract_tus: metaObject/qt_static_metacall
// VAs + qt_metacall @0x0026d4c4/0x2a B all resolve to
// moc_guiderFilament.cpp; readelf -sW: qt_meta_stringdata_
// GuiderFilament 0x3e09f8/227B, qt_meta_data_GuiderFilament
// 0x3e0adc/260B in the same TU; contiguous VA run verified nm -S).
// All bound rows are plain -O2. qt_metacall body below is staged
// unanchored (bound row stays in moc_metacall.cpp; see staged-body
// note at definition for verified rebind blocker + stock bl
// evidence). Keep moc units separate from class body TUs;
// GuiderFilament body slots live in ff_batch11 CPE/dialog TUs.
// Superclass is QDialog (see below), not QWidget; do not merge
// with -O0 or Qt-include TUs.
// Consolidation (done): metaObject @0x0026d430 moved here from
// moc_meta_object.cpp via `rebrew source rehome` after adding the
// in-class body + typed QObjectData + ForceMetaObject instantiation
// (bare anchor name `metaObject` matches the toml row; out-of-line
// `GuiderFilament::metaObject` anchors mismatch and are skipped).
// Rename to moc_guiderFilament.cpp (STT_FILE camelCase) still needs
// a bulk rehome of all three rows; filename stays until then.
// Re-verified 2026-12-15 (nm -S: 0x14/0x44/0x10 B): same-file
// `rebrew source rehome 0x26d430=.../moc_meta_object.cpp[:metaObject]`
// still refuses ("does not define metaObject"), so neither the rename
// nor absorbing the flanking GuiderStart/GuiderLevelPrint metaObject
// rows from moc_meta_object.cpp can be rebound in this lane.
// Neighbours GuiderStart @0x0026d3a8 (moc_meta_object.cpp) and
// GuiderLevelPrint @0x0026d4f0 (moc_meta_object.cpp) must not merge
// here despite VA contiguity: STT_FILE moc_guiderStart.cpp /
// moc_guiderLevelPrint.cpp mark separate original moc TUs.

#include <stdint.h>

struct QMetaObject {
    // Stock _ZN14GuiderFilament16staticMetaObjectE @0x3e09e8, 16B
    // OBJECT GLOBAL .rodata: {superdata=0x6a14c8 (_ZN7QDialog16-
    // staticMetaObjectE), stringdata=0x3e09f8 (227B), data=0x3e0adc
    // (260B), extradata=0x3e0d08 (_ZN14GuiderFilament25-
    // staticMetaObjectExtraDataE {0, qt_static_metacall@0x26d489};
    // Qt 4.8.6 qobjectdefs.h QMetaObject::d.extradata is const
    // void*, not the fn ptr). Empty stub would be size 1.
    // Real Qt 4.8.6 layout (qobjectdefs.h:468): fields live in
    // nested `d` struct, same offsets/size (16B) as flat spelling.
    struct {
        const QMetaObject *superdata;
        const char *stringdata;
        const unsigned int *data;
        const void *extradata;
    } d;
    enum Call { InvokeMetaMethod = 0 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
// Canonical Filament_Type per language_filament_ui.cpp / ff_batch9_moc18.cpp
// (confirmType(Filament_Type,int) _ZN14SelectFilament11confirmTypeE13Filament_Typei;
// values proven by on_btn*_clicked stores to [this+0x1c] @0x1195ec etc.).
// Was an empty enum: still int-sized for qt_static_metacall's
// reinterpret_cast, but lost the evidenced enumerators.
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
class QObject;
struct QObjectData {
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    unsigned int flags;      // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18 (moc_meta_object.cpp canonical layout)
};
class QObject {
public:
    // Stock _ZTV14GuiderFilament @0x3e0c00 (264B .rodata): slot0
    // metaObject, slot1 qt_metacast, slot2 qt_metacall @0x26d4c5,
    // slot3 D1, slot4 D0. Declaring only qt_metacall put it at
    // slot 0; declare the moc trio (ff_batch9_moc08.cpp precedent).
    // No ~QObject: declaring it makes GCC emit local dtor thunks
    // shifting qt_static_metacall .part.1.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    QObjectData *d_ptr; // +0x04 (QObject 8B ARM32: vptr + d_ptr; typed per
                 // moc_meta_object.cpp so metaObject() below dereferences +0x18)
};
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// GuiderFilament's real superclass is QDialog (_ZTI14GuiderFilament
// base _ZTI7QDialog, ff_batch11_dialogs.cpp/ff_batch9_qwidget_thunks.cpp;
// qt_metacall 0x0026d4c4 hops to QDialog::qt_metacall), not QWidget.
// QDialog adds no non-virtual members, so body ui offsets are unchanged.
// _b9_dummy0/1 externs removed: no such symbols in firmwareExe
// .symtab (grep count 0); they emitted undefined _Z10_b9_dummy0v/1v
// with no binary counterpart (cf. ff_batch9_moc22.cpp/moc23.cpp).
// _b9_seed/_b9_seed_caller retained: removing them renumbers the
// qt_static_metacall IPA clone (.part.1 -> .part.0 in Linaro GCC
// 4.9.4) and drops the EXACT row's symbol name. Caller is static
// +used (internal linkage): a global _Z15_b9_seed_callerii has no
// firmwareExe .symtab counterpart (grep count 0); used+static
// keeps .part.1 (verified nm) with no invented global.
static void _b9_seed(int c, int id) { (void)c; (void)id; }
namespace Ui {
struct GuiderFilament;
}
class QTimer;
class SerialObject;
class GuiderFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN14GuiderFilament25staticMetaObjectExtraDataE @0x3e0d08, 8B
    // OBJECT GLOBAL HIDDEN .rodata = {0, qt_static_metacall @0x26d489}
    // (SMO word3). Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32; canonical
    // include/classes/GuiderFilament.h, cf. ff_batch9_moc03.cpp
    // precedent) -- the former `void *const[2]` misstated the type.
    // Decl-only here (definition lives in the moc TU).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static GuiderFilament *instGuiderFilament; // _ZN14GuiderFilament18instGuiderFilamentE @0x6a2228 4B OBJECT GLOBAL .bss sec26 (include/classes/GuiderFilament.h canonical; decl-only here)
    // Canonical data tail per ff_batch11_dialogs.cpp GuiderFilament
    // (ui +0x14, m_timer +0x18, m_serial +0x1c, m_targetTemp +0x20,
    // m_retryCount +0x24, m_elapsedSec +0x28, m_isIdle +0x2c,
    // m_state +0x34, m_stateCountdown +0x38, m_extrudeAmount +0x3c;
    // sizeof 0x40 per ff_batch8_ui_dialogs.cpp pad to +0x40).
    // Moc bodies below touch no members, so typing the tail is
    // layout-only here and must keep rebrew EXACT/RELOC rows.
    // Pointer types are incomplete in this TU (ff_batch8_ui_dialogs.cpp
    // precedent: Ui::GuiderFilament*/QTimer*/SerialObject*); QDialog stub
    // base is 0x0c here (QObject 8B + QWidget/QDialog vptr shared),
    // so pad0 brings ui to the stock +0x14 offset.
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::GuiderFilament *ui; // +0x14 (incomplete ptr, see above)
    QTimer *m_timer;        // +0x18 (incomplete ptr)
    SerialObject *m_serial; // +0x1c (incomplete ptr)
    int m_targetTemp;       // +0x20
    int m_retryCount;       // +0x24
    int m_elapsedSec;       // +0x28
    bool m_isIdle;          // +0x2c
    // +0x2d..+0x33 pad: no store/load evidenced in ctor
    // @0x18e695 or doLoadProgress @0x18debc (canonical TU keeps
    // same pad); alignment to m_state +0x34 only, no name invented.
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;            // +0x34
    int m_stateCountdown;   // +0x38
    int m_extrudeAmount;    // +0x3c
    void closeWidget();
    void confirmType(Filament_Type, int);
    void on_filamentType_clicked();
    void on_load_clicked();
    void on_cancel_clicked();
    void doLoadProgress();
    void on_back_clicked();
    void on_drop_clicked();
    void on_back2_clicked();
    void on_print_clicked();
    // _ZTV14GuiderFilament @0x3e0c00 264B sec15 (.rodata): slots
    // 0 metaObject @0x26d431, 1 qt_metacast, 2 qt_metacall,
    // 3 D1 @0x18dcd9 (448B, D1==D2 alias), 4 D0 @0x18dea1 (18B);
    // secondary QDialog table thunks _ZThn8_ D1 @0x18de99 / D0
    // @0x18deb5. Destructor decl-only here (body in class TU);
    // absent decl made moc TU emit no D1/D0 vtable slots.
    virtual ~GuiderFilament();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
// ADDRESS: FIRMWAREEXE 0x0026d430
// SYMBOL: _ZNK14GuiderFilament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
template <typename T>
struct ForceMetaObject {
    static const QMetaObject *emit(const T *self) { return self->metaObject(); }
};
template struct ForceMetaObject<GuiderFilament>;
// ADDRESS: FIRMWAREEXE 0x0026d444
// SYMBOL: _ZN14GuiderFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026d488
// SYMBOL: _ZN14GuiderFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderFilament *_t = static_cast<GuiderFilament *>(_o);
        switch (_id) {
        case 0: _t->closeWidget(); break;
        case 1: _t->confirmType((*reinterpret_cast< Filament_Type(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 2: _t->on_filamentType_clicked(); break;
        case 3: _t->on_load_clicked(); break;
        case 4: _t->on_cancel_clicked(); break;
        case 5: _t->doLoadProgress(); break;
        case 6: _t->on_back_clicked(); break;
        case 7: _t->on_drop_clicked(); break;
        case 8: _t->on_back2_clicked(); break;
        case 9: _t->on_print_clicked(); break;
        default: ;
        }
    }
}
// Unanchored staged qt_metacall body (bound row 0x0026d4c4/42B stays
// in moc_metacall.cpp): stock bl @0x26d4e4 targets this TU's
// qt_static_metacall.part.1 @0x26d444. Direct test of this body
// (explicit --va/--symbol/--size 42) is NEAR_MATCHING 41/42B: byte
// 34 is the bl reloc displacement (verified --instructions:
// rebuilt bl targets the local .part.1 label at TU offset 0, i.e.
// distance depends on this TU's function layout, while stock
// targets VA 0x26d444). The bound moc_metacall.cpp body instead
// calls the undefined qt_static_metacall_part0_a shim, whose reloc
// masks by symbol, so it is RELOC; anchoring the staged body here
// would regress the row to NEAR_MATCHING, so keep it unanchored.
// Same-file `source rehome` also refuses this C++ method ("does
// not define GuiderFilament::qt_metacall"); a future move needs a
// toml-owner rebind plus making the bl target a masked symbol.
int GuiderFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10) qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    return _id;
}
__attribute__((used)) static void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
