// TU layout: moc_WeightAdjust.cpp (meta-object dispatch) -O2
// (plain project -O2 per rebrew-functions.toml, same flags as
// moc_meta_object/moc_metacall.cpp). Only qt_static_metacall 0x26d28c/0x26d2c4 are
// bound here (ADDRESS annotations below); the qt_metacall body
// below is an unbound helper delegating to it (anchored owner:
// moc_metacall.cpp @0x0026d2f8). WeightAdjust
// slot bodies live in ff_batch7_ui.cpp (on_close_clicked) /
// ff_batch9_qwidget_thunks.cpp (dtor thunks), metaObject in
// moc_meta_object.cpp -- do not fold them in.
// Full moc_WeightAdjust VA cluster (firmwareExe .symtab, contiguous):
//   0x26d278 metaObject      -> moc_meta_object.cpp
//   0x26d28c qt_static_metacall.part.0 -> THIS TU (RELOC)
//   0x26d2c4 qt_static_metacall        -> THIS TU (EXACT)
//   0x26d2cc qt_metacast     -> moc_metacast.cpp
//   0x26d2f8 qt_metacall     -> moc_metacall.cpp
// moc_* units stay separated by moc method (qt_metacall/qt_metacast/
// metaObject/qt_static_metacall), matching stock moc output; do not
// merge this TU with the WeightAdjust body TUs above.
// Attribution: both anchored rows are first-party moc FUNCTION
// in rebrew-functions.toml (qt_static_metacall.part.0 0x26d28c
// RELOC 56B + qt_static_metacall 0x26d2c4 EXACT 8B), never
// LIBRARY; Qt 4.8.6 itself is DT_NEEDED (QtCore/QtGui) and its
// staged headers (build/upstream-libs/qt-4.8.6/include) emit no
// LIBRARY rows here. The unanchored qt_metacall bridge below
// delegates to QDialog and is not a separate row.
// Consolidation: rename to moc_weightadjust.cpp needs a new file
// + toml rebind outside allowed paths (and moc_* method-split
// policy above forbids folding in metaObject/qt_metacast/
// qt_metacall bodies owned by moc_meta_object/moc_metacast/
// moc_metacall.cpp), so this TU stays the qt_static_metacall
// fragment only; bodies below stay in VA order (part.0, full,
// then unbound qt_metacall bridge).
// Re-probed 2026-12-14: STT_FILE moc_weightAdjust.cpp owns both
// anchored VAs (0x26d28c part.0 + 0x26d2c4) at -O2; short-name
// `source rehome 0x26d28c=.../moc_weightadjust.cpp:qt_static_metacall`
// dry-runs but truncates rows to symbol=_qt_static_metacall
// (breaks `rebrew test`), qualified forms refused — same blocker
// as ff_batch9_app_o2c.cpp. Rename waits on toml/config owner.
// match-lib recheck 2026-12-15 (rebrew 6.154.0, --dry-run
// --source-dir this TU at project -O2): 2 matched (1 EXACT + 1
// RELOC, 64B) = exactly the two anchored FUNCTION rows above;
// Qt 4.8.6 staged headers emit no LIBRARY row here (Qt is
// DT_NEEDED). Probe only; --apply would mis-tag both as LIBRARY.
// LIBRARY audit 2026-12-15: per-file `rebrew test` RELOC+EXACT
// unchanged; toolchain-archive probe (libstdc++.a 5 hits/170B,
// libgcc.a 0) and upstream flag-grid probes (zlib/qrencode/rtmp/
// tinyxml2/paho-C) hit only already-recorded LIBRARY rows --
// 0 rows for this TU, 0 mis-tag risk realized.
// LIBRARY re-audit 2026-12-15 (this lane): same probes re-run
// dry-run -- libstdc++.a 5/170B + libgcc.a 0 (correct path
// lib/gcc/arm-linux-gnueabi/4.9.4/libgcc.a) hit only
// already-recorded LIBRARY rows; libc_nonshared.a 5/96B
// sourceless (see lib_batch9_oss_dtors_pic.cpp) has no row here.
// Staged D1 copies below carry no ADDRESS anchor (0x000d04e8/
// 0x00184ba8/0x0015ca28 have no toml rows; anchoring them made
// `rebrew test` emit LINT Invalid SIZE + SKIP -- removed, TU now
// reports only the 2 bound WeightAdjust rows RELOC+EXACT).

