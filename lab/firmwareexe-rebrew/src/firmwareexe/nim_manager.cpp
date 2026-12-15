#include <stdint.h>
#include <string>
// Stock nimManager.cpp was built against Qt configured with
// QT_NO_EXCEPTIONS (qglobal.h: QT_TRY/QT_CATCH become if/else, so
// the inlined ~QDebug/~QString in disconnectNim have cleanup-only
// landing pads ending in __cxa_end_cleanup, no __cxa_begin_catch
// pads; asm 0x25518a..0x2551aa). Defined before any Qt header
// below (same pattern as ff_batch7_net.cpp ClientAPI); harmless
// under the default no-Qt cflags (macro unused there).
#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS
#endif
// TU boundary (consolidation review): class-owned TU, already
// consolidated in place (bodies VA-sorted; no cross-file moves).
// Verified in firmwareExe .symtab (STT_FILE locals + nm -S): all
// NimManager bodies are one nimManager.cpp TU -- setRegInfo
// 0x254ed8 (0x46 B), the five accessors here 0x254f20..0x25500c,
// stopConnectNim 0x254f30, registerNimCallBack 0x254f44,
// nimLoginFailed/nimLogout 0x254fdc/0x254fe8 (nm Thumb
// 0x254fdd/0x254fe9), disconnectNim 0x255014 (0x19a B; nm 0x255015
// Thumb), dtor 0x255368 (0x366 B), ctor 0x255cc0 (0x288 B) --
// interleaved with bodies tracked in ff_batch7_app.cpp /
// flashforge_app_extra.cpp / ff_batch8_settings_ui.cpp /
// ff_batch10_net_cloud.cpp. Pulling those in needs rebinding their
// file= entries in rebrew-functions.toml (outside this lane's
// writable scope); the moc family stays in
// moc_meta_object.cpp (metaObject @0x271e25 Thumb VA) /
// moc_metacast.cpp (qt_static_metacall @0x271e39, qt_metacast
// @0x272015) / moc_metacall.cpp (qt_metacall @0x272041), not a separate
// qt_static TU. Flags are NOT uniform: the 7 rows bound here
// (file= this TU) use the default -O2 cflags, while disconnectNim
// @0x255014 and nimLogoutSucess @0x2551b8 are size-only rows (no
// file=/symbol=) with Qt-gated per-row cflags (-O2 -std=gnu++11
// -ffunction-sections + Qt include path); never merge -O0 ffsdk
// bodies into this TU.

