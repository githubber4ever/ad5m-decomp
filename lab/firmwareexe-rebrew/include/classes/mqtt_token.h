#ifndef REBREW_SCAFFOLD_MQTT_TOKEN_H
#define REBREW_SCAFFOLD_MQTT_TOKEN_H

#include <stdint.h>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <string>

struct MQTTAsync_failureData;
struct MQTTAsync_failureData5;
struct MQTTAsync_successData;
struct MQTTAsync_successData5;

namespace mqtt {
class connect_response;
class iaction_listener;
class iasync_client;
class string_collection;
class subscribe_response;
class unsubscribe_response;
}

// Canonical layout (lib_batch8_mqttpp.cpp token, LIBRARY/RELOC
// there, kind=LIBRARY "paho-mqtt-cpp 1.2" -- library-attribution
// lane owns this spelling, not a first-party TU): vptr +0x00,
// lock_ +0x04 (24B), cond_ +0x20 (48B, 4B align pad at +0x1c:
// condition_variable is 8B-aligned on arm32 libstdc++, so it
// cannot sit at +0x1c; probed with Linaro 4.9.4 -- lock_ ends
// +0x1c, cond_ lands +0x20, type_ still +0x50), type_ +0x50, cli_ +0x54,
// rc_ +0x58, reasonCode_ +0x5c, errMsg_ +0x60, msgId_ +0x64,
// topics_ +0x68, userContext_ +0x70, listener_ +0x74,
// nExpected_ +0x78, complete_ +0x7c. Offsets forced by getters
// (cli_ +0x54, rc_ +0x58, msgId_ +0x64, complete_ +0x7c); interior
// spelled per pinned paho token.h member order. Kept in sync with
// lib_batch8_mqttpp.cpp; TU consolidation (lane-17): do not merge
// token bodies into first-party Qt TUs, and do not confuse with
// disconnect_options (skeletons/disconnect_options.cpp, paho TU,
// no toml rows yet; re-verified 2026-12-15 -- only set_token
// @0x37950c carries a sourceless LIBRARY row, rest rowless).

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e988) & vtable (_ZTV @ 0x0069e990)
// Former spelling `class mqtt::token` at namespace scope did not
// compile ('mqtt' has not been declared); enclosing namespace
// fixes it without changing mangled names (_ZN4mqtt5token...),
// cf. mqtt_server_response.h.
namespace mqtt {
class token {
public:
    // Stock Type tag (subscriber/dispatch values verified:
    // get_connect_response compares type_==0 @0x37d820,
    // get_subscribe_response type_==1 @0x37d9e6,
    // get_unsubscribe_response type_==3 @0x37dbea). Value 2 is
    // the intervening PUBLISH tag in upstream order (ctor
    // overload token(Type,iasync_client&,int) @0x37d3b0 mangles
    // Type; name mangling _ZN4mqtt5token... unchanged by int->
    // Type member spelling).
    enum Type { CONNECT = 0, SUBSCRIBE = 1, PUBLISH = 2, UNSUBSCRIBE = 3 };
    // Five stock ctors (.symtab _ZN4mqtt5tokenC1E... @0x37671c/
    // 0x3767a8 weak, @0x37d25c/@0x37d300/@0x37d3b0 strong); mangled
    // Type/iasync_client return-by-value shared_ptr params.
    token(Type type, iasync_client &cli, const std::string &errMsg);
    token(Type type, iasync_client &cli, const std::string &errMsg, void *ctx, iaction_listener &listener);
    token(Type type, iasync_client &cli, std::shared_ptr<const string_collection> topics);
    token(Type type, iasync_client &cli, std::shared_ptr<const string_collection> topics, void *ctx, iaction_listener &listener);
    token(Type type, iasync_client &cli, int msgId);
    virtual ~token();
    virtual std::shared_ptr<iaction_listener> get_action_callback() const;
    virtual iasync_client *get_client() const;
    virtual int get_message_id() const;
    virtual std::shared_ptr<const string_collection> get_topics() const;
    virtual void *get_user_context() const;
    virtual bool is_complete() const;
    virtual int get_return_code() const;
    virtual void set_action_callback(iaction_listener &cb);
    virtual void set_user_context(void *ctx);
    virtual void wait();
    virtual bool try_wait();
    virtual void wait_for(long timeout);
    connect_response *get_connect_response() const;
    subscribe_response *get_subscribe_response() const;
    unsubscribe_response *get_unsubscribe_response() const;
    void reset();
    void on_failure(MQTTAsync_failureData *rsp);
    void on_failure5(MQTTAsync_failureData5 *rsp);
    void on_success(MQTTAsync_successData *rsp);
    void on_success5(MQTTAsync_successData5 *rsp);
    static void on_failure(void *context, MQTTAsync_failureData *rsp);
    static void on_failure5(void *context, MQTTAsync_failureData5 *rsp);
    static void on_success(void *context, MQTTAsync_successData *rsp);
    static void on_success5(void *context, MQTTAsync_successData5 *rsp);
private:
    mutable std::mutex lock_;              // +0x04 (24B)
    mutable std::condition_variable cond_; // +0x20 (48B; +0x1c is align pad, cond_ is 8B-aligned)
    Type type_;               // +0x50 (token::Type; 0/1/3 dispatches above)
    iasync_client *cli_;    // +0x54
    int rc_;                // +0x58
    int reasonCode_;        // +0x5c
    std::string errMsg_;    // +0x60 (4B pre-dual-ABI string)
    int msgId_;             // +0x64
    std::shared_ptr<const string_collection> topics_; // +0x68 (8B)
    void *userContext_;     // +0x70
    iaction_listener *listener_; // +0x74
    size_t nExpected_;      // +0x78
    bool complete_;         // +0x7c
    // Tail slots connRsp_ +0x80 / subRsp_ +0x84 / unsubRsp_ +0x88
    // (4B unique_ptr each in stock): binary evidence is
    // mqtt_delivery_token.h (token base ends +0x8c; three
    // unique_ptr response members at +0x80/+0x84/+0x88) plus
    // get_connect_response @0x37d810 loading [this,#0x80]
    // (@0x37d86c); sibling getters dispatch on type_ +0x50
    // (0/1/3, @0x37d820/@0x37d9e4/@0x37dbe8). std::unique_ptr<T> is
    // 4B on arm32 libstdc++ (single pointer), so the last member
    // ends at +0x8c -- but token is 8B-aligned (via cond_), so
    // sizeof(token) rounds to 0x90 and delivery_token::msg_ still
    // sits at object +0x8c (shared_ptr ctor places it right after
    // the base extent, get_message @0x375d6c ldr [r1,#0x90]/
    // [r1,#0x8c]); sizeof(token)==0x90 probed with Linaro 4.9.4.
    // Spelled as raw pointers here
    // (same 4B slots, no ownership invention): this header
    // forward-declares the response classes only, so
    // std::unique_ptr<incomplete> members would be ill-formed in
    // includers without complete types; lib_batch8_mqttpp.cpp's
    // local token spelling omits the tail (its getters touch
    // cli_/rc_/msgId_/complete_ only).
    connect_response *connRsp_;       // +0x80
    subscribe_response *subRsp_;      // +0x84
    unsubscribe_response *unsubRsp_;  // +0x88
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00376350: mqtt::token::~token()
    // slot[ 1] @ 0x003763c8: mqtt::token::~token()
    // slot[ 2] @ 0x00375c4c: mqtt::token::get_action_callback() const
    // slot[ 3] @ 0x00375a7c: mqtt::token::get_client() const
    // slot[ 4] @ 0x00375a80: mqtt::token::get_message_id() const
    // slot[ 5] @ 0x00375d2c: mqtt::token::get_topics() const
    // slot[ 6] @ 0x00375cf4: mqtt::token::get_user_context() const
    // slot[ 7] @ 0x00375a84: mqtt::token::is_complete() const
    // slot[ 8] @ 0x00375a8c: mqtt::token::get_return_code() const
    // slot[ 9] @ 0x00375c84: mqtt::token::set_action_callback(mqtt::iaction_listener&)
    // slot[10] @ 0x00375cbc: mqtt::token::set_user_context(void*)
    // slot[11] @ 0x0037d744: mqtt::token::wait()
    // slot[12] @ 0x003760bc: mqtt::token::try_wait()
    // slot[13] @ 0x00376228: mqtt::token::wait_for(long)

