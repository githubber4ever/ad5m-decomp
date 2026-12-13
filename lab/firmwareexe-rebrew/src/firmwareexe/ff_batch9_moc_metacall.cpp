struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Stock chain (firmwareExe _ZTI* + staticMetaObject superdata):
// QObject <- QWidget (_ZTI7QWidget @0x6a1188, 32B vmi) <- QDialog
// (_ZTI7QDialog @0x6a17f0 base _ZTI7QWidget; SMO @0x6a14c8 super S.QObject).
// Each class below: SMO 16B .rodata, superdata = QDialog SMO, _ZTV* 264B
// (64 slots); qt_meta_data_* (100B, 2 private-slot methods, 0 signals)
// counts match the qt_metacall subtract constants (2) in this TU.
// Stub QObject/QWidget/QDialog add no data members at the offsets used
// here (this-pointer only), so declared bases do not affect codegen.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class SelectDialog : public QDialog {
public:
    void on_close_clicked();
    void on_confirm_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

void SelectDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SelectDialog *_t = static_cast<SelectDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_confirm_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x00269908
// SYMBOL: _ZN12SelectDialog11qt_metacallEN11QMetaObject4CallEiPPv
int SelectDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

class NetworkEth : public QDialog {
public:
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

void NetworkEth::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkEth *_t = static_cast<NetworkEth *>(_o);
        switch (_id) {
        case 0: _t->changeConnectedStatus(); break;
        case 1: _t->on_switchEth_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026aeec
// SYMBOL: _ZN10NetworkEth11qt_metacallEN11QMetaObject4CallEiPPv
int NetworkEth::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

class GuiderPrintState : public QDialog {
public:
    void on_home_clicked();
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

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

// ADDRESS: FIRMWAREEXE 0x0026d7e0
// SYMBOL: _ZN16GuiderPrintState11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderPrintState::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
