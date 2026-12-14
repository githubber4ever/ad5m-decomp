// TU layout (consolidation anchor, 2 anchored clusters):
//  1) ServerListener ~ServerListener non-virtual thunks @0x000ffc40 /
//     0x000ffc5c (-O2 -std=gnu++11 -ffunction-sections, 8B each). Full
//     ServerListener body + moc_serverlistener TU lives in
//     polar_flash_client.cpp (0x000f9a48..0x0026a920, plain -O2); merging
//     thunks there needs a rebrew rebind + flag unification, not a plain
//     move, so keep anchored here and do not duplicate. Like the
//     ff_batch9_qwidget_thunks.cpp pairs, both thunks sit on one empty
//     ~ServerListener definition: per-file `rebrew test` skips these
//     dual-anchor records (warning: "its source's address anchor names
//     another function"), but `rebrew test --all --no-promote` and
//     single-VA `--symbol` tests verify them. The D1/D2 body
//     @0x000ffb60 and D0 @0x000ffc48 are anchored in
//     ff_batch7_dtors.cpp (plain -O2), not here or in
//     polar_flash_client.cpp (which defines no ~ServerListener).
//  2) Config getBootstrapUrl @0x000ecc30 + setRegionDomains @0x000f47e0
//     (-O2 -std=gnu++11 -ffunction-sections). Config getters live in
//     ff_batch8_config_get.cpp (plain -O2, raw-union layout) and setters
//     in ff_batch8_config_set.cpp (-O2 -std=gnu++11, raw layout); this
//     TU uses the typed-member layout (m_s0/m_bootstrapUrl/m_json +
//     static TEST/DEFAULT_BOOTSTRAP_URL). In .symtab getBootstrapUrl
//     @0x000ecc30 sits between getPlatformHealthxUrl @0x000ecbec and
//     getRegionDomains @0x000ecc9c (ff_batch9_polish.cpp), and
//     setRegionDomains @0x000f47e0 follows setBootstrapUrl
//     @0x000f4780: same original Config TU, split here only by layout
//     + per-row cflags. Unifying layouts/flags is owned by
//     firmwareexe-qt-and-types + a rebind, so keep separate.
// No function definitions moved: a cross-file move still needs a
// rebrew rebind of the anchored rows (and flag unification above),
// even though the binary + Linaro toolchain are present and verify
// every row in this TU under `rebrew test --all --no-promote`.
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <pthread.h>

// _ZTI14ServerListener @0x3da2d8 (32B .rodata, vmi): bases
// _ZTI7QObject @0x6a14d8 (+0, flags 0x2) and
// _ZTIN5ffsdk10CommServer12CommListenerE @0x60ab18 (+8, flags 0x802);
// _ZTV14ServerListener @0x3da2f8 (96B) secondary vtable has
// offset-to-top -8 and _ZThn8_ D1/D0 thunks (@0x3da328/@0x3da32c).
// Primary vtable @0x3da2f8: [0, _ZTI, metaObject@0x26a4ad,
// qt_metacast@0x26a8e1, qt_metacall@0x26a921, D1@0xffb61, D0@0xffc49,
// ...QtGui event slots..., cmdReceived@0x101d05, D0-thunk-target
// 0xffc65] then secondary [-8, _ZTI, _ZThn8 D1/D0, _ZThn8 cmdReceived,
// _ZThn8 dataReceived, CommListener::deviceEvent, cmd_default].
// QObject stub must carry metaObject/qt_metacast/qt_metacall before
// ~QObject (same order as polar_flash_client.cpp) or this TU emits
// a 56B primary vtable with cmdReceived in the metaObject slot.
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
    // Stock primary _ZTV14ServerListener @0x3da2f8 (96B): after
    // D1/D0 come QObject event/eventFilter/timerEvent/childEvent/
    // customEvent/connectNotify/disconnectNotify, then
    // cmdReceived@0x101d05 and D0-thunk target @0xffc65. Without
    // these, this TU emitted a 68B vtable (cmdReceived 7 slots
    // early); cf. polar_flash_client.cpp same fix.
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);

    void *d_ptr;
};

namespace ffsdk {
class CommServer {
public:
    struct DeviceEvent {
    };
    class CommListener {
    public:
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok);
        // Pure in stock _ZTVN5ffsdk10CommServer12CommListenerE
        // @0x60aad8 (32B): [D1=0, D0=0, cmdReceived, __cxa_pure_virtual,
        // deviceEvent, cmd_default]; non-pure here emitted a concrete
        // dataReceived slot in the ServerListener secondary vtable.
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &e);
        // int return per symtab _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
        // @0x272440 (ffsdk.cpp def); void here mangled the same symbol
        // with a conflicting return type across TUs.
        virtual int cmd_default(const std::string &cmd, int id, const std::string &arg, std::string &resp);
    };
};
}

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    virtual ~ServerListener();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual void cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok);
    virtual void dataReceived(const char *data, int len, bool &ok);
};

namespace ffsdk {
// Canonical layout per ffsdk.cpp:162: one pthread_mutex_t (24B on
// ARM32). Replaces opaque pad[0x18] (same size/offsets).
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
}

