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

class License : public QDialog {
public:
    void on_up_pressed();
    void on_down_pressed();
    void showLicenses();
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d908
// SYMBOL: _ZN7License18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d928
// SYMBOL: _ZN7License18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void License::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        License *_t = static_cast<License *>(_o);
        switch (_id) {
        case 0: _t->on_up_pressed(); break;
        case 1: _t->on_down_pressed(); break;
        case 2: _t->showLicenses(); break;
        case 3: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
// ADDRESS: FIRMWAREEXE 0x0026d95c
// SYMBOL: _ZN7License11qt_metacallEN11QMetaObject4CallEiPPv
int License::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
