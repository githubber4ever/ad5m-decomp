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
namespace ssio {
class message {
public:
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

#endif // REBREW_SCAFFOLD_SSIO_MESSAGE_H
