struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Stock _ZN16UpdateMainDialog16staticMetaObjectE @0x3dfaf0, 16B (.rodata).
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    void *extraData;
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void updateProgress();
    void showProgressBar();
    void hideProgressBar();
    void findNewFirmware();
    void showCheckProgress();
    void on_btnRecord_clicked();
    void on_btnLogs_clicked();
    void on_btnUpdate_clicked();
    void on_btnUpdateForce_clicked();
    void on_btnNo_clicked();
    void on_restart_clicked();
    void on_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cf78
// SYMBOL: _ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026d004
// SYMBOL: _ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UpdateMainDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        UpdateMainDialog *_t = static_cast<UpdateMainDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: QMetaObject::activate(_t, &staticMetaObject, 2, 0); break;
        case 3: QMetaObject::activate(_t, &staticMetaObject, 3, 0); break;
        case 4: _t->updateProgress(); break;
        case 5: _t->showProgressBar(); break;
        case 6: _t->hideProgressBar(); break;
        case 7: _t->findNewFirmware(); break;
        case 8: _t->showCheckProgress(); break;
        case 9: _t->on_btnRecord_clicked(); break;
        case 10: _t->on_btnLogs_clicked(); break;
        case 11: _t->on_btnUpdate_clicked(); break;
        case 12: _t->on_btnUpdateForce_clicked(); break;
        case 13: _t->on_btnNo_clicked(); break;
        case 14: _t->on_restart_clicked(); break;
        case 15: _t->on_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int UpdateMainDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16) qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
