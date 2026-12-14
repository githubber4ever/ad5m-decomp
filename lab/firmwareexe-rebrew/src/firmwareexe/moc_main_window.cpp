// TU boundary (consolidation review): class-owned moc signal-emitter TU
// for MainWindow only, -O2 per rebrew-functions.toml, VA-contiguous
// 0x002666b4..0x0026685c (18 signal indices 0..17). Already consolidated;
// do not merge with the other MainWindow moc units (metaObject in
// moc_meta_object.cpp @0x002666a0, qt_metacall in moc_metacall.cpp) or
// with main_window.cpp app bodies -- they are separate generated moc
// TUs with per-TU stub layouts, and a body move needs a rebrew rebind
// with binary+toolchain (rebrew source rehome).

class QObject;
struct QMetaObject {
    // Stock _ZN10MainWindow16staticMetaObjectE @0x3d2c20, 16B (.rodata):
    // {superdata, stringdata, data, extraData}. Verified against
    // qt_meta_stringdata_MainWindow @0x3d2c30 / qt_meta_data_MainWindow
    // @0x3d3c0c (149 methods, 18 signals): superdata word 0x6a1260 =
    // _ZN11QMainWindow16staticMetaObjectE, stringdata @0x3d2c30,
    // data @0x3d3c0c, extraData @0x3d4908 (8B HIDDEN).
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata; // Qt 4.8.6 qobjectdefs.h:472 const void *extradata
    // Real Qt 4.8.6 qobjectdefs.h Call (10 values; cf.
    // ff_batch9_moc19.cpp stub). Only InvokeMetaMethod (=0) is
    // compared in stock qt_metacall, so expanding is codegen-neutral.
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock slot order (_ZTV10MainWindow @0x3d4808 funcslots 0..4 =
    // D1, D0, metaObject, qt_metacast, qt_metacall; Qt 4.8.6
    // qobject.h). d_ptr at +0x04 (QObject 8B on
    // ARM32: vptr + QScopedPointer<QObjectData>, qobject.h:320) per
    // moc_meta_object.cpp/moc_serial_object.cpp stubs; signal bodies
    // below call only QMetaObject::activate, so codegen is unchanged.
    virtual ~QObject();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    void *d_ptr; // +0x04
};
// True Qt chain per _ZTI10MainWindow @0x3d47fc base word 0x6a12f8 =
// _ZTI11QMainWindow and staticMetaObject superdata 0x6a1260 =
// _ZN11QMainWindow16staticMetaObjectE (.bss, 16B, R_ARM_COPY from
// libQtCore; QMainWindow:QWidget:QObject): the former
// `MainWindow : public QObject` contradicted both. Empty
// intermediates add no members/virtuals, so signal-body codegen
// (activate-only) is unchanged -- same pattern as
// moc_meta_object.cpp / moc_metacall.cpp.
class QWidget : public QObject {
};
class QMainWindow : public QWidget {
};
// Local QString stub, deliberately NOT real Qt 4.8.6 header: real
// QString is 4B (single Data* d in qstring.h), same size as this
// stub, but including <QtCore/qstring.h> drags inline code into
// this TU; pinned cflags here have no guards exercised, and every
// function in this TU is RELOC (activate-only, 3 relocs each).
// Swapping risks extra inline instantiation changing 16B bodies.
// Upgrade path: replace stub with #include <QtCore/QString> and
// verify all functions stay RELOC under rebrew test --all. Until
// then stub keeps mangling identical (7QString by value).
class QString {
public:
    void *d;
    QString(const QString &);
    ~QString();
};
// Canonical enumerators (ff_batch11_mainwindow.cpp dev_action_t);
// third value 2 evidenced by HotPlug emit immediates in
// ff_batch11_print_wifi.cpp (usbNotifyEvent movs r2,#2); stock
// name for 2 unattested, kept neutral. Unused here; codegen-neutral.
enum dev_action_t { DEV_ADD = 0, DEV_REMOVE = 1, DEV_ACTION_2 = 2 };

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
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
// SYMBOL: _ZN10MainWindow18emitShowLcdProtectEv
void MainWindow::emitShowLcdProtect()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x002666c4
// SYMBOL: _ZN10MainWindow14emitMemInfoMinEv
void MainWindow::emitMemInfoMin()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x002666d4
// SYMBOL: _ZN10MainWindow16emitDebugMemInfoEi
void MainWindow::emitDebugMemInfo(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x002666f8
// SYMBOL: _ZN10MainWindow19sig_updateLedStatusEv
void MainWindow::sig_updateLedStatus()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266708
// SYMBOL: _ZN10MainWindow20sig_errorCancelPrintEv
void MainWindow::sig_errorCancelPrint()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266718
// SYMBOL: _ZN10MainWindow14sig_usbUnmountEv
void MainWindow::sig_usbUnmount()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266728
// SYMBOL: _ZN10MainWindow18sig_insertEthernetEv
void MainWindow::sig_insertEthernet()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266738
// SYMBOL: _ZN10MainWindow22sig_startUpConnectWifiEv
void MainWindow::sig_startUpConnectWifi()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x00266748
// SYMBOL: _ZN10MainWindow14ethNotifyEventE7QString12dev_action_t
void MainWindow::ethNotifyEvent(QString _t1, dev_action_t _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026676c
// SYMBOL: _ZN10MainWindow12sig_showHomeEv
void MainWindow::sig_showHome()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026677c
// SYMBOL: _ZN10MainWindow14guiderTranlateEv
void MainWindow::guiderTranlate()
{
    QMetaObject::activate(this, &staticMetaObject, 10, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026678c
// SYMBOL: _ZN10MainWindow16emitReadyKlipperEv
void MainWindow::emitReadyKlipper()
{
    QMetaObject::activate(this, &staticMetaObject, 11, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026679c
// SYMBOL: _ZN10MainWindow16emitErrorKlipperE7QString
void MainWindow::emitErrorKlipper(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}

// ADDRESS: FIRMWAREEXE 0x002667bc
// SYMBOL: _ZN10MainWindow19emitOpenCameraErrorEv
void MainWindow::emitOpenCameraError()
{
    QMetaObject::activate(this, &staticMetaObject, 13, 0);
}

// ADDRESS: FIRMWAREEXE 0x002667cc
// SYMBOL: _ZN10MainWindow20emitFacadeOpenFinishEb
void MainWindow::emitFacadeOpenFinish(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// ADDRESS: FIRMWAREEXE 0x002667f4
// SYMBOL: _ZN10MainWindow19sigCameraOpFinishedEbb
void MainWindow::sigCameraOpFinished(bool _t1, bool _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// ADDRESS: FIRMWAREEXE 0x00266824
// SYMBOL: _ZN10MainWindow17emitEndUncompressE7QStringbbb
void MainWindow::emitEndUncompress(QString _t1, bool _t2, bool _t3, bool _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026685c
// SYMBOL: _ZN10MainWindow27emitUncompressFinishedPrintE7QStringbbi
void MainWindow::emitUncompressFinishedPrint(QString _t1, bool _t2, bool _t3, int _t4)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}
