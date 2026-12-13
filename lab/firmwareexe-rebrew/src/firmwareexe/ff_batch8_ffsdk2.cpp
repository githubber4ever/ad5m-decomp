// TU layout (consolidated): ffsdk -O0 -std=gnu++11 original TUs in VA order.
// Original .o boundaries (firmwareExe .symtab VA-contiguous clusters):
// CommServer.cpp (0x002723f0-0x00272920: CommListener cmdReceived through
// notifyListener; weak boost instantiations follow), FileManager.cpp
// (0x00274078), NetworkServer.cpp (0x00279028), Utils.cpp (ffsdk::Utils
// 0x0027b00c). CloudClient/NetworkManager
// and ffupserver blocks originally in CloudClient.cpp/NetworkManager.cpp/
// UpdateServerImpl.cpp -O0 -std=gnu++11 live canonically in ffupserver.cpp and
// ff_batch8_cloud_upserver.cpp; they are kept here VA-sorted after the ffsdk
// blocks because rebrew-functions.toml binds these VAs to this file and must
// not be hand-edited. Bodies unchanged. Do not merge with -O2 Qt TUs.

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

// ----- CommServer.cpp (0x002723f0-0x00272bc8) -----
class Mutex {
public:
    // Stock ffsdk::Mutex wraps pthread_mutex_t (24B ARM32; ctor calls
    // pthread_mutex_init, cf. ff_batch11_dialogs.cpp ffsdk::Mutex).
    pthread_mutex_t m_mutex; // +0x00 (24B)
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

class CommServer {
public:
    enum CommMode {
        MODE_NONE = 0
    };

    struct DeviceEvent;

    class CommListener {
    public:
        // Stock _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8, .rodata,
        // 32B: [0, _ZTI, D1=0, D0=0, cmdReceived@0x2723f0,
        // __cxa_pure_virtual, deviceEvent@0x27242c, cmd_default@0x272440].
        // Data-received callback is pure slot at vptr+0x0c, as
        // CommServer::notifyListener emits (adds vptr,#12; ldr [r3]).
        // Canonical layout in ff_batch8_ffsdk.cpp / ffsdk.cpp.
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &ip, int port,
                                const std::string &cmd, std::string &rsp);
    };

