#ifndef REBREW_SCAFFOLD_MQTTMANAGER_MQTTCALLBACK_H
#define REBREW_SCAFFOLD_MQTTMANAGER_MQTTCALLBACK_H

// Consolidation note (2026-12-14): nested class of MqttManager
// (mqttManager.cpp STT_FILE TU). Its bodies are not one TU here:
// delivery_complete @0x0003d1c8 EXACT and D1/D2 @0x00042ff8 EXACT
// bind in flashforge_ui.cpp, D0 @0x00043004 RELOC in
// ff_batch7_extra.cpp, callback::connected @0x00042fdc EXACT in
// lib_batch8_mqttpp.cpp (toml kind=LIBRARY note "paho-mqtt-cpp
// 1.2"; re-verified lane-27, byte matching unaffected);
// connection_lost @0x00042a1c (468 B) and
// message_arrived @0x00042bf0 (592 B) have no source binding yet
// (firstparty-matching lane, mqttManager.cpp TU). Do not merge
// the -O3 -fPIC paho-mqtt-cpp base (mqtt::callback) with the
// -O2 Qt MqttManager TU; header stays scaffold-only.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0039842c, 12B OBJECT GLOBAL sec15 .rodata) & vtable (_ZTV @ 0x00398320, 32B OBJECT GLOBAL sec15 .rodata: 6 slots, no secondary group)
#include <memory>
#include <string>

// Project-default -O2 rows compile without -std=gnu++11, where
// Linaro 4.9.4 <memory> has no std::shared_ptr; canonical TUs
// (flashforge_ui.cpp, ff_batch7_extra.cpp) spell a minimal stub
// whose mangling matches firmwareExe ESt10shared_ptr... symbols.
// Guarded so -std=gnu++11 includers keep the real template.
#if __cplusplus < 201103L
namespace std {
template <typename T> class shared_ptr {
public:
    T *ptr;
};
} // namespace std
#endif

namespace mqtt {
class message;
class delivery_token;
class callback {
public:
    // Inline-empty per ff_batch7_extra.cpp canonical base (original
    // weak stubs are 2B bx lr; non-inline decls make D1/D0
    // non-trivial 32B vs stock 2B/12B). message_arrived/
    // delivery_complete by value per .symtab (ESt10shared_ptr...).
    virtual ~callback() {}
    virtual void connected(const std::string &) {}
    virtual void connection_lost(const std::string &) {}
    virtual void message_arrived(std::shared_ptr<const message>) {}
    virtual void delivery_complete(std::shared_ptr<delivery_token>) {}
};
} // namespace mqtt

class MqttManager {
public:
    // _ZTIN11MqttManager12MqttCallbackE @0x39842c base
    // _ZTIN4mqtt8callbackE @0x398180; _ZTV @0x398320 slots
    // D1/D0/connected(base,inherited)/connection_lost/
    // message_arrived/delivery_complete. No derived members:
    // vptr-only (sizeof 4B on ARM32), per flashforge_ui.cpp /
    // ff_batch7_extra.cpp canonical MqttCallback spellings.
    class MqttCallback : public mqtt::callback {
    public:
        void connection_lost(const std::string &cause);
        void message_arrived(std::shared_ptr<const mqtt::message> msg);
        void delivery_complete(std::shared_ptr<mqtt::delivery_token> tok);
        virtual ~MqttCallback();
    };
};
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00042ff8: MqttManager::MqttCallback::~MqttCallback()
    // slot[ 1] @ 0x00043004: MqttManager::MqttCallback::~MqttCallback()
    // slot[ 2] @ 0x00042fdc: mqtt::callback::connected(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)
    // slot[ 3] @ 0x00042a1c: MqttManager::MqttCallback::connection_lost(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)
    // slot[ 4] @ 0x00042bf0: MqttManager::MqttCallback::message_arrived(std::shared_ptr<mqtt::message const>)
    // slot[ 5] @ 0x0003d1c8: MqttManager::MqttCallback::delivery_complete(std::shared_ptr<mqtt::delivery_token>)

    // --- Discovered methods (.symtab) ---
    // 0x0003d1c8 (2 B) _ZN11MqttManager12MqttCallback17delivery_completeESt10shared_ptrIN4mqtt14delivery_tokenEE
    //   MqttManager::MqttCallback::delivery_complete(std::shared_ptr<mqtt::delivery_token>);
    // 0x00042a1c (468 B) _ZN11MqttManager12MqttCallback15connection_lostERKSs
    //   MqttManager::MqttCallback::connection_lost(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00042bf0 (592 B) _ZN11MqttManager12MqttCallback15message_arrivedESt10shared_ptrIKN4mqtt7messageEE
    //   MqttManager::MqttCallback::message_arrived(std::shared_ptr<mqtt::message const>);
    // 0x00042ff8 (2 B) _ZN11MqttManager12MqttCallbackD2Ev
    //   MqttManager::MqttCallback::~MqttCallback();
    // 0x00042ff8 (2 B) _ZN11MqttManager12MqttCallbackD1Ev
    //   MqttManager::MqttCallback::~MqttCallback();
    // 0x00043004 (12 B) _ZN11MqttManager12MqttCallbackD0Ev
    //   MqttManager::MqttCallback::~MqttCallback();
    // (record-only listing; canonical class above)

// Offset pin (fail compile on drift; emit no code): vptr-only
// derived (no members) per _ZTV @0x398320 / flashforge_ui.cpp.
typedef char mqttcallback_assert_size[(sizeof(MqttManager::MqttCallback) == 4) ? 1 : -1];
typedef char mqttcallback_assert_base_size[(sizeof(mqtt::callback) == 4) ? 1 : -1];

#endif // REBREW_SCAFFOLD_MQTTMANAGER_MQTTCALLBACK_H
