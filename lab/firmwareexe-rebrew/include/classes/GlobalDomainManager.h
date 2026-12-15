#ifndef REBREW_SCAFFOLD_GLOBALDOMAINMANAGER_H
#define REBREW_SCAFFOLD_GLOBALDOMAINMANAGER_H

#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <pthread.h>
#include <stdint.h>
#include <string>

// Field JSON keys per Config::setRegionDomains @0xf47e0 (ff_batch10_net_cloud.cpp):
// appUrl/sliceWeb/web/version/report at +0x00..+0x10 (5 std::string, 0x14B).
struct region_domains {
    std::string appUrl;    // +0x00
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10
};

class AppNetworkManager;

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e4e80) & vtable (_ZTV @ 0x003e4e90)
class GlobalDomainManager : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e4da0, super=QObject)
public:
    // _ZN19GlobalDomainManager16staticMetaObjectE @0x003e4da0, 16B
    // .rodata; qt_meta_data @0x003e4e04: 2 signals
    // sigDomainChanged(0)/sigAccountCleared(1). Declared-only here.
    static const QMetaObject staticMetaObject;
    // Canonical layout (global_domain_manager.cpp, sole ctor def;
    // verified 2026-12-15 against rebrew-functions.toml: bound
    // file= rows are setDeviceInfo/isLanded/getApiDomain/
    // sleepUntilDue (ff_batch11_serial_app.cpp), calcNextRefreshMs/
    // ~GlobalDomainManager D2 (ff_batch10_net_cloud.cpp),
    // nextFailBackoffMs (global_domain_manager.cpp), D0
    // (ff_batch7_dtors.cpp), domainThread (ff_batch7_net.cpp) and
    // the five moc_* rows; ctor/isPullDue/nextRandom carry only
    // sourceless partial rows (no file= binding); getDomains/
    // parseDomainResponse/stop/start/doPullOnce/threadLoop and
    // the remaining methods below have no toml row at all;
    // real Qt QObject base ends +0x08):
    // m_stop+0x08, m_thread+0x0c, m_threadStarted +0x10, m_mutex+0x14,
    // strings +0x18..+0x24 (m_deviceId via "sn=" @0x1e3116, m_model via
    // "model=" @0x1e2b7e, m_fwVersion via "fw_version=" @0x1e2bda; +0x18
    // name unevidenced, slot kept as m_s18 per canonical TU),
    // region_domains+0x28 (0x14B), flags +0x3c/+0x3d/+0x3e,
    // m_pad3f+0x3f, m_failCount+0x40, m_pad44[4]+0x44..+0x47,
    // m_nextRefreshMs +0x48, m_rngState+0x50,
    // m_emptyDataCount+0x58, m_net+0x5c (AppNetworkManager* new(32)
    // in ctor @0x1dec6a). Pads explicit per canonical
    // global_domain_manager.cpp / ff_batch10_net_cloud.cpp.
    volatile bool m_stop;         // +0x08
    volatile pthread_t m_thread;  // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::string m_s18;            // +0x18 (name not evidenced)
    std::string m_deviceId;       // +0x1c
    std::string m_model;          // +0x20
    std::string m_fwVersion;      // +0x24
    region_domains m_domains;     // +0x28
    bool m_forceRefresh;          // +0x3c
    bool m_accelerate;            // +0x3d
    bool m_keepAlive;             // +0x3e
    uint8_t m_pad3f;              // +0x3f
    uint32_t m_failCount;         // +0x40
    uint8_t m_pad44[4];           // +0x44..+0x47
    uint64_t m_nextRefreshMs;     // +0x48
    uint64_t m_rngState;          // +0x50
    uint32_t m_emptyDataCount;  // +0x58
    AppNetworkManager *m_net;     // +0x5c
    explicit GlobalDomainManager(QObject *parent = 0);
    // Stock slots 0-2 are moc virtuals (@0x27002c/@0x270158/@0x270184);
    // declaring overrides keeps this the key-function TU spelling
    // (global_domain_manager.cpp). Declared-only in this header.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~GlobalDomainManager();
    void stop();
    void setDeviceInfo(const std::string &a, const std::string &b, const std::string &c);
    bool isLanded();
    region_domains getDomains();
    std::string getApiDomain();
    bool isPullDue();
    void sleepUntilDue();
    uint64_t nextRandom();
    uint64_t calcNextRefreshMs();
    uint64_t nextFailBackoffMs();
    void resetEmptyDataCount();
    void parseDomainResponse(const std::string &resp, region_domains &out, bool &ok);
    void requestRefreshNow();
    void setAccelerate(bool v);
    void setKeepAlive(bool v);
    void onPullFailed(bool v);
    void clearCachedAccountInfo();
    void onEmptyDomainsData();
    void applyExternalDomain(const region_domains &d);
    void start();
    void doPullOnce();
    void threadLoop();
    static void *domainThread(void *arg);
    void sigDomainChanged(std::string _t1);
    void sigAccountCleared();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sigDomainChanged(std::string)
    //   signal: sigAccountCleared()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0027002c: GlobalDomainManager::metaObject() const
    // slot[ 1] @ 0x00270158: GlobalDomainManager::qt_metacast(char const*)
    // slot[ 2] @ 0x00270184: GlobalDomainManager::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001dfb24: GlobalDomainManager::~GlobalDomainManager()
    // slot[ 4] @ 0x001dfe20: GlobalDomainManager::~GlobalDomainManager()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x001dec3c (260 B) _ZN19GlobalDomainManagerC1EP7QObject
    //   GlobalDomainManager::GlobalDomainManager(QObject*);
    // 0x001dec3c (260 B) _ZN19GlobalDomainManagerC2EP7QObject
    //   GlobalDomainManager::GlobalDomainManager(QObject*);
    // 0x001ded40 (186 B) _ZN19GlobalDomainManager13setDeviceInfoERKSsS1_S1_
    //   GlobalDomainManager::setDeviceInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x001dedfc (146 B) _ZN19GlobalDomainManager8isLandedEv
    //   GlobalDomainManager::isLanded();
    // 0x001dee90 (306 B) _ZN19GlobalDomainManager10getDomainsEv
    //   GlobalDomainManager::getDomains();
    // 0x001defc4 (158 B) _ZN19GlobalDomainManager12getApiDomainEv
    //   GlobalDomainManager::getApiDomain();
    // 0x001df064 (248 B) _ZN19GlobalDomainManager9isPullDueEv
    //   GlobalDomainManager::isPullDue();
    // 0x001df15c (262 B) _ZN19GlobalDomainManager13sleepUntilDueEv
    //   GlobalDomainManager::sleepUntilDue();
    // 0x001df264 (68 B) _ZN19GlobalDomainManager10nextRandomEv
    //   GlobalDomainManager::nextRandom();
    // 0x001df2a8 (272 B) _ZN19GlobalDomainManager17calcNextRefreshMsEv
    //   GlobalDomainManager::calcNextRefreshMs();
    // 0x001df3b8 (102 B) _ZN19GlobalDomainManager17nextFailBackoffMsEv
    //   GlobalDomainManager::nextFailBackoffMs();
    // 0x001df420 (126 B) _ZN19GlobalDomainManager19resetEmptyDataCountEv
    //   GlobalDomainManager::resetEmptyDataCount();
    // 0x001df4a0 (1216 B) _ZN19GlobalDomainManager19parseDomainResponseERKSsR14region_domainsRb
    //   GlobalDomainManager::parseDomainResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, region_domains&, bool&);
    // 0x001df960 (452 B) _ZN19GlobalDomainManager4stopEv
    //   GlobalDomainManager::stop();
    // 0x001dfb24 (764 B) _ZN19GlobalDomainManagerD2Ev
    //   GlobalDomainManager::~GlobalDomainManager();
    // 0x001dfb24 (764 B) _ZN19GlobalDomainManagerD1Ev
    //   GlobalDomainManager::~GlobalDomainManager();
    // 0x001dfe20 (18 B) _ZN19GlobalDomainManagerD0Ev
    //   GlobalDomainManager::~GlobalDomainManager();
    // 0x001dfe34 (564 B) _ZN19GlobalDomainManager17requestRefreshNowEv
    //   GlobalDomainManager::requestRefreshNow();
    // 0x001e0068 (716 B) _ZN19GlobalDomainManager13setAccelerateEb
    //   GlobalDomainManager::setAccelerate(bool);
    // 0x001e0334 (716 B) _ZN19GlobalDomainManager12setKeepAliveEb
    //   GlobalDomainManager::setKeepAlive(bool);
    // 0x001e0600 (1408 B) _ZN19GlobalDomainManager12onPullFailedEb
    //   GlobalDomainManager::onPullFailed(bool);
    // 0x001e0b80 (1338 B) _ZN19GlobalDomainManager22clearCachedAccountInfoEv
    //   GlobalDomainManager::clearCachedAccountInfo();
    // 0x001e10bc (632 B) _ZN19GlobalDomainManager18onEmptyDomainsDataEv
    //   GlobalDomainManager::onEmptyDomainsData();
    // 0x001e1334 (2328 B) _ZN19GlobalDomainManager19applyExternalDomainERK14region_domains
    //   GlobalDomainManager::applyExternalDomain(region_domains const&);
    // 0x001e1c4c (3260 B) _ZN19GlobalDomainManager5startEv
    //   GlobalDomainManager::start();
    // 0x001e2908 (8690 B) _ZN19GlobalDomainManager10doPullOnceEv
    //   GlobalDomainManager::doPullOnce();
    // 0x001e4afc (1132 B) _ZN19GlobalDomainManager10threadLoopEv
    //   GlobalDomainManager::threadLoop();
    // 0x001e4f68 (14 B) _ZN19GlobalDomainManager12domainThreadEPv
    //   GlobalDomainManager::domainThread(void*);
    // 0x0027002c (20 B) _ZNK19GlobalDomainManager10metaObjectEv
    //   GlobalDomainManager::metaObject() const;
    // 0x00270040 (232 B) _ZN19GlobalDomainManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GlobalDomainManager::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00270128 (30 B) _ZN19GlobalDomainManager16sigDomainChangedESs
    //   GlobalDomainManager::sigDomainChanged(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270148 (16 B) _ZN19GlobalDomainManager17sigAccountClearedEv
    //   GlobalDomainManager::sigAccountCleared();
    // 0x00270158 (44 B) _ZN19GlobalDomainManager11qt_metacastEPKc
    //   GlobalDomainManager::qt_metacast(char const*);
    // 0x00270184 (46 B) _ZN19GlobalDomainManager11qt_metacallEN11QMetaObject4CallEiPPv
    //   GlobalDomainManager::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char rebrew_assert_globaldomainmanager_qobject_end[(sizeof(QObject) == 0x08) ? 1 : -1];
typedef char rebrew_assert_globaldomainmanager_stop[( __builtin_offsetof(GlobalDomainManager, m_stop) == 0x08) ? 1 : -1];
typedef char rebrew_assert_globaldomainmanager_mutex[( __builtin_offsetof(GlobalDomainManager, m_mutex) == 0x14) ? 1 : -1];
typedef char rebrew_assert_globaldomainmanager_domains[( __builtin_offsetof(GlobalDomainManager, m_domains) == 0x28) ? 1 : -1];
typedef char rebrew_assert_globaldomainmanager_net[( __builtin_offsetof(GlobalDomainManager, m_net) == 0x5c) ? 1 : -1];
typedef char rebrew_assert_globaldomainmanager_size[(sizeof(GlobalDomainManager) == 0x60) ? 1 : -1];
typedef char rebrew_assert_region_domains_size[(sizeof(region_domains) == 0x14) ? 1 : -1];
typedef char rebrew_assert_region_domains_report[( __builtin_offsetof(region_domains, report) == 0x10) ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_GLOBALDOMAINMANAGER_H
