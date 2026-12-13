// TU layout: moc_MaintenanceDialog.cpp unit (class-owned moc TU:
// qt_static_metacall .part.0 at 0x0026df4c + qt_metacall at
// 0x0026df64). Keep moc units separate from the qt_metacall
// dispatcher TU (moc_metacall.cpp, whose MaintenanceDialog
// qt_metacall @0x0026df98 is a distinct VA) and from the
// metaObject/metacast units (moc_meta_object.cpp/moc_metacast.cpp).
// Rows: -O2 (rebrew-functions.toml). .part.0 is LOCAL in
// moc_maintenanceDialog.cpp (.symtab FILE segment); the non-.part
// qt_static_metacall symbol is GLOBAL/HIDDEN at 0x0026df64.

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

class MaintenanceDialog : public QDialog {
public:
    void on_next_clicked();
    void on_close_clicked();
    void on_previous_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026df4c
// SYMBOL: _ZN17MaintenanceDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026df64
// SYMBOL: _ZN17MaintenanceDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MaintenanceDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        MaintenanceDialog *_t = static_cast<MaintenanceDialog *>(_o);
        switch (_id) {
        case 0: _t->on_next_clicked(); break;
        case 1: _t->on_close_clicked(); break;
        case 2: _t->on_previous_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int MaintenanceDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
