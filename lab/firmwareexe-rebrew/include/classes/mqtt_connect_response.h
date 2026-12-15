#ifndef REBREW_SCAFFOLD_MQTT_CONNECT_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_CONNECT_RESPONSE_H

#include "mqtt_server_response.h"

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e90c) & vtable (_ZTV @ 0x0069e958)
// Former spelling `class mqtt::connect_response` at namespace scope did
// not compile ('mqtt' has not been declared); enclosing namespace fixes
// it without changing mangled names (_ZN4mqtt16connect_response...),
// mirroring mqtt_server_response.h / mqtt_subscribe_response.h.
// RTTI _ZTI @0x69e90c is __si_class_type_info (12B) with base
// _ZTIN4mqtt15server_responseE @0x69e904 at +0x0; vtable is dtor-only
// (16B: header + D1/D2@0x37e5a8 + D0@0x37e6a8), so no data members.
namespace mqtt {
class connect_response : public server_response /* +0x0 */ {
public:
    virtual ~connect_response();
    // --- Virtual table slots ---
    // _ZTVN4mqtt16connect_responseE @0x0069e958, 16B OBJECT WEAK
    // sec22 (.data.rel.ro) = {0, _ZTI... @0x0069e90c, D1, D0}.
    // Base _ZTIN4mqtt16connect_responseE @0x0069e90c, 12B WEAK sec22
    // = {__si_class_type_info vptr @0x006a1508, _ZTS... @0x00628638
    // (26B "N4mqtt16connect_responseE"), base
    // _ZTIN4mqtt15server_responseE @0x0069e904 (8B WEAK sec22,
    // __class_type_info: no base; its _ZTV @0x0069e948 16B)}.
    // LIBRARY attribution (2026-12-14, re-verified 2026-12-15):
    // mqtt::connect_response is third-party LIBRARY (paho-mqtt-cpp
    // 1.2.0, toml kind=LIBRARY RELOC D1 @0x0037e5a8 132B + D0
    // @0x0037e6a8 140B), not first-party FUNCTION. D1/D2 share one
    // VA/body in .symtab (alias pair); only the D1 symbol has a
    // toml row (no separate D2 row exists -- do not invent one).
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
// ILP32-only pin (LP64 hosts widen pointers): derived adds no data
// members over server_response (32B verified layout in
// mqtt_server_response.h), so sizeof stays 0x20.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char mqtt_connect_response_assert_size[(sizeof(connect_response) == 0x20) ? 1 : -1];
#endif
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_CONNECT_RESPONSE_H
