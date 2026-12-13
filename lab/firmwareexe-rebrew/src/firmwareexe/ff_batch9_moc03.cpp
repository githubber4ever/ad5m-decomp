struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    virtual ~QObject();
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

class FlashConfig : public QWidget {
public:
    void on_switchStatus_clicked();
    void printerNameChange();
    void setRegisterCode();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b54c
// SYMBOL: _ZN11FlashConfig18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026b564
// SYMBOL: _ZN11FlashConfig18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void FlashConfig::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        FlashConfig *_t = static_cast<FlashConfig *>(_o);
        switch (_id) {
        case 0: _t->on_switchStatus_clicked(); break;
        case 1: _t->printerNameChange(); break;
        case 2: _t->setRegisterCode(); break;
        default: ;
        }
    }
    (void)_a;
}
