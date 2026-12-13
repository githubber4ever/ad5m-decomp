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

// Canonical base per ff_batch7_ui.cpp (class UpdateFirmwareDialog :
// public QWidget, UiUpdateFirmware *ui at +0x14) and ff_batch7_ui2.cpp
// (slots call accept(), a QDialog method, so the moc TU keeps QDialog).
// ff_batch7_dtors.cpp's QWidget spelling and this TU's QDialog agree on
// the +0x14 ui slot; do not "fix" to QWidget here or qt_metacall's
// QDialog::qt_metacall chain would change. Slots below are the moc
// order evidenced by qt_static_metacall cases 0..2.
class UpdateFirmwareDialog : public QDialog {
public:
    void on_ok_clicked();
    void on_forceUpgrade_clicked();
    void on_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cef0
// SYMBOL: _ZN20UpdateFirmwareDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026cf08
// SYMBOL: _ZN20UpdateFirmwareDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UpdateFirmwareDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        UpdateFirmwareDialog *_t = static_cast<UpdateFirmwareDialog *>(_o);
        switch (_id) {
        case 0: _t->on_ok_clicked(); break;
        case 1: _t->on_forceUpgrade_clicked(); break;
        case 2: _t->on_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int UpdateFirmwareDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
