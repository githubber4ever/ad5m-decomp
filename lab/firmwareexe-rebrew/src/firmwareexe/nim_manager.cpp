#include <stdint.h>

class NimManager {
public:
    uint8_t pad0[0x28];
    bool m_connectStatus; // +0x28
    bool m_kickout;       // +0x29
    uint8_t pad1[0x0a];
    bool m_delayLogin;    // +0x34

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
