#ifndef REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
#define REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003b60f0) & vtable (_ZTV @ 0x003b64a0)
class ssio::string_message : public ssio::message /* +0x0 */ {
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

#endif // REBREW_SCAFFOLD_SSIO_STRING_MESSAGE_H
