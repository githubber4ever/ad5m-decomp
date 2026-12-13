#include <stdint.h>
#include <stddef.h>
#include <string>
#include <pthread.h>

class QObject {
public:
    virtual ~QObject();
};

namespace ffsdk {
class CommServer {
public:
    class CommListener {
    public:
        virtual ~CommListener();
    };
};
}

// Binary _ZTV14ServerListener @0x3da2f8: primary base QObject,
// secondary ffsdk::CommServer::CommListener at +8 (TI @0x3da2d8
// bases: QObject, CommListener@0x802). Dtor thunks are _ZThn8_.
class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    virtual ~ServerListener();
};

// ADDRESS: FIRMWAREEXE 0x000ffc40
// SYMBOL: _ZThn8_N14ServerListenerD1Ev
// ADDRESS: FIRMWAREEXE 0x000ffc5c
// SYMBOL: _ZThn8_N14ServerListenerD0Ev
ServerListener::~ServerListener()
{
}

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

class Config {
public:
    // Binary globals _ZN6Config18TEST_BOOTSTRAP_URLE (0x6a1f7c) and
    // _ZN6Config21DEFAULT_BOOTSTRAP_URLE (0x6a1f80): test-env override
    // wins when m_updateTestEnv is set, default fills an empty result.
    static std::string TEST_BOOTSTRAP_URL;
    static std::string DEFAULT_BOOTSTRAP_URL;
    Json::Value m_rootJson;     // +0x00
    uint8_t pad18[0x08];
    Json::Value m_logJson;      // +0x20
    uint8_t pad38[0x230];
    // +0x268 m_platformAppUrl: getPlatformAppUrl reads the string here
    // (ff_batch8_config_get.cpp) and setPlatformAppUrl writes it here
    // and again at +0x274 (ff_batch8_config_set.cpp); canonical name
    // per ff_batch11_print_wifi.cpp. setRegionDomains also stores
    // d.s0 (cloud_domain) here.
    std::string m_platformAppUrl; // +0x268
    uint8_t pad26c[0x04];
    std::string m_bootstrapUrl; // +0x270
    // +0x274 region_domains: canonical per ff_batch9_polish.cpp
    // (m_domains) and ff_batch7_controllers.cpp (pad to +0x288).
    // m_domains.s0 (@+0x274) doubles as the second platform-app-url
    // copy written by setPlatformAppUrl.
    region_domains m_domains;   // +0x274 (5 x std::string -> +0x288)
    int64_t m_lastDomainSyncMs; // +0x288 (setLastDomainSyncMs)
    Json::Value m_json;         // +0x290
    // +0x2a8 bool: getUpdateTestEnv reads it under m_mutex
    // (ff_batch7_controllers.cpp); set, getBootstrapUrl selects
    // TEST_BOOTSTRAP_URL. +0x2a9 m_manualEnvLock (same TU).
    bool m_updateTestEnv;       // +0x2a8
    bool m_manualEnvLock;       // +0x2a9
    uint8_t pad2aa[0x46];
    ffsdk::Mutex m_mutex;       // +0x2f0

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
    m_domains.s0 = d.s0;
    m_domains.s1 = d.s1;
    m_domains.s2 = d.s2;
    m_domains.s3 = d.s3;
    m_domains.s4 = d.s4;
    m_platformAppUrl = d.s0;
    m_json["cloud_domain"] = d.s0;
    m_json["mqtt_domain"] = d.s1;
    m_json["oss_domain"] = d.s2;
    m_json["cdn_domain"] = d.s3;
    m_json["api_domain"] = d.s4;
    savePlatformConfig();
    m_mutex.unlock();
}
