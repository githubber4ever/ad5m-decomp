// Qt 4.8.6 moc TU for ServerListener::qt_static_metacall (0x0026a5bc, 734 B)
#include <QtCore/QObject>
#include <QtCore/QString>
#include <string>

enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };

class ServerListener : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_printAction(std::string _t1);
    void sig_printSpeed(int _t1);
    void sig_M601();
    void sig_M602();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_dialogOneButtonShow(Icon_Type _t1, QString _t2);
    void sig_showMemoryList();
    void sig_fileTransferProcessUpdated(int _t1);
    void sig_changePrinterName();
    void slot_checkSendFile();
    void slot_checkHeartBeat();
};

// ADDRESS: FIRMWAREEXE 0x0026a5bc
// SYMBOL: _ZN14ServerListener18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ServerListener::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        ServerListener *_t = static_cast<ServerListener *>(_o);
        switch (_id) {
        case 0: _t->sig_cloudstartprint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 1: _t->sig_printAction((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 2: _t->sig_printSpeed((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->sig_M601(); break;
        case 4: _t->sig_M602(); break;
        case 5: _t->sig_cloudDownloadProgressClose(); break;
        case 6: _t->sig_cloudDownloadProgressShow((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 7: _t->sig_dialogOneButtonShow((*reinterpret_cast< Icon_Type(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 8: _t->sig_showMemoryList(); break;
        case 9: _t->sig_fileTransferProcessUpdated((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 10: _t->sig_changePrinterName(); break;
        case 11: _t->slot_checkSendFile(); break;
        case 12: _t->slot_checkHeartBeat(); break;
        default: ;
        }
    }
}

void ServerListener::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
void ServerListener::sig_printAction(std::string _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
void ServerListener::sig_printSpeed(int _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
void ServerListener::sig_M601() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
void ServerListener::sig_M602() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
void ServerListener::sig_cloudDownloadProgressClose() { QMetaObject::activate(this, &staticMetaObject, 5, 0); }
void ServerListener::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
void ServerListener::sig_dialogOneButtonShow(Icon_Type _t1, QString _t2) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}
void ServerListener::sig_showMemoryList() { QMetaObject::activate(this, &staticMetaObject, 8, 0); }
void ServerListener::sig_fileTransferProcessUpdated(int _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}
void ServerListener::sig_changePrinterName() { QMetaObject::activate(this, &staticMetaObject, 10, 0); }
