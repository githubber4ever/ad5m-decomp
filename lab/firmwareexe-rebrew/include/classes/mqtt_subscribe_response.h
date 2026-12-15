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
// mqtt_connect_response.h, which declares its own).
// Stock-build layout (re-verified 2026-12-15): upstream 1.2.0
// server_response.h spells `std::vector<ReasonCode> reasonCodes_`
// in subscribe_response (like connect_response), which would make
// sizeof 0x2c. Stock firmwareExe disproves that spelling here:
// token::on_success allocates 32B for the unsubscribe_response
// sibling (movs r0,#32 @0x37de8a, vptr + props ctor @0x37de9c,
// zeroes +0x14/+0x18/+0x1c), subscribe D1 @0x37e444 only
// refcount-releases [this+0x14] (shared_ptr rsp_) then calls
// server_response D1 @0x393cc0 (MQTTProperties_free at +0x04) --
// no vector _M_deallocate at +0x20 -- and D0 @0x37e4f4 adds only
// operator delete. So in stock, subscribe_response adds no data
// member over server_response (sizeof 0x20, pinned below); the
// upstream vector member is absent from this build's layout
// (v1.2.0 header vs stock TU variant TBD by library owner; do
// not spell reasonCodes_ here until a stock alloc/dtor shows it).
// Attribution (2026-12-14, re-verified 2026-12-15 lane 16):
// mqtt::subscribe_response is third-party library code
// (paho-mqtt-cpp 1.2.0, toml LIBRARY RELOC D1/D2 @0x0037e444
// 56B + D0 @0x0037e4f4 64B, note 'paho-mqtt-cpp 1.2.0'), not
// first-party code. D1/D2 share one VA/body (alias pair).
// Upstream dry-run (token.cpp TU, -O3 -DNDEBUG -fPIC) matches
// the sibling server_response dtors via the same TU; this
// class adds no vtable slots over server_response (32B).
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
// ILP32-only pin (LP64 hosts widen pointers): derived adds no data
// members over server_response (32B verified layout in
// mqtt_server_response.h), so sizeof stays 0x20.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char mqtt_subscribe_response_assert_size[(sizeof(subscribe_response) == 0x20) ? 1 : -1];
#endif
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_SUBSCRIBE_RESPONSE_H
