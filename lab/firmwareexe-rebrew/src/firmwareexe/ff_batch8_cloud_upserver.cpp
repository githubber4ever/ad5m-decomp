// Consolidated class TU (stock STT_FILEs CloudClient.cpp /
// NetworkManager.cpp / UpdateServerImpl.cpp, units sharing -O0
// flags; cross-class merge kept only because rebrew source
// bindings live in this file):
//   ::CloudClient / ::NetworkManager  0x002c738c-0x002cab1c
//   ffupserver::{UpdateServerImpl,RequestParam,ResponseResult,NetworkManager}
//                                     0x002cb930-0x002d26e4
// All 34 rows -O0 -std=gnu++11 (verified in rebrew-functions.toml); no -O2 mixing.
// ::NetworkManager and ffupserver::NetworkManager are distinct classes.
// ffupserver layouts (UpdateServerImpl/RequestParam/ResponseResult/
// NetworkManager) declared in one block below; definitions VA-ordered.
// Cross-TU layouts: ff_batch8_structs.cpp (PrinterInfo/StatusDetail/PrinterStatus),
// ffupserver.cpp (CloudClient::doNotify/doConnectionStatusNotify), update_server.cpp.
// Consolidation re-verified 2026-12-13, re-verified 2026-12-14: remainder
// members of both classes (CloudClient ctor anchored in
// ffupserver.cpp @0x002c7070 but sourceless in the toml: no
// file/kind/name row, verification-only -- not a bound row like
// the others listed here;
// dtor/readRegistrationCodeFromLocal in ff_batch8_final_o0.cpp, run in
// ff_batch8_ffsdk2.cpp, doNotify/doConnectionStatusNotify in ffupserver.cpp,
// generateSnapshot in ff_batch9_o0_sdk2.cpp,
// saveRegistrationCodeToLocal in ff_batch8_o0_extra.cpp; UpdateServerImpl
// ctor/checkUpdateForNewServer/getUpdateDownLoadUrl/checkUpdate x2/
// getCheckParamJson/download/feedback in ff_batch10_o0_sdk2.cpp, dtor and
// download(async) in ff_batch8_final_o0.cpp, one checkUpdate in
// ff_batch8_ffsdk2.cpp, one checkUpdate(async) in ff_batch8_o0_extra.cpp,
// checkDownloadResult in ff_batch9_o0_sdk.cpp, stopDownload/threadExist/
// isResponseCodeSuccess in ffupserver.cpp; rebrew-functions.toml rows)
// share this file's -O0 flags and contiguous VA (0x002c7070..0x002d26e4), but
// splitting this file into cloudclient.cpp/ffupserver.cpp needs `rebrew source
// rehome`, which refuses C++ method names (see ff_batch8_singletons.cpp
// header; re-verified 2026-12-14: `rehome --dry-run
// 0x002c738c=src/firmwareexe/ffupserver.cpp` errors "does not define
// CloudClient::getTimeout"), so keep bindings here; do not merge -O2 rows in.
// Consolidation re-verified 2026-12-14: CameraFacade::
// qt_static_metacall @0x002715f4 binds in ff_batch8_app_helpers.cpp
// (VA sits in the moc cluster just before the ffsdk -O0 cluster
// starting 0x002723f0-, not 0x002c738c-; its .verification block
// renders under this file's heading in the
// toml, but the row's `file` binding is ff_batch8_app_helpers.cpp),
// and ffupserver namespace reopen
// at 0x002cdfc4 is load-bearing: rebrew anchor parser requires
// qualified ffupserver:: definitions (unqualified in-namespace
// form is skipped, cf. ffsdk.cpp compareFileInfo). VA-ordered,
// single pointer-cast block below, flags unchanged.
// Stock provenance (firmwareExe .symtab STT_FILE, readelf-verified
// 2026-12-14): CloudClient methods under CloudClient.cpp,
// ::NetworkManager (0x002ca9e0) under NetworkManager.cpp, ffupserver
// methods under UpdateServerImpl.cpp -- distinct original TUs,
// merged here only for binding locality (see rehome refusal above);
// do not split without a working C++-method rehome.
// Consolidation re-verified 2026-12-15 (rebrew 6.154.0): qualified
// rehome to ffupserver.cpp still refuses ("does not define
// CloudClient::getTimeout" / short-name ":getTimeout" likewise);
// stock split into cloudclient.cpp/ffupserver.cpp needs new files
// outside this lane's writable scope plus that rehome. Keep merged.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run --json): zero
// LIBRARY rows bound here (34 FUNCTION first-party rows, -O0 above).
// Toolchain archives: libstdc++.a 5/170B already LIBRARY,
// libgcc.a/libsupc++.a 0, libc_nonshared.a 5/96B untomled (CRT
// stubs, toml-lane only); upstream probes zlib 29/-O3, libqrencode
// 32/-O2, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC, minizip
// 44+34+16/-O0, tinyxml2 357/-O0 -fPIC, jsoncpp 1189/-O0 -fPIC,
// paho-mqtt-cpp async_client.cpp 86/-O3 -fPIC -std=gnu++11 -- all
// already LIBRARY, 0 new, none touch this TU's VAs. Do not
// hand-edit toml; never retag CloudClient/ffupserver as LIBRARY.
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <functional>
#include <time.h>

