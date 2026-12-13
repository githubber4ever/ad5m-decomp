#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <assert.h>
#include <string>
#include <vector>
#include <functional>

namespace ffsdk {

struct DeviceEvent;

class Mutex {
public:
    pthread_mutex_t m_mutex; // 24 bytes
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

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
MutexLocker::MutexLocker(Mutex *mutex)
    : m_mutex(mutex)
{
#line 19
    assert(m_mutex != 0);
    relock();
}

// ADDRESS: FIRMWAREEXE 0x00278ee8
// SYMBOL: _ZN5ffsdk11MutexLockerD1Ev
MutexLocker::~MutexLocker()
{
    unlock();
}

// ADDRESS: FIRMWAREEXE 0x00278f18
// SYMBOL: _ZN5ffsdk11MutexLocker6relockEv
void MutexLocker::relock()
{
    if (m_mutex != 0) {
        m_mutex->lock();
    }
}

// ADDRESS: FIRMWAREEXE 0x00278f38
// SYMBOL: _ZN5ffsdk11MutexLocker6unlockEv
void MutexLocker::unlock()
{
    if (m_mutex != 0) {
        m_mutex->unlock();
    }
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
int IOBase::open(const char *path, int flags)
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
int IOBase::close(int fd)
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
int IOBase::read(int fd, void *buf, unsigned int len)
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
int IOBase::write(int fd, const void *buf, unsigned int len)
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

class Utils {
public:
    static bool isThreadExists(unsigned long tid);
};

// ADDRESS: FIRMWAREEXE 0x0027b62c
// SYMBOL: _ZN5ffsdk5Utils14isThreadExistsEm
bool Utils::isThreadExists(unsigned long tid)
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

class CommServer {
public:
    enum CommMode {
        MODE_NONE = 0,
        MODE_USB = 1,
        MODE_NET = 2
    };

    class CommListener {
    public:
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void deviceEvent(const DeviceEvent &event);
        virtual void v4();
        virtual int onCmdReceived(const std::string &ip, int port,
                                  const std::string &cmd, std::string &rsp);
    };

    uint8_t pad0[0x04];
    CommMode m_mode;          // +0x04
    uint8_t pad1[0x04];
    CommListener *m_listener; // +0x0c

    void setMode(CommMode mode);
    void notifyDeviceRemoved(const DeviceEvent &event);
};

// ADDRESS: FIRMWAREEXE 0x0027284c
// SYMBOL: _ZN5ffsdk10CommServer19notifyDeviceRemovedERKNS_11DeviceEventE
void CommServer::notifyDeviceRemoved(const DeviceEvent &event)
{
    setMode(MODE_NONE);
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
FileManager::FileManager()
    : m_fileName(), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c20
// SYMBOL: _ZN5ffsdk11FileManagerC1ERKSs
FileManager::FileManager(const std::string &fileName)
    : m_fileName(fileName), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c44
// SYMBOL: _ZN5ffsdk11FileManagerD1Ev
FileManager::~FileManager()
{
    if (Utils::isThreadExists(m_thread)) {
        pthread_join(m_thread, 0);
    }
}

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
FileInfo::FileInfo() = default;

// ADDRESS: FIRMWAREEXE 0x00275540
// SYMBOL: _ZN5ffsdk8FileInfoC1EOS0_
FileInfo::FileInfo(FileInfo &&other) = default;

// ADDRESS: FIRMWAREEXE 0x002776d0
// SYMBOL: _ZN5ffsdk8FileInfoaSEOS0_
FileInfo &FileInfo::operator=(FileInfo &&other) = default;

// ADDRESS: FIRMWAREEXE 0x002787cc
// SYMBOL: _ZN5ffsdk8FileInfoaSERKS0_
FileInfo &FileInfo::operator=(const FileInfo &other) = default;

// ADDRESS: FIRMWAREEXE 0x00278880
// SYMBOL: _ZN5ffsdk8FileInfoC1ERKS0_
FileInfo::FileInfo(const FileInfo &other) = default;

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
AsyncCopyParam::AsyncCopyParam() = default;

// ADDRESS: FIRMWAREEXE 0x0027560c
// SYMBOL: _ZN5ffsdk14AsyncCopyParamD1Ev
AsyncCopyParam::~AsyncCopyParam() = default;

struct AsyncEntryListParam {
    int flags;
    std::string dir;
    std::string filter;
    std::vector<std::string> exts;
    std::function<void(int, const std::vector<FileInfo> &)> cb;

    AsyncEntryListParam();
    ~AsyncEntryListParam();
};

// ADDRESS: FIRMWAREEXE 0x002754bc
// SYMBOL: _ZN5ffsdk19AsyncEntryListParamC1Ev
AsyncEntryListParam::AsyncEntryListParam() = default;

// ADDRESS: FIRMWAREEXE 0x002756e0
// SYMBOL: _ZN5ffsdk19AsyncEntryListParamD1Ev
AsyncEntryListParam::~AsyncEntryListParam() = default;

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
NetworkSocket::NetworkSocket(int fd)
    : m_connected(true), m_fd(fd), m_mutex(new Mutex())
{
}

// ADDRESS: FIRMWAREEXE 0x0027aaf0
// SYMBOL: _ZN5ffsdk13NetworkSocketD1Ev
NetworkSocket::~NetworkSocket()
{
    delete m_mutex;
    IOBase::close(m_fd);
}

class ZipImpl {
public:
    uint8_t pad[0x04];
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
bool Zip::compress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.compress(src, dst, pwd);
}

// ADDRESS: FIRMWAREEXE 0x0027c15c
// SYMBOL: _ZN5ffsdk3Zip10uncompressERKSsS2_S2_
bool Zip::uncompress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.uncompress(src, dst, pwd);
}

class FileHandle {
public:
    int m_handle;     // +0x00
    bool m_autoClose; // +0x04
    ~FileHandle();
};

// ADDRESS: FIRMWAREEXE 0x002a2d14
// SYMBOL: _ZN5ffsdk10FileHandleD1Ev
FileHandle::~FileHandle()
{
    if (m_autoClose) {
        IOBase::close(m_handle);
    }
}

} // namespace ffsdk
