// TU layout (consolidated): -O0 cluster, blocks VA-sorted by original TU
// (firmwareExe .symtab STT_FILE): CloudClient.cpp (doNotify 0x2c7fdc,
// doConnectionStatusNotify 0x2c80bc), UpdateServerImpl.cpp (stopDownload
// 0x2ce630, threadExist 0x2ceef8, isResponseCodeSuccess 0x2cef2c),
// NetworkManager.cpp [ffupserver] (NetworkManager ctor 0x2d2604).
// Companions with contiguous VAs and identical -O0 flags live in
// ff_batch8_o0_extra.cpp: CloudClient::saveRegistrationCodeToLocal
// 0x2c7498, UpdateServerImpl::checkUpdate 0x2cb9b0, downloadThreadFunc
// 0x2ce64c, progressCB 0x2d2fb8 (layouts there are the full
// UpdateServerImpl ones; this file's pad-only view shares only the
// m_stopDownload +0xe0 slot), and ff_batch8_ffsdk2.cpp: CloudClient::run
// 0x2c7e74, NetworkManager::write_func_common 0x2caa80,
// ffupserver::UpdateServerImpl::checkUpdate 0x2cb94c, checkThreadFunc
// 0x2cde2c, ffupserver::NetworkManager::write_func_common 0x2d2648
// (VAs bound to that file; do not merge with -O2 Qt TUs).

#include <stdint.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <string>
#include <vector>
// No <functional>: this TU's recorded cflags have no -std=gnu++11, so
// std::function is unavailable (canonical siblings ff_batch8_ffsdk2 /
// ff_batch10_o0_sdk2 carry -std=gnu++11). Callback members below are
// 16B std::function-sized slots; see UpdateServerImpl comment.

struct StatusRsp;

class CloudClient {
public:
    typedef void (*StatusNotifyCb)(void *ctx, StatusRsp *rsp);
    typedef void (*ConnStatusNotifyCb)(void *ctx);

    // Canonical head in ff_batch8_cloud_upserver.cpp: m_notifyCb/m_notifyCtx
    // at +0x114/+0x118 guarded by m_notifyMutex (+0x11c), m_connCb/m_connCtx
    // at +0x138/+0x13c guarded by m_connMutex (+0x140); doNotify @0x2c7fdc
    // reads +0x114/+0x118, doConnectionStatusNotify @0x2c80bc +0x138/+0x13c.
    uint8_t pad0[0x114]; // head through +0x113 (canonical in ff_batch8_cloud_upserver.cpp)
    StatusNotifyCb m_notifyCb;   // +0x114
    void *m_notifyCtx;           // +0x118
    pthread_mutex_t m_notifyMutex; // +0x11c (0x18, ff_batch8_cloud_upserver.cpp)
    bool m_connStatus;           // +0x134
    uint8_t pad_135[3];
    ConnStatusNotifyCb m_connCb; // +0x138
    void *m_connCtx;             // +0x13c
    pthread_mutex_t m_connMutex; // +0x140 (0x18, canonical ff_batch8_cloud_upserver.cpp; guards m_connCb/m_connCtx, not accessed in this TU)

    int doNotify(StatusRsp *rsp);
    int doConnectionStatusNotify();
};

