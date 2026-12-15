// Qt 4.8.6 moc TU for FlashClient::qt_static_metacall (0x0026aa2c, 936 B)
#include <QtCore/QObject>
#include <QtCore/QString>
#include <string>

enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };
struct StatusRsp_t;

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_cloudregister_success();
    void sig_cloudregister_failed();
    void sig_cloudregister_code();
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    int sig_downloadfile(StatusRsp_t* _t1);
    void sig_printAction(std::string _t1);
    void sig_printernameorauthtokenchange();
    void sig_getShotFromFlash();
    void startPrint(QString);
    int doCmdPause();
    int doCmdResume();
    int doCmdCancel();
    int doDownloadFile(StatusRsp_t*);
    int completePrint();
    int idlePrint();
    int cancelthreadPrint();
    int setPrinterBusy();
    int setPrinterReady();
    void delaySetStatus();
};

// ADDRESS: FIRMWAREEXE 0x0026aa2c
// SYMBOL: _ZN11FlashClient18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void FlashClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        FlashClient *_t = static_cast<FlashClient *>(_o);
        switch (_id) {
        case 0: _t->sig_cloudDownloadProgressClose(); break;
        case 1: _t->sig_cloudDownloadProgressShow((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 2: _t->sig_cloudDownloadErrorDialogShow((*reinterpret_cast< Icon_Type(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 3: _t->sig_cloudregister_success(); break;
        case 4: _t->sig_cloudregister_failed(); break;
        case 5: _t->sig_cloudregister_code(); break;
        case 6: _t->sig_cloudstartprint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 7: { int _r = _t->sig_downloadfile((*reinterpret_cast< StatusRsp_t*(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 8: _t->sig_printAction((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 9: _t->sig_printernameorauthtokenchange(); break;
        case 10: _t->sig_getShotFromFlash(); break;
        case 11: _t->startPrint((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 12: { int _r = _t->doCmdPause();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 13: { int _r = _t->doCmdResume();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 14: { int _r = _t->doCmdCancel();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 15: { int _r = _t->doDownloadFile((*reinterpret_cast< StatusRsp_t*(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 16: { int _r = _t->completePrint();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 17: { int _r = _t->idlePrint();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 18: { int _r = _t->cancelthreadPrint();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 19: { int _r = _t->setPrinterBusy();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 20: { int _r = _t->setPrinterReady();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 21: _t->delaySetStatus(); break;
        default: ;
        }
    }
}

void FlashClient::sig_cloudDownloadProgressClose() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
void FlashClient::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
void FlashClient::sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
void FlashClient::sig_cloudregister_success() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
void FlashClient::sig_cloudregister_failed() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
void FlashClient::sig_cloudregister_code() { QMetaObject::activate(this, &staticMetaObject, 5, 0); }
void FlashClient::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
int FlashClient::sig_downloadfile(StatusRsp_t* _t1) {
    int _t0;
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(&_t0)), const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
    return _t0;
}
void FlashClient::sig_printAction(std::string _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
void FlashClient::sig_printernameorauthtokenchange() { QMetaObject::activate(this, &staticMetaObject, 9, 0); }
void FlashClient::sig_getShotFromFlash() { QMetaObject::activate(this, &staticMetaObject, 10, 0); }
