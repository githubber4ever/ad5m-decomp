// Consolidation re-verified 2026-12-14 (rebrew per-file --no-promote =
// pass, 9/9 EXACT/RELOC anchored here: 5 EXACT + 4 RELOC bodies below;
// 6 of the 9 VAs carry a rebrew-functions.toml file binding, the other
// 3 resolve from the // SYMBOL: anchors): already class-grouped -O0
// cluster, bodies in strict VA order (0x002c7070..0x002d2604, no VA
// moved, no duplicate VA).
// Symtab VA contiguity confirms the three original TUs below; boundary
// functions (sibling bodies out of writable scope) stay where bound --
// moving them would need a rebrew rehome per VA (never hand-edited toml)
// and a destination edit outside this file's scope.
// TU layout (consolidated): -O0 cluster, blocks VA-sorted by original TU:
// CloudClient.cpp (ctor 0x2c7070, doNotify 0x2c7fdc,
// doConnectionStatusNotify 0x2c80bc, reportStatus 0x2c80e8,
// updateSnapshot 0x2c855c),
// UpdateServerImpl.cpp (stopDownload 0x2ce630, threadExist 0x2ceef8,
// isResponseCodeSuccess 0x2cef2c), NetworkManager.cpp [ffupserver]
// (NetworkManager ctor 0x2d2604).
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
// Class-owned sectioning (2026-12-14, refreshed 2026-12-15): banners
// delimit the three original TUs (tu-coverage.txt STT_FILE); section
// bodies VA-sorted, decls grouped with bodies. Cross-file moves of
// the 3 VAs with no file= binding (0x2c7070/0x2c80e8/0x2c855c:
// toml RELOC rows with cflags but no file= -- verified 2026-12-15;
// they resolve via the // SYMBOL: anchors below) would need a
// rebrew rehome per VA (never hand-edited toml) + destination edit
// out of scope, so bodies stay bound here; sections make that
// split a cut-paste. No VA moved.
// Flag boundary (verified 2026-12-15, rebrew-functions.toml): all
// 9 VAs here record the identical -O0 set (no -std=gnu++11; 6 with
// file= binding, 3 RELOC rows above without); the companions named
// in the layout note above (ff_batch8_o0_extra.cpp,
// ff_batch8_ffsdk2.cpp) record differing sets and are separate TUs
// -- must NOT merge across either boundary.
// Library-attribution audit 2026-12-15 (re-verified 2026-12-15):
// all 9 bodies here are first-party bodies
// (CloudClient/UpdateServerImpl/NetworkManager are FlashForge
// code, not third-party); rebrew status count (10,551 LIBRARY,
// 8,618 sourceless + 1,933 file-bound; 2,563 FUNCTION, 224 rows
// with no kind yet) comes from match-lib entries, none bound to
// this file except the 6 FUNCTION rows above (the other 3 VAs
// here are kind-less RELOC rows resolving via // SYMBOL:). Dry-run
// match-lib against toolchain libstdc++.a matched only the same 5
// already-recorded LIBRARY symbols (170B; 3 EXACT + 2 RELOC)
// project-wide and libgcc.a matched 0 -- no VA in this TU is a
// libstdc++/libgcc bit, and no new entry was applied (all 5
// already LIBRARY in toml). libc_nonshared.a dry-run matches 5
// other VAs (96B eglibc __libc_csu_*/__stat/__fstat/stat64,
// 4 RELOC + 1 EXACT, 0x003975d0..0x0039762c) with no toml entries
// yet; pending --apply by the toml owner (rebrew-functions.toml
// is outside this run's writable scope, and none of those VAs
// is in this TU). Source-dir dry-runs likewise add nothing new
// (zlib 29 matched/0 new, libqrencode 32/0, librtmp 56/0,
// paho-mqtt-c 156/0 -- every VA already recorded).

#include <stdint.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <time.h> // time_t buildTime (canonical ff_batch10_o0_sdk2.cpp; 4B ARM32)
// No <functional>: this TU's recorded cflags have no -std=gnu++11, so
// std::function is unavailable (canonical siblings ff_batch8_ffsdk2 /
// ff_batch10_o0_sdk2 carry -std=gnu++11). Callback members below are
// 16B std::function-sized slots; see UpdateServerImpl comment.
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

