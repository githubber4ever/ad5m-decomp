// Qt 4.8.6 moc TU for PolarClient::qt_static_metacall (0x0026c558, 1154 B)
#include <QtCore/QObject>
#include <QtCore/QString>
#include <string>

enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };

class PolarClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_Register_success();
    void sig_start_Register(QString _t1);
    void sig_conneted_polarcloud();
    void sig_error_close_polarcloud();
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void sig_printAction(std::string _t1);
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_emitShotPic();
    void sig_reconnect();
    void polarCloudStart();
    void polarCloudStop();
    void func_emit_cloudPrint(QString);
    void file_download_completed(QString);
    void slot_connect_cloud();
    void statusUpdate();
    void cancelStatusUpdate();
    int sendPrintingStatus(QString);
    int sendPauseStatus();
    int sendCancelStatus();
    int sendResumeStatus();
    int sendCompleteStatus();
    int sendIdleStatus();
    void slot_checkNetwork();
    void emitShotPic();
    void polarPictureUpdate();
    void slot_reconnect();
};

// ADDRESS: FIRMWAREEXE 0x0026c558
// SYMBOL: _ZN11PolarClient18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PolarClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        PolarClient *_t = static_cast<PolarClient *>(_o);
        switch (_id) {
        case 0: _t->sig_Register_success(); break;
        case 1: _t->sig_start_Register((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->sig_conneted_polarcloud(); break;
        case 3: _t->sig_error_close_polarcloud(); break;
        case 4: _t->sig_cloudstartprint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 5: _t->sig_printAction((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 6: _t->sig_cloudDownloadProgressClose(); break;
        case 7: _t->sig_cloudDownloadProgressShow((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 8: _t->sig_cloudDownloadErrorDialogShow((*reinterpret_cast< Icon_Type(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 9: _t->sig_emitShotPic(); break;
        case 10: _t->sig_reconnect(); break;
        case 11: _t->polarCloudStart(); break;
        case 12: _t->polarCloudStop(); break;
        case 13: _t->func_emit_cloudPrint((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 14: _t->file_download_completed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 15: _t->slot_connect_cloud(); break;
        case 16: _t->statusUpdate(); break;
        case 17: _t->cancelStatusUpdate(); break;
        case 18: { int _r = _t->sendPrintingStatus((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 19: { int _r = _t->sendPauseStatus();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 20: { int _r = _t->sendCancelStatus();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 21: { int _r = _t->sendResumeStatus();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 22: { int _r = _t->sendCompleteStatus();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 23: { int _r = _t->sendIdleStatus();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 24: _t->slot_checkNetwork(); break;
        case 25: _t->emitShotPic(); break;
        case 26: _t->polarPictureUpdate(); break;
        case 27: _t->slot_reconnect(); break;
        default: ;
        }
    }
}

void PolarClient::sig_Register_success() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
void PolarClient::sig_start_Register(QString _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
void PolarClient::sig_conneted_polarcloud() { QMetaObject::activate(this, &staticMetaObject, 2, 0); }
void PolarClient::sig_error_close_polarcloud() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
void PolarClient::sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
void PolarClient::sig_printAction(std::string _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
void PolarClient::sig_cloudDownloadProgressClose() { QMetaObject::activate(this, &staticMetaObject, 6, 0); }
void PolarClient::sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}
void PolarClient::sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
void PolarClient::sig_emitShotPic() { QMetaObject::activate(this, &staticMetaObject, 9, 0); }
void PolarClient::sig_reconnect() { QMetaObject::activate(this, &staticMetaObject, 10, 0); }
