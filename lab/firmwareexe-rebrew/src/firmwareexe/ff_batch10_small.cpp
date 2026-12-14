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
#include <map>
#include <pthread.h>

// _ZTI14ServerListener @0x3da2d8 (32B .rodata, vmi): bases
// _ZTI7QObject @0x6a14d8 (+0, flags 0x2) and
// _ZTIN5ffsdk10CommServer12CommListenerE @0x60ab18 (+8, flags 0x802);
// _ZTV14ServerListener @0x3da2f8 (96B) secondary vtable has
// offset-to-top -8 and _ZThn8_ D1/D0 thunks (@0x3da328/@0x3da32c).
// Primary vtable @0x3da2f8: [0, _ZTI, metaObject@0x26a4ad,
// qt_metacast@0x26a8e1, qt_metacall@0x26a921, D1@0xffb61, D0@0xffc49,
// ...QtGui event slots..., cmdReceived@0x101d05, dataReceived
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
    // cmdReceived@0x101d05 and dataReceived @0xffc65. Without
    // these, this TU emitted a 68B vtable (cmdReceived 7 slots
    // early); cf. polar_flash_client.cpp same fix.
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);

    // Real Qt 4.8.6 qobject.h:320: QScopedPointer<QObjectData> d_ptr
    // at +0x04 (4B wrapper around QObjectData*; same offset/size as
    // the former void*, canonical spelling per ff_batch9_moc10.cpp
    // QObject stub). Declared-only: no body here touches d_ptr.
    struct QObjectData;
    struct QScopedPointer { QObjectData *d; };
    QScopedPointer d_ptr; // +0x04
};

