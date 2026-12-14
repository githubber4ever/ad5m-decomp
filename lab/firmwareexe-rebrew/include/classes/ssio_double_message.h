#ifndef REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60cc) & vtable (_ZTV @ 0x003b6468)
// _ZTIN4ssio14double_messageE @0x3b60cc (12B OBJECT WEAK .rodata):
// {vtable-for-__si_class_type_info @0x6a1508 (word +8 of
// _ZTVN10__cxxabiv120__si_class_type_infoE @0x6a1500),
// _ZTSN4ssio14double_messageE @0x3b60d8,
// base _ZTIN4ssio7messageE @0x3b6090}; _ZTVN4ssio14double_messageE
// @0x3b6468 (52B OBJECT WEAK .rodata): header {0, _ZTIN4ssio14double_messageE},
// slots D1/D0/get_bool/get_int/get_double/get_string/get_binary/
// get_vector-const/get_vector/get_map-const/get_map (binary-verified;
// ssio::message has no _ZTV* of its own, only _ZTIN4ssio7messageE
// @0x3b6090 (8B OBJECT WEAK .rodata root: word0 = vtable-for-
// __class_type_info @0x6a1360, word1 = _ZTSN4ssio7messageE @0x3b6098)).
// Canonical declarations incl. flag_string==2, ptr/list aliases and
// the 16B double_message layout (double _v @+0x08) live in
// ff_batch10_ssio.cpp; this header mirrors them (no TU includes it).
namespace ssio {
class message {
public:
    typedef std::shared_ptr<message> ptr;
    typedef std::vector<ptr> list;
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
    flag _flag; // +0x04 (base 8B: vptr +0x00, _flag +0x04)
    explicit message(flag f) : _flag(f) {}
    virtual ~message();
    virtual bool get_bool() const;
    virtual int64_t get_int() const;
    virtual double get_double() const;
    virtual const std::string &get_string() const;
    virtual const std::shared_ptr<const std::string> &get_binary() const;
    // Canonical return types (ff_batch10_ssio.cpp, confirmed by
    // __PRETTY_FUNCTION__ strings in firmwareExe .rodata, e.g.
    // _ZZN4ssio7message10get_vectorEvE19__PRETTY_FUNCTION__):
    // get_vector/get_map return refs to ptr containers, not values.
    virtual const std::vector<ptr> &get_vector() const;
    virtual std::vector<ptr> &get_vector();
    virtual const std::map<std::string, ptr> &get_map() const;
    virtual std::map<std::string, ptr> &get_map();
};
class double_message : public message /* +0x0 */ {
public:
    double _v; // +0x08 (ldrd [r0,#8] @0x16af88; 16B total)
    explicit double_message(double v) : message(flag_double), _v(v) {}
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
    ~double_message();
    double get_double() const;
};
} // namespace ssio

#endif // REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H
