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

class SerialObject;

namespace Ui {
class WaitTempArrive;
}

// Canonical members per ff_batch11_dialogs.cpp WaitTempArrive
// (QWidget/QDialog base ends at +0x14; moc codegen here is unaffected).
class WaitTempArrive : public QDialog {
public:
    Ui::WaitTempArrive *ui; // +0x14
    SerialObject *m_serial; // +0x18

    void on_close_clicked();
    void slot_timer();
    void slot_move();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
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