#include <stddef.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/moc_serial_object.cpp);
// stub fallback preserves EXACT/RELOC matches under the default no-Qt
// cflags recorded in rebrew-functions.toml (no -I Qt there, so the
// stub branch is what rebrew compiles). Real Q_OBJECT declares
// virtual int qt_metacall(QMetaObject::Call, int, void **) on
// QObject, QWidget and QDialog, so the stub signatures match.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtCore/QString>
#include <QtCore/QDebug>
#define FF_MOC12_REAL_QT 1
#else
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B OBJECT (moc05 canonical
    // spelling): superdata/stringdata/data/extraData
    // at +0x00/+0x04/+0x08/+0x0c, superdata word =
    // _ZN7QDialog16staticMetaObjectE @0x6a14c8, 16B OBJECT GLOBAL
    // sec26 (.bss) per .symtab, not .rodata. The former 4B
    // pointers-only stub understated sizeof(QMetaObject).
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extraData;          // +0x0c
    // Full Qt 4.8.6 QMetaObject::Call (qobjectdefs.h, 10 values);
    // mangling carries only the enum name and this TU compares only
    // ==0 (InvokeMetaMethod), so extending the former single-entry
    // stub is codegen-neutral for qt_static_metacall/qt_metacall.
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
};

class QObject {
public:
    // d_ptr at +0x04 (QObject 8B on ARM32: vptr + d_ptr, moc02/moc05
    // canonical stub): the former vptr-only 4B stub understated
    // sizeof(QObject/QWidget/QDialog); bodies here touch no members,
    // so qt_static_metacall/qt_metacall codegen is unchanged.
    void *d_ptr; // +0x04
    // Stock Qt 4.8.6 vtable order (firmwareExe _ZTV12WeightAdjust
    // @0x3e04e8, 264B sec15 .rodata: slot0 metaObject @0x26d279,
    // slot1 qt_metacast @0x26d2cd, slot2 qt_metacall @0x26d2f9,
    // slot3 D1 @0x18a5c5, slot4 D0 @0x18a77d; Q_OBJECT macro in
    // qobjectdefs.h precedes ~QObject in qobject.h): qt_metacall
    // is slot 2 (+0x08 from vptr), not slot 0.
    // No virtual ~QObject here (moc02 precedent): declaring it makes
    // GCC emit local WeightAdjust D1/D0 thunks in this TU, shifting
    // the qt_static_metacall .part.0 split under test. WeightAdjust
    // still declares its own ~WeightAdjust() below (slot 3/4).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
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
#endif

// Canonical base: QDialog (moc_metacall.cpp defers to QDialog::qt_metacall
// with 9 methods -- qt_meta_data_WeightAdjust @0x3e03dc (240B, .rodata):
// methodCount=9, signalCount=0, method string offsets in
// qt_meta_stringdata_WeightAdjust @0x3e0328 match the switch cases below
// 0..8; _ZTI12WeightAdjust @0x3e04dc base word = _ZTI7QDialog.
// ff_batch9_qwidget_thunks.cpp _ZThn8_ dtor thunks prove the
// QWidget MI offset 8, consistent with QDialog : QWidget in Qt 4.8.6).
// ff_batch7_ui.cpp declares its single on_close_clicked() slot against
// QWidget directly -- same slot, layout-irrelevant for a declaration-only TU.
class WeightAdjust : public QDialog {
public:
    // Dtor evidence: ff_batch7_dtors.cpp WeightAdjustD0/D1 (noinline
    // dtor_cleanup(this)); moc_metacall.cpp WeightAdjust declares
    // virtual ~WeightAdjust(). No member is accessed in this TU, so
    // no data layout is claimed here (same slot surface as
    // ff_batch7_ui.cpp WeightAdjust::on_close_clicked decl).
    virtual ~WeightAdjust();
    void on_close_clicked();
    void getWeightValue();
    void on_H1_clicked();
    void goMove();
    void on_H2S500_clicked();
    void on_H3S200_clicked();
    void on_moveUp_clicked();
    void on_Point_clicked();
    void on_moveDown_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Offset-verified layout pin (ARM32 stub bases above): WeightAdjust
// adds no data members in this TU (see class comment), so sizeof is
// exactly the QDialog stub base (vptr + d_ptr). Fail compile if a
// future member/base change silently shifts the derived layout.
typedef char wa_assert_size[(sizeof(WeightAdjust) == sizeof(QDialog)) ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x0026d28c
// SYMBOL: _ZN12WeightAdjust18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d2c4
// SYMBOL: _ZN12WeightAdjust18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void WeightAdjust::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        WeightAdjust *_t = static_cast<WeightAdjust *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        case 1: _t->getWeightValue(); break;
        case 2: _t->on_H1_clicked(); break;
        case 3: _t->goMove(); break;
        case 4: _t->on_H2S500_clicked(); break;
        case 5: _t->on_H3S200_clicked(); break;
        case 6: _t->on_moveUp_clicked(); break;
        case 7: _t->on_Point_clicked(); break;
        case 8: _t->on_moveDown_clicked(); break;
        default: ;
        }
    }
}
// Unbound helper (no ADDRESS anchor here): anchored qt_metacall
// @0x0026d2f8 lives in moc_metacall.cpp; this duplicate definition
// emits the same mangled symbol in this TU only as a local bridge
// to qt_static_metacall above. Do not anchor it here. Without
// this in-TU caller GCC 4.9 -O2 emits no .part.0 clone
// (EXTRACT_ERROR, wrapper 1/8B; cf. ff_batch9_moc13.cpp bridge).
int WeightAdjust::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    }
    return _id;
}

