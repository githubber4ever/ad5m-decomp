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
MutexLocker::MutexLocker(Mutex *mutex)
    : m_mutex(mutex)
{
#line 19
    assert(m_mutex != 0);
    relock();
}

// ADDRESS: FIRMWAREEXE 0x00278ee8
MutexLocker::~MutexLocker()
{
    unlock();
}

// ADDRESS: FIRMWAREEXE 0x00278f18
void MutexLocker::relock()
{
    if (m_mutex != 0) {
        m_mutex->lock();
    }
}

// ADDRESS: FIRMWAREEXE 0x00278f38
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
        virtual void v1();
        virtual void v2();
        virtual void deviceEvent(const DeviceEvent &event);
    };

    uint8_t pad0[0x04];
    CommMode m_mode;          // +0x04
    uint8_t pad1[0x04];
    CommListener *m_listener; // +0x0c

    void setMode(CommMode mode);
    void notifyDeviceRemoved(const DeviceEvent &event);
};

// ADDRESS: FIRMWAREEXE 0x0027284c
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
FileManager::FileManager()
    : m_fileName(), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c20
FileManager::FileManager(const std::string &fileName)
    : m_fileName(fileName), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x00273c44
FileManager::~FileManager()
{
    if (Utils::isThreadExists(m_thread)) {
        pthread_join(m_thread, 0);
    }
}

struct FileInfo {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    std::string s1;
    std::string s2;

    FileInfo();
    FileInfo(const FileInfo &other);
    FileInfo(FileInfo &&other);
    FileInfo &operator=(const FileInfo &other);
    FileInfo &operator=(FileInfo &&other);
};

// ADDRESS: FIRMWAREEXE 0x00275508
FileInfo::FileInfo() = default;

// ADDRESS: FIRMWAREEXE 0x00275540
FileInfo::FileInfo(FileInfo &&other) = default;

// ADDRESS: FIRMWAREEXE 0x002776d0
FileInfo &FileInfo::operator=(FileInfo &&other) = default;

// ADDRESS: FIRMWAREEXE 0x002787cc
FileInfo &FileInfo::operator=(const FileInfo &other) = default;

// ADDRESS: FIRMWAREEXE 0x00278880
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
AsyncCopyParam::AsyncCopyParam() = default;

// ADDRESS: FIRMWAREEXE 0x0027560c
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
AsyncEntryListParam::AsyncEntryListParam() = default;

// ADDRESS: FIRMWAREEXE 0x002756e0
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
NetworkSocket::NetworkSocket(int fd)
    : m_connected(true), m_fd(fd), m_mutex(new Mutex())
{
}

// ADDRESS: FIRMWAREEXE 0x0027aaf0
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
bool Zip::compress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.compress(src, dst, pwd);
}

// ADDRESS: FIRMWAREEXE 0x0027c15c
bool Zip::uncompress(const std::string &src, const std::string &dst, const std::string &pwd)
{
    ZipImpl impl;
    return impl.uncompress(src, dst, pwd);
}

class FileHandle {
public:
    int m_fd;     // +0x00
    bool m_valid; // +0x04
    ~FileHandle();
};

// ADDRESS: FIRMWAREEXE 0x002a2d14
FileHandle::~FileHandle()
{
    if (m_valid) {
        IOBase::close(m_fd);
    }
}

} // namespace ffsdk
