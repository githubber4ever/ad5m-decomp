// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_free_funcs.cpp); stub fallback
// preserves RELOC matches under the default no-Qt cflags recorded in
// rebrew-functions.toml. Real QString is a single Data* (4B, ARM32),
// matching the stub layout.
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#else
class QObject;
// Stock QMetaObject is 16B (4 words), .rodata sec15: verified vs
// firmwareExe .symtab/.rodata dump: _ZN12SerialObject16staticMetaObjectE
// @0x3d7bc0 OBJECT 16 = {0x6a14b8, 0x3d7bd0, 0x3d7f18, 0x3d8250}
// (superdata _ZN7QObject16staticMetaObjectE @0x6a14b8 OBJECT 16 .bss,
// stringdata _ZL31qt_meta_stringdata_SerialObject @0x3d7bd0 OBJECT 840,
// data _ZL25qt_meta_data_SerialObject @0x3d7f18 OBJECT 740,
// extraData _ZN12SerialObject25staticMetaObjectExtraDataE @0x3d8250
// OBJECT 8). qt_meta_data header words @0x3d7f18: [6,0,0,0,34,14,...]
// = revision 6, 34 methods, first-signal-param word 14, 29 signals
// (indices 0..28 below in declaration order; slots 29..33 elsewhere).
// Typed fields per canonical stubs (moc_metacall.cpp/moc_metacast.cpp/
// ff_batch9_dtors_extra.cpp); former const void* spellings misstated
// stringdata/data types vs every other TU though size/layout matched.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    void *extraData;
    // Qt 4.8.6 qobjectdefs.h Call enum (10 values); stock
    // moc_metacall switch only uses 0 (InvokeMetaMethod here).
    enum Call { InvokeMetaMethod, ReadProperty, WriteProperty,
                ResetProperty, QueryPropertyDesignable,
                QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
// Canonical moc stub per moc_meta_object.cpp/moc_metacast.cpp:
// stock slot order metaObject/qt_metacast/qt_metacall/D1/D0 with
// d_ptr at +0x04 (QObject 8B on ARM32), typed QObjectData* per
// moc_meta_object.cpp (was void*, same 4B slot). Signal bodies
// below only pass `this` to QMetaObject::activate, so no member
// offset in this TU changes; the empty stub previously made
// SerialObject 1B.
// Tail slots event/eventFilter/timerEvent/childEvent/customEvent/
// connectNotify/disconnectNotify per _ZTV12SerialObject @0x3d8218
// OBJECT 56 .rodata slots 7..13 (QObject UND @0x317e4/0x313c4/
// 0x2f490/0x2f04c/0x2f728/0x2fe9c/0x31cc8): the former 5-slot stub
// truncated the vtable; virtuals add no data members (still 8B),
// so signal-body codegen is unchanged.
class QEvent;
class QTimerEvent;
class QChildEvent;
class QObjectData;
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    QObjectData *d_ptr; // +0x04
};
class QString {
public:
    // Canonical moc stub per moc_metacast.cpp: Data* d (4B ARM32);
    // was void* d. Signal bodies only take &arg (no d access), so
    // codegen unchanged; type makes pass-by-value ABI explicit.
    struct Data {
        int ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1]; // Qt 4.8.6 qstring.h Data tail; sizeof(Data)==20 matches _ZN7QString11shared_nullE OBJECT 20
    };
    Data *d; // +0x00 (4B)
    QString(const QString &);
    ~QString();
};
#endif
// Canonical enumerators (moc_main_window.cpp:55, ff_batch11_mainwindow.cpp:87);
// DEV_ACTION_0 placeholder had no binary evidence and is unused here.
// Fallback-stub QString::Data above carries upstream's trailing
// `ushort array[1]` (Qt 4.8.6 qstring.h Data tail; sizeof==20 per
// _ZN7QString11shared_nullE): signal bodies here only take &arg,
// never touch Data layout, so the tail is codegen-neutral here.
// TU boundary (consolidation review): moc_SerialObject TU, 29 rows
// -O2 (rebrew-functions.toml), signal bodies 0x00268dd0..0x002696bc
// in strict VA order (header comment: 34 methods, signals 0..28).
// Already the clean moc home for SerialObject: keep moc_* separate
// from serialobject.cpp bodies; do not merge -O0 TUs here.
// Body sections: print lifecycle, fan values, api/query responses,
// and recovery dialog, in strict VA order; all bodies stay moc-only.
enum dev_action_t { DEV_ADD = 0, DEV_REMOVE = 1 };

class SerialObject : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sendPrintPersent(float _t1, bool _t2);
    void showSerialError(QString _t1, QString _t2, bool _t3);
    void printCancel();
    void printStartSendGcode();
    void printGcodeLoaded();
    void printCompleted();
    void printHappendError();
    void printPause();
    void printPauseFinish();
    void printResume();
    void printResumeFinish(bool _t1);
    void printRightExtruder();
    void printLeftExtruder();
    void printRealLayer(int _t1);
    void printRealSpeed(int _t1);
    void bedMeshInfo(QString _t1);
    void filamentTotal(float _t1);
    void powerOff();
    void getPaValue(QString _t1, QString _t2);
    void coolLeftFanValue(float _t1);
    void coolRightFanValue(float _t1);
    void chamberFanValue(float _t1);
    void clearFanValue(float _t1);
    void sigApiResponse(QString _t1);
    void sigQueryResponse(QString _t1);
    void readM25();
    void sigDelayCmd(QString _t1);
    void openRecoveryProgressDialog(int _t1);
    void closeRecoveryProgressDialog();
};

