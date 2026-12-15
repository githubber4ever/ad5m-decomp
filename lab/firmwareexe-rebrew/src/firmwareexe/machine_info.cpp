#include <stdint.h>
#include <stddef.h>

// LIBRARY audit re-confirmed 2026-12-15 (rebrew 6.154.0,
// match-lib --dry-run): zero LIBRARY rows bound here (26
// FUNCTION/RELOC thin wrappers, first-party MachineInfo
// slots/signals) and zero third-party bodies defined here --
// real-Qt branch below is DT_NEEDED Qt 4.8.6 surface
// (QTimer::isActive inline at qtimer.h:103), never LIBRARY
// rows in this TU; toolchain-archive probes (libstdc++.a 5
// matched 170B already LIBRARY, libc_nonshared.a 5 matched
// 96B still untomled, libgcc.a/libsupc++.a 0) touch none of
// this TU's VAs.
// TU layout: original machineInfo.cpp (STT_FILE + tu-coverage.txt
// 70/100 matched, 100 FUNC total), class-owned MachineInfo TU,
// -O2 project-default cflags (no per-row pin in
// rebrew-functions.toml, so no -std pin applies -- see
// static_assert guard below). Definitions below are the thin
// forwarding wrappers (0x0019c570..0x0019fddc, VA-ascending) that
// this file binds (26 rows, all RELOC, toml file= here); the
// heavier MachineInfo methods in the same stock TU are NOT
// duplicated here: verified against rebrew-functions.toml +
// skeletons/machineInfo.cpp (30 unmatched) + .symtab VA audit
// (111 _ZN11MachineInfo/_ZNK11MachineInfo/_ZThn symbols incl.
// Ui_MachineInfo setupUi 0x1a2f70, moc trio, TI/TV/globals;
// FUNC span 0x0019b590 initWidget .. 0x0026de5c qt_metacall):
//   - on_btn*_pressed/_released/_clicked core bodies
//     (0x19c4a4..0x19fc54, -O2 -std=gnu++11 -ffunction-sections
//     + Qt includes) are bound in ff_batch11_moreinfo.cpp
//     (MachineInfo section) -- different flags/layout, do NOT
//     merge into this -O2 no-Qt TU without a rebind;
//   - doTranslationLabel 0x19c134 (-ffunction-sections) in
//     ff_batch10_ui_core.cpp; on_btnLicense_clicked 0x19d35c,
//     on_btnAccount_clicked 0x19f4c0 etc. in ff_batch7_app.cpp;
//     slot_debug 0x19ed7c in ff_batch7_extra.cpp;
//     D0 0x1a1098 in ff_batch7_dtors.cpp; the *_pressed/
//     *_released at 0x19d65c/0x19fb04 in ff_batch8_ui_dialogs.cpp;
//   - initWidget 0x19b590, receiveData 0x1a133c, ctor 0x19fde0,
//     D1/D2 0x1a0f10 and the 30 skeleton rows have NO bound src
//     body yet (skeletons/machineInfo.cpp audit) -- skeleton-only,
//     not mainwindow/serial neighbours;
//   - moc_machineInfo.cpp stock TU (metaObject 0x26da14,
//     qt_static_metacall 0x26da28 with no toml row, signals
//     0x26dde0..0x26de20, qt_metacast 0x26de30, qt_metacall
//     0x26de5c) is bound across moc_meta_object.cpp /
//     moc_metacast.cpp / moc_metacall.cpp / moc_ui_signals.cpp.
// Consolidating the heavier methods in would need rebinding their
// file= entries in rebrew-functions.toml via `rebrew source
// rehome` plus re-verifying RELOC at this TU's flags -- not a
// plain move. Consolidation verdict (2026-12-14, re-verified):
// class-owned TU is final for the 26 thin wrappers; keep moc_*
// generated methods separated in moc_* TUs, do NOT merge -O0
// ffsdk or -ffunction-sections Qt TUs into this TU.

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc_ui_signals.cpp/moc_serial_object.cpp);
// stub fallback below preserves RELOC matches under the default
// no-Qt cflags recorded in rebrew-functions.toml. Verified 2026-12:
// with -I../../build/upstream-libs/qt-4.8.6/include{,/QtCore,/QtGui}
// all 26 rows stay RELOC (on_back_pressed QTimer::id load at +0x08
// is inline `id >= 0` in real qtimer.h:103 `int id, inter, del;
// uint single : 1; uint nulltimer : 1;`). Stock evidence:
// on_back_pressed @0x19ed60 `ldr r0,[r0,#28]` (m_backTimer +0x1c)
// then `ldr r3,[r0,#8]; cmp r3,#0; blt` -- id at +0x08 = vptr(4) +
// d_ptr(4) (QObject base, qobject.h:320) + id(4).
#if defined(__has_include) && __has_include(<QtCore/QObject>) && __has_include(<QtCore/QTimer>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtCore/QMetaObject>
#include <QtCore/QTranslator>
#define machine_info_STUBS 0
#else
#define machine_info_STUBS 1
// QTimer stub in canonical Qt 4.8.6 member shape (qtimer.h:
// `int id, inter, del; uint single : 1; uint nulltimer : 1;`,
// isActive() is `id >= 0`). Stock MachineInfo::on_back_pressed
// @0x19ed60: `ldr r0,[r0,#28]` (m_backTimer +0x1c) then
// `ldr r3,[r0,#8]; cmp r3,#0; blt` -- id at +0x08 = vptr(4) +
// d_ptr(4) (QObject base) + id(4); codegen unchanged.
class QObject {
public:
    struct QObjectData;
    // Virtual so the stub base is vptr(4) + d_ptr(4) = 8B like real
    // QObject (qobject.h:320 QScopedPointer<QObjectData> d_ptr, one
    // pointer); declared-only (no definition/key function in this TU,
    // so no vtable is emitted and codegen is unchanged).
    virtual ~QObject();
    QObjectData *d_ptr; // +0x04
};

