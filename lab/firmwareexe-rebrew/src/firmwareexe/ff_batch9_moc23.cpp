// TU boundary (consolidation review): moc_UpdateMainDialog.cpp unit --
// qt_static_metacall @0x0026cf78 (.part.1) + 0x0026d004 only, -O2 per
// rebrew-functions.toml, matching moc_metacall.cpp flags. Companion
// qt_metacall @0x0026d078 stays in moc_metacall.cpp (VA-ordered there);
// do not merge the two TUs: _b9_seed below pins .part.1 numbering.
// First-party FlashForge FUNCTIONs (moc-generated dispatch, kind=
// "FUNCTION" in rebrew-functions.toml: 1 RELOC + 1 EXACT). The former
// unanchored duplicate bodies in moc_metacast.cpp (same -O2 flags)
// were deleted and both TUs re-verified (92 RELOC here-kept TU,
// EXACT+RELOC in this TU); do not re-anchor them in moc_metacast.cpp
// (would duplicate VAs; binding stays here per .symtab FILE
// moc_updateMainDialog.cpp @0x0026cf79). The unanchored
// UpdateMainDialog::qt_metacall body below is likewise load-bearing
// only in this TU (IPA clone numbering); the anchored row for
// 0x0026d078 stays in moc_metacall.cpp. Do not fold this 2-row TU
// into moc_metacast.cpp: `source rehome ...:qt_static_metacall`
// truncates qualified C++ names (see ff_batch7_app.cpp header), and
// the .part.1 clone is pinned by _b9_seed here.
// Root cause (re-probed 2026-12-14): rebrew-project.toml sets no
// source_ext (.c-only discovery) -- rebind refuses every .cpp and
// `source merge` skips .cpp inputs. Flags are compatible (-O2
// default in both TUs; moc_metacast's 4 -ffunction-sections rows
// are other classes); the move needs source_ext=".cpp" plus
// qualified-name rehome from the toml/config owner.
// Re-probed 2026-12-14 (AUTO_FIX consolidation run, rebrew 6.154.0):
// `source rehome --from ff_batch9_moc23.cpp --to moc_metacast.cpp`
// and the no-colon VA form still report "does not define
// UpdateMainDialog::qt_static_metacall" (same C++-member binding
// blindness as ff_batch9_app_o2c.cpp: even a self-rehome of an
// anchored body fails). Keep this TU as the moc_updateMainDialog.cpp
// home until source_ext=".cpp" lands.
// Re-probed again 2026-12-14 (AUTO_FIX consolidation run, rebrew
// 6.154.0, scratch copies): with the body duplicated unanchored
// into moc_metacast.cpp, `--from ff_batch9_moc23.cpp --to
// moc_metacast.cpp` still fails with the same message; the
// short-name form (`0x26cf78=...:qt_static_metacall`) is accepted
// but rewrites the row to name="qt_static_metacall"/
// symbol="_qt_static_metacall", after which `test` skips it;
// `source organize review` on the pair stays
// safe_to_reorganize=false. No rebrew path moves these two rows
// without corrupting their qualified names, so keep this TU.
// Re-probed 2026-12-15 (rebrew 6.154.0, --dry-run): even a
// self-rehome of the anchored body fails --
// `0x0026cf78=src/firmwareexe/ff_batch9_moc23.cpp` reports "does
// not define UpdateMainDialog::qt_static_metacall" -- confirming
// the blocker is rebrew's C++-member binding, not this TU's
// layout; the 2 rows still verify RELOC+EXACT here, unchanged.
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Stock _ZN16UpdateMainDialog16staticMetaObjectE @0x3dfaf0, 16B (.rodata).
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock Qt 4.8.6 order (ff_batch9_moc03.cpp _ZTV11FlashConfig
    // @0x3dc0f8, ff_batch9_moc17.cpp _ZTV4Home): metaObject,
    // qt_metacast, qt_metacall (slot 2, +0x08). Declaring only
    // qt_metacall puts it at slot 0 here; this TU emits no vtable
    // (key function metaObject lives in moc_meta_object.cpp) and no
    // virtual call goes through this stub, so qt_static_metacall
    // codegen is unaffected. Kept slot-0 per ff_batch9_moc14.cpp
    // warning: aligning renumbers the .part.1 IPA clone pinned by
    // _b9_seed below -- documented, not reordered.
    // Verified 2026-12-14: full-order stub regresses the 8B EXACT
    // row to NEAR_MATCHING 7/8B even though .part.1 stays RELOC,
    // so slot-0 stub is load-bearing for this TU's clone numbering.
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// True chain QWidget:QObject, QDialog:QWidget per moc_meta_object.cpp
// (UpdateMainDialog), moc_metacall.cpp (QDialog::qt_metacall hop below)
// and ff_batch9_qwidget_thunks.cpp (_ZTI16UpdateMainDialog base
// _ZTI7QDialog, SMO superdata QDialog's). Empty QWidget intermediate
// adds no members, so qt_metacall/static_metacall codegen is unchanged.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// _b9_dummy0/1 externs removed: no such symbols in firmwareExe
// .symtab (cf. ff_batch9_moc22.cpp); they emitted undefined
// _Z10_b9_dummy0v/_Z10_b9_dummy1v with no binary counterpart.
// _b9_seed/_b9_seed_caller retained: removing them renumbers the
// qt_static_metacall IPA clone (.part.1 -> .part.0 in Linaro GCC
// 4.9.4) and drops the EXACT row's symbol name.
static void _b9_seed(int, int) {}
class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    // _ZN16UpdateMainDialog25staticMetaObjectExtraDataE @0x003dff08, 8B
    // OBJECT GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x0026d005} (Qt4 moc extra-data block, SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h). Decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Qt4 signals @moc indices 0..3 (include/classes/UpdateMainDialog.h
    // staticMetaObject; qt_static_metacall below activates them directly).
    // Decl-only: definitions live in moc_ui_signals.cpp; defining here
    // would emit duplicate _ZN16UpdateMainDialog... bodies.
    void sig_updateProgress();
    void sig_showProgressBar();
    void sig_hideProgressBar();
    void sig_findNewFirmware();
    void updateProgress();
    void showProgressBar();
    void hideProgressBar();
    void findNewFirmware();
    void showCheckProgress();
    void on_btnRecord_clicked();
    void on_btnLogs_clicked();
    void on_btnUpdate_clicked();
    void on_btnUpdateForce_clicked();
    void on_btnNo_clicked();
    void on_restart_clicked();
    void on_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cf78
// SYMBOL: _ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026d004
// SYMBOL: _ZN16UpdateMainDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void UpdateMainDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        UpdateMainDialog *_t = static_cast<UpdateMainDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: QMetaObject::activate(_t, &staticMetaObject, 2, 0); break;
        case 3: QMetaObject::activate(_t, &staticMetaObject, 3, 0); break;
        case 4: _t->updateProgress(); break;
        case 5: _t->showProgressBar(); break;
        case 6: _t->hideProgressBar(); break;
        case 7: _t->findNewFirmware(); break;
        case 8: _t->showCheckProgress(); break;
        case 9: _t->on_btnRecord_clicked(); break;
        case 10: _t->on_btnLogs_clicked(); break;
        case 11: _t->on_btnUpdate_clicked(); break;
        case 12: _t->on_btnUpdateForce_clicked(); break;
        case 13: _t->on_btnNo_clicked(); break;
        case 14: _t->on_restart_clicked(); break;
        case 15: _t->on_cancel_clicked(); break;
        default: ;
        }
    }
}
int UpdateMainDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16) qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }
