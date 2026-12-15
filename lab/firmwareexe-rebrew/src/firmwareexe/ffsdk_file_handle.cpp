// FileHandle ctor/handle/autoClose/setAutoClose (-O0 ffsdk TU).
// Sole anchored definitions of these 4 VAs (0x002a2cec..0x002a2d68,
// VA-contiguous with ~FileHandle @0x002a2d14 in ff_batch8_ffsdk.cpp,
// same -O0 flags); unanchored duplicate bodies formerly in
// ff_batch8_ffsdk.cpp were removed there, so each VA has exactly one
// definition. The rebrew-functions.toml bindings name this file, and
// `rebrew source binding rebind` rejects .cpp replacements here
// (discovery defaults to .c sources) and `source rehome` refuses
// qualified C++ names (re-verified 2026-12-14, rebrew 6.154.0), so
// anchored definitions stay here until rehome works for .cpp TUs.
// Consolidation re-verified 2026-12-14 (rebrew per-file
// --no-promote: 4/4 EXACT): stock STT_FILE FileHandle.cpp block
// is this file's 4 VAs interleaved with ~FileHandle @0x002a2d14
// (anchored in ff_batch8_ffsdk.cpp, same -O0 flags — merging
// that body here would need a toml rehome, out of scope; the
// -O0 ffsdk TU is NOT merged with any -O2 Qt TU). Bodies in
// strict VA order, no VA moved, no duplicate VA.

namespace ffsdk {

class FileHandle {
public:
    int m_fd;        // +0x00 (canonical name in ff_batch8_ffsdk.cpp /
                     // ff_batch11_o0_socket.cpp / ff_batch10_o0_sdk.cpp)
    bool m_autoClose; // +0x04

    FileHandle(int fd, bool autoClose);
    // Non-virtual dtor declared to match the canonical FileHandle
    // spelling in ff_batch8_ffsdk.cpp/ff_batch10_o0_sdk.cpp/
    // ff_batch11_o0_socket.cpp (_ZN5ffsdk10FileHandleD1Ev @0x2a2d15 (.symtab, Thumb bit set),
    // closes fd when m_autoClose); definition stays in ff_batch8_ffsdk.cpp.
    ~FileHandle();
    int handle() const;
    bool autoClose() const;
    void setAutoClose(bool autoClose);
};

} // namespace ffsdk

// Offset pins (canonical layout in ff_batch8_ffsdk.cpp:510):
// m_fd @+0x00 (handle() @0x2a2d38), m_autoClose @+0x04
// (autoClose() @0x2a2d50, setAutoClose @0x2a2d68). Stock has no
// _ZTV/_ZTI for FileHandle (non-polymorphic; .symtab lists only
// C1/C2/D1/D2/handle/autoClose/setAutoClose FUNC symbols).
// Binary: C1 @0x2a2cec str fd->[this], strb autoClose->[this,#4];
// D1 @0x2a2d15 (.symtab, Thumb bit set) ldrb [this,#4] gates close(ldr [this]); handle()
// @0x2d38 ldr [this]; autoClose() @0x2a2d50 ldrb [this,#4];
// setAutoClose @0x2a2d68 strb ->[this,#4]. Identical spelling in
// ff_batch8_ffsdk.cpp / ff_batch10_o0_sdk.cpp / ff_batch11_o0_socket.cpp.
typedef char FileHandle_m_fd_at_0x00[__builtin_offsetof(ffsdk::FileHandle, m_fd) == 0x00 ? 1 : -1];
typedef char FileHandle_m_autoClose_at_0x04[__builtin_offsetof(ffsdk::FileHandle, m_autoClose) == 0x04 ? 1 : -1];
typedef char FileHandle_size_must_be_0x08[sizeof(ffsdk::FileHandle) == 0x08 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x002a2cec
// SYMBOL: _ZN5ffsdk10FileHandleC1Eib
ffsdk::FileHandle::FileHandle(int fd, bool autoClose)
    : m_fd(fd), m_autoClose(autoClose)
{
}

// ADDRESS: FIRMWAREEXE 0x002a2d38
// SYMBOL: _ZNK5ffsdk10FileHandle6handleEv
int ffsdk::FileHandle::handle() const
{
    return m_fd;
}

// ADDRESS: FIRMWAREEXE 0x002a2d50
// SYMBOL: _ZNK5ffsdk10FileHandle9autoCloseEv
bool ffsdk::FileHandle::autoClose() const
{
    return m_autoClose;
}

// ADDRESS: FIRMWAREEXE 0x002a2d68
// SYMBOL: _ZN5ffsdk10FileHandle12setAutoCloseEb
void ffsdk::FileHandle::setAutoClose(bool autoClose)
{
    m_autoClose = autoClose;
}
