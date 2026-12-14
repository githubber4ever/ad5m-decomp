#ifndef REBREW_SCAFFOLD_MQTT_TOKEN_H
#define REBREW_SCAFFOLD_MQTT_TOKEN_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e988) & vtable (_ZTV @ 0x0069e990)
// Former spelling `class mqtt::token` at namespace scope did not
// compile ('mqtt' has not been declared); enclosing namespace
// fixes it without changing mangled names (_ZN4mqtt5token...),
// cf. mqtt_server_response.h.
namespace mqtt {
class token {
public:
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

#endif // REBREW_SCAFFOLD_MQTT_TOKEN_H
