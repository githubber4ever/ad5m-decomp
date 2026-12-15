// TU boundary (consolidation review): moc unit for Language only,
// project-default -O2 per rebrew-functions.toml (rows carry no cflags
// override), VA-contiguous 0x0026b5d4 (.part.0, 236B/0xec LOCAL) +
// 0x0026b6c0 (qt_static_metacall, 16B) under STT_FILE
// moc_language.cpp (readelf -sW: qt_meta_stringdata_Language
// 0x3dc210/703B, qt_meta_data_Language 0x3dc4d0/620B follow in the
// same TU). qt_metacall @0x0026b720 (0x2a B) is bound in
// moc_metacall.cpp and confirmLanguage @0x0026b6d0 in
// moc_ui_signals.cpp -- both out of scope, so merging their bodies
// here would duplicate those symbols. Already a single-class moc TU
// (renamed from ff_batch9_moc26.cpp); kept separate from
// ff_batch9_moc21.cpp/camera_ui.cpp: merging distinct moc TUs would
// collapse the -O2 .part.0 split each file pins via its in-TU
// qt_metacall caller (see ff_batch9_moc21.cpp).

// moc_language.cpp: Language meta-object TU (qt_static_metacall + qt_metacall,
// 28 slots incl. confirmLanguage signal). Renamed from ff_batch9_moc26.cpp;
// code unchanged. Original .symtab: .part.0 @0x26b5d4 (236B, LOCAL) +
// HIDDEN wrapper @0x26b6c0 (16B).
// Canonical Language_Type per language_filament_ui.cpp / main_window.cpp
// (identical enumerators; LANG_* = 7 is skipped in all three TUs --
// no enumerator evidenced for 7, do not invent one).
// Real Qt 4.8.6 headers when the Qt include path is present
// (moc04/moc_serial_object __has_include pattern): Q_OBJECT declares
// metaObject/qt_metacast/qt_metacall in stock slot order on
// QObject/QWidget/QDialog, and QMetaObject::activate matches the
// stub below (qobjectdefs.h:365), so the moc bodies are unchanged.
// Under the recorded no-Qt cflags the stub fallback applies.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#endif
enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