// Second polymorphic base of real QWidget (qwidget.h:150
// `QWidget : public QObject, public QPaintDevice`): vptr +0x08,
// `ushort painters` refcount at +0x4 within the subobject
// (qpaintdevice.h:109), 2B tail pad to 4B alignment; subobject
// 8B. Declared-only (no definition/key function in this TU, so no
// vtable is emitted and codegen is unchanged), same trick as the
// QObject stub above.
class QPaintDevice {
public:
    virtual ~QPaintDevice();
protected:
    uint16_t painters; // +0x0c in QWidget (qpaintdevice.h:109)
};

// Real QWidgetData (qwidget.h:114ff: winid, widget_attributes,
// window_flags, ...); only the pointer member below is modelled,
// never dereferenced in this TU.
class QWidgetData;

class QWidget : public QObject, public QPaintDevice {
public:
    // Declared-only stub (no definition in this TU): real QWidget
    // is QObject-derived; its vtable slot order drives
    // _ZTV11MachineInfo (264B) below. Bodies here touch only
    // ui/m_serial/m_backTimer offsets. Layout: QObject 8B
    // (vptr + d_ptr) + QPaintDevice 8B (vptr + painters + pad),
    // then `QWidgetData *data` (qwidget.h:815) at +0x10;
    // sizeof(QWidget)==0x14 on ARM32 (verified against real
    // Qt 4.8.6 headers; ff_batch10_ui_core.cpp spells the same
    // `data` at +0x10 / size 0x14, ff_batch11_moreinfo.cpp
    // `Ui::* *ui; // 0x14`). MachineInfo offsets unchanged.
    QWidgetData *data; // +0x10 (qwidget.h:815)
};

class QDialog : public QWidget {
public:
    // Declared-only stub: _ZTI7QDialog @0x6a17f0 (.bss, 12B) is
    // _ZTI11MachineInfo @0x3e2ae0 base, and _ZN11MachineInfo16staticMetaObjectE
    // @0x3e1c28 (16B, .rodata) superdata == _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8 (.bss, 16B). Adds no data members beyond QWidget.
};

class QTimer : public QObject {
public:
    int id;        // +0x08
    int inter;     // +0x0c
    int del;       // +0x10
    unsigned int single : 1;    // +0x14 bit 0
    unsigned int nulltimer : 1; // +0x14 bit 1

    bool isActive() const {
        return id >= 0;
    }
    void start(int msec);
    void stop();
};