// Interleaved neighbours (same original TU, canonical bodies elsewhere):
// setRegInfo @0x254ed8 (ff_batch7_app.cpp), stopConnectNim @0x254f30
// (flashforge_app_extra.cpp), registerNimCallBack @0x254f44
// (ff_batch8_settings_ui.cpp), nimLoginFailed @0x254fdc / nimLogout
// @0x254fe8 (flashforge_app_extra.cpp), disconnectNim @0x255014
// (first-party FUNCTION; Qt-gated body below in this TU,
// RELOC-verified and called by NimDisconnectCB here; not a
// LIBRARY/match-lib row). Its declaration is the NimManager
// member declared with the class below; no body for it lives
// in flashforge_app_extra.cpp.
// Size-only map (toml: no file=/symbol=, resolved by ADDRESS
// anchors below): disconnectNim @0x255014 (410B) and
// nimLogoutSucess @0x2551b8 (424B) carry per-row Qt-gated
// cflags (-O2 -std=gnu++11 -ffunction-sections + Qt include
// path); the other 7 anchored rows are file= this TU with
// default -O2. Cross-file pull-in of the interleaved
// neighbours above is blocked by the rebind barrier in
// ff_batch10_o0_sdk2.cpp (toml outside this lane).
// NimDisconnectCB @0x2551b0 / NimLogoutCB
// @0x255360 consolidated here from ff_batch7_net.cpp (same
// nimManager TU, VA-contiguous, default -O2; rebound via
// `rebrew source rehome`). TU holds the five accessors
// @0x254f20..0x25500c, disconnectNim @0x255014, nimLogoutSucess
// @0x2551b8 (Qt-gated, RELOC-verified below), and those two callbacks
// in strict VA order (NimDisconnectCB @0x2551b0 before nimLogoutSucess).
// Consolidation re-probed 2026-12-15 (rebrew 6.154.0, --dry-run):
// same-file `source rehome 0x254f20=nim_manager.cpp` refuses
// "does not define NimManager::getNimCntStatus" (C++-method
// barrier, cf. ff_batch10_o0_sdk2.cpp/ff_batch7_net.cpp); keep
// all 9 anchors here exactly once until rehome learns methods.
// TU: nim_manager.cpp — original NimManager class TU (see TU-boundary
// note above; sendP2PDataMsg also in ff_batch10_net_cloud.cpp).
// Canonical NimManager member layout (QObject-derived, vptr at +0;
// offsets taken from the defining TUs cited and cross-checked
// against original/firmwareexe-rebrew/firmwareExe):
//   +0x00 QObject base (8B on target: vptr + d_ptr),
//   +0x08 NimRegInfo m_regInfo (0x1cB: a@+0x00, b@+0x04, id@+0x08,
//   c@+0x10, d@+0x14, e@+0x18 as std::string/int64_t per
//   ff_batch7_app.cpp/ff_batch9_struct_dtors.cpp; the earlier
//   s_0..s_4 spelling here was stale). Ctor @0x255cc0 string-inits
//   the reg fields at abs +0x08/+0x0c/+0x18/+0x1c/+0x20
//   (add r0,r4,#imm + PLT string-init) -- so the slots previously
//   spelled m_s1c@+0x1c/m_s20@+0x20 are m_regInfo.d/e, and
//   ff_batch10_net_cloud.cpp sendP2PDataMsg passes them as the
//   nimP2PSendMessage targets. Modelled flat below (a/b/id/c pad
//   head + m_regInfo_d/e) because this TU's five bodies touch only
//   +0x28/+0x29/+0x34; the flat spelling keeps offsets identical.
//   Do not replace the flat head with a NimRegInfo-typed member:
//   its int64_t id 8-aligns the member and shrinks the accessors
//   by 1B (4/5 EXACT -> NEAR_MATCHING, verified; see the member
//   comment at the flat head below).
//   +0x28 bool returned by getNimCntStatus(), set by
//   setConnectStatus(bool) and nimLoginFailed (flashforge_app_extra).
//   +0x30..+0x33 five individual bool slots (ctor strb 0 each
//   @0x255e48: +0x30/+0x31/+0x32/+0x33/+0x34; sendP2PDataMsg
//   toggles +0x30, delayLogin/nimLogoutSucess touch +0x34).
//   +0x31/+0x32/+0x33 keep offset names (no evidenced semantic
//   name in metaObject/UI strings); typed bool, not pad bytes.
// std::string is 4B on this target, so +0x28/+0x29/+0x34 below are
// unchanged. The five bodies here touch only +0x28/+0x29/+0x34, so
// naming the +0x1c/+0x20/+0x30 slots cannot alter their codegen.
// Real Qt 4.8.6 QObject/QMetaObject when built with the Qt include
// path (same __has_include pattern as moc_serial_object.cpp); stub
// fallback preserves EXACT matches under the default no-Qt cflags.
// Real QObject is 8B (vptr + d_ptr), matching the stub below, so
// +0x08 onwards is unchanged in both modes.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
#include <QtCore/QDebug>
#include <QtCore/QString>
#endif
#else
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN10NimManager16staticMetaObjectE
    // @0x3e7788 OBJECT 16B .rodata = {superdata _ZN7QObject16staticMetaObjectE
    // @0x6a14b8, stringdata _ZL29qt_meta_stringdata_NimManager @0x3e7798
    // (173B), data _ZL23qt_meta_data_NimManager @0x3e7848 (240B) header
    // 9 methods/7 signals (methods[0..6] signal indices 0..6 =
    // sigNimConnected/sigNimLoginFailed/sigNimRecvMsg(msg)/sigLogoutPre/
    // sigLogouted/sigNimDisconnected/sigUpdateMsg -- any emit is
    // QMetaObject::activate(this,&staticMetaObject,idx,...) with idx in
    // 0..6; no activate call lives in this TU, canonical emit bodies are
    // in moc_ui_signals.cpp (sigNimDisconnected idx 5 @0x271ff5) --
    // then slots delayLogin/nimCleanup),
    // extraData _ZN10NimManager25staticMetaObjectExtraDataE @0x3e7990 8B}
    // (4-word layout as in ff_batch9_moc05.cpp stub). The former enum-only
    // stub understated size; bodies here use only the Call enumerators,
    // so codegen is unchanged.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extraData;          // +0x0c
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
};

class QObject {
public:
    // Slot order per raw _ZTV10NimManager words (0x3e7958, 56B
    // .rodata sec15; header {0,_ZTI10NimManager@0x3e7948}):
    // funcslots 0..4 = metaObject@0x271e25, qt_metacast@0x272015,
    // qt_metacall@0x272041, D1@0x255369, D0@0x2556d1 (moc18
    // precedent: ~QObject after the moc trio puts D1/D0 at
    // slots 3/4 and qt_metacall at slot 2, not D1-first).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr; // +0x04 (QObject size 0x08)
};
#endif

class NimManager : public QObject {
public:
    uint8_t m_regInfo_ab_id_c[0x14]; // +0x08..+0x1b m_regInfo.a(string@+0x08)/b(string@+0x0c)/id(int64@+0x10, 8-aligned in NimRegInfo)/c(string@+0x18) (flat storage; see layout note -- do not type as NimRegInfo, int64 alignment regresses the accessors)
    std::string m_regInfo_d;   // +0x1c m_regInfo.d (ff_batch10_net_cloud sendP2PDataMsg target)
    std::string m_regInfo_e;   // +0x20 m_regInfo.e (ff_batch10_net_cloud sendP2PDataMsg target)
    uint8_t pad24[0x04];       // +0x24..+0x27
    bool m_connectStatus;      // +0x28
    bool m_kickout;            // +0x29
    uint8_t pad2a[0x06];       // +0x2a..+0x2f
    bool m_b30;                // +0x30 (ff_batch10_net_cloud sendP2PDataMsg toggle)
    bool m_b31;                // +0x31 (ctor strb 0 @0x255e5c; name not evidenced)
    bool m_b32;                // +0x32 (ctor strb 0 @0x255e62; name not evidenced)
    bool m_b33;                // +0x33 (ctor strb 0 @0x255e68; name not evidenced)
    bool m_delayLogin;         // +0x34

