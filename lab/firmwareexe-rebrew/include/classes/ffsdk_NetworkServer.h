#ifndef REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
#define REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0060b848) & vtable (_ZTV @ 0x0060b830)
// _ZTI @0x60b848 (12B __si_class_type_info, name _ZTSN5ffsdk13NetworkServerE
// @0x60b854): base _ZTIN5ffsdk10CommServerE @0x60aaf8. _ZTV @0x60b830 (24B:
// 2 header words + 4 slots below) vs base _ZTVN5ffsdk10CommServerE @0x60aac0
// (24B abstract: D1/D0 null, start/stop pure). Canonical layout ctor
// @0x278f58 (ffsdk.cpp/ff_batch9_o0_sdk2.cpp): CommServer head +0x00..0x0f,
// m_flag +0x10, m_bufSize +0x14, m_ip +0x18, m_port +0x1c, m_backlog +0x20;
// static crcTable uint32_t[256] @0x6a2808 (1024B .bss).
namespace ffsdk {
// Base head only (vptr/mode/mutex/listener, sizeof 0x10 per ffsdk.cpp
// CommServer): enough for the `public CommServer` spelling to compile
// standalone; full CommServer declaration stays in ffsdk_CommServer.h.
class CommServer {
public:
    virtual ~CommServer();
};
class NetworkServer : public CommServer /* +0x0 */ {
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
} // namespace ffsdk

#endif // REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
