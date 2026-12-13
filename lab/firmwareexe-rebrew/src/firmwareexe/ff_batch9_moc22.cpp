// TU boundary (consolidation review): moc unit for PlayCameraVideo
// only, -O2 per rebrew-functions.toml, VA-contiguous
// 0x0026cc3c (.part.1 clone) + 0x0026cc88 (qt_static_metacall).
// Already consolidated as a single-class moc TU; the non-static
// qt_metacall body (@0x0026ccdc) stays in moc_metacall.cpp and the
// PlayCameraVideo app slots stay in camera_ui.cpp -- a body move needs
// a rebrew rebind with binary+toolchain (rebrew source rehome), and
// _b9_seed below pins the .part.1 clone numbering, so do not inline it.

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

// PlayCameraVideo : public QDialog in firmwareExe: _ZTI15PlayCameraVideo
// @0x3df118 (12B) base slot = 0x6a17f0 = _ZTI7QDialog (12B); _ZTV15Play-
// CameraVideo @0x3df128 (264B) and qt_metacall's base hop at 0x0026ccdc
// agree. camera_ui.cpp/ff_batch11_print_wifi.cpp model it as QWidget
// (Ui_PlayCameraVideo* ui @+0x18, same offset either way: QDialog adds
// no non-virtual members) -- align them to QDialog with this TU.
// Bodies are EXACT (0x0026cc88) / RELOC (0x0026cc3c).

// _b9_dummy0/1 and _b9_seed removed: no such symbols in firmwareExe
// .symtab (verified absent); former externs emitted undefined
// _Z10_b9_dummy0v/_Z10_b9_dummy1v with no binary counterpart.
// _b9_seed/_b9_seed_caller are retained deliberately: removing them
// renumbers the qt_static_metacall IPA clone (.part.1 -> .part.0 in
// Linaro GCC 4.9.4) and drops the EXACT row's symbol name.
static void _b9_seed(int c, int id) { (void)c; (void)id; }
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
        // qt_meta_data_PlayCameraVideo @0x3df028: 8 methods, 2 signals.
        // .part.1 (0x26cc3c) tbb order is 1,0,7,6,2,3,4,5 with cases
        // 0/1 = QMetaObject::activate(this,&staticMetaObject,0/1,0)
        // (staticMetaObject @0x3def68, r2=0/1 at 0x26cc50/0x26cc60).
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
