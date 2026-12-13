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

class GuiderQrencode : public QWidget { // _ZTI14GuiderQrencode base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    void on_back_clicked();
    void on_out_clicked();
    void on_Next_clicked();
    void on_drop_clicked();
    void on_refresh_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271b14
// SYMBOL: _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x00271b38
// SYMBOL: _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderQrencode::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderQrencode *_t = static_cast<GuiderQrencode *>(_o);
        switch (_id) {
        case 0: _t->on_back_clicked(); break;
        case 1: _t->on_out_clicked(); break;
        case 2: _t->on_Next_clicked(); break;
        case 3: _t->on_drop_clicked(); break;
        case 4: _t->on_refresh_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int GuiderQrencode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    return _id;
}
