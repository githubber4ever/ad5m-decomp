#ifndef REBREW_SCAFFOLD_MQTT_MISSING_RESPONSE_H
#define REBREW_SCAFFOLD_MQTT_MISSING_RESPONSE_H

#include "mqtt_exception.h"

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e8f8) & vtable (_ZTV @ 0x0069e930)
// _ZTI base _ZTIN4mqtt9exceptionE @0x00398160 (__si_class, 12B ZTI words:
// vptr, name @0x00628600, base). C1ERKSs @0x0037e734 forwards the
// std::string const& to mqtt::exception (no extra members recovered).
// Qualified-id class-head at namespace scope did not compile; enclosing
// namespace mqtt fixes it (mangling _ZN4mqtt16missing_response...
// unchanged), mirroring mqtt_delivery_token.h.
namespace mqtt {
class missing_response : public exception /* +0x0 */ {
public:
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
};
} // namespace mqtt

#endif // REBREW_SCAFFOLD_MQTT_MISSING_RESPONSE_H
