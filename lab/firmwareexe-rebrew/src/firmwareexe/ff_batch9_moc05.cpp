// UpdateFirmwareDialog moc TU (qt_static_metacall only,
// 0x0026cef0/0x0026cf08, -O2). Original TU per STT_FILE provenance
// (tools/cpp_elf_import.py consolidate): moc_updateFirmwareDialog.cpp
// -> target moc_update_firmware_dialog.cpp (movable=2, already_home=3
// in moc_meta_object/moc_metacast/moc_metacall.cpp, conflict-free,
// contiguous 0x0026cedc..0x0026cf3c, -O2 throughout). Consolidation
// to that target needs `rebrew source rehome` on the toml (outside
// this lane's writable scope) plus physical move of metaObject/
// qt_metacast/qt_metacall bodies from their sibling TUs (also
// outside scope); until then this file stays the sole owner of
// 0x0026cef0/0x0026cf08. Do not merge qt_metacall here:
// moc_metacall.cpp uses qt_static_metacall_part0 extern +
// __builtin_expect, this TU defines the real static - merging
// changes .part.0 placement. qt_metacall body below duplicates
// moc_metacall.cpp by VA ownership (moc05 owns
// 0x0026cef0/0x0026cf08 only); keep as shipped.
// (Removing the duplicate body was verified to break .part.0 emission:
// GCC only clones qt_static_metacall when qt_metacall calls it in-TU.)
// AUTO_FIX consolidation (this lane, in-file only): consolidate
// planner (STT_FILE moc_updateFirmwareDialog.cpp, -O2, contiguous
// 0x0026cedc..0x0026cf3c) = 5 matched, 2 movable here
// (0x0026cef0/.part.0 + 0x0026cf08), 3 already_home in
// moc_meta_object/moc_metacast/moc_metacall.cpp. No cross-file
// move executed: target moc_update_firmware_dialog.cpp and the
// three sibling TUs, plus rebrew-functions.toml (rehome), are
// outside this lane's writable scope; removing the qt_metacall
// body alone re-verified EXTRACT_ERROR/SIZE_MISMATCH on both
// anchored VAs (no .part.0 clone without the in-TU caller).
// Keep VA order; new target needs a toml-writing rehome lane.

#include <stdint.h>

struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B:
    // _ZN20UpdateFirmwareDialog16staticMetaObjectE
    // @0x3df8d8 is 16B OBJECT .rodata sec15; flat four words are
    // the canonical spelling in every sibling moc TU
    // (moc_serial_object.cpp/ff_batch9_moc19.cpp/flashforge_ui.cpp
    // Serial): superdata/stringdata/data/extradata at +0x00/+0x04/
    // +0x08/+0x0c, superdata word = _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8 (16B .bss sec26, verified in .symtab).
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extradata;          // +0x0c
    // Full Qt 4.8.6 QMetaObject::Call (moc_serial_object.cpp canonical
    // 10-value spelling for this enum); mangling _ZN11QMetaObject4CallE
    // carries only the enum name and this TU compares only ==0
    // (InvokeMetaMethod), so extending past the former single-entry
    // stub is codegen-neutral for qt_static_metacall/qt_metacall.
    // qt_meta_data_UpdateFirmwareDialog @0x3df940 (120B OBJECT .rodata):
    // [6,0,0,0,3,14,...] = 3 methods; descriptors name str offsets
    // 22/38/64 in qt_meta_stringdata @0x3df8e8 = on_ok_clicked()/
    // on_forceUpgrade_clicked()/on_cancel_clicked() in case order 0..2
    // below, method flags word = 8 (public slot) for each.
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty,
                ResetProperty, QueryPropertyDesignable,
                QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
};

class QObject {
public:
    // d_ptr at +0x04 (QObject 8B on ARM32: vptr + QScopedPointer<
    // QObjectData>), canonical moc stub per moc_meta_object.cpp /
    // ff_batch9_moc03.cpp. The former vptr-only 4B stub misplaced
    // every QWidget/QDialog head slot (ui at +0x14 below assumed
    // the real 0x14 head); bodies here touch no members, so
    // qt_static_metacall/qt_metacall codegen is unchanged.
    void *d_ptr; // +0x04
    // Binary slot order per _ZTV20UpdateFirmwareDialog (0x3df9e0, 264B
    // OBJECT .rodata sec15; 2 header words + 64 slots):
    // funcslots 0..4 = metaObject @0x26cedd, qt_metacast @0x26cf11,
    // qt_metacall @0x26cf3d, D1 @0x180541, D0 @0x18077d (raw .rodata
    // words verified; dtors sit at slots 3/4, not in the moc trio,
    // and this stub declares no ~QObject so metaObject lands at
    // funcslot 0 as stock).
    // Declaring the moc trio puts qt_metacall at funcslot 2 (+0x08
    // from vptr), matching stock; the remaining QWidget/QDialog
    // slots belong to the key-function TU (metaObject, in
    // moc_meta_object.cpp), not this TU.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // No virtual ~QObject here: declaring it makes GCC emit local
    // UFD D1/D0 thunks for the vtable slots, shifting qt_static_metacall
    // .part.0 relative to its 8B thunk (NEAR_MATCHING). Destructor
    // slots (3/4 in the stock 264B vtable) are key-function TU business.
};

