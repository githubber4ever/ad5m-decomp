// TU layout: moc_setFanDialog.cpp -O2 (generated meta-object TU;
// firmwareExe .symtab STT_FILE moc_setFanDialog.cpp: qt_static_metacall
// .part.0 0x0026d998 + qt_static_metacall wrapper 0x0026d9b8, both
// SetFanDialog). qt_metacall 0x0026d9ec is bound in moc_metacall.cpp
// (VA-ordered dispatcher TU); this TU's inline qt_metacall below is
// an unanchored duplicate kept only so -O2 IPA emits the .part.0
// clone (same load-bearing pattern as moc_metacall.cpp's
// qt_static_metacall_part0 shims and moc_metacast.cpp CustomTemp).
// Kept separate from the -O2 dialog-slot TUs per moc boundary;
// qt_meta_data/stringdata order documented at SetFanDialog below. Flags
// per rebrew-functions.toml (-O2). Do not merge across -O0/-O2.
// Consolidation blocker (verified 2026-12-14): sole holder of both
// bound rows (0x0026d998 .part.0 + 0x0026d9b8 wrapper, one shared
// qt_static_metacall definition, STT_FILE moc_setFanDialog.cpp 5/6 in
// metadata/tu-coverage.txt). Rename to moc_set_fan_dialog.cpp needs a
// rebrew-functions.toml rebind outside this lane's writable scope: a
// per-VA short-name rehome dry-run for 0x0026d998 succeeds but rewrites
// name/symbol to unqualified qt_static_metacall/_qt_static_metacall,
// and 0x0026d9b8 is then refused ("already belongs to 0x26d998").
// Until the toml-owning lane rebinds both rows together, keep this
// binding; test here 2/2 (0x26d998 RELOC, 0x26d9b8 EXACT).
// Re-verified 2026-12-14 (scoped consolidation lane): file-rename +
// short-name rehome of both VAs rewrites name/symbol to the
// unqualified forms and rebrew test then skips both rows ("its
// source's address anchor names another function"), and
// `rebrew source binding rebind` refuses every .cpp replacement
// ("outside the target/shared source discovery roots", reproduced
// on the current ff_batch9_moc10.cpp and on moc_show_camera_picture.cpp
// itself; C rebind on ioapi.c passes discovery). Plain
// -O2/-std=gnu++11 and VA contiguity are not the barrier; the
// .cpp discovery/rebind path is. Keep the ff_batch9_moc10.cpp binding.
// Consolidation re-probed 2026-12-15 (scoped lane): qt_metacast
// 0x0026d9c0 (moc_metacast.cpp, VA-next after 0x26d9b8, same -O2)
// cannot join this TU: adding its SetFanDialog declaration +
// anchored body passes compile only with a duplicate class def,
// and `rebrew test` refuses the anchor ("conflicts with stored
// source binding moc_metacast.cpp"); `source rehome` with :NAME
// rewrites name/symbol to qt_metacast/_qt_metacast and the row is
// then skipped ("anchor names another function"), while without
// :NAME it refuses C++ methods; `binding rebind` refuses .cpp.
// Reverted; stays in moc_metacast.cpp until toml-owning lane
// rehomes with qualified name preserved. No VA moved.
#include <stdint.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc02 in this batch / moc_serial_object.cpp);
// stub fallback preserves EXACT/RELOC matches under the default no-Qt
// cflags recorded in rebrew-functions.toml. Real Q_OBJECT declares
// virtual int qt_metacall(QMetaObject::Call, int, void **) on QObject,
// QWidget and QDialog (qobjectdefs.h), so the stub signatures match.
// Stub QMetaObject is the real 16B (superdata/stringdata/data/
// extradata) form per firmwareExe _ZN12SetFanDialog16staticMetaObjectE
// @0x3e19e8 (16B .rodata) and canonical moc_meta_object.cpp /
// global_domain_manager.cpp; the former enum-only stub conflicted
// on QMetaObject's type across TUs. No code in this TU odr-uses a
// QMetaObject object (Call enum only), so codegen is unchanged.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#else
struct QMetaObject {
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order.
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};

