#ifndef REBREW_SCAFFOLD_MQTT_EXCEPTION_H
#define REBREW_SCAFFOLD_MQTT_EXCEPTION_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x00398160) & vtable (_ZTV @ 0x00398270)
class mqtt::exception : public std::runtime_error@@GLIBCXX_3.4 /* +0x0 */ {
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x000430f8: mqtt::exception::~exception()
    // slot[ 1] @ 0x00043260: mqtt::exception::~exception()
    // slot[ 2] @ 0x0002ef20: std::runtime_error::what() const@@GLIBCXX_3.4

    // --- Discovered methods (.symtab) ---
    // 0x000430f8 (108 B) _ZN4mqtt9exceptionD2Ev
    //   mqtt::exception::~exception();
    // 0x000430f8 (108 B) _ZN4mqtt9exceptionD1Ev
    //   mqtt::exception::~exception();
    // 0x00043260 (112 B) _ZN4mqtt9exceptionD0Ev
    //   mqtt::exception::~exception();
    // 0x00043894 (1000 B) _ZN4mqtt9exceptionC2EiNS_10ReasonCodeERKSs
    //   mqtt::exception::exception(int, mqtt::ReasonCode, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00043894 (1000 B) _ZN4mqtt9exceptionC1EiNS_10ReasonCodeERKSs
    //   mqtt::exception::exception(int, mqtt::ReasonCode, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00375e78 (580 B) _ZN4mqtt9exception15printable_errorEiiRKSs
    //   mqtt::exception::printable_error(int, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00376154 (212 B) _ZN4mqtt9exceptionC2Ei
    //   mqtt::exception::exception(int);
    // 0x00376154 (212 B) _ZN4mqtt9exceptionC1Ei
    //   mqtt::exception::exception(int);
    // 0x0037ad00 (680 B) _ZN4mqtt9exceptionC2EiRKSs
    //   mqtt::exception::exception(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0037ad00 (680 B) _ZN4mqtt9exceptionC1EiRKSs
    //   mqtt::exception::exception(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
};

#endif // REBREW_SCAFFOLD_MQTT_EXCEPTION_H
