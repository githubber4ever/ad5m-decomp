class QObject {};
struct QMetaObject {
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QString {
public:
    void *d;
    QString(const QString &);
    ~QString();
};
enum dev_action_t { DEV_ACTION_0 = 0 };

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

// ADDRESS: FIRMWAREEXE 0x00268dd0
void SerialObject::sendPrintPersent(float _t1, bool _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268dfc
void SerialObject::showSerialError(QString _t1, QString _t2, bool _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268e28
void SerialObject::printCancel()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e38
void SerialObject::printStartSendGcode()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e48
void SerialObject::printGcodeLoaded()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e58
void SerialObject::printCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e68
void SerialObject::printHappendError()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e78
void SerialObject::printPause()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e88
void SerialObject::printPauseFinish()
{
    QMetaObject::activate(this, &staticMetaObject, 8, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268e98
void SerialObject::printResume()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268ea8
void SerialObject::printResumeFinish(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268ed0
void SerialObject::printRightExtruder()
{
    QMetaObject::activate(this, &staticMetaObject, 11, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268ee0
void SerialObject::printLeftExtruder()
{
    QMetaObject::activate(this, &staticMetaObject, 12, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268ef0
void SerialObject::printRealLayer(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f14
void SerialObject::printRealSpeed(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f38
void SerialObject::bedMeshInfo(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f58
void SerialObject::filamentTotal(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268f7c
void SerialObject::powerOff()
{
    QMetaObject::activate(this, &staticMetaObject, 17, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268f8c
void SerialObject::getPaValue(QString _t1, QString _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 18, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269598
void SerialObject::coolLeftFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 19, _a);
}

// ADDRESS: FIRMWAREEXE 0x002695bc
void SerialObject::coolRightFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 20, _a);
}

// ADDRESS: FIRMWAREEXE 0x002695e0
void SerialObject::chamberFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 21, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269604
void SerialObject::clearFanValue(float _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 22, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269628
void SerialObject::sigApiResponse(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 23, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269648
void SerialObject::sigQueryResponse(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 24, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269668
void SerialObject::readM25()
{
    QMetaObject::activate(this, &staticMetaObject, 25, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269678
void SerialObject::sigDelayCmd(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 26, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269698
void SerialObject::openRecoveryProgressDialog(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 27, _a);
}

// ADDRESS: FIRMWAREEXE 0x002696bc
void SerialObject::closeRecoveryProgressDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 28, 0);
}
