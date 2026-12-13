#include <stdint.h>
#include <string>
// TU boundary (consolidation review): class-owned TU, already
// consolidated. Verified in firmwareExe .symtab (STT_FILE locals
// + nm -S): all NimManager bodies are one nimManager.cpp TU --
// setRegInfo 0x254ed8 (0x46 B), the five accessors here
// 0x254f20..0x25500c, stopConnectNim 0x254f30, registerNimCallBack
// 0x254f44, nimLoginFailed/nimLogout 0x254fdd/0x254fe9,
// disconnectNim 0x255014 (0x19a B), dtor 0x255368 (0x366 B), ctor
// 0x255cc0 (0x288 B) -- interleaved with bodies tracked in
// ff_batch7_app.cpp / flashforge_app_extra.cpp /
// ff_batch8_settings_ui.cpp / ff_batch10_net_cloud.cpp. Pulling
// those in needs rebinding their file= entries in
// rebrew-functions.toml (outside this lane's writable scope);
// moc trio stays in moc_meta_object/moc_metacast/moc_metacall.cpp.
// All five rows here share one -O2 flag set; never merge -O0
// ffsdk bodies into this TU.

// Interleaved neighbours (same original TU, canonical bodies elsewhere):
// setRegInfo @0x254ed8 (ff_batch7_app.cpp), stopConnectNim @0x254f30 /
// registerNimCallBack @0x254f44 (flashforge_app_extra.cpp /
// ff_batch8_settings_ui.cpp), nimLoginFailed/nimLogout @0x254fdd/0x254fe9
// (flashforge_app_extra.cpp), disconnectNim @0x255014 + NIM callback
// thunks (match-lib remainder). This TU holds only the five VA-
// contiguous accessor bodies @0x254f20..0x25500c that need no NIM SDK
// link symbols.
// TU: nim_manager.cpp — original NimManager class TU (moc trio +
// dtor live in moc_meta_object.cpp / moc_metacast.cpp /
// moc_metacall.cpp; sendP2PDataMsg/setRegInfo in ff_batch10_net_cloud.cpp
// / ff_batch7_app.cpp). All five bodies below are -O2 (rebrew
// default) and VA-ordered 0x254f20..0x25500c; do not merge -O0
// ffsdk bodies into this TU.
// Canonical NimManager member layout (QObject-derived, vptr at +0;
// offsets taken from the defining TUs cited and cross-checked
// against original/firmwareexe-rebrew/firmwareExe):
//   +0x00 QObject base (8B on target: vptr + d_ptr),
//   +0x1c/+0x20 std::string m_s1c/m_s20 and +0x30 bool m_b30
//   (ff_batch10_net_cloud.cpp sendP2PDataMsg passes m_s1c/m_s20 as
//   nimP2PSendMessage targets around m_b30 toggles; names kept
//   verbatim — no longer name is evidenced by metaObject strings).
//   +0x28 bool returned by getNimCntStatus(), set by
//   setConnectStatus(bool) and nimLoginFailed (flashforge_app_extra).
// std::string is 4B on this target, so +0x28/+0x29/+0x34 below are
// unchanged. The five bodies here touch only +0x28/+0x29/+0x34, so
// naming the +0x1c/+0x20/+0x30 slots cannot alter their codegen.
// Note: ff_batch7_app.cpp models NimRegInfo m_regInfo at +0x08
// (setRegInfo; NimRegInfo is 0x1cB per ff_batch9_struct_dtors.cpp:
// s_0@+0x0, s_1@+0x4, id@+0x8, s_2@+0x10, s_3@+0x14, s_4@+0x18),
// which overlaps m_s1c/m_s20 under the offsets above. Those per-TU
// spellings are not reconciled field-by-field (cf. InputCamera in
// ff_batch10_camera.cpp); pad_reg below covers +0x08..+0x1b only, so
// this TU claims neither m_regInfo's tail nor a size for it.
// Real Qt 4.8.6 QObject/QMetaObject when built with the Qt include
// path (same __has_include pattern as moc_serial_object.cpp); stub
// fallback preserves EXACT matches under the default no-Qt cflags.
// Real QObject is 8B (vptr + d_ptr), matching the stub below, so
// +0x08 onwards is unchanged in both modes.
#if defined(__has_include) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>)
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#else
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
                QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
};

class QObject {
public:
    // Slot order per _ZTV10NimManager (0x3e7958, 56B): metaObject,
    // qt_metacast, qt_metacall, D1, D0, then inherited QObject slots.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr; // +0x04 (QObject size 0x08)
};
#endif

class NimManager : public QObject {
public:
    uint8_t pad_reg[0x14];     // +0x08..+0x1b (ff_batch7_app NimRegInfo head; unclaimed here)
    std::string m_s1c;         // +0x1c (ff_batch10_net_cloud sendP2PDataMsg target)
    std::string m_s20;         // +0x20 (ff_batch10_net_cloud sendP2PDataMsg target)
    uint8_t pad24[0x04];       // +0x24..+0x27
    bool m_connectStatus;      // +0x28
    bool m_kickout;            // +0x29
    uint8_t pad2a[0x06];       // +0x2a..+0x2f
    bool m_b30;                // +0x30 (ff_batch10_net_cloud sendP2PDataMsg toggle)
    uint8_t pad31[0x03];       // +0x31..+0x33
    bool m_delayLogin;         // +0x34

    bool getNimCntStatus();
    void setConnectStatus(bool status);
    void nimCleanup();
    void delayLogin();
    void doKickout();
};

// ADDRESS: FIRMWAREEXE 0x00254f20
bool NimManager::getNimCntStatus()
{
    return m_connectStatus;
}

// ADDRESS: FIRMWAREEXE 0x00254f28
void NimManager::setConnectStatus(bool status)
{
    m_connectStatus = status;
}

// ADDRESS: FIRMWAREEXE 0x00255000
void NimManager::nimCleanup()
{
}

// ADDRESS: FIRMWAREEXE 0x00255004
void NimManager::delayLogin()
{
    m_delayLogin = false;
}

// ADDRESS: FIRMWAREEXE 0x0025500c
void NimManager::doKickout()
{
    m_kickout = false;
}
