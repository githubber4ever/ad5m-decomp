#if defined(__has_include) && __has_include(<QtCore/QMutex>)
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QMetaObject>
#include <QtCore/QDebug>
#else
#include <stdint.h>
class QMutexLocker;
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
        QueryPropertyDesignable, QueryPropertyScriptable, QueryPropertyStored,
        QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    // Declared-only: staged moc-signal bodies below (sigDomainChanged/
    // sigAccountCleared) spell the activate call on this signature;
    // no bound body in this TU calls it, so codegen is unchanged.
    // Real Qt branch gets the declaration from <QtCore/QMetaObject>.
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
#endif
#include <sys/time.h>
#include <pthread.h>
#include <stdint.h>
#include <string>

#if !(defined(__has_include) && __has_include(<QtCore/QMutex>))
class QObject {
public:
    // Real Qt 4.8.6 qobject.h:320: QScopedPointer<QObjectData> d_ptr
    // at +0x04 (4B ptr-sized wrapper). Spelled as the real type
    // (was void*); d_ptr is untouched by this TU, so codegen is
    // unchanged and +0x08 derived offsets are type-derived.
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04
    explicit QObject(QObject *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
};
#endif

#if !(defined(__has_include) && __has_include(<QtCore/QMutex>))
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
    // Real Qt 4.8.6 qmutex.h:98 `QMutexData *d;` (4B). Spelled as
    // the real pointer type (was void*); same size/codegen.
    struct QMutexData;
    QMutexData *d;
};
class QMutexLocker {
public:
    QMutex *m_mutex;
    explicit QMutexLocker(QMutex *m) : m_mutex(m) { m_mutex->lock(); }
    ~QMutexLocker() { m_mutex->unlock(); }
private:
    QMutexLocker(const QMutexLocker &);
    QMutexLocker &operator=(const QMutexLocker &);
};
class QString {
public:
    struct Data;
    Data *d;
    static QString fromAscii(const char *str, int size = -1);
    static void free(Data *x);
};
class QByteArray {
public:
    struct Data;
    Data *d;
    QByteArray &realloc(int alloc);
    const char *data() const;
};
namespace QIODevice {
enum OpenModeFlag { NotOpen = 0x0000, ReadOnly = 0x0001, WriteOnly = 0x0002, ReadWrite = ReadOnly | WriteOnly, Append = 0x0004, Truncate = 0x0008, Text = 0x0010, Unbuffered = 0x0020 };
template <typename Enum> class QFlags { int i; public: inline QFlags(Enum f) : i(f) {} inline QFlags(int f = 0) : i(f) {} };
typedef QFlags<OpenModeFlag> OpenMode;
}
class QTextStream {
public:
    char storage[8];
    QTextStream(QString *string, QIODevice::OpenMode openMode);
    ~QTextStream();
    QTextStream &operator<<(const QString &s);
    QTextStream &operator<<(char c);
};
enum QtMsgType { QtDebugMsg = 0, QtWarningMsg = 1, QtCriticalMsg = 2 };
class QDebug {
    struct Stream { Stream(QtMsgType t); QTextStream ts; QString buffer; int ref; QtMsgType type; bool space; bool message_output; } *stream;
public:
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &maybeSpace();
    QDebug &operator<<(const char *t);
    QDebug &operator<<(char t);
    QDebug &operator<<(int t);
    QDebug &operator<<(const QString &t);
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }
void qt_message_output(QtMsgType msgType, const char *buf);
#endif

// Canonical names per ff_batch10_net_cloud.cpp (Config::setRegionDomains
// @0xf47e0 movw/movt loads: appUrl@0x3adde0, sliceWeb@0x3ade04,
// web@0x3ade10, version@0x39792c, report@0x3ade14 for +0x00..+0x10).
struct region_domains {
    // operator= staged below (bound in ff_batch7_app.cpp).
    region_domains &operator=(const region_domains &other);
    std::string appUrl;
    std::string sliceWeb;
    std::string web;
    std::string version;
    std::string report;
};

