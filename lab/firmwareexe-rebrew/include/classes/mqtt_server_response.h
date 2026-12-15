#ifndef REBREW_SCAFFOLD_MQTT_SERVER_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_SERVER_RESPONSE_H

#include <stdint.h>

#include <stddef.h>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e904) & vtable (_ZTV @ 0x0069e948)
// Stock _ZTVN4mqtt15server_responseE 16B @0x69e948 (.data.rel.ro,
// WEAK): [0, _ZTI@0x69e904, D1@0x37e3f8, D0@0x37e41c] = concrete
// virtual ~dtor only; _ZTI 8B @0x69e904 -> _ZTS @0x62861c (25B).
// Derived connect/subscribe/unsubscribe_response _ZTVs are likewise
// 16B dtor-only (e.g. connect _ZTV @0x69e958 [0,_ZTI@0x69e90c,
// D1@0x37e5a8, D0@0x37e6a8]). Former spelling `class
// mqtt::server_response` at namespace scope did not compile
// ('mqtt' has not been declared); enclosing namespace fixes it
// without changing mangled names (_ZN4mqtt15server_response...).
namespace mqtt {
// Verified layout (paho-mqtt-cpp 1.2.0 server_response.h, 32B):
// vptr +0x00, props_ (MQTTProperties, 16B) +0x04, rsp_
// (shared_ptr<const MQTTAsync_message>, 8B) +0x14, success_
// bool +0x1c. Evidence: token::on_success @0x37ddec allocates
// 32B (movs r0,#32 @0x37de8a), stores vptr, calls
// properties ctor at +0x04 (@0x37de9c), zeroes +0x14/+0x18
// (@0x37dea6/@0x37dea8) and +0x1c byte (@0x37deac) for
// unsubscribe_response; connect_response @0x37deec stores
// rsp_ fields at +0x18/@0x37df24 and +0x1c byte (@0x37df2e).
// D1 server_response @0x37e3f8 calls
// MQTTProperties_free(this+0x04) via str.w [r0],#4.
// Former vptr-only spelling understated sizeof to 4B.
// LIBRARY audit 2026-12-15: mqtt::server_response is third-party
// Eclipse Paho MQTT C++ v1.2.0 (pinned third_party/paho.mqtt.cpp,
// currently uninitialized); its toml rows are LIBRARY
// ('paho-mqtt-cpp 1.2.0'), never first-party FUNCTION. Declared-only
// layout view; bodies live in the paho TU.
class server_response {
public:
    virtual ~server_response();
    // Non-virtual accessors evidenced by token::on_success
    // construction above (decl only; bodies in paho TU):
    // is_success() const reads success_ +0x1c; get_properties()
    // const returns props_ +0x04; get_message() const returns
    // rsp_ +0x14 pair.
    bool is_success() const;
    // Non-virtual accessors (decl only; bodies in paho TU, no
    // .symtab symbol in firmwareExe -- inlined in stock):
    // get_properties() returns props_ +0x04; get_message() returns
    // rsp_ pair +0x14. Spelled here so derived connect_response
    // (mqtt_connect_response.h) can name them; layout unchanged.
    struct MQTTPropertiesLayout {
        uint32_t count;      // +0x00
        uint32_t max_count;  // +0x04
        uint32_t length;     // +0x08
        void *array;         // +0x0c
    };
private:
    MQTTPropertiesLayout props_; // +0x04 (16B)
    void *rsp_;                  // +0x14 shared_ptr object half
    void *rsp_ctrl_;             // +0x18 shared_ptr control half
    bool success_;               // +0x1c
    uint8_t pad1d_[0x3];         // +0x1d..+0x1f -> sizeof 0x20
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0037e3f8: mqtt::server_response::~server_response()
    // slot[ 1] @ 0x0037e41c: mqtt::server_response::~server_response()

    // --- Discovered methods (.symtab) ---
    // 0x0037e3f8 (36 B) _ZN4mqtt15server_responseD2Ev
    //   mqtt::server_response::~server_response();
    // 0x0037e3f8 (36 B) _ZN4mqtt15server_responseD1Ev
    //   mqtt::server_response::~server_response();
    // 0x0037e41c (40 B) _ZN4mqtt15server_responseD0Ev
    //   mqtt::server_response::~server_response();
};
// ILP32-only pins (LP64 hosts widen pointers and shift offsets):
// fail compile on ARM32 layout drift.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char mqtt_server_response_assert_size[(sizeof(server_response) == 0x20) ? 1 : -1];
typedef char mqtt_server_response_assert_props[(sizeof(server_response::MQTTPropertiesLayout) == 0x10) ? 1 : -1];
#endif
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_SERVER_RESPONSE_H
