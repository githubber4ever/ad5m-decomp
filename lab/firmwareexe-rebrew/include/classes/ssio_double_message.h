#ifndef REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60cc) & vtable (_ZTV @ 0x003b6468)
// _ZTIN4ssio14double_messageE @0x3b60cc (12B OBJECT WEAK .rodata):
// {vtable-for-__si_class_type_info @0x6a1508 (word +8 of
// _ZTVN10__cxxabiv120__si_class_type_infoE @0x6a1500 44B OBJECT
// GLOBAL sec26 (.bss), imported CXXABI_1.3),
// _ZTSN4ssio14double_messageE @0x3b60d8,
// base _ZTIN4ssio7messageE @0x3b6090}; _ZTVN4ssio14double_messageE
// @0x3b6468 (52B OBJECT WEAK .rodata): header {0, _ZTIN4ssio14double_messageE},
// slots D1/D0/get_bool/get_int/get_double/get_string/get_binary/
// get_vector-const/get_vector/get_map-const/get_map (binary-verified;
// ssio::message has no _ZTV* of its own, only _ZTIN4ssio7messageE
// @0x3b6090 (8B OBJECT WEAK .rodata root: word0 = vtable-for-
// __class_type_info @0x6a1360 (word +8 of
// _ZTVN10__cxxabiv117__class_type_infoE @0x6a1358 44B OBJECT
// GLOBAL sec26 (.bss), imported CXXABI_1.3),
// word1 = _ZTSN4ssio7messageE @0x3b6098)).
// Canonical declarations incl. flag_string==2, ptr/list aliases and
// the 16B double_message layout (double _v @+0x08) live in
// ff_batch10_ssio.cpp; base ssio::message is the canonical
// ssio_message.h definition (included below, not redefined here):
// redefining it broke co-inclusion with ssio_message.h and with
// ssio_string_message.h, and omitted message(flag) ordering parity
// with the canonical TU (cf. ssio_string_message.h).
#include "ssio_message.h"

namespace ssio {
class double_message : public message /* +0x0 */ {
public:
    // Base message: vptr @+0x00 + _flag @+0x04 (8B); _v @+0x08,
    // 16B total (ldrd [r0,#8] @0x16af88 get_double).
    double _v; // +0x08 (canonical ff_batch10_ssio.cpp; 16B total)
    double_message(double v); // : message(flag_double), _v(v)
    // noinline parity with canonical ff_batch10_ssio.cpp int_message
    // and ssio_int_message.h: keep _M_dispose opaque (delete goes
    // through vptr+4 tail call to the 12B D0 @0x16b000, not inlined).
    __attribute__((noinline)) virtual ~double_message();
    virtual double get_double() const;
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0016afa0: ssio::double_message::~double_message()
    // slot[ 1] @ 0x0016b000: ssio::double_message::~double_message()
    // slot[ 2] @ 0x0016b128: ssio::message::get_bool() const
    // slot[ 3] @ 0x0016b108: ssio::message::get_int() const
    // slot[ 4] @ 0x0016af88: ssio::double_message::get_double() const
    // slot[ 5] @ 0x0016b0c8: ssio::message::get_string() const
    // slot[ 6] @ 0x0016b0a8: ssio::message::get_binary() const
    // slot[ 7] @ 0x0016b088: ssio::message::get_vector() const
    // slot[ 8] @ 0x0016b068: ssio::message::get_vector()
    // slot[ 9] @ 0x0016b168: ssio::message::get_map() const
    // slot[10] @ 0x0016b148: ssio::message::get_map()

    // --- Discovered methods (.symtab) ---
    // 0x0016af88 (6 B) _ZNK4ssio14double_message10get_doubleEv
    //   ssio::double_message::get_double() const;
    // 0x0016afa0 (2 B) _ZN4ssio14double_messageD2Ev
    //   ssio::double_message::~double_message();
    // 0x0016afa0 (2 B) _ZN4ssio14double_messageD1Ev
    //   ssio::double_message::~double_message();
    // 0x0016b000 (12 B) _ZN4ssio14double_messageD0Ev
    //   ssio::double_message::~double_message();
};
} // namespace ssio

typedef char rebrew_assert_ssio_double_message_sizeof[(sizeof(ssio::double_message) == 16) ? 1 : -1];

#endif // REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H
