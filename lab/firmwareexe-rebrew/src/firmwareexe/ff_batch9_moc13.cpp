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
class SelectDialog : public QDialog {
public:
    void on_close_clicked();
    void on_confirm_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002698c4
// SYMBOL: _ZN12SelectDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x002698d4
// SYMBOL: _ZN12SelectDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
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
int SelectDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
