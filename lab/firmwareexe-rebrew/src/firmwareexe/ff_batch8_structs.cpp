#include <stdint.h>
#include <string>
#include <time.h>
#include <utility>
#include <vector>

// TU boundary (consolidation review): -O0 struct ctors/copy-assign/
// dtor TU; rebrew-functions.toml binds every VA below at -O0
// (-O0 -std=gnu++11, one flag set). Two clusters, kept together only
// because both are -O0 plain-struct TUs with no Qt dependency;
// bodies below the struct definitions are in VA order (verified in
// firmwareExe .symtab, nm -S):
//   PrinterInfo/PrinterStatus/StatusRspData/StatusRsp (+StatusDetail)
//     VA 0x002ca00c-0x002ca918, contiguous except interleaved
//     StatusDetail weak ctors (0x002ca0f0/0x002ca4cc/0x002ca7b4,
//     tracked in ff_batch9_struct_dtors.cpp)
//   ffupserver::RequestParam/CheckParam/DownloadParam/PackageInfo/
//     PackageUpdateInfo/PkgDownloadInfo   VA 0x002cefa8-0x002d2508,
//     sparse (weak vector instantiations interleaved, elsewhere)
// Do not merge with -O2 Qt TUs, and do not split without rebinding
// the file= entries in rebrew-functions.toml (outside this lane's
// writable scope). Canonical layouts are cross-checked in
// ff_batch9_struct_dtors.cpp / ff_batch10_o0_sdk2.cpp (see below).
// Binding caveat for the (copy)/(move) ctor rows below (0x002ca6b8,
// 0x002cf360, 0x002d0eec, 0x002d2508) - rebrew binding skips them
// because stored names carry a "(copy)"/"(move)" suffix no anchor
// name can carry, so the anchor-vs-metadata name check conflicts.
// Bodies compile to stored sizes at -O0; unskip via `rebrew source
// rename <VA> <plain-name>` (metadata-side fix, not a source change).

struct PrinterInfo {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    std::string s5;
    std::string s6;
    std::string s7;
    int i8;
    int i9;
    std::string s10;
    std::string s11;

    PrinterInfo();
    PrinterInfo &operator=(const PrinterInfo &other);
};

// ADDRESS: FIRMWAREEXE 0x002ca00c
// SYMBOL: _ZN11PrinterInfoC1Ev
PrinterInfo::PrinterInfo() {}

// Canonical layout per ff_batch9_o0_sdk.cpp (same 0x70 size; the old
// opaque pad hid the string/int members the defaulted copy ops touch).
struct StatusDetail {
    std::string s0;  // +0x00
    std::string s1;  // +0x04
    std::string s2;  // +0x08
    std::string s3;  // +0x0c
    std::string s4;  // +0x10
    std::string s5;  // +0x14
    int i6;          // +0x18
    int i7;          // +0x1c
    int i8;          // +0x20
    std::string s9;  // +0x24
    std::string s10; // +0x28
    int i11;         // +0x2c
    std::string s12; // +0x30
    std::string s13; // +0x34
    std::string s14; // +0x38
    std::string s15; // +0x3c
    int i16;         // +0x40
    int i17;         // +0x44
    struct Pair { int a; int b; };
    Pair d18;        // +0x48
    Pair d19;        // +0x50
    int i20;         // +0x58
    int i21;         // +0x5c
    int i22;         // +0x60
    int i23;         // +0x64
    int i24;         // +0x68
    int i25;         // +0x6c (sizeof = 0x70)
    StatusDetail();
    StatusDetail(const StatusDetail &other);
    ~StatusDetail();
    StatusDetail &operator=(const StatusDetail &other);
};

struct PrinterStatus {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    int i5;
    std::string s6;
    StatusDetail detail;
    std::string s7;

    PrinterStatus();
    PrinterStatus(const PrinterStatus &other);
    PrinterStatus &operator=(const PrinterStatus &other);
};

// ADDRESS: FIRMWAREEXE 0x002ca200
// SYMBOL: _ZN13PrinterStatusC1Ev
PrinterStatus::PrinterStatus() {}

// ADDRESS: FIRMWAREEXE 0x002ca2b8
// SYMBOL: _ZN11PrinterInfoaSERKS_
PrinterInfo &PrinterInfo::operator=(const PrinterInfo &other) { s0=other.s0; s1=other.s1; s2=other.s2; s3=other.s3; s4=other.s4; s5=other.s5; s6=other.s6; s7=other.s7; i8=other.i8; i9=other.i9; s10=other.s10; s11=other.s11; return *this; }

struct StatusRspData {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;

    StatusRspData();
    ~StatusRspData();
};

// ADDRESS: FIRMWAREEXE 0x002ca388
// SYMBOL: _ZN13StatusRspDataC1Ev
StatusRspData::StatusRspData() {}

