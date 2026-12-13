#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <assert.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <functional>

// TU layout: consolidated -O0 ffsdk core (MutexLocker, IOBase, Utils,
// CommServer, FileManager, FileInfo, AsyncCopyParam, AsyncEntryListParam,
// NetworkSocket, Zip, FileHandle), anchored blocks in VA order (see
// 0x00275458..0x00278880). Do not merge with -O2 Qt TUs.
// Binding drift: 0x00273c20/0x00275540/0x002776d0/0x00278880 stored names
// in rebrew-functions.toml carry "(string)"/"(move)"/"(copy)" suffixes
// the anchor parser never produces, so rebrew skips those four records
// (23 of 27 anchors test). Bodies compile to stored sizes at -O0;
// unskip via `rebrew source binding rebind` (metadata-side fix, not a
// source change; cf. ff_batch8_o0_extra.cpp/ff_batch8_structs.cpp).
// FileHandle ctor/handle/autoClose/setAutoClose (0x002a2cec/0x002a2d38/
// 0x002a2d50/0x002a2d68) consolidated into the FileHandle block below
// (same -O0 ffsdk TU, VA-contiguous with ~FileHandle 0x002a2d14);
// anchors omitted pending `rebrew source rehome` (toml out of scope
// for this lane; precedent: ff_batch10_ui_core.cpp MainWindow block).

namespace ffsdk {

struct DeviceEvent;

// Forward declarations for VA-ordered blocks below:
// FileManager::~FileManager calls Utils::isThreadExists;
// AsyncEntryListParam's callback mentions FileInfo.
class Utils {
public:
    static bool isThreadExists(unsigned long tid);
};

struct FileInfo;

class Mutex {
public:
    pthread_mutex_t m_mutex; // 24 bytes
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

class CommServer {
public:
    // Canonical CommMode (ffsdk.cpp/ff_batch10_o0_sdk.cpp/
    // ff_batch11_o0_socket.cpp): MODE_CMD=0/MODE_DATA=1 attested by
    // mode()==MODE_CMD and setMode(MODE_DATA) there; ctor @0x2724f0
    // stores 0 at +4. MODE_NONE in older TUs named the same 0 slot.
    // m_mode stays int-sized at +0x04.
    enum CommMode {
        MODE_CMD = 0,
        MODE_DATA = 1
    };

    class CommListener {
    public:
        // Stock _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8, .rodata,
        // 32B: [0, _ZTI, D1=0, D0=0, cmdReceived@0x2723f0,
        // __cxa_pure_virtual, deviceEvent@0x27242c, cmd_default@0x272440].
        // deviceEvent is at vptr+0x10, as notifyDeviceRemoved emits
        // (ldr [vptr+16]); canonical layout in ffsdk.cpp/ff_batch9_o0_sdk.cpp.
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };

    void *vptr;               // +0x00 CommServer is polymorphic
                              // (ffsdk.cpp/ff_batch11_o0_socket.cpp
                              // virtual ~CommServer/start/stop; vptr
                              // slot, no vtable emitted by this TU)
    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08 (canonical in ff_batch8_ffsdk2.cpp)
    CommListener *m_listener; // +0x0c