// AppNetworkManager head per ff_batch10_net_cloud.cpp (canonical):
// sizeof 0x20 (ctor @0x1dec6a `movs r0,#32` before _Znwj for
// `new AppNetworkManager(10)`). Complete type needed by the ctor
// moved here from ff_batch10_net_cloud.cpp (verdict-only VA).
class AppNetworkManager {
public:
    long m_timeout;        // +0x00
    pthread_mutex_t m_mtx; // +0x04 (24B -> +0x1c)
    uint8_t m_padTail[4];  // +0x1c..0x1f (sizeof 0x20; canonical GlobalDomainManager.h m_pad44 convention)
    explicit AppNetworkManager(long timeout);
    ~AppNetworkManager();
};

static inline uint64_t nowMs() {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return static_cast<uint64_t>(tv.tv_sec) * 1000 + static_cast<uint64_t>(tv.tv_usec / 1000);
}

// GlobalDomainManager TU (first-party, -O2): nextFailBackoffMs bound
// here (full row at 0x001df3b8); isPullDue also tested here (RELOC,
// 248/248B via the SYMBOL anchor below) although its row at
// 0x001df064 carries no file/name binding (partial row); getDomains is
// defined below but has no metadata row (SKIPPED, no SIZE) and
// mismatches stock under the canonical Qt cflags (352B vs 306B);
// stop below likewise unbound, mismatches (514B vs 452B stock);
// other sibling GDM methods stay bound in sibling net-cloud TUs
// and moc_* TUs.
// Consolidation re-probed 2026-12-14 (rebrew 6.154.0, this lane):
// folding isPullDue/nextFailBackoffMs into ff_batch10_net_cloud.cpp
// (same original GlobalDomainManager.cpp TU, VA-contiguous) was
// attempted and reverted: (1) bound-row anchor move is refused
// ("address anchor conflicts with stored source binding"), and
// `source rehome` ("does not define ...::nextFailBackoffMs") +
// `source binding rebind` ("outside the target/shared source
// discovery roots", source_ext defaults .c) both refuse .cpp
// targets -- toml/project-config writes are outside this lane;
// (2) sourceless isPullDue (0x001df064) anchor move alone compiles
// only under this TU's Qt-include cflags (net_cloud TU builds its
// 19 RELOC rows without -I Qt, hence no QMutexLocker), so it must
// stay here until rebind discovery lands. No VA moved this run.

