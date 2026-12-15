#include <stdint.h>
#include <string>
#include <time.h>
#include <vector>

// TU boundary (consolidation review): -O0 struct ctors/copy-assign/
// dtor TU; rebrew-functions.toml binds every VA below at -O0
// (-O0 -std=gnu++11, one flag set). Two clusters, kept together only
// because both are -O0 plain-struct TUs with no Qt dependency;
// within each cluster all struct definitions precede that
// cluster's bodies, bodies in VA order (verified in firmwareExe
// .symtab, nm -S; the ffupserver definitions sit inside
// `namespace ffupserver` after the Printer bodies, so the file
// as a whole is cluster1-defs, cluster1-bodies, cluster2-defs,
// cluster2-bodies):
//   PrinterInfo/PrinterStatus/StatusRspData/StatusRsp (+StatusDetail)
//     VA 0x002ca00c-0x002ca918, contiguous except interleaved
//     StatusDetail ctors (0x002ca0f0/0x002ca4cc/0x002ca7b4,
//     file= bound in ff_batch9_o0_sdk.cpp; declared here only
//     as a PrinterStatus member, bodies not duplicated here)
//   ffupserver::RequestParam/CheckParam/DownloadParam/PackageInfo/
//     PackageUpdateInfo/PkgDownloadInfo   VA 0x002cefa8-0x002d2508,
//     sparse (weak vector instantiations interleaved, elsewhere)
// Do not merge with -O2 Qt TUs, and do not split without rebinding
// the file= entries in rebrew-functions.toml (outside this lane's
// writable scope). Canonical layouts are cross-checked in
// ff_batch9_o0_sdk.cpp / ff_batch10_o0_sdk2.cpp (see below).
// Consolidation note (this lane): this TU is the canonical
// declaration site for the Printer/ffupserver plain structs
// below; the same member order/types are repeated in
// ff_batch9_o0_sdk.cpp, ff_batch8_final_o0.cpp,
// ff_batch8_cloud_upserver.cpp, ff_batch9_struct_dtors*.cpp and
// ffupserver.cpp because each TU is compiled standalone by
// rebrew (no shared-header include path in recorded cflags).
// Extracting a shared header needs rebinding every file= row in
// rebrew-functions.toml (outside this lane's writable scope);
// until then keep member order/types byte-identical across all
// copies and pin sizes with the typedef asserts below. No
// raw byte-padding structs remain in this TU (former opaque
// pads replaced by evidenced named members; see per-struct
// comments). std::string is 1 word on ARM32 libstdc++,
// matching ff_batch10_o0_sdk2.cpp/ff_batch9_o0_sdk.cpp copies.
// Printer cluster bodies VA-ordered: 0x2ca00c PrinterInfo ctor,
// 0x2ca200 PrinterStatus ctor, 0x2ca2b8 PrinterInfo assign,
// 0x2ca388/0x2ca3fc StatusRspData ctor/dtor, 0x2ca440 StatusRsp
// ctor, 0x2ca6b8 PrinterStatus copy-ctor (bare-VA binding, see
// below), 0x2ca918 PrinterStatus assign. ffupserver bodies
// VA-ordered 0x2cefa8..0x2d2508. Splitting either cluster needs
// rebinding file= rows in rebrew-functions.toml (outside scope).
// Binding for the (copy)/(move) ctor rows below (0x002ca6b8,
// 0x002cf360, 0x002d0eec, 0x002d2508): stored names carry a
// "(copy)"/"(move)" suffix no ADDRESS anchor can carry, so any
// anchor conflicts and rebrew skips the row. Unskipped source-side
// 2026-12-14 (rebrew 6.154.0): bare-VA comments naming the mangled
// symbol instead of ADDRESS anchors -- metadata name+symbol binding
// then resolves each copy/move ctor by symbol, exactly as
// StatusDetail's copy ctor in ff_batch9_o0_sdk.cpp (see its note).
// All four verify RELOC at stored sizes (250B/108B/186B/134B).
// Metadata-side rename/rebind still blocked (verified): rename
// rejects `::`; rebind refuses "replacement is
// outside the target/shared source discovery roots". No file move
// is possible in this lane; keep both clusters VA-ordered here.
// LIBRARY audit 2026-12-14 (rebrew 6.154.0, --dry-run only --apply
// writes rebrew-functions.toml, outside this lane): self
// match-lib at this TU's recorded flags (-O0 -std=gnu++11) matches
// 238 (67 EXACT / 171 RELOC, 11,268B): the 21 anchored FUNCTION
// rows above + 6 already-LIBRARY rows (0x00275390 _ZnwjPv tinyxml2
// note; 0x0027571c..0x002778f0 libstdc++ weak vector/allocator) +
// 211 std:: weak instantiations emitted by this TU's vector/
// string members with no toml row yet (e.g. _ZdlPvS_ @0x002753a8,
// _ZNSt6vectorIN10ffupserver....EEE...). Those 211 stay unanchored
// LIBRARY candidates for a toml-writing match-lib --apply lane,
// never FUNCTION anchors here; at plain -O2 (no -std=gnu++11) this
// TU fails to compile (PackageInfo&& move ctor), so the recorded
// flags are load-bearing. No third-party symbol is anchored here
// and no first-party row above is tagged LIBRARY.
// AUTO_FIX consolidation (this lane, in-file only): both -O0
// clusters are already self-contained (defs-then-VA-ascending-
// bodies; Printer 0x2ca00c..0x2ca918, ffupserver
// 0x2cefa8..0x2d2508 incl. bare-VA copy/move rows, 17 anchored +
// 4 bare-VA, 0 drops/dup) and must not merge with -O2 Qt TUs;
// splitting either cluster or extracting a shared header needs
// file= rebinding of every row in rebrew-functions.toml
// (outside this lane), so no move was executed. Sizes pinned by
// typedef asserts below.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, this lane,
// --dry-run only, recorded -O0 -std=gnu++11 flags): self match-lib
// 238 (67 EXACT / 171 RELOC, 11,268B) unchanged -- 21 anchored
// FUNCTION + 6 already-LIBRARY + 211 std:: weak candidates still
// unanchored (toml-writing --apply lane owns those rows).
// Attribution unchanged: 0 LIBRARY bound here, 0 mis-tags.

