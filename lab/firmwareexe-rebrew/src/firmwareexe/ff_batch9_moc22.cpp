struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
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

// PlayCameraVideo is a QWidget in camera_ui.cpp/ff_batch11_print_wifi.cpp
// (Ui_PlayCameraVideo* ui @+0x18) and QObject in other moc TUs; this TU
// uses QDialog only as the qt_metacall base hop. Bodies are EXACT
// (0x0026cc88) / RELOC (0x0026cc3c): do not change the base spelling
// here without re-verifying qt_metacall at 0x0026ccdc (moc_metacall.cpp).

extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_back_clicked();
    void on_exportBtn_clicked();
    void on_delectBtn_clicked();
    void on_playBtn_clicked();
    void slot_copyFinished();
    void slot_copyFail();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cc3c
// SYMBOL: _ZN15PlayCameraVideo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026cc88
// SYMBOL: _ZN15PlayCameraVideo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PlayCameraVideo::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PlayCameraVideo *_t = static_cast<PlayCameraVideo *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_back_clicked(); break;
        case 3: _t->on_exportBtn_clicked(); break;
        case 4: _t->on_delectBtn_clicked(); break;
        case 5: _t->on_playBtn_clicked(); break;
        case 6: _t->slot_copyFinished(); break;
        case 7: _t->slot_copyFail(); break;
        default: ;
        }
    }
    (void)_a;
}
int PlayCameraVideo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8) qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
