#ifndef REBREW_SCAFFOLD_MQTT_CALLBACK_H
#define REBREW_SCAFFOLD_MQTT_CALLBACK_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x00398180) & vtable (_ZTV @ 0x00000000)
// Corrected: no _ZTVN4mqtt8callbackE symbol in firmwareExe .symtab (base
// vtable is WEAK/undefined, key function inline). _ZTIN4mqtt8callbackE
// @0x00398180, 8B OBJECT WEAK .rodata (__class_type_info: vptr, name
// _ZTSN4mqtt8callbackE @0x00398188, 17B "N4mqtt8callback"). Only the
// derived MqttManager::MqttCallback emits a vtable:
// _ZTVN11MqttManager12MqttCallbackE @0x00398320, 32B OBJECT GLOBAL
// .rodata, slots (Thumb|1): [0]=0,[1]=_ZTIN11MqttManager12MqttCallbackE
// @0x0039842c (12B, base=_ZTIN4mqtt8callbackE), [2]=D1/D2 @0x00042ff9,
// [3]=D0 @0x00043005, [4]=connected @0x00042fdd, [5]=connection_lost
// @0x00042a1d, [6]=message_arrived @0x00042bf1, [7]=delivery_complete
// @0x0003d1c9. Do not fabricate 0x0 vtable for mqtt::callback itself.
class mqtt::callback {
public:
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

#endif // REBREW_SCAFFOLD_MQTT_CALLBACK_H
