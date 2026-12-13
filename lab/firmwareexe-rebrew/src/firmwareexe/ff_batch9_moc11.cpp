struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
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

class GuiderQrencode : public QWidget { // _ZTI14GuiderQrencode base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    // _ZN14GuiderQrencode16staticMetaObjectE: OBJECT GLOBAL sec 15
    // (.rodata), size 16 @0x3e6a48; superdata QWidget (0x6a1820),
    // stringdata qt_meta_stringdata_GuiderQrencode (109B @0x3e6a58),
    // data qt_meta_data_GuiderQrencode (160B @0x3e6ac8, 5 methods:
    // on_back/on_out/on_Next/on_drop/on_refresh_clicked, matching
    // qt_static_metacall cases 0-4 below). Declaration only: moc11
    // defines qt_static_metacall/qt_metacall, not the moc table.
    static const QMetaObject staticMetaObject;
    void on_back_clicked();
    void on_out_clicked();
    void on_Next_clicked();
    void on_drop_clicked();
    void on_refresh_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ================================================================ 
// GuiderQrencode moc (0x00271b14-0x00271b6c, 2 functions)
// ================================================================ 

// Original TU moc_guiderQrencode.cpp (STT_FILE): qt_static_metacall
// (.part.0 @0x00271b14 RELOC + full @0x00271b38 EXACT) is this TU;
// qt_metacall (@0x00271b6c) is bound in moc_metacall.cpp and calls
// the .part.0 body. Kept separate: rebrew bindings are per-VA.
// ADDRESS: FIRMWAREEXE 0x00271b14
// SYMBOL: _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x00271b38
// SYMBOL: _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderQrencode::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderQrencode *_t = static_cast<GuiderQrencode *>(_o);
        switch (_id) {
        case 0: _t->on_back_clicked(); break;
        case 1: _t->on_out_clicked(); break;
        case 2: _t->on_Next_clicked(); break;
        case 3: _t->on_drop_clicked(); break;
        case 4: _t->on_refresh_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int GuiderQrencode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    return _id;
}