// GlobalDomainManager is QObject-derived (stock ctor 0x1dec3c: QObject
// subobject at +0x00 (vptr + d_ptr, 8 bytes); _ZTV19GlobalDomainManager
// @0x3e4e90 (56B .rodata): offset/_ZTI@0x3e4e80, metaObject@0x27002d,
// qt_metacast@0x270159, qt_metacall@0x270185, D2@0x1dfb25, D0@0x1dfe21
// (slot3 target _ZN19GlobalDomainManagerD2Ev per classes-rtti.json;
// D1 aliases the same VA but is not the vtable entry)
// -- i.e. stub QObject must declare ~QObject/dtors after qt_metacall
// or derived dtor lands in wrong slot; staticMetaObject @0x3e4da0
// (16B) + qt_meta_data_GlobalDomainManager @0x3e4e04 (100B, 2 signals:
// sigDomainChanged(std::string) idx0, sigAccountCleared() idx1).
// m_stop +0x08, m_thread
// +0x0c, m_threadStarted +0x10, QMutex +0x14, m_baseUrl/m_deviceId/
// m_model/m_fwVersion +0x18/+0x1c/+0x20/+0x24, region_domains
// +0x28, m_forceRefresh/m_accelerate/m_keepAlive +0x3c/+0x3d/+0x3e;
// _ZTV19GlobalDomainManager 0x3e4e90; signals sigDomainChanged/
// sigAccountCleared in qt_meta_stringdata_GlobalDomainManager).
// Renames evidenced 2026-12-13 from firmwareExe disassembly:
// +0x3d is setAccelerate(bool) @0x1e0068 (ldrb/strb [r4,#0x3d] @
// 0x1e00a6/0x1e00b6, log tag "setAccelerate" @0x3c3d0c, format
// string "accelerate=" @0x3c3df4) and +0x3e is setKeepAlive(bool)
// @0x1e0334 (ldrb/strb [r4,#0x3e] @0x1e0372/0x1e0382, tag
// @0x3c3d1c, "keepAlive=" @0x3c3e00; calcNextRefreshMs @0x1df2c8
// branches on +0x3e). +0x20/+0x24 are the urlEncode arguments in
// doPullOnce @0x1e2908 (copies at +0x20/+0x24 @0x1e2966/0x1e2970,
// appended as "model="/"fw_version=" @0x1e2b7e/0x1e2bda, literals
// @0x3c4008/0x3c4010) on the "/global/v1/domains/query" request
// (@0x1e2b48, @0x3c3fec). +0x18 is that request's base URL: urlEncode
// (+0x1deb48) copies it (@0x1e2952 add.w r1,r6,#0x18; blx @0x1e2958)
// and the result is prepended to the path literal. +0x1c is the
// "sn=" argument (@0x1e3116, @0x3b6fe4) but the member name is not
// evidenced (setDeviceInfo @0x1ded88 stores args at +0x1c/+0x20/
// +0x24 only), so no name is invented for it here.
// Canonical layout cross-checked against ff_batch10_net_cloud.cpp
// (full QObject-derived definition with trailing m_emptyDataCount
// +0x58 / m_net +0x5c). isPullDue + nextFailBackoffMs are bound
// here; getDomains is also defined below but unbound (no row);
// member types are the canonical ones (pthread_t, QMutex{void *d;},
// std::string, region_domains) so offsets are type-derived, not
// placeholder-sized. nextFailBackoffMs touches only m_failCount
// (+0x40), so this cannot churn its EXACT -O2 match.
class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    // Stock vtable slots 0-2 are the derived moc functions
    // (_ZNK19GlobalDomainManager10metaObjectEv @0x27002c,
    // qt_metacast @0x270158, qt_metacall @0x270184; _ZTV @0x3e4e90
    // 56B), not QObject's. Declaring the overrides here (canonical
    // ff_batch10_net_cloud.cpp spelling) makes the first
    // non-inline virtual external, so this TU references
    // _ZTV19GlobalDomainManager instead of emitting a local
    // truncated vtable from its staged ~GlobalDomainManager body
    // below (key-function rule). Declared-only: bodies stay in
    // moc_* TUs; bound ctor/isPullDue/nextFailBackoffMs codegen
    // is untouched (vptr store targets the external symbol).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call c, int id, void **a);
    virtual ~GlobalDomainManager();
    void sigDomainChanged(std::string apiDomain);
    void sigAccountCleared();
    volatile bool m_stop;    // +0x08
    volatile pthread_t m_thread; // +0x0c (volatile per canonical ff_batch10_net_cloud.cpp; stock ctor stores 0 @0x1dec3c, isPullDue does not touch it)
    bool m_threadStarted;      // +0x10
    QMutex m_mutex;            // +0x14
    std::string m_baseUrl;     // +0x18 (urlEncode input, prepended to "/global/v1/domains/query"; see above)
    std::string m_deviceId;    // +0x1c ("sn=" arg in doPullOnce; name kept)
    std::string m_model;       // +0x20 ("model=" arg in doPullOnce)
    std::string m_fwVersion;   // +0x24 ("fw_version=" arg in doPullOnce)
    region_domains m_domains;  // +0x28 (5 strings, 0x14B)
    bool m_forceRefresh;       // +0x3c
    bool m_accelerate;         // +0x3d (setAccelerate @0x1e0068)
    bool m_keepAlive;          // +0x3e (setKeepAlive @0x1e0334)
    uint8_t m_pad3f;           // +0x3f (aligns m_failCount +0x40)
    uint32_t m_failCount;      // +0x40
    uint8_t m_pad44[4];        // +0x44..+0x47 (aligns m_nextRefreshMs +0x48)
    uint64_t m_nextRefreshMs;  // +0x48, written by calcNextRefreshMs()
    uint64_t m_rngState;       // +0x50, advanced by nextRandom()
    // Trailing members per canonical ff_batch10_net_cloud.cpp
    // (ctor 0x1dec3c: m_emptyDataCount=0, m_net=new AppNetworkManager(10);
    // dtor 0x1dfb24: delete m_net). Declared only here (forward-declared
    // pointee): this TU defines isPullDue + nextFailBackoffMs (bound)
    // plus unbound getDomains, so these cannot churn their matches;
    // they keep sizeof/offsets canonical
    // for cross-TU agreement.
    uint32_t m_emptyDataCount; // +0x58, resetEmptyDataCount()
    class AppNetworkManager *m_net; // +0x5c, owned; deleted in ~GlobalDomainManager

    explicit GlobalDomainManager(QObject *parent = 0);
    bool isPullDue();
    uint64_t nextRandom();
    uint64_t calcNextRefreshMs();
    uint64_t nextFailBackoffMs();
    region_domains getDomains();
    void stop();
    // Staged domainThread body below (bound in ff_batch7_net.cpp):
    // threadLoop is the stock worker entry it dispatches to
    // (ff_batch7_net.cpp class decl; body bound in its own TU).
    void threadLoop();
    static void *domainThread(void *arg);
};

