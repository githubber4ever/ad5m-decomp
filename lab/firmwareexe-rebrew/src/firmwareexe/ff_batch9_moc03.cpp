#include <stdint.h>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Binary staticMetaObject objects are 16B .rodata (e.g.
    // _ZN11FlashConfig16staticMetaObjectE @0x3dc000 sz16:
    // {superdata, stringdata, data, extradata}). This TU only
    // passes QMetaObject* around, so pad to the true size to
    // keep any future sizeof/array use honest; codegen-neutral.
    void *superdata;
    const char *stringdata;
    const uint32_t *data;
    void *extradata;
};

// Stock Qt 4.8.6 QObject virtual order (_ZTV11FlashConfig @0x3dc0f8,
// 252B .rodata; _ZTV13ConfirmDialog @0x3d8658 same layout):
// [offset, _ZTI, metaObject, qt_metacast, qt_metacall, D1, D0, ...].
// Declaring only qt_metacall put it in slot 0 (after implicit D1/D0)
// instead of slot 2 after metaObject/qt_metacast.
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// _ZTI11FlashConfig @0x3dc0e8: base _ZTI7QWidget (binary TI;
// cf. ff_batch11_dialogs.cpp FlashConfig:public QWidget,
// Ui::FlashConfig* ui@+0x14). Was QDialog here; QDialog/QWidget
// stubs both size 0x14, so slot offsets and codegen are unchanged.
class FlashConfig : public QWidget {
public:
    void on_switchStatus_clicked();
    void printerNameChange();
    void setRegisterCode();
    static const QMetaObject staticMetaObject; // 16B .rodata @0x3dc000
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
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
int FlashConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
