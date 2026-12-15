#ifndef REBREW_SCAFFOLD_FFSDK_COMMSERVER_COMMLISTENER_H
#define REBREW_SCAFFOLD_FFSDK_COMMSERVER_COMMLISTENER_H

#include <string>

namespace ffsdk {
struct DeviceEvent;
class CommServer {
public:
    class CommListener {
    public:
        // Class-statics (.symtab OBJECT GLOBAL sec25 .data 32B each,
        // 8x const char* tables, not std::string): MachineStatusMsg
        // _ZN5ffsdk10CommServer12CommListener16MachineStatusMsgE
        // @0x6a07c0 (READY/BUILDING/.../HEAT_SHUTDOWN), MotionModeMsg
        // ...13MotionModeMsgE @0x6a07e0 (READY/MOVING/...); .data words
        // verified vs .rodata string VAs. Prior 4B std::string claim
        // contradicted .symtab size 32.
        // Instance layout (canonical ff_batch9_o0_sdk.cpp, offsets
        // pinned there by static asserts; ctor @0x2723c4
        // objdump-verified): vptr +0x00, m_a +0x04 and m_b +0x08
        // (ctor zero-stores both; semantic names unattested, kept
        // opaque per no-guess rule), sizeof 0x0c on ARM32. Prior
        // "vptr-only (sizeof 4B)" claim contradicted ctor stores.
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
        void *m_a; // +0x04 (ctor @0x2723c4 zero-store; name unattested)
        void *m_b; // +0x08 (ctor @0x2723c4 zero-store; name unattested)
    };
}; // class CommServer
} // namespace ffsdk

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0060ab18, 8B __class_type_info)
// & vtable (_ZTVN5ffsdk10CommServer12CommListenerE @ 0x0060aad8, 32B
// OBJECT .rodata sec15). Slots 0-1 are null D1/D0: no
// _ZN5ffsdk10CommServer12CommListenerD[012]Ev symbols exist in
// .symtab, and virtual ~CommListener() in ffsdk.cpp/ff_batch8_ffsdk.cpp
// (all CommListener decls there) emits D1/D0 slots filled with 0 in
// stock because the dtor is never defined in the TU emitting the
// vtable; cmdReceived is therefore slot 2, not slot 0. Slot 3 is
// the pure dataReceived (ffsdk.cpp canonical; __cxa_pure_virtual).
// --- Virtual table slots ---
// slot[ 0] @ 0x00000000: (null D1 -- no CommListener::~CommListener symbol in .symtab)
// slot[ 1] @ 0x00000000: (null D0 -- no CommListener::~CommListener symbol in .symtab)
// slot[ 2] @ 0x002723f0: ffsdk::CommServer::CommListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&)
// slot[ 3] @ 0x000314dc: __cxa_pure_virtual@@CXXABI_1.3 (dataReceived)
// slot[ 4] @ 0x0027242c: ffsdk::CommServer::CommListener::deviceEvent(ffsdk::DeviceEvent const&)
// slot[ 5] @ 0x00272440: ffsdk::CommServer::CommListener::cmd_default(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)
// --- Discovered methods (.symtab) ---
// 0x002723c4 (44 B) _ZN5ffsdk10CommServer12CommListenerC2Ev
// 0x002723f0 (58 B) _ZN5ffsdk10CommServer12CommListener11cmdReceivedERKSsiS3_RSsRb
// 0x0027242c (18 B) _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
// 0x00272440 (174 B) _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
// Attribution (2026-12-14, re-verified 2026-12-15): CommListener::* rows are first-party
// FUNCTION, never LIBRARY. std::string helpers emitted by includers
// are LIBRARY candidates for match-lib only; do not anchor them here.
// Offset-verified pins (ctor @0x2723c4; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
// __builtin_offsetof on polymorphic class warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char commlistener_assert_m_a[( __builtin_offsetof(ffsdk::CommServer::CommListener, m_a) == 0x04) ? 1 : -1];
typedef char commlistener_assert_m_b[( __builtin_offsetof(ffsdk::CommServer::CommListener, m_b) == 0x08) ? 1 : -1];
typedef char commlistener_assert_size[(sizeof(ffsdk::CommServer::CommListener) == 0x0c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_FFSDK_COMMSERVER_COMMLISTENER_H
