#ifndef REBREW_SCAFFOLD_DEFAULTRETRYSTRATEGY_H
#define REBREW_SCAFFOLD_DEFAULTRETRYSTRATEGY_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069c590) & vtable (_ZTV @ 0x0069c578)
class DefaultRetryStrategy : public AlibabaCloud::OSS::RetryStrategy /* +0x0 */ {
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x002d6fd8: DefaultRetryStrategy::~DefaultRetryStrategy()
    // slot[ 1] @ 0x002d7014: DefaultRetryStrategy::~DefaultRetryStrategy()
    // slot[ 2] @ 0x002d655c: DefaultRetryStrategy::shouldRetry(AlibabaCloud::OSS::Error const&, long) const
    // slot[ 3] @ 0x002d66b8: DefaultRetryStrategy::calcDelayTimeMs(AlibabaCloud::OSS::Error const&, long) const

    // --- Discovered methods (.symtab) ---
    // 0x002d655c (348 B) _ZNK20DefaultRetryStrategy11shouldRetryERKN12AlibabaCloud3OSS5ErrorEl
    //   DefaultRetryStrategy::shouldRetry(AlibabaCloud::OSS::Error const&, long) const;
    // 0x002d66b8 (32 B) _ZNK20DefaultRetryStrategy15calcDelayTimeMsERKN12AlibabaCloud3OSS5ErrorEl
    //   DefaultRetryStrategy::calcDelayTimeMs(AlibabaCloud::OSS::Error const&, long) const;
    // 0x002d68e4 (64 B) _ZN20DefaultRetryStrategyC1Ell
    //   DefaultRetryStrategy::DefaultRetryStrategy(long, long);
    // 0x002d68e4 (64 B) _ZN20DefaultRetryStrategyC2Ell
    //   DefaultRetryStrategy::DefaultRetryStrategy(long, long);
    // 0x002d6fd8 (60 B) _ZN20DefaultRetryStrategyD1Ev
    //   DefaultRetryStrategy::~DefaultRetryStrategy();
    // 0x002d6fd8 (60 B) _ZN20DefaultRetryStrategyD2Ev
    //   DefaultRetryStrategy::~DefaultRetryStrategy();
    // 0x002d7014 (30 B) _ZN20DefaultRetryStrategyD0Ev
    //   DefaultRetryStrategy::~DefaultRetryStrategy();
};

#endif // REBREW_SCAFFOLD_DEFAULTRETRYSTRATEGY_H
