// TU layout: moc_nimManager.cpp (original FILE symbol) - the
// qt_static_metacall dispatch for NimManager only (-O2
// -ffunction-sections, same flags as moc_meta_object/moc_metacall).
// Companions stay in their moc TUs: metaObject 0x00271e24 in
// moc_meta_object.cpp, qt_metacall 0x00272040 and qt_metacast in
// moc_metacall.cpp/moc_metacast.cpp; nimManager.cpp bodies live in
// nim_manager.cpp/ff_batch10_net_cloud.cpp. Do not fold them in here.

#include <stdint.h>
#include <stddef.h>
#include <string>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QObject {
public:
    void *d_ptr;
    virtual ~QObject();
};

class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // Signal names/indices per moc_ui_signals.cpp (sigNimConnected
    // _ZN10NimManager15sigNimConnectedEv ... sigUpdateMsg index 6;
    // sigNimRecvMsg(std::string) defined in ff_batch7_moc.cpp).
    inline void sigNimConnected() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
    inline void sigNimLoginFailed() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
    inline void sigNimRecvMsg(std::string _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 2, _a);
    }
    inline void sigLogoutPre() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
    inline void sigLogouted() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
    inline void sigNimDisconnected() { QMetaObject::activate(this, &staticMetaObject, 5, 0); }
    inline void sigUpdateMsg() { QMetaObject::activate(this, &staticMetaObject, 6, 0); }
    void delayLogin();
    void nimCleanup();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271e38
// SYMBOL: _ZN10NimManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NimManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NimManager *_t = static_cast<NimManager *>(_o);
        switch (_id) {
        case 0: _t->sigNimConnected(); break;
        case 1: _t->sigNimLoginFailed(); break;
        case 2: _t->sigNimRecvMsg((*reinterpret_cast<std::string(*)>(_a[1]))); break;
        case 3: _t->sigLogoutPre(); break;
        case 4: _t->sigLogouted(); break;
        case 5: _t->sigNimDisconnected(); break;
        case 6: _t->sigUpdateMsg(); break;
        case 7: _t->delayLogin(); break;
        case 8: _t->nimCleanup(); break;
        default: ;
        }
    }
}
