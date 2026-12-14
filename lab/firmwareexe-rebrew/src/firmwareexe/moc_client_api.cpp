// Qt 4.8.6 moc_clientAPI.cpp — ClientAPI::qt_static_metacall (recovered from staticMetaObject).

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