// (0x002c7534): JSON keys in .rodata mapped 1:1 to offsets (+0x00
// RegistrationCode, +0x04 PrinterName, +0x08 Vid, +0x0c Pid, +0x10
// SN, +0x14 MAC, +0x18 PrinterType, +0x1c Measure, +0x20
// ExtruderCount int, +0x24 ExtruderSepCount int, +0x28 Version,
// +0x2c AuthToken; sizeof 0x30). Layout/types unchanged.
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
    std::string authToken;         // +0x2c

    PrinterInfo();
    PrinterInfo &operator=(const PrinterInfo &other);
};
typedef char PrinterInfo_size_must_be_0x30[sizeof(PrinterInfo) == 0x30 ? 1 : -1];

// Canonical layout per ff_batch9_o0_sdk.cpp (same 0x70 size; the old
// opaque pad hid the string/int members the defaulted copy ops touch).
// Names from status2json (0x002c875c): JSON keys mapped 1:1 to
// StatusDetail members below (offsets relative to StatusDetail;
// absolute in PrinterStatus @+0x1c: printerName +0x1c,
// registrationCode +0x20, firmwareVersion +0x24, printerType +0x28,
// measure +0x2c, ipAddress +0x30, door +0x34, filament +0x38,
// cumulativeFilament +0x3c, jobId +0x40, jobStatus +0x44,
// jobErrorCode +0x48, gcodePath +0x4c, gcodeName +0x50,
// tmpModel +0x54, support +0x58, printProgress +0x5c, duration
// +0x60, curTemps +0x64, targetTemps +0x6c, platformCurTemp +0x74,
// platformTargetTemp +0x78, downloadProgress +0x7c, estimateTime
// +0x80, estimateLengthRight +0x84, estimateLengthLeft +0x88).
// Binary-verified 2026-12-13: status2json loads "PrinterName" key
// @0x616f4c from PrinterStatus+0x1c (add.w r2,r3,#28 @0x2c8858),
// "RegistrationCode" @0x616f38 from +0x20 (@0x2c8896), int loads
// Door +0x34 @0x2c89cc, Filament +0x38, PrintProgress +0x5c
// @0x2c8c3c, Duration +0x60, PlatformCurTemp +0x74 int-Value,
// PlatformTargetTemp +0x78 int, DownloadProgress +0x7c /
// EstimateTime +0x80 / Right +0x84 / Left +0x88 int-as-double
// (ldr.w + __aeabi_i2d + Value(double)), CurTemps array built at
// stack+0x60 / TargetTemps at stack+0x48 assigned as arrays.
// Cross-check 2026-12-14: ff_batch9_struct_dtors2.cpp StatusDetail
// now spells the same order (printerName @+0x00, registrationCode
// @+0x04) with its former s0/s1 swap corrected; types/offsets here
// unchanged.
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
    std::string gcodeName;         // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    int printProgress;             // +0x40
    int duration;                  // +0x44
    // CurTemps/TargetTemps int[2] per status2json @0x002c875c:
    // "CurTemps" (0x6171d8) assigned from stack+0x60 array built
    // from PrinterStatus+0x64/+0x68 (= detail +0x48/+0x4c) @0x2c877c/
    // 0x2c87a8, "TargetTemps" (0x6171e4) from stack+0x48 from
    // +0x6c/+0x70 (= detail +0x50/+0x54) @0x2c87e0/0x2c880c; both
    // arrays are the JSON append loops of this function, serialized
    // @0x2c8e46 ("CurTemps") / 0x2c8e66 ("TargetTemps"). Both words
    // of curTemps are appended to the CurTemps JSON array
    // (ldr [r3,#100] @0x2c877c, ldr [r3,#104] @0x2c87a8, PrinterStatus
    // base), so curTemps.{first,second} are the two current temps;
    // likewise targetTemps.{first,second} (#108 @0x2c87e0, #112
    // @0x2c880c) are the two target temps. The former
    // curTemp/targetTemp component names falsely implied
    // targetTemps.targetTemp at detail+0x54 is a target temp while
    // curTemps.targetTemp at +0x4c would be one too; renamed
    // first/second (position only, no binary name evidenced).
    // int[2] shape only; copy ops touch Pair as ints (codegen-neutral).
    struct Pair { int first; int second; };
    Pair curTemps;                 // +0x48 (CurTemps int array)
    Pair targetTemps;              // +0x50 (TargetTemps int array)
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    int downloadProgress;          // +0x60
    int estimateTime;              // +0x64
    int estimateLengthRight;       // +0x68
    int estimateLengthLeft;        // +0x6c (sizeof = 0x70)
    // Declared-only here (bodies file=-bound in sibling -O0 TUs,
    // same PrinterStatus cluster VA run -- StatusDetail ctors
    // interleaved in 0x002ca00c..0x002ca918, see TU header):
    // default/copy ctor + assign in ff_batch9_o0_sdk.cpp, dtor in
    // ff_batch9_struct_dtors.cpp. No bodies/anchors duplicated
    // here; moving them in needs a toml file= rehome.
    StatusDetail();
    StatusDetail(const StatusDetail &other);
    ~StatusDetail();
    StatusDetail &operator=(const StatusDetail &other);
};

