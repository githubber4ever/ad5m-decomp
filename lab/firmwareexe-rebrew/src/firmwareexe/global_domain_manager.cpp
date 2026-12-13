#include <stdint.h>

// GlobalDomainManager TU (first-party, -O2): only nextFailBackoffMs lives
// here; sibling GDM methods are bound in ff_batch10_net_cloud/ff_batch11_*
// and moc_* TUs. Moving them here needs rebrew rebinding (out of scope).

// GlobalDomainManager is polymorphic (QObject-derived; _ZTV19GlobalDomainManager,
// _ZN19GlobalDomainManagerD0Ev/D2Ev, qt_metacast/qt_metacall in moc_* TUs), so the
// vptr occupies +0x00..+0x03. Keep member offsets (+0x40/+0x48/+0x50) unchanged.
class GlobalDomainManager {
public:
    virtual ~GlobalDomainManager();
    uint8_t pad0[0x3c];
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
