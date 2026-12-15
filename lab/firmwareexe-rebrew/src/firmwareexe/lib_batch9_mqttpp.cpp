#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <functional>
#include <string>
#include <utility>

// mqttpp options (class-owned TU): create_options + ssl_options +
// connect_options setters. Decl order: connect_options nested
// will_options then create_options (2026-12-15 consolidation;
// definitions stay per-class VA-ordered). 11 of the 13 bound rows share
// -O2 -std=gnu++11 -fno-exceptions (rebrew-functions.toml); the
// other two are the properties assignments @0x0037b1b0/-O2 -fPIC
// and @0x0037b1d8 (see below); kept separate from
// lib_batch8_mqttpp.cpp, whose remaining rows are the paho-mqtt-cpp
// 1.2 originals this TU only backs with layout evidence.
// Definition order is VA order within each class section
// (connect_options 0x003775a4-0x003775f4, create_options
// 0x00379308, ssl_options 0x0037c10c-0x0037c19c): the three
// classes come from distinct paho translation units whose
// functions interleave in firmwareExe, so a single global
// VA-ordered sequence would split each class layout from its
// definitions and is not the original TU layout. The companion
// setter rows in lib_batch8_mqttpp.cpp (connect ssl/clean/mqtt_version
// @0x003772dc..0x00377598, ssl enable_server_cert_auth @0x0037c198)
// share these per-row cflags (-O2 -std=gnu++11 -fno-exceptions) and
// interleaved layouts (connect_options ssl_ @+0xb8, ssl_options
// trustStore @+0x48): folding this TU into lib_batch8_mqttpp.cpp is a
// rehome of the 13 rows, not a plain move (destination out of scope
// here), so keep split and do not duplicate definitions.
// Library attribution: the 11 options rows bound here are kind="LIBRARY" in
// rebrew-functions.toml (paho-mqtt-cpp 1.2.0 upstream, -O2 gnu++11);
// attribution rests on these source-backed RELOC rows, not a
// sourceless sweep. Verified 2026-12-14: pinned upstream
// connect_options.cpp, create_options.cpp and
// ssl_options.cpp compile standalone with Linaro 4.9.4 -O2
// -std=gnu++11 (exceptions enabled; -fno-exceptions fails on
// mqtt/message.h throw) with -I third_party/paho.mqtt.cpp/src
// -I third_party/paho.mqtt.c/src, emitting the same setters
// (connect_options set_http/https_proxy, create_options C1Eii at
// +0x24, ssl_options set_trust_store/ca_path); upstream spells
// ca_path (see set_ca_path below). Re-verified 2026-12-15
// (rebrew match-lib --dry-run, Linaro 4.9.4): without those -I
// paths the whole-tree probe still reports 0 compiled/50 failed,
// but per-file probes with both -I paths compile clean
// (string_collection.cpp: 1 compiled/0 failed, 6 RELOC;
// connect_options.cpp -O2 gnu++11: 17 matched incl. the
// set_http/https_proxy setters; ssl_options.cpp: 7 matched incl.
// set_trust_store et al.; properties.cpp compiled but emitted no
// properties::* match -- its copy/move assignments are inline in
// mqtt/properties.h, so the out-of-line stock bodies @0x37b1b0/
// @0x37b1d8 below come from this TU, not a properties.cpp sweep).
// create_options.cpp compiled with 0 matched at -O2 gnu++11
// (C1Eii match rests on this TU's row below). No count claim
// rests on a sourceless sweep; all 6 string_collection matches
// are already LIBRARY rows in rebrew-functions.toml.
// Whole-file test compiles this TU once per stored-cflags group; the
// properties copy/move assignments (@0x0037b1b0 -fPIC / @0x0037b1d8
// -fno-exceptions) are bound here in rebrew-functions.toml as
// kind="FUNCTION" rows (bogus symbols, no mangled name) with the
// stored flags noted at each body, verified RELOC via this file's
// test; retagging them LIBRARY needs the toml owner (rebrew has no
// retag command) -- do not cite them as LIBRARY rows. Re-checked
// 2026-12-15: `rebrew library bind-source` refuses .cpp sources
// ("requires a supported C symbol and .c source") and
// `rebrew source binding rebind` refuses this TU ("outside the
// target/shared source discovery roots"), so no CLI path retags
// them from this TU today; a retire alone (probe-verified) would
// orphan two RELOC-verified bodies without earning a LIBRARY
// verdict, so both rows stay FUNCTION until a C++-capable rebind
// lands. Their upstream identity is not in doubt: native symbols
// _ZN4mqtt10propertiesaSERKS0_/_ZN4mqtt10propertiesaSEOS0_
// (nm -S firmwareExe @0x37b1b1/0x37b1d9) are the inline bodies in
// third_party/paho.mqtt.cpp/src/mqtt/properties.h:312/324. C++11-only
// syntax below is still guarded
// (#if __cplusplus >= 201103L): under canonical -std=gnu++11 every
// row takes the C++11 branch unchanged, while a default-std
// (gnu++98) fallback compile of this TU still parses. Do not remove
// the guards without re-checking that fallback compile.
// Consolidation re-verified 2026-12-14: definitions are
// VA-ordered by class section with the properties
// move-assignment @0x0037b1d8 between create_options and
// ssl_options; duplicate 0x00379308 anchor is the gnu++98
// parse fallback below (mutually exclusive #if branches).
// Companion rows stay split by original paho TU, same flags
// (-O2 -std=gnu++11 -fno-exceptions, toml): lib_batch8_mqttpp.cpp
// (31 rows) holds connect_options set_ssl 0x003772dc/0x003772f0,
// set_clean_session 0x00377304, set_clean_start 0x00377310,
// set_mqtt_version 0x00377588, set_automatic_reconnect 0x00377598,
// create_options default ctor 0x003792f8 and ssl_options
// set_enable_server_cert_auth 0x0037c198 -- VA-interleaved with
// this TU's setters above, so a single global VA order would
// split each class layout from its definitions (see header).
// Folding needs a rebrew rehome of the 13 rows bound here
// (writes rebrew-functions.toml, never hand-edit) into a file
// outside this lane's writable scope; keep split, do not
// duplicate definitions. properties copy-assignment @0x0037b1b0
// below is anchored with a per-row -fPIC toml row (see its note).
namespace mqtt {

static inline const char* c_str_opt(const std::string& s) {
#if __cplusplus >= 201103L
    return s.empty() ? nullptr : s.c_str();
#else
    return s.empty() ? (const char*)0 : s.c_str();
#endif
}

struct MQTTProperty;
struct MQTTProperties {
    int count;
    int max_count;
    int length;
    MQTTProperty* array; // upstream MQTTProperty*, not void* (16B either way; DFLT 16B @0x62853c)
};

class properties {
public:
    // _ZN4mqtt10properties13DFLT_C_STRUCTE: OBJECT GLOBAL @0x62853c,
    // .rodata sec15, size 16B == sizeof(MQTTProperties) (4 words:
    // ctor @0x37b168 zeroes +0x00/+0x04/+0x08/+0x0c; copy xfer @0x37b1c8
    // ldmia/stmia 4 words). Decl only here: definition (paho
    // properties TU upstream) owns the storage.
    static const MQTTProperties DFLT_C_STRUCT;
    typedef char DFLT_C_STRUCT_size_must_be_16B[(sizeof(DFLT_C_STRUCT) == 16) ? 1 : -1];
    properties& operator=(const properties& rhs);
#if __cplusplus >= 201103L
    properties& operator=(properties&& rhs);
#endif
    MQTTProperties& c_struct() { return props_; }
private:
    MQTTProperties props_;
};

extern "C" {
void MQTTProperties_free(MQTTProperties* properties);
MQTTProperties MQTTProperties_copy(const MQTTProperties* props);
}

class ssl_options {
public:
    void set_trust_store(const std::string& trustStore);
    void set_key_store(const std::string& keyStore);
    void set_private_key(const std::string& privateKey);
    void set_private_key_password(const std::string& privateKeyPassword);
    void set_enabled_cipher_suites(const std::string& enabledCipherSuites);
    // Stock @0x0037c19c is set_ca_path (nm _ZN4mqtt11ssl_options11set_ca_pathERKSs);
    // pinned paho-mqtt-cpp 1.2.0 spells the same body ca_path()
    // (third_party/paho.mqtt.cpp/src/ssl_options.cpp). Keep the
    // stock spelling here so the mangled name matches; renaming
    // to ca_path would break the toml symbol binding.
    void set_ca_path(const std::string& caPath);
private:
    // MQTTAsync_SSLOptions (paho-mqtt-c 1.3.13, struct_version 5):
    // the named v>=3/v>=4/v>=5 tail replaces the former pad[7];
    // same 0x48 total (trustStore_ string at +0x48, e.g.
    // adds r0,#0x48 @0x37c110), so no offset moves.
    struct {
        char struct_id[4];
        int struct_version;
        const char* trustStore;
        const char* keyStore;
        const char* privateKey;
        const char* privateKeyPassword;
        const char* enabledCipherSuites;
        int enableServerCertAuth;
        int sslVersion;
        int verify;
        const char* CApath;
        void* ssl_error_cb;        // v>=3 ERR_print_errors_cb
        void* ssl_error_context;   // v>=3
        void* ssl_psk_cb;          // v>=4 TLS-PSK callback
        void* ssl_psk_context;     // v>=4
        int disableDefaultTrustStore; // v>=4
        const unsigned char* protos;  // v>=5 ALPN (wire format)
        unsigned int protos_len;      // v>=5
    } opts_;
    std::string trustStore_;
    std::string keyStore_;
    std::string privateKey_;
    std::string privateKeyPassword_;
    std::string caPath_;
    std::string enabledCipherSuites_;
    // Upstream paho-mqtt-cpp 1.2.0 ssl_options tail
    // (third_party/paho.mqtt.cpp/src/mqtt/ssl_options.h):
    // errHandler_/pskHandler_ std::function (16B each on ARM32
    // libstdc++, verified with Linaro 4.9.4) + protos_
    // basic_string<unsigned char> (4B old-ABI). 36B total:
    // exactly the former connect_options tail118_ gap, so
    // ssl_ end (+0x118 within connect_options head) is unchanged.
    std::function<void(const std::string &)> errHandler_;
    std::function<unsigned(const std::string &, char *,
                           std::size_t, unsigned char *,
                           std::size_t)> pskHandler_;
    std::basic_string<unsigned char> protos_;
};

// Canonical layout: connect_options is defined before its member
// definitions (it previously sat after them, outside namespace mqtt,
// so this TU did not compile). Layout reconciles this TU's accesses
// with lib_batch8_mqttpp.cpp (cleansession_ +0x0c, mqttVersion_
// +0x40, automaticReconnect_/min/maxRetryInterval_ +0x44/+0x48/
// +0x4c, cleanstart_ +0x58, ssl_ptr_ +0x28, ssl_ +0xb8) and stock
// paho-mqtt-cpp 1.2 disassembly beyond either TU:
//   opts_ (MQTTAsync_connectOptions v5) head @+0x00; willPtr_
//     str [r4,#20] @0x37714a (set_will copy at +0x78),
//   userNamePtr_/passwordPtr_ @+0x18/+0x1c (update_c_struct
//     str [r0,#24] @0x377050 / str [r0,#28] @0x377068),
//   serversPtr_ @+0x24 (update_c_struct str [r0,#36] @0x377074),
//   will_ @+0x78 (will_options ctor +0x78 @0x377aa4, copy
//     @0x37713a), ssl_ @+0xb8 (ssl_options ctor +0xb8 @0x377aac),
//   userName_/password_ buffer_ref pairs @+0x13c/+0x144
//     (set_user_name str @0x37718c/0x377192, set_password
//     str @0x377238/0x37723e), tok_ shared_ptr pair @+0x14c
//     (set_token ldmia/str @0x377320/0x37732c), serverURIs_
//     shared_ptr pair @+0x154 (set_servers str @0x37746e),
//   httpHeaders_ @+0x170 (ctor _Rb_tree self-pointer stores
//     @0x377afc/0x377b00: [+0x178]=[+0x17c]=this+0x170, zero stores
//     at +0x170/+0x174/+0x180/+0x184/+0x188/+0x18c), props_
//     @+0x15c (add.w r5,r0,#0x15c @0x3775a6), httpProxy_ @+0x190,
//     httpsProxy_ @+0x194. Unnamed scalar slots in opts_/will_/
//     ssl_ stay pads (no member name is evidenced for them here).
// This TU evidences: mqttVersion_ +0x40 (str [r4,#0x40] @0x3775b6),
// connectProperties_ +0x5c (&props_.c_struct() str [r4,#0x5c]
// @0x3775b4), httpProxyPtr_ +0x70 (str [r4,#0x70] @0x3775ee).
// opts_ below projects MQTTAsync_connectOptions v5 (paho-mqtt-c
// 1.3.13 MQTTAsync.h): struct_id/struct_version/keepAliveInterval
// +0x00/+0x04/+0x08, cleansession_ +0x0c, maxInflight_ +0x10,
// willPtr_ +0x14, userNamePtr_/passwordPtr_ +0x18/+0x1c,
// connectTimeout_ +0x20, retryInterval_ +0x24 (upstream int;
// lib_batch8_mqttpp.cpp canonical — its former serversPtr_ there
// was likewise corrected to retryInterval; the serverURIs pointer
// slot is +0x3c), ssl_ptr_ +0x28,
// onSuccess_/onFailure_/context_/serverURIcount_/serverURIs_
// +0x2c/+0x30/+0x34/+0x38/+0x3c, MQTTVersion +0x40 slots follow.
// Named per upstream MQTTAsync_connectOptions field order.

// will_options projection (paho-mqtt-cpp will_options.h: opts_/
// topic_/payload_/props_; ctor @0x37ed14 copies a 32B
// MQTTAsync_willOptions, zeroes topic_/payload_ shared_ptr pairs
// at +0x20..+0x2c, properties ctor at +0x30). sizeof 0x40.
class will_options {
public:
    struct {
        char struct_id[4];
        int struct_version;
        const char* topicName;
        const char* message;
        int retained;
        int qos;
        struct {
            int len;
            const void* data;
        } payload;
    } opts_;
    void* topicPtr_;    // +0x20 string_ref shared_ptr
    void* topicCtrl_;   // +0x24
    void* payloadPtr_;  // +0x28 binary_ref shared_ptr
    void* payloadCtrl_; // +0x2c
    properties props_;  // +0x30
};

class create_options {
public:
    create_options();
    create_options(int mqttVersion, int maxBufferedMessages);
private:
    // MQTTAsync_createOptions (paho-mqtt-c 1.3.13, struct_version 2):
    // trailing v>=1 fields after MQTTVersion; unused by this TU's
    // ctors, appended only so sizeof matches the upstream struct.
    char struct_id[4];
    int struct_version;
    int sendWhileDisconnected;
    int maxBufferedMessages;
    int MQTTVersion;
    int allowDisconnectedSendAtAnyTime;
    int deleteOldestMessages;
    int restoreMessages;
    int persistQoS0;
};

// Declaration order (consolidated 2026-12-15): connect_options
// (needs will_options/ssl_options complete), then its nested
// will_options, then create_options (independent). Bodies below
// stay in per-class VA order.
class connect_options {
public:
    void set_properties(const properties& props);
#if __cplusplus >= 201103L
    void set_properties(properties&& props);
#endif
    void set_http_proxy(const std::string& httpProxy);
    void set_https_proxy(const std::string& httpsProxy);
private:
    // opts_ (MQTTAsync_connectOptions, v5) projection: only the
    // pointer slots named by set_will/update_c_struct are typed;
    // the remaining bytes are scalar C-struct fields.
    char struct_id[4];            // +0x00 "MQTC" (upstream eyecatcher)
    int struct_version;           // +0x04
    int keepAliveInterval;        // +0x08
    int cleansession_;            // +0x0c (lib_batch8_mqttpp.cpp)
    int maxInflight_;             // +0x10 (MQTTAsync_connectOptions maxInflight)
    void* willPtr_;               // +0x14 (set_will str [r4,#20])
    const char* userNamePtr_;     // +0x18 (update_c_struct)
    const char* passwordPtr_;     // +0x1c (update_c_struct)
    int connectTimeout_;          // +0x20 (MQTTAsync_connectOptions connectTimeout)
    int retryInterval_;           // +0x24 (upstream retryInterval; lib_batch8 canonical)
    void* ssl_ptr_;               // +0x28 (lib_batch8_mqttpp.cpp)
    void* onSuccess_;             // +0x2c (MQTTAsync_onSuccess callback)
    void* onFailure_;             // +0x30 (MQTTAsync_onFailure callback)
    void* context_;               // +0x34 (callback context)
    int serverURIcount_;          // +0x38 (serverURIs count)
    char* const* serverURIs_;     // +0x3c (serverURIs array)
    int mqttVersion_;             // +0x40
    int automaticReconnect_;      // +0x44
    int minRetryInterval_;        // +0x48
    int maxRetryInterval_;        // +0x4c
    int binarypwd_len;            // +0x50 (binarypwd.len, upstream)
    const void* binarypwd_data;   // +0x54 (binarypwd.data, upstream)
    int cleanstart_;              // +0x58
    MQTTProperties* connectProperties_; // +0x5c
    MQTTProperties* willProperties_; // +0x60 (MQTTAsync_connectOptions willProperties; set_will conditional str)
    void* onSuccess5_;            // +0x64 (MQTTAsync_onSuccess5 callback)
    void* onFailure5_;            // +0x68 (MQTTAsync_onFailure5 callback)
    const void* httpHeadersPtr_;  // +0x6c (MQTTAsync_nameValue* array; distinct from httpHeaders_ map at +0x170)
    const char* httpProxyPtr_;    // +0x70 (str [r4,#0x70] @0x3775ee)
    const char* httpsProxyPtr_;   // +0x74 (str [r4,#0x74] @0x37760e)
    will_options will_;           // +0x78..+0xb7 (will_options)
    ssl_options ssl_;             // +0xb8 (ctor +0xb8 @0x377aac);
                                  // sizeof 0x84 with err/psk/protos
                                  // tail -> ends +0x13c
    void* userName_;              // +0x13c buffer_ref buf
    int userNameLen_;             // +0x140 buffer_ref len
    void* password_;              // +0x144 buffer_ref buf
    int passwordLen_;             // +0x148 buffer_ref len
    void* tokPtr_;                // +0x14c shared_ptr ptr
    void* tokCtrl_;               // +0x150 shared_ptr ctrl
    void* serverURIsPtr_;         // +0x154 shared_ptr ptr
    void* serverURIsCtrl_;        // +0x158 shared_ptr ctrl
    properties props_;            // +0x15c
    uint8_t pad16c_[0x04];        // +0x16c..+0x16f
    uint8_t httpHeaders_[0x20];   // +0x170..+0x18f (_Rb_tree stores)
    std::string httpProxy_;       // +0x190
    std::string httpsProxy_;      // +0x194
};

// ADDRESS: FIRMWAREEXE 0x003775a4
// SYMBOL: _ZN4mqtt15connect_options14set_propertiesERKNS_10propertiesE
void mqtt::connect_options::set_properties(const properties& props) {
    props_ = props;
    connectProperties_ = &props_.c_struct();
    mqttVersion_ = 5;
}

#if __cplusplus >= 201103L
// ADDRESS: FIRMWAREEXE 0x003775bc
// SYMBOL: _ZN4mqtt15connect_options14set_propertiesEONS_10propertiesE
void mqtt::connect_options::set_properties(properties&& props) {
    props_ = std::move(props);
    connectProperties_ = &props_.c_struct();
    mqttVersion_ = 5;
}
#endif

// ADDRESS: FIRMWAREEXE 0x003775d4
// SYMBOL: _ZN4mqtt15connect_options14set_http_proxyERKSs
void mqtt::connect_options::set_http_proxy(const std::string& httpProxy) {
    httpProxy_ = httpProxy;
    httpProxyPtr_ = c_str_opt(httpProxy_);
}

// ADDRESS: FIRMWAREEXE 0x003775f4
// SYMBOL: _ZN4mqtt15connect_options15set_https_proxyERKSs
void mqtt::connect_options::set_https_proxy(const std::string& httpsProxy) {
    httpsProxy_ = httpsProxy;
    httpsProxyPtr_ = c_str_opt(httpsProxy_);
}

#if __cplusplus >= 201103L
// ADDRESS: FIRMWAREEXE 0x00379308
// SYMBOL: _ZN4mqtt14create_optionsC1Eii
mqtt::create_options::create_options(int mqttVersion, int maxBufferedMessages)
    : create_options() {
    MQTTVersion = mqttVersion;
    if (maxBufferedMessages != 0) {
        sendWhileDisconnected = 1;
        this->maxBufferedMessages = maxBufferedMessages;
    }
}
#else
// ADDRESS: FIRMWAREEXE 0x00379308
// SYMBOL: _ZN4mqtt14create_optionsC1Eii
mqtt::create_options::create_options(int mqttVersion, int maxBufferedMessages) {
    // Parse-only fallback for the default-std group (see header note):
    // the default ctor is declared-only in this TU, so there is no
    // C++98 body to delegate to; canonical gnu++11 delegates above.
    // Duplicate anchor is required: rebrew rejects one anchor over
    // #if/#else ("address must precede exactly one declaration").
    struct_id[0] = 0; struct_id[1] = 0; struct_id[2] = 0; struct_id[3] = 0;
    struct_version = 0;
    sendWhileDisconnected = 0;
    this->maxBufferedMessages = 0;
    MQTTVersion = 0;
    allowDisconnectedSendAtAnyTime = 0;
    deleteOldestMessages = 0;
    restoreMessages = 0;
    persistQoS0 = 0;
    MQTTVersion = mqttVersion;
    if (maxBufferedMessages != 0) {
        sendWhileDisconnected = 1;
        this->maxBufferedMessages = maxBufferedMessages;
    }
}
#endif

// paho-mqtt-cpp 1.2.0 properties.h copy-assignment body (@0x0037b1b0,
// 38B): free own list, props_ = MQTTProperties_copy(&rhs.props_) via
// sp return-temp (ldmia sp/stmia this). Byte-exact only under
// -O2 -fPIC (push {r4,r5,lr}, sp#20, r4=rhs/r5=this); non-PIC -O2
// allocates r6 + sp#16. Anchored with a per-row -fPIC toml row
// (SIZE/CFLAGS persisted by `rebrew test --va 0x37b1b0 --size 38`),
// so whole-file test compiles this row in its own -fPIC group and
// passes RELOC 38/38 alongside the non-PIC rows.
#if __cplusplus >= 201103L
// ADDRESS: FIRMWAREEXE 0x0037b1b0
// SYMBOL: _ZN4mqtt10propertiesaSERKS0_
properties& properties::operator=(const properties& rhs) {
    if (&rhs != this) {
        MQTTProperties_free(&props_);
        props_ = MQTTProperties_copy(&rhs.props_);
    }
    return *this;
}
#endif

// paho-mqtt-cpp 1.2.0 properties.h move-assignment body:
// move frees own list, steals rhs struct, zeroes rhs field-wise
// (props_ is 16B MQTTProperties; field stores inline unlike memset
// call). Copy-assignment @0x0037b1b0 (-O2 -fPIC, above) has identical
// upstream semantics (free + MQTTProperties_copy).
// VA-ordered between create_options 0x00379308 and ssl_options
// 0x0037c10c (consolidation 2026-12-14); file-test picks cflags
// from first anchor, unchanged. Bound here in rebrew-functions.toml
// (kind="FUNCTION", bogus symbol -- see header); flags below are
// its stored row flags.
#if __cplusplus >= 201103L
// ADDRESS: FIRMWAREEXE 0x0037b1d8
// SYMBOL: _ZN4mqtt10propertiesaSEOS0_
properties& properties::operator=(properties&& rhs) {
    if (&rhs != this) {
        MQTTProperties_free(&props_);
        props_ = rhs.props_;
        rhs.props_.count = 0;
        rhs.props_.max_count = 0;
        rhs.props_.length = 0;
        rhs.props_.array = (MQTTProperty*)0;
    }
    return *this;
}
#endif

// ADDRESS: FIRMWAREEXE 0x0037c10c
// SYMBOL: _ZN4mqtt11ssl_options15set_trust_storeERKSs
void mqtt::ssl_options::set_trust_store(const std::string& trustStore) {
    trustStore_ = trustStore;
    opts_.trustStore = c_str_opt(trustStore_);
}

// ADDRESS: FIRMWAREEXE 0x0037c128
// SYMBOL: _ZN4mqtt11ssl_options13set_key_storeERKSs
void mqtt::ssl_options::set_key_store(const std::string& keyStore) {
    keyStore_ = keyStore;
    opts_.keyStore = c_str_opt(keyStore_);
}

// ADDRESS: FIRMWAREEXE 0x0037c144
// SYMBOL: _ZN4mqtt11ssl_options15set_private_keyERKSs
void mqtt::ssl_options::set_private_key(const std::string& privateKey) {
    privateKey_ = privateKey;
    opts_.privateKey = c_str_opt(privateKey_);
}

// ADDRESS: FIRMWAREEXE 0x0037c160
// SYMBOL: _ZN4mqtt11ssl_options24set_private_key_passwordERKSs
void mqtt::ssl_options::set_private_key_password(const std::string& privateKeyPassword) {
    privateKeyPassword_ = privateKeyPassword;
    opts_.privateKeyPassword = c_str_opt(privateKeyPassword_);
}

// ADDRESS: FIRMWAREEXE 0x0037c17c
// SYMBOL: _ZN4mqtt11ssl_options25set_enabled_cipher_suitesERKSs
void mqtt::ssl_options::set_enabled_cipher_suites(const std::string& enabledCipherSuites) {
    enabledCipherSuites_ = enabledCipherSuites;
    opts_.enabledCipherSuites = c_str_opt(enabledCipherSuites_);
}

// Pinned paho-mqtt-cpp 1.2.0 (third_party/paho.mqtt.cpp/src/ssl_options.cpp
// ssl_options::ca_path): caPath_ = path; opts_.CApath = c_str(caPath_).
// Stock firmwareExe exports set_ca_path @0x0037c19c, so the mangled
// name below intentionally keeps the stock set_* spelling.
// ADDRESS: FIRMWAREEXE 0x0037c19c
// SYMBOL: _ZN4mqtt11ssl_options11set_ca_pathERKSs
void mqtt::ssl_options::set_ca_path(const std::string& caPath) {
    caPath_ = caPath;
    opts_.CApath = c_str_opt(caPath_);
}

} // namespace mqtt

