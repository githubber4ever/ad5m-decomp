#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>

namespace ffsdk {

class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (ffsdk.cpp canonical; 0x18B on target)
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

struct DeviceEvent;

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
        virtual void cmdReceived(const std::string &type, int code, const std::string &param, std::string &resp, bool &closed);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &ev);
        virtual int cmd_default(const std::string &type, int code, const std::string &param, std::string &resp);
    };

    CommMode m_mode;          // +0x04
    Mutex *m_mutex;           // +0x08
    CommListener *m_listener; // +0x0c

    virtual ~CommServer();
    virtual int start() = 0;
    virtual int stop() = 0;
    void setMode(CommMode mode);
    void notifyListener(const char *data, int len);
};

// ADDRESS: FIRMWAREEXE 0x00272538
// SYMBOL: _ZN5ffsdk10CommServerD1Ev
// ADDRESS: FIRMWAREEXE 0x00272574
// SYMBOL: _ZN5ffsdk10CommServerD0Ev
CommServer::~CommServer()
{
    delete m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x002725ac
// SYMBOL: _ZN5ffsdk10CommServer7setModeENS0_8CommModeE
void CommServer::setMode(CommMode mode)
{
    MutexLocker locker(m_mutex);
    m_mode = mode;
}

// ADDRESS: FIRMWAREEXE 0x00272880
// SYMBOL: _ZN5ffsdk10CommServer14notifyListenerEPKci
void CommServer::notifyListener(const char *data, int len)
{
    if (m_listener != 0) {
        bool closed = false;
        m_listener->dataReceived(data, len, closed);
        if (closed) {
            fprintf(stderr, "CommServer::notifyListener line %d\n", 142);
            setMode(MODE_NONE);
        }
    }
}

class FileManager {
public:
    static bool exists(const std::string &path);
};

// ADDRESS: FIRMWAREEXE 0x00274078
// SYMBOL: _ZN5ffsdk11FileManager6existsERKSs
bool FileManager::exists(const std::string &path)
{
    if (access(path.c_str(), F_OK) != 0) {
        fprintf(stderr, "FileManager::exists line %d: %s (%s)\n", 168, path.c_str(), strerror(errno));
        return false;
    }
    return true;
}

class NetworkServer : public CommServer {
public:
    bool m_flag;                       // +0x10
    uint8_t pad_11[0x03];
    int m_timeout;                     // +0x14
    std::string m_ip;                  // +0x18
    unsigned int m_port;               // +0x1c
    int m_backlog;                     // +0x20
    int m_fd;                          // +0x24
    pthread_t m_thread;                // +0x28
    std::vector<pthread_t> m_conns;    // +0x2c

    virtual ~NetworkServer();
    virtual int start(); // _ZTVN5ffsdk13NetworkServerE slot 4 (after D1/D0)
    virtual int stop();  // _ZTVN5ffsdk13NetworkServerE slot 5
    unsigned int maxConnection();
    void setMaxConnection(int n);
    static unsigned int crcTable[256]; // _ZN5ffsdk13NetworkServer8crcTableE @0x6a2808, .bss, 1024B
    static unsigned int crc32(const char *buf, int len);
};

// ADDRESS: FIRMWAREEXE 0x00279028
// SYMBOL: _ZN5ffsdk13NetworkServerD1Ev
// ADDRESS: FIRMWAREEXE 0x00279074
// SYMBOL: _ZN5ffsdk13NetworkServerD0Ev
NetworkServer::~NetworkServer()
{
    stop();
}

class Utils {
public:
    static std::string toUpper(const std::string &str);
    static std::string toLower(const std::string &str);
    static int createThread(unsigned long *tid, void *(*fn)(void *), void *arg, unsigned int stackSize);
};

// ADDRESS: FIRMWAREEXE 0x0027b00c
// SYMBOL: _ZN5ffsdk5Utils7toUpperERKSs
std::string Utils::toUpper(const std::string &str)
{
    std::string ret(str);
    std::transform(str.begin(), str.end(), ret.begin(), ::toupper);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027b05c
// SYMBOL: _ZN5ffsdk5Utils7toLowerERKSs
std::string Utils::toLower(const std::string &str)
{
    std::string ret(str);
    std::transform(str.begin(), str.end(), ret.begin(), ::tolower);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027ba64
// SYMBOL: _ZN5ffsdk5Utils12createThreadEPmPFPvS2_ES2_j
int Utils::createThread(unsigned long *tid, void *(*fn)(void *), void *arg, unsigned int stackSize)
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    int ret = pthread_attr_setstacksize(&attr, stackSize);
    if (ret != 0) {
        fprintf(stderr, "Utils::createThread line %d: %d\n", 210, ret);
    }
    return pthread_create(tid, &attr, fn, arg);
}

} // namespace ffsdk

// ============================================================
// CloudClient::run and NetworkManager::write_func_common
// ============================================================

extern void *cloudClientThreadFunc(void *arg);

// Canonical full layout: ff_batch8_cloud_upserver.cpp CloudClient
// (m_netMgr/m_baseUrl/.../m_snapshot at +0x160, m_snapMutex at +0x164,
// m_thread at +0x17c). Only m_thread/m_attr are accessed by run() here.
class CloudClient {
public:
    uint8_t pad[0x17c];
    pthread_t m_thread;      // +0x17c
    pthread_attr_t m_attr;   // +0x180

    int run();
};

// ADDRESS: FIRMWAREEXE 0x002c7e74
// SYMBOL: _ZN11CloudClient3runEv
int CloudClient::run()
{
    if (pthread_create(&m_thread, &m_attr, cloudClientThreadFunc, this) != 0) {
        std::cerr << "pthread_create error: " << strerror(errno) << std::endl;
        return -1;
    }
    return 0;
}

struct WriteBuffer {
    char *data;
    size_t len;
    size_t cap;
};

class NetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
};

