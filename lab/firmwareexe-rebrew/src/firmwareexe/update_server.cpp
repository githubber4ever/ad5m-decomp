// TU layout: ffupserver::UpdateServer wrapper (pImpl forwarder),
// -O0 -std=gnu++11, VA-contiguous 0x002cb160-0x002cb294. Class-owned
// counterpart to ffupserver.cpp (UpdateServerImpl::stopDownload
// 0x002ce630 et al.): those Impl bodies live in ff_batch8/9/10_o0_*
// TUs with fuller UpdateServerImpl layouts; this TU only forwards
// through shared_ptr<UpdateServerImpl>. Kept separate until a rebrew
// rebind reconciles the conflicting Impl layouts - do not merge with
// -O2 Qt TUs, and do not merge across those Impl-layout variants.

#include <stdint.h>
#include <memory>
#include <functional>
#include <string>
#include <vector>
#include <pthread.h>

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PackageUpdateInfo;
struct CheckParam;
struct DownloadParam;

class UpdateServerImpl {
public:
    // Canonical prefix per ff_batch10_o0_sdk2.cpp (UpdateServerImpl ctor
    // _ZN10ffupserver16UpdateServerImplC2Eib @0x2cb548 evidences
    // m_timeout/m_serverUrls; ffupserver.cpp stopDownload @0x2ce630
    // evidences m_stopDownload +0xe0). This TU only forwards through
    // shared_ptr<UpdateServerImpl>, so member offsets here do not affect
    // UpdateServer codegen; remaining tail stays opaque except the
    // evidenced m_stopDownload slot, previously buried in the pad.
    int m_timeout;                                                          // +0x00
    std::string m_serverUrl;                                                // +0x04
    std::vector<std::string> m_serverUrls;                                  // +0x08
    std::function<void(int, const std::string &)> m_errorCb;                  // +0x14
    // Canonical ff_batch10_o0_sdk2.cpp members filling the former pad
    // (ctor @0x2cb548 evidences the offsets; CheckParam 0x3c,
    // DownloadParam 0x18 per that TU). This TU only forwards through
    // shared_ptr<UpdateServerImpl>, so these do not affect UpdateServer
    // codegen; spelling them out removes the opaque pad without moving
    // m_stopDownload (+0xe0) or sizeof (0x108).
    struct CheckParamStorage {
        uint8_t pad[0x3c];
    };
    struct DownloadParamStorage {
        uint8_t pad[0x18];
    };
    CheckParamStorage m_checkParam;                                         // +0x24 (0x3c)
    pthread_mutex_t m_checkMutex;                                           // +0x60
    pthread_t m_checkThread;                                                // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;               // +0x7c
    DownloadParamStorage m_downloadParam;                                   // +0x8c (0x18)
    std::function<void(int, const std::string &)> m_downloadCb;             // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb;  // +0xb4
    pthread_mutex_t m_downloadMutex;                                        // +0xc4
    pthread_t m_downloadThread;                                             // +0xdc
    bool m_stopDownload;                                                    // +0xe0
    bool m_checking;                                                        // +0xe1 (ctor @0x2cb548)
    bool m_isTestServer;                                                    // +0xe2 (ctor @0x2cb548)
    uint8_t pad_e3[1];                                                      // +0xe3
    pthread_attr_t m_threadAttr;                                            // +0xe4

    UpdateServerImpl(int a, bool b);
    void setErrorCB(const std::function<void(int, const std::string &)> &cb);
    int checkUpdate(PackageUpdateInfo &info, const CheckParam &param);
    int checkUpdate(const CheckParam &param,
                    const std::function<void(const PackageUpdateInfo &)> &cb);
    int download(const DownloadParam &param,
                 const std::function<void(PackageType, double, double)> &progressCb);
    int download(const DownloadParam &param,
                 const std::function<void(int, const std::string &)> &errCb,
                 const std::function<void(PackageType, double, double)> &progressCb);
    int stopDownload();
};

class UpdateServer {
public:
    std::shared_ptr<UpdateServerImpl> m_impl;

    UpdateServer(int a, bool b);
    ~UpdateServer();
    void setErrorCB(const std::function<void(int, const std::string &)> &cb);
    int checkUpdate(PackageUpdateInfo &info, const CheckParam &param);
    int checkUpdate(const CheckParam &param,
                    const std::function<void(const PackageUpdateInfo &)> &cb);
    int download(const DownloadParam &param,
                 const std::function<void(PackageType, double, double)> &progressCb);
    int download(const DownloadParam &param,
                 const std::function<void(int, const std::string &)> &errCb,
                 const std::function<void(PackageType, double, double)> &progressCb);
    int stopDownload();
};

// ADDRESS: FIRMWAREEXE 0x002cb160
// SYMBOL: _ZN10ffupserver12UpdateServerC1Eib
ffupserver::UpdateServer::UpdateServer(int a, bool b)
    : m_impl(new UpdateServerImpl(a, b))
{
}

// ADDRESS: FIRMWAREEXE 0x002cb1a4
// SYMBOL: _ZN10ffupserver12UpdateServerD1Ev
ffupserver::UpdateServer::~UpdateServer()
{
}

// ADDRESS: FIRMWAREEXE 0x002cb1c0
// SYMBOL: _ZN10ffupserver12UpdateServer10setErrorCBERKSt8functionIFviRKSsEE
void ffupserver::UpdateServer::setErrorCB(const std::function<void(int, const std::string &)> &cb)
{
    m_impl->setErrorCB(cb);
}

// ADDRESS: FIRMWAREEXE 0x002cb1e4
// SYMBOL: _ZN10ffupserver12UpdateServer11checkUpdateERNS_17PackageUpdateInfoERKNS_10CheckParamE
int ffupserver::UpdateServer::checkUpdate(PackageUpdateInfo &info, const CheckParam &param)
{
    return m_impl->checkUpdate(info, param);
}

// ADDRESS: FIRMWAREEXE 0x002cb210
// SYMBOL: _ZN10ffupserver12UpdateServer11checkUpdateERKNS_10CheckParamERKSt8functionIFvRKNS_17PackageUpdateInfoEEE
int ffupserver::UpdateServer::checkUpdate(const CheckParam &param,
                              const std::function<void(const PackageUpdateInfo &)> &cb)
{
    return m_impl->checkUpdate(param, cb);
}

// ADDRESS: FIRMWAREEXE 0x002cb23c
// SYMBOL: _ZN10ffupserver12UpdateServer8downloadERKNS_13DownloadParamERKSt8functionIFvNS_11PackageTypeEddEE
int ffupserver::UpdateServer::download(const DownloadParam &param,
                           const std::function<void(PackageType, double, double)> &progressCb)
{
    return m_impl->download(param, progressCb);
}

// ADDRESS: FIRMWAREEXE 0x002cb268
// SYMBOL: _ZN10ffupserver12UpdateServer8downloadERKNS_13DownloadParamERKSt8functionIFviRKSsEERKS4_IFvNS_11PackageTypeEddEE
int ffupserver::UpdateServer::download(const DownloadParam &param,
                           const std::function<void(int, const std::string &)> &errCb,
                           const std::function<void(PackageType, double, double)> &progressCb)
{
    return m_impl->download(param, errCb, progressCb);
}

// ADDRESS: FIRMWAREEXE 0x002cb294
// SYMBOL: _ZN10ffupserver12UpdateServer12stopDownloadEv
int ffupserver::UpdateServer::stopDownload()
{
    return m_impl->stopDownload();
}

} // namespace ffupserver