    // +0x00 vptr. Stock _ZTVN5ffsdk10CommServerE @0x60aac0, .rodata, 24B:
    // [0, _ZTI@0x60aaf8, D1=0, D0=0, __cxa_pure_virtual, __cxa_pure_virtual].
    // Slots 4/5 are pure start/stop, overridden by NetworkServer
    // (_ZTVN5ffsdk13NetworkServerE @0x60b830: start@0x2790c4, stop@0x27917c).
    // CommServer ctor/D1 store vptr 0x60aac8 (2724fa/272542).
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
ffsdk::CommServer::~CommServer()
{
    delete m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x002725ac
// SYMBOL: _ZN5ffsdk10CommServer7setModeENS0_8CommModeE
void ffsdk::CommServer::setMode(CommMode mode)
{
    MutexLocker locker(m_mutex);
    m_mode = mode;
}

// ADDRESS: FIRMWAREEXE 0x00272880
// SYMBOL: _ZN5ffsdk10CommServer14notifyListenerEPKci
void ffsdk::CommServer::notifyListener(const char *data, int len)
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

// ----- FileManager.cpp (0x00274078) -----
class FileManager {
public:
    static bool exists(const std::string &path);
};

// ADDRESS: FIRMWAREEXE 0x00274078
// SYMBOL: _ZN5ffsdk11FileManager6existsERKSs
bool ffsdk::FileManager::exists(const std::string &path)
{
    if (access(path.c_str(), F_OK) != 0) {
        fprintf(stderr, "FileManager::exists line %d: %s (%s)\n", 168, path.c_str(), strerror(errno));
        return false;
    }
    return true;
}

// ----- NetworkServer.cpp (0x00279028) -----
class NetworkServer : public CommServer {
public:
    bool m_flag;                       // +0x10
    uint8_t pad11[0x03];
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
    // int (not unsigned int): stock _ZN5ffsdk13NetworkServer13maxConnectionEv
    // @0x2790ac returns m_backlog (+0x20); canonical def in ffsdk.cpp is
    // int. Return type is not mangled, so this decl-only TU codegen is
    // unchanged, but the unsigned spelling conflicted across TUs.
    int maxConnection();
    void setMaxConnection(int n);
    // Canonical spelling per ffsdk.cpp / ff_batch9_o0_sdk2.cpp
    // (uint32_t == unsigned int on ARM32 ILP32); definition lives in
    // ffsdk.cpp, decl only here.
    static uint32_t crcTable[256]; // _ZN5ffsdk13NetworkServer8crcTableE @0x6a2808, .bss, 1024B
    static unsigned int crc32(const char *buf, int len);
};

// ADDRESS: FIRMWAREEXE 0x00279028
// SYMBOL: _ZN5ffsdk13NetworkServerD1Ev
// D0 @0x00279074 (30B, _ZN5ffsdk13NetworkServerD0Ev) is generated from
// this definition; stacking a second anchor here names the same
// declaration twice and rebrew skips the D0 record (cf. CommServerD0,
// generated with no anchor in this TU).
ffsdk::NetworkServer::~NetworkServer()
{
    stop();
}

// ----- Utils.cpp (ffsdk::Utils, 0x0027b00c) -----
class Utils {
public:
    static std::string toUpper(const std::string &str);
    static std::string toLower(const std::string &str);
    static int createThread(unsigned long *tid, void *(*fn)(void *), void *arg, unsigned int stackSize);
};

// ADDRESS: FIRMWAREEXE 0x0027b00c
// SYMBOL: _ZN5ffsdk5Utils7toUpperERKSs
std::string ffsdk::Utils::toUpper(const std::string &str)
{
    std::string ret(str);
    std::transform(str.begin(), str.end(), ret.begin(), ::toupper);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027b05c
// SYMBOL: _ZN5ffsdk5Utils7toLowerERKSs
std::string ffsdk::Utils::toLower(const std::string &str)
{
    std::string ret(str);
    std::transform(str.begin(), str.end(), ret.begin(), ::tolower);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0027ba64
// SYMBOL: _ZN5ffsdk5Utils12createThreadEPmPFPvS2_ES2_j
int ffsdk::Utils::createThread(unsigned long *tid, void *(*fn)(void *), void *arg, unsigned int stackSize)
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
// CloudClient.cpp / NetworkManager.cpp (0x002c7e74, 0x002caa80)
// ffupserver UpdateServerImpl.cpp (0x002cb94c, 0x002cde2c, 0x002d2648)
// -O0 -std=gnu++11; canonical homes ffupserver.cpp /
// ff_batch8_cloud_upserver.cpp. Kept VA-sorted here (see header).
// ============================================================

// Stock pthread entry is threadStatus (@0x2c9cb4, _Z12threadStatusPv):
// CloudClient::run passes 0x2c9cb5 as start routine (0x2c7e8a movw/movt).
// cloudClientThreadFunc has no .symtab symbol; declare the real one.
extern void *threadStatus(void *arg);

// Canonical head in ff_batch8_cloud_upserver.cpp (NetworkManager* +0x00,
// mutexes +0x38/+0xe0/+0xfc, callbacks from +0x114, m_thread +0x17c,
// m_attr +0x180). The full evidenced member spelling below replaces the
// former pad[0x17c] (same offsets/sizeof; this TU accesses only the tail,
// so codegen is unchanged). PrinterInfo/PrinterStatus typed as opaque
// byte arrays of canonical sizeof (0x30/0x90) here: no member of either
// is accessed in this TU, and spelling their string/vector members would
// add ctor/dtor calls to nothing. StatusRsp is fwd-declared only for the
// +0x114 callback signature (as in ffupserver.cpp).
struct StatusRsp;

class NetworkManager;

class CloudClient {
public:
    NetworkManager *m_netMgr;                     // +0x00
    std::string m_baseUrl;                        // +0x04
    uint8_t m_printerInfo[0x30];                  // +0x08 (PrinterInfo, ff_batch8_cloud_upserver.cpp)
    pthread_mutex_t m_infoMutex;                  // +0x38 (0x18 -> +0x50)
    uint8_t m_status[0x90];                       // +0x50 (PrinterStatus, canonical)
    pthread_mutex_t m_statusMutex;                // +0xe0 (0x18 -> +0xf8)
    int m_interval;                               // +0xf8
    pthread_mutex_t m_intervalMutex;              // +0xfc (0x18 -> +0x114)
    void (*m_notifyCb)(void *, StatusRsp *);      // +0x114
    void *m_notifyCtx;                            // +0x118
    pthread_mutex_t m_notifyMutex;                // +0x11c (0x18 -> +0x134)
    bool m_connStatus;                            // +0x134
    uint8_t pad_135[3];
    void (*m_connCb)(void *);                     // +0x138
    void *m_connCtx;                              // +0x13c
    pthread_mutex_t m_connMutex;                  // +0x140 (0x18 -> +0x158)
    void (*m_snapCb)(void *, std::string &);      // +0x158
    void *m_snapCtx;                              // +0x15c
    std::string m_snapshot;                       // +0x160
    pthread_mutex_t m_snapMutex;                  // +0x164 (0x18 -> +0x17c)
    pthread_t m_thread;                           // +0x17c
    pthread_attr_t m_attr;                        // +0x180

    int run();
};

// ADDRESS: FIRMWAREEXE 0x002c7e74
// SYMBOL: _ZN11CloudClient3runEv
int CloudClient::run()
{
    if (pthread_create(&m_thread, &m_attr, threadStatus, this) != 0) {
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
        buf->data = (char *)malloc(total + 1);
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

// Canonical PackageType per ff_batch10_o0_sdk2.cpp /
// ff_batch8_cloud_upserver.cpp. Mangling evidence: stock
// _ZN10ffupserver16UpdateServerImpl8downloadERKNS_13DownloadParamERKSt8functionIFvNS_11PackageTypeEddEE
// and ctor @0x2cb548 constructs std::function<void(PackageType,double,double)>
// at +0xb4 (bl _ZNSt8functionIFvN10ffupserver11PackageTypeEddEEC1Ev @0x2cb5ae);
// the former void(int,double,double) spelling here mismatched that type.
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

// Canonical CheckParam/DownloadParam per ff_batch8_cloud_upserver.cpp /
// ff_batch10_o0_sdk2.cpp (PkgVersionInfo hdrVersion 0x1c at +0x14,
// versions vector 12B at +0x30). Members spelled with the same types
// those TUs evidence; PkgVersionInfo's own members are not accessed
// here, so it stays an opaque 0x1c block. Sizeof unchanged (0x3c).
// The operator= decl is kept: checkUpdate assigns m_checkParam = param.
struct PkgVersionInfo {
    uint8_t pad[0x1c]; // PackageType type, major/minor/patch/appId/platform, time_t buildTime
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (0x1c -> +0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (12B -> +0x3c)
    CheckParam &operator=(const CheckParam &other);
};

struct DownloadParam {
    std::string vid;       // +0x8c (member offset in UpdateServerImpl)
    std::string pid;
    std::string sessionId;
    uint8_t pkgs[0x0c];    // vector<PkgDownloadInfo>, 12B (no access here)
}; // 0x18

// Canonical PackageUpdateInfo per ff_batch8_cloud_upserver.cpp (0x18:
// int code, string msg/sessionId, vector pkgs 12B). The 0x10 spelling
// in ff_batch10_o0_sdk2.cpp/ffupserver.cpp omits the +0x14 word; 0x18
// here is sizeof-evidence and does not affect offsets in this TU.
struct PackageInfo;

struct PackageUpdateInfo {
    int code;                            // +0x00
    std::string msg;                     // +0x04
    std::string sessionId;               // +0x08
    std::vector<PackageInfo> pkgs;       // +0x0c (12B -> +0x18)
    PackageUpdateInfo();
    ~PackageUpdateInfo();
};

// Canonical layout in ff_batch10_o0_sdk2.cpp / ff_batch8_cloud_upserver.cpp:
// +0x60 checkMutex, +0x78 checkThread, +0x8c downloadParam, +0xa4
// downloadCb, +0xb4 progressCb, +0xc4 downloadMutex, +0xdc downloadThread,
// +0xe0 stopDownload. pad2/pad3 here hid those; spelled out below with
// identical offsets for every member this TU touches.
class UpdateServerImpl {
public:
    int m_timeout;                                                       // +0x00
    std::string m_serverUrl;                                             // +0x04
    std::vector<std::string> m_serverUrls;                               // +0x08
    std::function<void(int, const std::string &)> m_errorCb;             // +0x14
    CheckParam m_checkParam;                                             // +0x24 (0x3c -> +0x60)
    pthread_mutex_t m_checkMutex;                                        // +0x60 (0x18 -> +0x78)
    pthread_t m_checkThread;                                             // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;          // +0x7c (16B -> +0x8c)
    DownloadParam m_downloadParam;                                       // +0x8c (0x18 -> +0xa4)
    std::function<void(int, const std::string &)> m_downloadCb;          // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb; // +0xb4
    pthread_mutex_t m_downloadMutex;                                     // +0xc4 (0x18 -> +0xdc)
    pthread_t m_downloadThread;                                          // +0xdc
    bool m_stopDownload;                                                 // +0xe0
    bool m_checking;                                                   // +0xe1
    bool m_isTestServer;                                               // +0xe2
    uint8_t pad_e3;                                                      // +0xe3 (alignment to +0xe4)
    pthread_attr_t m_threadAttr;                                         // +0xe4 (36B; ctor @0x2cb752 adds #228, checkUpdate pthread_create attr @0x2cba06)

    // .bss 0x6a2cc8, 12B _ZN10ffupserver16UpdateServerImpl11httpHeadersE
    // (vector<string>; definition lives in ff_batch10_o0_sdk2.cpp).
    static std::vector<std::string> httpHeaders;

    int checkUpdateForNewServer(PackageUpdateInfo &info);
    int checkUpdate(PackageUpdateInfo &info, const CheckParam &param);
};

// ADDRESS: FIRMWAREEXE 0x002cb94c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11checkUpdateERNS_17PackageUpdateInfoERKNS_10CheckParamE
int ffupserver::UpdateServerImpl::checkUpdate(PackageUpdateInfo &info, const CheckParam &param)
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

void *checkThreadFunc(void *arg);

} // namespace ffupserver

// ADDRESS: FIRMWAREEXE 0x002cde2c
// SYMBOL: _ZN10ffupserver15checkThreadFuncEPv
void *ffupserver::checkThreadFunc(void *arg)
{
    ffupserver::UpdateServerImpl *impl = (ffupserver::UpdateServerImpl *)arg;
    if (impl == 0) {
        fprintf(stderr, "%s: impl is null\n", "checkThreadFunc");
        pthread_exit(0);
    }
    ffupserver::PackageUpdateInfo info;
    impl->checkUpdate(info, impl->m_checkParam);
    if (impl->m_checkCb) {
        impl->m_checkCb(info);
    }
    pthread_exit(0);
}

namespace ffupserver {

class NetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
};

// ADDRESS: FIRMWAREEXE 0x002d2648
// SYMBOL: _ZN10ffupserver14NetworkManager17write_func_commonEPvjjS1_
size_t ffupserver::NetworkManager::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    size_t total = size * nmemb;
    WriteBuffer *buf = (WriteBuffer *)userdata;
    if (buf->data == 0) {
        buf->data = (char *)malloc(total + 1);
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
