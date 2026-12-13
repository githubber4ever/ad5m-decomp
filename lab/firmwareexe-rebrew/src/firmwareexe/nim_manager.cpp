#include <stdint.h>

// TU: nim_manager.cpp — original NimManager class TU (moc trio +
// dtor live in moc_meta_object.cpp / moc_metacast.cpp /
// moc_metacall.cpp; sendP2PDataMsg/setRegInfo in ff_batch10_net_cloud.cpp
// / ff_batch7_app.cpp). All five bodies below are -O2 (rebrew
// default) and VA-ordered 0x254f20..0x25500c; do not merge -O0
// ffsdk bodies into this TU.
// Canonical NimManager member layout (QObject-derived, vptr at +0):
//   +0x00 QObject base (meta cast in moc_metacast.cpp), +0x08 NimRegInfo
//   m_regInfo (ff_batch7_app.cpp: pad[8] + NimRegInfo; ff_batch9_struct_dtors.cpp
//   NimRegInfo = 5 std::string + 8B pad), +0x1c/+0x20 std::string pair and
//   +0x30 bool (ff_batch10_net_cloud.cpp sendP2PDataMsg), then the bools below.
// std::string is 4B on this target, so +0x28/+0x29/+0x34 are unchanged.
// NOTE (no codegen impact, names only): the +0x1c/+0x20 strings are
// m_s1c/m_s20 in ff_batch10_net_cloud.cpp and the +0x30 bool is m_b30
// there; they stay inside pad0 here because no TU evidences longer
// names for them. The +0x28 bool is returned by getNimCntStatus()
// (i.e. the connect status set by setConnectStatus(bool)).
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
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

class NimManager : public QObject {
public:
    uint8_t pad0[0x20];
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