// Body sections (grouped by family, VA order): print lifecycle
// 0x00268dd0..0x00268f8c, fan values 0x00269598..0x00269604,
// api/query/readM25 0x00269628..0x00269678, recovery dialog
// 0x00269698..0x002696bc.
// --- Print lifecycle (0x00268dd0..0x00268f8c) ---
// ADDRESS: FIRMWAREEXE 0x00268dd0
// SYMBOL: _ZN12SerialObject16sendPrintPersentEfb
void SerialObject::sendPrintPersent(float _t1, bool _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268dfc
// SYMBOL: _ZN12SerialObject15showSerialErrorE7QStringS0_b
void SerialObject::showSerialError(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268e28
// SYMBOL: _ZN12SerialObject11printCancelEv
void SerialObject::printCancel()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e38
// SYMBOL: _ZN12SerialObject19printStartSendGcodeEv
void SerialObject::printStartSendGcode()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e48
// SYMBOL: _ZN12SerialObject16printGcodeLoadedEv
void SerialObject::printGcodeLoaded()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e58
// SYMBOL: _ZN12SerialObject14printCompletedEv
void SerialObject::printCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e68
// SYMBOL: _ZN12SerialObject17printHappendErrorEv
void SerialObject::printHappendError()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e78
// SYMBOL: _ZN12SerialObject10printPauseEv
void SerialObject::printPause()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e88
// SYMBOL: _ZN12SerialObject16printPauseFinishEv
void SerialObject::printPauseFinish()
{
    QMetaObject::activate(this, &staticMetaObject, 8, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e98
// SYMBOL: _ZN12SerialObject11printResumeEv
void SerialObject::printResume()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268ea8
// SYMBOL: _ZN12SerialObject17printResumeFinishEb
void SerialObject::printResumeFinish(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268ed0
// SYMBOL: _ZN12SerialObject18printRightExtruderEv
void SerialObject::printRightExtruder()
{
    QMetaObject::activate(this, &staticMetaObject, 11, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268ee0
// SYMBOL: _ZN12SerialObject17printLeftExtruderEv
void SerialObject::printLeftExtruder()
{
    QMetaObject::activate(this, &staticMetaObject, 12, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268ef0
// SYMBOL: _ZN12SerialObject14printRealLayerEi
void SerialObject::printRealLayer(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f14
// SYMBOL: _ZN12SerialObject14printRealSpeedEi
void SerialObject::printRealSpeed(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f38
// SYMBOL: _ZN12SerialObject11bedMeshInfoE7QString
void SerialObject::bedMeshInfo(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f58
// SYMBOL: _ZN12SerialObject13filamentTotalEf
void SerialObject::filamentTotal(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f7c
// SYMBOL: _ZN12SerialObject8powerOffEv
void SerialObject::powerOff()
{
    QMetaObject::activate(this, &staticMetaObject, 17, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268f8c
// SYMBOL: _ZN12SerialObject10getPaValueE7QStringS0_
void SerialObject::getPaValue(QString _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// --- Fan values (0x00269598..0x00269604) ---
// ADDRESS: FIRMWAREEXE 0x00269598
// SYMBOL: _ZN12SerialObject16coolLeftFanValueEf
void SerialObject::coolLeftFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 19, _a);
}

// ADDRESS: FIRMWAREEXE 0x002695bc
// SYMBOL: _ZN12SerialObject17coolRightFanValueEf
void SerialObject::coolRightFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 20, _a);
}

// ADDRESS: FIRMWAREEXE 0x002695e0
// SYMBOL: _ZN12SerialObject15chamberFanValueEf
void SerialObject::chamberFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 21, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269604
// SYMBOL: _ZN12SerialObject13clearFanValueEf
void SerialObject::clearFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 22, _a);
}

// --- Api/query/readM25 (0x00269628..0x00269678) ---
// ADDRESS: FIRMWAREEXE 0x00269628
// SYMBOL: _ZN12SerialObject14sigApiResponseE7QString
void SerialObject::sigApiResponse(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 23, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269648
// SYMBOL: _ZN12SerialObject16sigQueryResponseE7QString
void SerialObject::sigQueryResponse(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 24, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269668
// SYMBOL: _ZN12SerialObject7readM25Ev
void SerialObject::readM25()
{
    QMetaObject::activate(this, &staticMetaObject, 25, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269678
// SYMBOL: _ZN12SerialObject11sigDelayCmdE7QString
void SerialObject::sigDelayCmd(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 26, _a);
}

// --- Recovery dialog (0x00269698..0x002696bc) ---
// ADDRESS: FIRMWAREEXE 0x00269698
// SYMBOL: _ZN12SerialObject26openRecoveryProgressDialogEi
void SerialObject::openRecoveryProgressDialog(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 27, _a);
}

// ADDRESS: FIRMWAREEXE 0x002696bc
// SYMBOL: _ZN12SerialObject27closeRecoveryProgressDialogEv
void SerialObject::closeRecoveryProgressDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 28, 0);
}