// Stub meta-object types for the declared-only statics below
// (canonical MachineInfo statics per ff_batch11_moreinfo.cpp):
// 16B QMetaObject (superdata/stringdata/data/extradata,
// _ZN11MachineInfo16staticMetaObjectE @0x3e1c28 16B .rodata;
// ff_batch9_moc07.cpp/ff_batch9_moc03.cpp stub shape) so the
// nested QMetaObjectExtraData signature below types at stock
// 8B; no body touches the SMO, so no code is emitted. Real-Qt
// branch above provides the full types via headers.
struct QMetaObject {
    enum Call {
        InvokeMetaMethod = 0, ReadProperty, WriteProperty,
        ResetProperty, QueryPropertyDesignable,
        QueryPropertyScriptable, QueryPropertyStored,
        QueryPropertyEditable, QueryPropertyUser, CreateInstance
    };
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
};
class QTranslator;

#endif

// MachineInfo layout (QDialog-derived in the binary: _ZTI11MachineInfo
// -> _ZTI7QDialog, ff_batch11_moreinfo.cpp; see also
// ff_batch7_extra.cpp / ff_batch10_ui_core.cpp):
//   +0x14 Ui_MachineInfo *ui  (ff_batch10_ui_core.cpp `Ui::* *ui; // +0x14`
//        and ff_batch11_moreinfo.cpp `Ui::MachineInfo *ui; // 0x14`;
//        ff_batch7_extra.cpp pad0[0x10] after its 4B QWidget stub
//        base computes the same +0x14/+0x1c).
//   +0x18 SerialObject *m_serial -- ctor 0x19fde0 stores
//        SerialObject::getInstance(...) result at [this,#24]
//        (0x19ff0c), on_btnFilament_clicked loads [this,#24] and
//        calls SerialObject::setRightFilamentDetect (0x19e9c0/
//        0x19ea2c); canonical m_serial name in every sibling TU
//        (ff_batch11_moreinfo.cpp MoreInfo m_serial +0x18, etc.).
//   +0x1c QTimer *m_backTimer -- on_back_pressed/released here
//        access +0x1c; ff_batch7_extra.cpp slot_debug calls
//        m_backTimer->stop() at the same slot (canonical name
//        m_backTimer in ff_batch11_moreinfo.cpp too).
//   Rest of the class is QWidget storage never touched by the functions
//   below, so it stays opaque padding rather than invented fields.
// Ui::MachineInfo / SerialObject forward-declared so members carry
// canonical Qt/first-party types instead of void*/pad; no use of
// ui/m_serial in this TU, offsets unchanged.
namespace Ui { class MachineInfo; }
class SerialObject;

class MachineInfo : public QDialog {
public:
    // Stock singleton: _ZN11MachineInfo15instMachineInfoE @0x6a22ac
    // (4B OBJECT GLOBAL, .bss) -- same 4B .bss slot shape as
    // _ZN11NetworkMode15instNetworkModeE @0x6a239c. Declared-only
    // here (defined in ff_batch10_ui_core.cpp cluster); bodies
    // below never touch it, so codegen is unchanged.
    static MachineInfo *instMachineInfo;
    // Stock _ZN11MachineInfo10translatorE @0x6a229c (4B .bss sec26,
    // GLOBAL OBJECT): initTranslator @0x3c2c0 stores QTranslator*
    // here (ff_batch11_moreinfo.cpp canonical). Declared-only here.
    static QTranslator *translator;
    // Stock _ZN11MachineInfo16staticMetaObjectE @0x3e1c28 (16B .rodata;
    // ff_batch11_moreinfo.cpp canonical). Declared-only here (no
    // tr()/metaObject use in this TU), so no code emitted.
    static const QMetaObject staticMetaObject;
    // _ZN11MachineInfo25staticMetaObjectExtraDataE @0x3e2bf8
    // (8B OBJECT GLOBAL HIDDEN .rodata sec15: [0, qt_static_metacall
    // @0x26da28]; SMO word3 points here). Real Qt4 type is
    // QMetaObjectExtraData {objects*, static_metacall} (qobjectdefs.h
    // struct, 8B ARM32; ff_batch10_camera.cpp/ff_batch9_moc03.cpp
    // precedent) -- void*[2] typed the words but not the struct.
    // Declared-only here.
#if machine_info_STUBS
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
#else
    static const ::QMetaObjectExtraData staticMetaObjectExtraData;
#endif
    Ui::MachineInfo *ui;     // +0x14 (ff_batch11_moreinfo.cpp Ui::MachineInfo widgets; base is real-QObject 8B + QWidget 12B above)
    SerialObject *m_serial;  // +0x18 (ctor 0x19ff0c getInstance store; on_btnFilament 0x19e9c0 load)
    QTimer *m_backTimer;     // +0x1c