// Layouts cross-checked against ff_batch8_structs.cpp (PrinterInfo/PrinterStatus
// ctors, StatusDetail) and ff_batch9_struct_dtors2.cpp: sizes 0x30 / 0x70 / 0x90
// unchanged, so CloudClient member offsets below are unaffected.
// Member names canonical per ff_batch8_structs.cpp (status2json
// @0x002c875c JSON keys mapped 1:1; ff_batch9_struct_dtors2.cpp /
// ff_batch9_o0_sdk.cpp / ff_batch8_final_o0.cpp same order). This
// TU's bodies only copy whole structs, so renames are codegen-neutral;
// offsets and sizeof (0x30/0x70/0x90) unchanged.
struct PrinterInfo {
    std::string registrationCode; // +0x00
    std::string printerName;      // +0x04
    std::string vid;              // +0x08
    std::string pid;              // +0x0c
    std::string sn;               // +0x10
    std::string mac;              // +0x14
    std::string printerType;      // +0x18
    std::string measure;          // +0x1c
    int extruderCount;            // +0x20
    int extruderSepCount;         // +0x24
    std::string version;          // +0x28
    std::string authToken;        // +0x2c (sizeof = 0x30)
    PrinterInfo &operator=(const PrinterInfo &other);
};

// Canonical name StatusDetail per ff_batch8_structs.cpp (was StatusDetailInl
// with opaque pads). Pad ranges typed as the int/Pair members the defaulted
// copy ops there touch; offsets and sizeof (0x70) unchanged.
struct StatusDetail {
    std::string printerName;       // +0x00
    std::string registrationCode;  // +0x04
    std::string firmwareVersion;   // +0x08
    std::string printerType;       // +0x0c
    std::string measure;           // +0x10
    std::string ipAddress;         // +0x14
    int door;                      // +0x18 (canonical ff_batch8_structs.cpp)
    int filament;                  // +0x1c
    int cumulativeFilament;        // +0x20
    std::string jobId;             // +0x24
    std::string jobStatus;         // +0x28
    int jobErrorCode;              // +0x2c
    std::string gcodePath;         // +0x30
    std::string gcodeName;         // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    int printProgress;             // +0x40
    int duration;                  // +0x44
    struct Pair { int curTemp; int targetTemp; };
    Pair curTemps;                 // +0x48 (CurTemps int array, status2json)
    Pair targetTemps;              // +0x50 (TargetTemps int array)
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    int downloadProgress;          // +0x60
    int estimateTime;              // +0x64
    int estimateLengthRight;       // +0x68
    int estimateLengthLeft;        // +0x6c (sizeof = 0x70)
};

struct PrinterStatus {
    std::string registrationCode; // +0x00
    std::string sn;               // +0x04
    std::string mac;              // +0x08
    std::string authToken;        // +0x0c
    std::string status;           // +0x10
    int errorCode;                // +0x14
    std::string message;          // +0x18
    StatusDetail detail;          // +0x1c (0x70, canonical ff_batch8_structs.cpp)
    std::string snapshot;         // +0x8c (sizeof = 0x90)
    PrinterStatus &operator=(const PrinterStatus &other);
};

