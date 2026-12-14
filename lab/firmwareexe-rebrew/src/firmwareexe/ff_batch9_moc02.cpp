// TU layout (consolidated): moc_Filament.cpp -O2 generated meta-object
// TU (firmwareExe .symtab STT_FILE moc_filament.cpp): qt_static_metacall
// .part.0 0x00268194 + full symbol 0x002681ac, adjacent pair. The full
// moc unit also emitted metaObject 0x00268181 (moc_meta_object.cpp),
// qt_metacast 0x002681b5 (moc_metacast.cpp) and qt_metacall 0x002681e1
// (moc_metacall.cpp); those canonical homes are outside this TU and must
// not be duplicated here (same boundary as ff_batch9_moc04.cpp). Filament
// dialog slots live in filament.cpp / flashforge_ui.cpp compounds.
// Flags per toml (default -O2). Bodies unchanged; keep moc separated
// from the dialog TU.

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp/ff_batch9_free_funcs.cpp);
// stub fallback preserves EXACT/RELOC matches under the default no-Qt
// cflags recorded in rebrew-functions.toml. Real Q_OBJECT declares
// virtual int qt_metacall(QMetaObject::Call, int, void **) on QObject,
// QWidget and QDialog (qobjectdefs.h), so the stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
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

class QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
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

// Stock: _ZTI8Filament @0x3d60f8 (12B) base _ZTI7QDialog; SMO
// _ZN8Filament16staticMetaObjectE @0x3d6020 (16B .rodata) superdata
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata @0x3d6030 (68B),
// data _ZL21qt_meta_data_Filament @0x3d6074 (120B): 3 private-slot
// methods on_load_clicked/on_unload_clicked/on_clear_clicked, 0 signals
// -- matches switch cases 0..2 and qt_metacall subtract constant 3.
// Offset evidence (asm 0x268195): case0->on_load_clicked 0x8bd8d,
// case1->on_unload_clicked 0x8b9f1, case2->on_clear_clicked 0x8c3b9
// (Thumb LSB set on nm VAs; ADDRESS anchors above use even VAs).
// qt_metacall @0x2681e0's canonical toml body is in moc_metacall.cpp
// (RELOC, calls the .part.0 helper); the definition at the bottom of
// this TU is a duplicate kept only because per-file rebrew test
// derives the .part.0 split from it -- removing it breaks this TU's
// two anchored rows (EXTRACT_ERROR/SIZE_MISMATCH, verified). Do not
// "clean it up" without rebinding the moc_metacall.cpp row here.
// qt_metacast @0x2681b4 is defined in moc_metacast.cpp.
// Stub QObject/QWidget/QDialog add no data members at the offsets used
// here (this-pointer only), so declared bases do not affect codegen.
class Filament : public QDialog {
public:
    void on_load_clicked();
    void on_unload_clicked();
    void on_clear_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00268194
// SYMBOL: _ZN8Filament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x002681ac
// SYMBOL: _ZN8Filament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Filament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Filament *_t = static_cast<Filament *>(_o);
        switch (_id) {
        case 0: _t->on_load_clicked(); break;
        case 1: _t->on_unload_clicked(); break;
        case 2: _t->on_clear_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int Filament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
