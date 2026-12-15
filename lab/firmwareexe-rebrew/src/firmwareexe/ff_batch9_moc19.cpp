#include <stdint.h>

// TU boundary (consolidation review): generated moc_UnloadFilament
// unit, single class (UnloadFilament qt_static_metacall
// .part.0 @0x26b418 + wrapper @0x26b488, -O2; stock FILE
// moc_unloadFilament.cpp, VA-contiguous with qt_metacast
// @0x26b498 in moc_metacast.cpp / qt_metacall @0x26b4c4 in
// moc_metacall.cpp; planner target moc_unload_filament.cpp).
// Renaming to the class-owned moc_unload_filament.cpp needs a
// rebrew rehome, which refuses C++ method names even for the
// current file (re-probed with rebrew 6.154.0: bare
// `0x26b488=src/firmwareexe/ff_batch9_moc19.cpp --dry-run` ->
// "does not define UnloadFilament::qt_static_metacall"; the
// `:NAME` form accepts only plain names like `qt_static_metacall`
// and rejects mangled/`Class::method` names, which would corrupt
// the row's symbol); keep ff_batch9_moc19.cpp binding until
// rehome binds .cpp methods. Do not merge with -O0 or
// Qt-include TUs. Unanchored qt_metacall below duplicates the
// anchored copy in moc_metacall.cpp (0x26b4c4) but is load-bearing:
// removing it makes qt_static_metacall unused, both anchors fail.
// (verified by rebrew test probe; keep until rehome moves together)
// Consolidation lane 2026-12-15: header already names the
// STT_FILE original moc_unloadFilament.cpp (planner target
// moc_unload_filament.cpp); renaming needs a toml rehome write
// (out of scope) and rehome refuses C++ methods. No body moved.
struct QMetaObject {
    // Stock OBJECT size 16: {superdata, stringdata, data, extradata}
    // (moc_language.cpp Language precedent; Qt 4.8.6 qobjectdefs.h).
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    // Real Qt 4.8.6 qobjectdefs.h:448 Call (10 values); only
    // InvokeMetaMethod (=0) is compared in qt_static_metacall
    // @0x26b418, so expanding the stub enum is codegen-neutral.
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
// Enumerator names evidenced by UnloadFilament slot names below
// (on_btnPLA_clicked etc.) and GuiderFilament::showFilamentType button
// texts "PLA"/"PLA-CF"/"ABS"/"PETG"/"PETG-CF"/"PA"/"TPU"/"PC"/"PAHT"/
// "PA-CF"/"PET-CF"/tr("Custom") in ff_batch11_dialogs.cpp (values 1..12).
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
// Stock slot order (_ZTV14UnloadFilament @0x3dbd78 252B .rodata:
// slot0 metaObject 0x26b404, slot1 qt_metacast 0x26b498, slot2
// qt_metacall 0x26b4c4, slot3 D1 0x11f830, slot4 D0 0x11fa14):
// metaObject/qt_metacast precede qt_metacall. TI _ZTI14UnloadFilament
// @0x3dbd6c 12B base _ZTI7QWidget; SMO _ZN14UnloadFilament16staticMetaObjectE
// @0x3dba08 16B (super _ZN7QWidget16staticMetaObjectE @0x6a1820,
// stringdata @0x3dba18 410B, qt_meta_data @0x3dbbb4 420B: 18 methods,
// 0 signals -- matches switch/qt_metacall subtract-18 below); no dtor
// here so this TU emits no D1/D0 and tested codegen is unaffected.
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Binary TI evidence: UnloadFilament : QWidget (_ZTI14UnloadFilament
// base _ZTI7QWidget; SMO superdata _ZN7QWidget16staticMetaObjectE in
// ff_batch9_qwidget_thunks.cpp; qt_metacall chains QWidget in
// moc_metacall.cpp:481). Old QDialog chain made qt_metacall call the
// wrong base symbol; both stubs are vptr-only, codegen otherwise same.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QTimer;
class SerialObject;
// Stock UnloadFilament ctor _ZN14UnloadFilamentC1E12ExtruderTypeP7QWidget
// @0x120018: ExtruderType arg stored at +0x30 ([r4,#48] @0x1201d0);
// ui allocated+setupUi @0x12013c stored +0x14, SerialObject::getInstance
// stored +0x1c @0x12017c, QTimer(24B) stored +0x18 @0x1201b2.
// Enumerator names unattested here; tag only (mangling uses tag).
enum ExtruderType { EXTRUDER_TYPE_0 = 0 };

class UnloadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    // Layout per ff_batch11_dialogs.cpp canonical UnloadFilament
    // (ui+0x14 under real QWidget base; stub QWidget here is
    // vptr-only, so pad keeps stock offsets). Extended to +0x38
    // per ctor/initWidget @0x11fa30 stores: +0x30 ExtruderType
    // (ctor arg), +0x34 m_state, +0x38 zeroed in initWidget
    // (str [r4,#56] @0x11fb4a; name unattested, neutral m_field38
    // as in dialogs LoadFilament split). +0x24/+0x28 are
    // m_retryCount/m_elapsedSec per dialogs canonical
    // (UnloadFilament::doLoadProgress @0x11e91c: ++,[+0x24]>2;
    // ++/s at +0x28; zeroed @0x11fb46/@0x11fb48 here). No member
    // accessed in this
    // TU; layout-only, codegen unchanged.
    // Order correction vs dialogs canonical + LoadFilament: dialogs
    // UnloadFilament splits +0x2d..+0x34 as pad then m_state@+0x34
    // (no m_extruderType member -- ctor arg slot hidden in pad),
    // while LoadFilament there has m_state@+0x34, m_field38@+0x38,
    // m_field3c@+0x3c, m_filType@+0x40. This TU's order below follows
    // binary evidence directly: ctor stores ExtruderType arg at
    // +0x30 (@0x1201d0), initWidget zeroes +0x34 m_state (@0x11fb5a
    // str r6,[r4,#52]) and +0x38 (@0x11fb4a str [r4,#56]) -- so
    // +0x30/+0x34/+0x38 order is attested here, dialogs pad hides
    // the same +0x30 slot. m_targetTemp@+0x20 = 220 (0xdc) stored
    // @0x11fb4c alongside the zeroes; m_isIdle@+0x2c strb 0 @0x11fb42.
    uint8_t pad_00[0x10];
    struct Ui;
    Ui *ui;                        // +0x14
    QTimer *m_timer;               // +0x18 (was void*)
    SerialObject *m_serial;        // +0x1c (was void*)
    int m_targetTemp;              // +0x20 (220 @0x11fb4c)
    int m_retryCount;              // +0x24 (zeroed @0x11fb46; doLoadProgress @0x11e91c ++,>2)
    int m_elapsedSec;              // +0x28 (zeroed @0x11fb48; doLoadProgress @0x11e91c ++/s)
    bool m_isIdle;                 // +0x2c (strb 0 @0x11fb42)
    uint8_t pad_2d[0x30 - 0x2d];
    ExtruderType m_extruderType;   // +0x30 (ctor arg @0x1201d0; hidden in dialogs pad)
    int m_state;                   // +0x34 (zeroed @0x11fb5a; dialogs m_state same offset)
    int m_field38;                 // +0x38 (zeroed @0x11fb4a; neutral, dialogs LoadFilament twin)
    void closeWidget();
    void doLoadProgress();
    void on_close_clicked();
    void moveCenter();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type, int);
    void on_start_clicked();
    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnPA_clicked();
    void on_btnPAHT_clicked();
    void on_btnPA_CF_clicked();
    void on_btnPET_CF_clicked();
    void on_defineType_clicked();
    void getTempValue(int);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Offset pins (stub QWidget is vptr-only; pad_00 keeps stock offsets).
typedef char UnloadFilament_ui_at_0x14[__builtin_offsetof(UnloadFilament, ui) == 0x14 ? 1 : -1];
typedef char UnloadFilament_retry_at_0x24[__builtin_offsetof(UnloadFilament, m_retryCount) == 0x24 ? 1 : -1];
typedef char UnloadFilament_elapsed_at_0x28[__builtin_offsetof(UnloadFilament, m_elapsedSec) == 0x28 ? 1 : -1];
typedef char UnloadFilament_extruder_at_0x30[__builtin_offsetof(UnloadFilament, m_extruderType) == 0x30 ? 1 : -1];
typedef char UnloadFilament_state_at_0x34[__builtin_offsetof(UnloadFilament, m_state) == 0x34 ? 1 : -1];
typedef char UnloadFilament_field38_at_0x38[__builtin_offsetof(UnloadFilament, m_field38) == 0x38 ? 1 : -1];
// ADDRESS: FIRMWAREEXE 0x0026b418
// SYMBOL: _ZN14UnloadFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b488
// SYMBOL: _ZN14UnloadFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UnloadFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        UnloadFilament *_t = static_cast<UnloadFilament *>(_o);
        switch (_id) {
        case 0: _t->closeWidget(); break;
        case 1: _t->doLoadProgress(); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->moveCenter(); break;
        case 4: _t->on_showFilamentType_clicked(); break;
        case 5: _t->confirmType((*reinterpret_cast< Filament_Type(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 6: _t->on_start_clicked(); break;
        case 7: _t->on_btnPLA_clicked(); break;
        case 8: _t->on_btnPLA_CF_clicked(); break;
        case 9: _t->on_btnABS_clicked(); break;
        case 10: _t->on_btnPETG_clicked(); break;
        case 11: _t->on_btnPETG_CF_clicked(); break;
        case 12: _t->on_btnPA_clicked(); break;
        case 13: _t->on_btnPAHT_clicked(); break;
        case 14: _t->on_btnPA_CF_clicked(); break;
        case 15: _t->on_btnPET_CF_clicked(); break;
        case 16: _t->on_defineType_clicked(); break;
        case 17: _t->getTempValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    }
}
int UnloadFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18) qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    }
    return _id;
}
