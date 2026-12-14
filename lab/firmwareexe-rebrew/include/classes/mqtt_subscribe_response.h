#ifndef REBREW_SCAFFOLD_MQTT_SUBSCRIBE_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_SUBSCRIBE_RESPONSE_H

#include "mqtt_server_response.h"

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e918) & vtable (_ZTV @ 0x0069e968)
// Former spelling `class mqtt::subscribe_response` at namespace scope did
// not compile ('mqtt' has not been declared); enclosing namespace fixes
// it without changing mangled names (_ZN4mqtt18subscribe_response...),
// mirroring mqtt_server_response.h. RTTI _ZTI @0x69e918 is
// __si_class_type_info (12B) with base
// _ZTIN4mqtt15server_responseE @0x69e904; vtable is dtor-only
// (16B: header + D1/D2@0x37e444 + D0@0x37e4f4), so no data
// members. Virtual dtor declared here (was missing vs sibling
// LIBRARY attribution (2026-12-14): mqtt::subscribe_response is
// third-party LIBRARY (paho-mqtt-cpp 1.2.0, toml kind=LIBRARY
// RELOC D1/D2 @0x0037e444 56B + D0 @0x0037e4f4 64B), not
// first-party FUNCTION. D1/D2 share one VA/body (alias pair).
// mqtt_connect_response.h, which declares its own).
namespace mqtt {
class subscribe_response : public server_response /* +0x0 */ {
public:
    virtual ~subscribe_response();
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0037e444: mqtt::subscribe_response::~subscribe_response()
    // slot[ 1] @ 0x0037e4f4: mqtt::subscribe_response::~subscribe_response()

    // --- Discovered methods (.symtab) ---
    // 0x0037e444 (56 B) _ZN4mqtt18subscribe_responseD1Ev
    //   mqtt::subscribe_response::~subscribe_response();
    // 0x0037e444 (56 B) _ZN4mqtt18subscribe_responseD2Ev
    //   mqtt::subscribe_response::~subscribe_response();
    // 0x0037e4f4 (64 B) _ZN4mqtt18subscribe_responseD0Ev
    //   mqtt::subscribe_response::~subscribe_response();
};
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_SUBSCRIBE_RESPONSE_H
