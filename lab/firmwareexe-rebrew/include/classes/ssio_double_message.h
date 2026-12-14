#ifndef REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60cc) & vtable (_ZTV @ 0x003b6468)
class ssio::double_message : public ssio::message /* +0x0 */ {
public:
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

#endif // REBREW_SCAFFOLD_SSIO_DOUBLE_MESSAGE_H
