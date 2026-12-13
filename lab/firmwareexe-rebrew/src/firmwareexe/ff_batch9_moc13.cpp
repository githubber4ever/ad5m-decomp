// moc_selectDialog.cpp TU (-O2, default project cflags): SelectDialog
// qt_static_metacall only (0x2698c4 .part.1 + 0x2698d4 wrapper).
// qt_metacall/metaObject/qt_metacast companions live in moc_metacall.cpp/
// moc_meta_object.cpp/moc_metacast.cpp (same generated moc family,
// VA-contiguous 0x2698xx-0x2699xx); keep separate from the hand-written
// SelectDialog class TU (ff_batch11_dialogs.cpp), as in sibling moc TUs.
// The untracked in-TU qt_metacall + _b9_seed helpers below exist solely
// to give GCC 4.9 IPA the call edges that emit the .part.1 split (see
// stock-split note); do not remove them without re-verifying both rows.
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

// Canonical base: QDialog (Qt 4.8.6: QDialog : QWidget : QObject).
// ff_batch9_qwidget_thunks.cpp _ZThn8_ SelectDialog dtor thunks prove the
// QWidget MI offset 8; ff_batch11_dialogs.cpp declares
// SelectDialog(Icon_Type, QString, QString, QString, QWidget*) and
// exec()/Accepted via QDialog. Slots below are the moc stringdata order
// in moc_metacast.cpp (on_close_clicked, on_confirm_clicked); no data
// members are accessed by qt_static_metacall/qt_metacall in this TU, so
// no field offsets are asserted here.
extern void _b9_dummy0(); extern void _b9_dummy1();
static void _b9_seed(int c, int id) { if (c == 0) { if (id == 0) _b9_dummy0(); else if (id == 1) _b9_dummy1(); } }
class SelectDialog : public QDialog {
public:
    void on_close_clicked();
    void on_confirm_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002698c4
// SYMBOL: _ZN12SelectDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x002698d4
// SYMBOL: _ZN12SelectDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SelectDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SelectDialog *_t = static_cast<SelectDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_confirm_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
// SelectDialog::qt_metacall is defined/tracked in ff_batch9_moc_metacall.cpp
// (0x00269908); this TU tracks only qt_static_metacall (0x002698c4/.part.1,
// 0x002698d4). The duplicate definition emitted a second
// _ZN12SelectDialog11qt_metacallEN11QMetaObject4CallEiPPv vtable slot.
//
// Stock split (moc_selectDialog.cpp, .symtab): .part.1 @0x2698c4 (16B,
// LOCAL) takes (_c in r1, _id in r2) and tails to on_close/on_confirm;
// the GLOBAL wrapper @0x2698d4 (8B, HIDDEN) forwards r2->r1 and branches
// to .part.1. qt_metacall @0x269908 calls .part.1 directly. Without an
// in-TU caller of qt_static_metacall, GCC 4.9 -O2 emits no .part.1 clone
// (EXTRACT_ERROR) and the wrapper alone is 1/8B. The in-TU qt_metacall
// below (untracked here; tracked copy lives in moc_metacall.cpp) gives
// IPA the call edge that produces the split, exactly as in sibling
// moc15/moc14 TUs.
int SelectDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
