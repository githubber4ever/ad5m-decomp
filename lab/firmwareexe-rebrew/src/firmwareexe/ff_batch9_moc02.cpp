struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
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

// Stock: _ZTI8Filament @0x3d60f8 (12B) base _ZTI7QDialog; SMO
// _ZN8Filament16staticMetaObjectE @0x3d6020 (16B .rodata) superdata
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata @0x3d6030 (68B),
// data _ZL21qt_meta_data_Filament @0x3d6074 (120B): 3 private-slot
// methods on_load_clicked/on_unload_clicked/on_clear_clicked, 0 signals
// -- matches switch cases 0..2 and qt_metacall subtract constant 3.
// Offset evidence (asm 0x268194): case0->on_load_clicked 0x8bd8c,
// case1->on_unload_clicked 0x8b9f0, case2->on_clear_clicked 0x8c3b8;
// qt_metacall @0x2681e0 calls QDialog::qt_metacall then subtracts 3
// (0x2681b4 is qt_metacast, defined in moc_metacast.cpp).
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
