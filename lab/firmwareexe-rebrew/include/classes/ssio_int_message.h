#ifndef REBREW_SCAFFOLD_SSIO_INT_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_INT_MESSAGE_H

#include <stdint.h>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60a8) & vtable (_ZTV @ 0x003b6430)
// Header body stays comment-only (no src/ includer): the canonical
// ssio::message hierarchy is defined in ff_batch10_ssio.cpp
// (namespace ssio, class message + int_message @+0x08). A prior
// qualified-id spelling for int_message here was not
// valid C++ outside namespace ssio; fixing it to a nested
// definition would duplicate/conflict with ff_batch10_ssio.cpp
// when included, so only the scaffold evidence below is kept.
// --- Virtual table slots ---
// slot[ 0] @ 0x0016af9c: ssio::int_message::~int_message()
// slot[ 1] @ 0x0016b00c: ssio::int_message::~int_message()
// slot[ 2] @ 0x0016b128: ssio::message::get_bool() const
// slot[ 3] @ 0x0016af74: ssio::int_message::get_int() const
// slot[ 4] @ 0x0016af7c: ssio::int_message::get_double() const
// slot[ 5] @ 0x0016b0c8: ssio::message::get_string() const
// slot[ 6] @ 0x0016b0a8: ssio::message::get_binary() const
// slot[ 7] @ 0x0016b088: ssio::message::get_vector() const
// slot[ 8] @ 0x0016b068: ssio::message::get_vector()
// slot[ 9] @ 0x0016b168: ssio::message::get_map() const
// slot[10] @ 0x0016b148: ssio::message::get_map()

// --- Discovered methods (.symtab) ---
// 0x0016af74 (6 B) _ZNK4ssio11int_message7get_intEv
//   ssio::int_message::get_int() const;
// 0x0016af7c (12 B) _ZNK4ssio11int_message10get_doubleEv
//   ssio::int_message::get_double() const;
// 0x0016af9c (2 B) _ZN4ssio11int_messageD2Ev
//   ssio::int_message::~int_message();
// 0x0016af9c (2 B) _ZN4ssio11int_messageD1Ev
//   ssio::int_message::~int_message();
// 0x0016b00c (12 B) _ZN4ssio11int_messageD0Ev
//   ssio::int_message::~int_message();

// Canonical layout (ff_batch10_ssio.cpp ssio::message hierarchy,
// sio_message.h): base message vptr +0x00, _flag +0x04 (8B base);
// int_message _v +0x08 int64_t (ldrd [r0,#8] get_int @0x0016af74;
// get_double @0x0016af7c reinterprets same 8B). Size 16B.
// Ctor int_message(int64_t) : message(flag_integer), _v(v);
// flag_integer==0 (declaration order; flag_string==2 proven by
// string_message::create str #2,[r4,#4] @0x0016b4e0). Vtable
// (_ZTVN4ssio11int_messageE @0x003b6430): slots 0/1 dtors,
// 3 get_int, 4 get_double are int_message bodies above; slots
// 2/5..10 inherited from message (get_bool/get_string/
// get_binary/get_vector/get_map) resolve to message bodies
// @0x0016b068+ per header list above. RTTI _ZTIN4ssio11int_messageE
// @0x003b60a8 (scaffold source above). Do not redefine ssio::
// int_message here; ff_batch10_ssio.cpp is the sole spelling.
#endif // REBREW_SCAFFOLD_SSIO_INT_MESSAGE_H