// ADDRESS: FIRMWAREEXE 0x002caa80
// SYMBOL: _ZN14NetworkManager17write_func_commonEPvjjS0_
size_t NetworkManager::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    WriteBuffer *buf = (WriteBuffer *)userdata;
    if (buf->data == 0) {
        buf->data = (char *)malloc(buf->len + total + 1);
        if (buf->data == 0) {
            return 0;
        }
    } else {
        char *p = (char *)realloc(buf->data, buf->len + total + 1);
        if (p == 0) {
            return 0;
        }
        buf->data = p;
    }
    memcpy(buf->data + buf->len, ptr, total);
    buf->len += total;
    buf->cap = buf->len + 1;
    return total;
}

namespace ffupserver {

// Canonical layout (0x3c bytes) from ff_batch10_o0_sdk2.cpp/ff_batch8_structs.cpp:
// sn/vid/pid/name/oemName strings, hardwareVersion (0x1c), versions vector at +0x30.
// Member names/types only; offsets and pad-derived size unchanged, so field
// accesses below (operator= at +0x24) keep identical codegen.
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PkgVersionInfo {
    PackageType type;  // +0x00
    int major;         // +0x04
    int minor;         // +0x08
    int patch;         // +0x0c
    int appId;         // +0x10
    int platform;      // +0x14
    time_t buildTime;  // +0x18 (time_t, 4B on ARM32)
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (size 0x1c -> ends 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (size 0x0c -> ends 0x3c)

    CheckParam &operator=(const CheckParam &other);
};

// Canonical layout from ff_batch10_o0_sdk2.cpp/ff_batch8_structs.cpp;
// PackageInfo is opaque here (only passed by ref / stored in pkgs vector).
struct PackageInfo {
    uint8_t pad[0x20];
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c (size 0x0c -> ends 0x18)

    PackageUpdateInfo();
    ~PackageUpdateInfo();
};

class UpdateServerImpl {
public:
    int m_timeout;                                                       // +0x00
    std::string m_serverUrl;                                             // +0x04
    std::vector<std::string> m_serverUrls;                               // +0x08
    std::function<void(int, const std::string &)> m_errorCb;             // +0x14
    CheckParam m_checkParam;                                             // +0x24
    uint8_t pad_60[0x1c]; // +0x60 m_checkMutex (pthread_mutex_t) +0x78 m_checkThread in ff_batch10_o0_sdk2.cpp
    std::function<void(const PackageUpdateInfo &)> m_checkCb;          // +0x7c
    uint8_t pad_8c[0x55]; // +0x8c DownloadParam, +0xa4/+0xb4 callbacks, +0xc4 mutex, +0xdc thread in canonical TU
    bool m_checking;                                                   // +0xe1
    bool m_isTestServer;                                               // +0xe2

    int checkUpdateForNewServer(PackageUpdateInfo &info);
    int checkUpdate(PackageUpdateInfo &info, const CheckParam &param);
};

// ADDRESS: FIRMWAREEXE 0x002cb94c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11checkUpdateERNS_17PackageUpdateInfoERKNS_10CheckParamE
int UpdateServerImpl::checkUpdate(PackageUpdateInfo &info, const CheckParam &param)
{
    m_checkParam = param;
    m_checking = true;
    if (m_isTestServer) {
        m_serverUrl = "test_url";
    } else {
        m_serverUrl = "prod_url";
    }
    return checkUpdateForNewServer(info);
}

// ADDRESS: FIRMWAREEXE 0x002cde2c
// SYMBOL: _ZN10ffupserver15checkThreadFuncEPv
void *checkThreadFunc(void *arg)
{
    UpdateServerImpl *impl = (UpdateServerImpl *)arg;
    if (impl == 0) {
        fprintf(stderr, "%s: impl is null\n", "checkThreadFunc");
        pthread_exit(0);
    }
    PackageUpdateInfo info;
    impl->checkUpdate(info, impl->m_checkParam);
    if (impl->m_checkCb) {
        impl->m_checkCb(info);
    }
    pthread_exit(0);
}

class NetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
};

// ADDRESS: FIRMWAREEXE 0x002d2648
// SYMBOL: _ZN10ffupserver14NetworkManager17write_func_commonEPvjjS1_
size_t NetworkManager::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    WriteBuffer *buf = (WriteBuffer *)userdata;
    if (buf->data == 0) {
        buf->data = (char *)malloc(buf->len + total + 1);
        if (buf->data == 0) {
            return 0;
        }
    } else {
        char *p = (char *)realloc(buf->data, buf->len + total + 1);
        if (p == 0) {
            return 0;
        }
        buf->data = p;
    }
    memcpy(buf->data + buf->len, ptr, total);
    buf->len += total;
    buf->cap = buf->len + 1;
    return total;
}

} // namespace ffupserver
