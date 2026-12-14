#ifndef REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60f0) & vtable (_ZTV @ 0x003b64a0)
// _ZTIN4ssio14string_messageE @0x3b60f0 (12B OBJECT WEAK .rodata sec15):
// {vtable-for-__si_class_type_info @0x6a1508, _ZTSN4ssio14string_messageE
// @0x3b60fc (24B WEAK OBJECT sec15), base _ZTIN4ssio7messageE @0x3b6090};
// _ZTVN4ssio14string_messageE
// @0x3b64a0 (52B .rodata): header {0, _ZTIN4ssio14string_messageE},
// slots D1/D0/get_bool/get_int/get_double/get_string/get_binary/
// get_vector-const/get_vector/get_map-const/get_map (binary-verified;
// ssio::message has no _ZTV* of its own, only _ZTI @0x3b6090 (8B root),
// cf. ssio_double_message.h / ssio_message.h). Canonical declarations
// incl. flag_string==2 and the 12B layout (std::string _v @+0x08) live
// in ff_batch10_ssio.cpp; this scaffold only names the derived class.
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace ssio {
class message {
public:
    // Canonical ff_batch10_ssio.cpp (nested, order-only except
    // flag_string==2 pinned by create @0x16b4dc stores 2 at +0x04).
    enum flag {
        flag_integer,
        flag_double,
        flag_string = 2,
        flag_binary,
        flag_array,
        flag_object,
        flag_boolean,
        flag_null
    };
    typedef std::shared_ptr<message> ptr;
    typedef std::vector<ptr> list; // canonical ff_batch10_ssio.cpp alias
    flag _flag; // +0x04 (vptr @+0x00; base size 8B)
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
class string_message : public message /* +0x0 */ {
public:
    // Base message: vptr @+0x00 + _flag @+0x04 (8B); _v @+0x08,
    // 12B total (create allocs 12 @0x16b4d0).
    std::string _v;       // +0x08 (canonical ff_batch10_ssio.cpp; 12B total)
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

#endif // REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
