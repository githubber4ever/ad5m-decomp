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
#include <stddef.h>
#include <stdint.h>
#include <string>

namespace ffsdk {
struct DeviceEvent;
class Mutex;
class CommServer {
public:
    // Enumerators MODE_CMD/MODE_DATA at 0/1 per ffsdk.cpp canonical
    // (mode() @0x272594 returns m_mode; setMode @0x2725ac stores arg).
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };
    class CommListener {
    public:
        // Instance: vptr +0x00, m_a +0x04, m_b +0x08 (sizeof 0x0c,
        // ctor @0x2723c4 zero-stores both; see
        // ffsdk_CommServer_CommListener.h canonical). Statics are
        // 8x const char* tables, not std::string: .symtab OBJECT
        // GLOBAL sec25 .data 32B each -- MachineStatusMsg
        // @0x6a07c0 (READY/BUILDING/.../HEAT_SHUTDOWN), MotionModeMsg
        // @0x6a07e0 (READY/MOVING/...); .data words verified vs
        // .rodata string VAs.
        static const char *MachineStatusMsg[8];
        static const char *MotionModeMsg[8];
        CommListener();
        // _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8 (32B
        // .rodata, ZTI @0x60ab18): slots 0/1 (virtual dtor D1/D0)
        // are null in the binary (no CommListener D1/D2/D0 symbol
        // in .symtab), slot[2]=cmdReceived @0x2723f0-code 0x2723f1
        // (58B concrete), slot[3]=__cxa_pure_virtual (dataReceived
        // pure; no base body, ServerListener override @0xffc64),
        // slot[4]=deviceEvent @0x27242c, slot[5]=cmd_default
        // @0x272440. Order/purity below match exactly (probe-emitted
        // vtable .rel.rodata: cmdReceived@+0x10, pure@+0x14,
        // deviceEvent@+0x18, cmd_default@+0x1c, dtor slots zero).
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
        // NOTE: no m_a/m_b data members declared here (cf.
        // ffsdk_CommServer_CommListener.h canonical standalone
        // spelling, sizeof 0x0c with m_a@+0x04/m_b@+0x08 per ctor
        // @0x2723c4). This header is ServerListener's secondary-base
        // spelling: inheriting the 12B standalone layout would push
        // ServerListener's tail +8 (vptr@+0x08 then m_a@+0x0c would
        // duplicate m_listenerWord0c/+0x10). Canonical derived TU
        // (polar_flash_client.cpp) keeps the base vptr-only and
        // spells those slots as ServerListener members.
        // Verified probe: adding m_a/m_b here shifts every
        // ServerListener offset pin (m_file/timers) +8.
    };
    CommServer();
    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    // Head per ctor @0x2724f0: vptr +0x00, mode 0 str [this,#4]
    // @0x272502, new Mutex(0x18) str [this,#8] @0x272514, listener 0
    // str [this,#0xc] @0x27251a (ffsdk.cpp CommServer layout).
    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08 (ffsdk::Mutex*)
    CommListener *m_listener; // +0x0c
    // Return type int per canonical TUs (ffsdk.cpp:100,
    // ff_batch8_ffsdk2.cpp:112 `int mode() const`); return type
    // is not mangled, so CommMode would mangle identically but
    // has no TU evidence. setMode(CommMode) is mangled
    // (_ZN5ffsdk10CommServer7setModeENS0_8CommModeE).
    int mode() const;
    void setMode(CommMode mode);
    void setListener(CommListener *listener);
    void parseCommand(const std::string &ip, std::string &cmd, int &code, std::string &param);
    void notifyDeviceRemoved(const DeviceEvent &event);
    void notifyListener(const char *data, int len);
    void notifyListener(const std::string &ip, int port,
                        const std::string &cmd, std::string &rsp);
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
} // namespace ffsdk

// Offset pins (fail compile on drift; emit no code): ctor
// @0x2724f0 mode/new-Mutex/listener stores @+0x04/+0x08/+0x0c.
// Spelled offsetof (not __builtin_offsetof): identical constant
// on Linaro 4.9.4; -Winvalid-offsetof still fires (polymorphic
// type, GCC 4.9 offsetof limitation) -- warning only, pin holds.
typedef char commserver_assert_mode[(offsetof(ffsdk::CommServer, m_mode) == 0x04) ? 1 : -1];
typedef char commserver_assert_mutex[(offsetof(ffsdk::CommServer, m_mutex) == 0x08) ? 1 : -1];
typedef char commserver_assert_listener[(offsetof(ffsdk::CommServer, m_listener) == 0x0c) ? 1 : -1];
typedef char commserver_assert_size[(sizeof(ffsdk::CommServer) == 0x10) ? 1 : -1];

#endif // REBREW_SCAFFOLD_FFSDK_COMMSERVER_H