// Names from status2json outer object (0x002c875c): +0x00
// RegistrationCode, +0x04 SN, +0x08 MAC, +0x0c AuthToken, +0x10
// Status, +0x14 ErrorCode int, +0x18 Message; detail @ +0x1c;
// s7@+0x8c serialized as Snapshot (0x002c9074). Types unchanged.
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
    PrinterStatus &operator=(const PrinterStatus &other);
};

// Names from parseRsp (0x002c930c): Data object keys JobId/
// GcodePath/GcodeName/TmpModel/Support at +0x00/+0x04/+0x08/+0x0c/
// +0x10 (absolute rsp +24/+28/+32/+36/+40). Types unchanged.
struct StatusRspData {
    std::string jobId;      // +0x00
    std::string gcodePath;  // +0x04
    std::string gcodeName;  // +0x08
    std::string tmpModel;   // +0x0c
    std::string support;    // +0x10

    StatusRspData();
    ~StatusRspData();
};

// Names from parseRsp (0x002c930c): +0x00 RegistrationCode, +0x04
// AuthToken, +0x08 PrinterName, +0x0c ErrorCode int, +0x10 Message,
// +0x14 Command, +0x18 StatusRspData Data (JobId/GcodePath/
// GcodeName/TmpModel/Support). sizeof 0x2c pinned below (0x18 +
// 0x14); member order/types match ff_batch9_o0_sdk.cpp copy.
struct StatusRsp {
    std::string registrationCode;  // +0x00
    std::string authToken;         // +0x04
    std::string printerName;       // +0x08
    int errorCode;                 // +0x0c
    std::string message;           // +0x10
    std::string command;           // +0x14
    StatusRspData data;            // +0x18