// ADDRESS: FIRMWAREEXE 0x002ca3fc
// SYMBOL: _ZN13StatusRspDataD1Ev
StatusRspData::~StatusRspData() {}

struct StatusRsp {
    std::string s0;
    std::string s1;
    std::string s2;
    int i3;
    std::string s4;
    std::string s5;
    StatusRspData data;

    StatusRsp();
};

// ADDRESS: FIRMWAREEXE 0x002ca440
// SYMBOL: _ZN9StatusRspC1Ev
StatusRsp::StatusRsp() {}

// ADDRESS: FIRMWAREEXE 0x002ca6b8
// SYMBOL: _ZN13PrinterStatusC1ERKS_
PrinterStatus::PrinterStatus(const PrinterStatus &other) : s0(other.s0), s1(other.s1), s2(other.s2), s3(other.s3), s4(other.s4), i5(other.i5), s6(other.s6), detail(other.detail), s7(other.s7) {}

// ADDRESS: FIRMWAREEXE 0x002ca918
// SYMBOL: _ZN13PrinterStatusaSERKS_
PrinterStatus &PrinterStatus::operator=(const PrinterStatus &other) { s0=other.s0; s1=other.s1; s2=other.s2; s3=other.s3; s4=other.s4; i5=other.i5; s6=other.s6; detail=other.detail; s7=other.s7; return *this; }

namespace ffupserver {

// Canonical layout per ff_batch10_o0_sdk2.cpp (28B; appId/platform are
// sent as ?app_id=/&platform= in the download query there; sn/vid/pid/
// name/oemName are the JSON keys emitted by getCheckParamJson).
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
    int appId;        // +0x10 (sent as ?app_id= in download query)
    int platform;     // +0x14 (sent as &platform= in download query)
    time_t buildTime; // +0x18 (time_t, 4B on ARM32/glibc-2.19)
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (28B -> ends 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30

    CheckParam();
    CheckParam &operator=(const CheckParam &other);
};

// Canonical names per ff_batch10_o0_sdk2.cpp: ver (feedback()
// "Version" arg), url (NetworkManager::download url), savePath
// (download savePath). Layout unchanged (type + 3 strings, 0x10).
struct PkgDownloadInfo {
    PackageType type;   // +0x00
    std::string ver;      // +0x04
    std::string url;      // +0x08
    std::string savePath; // +0x0c

    PkgDownloadInfo(const PkgDownloadInfo &other);
    PkgDownloadInfo &operator=(const PkgDownloadInfo &other);
};

// Canonical names per ff_batch10_o0_sdk2.cpp: vid/pid (feedback JSON
// "VID"/"PID"), sessionId ("SessionID=" cookie). Layout unchanged.
struct DownloadParam {
    std::string vid;       // +0x00
    std::string pid;       // +0x04
    std::string sessionId; // +0x08
    std::vector<PkgDownloadInfo> pkgs; // +0x0c

    DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
};

// Canonical names per ff_batch10_o0_sdk2.cpp: forceUpdate
// ("force_update" JSON), buildTime (parserPackageInfo @0x2cdb94
// reads JSON "BuildTime" via strptime, zeroed with md5 at
// construction), ver/md5/url/changelistZhCN/changelistEn
// (getUpdateDownLoadUrl and changelist detail). Layout unchanged (0x20).
struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04
    time_t buildTime;              // +0x08
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c

    PackageInfo();
    PackageInfo(const PackageInfo &other);
    PackageInfo(PackageInfo &&other);
    PackageInfo &operator=(const PackageInfo &other);
};

// Canonical names per ff_batch10_o0_sdk2.cpp (layout unchanged):
// code/msg/sessionId, pkgs vector at +0x0c.
struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c

    PackageUpdateInfo();
    PackageUpdateInfo &operator=(const PackageUpdateInfo &other);
};

// Canonical names per ff_batch10_o0_sdk2.cpp: timeout/isPut drive the
// curl options in NetworkManager::get/post/download, cookie is sent as
// the SessionID header value, retry bounds the download retry loop,
// progressCb/progressData are the curl progress hook (kernel/control/
// library/softwareDownloadCB). Layout unchanged: initializer values map
// 1:1 (f0->timeout 0, f4->isPut false, url string->cookie empty,
// f24->retry 1, f28->progressCb 0, f32->progressData 0).
struct RequestParam {
    int timeout;                               // +0x00
    bool isPut;                                // +0x04
    std::string cookie;                        // +0x08
    std::vector<std::string> headers;          // +0x0c
    int retry;                                 // +0x18
    int (*progressCb)(void *, double, double); // +0x1c
    void *progressData;                        // +0x20

    RequestParam();
};

