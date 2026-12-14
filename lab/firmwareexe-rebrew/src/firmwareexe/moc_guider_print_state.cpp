// moc_guiderPrintState.cpp: GuiderPrintState meta-object TU (qt_static_metacall +
// qt_metacall for on_home_clicked/on_again_clicked). Renamed from
// ff_batch9_moc01.cpp; code unchanged. Original .symtab: .part.0 @0x26d79c
// (16B, LOCAL) + HIDDEN wrapper @0x26d7ac (8B); qt_metacall @0x26d7e0 is
// anchored in moc_metacast.cpp (sibling anchor, not duplicated here).
// Consolidation verdict (verified by rebrew test, probed): already the
// class-owned moc unit; the unanchored qt_metacall body below is
// load-bearing despite duplicating the anchored copy in
// moc_metacast.cpp — removing it makes qt_static_metacall unused, so
// GCC drops/.part.0-clones it and both anchors fail EXTRACT_ERROR/
// SIZE_MISMATCH. Keep as-is until rehome moves both anchors together.
// Attribution: both anchored rows (qt_static_metacall.part.0
// 0x26d79c RELOC + qt_static_metacall 0x26d7ac EXACT) are
// first-party moc FUNCTION (Qt 4.8.6-generated code for the
// FlashForge GuiderPrintState class), never LIBRARY; the
// unanchored qt_metacall bridge below is not a separate row.
// Sibling moc20 (GuiderFilament) likewise stays separate.
#include <stdint.h>
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};
// Stock slot order (_ZTV16GuiderPrintState @0x3e1358 264B .rodata:
// slot0 metaObject 0x26d788, slot1 qt_metacast 0x26d7b4, slot2
// qt_metacall 0x26d7e0, slot3 D1 0x1973ac, slot4 D0 0x197554):
// metaObject/qt_metacast precede qt_metacall. TI _ZTI16GuiderPrintState
// @0x3e1348 12B base _ZTI7QDialog @0x6a17f0; SMO
// _ZN16GuiderPrintState16staticMetaObjectE @0x3e1288 16B (super
// _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata @0x3e1298 56B,
// qt_meta_data @0x3e12d0 100B: 2 methods, 0 signals -- matches
// switch/qt_metacall subtract-2 below). virtual ~QObject()/
// ~GuiderPrintState() + metaObject/qt_metacast overrides below
// place D1/D0 at slots 3/4 per _ZTV16GuiderPrintState; verified
// by rebrew test on this TU (EXACT 8/8 + RELOC 16/16).

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class GuiderPrintState : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // Layout (no member accessed in this TU): ff_batch7_ui.cpp
    // canonical GuiderPrintState has UiGuiderPrintState *ui @+0x14
    // and setLabelText loads ui+0x14; stock new(24) in
    // MainWindow::guiderPrintResult @0x449e0. Stub QDialog chain
    // here is vptr-only (4B), so pad[0x10] keeps ui at stock +0x14
    // and sizeof at 24B.
    uint8_t pad[0x14 - sizeof(QDialog)];
    void *ui; // +0x14 UiGuiderPrintState* in ff_batch7_ui.cpp
    void on_home_clicked();
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~GuiderPrintState();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d79c
// SYMBOL: _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d7ac
// SYMBOL: _ZN16GuiderPrintState18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GuiderPrintState::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderPrintState *_t = static_cast<GuiderPrintState *>(_o);
        switch (_id) {
        case 0: _t->on_home_clicked(); break;
        case 1: _t->on_again_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int GuiderPrintState::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
