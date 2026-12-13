// TU layout: moc_home.cpp (-O2 Qt moc TU for class Home).
// qt_static_metacall bodies (part.0 0x00267988, full 0x002679dc) in VA
// order; qt_metacall bridge below is unregistered here (registered
// VA 0x00267a18 lives in moc_metacall.cpp).
// TU ownership: moc_home.cpp -- generated moc TU for class Home only
// (-O2 Qt moc; registered VAs 0x00267988 .part.0 + 0x002679dc full).
// Keep separated from Home app bodies and from the all-classes
// qt_metacall TU (moc_metacall.cpp): moc/app stub vtables differ.
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};
// Real chain (Qt 4.8.6): _ZTI4Home base == _ZTI7QDialog (0x006a17f0, COPY);
// _ZTV4Home (264B) slots after header: metaObject, qt_metacast,
// qt_metacall, D1, D0, ... Stub previously skipped QWidget, putting
// Home::qt_metacall in slot 0 instead of slot 2 (from vptr).
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};
class QWidget : public QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class Home : public QDialog {
public:
    void getTemperature();
    void doTranslationLabel();
    void on_info_clicked();
    void on_back_clicked();
    void on_led_clicked();
    void on_infoAdm_clicked();
    void on_platform_clicked();
    void on_extruderL_clicked();
    void getTempValue(int);
    void on_platformAdm_clicked();
    void on_extruderAdm_clicked();
    void on_fileList_clicked();
    void on_remove_clicked();
    void on_ossInfo_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00267988
// SYMBOL: _ZN4Home18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x002679dc
// SYMBOL: _ZN4Home18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Home::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Home *_t = static_cast<Home *>(_o);
        switch (_id) {
        case 0: _t->getTemperature(); break;
        case 1: _t->doTranslationLabel(); break;
        case 2: _t->on_info_clicked(); break;
        case 3: _t->on_back_clicked(); break;
        case 4: _t->on_led_clicked(); break;
        case 5: _t->on_infoAdm_clicked(); break;
        case 6: _t->on_platform_clicked(); break;
        case 7: _t->on_extruderL_clicked(); break;
        case 8: _t->getTempValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->on_platformAdm_clicked(); break;
        case 10: _t->on_extruderAdm_clicked(); break;
        case 11: _t->on_fileList_clicked(); break;
        case 12: _t->on_remove_clicked(); break;
        case 13: _t->on_ossInfo_clicked(); break;
        default: ;
        }
    }
}
// Registered Home::qt_metacall VA 0x00267a18 lives in moc_metacall.cpp
// (all-classes qt_metacall TU); this definition is the moc_<class> bridge
// called via qt_static_metacall above. Do not add an ADDRESS for it here.
// Caller in its own section: keeps .part.0/wrapper clones adjacent in
// .text (stock distance), so the wrapper branch offset stays EXACT.
__attribute__((section(".text.caller"))) int Home::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14) qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}