    StatusRsp();
};
typedef char StatusDetail_size_must_be_0x70[sizeof(StatusDetail) == 0x70 ? 1 : -1];
typedef char PrinterStatus_size_must_be_0x90[sizeof(PrinterStatus) == 0x90 ? 1 : -1];
typedef char StatusRspData_size_must_be_0x14[sizeof(StatusRspData) == 0x14 ? 1 : -1];
typedef char StatusRsp_size_must_be_0x2c[sizeof(StatusRsp) == 0x2c ? 1 : -1];

// Printer cluster bodies follow all definitions above, VA-ordered.
// ADDRESS: FIRMWAREEXE 0x002ca00c
// SYMBOL: _ZN11PrinterInfoC1Ev
PrinterInfo::PrinterInfo() {}

// ADDRESS: FIRMWAREEXE 0x002ca200
// SYMBOL: _ZN13PrinterStatusC1Ev
PrinterStatus::PrinterStatus() {}

// ADDRESS: FIRMWAREEXE 0x002ca2b8
// SYMBOL: _ZN11PrinterInfoaSERKS_
PrinterInfo &PrinterInfo::operator=(const PrinterInfo &other) { registrationCode=other.registrationCode; printerName=other.printerName; vid=other.vid; pid=other.pid; sn=other.sn; mac=other.mac; printerType=other.printerType; measure=other.measure; extruderCount=other.extruderCount; extruderSepCount=other.extruderSepCount; version=other.version; authToken=other.authToken; return *this; }

// ADDRESS: FIRMWAREEXE 0x002ca388
// SYMBOL: _ZN13StatusRspDataC1Ev
StatusRspData::StatusRspData() {}

// ADDRESS: FIRMWAREEXE 0x002ca3fc
// SYMBOL: _ZN13StatusRspDataD1Ev
StatusRspData::~StatusRspData() {}

// ADDRESS: FIRMWAREEXE 0x002ca440
// SYMBOL: _ZN9StatusRspC1Ev
StatusRsp::StatusRsp() {}

// 0x002ca6b8 _ZN13PrinterStatusC1ERKS_ (copy ctor; bare-VA comment,
// no ADDRESS anchor: stored name carries "(copy)" suffix, so any
// anchor conflicts -- same pattern as StatusDetail copy ctor in
// ff_batch9_o0_sdk.cpp, resolved via metadata name+symbol binding)
PrinterStatus::PrinterStatus(const PrinterStatus &other) : registrationCode(other.registrationCode), sn(other.sn), mac(other.mac), authToken(other.authToken), status(other.status), errorCode(other.errorCode), message(other.message), detail(other.detail), snapshot(other.snapshot) {}

// ADDRESS: FIRMWAREEXE 0x002ca918
// SYMBOL: _ZN13PrinterStatusaSERKS_
PrinterStatus &PrinterStatus::operator=(const PrinterStatus &other) { registrationCode=other.registrationCode; sn=other.sn; mac=other.mac; authToken=other.authToken; status=other.status; errorCode=other.errorCode; message=other.message; detail=other.detail; snapshot=other.snapshot; return *this; }

