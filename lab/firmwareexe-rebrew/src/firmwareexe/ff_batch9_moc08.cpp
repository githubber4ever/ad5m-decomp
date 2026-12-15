// TU layout: moc_maintenanceDialog.cpp unit (class-owned moc TU,
// STT_FILE per tools/cpp_elf_import.py tus: 5 funcs/134B —
// metaObject @0x0026df39 (20B), qt_static_metacall .part.0
// @0x0026df4c, qt_static_metacall @0x0026df64, qt_metacast
// @0x0026df6d, qt_metacall @0x0026df98, VA-contiguous, all -O2).
// .part.0 is LOCAL in moc_maintenanceDialog.cpp (.symtab FILE
// segment); the non-.part qt_static_metacall is GLOBAL/HIDDEN
// (.symtab 0x0026df65, Thumb bit set; toml/anchor VA 0x0026df64).
// Attribution (verified 2026-12-14): both anchored rows here are
// kind=FUNCTION (first-party moc TU, not LIBRARY) — .part.0
// RELOC 24B, non-.part EXACT 8B; Qt 4.8.6 template/weak LIBRARY
// rows live in the toml match-lib set, never as FUNCTION here.
// Consolidation 2026-12-14: this TU keeps only its
// two .part.0/non-.part bodies anchored; qt_metacall below stays
// unanchored (it forces the .part.0 split, moc05 precedent, VA
// 0x0026df98 bound in moc_metacall.cpp), and metaObject/metacast
// stay bound in moc_meta_object.cpp/moc_metacast.cpp — folding
// them in would duplicate/move bound VAs across TUs. All five
// bodies are one original moc TU; the split in this tree is by
// toml row binding only, and reunifying needs a rebrew rehome
// per VA (never hand-edited toml), out of writable scope here.
// Consolidation re-probed 2026-12-14 (this lane): folding
// MaintenanceDialog::qt_metacast (0x0026df6c, bound in
// moc_metacast.cpp) into this moc_maintenanceDialog TU was
// attempted and reverted: anchor move refused ("address anchor
// conflicts with stored source binding moc_metacast.cpp");
// `source rehome` refuses ("does not define ...::qt_metacast"
// pre-move) and `binding rebind` refuses .cpp roots. Body stays
// in moc_metacast.cpp until a toml-scoped lane rehomes it. No VA
// moved this run; qt_metacall/metaObject companions likewise stay.
// Consolidation re-probed 2026-12-15 (this lane, planner-verified):
// `tools/cpp_elf_import.py consolidate` (with --rebrew-toml) plans
// moc_maintenanceDialog.cpp -> moc_maintenance_dialog.cpp
// conflict-free (5/5 matched, -O2-only, movable here
// 0x0026df4c/0x0026df64; companions bound in moc_meta_object.cpp/
// moc_metacast.cpp/moc_metacall.cpp), yet rebrew 6.154.0 (on
// PATH via .venv) refuses the member rehome (same-file dry-run
// for 0x0026df4c: "does not define
// MaintenanceDialog::qt_static_metacall") and folding companions
// in would duplicate bound VAs, so this TU stays as the
// 2-anchor .part.0/non-.part split until a toml-scoped lane
// rehomes all five. Bodies unchanged; re-verified by direct
// Linaro 4.9.4 compile at stock sizes.
// Re-probed 2026-12-15 (rebrew 6.154.0 on PATH via .venv): same
// refusal as above stands; folding the three companions in
// needs moc_meta_object.cpp (its metaObject body does not
// define qt_static_metacall) plus moc_metacast.cpp/
// moc_metacall.cpp (outside scope). No VA moved.
// Probe corrected 2026-12-15 (rebrew 6.154.0): bare rehome
// (@0x26df4c, no :NAME) still refused ("does not define
// MaintenanceDialog::qt_static_metacall"), but bare-:NAME
// (:qt_static_metacall) same-file dry-run succeeds for both
// 0x26df4c/.part.0 and 0x26df64 — applying it would rename
// rows to qt_static_metacall/_qt_static_metacall, corrupting
// mangled FUNCTION rows. Qualified Class::member is parsed as
// a second path. Cross-file moc_maintenance_dialog.cpp move
// still needs new TU path + toml writes outside scoped paths;
// companions stay in moc_meta_object/moc_metacast/moc_metacall.
// No VA moved. Bodies unchanged; verified 2/2 (RELOC+EXACT).

