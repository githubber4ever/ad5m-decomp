// TU boundary (consolidation review): moc qt_static_metacall bodies
// for PlayCameraVideo (moc_playCameraVideo.cpp STT_FILE unit
// 0x0026cc3c .part.1 + 0x0026cc88), PrintCompleteDialog
// (moc_printCompleteDialog.cpp: 0x002699e8), ShowBigPicture
// (moc_showBigPicture.cpp: 0x0026cb64), QrencodeApp
// (moc_qrencodeApp.cpp: 0x0026e104) and Settings
// (moc_settings.cpp: 0x00267d6c, tail below), bound rows use the
// project -O2 default per rebrew-functions.toml (Attribution: bound
// rows are first-party FUNCTION, not LIBRARY; the Settings row is
// sourceless pending a FUNCTION bind).
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0):
// `rebrew test ff_batch9_moc22.cpp --no-promote` shows 5 bound
// FUNCTION rows (4 RELOC + 1 EXACT, 74+8+78+72+46=278B; Settings
// @0x00267d6c RELOC 870B also reports from this TU's anchor but its
// toml row is nameless/file-less -- see below) and zero LIBRARY
// rows bound here. Consolidation blocked in-scope: splitting the
// five stock moc units (moc_settings/moc_printCompleteDialog/
// moc_showBigPicture/moc_playCameraVideo/moc_qrencodeApp per
// STT_FILE df above) into class-owned moc_*.cpp TUs needs toml-owner
// `source rehome` writes + new files outside this lane's writable
// scope, and the PlayCameraVideo .part.1 clone pin below is
// load-bearing (review-loop: keep). Bodies stay put; no VA moved.
// Stock STT_FILE df lines:
// moc_settings 1870,
// moc_printCompleteDialog 1918, moc_showBigPicture 2051,
// moc_playCameraVideo 2059, moc_qrencodeApp 2181 -- five distinct
// original moc units, kept in one rebrew TU only because the
// PlayCameraVideo .part.1 pin below is load-bearing (see
// review-loop note). Splitting QrencodeApp @0x0026e104 to its own
// moc_qrencodeApp.cpp-shaped TU needs a `rebrew source rehome`
// (toml-owner lane) plus a new file outside this TU's scope; the
// body itself is TU-order-independent (18-insn TBB dispatch,
// 46B, verified identical standalone). PrintCompleteDialog/
// ShowBigPicture/QrencodeApp were rehomed from ff_batch7_app.cpp
// (mixed-class -O2 leftover TU); Settings @0x00267d6c is anchored in
// this TU but its toml row is file-less (RELOC, measured 2026-12-14)
// and must not be reordered before PlayCameraVideo (same clone pin).
// Settings @0x00267d6c row cflags are -O2 -std=gnu++11
// -ffunction-sections (verification) vs project -O2 for the other
// five rows; its toml row is nameless/file-less, so short-name
// `source rehome 0x267d6c=...:qt_static_metacall --dry-run` fails
// "no function row" (re-verified this run) and `binding rebind
// 0x00267d6c <this file> --name Settings::qt_static_metacall
// --symbol _ZN8Settings18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// --dry-run` fails "outside the target/shared source discovery
// roots" (project source_ext unset -> .c-only discovery). Binding it
// here or moving it to a stock moc_settings.cpp TU therefore needs
// a toml-owner FUNCTION register/rebind; its pair
// Settings::qt_metacall @0x00268150 is bound in settings_ui.cpp
// (out of this TU's scope), so the moc_settings pair cannot
// consolidate here without that toml-owner write.
// qt_metacall
// dispatcher @0x0026ccdc stays in moc_metacall.cpp; sig_* emitters
// @0x0026cc90/0x0026cca0 stay in moc_ui_signals.cpp, qt_metacast
// @0x0026ccb0 in moc_metacast.cpp, and app slots stay in
// camera_ui.cpp. Settings decl below is the full 66-method
// qt4-metaobjects.txt order (8 signals cases 0..7 + 58 slots,
// qt_meta_data_Settings rev6, _ZL21qt_meta_data_Settings
// @0x3d5990 1380B sec15); cases 52 (doRecommendX) / 53
// (doRecommendY) dispatch via _t->doRecommendX/Y() here (method
// 43 here is startSavePrinter, per that string table).
// _b9_seed below pins the
// PlayCameraVideo .part.1 clone numbering, so do not inline it.
// review-loop: keep - body/declaration order here is load-bearing:
// reordering PlayCameraVideo::qt_static_metacall after the
// PrintCompleteDialog/ShowBigPicture bodies (or removing the
// unanchored PlayCameraVideo::qt_metacall body below) renumbers
// its IPA clone (.part.1 -> EXTRACT_ERROR, base thunk ->
// SIZE_MISMATCH 1/8B, verified 2026-12-13); VA order is therefore
// intentionally not applied in this TU.

