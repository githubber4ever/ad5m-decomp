#include <stdint.h>

class GlobalDomainManager {
public:
    uint8_t pad0[0x40];
    uint32_t m_failCount; // +0x40
    uint8_t pad1[0x04];
    uint64_t m_nextRefreshMs; // +0x48, written by calcNextRefreshMs()
    uint64_t m_rngState;  // +0x50, advanced by nextRandom()

    uint64_t nextFailBackoffMs();
};

// ADDRESS: FIRMWAREEXE 0x001df3b8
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
