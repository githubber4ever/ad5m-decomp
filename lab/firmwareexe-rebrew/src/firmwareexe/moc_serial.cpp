// Qt 4.8.6 moc_Serial.cpp — Serial::qt_static_metacall (recovered from staticMetaObject).
// TU boundary: sole body here (moc_Serial.cpp STT_FILE, 4/5 matched
// per tu-coverage.txt); the Serial signal bodies stay in
// moc_serial_object.cpp (SerialObject signals) and qt_metacall in
// moc_metacall.cpp -- merging would collide on the Serial class
// definition and need a rebrew rehome per VA (never hand-edit the
// toml). Flags: per-row -O2 -std=gnu++11 + Qt include path
// (rebrew-functions.toml 0x00268cc8, RELOC 124/124B verified).

#include <QtCore/QObject>
#include <QtCore/QString>

class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_bedMesh(QString _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 0, _a);
    }
};

// ADDRESS: FIRMWAREEXE 0x00268cc8
// SYMBOL: _ZN6Serial18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Serial::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        Serial *_t = static_cast<Serial *>(_o);
        switch (_id) {
        case 0: _t->sig_bedMesh((*reinterpret_cast< QString(*)>(_a[1]))); break;
        default: ;
        }
    }
}
