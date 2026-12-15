// TU layout: consolidated -O2 struct destructors for three distinct
// owners (CameraRun, PrinterStatus, AppPrintingInfo), VA-sorted
// (0x000f83bc, 0x0010afb4, 0x001d19e8). Shared std::string member
// layout only; no cross-class helpers, not one original TU.

// Layouts canonicalized to ff_batch8_ui_dialogs.cpp (CameraRun:
// m_dev "/dev/video0" @+0x00, m_fd -1 @+0x04 in its ctor
// 0x000f8378), ff_batch8_structs.cpp (StatusDetail evidenced names
// printerName..estimateLengthLeft, sizeof 0x70; PrinterStatus
// registrationCode..snapshot, sizeof 0x90) and
// ff_batch10_net_cloud.cpp (AppPrintingInfo: thumUrl @+0x08,
// u0-u14 typed float/int, s4/s5 @+0x4c/+0x50, sizeof 0x54).
// Same sizeof/offsets (all fields 4B on ARM32).
// Rows: -O2 -std=gnu++11 (rebrew-functions.toml), VA order 0x000f83bc,
// 0x0010afb4, 0x001d19e8. Distinct owners; grouping is by shared
// std::string-member dtor shape only, not one original TU.

#include <stdint.h>
#include <string>

struct CameraRun {
    std::string m_dev; // +0x00 ("/dev/video0" per ff_batch8_ui_dialogs.cpp ctor)
    int m_fd;          // +0x04
    ~CameraRun();
};
// ILP32-only pins (LP64 hosts widen std::string; cf. ff_batch9_moc03.cpp).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char CameraRun_size_must_be_0x08[sizeof(CameraRun) == 0x08 ? 1 : -1];
#endif
// cluster 1/3 CameraRun TU (ctor @0xf8378, ff_batch8_ui_dialogs.cpp):
// ADDRESS: FIRMWAREEXE 0x000f83bc
// SYMBOL: _ZN9CameraRunD1Ev
CameraRun::~CameraRun() {}

// Canonical StatusDetail/PrinterStatus layout + evidenced names per
// ff_batch8_structs.cpp (status2json keys @0x002c875c et al.);
// sizeof/offsets/types/order unchanged. Consolidation review: the
// three dtors belong to three distinct original TUs (CameraRun ctor
// @0xf8378 + startCameraCmd follows; StatusDetail D1 @0x10abf0 precedes
// PrinterStatus; AppRegInfo ctor @0x1d161c precedes AppPrintingInfo,
// AppPostStatus D1 @0x1d1bbc follows) — grouping here is by shared
// std::string-member dtor shape only, confirmed not one original TU.

struct StatusDetail {
    // Canonical order per ff_batch8_structs.cpp StatusDetail (status2json
    // @0x002c875c keys): printerName@+0x00, registrationCode@+0x04.
    // Prior spelling swapped the first two names (dtor codegen is
    // order-insensitive here: both std::string, RELOC preserved).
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
    struct Pair { int first; int second; }; // canonical Pair per ff_batch8_structs.cpp (CurTemps/TargetTemps int[2]; status2json @0x002c875c appends both words; position-only names, dtor codegen-neutral)
    Pair curTemps;                 // +0x48 (CurTemps int array)
    Pair targetTemps;              // +0x50 (TargetTemps int array)
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    int downloadProgress;          // +0x60
    int estimateTime;              // +0x64
    int estimateLengthRight;       // +0x68
    int estimateLengthLeft;        // +0x6c (sizeof = 0x70, ff_batch8_structs.cpp)
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char StatusDetail_size_must_be_0x70[sizeof(StatusDetail) == 0x70 ? 1 : -1];
#endif

struct PrinterStatus {
    std::string registrationCode;  // +0x00 (status2json @0x002c875c)
    std::string sn;                // +0x04
    std::string mac;               // +0x08
    std::string authToken;         // +0x0c
    std::string status;            // +0x10
    int errorCode;                 // +0x14
    std::string message;           // +0x18
    StatusDetail detail;           // +0x1c (0x70 -> +0x8c)
    std::string snapshot;          // +0x8c (sizeof = 0x90)
    ~PrinterStatus();
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char PrinterStatus_size_must_be_0x90[sizeof(PrinterStatus) == 0x90 ? 1 : -1];
#endif
// cluster 2/3 PrinterStatus TU (StatusDetail D1 @0x10abf0, ff_batch8_structs.cpp):
// ADDRESS: FIRMWAREEXE 0x0010afb4
// SYMBOL: _ZN13PrinterStatusD1Ev
PrinterStatus::~PrinterStatus() {}
// Canonical layout (ff_batch10_net_cloud.cpp AppPrintingInfo,
// identical offsets/types/order; ff_batch9_config_str.cpp flat AppPostStatus
// spells the nested copy sb0/sb4/sb8/sbc/pi_u0..pi_u14/sfc/s100 at
// printingInfo+0 == AppPostStatus+0xb0). Member names s*/u* are
// offset names only: no metaObject/json-key evidence for a semantic
// rename (thumUrl excepted, AppClient-init @ff_batch10_net_cloud:704).
// sizeof 0x54, s4 at +0x4c. Pin layout so a future rename cannot
// silently shift the dtor string-member set (6 strings).
struct AppPrintingInfo {
    std::string s0;      // +0x00 (AppPostStatus+0xb0 sb0)
    std::string s1;      // +0x04 (sb4)
    std::string thumUrl; // +0x08 (sb8)
    std::string s3;      // +0x0c (sbc)
    float u0;            // +0x10 (pi_u0)
    int u1, u2, u3, u4, u5, u6; // +0x14..0x28 (pi_u1..pi_u6)
    float u7;            // +0x2c (pi_u7)
    int u8, u9, u10, u11; // +0x30..0x3c (pi_u8..pi_u11)
    float u12, u13, u14; // +0x40..0x48 (pi_u12..pi_u14)
    std::string s4;      // +0x4c (sfc)
    std::string s5;      // +0x50 (s100)
    ~AppPrintingInfo();
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char AppPrintingInfo_size_must_be_0x54[sizeof(AppPrintingInfo) == 0x54 ? 1 : -1];
#endif
// cluster 3/3 AppPrintingInfo TU (AppRegInfo ctor @0x1d161c, ff_batch10_net_cloud.cpp):
// ADDRESS: FIRMWAREEXE 0x001d19e8
// SYMBOL: _ZN15AppPrintingInfoD1Ev
AppPrintingInfo::~AppPrintingInfo() {}
