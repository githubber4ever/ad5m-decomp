#ifndef REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60f0) & vtable (_ZTV @ 0x003b64a0).
// _ZTIN4ssio14string_messageE @0x3b60f0 (12B OBJECT WEAK .rodata sec15):
// {vtable-for-__si_class_type_info @0x6a1508, _ZTSN4ssio14string_messageE
// @0x3b60fc (24B WEAK OBJECT sec15), base _ZTIN4ssio7messageE @0x3b6090};
// _ZTVN4ssio14string_messageE @0x3b64a0 (52B .rodata): header
// {0, _ZTIN4ssio14string_messageE}, slots D1/D0/get_bool/get_int/
// get_double/get_string/get_binary/get_vector-const/get_vector/
// get_map-const/get_map (binary-verified; ssio::message has no _ZTV*
// of its own, only _ZTI @0x3b6090 (8B root), cf. ssio_message.h).
// Canonical declarations incl. flag_string==2 and the 12B layout
// (std::string _v @+0x08) live in ff_batch10_ssio.cpp. Base
// ssio::message is the canonical ssio_message.h definition (included
// below, not redefined here): redefining it broke co-inclusion and
// omitted message(flag) which string_message's ctor requires.
#include "ssio_message.h"

namespace ssio {
class string_message : public message /* +0x0 */ {
public:
    // Base message: vptr @+0x00 + _flag @+0x04 (8B); _v @+0x08,
    // 12B total (create allocs 12 @0x16b4d0, str #2,[r4,#4] @0x16b4e0).
    std::string _v;       // +0x08 (canonical ff_batch10_ssio.cpp; 12B total)
    string_message(const std::string &v) : message(flag_string), _v(v) {}
    virtual ~string_message();
    virtual const std::string &get_string() const;
    static message::ptr create(const std::string &v);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0016b358: ssio::string_message::~string_message()
    // slot[ 1] @ 0x0016b460: ssio::string_message::~string_message()
    // slot[ 2] @ 0x0016b128: ssio::message::get_bool() const
    // slot[ 3] @ 0x0016b108: ssio::message::get_int() const
    // slot[ 4] @ 0x0016b0e8: ssio::message::get_double() const
    // slot[ 5] @ 0x0016af90: ssio::string_message::get_string() const
    // slot[ 6] @ 0x0016b0a8: ssio::message::get_binary() const
    // slot[ 7] @ 0x0016b088: ssio::message::get_vector() const
    // slot[ 8] @ 0x0016b068: ssio::message::get_vector()
    // slot[ 9] @ 0x0016b168: ssio::message::get_map() const
    // slot[10] @ 0x0016b148: ssio::message::get_map()

    // --- Discovered methods (.symtab) ---
    // 0x0016af90 (4 B) _ZNK4ssio14string_message10get_stringEv
    //   ssio::string_message::get_string() const;
    // 0x0016b358 (100 B) _ZN4ssio14string_messageD1Ev
    //   ssio::string_message::~string_message();
    // 0x0016b358 (100 B) _ZN4ssio14string_messageD2Ev
    //   ssio::string_message::~string_message();
    // 0x0016b460 (108 B) _ZN4ssio14string_messageD0Ev
    //   ssio::string_message::~string_message();
    // 0x0016b4cc (104 B) _ZN4ssio14string_message6createERKSs
    //   ssio::string_message::create(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
};
} // namespace ssio

// Offset-verified pins (fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char rebrew_assert_ssio_string_message_sizeof[(sizeof(ssio::string_message) == 12) ? 1 : -1];
typedef char rebrew_assert_ssio_string_message_v[( __builtin_offsetof(ssio::string_message, _v) == 0x08) ? 1 : -1];
typedef char rebrew_assert_ssio_string_message_base[(sizeof(ssio::message) == 8) ? 1 : -1];
typedef char rebrew_assert_ssio_string_message_flag[(ssio::message::flag_string == 2) ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
