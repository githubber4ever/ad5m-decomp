#ifndef REBREW_SCAFFOLD_NIMMANAGER_H
#define REBREW_SCAFFOLD_NIMMANAGER_H

#include <QtCore/QObject>
#include <string>
#include <stdint.h>
// LIBRARY attribution (re-verified 2026-12-15): NimManager::
// bodies are first-party FlashForge FUNCTION, never LIBRARY
// (NetEase Nim SDK is DT_NEEDED, zero static rows); header is
// declaration-only evidence, no bodies defined here.

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e7948) & vtable (_ZTV @ 0x003e7958)
class NimManager : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6: staticMetaObject @ 0x003e7788, qt_meta_data @ 0x003e7848, qt_meta_stringdata @ 0x003e7798, super=QObject)
public:
    // _ZN10NimManager16staticMetaObjectE @0x003e7788, 16B OBJECT (.rodata)
    // = {super _ZN7QObject16staticMetaObjectE @0x006a14b8, stringdata
    // @0x003e7798 (173B), data @0x003e7848 (rev6, methodCount 9,
    // signalCount 7), extradata @0x003e7990 (8B)}. Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN10NimManager25staticMetaObjectExtraDataE @0x003e7990, 8B
    // OBJECT GLOBAL HIDDEN (.rodata): {0, qt_static_metacall
    // @0x00271e38}. Declared-only here.
    static const void *const staticMetaObjectExtraData[2];
    // Singleton _ZN10NimManager14instNimManagerE @0x006a2574, 4B OBJECT
    // GLOBAL (.bss) = NimManager* (.symtab-verified; decl-only here).
    static NimManager *instNimManager;
    // --- Canonical member layout (QObject 8B head; offsets per
    // nim_manager.cpp NimManager, ctor @0x00255cc0 asm-verified:
    // string-inits at abs +0x08/+0x0c/+0x18/+0x1c/+0x20, strb 0 at
    // +0x28/+0x29/+0x30..+0x33, strb 1 at +0x34; declaration-only
    // here, flat head matches nim_manager.cpp -- typing the head as
    // NimRegInfo (int64_t id, 8-aligned) regresses accessors there,
    // so the a/b/id/c span stays flat storage as canonical) ---
    struct NimRegInfo { // m_regInfo subobject, 0x1cB at +0x08
        std::string a; // +0x08
        std::string b; // +0x0c
        int64_t id;    // +0x10
        std::string c; // +0x18
        std::string d; // +0x1c (sendP2PDataMsg target)
        std::string e; // +0x20 (sendP2PDataMsg target)
    };
    uint8_t m_regInfo_ab_id_c[0x14]; // +0x08..+0x1b flat head (canonical spelling; NimRegInfo above documents sub-fields)
    std::string m_regInfo_d;   // +0x1c m_regInfo.d
    std::string m_regInfo_e;   // +0x20 m_regInfo.e
    uint8_t pad24[0x04];       // +0x24..+0x27
    bool m_connectStatus;      // +0x28 (getNimCntStatus/setConnectStatus)
    bool m_kickout;            // +0x29
    uint8_t pad2a[0x06];       // +0x2a..+0x2f
    bool m_b30;                // +0x30 (sendP2PDataMsg toggle)
    bool m_b31;                // +0x31 (ctor strb 0; name not evidenced)
    bool m_b32;                // +0x32 (ctor strb 0; name not evidenced)
    bool m_b33;                // +0x33 (ctor strb 0; name not evidenced)
    bool m_delayLogin;         // +0x34
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sigNimConnected()
    //   signal: sigNimLoginFailed()
    //   signal: sigNimRecvMsg(std::string)
    //   signal: sigLogoutPre()
    //   signal: sigLogouted()
    //   signal: sigNimDisconnected()
    //   signal: sigUpdateMsg()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   delayLogin()
    //   slot:   nimCleanup()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271e24: NimManager::metaObject() const
    // slot[ 1] @ 0x00272014: NimManager::qt_metacast(char const*)
    // slot[ 2] @ 0x00272040: NimManager::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00255368: NimManager::~NimManager()
    // slot[ 4] @ 0x002556d0: NimManager::~NimManager()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x00254ed8 (70 B) _ZN10NimManager10setRegInfoE10NimRegInfo
    //   NimManager::setRegInfo(NimRegInfo);
    // 0x00254f20 (6 B) _ZN10NimManager15getNimCntStatusEv
    //   NimManager::getNimCntStatus();
    // 0x00254f28 (6 B) _ZN10NimManager16setConnectStatusEb
    //   NimManager::setConnectStatus(bool);
    // 0x00254f30 (18 B) _ZN10NimManager14stopConnectNimEv
    //   NimManager::stopConnectNim();
    // 0x00254f44 (150 B) _ZN10NimManager19registerNimCallBackEv
    //   NimManager::registerNimCallBack();
    // 0x00254fdc (10 B) _ZN10NimManager14nimLoginFailedEv
    //   NimManager::nimLoginFailed();
    // 0x00254fe8 (24 B) _ZN10NimManager9nimLogoutEv
    //   NimManager::nimLogout();
    // 0x00255000 (2 B) _ZN10NimManager10nimCleanupEv
    //   NimManager::nimCleanup();
    // 0x00255004 (8 B) _ZN10NimManager10delayLoginEv
    //   NimManager::delayLogin();
    // 0x0025500c (8 B) _ZN10NimManager9doKickoutEv
    //   NimManager::doKickout();
    // 0x00255014 (410 B) _ZN10NimManager13disconnectNimEv
    //   NimManager::disconnectNim();
    // 0x002551b8 (424 B) _ZN10NimManager15nimLogoutSucessEv
    //   NimManager::nimLogoutSucess();
    // 0x00255368 (870 B) _ZN10NimManagerD1Ev
    //   NimManager::~NimManager();
    // 0x00255368 (870 B) _ZN10NimManagerD2Ev
    //   NimManager::~NimManager();
    // 0x002556d0 (18 B) _ZN10NimManagerD0Ev
    //   NimManager::~NimManager();
    // 0x00255cc0 (648 B) _ZN10NimManagerC1Ev
    //   NimManager::NimManager();
    // 0x00255cc0 (648 B) _ZN10NimManagerC2Ev
    //   NimManager::NimManager();
    // 0x00255f48 (1274 B) _ZN10NimManager14doNimSendMsgCBESs
    //   NimManager::doNimSendMsgCB(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x002564c8 (856 B) _ZN10NimManager14nimLoginSucessEv
    //   NimManager::nimLoginSucess();
    // 0x00256820 (608 B) _ZN10NimManager9doReloginESs
    //   NimManager::doRelogin(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00256cd8 (1354 B) _ZN10NimManager7nimInitEv
    //   NimManager::nimInit();
    // 0x00257224 (1300 B) _ZN10NimManager16dealSubscribeMsgESs
    //   NimManager::dealSubscribeMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0025820c (2704 B) _ZN10NimManager8nimLoginEv
    //   NimManager::nimLogin();
    // 0x00258c9c (2148 B) _ZN10NimManager18nimTeamSendMessageESs
    //   NimManager::nimTeamSendMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00259500 (2764 B) _ZN10NimManager17nimP2PSendMessageESsSs
    //   NimManager::nimP2PSendMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00259fcc (436 B) _ZN10NimManager14sendP2PDataMsgESs
    //   NimManager::sendP2PDataMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0025a180 (2034 B) _ZN10NimManager14receiveMessageESs
    //   NimManager::receiveMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0025ad84 (1418 B) _ZN10NimManager15sendTeamDataMsgESsb
    //   NimManager::sendTeamDataMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, bool);
    // 0x0025b310 (1852 B) _ZN10NimManager16doNimSubscribeCBESs
    //   NimManager::doNimSubscribeCB(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0025c584 (532 B) _ZN10NimManager15startConnectNimEv
    //   NimManager::startConnectNim();
    // 0x00271e24 (20 B) _ZNK10NimManager10metaObjectEv
    //   NimManager::metaObject() const;
    // 0x00271e38 (348 B) _ZN10NimManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   NimManager::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271f94 (16 B) _ZN10NimManager15sigNimConnectedEv
    //   NimManager::sigNimConnected();
    // 0x00271fa4 (16 B) _ZN10NimManager17sigNimLoginFailedEv
    //   NimManager::sigNimLoginFailed();
    // 0x00271fb4 (30 B) _ZN10NimManager13sigNimRecvMsgESs
    //   NimManager::sigNimRecvMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00271fd4 (16 B) _ZN10NimManager12sigLogoutPreEv
    //   NimManager::sigLogoutPre();
    // 0x00271fe4 (16 B) _ZN10NimManager11sigLogoutedEv
    //   NimManager::sigLogouted();
    // 0x00271ff4 (16 B) _ZN10NimManager18sigNimDisconnectedEv
    //   NimManager::sigNimDisconnected();
    // 0x00272004 (16 B) _ZN10NimManager12sigUpdateMsgEv
    //   NimManager::sigUpdateMsg();
    // 0x00272014 (44 B) _ZN10NimManager11qt_metacastEPKc
    //   NimManager::qt_metacast(char const*);
    // 0x00272040 (48 B) _ZN10NimManager11qt_metacallEN11QMetaObject4CallEiPPv
    //   NimManager::qt_metacall(QMetaObject::Call, int, void**);
};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_NimManager_m_regInfo_d_0x1c[
    (__builtin_offsetof(NimManager, m_regInfo_d) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_NimManager_m_connectStatus_0x28[
    (__builtin_offsetof(NimManager, m_connectStatus) == 0x28) ? 1 : -1];
typedef char rebrew_assert_NimManager_m_delayLogin_0x34[
    (__builtin_offsetof(NimManager, m_delayLogin) == 0x34) ? 1 : -1];
typedef char rebrew_assert_NimManager_sizeof_0x38[
    (sizeof(NimManager) == 0x38) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_NIMMANAGER_H
