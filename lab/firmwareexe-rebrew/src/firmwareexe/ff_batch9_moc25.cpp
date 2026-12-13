// TU layout: moc_SetTempDialog qt_static_metacall (0x0026b120/0x0026b1d4).
// Sibling SetTempDialog::qt_metacall (0x0026b234) lives in moc_metacall.cpp;
// keep moc unit separate from qt_metacall dispatch unit per moc layout.

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class SetTempDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    inline void sig_sendValue(int _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_cancel_clicked();
    void on_stop_clicked();
    void on_number0_clicked();
    void on_number1_clicked();
    void on_number2_clicked();
    void on_number3_clicked();
    void on_number4_clicked();
    void on_number5_clicked();
    void on_number6_clicked();
    void on_number7_clicked();
    void on_number8_clicked();
    void on_number9_clicked();
    void on_numberDelete_clicked();
    void on_numberClear_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b120
// SYMBOL: _ZN13SetTempDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b1d4
// SYMBOL: _ZN13SetTempDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SetTempDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SetTempDialog *_t = static_cast<SetTempDialog *>(_o);
        switch (_id) {
        case 0: _t->sig_sendValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->on_decrease_clicked(); break;
        case 2: _t->on_increase_clicked(); break;
        case 3: _t->on_ok_clicked(); break;
        case 4: _t->on_cancel_clicked(); break;
        case 5: _t->on_stop_clicked(); break;
        case 6: _t->on_number0_clicked(); break;
        case 7: _t->on_number1_clicked(); break;
        case 8: _t->on_number2_clicked(); break;
        case 9: _t->on_number3_clicked(); break;
        case 10: _t->on_number4_clicked(); break;
        case 11: _t->on_number5_clicked(); break;
        case 12: _t->on_number6_clicked(); break;
        case 13: _t->on_number7_clicked(); break;
        case 14: _t->on_number8_clicked(); break;
        case 15: _t->on_number9_clicked(); break;
        case 16: _t->on_numberDelete_clicked(); break;
        case 17: _t->on_numberClear_clicked(); break;
        case 18: _t->on_numberClear_pressed(); break;
        case 19: _t->on_numberClear_released(); break;
        default: ;
        }
    }
}
