// Qt 4.8.6 moc_hotPlug.cpp — HotPlug::qt_static_metacall (recovered from staticMetaObject).

#include <QtCore/QObject>
#include <QtCore/QString>

enum dev_action_t {
    DEV_ACTION_ADD = 0,
    DEV_ACTION_REMOVE = 1
};

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
    void cameraNotifyEvent(dev_action_t _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 1, _a);
    }
    void slot_mountfailed();
};

// ADDRESS: FIRMWAREEXE 0x00269764
// SYMBOL: _ZN7HotPlug18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void HotPlug::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        HotPlug *_t = static_cast<HotPlug *>(_o);
        switch (_id) {
        case 0: _t->usbNotifyEvent((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< dev_action_t(*)>(_a[2])), (*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 1: _t->cameraNotifyEvent((*reinterpret_cast< dev_action_t(*)>(_a[1]))); break;
        case 2: _t->slot_mountfailed(); break;
        default: ;
        }
    }
}