// == CloudClient.cpp: CloudClient 0x002c7070..0x002c855c (STT_FILE CloudClient.cpp)
// Canonical StatusRspData/StatusRsp per ff_batch8_structs.cpp
// (parseRsp @0x002c930c layout; sizeof 0x14/0x2c). Declared (not
// defined) here: reportStatus calls their stock C1/D1 symbols.
struct StatusRspData {
    std::string jobId;      // +0x00
    std::string gcodePath;  // +0x04
    std::string gcodeName;  // +0x08
    std::string tmpModel;   // +0x0c
    std::string support;    // +0x10 (sizeof = 0x14)
    StatusRspData();
    ~StatusRspData();
};

struct StatusRsp {
    std::string registrationCode;  // +0x00
    std::string authToken;         // +0x04
    std::string printerName;       // +0x08
    int errorCode;                 // +0x0c
    std::string message;           // +0x10
    std::string command;           // +0x14
    StatusRspData data;            // +0x18
    uint8_t pad_end[12];           // +0x2c..0x37 reportStatus frame pin (sizeof = 0x38)
    StatusRsp();
    ~StatusRsp();
};
// Size pins (canonical ff_batch8_structs.cpp sizeof 0x14/0x2c; StatusRsp here
// carries a 12B reportStatus frame pad to 0x38, data offset +0x18 unchanged).
typedef char StatusRspData_size_must_be_0x14_ff[sizeof(StatusRspData) == 0x14 ? 1 : -1];
typedef char StatusRspData_at_0x18_in_StatusRsp[__builtin_offsetof(StatusRsp, data) == 0x18 ? 1 : -1];

// Canonical head types per ff_batch8_structs.cpp (the evidenced
// member names there: PrinterInfo keys from registerPrinter JSON
// @0x2c7534, StatusDetail/PrinterStatus keys from status2json
// @0x2c875c). Only the +0x114 notify slots are accessed in this TU;
// the typed head keeps every offset identical (0x114 total) and
// names the pthread_mutex_t guards the canonical TU evidences.
// Name-only consolidation vs the opaque s*/i* spellings; types,
// order, sizes unchanged (pinned by the typedef asserts below).
struct PrinterInfo {
    std::string registrationCode;  // +0x00
    std::string printerName;       // +0x04
    std::string vid;               // +0x08
    std::string pid;               // +0x0c
    std::string sn;                // +0x10
    std::string mac;               // +0x14
    std::string printerType;       // +0x18
    std::string measure;           // +0x1c
    int extruderCount;             // +0x20
    int extruderSepCount;          // +0x24
    std::string version;           // +0x28
    std::string authToken;         // +0x2c (sizeof = 0x30)
};
typedef char PrinterInfo_size_must_be_0x30[sizeof(PrinterInfo) == 0x30 ? 1 : -1];

struct StatusDetail {
    std::string printerName;       // +0x00
    std::string registrationCode;  // +0x04
    std::string firmwareVersion;   // +0x08
    std::string printerType;       // +0x0c
    std::string measure;           // +0x10
    std::string ipAddress;         // +0x14
    int door;                      // +0x18
    int filament;                  // +0x1c
    int cumulativeFilament;        // +0x20
    std::string jobId;             // +0x24
    std::string jobStatus;         // +0x28
    int jobErrorCode;              // +0x2c
    std::string gcodePath;         // +0x30
    std::string gcodeName;       // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    int printProgress;             // +0x40
    int duration;                  // +0x44
    struct Pair { int curTemp; int targetTemp; };
    Pair curTemps;                 // +0x48 (CurTemps int[2])
    Pair targetTemps;              // +0x50 (TargetTemps int[2])
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    int downloadProgress;          // +0x60
    int estimateTime;              // +0x64
    int estimateLengthRight;       // +0x68
    int estimateLengthLeft;        // +0x6c (sizeof = 0x70)
};
typedef char StatusDetail_size_must_be_0x70[sizeof(StatusDetail) == 0x70 ? 1 : -1];

struct PrinterStatus {
    std::string registrationCode;  // +0x00
    std::string sn;                // +0x04
    std::string mac;               // +0x08
    std::string authToken;         // +0x0c
    std::string status;            // +0x10
    int errorCode;                 // +0x14
    std::string message;           // +0x18
    StatusDetail detail;           // +0x1c (0x70)
    std::string snapshot;          // +0x8c (sizeof = 0x90)
    PrinterStatus();
    PrinterStatus(const PrinterStatus &other);
    ~PrinterStatus();
};
typedef char PrinterStatus_size_must_be_0x90[sizeof(PrinterStatus) == 0x90 ? 1 : -1];

