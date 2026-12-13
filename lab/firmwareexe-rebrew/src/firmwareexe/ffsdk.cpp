#include <stdint.h>
#include <pthread.h>
#include <stdio.h>
#include <string>
#include <vector>

namespace std {
template <typename Sig>
class function;
}

namespace ffsdk {

struct DeviceEvent;
struct FileInfo;

class CommServer {
public:
    class CommListener {
    public:
        // _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8, .rodata, 32B:
        // [D1=0, D0=0, cmdReceived, __cxa_pure_virtual, deviceEvent,
        // cmd_default]. cmdReceived calls vptr+0x14 (cmd_default slot);
        // no onCmdReceived/v4 symbols exist in .symtab.
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };

    uint8_t pad0[0x04];
    int m_mode;              // +0x04
    uint8_t pad1[0x04];
    CommListener *m_listener;// +0x0c

    int mode() const;
    void setListener(CommListener *listener);
    void notifyListener(const std::string &ip, int port,
                        const std::string &cmd, std::string &rsp);
};

// ADDRESS: FIRMWAREEXE 0x002723f0
void CommServer::CommListener::cmdReceived(const std::string &ip, int port,
                                           const std::string &cmd, std::string &rsp,
                                           bool &handled)
{
    handled = cmd_default(ip, port, cmd, rsp);
}

// ADDRESS: FIRMWAREEXE 0x0027242c
void CommServer::CommListener::deviceEvent(const DeviceEvent &event)
{
    (void)event;
}

// ADDRESS: FIRMWAREEXE 0x00272440
// SYMBOL: _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
int CommServer::CommListener::cmd_default(const std::string &ip, int port,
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

// ADDRESS: FIRMWAREEXE 0x00272594
int CommServer::mode() const
{
    return m_mode;
}

// ADDRESS: FIRMWAREEXE 0x002725dc
void CommServer::setListener(CommListener *listener)
{
    m_listener = listener;
}

// ADDRESS: FIRMWAREEXE 0x002728e0
void CommServer::notifyListener(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp)
{
    if (m_listener) {
        bool handled = false;
        m_listener->cmdReceived(ip, port, cmd, rsp, handled);
    }
}

class FileManager {
public:
    std::string m_fileName; // +0x00

    const std::string &fileName() const;
    void setFileName(const std::string &fileName);
    int type() const;
    bool exists() const;
    bool remove();
    bool rename(const std::string &newName);
    bool copy(const std::string &newName, const std::function<void(int, int)> &cb);
    bool entryList(std::vector<FileInfo> &list, bool a, bool b, bool c,
                   const std::string &filter, const std::vector<std::string> &filters);

    static int type(const std::string &fileName);
    static bool exists(const std::string &fileName);
    static bool remove(const std::string &fileName);
    static bool rename(const std::string &oldName, const std::string &newName);
    static bool copy(const std::string &oldName, const std::string &newName,
                     const std::function<void(int, int)> &cb);
    static bool entryList(std::vector<FileInfo> &list, const std::string &path,
                          bool a, bool b, bool c, const std::string &filter,
                          const std::vector<std::string> &filters);
};

// ADDRESS: FIRMWAREEXE 0x00273c7c
const std::string &FileManager::fileName() const
{
    return m_fileName;
}

// ADDRESS: FIRMWAREEXE 0x00273c90
void FileManager::setFileName(const std::string &fileName)
{
    m_fileName = fileName;
}

// ADDRESS: FIRMWAREEXE 0x00273cac
int FileManager::type() const
{
    return type(m_fileName);
}

// ADDRESS: FIRMWAREEXE 0x00273cc8
bool FileManager::exists() const
{
    return exists(m_fileName);
}

// ADDRESS: FIRMWAREEXE 0x00273ce4
bool FileManager::remove()
{
    return remove(m_fileName);
}

// ADDRESS: FIRMWAREEXE 0x00273d00
bool FileManager::rename(const std::string &newName)
{
    return rename(m_fileName, newName);
}

// ADDRESS: FIRMWAREEXE 0x00273d20
bool FileManager::copy(const std::string &newName, const std::function<void(int, int)> &cb)
{
    return copy(m_fileName, newName, cb);
}

// ADDRESS: FIRMWAREEXE 0x00273e74
bool FileManager::entryList(std::vector<FileInfo> &list, bool a, bool b, bool c,
                            const std::string &filter, const std::vector<std::string> &filters)
{
    return entryList(list, m_fileName, a, b, c, filter, filters);
}

struct FileInfo {
    uint8_t pad0[0x08];
    int m_time; // +0x08
};

// ADDRESS: FIRMWAREEXE 0x00274c64
bool compareFileInfo(const FileInfo &a, const FileInfo &b)
{
    return a.m_time > b.m_time;
}

class Mutex {
public:
    pthread_mutex_t m_mutex;

    Mutex();
    ~Mutex();
    void lock();
    bool tryLock();
    void unlock();
    void *threadMutex();
};

// ADDRESS: FIRMWAREEXE 0x00278e00
Mutex::Mutex()
{
    pthread_mutex_init(&m_mutex, 0);
}

// ADDRESS: FIRMWAREEXE 0x00278e1c
Mutex::~Mutex()
{
    pthread_mutex_destroy(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x00278e38
void Mutex::lock()
{
    pthread_mutex_lock(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x00278e50
bool Mutex::tryLock()
{
    return pthread_mutex_trylock(&m_mutex) == 0;
}

// ADDRESS: FIRMWAREEXE 0x00278e74
void Mutex::unlock()
{
    pthread_mutex_unlock(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x00278e8c
void *Mutex::threadMutex()
{
    return &m_mutex;
}

class MutexLocker {
public:
    Mutex *m_mutex;

    Mutex *mutex() const;
};

// ADDRESS: FIRMWAREEXE 0x00278f00
Mutex *MutexLocker::mutex() const
{
    return m_mutex;
}

// _ZN5ffsdk13NetworkServer8crcTableE: GLOBAL OBJECT @0x6a2808, .bss
// (ndx 26), 1024B = uint32_t[256]; NetworkServer ctor fills it and
// crc32 loads 0x6a2808 via MOVW/MOVT. No g_crc32_table symbol exists.
class NetworkServer {
public:
    static uint32_t crcTable[256];

    uint8_t pad0[0x20];
    int m_maxConnection; // +0x20

    void setMaxConnection(int maxConn);
    int maxConnection();
    static uint32_t crc32(const char *data, int len);
};

// ADDRESS: FIRMWAREEXE 0x00279094
void NetworkServer::setMaxConnection(int maxConn)
{
    m_maxConnection = maxConn;
}

// ADDRESS: FIRMWAREEXE 0x002790ac
int NetworkServer::maxConnection()
{
    return m_maxConnection;
}

// ADDRESS: FIRMWAREEXE 0x002793e4
uint32_t NetworkServer::crc32(const char *data, int len)
{
    uint32_t crc = 0xffffffffu;
    for (int i = 0; i < len; ++i) {
        crc = (crc >> 8) ^ crcTable[(crc & 0xff) ^ data[i]];
    }
    crc = ~crc;
    return crc;
}

class NetworkSocket {
public:
    bool m_valid;      // +0x00
    uint8_t pad0[0x03];
    int m_socketFd;    // +0x04

    int socketFd() const;
    bool isValid() const;
};

// ADDRESS: FIRMWAREEXE 0x0027ab20
int NetworkSocket::socketFd() const
{
    return m_socketFd;
}

// ADDRESS: FIRMWAREEXE 0x0027ab38
bool NetworkSocket::isValid() const
{
    return m_valid;
}

class ZipImpl {
public:
    ZipImpl();
};

// ADDRESS: FIRMWAREEXE 0x0027c2b0
ZipImpl::ZipImpl()
{
}

} // namespace ffsdk
