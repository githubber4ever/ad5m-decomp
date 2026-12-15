#ifndef REBREW_SCAFFOLD_SSIO_INT_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_INT_MESSAGE_H

#include <stdint.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

// Canonical ssio::message hierarchy (ff_batch10_ssio.cpp sole spelling,
// sio_message.h; ARM32: vptr +0x00, _flag +0x04, base 8B). This header
// is the shared spelling (previously invalid qualified-id here kept
// it comment-only); ff_batch10_ssio.cpp keeps its inline twin until
// a toml-owner TU consolidation -- do not include both in one TU.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): ssio::message/int_message bodies
// below (get_int @0x0016af74 EXACT, get_double/dtor/get_* RELOC in ff_batch10_ssio.cpp toml
// kind=FUNCTION) are first-party FUNCTION, never LIBRARY -- the socket.io-client-cpp transport
// itself is DT_NEEDED (libssioclient_arm.so). The interleaved _Sp_counted_ptr<int_message>
// _M_dispose WEAK @0x0016afe4 (12B) is a libstdc++ (GCC 4.9.4) LIBRARY instantiation candidate:
// register via match-lib --apply in toml lane, never anchor it here as FUNCTION.
namespace ssio {

class message {
public:
    enum flag {
        flag_integer,
        flag_double,
        flag_string = 2, // string_message::create str #2,[r4,#4] @0x16b4e0
        flag_binary,
        flag_array,
        flag_object,
        flag_boolean,
        flag_null
    };
    typedef std::shared_ptr<message> ptr;
    typedef std::vector<ptr> list;
    flag _flag; // +0x04
    message(flag f) : _flag(f) {}
    virtual ~message();
    virtual bool get_bool() const;
    virtual int64_t get_int() const;
    virtual double get_double() const;
    virtual const std::string &get_string() const;
    virtual const std::shared_ptr<const std::string> &get_binary() const;
    virtual const std::vector<ptr> &get_vector() const;
    virtual std::vector<ptr> &get_vector();
    virtual const std::map<std::string, ptr> &get_map() const;
    virtual std::map<std::string, ptr> &get_map();
};

class int_message : public message {
public:
    int64_t _v; // +0x08 (ldrd [r0,#8] get_int @0x16af74; get_double reinterprets same 8B)
    int_message(int64_t v) : message(flag_integer), _v(v) {}
    __attribute__((noinline)) virtual ~int_message(); // noinline keeps _M_dispose opaque 12B @0x16afe4 (ff_batch10_ssio.cpp)
    virtual int64_t get_int() const;
    virtual double get_double() const;
};

} // namespace ssio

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

// Canonical layout (above; ff_batch10_ssio.cpp twin): base vptr +0x00, _flag +0x04 (8B base,
// enum flag_integer=0 first; flag_string==2 proven by
// string_message::create str #2,[r4,#4] @0x0016b4e0);
// int_message _v +0x08 int64_t (ldrd [r0,#8] get_int @0x0016af74;
// get_double @0x0016af7c reinterprets same 8B, memcpy-free).
// Size 16B (assert below; _v offset 8).
// Ctor int_message(int64_t) : message(flag_integer), _v(v).
// Vtable (_ZTVN4ssio11int_messageE @0x003b6430, 52B WEAK,
// nm-verified): slots 0/1 dtors (@0x16af9c/@0x16b00c), slot 3
// get_int, slot 4 get_double are int_message bodies above;
// slot 2 get_bool and slots 5..10 get_string/get_binary/
// get_vector x2/get_map x2 are inherited message bodies
// @0x0016b068+ (header list above). RTTI
// _ZTIN4ssio11int_messageE @0x003b60a8 (12B WEAK OBJECT; base
// ssio::message at offset 0 per classes-rtti.json).

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_ssio_flag_0x04[(__builtin_offsetof(ssio::message, _flag) == 0x04) ? 1 : -1];
typedef char rebrew_assert_ssio_int_v_0x08[(__builtin_offsetof(ssio::int_message, _v) == 0x08) ? 1 : -1];
typedef char rebrew_assert_ssio_int_sizeof_0x10[(sizeof(ssio::int_message) == 0x10) ? 1 : -1];
#pragma GCC diagnostic pop
#endif // REBREW_SCAFFOLD_SSIO_INT_MESSAGE_H
