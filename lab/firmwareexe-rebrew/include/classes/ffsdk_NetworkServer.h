#ifndef REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
#define REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0060b848) & vtable (_ZTV @ 0x0060b830)
class ffsdk::NetworkServer : public ffsdk::CommServer /* +0x0 */ {
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00279028: ffsdk::NetworkServer::~NetworkServer()
    // slot[ 1] @ 0x00279074: ffsdk::NetworkServer::~NetworkServer()
    // slot[ 2] @ 0x002790c4: ffsdk::NetworkServer::start()
    // slot[ 3] @ 0x0027917c: ffsdk::NetworkServer::stop()

    // --- Discovered methods (.symtab) ---
    // 0x00278f58 (208 B) _ZN5ffsdk13NetworkServerC1ERKSsjbi
    //   ffsdk::NetworkServer::NetworkServer(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, unsigned int, bool, int);
    // 0x00278f58 (208 B) _ZN5ffsdk13NetworkServerC2ERKSsjbi
    //   ffsdk::NetworkServer::NetworkServer(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, unsigned int, bool, int);
    // 0x00279028 (76 B) _ZN5ffsdk13NetworkServerD2Ev
    //   ffsdk::NetworkServer::~NetworkServer();
    // 0x00279028 (76 B) _ZN5ffsdk13NetworkServerD1Ev
    //   ffsdk::NetworkServer::~NetworkServer();
    // 0x00279074 (30 B) _ZN5ffsdk13NetworkServerD0Ev
    //   ffsdk::NetworkServer::~NetworkServer();
    // 0x00279094 (24 B) _ZN5ffsdk13NetworkServer16setMaxConnectionEi
    //   ffsdk::NetworkServer::setMaxConnection(int);
    // 0x002790ac (22 B) _ZN5ffsdk13NetworkServer13maxConnectionEv
    //   ffsdk::NetworkServer::maxConnection();
    // 0x002790c4 (184 B) _ZN5ffsdk13NetworkServer5startEv
    //   ffsdk::NetworkServer::start();
    // 0x0027917c (250 B) _ZN5ffsdk13NetworkServer4stopEv
    //   ffsdk::NetworkServer::stop();
    // 0x00279278 (364 B) _ZN5ffsdk13NetworkServer7startupEv
    //   ffsdk::NetworkServer::startup();
    // 0x002793e4 (88 B) _ZN5ffsdk13NetworkServer5crc32EPKci
    //   ffsdk::NetworkServer::crc32(char const*, int);
};

#endif // REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