class QObject {
public:
    // Real Qt 4.8.6 QObject: vptr +0x00, QScopedPointer<QObjectData>
    // d_ptr +0x04 (qobject.h:320; 4B ptr-sized struct wrapper, same
    // offset/size as void*). Declared so derived offsets below are
    // type-derived from the base, not hand-padded. Declared-only:
    // no code in this TU touches d_ptr, so codegen is unchanged.
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04
    // Stock Qt vtable order (firmwareExe _ZTV12SetFanDialog @0x3e1b18,
    // 264B .rodata sec15): word2=metaObject@0x26d985, word3=
    // qt_metacast@0x26d9c1, word4=qt_metacall@0x26d9ed, word5=
    // D1@0x19a7ed, word6=D0@0x19a995. The former stub declared only
    // qt_metacall, placing it at vptr+0 (stock +0x08) in any stub
    // vtable; declaring metaObject/qt_metacast first restores the
    // stock slot offsets. Declared-only (undefined UND in stock for
    // QObject/QWidget/QDialog bases); not defined here. ~QObject
    // after qt_metacall is load-bearing: stock _ZN7QObjectD2Ev is
    // UND (.dynsym), and without it a stub-derived dtor would land
    // at vptr+0x0c instead of stock D1 at +0x14 (word5). Declaring
    // it emits no code in this TU (no dtor defined/called here).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

// Real Qt 4.8.6 QPaintDevice (second base of QWidget, qpaintdevice.h):
// vptr +0x08 (primary vptr shared with QObject subobject), ushort
// painters +0x0c; QWidgetData *data is last QWidget member at +0x10
// (qwidget.h:815). QObject subobject is 8B (vptr+d_ptr), so QDialog
// derived members start at +0x14. Declared-only stubs matching those
// offsets; no code in this TU touches them. QPaintDevice is 8B
// (vptr + ushort painters + 2B tail pad; canonical
// ff_batch9_moc03.cpp/ff_batch9_qwidget_thunks.cpp): the former
// explicit `unsigned int painters_pad_` made it 12B, shifting
// QWidget::data to +0x14 and every QDialog-derived member (ui) +4.
class QPaintEngine;
class QPaintDevice {
public:
    // Qt 4.8.6 qpaintdevice.h PaintDeviceMetric nested enum; the
    // stock _ZTV12SetFanDialog secondary vtable @0x3e1c04 (-8,
    // 24B: _ZThn8_ D1/D0, devType @0x2e6e4, paintEngine @0x2ebb8,
    // metric(...) @0x303e8) proves metric() is the third
    // QPaintDevice virtual after painters -- canonical spelling
    // per print_ui.cpp QPaintDevice. paintEngine() returns
    // QPaintEngine* (was void* here; same 4B slot, decl-only).
    enum PaintDeviceMetric { };
    virtual ~QPaintDevice();
    virtual int devType() const;
    virtual QPaintEngine *paintEngine() const;
    virtual int metric(PaintDeviceMetric metric) const;
protected:
    unsigned short painters; // +0x0c (2B; tail pad to 8B only)
};

class QWidgetData;
class QWidget : public QObject, public QPaintDevice {
public:
    // Real Qt 4.8.6 qwidget.h: `QWidgetData *data;` last QWidget
    // member @+0x10 (was void*; same 4B ptr slot, no codegen
    // change -- this TU touches no QWidget member).
    QWidgetData *data; // +0x10
    virtual ~QWidget();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual ~QDialog();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
#endif

// Qt 4.8.6 meta-object evidence (firmwareExe .symtab, .rodata sec15):
// qt_meta_stringdata_SetFanDialog @0x3e19f8, 115B; qt_meta_data_SetFanDialog
// @0x3e1a6c, 140B: header words [6,0,0,0,4,14,0,0,0,0,0,0,0,0]
// (revision 6, methodCount=4 at word4, methodsOffset=14 at word5,
// signalCount=0 at word13), then 4 method records of 5 words at
// word14: (name,tag,tag,tag,flags) = (14/38/62/90,13,13,13,8) in
// stringdata order -- 13 is the "" string offset (tag/params, the
// () signatures carry no args), 8 is the private-slot flags word;
// terminator 0 at word34. Vtable words carry the Thumb bit, so
// _ZTV12SetFanDialog @0x3e1b18, 264B raw entries are
// metaObject@0x26d985, qt_metacast@0x26d9c1, qt_metacall@0x26d9ed,
// D1@0x19a7ed, D0@0x19a995 (symtab VAs 0x26d985/0x19a7ed/...;
// even forms 0x26d984/.../0x19a994 in the block above without the
// bit are the same slots). qt_static_metacall .part.0 @0x26d999:
// cmp r1,#3; tbb -> on_chamberDec/Inc/clearFanSwitch/toolButton (cases 0..3,
// matching qt_meta_data order + switch below). Indices must not be
// reordered without updating qt_meta_data_* in the moc TU.
// Canonical member head per ff_batch11_dialogs.cpp SetFanDialog
// (ui +0x14, pad +0x18, m_chamberSpeed +0x1c, m_serial +0x20) and
// its Ui::SetFanDialog (labelChamberFan +0x04, setupUi objectName
// "labelChamberFan" cf. print_ui.cpp:478; chamber slots load ui then
// labelChamberFan, dec/inc m_chamberSpeed, send via m_serial
// @0x19a3d8/0x19a5e0; ff_batch11_dialogs.cpp:1812 setText). Declared
// here (moc TU touches none of them) so the class shape matches
// the canonical TU; no codegen change.
class QLabel;
class QToolButton;
class QWidget;
// Stock type is global ::Ui_SetFanDialog (setupUi symbol
// _ZN15Ui_SetFanDialog7setupUiEP7QDialog @0x19ac20 WEAK, W in
// symtab), not Ui::SetFanDialog -- canonical
// include/classes/SetFanDialog.h spelling (typedef alias below
// keeps Ui::SetFanDialog name for sibling-TU parity; layout and
// all 4B ptr offsets unchanged, this TU touches no Ui member).
class Ui_SetFanDialog {
public:
    // Full layout per canonical include/classes/SetFanDialog.h
    // (Ui_SetFanDialog::setupUi @0x19ac20, 8 ptr slots +0x00..+0x1c,
    // objdump-verified str + setObjectName .rodata VA + PLT ctor
    // per slot). +0x00 QWidget* (was opaque pad_00): setupUi news
    // 20B + QWidget ctor (PLT GOT 0x69faa8
    // _ZN7QWidgetC1EPS_6QFlagsIN2Qt10WindowTypeEE), stores [r4,#0]
    // @0x19ace8, setObjectName("onePagewidget" @0x3a6278). Interior
    // slots were truncated/void* here; spelling them changes no
    // offset (all 4B ptrs) and this TU touches no Ui member, so
    // codegen is unchanged.
    QWidget *onePagewidget;      // +0x00 "onePagewidget" (QWidgetC1 @0x19ace8/@0x3a6278)
    QLabel *labelChamberFan;     // +0x04 "labelChamberFan" (QLabelC1 @0x3b3774)
    QLabel *chamberFan;          // +0x08 "chamberFan" (QLabelC1 @0x39e884)
    QToolButton *chamberInc;     // +0x0c "chamberInc" (QToolButtonC1 @0x3b3768)
    QLabel *clearFan;            // +0x10 "clearFan" (QLabelC1 @0x3bcc34)
    QToolButton *clearFanSwitch; // +0x14 "clearFanSwitch" (QToolButtonC1 @0x3bcc84)
    QToolButton *chamberDec;     // +0x18 "chamberDec" (QToolButtonC1 @0x3b375c)
    QToolButton *toolButton;     // +0x1c "toolButton" (QToolButtonC1 @0x3b0674)
    void setupUi(QDialog *);     // _ZN15Ui_SetFanDialog7setupUiEP7QDialog (decl-only here; body in dialog TU)
};
namespace Ui {
typedef ::Ui_SetFanDialog SetFanDialog;
}
class SerialObject;

// Unanchored clone-seed shim (moc_metacall.cpp pattern): the inline
// qt_metacall calls this instead of qt_static_metacall directly, so
// -O2 IPA still emits the .part.0 clone pinned at 0x0026d998 without
// defining a second qt_metacall symbol (bound dispatcher lives in
// moc_metacall.cpp). Calling qt_static_metacall directly inlines
// the wrapper away and the clone disappears (verified EXTRACT_ERROR).
void qt_static_metacall_part0(QObject *_o, int _id);
class SetFanDialog : public QDialog {
public:
    // Declared-only (canonical moc_meta_object.cpp): stock
    // _ZN12SetFanDialog16staticMetaObjectE @0x3e19e8, 16B .rodata.
    static const QMetaObject staticMetaObject;
    // Singleton _ZN12SetFanDialog16instSetFanDialogE @0x006a2294, 4B
    // OBJECT GLOBAL .bss (include/classes/SetFanDialog.h canonical;
    // printer_dialogs.cpp decl). Decl-only here: this moc TU touches
    // no members/statics, so codegen-neutral. Was absent, misstating
    // class storage vs canonical header/sibling TU.
    static SetFanDialog *instSetFanDialog;
    // .symtab: _ZN12SetFanDialog16staticMetaObjectE 16B OBJECT
    // .rodata sec15; QMetaObject is 4 ptrs (super/stringdata/data/
    // extradata) = 16B.
    typedef char staticMetaObject_size_must_be_16B[(sizeof(staticMetaObject) == 16) ? 1 : -1];
    // _ZN12SetFanDialog25staticMetaObjectExtraDataE @0x003e1c20, 8B
    // OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x0026d9b9}; SMO word3 extradata (Qt 4.8.6 moc extra-data
    // block). Real type is QMetaObjectExtraData {objects*,
    // static_metacall} (qobjectdefs.h, 8B ARM32), canonical per
    // ff_batch11_dialogs.cpp SetFanDialog -- the former
    // void*const[2] was a conflicting cross-TU type for this
    // symbol (same 8B size/mangling, codegen-neutral; lone
    // void* would be 4B). When real Qt headers are included
    // ::QMetaObjectExtraData already exists, so reuse it.
    // Decl-only here (moc TU touches no statics), codegen-neutral;
    // was absent, misstating .rodata storage vs SetFanDialog.h.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
    static const ::QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata
#else
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata
#endif
    typedef char staticMetaObjectExtraData_size_must_be_8B[(sizeof(staticMetaObjectExtraData) == 8) ? 1 : -1];
    ::Ui_SetFanDialog *ui; // +0x14 (ctor str [this,#20] @0x19a9d4; canonical ::Ui_SetFanDialog per SetFanDialog.h)
    // +0x18: ctor strb 0,[this,#24] @0x19ab34 (1B zero-init slot,
    // semantic name unattested in any TU/.symtab -- do not guess;
    // canonical include/classes/SetFanDialog.h spelling).
    uint8_t m_zeroInit_18;         // +0x18 (strb 0 @0x19ab34 only)
    uint8_t pad_19[0x1c - 0x19];   // +0x19..+0x1b alignment to float
    float m_chamberSpeed;   // +0x1c
    SerialObject *m_serial; // +0x20
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void on_clearFanSwitch_clicked();
    void on_toolButton_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 4, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 4;
        }
        return _id;
    }
};
// Offset pins (ctor @0x19a9b0: ui+0x14, strb+0x18, m_chamberSpeed+0x1c, m_serial+0x20).
// typedef-char form: TU default cflags lack -std=gnu++11, so
// static_assert is unavailable here (cf. ff_batch10_small.cpp pins).
typedef char SetFanDialog_ui_at_0x14[__builtin_offsetof(SetFanDialog, ui) == 0x14 ? 1 : -1];
typedef char SetFanDialog_m_chamberSpeed_at_0x1c[__builtin_offsetof(SetFanDialog, m_chamberSpeed) == 0x1c ? 1 : -1];
typedef char SetFanDialog_m_serial_at_0x20[__builtin_offsetof(SetFanDialog, m_serial) == 0x20 ? 1 : -1];
typedef char Ui_SetFanDialog_onePagewidget_at_0x00[__builtin_offsetof(Ui::SetFanDialog, onePagewidget) == 0x00 ? 1 : -1];
typedef char Ui_SetFanDialog_labelChamberFan_at_0x04[__builtin_offsetof(Ui::SetFanDialog, labelChamberFan) == 0x04 ? 1 : -1];
typedef char Ui_SetFanDialog_toolButton_at_0x1c[__builtin_offsetof(Ui::SetFanDialog, toolButton) == 0x1c ? 1 : -1];
typedef char Ui_SetFanDialog_size_0x20[sizeof(Ui::SetFanDialog) == 0x20 ? 1 : -1];
// ADDRESS: FIRMWAREEXE 0x0026d998
// SYMBOL: _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d9b8
// SYMBOL: _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SetFanDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SetFanDialog *_t = static_cast<SetFanDialog *>(_o);
        switch (_id) {
        case 0: _t->on_chamberDec_clicked(); break;
        case 1: _t->on_chamberInc_clicked(); break;
        case 2: _t->on_clearFanSwitch_clicked(); break;
        case 3: _t->on_toolButton_clicked(); break;
        default: ;
        }
    }
}

void qt_static_metacall_part0(QObject *_o, int _id)
{
    SetFanDialog::qt_static_metacall(_o, QMetaObject::InvokeMetaMethod, _id, 0);
}
