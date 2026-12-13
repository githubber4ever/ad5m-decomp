// moc_guiderStart.cpp: GuiderStart meta-object TU (qt_static_metacall +
// qt_metacall for on_Next_clicked/on_back_clicked/on_drop_clicked).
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

class GuiderStart : public QDialog {
public:
    void on_Next_clicked();
    void on_back_clicked();
    void on_drop_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d3bc
// SYMBOL: _ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d3d4
// SYMBOL: _ZN11GuiderStart18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderStart::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderStart *_t = static_cast<GuiderStart *>(_o);
        switch (_id) {
        case 0: _t->on_Next_clicked(); break;
        case 1: _t->on_back_clicked(); break;
        case 2: _t->on_drop_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int GuiderStart::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