// ------------------------------------------------------------------
// LcdProtect moc staged copy (moc_lcdProtect.cpp, skeleton in
// skeletons/moc_lcdProtect.cpp). Bound rows stay in their current
// TUs (metaObject moc_meta_object.cpp, qt_static_metacall in
// ff_batch7_moc.cpp, qt_metacast moc_metacast.cpp, qt_metacall
// ff_batch7_moc.cpp); bodies here are unanchored staged copies
// (moc12 bridge precedent above), not re-anchored. The one
// previously unmatched body this TU can now stage is the stock
// _GLOBAL__sub_I initializer @0x0003a6d4 (54B,
// _GLOBAL__sub_I__ZN10LcdProtect18qt_static_metacall...): a
// file-local QString ICON_PATH (4B .bss _ZL9ICON_PATH @0x6a275c)
// initialised from ":/res/icon/" (@0x397850). Real-Qt branch only:
// with staged Qt 4.8.6 headers GCC emits the exact push{r3,lr}
// fromAscii_helper + tail-call atexit body (verified by direct
// Linaro 4.9.4 compile diff); the stub branch keeps ICON_PATH out
// so the plain-cflags WeightAdjust rows above are unchanged.
// Ceiling: this TU's _GLOBAL__sub_I symbol is named after its
// first emitted function (WeightAdjust qt_static_metacall), not
// LcdProtect's, so promotion needs the toml lane to register
// 0x3a6d4 with Qt cflags (cf. ff_batch11_print_wifi rows) and
// rehome; do not anchor here until then.
class LcdProtect : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_btnClose_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
#if defined(FF_MOC12_REAL_QT)
// Unanchored staged copy of moc_lcdProtect.cpp's qt_static_metacall
// @0x0026e090 (10B per .symtab): single private slot on_btnClose_clicked.
void LcdProtect::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LcdProtect *_t = static_cast<LcdProtect *>(_o);
        switch (_id) {
        case 0: _t->on_btnClose_clicked(); break;
        default: ;
        }
    }
}
static QString ICON_PATH = QString(":/res/icon/");

