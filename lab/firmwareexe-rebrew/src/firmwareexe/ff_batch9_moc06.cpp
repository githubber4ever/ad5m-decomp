// TU: moc_delayDialog.cpp, DelayDialog qt_static_metacall .part.0 +
// wrapper (0x0026d334-0x0026d354) + unanchored caller qt_metacall
// below. STT_FILE map (verified 2026-12-14): original
// moc_delayDialog.cpp is exactly these 6 funcs — metaObject
// 0x26d320, .part.0/wrapper here, qt_metacast 0x26d354,
// qt_metacall 0x26d380; all bound rows -O2, flag class not the
// blocker. Renaming this file to a class-owned moc_delaydialog.cpp
// needs new path plus toml rebind; `source rehome VA=file:method`
// rewrites the row symbol to _method (verified dry-run), so the
// ff_batch9_moc06.cpp name stays until a symbol-preserving
// rehome/`git mv` run scoped to rebrew-functions.toml lands.
// -O2 (rebrew-functions.toml). Dispatcher anchor 0x0026d380 stays in
// moc_metacall.cpp. Layouts stubbed inline to match _ZTV11DelayDialog @0x3e06e0.
// Consolidation re-verified 2026-12-13: DelayDialog moc unit is contiguous
// (metaObject 0x0026d320 in moc_meta_object.cpp, this file 0x0026d334,
// qt_metacast 0x0026d354 in moc_metacast.cpp, qt_metacall 0x0026d380 in
// moc_metacall.cpp), but folding them into one moc_delaydialog.cpp needs
// `rebrew source rehome`, which refuses C++ method names (see
// ff_batch8_singletons.cpp header), so keep moc_*.cpp split.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): rehome /
// rebind blockers above unchanged (rebind: "replacement is
// outside the target/shared source discovery roots"; rehome
// without :NAME refuses DelayDialog::qt_static_metacall).
// Dispatcher @0x0026d380 in moc_metacall.cpp is only caller-
// anchored here via unanchored qt_metacall below; keep split.
#include <stdint.h>

struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B (.symtab: every
    // _ZN<Class>16staticMetaObjectE OBJECT 16 .rodata, e.g.
    // _ZN11DelayDialog16staticMetaObjectE @0x3e05f8 = {superdata
    // _ZN7QDialog16staticMetaObjectE @0x6a14c8, stringdata
    // _ZL30qt_meta_stringdata_DelayDialog @0x3e0608, data
    // _ZL24qt_meta_data_DelayDialog @0x3e064c, extradata
    // _ZN11DelayDialog25staticMetaObjectExtraDataE @0x3e07e8});
    // cf. moc_metacast.cpp / ff_batch9_utils_app.cpp. Empty stub
    // typed staticMetaObject as 1B.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const uint32_t *data;           // +0x08
    const void *extraData;          // +0x0c
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    // Primary-vtable head per _ZTV11DelayDialog @0x3e06e0 (264B):
    // slot0 metaObject, 1 qt_metacast, 2 qt_metacall, 3 D1, 4 D0.
    // Real Qt 4.8.6 qobject.h:320 `QScopedPointer<QObjectData> d_ptr`
    // (4B ptr-sized wrapper at +0x04); scoped-pointer spelling
    // below is layout-identical (unused by this TU's bodies).
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    QScopedPointer d_ptr; // +0x04 (QObject 8B; cf. _ZTV6Serial in ff_batch10_serial_qtlog.cpp)
};

struct QWidgetData {
    uint32_t winid;            // Qt 4.8.6 qwidget.h QWidgetData::winid (WId)
    uint32_t widget_attributes; // QWidgetData::widget_attributes
};

// Qt 4.8.6 QPaintDevice (qpaintdevice.h:109): vptr + `ushort
// painters`; QWidget : QObject, QPaintDevice (qwidget.h), so
// painters lands at +0x0c after QObject 8B + QPaintDevice vptr
// +0x08, and QWidgetData *data at +0x10 (qwidget.h:815).
struct QPaintDeviceHead { // flat QPaintDevice head (vptr+painters, see note above)
    void *vptr;          // +0x08 QPaintDevice vptr
    uint16_t painters;   // +0x0c QPaintDevice::painters (ushort, refcount)
    uint16_t pad_0e;     // +0x0e (align data*)
};

