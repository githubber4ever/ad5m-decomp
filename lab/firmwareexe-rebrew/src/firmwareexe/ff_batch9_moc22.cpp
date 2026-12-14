// TU boundary (consolidation review): moc qt_static_metacall bodies
// for PlayCameraVideo (moc_playCameraVideo.cpp STT_FILE unit
// 0x0026cc3c .part.1 + 0x0026cc88), PrintCompleteDialog
// (moc_printCompleteDialog.cpp: 0x002699e8), ShowBigPicture
// (moc_showBigPicture.cpp: 0x0026cb64) and QrencodeApp
// (moc_qrencodeApp.cpp: 0x0026e104), all -O2 per
// rebrew-functions.toml. Stock STT_FILE df lines: moc_settings 1870,
// moc_printCompleteDialog 1918, moc_showBigPicture 2051,
// moc_playCameraVideo 2059, moc_qrencodeApp 2181 -- four distinct
// original moc units, kept in one rebrew TU only because the
// PlayCameraVideo .part.1 pin below is load-bearing (see
// review-loop note). Splitting QrencodeApp @0x0026e104 to its own
// moc_qrencodeApp.cpp-shaped TU needs a `rebrew source rehome`
// (toml-owner lane) plus a new file outside this TU's scope; the
// body itself is TU-order-independent (18-insn TBB dispatch,
// 46B, verified identical standalone). The latter three were
// rehomed from ff_batch7_app.cpp (mixed-class -O2 leftover TU).
// qt_metacall
// dispatcher @0x0026ccdc stays in moc_metacall.cpp; sig_* emitters
// @0x0026cc90/0x0026cca0 stay in moc_ui_signals.cpp, qt_metacast
// @0x0026ccb0 in moc_metacast.cpp, and app slots stay in
// camera_ui.cpp. _b9_seed below pins the
// PlayCameraVideo .part.1 clone numbering, so do not inline it.
// review-loop: keep - body/declaration order here is load-bearing:
// reordering PlayCameraVideo::qt_static_metacall after the
// PrintCompleteDialog/ShowBigPicture bodies (or removing the
// unanchored PlayCameraVideo::qt_metacall body below) renumbers
// its IPA clone (.part.1 -> EXTRACT_ERROR, base thunk ->
// SIZE_MISMATCH 1/8B, verified 2026-12-13); VA order is therefore
// intentionally not applied in this TU.

#include <stdint.h>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // 16B per .symtab: first-party moc staticMetaObject symbols are
    // sec15 (.rodata) OBJECT 16B (e.g. PlayCameraVideo @0x3def68);
    // Qt-core bases are sec26 (.bss) OBJECT 16B COPY relocs instead
    // (QObject @0x6a14b8, QDialog @0x6a14c8, QWidget @0x6a1820);
    // fields per moc_meta_object.cpp canonical stub.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    // First-party moc FUNCTIONs (kind="FUNCTION", 1 EXACT + 4 RELOC);
    // activate is an external QtCore call, not defined here.
    static void activate(class QObject *sender,
                         const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock slots 0..2 (_ZTV* = metaObject, qt_metacast, qt_metacall,
    // then D1/D0: _ZTV15PlayCameraVideo @0x3df128 264B slots 3/4).
    // ~QObject() omitted: declaring it here flips the 8B
    // qt_static_metacall thunk to NEAR_MATCHING (7/8B) -- D1/D0
    // slots are not modelled in this TU (no dtor defined/emitted).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// True Qt chain (moc_metacall.cpp/moc_metacast.cpp/
// ff_batch9_qwidget_thunks.cpp): QDialog : QWidget : QObject.
// Former QDialog : QObject here skipped QWidget, contradicting
// _ZTV15PlayCameraVideo (264B, QWidget/QDialog slots).
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Stub layouts for the rehomed moc bodies below (PrintCompleteDialog/
// ShowBigPicture : QDialog, QrencodeApp : QWidget per RTTI in
// ff_batch7_app.cpp); qt_metacall dispatchers stay in moc_metacall.cpp.

// PlayCameraVideo : public QDialog in firmwareExe: _ZTI15PlayCameraVideo
// @0x3df118 (12B) base slot = 0x6a17f0 = _ZTI7QDialog (12B); _ZTV15Play-
// CameraVideo @0x3df128 (264B) and qt_metacall's base hop at 0x0026ccdc
// agree. camera_ui.cpp/ff_batch11_print_wifi.cpp now also model it
// as QDialog (Ui_PlayCameraVideo* ui @+0x18, same offset either way:
// QDialog adds no non-virtual members).
// Bodies are EXACT (0x0026cc88) / RELOC (0x0026cc3c).

// _b9_dummy0/1 removed: no such symbols in firmwareExe .symtab
// (verified absent); former externs emitted undefined
// _Z10_b9_dummy0v/_Z10_b9_dummy1v with no binary counterpart.
// _b9_seed/_b9_seed_caller are retained deliberately: removing them
// renumbers the qt_static_metacall IPA clone (.part.1 -> .part.0 in
// Linaro GCC 4.9.4) and drops the EXACT row's symbol name.
static void _b9_seed(int c, int id) { (void)c; (void)id; }
// Canonical members per camera_ui.cpp PlayCameraVideo (same
// offsets; Ui_* pointer at +0x18). Signals
// sig_copyFinished/sig_copyFail are meta methods 0/1 (activate
// cases 0/1 below; camera_ui.cpp bodies call them from
// copyFinished/copyFail thunks). Declared-only here
// (qt_static_metacall touches no field), so codegen-neutral.
// Offsets here: stub chain QDialog:QWidget:QObject carries only
// the 4B vptr (no d_ptr member in stubs), so pad0 is 0x14 to land
// ui at +0x18 -- the same absolute offset camera_ui.cpp reaches
// via its 0x14 pad. Do not "correct" to 0x10.
struct Ui_PlayCameraVideo;
class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    uint8_t pad0[0x14];
    Ui_PlayCameraVideo *ui; // +0x18 (camera_ui.cpp)
    void sig_copyFinished();
    void sig_copyFail();
    void on_back_clicked();
    void on_exportBtn_clicked();
    void on_delectBtn_clicked();
    void on_playBtn_clicked();
    void slot_copyFinished();
    void slot_copyFail();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026cc3c
// SYMBOL: _ZN15PlayCameraVideo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
// ADDRESS: FIRMWAREEXE 0x0026cc88
// SYMBOL: _ZN15PlayCameraVideo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PlayCameraVideo::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PlayCameraVideo *_t = static_cast<PlayCameraVideo *>(_o);
        switch (_id) {
        // qt_meta_data_PlayCameraVideo @0x3df028: 8 methods, 2 signals.
        // .part.1 (0x26cc3c) tbb order is 1,0,7,6,2,3,4,5 with cases
        // 0/1 = QMetaObject::activate(this,&staticMetaObject,0/1,0)
        // (staticMetaObject @0x3def68, r2=0/1 at 0x26cc50/0x26cc60).
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_back_clicked(); break;
        case 3: _t->on_exportBtn_clicked(); break;
        case 4: _t->on_delectBtn_clicked(); break;
        case 5: _t->on_playBtn_clicked(); break;
        case 6: _t->slot_copyFinished(); break;
        case 7: _t->slot_copyFail(); break;
        default: ;
        }
    }
    (void)_a;
}
int PlayCameraVideo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8) qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}
void _b9_seed_caller(int c, int id) { _b9_seed(c, id); if (c == 1) _b9_seed(0, id); }

class PrintCompleteDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_confirm_clicked();
    void on_next_clicked();
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class ShowBigPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_back_clicked();
    void on_exportBtn_clicked();
    void on_delectBtn_clicked();
    void copyFinished();
    void copyFail();
    void slot_copySuccessful();
    void slot_copyFailed();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class QrencodeApp : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    void showUserName(bool show);
    void showUserThum(bool show);
    void showNoNetwork();
    void connectLost();
    void onQrAutoRefresh();
    void on_back_clicked();
    void on_out_clicked();
    void on_refresh_clicked();
    void updateUserInfo();
    void onGetUserInfoResult(int res);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002699e8
// SYMBOL: _ZN19PrintCompleteDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void PrintCompleteDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PrintCompleteDialog *_t = static_cast<PrintCompleteDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: QMetaObject::activate(_t, &staticMetaObject, 2, 0); break;
        case 3: _t->on_confirm_clicked(); break;
        case 4: _t->on_next_clicked(); break;
        case 5: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026cb64
// SYMBOL: _ZN14ShowBigPicture18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// qt_meta_data_ShowBigPicture @0x3ded70: 7 methods, 2 signals (flags 5,5);
// methods 5,6 are slot_copySuccessful/slot_copyFailed (flags 0xa), stringdata
// @0x3decd0. Binary tbb dispatch: case5 -> 0x1760b8 slot_copySuccessful,
// case6 -> 0x1762a8 slot_copyFailed. copyFinished/copyFail @0x1760ac/0x1760b0
// are non-meta thunks to sig_copySuccessful/sig_copyFailed (signals 0/1).
void ShowBigPicture::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ShowBigPicture *_t = static_cast<ShowBigPicture *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_back_clicked(); break;
        case 3: _t->on_exportBtn_clicked(); break;
        case 4: _t->on_delectBtn_clicked(); break;
        case 5: _t->slot_copySuccessful(); break;
        case 6: _t->slot_copyFailed(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026e104
// SYMBOL: _ZN11QrencodeApp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void QrencodeApp::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        QrencodeApp *_t = static_cast<QrencodeApp *>(_o);
        switch (_id) {
        case 0: _t->on_back_clicked(); break;
        case 1: _t->on_out_clicked(); break;
        case 2: _t->on_refresh_clicked(); break;
        case 3: _t->updateUserInfo(); break;
        case 4: _t->onGetUserInfoResult(*reinterpret_cast<int *>(_a[1])); break;
        case 5: _t->onQrAutoRefresh(); break;
        default: ;
        }
    }
}
