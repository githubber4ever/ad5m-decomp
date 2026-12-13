#include <stdint.h>
#include <string>
#include <vector>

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
PrinterInfo::PrinterInfo() = default;

// ADDRESS: FIRMWAREEXE 0x002ca2b8
// SYMBOL: _ZN11PrinterInfoaSERKS_
PrinterInfo &PrinterInfo::operator=(const PrinterInfo &other) = default;

struct StatusDetail {
    uint8_t pad[0x70];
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
PrinterStatus::PrinterStatus() = default;

// ADDRESS: FIRMWAREEXE 0x002ca6b8
// SYMBOL: _ZN13PrinterStatusC1ERKS_
PrinterStatus::PrinterStatus(const PrinterStatus &other) = default;

// ADDRESS: FIRMWAREEXE 0x002ca918
// SYMBOL: _ZN13PrinterStatusaSERKS_
PrinterStatus &PrinterStatus::operator=(const PrinterStatus &other) = default;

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
StatusRspData::StatusRspData() = default;

// ADDRESS: FIRMWAREEXE 0x002ca3fc
// SYMBOL: _ZN13StatusRspDataD1Ev
StatusRspData::~StatusRspData() = default;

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
StatusRsp::StatusRsp() = default;

namespace ffupserver {

// Canonical layout per ff_batch10_o0_sdk2.cpp (28B; appId/platform are
// sent as ?app_id=/&platform= in the download query there).
struct PkgVersionInfo {
    int type;      // +0x00
    int major;     // +0x04
    int minor;     // +0x08
    int patch;     // +0x0c
    int appId;     // +0x10
    int platform;  // +0x14
    int buildTime; // +0x18 (time_t, 4B on ARM32/glibc-2.19)
};

struct CheckParam {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    PkgVersionInfo hardwareVersion;      // +0x14 (28B -> ends 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30

    CheckParam();
    CheckParam &operator=(const CheckParam &other);
};

// ADDRESS: FIRMWAREEXE 0x002cf008
// SYMBOL: _ZN10ffupserver10CheckParamC1Ev
CheckParam::CheckParam() = default;

// ADDRESS: FIRMWAREEXE 0x002cf114
// SYMBOL: _ZN10ffupserver10CheckParamaSERKS0_
CheckParam &CheckParam::operator=(const CheckParam &other) = default;

struct PkgDownloadInfo {
    uint32_t type;
    std::string s1;
    std::string s2;
    std::string s3;

    PkgDownloadInfo(const PkgDownloadInfo &other);
    PkgDownloadInfo &operator=(const PkgDownloadInfo &other);
};

// ADDRESS: FIRMWAREEXE 0x002cf360
// SYMBOL: _ZN10ffupserver15PkgDownloadInfoC1ERKS0_
PkgDownloadInfo::PkgDownloadInfo(const PkgDownloadInfo &other) = default;

// ADDRESS: FIRMWAREEXE 0x002d2098
// SYMBOL: _ZN10ffupserver15PkgDownloadInfoaSERKS0_
PkgDownloadInfo &PkgDownloadInfo::operator=(const PkgDownloadInfo &other) = default;

struct DownloadParam {
    std::string s0;
    std::string s1;
    std::string s2;
    std::vector<PkgDownloadInfo> pkgs;

    DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
};

// ADDRESS: FIRMWAREEXE 0x002cf0a4
// SYMBOL: _ZN10ffupserver13DownloadParamC1Ev
DownloadParam::DownloadParam() = default;

// ADDRESS: FIRMWAREEXE 0x002cf30c
// SYMBOL: _ZN10ffupserver13DownloadParamaSERKS0_
DownloadParam &DownloadParam::operator=(const DownloadParam &other) = default;

struct PackageInfo {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    std::string s5;

    PackageInfo();
    PackageInfo(const PackageInfo &other);
    PackageInfo(PackageInfo &&other);
    PackageInfo &operator=(const PackageInfo &other);
};

// ADDRESS: FIRMWAREEXE 0x002cf204
// SYMBOL: _ZN10ffupserver11PackageInfoC1Ev
PackageInfo::PackageInfo() = default;

// ADDRESS: FIRMWAREEXE 0x002d0eec
// SYMBOL: _ZN10ffupserver11PackageInfoC1ERKS0_
PackageInfo::PackageInfo(const PackageInfo &other) = default;

// ADDRESS: FIRMWAREEXE 0x002d2508
// SYMBOL: _ZN10ffupserver11PackageInfoC1EOS0_
PackageInfo::PackageInfo(PackageInfo &&other) = default;

// ADDRESS: FIRMWAREEXE 0x002d1ddc
// SYMBOL: _ZN10ffupserver11PackageInfoaSERKS0_
PackageInfo &PackageInfo::operator=(const PackageInfo &other) = default;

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

// ADDRESS: FIRMWAREEXE 0x002cf27c
// SYMBOL: _ZN10ffupserver17PackageUpdateInfoC1Ev
PackageUpdateInfo::PackageUpdateInfo() = default;

// ADDRESS: FIRMWAREEXE 0x002cf2bc
// SYMBOL: _ZN10ffupserver17PackageUpdateInfoaSERKS0_
PackageUpdateInfo &PackageUpdateInfo::operator=(const PackageUpdateInfo &other) = default;

struct RequestParam {
    int f0;
    bool f4;
    std::string url;
    std::vector<std::string> headers;
    int f24;
    int f28;
    int f32;

    RequestParam();
};

// ADDRESS: FIRMWAREEXE 0x002cefa8
// SYMBOL: _ZN10ffupserver12RequestParamC1Ev
RequestParam::RequestParam()
    : f0(0), f4(false), url(), headers(), f24(1), f28(0), f32(0)
{
}

} // namespace ffupserver
