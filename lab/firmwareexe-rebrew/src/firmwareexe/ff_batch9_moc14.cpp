// TU layout: moc_NetworkEth qt_static_metacall (+.part.1 IPA split)
// 0x0026aea8/0x0026aeb8, -O2 (1 RELOC + 1 EXACT). Single-class moc
// cluster; NetworkEth::qt_metacall (0x0026aeec) is in
// ff_batch9_moc_metacall.cpp (-O2 -ffunction-sections) - keep moc
// units separate, as in sibling moc13/moc15 TUs. The qt_metacall
// definition below is the untracked IPA seed that forces the
// .part.1 split (same pattern as moc13).

// NetworkEth is a direct QDialog subclass in the binary
// (_ZN10NetworkEth16staticMetaObjectE super == _ZN7QDialog16staticMetaObjectE;
// qt_meta_data_NetworkEth: changeConnectedStatus(), on_switchEth_clicked()).
// Hierarchy below matches that (QObject -> QWidget -> QDialog); stubs
// mirror ff_batch8_settings_ui.cpp canonical layout definitions
// exactly for the slots this TU touches: metaObject/qt_metacast/
// qt_metacall at slots 0/1/2, ~QObject D1/D0, QWidget::event..
// devType at slots 5..12, setVisible at slot 13 (vptr+0x34).

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

// Binary _ZTV10NetworkEth (0x3da930, .rodata) address-point order:
// metaObject, qt_metacast, qt_metacall, ~QObject D1, D0, QWidget::event...
// (slots verified against _ZNK10NetworkEth10metaObjectEv @0x26ae95,
// _ZN10NetworkEth11qt_metacastEPKc @0x26aec1, qt_metacall @0x26aeed,
// D1 @0x10bdd9, D0 @0x10bf91). The earlier stub declared qt_metacall as
// QObject's first virtual, putting it at slot 0 instead of slot 2.
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member, int type = 0);
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QWidget : public QObject {
public:
    virtual bool event(void *e);
    virtual bool eventFilter(QObject *watched, void *event);
    virtual void timerEvent(void *e);
    virtual void childEvent(void *e);
    virtual void customEvent(void *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
    virtual void setVisible(bool visible); // vptr +0x34 (slot 13)
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    bool close();
    void update();
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
class NetworkEth : public QDialog {
public:
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026aea8
// SYMBOL: _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026aeb8
// SYMBOL: _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkEth::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkEth *_t = static_cast<NetworkEth *>(_o);
        switch (_id) {
        case 0: _t->changeConnectedStatus(); break;
        case 1: _t->on_switchEth_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int NetworkEth::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
