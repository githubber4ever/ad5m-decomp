#ifndef REBREW_SCAFFOLD_SSIO_OBJECT_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_OBJECT_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b6114) & vtable (_ZTV @ 0x003b64d8)
class ssio::object_message : public ssio::message /* +0x0 */ {
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0016b73c: ssio::object_message::~object_message()
    // slot[ 1] @ 0x0016b754: ssio::object_message::~object_message()
    // slot[ 2] @ 0x0016b128: ssio::message::get_bool() const
    // slot[ 3] @ 0x0016b108: ssio::message::get_int() const
    // slot[ 4] @ 0x0016b0e8: ssio::message::get_double() const
    // slot[ 5] @ 0x0016b0c8: ssio::message::get_string() const
    // slot[ 6] @ 0x0016b0a8: ssio::message::get_binary() const
    // slot[ 7] @ 0x0016b088: ssio::message::get_vector() const
    // slot[ 8] @ 0x0016b068: ssio::message::get_vector()
    // slot[ 9] @ 0x0016af98: ssio::object_message::get_map() const
    // slot[10] @ 0x0016af94: ssio::object_message::get_map()

    // --- Discovered methods (.symtab) ---
    // 0x0016af94 (4 B) _ZN4ssio14object_message7get_mapEv
    //   ssio::object_message::get_map();
    // 0x0016af98 (4 B) _ZNK4ssio14object_message7get_mapEv
    //   ssio::object_message::get_map() const;
    // 0x0016b73c (24 B) _ZN4ssio14object_messageD1Ev
    //   ssio::object_message::~object_message();
    // 0x0016b73c (24 B) _ZN4ssio14object_messageD2Ev
    //   ssio::object_message::~object_message();
    // 0x0016b754 (32 B) _ZN4ssio14object_messageD0Ev
    //   ssio::object_message::~object_message();
};

#endif // REBREW_SCAFFOLD_SSIO_OBJECT_MESSAGE_H
