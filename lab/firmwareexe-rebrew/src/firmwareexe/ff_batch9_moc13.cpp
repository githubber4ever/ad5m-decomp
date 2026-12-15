// LIBRARY audit re-confirmed 2026-12-15 (rebrew 6.154.0,
// match-lib --dry-run): zero LIBRARY rows bound here (2
// FUNCTION rows: .part.1 RELOC 16B + wrapper EXACT 8B,
// first-party moc_selectDialog.cpp) and zero third-party
// bodies defined here -- Qt 4.8.6 is DT_NEEDED; its weak/
// template helpers are LIBRARY candidates for match-lib
// against staged Qt headers, never FUNCTION anchors in this
// TU. Toolchain-archive probes (libstdc++.a 5 matched 170B
// already LIBRARY, libc_nonshared.a 5 matched 96B —
// __libc_csu_init/fini + __stat/__fstat/stat64
// @0x003975d0..0x0039762c, under arm-linux-gnueabi/libc/usr/
// lib/, libgcc.a/libsupc++.a 0) touch none of this TU's VAs.
// Counts unchanged, libc_nonshared rows still absent from
// rebrew-functions.toml (apply writes the toml, outside this
// lane's file scope; no row here is affected).
// moc_selectDialog.cpp TU (-O2, default project cflags): SelectDialog
// qt_static_metacall only (0x2698c4 .part.1 + 0x2698d4 wrapper).
// Companions in the same stock moc_selectDialog.cpp unit (VA-contiguous
// 0x2698b0..0x269934, all -O2): metaObject @0x2698b0 in
// moc_meta_object.cpp, qt_metacast @0x2698dc + qt_metacall @0x269908
// in moc_metacast.cpp. moc_metacast.cpp also carries a decl-only
// in-TU qt_static_metacall body (no ADDRESS anchor there -- the
// bound/anchored copy is this TU; do not add a second anchor).
// moc_metacall.cpp holds only a decl-only SelectDialog stub, no
// body. Keep separate from the hand-written SelectDialog class TU
// (ff_batch11_dialogs.cpp), as in sibling moc TUs -- moc_* generated
// units stay distinct from class TUs.
// Consolidation re-verified 2026-12-14: .symtab VA audit confirms
// one stock moc_selectDialog.cpp unit split by bound-row ownership
// (qt_static_metacall here vs metaObject/qt_metacast/qt_metacall
// in moc_meta_object.cpp/moc_metacast.cpp, same -O2 flags); bodies
// are not moved across files (each companion's bound rows, stub
// hierarchy, and IPA clone numbering stay with their current TU;
// rehome would need a rebrew rebind plus re-verifying the
// .part.1 IPA split here) -- header below is the in-TU
// consolidation verdict, no VA moved.
// The untracked in-TU qt_metacall + _b9_seed helpers below exist solely
// to give GCC 4.9 IPA the call edges that emit the .part.1 split (see
// stock-split note); do not remove them without re-verifying both rows.
#include <stdint.h>

