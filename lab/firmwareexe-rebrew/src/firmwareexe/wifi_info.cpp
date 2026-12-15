#include <stdint.h>
#include <stddef.h>

// TU layout: WIFINAMESPACE::WifiInfo setters (0x000dc4a8..) then
// getters, contiguous VAs; single original class TU, keep together.
// Class-owned TU boundary (verified via .symtab contiguity +
// rebrew-functions.toml flag sets): this file binds the 14
// scalar setters/getters 0x000dc4a8..0x000dc4e8 under stub-Qt
// flags (no -ffunction-sections); the QString-accessor tail
// (ctors 0x000dc23c/0x000dc334, dtor 0x000dc430,
// ssid/password/identity/connect 0x000dc4ec..0x000dc54c,
// operator= 0x000dc54c) stays in ff_batch11_print_wifi.cpp
// under real Qt headers + -ffunction-sections. Merging across
// those flag sets would break codegen, so fragmentation here
// is flag-driven, not accidental; see consolidation note below.
// First-party FlashForge FUNCTIONs (Qt QString members), not LIBRARY.
// Canonical layout (sizeof 0x24, ARM32), offset-verified against
// firmwareExe asm (rebrew binary asm show):
//   m_ssid+0x00 QString   (setSSIDName adds r0,#0x00 @0xdc4cc tail->QString::operator=)
//   m_password+0x04       (setPassword adds r0,#4 @0xdc4b8)
//   m_identity+0x08       (setIdentity adds r0,#8 @0xdc4c0)
//   m_eapMethod+0x0c      (setEapMothod str r1,[r0,#0xc] @0xdc4b0; eapMethod ldr [r0,#0xc] @0xdc4dc)
//   m_eapPhase2+0x10      (setEapPhase2 str r1,[r0,#0x10] @0xdc4b4; eapPhsae2 ldr [r0,#0x10] @0xdc4e0)
//   m_locked+0x14         (setLockedFlag str r1,[r0,#0x14] @0xdc4ac; locked ldr [r0,#0x14] @0xdc4e8)
//   m_signalLevel+0x18    (setSignalLevel str r1,[r0,#0x18] @0xdc4a8; signalLevel ldr [r0,#0x18] @0xdc4e4)
//   m_wifiMgmt+0x1c       (setWifiMgmt str r1,[r0,#0x1c] @0xdc4c8; wifiMgmt ldr [r0,#0x1c] @0xdc4d8)
//   m_connect+0x20        (setConnect adds r0,#0x20 @0xdc4d0)
// -- identical field order/types in ff_batch8_settings_ui.cpp /
// ff_batch11_print_wifi.cpp WifiInfo declarations; member names here
// match both sibling TUs exactly (no pad/unk members in this class).
// Consolidation boundary: ctors (0x000dc23c/0x000dc334), dtor
// (0x000dc430), QString getters ssid/password/identity/connect
// (0x000dc4ec..0x000dc54c) and operator= (0x000dc54c) stay in
// ff_batch11_print_wifi.cpp (-ffunction-sections, real Qt headers);
// flag sets differ from this stub-Qt TU, so no merge, and no shared
// header is introduced here (scoped lane owns only this TU; sibling
// declarations stay file-local stubs with identical layout).
// (ctor _ZN13WIFINAMESPACE8WifiInfoC1Ev @0xdc23c stores 0 to
// +0x14/+0x18/+0x1c @0xdc288-8c and +0x0c/+0x10 @0xdc30c-0e -- only
// the 0 enumerator is evidenced). Enum enumerators stay *_0
// singletons: no binary evidence was found in-tree assigning named
// values beyond 0 (ctors store only the 0 enumerator), so do not
// invent WPA/EAP level names. Consolidation: this TU is
// already the class-owned fragment (14 bodies, VA order, plain
// -O2); the flag-split tail in ff_batch11_print_wifi.cpp cannot
// merge here without breaking codegen (above), so no code
// moves in this lane.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only, at
// -O2 -std=gnu++11): 14 matched (10 EXACT + 4 RELOC, 62B) =
// exactly the 14 bound first-party FUNCTION rows above; 0
// no-row candidates, 0 LIBRARY rows emitted (stub-Qt TU, Qt
// 4.8.6 is DT_NEEDED). Never --apply from this TU (would
// mis-tag all 14 FUNCTION rows LIBRARY); per-file `rebrew test`
// 10 EXACT + 4 RELOC unchanged.
// Hand-rolled QString stub (one Data* d,
// 4B on ARM32; Qt 4.8.6 QString::Data is the refcounted string
// header, cf. ff_batch10_ui_core.cpp canonical stub) kept over
// real Qt4 header: this TU's rebrew cflags have no Qt include
// path recorded (headers_hash empty) and real Qt4 QString would
// change copy/assign codegen; siblings using real headers
// (ff_batch11_print_wifi.cpp) verify separately. Rebrew codegen
// must stay byte-identical (Data* is still one 4B word on ARM32).