#include <stdint.h>
#include <stddef.h>

// Qt 4.8.6 QString is a single Data* (4B ARM32), matching the
// +0x18 slot (ff_batch7_ui.cpp: QString maintenanceText +0x18).
// Moc bodies here touch no members, so this is layout-only.
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#else
class QString {
public:
    struct Data *d; // +0x00 (4B, qstring.h:618; ff_batch7_ui.cpp stub)
};
#endif

struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN17MaintenanceDialog16staticMetaObjectE
    // @0x3e2ed8 is 16B OBJECT .rodata (superdata/stringdata/data/extraData);
    // empty stub understated size (ff_batch9_moc05/moc19 precedent).
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    enum Call { InvokeMetaMethod = 0 };
    // Upstream qobject.h: QString tr(const char *s, const char *c = 0)
    // const; setMaintenanceText (@0x1a7d9c) calls it on
    // &staticMetaObject via PLT _ZNK11QMetaObject2trEPKcS1_.
    // Declared here (TU-local stub) so the call mangles upstream;
    // it is never defined in this TU.
    QString tr(const char *s, const char *c = 0) const;
};

class QObject {
public:
    // Binary slot order per _ZTV17MaintenanceDialog (0x3e2fd0, 264B
    // .rodata): metaObject, qt_metacast, qt_metacall, D1, D0, ...
    // Declaring only qt_metacall put it in slot 0 instead of slot 2
    // (+0x08 from vptr); moc03/moc05 use this same declaration.
    // No virtual ~QObject here: declaring it makes GCC emit local
    // dtor thunks for the vtable slots, shifting qt_static_metacall
    // .part.0 (moc05 precedent). Destructor slots are key-function
    // (metaObject) TU business, as in stock moc_maintenanceDialog.cpp.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QWidgetData;
class QObjectData;
// Single-inheritance projection (ff_batch10_serial_free2.cpp QWidget
// precedent): real QWidget is QObject+QPaintDevice multiple
// inheritance, but spelling the second base here shifts painters/
// data/ui offsets (verified: sizeof grows, pins fail) because this
// TU's QObject is vptr-only (4B, no d_ptr slot, moc05 precedent).
// Moc bodies touch no members; keep the offset-exact flat head:
// d_ptr@+0x04, QPaintDevice vptr@+0x08, painters@+0x0c, data@+0x10,
// ui@+0x14 (ff_batch7_ui.cpp canonical absolute offsets).
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // Non-virtual (stock _ZN7QWidget10setEnabledEb at PLT 0x322d8):
    // declared on QWidget so QToolButton below inherits it without
    // a hiding _ZN11QToolButton10setEnabledEb redeclaration (absent
    // from firmwareExe .symtab; camera_ui.cpp/ff_batch7_ui.cpp precedent).
    void setEnabled(bool enable);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // Upstream Qt 4.8.6 head beneath ui@+0x14 (ff_batch7_ui.cpp canonical:
    // QObject 8B, QPaintDevice 8B at +0x08, QWidgetData *data at +0x10).
    // This TU's QObject spells only the vptr (4B), so the +0x04 slot
    // carries d_ptr space; absolute offsets match canonical exactly.
    // Layout-identical to former pad_04[0x10]; moc bodies touch no
    // members, so codegen is unchanged.
    QObjectData *d_ptr;          // +0x04 (QObjectData* slot space, qobject.h d_ptr)
    void *qpaintdevice_vptr;     // +0x08 (QPaintDevice subobject vptr)
    uint16_t painters;           // +0x0c (QPaintDevice::painters ushort, qpaintdevice.h:109)
    uint16_t painters_pad;       // +0x0e..+0x0f alignment gap before data@+0x10
    QWidgetData *data;           // +0x10 (QWidgetData* `data`, qwidget.h)
};

enum Enum_Maintenance_Page {
    MAINT_PAGE_0 = 0,
    MAINT_PAGE_1 = 1
};