    void on_btnUpdate_pressed();
    void on_btnUpdate_released();
    void on_btnUpdate_clicked();
    void on_btnUpdate2_pressed();
    void on_btnUpdate2_released();
    void on_btnUpdate2_clicked();

    void sig_copySuccessful();    // signal, qt_meta_data_MachineInfo @0x3e2404 index 0
    void sig_copyFailed();        // signal, index 1
    void sig_uploadSuccessful();  // signal, index 2
    void sig_uploadFailed();      // signal, index 3
    void translationLabel();      // signal, index 4 (_ZN11MachineInfo16translationLabelEv @0x26de20, moc_ui_signals.cpp / ff_batch11_moreinfo.cpp)
    // Meta-object evidence (Qt 4.8.6, _ZL24qt_meta_data_MachineInfo
    // @0x3e2404, 1740B .rodata; _ZL30qt_meta_stringdata_MachineInfo
    // @0x3e1c38, 1996B): 14-word header verified word-by-word
    // [rev=6, classname=0, classinfo 0/0, methods count=84,
    // methods offset=14 words, props 0/0, enums 0/0, ctors 0/0,
    // flags=0, signalCount=5]; 5-word method entries
    // (name,?,12,12,flags) at word 14: indices 0..4 flags=5
    // (MethodSignal: sig_copySuccessful(), sig_copyFailed(),
    // sig_uploadSuccessful(), sig_uploadFailed(), translationLabel()),
    // indices >=5 flags=8 (MethodSlot). QMetaObject::activate for
    // these signals must use absolute indices 0..4 (no activate
    // bodies in this TU; signal bodies live in moc TUs).
    // _ZN11MachineInfo16staticMetaObjectE @0x3e1c28 (16B .rodata)
    // = [superdata=_ZN7QDialog16staticMetaObjectE @0x6a14c8,
    // stringdata @0x3e1c38, data @0x3e2404, extradata @0x3e2bf8];
    // _ZTI11MachineInfo @0x3e2ae0 (12B .rodata) word[2] base =
    // _ZTI7QDialog @0x6a17f0 (.bss, 12B) -- QDialog is real base.
    // _ZTV11MachineInfo @0x3e2af0 (264B .rodata): word0 offset=0,
    // word1 typeinfo @0x3e2ae0, words[2..4]=metaObject/qt_metacast/
    // qt_metacall (@0x26da15/@0x26de31/@0x26de5d, Thumb-tagged),
    // word5=D1/D2 (@0x1a0f11), word6=D0 (@0x1a1099) -- destructor
    // slots follow the Qt meta trio, so
    // stub QObject/QWidget/QDialog above must stay declared-only
    // (defining their dtors here would emit a competing vtable).
    void copySuccessful();
    void copyFailed();
    void uploadSuccessful();
    void uploadFailed();

    void on_btnName_pressed();
    void on_btnName_released();
    void on_btnName_clicked();
    void on_btnName2_pressed();
    void on_btnName2_released();
    void on_btnName2_clicked();

    void on_btnLanguage_pressed();
    void on_btnLanguage_released();
    void on_btnLanguage_clicked();
    void on_btnLanguage2_pressed();
    void on_btnLanguage2_released();
    void on_btnLanguage2_clicked();

    void on_btnReset_clicked();
    void on_btnAdmReset_clicked();

    void on_btnFilament_clicked();
    void on_btnFilamentSwitch_clicked();

    void on_btnPower_clicked();
    void on_btnPowerSwitch_clicked();

    void on_back_pressed();
    void on_back_released();

    void on_btnSound_clicked();
    void on_btnSoundSwitch_clicked();

    void on_btnLocal_pressed();
    void on_btnLocal_released();
    void on_btnLocal_clicked();
    void on_btnLocal2_pressed();
    void on_btnLocal2_released();
    void on_btnLocal2_clicked();

    void on_btnExtruderType_clicked();
    void on_btnExtruderType_pressed();
    void on_btnExtruderType_released();
    void on_btnExtruderType2_clicked();
    void on_btnExtruderType2_pressed();
    void on_btnExtruderType2_released();

