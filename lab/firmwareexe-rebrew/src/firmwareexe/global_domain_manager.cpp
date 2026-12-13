#include <stdint.h>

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
// +0x58 / m_net +0x5c). Only nextFailBackoffMs is defined in this TU,
// so the sized placeholder members below keep the evidenced offsets
// (+0x40/+0x48/+0x50) without pulling Qt headers/std::string (which
// would churn this EXACT -O2 match). uint32_t stands in for each
// std::string (4B on ARM32 libstdc++) and pthread_t (4B).
class GlobalDomainManager {
public:
    virtual ~GlobalDomainManager();
    uint8_t pad_qobject[0x04]; // QObject d_ptr (+0x04; vptr +0x00 implicit, subobject +0x00..+0x07)
    bool m_stop;               // +0x08
    uint32_t m_thread;         // +0x0c (pthread_t)
    bool m_threadStarted;      // +0x10
    uint8_t pad_thread[0x03];  // +0x11..+0x13 (align QMutex)
    uint32_t m_mutex;          // +0x14 (QMutex, 4B stand-in)
    uint32_t m_s18;            // +0x18 (std::string stand-in)
    uint32_t m_deviceId;       // +0x1c (std::string stand-in)
    uint32_t m_deviceType;     // +0x20 (std::string stand-in)
    uint32_t m_checkCode;      // +0x24 (std::string stand-in)
    uint8_t pad_domains[0x14]; // +0x28 region_domains (5 strings)
    bool m_forceRefresh;       // +0x3c
    bool m_b3d;                // +0x3d
    bool m_fastRefresh;        // +0x3e
    uint8_t pad_fail[0x01];    // +0x3f (align m_failCount)
    uint32_t m_failCount;      // +0x40
    uint8_t pad_next[0x04];    // +0x44..+0x47 (align m_nextRefreshMs)
    uint64_t m_nextRefreshMs;  // +0x48, written by calcNextRefreshMs()
    uint64_t m_rngState;       // +0x50, advanced by nextRandom()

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