#include <stdint.h>
#include <stdlib.h>

#if defined(__has_include) && __has_include(<QtCore/QBasicAtomicInt>)
#include <QtCore/QBasicAtomicInt>
#define MOC22_QT_ATOMIC 1
#else
// No Qt include path under this TU's recorded plain -O2 cflags:
// TU-local QBasicAtomicInt with the identical ldrex/sub/add/strex/
// teq loop (Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::ref/deref).
// __atomic_*_fetch alternative measured 2026-12-14 (in-class and
// out-of-line forms): Settings row drops 870/870B RELOC ->
// 116/844B SIZE_MISMATCH in this TU, so the inline loop stays
// (byte-pinned gate outranks zero-asm hygiene here).
#define MOC22_QT_ATOMIC 0
struct QBasicAtomicInt {
    int _q_value;
    inline bool ref();
    inline bool deref();
};
inline bool QBasicAtomicInt::ref() {
    register int newValue;
    register int result;
    asm volatile("0:\n"
                 "ldrex %[newValue], [%[_q_value]]\n"
                 "add %[newValue], %[newValue], #1\n"
                 "strex %[result], %[newValue], [%[_q_value]]\n"
                 "teq %[result], #0\n"
                 "bne 0b\n"
                 : [newValue] "=&r" (newValue),
                   [result] "=&r" (result),
                   "+m" (_q_value)
                 : [_q_value] "r" (&_q_value)
                 : "cc", "memory");
    return newValue != 0;
}
inline bool QBasicAtomicInt::deref() {
    register int newValue;
    register int result;
    asm volatile("0:\n"
                 "ldrex %[newValue], [%[_q_value]]\n"
                 "sub %[newValue], %[newValue], #1\n"
                 "strex %[result], %[newValue], [%[_q_value]]\n"
                 "teq %[result], #0\n"
                 "bne 0b\n"
                 : [newValue] "=&r" (newValue),
                   [result] "=&r" (result),
                   "+m" (_q_value)
                 : [_q_value] "r" (&_q_value)
                 : "cc", "memory");
    return newValue != 0;
}
#endif

