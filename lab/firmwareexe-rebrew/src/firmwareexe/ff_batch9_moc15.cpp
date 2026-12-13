// TU layout: moc_NetworkMode qt_static_metacall (+.part.1 IPA split)
// 0x00270304/0x0027031c, -O2. Single-class moc cluster; qt_metacall
// (0x00270350) lives in moc_metacall.cpp - keep moc units separate.
// Original moc_networkMode.cpp TU (.symtab FILE symbol) spans
// 0x2702f0 metaObject .. 0x270350 qt_metacall contiguously, but the
// cross-method moc split (moc_meta_object/moc_metacast/moc_metacall)
// is the verified per-symbol layout in rebrew-functions.toml; only
// the two qt_static_metacall VAs anchored below belong to this TU.
// A duplicate unanchored qt_metacall definition previously here
// shadowed moc_metacall.cpp's anchored 0x00270350 definition (same
// VA/symbol) - removed; anchored function bytes unchanged.
//
// Qt meta-object evidence (.symtab): _ZTI11NetworkMode @0x3e52f4
// (12B, .rodata) base pointer == _ZTI7QDialog @0x6a17f0, and
// _ZN11NetworkMode16staticMetaObjectE @0x3e5210 superdata ==
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, so NetworkMode's
// immediate base is QDialog (not QWidget/QObject as the moc_*.cpp
// stubs declare). Stock qt_metacall (0x270350, in moc_metacall.cpp)
// calls QDialog::qt_metacall via PLT GOT 0x69edec
// (_ZN7QDialog11qt_metacall... UND), creates the extra _ZThn8_
// secondary vtable at _ZTV11NetworkMode+0xf0 (offset-to-top -8,
// _ZThn8_N11NetworkModeD1/D0) proving QDialog:QWidget at +8.
// qt_meta_data_NetworkMode @0x3e526c (120B): methods=3 @off14,
// all flags 0x08 (private slot), stringdata @0x3e5220 (74B) ids
// 0=on_switchMode_clicked(), 1=on_reflash_clicked(), 2=enableSwitch()
// -- matching qt_static_metacall switch below. Using QWidget as
// direct base (previous) made _ZTI base and staticMetaObject super
// wrong and dropped the QDialog layer from the dispatch chain.

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

// Stubs mirror moc_meta_object.cpp's QObject (metaObject,
// qt_metacast, qt_metacall, ~QObject in declaration order, then
// d_ptr) plus the QWidget/QDialog qt_metacall overrides that the
// stock NetworkMode qt_metacall dispatches to (see TU note above).
// Declaration-only: this TU defines only qt_static_metacall, and
// NetworkMode's key function (qt_metacall) is defined in
// moc_metacall.cpp, so no NetworkMode vtable is emitted here;
// the anchored qt_static_metacall bytes are unaffected.
class QObject {
public:
    struct QObjectData;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    QObjectData *d_ptr;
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
// Base is QDialog: _ZTI11NetworkMode base == _ZTI7QDialog and
// staticMetaObject superdata == QDialog::staticMetaObject (see
// header); ff_batch8_settings_ui already declares QDialog here.
class NetworkMode : public QDialog {
public:
    void on_switchMode_clicked();
    void on_reflash_clicked();
    void enableSwitch();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00270304
// SYMBOL: _ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0027031c
// SYMBOL: _ZN11NetworkMode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkMode::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkMode *_t = static_cast<NetworkMode *>(_o);
        switch (_id) {
        case 0: _t->on_switchMode_clicked(); break;
        case 1: _t->on_reflash_clicked(); break;
        case 2: _t->enableSwitch(); break;
        default: ;
        }
    }
    (void)_a;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
// qt_metacall (0x00270350, _ZN11NetworkMode11qt_metacall...)
// intentionally not defined here: anchored definition lives in
// moc_metacall.cpp; see TU note at top of file.