struct StatusRsp;

// Layout pins vs canonical ff_batch8_structs.cpp (sizes 0x30/0x70/0x90):
// fail compile if any PrinterInfo/StatusDetail/PrinterStatus offset drifts.
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char cc_assert_printerInfo_size[(sizeof(PrinterInfo) == 0x30) ? 1 : -1];
typedef char cc_assert_statusDetail_size[(sizeof(StatusDetail) == 0x70) ? 1 : -1];
typedef char cc_assert_printerStatus_size[(sizeof(PrinterStatus) == 0x90) ? 1 : -1];
typedef char cc_assert_statusDetail_door[(offsetof(StatusDetail, door) == 0x18) ? 1 : -1];
typedef char cc_assert_statusDetail_curTemps[(offsetof(StatusDetail, curTemps) == 0x48) ? 1 : -1];
#endif

// ============================================================
// CloudClient + NetworkManager (0x002c738c-0x002cab1c)
// ============================================================
class NetworkManager {
public:
    long m_timeout;          // +0x00
    pthread_mutex_t m_mutex; // +0x04

    NetworkManager(long timeout);
    ~NetworkManager();
    long getTimeout();
    int setTimeout(long timeout);
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCb)(void *, double, double, double, double), void *ctx);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *stream);
};


class CloudClient {
public:
    NetworkManager *m_netMgr;                // +0x00
    std::string m_baseUrl;                   // +0x04
    PrinterInfo m_printerInfo;               // +0x08
    pthread_mutex_t m_infoMutex;             // +0x38
    PrinterStatus m_status;                  // +0x50
    pthread_mutex_t m_statusMutex;           // +0xe0
    int m_interval;                          // +0xf8
    pthread_mutex_t m_intervalMutex;         // +0xfc
    void (*m_notifyCb)(void *, StatusRsp *); // +0x114
    void *m_notifyCtx;                       // +0x118
    pthread_mutex_t m_notifyMutex;           // +0x11c
    bool m_connStatus;                       // +0x134
    uint8_t pad_connStatus135[3]; // +0x135..0x137 (align m_connCb; canonical ff_batch8_final_o0.cpp/ffupserver.cpp spelling, was pad_135)
    void (*m_connCb)(void *);                // +0x138
    void *m_connCtx;                         // +0x13c
    pthread_mutex_t m_connMutex;             // +0x140
    void (*m_snapCb)(void *, std::string &); // +0x158
    void *m_snapCtx;                         // +0x15c
    std::string m_snapshot;                  // +0x160
    pthread_mutex_t m_snapMutex;             // +0x164
    pthread_t m_thread;                      // +0x17c
    pthread_attr_t m_threadAttr;             // +0x180 (canonical ff_batch8_final_o0.cpp ~CloudClient; ff_batch8_ffsdk2.cpp spells m_attr)

