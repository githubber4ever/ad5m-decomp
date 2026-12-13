// NetworkEth is a direct QDialog subclass in the binary
// (_ZN10NetworkEth16staticMetaObjectE super == _ZN7QDialog16staticMetaObjectE;
// qt_meta_data_NetworkEth: changeConnectedStatus(), on_switchEth_clicked()).
// Hierarchy below matches that (QObject -> QWidget -> QDialog); stubs
// mirror ff_batch8_settings_ui.cpp canonical layout definitions.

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

extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
class NetworkEth : public QDialog {
public:
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026aea8
// SYMBOL: _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026aeb8
// SYMBOL: _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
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
int NetworkEth::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
