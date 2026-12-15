// TU layout: ffupserver::UpdateServer wrapper (pImpl forwarder),
// -O0 -std=gnu++11, VA-contiguous 0x002cb160-0x002cb294 (22 bound
// bodies, .symtab-verified: 8 UpdateServer + 14 std::shared_ptr/
// _Sp_counted_ptr instantiations forced by the ctor/dtor below;
// all kind="FUNCTION" -- first-party-template instantiations,
// not toolchain libstdc++ LIBRARY rows, cf. ff_batch10_ssio.cpp;
// C1/C2 alias @0x2cb161, D1/D2 @0x2cb1a5,
// then setErrorCB..stopDownload in VA order). Class-owned
// counterpart to ffupserver.cpp (UpdateServerImpl::stopDownload
// 0x002ce630 et al.): those Impl bodies live in ff_batch8/9/10_o0_*
// TUs with fuller UpdateServerImpl layouts; this TU only forwards
// through shared_ptr<UpdateServerImpl>. Kept separate until a rebrew
// rebind reconciles the conflicting Impl layouts - do not merge with
// -O2 Qt TUs, and do not merge across those Impl-layout variants.
// Consolidation barrier (verified 2026-12-15): 22/22 toml rows
// flag-homogeneous -O0 -std=gnu++11 FUNCTION (test this TU:
// 22/22 byte-match, 2 EXACT + 20 RELOC; @0x2cb160 test symbol
// is the C1 ctor alias of the toml C2 row, same VA/body), but
// canonical Impl homes
// (ffupserver.cpp, ff_batch8_cloud_upserver.cpp,
// ff_batch10_o0_sdk2.cpp) are outside writable scope and their
// Impl layouts conflict (see above); absorbing them needs
// rebrew rehome writing rebrew-functions.toml. Bodies stay put.

#include <stdint.h>
#include <stddef.h>
#include <time.h>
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

// Canonical PackageUpdateInfo (ff_batch10_o0_sdk2.cpp, 0x18B):
// declared-only here (complete type stays in Impl TUs); forward
// declaration suffices -- this TU only forwards references through
// shared_ptr<UpdateServerImpl>, so no UpdateServer codegen changes.
// PackageInfo (element of pkgs +0x0c) likewise forward-only here;
// its canonical layout lives in ff_batch10_o0_sdk2.cpp only.
struct PackageInfo;
struct PackageUpdateInfo;
struct PkgVersionInfo {
    PackageType type;   // +0x00 (CheckParam C1 @0x2cf008: no ctor call
                        // for +0x14..+0x2f subobject, 7x4B words)
    int major;          // +0x04
    int minor;          // +0x08
    int patch;          // +0x0c
    int appId;          // +0x10
    int platform;       // +0x14
    time_t buildTime;   // +0x18 (time_t is 4B on this ARM32 target;
                        // ff_batch10_o0_sdk2.cpp spells it time_t)
}; // 0x1c

struct PkgDownloadInfo {
    PackageType type;    // +0x00 (DownloadParam C1 @0x2cf0a4)
    std::string ver;     // +0x04
    std::string url;     // +0x08
    std::string savePath; // +0x0c
}; // 0x10

// Canonical layouts per ff_batch10_o0_sdk2.cpp, cross-checked against
// CheckParam C1 @0x2cf008 (string ctors at +0/+4/+8/+0xc/+0x10,
// vector<PkgVersionInfo> ctor at +0x30, none at +0x14) and
// DownloadParam C1 @0x2cf0a4 (string ctors at +0/+4/+8,
// vector<PkgDownloadInfo> at +0xc). Declared (not forward-only) so
// UpdateServerImpl below carries the real types; this TU only
// forwards through shared_ptr<UpdateServerImpl>, so no UpdateServer
// codegen changes.
struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (0x1c -> +0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (0x0c -> +0x3c)
}; // 0x3c

