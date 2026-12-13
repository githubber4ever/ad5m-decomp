#include <pthread.h>
#include <stdint.h>
#include <string>

class QObject {
public:
    void *d_ptr;
    explicit QObject(QObject *parent = 0);
    virtual ~QObject();
};

class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void *d;
};

// Canonical names per ff_batch10_net_cloud.cpp (Config::setRegionDomains
// @0xf47e0 movw/movt loads: appUrl@0x3adde0, sliceWeb@0x3ade04,
// web@0x3ade10, version@0x39792c, report@0x3ade14 for +0x00..+0x10).
struct region_domains {
    std::string appUrl;
    std::string sliceWeb;
    std::string web;
    std::string version;
    std::string report;
};

// GlobalDomainManager TU (first-party, -O2): only nextFailBackoffMs lives
// here; sibling GDM methods are bound in ff_batch10_net_cloud/ff_batch11_*
// and moc_* TUs. Moving them here needs rebrew rebinding (out of scope).

// GlobalDomainManager is QObject-derived (stock ctor 0x1dec3c: QObject
// subobject at +0x00 (vptr + d_ptr, 8 bytes), m_stop +0x08, m_thread
// +0x0c, m_threadStarted +0x10, QMutex +0x14, m_s18/m_deviceId/
// m_deviceType/m_checkCode +0x18/+0x1c/+0x20/+0x24, region_domains
// +0x28, m_forceRefresh/m_b3d/m_fastRefresh +0x3c/+0x3d/+0x3e;
// _ZTV19GlobalDomainManager 0x3e4e90; signals sigDomainChanged/
// sigAccountCleared in qt_meta_stringdata_GlobalDomainManager).
// Canonical layout cross-checked against ff_batch10_net_cloud.cpp
// (full QObject-derived definition with trailing m_emptyDataCount
// +0x58 / m_net +0x5c). Only nextFailBackoffMs is defined in this TU;
// member types are the canonical ones (pthread_t, QMutex{void *d;},
// std::string, region_domains) so offsets are type-derived, not
// placeholder-sized. nextFailBackoffMs touches only m_failCount
// (+0x40), so this cannot churn its EXACT -O2 match.
class GlobalDomainManager : public QObject {
public:
    virtual ~GlobalDomainManager();
    bool m_stop;               // +0x08
    pthread_t m_thread;        // +0x0c
    bool m_threadStarted;      // +0x10
    QMutex m_mutex;            // +0x14
    std::string m_s18;         // +0x18
    std::string m_deviceId;    // +0x1c
    std::string m_deviceType;  // +0x20
    std::string m_checkCode;   // +0x24
    region_domains m_domains;  // +0x28 (5 strings, 0x14B)
    bool m_forceRefresh;       // +0x3c
    bool m_b3d;                // +0x3d
    bool m_fastRefresh;        // +0x3e
    uint8_t pad_fail[0x01];    // +0x3f (align m_failCount)
    uint32_t m_failCount;      // +0x40
    uint8_t pad_next[0x04];    // +0x44..+0x47 (align m_nextRefreshMs)
    uint64_t m_nextRefreshMs;  // +0x48, written by calcNextRefreshMs()
    uint64_t m_rngState;       // +0x50, advanced by nextRandom()
    // Trailing members per canonical ff_batch10_net_cloud.cpp
    // (ctor 0x1dec3c: m_emptyDataCount=0, m_net=new AppNetworkManager(10);
    // dtor 0x1dfb24: delete m_net). Declared only here (forward-declared
    // pointee): this TU defines only nextFailBackoffMs (+0x40), so these
    // cannot churn its EXACT match; they keep sizeof/offsets canonical
    // for cross-TU agreement.
    uint32_t m_emptyDataCount; // +0x58, resetEmptyDataCount()
    class AppNetworkManager *m_net; // +0x5c, owned; deleted in ~GlobalDomainManager

    uint64_t nextFailBackoffMs();
};

// ADDRESS: FIRMWAREEXE 0x001df3b8
// SYMBOL: _ZN19GlobalDomainManager17nextFailBackoffMsEv
uint64_t GlobalDomainManager::nextFailBackoffMs()
{
    uint64_t delay = 3000;
    for (uint32_t i = 0; i < m_failCount && delay < 15000; ++i) {
        delay <<= 1;
    }
    if (delay > 15000) {
        delay = 15000;
    }
    if (m_failCount < 32) {
        ++m_failCount;
    }
    return delay;
}
