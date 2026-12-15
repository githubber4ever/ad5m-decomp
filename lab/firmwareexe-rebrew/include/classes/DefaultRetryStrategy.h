#ifndef REBREW_SCAFFOLD_DEFAULTRETRYSTRATEGY_H
#define REBREW_SCAFFOLD_DEFAULTRETRYSTRATEGY_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069c590) & vtable (_ZTV @ 0x0069c578)
// _ZTI base _ZTIN12AlibabaCloud3OSS13RetryStrategyE @ 0x0069c5c4; base is
// 4B (single vptr) per RetryStrategy ctor @0x002d68b8 (stores vptr only).
// Base declared complete here (no RetryStrategy.h in this lab; spelling
// LIBRARY attribution (re-verified 2026-12-15): AlibabaCloud::
// OSS::DefaultRetryStrategy is Aliyun OSS C++ SDK (third_party/
// aliyun-oss-cpp-sdk), LIBRARY not FUNCTION; header is
// declaration-only evidence, no bodies defined here.
// mirrors lib_batch9_oss_ctors_def_pic.cpp: pure dtor + shouldRetry /
// calcDelayTimeMs pure virtuals, _ZTV...13RetryStrategyE 24B
// NULL,NULL,pure,pure) so this header is self-contained.
namespace AlibabaCloud {
namespace OSS {
class Error;
class RetryStrategy {
public:
    virtual ~RetryStrategy() = 0;
    virtual bool shouldRetry(const Error &, long) const = 0;
    virtual long calcDelayTimeMs(const Error &, long) const = 0;
};
} // namespace OSS
} // namespace AlibabaCloud

class DefaultRetryStrategy : public AlibabaCloud::OSS::RetryStrategy /* +0x0 */ {
public:
    // C1Ell @0x002d68e4 stores ctor args r1/r2 at +0x04/+0x08 (str [r3,#4] /
    // [r3,#8]); shouldRetry @0x002d655c loads +0x08 then +0x04. Both long
    // (4B each). Member names from upstream ClientConfiguration.cc,
    // whose init-list order (m_scaleFactor, m_maxRetries) fixes
    // +0x04=m_scaleFactor, +0x08=m_maxRetries; shouldRetry compares
    // attemptedRetries against +0x08 (m_maxRetries) and calcDelayTimeMs
    // multiplies by +0x04 (m_scaleFactor), consistent with stock.
    long m_scaleFactor; // +0x04
    long m_maxRetries;  // +0x08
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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_DefaultRetryStrategy_m_scaleFactor_0x04[
    (__builtin_offsetof(DefaultRetryStrategy, m_scaleFactor) == 0x04) ? 1 : -1];
typedef char rebrew_assert_DefaultRetryStrategy_m_maxRetries_0x08[
    (__builtin_offsetof(DefaultRetryStrategy, m_maxRetries) == 0x08) ? 1 : -1];
typedef char rebrew_assert_DefaultRetryStrategy_sizeof_0x0c[
    (sizeof(DefaultRetryStrategy) == 0x0c) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_DEFAULTRETRYSTRATEGY_H
