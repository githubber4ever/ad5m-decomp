#ifndef REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
#define REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
#include <stdint.h>
#include <pthread.h>
#include <string>
#include <vector>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0060b848) & vtable (_ZTV @ 0x0060b830)
// _ZTI @0x60b848 (12B __si_class_type_info, name _ZTSN5ffsdk13NetworkServerE
// @0x60b854): base _ZTIN5ffsdk10CommServerE @0x60aaf8. _ZTV @0x60b830 (24B:
// 2 header words + 4 slots below) vs base _ZTVN5ffsdk10CommServerE @0x60aac0
// (24B abstract: D1/D0 null, start/stop pure). Canonical layout ctor
// @0x278f58 (ffsdk.cpp/ff_batch9_o0_sdk2.cpp): CommServer head +0x00..0x0f,
// m_flag +0x10, m_bufSize +0x14, m_ip +0x18, m_port +0x1c, m_backlog +0x20;
// static crcTable uint32_t[256] @0x6a2808 (1024B .bss).
namespace ffsdk {
struct DeviceEvent;
class Mutex;
// Base head only (vptr/mode/mutex/listener, sizeof 0x10 per ffsdk.cpp
// CommServer): enough for the `public CommServer` spelling to compile
// standalone. Do not include together with ffsdk_CommServer.h: both
// define ffsdk::CommServer (the latter scaffold-only, and itself
// uncompilable standalone as `class ffsdk::CommServer` without a
// prior namespace declaration).
#ifndef REBREW_SCAFFOLD_FFSDK_COMMSERVER_STANDALONE_HEAD
#define REBREW_SCAFFOLD_FFSDK_COMMSERVER_STANDALONE_HEAD
class CommServer {
public:
    // _ZTVN5ffsdk10CommServerE @0x60aac0 24B .rodata: slots D1/D0 null,
    // start/stop pure (__cxa_pure_virtual); _ZTIN5ffsdk10CommServerE
    // @0x60aaf8 8B __class_type_info (no single base). Head 0x10B:
    // vptr+0x00, m_mode+0x04, m_mutex+0x08, m_listener+0x0c (ffsdk.cpp).
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    enum CommMode { MODE_CMD = 0, MODE_DATA = 1 };
    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08 (ffsdk.cpp canonical; was void*)
    class CommListener {
    public:
        // _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8 32B .rodata:
        // [0, _ZTI@0x60ab18, D1=0, D0=0, cmdReceived@0x2723f0,
        // __cxa_pure_virtual, deviceEvent@0x27242c, cmd_default@0x272440]
        // (vptr+0x14=slot5 cmd_default, called from cmdReceived
        // @0x2723f0; slot3 pure is dataReceived). Virtual order below
        // matches slots 0..5: D1/D0 implicit pair, cmdReceived,
        // dataReceived(pure), deviceEvent, cmd_default (ffsdk.cpp).
        // .data globals (sec25/.data, 32B=8x4B each):
        // MachineStatusMsg @0x6a07c0, MotionModeMsg @0x6a07e0 --
        // 8x const char* tables into .rodata strings ("READY",
        // "BUILDING", ... @0x60a83c...), not .bss/singletons and
        // not void* (element VA words verified in firmwareExe .data).
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
        CommListener();
        // Ctor @0x2723c4 (str vptr,[r3]; 0@[r3,#4]/[r3,#8]) zeroes two
        // 4B slots after the vptr; names unattested (canonical
        // ff_batch9_o0_sdk.cpp CommListener, RELOC-verified there).
        void *m_a; // +0x04 (0-initialised in ctor)
        void *m_b; // +0x08 (0-initialised in ctor)
    };
    CommListener *m_listener; // +0x0c
    int mode() const;
    void setMode(CommMode mode);
    void setListener(CommListener *listener);
    void notifyListener(const std::string &ip, int port,
                        const std::string &cmd, std::string &rsp);
};
#endif // REBREW_SCAFFOLD_FFSDK_COMMSERVER_STANDALONE_HEAD
class NetworkServer : public CommServer /* +0x0 */ {
public:
    // _ZN5ffsdk13NetworkServer8crcTableE @0x6a2808 1024B .bss sec26.
    static uint32_t crcTable[256];
    // Head per ctor @0x278f58: m_flag+0x10, m_bufSize+0x14, m_ip+0x18
    // (std::string 4B old-ABI ptr), m_port+0x1c,
    // m_backlog/maxConnection slot+0x20, tail m_fd+0x24/m_thread+0x28/
    // m_conns+0x2c (ffsdk.cpp/ff_batch9_o0_sdk2.cpp canonical; tail was
    // omitted here, understating sizeof). Ctor @0x278f58 constructs
    // the +0x2c vector via _ZNSt6vectorImSaImEEC1Ev @0x279f18, i.e.
    // std::vector<pthread_t> canonical in defining TUs
    // (pthread_t is 4B unsigned long here, mangling as `m`;
    // layout/size unchanged, only the spelling and any
    // rebrew-matched vector ctor differ accordingly).
    // sizeof in this header spelling is 0x38 (12B vector).
    // Virtual start/stop override
    // CommServer pure slots 2/3 (_ZTV @0x60b830 slots @0x2790c4/@0x27917c).
    bool m_flag;     // +0x10
    int m_bufSize;   // +0x14
    std::string m_ip; // +0x18 (4B old-ABI; was void* standalone spelling)
    unsigned int m_port; // +0x1c
    int m_backlog;   // +0x20 (setMaxConnection/maxConnection slot)
    int m_fd;        // +0x24
    pthread_t m_thread; // +0x28
    std::vector<pthread_t> m_conns; // +0x2c (ctor vector cluster @0x279f18)
    NetworkServer(const std::string &ip, unsigned int port, bool flag, int bufSize);
    virtual ~NetworkServer();
    void setMaxConnection(int maxConn);
    int maxConnection();
    int startup();
    static uint32_t crc32(const char *data, int len);
    virtual int start();
    virtual int stop();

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
// FirmwareExe is ILP32 (Linaro 4.9.4 arm-linux-gnueabi): std::string is
// the 4B old-ABI pointer and std::vector 12B there. Host LP64 hosts
// (x86_64 g++) size those at 32B/24B and would fail every pin below
// despite identical source offsets, so pin only on ILP32 targets.
#if defined(__SIZEOF_POINTER__) && (__SIZEOF_POINTER__ == 4)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char ffsdk_cl_assert_m_a[( __builtin_offsetof(ffsdk::CommServer::CommListener, m_a) == 0x04) ? 1 : -1];
typedef char ffsdk_cl_assert_m_b[( __builtin_offsetof(ffsdk::CommServer::CommListener, m_b) == 0x08) ? 1 : -1];
typedef char ffsdk_cl_assert_size[(sizeof(ffsdk::CommServer::CommListener) == 0x0c) ? 1 : -1];
typedef char ffsdk_ns_assert_thread[( __builtin_offsetof(ffsdk::NetworkServer, m_thread) == 0x28) ? 1 : -1];
typedef char ffsdk_ns_assert_conns[( __builtin_offsetof(ffsdk::NetworkServer, m_conns) == 0x2c) ? 1 : -1];
typedef char ffsdk_ns_assert_size[(sizeof(ffsdk::NetworkServer) == 0x38) ? 1 : -1];
#pragma GCC diagnostic pop
#endif
} // namespace ffsdk

#endif // REBREW_SCAFFOLD_FFSDK_NETWORKSERVER_H