namespace Json {
class Value {
public:
    uint8_t pad[0x18];
    Value(const std::string &s);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator=(const Value &other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
};
}

struct region_domains {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
};

// _ZN6Config18TEST_BOOTSTRAP_URLE @0x6a1f7c (4B .bss) and
// _ZN6Config21DEFAULT_BOOTSTRAP_URLE @0x6a1f80 (4B .bss): old-ABI
// std::string statics (single pointer), decoded in getBootstrapUrl
// (r1=0x6a1f7c when m_updateTestEnv, else m_bootstrapUrl+0x270; empty
// fallback loads 0x6a1f80). Defined as Config statics below.
// +0x2a8 bool is canonical m_updateTestEnv (ff_batch7_controllers.cpp
// Config::getUpdateTestEnv ldrb [this+0x2a8]; ff_batch8_config_set.cpp
// typed view) selecting TEST_BOOTSTRAP_URL below; +0x2a9 is adjacent
// m_manualEnvLock (Config::getManualEnvLock).

class Config {
public:
    // Typed slots per ff_batch8_config_set.cpp `typed` view /
    // ff_batch9_config_str.cpp union (offsets evidenced by their
    // setter/getter bodies); only members named in this TU's bodies
    // are typed here, gaps keep offset names. +0x268 is
    // m_platformAppUrl (setPlatformAppUrl copies v to raw+0x268 and
    // raw+0x274 there); setRegionDomains writes d.s0 to both.
    Json::Value m_rootJson;     // +0x00
    int m_logLevel;             // +0x18 (get/setLogLevel, this TU decls)
    std::string m_logSaveDir;   // +0x1c (get/setLogSaveDir, this TU decls)
    Json::Value m_logJson;      // +0x20
    uint8_t pad38[0x230];
    std::string m_platformAppUrl; // +0x268 (was m_s0_copy)
    std::string m_platformHealthxUrl; // +0x26c
    std::string m_bootstrapUrl; // +0x270
    std::string m_cloudDomain;  // +0x274 (region_domains s0, was m_s0)
    std::string m_mqttDomain;   // +0x278 (region_domains s1, was m_s1)
    std::string m_ossDomain;    // +0x27c (region_domains s2, was m_s2)
    std::string m_cdnDomain;    // +0x280 (region_domains s3, was m_s3)
    std::string m_apiDomain;    // +0x284 (region_domains s4, was m_s4)
    long long m_lastDomainSyncMs; // +0x288 (8B; was pad288[0x08])
    Json::Value m_platformJson; // +0x290 (was m_json)
    bool m_updateTestEnv;       // +0x2a8 (was m_useDefault)
    bool m_manualEnvLock;       // +0x2a9
    uint8_t pad2aa[0x46];       // +0x2aa..+0x2ef
    ffsdk::Mutex m_mutex;       // +0x2f0

    static std::string TEST_BOOTSTRAP_URL;
    static std::string DEFAULT_BOOTSTRAP_URL;
    void savePlatformConfig();
    void setRegionDomains(const region_domains &d);
    std::string getBootstrapUrl();
    int getLogLevel();
    std::string getLogSaveDir();
    void setLogLevel(int level);
    void setLogSaveDir(const std::string &dir);
    void initLogConfig();
};

extern void _may_throw(const std::string &);
void _force_dispose_cfg_eh(const std::string &x)
{
    std::string s1(x), s2(x), s3(x);
    _may_throw(s1);
    _may_throw(s2);
    _may_throw(s3);
}

std::string Config::TEST_BOOTSTRAP_URL;
std::string Config::DEFAULT_BOOTSTRAP_URL;

// ADDRESS: FIRMWAREEXE 0x000ecc30
// SYMBOL: _ZN6Config15getBootstrapUrlEv
std::string Config::getBootstrapUrl()
{
    m_mutex.lock();
    std::string url = m_updateTestEnv ? TEST_BOOTSTRAP_URL : m_bootstrapUrl;
    m_mutex.unlock();
    if (url.empty()) {
        url = DEFAULT_BOOTSTRAP_URL;
    }
    return url;
}

// ADDRESS: FIRMWAREEXE 0x000f47e0
// SYMBOL: _ZN6Config16setRegionDomainsERK14region_domains
void Config::setRegionDomains(const region_domains &d)
{
    m_mutex.lock();
    m_cloudDomain = d.s0;
    m_mqttDomain = d.s1;
    m_ossDomain = d.s2;
    m_cdnDomain = d.s3;
    m_apiDomain = d.s4;
    m_platformAppUrl = d.s0;
    m_platformJson["cloud_domain"] = d.s0;
    m_platformJson["mqtt_domain"] = d.s1;
    m_platformJson["oss_domain"] = d.s2;
    m_platformJson["cdn_domain"] = d.s3;
    m_platformJson["api_domain"] = d.s4;
    savePlatformConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ffc40
// SYMBOL: _ZThn8_N14ServerListenerD1Ev
// ADDRESS: FIRMWAREEXE 0x000ffc5c
// SYMBOL: _ZThn8_N14ServerListenerD0Ev
ServerListener::~ServerListener()
{
}