#if !(defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>))
struct QMetaObject {
    // Stock: OBJECT size 16, .rodata (e.g. _ZN8Language16staticMetaObjectE
    // @0x3dc200: {superdata@0x6a14c8 (_ZN7QDialog16staticMetaObjectE),
    // stringdata@0x3dc210 (703B), data@0x3dc4d0 (620B),
    // extradata@0x3dc860 (_ZN8Language25staticMetaObjectExtraDataE
    // {0, qt_static_metacall@0x26b6c1}; Qt 4.8.6 qobjectdefs.h
    // QMetaObject::d.extradata is const void*, not the fn ptr).
    // Empty stub would be size 1.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    // Full Qt 4.8.6 qobjectdefs.h Call enum (cf.
    // ff_batch9_moc04.cpp/mqtt_update_mgr.cpp stubs); only
    // InvokeMetaMethod (0) is dispatched below, codegen unchanged.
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
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock _ZTV8Language @0x3dc758 (264B .rodata, .symtab OBJECT):
    // slot0 metaObject@0x26b5c1, slot1 qt_metacast@0x26b6f5,
    // slot2 qt_metacall@0x26b721, slot3 D1(_ZN8LanguageD2Ev)@0x126f91,
    // slot4 D0@0x127139. Declaring only qt_metacall put it at slot 0;
    // declare the moc trio + virtual ~QObject (slots 3/4) exactly as
    // ff_batch9_moc18.cpp SelectFilament (verified: adding both dtors
    // keeps qt_static_metacall .part.0 RELOC 236/236B + EXACT 16/16B).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Canonical chain per language_filament_ui.cpp/ff_batch9_qwidget_thunks.cpp:
// _ZTI8Language base _ZTI7QDialog (QDialog:QWidget:QObject stub adds no
// data members, so qt_metacall dispatch offsets are unchanged).
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

namespace Ui { class Language; }

class Language : public QDialog { // _ZTI8Language base _ZTI7QDialog
public:
    // Canonical layout (language_filament_ui.cpp Language,
    // ff_batch8_ui_dialogs.cpp): Ui::Language *ui +0x14 (ctor new
    // Ui::Language str [this,#20] @0x127178); sizeof 0x18 proven
    // by new(0x18) @0x19d672. No member accessed in this TU.
    // pad covers only the QDialog head (sizeof-masked for the stub
    // chain above; real QDialog ends +0x14). Guarded out under real
    // Qt headers, where sizeof(QDialog)==0x14 and ui lands at +0x14
    // with no pad (language_filament_ui.cpp precedent).
#if !(defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>))
    char reserved_00[0x14 - sizeof(QDialog)]; // QDialog head to +0x14
#endif
    Ui::Language *ui; // +0x14
    static const QMetaObject staticMetaObject;
    // _ZN8Language25staticMetaObjectExtraDataE @0x3dc860, 8B
    // OBJECT GLOBAL HIDDEN sec15 (.rodata) = {0,
    // qt_static_metacall @0x26b6c1}; SMO word4 points here.
    // Declared-only.
    static const void *const staticMetaObjectExtraData[2];
    inline void confirmLanguage(Language_Type _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    void on_btnChinese_pressed();
    void on_btnEnglish_pressed();
    void on_btnJapanese_pressed();
    void on_btnGerman_pressed();
    void on_btnFrence_pressed();
    void on_btnSpanish_pressed();
    void on_btnKorean_pressed();
    void on_btnItaliano_pressed();
    void on_btnPortuguese_pressed();
    void on_btnPortuguese_clicked();
    void on_btnChinese_clicked();
    void on_btnEnglish_clicked();
    void on_btnJapanese_clicked();
    void on_btnGerman_clicked();
    void on_btnFrence_clicked();
    void on_btnSpanish_clicked();
    void on_btnKorean_clicked();
    void on_btnItaliano_clicked();
    void on_toolButton_clicked();
    void on_btnTurkish_clicked();
    void on_btnTurkish_pressed();
    void on_btnRussian_pressed();
    void on_btnRussian_clicked();
    void on_btnChineseTra_clicked();
    void on_btnChineseTra_pressed();
    void on_btnPolish_clicked();
    void on_btnPolish_pressed();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // _ZTV8Language slots 3/4 = D1@0x126f91/D0@0x127139 (.symtab);
    // virtual ~Language() here (cf. ff_batch9_moc18.cpp
    // ~SelectFilament, moc_metacall.cpp ~Language) keeps them.
    virtual ~Language();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b5d4
// SYMBOL: _ZN8Language18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b6c0
// SYMBOL: _ZN8Language18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Language::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Language *_t = static_cast<Language *>(_o);
        switch (_id) {
        case 0: _t->confirmLanguage((*reinterpret_cast< Language_Type(*)>(_a[1]))); break;
        case 1: _t->on_btnChinese_pressed(); break;
        case 2: _t->on_btnEnglish_pressed(); break;
        case 3: _t->on_btnJapanese_pressed(); break;
        case 4: _t->on_btnGerman_pressed(); break;
        case 5: _t->on_btnFrence_pressed(); break;
        case 6: _t->on_btnSpanish_pressed(); break;
        case 7: _t->on_btnKorean_pressed(); break;
        case 8: _t->on_btnItaliano_pressed(); break;
        case 9: _t->on_btnPortuguese_pressed(); break;
        case 10: _t->on_btnPortuguese_clicked(); break;
        case 11: _t->on_btnChinese_clicked(); break;
        case 12: _t->on_btnEnglish_clicked(); break;
        case 13: _t->on_btnJapanese_clicked(); break;
        case 14: _t->on_btnGerman_clicked(); break;
        case 15: _t->on_btnFrence_clicked(); break;
        case 16: _t->on_btnSpanish_clicked(); break;
        case 17: _t->on_btnKorean_clicked(); break;
        case 18: _t->on_btnItaliano_clicked(); break;
        case 19: _t->on_toolButton_clicked(); break;
        case 20: _t->on_btnTurkish_clicked(); break;
        case 21: _t->on_btnTurkish_pressed(); break;
        case 22: _t->on_btnRussian_pressed(); break;
        case 23: _t->on_btnRussian_clicked(); break;
        case 24: _t->on_btnChineseTra_clicked(); break;
        case 25: _t->on_btnChineseTra_pressed(); break;
        case 26: _t->on_btnPolish_clicked(); break;
        case 27: _t->on_btnPolish_pressed(); break;
        default: ;
        }
    }
}
int Language::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 28) qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    return _id;
}