    // --- Discovered methods (.symtab) ---
    // 0x00375a7c (4 B) _ZNK4mqtt5token10get_clientEv
    //   mqtt::token::get_client() const;
    // 0x00375a80 (4 B) _ZNK4mqtt5token14get_message_idEv
    //   mqtt::token::get_message_id() const;
    // 0x00375a84 (6 B) _ZNK4mqtt5token11is_completeEv
    //   mqtt::token::is_complete() const;
    // 0x00375a8c (4 B) _ZNK4mqtt5token15get_return_codeEv
    //   mqtt::token::get_return_code() const;
    // 0x00375c4c (56 B) _ZNK4mqtt5token19get_action_callbackEv
    //   mqtt::token::get_action_callback() const;
    // 0x00375c84 (56 B) _ZN4mqtt5token19set_action_callbackERNS_16iaction_listenerE
    //   mqtt::token::set_action_callback(mqtt::iaction_listener&);
    // 0x00375cbc (56 B) _ZN4mqtt5token16set_user_contextEPv
    //   mqtt::token::set_user_context(void*);
    // 0x00375cf4 (56 B) _ZNK4mqtt5token16get_user_contextEv
    //   mqtt::token::get_user_context() const;
    // 0x00375d2c (64 B) _ZNK4mqtt5token10get_topicsEv
    //   mqtt::token::get_topics() const;
    // 0x003760bc (152 B) _ZN4mqtt5token8try_waitEv
    //   mqtt::token::try_wait();
    // 0x00376228 (296 B) _ZN4mqtt5token8wait_forEl
    //   mqtt::token::wait_for(long);
    // 0x00376350 (120 B) _ZN4mqtt5tokenD1Ev
    //   mqtt::token::~token();
    // 0x00376350 (120 B) _ZN4mqtt5tokenD2Ev
    //   mqtt::token::~token();
    // 0x003763c8 (18 B) _ZN4mqtt5tokenD0Ev
    //   mqtt::token::~token();
    // 0x0037671c (140 B) _ZN4mqtt5tokenC1ENS0_4TypeERNS_13iasync_clientERKSs
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0037671c (140 B) _ZN4mqtt5tokenC2ENS0_4TypeERNS_13iasync_clientERKSs
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x003767a8 (148 B) _ZN4mqtt5tokenC2ENS0_4TypeERNS_13iasync_clientERKSsPvRNS_16iaction_listenerE
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, void*, mqtt::iaction_listener&);
    // 0x003767a8 (148 B) _ZN4mqtt5tokenC1ENS0_4TypeERNS_13iasync_clientERKSsPvRNS_16iaction_listenerE
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, void*, mqtt::iaction_listener&);
    // 0x0037d25c (164 B) _ZN4mqtt5tokenC2ENS0_4TypeERNS_13iasync_clientESt10shared_ptrIKNS_17string_collectionEE
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::shared_ptr<mqtt::string_collection const>);
    // 0x0037d25c (164 B) _ZN4mqtt5tokenC1ENS0_4TypeERNS_13iasync_clientESt10shared_ptrIKNS_17string_collectionEE
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::shared_ptr<mqtt::string_collection const>);
    // 0x0037d300 (176 B) _ZN4mqtt5tokenC1ENS0_4TypeERNS_13iasync_clientESt10shared_ptrIKNS_17string_collectionEEPvRNS_16iaction_listenerE
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::shared_ptr<mqtt::string_collection const>, void*, mqtt::iaction_listener&);
    // 0x0037d300 (176 B) _ZN4mqtt5tokenC2ENS0_4TypeERNS_13iasync_clientESt10shared_ptrIKNS_17string_collectionEEPvRNS_16iaction_listenerE
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, std::shared_ptr<mqtt::string_collection const>, void*, mqtt::iaction_listener&);
    // 0x0037d3b0 (112 B) _ZN4mqtt5tokenC2ENS0_4TypeERNS_13iasync_clientEi
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, int);
    // 0x0037d3b0 (112 B) _ZN4mqtt5tokenC1ENS0_4TypeERNS_13iasync_clientEi
    //   mqtt::token::token(mqtt::token::Type, mqtt::iasync_client&, int);
    // 0x0037d420 (92 B) _ZN4mqtt5token5resetEv
    //   mqtt::token::reset();
    // 0x0037d47c (348 B) _ZN4mqtt5token10on_failureEP21MQTTAsync_failureData
    //   mqtt::token::on_failure(MQTTAsync_failureData*);
    // 0x0037d5d8 (8 B) _ZN4mqtt5token10on_failureEPvP21MQTTAsync_failureData
    //   mqtt::token::on_failure(void*, MQTTAsync_failureData*);
    // 0x0037d5e0 (348 B) _ZN4mqtt5token11on_failure5EP22MQTTAsync_failureData5
    //   mqtt::token::on_failure5(MQTTAsync_failureData5*);
    // 0x0037d73c (8 B) _ZN4mqtt5token11on_failure5EPvP22MQTTAsync_failureData5
    //   mqtt::token::on_failure5(void*, MQTTAsync_failureData5*);
    // 0x0037d744 (204 B) _ZN4mqtt5token4waitEv
    //   mqtt::token::wait();
    // 0x0037d810 (456 B) _ZNK4mqtt5token20get_connect_responseEv
    //   mqtt::token::get_connect_response() const;
    // 0x0037d9d8 (516 B) _ZNK4mqtt5token22get_subscribe_responseEv
    //   mqtt::token::get_subscribe_response() const;
    // 0x0037dbdc (528 B) _ZNK4mqtt5token24get_unsubscribe_responseEv
    //   mqtt::token::get_unsubscribe_response() const;
    // 0x0037ddec (600 B) _ZN4mqtt5token10on_successEP21MQTTAsync_successData
    //   mqtt::token::on_success(MQTTAsync_successData*);
    // 0x0037e044 (8 B) _ZN4mqtt5token10on_successEPvP21MQTTAsync_successData
    //   mqtt::token::on_success(void*, MQTTAsync_successData*);
    // 0x0037e04c (932 B) _ZN4mqtt5token11on_success5EP22MQTTAsync_successData5
    //   mqtt::token::on_success5(MQTTAsync_successData5*);
    // 0x0037e3f0 (8 B) _ZN4mqtt5token11on_success5EPvP22MQTTAsync_successData5
    //   mqtt::token::on_success5(void*, MQTTAsync_successData5*);
};
} // namespace mqtt
// Offset-verified pins (fail compile on drift). ILP32-only: LP64
// hosts widen pointers/strings and shift offsets. Private members
// are pinned via public-API-free sizeof/alignof only (cond_
// offset is implied by lock_ end + alignof + type_ offset, all
// checked here without offsetof on private names).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char mqtt_token_assert_mutex[(sizeof(std::mutex) == 24) ? 1 : -1];
typedef char mqtt_token_assert_cond[(sizeof(std::condition_variable) == 48) ? 1 : -1];
typedef char mqtt_token_assert_cond_align[(alignof(std::condition_variable) == 8) ? 1 : -1];
typedef char mqtt_token_assert_size[(sizeof(mqtt::token) == 0x90) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_MQTT_TOKEN_H
