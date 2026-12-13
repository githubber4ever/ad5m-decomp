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
PrinterInfo::PrinterInfo() = default;

// ADDRESS: FIRMWAREEXE 0x002ca2b8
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
PrinterStatus::PrinterStatus() = default;

// ADDRESS: FIRMWAREEXE 0x002ca6b8
PrinterStatus::PrinterStatus(const PrinterStatus &other) = default;

// ADDRESS: FIRMWAREEXE 0x002ca918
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
StatusRspData::StatusRspData() = default;

// ADDRESS: FIRMWAREEXE 0x002ca3fc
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
StatusRsp::StatusRsp() = default;

namespace ffupserver {

struct PkgVersionInfo {
    uint32_t pad[4];
};

struct CheckParam {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    uint32_t mid[7];
    std::vector<PkgVersionInfo> versions;

    CheckParam();
    CheckParam &operator=(const CheckParam &other);
};

// ADDRESS: FIRMWAREEXE 0x002cf008
CheckParam::CheckParam() = default;

// ADDRESS: FIRMWAREEXE 0x002cf114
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
PkgDownloadInfo::PkgDownloadInfo(const PkgDownloadInfo &other) = default;

// ADDRESS: FIRMWAREEXE 0x002d2098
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
DownloadParam::DownloadParam() = default;

// ADDRESS: FIRMWAREEXE 0x002cf30c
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
PackageInfo::PackageInfo() = default;

// ADDRESS: FIRMWAREEXE 0x002d0eec
PackageInfo::PackageInfo(const PackageInfo &other) = default;

// ADDRESS: FIRMWAREEXE 0x002d2508
PackageInfo::PackageInfo(PackageInfo &&other) = default;

// ADDRESS: FIRMWAREEXE 0x002d1ddc
PackageInfo &PackageInfo::operator=(const PackageInfo &other) = default;

struct PackageUpdateInfo {
    uint32_t f0;
    std::string s1;
    std::string s2;
    std::vector<PackageInfo> pkgs;

    PackageUpdateInfo();
    PackageUpdateInfo &operator=(const PackageUpdateInfo &other);
};

// ADDRESS: FIRMWAREEXE 0x002cf27c
PackageUpdateInfo::PackageUpdateInfo() = default;

// ADDRESS: FIRMWAREEXE 0x002cf2bc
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
RequestParam::RequestParam()
    : f0(0), f4(false), url(), headers(), f24(1), f28(0), f32(0)
{
}

} // namespace ffupserver