// ================================================================
// GlobalDomainManager (0x001dec3c ctor, 0x001dee90 getDomains,
// 0x001df064 isPullDue, 0x001df3b8 nextFailBackoffMs; VA order)
// ================================================================

// Consolidation 2026-12-14: ctor (verdict-only VA 0x001dec3c, RELOC
// 260B, -O2 -std=gnu++11 -ffunction-sections) moved here from
// ff_batch10_net_cloud.cpp, its original GlobalDomainManager.cpp
// class home. No toml file binding exists for this VA (row carries
// size/cflags/status only), so anchor move cannot conflict with a
// stored binding; `rebrew test` in both TUs must pass. Bound
// siblings calcNextRefreshMs @0x001df2a8 / ~GlobalDomainManager
// @0x001dfb24 stay anchored in ff_batch10_net_cloud.cpp
// (toml-bound there; rehome/rebind refuse .cpp) -- staged
// unanchored copies below (2026-12-14) so this class home holds
// every GDM body; do not anchor the staged copies (duplicate VA).

// ADDRESS: FIRMWAREEXE 0x001dec3c
// SYMBOL: _ZN19GlobalDomainManagerC1EP7QObject
GlobalDomainManager::GlobalDomainManager(QObject *parent)
    : QObject(parent), m_stop(false), m_thread(0), m_threadStarted(false), m_forceRefresh(false), m_accelerate(false), m_keepAlive(false), m_failCount(0), m_nextRefreshMs(0), m_rngState(0), m_emptyDataCount(0), m_net(new AppNetworkManager(10))
{
    m_rngState = nowMs() ^ reinterpret_cast<unsigned long>(this);
}

// getDomains @0x001dee90 (306B stock): no rebrew-functions.toml row, so
// no ADDRESS anchor (anchoring an unbound VA yields invalid size 0 /
// SKIP). Body compiles to 352B under the canonical Qt cflags
// (QMutexLocker + return m_domains; 198/306 bytes match, prefix
// identical). Exact remaining delta (re-probed this run): stock
// destroys the temp strings with an inline atomic _M_dispose loop
// (ldrex/strex) and shares one unlockInline cleanup pad; candidate
// calls out-of-line _ZNSs4_Rep10_M_disposeERKSaIcE.part.0 per string
// and duplicates the fast-path unlock per EH pad (+46B). Same
// blocker as Config::initLogConfig @0x000ed67c: inlining _M_dispose
// (budget>=12) regresses sibling rows, so the locker/return shape
// stays as-is. Manual lock/unlock = 192B, -fno-exceptions = 190B,
// scoped-locker = 276B; none matches 306B.
region_domains GlobalDomainManager::getDomains()
{
    QMutexLocker locker(&m_mutex);
    return m_domains;
}

