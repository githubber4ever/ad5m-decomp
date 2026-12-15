// Stock Qt 4.8.6 QMetaObject is 16B (superdata/stringdata/data/extradata
// const void*); _ZN14SelectFilament16staticMetaObjectE @0x3db3a0 is 16B
// .rodata (.symtab OBJECT GLOBAL sec15): superdata@0x6a14c8
// (_ZN7QDialog16staticMetaObjectE), stringdata@0x3db3b0 (295B
// qt_meta_stringdata_SelectFilament), data@0x3db4d8 (300B
// qt_meta_data_SelectFilament, 12 methods, signalcount 1),
// extradata@0x3db730. Empty stub would be size 1 (moc_language.cpp
// precedent); expanding is codegen-neutral here (QMetaObject only
// named as Call/return-pointer type, never laid out by value).
struct QMetaObject {
    // Full Qt 4.8.6 Call (InvokeMetaMethod=0 .. CreateInstance),
    // matching ff_batch8_singletons.cpp/moc_app_client.cpp spelling;
    // single-value stub compared identical here (only InvokeMetaMethod
    // dispatched), but full enum keeps any future Call arm/rehome
    // mangling/comparison stock-true. 16B layout unchanged.
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
};
// Canonical Filament_Type (values per printer_dialogs.cpp/
// language_filament_ui.cpp siblings; moc signature
// confirmType(Filament_Type,int) _ZN14SelectFilament11confirmTypeE13Filament_Typei).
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
class QObject {
public:
    // Stock Qt 4.8.6 slot order (moc05/moc08 precedent, e.g.
    // _ZTV20UpdateFirmwareDialog 264B .rodata): metaObject,
    // qt_metacast, qt_metacall, D1, D0, ... Declaring only
    // qt_metacall put it at slot 0 instead of slot 2 (+0x08).
    // D1/D0 slots verified in _ZTV14SelectFilament @0x3db628 (264B
    // .rodata, slots 3/4 = D1@0x1196e8/D0@0x119890 after header).
    // virtual ~QObject() below (after qt_metacall) puts D1/D0 at
    // slots 3/4, matching _ZTV14SelectFilament; verified by
    // rebrew test on this TU (EXACT 16/16 + RELOC 82/82).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Stub hierarchy (no -IQt in this TU's stored cflags; real-Qt
// conversion verified to regress the 16B thunk to 11B, so the
// vptr-only intermediates stay): vtable slot order here (QWidget
// intermediate) is load-bearing for qt_static_metacall codegen,
// do not flatten without rebrew:test verification on this TU.
// Canonical real-Qt layout is include/classes/SelectFilament.h.
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// SelectFilament derives from QDialog (printer_dialogs.cpp /
// language_filament_ui.cpp siblings).
namespace Ui { class SelectFilament; }

class SelectFilament : public QDialog {
public:
    // Canonical layout (language_filament_ui.cpp SelectFilament /
    // ff_batch8_ui_dialogs.cpp): Ui::SelectFilament *ui +0x14
    // (ctor str @0x1198d0), then m_temp/m_type. Stub QDialog is
    // vptr-only (no <stdint.h> here), so pad sized from
    // sizeof(QDialog) keeps ui/m_temp/m_type at stock
    // +0x14/+0x18/+0x1c; sizeof 0x20 (new(0x20) @0x11f6c4).
    // No member accessed in this TU.
    // Stub-base-relative reserved storage (stock QDialog fields
    // +0x04..0x13 unmodelled in this stub hierarchy; real-Qt
    // canonical is include/classes/SelectFilament.h).
    char m_reserved0[0x14 - sizeof(QDialog)];
    Ui::SelectFilament *ui; // +0x14
    int m_temp;            // +0x18
    Filament_Type m_type;  // +0x1c
    // _ZN14SelectFilament16staticMetaObjectE @0x3db3a0, 16B .rodata
    // (see QMetaObject note above); confirmType is signal index 0 in
    // qt_meta_data_SelectFilament (header signalcount=1, method 0
    // flags=5 signal), emitted via QMetaObject::activate(...,0,...)
    // in moc_ui_signals.cpp -- declaration only here, as in
    // moc_language.cpp Language::staticMetaObject.
    static const QMetaObject staticMetaObject;
    // _ZN14SelectFilament25staticMetaObjectExtraDataE @0x3db730 8B HIDDEN .rodata (SMO word3 extradata={0,qt_static_metacall@0x26b2f1 Thumb}; paired with SMO @0x3db3a0 16B).
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (canonical scoped-header spelling; lone void* typed it 4B)
    void confirmType(Filament_Type, int);
    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnTPU_clicked();
    void on_defineType_clicked();
    void getTempValue(int);
    void on_toolButton_clicked();
    void on_btnPC_clicked();
    void on_btnPA_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // D1/D0 slots 3/4 in _ZTV14SelectFilament (D1@0x1196e8 416B,
    // D0@0x119890 18B .symtab); moc_metacall.cpp SelectFilament
    // carries the same virtual ~SelectFilament().
    virtual ~SelectFilament();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b29c
// SYMBOL: _ZN14SelectFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b2f0
// SYMBOL: _ZN14SelectFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SelectFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SelectFilament *_t = static_cast<SelectFilament *>(_o);
        switch (_id) {
        case 0: _t->confirmType((*reinterpret_cast< Filament_Type(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->on_btnPLA_clicked(); break;
        case 2: _t->on_btnPLA_CF_clicked(); break;
        case 3: _t->on_btnABS_clicked(); break;
        case 4: _t->on_btnPETG_clicked(); break;
        case 5: _t->on_btnPETG_CF_clicked(); break;
        case 6: _t->on_btnTPU_clicked(); break;
        case 7: _t->on_defineType_clicked(); break;
        case 8: _t->getTempValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->on_toolButton_clicked(); break;
        case 10: _t->on_btnPC_clicked(); break;
        case 11: _t->on_btnPA_clicked(); break;
        default: ;
        }
    }
}
// Attribution: both anchored rows (qt_static_metacall.part.0
// 0x26b29c RELOC + qt_static_metacall 0x26b2f0 EXACT) are
// first-party moc function rows (Qt 4.8.6-generated code for the
// FlashForge SelectFilament class), never library rows; QtCore itself
// is DT_NEEDED. The qt_metacall bridge below is unanchored.
// TU boundary (consolidation review): generated moc_SelectFilament
// unit, VA-contiguous 0x0026b260..0x0026b357 -- verified in
// firmwareExe .symtab (nm -S): metaObject 0x26b260 (0x14 B),
// confirmType 0x26b274 (0x28 B), qt_static_metacall.part.0
// 0x26b29c (0x52 B, local t), qt_static_metacall 0x26b2f0 (0x10 B),
// qt_metacast 0x26b300 (0x2c B), qt_metacall 0x26b32c (0x2a B).
// Currently split by moc method kind: metaObject 0x26b260 in
// moc_meta_object.cpp, confirmType (slot emitter) 0x26b274 in
// moc_ui_signals.cpp, qt_metacast 0x26b300 in moc_metacast.cpp,
// qt_metacall 0x26b32c in moc_metacall.cpp, and this TU holds
// only qt_static_metacall 0x26b29c/.part.0 + 0x26b2f0. Rejoining
// into moc_SelectFilament.cpp needs rebinding those file= entries
// in rebrew-functions.toml via `rebrew source rehome` (outside
// this lane's writable scope); the unanchored bridge below must
// keep calling qt_static_metacall so GCC IPA-splits the .part.0
// clone (see following note).
// SelectFilament::qt_metacall (0x0026b32c) is tracked in
// moc_metacall.cpp; this TU tracks only qt_static_metacall
// (0x0026b29c/.part.0, 0x0026b2f0). The definition below is the
// unanchored moc bridge (as in ff_batch9_moc01.cpp): calling
// qt_static_metacall from this TU makes GCC IPA-split it into
// .part.0 + the 16B thunk at 0x0026b2f0.
// Consolidation re-verified 2026-12-14 lane-17, re-verified
// 2026-12-15 lane-17 (rebrew 6.154.0):
// `source rehome 0x0026b260=src/firmwareexe/ff_batch9_moc18.cpp
// --dry-run` still refuses "does not define metaObject"
// (metaObject/
// confirmType/qt_metacast/qt_metacall live in moc_meta_object/
// moc_ui_signals/moc_metacast/moc_metacall.cpp, bound there);
// short-name same-file form dry-runs no-op; whole-file test is
// RELOC 82/82 + EXACT 16/16. Rejoining into moc_SelectFilament.cpp
// needs toml writes + those four out-of-scope TUs.
int SelectFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12) qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    return _id;
}