    void setMode(CommMode mode);
    void notifyDeviceRemoved(const DeviceEvent &event);
};

// CommListener::cmd_default (VA 0x00272440) is bound in ffsdk.cpp and
// intentionally carries no ADDRESS annotation here; the definition is kept
// because this TU drives the -O0 measurement for that VA (see toml
// source_hash). Symbol: _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
int ffsdk::CommServer::CommListener::cmd_default(const std::string &ip, int port,
                                                  const std::string &cmd, std::string &rsp)
{
    char buf[1024];
    snprintf(buf, 1024, "CMD %s%i ", ip.c_str(), port);
    rsp = buf;
    if (!cmd.empty()) {
        rsp.append(cmd);
        rsp.append(" ");
    }
    rsp.append("Received.\r\n");
    rsp.append("ok\r\n");
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0027284c
// SYMBOL: _ZN5ffsdk10CommServer19notifyDeviceRemovedERKNS_11DeviceEventE
void ffsdk::CommServer::notifyDeviceRemoved(const DeviceEvent &event)
{
    setMode(MODE_CMD);
    if (m_listener != 0) {
        m_listener->deviceEvent(event);
    }
}

class FileManager {
public:
    std::string m_fileName; // +0x00
    pthread_t m_thread;     // +0x04

    FileManager();
    FileManager(const std::string &fileName);
    ~FileManager();
};

// ADDRESS: FIRMWAREEXE 0x00273c00
// SYMBOL: _ZN5ffsdk11FileManagerC1Ev
ffsdk::FileManager::FileManager()
    : m_fileName(), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c20
// SYMBOL: _ZN5ffsdk11FileManagerC1ERKSs
ffsdk::FileManager::FileManager(const std::string &fileName)
    : m_fileName(fileName), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c44
// SYMBOL: _ZN5ffsdk11FileManagerD1Ev
ffsdk::FileManager::~FileManager()
{
    if (Utils::isThreadExists(m_thread)) {
        pthread_join(m_thread, 0);
    }
}

// Canonical layout (ff_batch9_o0_sdk.cpp/ff_batch11_print_wifi.cpp):
// f0/f4/f8/s1/s2 are type/size/mtime/name/user (all 4B words on ARM32).

struct AsyncCopyParam {
    std::string src;
    std::string dst;
    std::function<void(int, int)> progressCb;
    std::function<void(int)> finishCb;

    AsyncCopyParam();
    ~AsyncCopyParam();
};

// ADDRESS: FIRMWAREEXE 0x00275458
// SYMBOL: _ZN5ffsdk14AsyncCopyParamC1Ev
ffsdk::AsyncCopyParam::AsyncCopyParam() {}

// Canonical layout (ff_batch8_o0_extra.cpp/ff_batch9_o0_sdk2.cpp):
// AsyncEntryListParam flags/dir are b0/b1/b2/dir (bools at +0x00..0x02,
// dir at +0x04; entryList passes param.dir/b0/b1/b2).

struct AsyncEntryListParam {
    bool b0;       // +0x00 (canonical b0/b1/b2/dir, ff_batch8_o0_extra.cpp)
    bool b1;       // +0x01
    bool b2;       // +0x02
    std::string dir; // +0x04
    std::string filter;
    std::vector<std::string> exts;
    std::function<void(int, const std::vector<FileInfo> &)> cb;

    AsyncEntryListParam();
    ~AsyncEntryListParam();
};

// ADDRESS: FIRMWAREEXE 0x002754bc
// SYMBOL: _ZN5ffsdk19AsyncEntryListParamC1Ev
ffsdk::AsyncEntryListParam::AsyncEntryListParam() {}

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10

    FileInfo();
    FileInfo(const FileInfo &other);
    FileInfo(FileInfo &&other);
    FileInfo &operator=(const FileInfo &other);
    FileInfo &operator=(FileInfo &&other);
};

// ADDRESS: FIRMWAREEXE 0x00275508
// SYMBOL: _ZN5ffsdk8FileInfoC1Ev
ffsdk::FileInfo::FileInfo() {}

// ADDRESS: FIRMWAREEXE 0x00275540
// SYMBOL: _ZN5ffsdk8FileInfoC1EOS0_
ffsdk::FileInfo::FileInfo(FileInfo &&other)
    : type(other.type), size(other.size), mtime(other.mtime),
      name(static_cast<std::string &&>(other.name)),
      user(static_cast<std::string &&>(other.user))
{
}

// ADDRESS: FIRMWAREEXE 0x0027560c
// SYMBOL: _ZN5ffsdk14AsyncCopyParamD1Ev
ffsdk::AsyncCopyParam::~AsyncCopyParam() {}

// ADDRESS: FIRMWAREEXE 0x002756e0
// SYMBOL: _ZN5ffsdk19AsyncEntryListParamD1Ev
ffsdk::AsyncEntryListParam::~AsyncEntryListParam() {}

// ADDRESS: FIRMWAREEXE 0x002776d0
// SYMBOL: _ZN5ffsdk8FileInfoaSEOS0_
FileInfo &ffsdk::FileInfo::operator=(FileInfo &&other) {
    type = other.type;
    size = other.size;
    mtime = other.mtime;
    name = static_cast<std::string &&>(other.name);
    user = static_cast<std::string &&>(other.user);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002787cc
// SYMBOL: _ZN5ffsdk8FileInfoaSERKS0_
FileInfo &ffsdk::FileInfo::operator=(const FileInfo &other) {
    type = other.type;
    size = other.size;
    mtime = other.mtime;
    name = other.name;
    user = other.user;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00278880
// SYMBOL: _ZN5ffsdk8FileInfoC1ERKS0_
ffsdk::FileInfo::FileInfo(const FileInfo &other)
    : type(other.type), size(other.size), mtime(other.mtime),
      name(other.name), user(other.user)
{
}

class IOBase {
public:
    static int open(const char *path, int flags);
    static int close(int fd);
    static int read(int fd, void *buf, unsigned int len);
    static int write(int fd, const void *buf, unsigned int len);
};

// ADDRESS: FIRMWAREEXE 0x00278d10
// SYMBOL: _ZN5ffsdk6IOBase4openEPKci
int ffsdk::IOBase::open(const char *path, int flags)
{
    int ret = 0;
    while (1) {
        ret = ::open(path, flags | O_CLOEXEC, 0x777);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00278d54
// SYMBOL: _ZN5ffsdk6IOBase5closeEi
int ffsdk::IOBase::close(int fd)
{
    int ret = 0;
    while (1) {
        ret = ::close(fd);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00278d88
// SYMBOL: _ZN5ffsdk6IOBase4readEiPvj
int ffsdk::IOBase::read(int fd, void *buf, unsigned int len)
{
    int ret = 0;
    while (1) {
        ret = ::read(fd, buf, len);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00278dc4
// SYMBOL: _ZN5ffsdk6IOBase5writeEiPKvj
int ffsdk::IOBase::write(int fd, const void *buf, unsigned int len)
{
    int ret = 0;
    while (1) {
        ret = ::write(fd, buf, len);
        if (ret >= 0 || errno != EINTR) {
            break;
        }
    }
    return ret;
}

class MutexLocker {
public:
    Mutex *m_mutex;

    MutexLocker(Mutex *mutex);
    ~MutexLocker();
    void relock();
    void unlock();
};

// ADDRESS: FIRMWAREEXE 0x00278ea0
// SYMBOL: _ZN5ffsdk11MutexLockerC1EPNS_5MutexE
ffsdk::MutexLocker::MutexLocker(Mutex *mutex)
    : m_mutex(mutex)
{
#line 19
    assert(m_mutex != 0);
    relock();
}

// ADDRESS: FIRMWAREEXE 0x00278ee8
// SYMBOL: _ZN5ffsdk11MutexLockerD1Ev
ffsdk::MutexLocker::~MutexLocker()
{
    unlock();
}

// ADDRESS: FIRMWAREEXE 0x00278f18
// SYMBOL: _ZN5ffsdk11MutexLocker6relockEv
void ffsdk::MutexLocker::relock()
{
    if (m_mutex != 0) {
        m_mutex->lock();
    }
}

// ADDRESS: FIRMWAREEXE 0x00278f38
// SYMBOL: _ZN5ffsdk11MutexLocker6unlockEv
void ffsdk::MutexLocker::unlock()
{
    if (m_mutex != 0) {
        m_mutex->unlock();
    }
}

class NetworkSocket {
public:
    bool m_connected; // +0x00
    int m_fd;         // +0x04
    Mutex *m_mutex;   // +0x08

    NetworkSocket(int fd);
    ~NetworkSocket();
};

// ADDRESS: FIRMWAREEXE 0x0027aab0
// SYMBOL: _ZN5ffsdk13NetworkSocketC1Ei
ffsdk::NetworkSocket::NetworkSocket(int fd)
    : m_connected(true), m_fd(fd), m_mutex(new Mutex())
{
}

// ADDRESS: FIRMWAREEXE 0x0027aaf0
// SYMBOL: _ZN5ffsdk13NetworkSocketD1Ev
ffsdk::NetworkSocket::~NetworkSocket()
{
    delete m_mutex;
    IOBase::close(m_fd);
}

// ADDRESS: FIRMWAREEXE 0x0027b62c
// SYMBOL: _ZN5ffsdk5Utils14isThreadExistsEm
bool ffsdk::Utils::isThreadExists(unsigned long tid)
{
    if (tid == 0) {
        return false;
    }
    int ret = pthread_kill(tid, 0);
    if (ret == ESRCH) {
        return false;
    }
    return true;
}

class ZipImpl {
public:
    // No data member attested in any TU (ffsdk.cpp ZipImpl ctor is
    // empty; ff_batch10_o0_sdk.cpp / ff_batch9_o0_sdk2.cpp declare
    // only methods). Keep empty-class spelling, not a guessed field.
    ZipImpl();
    bool compress(const std::string &src, const std::string &dst, const std::string &pwd);
    bool uncompress(const std::string &src, const std::string &dst, const std::string &pwd);
};

class Zip {
public:
    static bool compress(const std::string &src, const std::string &dst, const std::string &pwd);
    static bool uncompress(const std::string &src, const std::string &dst, const std::string &pwd);
};

// ADDRESS: FIRMWAREEXE 0x0027c12c
// SYMBOL: _ZN5ffsdk3Zip8compressERKSsS2_S2_
bool ffsdk::Zip::compress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.compress(src, dst, pwd);
}

// ADDRESS: FIRMWAREEXE 0x0027c15c
// SYMBOL: _ZN5ffsdk3Zip10uncompressERKSsS2_S2_
bool ffsdk::Zip::uncompress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.uncompress(src, dst, pwd);
}

// Canonical layout (ff_batch10_o0_sdk.cpp/ff_batch11_o0_socket.cpp):
// second member is m_autoClose (ctor param), not m_valid.
// VA order: ctor 0x002a2cec, ~FileHandle 0x002a2d14, handle 0x002a2d38,
// autoClose 0x002a2d50, setAutoClose 0x002a2d68. The four non-dtor
// definitions are consolidated from ffsdk_file_handle.cpp (same -O0
// ffsdk TU, bodies verbatim); their rebrew-functions.toml bindings
// still name ffsdk_file_handle.cpp, so anchors are omitted pending
// `rebrew source rehome` where toml is in scope.

class FileHandle {
public:
    int m_fd;        // +0x00
    bool m_autoClose; // +0x04

    FileHandle(int fd, bool autoClose);
    ~FileHandle();
    int handle() const;
    bool autoClose() const;
    void setAutoClose(bool autoClose);
};

// 0x002a2cec ffsdk::FileHandle::FileHandle (_ZN5ffsdk10FileHandleC1Eib) bound to ffsdk_file_handle.cpp in toml;
// definition consolidated here, anchor omitted pending rehome.
ffsdk::FileHandle::FileHandle(int fd, bool autoClose)
    : m_fd(fd), m_autoClose(autoClose)
{
}

// ADDRESS: FIRMWAREEXE 0x002a2d14
// SYMBOL: _ZN5ffsdk10FileHandleD1Ev
ffsdk::FileHandle::~FileHandle()
{
    if (m_autoClose) {
        IOBase::close(m_fd);
    }
}

// 0x002a2d38 ffsdk::FileHandle::handle (_ZNK5ffsdk10FileHandle6handleEv) bound to ffsdk_file_handle.cpp in toml;
// definition consolidated here, anchor omitted pending rehome.
int ffsdk::FileHandle::handle() const
{
    return m_fd;
}

// 0x002a2d50 ffsdk::FileHandle::autoClose (_ZNK5ffsdk10FileHandle9autoCloseEv) bound to ffsdk_file_handle.cpp in toml;
// definition consolidated here, anchor omitted pending rehome.
bool ffsdk::FileHandle::autoClose() const
{
    return m_autoClose;
}

// 0x002a2d68 ffsdk::FileHandle::setAutoClose (_ZN5ffsdk10FileHandle12setAutoCloseEb) bound to ffsdk_file_handle.cpp in toml;
// definition consolidated here, anchor omitted pending rehome.
void ffsdk::FileHandle::setAutoClose(bool autoClose)
{
    m_autoClose = autoClose;
}

} // namespace ffsdk