// ADDRESS: FIRMWAREEXE 0x002cefa8
// SYMBOL: _ZN10ffupserver12RequestParamC1Ev
ffupserver::RequestParam::RequestParam()
    : timeout(0), isPut(false), cookie(), headers(), retry(1), progressCb(0), progressData(0)
{
}

// ADDRESS: FIRMWAREEXE 0x002cf008
// SYMBOL: _ZN10ffupserver10CheckParamC1Ev
ffupserver::CheckParam::CheckParam() {}

// ADDRESS: FIRMWAREEXE 0x002cf0a4
// SYMBOL: _ZN10ffupserver13DownloadParamC1Ev
ffupserver::DownloadParam::DownloadParam() {}

// ADDRESS: FIRMWAREEXE 0x002cf114
// SYMBOL: _ZN10ffupserver10CheckParamaSERKS0_
ffupserver::CheckParam &ffupserver::CheckParam::operator=(const CheckParam &other) { sn=other.sn; vid=other.vid; pid=other.pid; name=other.name; oemName=other.oemName; hardwareVersion=other.hardwareVersion; versions=other.versions; return *this; }

// ADDRESS: FIRMWAREEXE 0x002cf204
// SYMBOL: _ZN10ffupserver11PackageInfoC1Ev
ffupserver::PackageInfo::PackageInfo() {}

// ADDRESS: FIRMWAREEXE 0x002cf27c
// SYMBOL: _ZN10ffupserver17PackageUpdateInfoC1Ev
ffupserver::PackageUpdateInfo::PackageUpdateInfo() {}

// ADDRESS: FIRMWAREEXE 0x002cf2bc
// SYMBOL: _ZN10ffupserver17PackageUpdateInfoaSERKS0_
ffupserver::PackageUpdateInfo &ffupserver::PackageUpdateInfo::operator=(const PackageUpdateInfo &other) { code=other.code; msg=other.msg; sessionId=other.sessionId; pkgs=other.pkgs; return *this; }

// ADDRESS: FIRMWAREEXE 0x002cf30c
// SYMBOL: _ZN10ffupserver13DownloadParamaSERKS0_
ffupserver::DownloadParam &ffupserver::DownloadParam::operator=(const DownloadParam &other) { vid=other.vid; pid=other.pid; sessionId=other.sessionId; pkgs=other.pkgs; return *this; }

// ADDRESS: FIRMWAREEXE 0x002cf360
// SYMBOL: _ZN10ffupserver15PkgDownloadInfoC1ERKS0_
ffupserver::PkgDownloadInfo::PkgDownloadInfo(const PkgDownloadInfo &other) : type(other.type), ver(other.ver), url(other.url), savePath(other.savePath) {}

// ADDRESS: FIRMWAREEXE 0x002d0eec
// SYMBOL: _ZN10ffupserver11PackageInfoC1ERKS0_
ffupserver::PackageInfo::PackageInfo(const PackageInfo &other) : type(other.type), forceUpdate(other.forceUpdate), buildTime(other.buildTime), ver(other.ver), md5(other.md5), url(other.url), changelistZhCN(other.changelistZhCN), changelistEn(other.changelistEn) {}

// ADDRESS: FIRMWAREEXE 0x002d1ddc
// SYMBOL: _ZN10ffupserver11PackageInfoaSERKS0_
ffupserver::PackageInfo &ffupserver::PackageInfo::operator=(const PackageInfo &other) { type=other.type; forceUpdate=other.forceUpdate; buildTime=other.buildTime; ver=other.ver; md5=other.md5; url=other.url; changelistZhCN=other.changelistZhCN; changelistEn=other.changelistEn; return *this; }

// ADDRESS: FIRMWAREEXE 0x002d2098
// SYMBOL: _ZN10ffupserver15PkgDownloadInfoaSERKS0_
ffupserver::PkgDownloadInfo &ffupserver::PkgDownloadInfo::operator=(const PkgDownloadInfo &other) { type=other.type; ver=other.ver; url=other.url; savePath=other.savePath; return *this; }

// ADDRESS: FIRMWAREEXE 0x002d2508
// SYMBOL: _ZN10ffupserver11PackageInfoC1EOS0_
// Stock calls the std::string move ctor directly per member (134B, no
// EH pads: string move is noexcept). std::move(other.sX) miscompiles at
// GCC 4.9 -O0 in a move-ctor init list (materializes a PackageInfo
// temporary via this ctor, 176B with r4 saved), so cast to string&&.
ffupserver::PackageInfo::PackageInfo(PackageInfo &&other) : type(other.type), forceUpdate(other.forceUpdate), buildTime(other.buildTime), ver(static_cast<std::string &&>(other.ver)), md5(static_cast<std::string &&>(other.md5)), url(static_cast<std::string &&>(other.url)), changelistZhCN(static_cast<std::string &&>(other.changelistZhCN)), changelistEn(static_cast<std::string &&>(other.changelistEn)) {}

} // namespace ffupserver
