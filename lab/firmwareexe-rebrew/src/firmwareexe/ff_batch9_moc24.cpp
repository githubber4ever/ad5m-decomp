// TU layout: moc_customTemp.cpp (original FILE symbol) - the
// qt_static_metacall dispatch for CustomTemp only (-O2, same flags as
// the moc_meta_object/moc_metacall TUs). Companions: metaObject
// 0x0026cd04 in moc_meta_object.cpp, qt_metacall 0x0026ce28 in
// moc_metacall.cpp. The unanchored qt_metacall body below duplicates
// that VA but is load-bearing: without a caller in this TU, -O2
// partial inlining no longer emits the .part.0 clone at 0x0026cd18
// (verified: removal turns 0x0026cdc8 into a 176B SIZE_MISMATCH).

struct QMetaObject {
    // Qt 4.8.6 QMetaObject is 16B in stock (every
    // _ZN<Class>16staticMetaObjectE in firmwareExe .symtab is OBJECT
    // 16 .rodata: superdata, stringdata, data, extraData). Canonical
    // stub per moc_metacall.cpp / moc_serial_object.cpp; an empty
    // stub would type staticMetaObject as 1B and misstate its size.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    void *extraData;
    enum Call { InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
                ResetProperty = 3, QueryPropertyDesignable = 4,
                QueryPropertyScriptable = 5, QueryPropertyStored = 6,
                QueryPropertyEditable = 7, QueryPropertyUser = 8 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock slot order (_ZTV10CustomTemp @0x3df5d0 264B: slot0
    // metaObject 0x26cd04, slot1 qt_metacast 0x26cd0c, slot2
    // qt_metacall 0x26ce28, slot3 D1 0x17d964, slot4 D0 0x17db0c):
    // metaObject/qt_metacast precede qt_metacall; no dtor here so
    // this TU emits no D1/D0 and qt_metacall dispatch is unaffected.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Stock chain QObject <- QWidget <- QDialog (_ZTI7QDialog @0x6a17f0
// base _ZTI7QWidget @0x6a1188; CustomTemp _ZTI @0x3df5c0 base
// _ZTI7QDialog), matching ff_batch9_moc02..moc21 siblings and
// moc_metacall.cpp. Stub bases add no data members at the offsets
// used here, so codegen is unchanged.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class CustomTemp : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    inline void sig_sendValue(int _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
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
    void on_cancel_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cd18
// SYMBOL: _ZN10CustomTemp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026cdc8
// SYMBOL: _ZN10CustomTemp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CustomTemp::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CustomTemp *_t = static_cast<CustomTemp *>(_o);
        switch (_id) {
        case 0: _t->sig_sendValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->on_decrease_clicked(); break;
        case 2: _t->on_increase_clicked(); break;
        case 3: _t->on_ok_clicked(); break;
        case 4: _t->on_number0_clicked(); break;
        case 5: _t->on_number1_clicked(); break;
        case 6: _t->on_number2_clicked(); break;
        case 7: _t->on_number3_clicked(); break;
        case 8: _t->on_number4_clicked(); break;
        case 9: _t->on_number5_clicked(); break;
        case 10: _t->on_number6_clicked(); break;
        case 11: _t->on_number7_clicked(); break;
        case 12: _t->on_number8_clicked(); break;
        case 13: _t->on_number9_clicked(); break;
        case 14: _t->on_numberDelete_clicked(); break;
        case 15: _t->on_numberClear_clicked(); break;
        case 16: _t->on_cancel_clicked(); break;
        case 17: _t->on_numberClear_pressed(); break;
        case 18: _t->on_numberClear_released(); break;
        default: ;
        }
    }
}
int CustomTemp::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19) qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    }
    return _id;
}
