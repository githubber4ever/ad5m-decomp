#ifndef REBREW_SCAFFOLD_SSIO_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b6090, 8B .rodata, no base) &
// vtable (_ZTV @ 0x00000000 -- none: abstract base, no _ZTVN4ssio7messageE
// in .symtab; derived _ZTVN4ssio{11int,14double,14string,object}_messageE
// @0x3b6430/0x3b6468/0x3b64a0/0x3b64d8, 52B each, hold the 11-slot virtual
// order D1/D0/get_bool/get_int/get_double/get_string/get_binary/
// get_vector-const/get_vector/get_map-const/get_map -- see
// ssio_int_message.h etc. Base getters are the virtual defaults those
// slots fall back to; canonical declarations in ff_batch10_ssio.cpp.)
// Attribution: ssio::message::* rows are first-party FUNCTION
// (ff_batch10_ssio.cpp, kind=FUNCTION, -O2 -std=gnu++11), never
// LIBRARY. The socket.io-client-cpp transport itself is DT_NEEDED
// (libssioclient_arm.so.1, /opt/cloud/socketio/lib/, see
// DEPENDENCIES.md) with zero static .symtab definitions, so no
// ssio symbol may be matched against toolchain/third_party
// archives as LIBRARY.
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace ssio {
class message {
public:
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
    typedef std::vector<ptr> list;

    flag _flag; // +0x04 (vptr +0x00; sizeof 8, ff_batch10_ssio.cpp layout)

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
    // --- Discovered methods (.symtab) ---
    // 0x0016af70 (2 B) _ZN4ssio7messageD1Ev
    //   ssio::message::~message();
    // 0x0016af70 (2 B) _ZN4ssio7messageD2Ev
    //   ssio::message::~message();
    // 0x0016aff4 (12 B) _ZN4ssio7messageD0Ev
    //   ssio::message::~message();
    // 0x0016b068 (32 B) _ZN4ssio7message10get_vectorEv
    //   ssio::message::get_vector();
    // 0x0016b088 (32 B) _ZNK4ssio7message10get_vectorEv
    //   ssio::message::get_vector() const;
    // 0x0016b0a8 (32 B) _ZNK4ssio7message10get_binaryEv
    //   ssio::message::get_binary() const;
    // 0x0016b0c8 (32 B) _ZNK4ssio7message10get_stringEv
    //   ssio::message::get_string() const;
    // 0x0016b0e8 (32 B) _ZNK4ssio7message10get_doubleEv
    //   ssio::message::get_double() const;
    // 0x0016b108 (32 B) _ZNK4ssio7message7get_intEv
    //   ssio::message::get_int() const;
    // 0x0016b128 (32 B) _ZNK4ssio7message8get_boolEv
    //   ssio::message::get_bool() const;
    // 0x0016b148 (32 B) _ZN4ssio7message7get_mapEv
    //   ssio::message::get_map();
    // 0x0016b168 (32 B) _ZNK4ssio7message7get_mapEv
    //   ssio::message::get_map() const;
};
} // namespace ssio

typedef char rebrew_assert_ssio_message_sizeof[(sizeof(ssio::message) == 8) ? 1 : -1];

#endif // REBREW_SCAFFOLD_SSIO_MESSAGE_H