// ::NetworkManager (global, distinct from ffupserver::NetworkManager
// below): only post() is called in this TU (reportStatus @0x2c80e8).
class NetworkManager {
public:
    long m_timeout;          // +0x00 (canonical ff_batch8_cloud_upserver.cpp; sizeof 0x1c)
    pthread_mutex_t m_mutex; // +0x04 (0x18 -> 0x1c)
    NetworkManager(long timeout);
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &resp);
};

void status2json(const PrinterStatus &status, std::string &out);
void parseRsp(std::string &rsp, StatusRsp &out);

class CloudClient {
public:
    typedef void (*StatusNotifyCb)(void *ctx, StatusRsp *rsp);
    typedef void (*ConnStatusNotifyCb)(void *ctx);
    typedef void (*SnapGenerateCb)(void *ctx, std::string &path); // canonical snap cb (ff_batch8_cloud_upserver.cpp m_snapCb)

    // Canonical typed head in ff_batch8_cloud_upserver.cpp: m_notifyCb/m_notifyCtx
    // at +0x114/+0x118 guarded by m_notifyMutex (+0x11c), m_connCb/m_connCtx
    // at +0x138/+0x13c guarded by m_connMutex (+0x140); doNotify @0x2c7fdc
    // reads +0x114/+0x118, doConnectionStatusNotify @0x2c80bc +0x138/+0x13c.
    NetworkManager *m_netMgr;                  // +0x00
    std::string m_baseUrl;                     // +0x04
    PrinterInfo m_printerInfo;                 // +0x08 (0x30 -> +0x38)
    pthread_mutex_t m_infoMutex;               // +0x38 (0x18 -> +0x50)
    PrinterStatus m_status;                    // +0x50 (0x90 -> +0xe0)
    pthread_mutex_t m_statusMutex;             // +0xe0 (0x18 -> +0xf8)
    int m_interval;                            // +0xf8
    pthread_mutex_t m_intervalMutex;           // +0xfc (0x18 -> +0x114)
    StatusNotifyCb m_notifyCb;   // +0x114
    void *m_notifyCtx;           // +0x118
    pthread_mutex_t m_notifyMutex; // +0x11c (0x18, ff_batch8_cloud_upserver.cpp)
    bool m_connStatus;           // +0x134
    uint8_t pad_connStatus135[3]; // +0x135..0x137 align m_connCb (was align_135; ff_batch8_cloud_upserver.cpp)
    ConnStatusNotifyCb m_connCb; // +0x138
    void *m_connCtx;             // +0x13c
    pthread_mutex_t m_connMutex; // +0x140 (0x18, canonical ff_batch8_cloud_upserver.cpp; guards m_connCb/m_connCtx, not accessed in this TU)
    // Canonical trailing head (ff_batch8_cloud_upserver.cpp CloudClient):
    // snap cb/ctx + snapshot string + mutex + thread; none accessed in
    // this TU, spelling them keeps every full-object offset identical.
    SnapGenerateCb m_snapCb;                 // +0x158
    void *m_snapCtx;                         // +0x15c
    std::string m_snapshot;                  // +0x160
    pthread_mutex_t m_snapMutex;             // +0x164 (0x18 -> +0x17c)
    pthread_t m_thread;                      // +0x17c
    pthread_attr_t m_threadAttr;             // +0x180 (canonical ff_batch8_final_o0.cpp)

    CloudClient(const std::string &baseUrl, int interval, long timeout);
    int doNotify(StatusRsp *rsp);
    int doConnectionStatusNotify();
    int reportStatus(const PrinterStatus &status);
    int updateSnapshot(const std::string &path);
    int generateSnapshot();
    std::string snapshot();
    int getConnectionStatus(bool &status);
    int setConnectionStatus(bool status);
};

int base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret);

