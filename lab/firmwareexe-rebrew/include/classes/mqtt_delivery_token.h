#ifndef REBREW_SCAFFOLD_MQTT_DELIVERY_TOKEN_H
#define REBREW_SCAFFOLD_MQTT_DELIVERY_TOKEN_H

#include "mqtt_token.h"

#include <memory>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e600, 12B OBJECT sec22
// (.data.rel.ro)) & vtable (_ZTVN4mqtt14delivery_tokenE @ 0x0069e638,
// 68B OBJECT sec22 (.data.rel.ro); weak, header+15 slots, no
// secondary group)
// Former spelling `class mqtt::delivery_token` at namespace scope did
// not compile ('mqtt' has not been declared); enclosing namespace
// fixes it without changing mangled names (_ZN4mqtt14delivery_token...),
// mirroring mqtt_subscribe_response.h.
// TU boundary (consolidation review): types-only header for a
// third-party paho-mqtt token type (LIBRARY); no first-party TU
// owns it. Bound token bodies stay in lib_batch8_mqttpp.cpp
// (token getters @0x00375a7c..0x00375a8c run; delivery_token
// get_message @0x00375d6c / dtors @0x003763dc/0x0037683c per slots
// below) -- no VA moved; do not rehome into first-party mqtt TUs
// or merge across the LIBRARY boundary.
// LIBRARY attribution re-verified 2026-12-14: toml rows for
// get_message @0x00375d6c (RELOC, 68B), ~delivery_token D2
// @0x003763dc (RELOC, 44B) and D0 @0x0037683c are kind=LIBRARY
// note "paho-mqtt-cpp 1.2.0" (updated_by=match, -O3 -DNDEBUG
// -fPIC, sourceless) -- match-lib rows, not FUNCTION. The
// lib_batch8_mqttpp.cpp mention above is the token-base getter
// LIBRARY re-audit 2026-12-15: paho-mqtt-cpp 1.2.0 rows above
// re-verified (paho-C dry-run 73/3408B hit only bound rows);
// _M_release shared_ptr weak helpers are libstdc++ candidates,
// toml lane only.
// run only; delivery_token bodies have no source file binding.
namespace mqtt {
class message;
class delivery_token : public token /* +0x0 */ {
public:
    // Verified layout: token base ends at +0x8c (mqtt_token.h tail
    // connRsp_/subRsp_/unsubRsp_ at +0x80/+0x84/+0x88, 4B each).
    // const_message_ptr msg_ below at +0x8c (object half) / +0x90
    // (control half): get_message @0x375d6c ldr [r1,#0x90]/[r1,#0x8c];
    // D1 @0x3763e6 ldr [r0,#0x90] -> _M_release @0x3763f2.
private:
    std::shared_ptr<const message> msg_; // +0x8c (8B -> +0x94)
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x003763dc: mqtt::delivery_token::~delivery_token()
    // slot[ 1] @ 0x0037683c: mqtt::delivery_token::~delivery_token()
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
    // slot[14] @ 0x00375d6c: mqtt::delivery_token::get_message() const

    // --- Discovered methods (.symtab) ---
    // 0x00375d6c (68 B) _ZNK4mqtt14delivery_token11get_messageEv
    //   mqtt::delivery_token::get_message() const;
    // 0x003763dc (44 B) _ZN4mqtt14delivery_tokenD2Ev
    //   mqtt::delivery_token::~delivery_token();
    // 0x003763dc (44 B) _ZN4mqtt14delivery_tokenD1Ev
    //   mqtt::delivery_token::~delivery_token();
    // 0x0037683c (52 B) _ZN4mqtt14delivery_tokenD0Ev
    //   mqtt::delivery_token::~delivery_token();
};
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_DELIVERY_TOKEN_H