    long getTimeout();
    int setTimeout(long timeout);
    int stop();
    int getPrinterInfo(PrinterInfo &info);
    int setPrinterInfo(PrinterInfo &info);
    int setNotify(void (*cb)(void *, StatusRsp *), void *ctx);
    int getConnectionStatus(bool &status);
    int setConnectionStatus(bool status);
    int setConnectionChangeNotify(void (*cb)(void *), void *ctx);
    int reportStatus(const PrinterStatus &status);
    int getStatus(PrinterStatus &status);
    int setStatus(const PrinterStatus &status);
    int changeStatus(const PrinterStatus &status);
    int getInterval();
    int setInterval(int interval);
    int setSnapshotGenerateCB(void (*cb)(void *, std::string &), void *ctx);
    std::string snapshot();
    int download(const std::string &path, const std::string &savePath,
                 int (*progressCb)(void *, double, double, double, double), void *ctx);
};
// CloudClient offset pins (bodies above pin every offset; typedefs
// only fail compile on drift, emit no code). ILP32-only (see above).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char cc_assert_netmgr[(offsetof(CloudClient, m_netMgr) == 0x00) ? 1 : -1];
typedef char cc_assert_printerInfo[(offsetof(CloudClient, m_printerInfo) == 0x08) ? 1 : -1];
typedef char cc_assert_status[(offsetof(CloudClient, m_status) == 0x50) ? 1 : -1];
typedef char cc_assert_connCb[(offsetof(CloudClient, m_connCb) == 0x138) ? 1 : -1];
typedef char cc_assert_thread[(offsetof(CloudClient, m_thread) == 0x17c) ? 1 : -1];
typedef char cc_assert_threadAttr[(offsetof(CloudClient, m_threadAttr) == 0x180) ? 1 : -1];
typedef char cc_assert_cloudSize[(sizeof(CloudClient) == 0x1a4) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x002c738c
long CloudClient::getTimeout()
{
    return m_netMgr->getTimeout();
}

// ADDRESS: FIRMWAREEXE 0x002c73a8
int CloudClient::setTimeout(long timeout)
{
    return m_netMgr->setTimeout(timeout);
}

// ADDRESS: FIRMWAREEXE 0x002c7ef4
int CloudClient::stop()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        pthread_join(m_thread, 0);
        m_thread = 0;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c7f34
int CloudClient::getPrinterInfo(PrinterInfo &info)
{
    pthread_mutex_lock(&m_infoMutex);
    info = m_printerInfo;
    pthread_mutex_unlock(&m_infoMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c7f68
int CloudClient::setPrinterInfo(PrinterInfo &info)
{
    pthread_mutex_lock(&m_infoMutex);
    m_printerInfo = info;
    pthread_mutex_unlock(&m_infoMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c7f9c
int CloudClient::setNotify(void (*cb)(void *, StatusRsp *), void *ctx)
{
    pthread_mutex_lock(&m_notifyMutex);
    m_notifyCb = cb;
    m_notifyCtx = ctx;
    pthread_mutex_unlock(&m_notifyMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c800c
int CloudClient::getConnectionStatus(bool &status)
{
    pthread_mutex_lock(&m_connMutex);
    status = m_connStatus;
    pthread_mutex_unlock(&m_connMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c8044
int CloudClient::setConnectionStatus(bool status)
{
    pthread_mutex_lock(&m_connMutex);
    m_connStatus = status;
    pthread_mutex_unlock(&m_connMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c807c
int CloudClient::setConnectionChangeNotify(void (*cb)(void *), void *ctx)
{
    pthread_mutex_lock(&m_connMutex);
    m_connCb = cb;
    m_connCtx = ctx;
    pthread_mutex_unlock(&m_connMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c8320
int CloudClient::getStatus(PrinterStatus &status)
{
    pthread_mutex_lock(&m_statusMutex);
    status = m_status;
    pthread_mutex_unlock(&m_statusMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c8354
int CloudClient::setStatus(const PrinterStatus &status)
{
    pthread_mutex_lock(&m_statusMutex);
    m_status = status;
    pthread_mutex_unlock(&m_statusMutex);
    reportStatus(status);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c8390
int CloudClient::changeStatus(const PrinterStatus &status)
{
    pthread_mutex_lock(&m_statusMutex);
    m_status = status;
    pthread_mutex_unlock(&m_statusMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c83c4
int CloudClient::getInterval()
{
    pthread_mutex_lock(&m_intervalMutex);
    int v = m_interval;
    pthread_mutex_unlock(&m_intervalMutex);
    return v;
}

// ADDRESS: FIRMWAREEXE 0x002c83f4
int CloudClient::setInterval(int interval)
{
    pthread_mutex_lock(&m_intervalMutex);
    m_interval = interval;
    pthread_mutex_unlock(&m_intervalMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c8424
int CloudClient::setSnapshotGenerateCB(void (*cb)(void *, std::string &), void *ctx)
{
    pthread_mutex_lock(&m_snapMutex);
    m_snapCb = cb;
    m_snapCtx = ctx;
    pthread_mutex_unlock(&m_snapMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c86b8
std::string CloudClient::snapshot()
{
    std::string ret;
    pthread_mutex_lock(&m_snapMutex);
    ret = m_snapshot;
    pthread_mutex_unlock(&m_snapMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002c8704
int CloudClient::download(const std::string &path, const std::string &savePath,
                          int (*progressCb)(void *, double, double, double, double), void *ctx)
{
    std::string url = m_baseUrl + path;
    return m_netMgr->download(url, savePath, progressCb, ctx);
}

// ADDRESS: FIRMWAREEXE 0x002ca9e0
NetworkManager::NetworkManager(long timeout)
{
    m_timeout = timeout;
    pthread_mutex_init(&m_mutex, 0);
}

// ADDRESS: FIRMWAREEXE 0x002caa08
NetworkManager::~NetworkManager()
{
    pthread_mutex_destroy(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x002caa24
long NetworkManager::getTimeout()
{
    pthread_mutex_lock(&m_mutex);
    long t = m_timeout;
    pthread_mutex_unlock(&m_mutex);
    return t;
}

// ADDRESS: FIRMWAREEXE 0x002caa50
int NetworkManager::setTimeout(long timeout)
{
    pthread_mutex_lock(&m_mutex);
    m_timeout = timeout;
    pthread_mutex_unlock(&m_mutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002cab1c
size_t NetworkManager::write_func_download(void *ptr, size_t size, size_t nmemb, void *stream)
{
    size_t total = size * nmemb;
    FILE *fp = (FILE *)stream;
    size_t written = fwrite(ptr, 1, total, fp);
    if (written < total) {
        printf("save download file failed: %d\n", ferror(fp));
        return (size_t)-1;
    }
    return total;
}

// ============================================================
// ffupserver (0x002cb930-0x002d26e4) - distinct namespace from CloudClient above
// ============================================================

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PkgVersionInfo {
    PackageType type; // +0x00
    int major;        // +0x04
    int minor;        // +0x08
    int patch;        // +0x0c
    int appId;        // +0x10
    int platform;     // +0x14
    time_t buildTime; // +0x18
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (28B -> 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (12B -> 0x3c)
};

struct PkgDownloadInfo {
    PackageType type;     // +0x00
    std::string ver;      // +0x04
    std::string url;      // +0x08
    std::string savePath; // +0x0c
};

struct DownloadParam {
    std::string vid;                   // +0x00
    std::string pid;                   // +0x04
    std::string sessionId;             // +0x08
    std::vector<PkgDownloadInfo> pkgs; // +0x0c (12B -> 0x18)
};

struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04 ("force_update" JSON)
    // Canonical buildTime per ff_batch8_structs.cpp /
    // ff_batch10_o0_sdk2.cpp: parserPackageInfo @0x2cdb94 reads JSON
    // "BuildTime", strptime then str [r3,#8] @0x2cdc5e; zeroed with
    // md5 at construction. Same 4B slot (ARM32 time_t, glibc 2.19).
    time_t buildTime;              // +0x08
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c (12B -> 0x18)
};

class UpdateServerImpl {
public:
    // Leading members per canonical ff_batch10_o0_sdk2.cpp: int m_timeout
    // (+0x00), std::string m_serverUrl (+0x04), vector m_serverUrls (+0x08);
    // ff_batch8_final_o0.cpp spells +0x00 as pad/m_url vectors. Offsets of
    // the callbacks below unchanged.
    // pad1/pad2 replaced by the canonical typed members occupying them
    // (ff_batch10_o0_sdk2.cpp UpdateServerImpl ctor 0x002cb548 +
    // ff_batch8_final_o0.cpp ~UpdateServerImpl/download): CheckParam
    // +0x24 (0x3c), m_checkMutex +0x60 (0x18), m_checkThread +0x78,
    // m_checkCb +0x7c (0x10), DownloadParam +0x8c (0x18) ends +0xa4;
    // m_downloadMutex +0xc4 (0x18), m_downloadThread +0xdc ends +0xe0.
    // All fields 4B-aligned; offsets and sizeof unchanged.
    int m_timeout;                                                          // +0x00
    std::string m_serverUrl;                                                // +0x04
    std::vector<std::string> m_serverUrls;                                  // +0x08
    std::function<void(int, const std::string &)> m_errorCb;                  // +0x14
    CheckParam m_checkParam;                                                // +0x24 (0x3c)
    pthread_mutex_t m_checkMutex;                                           // +0x60
    pthread_t m_checkThread;                                                // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;               // +0x7c
    DownloadParam m_downloadParam;                                          // +0x8c (0x18)
    std::function<void(int, const std::string &)> m_downloadCb;               // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb;    // +0xb4
    pthread_mutex_t m_downloadMutex;                                        // +0xc4
    pthread_t m_downloadThread;                                             // +0xdc
    bool m_stopDownload;                                                      // +0xe0
    bool m_checking;                                                          // +0xe1
    bool m_isTestServer;                                                      // +0xe2
    uint8_t pad_threadAttr[1];                                                // +0xe3 (explicit pad to m_threadAttr alignment; canonical ff_batch8_final_o0.cpp/update_server.cpp spelling)
    pthread_attr_t m_threadAttr;                                             // +0xe4 (36B)

    // .bss sec26 @0x6a2cc8, OBJECT GLOBAL size 12B (= old-ABI
    // std::vector<std::string> _M_start/_M_finish/_M_end_of_storage)
    // _ZN10ffupserver16UpdateServerImpl11httpHeadersE (ctor pushes
    // Content-Type/Connection, canonical ff_batch10_o0_sdk2.cpp;
    // stock _GLOBAL__sub_I__ZN10ffupserver16UpdateServerImpl11httpHeadersE
    // @0x2cef99 inits it). Decl only: definition lives there.
    static std::vector<std::string> httpHeaders;

    void setErrorCB(const std::function<void(int, const std::string &)> &cb);
    void errorOccured(int code, const std::string &msg);
    void downloadCB(int code, const std::string &msg);
    int downloadProgressCB(PackageType type, double dlTotal, double dlNow);
};

// Free download callbacks forward ctx to UpdateServerImpl::downloadProgressCB.
int kernelDownloadCB(void *ctx, double dlTotal, double dlNow);
int controlDownloadCB(void *ctx, double dlTotal, double dlNow);
int libraryDownloadCB(void *ctx, double dlTotal, double dlNow);
int softwareDownloadCB(void *ctx, double dlTotal, double dlNow);

// Canonical layout per ff_batch8_structs.cpp (ffupserver::RequestParam ctor
// 0x002cefa8: timeout 0, isPut false, cookie empty, retry 1, cb/data 0).
// Was pad[8]+url+headers, which hid timeout/isPut and misnamed cookie as
// url; headers offset (+0x0c) and function symbols unchanged.
struct RequestParam {
    int timeout;                               // +0x00
    bool isPut;                                // +0x04
    std::string cookie;                        // +0x08 (was: url)
    std::vector<std::string> headers;          // +0x0c
    int retry;                                 // +0x18
    int (*progressCb)(void *, double, double); // +0x1c
    void *progressData;                        // +0x20

    RequestParam();
    ~RequestParam();
};

struct ResponseResult {
    int code;
    std::string body;

    ResponseResult();
    ~ResponseResult();
    ResponseResult &operator=(const ResponseResult &other);
};
// ffupserver offset pins (canonical ff_batch10_o0_sdk2.cpp /
// ff_batch8_final_o0.cpp; fail compile on drift, emit no code).
// ILP32-only (see PrinterInfo pins above).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char us_assert_impl_threadAttr[(offsetof(UpdateServerImpl, m_threadAttr) == 0xe4) ? 1 : -1];
typedef char us_assert_impl_checkParam[(offsetof(UpdateServerImpl, m_checkParam) == 0x24) ? 1 : -1];
typedef char us_assert_req_headers[(offsetof(RequestParam, headers) == 0x0c) ? 1 : -1];
typedef char us_assert_req_size[(sizeof(RequestParam) == 0x24) ? 1 : -1];
typedef char us_assert_resp_size[(sizeof(ResponseResult) == 0x08) ? 1 : -1];
// httpHeaders vs .symtab: _ZN10ffupserver16UpdateServerImpl11httpHeadersE
// @0x6a2cc8 12B OBJECT GLOBAL .bss sec26 (old-ABI vector triple).
typedef char us_assert_httpHeaders[(sizeof(UpdateServerImpl::httpHeaders) == 12) ? 1 : -1];
#endif

// Canonical layout per ff_batch10_o0_sdk2.cpp ffupserver::NetworkManager
// (ctor @0x2d2604: m_resumeFrom/m_lastNow doubles, +0x10=1, progress
// cb/ctx zeroed; progressCB reads +0x08/+0x14/+0x18). Was a static-only
// 1B shell; only write_func_download is defined in this TU, so spelling
// the members is codegen-neutral here (no member access/allocation).
class NetworkManager {
public:
    double m_resumeFrom;                         // +0x00
    double m_lastNow;                            // +0x08
    int m_field10;                               // +0x10 (ctor str #1; name unevidenced, canonical spelling kept)
    int (*m_progressCb)(void *, double, double); // +0x14
    void *m_progressCtx;                         // +0x18
    NetworkManager();
    int get(const std::string &url, const RequestParam &param, ResponseResult &result);
    int post(const std::string &url, const std::string &data, const RequestParam &param, ResponseResult &result);
    int download(const std::string &url, const std::string &savePath, const RequestParam &param, ResponseResult &result);
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *stream);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *stream);
};

// ADDRESS: FIRMWAREEXE 0x002cb930
void ffupserver::UpdateServerImpl::setErrorCB(const std::function<void(int, const std::string &)> &cb)
{
    m_errorCb = cb;
}

// ADDRESS: FIRMWAREEXE 0x002cdb64
void ffupserver::UpdateServerImpl::errorOccured(int code, const std::string &msg)
{
    if (m_errorCb) {
        m_errorCb(code, msg);
    }
}

// ADDRESS: FIRMWAREEXE 0x002cdeb4
void ffupserver::UpdateServerImpl::downloadCB(int code, const std::string &msg)
{
    if (m_downloadCb) {
        m_downloadCb(code, msg);
    }
}

} // namespace ffupserver

// ADDRESS: FIRMWAREEXE 0x002cdee4
int ffupserver::kernelDownloadCB(void *ctx, double dlTotal, double dlNow)
{
    ffupserver::UpdateServerImpl *impl = (ffupserver::UpdateServerImpl *)ctx;
    if (impl != 0) {
        return impl->downloadProgressCB(ffupserver::PKG_KERNEL, dlTotal, dlNow);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002cdf1c
int ffupserver::controlDownloadCB(void *ctx, double dlTotal, double dlNow)
{
    ffupserver::UpdateServerImpl *impl = (ffupserver::UpdateServerImpl *)ctx;
    if (impl != 0) {
        return impl->downloadProgressCB(ffupserver::PKG_CONTROL, dlTotal, dlNow);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002cdf54
int ffupserver::libraryDownloadCB(void *ctx, double dlTotal, double dlNow)
{
    ffupserver::UpdateServerImpl *impl = (ffupserver::UpdateServerImpl *)ctx;
    if (impl != 0) {
        return impl->downloadProgressCB(ffupserver::PKG_LIBRARY, dlTotal, dlNow);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002cdf8c
int ffupserver::softwareDownloadCB(void *ctx, double dlTotal, double dlNow)
{
    ffupserver::UpdateServerImpl *impl = (ffupserver::UpdateServerImpl *)ctx;
    if (impl != 0) {
        return impl->downloadProgressCB(ffupserver::PKG_SOFTWARE, dlTotal, dlNow);
    }
    return 0;
}

namespace ffupserver {

// ADDRESS: FIRMWAREEXE 0x002cdfc4
int ffupserver::UpdateServerImpl::downloadProgressCB(PackageType type, double dlTotal, double dlNow)
{
    if (m_downloadProgressCb) {
        m_downloadProgressCb(type, dlTotal, dlNow);
    }
    if (m_stopDownload) {
        return 1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002cf1a4
ffupserver::RequestParam::~RequestParam() {}

// ADDRESS: FIRMWAREEXE 0x002cf1cc
ffupserver::ResponseResult::ResponseResult() {}

// ADDRESS: FIRMWAREEXE 0x002cf1e8
ffupserver::ResponseResult::~ResponseResult() {}

// ADDRESS: FIRMWAREEXE 0x002d26e4
size_t ffupserver::NetworkManager::write_func_download(void *ptr, size_t size, size_t nmemb, void *stream)
{
    size_t total = size * nmemb;
    FILE *fp = (FILE *)stream;
    size_t written = fwrite(ptr, 1, total, fp);
    if (written < total) {
        printf("save download file failed: %d\n", ferror(fp));
        return (size_t)-1;
    }
    return total;
}

} // namespace ffupserver
