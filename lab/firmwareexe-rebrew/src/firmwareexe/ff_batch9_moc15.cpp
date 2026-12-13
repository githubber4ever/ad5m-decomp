// TU layout: moc_NetworkMode qt_static_metacall (+.part.1 IPA split)
// 0x00270304/0x0027031c, -O2. Single-class moc cluster; qt_metacall
// (0x00270350) lives in moc_metacall.cpp - keep moc units separate.
//
// Qt meta-object evidence: _ZN11NetworkMode11qt_metacall... (0x00270350
// in moc_metacall.cpp) does `_id = QObject::qt_metacall(_c,_id,_a)`
// then dispatches ids 0..2, subtracting 3. Qt's real
// QWidget::qt_metacall itself chains to QObject and consumes no
// local ids, so the reachable base call from the stock body is
// QObject, not QWidget. moc_metacall.cpp/moc_meta_object.cpp
// consequently declare NetworkMode : public QObject, while the
// *class* is QWidget-derived (ff_batch7_ui, ff_batch8_settings_ui,
// ff_batch9_qwidget_thunks _ZThn8_ thunks at offset 8,
// ff_batch11_mainwindow) -- _ZThn8_ proves a QWidget intermediate
// base at +8 in the full hierarchy. The stub hierarchy below keeps
// NetworkMode : public QWidget for the class layout but must not
// add a QWidget::qt_metacall dispatch layer between QObject and
// NetworkMode: the previous body called QWidget::qt_metacall(_c,...)
// which, with only qt_metacall declared virtual in each stub,
// emitted a direct call to the wrong base slot and an extra vtable
// slot vs moc_metacall.cpp's 38-byte body. Fix: drop the QWidget
// qt_metacall override from the stub (QWidget inherits QObject's)
// so NetworkMode::qt_metacall chains to QObject exactly as stock,
// and guard the dispatch with __builtin_expect(_id < 3, 1) matching
// moc_metacall.cpp's codegen shape.

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QWidget : public QObject {
    // No qt_metacall override: QWidget::qt_metacall in real Qt 4.8.6
    // only forwards to QObject::qt_metacall_and... (no local
    // methods), so inheriting QObject's slot here is exact for
    // the NetworkMode dispatch chain.
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
// Base is QWidget (unanimous in ff_batch7_ui, ff_batch8_settings_ui,
// ff_batch9_qwidget_thunks _ZThn8_ thunks, ff_batch11_mainwindow);
// QDialog here was the lone outlier.
class NetworkMode : public QWidget {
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
int NetworkMode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (__builtin_expect(_id < 3, 1)) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