struct QMetaObject {
    // Full Qt 4.8.6 Call enum (qobjectdefs.h:448-459, 10 values);
    // truncated stub disagreed with moc_metacall.cpp canonical and
    // with qt_metacall mangling (_ZN...CallE covers all enumerators).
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
    // Stock chain: _ZTI11QrencodeApp @0x3e365c (12B sec15) base
    // _ZTI7QWidget @0x6a1188, _ZTV11QrencodeApp @0x3e3668 (252B
    // sec15); _ZL24qt_meta_data_QrencodeApp @0x3e3598 (180B:
    // 6 methods, 0 signals) -- QWidget base hop in moc_metacall.
    // showUserName/showUserThum/showNoNetwork/connectLost below
    // are non-meta helpers (absent from qt_meta_data_*; present
    // as _ZN11QrencodeApp* .symtab FUNCs), not slots.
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

// QString stub (moc_settings.cpp TU @0x00267d6c): refcount copy +
// inline dtor shapes per slot cases at 0x267eda/0x267f1c
// (ldrex/add.w/strex inc loop; sub.w dec loop + free). Same stub
// form as ff_batch9_app_o2b.cpp (preAutoCalibration RELOC there);
// Qt path uses real QBasicAtomicInt ref/deref when include present,
// inline ldrex loop is the no-Qt fallback under plain -O2 cflags.
class QString {
public:
    struct Data {
        int ref;
        inline bool deref() {
            return reinterpret_cast<QBasicAtomicInt *>(&ref)->deref();
        }
    };
    Data *d;
    QString(const QString &other) : d(other.d) {
        reinterpret_cast<QBasicAtomicInt *>(&d->ref)->ref();
    }
    __attribute__((optimize("-fkeep-inline-functions"))) inline ~QString() { if (__builtin_expect(d->deref(), 0)) return; free(d); }
private:
    static void free(Data *data);
};

// Settings : QDialog (qt4-metaobjects.txt: 8 signals, 58 slots;
// qt_meta_data_Settings cases 0..7 = signals per moc order,
// staticMetaObject @0x3d5370). Declared-only (metacall touches no
// field); signatures per .symtab slot symbols.
class Settings : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void sig_homeFinished();
    void sig_doAutoCalibrationMesh(QString);
    void setMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_PidComplete();
    void sig_saveCfg();
    void doTranslationLabel();
    void doHomeFinished();
    void on_btnFlashCloud_clicked();
    void on_btnPrinterOs_clicked();
    void on_move_10_clicked();
    void on_move_50_clicked();
    void on_move_100_clicked();
    void on_move_y_up_clicked();
    void on_move_y_down_clicked();
    void on_move_x_left_clicked();
    void on_move_x_right_clicked();
    void on_move_home_clicked();
    void on_move_z_up_clicked();
    void on_move_z_down_clicked();
    void on_network_wifi_clicked();
    void on_network_eth_clicked();
    void on_network_host_clicked();
    void on_network_static_clicked();
    void on_network_mode_clicked();
    void on_tabWidget_currentChanged(int);
    void on_cameraPicture_clicked();
    void on_cameraVideo_clicked();
    void on_camera_clicked();
    void on_cameraSwitch_clicked();
    void on_video_clicked();
    void on_xyzMutex_clicked();
    void on_videoSwitch_clicked();
    void doCameraOpFinished(bool, bool);
    void on_start_clicked();
    void homeFirst();
    void doZCalibrationShowUI();
    void preAutoCalibration();
    void doAutoCalibration();
    void slot_doAutoCalibrationMesh(QString);
    void showBedMeshInfo(QString);
    void startSavePrinter();
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void on_internal_clicked();
    void on_external_clicked();
    void preTestShaper();
    void startTestShaper();
    void completeTestShaper();
    void completePidCalibrate();
    void doRecommendX();
    void doRecommendY();
    void on_btnBoxLevel_clicked();
    void on_btnBoxVitration_clicked();
    void doRemainTime();
    void doSaveCfg();
    void on_boxVitration_clicked();
    void on_boxLevel_clicked();
    void on_btnApp_clicked();
    void closeWaitDialog();
    void on_boxPid_clicked();
    void on_btnBoxPid_clicked();
    void on_move_test_clicked();
    void on_move_1_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00267d6c
// SYMBOL: _ZN8Settings18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Settings::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Settings *_t = static_cast<Settings *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: {
            QString _r = *reinterpret_cast<QString *>(_a[1]);
            void *_argv[] = { 0, &_r };
            QMetaObject::activate(_t, &staticMetaObject, 1, _argv);
            break;
        }
        case 2: _t->setMainWindowButtonEnable(*reinterpret_cast<bool *>(_a[1]),
                *reinterpret_cast<bool *>(_a[2]), *reinterpret_cast<bool *>(_a[3]),
                *reinterpret_cast<bool *>(_a[4]), *reinterpret_cast<bool *>(_a[5]),
                *reinterpret_cast<bool *>(_a[6])); break;
        case 3: QMetaObject::activate(_t, &staticMetaObject, 3, 0); break;
        case 4: QMetaObject::activate(_t, &staticMetaObject, 4, 0); break;
        case 5: QMetaObject::activate(_t, &staticMetaObject, 5, 0); break;
        case 6: QMetaObject::activate(_t, &staticMetaObject, 6, 0); break;
        case 7: QMetaObject::activate(_t, &staticMetaObject, 7, 0); break;
        case 8: _t->doTranslationLabel(); break;
        case 9: _t->doHomeFinished(); break;
        case 10: _t->on_btnFlashCloud_clicked(); break;
        case 11: _t->on_btnPrinterOs_clicked(); break;
        case 12: _t->on_move_10_clicked(); break;
        case 13: _t->on_move_50_clicked(); break;
        case 14: _t->on_move_100_clicked(); break;
        case 15: _t->on_move_y_up_clicked(); break;
        case 16: _t->on_move_y_down_clicked(); break;
        case 17: _t->on_move_x_left_clicked(); break;
        case 18: _t->on_move_x_right_clicked(); break;
        case 19: _t->on_move_home_clicked(); break;
        case 20: _t->on_move_z_up_clicked(); break;
        case 21: _t->on_move_z_down_clicked(); break;
        case 22: _t->on_network_wifi_clicked(); break;
        case 23: _t->on_network_eth_clicked(); break;
        case 24: _t->on_network_host_clicked(); break;
        case 25: _t->on_network_static_clicked(); break;
        case 26: _t->on_network_mode_clicked(); break;
        case 27: _t->on_tabWidget_currentChanged(*reinterpret_cast<int *>(_a[1])); break;
        case 28: _t->on_cameraPicture_clicked(); break;
        case 29: _t->on_cameraVideo_clicked(); break;
        case 30: _t->on_camera_clicked(); break;
        case 31: _t->on_cameraSwitch_clicked(); break;
        case 32: _t->on_video_clicked(); break;
        case 33: _t->on_xyzMutex_clicked(); break;
        case 34: _t->on_videoSwitch_clicked(); break;
        case 35: _t->doCameraOpFinished(*reinterpret_cast<bool *>(_a[1]),
                *reinterpret_cast<bool *>(_a[2])); break;
        case 36: _t->on_start_clicked(); break;
        case 37: _t->homeFirst(); break;
        case 38: _t->doZCalibrationShowUI(); break;
        case 39: _t->preAutoCalibration(); break;
        case 40: _t->doAutoCalibration(); break;
        case 41: _t->slot_doAutoCalibrationMesh(*reinterpret_cast<QString *>(_a[1])); break;
        case 42: _t->showBedMeshInfo(*reinterpret_cast<QString *>(_a[1])); break;
        case 43: _t->startSavePrinter(); break;
        case 44: _t->on_zAutoStop_clicked(); break;
        case 45: _t->on_zAutoAgain_clicked(); break;
        case 46: _t->on_internal_clicked(); break;
        case 47: _t->on_external_clicked(); break;
        case 48: _t->preTestShaper(); break;
        case 49: _t->startTestShaper(); break;
        case 50: _t->completeTestShaper(); break;
        case 51: _t->completePidCalibrate(); break;
        case 52: _t->doRecommendX(); break;
        case 53: _t->doRecommendY(); break;
        case 54: _t->on_btnBoxLevel_clicked(); break;
        case 55: _t->on_btnBoxVitration_clicked(); break;
        case 56: _t->doRemainTime(); break;
        case 57: _t->doSaveCfg(); break;
        case 58: _t->on_boxVitration_clicked(); break;
        case 59: _t->on_boxLevel_clicked(); break;
        case 60: _t->on_btnApp_clicked(); break;
        case 61: _t->closeWaitDialog(); break;
        case 62: _t->on_btnBoxPid_clicked(); break;
        case 63: _t->on_boxPid_clicked(); break;
        case 64: _t->on_move_test_clicked(); break;
        case 65: _t->on_move_1_clicked(); break;
        default: ;
        }
    }
}