struct DownloadParam {
    std::string vid;                     // +0x00
    std::string pid;                     // +0x04
    std::string sessionId;               // +0x08
    std::vector<PkgDownloadInfo> pkgs;   // +0x0c (0x0c -> +0x18)
}; // 0x18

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
    CheckParam m_checkParam;                                                // +0x24 (0x3c)
    pthread_mutex_t m_checkMutex;                                           // +0x60
    pthread_t m_checkThread;                                                // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;               // +0x7c
    DownloadParam m_downloadParam;                                          // +0x8c (0x18)
    std::function<void(int, const std::string &)> m_downloadCb;             // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb;  // +0xb4
    pthread_mutex_t m_downloadMutex;                                        // +0xc4
    pthread_t m_downloadThread;                                             // +0xdc
    bool m_stopDownload;                                                    // +0xe0
    bool m_checking;                                                        // +0xe1 (strb.w 0,[this,#0xe1] @0x2cb5c6)
    bool m_isTestServer; // +0xe2 (strb.w ctor bool arg2,[this,#0xe2]
                         // @0x2cb5ce; tested @0x2cb5d2)
    // +0xe3: implicit 1B alignment pad before m_threadAttr (no member)
    pthread_attr_t m_threadAttr;                                            // +0xe4 (canonical ff_batch10_o0_sdk2.cpp)

    // .bss sec26 @0x6a2cc8, 12B OBJECT GLOBAL
    // _ZN10ffupserver16UpdateServerImpl11httpHeadersE
    // (std::vector<std::string>, old-ABI 3 words; ctor pushes
    // Content-Type/Connection). Canonical decl per
    // ff_batch10_o0_sdk2.cpp; sole definition lives there --
    // declaration only here, do not define (duplicate symbol).
    static std::vector<std::string> httpHeaders;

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

// Layout guards (canonical offsets per ff_batch10_o0_sdk2.cpp):
// converting any pad below into a wrongly-sized member breaks
// these instead of silently shifting UpdateServerImpl codegen.
static_assert(offsetof(PkgVersionInfo, buildTime) == 0x18, "PkgVersionInfo buildTime +0x18");
static_assert(sizeof(PkgVersionInfo) == 0x1c, "PkgVersionInfo 0x1c");
static_assert(offsetof(CheckParam, hardwareVersion) == 0x14, "CheckParam hardwareVersion +0x14");
static_assert(offsetof(CheckParam, versions) == 0x30, "CheckParam versions +0x30");
static_assert(sizeof(CheckParam) == 0x3c, "CheckParam 0x3c");
static_assert(offsetof(DownloadParam, pkgs) == 0x0c, "DownloadParam pkgs +0x0c");
static_assert(sizeof(DownloadParam) == 0x18, "DownloadParam 0x18");
static_assert(offsetof(UpdateServerImpl, m_checkParam) == 0x24, "UpdateServerImpl m_checkParam +0x24");
static_assert(offsetof(UpdateServerImpl, m_downloadParam) == 0x8c, "UpdateServerImpl m_downloadParam +0x8c");
static_assert(offsetof(UpdateServerImpl, m_stopDownload) == 0xe0, "UpdateServerImpl m_stopDownload +0xe0");
static_assert(offsetof(UpdateServerImpl, m_checking) == 0xe1, "UpdateServerImpl m_checking +0xe1");
static_assert(offsetof(UpdateServerImpl, m_isTestServer) == 0xe2, "UpdateServerImpl m_isTestServer +0xe2");
static_assert(offsetof(UpdateServerImpl, m_threadAttr) == 0xe4, "UpdateServerImpl m_threadAttr +0xe4 (implicit pad +0xe3)");
static_assert(offsetof(UpdateServerImpl, m_errorCb) == 0x14, "UpdateServerImpl m_errorCb +0x14");
static_assert(offsetof(UpdateServerImpl, m_checkMutex) == 0x60, "UpdateServerImpl m_checkMutex +0x60");
static_assert(offsetof(UpdateServerImpl, m_checkThread) == 0x78, "UpdateServerImpl m_checkThread +0x78");
static_assert(offsetof(UpdateServerImpl, m_checkCb) == 0x7c, "UpdateServerImpl m_checkCb +0x7c");
static_assert(offsetof(UpdateServerImpl, m_downloadCb) == 0xa4, "UpdateServerImpl m_downloadCb +0xa4");
static_assert(offsetof(UpdateServerImpl, m_downloadProgressCb) == 0xb4, "UpdateServerImpl m_downloadProgressCb +0xb4");
static_assert(offsetof(UpdateServerImpl, m_downloadMutex) == 0xc4, "UpdateServerImpl m_downloadMutex +0xc4");
static_assert(offsetof(UpdateServerImpl, m_downloadThread) == 0xdc, "UpdateServerImpl m_downloadThread +0xdc");
static_assert(offsetof(CheckParam, sn) == 0x00 && offsetof(CheckParam, oemName) == 0x10, "CheckParam strs");
static_assert(offsetof(DownloadParam, vid) == 0x00 && offsetof(DownloadParam, sessionId) == 0x08, "DownloadParam strs");
static_assert(offsetof(PkgVersionInfo, type) == 0x00 &&
              offsetof(PkgVersionInfo, appId) == 0x10 &&
              offsetof(PkgVersionInfo, platform) == 0x14, "PkgVersionInfo words");