class QWidget : public QObject {
public:
    // Spelled flat via the named QPaintDevice head above to keep
    // the stub vtable/codegen (cf. ff_batch9_qwidget_thunks.cpp);
    // QDialog adds no data members, so DelayDialog::ui sits +0x14.
    QPaintDeviceHead paintDevice; // +0x08 (8B -> data at +0x10)
    QWidgetData *data;            // +0x10 QWidget::data (qwidget.h:815)
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QLabel;
class QToolButton;
// QWidget defined above (QDialog base); no redundant fwd-decl here.
// Ui::DelayDialog slots per Ui::DelayDialog::setupUi @0x18bf3c:
// [ui+0]="widget", [ui+4]="close", [ui+8]="confirm" (QToolButton
// stylesheet @0x18c158), [ui+0xc]="label" (DelayDialog::setLabelText
// @0x18b8b0: ldr r3,[r0,#0x14]; ldr r0,[r3,#0xc]). Same layout as
// UiLabel12 in ff_batch7_ui.cpp (label at +0x0c); only this TU's
// moc dispatcher body is anchored here, so names cannot affect it.
struct UiDelayDialog {
    QWidget *widget;      // +0x00 "widget"
    QToolButton *close;   // +0x04 "close"
    QToolButton *confirm; // +0x08 "confirm"
    QLabel *label;        // +0x0c "label"
};

class DelayDialog : public QDialog {
public:
    // _ZN11DelayDialog16staticMetaObjectE @0x3e05f8 (16B .rodata sec15,
    // GLOBAL): {super _ZN7QDialog16staticMetaObjectE @0x6a14c8 (.bss
    // sec26, 16B), stringdata _ZL30qt_meta_stringdata_DelayDialog
    // @0x3e0608 (67B), data _ZL24qt_meta_data_DelayDialog @0x3e064c
    // (120B: header word4 methodCount=3, word5 methodsOffset=14,
    // word13 signalCount=0; all 3 method flags 0x08=private slots),
    // extradata _ZN11DelayDialog25staticMetaObjectExtraDataE @0x3e07e8};
    // _ZTI11DelayDialog @0x3e06d4 (12B __si_class_type_info) base
    // _ZTI7QDialog @0x6a17f0 (12B), name _ZTS11DelayDialog
    // @0x3e06c4 (14B).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN11DelayDialog15instDelayDialogE @0x6a2200 (4B .bss
    // sec26 OBJECT GLOBAL). Def below: no other TU defines it.
    // Stock _GLOBAL__sub_I__ZN11DelayDialog15instDelayDialogE
    // @0x380ad (54B, odd thumb addr) is named for this symbol but
    // its body inits _ZL9ICON_PATH @0x6a21fc (4B std::string rep,
    // .bss) from the ":/res/icon/" literal @0x397850 via the
    // QString ctor @0x2fce4 (@0x3ca11 is the QString dtor passed
    // to __cxa_atexit @0x30ce4, not inlined here), not this
    // zero-init pointer -- so instDelayDialog needs no initializer
    // and no atexit registration in this TU. (That _GLOBAL__sub_I
    // initializes the moc_delayDialog.cpp TU-local _ZL9ICON_PATH
    // @0x6a21fc, 4B; the many other TU-local copies share the name.)
    static DelayDialog *instDelayDialog;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    // Vtable slot order (_ZTV11DelayDialog @0x3e0748, 264B;
    // classes-rtti.json): 0 metaObject, 1 qt_metacast,
    // 2 qt_metacall, 3 D1, 4 D0. qt_metacall must precede
    // ~DelayDialog or slots 2/3-4 swap.
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~DelayDialog();
    // Ui pointer at +0x14 (setLabelText 0x18b8b0: ldr r3,[r0,#20];
    // ctor 0x18bce0 str [r4,#20]); QWidget pad above lands it there.
    UiDelayDialog *ui; // +0x14 (Ui::DelayDialog*; ff_batch7_ui.cpp UiLabel12 view)
    // moc slot order per qt_meta_data_DelayDialog (0x3e064c, 3 methods)
    // and qt_static_metacall disasm (0x26d334):
    // _id 0 -> on_close_clicked, 1 -> on_confirm_clicked, 2 -> slot_delay.
    void on_close_clicked();
    void on_confirm_clicked();
    void slot_delay();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// _ZN11DelayDialog15instDelayDialogE: 4B .bss OBJECT GLOBAL @0x6a2200
// (firmwareExe .symtab sec26, size 4). Zero-init pointer, no
// initializer; stock TU's _GLOBAL__sub_I (@0x380ad) inits
// _ZL9ICON_PATH, see above.
DelayDialog *DelayDialog::instDelayDialog;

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
