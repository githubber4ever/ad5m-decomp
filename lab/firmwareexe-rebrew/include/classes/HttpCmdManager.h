#ifndef REBREW_SCAFFOLD_HTTPCMDMANAGER_H
#define REBREW_SCAFFOLD_HTTPCMDMANAGER_H

#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <string>
#include <vector>
#include <pthread.h>

// QMutex is 4B on ARM32 (single Data* slot at +0x14 below, per
// canonical ff_batch10_net_cloud.cpp HttpCmdManager m_mutex).
// LIBRARY attribution (re-verified 2026-12-15): HttpCmdManager::
// bodies are first-party FlashForge FUNCTION, never LIBRARY;
// interleaved std::/Json weak clones in its TU stay LIBRARY
// sourceless (see skeletons/HttpCmdManager.cpp). Header is
// declaration-only evidence, no bodies defined here.

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e4d50) & vtable (_ZTV @ 0x003e4d60)
class AppNetworkManager;

class HttpCmdManager : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6: staticMetaObject @ 0x003e4cb0, qt_meta_data @ 0x003e4cec, qt_meta_stringdata @ 0x003e4cc0, super=QObject)
public:
    // _ZN14HttpCmdManager16staticMetaObjectE @0x003e4cb0, 16B OBJECT
    // (.rodata) = {super _ZN7QObject16staticMetaObjectE @0x006a14b8,
    // stringdata @0x003e4cc0 (44B), data @0x003e4cec (rev6, methodCount 1,
    // signalCount 1), extradata @0x003e4d98 (8B)}. Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN14HttpCmdManager25staticMetaObjectExtraDataE @0x003e4d98, 8B
    // OBJECT GLOBAL HIDDEN (.rodata): {0, qt_static_metacall
    // @0x0026fee0} -- SMO word4 points here (see ff_batch8_final_o2
    // CameraFacade pattern). Declared-only here.
    static const void *const staticMetaObjectExtraData[2];
    // --- Canonical member layout (QObject 8B head; offsets per
    // ff_batch10_net_cloud.cpp HttpCmdManager, cross-checked vs
    // ctor @0x001d5a40 / start @0x001dada4 / isMqttOnline
    // @0x001d58e0; declaration-only here, no TU odr-uses these
    // members through this header, so spelling them emits no code) ---
    struct AckItem { // 5x std::string (4B each), ackMsg args
        std::string a; std::string b; std::string c; std::string d; std::string e;
    };
    bool m_stop;                  // +0x08
    volatile bool m_mqttOnline;   // +0x09 (isMqttOnline ldrb+uxtb)
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14 (4B; canonical ff_batch10_net_cloud.cpp)
    std::vector<AckItem> m_acks;  // +0x18 (12B -> +0x24)
    std::string m_baseUrl;        // +0x24 (start arg1 store)
    std::string m_authToken;      // +0x28 (start arg2; updateAuthToken store)
    std::string m_clientId;       // +0x2c (start arg3)
    uint64_t m_cmdLastMsgId;      // +0x30 (start 4th arg)
    // +0x38/+0x40/+0x48 (ctor @0x001d5a40: str 3 @+0x38,
    // strd 0 @+0x40/+0x48): threadLoop @0x001dd80c loads
    // [this,#0x38], subs #1, cmp #0x258 (600) unsigned -- a
    // countdown/interval in seconds; loads/strd the two 64-bit
    // words at +0x40/+0x48 under m_mutex (dmb sy @0x1dda02)
    // as idle timestamps compared with ldrd/cmpeq. Names are
    // role descriptions from those accesses, not evidenced
    // source names; offsets/types are the verified part.
    uint32_t m_pollIntervalSec;     // +0x38 (ctor 3; threadLoop cmp 0x258)
    uint64_t m_lastPullMs;          // +0x40 (strd/ldrd under m_mutex in threadLoop)
    uint64_t m_lastHeartbeatMs;     // +0x48 (strd/ldrd under m_mutex in threadLoop)
    AppNetworkManager *m_net;     // +0x50 (new AppNetworkManager(10) in ctor @0x001d5a40; canonical ff_batch10_net_cloud.cpp)
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sigCmdMsg(std::string)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026fecc: HttpCmdManager::metaObject() const
    // slot[ 1] @ 0x0026ffd4: HttpCmdManager::qt_metacast(char const*)
    // slot[ 2] @ 0x00270000: HttpCmdManager::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001d7a48: HttpCmdManager::~HttpCmdManager()
    // slot[ 4] @ 0x001d7d14: HttpCmdManager::~HttpCmdManager()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x001d58e0 (130 B) _ZN14HttpCmdManager12isMqttOnlineEv
    //   HttpCmdManager::isMqttOnline();
    // 0x001d5964 (220 B) _ZN14HttpCmdManager14getRequestInfoERSsS0_S0_
    //   HttpCmdManager::getRequestInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x001d5a40 (188 B) _ZN14HttpCmdManagerC1EP7QObject
    //   HttpCmdManager::HttpCmdManager(QObject*);
    // 0x001d5a40 (188 B) _ZN14HttpCmdManagerC2EP7QObject
    //   HttpCmdManager::HttpCmdManager(QObject*);
    // 0x001d5afc (764 B) _ZN14HttpCmdManager18buildCommonHeadersERSt6vectorISsSaISsEE
    //   HttpCmdManager::buildCommonHeaders(std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >&);
    // 0x001d5df8 (6796 B) _ZN14HttpCmdManager11doFlushAcksEv
    //   HttpCmdManager::doFlushAcks();
    // 0x001d7884 (452 B) _ZN14HttpCmdManager4stopEv
    //   HttpCmdManager::stop();
    // 0x001d7a48 (716 B) _ZN14HttpCmdManagerD1Ev
    //   HttpCmdManager::~HttpCmdManager();
    // 0x001d7a48 (716 B) _ZN14HttpCmdManagerD2Ev
    //   HttpCmdManager::~HttpCmdManager();
    // 0x001d7d14 (18 B) _ZN14HttpCmdManagerD0Ev
    //   HttpCmdManager::~HttpCmdManager();
    // 0x001d7d28 (632 B) _ZN14HttpCmdManager13setMqttOnlineEb
    //   HttpCmdManager::setMqttOnline(bool);
    // 0x001d7fa0 (1260 B) _ZN14HttpCmdManager15updateAuthTokenERKSs
    //   HttpCmdManager::updateAuthToken(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001d848c (1676 B) _ZN14HttpCmdManager6ackMsgERKSsS1_S1_S1_S1_
    //   HttpCmdManager::ackMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001d8b18 (8844 B) _ZN14HttpCmdManager13doPullCmdListEv
    //   HttpCmdManager::doPullCmdList();
    // 0x001dada4 (6194 B) _ZN14HttpCmdManager5startERKSsS1_S1_y
    //   HttpCmdManager::start(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, unsigned long long);
    // 0x001dc5d8 (4658 B) _ZN14HttpCmdManager11doHeartbeatEv
    //   HttpCmdManager::doHeartbeat();
    // 0x001dd80c (1908 B) _ZN14HttpCmdManager10threadLoopEv
    //   HttpCmdManager::threadLoop();
    // 0x001ddf80 (14 B) _ZN14HttpCmdManager13httpCmdThreadEPv
    //   HttpCmdManager::httpCmdThread(void*);
    // 0x0026fecc (20 B) _ZNK14HttpCmdManager10metaObjectEv
    //   HttpCmdManager::metaObject() const;
    // 0x0026fee0 (210 B) _ZN14HttpCmdManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   HttpCmdManager::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026ffb4 (30 B) _ZN14HttpCmdManager9sigCmdMsgESs
    //   HttpCmdManager::sigCmdMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026ffd4 (44 B) _ZN14HttpCmdManager11qt_metacastEPKc
    //   HttpCmdManager::qt_metacast(char const*);
    // 0x00270000 (44 B) _ZN14HttpCmdManager11qt_metacallEN11QMetaObject4CallEiPPv
    //   HttpCmdManager::qt_metacall(QMetaObject::Call, int, void**);
};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_HttpCmdManager_m_stop_0x08[
    (__builtin_offsetof(HttpCmdManager, m_stop) == 0x08) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_mutex_0x14[
    (__builtin_offsetof(HttpCmdManager, m_mutex) == 0x14) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_baseUrl_0x24[
    (__builtin_offsetof(HttpCmdManager, m_baseUrl) == 0x24) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_cmdLastMsgId_0x30[
    (__builtin_offsetof(HttpCmdManager, m_cmdLastMsgId) == 0x30) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_pollIntervalSec_0x38[
    (__builtin_offsetof(HttpCmdManager, m_pollIntervalSec) == 0x38) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_lastPullMs_0x40[
    (__builtin_offsetof(HttpCmdManager, m_lastPullMs) == 0x40) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_lastHeartbeatMs_0x48[
    (__builtin_offsetof(HttpCmdManager, m_lastHeartbeatMs) == 0x48) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_m_net_0x50[
    (__builtin_offsetof(HttpCmdManager, m_net) == 0x50) ? 1 : -1];
typedef char rebrew_assert_HttpCmdManager_sizeof_0x58[
    (sizeof(HttpCmdManager) == 0x58) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_HTTPCMDMANAGER_H