// Ui_MaintenanceDialog layout evidenced by setupUi @0x1a8304 and
// setMaintenanceText @0x1a7d9c (ff_batch7_ui.cpp owns the canonical
// UiMaintenanceDialog; this TU-local spelling keeps the same slot
// offsets without cross-TU type coupling): widget@+0, label@+4,
// previous@+8, next@+12, close@+16.
class QLabel {
public:
    void setText(const QString &text); // _ZN6QLabel7setTextERK7QString
};
class QToolButton : public QWidget {
    // Inherits QWidget::setEnabled(bool) (_ZN7QWidget10setEnabledEb,
    // PLT 0x322d8 in setMaintenanceText); a redeclaration here would
    // hide it as _ZN11QToolButton10setEnabledEb (no such .symtab symbol).
};
// Canonical name/type per ff_batch7_ui.cpp UiMaintenanceDialog
// (setupUi @0x1a8304: widget via _ZN7QWidgetC1E PLT 0x313e8, so
// QWidget*, not void*): renamed from TU-local MaintenanceDialogUi.
struct UiMaintenanceDialog {
    QWidget *widget;       // +0x00 "widget" (QWidget ctor, ff_batch7_ui.cpp)
    QLabel *label;         // +0x04 "label" (setText @0x1a7e0c/@0x1a7e86)
    QToolButton *previous; // +0x08 "previous" (setEnabled @0x1a7e20/@0x1a7e8a via [ui,#8])
    QToolButton *next;     // +0x0c "next" (setEnabled @0x1a7e16/@0x1a7e9a via [ui,#12])
    QToolButton *close;    // +0x10 "close"
};

class MaintenanceDialog : public QDialog {
public:
    // Stock SMO _ZN17MaintenanceDialog16staticMetaObjectE @0x3e2ed8
    // 16B (super _ZN7QDialog16staticMetaObjectE; ff_batch7_ui.cpp
    // TI/SMO comment, moc_meta_object.cpp metaObject TU); declaring
    // it matches every sibling moc TU (ff_batch9_moc19/ff_batch9_moc05
    // precedent) and is codegen-neutral here (no moc body touches it).
    // TI _ZTI17MaintenanceDialog @0x3e2fc4 base _ZTI7QDialog.
    static const QMetaObject staticMetaObject;
    // Singleton _ZN17MaintenanceDialog21instMaintenanceDialogE
    // @0x6a22c4 4B .bss (include/classes/MaintenanceDialog.h canonical;
    // ff_batch7_app.cpp). Declared-only here (moc bodies touch no
    // members), so codegen-neutral.
    static MaintenanceDialog *instMaintenanceDialog;
    // Canonical layout per ff_batch7_ui.cpp (ui/on_*_clicked/page);
    // the moc bodies below touch no members, so this is layout-only.
    UiMaintenanceDialog *ui;      // +0x14 (canonical UiMaintenanceDialog, ff_batch7_ui.cpp)
    QString maintenanceText;      // +0x18 (Qt 4.8.6 QString Data*; ff_batch7_ui.cpp)
    Enum_Maintenance_Page page;   // +0x1c

    void on_next_clicked();
    void on_close_clicked();
    void on_previous_clicked();
    void setMaintenanceText(Enum_Maintenance_Page p);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Layout pins: rows here are plain -O2 (no -std=gnu++11), so
// static_assert(C++11) is unavailable (ff_batch9_moc09/moc10
// precedent); sizeof pins via typedef-array are codegen-neutral.
typedef char moc08_painters_off[(offsetof(QDialog, painters) == 0x0c) ? 1 : -1];
typedef char moc08_data_off[(offsetof(QDialog, data) == 0x10) ? 1 : -1];
typedef char moc08_ui_off[(offsetof(MaintenanceDialog, ui) == 0x14) ? 1 : -1];
typedef char moc08_text_off[(offsetof(MaintenanceDialog, maintenanceText) == 0x18) ? 1 : -1];
typedef char moc08_page_off[(offsetof(MaintenanceDialog, page) == 0x1c) ? 1 : -1];
typedef char moc08_smo_size[(sizeof(QMetaObject) == 0x10) ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x0026df4c
// SYMBOL: _ZN17MaintenanceDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026df64
// SYMBOL: _ZN17MaintenanceDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// Unanchored qt_metacall (VA 0x0026df98, bound in moc_metacall.cpp):
// kept here only so this TU's qt_static_metacall keeps its .part.0
// split; do not anchor it in this file.
void MaintenanceDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        MaintenanceDialog *_t = static_cast<MaintenanceDialog *>(_o);
        switch (_id) {
        case 0: _t->on_next_clicked(); break;
        case 1: _t->on_close_clicked(); break;
        case 2: _t->on_previous_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int MaintenanceDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}

