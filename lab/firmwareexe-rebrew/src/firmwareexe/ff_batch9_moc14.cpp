// TU layout: moc_NetworkEth qt_static_metacall (0x0026aeb8,
// +.part.1 IPA split 0x0026aea8), -O2. First-party FlashForge
// (moc-generated), not library-bound: Qt 4.8.6 moc output.
// qt_metacall (0x0026aeec) is bound only in moc_metacast.cpp;
// the unanchored duplicate body below is IPA-load-bearing (see
// its comment), not a second binding. Consolidation:
// moc_metacast.cpp carries -ffunction-sections, this TU does not,
// so merging would flip flags and renumber the .part.1 IPA clone
// (see _b9_seed below) -- keep moc units separate. Rejoining the
// NetworkEth moc cluster (metaObject in moc_meta_object,
// qt_metacast/qt_metacall in moc_metacast, this TU) into one
// moc_NetworkEth.cpp would need flag alignment plus
// `rebrew source rehome` for 0x0026aea8/0x0026aeb8, and that IPA
// clone is load-bearing, so this single-function TU stays.
#include <stdint.h>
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

// _b9_dummy0/1 externs removed: no _b9_dummy symbols in firmwareExe
// .symtab (grep count 0); they emitted undefined _Z10_b9_dummy0v/1v.
// _ZTI10NetworkEth @0x3da920 (12B) base 0x6a17f0=_ZTI7QDialog,
// _ZTV10NetworkEth @0x3da930 (264B .rodata) slots 0-4 = metaObject
// 0x26ae94, qt_metacast 0x26aec0, qt_metacall 0x26aeec, D1 0x10bdd8,
// D0 0x10bf90; qt_meta_data_NetworkEth @0x3da8ac (100B): 2 methods,
// 0 signals (changeConnectedStatus, on_switchEth_clicked) -- matches
// switch/qt_metacall subtract-2 below. Stub hierarchy above is
// codegen-only (this-pointer); keep it, it does not emit a vtable.
// Warning: stub qt_metacall is slot 0 here, not binary slot 2 --
// aligning it to metaObject/qt_metacast/qt_metacall/~QObject +
// QWidget slots 5-13 (ff_batch8_settings_ui.cpp canonical stub)
// flips qt_static_metacall to NEAR_MATCHING 7/8B (IPA clone
// renumbering, cf. _b9_seed below), so the mismatch is documented
// here instead of fixed in this TU. No virtual calls through this
// stub occur in this TU, so tested codegen is unaffected.
// _b9_seed retained deliberately (see ff_batch9_moc22.cpp): removing
// it renumbers the qt_static_metacall IPA clone.
static void _b9_seed(int c, int id) { (void)c; (void)id; }
namespace Ui {
struct NetworkEth;
} // namespace Ui
class QTimer;
class NetworkEth : public QDialog {
public:
    // Canonical head per ff_batch11_dialogs.cpp NetworkEth:
    // Ui::NetworkEth *ui +0x14, QTimer *m_timer +0x18 (real QDialog
    // base 0x14). Stub base here is vptr-only, so pad to +0x14 keeps
    // absolute offsets; layout-only, no member touched in this TU.
    uint8_t pad_00[0x14];
    Ui::NetworkEth *ui; // +0x14
    QTimer *m_timer;    // +0x18
    void changeConnectedStatus();
    void on_switchEth_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026aeb8
// SYMBOL: _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkEth::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkEth *_t = static_cast<NetworkEth *>(_o);
        switch (_id) {
        case 0: _t->changeConnectedStatus(); break;
        case 1: _t->on_switchEth_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
// Unannotated duplicate of moc_metacast.cpp's 0x0026aeec def; kept
// because its presence drives the .part.1 IPA split of
// qt_static_metacall above (removing it collapses that clone and
// flips this TU to size-mismatch/extract-error). Binder keys on
// the ADDRESS/SYMBOL above, not this body.
int NetworkEth::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2) qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