class QString {
public:
    struct Data;
    Data *d;
    QString(const QString &other);
    ~QString();
    QString &operator=(const QString &other);
};

namespace WIFINAMESPACE {

enum WifiSignalLevel {
    SIGNAL_LEVEL_0 = 0
};

enum WifiLockFlag {
    LOCK_FLAG_0 = 0
};

enum eap_method {
    EAP_METHOD_0 = 0
};

enum eap_phase_authentication {
    EAP_PHASE2_0 = 0
};

enum WI_FI_key_mgmt {
    KEY_MGMT_0 = 0
};

class WifiInfo {
public:
    QString m_ssid;                      // +0x00
    QString m_password;                  // +0x04
    QString m_identity;                  // +0x08
    eap_method m_eapMethod;              // +0x0c
    eap_phase_authentication m_eapPhase2;// +0x10
    WifiLockFlag m_locked;               // +0x14
    WifiSignalLevel m_signalLevel;       // +0x18
    WI_FI_key_mgmt m_wifiMgmt;           // +0x1c
    QString m_connect;                   // +0x20

    void setSignalLevel(WifiSignalLevel level);
    void setLockedFlag(WifiLockFlag flag);
    void setEapMothod(eap_method method);
    void setEapPhase2(eap_phase_authentication phase2);
    void setPassword(QString password);
    void setIdentity(QString identity);
    void setWifiMgmt(WI_FI_key_mgmt mgmt);
    void setSSIDName(QString ssid);
    void setConnect(QString connect);

    WI_FI_key_mgmt wifiMgmt() const;
    eap_method eapMethod() const;
    eap_phase_authentication eapPhsae2() const;
    WifiSignalLevel signalLevel() const;
    WifiLockFlag locked() const;
};

} // namespace WIFINAMESPACE

