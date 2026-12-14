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
// Keep separated from Home app bodies (moc/app stub vtables differ).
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
    // Field names follow Qt 4.8.6 qobjectdefs.h QMetaObject::d
    // {superdata,stringdata,data,extradata}
    // (third_party/qt/.../qobjectdefs.h:469; ff_batch9_moc02.cpp
    // spells the last word "extraData" -- same slot, codegen-neutral).
    // Home data layout (not declared here: moc TU touches no member):
    // Ui_Home *ui @+0x14 (Home ctor @0x646f0 allocs 184B Ui_Home,
    // stores [r4,#20] @0x64716; ff_batch7_ui2.cpp canonical Ui_Home *ui).
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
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
};
class QWidget : public QObject {
public:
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

class Home : public QDialog {
public:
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
// Registered Home::qt_metacall VA 0x00267a18 lives in moc_metacall.cpp
// (all-classes qt_metacall TU); this definition is the moc_<class> bridge
// called via qt_static_metacall above. Do not add an ADDRESS for it here.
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
// _ZTI4Home @0x3d4bac 12B = {vtable-for-__class_type_info @0x6a1508,
// _ZTS4Home @0x3d4ba4 "4Home", base _ZTI7QDialog @0x6a17f0}: chain below
// correct. _ZTV4Home 264B words[59..65] secondary vptr group:
// offset -8, _ZTI4Home, _ZThn8_N4HomeD1Ev, _ZThn8_N4HomeD0Ev,
// _ZThn8_NK7QWidget7devTypeEv, _ZThn8_NK7QWidget11paintEngineEv,
// _ZThn8_NK7QWidget6metricE... (QWidget secondary vtable).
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
