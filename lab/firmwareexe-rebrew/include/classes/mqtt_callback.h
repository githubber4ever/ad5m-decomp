#ifndef REBREW_SCAFFOLD_MQTT_CALLBACK_H
#define REBREW_SCAFFOLD_MQTT_CALLBACK_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x00398180) & vtable (_ZTV @ 0x00000000)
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
