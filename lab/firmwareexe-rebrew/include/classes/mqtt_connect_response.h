#ifndef REBREW_SCAFFOLD_MQTT_CONNECT_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_CONNECT_RESPONSE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e90c) & vtable (_ZTV @ 0x0069e958)
class mqtt::connect_response : public mqtt::server_response /* +0x0 */ {
public:
    // --- Virtual table slots ---
    // _ZTVN4mqtt16connect_responseE @0x0069e958, 16B OBJECT WEAK
    // sec22 (.data.rel.ro) = {0, _ZTI... @0x0069e90c, D1, D0}.
    // Base _ZTIN4mqtt16connect_responseE @0x0069e90c, 12B WEAK sec22
    // = {__si_class_type_info vptr @0x006a1508, _ZTS... @0x00628638
    // (26B "N4mqtt16connect_responseE"), base
    // _ZTIN4mqtt15server_responseE @0x0069e904 (8B WEAK sec22,
    // __class_type_info: no base; its _ZTV @0x0069e948 16B)}.
    // slot[ 0] @ 0x0037e5a8: mqtt::connect_response::~connect_response() (D1/D2)
    // slot[ 1] @ 0x0037e6a8: mqtt::connect_response::~connect_response() (D0)

    // --- Discovered methods (.symtab) ---
    // 0x0037e5a8 (132 B) _ZN4mqtt16connect_responseD1Ev
    //   mqtt::connect_response::~connect_response();
    // 0x0037e5a8 (132 B) _ZN4mqtt16connect_responseD2Ev
    //   mqtt::connect_response::~connect_response();
    // 0x0037e6a8 (140 B) _ZN4mqtt16connect_responseD0Ev
    //   mqtt::connect_response::~connect_response();
};

#endif // REBREW_SCAFFOLD_MQTT_CONNECT_RESPONSE_H
