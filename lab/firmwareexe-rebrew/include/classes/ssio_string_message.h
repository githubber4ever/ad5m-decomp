#ifndef REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60f0) & vtable (_ZTV @ 0x003b64a0)
// _ZTIN4ssio14string_messageE @0x3b60f0 (12B OBJECT GLOBAL .rodata):
// {vtable-for-__chi__ @0x6a1360, _ZTSN4ssio14string_messageE @0x3b6104,
// base _ZTIN4ssio7messageE @0x3b6090}; _ZTVN4ssio14string_messageE
// @0x3b64a0 (52B .rodata): header {0, _ZTIN4ssio14string_messageE},
// slots D1/D0/get_bool/get_int/get_double/get_string/get_binary/
// get_vector-const/get_vector/get_map-const/get_map (binary-verified;
// ssio::message has no _ZTV* of its own, only _ZTI @0x3b6090 (8B root),
// cf. ssio_double_message.h / ssio_message.h). Canonical declarations
// incl. flag_string==2 and the 12B layout (std::string _v @+0x08) live
// in ff_batch10_ssio.cpp; this scaffold only names the derived class.
#include <map>
#include <string>
#include <vector>

namespace ssio {
class message {
public:
    virtual ~message();
    virtual bool get_bool() const;
    virtual int get_int() const;
    virtual double get_double() const;
    virtual std::string get_string() const;
    virtual std::string get_binary() const;
    // Return types below are stub-typed: .symtab carries no
    // return-type encoding, so vector/map element types are
    // unverified here; slot order/constness is binary-verified
    // (cf. ssio_double_message.h).
    virtual std::vector<std::string> get_vector() const;
    virtual std::vector<std::string> &get_vector();
    virtual std::map<std::string, std::string> get_map() const;
    virtual std::map<std::string, std::string> &get_map();
};
class string_message : public message /* +0x0 */ {
public:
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

#endif // REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
