#ifndef REBREW_SCAFFOLD_MQTT_ASYNC_CLIENT_H
#define REBREW_SCAFFOLD_MQTT_ASYNC_CLIENT_H

#include "mqtt_iasync_client.h"
#include <string>
#include <vector>
#include <memory>
#include <functional>

struct MQTTAsync_connectData;
struct MQTTAsync_message;
struct MQTTProperties;
struct MQTTReasonCodes;

// Auto-scaffolded from ELF RTTI (_ZTIN4mqtt12async_clientE @ 0x0069e788,
// 24B .data.rel.ro sec22, __si_class_type_info virt-base variant) &
// vtable (_ZTVN4mqtt12async_clientE @ 0x0069e7a8, 332B sec22): virtual
// base mqtt::iasync_client at offset -164 (0xa4, _ZTVN4mqtt13iasync_clientE
// @0x0069e680 164B). Qualified-id class-head (`class mqtt::async_client`)
// is ill-formed C++; namespace form below names the same class.
namespace mqtt {
class token;
class delivery_token;
class message;
class callback;
class connect_options;
class disconnect_options;
class subscribe_options;
class properties;
class string_collection;
class iaction_listener;
class create_options;
class iclient_persistence;
class connect_data;
enum ReasonCode : int;
template <typename T> class buffer_ref;
// Base mqtt::iasync_client defined in mqtt_iasync_client.h (sibling
// scaffold, _ZTVN4mqtt13iasync_clientE @0x0069e680 164B), included
// above so this header is self-contained standalone (cf.
// mqtt_subscribe_response.h including mqtt_server_response.h);
// formerly the includer had to provide the complete base first.
class async_client : virtual public iasync_client /* -0xa4 (164B) */ {
public:
    // Virtual spine verified against stock _ZTVN4mqtt12async_clientE
    // primary subtable @0x69e84c (332B total, readelf -sW firmwareExe):
    // slot0 remove_token(token*) precedes D1/D0 (slots 1/2), then
    // connect/reconnect/disconnect/get_*/is_connected/publish/
    // set_callback/disable_callbacks/subscribe/unsubscribe/
    // start/stop_consuming/consume/try_consume (slots 3..38), then
    // async-only add_token x2 + remove_token(shared_ptr<token>) at
    // slots 39..41. Declared here (not inherited) because the
    // iasync_client scaffold header declares no virtuals; any TU
    // including this header previously emitted a 0-slot vtable for
    // async_client, so virtual calls through it took wrong offsets.
    // Signatures are the demangled _ZTV slot targets (paho 1.2).
    virtual void remove_token(token *);
    virtual ~async_client();
    virtual void connect();
    virtual void connect(connect_options);
    virtual void connect(connect_options, void *, iaction_listener &);
    virtual void connect(void *, iaction_listener &);
    virtual void reconnect();
    virtual void disconnect();
    virtual void disconnect(disconnect_options);
    virtual void disconnect(int);
    virtual void disconnect(int, void *, iaction_listener &);
    virtual void disconnect(void *, iaction_listener &);
    virtual token *get_pending_delivery_token(int) const;
    virtual std::vector<delivery_token> get_pending_delivery_tokens() const;
    // Stock vtable slot 15 is get_client_id (@0x375b28), slot 16 is
    // get_server_uri (@0x375af8); declaration order must match so
    // virtual dispatch through async_client calls the right body.
    virtual std::string get_client_id() const;
    virtual std::string get_server_uri() const;
    virtual bool is_connected() const;
    virtual void publish(buffer_ref<char>, const void *, unsigned int, int, bool);
    virtual void publish(buffer_ref<char>, const void *, unsigned int);
    virtual void publish(buffer_ref<char>, const void *, unsigned int, int, bool, void *, iaction_listener &);
    virtual void publish(buffer_ref<char>, buffer_ref<char>, int, bool);
    virtual void publish(buffer_ref<char>, buffer_ref<char>);
    virtual void publish(std::shared_ptr<const message>);
    virtual void publish(std::shared_ptr<const message>, void *, iaction_listener &);
    virtual void set_callback(callback &);
    virtual void disable_callbacks();
    virtual void subscribe(const std::string &, int, const subscribe_options &, const properties &);
    virtual void subscribe(const std::string &, int, void *, iaction_listener &, const subscribe_options &, const properties &);
    // Stock slots 29/30 take the options by const-ref
    // (RKSt6vector<subscribe_options>), not shared_ptr; see the
    // mangled names in the VA list below (@0x374004 / @0x373b70).
    virtual void subscribe(std::shared_ptr<const string_collection>, const std::vector<int> &, const std::vector<subscribe_options> &, const properties &);
    virtual void subscribe(std::shared_ptr<const string_collection>, const std::vector<int> &, void *, iaction_listener &, const std::vector<subscribe_options> &, const properties &);
    virtual void unsubscribe(const std::string &, const properties &);
    virtual void unsubscribe(std::shared_ptr<const string_collection>, const properties &);
    virtual void unsubscribe(std::shared_ptr<const string_collection>, void *, iaction_listener &, const properties &);
    virtual void unsubscribe(const std::string &, void *, iaction_listener &, const properties &);
    virtual void start_consuming();
    virtual void stop_consuming();
    virtual void consume_message();
    virtual void try_consume_message(std::shared_ptr<const message> *);
    virtual void add_token(std::shared_ptr<token>);
    virtual void add_token(std::shared_ptr<delivery_token>);
    virtual void remove_token(std::shared_ptr<token>);
    // Constructors (.symtab, decl-only; bodies in paho TU):
    // _ZN4mqtt12async_clientC1ERKSsS2_iS2_ @0x3749f0,
    // _ZN4mqtt12async_clientC1ERKSsS2_S2_ @0x374b78,
    // _ZN4mqtt12async_clientC1ERKSsS2_RKNS_14create_optionsES2_ @0x374d18,
    // _ZN4mqtt12async_clientC1ERKSsS2_RKNS_14create_optionsEPNS_19iclient_persistenceE @0x3750fc,
    // _ZN4mqtt12async_clientC1ERKSsS2_iPNS_19iclient_persistenceE @0x375308,
    // _ZN4mqtt12async_clientC1ERKSsS2_PNS_19iclient_persistenceE @0x375338.
    async_client(const std::string &, const std::string &, int, const std::string &);
    async_client(const std::string &, const std::string &, const std::string &);
    async_client(const std::string &, const std::string &, const create_options &, const std::string &);
    async_client(const std::string &, const std::string &, const create_options &, iclient_persistence *);
    async_client(const std::string &, const std::string &, int, iclient_persistence *);
    async_client(const std::string &, const std::string &, iclient_persistence *);
    // Non-virtual handler setters (decl-only, not vtable slots):
    // set_message_callback @0x371b94, set_connection_lost_handler
    // @0x371c50, set_connected_handler @0x371d08,
    // set_update_connection_handler @0x371dc0,
    // set_disconnected_handler @0x371e78.
    void set_message_callback(std::function<void(std::shared_ptr<const message>)>);
    void set_connection_lost_handler(std::function<void(const std::string &)>);
    void set_connected_handler(std::function<void(const std::string &)>);
    void set_update_connection_handler(std::function<bool(connect_data &)>);
    void set_disconnected_handler(std::function<void(const properties &, ReasonCode)>);
    // Non-virtual C callbacks (decl-only): on_connected @0x372184,
    // on_connection_lost @0x3755c8, on_disconnected @0x375668,
    // on_message_arrived @0x3756d8, on_update_connection @0x372710.
    void on_connected(void *, char *);
    void on_connection_lost(void *, char *);
    void on_disconnected(void *, MQTTProperties *, MQTTReasonCodes);
    void on_message_arrived(void *, char *, int, MQTTAsync_message *);
    void on_update_connection(void *, MQTTAsync_connectData *);
    // --- Discovered methods (.symtab) ---
    // LIBRARY audit 2026-12-15: 105 discovered VAs below; only 28
    // carry LIBRARY rows in rebrew-functions.toml (24 sourceless
    // `paho-mqtt-cpp 1.2.0` + 4 bound in lib_batch8_mqttpp.cpp as
    // `paho-mqtt-cpp 1.2`); the other 77 (incl. disconnect
    // @0x00043388, add_token @0x00372184) have no toml row yet --
    // paho-mqtt-cpp 1.2.0 LIBRARY pending toml-owner match-lib
    // --apply, never first-party FUNCTION. Decl-only here.
    // 0x0004303c (16 B) _ZNK4mqtt12async_client12is_connectedEv
    //   mqtt::async_client::is_connected() const;
    // 0x0004304c (24 B) _ZTv0_n76_NK4mqtt12async_client12is_connectedEv
    //   virtual thunk to mqtt::async_client::is_connected() const;
    // 0x00043388 (166 B) _ZN4mqtt12async_client10disconnectEv
    //   mqtt::async_client::disconnect();
    // 0x00043430 (182 B) _ZTv0_n40_N4mqtt12async_client10disconnectEv
    //   virtual thunk to mqtt::async_client::disconnect();
    // 0x00371adc (4 B) _ZZN4mqtt12async_client17disable_callbacksEvENUlPvPciP17MQTTAsync_messageE_4_FUNES1_S2_iS4_
    //   mqtt::async_client::disable_callbacks()::{lambda(void*, char*, int, MQTTAsync_message*)#1}::_FUN(void*, char*, int, MQTTAsync_message*);
    // 0x00371b30 (88 B) _ZN4mqtt12async_client17disable_callbacksEv
    //   mqtt::async_client::disable_callbacks();
    // 0x00371b88 (10 B) _ZTv0_n112_N4mqtt12async_client17disable_callbacksEv
    //   virtual thunk to mqtt::async_client::disable_callbacks();
    // 0x00371b94 (188 B) _ZN4mqtt12async_client20set_message_callbackESt8functionIFvSt10shared_ptrIKNS_7messageEEEE
    //   mqtt::async_client::set_message_callback(std::function<void (std::shared_ptr<mqtt::message const>)>);
    // 0x00371c50 (184 B) _ZN4mqtt12async_client27set_connection_lost_handlerESt8functionIFvRKSsEE
    //   mqtt::async_client::set_connection_lost_handler(std::function<void (std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)>);
    // 0x00371d08 (184 B) _ZN4mqtt12async_client21set_connected_handlerESt8functionIFvRKSsEE
    //   mqtt::async_client::set_connected_handler(std::function<void (std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)>);
    // 0x00371dc0 (184 B) _ZN4mqtt12async_client29set_update_connection_handlerESt8functionIFbRNS_12connect_dataEEE
    //   mqtt::async_client::set_update_connection_handler(std::function<bool (mqtt::connect_data&)>);
    // 0x00371e78 (184 B) _ZN4mqtt12async_client24set_disconnected_handlerESt8functionIFvRKNS_10propertiesENS_10ReasonCodeEEE
    //   mqtt::async_client::set_disconnected_handler(std::function<void (mqtt::properties const&, mqtt::ReasonCode)>);
    // 0x00371f30 (188 B) _ZN4mqtt12async_client9add_tokenESt10shared_ptrINS_5tokenEE
    //   mqtt::async_client::add_token(std::shared_ptr<mqtt::token>);
    // 0x00371fec (188 B) _ZN4mqtt12async_client9add_tokenESt10shared_ptrINS_14delivery_tokenEE
    //   mqtt::async_client::add_token(std::shared_ptr<mqtt::delivery_token>);
    // 0x003720a8 (208 B) _ZN4mqtt12async_client12set_callbackERNS_8callbackE
    //   mqtt::async_client::set_callback(mqtt::callback&);
    // 0x00372178 (10 B) _ZTv0_n108_N4mqtt12async_client12set_callbackERNS_8callbackE
    //   virtual thunk to mqtt::async_client::set_callback(mqtt::callback&);
    // 0x00372184 (204 B) _ZN4mqtt12async_client12on_connectedEPvPc
    //   mqtt::async_client::on_connected(void*, char*);
    // 0x00372250 (292 B) _ZN4mqtt12async_client7publishENS_10buffer_refIcEES2_ib
    //   mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>, int, bool);
    // 0x00372374 (34 B) _ZTv0_n92_N4mqtt12async_client7publishENS_10buffer_refIcEES2_ib
    //   virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>, int, bool);
    // 0x00372398 (248 B) _ZN4mqtt12async_client7publishENS_10buffer_refIcEEPKvjib
    //   mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool);
    // 0x00372490 (38 B) _ZTv0_n80_N4mqtt12async_client7publishENS_10buffer_refIcEEPKvjib
    //   virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool);
    // 0x003724b8 (256 B) _ZN4mqtt12async_client7publishENS_10buffer_refIcEEPKvjibPvRNS_16iaction_listenerE
    //   mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool, void*, mqtt::iaction_listener&);
    // 0x003725b8 (46 B) _ZTv0_n88_N4mqtt12async_client7publishENS_10buffer_refIcEEPKvjibPvRNS_16iaction_listenerE
    //   virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool, void*, mqtt::iaction_listener&);
    // 0x003725e8 (52 B) _ZN4mqtt12async_client7connectEv
    //   mqtt::async_client::connect();
    // 0x0037261c (20 B) _ZTv0_n20_N4mqtt12async_client7connectEv
    //   virtual thunk to mqtt::async_client::connect();
    // 0x00372630 (204 B) _ZNK4mqtt12async_client26get_pending_delivery_tokenEi
    //   mqtt::async_client::get_pending_delivery_token(int) const;
    // 0x003726fc (20 B) _ZTv0_n60_NK4mqtt12async_client26get_pending_delivery_tokenEi
    //   virtual thunk to mqtt::async_client::get_pending_delivery_token(int) const;
    // 0x00372710 (364 B) _ZN4mqtt12async_client20on_update_connectionEPvP21MQTTAsync_connectData
    //   mqtt::async_client::on_update_connection(void*, MQTTAsync_connectData*);
    // 0x0037287c (460 B) _ZN4mqtt12async_client9reconnectEv
    //   mqtt::async_client::reconnect();
    // 0x00372a48 (20 B) _ZTv0_n36_N4mqtt12async_client9reconnectEv
    //   virtual thunk to mqtt::async_client::reconnect();
    // 0x00372a5c (448 B) _ZN4mqtt12async_client7connectENS_15connect_optionsE
    //   mqtt::async_client::connect(mqtt::connect_options);
    // 0x00372c1c (20 B) _ZTv0_n24_N4mqtt12async_client7connectENS_15connect_optionsE
    //   virtual thunk to mqtt::async_client::connect(mqtt::connect_options);
    // 0x00372c30 (300 B) _ZN4mqtt12async_client10disconnectENS_18disconnect_optionsE
    //   mqtt::async_client::disconnect(mqtt::disconnect_options);
    // 0x00372d5c (20 B) _ZTv0_n44_N4mqtt12async_client10disconnectENS_18disconnect_optionsE
    //   virtual thunk to mqtt::async_client::disconnect(mqtt::disconnect_options);
    // 0x00372d70 (484 B) _ZN4mqtt12async_client7connectENS_15connect_optionsEPvRNS_16iaction_listenerE
    //   mqtt::async_client::connect(mqtt::connect_options, void*, mqtt::iaction_listener&);
    // 0x00372f54 (28 B) _ZTv0_n28_N4mqtt12async_client7connectENS_15connect_optionsEPvRNS_16iaction_listenerE
    //   virtual thunk to mqtt::async_client::connect(mqtt::connect_options, void*, mqtt::iaction_listener&);
    // 0x00372f70 (396 B) _ZN4mqtt12async_client10disconnectEiPvRNS_16iaction_listenerE
    //   mqtt::async_client::disconnect(int, void*, mqtt::iaction_listener&);
    // 0x003730fc (28 B) _ZTv0_n52_N4mqtt12async_client10disconnectEiPvRNS_16iaction_listenerE
    //   virtual thunk to mqtt::async_client::disconnect(int, void*, mqtt::iaction_listener&);
    // 0x00373118 (388 B) _ZN4mqtt12async_client9subscribeERKSsiRKNS_17subscribe_optionsERKNS_10propertiesE
    //   mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, mqtt::subscribe_options const&, mqtt::properties const&);
    // 0x0037329c (32 B) _ZTv0_n116_N4mqtt12async_client9subscribeERKSsiRKNS_17subscribe_optionsERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, mqtt::subscribe_options const&, mqtt::properties const&);
    // 0x003732bc (380 B) _ZN4mqtt12async_client11unsubscribeERKSsRKNS_10propertiesE
    //   mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::properties const&);
    // 0x00373438 (20 B) _ZTv0_n132_N4mqtt12async_client11unsubscribeERKSsRKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::properties const&);
    // 0x0037344c (400 B) _ZN4mqtt12async_client9subscribeERKSsiPvRNS_16iaction_listenerERKNS_17subscribe_optionsERKNS_10propertiesE
    //   mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, void*, mqtt::iaction_listener&, mqtt::subscribe_options const&, mqtt::properties const&);
    // 0x003735dc (44 B) _ZTv0_n120_N4mqtt12async_client9subscribeERKSsiPvRNS_16iaction_listenerERKNS_17subscribe_optionsERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, void*, mqtt::iaction_listener&, mqtt::subscribe_options const&, mqtt::properties const&);
    // 0x00373608 (392 B) _ZN4mqtt12async_client11unsubscribeERKSsPvRNS_16iaction_listenerERKNS_10propertiesE
    //   mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, void*, mqtt::iaction_listener&, mqtt::properties const&);
    // 0x00373790 (32 B) _ZTv0_n144_N4mqtt12async_client11unsubscribeERKSsPvRNS_16iaction_listenerERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, void*, mqtt::iaction_listener&, mqtt::properties const&);
    // 0x003737b0 (424 B) _ZN4mqtt12async_client12remove_tokenEPNS_5tokenE
    //   mqtt::async_client::remove_token(mqtt::token*);
    // 0x00373958 (10 B) _ZTv0_n12_N4mqtt12async_client12remove_tokenEPNS_5tokenE
    //   virtual thunk to mqtt::async_client::remove_token(mqtt::token*);
    // 0x00373964 (492 B) _ZN4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEEPvRNS_16iaction_listenerERKNS_10propertiesE
    //   mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, void*, mqtt::iaction_listener&, mqtt::properties const&);
    // 0x00373b50 (32 B) _ZTv0_n140_N4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEEPvRNS_16iaction_listenerERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, void*, mqtt::iaction_listener&, mqtt::properties const&);
    // 0x00373b70 (632 B) _ZN4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEEPvRNS_16iaction_listenerERKS5_INS_17subscribe_optionsESaISD_EERKNS_10propertiesE
    //   mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, void*, mqtt::iaction_listener&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&);
    // 0x00373de8 (44 B) _ZTv0_n128_N4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEEPvRNS_16iaction_listenerERKS5_INS_17subscribe_optionsESaISD_EERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, void*, mqtt::iaction_listener&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&);
    // 0x00373e14 (476 B) _ZN4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEERKNS_10propertiesE
    //   mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, mqtt::properties const&);
    // 0x00373ff0 (20 B) _ZTv0_n136_N4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, mqtt::properties const&);
    // 0x00374004 (624 B) _ZN4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEERKS5_INS_17subscribe_optionsESaISA_EERKNS_10propertiesE
    //   mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&);
    // 0x00374274 (32 B) _ZTv0_n124_N4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEERKS5_INS_17subscribe_optionsESaISA_EERKNS_10propertiesE
    //   virtual thunk to mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&);
    // 0x00374294 (512 B) _ZN4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEE
    //   mqtt::async_client::publish(std::shared_ptr<mqtt::message const>);
    // 0x00374494 (20 B) _ZTv0_n100_N4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEE
    //   virtual thunk to mqtt::async_client::publish(std::shared_ptr<mqtt::message const>);
    // 0x003744a8 (524 B) _ZN4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEEPvRNS_16iaction_listenerE
    //   mqtt::async_client::publish(std::shared_ptr<mqtt::message const>, void*, mqtt::iaction_listener&);
    // 0x003746b4 (28 B) _ZTv0_n104_N4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEEPvRNS_16iaction_listenerE
    //   virtual thunk to mqtt::async_client::publish(std::shared_ptr<mqtt::message const>, void*, mqtt::iaction_listener&);
    // 0x003746d0 (352 B) _ZNK4mqtt12async_client27get_pending_delivery_tokensEv
    //   mqtt::async_client::get_pending_delivery_tokens() const;
    // 0x00374830 (20 B) _ZTv0_n64_NK4mqtt12async_client27get_pending_delivery_tokensEv
    //   virtual thunk to mqtt::async_client::get_pending_delivery_tokens() const;
    // 0x00374844 (404 B) _ZN4mqtt12async_clientC2ERKSsS2_iS2_
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x003749d8 (24 B) _ZN4mqtt12async_clientC2ERKSsS2_S2_
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x003749f0 (392 B) _ZN4mqtt12async_clientC1ERKSsS2_iS2_
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00374b78 (20 B) _ZN4mqtt12async_clientC1ERKSsS2_S2_
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00374b8c (396 B) _ZN4mqtt12async_clientC2ERKSsS2_RKNS_14create_optionsES2_
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00374d18 (388 B) _ZN4mqtt12async_clientC1ERKSsS2_RKNS_14create_optionsES2_
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00374e9c (532 B) _ZN4mqtt12async_clientC2ERKSsS2_RKNS_14create_optionsEPNS_19iclient_persistenceE
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, mqtt::iclient_persistence*);
    // 0x003750b0 (52 B) _ZN4mqtt12async_clientC2ERKSsS2_iPNS_19iclient_persistenceE
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, mqtt::iclient_persistence*);
    // 0x003750e4 (24 B) _ZN4mqtt12async_clientC2ERKSsS2_PNS_19iclient_persistenceE
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::iclient_persistence*);
    // 0x003750fc (524 B) _ZN4mqtt12async_clientC1ERKSsS2_RKNS_14create_optionsEPNS_19iclient_persistenceE
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, mqtt::iclient_persistence*);
    // 0x00375308 (48 B) _ZN4mqtt12async_clientC1ERKSsS2_iPNS_19iclient_persistenceE
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, mqtt::iclient_persistence*);
    // 0x00375338 (20 B) _ZN4mqtt12async_clientC1ERKSsS2_PNS_19iclient_persistenceE
    //   mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::iclient_persistence*);
    // 0x0037534c (90 B) _ZN4mqtt12async_client14stop_consumingEv
    //   mqtt::async_client::stop_consuming();
    // 0x003753a8 (10 B) _ZTv0_n152_N4mqtt12async_client14stop_consumingEv
    //   virtual thunk to mqtt::async_client::stop_consuming();
    // 0x003753b4 (236 B) _ZN4mqtt12async_clientD1Ev
    //   mqtt::async_client::~async_client();
    // 0x003754a0 (10 B) _ZTv0_n16_N4mqtt12async_clientD1Ev
    //   virtual thunk to mqtt::async_client::~async_client();
    // 0x003754ac (18 B) _ZN4mqtt12async_clientD0Ev
    //   mqtt::async_client::~async_client();
    // 0x003754c0 (26 B) _ZTv0_n16_N4mqtt12async_clientD0Ev
    //   virtual thunk to mqtt::async_client::~async_client();
    // 0x003754dc (236 B) _ZN4mqtt12async_clientD2Ev
    //   mqtt::async_client::~async_client();
    // 0x003755c8 (160 B) _ZN4mqtt12async_client18on_connection_lostEPvPc
    //   mqtt::async_client::on_connection_lost(void*, char*);
    // 0x00375668 (110 B) _ZN4mqtt12async_client15on_disconnectedEPvP14MQTTProperties15MQTTReasonCodes
    //   mqtt::async_client::on_disconnected(void*, MQTTProperties*, MQTTReasonCodes);
    // 0x003756d8 (496 B) _ZN4mqtt12async_client18on_message_arrivedEPvPciP17MQTTAsync_message
    //   mqtt::async_client::on_message_arrived(void*, char*, int, MQTTAsync_message*);
    // 0x003758c8 (424 B) _ZN4mqtt12async_client15start_consumingEv
    //   mqtt::async_client::start_consuming();
    // 0x00375a70 (10 B) _ZTv0_n148_N4mqtt12async_client15start_consumingEv
    //   virtual thunk to mqtt::async_client::start_consuming();
    // 0x00375a90 (8 B) _ZN4mqtt12async_client12remove_tokenESt10shared_ptrINS_5tokenEE
    //   mqtt::async_client::remove_token(std::shared_ptr<mqtt::token>);
    // 0x00375a98 (24 B) _ZN4mqtt12async_client10disconnectEPvRNS_16iaction_listenerE
    //   mqtt::async_client::disconnect(void*, mqtt::iaction_listener&);
    // 0x00375ab0 (44 B) _ZTv0_n56_N4mqtt12async_client10disconnectEPvRNS_16iaction_listenerE
    //   virtual thunk to mqtt::async_client::disconnect(void*, mqtt::iaction_listener&);
    // 0x00375af8 (14 B) _ZNK4mqtt12async_client14get_server_uriEv
    //   mqtt::async_client::get_server_uri() const;
    // 0x00375b08 (32 B) _ZTv0_n72_NK4mqtt12async_client14get_server_uriEv
    //   virtual thunk to mqtt::async_client::get_server_uri() const;
    // 0x00375b28 (14 B) _ZNK4mqtt12async_client13get_client_idEv
    //   mqtt::async_client::get_client_id() const;
    // 0x00375b38 (32 B) _ZTv0_n68_NK4mqtt12async_client13get_client_idEv
    //   virtual thunk to mqtt::async_client::get_client_id() const;
    // 0x00376408 (124 B) _ZN4mqtt12async_client7publishENS_10buffer_refIcEES2_
    //   mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>);
    // 0x00376484 (148 B) _ZTv0_n96_N4mqtt12async_client7publishENS_10buffer_refIcEES2_
    //   virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>);
    // 0x00376518 (96 B) _ZN4mqtt12async_client7publishENS_10buffer_refIcEEPKvj
    //   mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int);
    // 0x00376578 (120 B) _ZTv0_n84_N4mqtt12async_client7publishENS_10buffer_refIcEEPKvj
    //   virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int);
    // 0x003766e4 (16 B) _ZN4mqtt12async_client15consume_messageEv
    //   mqtt::async_client::consume_message();
    // 0x003766f4 (38 B) _ZTv0_n156_N4mqtt12async_client15consume_messageEv
    //   virtual thunk to mqtt::async_client::consume_message();
    // 0x00376870 (68 B) _ZN4mqtt12async_client10disconnectEi
    //   mqtt::async_client::disconnect(int);
    // 0x003768b4 (86 B) _ZTv0_n48_N4mqtt12async_client10disconnectEi
    //   virtual thunk to mqtt::async_client::disconnect(int);
    // 0x00376a18 (8 B) _ZN4mqtt12async_client19try_consume_messageEPSt10shared_ptrIKNS_7messageEE
    //   mqtt::async_client::try_consume_message(std::shared_ptr<mqtt::message const>*);
    // 0x00376a20 (16 B) _ZTv0_n160_N4mqtt12async_client19try_consume_messageEPSt10shared_ptrIKNS_7messageEE
    //   virtual thunk to mqtt::async_client::try_consume_message(std::shared_ptr<mqtt::message const>*);
    // 0x00376a30 (66 B) _ZN4mqtt12async_client7connectEPvRNS_16iaction_listenerE
    //   mqtt::async_client::connect(void*, mqtt::iaction_listener&);
    // 0x00376a74 (20 B) _ZTv0_n32_N4mqtt12async_client7connectEPvRNS_16iaction_listenerE
    //   virtual thunk to mqtt::async_client::connect(void*, mqtt::iaction_listener&);
};
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_ASYNC_CLIENT_H
