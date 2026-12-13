// FileHandle ctor/handle/autoClose/setAutoClose (-O0 ffsdk TU).
// Bodies also exist unanchored in ff_batch8_ffsdk.cpp
// (consolidated there in d701492). The rebrew-functions.toml bindings
// name this file, and `rebrew source binding rebind` rejects .cpp
// replacements here (discovery defaults to .c sources), so anchored
// definitions stay here until rehome works; delete the ff_batch8_ffsdk
// copies when rebinding lands.

namespace ffsdk {

class FileHandle {
public:
    int m_fd;        // +0x00 (canonical name in ff_batch8_ffsdk.cpp /
                     // ff_batch11_o0_socket.cpp / ff_batch10_o0_sdk.cpp)
    bool m_autoClose; // +0x04

    FileHandle(int fd, bool autoClose);
    // Non-virtual dtor declared to match the canonical FileHandle
    // spelling in ff_batch8_ffsdk.cpp/ff_batch10_o0_sdk.cpp/
    // ff_batch11_o0_socket.cpp (_ZN5ffsdk10FileHandleD1Ev @0x2a2d14,
    // closes fd when m_autoClose); definition stays in ff_batch8_ffsdk.cpp.
    ~FileHandle();
    int handle() const;
    bool autoClose() const;
    void setAutoClose(bool autoClose);
};

} // namespace ffsdk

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
