// moc TU for FlashConfig (2 rows: 0x0026b54c .part.0 + 0x0026b564, -O2).
// Original moc_FlashConfig.cpp cluster in firmwareExe .symtab is contiguous:
// metaObject 0x0026b538, qt_static_metacall(.part.0) 0x0026b54c/0x0026b564,
// qt_metacast 0x0026b56c, qt_metacall 0x0026b598. The first and third are
// owned by moc_meta_object.cpp/moc_metacast.cpp; this TU owns only the
// static_metacall pair, which is why its second definition below is the
// 8B cold-split tail. FlashConfig ordinary methods live in
// ff_batch11_dialogs.cpp, dtors in ff_batch7_dtors.cpp/ff_batch9_qwidget_thunks.cpp.
// TU boundary (consolidation review): generated moc TU, already
// class-owned. Verified contiguous in firmwareExe .symtab
// (nm -S): metaObject 0x26b538 (0x14 B), qt_static_metacall.part.0
// 0x26b54c (0x18 B, local), qt_static_metacall 0x26b564 (8 B),
// qt_metacast 0x26b56c (0x2c B), qt_metacall 0x26b598 (0x26 B),
// all moc_flashConfig.cpp; this TU owns only the static_metacall
// pair + unanchored qt_metacall bridge (tracked in
// moc_metacall.cpp). Both rows share one -O2 flag set; rejoining
// metaObject/qt_metacast/qt_metacall needs rebinding those file=
// entries in rebrew-functions.toml (outside writable scope).
#include <stdint.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/ff_batch9_moc10.cpp);
// stub fallback below preserves RELOC/EXACT matches under the default
// no-Qt cflags recorded in rebrew-functions.toml. Real Q_OBJECT
// declares metaObject/qt_metacast/qt_metacall in stock slot order on
// QObject/QWidget, so the stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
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
#endif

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