// ADDRESS: FIRMWAREEXE 0x001df064
// SYMBOL: _ZN19GlobalDomainManager9isPullDueEv
bool GlobalDomainManager::isPullDue()
{
    QMutexLocker locker(&m_mutex);
    if (m_stop) {
        return false;
    }
    if (m_forceRefresh) {
        m_forceRefresh = false;
        return true;
    }
    struct timeval tv;
    gettimeofday(&tv, 0);
    uint64_t nowMs = static_cast<uint64_t>(tv.tv_sec) * 1000ULL + (tv.tv_usec / 1000);
    return nowMs >= m_nextRefreshMs;
}

// Staged consolidation 2026-12-14: nextRandom @0x001df264 (68B
// stock, sourceless EXACT row, no file binding) and
// calcNextRefreshMs @0x001df2a8 (272B, bound in
// ff_batch10_net_cloud.cpp) staged unanchored here in VA order
// between isPullDue and nextFailBackoffMs. Bodies verbatim from
// ff_batch10_net_cloud.cpp (same -O2 family; this TU additionally
// records Qt-include cflags for isPullDue). Do not anchor:
// duplicate VA would conflict with the stored binding.
// Re-verified 2026-12-15: staged nextRandom here is SIZE_MISMATCH
// 55/68B (64B candidate; stock 68B EXACT only from ff_batch7_net.cpp);
// staged calcNextRefreshMs here is RELOC 272/272B.
uint64_t GlobalDomainManager::nextRandom()
{
    m_rngState = m_rngState * 0x5851f42d4c957f2dULL + 0x14057b7ef767814fULL;
    return m_rngState >> 33;
}

uint64_t GlobalDomainManager::calcNextRefreshMs()
{
    uint64_t now = nowMs();
    if (m_keepAlive) {
        return now + 30000ULL + nextRandom() % 7500ULL;
    }
    return now + 21600000ULL + nextRandom() % 1800000ULL;
}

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

// stop @0x001df960 (452B stock): no rebrew-functions.toml row, so no
// ADDRESS anchor. Shape verified against stock disasm 2026-12-14:
// m_stop(+8)=1, pthread_join(m_thread(+12),0) if nonzero (then zeroed),
// m_threadStarted(+16)=0, then ONE qDebug() chain
// << "stop" << 141 << "global domain thread stopped" (single stream
// alloc; literals @0x3c3cf0 / moved via movw/movt of @0x3c3dc0, no
// trailing period). Two separate qDebug() statements double the
// QDebug/QString inline machinery (728B vs 452B); the single chain
// drops the candidate to 514B, leaving only the EH-pad
// _M_dispose/QMutexUnlock sharing gap (see getDomains note above).
void GlobalDomainManager::stop()
{
    pthread_t th = m_thread;
    m_stop = true;
    if (th) {
        pthread_join(th, 0);
        m_thread = 0;
    }
    m_threadStarted = false;
    qDebug() << "stop" << 141 << "global domain thread stopped";
}

// Staged consolidation 2026-12-14: ~GlobalDomainManager @0x001dfb24
// (764B, bound in ff_batch10_net_cloud.cpp) staged unanchored here
// after stop() (VA order: stop 0x001df960 < dtor 0x001dfb24).
// Body verbatim from ff_batch10_net_cloud.cpp. Do not anchor:
// duplicate VA would conflict with the stored binding.
GlobalDomainManager::~GlobalDomainManager()
{
    stop();
    delete m_net;
    m_net = 0;
}

