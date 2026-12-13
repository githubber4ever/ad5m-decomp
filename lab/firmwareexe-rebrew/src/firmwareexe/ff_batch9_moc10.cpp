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

class SetFanDialog : public QDialog {
public:
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void on_clearFanSwitch_clicked();
    void on_toolButton_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d998
// SYMBOL: _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d9b8
// SYMBOL: _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SetFanDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SetFanDialog *_t = static_cast<SetFanDialog *>(_o);
        switch (_id) {
        case 0: _t->on_chamberDec_clicked(); break;
        case 1: _t->on_chamberInc_clicked(); break;
        case 2: _t->on_clearFanSwitch_clicked(); break;
        case 3: _t->on_toolButton_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int SetFanDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}