class QPaintDevice {
public:
    // No virtuals here (contrast ff_batch9_moc03.cpp stub): a
    // virtual ~QPaintDevice makes GCC emit QWidget/UFD vtable
    // thunks in this TU, shifting qt_static_metacall .part.0 off
    // its 8B thunk (verified: NEAR_MATCHING 7/8B). Real Qt 4.8.6
    // qpaintdevice.h QPaintDevice (8B): vptr (+0x00, virtuals
    // devType/metric/dtors suppressed here), protected ushort
    // painters (+0x04, qpaintdevice.h:109), tail pad to 8.
    // Spelled fully here so the QWidget base below needs no pad.
    void *vptr;          // +0x00 (suppressed vptr, see above)
    uint16_t painters;   // +0x04 (qpaintdevice.h:109 painters)
    uint16_t reserved;   // +0x06 tail pad to sizeof 8
};

// Real Qt 4.8.6 QWidget head per ff_batch9_moc03.cpp canonical stub
// (QObject 8B + QPaintDevice 8B at +8 + QWidgetData *data at +0x10,
// sizeof 0x14): the former QObject-only 8B stub made QDialog-head
// sizeof 8B, so UpdateFirmwareDialog::ui below landed at +0x08
// instead of the evidenced +0x14 (setDescription @0x1804e8 loads
// ui via [this,#0x14] in the sibling TU). No member is accessed in
// this TU, so qt_static_metacall/qt_metacall codegen is unchanged.
class QWidget : public QObject, public QPaintDevice {
public:
    void *data; // +0x10 QWidgetData*
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Canonical base per ff_batch7_ui.cpp: class UpdateFirmwareDialog :
// public QDialog (_ZTI20UpdateFirmwareDialog @0x3df9d0 base
// _ZTI7QDialog), UiUpdateFirmware *ui at +0x14 (Ui.desc QTextEdit*
// at Ui+0x18, setDescription @0x001804e8 ldr [ui,#0x18]). Slots call
// accept() (QDialog method, ff_batch7_ui2.cpp), so QDialog is kept.
// ff_batch7_dtors.cpp's QWidget spelling and this TU's QDialog agree
// on the +0x14 ui slot; do not "fix" to QWidget here or qt_metacall's
// QDialog::qt_metacall chain would change. Slot order below is the
// qt_static_metacall case order 0..2 (0x0026cef0/.part.0 + 0x0026cf08).
class QTextEdit;
class QLabel;
class QToolButton;
struct UiUpdateFirmware {
    // Canonical per ff_batch7_ui.cpp UiUpdateFirmware (sole owner
    // UpdateFirmwareDialog @0x1804e8): setupUi @0x180b0c stores in
    // order widget/+0x00 (QWidget), title/+0x04 (QLabel), cancel/+0x08
    // (QToolButton), ok/+0x0c, label/+0x10, records/+0x14, then
    // description/+0x18 (setDescription @0x001804e8 ldr [ui,#0x18]).
    // Pointer spellings only; not accessed in this TU, so the moc
    // bodies below keep identical codegen (former pad_00[0x18] hid
    // the five preceding evidenced slots).
    QWidget *widget;        // +0x00 "widget"
    QLabel *title;          // +0x04 "title"
    QToolButton *cancel;    // +0x08 "cancel"
    QToolButton *ok;        // +0x0c "ok"
    QLabel *label;          // +0x10 "label"
    QLabel *records;        // +0x14 "records"
    QTextEdit *description; // +0x18 (canonical per ff_batch7_ui.cpp
                            // UiUpdateFirmware::description, setupUi
                            // @0x180b0c; setDescription @0x001804e8
                            // ldr [ui,#0x18]; not accessed here)
    QLabel *title_3;        // +0x1c "title_3" (setupUi @0x180b0c
                            // tail per ff_batch7_ui.cpp; not
                            // accessed here)
    QToolButton *forceUpgrade; // +0x20 "forceUpgrade" (setupUi
                               // @0x181450 tail per ff_batch7_ui.cpp;
                               // flashforge_ui.cpp setForeUpgrade
                               // loads [ui,#0x20]; not accessed here)
};
class UpdateFirmwareDialog : public QDialog {
public:
    // Declared-only per canonical moc stubs (moc_main_window.cpp):
    // stock _ZN20UpdateFirmwareDialog16staticMetaObjectE @0x3df8d8
    // OBJECT 16 .rodata sec15, definition lives in the key-function
    // TU; no reference is emitted from this TU.
    static const QMetaObject staticMetaObject;
    // _ZN20UpdateFirmwareDialog25staticMetaObjectExtraDataE @0x3dfae8
    // 8B OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x26cf09} (SMO word3; .rodata words verified). Real Qt 4.8.6
    // type is QMetaObjectExtraData {objects*, static_metacall}
    // (8B ARM32), not void*const[2]; cf. ff_batch9_dtors_extra.cpp
    // Serial spelling. Decl-only (key-function TU owns definition).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static bool isShowDialog; // _ZN20UpdateFirmwareDialog12isShowDialogE @0x6a21ac 1B .bss sec26
    static UpdateFirmwareDialog *instUpdateFirmwareDialog; // _ZN20UpdateFirmwareDialog24instUpdateFirmwareDialogE @0x6a21b0 4B .bss sec26
    UiUpdateFirmware *ui; // +0x14 (QDialog head 0x14, per ff_batch7_ui.cpp)
    void on_ok_clicked();
    void on_forceUpgrade_clicked();
    void on_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c,
                                   int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cef0
// SYMBOL: _ZN20UpdateFirmwareDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026cf08
// SYMBOL: _ZN20UpdateFirmwareDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UpdateFirmwareDialog::qt_static_metacall(QObject *_o,
                                              QMetaObject::Call _c, int _id,
                                              void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        UpdateFirmwareDialog *_t = static_cast<UpdateFirmwareDialog *>(_o);
        switch (_id) {
        case 0: _t->on_ok_clicked(); break;
        case 1: _t->on_forceUpgrade_clicked(); break;
        case 2: _t->on_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int UpdateFirmwareDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (__builtin_expect(_id < 3, 1))
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
