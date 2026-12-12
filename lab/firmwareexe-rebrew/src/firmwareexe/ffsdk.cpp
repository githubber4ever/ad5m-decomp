#include <stdint.h>
#include <string>

namespace ffsdk {

struct DeviceEvent;

class CommServer {
public:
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
    handled = onCmdReceived(ip, port, cmd, rsp);
}

// ADDRESS: FIRMWAREEXE 0x0027242c
void CommServer::CommListener::deviceEvent(const DeviceEvent &event)
{
    (void)event;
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
};

// ADDRESS: FIRMWAREEXE 0x00273c7c
const std::string &FileManager::fileName() const
{
    return m_fileName;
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
    void *m_mutex;

    void *threadMutex();
};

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

extern uint32_t s_crc32_table[256];

class NetworkServer {
public:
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
        crc = (crc >> 8) ^ s_crc32_table[(crc & 0xff) ^ data[i]];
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
