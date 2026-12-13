// TU: moc_DelayDialog (DelayDialog qt_static_metacall .part.0 + wrapper,
// 0x0026d334-0x0026d354) + unanchored caller qt_metacall below.
// -O2 (rebrew-functions.toml). Dispatcher anchor 0x0026d380 stays in
// moc_metacall.cpp. Layouts stubbed inline to match _ZTV11DelayDialog @0x3e06e0.
#include <stdint.h>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    // Primary-vtable head per _ZTV11DelayDialog @0x3e06e0 (264B):
    // slot0 metaObject, 1 qt_metacast, 2 qt_metacall, 3 D1, 4 D0.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr; // +0x04 (QObject 8B; cf. _ZTV6Serial in ff_batch10_serial_qtlog.cpp)
};

class QWidget : public QObject {
public:
    uint8_t pad[0x0c]; // +0x08..+0x13: QDialog part ends +0x14 (ui below)
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QLabel;
struct UiLabel8 {
    uint8_t pad_00[0x08];
    QLabel *label_08; // +8
    QLabel *label_0c; // +12 (DelayDialog::setLabelText, ff_batch7_ui.cpp)
};

class DelayDialog : public QDialog {
public:
    // _ZN11DelayDialog16staticMetaObjectE @0x3e05f8 (16B .rodata,
    // superdata _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss);
    // _ZTI11DelayDialog @0x3e06d4 base _ZTI7QDialog @0x6a17f0.
    static const QMetaObject staticMetaObject;
    // Singleton _ZN11DelayDialog15instDelayDialogE @0x6a2200 (4B .bss;
    // _GLOBAL__sub_I__ZN11DelayDialog15instDelayDialogE @0x380ad).
    // Decl only here: definition owned by the ctor TU.
    static DelayDialog *instDelayDialog;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual ~DelayDialog();
    // Ui pointer at +0x14 (setLabelText 0x18b8b0: ldr r3,[r0,#20];
    // ctor 0x18bce0 str [r4,#20]); QWidget pad above lands it there.
    UiLabel8 *ui; // +0x14 (ff_batch7_ui.cpp UiLabel8 *ui)
    // moc slot order per qt_meta_data_DelayDialog (0x3e064c, 3 methods)
    // and qt_static_metacall disasm (0x26d334):
    // _id 0 -> on_close_clicked, 1 -> on_confirm_clicked, 2 -> slot_delay.
    void on_close_clicked();
    void on_confirm_clicked();
    void slot_delay();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d334
// SYMBOL: _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d34c
// SYMBOL: _ZN11DelayDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void DelayDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        DelayDialog *_t = static_cast<DelayDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->on_confirm_clicked(); break;
        case 2: _t->slot_delay(); break;
        default: ;
        }
    }
    (void)_a;
}

// Unanchored caller (cf. ff_batch9_moc02.cpp Filament): GCC 4.9.4 only
// partial-inlines qt_static_metacall into .part.0 (24B) + 8B wrapper
// when a same-TU qt_metacall calls it; declaration-only left a single
// 26B body (EXTRACT_ERROR/SIZE_MISMATCH). Stock dispatcher anchor
// 0x0026d380 stays in moc_metacall.cpp; no ADDRESS anchor here.
int DelayDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3) qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