    // Singleton _ZN10NimManager14instNimManagerE @0x6a2574 OBJECT 4B
    // sec26 .bss (ctor _GLOBAL__sub_I__ZN10NimManager14instNimManagerE
    // @0x392c5 zero-inits it); declared in key/home TU, not defined
    // here -- this TU neither reads nor writes it.
    bool getNimCntStatus();
    void setConnectStatus(bool status);
    void nimCleanup();
    void delayLogin();
    void doKickout();
    void disconnectNim();
    void sigNimDisconnected(); // signal, defined in moc_ui_signals.cpp
    void sigLogouted();        // signal, defined in moc_ui_signals.cpp
    void nimLogoutSucess();
};

// ADDRESS: FIRMWAREEXE 0x00254f20
// SYMBOL: _ZN10NimManager15getNimCntStatusEv
bool NimManager::getNimCntStatus()
{
    return m_connectStatus;
}

// ADDRESS: FIRMWAREEXE 0x00254f28
// SYMBOL: _ZN10NimManager16setConnectStatusEb
void NimManager::setConnectStatus(bool status)
{
    m_connectStatus = status;
}

// ADDRESS: FIRMWAREEXE 0x00255000
// SYMBOL: _ZN10NimManager10nimCleanupEv
void NimManager::nimCleanup()
{
}

// ADDRESS: FIRMWAREEXE 0x00255004
// SYMBOL: _ZN10NimManager10delayLoginEv
void NimManager::delayLogin()
{
    m_delayLogin = false;
}

// ADDRESS: FIRMWAREEXE 0x0025500c
// SYMBOL: _ZN10NimManager9doKickoutEv
void NimManager::doKickout()
{
    m_kickout = false;
}

// disconnectNim @0x255014 (410B) is bound in the toml (SIZE 410
// + Qt CFLAGS, RELOC; asm: qDebug() <<
// fromAscii("../source/app/nimManager.cpp") << __FUNCTION__, then
// strb 0 [this,#0x28], sigNimDisconnected). Gated on the Qt include
// path like ClientAPI::startRead in ff_batch7_net.cpp: under the
// default no-Qt cflags the stub QObject/no QDebug spellings cannot
// emit the inlined ~QDebug/~QString cleanup pads, so the body is
// present only in Qt builds (the rows above are unaffected).
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
// ADDRESS: FIRMWAREEXE 0x00255014
// SYMBOL: _ZN10NimManager13disconnectNimEv
void NimManager::disconnectNim()
{
    qDebug() << "../source/app/nimManager.cpp" << __FUNCTION__;
    m_connectStatus = false;
    emit sigNimDisconnected();
}
#endif

// Consolidated from ff_batch7_net.cpp: NIM SDK free callbacks
// registered by registerNimCallBack @0x254f44; same nimManager.cpp
// TU in firmwareExe (VA 0x2551b0/0x255360 contiguous with the
// accessors above; disconnectNim @0x255014 above and
// nimLogoutSucess @0x2551b8 below are same-TU neighbours in VA
// order). Both callback rows share the default -O2 cflags here
// (toml, no override); bodies unchanged. rebrew source rehome
// rebinds their file= entries to this TU.

// ADDRESS: FIRMWAREEXE 0x002551b0
// SYMBOL: _Z15NimDisconnectCBPKcPKv
void NimDisconnectCB(const char *, const void *user_data)
{
    const_cast<NimManager *>(static_cast<const NimManager *>(user_data))->disconnectNim();
}

// nimLogoutSucess @0x2551b8 (424B): qDebug() << "../source/app/
// nimManager.cpp" << __FUNCTION__ (asm: fromAscii file at 0x3d1c64,
// __func__ at 0x3d1afc), then m_kickout/m_b30/m_connectStatus=false,
// m_delayLogin=true, emit sigLogouted() (asm strb 0 at +0x29/+0x30/
// +0x28, 1 at +0x34, bl sigLogouted). Qt-gated like disconnectNim.
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
// ADDRESS: FIRMWAREEXE 0x002551b8
// SYMBOL: _ZN10NimManager15nimLogoutSucessEv
void NimManager::nimLogoutSucess()
{
    qDebug() << "../source/app/nimManager.cpp" << __FUNCTION__;
    m_kickout = false;
    m_b30 = false;
    m_connectStatus = false;
    m_delayLogin = true;
    emit sigLogouted();
}
#endif

// ADDRESS: FIRMWAREEXE 0x00255360
// SYMBOL: _Z11NimLogoutCBPKcPKv
void NimLogoutCB(const char *, const void *user_data)
{
    const_cast<NimManager *>(static_cast<const NimManager *>(user_data))->nimLogoutSucess();
}