// Offset-verified layout pins (ARM32, sizeof 0x24): evidenced by
// setter/getter asm @0xdc4a8..0xdc4e8 (adds/str/ldr offsets in TU
// header) and ctor zero stores @0xdc288..0xdc30e. C-array typedef
// (TU has no -std flag; pre-C++11 default). No code emitted.
// ILP32-only: on LP64 hosts void* widens QString to 8B and offsets
// shift (cf. pmic-data.h / language_filament_ui.cpp guards).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char wifi_assert_ssid[(offsetof(WIFINAMESPACE::WifiInfo, m_ssid) == 0x00) ? 1 : -1];
typedef char wifi_assert_password[(offsetof(WIFINAMESPACE::WifiInfo, m_password) == 0x04) ? 1 : -1];
typedef char wifi_assert_identity[(offsetof(WIFINAMESPACE::WifiInfo, m_identity) == 0x08) ? 1 : -1];
typedef char wifi_assert_eapMethod[(offsetof(WIFINAMESPACE::WifiInfo, m_eapMethod) == 0x0c) ? 1 : -1];
typedef char wifi_assert_eapPhase2[(offsetof(WIFINAMESPACE::WifiInfo, m_eapPhase2) == 0x10) ? 1 : -1];
typedef char wifi_assert_locked[(offsetof(WIFINAMESPACE::WifiInfo, m_locked) == 0x14) ? 1 : -1];
typedef char wifi_assert_signalLevel[(offsetof(WIFINAMESPACE::WifiInfo, m_signalLevel) == 0x18) ? 1 : -1];
typedef char wifi_assert_wifiMgmt[(offsetof(WIFINAMESPACE::WifiInfo, m_wifiMgmt) == 0x1c) ? 1 : -1];
typedef char wifi_assert_connect[(offsetof(WIFINAMESPACE::WifiInfo, m_connect) == 0x20) ? 1 : -1];
typedef char wifi_assert_size[(sizeof(WIFINAMESPACE::WifiInfo) == 0x24) ? 1 : -1];
// No vtable/typeinfo/singleton for WifiInfo in stock symtab
// (non-polymorphic; no _ZTVN13WIFINAMESPACE8WifiInfoE or
// _ZTIN13WIFINAMESPACE8WifiInfoE, no
// staticMetaObject) -- member-only layout above is complete.
typedef char wifi_assert_ssid_size[(sizeof(WIFINAMESPACE::WifiInfo::m_ssid) == 4) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x000dc4a8
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo14setSignalLevelENS_15WifiSignalLevelE
void WIFINAMESPACE::WifiInfo::setSignalLevel(WIFINAMESPACE::WifiSignalLevel level)
{
    m_signalLevel = level;
}

// ADDRESS: FIRMWAREEXE 0x000dc4ac
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo13setLockedFlagENS_12WifiLockFlagE
void WIFINAMESPACE::WifiInfo::setLockedFlag(WIFINAMESPACE::WifiLockFlag flag)
{
    m_locked = flag;
}

// ADDRESS: FIRMWAREEXE 0x000dc4b0
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo12setEapMothodENS_10eap_methodE
void WIFINAMESPACE::WifiInfo::setEapMothod(WIFINAMESPACE::eap_method method)
{
    m_eapMethod = method;
}

// ADDRESS: FIRMWAREEXE 0x000dc4b4
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo12setEapPhase2ENS_24eap_phase_authenticationE
void WIFINAMESPACE::WifiInfo::setEapPhase2(WIFINAMESPACE::eap_phase_authentication phase2)
{
    m_eapPhase2 = phase2;
}

// ADDRESS: FIRMWAREEXE 0x000dc4b8
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo11setPasswordE7QString
void WIFINAMESPACE::WifiInfo::setPassword(QString password)
{
    m_password = password;
}

// ADDRESS: FIRMWAREEXE 0x000dc4c0
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo11setIdentityE7QString
void WIFINAMESPACE::WifiInfo::setIdentity(QString identity)
{
    m_identity = identity;
}

// ADDRESS: FIRMWAREEXE 0x000dc4c8
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo11setWifiMgmtENS_14WI_FI_key_mgmtE
void WIFINAMESPACE::WifiInfo::setWifiMgmt(WIFINAMESPACE::WI_FI_key_mgmt mgmt)
{
    m_wifiMgmt = mgmt;
}

// ADDRESS: FIRMWAREEXE 0x000dc4cc
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo11setSSIDNameE7QString
void WIFINAMESPACE::WifiInfo::setSSIDName(QString ssid)
{
    m_ssid = ssid;
}

// ADDRESS: FIRMWAREEXE 0x000dc4d0
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfo10setConnectE7QString
void WIFINAMESPACE::WifiInfo::setConnect(QString connect)
{
    m_connect = connect;
}

// ADDRESS: FIRMWAREEXE 0x000dc4d8
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo8wifiMgmtEv
WIFINAMESPACE::WI_FI_key_mgmt WIFINAMESPACE::WifiInfo::wifiMgmt() const
{
    return m_wifiMgmt;
}

// ADDRESS: FIRMWAREEXE 0x000dc4dc
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo9eapMethodEv
WIFINAMESPACE::eap_method WIFINAMESPACE::WifiInfo::eapMethod() const
{
    return m_eapMethod;
}

// ADDRESS: FIRMWAREEXE 0x000dc4e0
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo9eapPhsae2Ev
WIFINAMESPACE::eap_phase_authentication WIFINAMESPACE::WifiInfo::eapPhsae2() const
{
    return m_eapPhase2;
}

// ADDRESS: FIRMWAREEXE 0x000dc4e4
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo11signalLevelEv
WIFINAMESPACE::WifiSignalLevel WIFINAMESPACE::WifiInfo::signalLevel() const
{
    return m_signalLevel;
}

// ADDRESS: FIRMWAREEXE 0x000dc4e8
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo6lockedEv
WIFINAMESPACE::WifiLockFlag WIFINAMESPACE::WifiInfo::locked() const
{
    return m_locked;
}

