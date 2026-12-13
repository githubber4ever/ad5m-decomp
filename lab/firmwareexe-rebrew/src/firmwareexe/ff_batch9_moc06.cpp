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

class DelayDialog : public QDialog {
public:
    // moc slot order per qt_meta_data_DelayDialog (0x3e064c, 3 methods)
    // and qt_static_metacall disasm (0x26d334):
    // _id 0 -> on_close_clicked, 1 -> on_confirm_clicked, 2 -> slot_delay.
    void on_close_clicked();
    void on_confirm_clicked();
    void slot_delay();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // qt_metacall dispatcher (0x0026d380) is defined in moc_metacall.cpp
    // (calls qt_static_metacall_part0(this,_id)); defining it here too
    // emitted a duplicate _ZN11DelayDialog11qt_metacall... symbol with
    // wrong call shape. Declaration kept to match moc_metacall.cpp class.
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d334
// SYMBOL: _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d34c
// SYMBOL: _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void DelayDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        DelayDialog *_t = static_cast<DelayDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_confirm_clicked(); break;
        case 2: _t->slot_delay(); break;
        default: ;
        }
    }
    (void)_a;
}