// ADDRESS: FIRMWAREEXE 0x002c7fdc
// SYMBOL: _ZN11CloudClient8doNotifyEP9StatusRsp
int CloudClient::doNotify(StatusRsp *rsp)
{
    if (m_notifyCb != 0) {
        m_notifyCb(m_notifyCtx, rsp);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c80bc
// SYMBOL: _ZN11CloudClient24doConnectionStatusNotifyEv
int CloudClient::doConnectionStatusNotify()
{
    if (m_connCb != 0) {
        m_connCb(m_connCtx);
    }
    return 0;
}

namespace ffupserver {

// Types for the canonical UpdateServerImpl head (ff_batch10_o0_sdk2.cpp):
// CheckParam 0x3c and DownloadParam 0x18 spelled with their evidenced
// members; only the +0xe0 slot is touched by this TU, offsets unchanged.
struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    uint8_t hardwareVersion[0x1c];        // +0x14 (PkgVersionInfo, ff_batch10_o0_sdk2.cpp)
    uint8_t versions[0x0c];               // +0x30 (vector<PkgVersionInfo>, 12B)
    CheckParam();
    ~CheckParam();
    CheckParam &operator=(const CheckParam &other);
}; // 0x3c

struct PackageUpdateInfo {
    uint8_t pad[0x10]; // ff_batch10_o0_sdk2.cpp: int code + msg/sessionId + pkgs vector
    PackageUpdateInfo();
    ~PackageUpdateInfo();
};

struct DownloadParam {
    std::string vid;       // +0x00
    std::string pid;       // +0x04
    std::string sessionId; // +0x08
    uint8_t pkgs[0x0c];    // +0x0c (vector<PkgDownloadInfo>, 12B)
    DownloadParam();
    ~DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
}; // 0x18

class UpdateServerImpl {
public:
    int m_timeout;                                                       // +0x00
    std::string m_serverUrl;                                             // +0x04
    std::vector<std::string> m_serverUrls;                               // +0x08
    uint8_t m_errorCb[0x10];                                             // +0x14 std::function<void(int,const std::string&)> (gnu++11 siblings; 16B)
    CheckParam m_checkParam;                                             // +0x24 (0x3c -> +0x60)
    pthread_mutex_t m_checkMutex;                                        // +0x60 (0x18 -> +0x78)
    pthread_t m_checkThread;                                             // +0x78
    uint8_t m_checkCb[0x10];                                             // +0x7c std::function<void(const PackageUpdateInfo&)> (16B -> +0x8c)
    DownloadParam m_downloadParam;                                       // +0x8c (0x18 -> +0xa4)
    uint8_t m_downloadCb[0x10];                                          // +0xa4 std::function<void(int,const std::string&)> (16B)
    uint8_t m_downloadProgressCb[0x10];                                  // +0xb4 std::function<void(PackageType,double,double)> (16B)
    pthread_mutex_t m_downloadMutex;                                     // +0xc4 (0x18 -> +0xdc)
    pthread_t m_downloadThread;                                          // +0xdc
    bool m_stopDownload;                                                 // +0xe0
    bool m_checking;                                                     // +0xe1
    bool m_isTestServer;                                                 // +0xe2

    int stopDownload();
    bool threadExist(unsigned long tid);
    static bool isResponseCodeSuccess(int code);
};

// ADDRESS: FIRMWAREEXE 0x002ce630
// SYMBOL: _ZN10ffupserver16UpdateServerImpl12stopDownloadEv
int ffupserver::UpdateServerImpl::stopDownload()
{
    m_stopDownload = true;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002ceef8
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11threadExistEm
bool ffupserver::UpdateServerImpl::threadExist(unsigned long tid)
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

// ADDRESS: FIRMWAREEXE 0x002cef2c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl21isResponseCodeSuccessEi
bool ffupserver::UpdateServerImpl::isResponseCodeSuccess(int code)
{
    return code == 200 || code == 0;
}

class NetworkManager {
public:
    double m_resumeFrom;                          // +0x00 (ff_batch10_o0_sdk2.cpp download(): m_resumeFrom=(double)pos, curl resume 30116; o0_extra ProgressCtx baseOffset)
    double m_lastNow;                             // +0x08 (progressCB @0x2d2fb8 lastNow, ff_batch8_o0_extra.cpp ProgressCtx)
    int m_field10;                                // +0x10 (ctor init 1; no evidenced name, do not rename)
    int (*m_progressCb)(void *, double, double);  // +0x14
    void *m_progressCtx;                          // +0x18

    NetworkManager();
};

// ADDRESS: FIRMWAREEXE 0x002d2604
// SYMBOL: _ZN10ffupserver14NetworkManagerC2Ev
ffupserver::NetworkManager::NetworkManager()
    : m_resumeFrom(0.0),
      m_lastNow(0.0),
      m_field10(1),
      m_progressCb(0),
      m_progressCtx(0)
{
}

} // namespace ffupserver
