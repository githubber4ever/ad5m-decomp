#ifndef REBREW_SCAFFOLD_FFSDK_COMMSERVER_H
#define REBREW_SCAFFOLD_FFSDK_COMMSERVER_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0060aaf8, 8B OBJECT GLOBAL sec15 .rodata) & vtable (_ZTV @ 0x0060aac0, 24B OBJECT GLOBAL sec15 .rodata)
class ffsdk::CommServer {
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0060aac8: 0x00000000 (null in binary; D1/D2 @ 0x00272538 and D0 @ 0x00272574 exist in .symtab but are not in this base vtable -- cf. derived NetworkServer _ZTV @ 0x0060b830 slots 0/1 populated)
    // slot[ 1] @ 0x0060aad0: 0x00000000 (null in binary, same note as slot 0)
    // slot[ 2] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 3] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3

    // --- Discovered methods (.symtab) ---
    // 0x002724f0 (72 B) _ZN5ffsdk10CommServerC1Ev
    //   ffsdk::CommServer::CommServer();
    // 0x002724f0 (72 B) _ZN5ffsdk10CommServerC2Ev
    //   ffsdk::CommServer::CommServer();
    // 0x00272538 (60 B) _ZN5ffsdk10CommServerD1Ev
    //   ffsdk::CommServer::~CommServer();
    // 0x00272538 (60 B) _ZN5ffsdk10CommServerD2Ev
    //   ffsdk::CommServer::~CommServer();
    // 0x00272574 (30 B) _ZN5ffsdk10CommServerD0Ev
    //   ffsdk::CommServer::~CommServer();
    // 0x00272594 (22 B) _ZNK5ffsdk10CommServer4modeEv
    //   ffsdk::CommServer::mode() const;
    // 0x002725ac (48 B) _ZN5ffsdk10CommServer7setModeENS0_8CommModeE
    //   ffsdk::CommServer::setMode(ffsdk::CommServer::CommMode);
    // 0x002725dc (24 B) _ZN5ffsdk10CommServer11setListenerEPNS0_12CommListenerE
    //   ffsdk::CommServer::setListener(ffsdk::CommServer::CommListener*);
    // 0x002725f4 (598 B) _ZN5ffsdk10CommServer12parseCommandERKSsRSsRiS3_
    //   ffsdk::CommServer::parseCommand(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, int&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x0027284c (52 B) _ZN5ffsdk10CommServer19notifyDeviceRemovedERKNS_11DeviceEventE
    //   ffsdk::CommServer::notifyDeviceRemoved(ffsdk::DeviceEvent const&);
    // 0x00272880 (94 B) _ZN5ffsdk10CommServer14notifyListenerEPKci
    //   ffsdk::CommServer::notifyListener(char const*, int);
    // 0x002728e0 (64 B) _ZN5ffsdk10CommServer14notifyListenerERKSsiS2_RSs
    //   ffsdk::CommServer::notifyListener(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
};

#endif // REBREW_SCAFFOLD_FFSDK_COMMSERVER_H
