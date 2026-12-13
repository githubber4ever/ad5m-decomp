#include <stdint.h>

// TU layout: WIFINAMESPACE::WifiInfo setters (0x000dc4a8..) then
// getters, contiguous VAs; single original class TU, keep together.
// First-party FlashForge FUNCTIONs (Qt QString members), not LIBRARY.
// Canonical layout (sizeof 0x24, ARM32): m_ssid+0x00, m_password+0x04,
// m_identity+0x08, m_eapMethod+0x0c, m_eapPhase2+0x10, m_locked+0x14,
// m_signalLevel+0x18, m_wifiMgmt+0x1c, m_connect+0x20 -- identical in
// ff_batch8_settings_ui.cpp / ff_batch11_print_wifi.cpp bodies.
// Consolidation boundary: ctor/dtor and QString getters
// ssid/password/identity/connect 0x000dc4ec..0x000dc534 stay in
// ff_batch11_print_wifi.cpp (-ffunction-sections, real Qt headers);
// flag sets differ from this stub-Qt TU, so no merge.
// (ctor _ZN13WIFINAMESPACE8WifiInfoC1Ev init-lists). Enum enumerators
// stay *_0 singletons: no binary evidence was found in-tree assigning
// named values beyond 0 (ctors store only the 0 enumerator), so do not
// invent WPA/EAP level names. Hand-rolled QString stub (one void* d,
// 4B on ARM32) kept over real Qt4 header: no Qt headers in-tree here
// and rebrew codegen must stay byte-identical.

class QString {
public:
    void *d;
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