// ------------------------------------------------------------------
// Dialog D1 candidates from in-scope skeletons (confirmDialog.cpp/
// showFirmwareLogs.cpp/polarConfig.cpp; cf. ff_batch11_kb_temp.cpp
// dialog D1 pattern). Staged copies anchored below but unbound:
// D1 (nm -S .symtab: even VAs) @0x000d04e8/0x00184ba8/0x0015ca28
// have no toml rows (only D0 @0x000d0690/0x00184d70/0x0015cc20 bound
// in ff_batch7_dtors.cpp), so rebrew skips them (SKIP no SIZE) until
// the toml lane registers SIZE/cflags. ADDRESS anchors below keep
// the even (LSB-cleared) form used throughout the tree.
// Real-Qt branch only (qDebug stream
// PLTs _Znwj/QTextStream-fromAscii/ls-Ec/ls-QString/dtor + QString
// free; stub branch has no QDebug). Layouts are disassembly-pinned:
// ConfirmDialog ui@+0x14 delete + instConfirmDialog=0 @0x6a1de0;
// ShowFirmwareLogs ui@+0x14 delete, QString@+0x18 detach (dtor
// cleanup after ui delete), instShowFirmwareLogs=0 @0x6a21d0;
// PolarConfig @0x15cb2c: if *0x6a1de0 (instConfirmDialog slot) set,
// QWidget::close(PLT 0x2fa00) then zero *0x6a1de0; ui@+0x14 delete
// (ldr [r5,#20] @0x15cb4a); movw/movt 0x6a2118 + str [r3,#16]
// zeroing 0x6a2128 (instPolarConfig slot); QString@+0x24 detach
// (ldr [r5,#36]) then +0x20 (ldr [r5,#32]) -- in that order.
// Strings verified in .rodata:
// confirmDialog.cpp/~ConfirmDialog @0x3a9b78/0x3a9898,
// showFirmwareLogs.cpp/~ShowFirmwareLogs @0x3ba748/0x3ba29c,
// polarConfig.cpp/~PolarConfig @0x3b5bc0/0x3b596c (__func__ objects).
// PolarConfig's close target is the ConfirmDialog singleton slot
// 0x6a1de0 (re-verified 2026-12-15 against .symtab: 0x6a1de0 B
// _ZN13ConfirmDialog17instConfirmDialogE, 0x6a2128 B
// _ZN11PolarConfig15instPolarConfigE), NOT instPolarConfig;
// modelled verbatim below pending toml-lane adjudication of the
// shared slot spelling.
// Candidate sizes at project -O2 real-Qt: 472/484/532B vs stock
// 416/448/496B (ff_batch11_kb_temp ErrorDialog precedent: 452 vs
// 416B) -- delta is the full EH landing-pad tail (__cxa_begin/end
// catch) stock lacks; -fno-exceptions gives 396/428/476B. Neither
// spelling promotes until the toml lane registers flags.
// Layout correction 2026-12-15 (objdump vs binary): ShowFirmwareLogs
// ctor @0x184d8c stores Ui alloc [this,#20]=+0x14 then shared_null
// [this,#24]=+0x18 (QString member, detach ldr [r6,#24] @0x184cc2 in D1);
// setDescription @0x184fb0 only does ui->label@Ui+0x14 setText (ldr
// [r7,#20] @0x1850fe, ldr [r3,#20] @0x185102), no this+0x18 store.
// PolarConfig: +0x18 int m_polarCloudStatus + pad_1c (canonical
// PolarConfig.h) replaces pad_18_1c; +0x20/+0x24 m_account/m_pinCode.
struct Ui_ConfirmDialog {};
struct Ui_ShowFirmwareLogs {};
struct Ui_PolarConfig {};
class ConfirmDialog : public QDialog {
public:
    Ui_ConfirmDialog *ui; // +0x14
    static ConfirmDialog *instConfirmDialog;
    virtual ~ConfirmDialog();
};
class ShowFirmwareLogs : public QDialog {
public:
    Ui_ShowFirmwareLogs *ui; // +0x14
    QString m_logText;       // +0x18 (detach cleanup in D1 tail; sizeof 0x1c -- include/classes/ShowFirmwareLogs.h omits this member, see header correction note above)
    static ShowFirmwareLogs *instShowFirmwareLogs;
    virtual ~ShowFirmwareLogs();
};
class PolarConfig : public QDialog {
public:
    Ui_PolarConfig *ui;      // +0x14
    int m_polarCloudStatus;  // +0x18 (canonical PolarConfig.h; full-word)
    uint8_t pad_1c[4];       // +0x1c..+0x1f
    QString m_account;       // +0x20 (canonical; detached second in D1)
    QString m_pinCode;       // +0x24 (canonical; detached first in D1)
    static PolarConfig *instPolarConfig;
    virtual ~PolarConfig();
};
// Staged copy (no ADDRESS anchor): ConfirmDialog D1
// 0x000d04e8 _ZN13ConfirmDialogD1Ev -- toml lane must register
// SIZE/cflags before anchoring (see header note above).
ConfirmDialog::~ConfirmDialog()
{
    qDebug() << "../source/dialog/confirmDialog.cpp" << "~ConfirmDialog";
    delete ui;
    instConfirmDialog = 0;
}
// Staged copy (no ADDRESS anchor): ShowFirmwareLogs D1
// 0x00184ba8 _ZN16ShowFirmwareLogsD1Ev -- toml lane must register
// SIZE/cflags before anchoring (see header note above).
ShowFirmwareLogs::~ShowFirmwareLogs()
{
    qDebug() << "../source/dialog/showFirmwareLogs.cpp" << "~ShowFirmwareLogs";
    delete ui;
    instShowFirmwareLogs = 0;
}
// Staged copy (no ADDRESS anchor): PolarConfig D1
// 0x0015ca28 _ZN11PolarConfigD1Ev -- toml lane must register
// SIZE/cflags before anchoring (see header note above).
PolarConfig::~PolarConfig()
{
    qDebug() << "../source/UI/polarConfig.cpp" << "~PolarConfig";
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    delete ui;
    instPolarConfig = 0;
}
#endif
