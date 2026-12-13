#include <stdint.h>
#include <stddef.h>
#include <string>
#include <memory>

struct MQTTAsync_failureData;
struct MQTTAsync_failureData5;
struct MQTTAsync_successData;
struct MQTTAsync_successData5;
struct MQTTProperty {
    uint32_t words[4];
};

extern "C" int MQTTAsync_isConnected(void *handle);

namespace mqtt {

class message;
class delivery_token;
class iasync_client;

class callback {
public:
    virtual ~callback();
    virtual void connected(const std::string &cause);
    virtual void connection_lost(const std::string &cause);
    virtual void message_arrived(std::shared_ptr<const message> msg);
    virtual void delivery_complete(std::shared_ptr<delivery_token> tok);
};

// ADDRESS: FIRMWAREEXE 0x00042fd8
// SYMBOL: _ZN4mqtt8callbackD2Ev
// ADDRESS: FIRMWAREEXE 0x00043010
// SYMBOL: _ZN4mqtt8callbackD0Ev
callback::~callback() {}

// ADDRESS: FIRMWAREEXE 0x00042fdc
void callback::connected(const std::string &) {}

// ADDRESS: FIRMWAREEXE 0x00042fe0
void callback::connection_lost(const std::string &) {}

// ADDRESS: FIRMWAREEXE 0x00042fe4
void callback::message_arrived(std::shared_ptr<const message>) {}

// ADDRESS: FIRMWAREEXE 0x00042fe8
void callback::delivery_complete(std::shared_ptr<delivery_token>) {}

class token {
public:
    virtual ~token();
    iasync_client *get_client() const;
    int get_message_id() const;
    int get_return_code() const;
    bool is_complete() const;
    void on_failure(MQTTAsync_failureData *rsp);
    void on_failure5(MQTTAsync_failureData5 *rsp);
    void on_success(MQTTAsync_successData *rsp);
    void on_success5(MQTTAsync_successData5 *rsp);
    static void on_failure(void *context, MQTTAsync_failureData *rsp);
    static void on_failure5(void *context, MQTTAsync_failureData5 *rsp);
    static void on_success(void *context, MQTTAsync_successData *rsp);
    static void on_success5(void *context, MQTTAsync_successData5 *rsp);
private:
    uint8_t pad0_[0x50];
    iasync_client *cli_;
    int rc_;
    uint8_t pad1_[0x8];
    int msgId_;
    uint8_t pad2_[0x14];
    bool complete_;
};

// ADDRESS: FIRMWAREEXE 0x003763c8
token::~token() {}

// ADDRESS: FIRMWAREEXE 0x00375a7c
iasync_client *token::get_client() const { return cli_; }

// ADDRESS: FIRMWAREEXE 0x00375a80
int token::get_message_id() const { return msgId_; }

// ADDRESS: FIRMWAREEXE 0x00375a8c
int token::get_return_code() const { return rc_; }

// ADDRESS: FIRMWAREEXE 0x00375a84
bool token::is_complete() const { return complete_; }

// ADDRESS: FIRMWAREEXE 0x0037d5d8
void token::on_failure(void *context, MQTTAsync_failureData *rsp)
{
    if (context)
        static_cast<token *>(context)->on_failure(rsp);
}

// ADDRESS: FIRMWAREEXE 0x0037d73c
void token::on_failure5(void *context, MQTTAsync_failureData5 *rsp)
{
    if (context)
        static_cast<token *>(context)->on_failure5(rsp);
}

// ADDRESS: FIRMWAREEXE 0x0037e044
void token::on_success(void *context, MQTTAsync_successData *rsp)
{
    if (context)
        static_cast<token *>(context)->on_success(rsp);
}

// ADDRESS: FIRMWAREEXE 0x0037e3f0
void token::on_success5(void *context, MQTTAsync_successData5 *rsp)
{
    if (context)
        static_cast<token *>(context)->on_success5(rsp);
}

class ssl_options {
public:
    ssl_options &operator=(const ssl_options &rhs);
    void set_enable_server_cert_auth(bool enable);
private:
    uint8_t pad0_[0x1c];
    int enableServerCertAuth_;
};

// ADDRESS: FIRMWAREEXE 0x0037c198
void ssl_options::set_enable_server_cert_auth(bool enable)
{
    enableServerCertAuth_ = enable ? 1 : 0;
}

class connect_options {
public:
    void set_clean_session(bool cleanSession);
    void set_clean_start(bool cleanStart);
    void set_automatic_reconnect(int minRetryInterval, int maxRetryInterval);
    void set_mqtt_version(int mqttVersion);
    void set_ssl(const ssl_options &ssl);
    void set_ssl(ssl_options &&ssl);
private:
    uint8_t pad0_[0xc];
    int cleansession_;
    uint8_t pad1_[0x18];
    ssl_options *ssl_ptr_;
    uint8_t pad2_[0x14];
    int mqttVersion_;
    int automaticReconnect_;
    int minRetryInterval_;
    int maxRetryInterval_;
    uint8_t pad3_[0x8];
    int cleanstart_;
    uint8_t pad4_[0x5c];
    ssl_options ssl_;
};

// ADDRESS: FIRMWAREEXE 0x00377304
void connect_options::set_clean_session(bool cleanSession)
{
    if (mqttVersion_ <= 4)
        cleansession_ = cleanSession ? 1 : 0;
}

// ADDRESS: FIRMWAREEXE 0x00377310
void connect_options::set_clean_start(bool cleanStart)
{
    if (mqttVersion_ > 4)
        cleanstart_ = cleanStart ? 1 : 0;
}

// ADDRESS: FIRMWAREEXE 0x00377598
void connect_options::set_automatic_reconnect(int minRetryInterval, int maxRetryInterval)
{
    automaticReconnect_ = 1;
    minRetryInterval_ = minRetryInterval;
    maxRetryInterval_ = maxRetryInterval;
}

// ADDRESS: FIRMWAREEXE 0x00377588
void connect_options::set_mqtt_version(int mqttVersion)
{
    mqttVersion_ = mqttVersion;
    if (mqttVersion <= 4)
        cleanstart_ = 0;
    else
        cleansession_ = 0;
}

// ADDRESS: FIRMWAREEXE 0x003772dc
void connect_options::set_ssl(const ssl_options &ssl)
{
    ssl_ = ssl;
    ssl_ptr_ = &ssl_;
}

// ADDRESS: FIRMWAREEXE 0x003772f0
void connect_options::set_ssl(ssl_options &&ssl)
{
    ssl_ = ssl;
    ssl_ptr_ = &ssl_;
}

class subscribe_options {
public:
    uint32_t words[3];
};

class response_options {
public:
    void set_subscribe_options(const subscribe_options &opts);
private:
    uint8_t pad0_[0x30];
    subscribe_options subOpts_;
};

// ADDRESS: FIRMWAREEXE 0x0037b3f8
void response_options::set_subscribe_options(const subscribe_options &opts)
{
    subOpts_ = opts;
}

class property {
public:
    property(const MQTTProperty &cprop);
    property(const property &other);
    property &operator=(const property &rhs);
private:
    void copy(const MQTTProperty &cprop);
    MQTTProperty prop_;
};

// ADDRESS: FIRMWAREEXE 0x0037b110
property::property(const MQTTProperty &cprop)
{
    copy(cprop);
}

// ADDRESS: FIRMWAREEXE 0x0037b11c
property::property(const property &other)
{
    copy(other.prop_);
}

// ADDRESS: FIRMWAREEXE 0x0037b128
property &property::operator=(const property &rhs)
{
    if (&rhs != this)
        copy(rhs.prop_);
    return *this;
}

class properties {
public:
    properties();
private:
    uint32_t words_[4];
};

// ADDRESS: FIRMWAREEXE 0x0037b168
properties::properties()
{
    words_[0] = 0;
    words_[1] = 0;
    words_[2] = 0;
    words_[3] = 0;
}

class create_options {
public:
    create_options();
    create_options(int sendWhileDisconnected);
private:
    uint8_t pad0_[0x10];
    int sendWhileDisconnected_;
};

// ADDRESS: FIRMWAREEXE 0x003792f8
create_options::create_options(int sendWhileDisconnected)
    : create_options()
{
    sendWhileDisconnected_ = sendWhileDisconnected;
}

class async_client {
public:
    virtual ~async_client();
    std::string get_server_uri() const;
    std::string get_client_id() const;
    bool is_connected() const;
private:
    uint8_t pad0_[0x18];
    void *cli_;
    std::string serverURI_;
    std::string clientId_;
};

// ADDRESS: FIRMWAREEXE 0x003754ac
async_client::~async_client() {}

// ADDRESS: FIRMWAREEXE 0x00375af8
std::string async_client::get_server_uri() const { return serverURI_; }

// ADDRESS: FIRMWAREEXE 0x00375b28
std::string async_client::get_client_id() const { return clientId_; }

// ADDRESS: FIRMWAREEXE 0x0004303c
bool async_client::is_connected() const { return MQTTAsync_isConnected(cli_) != 0; }

} // namespace mqtt