// Stock 16B .rodata (_ZN12SelectDialog16staticMetaObjectE
// @0x3d83c0 sz16: {superdata,stringdata,data,extradata}; moc03
// stub shape) -- enum-only stub typed the SMO decl below at 1B.
// Declared-only here, so no code emits either way.
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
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
// .symtab: _ZTI12SelectDialog @0x3d847c (12B, .rodata) base word
// 0x6a17f0 = _ZTI7QDialog; _ZTV12SelectDialog @0x3d8488 (264B)
// word2 metaObject @0x2698b0, word3 qt_metacast @0x2698dc, word4
// qt_metacall @0x269908, word5 D1 @0xcf188, word6 D0 @0xcf330
// (vtable words carry Thumb bit: @0x2698b1/@0x2698dd/@0x269909/
// @0xcf189/@0xcf331).
// _ZN12SelectDialog16staticMetaObjectE @0x3d83c0 (16B):
// [superdata 0x6a14c8, stringdata @0x3d83d0, data @0x3d8408,
// extraData @0x3d8590 (8B: [0, qt_static_metacall wrapper
// @0x2698d4])]. This TU emits none of those objects (stub-only
// types, no key function) -- evidence only, do not emit here.
// ff_batch9_qwidget_thunks.cpp _ZThn8_N12SelectDialogD1Ev/D0Ev
// @0xcf328/@0xcf344 (both 8B) prove the QWidget offset 8;
// ff_batch11_dialogs.cpp declares
// SelectDialog(Icon_Type, QString, QString, QString, QWidget*).
// Slots are moc stringdata order (qt_meta_stringdata_SelectDialog
// @0x3d83d0: on_close_clicked(), on_confirm_clicked();
// qt_meta_data @0x3d8408: 2 methods, 0 signals, flags 0x08 private
// slot) -- case 0/1 below match .part.1 branches @0x2698ca (on_confirm
// @0xcf16c) / @0x2698d0 (on_close @0xcf184 via tail).
// Layout (ff_batch11_dialogs/canonical): QDialog base 0x14 under real
// Qt; first derived field is Ui_SelectDialog *ui at +0x14 (ctor
// @0xcf34c: str [r4,#20] after operator new 0x14, setupUi @0xcf474).
// Stub hierarchy above is codegen-only (QObject stub is vptr-only,
// 4B, no d_ptr), so pad below puts ui at +0x14 in the stub view too,
// matching the binary ctor store; no member access in this TU, so
// the pad emits no code. Canonical real-Qt layout (ff_batch11_dialogs.cpp
// SelectDialog : QDialog, sizeof(QDialog)=0x14): Ui_SelectDialog *ui
// is the first derived field at +0x14 (ctor @0xcf34c str [r4,#20]);
// dialogs TU spells the gap as pad_14[0x18-0x14] ahead of its ctor
// decl. Here the gap is stubGapToUi14 (stub-view spelling, not a
// binary field name -- no member access in this TU). Stub qt_metacall is slot 0, not binary
// slot 2 (metaObject/qt_metacast/qt_metacall) -- aligning it flips
// qt_static_metacall to NEAR_MATCHING (IPA clone renumbering, cf.
// moc14 note); no virtual call through this stub occurs in this TU.
// _b9_dummy0/1 externs removed: no such symbols in firmwareExe
// .symtab (grep count 0); they emitted undefined _Z10_b9_dummy0v/1v
// with no binary counterpart (cf. ff_batch9_moc14.cpp/moc20.cpp).
// _b9_seed/_b9_seed_caller retained: removing them renumbers the
// qt_static_metacall IPA clone (.part.1 -> .part.0 in Linaro GCC
// 4.9.4) and drops the EXACT row's symbol name.
static void _b9_seed(int c, int id) { (void)c; (void)id; }
namespace Ui {
class SelectDialog;
} // namespace Ui
// Ui is Ui::SelectDialog throughout (ff_batch11_mainwindow.cpp /
// ff_batch11_dialogs.cpp: Ui::SelectDialog *ui +0x14, new 20B Ui
// in ctor @0xcf34c); this moc TU keeps the stub QDialog (4B) so the
// .part.1 IPA split below is unchanged, and spells ui with the
// canonical Ui:: type (no ui access here, codegen-identical).
class SelectDialog : public QDialog {
public:
    uint8_t stubGapToUi14[0x10]; // stub-view gap: stub QDialog 4B -> ui at +0x14 (binary ctor @0xcf34c str [r4,#20]; real QDialog is 0x14)
    Ui::SelectDialog *ui; // +0x14 (ctor @0xcf34c str [r4,#20])
    // _ZN12SelectDialog16staticMetaObjectE @0x3d83c0 (16B .rodata;
    // include/classes/SelectDialog.h, ff_batch11_dialogs.cpp
    // canonical). Declared-only here: this TU emits none of the
    // SMO/TI/TV objects (see header note), no code emitted.
    static const QMetaObject staticMetaObject;
    // _ZN12SelectDialog25staticMetaObjectExtraDataE @0x3d8590
    // (8B OBJECT GLOBAL HIDDEN .rodata sec15: [0, qt_static_metacall
    // wrapper @0x2698d4]; SMO word4 points here). Real Qt4 type is
    // QMetaObjectExtraData {objects*, static_metacall} (qobjectdefs.h,
    // 8B ARM32; moc03/machine_info.cpp precedent) -- void*[2] typed
    // the words but not the struct. Declared-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // _ZN12SelectDialog16instSelectDialogE @0x6a1dd0 (4B OBJECT
    // GLOBAL .bss sec26; canonical ff_batch11_dialogs.cpp spelling:
    // `static SelectDialog *instSelectDialog;`). Declared-only here.
    static SelectDialog *instSelectDialog;
    void on_close_clicked();
    void on_confirm_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char SelectDialog_QMetaObject_size_must_be_0x10[sizeof(QMetaObject) == 0x10 ? 1 : -1];
typedef char SelectDialog_ExtraData_size_must_be_0x08[sizeof(SelectDialog::QMetaObjectExtraData) == 0x08 ? 1 : -1];
#endif

// ============================================================
// moc_selectDialog.cpp TU — qt_static_metacall (0x002698c4 .part.1 +
// 0x002698d4 wrapper); companions metaObject/qt_metacast/qt_metacall
// stay in moc_meta_object.cpp/moc_metacast.cpp (see header).
// ============================================================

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
// SelectDialog::qt_metacall is defined/tracked in moc_metacast.cpp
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
// below (untracked here; tracked copy lives in moc_metacast.cpp) gives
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