static_assert(offsetof(PkgDownloadInfo, ver) == 0x04 && sizeof(PkgDownloadInfo) == 0x10, "PkgDownloadInfo 0x10");
static_assert(sizeof(UpdateServerImpl::httpHeaders) == 12, "UpdateServerImpl httpHeaders 12B .bss @0x6a2cc8");

class UpdateServer {
public:
    std::shared_ptr<UpdateServerImpl> m_impl; // +0x00 (8B shared_ptr)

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

static_assert(sizeof(UpdateServer) == 0x08, "UpdateServer shared_ptr 0x08");
static_assert(offsetof(UpdateServer, m_impl) == 0x00, "UpdateServer m_impl +0x00");

// ADDRESS: FIRMWAREEXE 0x002cb160
// SYMBOL: _ZN10ffupserver12UpdateServerC1Eib
// ADDRESS: FIRMWAREEXE 0x002cb2b8
// SYMBOL: _ZNSt12__shared_ptrIN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EED1Ev
// ADDRESS: FIRMWAREEXE 0x002cb2d4
// SYMBOL: _ZNSt10shared_ptrIN10ffupserver16UpdateServerImplEED1Ev
// ADDRESS: FIRMWAREEXE 0x002cb2f0
// SYMBOL: _ZNSt10shared_ptrIN10ffupserver16UpdateServerImplEEC1IS1_EEPT_
// ADDRESS: FIRMWAREEXE 0x002cb334
// SYMBOL: _ZNKSt12__shared_ptrIN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EEptEv
// ADDRESS: FIRMWAREEXE 0x002cb34c
// SYMBOL: _ZNSt12__shared_ptrIN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EEC1IS1_EEPT_
// ADDRESS: FIRMWAREEXE 0x002cb380
// SYMBOL: _ZNSt14__shared_countILN9__gnu_cxx12_Lock_policyE2EEC1IPN10ffupserver16UpdateServerImplEEET_
// ADDRESS: FIRMWAREEXE 0x002cb3e8
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EEC1ES2_
// ADDRESS: FIRMWAREEXE 0x002cb414
// SYMBOL: _ZNSt16_Sp_counted_baseILN9__gnu_cxx12_Lock_policyE2EED1Ev
// ADDRESS: FIRMWAREEXE 0x002cb470
// SYMBOL: _ZNSt16_Sp_counted_baseILN9__gnu_cxx12_Lock_policyE2EEC1Ev
// ADDRESS: FIRMWAREEXE 0x002cb4a0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EED1Ev
// ADDRESS: FIRMWAREEXE 0x002cb4d0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EED0Ev
// ADDRESS: FIRMWAREEXE 0x002cb4f0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
// ADDRESS: FIRMWAREEXE 0x002cb514
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EE10_M_destroyEv
// ADDRESS: FIRMWAREEXE 0x002cb530
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN10ffupserver16UpdateServerImplELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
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
