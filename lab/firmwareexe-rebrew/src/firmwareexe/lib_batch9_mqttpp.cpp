#include <stdint.h>
#include <stddef.h>
#include <string>
#include <utility>

// mqttpp options (class-owned TU): create_options + ssl_options +
// connect_options setters. All 11 rows share -O2 -std=gnu++11
// -fno-exceptions (rebrew-functions.toml); kept separate from
// lib_batch8_mqttpp.cpp, whose remaining rows are the paho-mqtt-cpp
// 1.2 originals this TU only backs with layout evidence.
namespace mqtt {

static inline const char* c_str_opt(const std::string& s) {
    return s.empty() ? nullptr : s.c_str();
}

struct MQTTProperties {
    uint32_t count;
    uint32_t max_count;
    uint32_t length;
    void* array;
};

class properties {
public:
    properties& operator=(const properties& rhs);
    properties& operator=(properties&& rhs);
    MQTTProperties& c_struct() { return props_; }
private:
    MQTTProperties props_;
};

class ssl_options {
public:
    void set_trust_store(const std::string& trustStore);
    void set_key_store(const std::string& keyStore);
    void set_private_key(const std::string& privateKey);
    void set_private_key_password(const std::string& privateKeyPassword);
    void set_enabled_cipher_suites(const std::string& enabledCipherSuites);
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

// ADDRESS: FIRMWAREEXE 0x0037c19c
// SYMBOL: _ZN4mqtt11ssl_options11set_ca_pathERKSs
void mqtt::ssl_options::set_ca_path(const std::string& caPath) {
    caPath_ = caPath;
    opts_.CApath = c_str_opt(caPath_);
}

// Canonical layout: connect_options is defined before its member
// definitions (it previously sat after them, outside namespace mqtt,
// so this TU did not compile). Offsets below match upstream
// paho-mqtt-cpp 1.2.0 (opts_ MQTTAsync_connectOptions, then will_,
// ssl_, userName_/password_, tok_/serverURIs_, props_, httpHeaders_,
// httpProxy_/httpsProxy_) and lib_batch8_mqttpp.cpp (mqttVersion_
// +0x40, ssl_ +0xb8 via add.w r5,r0,#0xb8 @0x3772dc). This TU only
// evidences: mqttVersion_ +0x40 (str [r4,#0x40] @0x3775b6),
// connectProperties_ +0x5c (&props_ str [r4,#0x5c] @0x3775b4),
// httpProxyPtr_ +0x70 (str [r4,#0x70] @0x3775ee), props_ +0x15c
// (add.w r5,r0,#0x15c @0x3775a6), httpProxy_ +0x190 (add.w @0x3775d8);
// intermediate pads are the unaccessed upstream members.
class connect_options {
public:
    void set_properties(const properties& props);
    void set_properties(properties&& props);
    void set_http_proxy(const std::string& httpProxy);
    void set_https_proxy(const std::string& httpsProxy);
private:
    uint8_t pad0_[0x40];
    int mqttVersion_;
    uint8_t pad1_[0x18];
    MQTTProperties* connectProperties_;
    uint8_t pad2_[0x10];
    const char* httpProxyPtr_;
    const char* httpsProxyPtr_;
    uint8_t pad3_[0x15c - 0x78];
    properties props_;
    uint8_t pad4_[0x190 - 0x16c];
    std::string httpProxy_;
    std::string httpsProxy_;
};

// ADDRESS: FIRMWAREEXE 0x003775a4
// SYMBOL: _ZN4mqtt15connect_options14set_propertiesERKNS_10propertiesE
void mqtt::connect_options::set_properties(const properties& props) {
    props_ = props;
    connectProperties_ = &props_.c_struct();
    mqttVersion_ = 5;
}

// ADDRESS: FIRMWAREEXE 0x003775bc
// SYMBOL: _ZN4mqtt15connect_options14set_propertiesEONS_10propertiesE
void mqtt::connect_options::set_properties(properties&& props) {
    props_ = std::move(props);
    connectProperties_ = &props_.c_struct();
    mqttVersion_ = 5;
}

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

} // namespace mqtt

