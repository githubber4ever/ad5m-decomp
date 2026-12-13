// -O0 TU (do not merge with -O2 Qt TUs): CloudClient + ffupserver
// UpdateServerImpl tail functions; VAs verified contiguous per class
// (0x2c72c0-0x2c73c8, 0x2cb870/0x2ce560) via rebrew-functions.toml.
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <pthread.h>
#include <fstream>
#include <string>
#include <vector>
#include <functional>

class NetworkManager {
public:
    ~NetworkManager();
};

struct PrinterInfo {
    uint8_t pad[0x30];
    ~PrinterInfo();
};

struct StatusRsp;

struct PrinterStatus {
    uint8_t pad[0x90];
    ~PrinterStatus();
};

class CloudClient {
public:
    NetworkManager *m_netMgr;    // +0x00
    std::string m_baseUrl;       // +0x04
    PrinterInfo m_info;          // +0x08
    pthread_mutex_t m_infoMtx;   // +0x38
    PrinterStatus m_status;      // +0x50
    pthread_mutex_t m_statusMtx; // +0xe0
    int m_interval;              // +0xf8
    pthread_mutex_t m_intMtx;    // +0xfc
    // Canonical CloudClient callback/status layout, identical in
    // ff_batch8_cloud_upserver.cpp and ffupserver.cpp (setNotify /
    // setConnectionStatus / setConnectionChangeNotify /
    // setSnapshotGenerateCB bodies pin func+ctx pairs at these offsets).
    void (*m_notifyCb)(void *, StatusRsp *); // +0x114
    void *m_notifyCtx;                       // +0x118
    pthread_mutex_t m_notifyMtx;             // +0x11c
    bool m_connStatus;                       // +0x134
    uint8_t pad_135[3];
    void (*m_connCb)(void *); // +0x138
    void *m_connCtx;          // +0x13c
    pthread_mutex_t m_connMtx; // +0x140
    void (*m_snapCb)(void *, std::string &); // +0x158
    void *m_snapCtx;                         // +0x15c
    std::string m_snapshot;      // +0x160
    pthread_mutex_t m_snapMtx;   // +0x164
    pthread_t m_thread;          // +0x17c
    pthread_attr_t m_attr;       // +0x180

    ~CloudClient();
    int readRegistrationCodeFromLocal(const std::string &path, std::string &code);
};

// ADDRESS: FIRMWAREEXE 0x002c72c0
// SYMBOL: _ZN11CloudClientD1Ev
CloudClient::~CloudClient()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        pthread_join(m_thread, 0);
    }
    if (m_netMgr != 0) {
        delete m_netMgr;
    }
    pthread_mutex_destroy(&m_connMtx);
    pthread_mutex_destroy(&m_notifyMtx);
    pthread_mutex_destroy(&m_intMtx);
    pthread_mutex_destroy(&m_statusMtx);
    pthread_mutex_destroy(&m_infoMtx);
    pthread_mutex_destroy(&m_snapMtx);
    pthread_attr_destroy(&m_attr);
}

// ADDRESS: FIRMWAREEXE 0x002c73c8
// SYMBOL: _ZN11CloudClient29readRegistrationCodeFromLocalERKSsRSs
int CloudClient::readRegistrationCodeFromLocal(const std::string &path, std::string &code)
{
    char buf[32];
    std::ifstream ifs;
    ifs.open(path.c_str(), std::ios::in);
    if (!ifs) {
        return -1;
    }
    ifs.read(buf, sizeof(buf) - 1);
    int n = ifs.gcount();
    if (n != 6) {
        return -1;
    }
    buf[n] = '\0';
    code = buf;
    ifs.close();
    return 0;
}

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0
};

struct CheckParam {
    uint8_t pad[0x3c];
    ~CheckParam();
};

struct DownloadParam {
    uint8_t pad[0x18];
    ~DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
};

struct PackageUpdateInfo {
    uint8_t pad[0x18];
};

extern void *downloadThreadFunc(void *arg);

class UpdateServerImpl {
public:
    uint32_t pad0;                                                         // +0x00
    std::string m_url;                                                     // +0x04
    std::vector<std::string> m_headers;                                    // +0x08
    std::function<void(int, const std::string &)> m_errorCb;               // +0x14
    CheckParam m_checkParam;                                               // +0x24
    pthread_mutex_t m_checkMtx;                                            // +0x60
    pthread_t m_checkThread;                                               // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;              // +0x7c
    DownloadParam m_downloadParam;                                         // +0x8c
    std::function<void(int, const std::string &)> m_downloadCb;            // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb; // +0xb4
    pthread_mutex_t m_dlMtx;                                               // +0xc4
    pthread_t m_dlThread;                                                  // +0xdc
    bool m_stopDownload;                                                   // +0xe0
    uint8_t pad_e1[3];
    pthread_attr_t m_attr;                                                 // +0xe4

    ~UpdateServerImpl();
    bool threadExist(unsigned long tid);
    int download(const DownloadParam &param,
                 const std::function<void(int, const std::string &)> &cb,
                 const std::function<void(PackageType, double, double)> &progressCb);
};

// ADDRESS: FIRMWAREEXE 0x002cb870
// SYMBOL: _ZN10ffupserver16UpdateServerImplD1Ev
ffupserver::UpdateServerImpl::~UpdateServerImpl()
{
    if (threadExist(m_checkThread)) {
        pthread_cancel(m_checkThread);
        pthread_join(m_checkThread, 0);
    } else if (m_checkThread != 0) {
        pthread_join(m_checkThread, 0);
    }
    pthread_mutex_destroy(&m_checkMtx);
    pthread_mutex_destroy(&m_dlMtx);
    pthread_attr_destroy(&m_attr);
}

// 0x002ce560 (bare anchor retained: toml name is download(async); format-3 anchor mismatches, see ff_batch8_final_o0 warning)
int ffupserver::UpdateServerImpl::download(const DownloadParam &param,
                               const std::function<void(int, const std::string &)> &cb,
                               const std::function<void(PackageType, double, double)> &progressCb)
{
    pthread_mutex_lock(&m_dlMtx);
    m_downloadParam = param;
    m_downloadCb = cb;
    m_downloadProgressCb = progressCb;
    pthread_mutex_unlock(&m_dlMtx);

    if (threadExist(m_dlThread)) {
        return 0;
    }
    if (m_dlThread != 0) {
        pthread_join(m_dlThread, 0);
    }
    m_stopDownload = false;
    int ret = pthread_create(&m_dlThread, &m_attr, downloadThreadFunc, this);
    if (ret < 0) {
        fprintf(stderr, "%s: pthread_create failed %d\n", "download", ret);
        return ret;
    }
    return 0;
}

} // namespace ffupserver
