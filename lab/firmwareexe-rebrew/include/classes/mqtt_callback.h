#ifndef REBREW_SCAFFOLD_MQTT_CALLBACK_H
#define REBREW_SCAFFOLD_MQTT_CALLBACK_H

#include <memory>
#include <string>

// Canonical shared header (consolidated 2026-12-14, firmwareexe-qt-and-types
// lane): replaces the ad-hoc per-TU decls in lib_batch8_mqttpp.cpp,
// lib_batch9_mqttpp.cpp, flashforge_ui.cpp and ff_batch7_extra.cpp
// (each spelling a subset). Declarations below are the union of the
// .symtab inventory; including this header defines nothing, so it is
// codegen-neutral for existing EXACT/RELOC rows (verified: full
// rebrew test --all --no-promote).
// Corrected: no _ZTVN4mqtt8callbackE symbol in firmwareExe .symtab (base
// vtable is WEAK/undefined, key function inline). _ZTIN4mqtt8callbackE
// @0x00398180, 8B OBJECT WEAK .rodata (__class_type_info: vptr, name
// _ZTSN4mqtt8callbackE @0x00398188, 17B "N4mqtt8callback"; classes-rtti.json
// leaf_or_root, vtable VA 0/size 0). Only the
// derived MqttManager::MqttCallback emits a vtable:
// _ZTVN11MqttManager12MqttCallbackE @0x00398320, 32B OBJECT GLOBAL
// .rodata, function slots (Thumb|1): [0]=D1/D2 @0x00042ff9,
// [1]=D0 @0x00043005, [2]=mqtt::callback::connected @0x00042fdd
// (base no-op, not overridden), [3]=connection_lost @0x00042a1d,
// [4]=message_arrived @0x00042bf1, [5]=delivery_complete
// @0x0003d1c9 (header words [0]=0, [1]=RTTI @0x0039842c precede slots).
// Do not fabricate 0x0 vtable for mqtt::callback itself.
// Layout: polymorphic root, no data members in any TU (derived
// MqttCallback stores only its vptr + inherited slots); sizeof == 4
// (vptr +0x00). Method spellings per lib_batch8_mqttpp.cpp:93-99
// canonical decls and .symtab mangling below.
namespace mqtt {

class message;
class delivery_token;

class callback {
public:
    virtual ~callback();
    virtual void connected(const std::string &cause);
    virtual void connection_lost(const std::string &cause);
    virtual void message_arrived(std::shared_ptr<const message> msg);
    virtual void delivery_complete(std::shared_ptr<delivery_token> tok);

    // --- Discovered methods (.symtab) ---
    // 0x00042fd8 (2 B) _ZN4mqtt8callbackD1Ev
    //   mqtt::callback::~callback();
    // 0x00042fd8 (2 B) _ZN4mqtt8callbackD2Ev
    //   mqtt::callback::~callback();
    // 0x00042fdc (2 B) _ZN4mqtt8callback9connectedERKSs
    //   mqtt::callback::connected(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00042fe0 (2 B) _ZN4mqtt8callback15connection_lostERKSs
    //   mqtt::callback::connection_lost(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00042fe4 (2 B) _ZN4mqtt8callback15message_arrivedESt10shared_ptrIKNS_7messageEE
    //   mqtt::callback::message_arrived(std::shared_ptr<mqtt::message const>);
    // 0x00042fe8 (2 B) _ZN4mqtt8callback17delivery_completeESt10shared_ptrINS_14delivery_tokenEE
    //   mqtt::callback::delivery_complete(std::shared_ptr<mqtt::delivery_token>);
    // 0x00043010 (12 B) _ZN4mqtt8callbackD0Ev
    //   mqtt::callback::~callback();
};

typedef char mqtt_callback_size_4[sizeof(callback) == 4 ? 1 : -1];

} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_CALLBACK_H
