// TU layout (consolidation review): moc_clientAPI.cpp unit
// (-O2 -std=gnu++11 + Qt includes, class-owned TU for ClientAPI
// moc only; VA-contiguous 0x0026c168..0x0026c270 -- verified in
// firmwareExe .symtab (nm -S): metaObject 0x26c168 (0x14 B),
// qt_static_metacall 0x26c17c (0x7c B, anchored here),
// sig_bedMesh 0x26c1f8 (0x1e B), qt_metacast 0x26c218 (0x2c B),
// qt_metacall 0x26c244 (0x2c B)). STT_FILE moc_clientAPI.cpp
// (tu-coverage.txt 4/6 matched). The other four bodies stay
// bound in moc_meta_object.cpp (metaObject), moc_metacast.cpp
// (qt_metacast), moc_metacall.cpp (qt_metacall) and
// moc_ui_signals.cpp (sig_bedMesh): rebrew bindings are per-VA
// and rehome/rebind refuse C++ methods (6.154.0), and
// moc_metacast.cpp carries a verified unanchored copy of this
// qt_static_metacall body (0x26c17c, RELOC 124/124B) --
// consolidating into one file would duplicate every VA, so
// the split stays. sig_bedMesh inline body below is kept for
// the qt_static_metacall dispatch (must emit activate()
// inline, matching stock 0x26c17c disasm, not a call to the
// moc_ui_signals.cpp out-of-line body). Base QObject is
// correct here (_ZTI9ClientAPI @0x3ddedc base _ZTI7QObject
// @0x6a14d8; staticMetaObject superdata @0x6a14b8).

#include <QtCore/QObject>
#include <QtCore/QString>

class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_bedMesh(QString _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 0, _a);
    }
};

// ADDRESS: FIRMWAREEXE 0x0026c17c
// SYMBOL: _ZN9ClientAPI18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ClientAPI::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        ClientAPI *_t = static_cast<ClientAPI *>(_o);
        switch (_id) {
        case 0: _t->sig_bedMesh((*reinterpret_cast< QString(*)>(_a[1]))); break;
        default: ;
        }
    }
}
