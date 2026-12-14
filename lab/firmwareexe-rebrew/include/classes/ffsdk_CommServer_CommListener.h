#ifndef REBREW_SCAFFOLD_FFSDK_COMMSERVER_COMMLISTENER_H
#define REBREW_SCAFFOLD_FFSDK_COMMSERVER_COMMLISTENER_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0060ab18) & vtable (_ZTV @ 0x0060aad8)
class ffsdk::CommServer::CommListener {
public:
    // --- Virtual table slots ---
    // slot[ 2] @ 0x002723f0: ffsdk::CommServer::CommListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&)
    // slot[ 3] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3
    // slot[ 4] @ 0x0027242c: ffsdk::CommServer::CommListener::deviceEvent(ffsdk::DeviceEvent const&)
    // slot[ 5] @ 0x00272440: ffsdk::CommServer::CommListener::cmd_default(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)

    // --- Discovered methods (.symtab) ---
    // 0x002723c4 (44 B) _ZN5ffsdk10CommServer12CommListenerC2Ev
    //   ffsdk::CommServer::CommListener::CommListener();
    // 0x002723c4 (44 B) _ZN5ffsdk10CommServer12CommListenerC1Ev
    //   ffsdk::CommServer::CommListener::CommListener();
    // 0x002723f0 (58 B) _ZN5ffsdk10CommServer12CommListener11cmdReceivedERKSsiS3_RSsRb
    //   ffsdk::CommServer::CommListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&);
    // 0x0027242c (18 B) _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
    //   ffsdk::CommServer::CommListener::deviceEvent(ffsdk::DeviceEvent const&);
    // 0x00272440 (174 B) _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
    //   ffsdk::CommServer::CommListener::cmd_default(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
};

#endif // REBREW_SCAFFOLD_FFSDK_COMMSERVER_COMMLISTENER_H
