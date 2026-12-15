#ifndef REBREW_SCAFFOLD_MQTT_IASYNC_CLIENT_H
#define REBREW_SCAFFOLD_MQTT_IASYNC_CLIENT_H

// LIBRARY audit 2026-12-15 (lane 13): mqtt::iasync_client is
// third-party Eclipse Paho MQTT C++ v1.2.0 (pinned
// third_party/paho.mqtt.cpp, currently uninitialized/empty); its
// toml rows are LIBRARY ('paho-mqtt-cpp 1.2.0'), never FUNCTION.
// Declared-only layout view; bodies live in the paho TU.
// Canonical upstream order (third_party/paho.mqtt.cpp/src/mqtt/
// iasync_client.h, slot positions verified against _ZTV below):
// remove_token first, then the virtual destructor (D1/D0 @null),
// then the remaining pure virtuals. This scaffold deliberately
// declares no virtuals (documented below); never include it in a
// TU that also includes the upstream header, or the two
// mqtt::iasync_client declarations would collide. Choose one:
//
// #if defined(REBREW_USE_UPSTREAM_PAHO)
// #include "mqtt/iasync_client.h"            // upstream (codegen)
// #else
// #include "classes/mqtt_iasync_client.h"    // ELF ground-truth record
// #endif

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e60c) & vtable (_ZTV @ 0x0069e680)
// _ZTV 164B .data.rel.ro (sec22, WEAK): offset-to-top 0, RTTI
// _ZTIN4mqtt13iasync_clientE @0x69e60c (8B __class_type_info, name
// _ZTSN4mqtt13iasync_clientE @0x6280f8 (23B .rodata), no base).
// 39 address-point slots: slot[0] and slot[3..38] are
// __cxa_pure_virtual (@0x314dc); slot[1] (D1) and slot[2] (D0) are
// 0x00000000 in the binary (no mqtt::iasync_client D1/D0 symbol in
// .symtab; classes-rtti.json lists slots 0,3..38 only). This
// scaffold class declares no virtual functions, so compiling it
// emits no D1/D0 words here either. Upstream paho.mqtt.cpp
// iasync_client.h declares remove_token first, then the virtual
// destructor (D1/D0), then the remaining pure virtuals -- slot
// positions 0, 1-2, 3..38 match that order (37 pure words + 2
// null dtor words = 39); use the upstream header
// (third_party/paho.mqtt.cpp) for codegen, this scaffold records
// RTTI/vtable ground truth only.
namespace mqtt {
class iasync_client {
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 1] @ 0x00000000: (null) ~iasync_client() (D1)
    // slot[ 2] @ 0x00000000: (null) ~iasync_client() (D0)
    // slot[ 3] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 4] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 5] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 6] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 7] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 8] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 9] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[10] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[11] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[12] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[13] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[14] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[15] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[16] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[17] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[18] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[19] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[20] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[21] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[22] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[23] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[24] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[25] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[26] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[27] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[28] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[29] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[30] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[31] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[32] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[33] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[34] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[35] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[36] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[37] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[38] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3

};
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_IASYNC_CLIENT_H