// ============================================================
// ffupserver cluster (VA 0x002cefa8-0x002d2508, -O0, sparse:
// weak vector instantiations interleaved elsewhere in stock).
// Definitions then VA-ascending bodies, as the Printer cluster
// above; splitting this cluster out needs file= rebinding.
// ============================================================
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
// 1:1 (decimal f0->timeout 0, f4->isPut false, url string->cookie empty,
// f24/+0x18->retry 1, f28/+0x1c->progressCb 0, f32/+0x20->progressData 0).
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
// Pin sizes claimed above / in ff_batch10_o0_sdk2.cpp (same structs
// there); unused typedefs emit no code at -O0.
typedef char PkgVersionInfo_size_must_be_0x1c[sizeof(PkgVersionInfo) == 0x1c ? 1 : -1];
typedef char CheckParam_size_must_be_0x3c[sizeof(CheckParam) == 0x3c ? 1 : -1];
typedef char PkgDownloadInfo_size_must_be_0x10[sizeof(PkgDownloadInfo) == 0x10 ? 1 : -1];
typedef char DownloadParam_size_must_be_0x18[sizeof(DownloadParam) == 0x18 ? 1 : -1];
typedef char PackageInfo_size_must_be_0x20[sizeof(PackageInfo) == 0x20 ? 1 : -1];
typedef char PackageUpdateInfo_size_must_be_0x18[sizeof(PackageUpdateInfo) == 0x18 ? 1 : -1];
typedef char RequestParam_size_must_be_0x24[sizeof(RequestParam) == 0x24 ? 1 : -1];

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

// 0x002cf360 _ZN10ffupserver15PkgDownloadInfoC1ERKS0_ (copy ctor;
// bare-VA comment, no ADDRESS anchor -- see 0x002ca6b8 above)
ffupserver::PkgDownloadInfo::PkgDownloadInfo(const PkgDownloadInfo &other) : type(other.type), ver(other.ver), url(other.url), savePath(other.savePath) {}

// 0x002d0eec _ZN10ffupserver11PackageInfoC1ERKS0_ (copy ctor;
// bare-VA comment, no ADDRESS anchor -- see 0x002ca6b8 above)
ffupserver::PackageInfo::PackageInfo(const PackageInfo &other) : type(other.type), forceUpdate(other.forceUpdate), buildTime(other.buildTime), ver(other.ver), md5(other.md5), url(other.url), changelistZhCN(other.changelistZhCN), changelistEn(other.changelistEn) {}

// ADDRESS: FIRMWAREEXE 0x002d1ddc
// SYMBOL: _ZN10ffupserver11PackageInfoaSERKS0_
ffupserver::PackageInfo &ffupserver::PackageInfo::operator=(const PackageInfo &other) { type=other.type; forceUpdate=other.forceUpdate; buildTime=other.buildTime; ver=other.ver; md5=other.md5; url=other.url; changelistZhCN=other.changelistZhCN; changelistEn=other.changelistEn; return *this; }

// ADDRESS: FIRMWAREEXE 0x002d2098
// SYMBOL: _ZN10ffupserver15PkgDownloadInfoaSERKS0_
ffupserver::PkgDownloadInfo &ffupserver::PkgDownloadInfo::operator=(const PkgDownloadInfo &other) { type=other.type; ver=other.ver; url=other.url; savePath=other.savePath; return *this; }

// 0x002d2508 _ZN10ffupserver11PackageInfoC1EOS0_ (move ctor;
// bare-VA comment, no ADDRESS anchor -- see 0x002ca6b8 above).
// Stock calls the std::string move ctor directly per member (134B, no
// EH pads: string move is noexcept). std::move(other.sX) miscompiles at
// GCC 4.9 -O0 in a move-ctor init list (materializes a PackageInfo
// temporary via this ctor, 176B with r4 saved), so cast to string&&.
ffupserver::PackageInfo::PackageInfo(PackageInfo &&other) : type(other.type), forceUpdate(other.forceUpdate), buildTime(other.buildTime), ver(static_cast<std::string &&>(other.ver)), md5(static_cast<std::string &&>(other.md5)), url(static_cast<std::string &&>(other.url)), changelistZhCN(static_cast<std::string &&>(other.changelistZhCN)), changelistEn(static_cast<std::string &&>(other.changelistEn)) {}

} // namespace ffupserver