// Staged consolidation (this run): default-flags GDM fragments whose
// bound rows carry project-default -O2 (no Qt -I), matching this TU's
// verdict-only rows (ctor/isPullDue: -O2 -std=gnu++11 -ffunction-sections
// private cflags), so unanchored staging here is codegen-compatible:
//   domainsEqual @0x001de8e8 (ff_batch9_app_o2.cpp, RELOC 152B;
//     -std=gnu++11, string compares only -- no Qt types; free-function
//     rehome to this TU verified RELOC, but ff_batch9_app_o2.cpp is
//     outside this lane's writable scope and still anchors the VA,
//     so the binding stays there -- see barrier note below)
//   region_domains::operator= @0x001e4f78 (ff_batch7_app.cpp, RELOC 58B)
//   GlobalDomainManager::domainThread @0x001e4f68 (ff_batch7_net.cpp,
//     RELOC 14B; needs threadLoop decl added below)
// The ff_batch11_serial_app.cpp GDM bodies (setDeviceInfo/isLanded/
// getApiDomain/sleepUntilDue/resetEmptyDataCount, Qt-include cflags)
// are NOT staged here: this TU's QMutexLocker stub (non-atomic) +
// default-flag rows cannot reproduce their -ffunction-sections Qt
// codegen; they stay bound in ff_batch11_serial_app.cpp (verified
// RELOC there this run). Bound anchors stay in the batch TUs above;
// do not anchor these copies (duplicate VA). nextRandom @0x001df264
// already has an anchored body in ff_batch7_net.cpp (no toml row).
// Rehome barrier (verified 2026-12-15, rebrew 6.154.0): C++ member
// rehome by short name rewrites toml symbol to _<shortname> (e.g.
// _calcNextRefreshMs) and breaks extraction; qualified names are
// rejected as non-identifiers. Only free-function rehome preserves
// the mangled symbol, and even that needs the source TU's anchor
// removed in the same change (domainsEqual proof above), so member
// bodies stay bound in batch TUs until both TUs are writable.
static __attribute__((used)) bool domainsEqual(const region_domains &a, const region_domains &b)
{
    return a.appUrl == b.appUrl && a.sliceWeb == b.sliceWeb && a.web == b.web && a.version == b.version && a.report == b.report;
}

region_domains &region_domains::operator=(const region_domains &other)
{
    appUrl = other.appUrl;
    sliceWeb = other.sliceWeb;
    web = other.web;
    version = other.version;
    report = other.report;
    return *this;
}

void *GlobalDomainManager::domainThread(void *arg)
{
    if (!arg)
        pthread_exit(0);
    static_cast<GlobalDomainManager *>(arg)->threadLoop();
    pthread_exit(0);
}

// Staged moc consolidation 2026-12-15: moc_GlobalDomainManager.cpp
// fragments (default project -O2, same flag class as this TU's
// bound rows) staged unanchored in VA order after domainThread:
//   sigDomainChanged @0x00270128 (ff_batch7_moc.cpp, RELOC)
//   sigAccountCleared @0x00270148 (moc_ui_signals.cpp, RELOC)
//   qt_metacast @0x00270158 (moc_metacast.cpp, RELOC) -- NOT staged:
//     its 44B call-QObject::qt_metacast tail shape is a property of
//     that TU's stub vtable (DelayDialog precedent in
//     ff_batch9_moc06.cpp header); a non-matching staged duplicate
//     would mislead the toml-owner rebind.
//   qt_metacall @0x00270184 (moc_metacall.cpp, RELOC) -- NOT staged:
//     inline dispatcher body there anchors the qt_static_metacall
//     call shape of that TU; keep bound there.
// Bodies verbatim from their bound moc TUs. Do not anchor: duplicate
// VA would conflict with the stored binding. Deleting D0
// @0x001dfe20 (bound in ff_batch7_dtors.cpp) is likewise already
// generated by the staged ~GlobalDomainManager above (its D1 body
// plus the compiler deleting stub), so no separate D0 body is staged.
void GlobalDomainManager::sigDomainChanged(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

void GlobalDomainManager::sigAccountCleared()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}