// ADDRESS: FIRMWAREEXE 0x002c7070
// SYMBOL: _ZN11CloudClientC1ERKSsil
CloudClient::CloudClient(const std::string &baseUrl, int interval, long timeout)
    : m_netMgr(0),
      m_baseUrl(baseUrl),
      m_interval(interval),
      m_notifyCb(0),
      m_notifyCtx(0),
      m_connStatus(false),
      m_connCb(0),
      m_connCtx(0),
      m_snapCb(0),
      m_snapCtx(0),
      m_thread(0)
{
    pthread_mutex_init(&m_infoMutex, 0);
    pthread_mutex_init(&m_statusMutex, 0);
    pthread_mutex_init(&m_intervalMutex, 0);
    pthread_mutex_init(&m_notifyMutex, 0);
    pthread_mutex_init(&m_connMutex, 0);
    pthread_mutex_init(&m_snapMutex, 0);
    if (timeout > 0) {
        m_netMgr = new NetworkManager(timeout);
    } else {
        m_netMgr = new NetworkManager(10);
    }
    m_printerInfo.registrationCode = "";
    m_printerInfo.printerName = "";
    m_printerInfo.vid = "";
    m_printerInfo.pid = "";
    m_printerInfo.sn = "";
    m_printerInfo.mac = "";
    m_printerInfo.printerType = "";
    m_printerInfo.measure = "";
    m_printerInfo.extruderCount = 0;
    m_printerInfo.extruderSepCount = 0;
    m_printerInfo.version = "";
    m_printerInfo.authToken = "";
    pthread_attr_init(&m_threadAttr);
    if (pthread_attr_setstacksize(&m_threadAttr, 1048576) != 0) {
        puts("pthread_attr_setstacksize fail");
    }
}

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

// ADDRESS: FIRMWAREEXE 0x002c80e8
// SYMBOL: _ZN11CloudClient12reportStatusERK13PrinterStatus
int CloudClient::reportStatus(const PrinterStatus &status)
{
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    std::string url = m_baseUrl + "/printer/status";
    StatusRsp rsp;
    std::string body;
    std::string resp;
    PrinterStatus copy(status);
    if (generateSnapshot() == 0) {
        copy.snapshot = snapshot();
    }
    status2json(copy, body);
    int ret = m_netMgr->post(url, headers, body, resp);
    if (ret == 0) {
        bool connected;
        getConnectionStatus(connected);
        if (!connected) {
            setConnectionStatus(true);
            doConnectionStatusNotify();
        }
        parseRsp(resp, rsp);
    } else {
        bool connected;
        getConnectionStatus(connected);
        if (connected) {
            setConnectionStatus(false);
            doConnectionStatusNotify();
        }
    }
    doNotify(&rsp);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002c855c
// SYMBOL: _ZN11CloudClient14updateSnapshotERKSs
int CloudClient::updateSnapshot(const std::string &path)
{
    m_snapshot = "";
    if (path.empty()) {
        return 0;
    }
    int fd = open(path.c_str(), 0);
    if (fd < 0) {
        printf("open image file (%s) failed: %s\n", path.c_str(), strerror(errno));
        return -1;
    }
    struct stat st;
    if (fstat(fd, &st) < 0) {
        printf("stat image file failed: %s\n", strerror(errno));
        return -1;
    }
    long size = st.st_size;
    ssize_t bytesRead = 0;
    long offset = 0;
    unsigned char *buf = new unsigned char[size + 1];
    while (offset < size) {
        bytesRead = read(fd, buf + offset, 4096);
        if (bytesRead < 0) {
            delete[] buf;
            printf("stat image file failed: %s\n", strerror(errno));
            return -1;
        }
        if (bytesRead == 0) {
            break;
        }
        offset += bytesRead;
    }
    close(fd);
    base64Encode(buf, offset, m_snapshot);
    delete[] buf;
    return 0;
}

namespace ffupserver {
// == UpdateServerImpl.cpp: UpdateServerImpl 0x002ce630..0x002cef2c
// (ffupserver::NetworkManager section below at its decl; VA-sorted)

// Types for the canonical UpdateServerImpl head (ff_batch10_o0_sdk2.cpp):
// CheckParam 0x3c and DownloadParam 0x18 spelled with their evidenced
// members; only the +0xe0 slot is touched by this TU, offsets unchanged.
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
    time_t buildTime; // +0x18 (canonical ff_batch10_o0_sdk2.cpp; 4B ARM32)
}; // 0x1c (ff_batch10_o0_sdk2.cpp canonical)

struct PkgDownloadInfo {
    PackageType type;   // +0x00
    std::string ver;    // +0x04
    std::string url;    // +0x08
    std::string savePath; // +0x0c
    PkgDownloadInfo(const PkgDownloadInfo &);
    ~PkgDownloadInfo();
    PkgDownloadInfo &operator=(const PkgDownloadInfo &);
}; // 0x10 (ff_batch10_o0_sdk2.cpp canonical head)

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (0x1c -> +0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (12B -> +0x3c)
    CheckParam();
    ~CheckParam();
    CheckParam &operator=(const CheckParam &other);
}; // 0x3c

struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04
    time_t buildTime;              // +0x08 (canonical ff_batch10_o0_sdk2.cpp)
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c
    PackageInfo();
    PackageInfo(const PackageInfo &);
    // NOTE: canonical ff_batch10_o0_sdk2.cpp:262 also declares
    // PackageInfo(PackageInfo&&), but this TU's recorded cflags
    // have no -std=gnu++11 (see file header), so rvalue-ref syntax
    // is unavailable here; declared-only there, omitted here.
    ~PackageInfo();
    PackageInfo &operator=(const PackageInfo &);
}; // 0x20 (ff_batch10_o0_sdk2.cpp canonical head)

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c (12B -> +0x18)
    PackageUpdateInfo();
    ~PackageUpdateInfo();
    PackageUpdateInfo &operator=(const PackageUpdateInfo &);
};

