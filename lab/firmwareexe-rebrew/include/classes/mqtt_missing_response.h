#ifndef REBREW_SCAFFOLD_MQTT_MISSING_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_MISSING_RESPONSE_H

#include "mqtt_exception.h"

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e8f8) & vtable (_ZTV @ 0x0069e930)
// _ZTI base _ZTIN4mqtt9exceptionE @0x00398160 (__si_class, 12B ZTI words:
// vptr, name @0x00628600, base). C1ERKSs @0x0037e734 forwards the
// std::string const& to mqtt::exception (no extra members recovered).
// Canonical definition lives in mqtt_exception.h (included above,
// upstream exception.h spelling with ReasonCode/exception complete
// layout); this header previously redefined missing_response after
// including it, so including this header alone failed to compile
// (redefinition). Keep this header as the RTTI/vtable evidence +
// sizeof pins for the canonical type; do not redeclare the class.
// LIBRARY attribution (re-verified 2026-12-15): mqtt::
// missing_response is Eclipse Paho MQTT C++ v1.2.0
// (third_party/paho.mqtt.cpp), LIBRARY not FUNCTION; header is
// declaration-only evidence, no bodies defined here.
// Stock C1ERKSs @0x0037e735 (948 B, WEAK): builds
// "Missing " + rsp + " response" (lengths 8/9 in the ctor body)
// and forwards to mqtt::exception(int, std::string const&),
// matching upstream paho.mqtt.cpp exception.h.
// --- Virtual table slots ---
// slot[ 0] @ 0x0037e534: mqtt::missing_response::~missing_response()
// slot[ 1] @ 0x0037e62c: mqtt::missing_response::~missing_response()
// slot[ 2] @ 0x0002ef20: std::runtime_error::what() const@@GLIBCXX_3.4
// --- Discovered methods (.symtab) ---
// 0x0037e534 (116 B) _ZN4mqtt16missing_responseD1Ev
//   mqtt::missing_response::~missing_response();
// 0x0037e534 (116 B) _ZN4mqtt16missing_responseD2Ev
//   mqtt::missing_response::~missing_response();
// 0x0037e62c (124 B) _ZN4mqtt16missing_responseD0Ev
//   mqtt::missing_response::~missing_response();
// 0x0037e734 (948 B) _ZN4mqtt16missing_responseC1ERKSs
//   mqtt::missing_response::missing_response(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
// 0x0037e734 (948 B) _ZN4mqtt16missing_responseC2ERKSs
//   mqtt::missing_response::missing_response(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);

typedef char rebrew_assert_mqtt_missing_response_sizeof_0x14[
    (sizeof(mqtt::missing_response) == 0x14) ? 1 : -1];
typedef char rebrew_assert_mqtt_exception_sizeof_0x14[
    (sizeof(mqtt::exception) == 0x14) ? 1 : -1];

#endif // REBREW_SCAFFOLD_MQTT_MISSING_RESPONSE_H
