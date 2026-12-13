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

class License : public QWidget {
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
// License::qt_metacall (0x0026d95c, 38B) is defined in moc_metacall.cpp; the
// QDialog-based body formerly here duplicated that symbol with the wrong
// superclass call and a >=42B shape.