struct DownloadParam {
    std::string vid;       // +0x00
    std::string pid;       // +0x04
    std::string sessionId; // +0x08
    std::vector<PkgDownloadInfo> pkgs; // +0x0c (12B -> +0x18)
    DownloadParam();
    ~DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
}; // 0x18

// Size pins for the spelled heads above (canonical ff_batch10_o0_sdk2.cpp
// sizes; fail compile if a member type change drifts them).
typedef char PkgVersionInfo_size_must_be_0x1c[sizeof(PkgVersionInfo) == 0x1c ? 1 : -1];
typedef char CheckParam_size_must_be_0x3c[sizeof(CheckParam) == 0x3c ? 1 : -1];
typedef char PackageInfo_size_must_be_0x20[sizeof(PackageInfo) == 0x20 ? 1 : -1];
typedef char PackageUpdateInfo_size_must_be_0x18[sizeof(PackageUpdateInfo) == 0x18 ? 1 : -1];
typedef char DownloadParam_size_must_be_0x18[sizeof(DownloadParam) == 0x18 ? 1 : -1];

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
    uint8_t pad_e3[0x01];                                                // +0xe3 (align m_threadAttr; canonical ff_batch8_o0_extra.cpp)
    pthread_attr_t m_threadAttr;                                         // +0xe4 (pthread_attr_init/setstacksize, UpdateServerImpl ctor @0x2cb548; canonical ff_batch10_o0_sdk2.cpp/ff_batch8_cloud_upserver.cpp)

    // .bss 0x6a2cc8, 12B OBJECT GLOBAL
    // _ZN10ffupserver16UpdateServerImpl11httpHeadersE (canonical
    // decl ff_batch10_o0_sdk2.cpp:354-359/update_server.cpp:112-118;
    // sole definition lives in ff_batch10_o0_sdk2.cpp -- declare-only
    // here, never define, to avoid duplicate symbol).
    static std::vector<std::string> httpHeaders;

    int stopDownload();
    bool threadExist(unsigned long tid);
    static bool isResponseCodeSuccess(int code);
};

// Offset pins for the spelled UpdateServerImpl head (standard-layout
// class modulo std::function-sized byte slots, which keep offsets).
typedef char UpdateServerImpl_m_checkParam_at_0x24[__builtin_offsetof(UpdateServerImpl, m_checkParam) == 0x24 ? 1 : -1];
typedef char UpdateServerImpl_m_downloadParam_at_0x8c[__builtin_offsetof(UpdateServerImpl, m_downloadParam) == 0x8c ? 1 : -1];
typedef char UpdateServerImpl_m_stopDownload_at_0xe0[__builtin_offsetof(UpdateServerImpl, m_stopDownload) == 0xe0 ? 1 : -1];
typedef char UpdateServerImpl_m_threadAttr_at_0xe4[__builtin_offsetof(UpdateServerImpl, m_threadAttr) == 0xe4 ? 1 : -1];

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

// == NetworkManager.cpp [ffupserver]: ffupserver::NetworkManager 0x002d2604 (distinct from ::NetworkManager above)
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