    void on_btnLcd_clicked();
    void on_btnLcdSwitch_clicked();
    // Remaining qt_meta slots (include/classes/MachineInfo.h:
    // on_btnReset/on_btnAdmReset _pressed/_released, on_btnLicense/
    // on_btnLogs/on_btnUpload/on_btnSale/on_btnMaintain/on_btnWeight
    // _pressed/_released/_clicked, on_btnAccount_*, updatePowerOff,
    // on_left/on_right_clicked, receiveData(QString),
    // receiveLocal(QString), chooseLanguage, chooseExtruderInfo,
    // slot_copySuccessful/slot_copyFailed/slot_uploadSuccessful/
    // slot_uploadFailed, doTranslationLabel, slot_debug) are
    // declared-only in canonical TUs (ff_batch11_moreinfo.cpp /
    // ff_batch7_extra.cpp / ff_batch10_ui_core.cpp); bodies in
    // those TUs at their flags -- not redeclared here, this TU
    // binds only the 26 thin wrappers below (see header note).
    // Translator type pin (header note): translator is
    // QTranslator* (_ZN11MachineInfo10translatorE @0x6a229c;
    // initTranslator @0x3c2c0 allocs 8B, QTranslator ctor PLT,
    // stores here -- ff_batch11_moreinfo.cpp canonical), above.
};

// Offset guards (arm32, 4B pointers): ui/m_backTimer offsets are the
// canonical ones shared with ff_batch11_moreinfo.cpp (QDialog base
// 0x14) and ff_batch7_extra.cpp slot_debug (m_backTimer->stop()).
// Guarded for LP64 hosts where pointer size differs.
// static_assert needs C++11; these rows carry no toml cflags pin, so
// a default-flag compile (project -O2, no -std) rejects them even
// though the functions match. Guards emit no code, so the bytes are
// unchanged under either flag set.
#if machine_info_STUBS && !defined(__LP64__) && !defined(_WIN64) && __cplusplus >= 201103L
static_assert(sizeof(QObject) == 0x08, "QObject stub sizeof 0x08");
static_assert(offsetof(QPaintDevice, painters) == 0x04, "QPaintDevice painters +0x04");
static_assert(sizeof(QWidget) == 0x14, "QWidget stub sizeof 0x14");
static_assert(offsetof(QWidget, data) == 0x10, "QWidget data +0x10");
static_assert(offsetof(MachineInfo, ui) == 0x14, "MachineInfo ui +0x14");
static_assert(offsetof(MachineInfo, m_serial) == 0x18, "MachineInfo m_serial +0x18");
static_assert(offsetof(MachineInfo, m_backTimer) == 0x1c, "MachineInfo m_backTimer +0x1c");
static_assert(offsetof(QTimer, id) == 0x08, "QTimer id +0x08");
static_assert(offsetof(QTimer, inter) == 0x0c, "QTimer inter +0x0c");
static_assert(offsetof(QTimer, del) == 0x10, "QTimer del +0x10");
static_assert(sizeof(QTimer) == 0x18, "QTimer sizeof 0x18");
#endif

