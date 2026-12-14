#ifndef REBREW_SCAFFOLD_FFSDK_COMMSERVER_H
#define REBREW_SCAFFOLD_FFSDK_COMMSERVER_H

// Consolidation note (2026-12-14): ffsdk TU (CommServer.cpp
// STT_FILE, -O0). Bodies are split across -O0 batch TUs by exact
// cflags (bare -O0 vs -O0 -std=gnu++11), not one TU here:
// C1/C2 @0x002724f0 RELOC in ff_batch8_o0_extra.cpp, D1/D2
// @0x00272538 and D0 @0x00272574 RELOC in ff_batch8_ffsdk2.cpp,
// mode/setListener/notifyListener(RSs) @0x00272594/@0x002725dc/
// @0x002728e0 EXACT in ffsdk.cpp, setMode @0x002725ac RELOC in
// ff_batch8_ffsdk2.cpp, parseCommand @0x002725f4 RELOC in
// ff_batch10_o0_sdk.cpp, notifyDeviceRemoved @0x0027284c RELOC in
// ff_batch8_ffsdk.cpp, notifyListener(PKci) @0x00272880 RELOC in
// ff_batch8_ffsdk2.cpp. Base vtable (24 B) slots 0/1 are null in
// the binary (no D1/D0 entries); slots 2/3 are
// __cxa_pure_virtual. Header stays scaffold-only.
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