namespace ffsdk {
// Stock DeviceEvent is ffsdk::DeviceEvent (canonical in ffsdk.cpp:21
// and polar_flash_client.cpp:291), not nested in CommServer:
// _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
// demangles to ffsdk::DeviceEvent const&. Nesting it in CommServer
// here mangled this TU's vtable reloc as CommServer::DeviceEvent.
struct DeviceEvent {
};
class CommServer {
public:
    class CommListener {
    public:
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok);
        // Pure in stock _ZTVN5ffsdk10CommServer12CommListenerE
        // @0x60aad8 (32B): [D1=0, D0=0, cmdReceived, __cxa_pure_virtual,
        // deviceEvent, cmd_default]; non-pure here emitted a concrete
        // dataReceived slot in the ServerListener secondary vtable.
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        // Stock secondary slot is _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
        // @0x27242c (ffsdk::DeviceEvent, moved above); the prior
        // CommServer-nested spelling mangled it as ...ERKNS0_11DeviceEventE.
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
// Canonical jsoncpp Value layout (jsoncpp.cpp:160 /
// ff_batch9_config_str.cpp:237): ValueHolder union +0x00 (8B),
// bits_ +0x08, comments_ +0x0c, start_ +0x10, limit_ +0x14;
// sizeof 0x18 ARM32 (was opaque pad[0x18], same size/offsets).
// Assignment is by-value copy-and-swap upstream
// (Value& operator=(Value other)), not const&/&& overloads; spell
// it that way so relocs name the stock symbol. No body here
// accesses the typed members (only operator[]/assign/isMember
// calls), so codegen is unchanged.
class Value {
public:
    class CZString {
    public:
        const char *cstr_;
        unsigned int storage_;
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_; // canonical (jsoncpp.cpp); same 4B union slot
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14 (sizeof(Value)==0x18)
    Value(const std::string &s);
    ~Value();
    Value &operator=(Value other);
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
    // setter/getter bodies). The +0x38..0x267 span is spelled with
    // those canonical members (was one opaque pad38[0x230]); every
    // offset below is pinned by the offsetof asserts after the
    // class and by this TU's bodies (+0x268/+0x274/+0x290/+0x2a8).
    // +0x268 is m_platformAppUrl (setPlatformAppUrl copies v to
    // raw+0x268 and raw+0x274 there); setRegionDomains writes d.s0
    // to both.
    Json::Value m_rootJson;     // +0x00
    int m_logLevel;             // +0x18 (get/setLogLevel, this TU decls)
    std::string m_logSaveDir;   // +0x1c (get/setLogSaveDir, this TU decls)
    Json::Value m_logJson;      // +0x20
    bool m_leftFilamentDetect;  // +0x038
    bool m_rightFilamentDetect; // +0x039
    bool m_buzzerStatus;        // +0x03a
    bool m_ledStatus;           // +0x03b
    std::string m_lanModeCode;  // +0x03c
    double m_extruderCalibrationValue; // +0x040
    float m_filamentCumulative; // +0x048
    int m_nozzleTempDifferentValue; // +0x04c
    int m_printerTotalTime;     // +0x050
    int m_xyzProtectTotalTime;  // +0x054
    std::string m_printerLanguage; // +0x058
    std::string m_printerSerialNumber; // +0x05c
    std::string m_printerName;  // +0x060
    std::string m_selectExtruder; // +0x064
    std::string m_printerLocalName; // +0x068
    std::string m_extruderTypeInfo; // +0x06c
    std::string m_fileModifyTime; // +0x070
    int m_brightness;           // +0x074
    bool m_fanStatus;           // +0x078
    uint8_t pad_79[0x3];        // +0x079..0x07b
    int m_fanSpeed;             // +0x07c
    bool m_guideStatus;         // +0x080
    bool m_firstBuild;          // +0x081
    uint8_t pad_82[0x2];        // +0x082..0x083
    int m_extruderLight;        // +0x084
    int m_keepTempTime;         // +0x088
    int m_offsetBuild;          // +0x08c
    int m_powerDelayTime;       // +0x090
    bool m_recoverStatus;       // +0x094
    bool m_powerStatus;         // +0x095
    bool m_lcdProtect;          // +0x096
    bool m_airStatus;           // +0x097
    bool m_autoCalibratonEveryPrint; // +0x098
    bool m_autoCalibratonAppData; // +0x099
    bool m_internalFilter;      // +0x09a
    bool m_externalFilter;      // +0x09b
    bool m_checkZFrist;         // +0x09c
    bool m_checkAppFrist;       // +0x09d
    uint8_t pad_9e[0x2];        // +0x09e..0x09f
    float m_levelPrintPointZ;   // +0x0a0
    uint8_t pad_a4[0x4];        // +0x0a4..0x0a7
    unsigned long long m_cmdLastMsgId; // +0x0a8
    Json::Value m_generalJson;  // +0x0b0
    bool m_flashCloudStatus;    // +0x0c8
    uint8_t pad_c9[0x3];        // +0x0c9..0x0cb
    std::string m_flashCloudAccount; // +0x0cc
    std::string m_flashCloudRegCode; // +0x0d0
    std::string m_flashCloudServerUrl; // +0x0d4
    Json::Value m_flashCloudJson; // +0x0d8
    bool m_polarCloudStatus;    // +0x0f0
    uint8_t pad_f1[0x3];        // +0x0f1..0x0f3
    std::string m_polarCloudAccount; // +0x0f4
    std::string m_polarCloudPINCode; // +0x0f8
    std::string m_polarCloudSerialNo; // +0x0fc
    Json::Value m_polarCloudJson; // +0x100
    bool m_printerOsStatus;     // +0x118
    uint8_t pad_119[0x3];       // +0x119..0x11b
    std::string m_printerOsCode; // +0x11c
    std::string m_printerOsToken; // +0x120
    uint8_t pad_124[0x4];       // +0x124..0x127
    Json::Value m_printerOsJson; // +0x128
    float m_cameraDelay;        // +0x140
    bool m_cameraStatus;        // +0x144
    bool m_cameraVideoStatus;   // +0x145
    uint8_t pad_146[0x2];       // +0x146..0x147
    Json::Value m_cameraJson;   // +0x148
    bool m_wifiHotspotStatus;   // +0x160
    bool m_wifiStationStatus;   // +0x161
    bool m_ethernetStatus;      // +0x162
    bool m_lanModeStatus;       // +0x163
    bool m_networkUdhcpcStatus; // +0x164
    bool m_networkManualStatus; // +0x165
    uint8_t pad_166[0x2];       // +0x166..0x167
    std::string m_networkIp;    // +0x168
    std::string m_networkGateway; // +0x16c
    std::string m_networkNetmask; // +0x170
    std::string m_networkDns;   // +0x174
    Json::Value m_networkJson;  // +0x178
    float m_leftExtruderXOffset; // +0x190
    float m_leftExtruderYOffset; // +0x194
    float m_leftExtruderZOffset; // +0x198
    float m_zProbeOffset;       // +0x19c
    Json::Value m_leftExtruderOffsetJson; // +0x1a0
    bool m_webConsoleFirst;     // +0x1b8
    uint8_t pad_1b9[0x3];       // +0x1b9..0x1bb
    std::string m_webConsoleUser; // +0x1bc
    std::string m_webConsolePass; // +0x1c0
    uint8_t pad_1c4[0x4];       // +0x1c4..0x1c7
    Json::Value m_webConsoleJson; // +0x1c8
    // +0x1e0..0x267: canonical typed view per ff_batch8_config_set.cpp
    // (initWebConsoleInfo @0xec878 string assigns @0xec88a-8b8, int
    // zeroes @0xec8c0-ec8dc, 200 @0xec902, "idle" @0xec910; set/getFilament
    // @0xf2110/0xf2189 raw+0x22c). Old-ABI std::string is 4B, so offsets
    // identical to former uint8_t[4] _raw slots; no body here accesses
    // this span (getBootstrapUrl/setRegionDomains touch +0x268..+0x2f0).
    std::string m_info_str_1e0;                 // +0x1e0 ("50-300 microns", config_set)
    std::string m_info_str_1e4;                 // +0x1e4 ("Bed 0-100 ..")
    std::string m_info_str_1e8;                 // +0x1e8 ("Nozzle 0-280 ..")
    int m_info_int_1ec[7];                      // +0x1ec..0x207
    int m_info_int_208;                         // +0x208
    std::string m_info_str_20c;                 // +0x20c
    std::string m_info_str_210;                 // +0x210
    std::string m_info_str_214;                 // +0x214
    int m_info_int_218;                         // +0x218 (=200, canonical m_info_int_218)
    std::string m_info_str_21c;                 // +0x21c ("idle", canonical m_info_str_21c)
    int m_info_int_220;                         // +0x220
    std::string m_info_str_224;                 // +0x224
    int m_filamentType;                         // +0x228
    std::string m_filament;                     // +0x22c (canonical m_filament, config_set)
    Json::Value m_filamentConfigJson;           // +0x230
    std::string m_userName;                     // +0x248
    std::string m_userImage;                    // +0x24c
    Json::Value m_appUserInfoJson;              // +0x250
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

// Offset pins for the spelled Config layout above (standard-layout
// class: no bases/virtuals). If any member type/size above drifts,
// compilation fails here instead of silently shifting m_mutex.
#include <stddef.h>
typedef char Config_m_extruderCalibrationValue_at_0x40[__builtin_offsetof(Config, m_extruderCalibrationValue) == 0x40 ? 1 : -1];
typedef char Config_m_cmdLastMsgId_at_0xa8[__builtin_offsetof(Config, m_cmdLastMsgId) == 0xa8 ? 1 : -1];
typedef char Config_m_info_str_1e0_at_0x1e0[__builtin_offsetof(Config, m_info_str_1e0) == 0x1e0 ? 1 : -1];
typedef char Config_m_filament_at_0x22c[__builtin_offsetof(Config, m_filament) == 0x22c ? 1 : -1];
typedef char Config_m_filamentConfigJson_at_0x230[__builtin_offsetof(Config, m_filamentConfigJson) == 0x230 ? 1 : -1];
typedef char Config_m_platformAppUrl_at_0x268[__builtin_offsetof(Config, m_platformAppUrl) == 0x268 ? 1 : -1];
typedef char Config_m_lastDomainSyncMs_at_0x288[__builtin_offsetof(Config, m_lastDomainSyncMs) == 0x288 ? 1 : -1];
typedef char Config_m_updateTestEnv_at_0x2a8[__builtin_offsetof(Config, m_updateTestEnv) == 0x2a8 ? 1 : -1];
typedef char Config_m_mutex_at_0x2f0[__builtin_offsetof(Config, m_mutex) == 0x2f0 ? 1 : -1];
typedef char Config_size_must_be_0x308[sizeof(Config) == 0x308 ? 1 : -1];

// EH-pressure shim (was `extern _may_throw` + GLOBAL helper: both
// absent from firmwareExe .symtab, emitting UND `_Z10_may_throwRKSs`).
// Three potentially-throwing string assigns keep the TU's EH cleanup
// out-of-line like stock getBootstrapUrl's landing pad (108B, calls
// _Rep::_M_destroy + __cxa_end_cleanup); deleting the shim inlines
// the atomic string dtor and shrinks it to 84B. `used`+static keeps
// the shim LOCAL (`_ZL21_...`) with only real libstdc++ UND symbols
// (`_ZNSs6assignERKSs`), no phantom extern/global.
__attribute__((used)) static void _force_dispose_cfg_eh(const std::string &x)
{
    std::string s1(x), s2(x), s3(x);
    s1.assign(s2);
    s2.assign(s3);
    s3.assign(s1);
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