// ADDRESS: FIRMWAREEXE 0x0019c570
// SYMBOL: _ZN11MachineInfo21on_btnUpdate2_pressedEv
void MachineInfo::on_btnUpdate2_pressed()
{
    on_btnUpdate_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019c640
// SYMBOL: _ZN11MachineInfo22on_btnUpdate2_releasedEv
void MachineInfo::on_btnUpdate2_released()
{
    on_btnUpdate_released();
}

// ADDRESS: FIRMWAREEXE 0x0019c804
// SYMBOL: _ZN11MachineInfo21on_btnUpdate2_clickedEv
void MachineInfo::on_btnUpdate2_clicked()
{
    on_btnUpdate_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019cb80
// SYMBOL: _ZN11MachineInfo14copySuccessfulEv
void MachineInfo::copySuccessful()
{
    sig_copySuccessful();
}

// ADDRESS: FIRMWAREEXE 0x0019cb84
// SYMBOL: _ZN11MachineInfo10copyFailedEv
void MachineInfo::copyFailed()
{
    sig_copyFailed();
}

// ADDRESS: FIRMWAREEXE 0x0019cb88
// SYMBOL: _ZN11MachineInfo16uploadSuccessfulEv
void MachineInfo::uploadSuccessful()
{
    sig_uploadSuccessful();
}

// ADDRESS: FIRMWAREEXE 0x0019cb8c
// SYMBOL: _ZN11MachineInfo12uploadFailedEv
void MachineInfo::uploadFailed()
{
    sig_uploadFailed();
}

// ADDRESS: FIRMWAREEXE 0x0019d1b8
// SYMBOL: _ZN11MachineInfo19on_btnName2_pressedEv
void MachineInfo::on_btnName2_pressed()
{
    on_btnName_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019d1bc
// SYMBOL: _ZN11MachineInfo20on_btnName2_releasedEv
void MachineInfo::on_btnName2_released()
{
    on_btnName_released();
}

// ADDRESS: FIRMWAREEXE 0x0019d358
// SYMBOL: _ZN11MachineInfo19on_btnName2_clickedEv
void MachineInfo::on_btnName2_clicked()
{
    on_btnName_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019d588
// SYMBOL: _ZN11MachineInfo23on_btnLanguage2_pressedEv
void MachineInfo::on_btnLanguage2_pressed()
{
    on_btnLanguage_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019d658
// SYMBOL: _ZN11MachineInfo24on_btnLanguage2_releasedEv
void MachineInfo::on_btnLanguage2_released()
{
    on_btnLanguage_released();
}

// ADDRESS: FIRMWAREEXE 0x0019d6b8
// SYMBOL: _ZN11MachineInfo23on_btnLanguage2_clickedEv
void MachineInfo::on_btnLanguage2_clicked()
{
    on_btnLanguage_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019e938
// SYMBOL: _ZN11MachineInfo22on_btnAdmReset_clickedEv
void MachineInfo::on_btnAdmReset_clicked()
{
    on_btnReset_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019ea60
// SYMBOL: _ZN11MachineInfo28on_btnFilamentSwitch_clickedEv
void MachineInfo::on_btnFilamentSwitch_clicked()
{
    on_btnFilament_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019ed5c
// SYMBOL: _ZN11MachineInfo25on_btnPowerSwitch_clickedEv
void MachineInfo::on_btnPowerSwitch_clicked()
{
    on_btnPower_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019ed60
// SYMBOL: _ZN11MachineInfo15on_back_pressedEv
void MachineInfo::on_back_pressed()
{
    if (!m_backTimer->isActive()) {
        m_backTimer->start(10000);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019ed74
// SYMBOL: _ZN11MachineInfo16on_back_releasedEv
void MachineInfo::on_back_released()
{
    m_backTimer->stop();
}

// ADDRESS: FIRMWAREEXE 0x0019f2dc
// SYMBOL: _ZN11MachineInfo25on_btnSoundSwitch_clickedEv
void MachineInfo::on_btnSoundSwitch_clicked()
{
    on_btnSound_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019f7c0
// SYMBOL: _ZN11MachineInfo20on_btnLocal2_pressedEv
void MachineInfo::on_btnLocal2_pressed()
{
    on_btnLocal_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019f7c4
// SYMBOL: _ZN11MachineInfo21on_btnLocal2_releasedEv
void MachineInfo::on_btnLocal2_released()
{
    on_btnLocal_released();
}

// ADDRESS: FIRMWAREEXE 0x0019f960
// SYMBOL: _ZN11MachineInfo20on_btnLocal2_clickedEv
void MachineInfo::on_btnLocal2_clicked()
{
    on_btnLocal_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019fc48
// SYMBOL: _ZN11MachineInfo27on_btnExtruderType2_clickedEv
void MachineInfo::on_btnExtruderType2_clicked()
{
    on_btnExtruderType_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019fc4c
// SYMBOL: _ZN11MachineInfo27on_btnExtruderType2_pressedEv
void MachineInfo::on_btnExtruderType2_pressed()
{
    on_btnExtruderType_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019fc50
// SYMBOL: _ZN11MachineInfo28on_btnExtruderType2_releasedEv
void MachineInfo::on_btnExtruderType2_released()
{
    on_btnExtruderType_released();
}

// ADDRESS: FIRMWAREEXE 0x0019fddc
// SYMBOL: _ZN11MachineInfo23on_btnLcdSwitch_clickedEv
void MachineInfo::on_btnLcdSwitch_clicked()
{
    on_btnLcd_clicked();
}
