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
// Only nextFailBackoffMs is defined in this TU, so the minimal
// polymorphic stub below keeps the evidenced offsets (+0x40/+0x48/+0x50)
// without pulling Qt headers (which would churn this EXACT -O2 match).
class GlobalDomainManager {
public:
    virtual ~GlobalDomainManager();
    uint8_t pad0[0x3c]; // QObject (+0x00) .. m_fastRefresh (+0x3e)
    uint32_t m_failCount; // +0x40
    uint8_t pad1[0x04];
    uint64_t m_nextRefreshMs; // +0x48, written by calcNextRefreshMs()
    uint64_t m_rngState;  // +0x50, advanced by nextRandom()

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
