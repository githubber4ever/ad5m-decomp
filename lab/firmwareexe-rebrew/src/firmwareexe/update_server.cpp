#include <stdint.h>
#include <memory>
#include <functional>
#include <string>
#include <vector>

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
    uint8_t pad[0xe0 - 0x24];
    bool m_stopDownload;                                                    // +0xe0
    uint8_t pad_tail[0x108 - 0xe1];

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
ffupserver::UpdateServer::UpdateServer(int a, bool b)
    : m_impl(new UpdateServerImpl(a, b))
{
}

// ADDRESS: FIRMWAREEXE 0x002cb1a4
ffupserver::UpdateServer::~UpdateServer()
{
}

// ADDRESS: FIRMWAREEXE 0x002cb1c0
void ffupserver::UpdateServer::setErrorCB(const std::function<void(int, const std::string &)> &cb)
{
    m_impl->setErrorCB(cb);
}

// ADDRESS: FIRMWAREEXE 0x002cb1e4
int ffupserver::UpdateServer::checkUpdate(PackageUpdateInfo &info, const CheckParam &param)
{
    return m_impl->checkUpdate(info, param);
}

// ADDRESS: FIRMWAREEXE 0x002cb210
int ffupserver::UpdateServer::checkUpdate(const CheckParam &param,
                              const std::function<void(const PackageUpdateInfo &)> &cb)
{
    return m_impl->checkUpdate(param, cb);
}

// ADDRESS: FIRMWAREEXE 0x002cb23c
int ffupserver::UpdateServer::download(const DownloadParam &param,
                           const std::function<void(PackageType, double, double)> &progressCb)
{
    return m_impl->download(param, progressCb);
}

// ADDRESS: FIRMWAREEXE 0x002cb268
int ffupserver::UpdateServer::download(const DownloadParam &param,
                           const std::function<void(int, const std::string &)> &errCb,
                           const std::function<void(PackageType, double, double)> &progressCb)
{
    return m_impl->download(param, errCb, progressCb);
}

// ADDRESS: FIRMWAREEXE 0x002cb294
int ffupserver::UpdateServer::stopDownload()
{
    return m_impl->stopDownload();
}

} // namespace ffupserver
