class QObject {};
struct QMetaObject {
    // Stock _ZN10MainWindow16staticMetaObjectE @0x3d2c20, 16B (.rodata):
    // {superdata, stringdata, data, extraData}.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    void *extraData;
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QString {
public:
    void *d;
    QString(const QString &);
    ~QString();
};
enum dev_action_t { DEV_ACTION_0 = 0 };

class MainWindow : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void emitShowLcdProtect();
    void emitMemInfoMin();
    void emitDebugMemInfo(int _t1);
    void sig_updateLedStatus();
    void sig_errorCancelPrint();
    void sig_usbUnmount();
    void sig_insertEthernet();
    void sig_startUpConnectWifi();
    void ethNotifyEvent(QString _t1, dev_action_t _t2);
    void sig_showHome();
    void guiderTranlate();
    void emitReadyKlipper();
    void emitErrorKlipper(QString _t1);
    void emitOpenCameraError();
    void emitFacadeOpenFinish(bool _t1);
    void sigCameraOpFinished(bool _t1, bool _t2);
    void emitEndUncompress(QString _t1, bool _t2, bool _t3, bool _t4);
    void emitUncompressFinishedPrint(QString _t1, bool _t2, bool _t3, int _t4);
};

// ADDRESS: FIRMWAREEXE 0x002666b4
void MainWindow::emitShowLcdProtect()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x002666c4
void MainWindow::emitMemInfoMin()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x002666d4
void MainWindow::emitDebugMemInfo(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x002666f8
void MainWindow::sig_updateLedStatus()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266708
void MainWindow::sig_errorCancelPrint()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266718
void MainWindow::sig_usbUnmount()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266728
void MainWindow::sig_insertEthernet()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266738
void MainWindow::sig_startUpConnectWifi()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266748
void MainWindow::ethNotifyEvent(QString _t1, dev_action_t _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026676c
void MainWindow::sig_showHome()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026677c
void MainWindow::guiderTranlate()
{
    QMetaObject::activate(this, &staticMetaObject, 10, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026678c
void MainWindow::emitReadyKlipper()
{
    QMetaObject::activate(this, &staticMetaObject, 11, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026679c
void MainWindow::emitErrorKlipper(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}

// ADDRESS: FIRMWAREEXE 0x002667bc
void MainWindow::emitOpenCameraError()
{
    QMetaObject::activate(this, &staticMetaObject, 13, 0);
}

// ADDRESS: FIRMWAREEXE 0x002667cc
void MainWindow::emitFacadeOpenFinish(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// ADDRESS: FIRMWAREEXE 0x002667f4
void MainWindow::sigCameraOpFinished(bool _t1, bool _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// ADDRESS: FIRMWAREEXE 0x00266824
void MainWindow::emitEndUncompress(QString _t1, bool _t2, bool _t3, bool _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026685c
void MainWindow::emitUncompressFinishedPrint(QString _t1, bool _t2, bool _t3, int _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}
