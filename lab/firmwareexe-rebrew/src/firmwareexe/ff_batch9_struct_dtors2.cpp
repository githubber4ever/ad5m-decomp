// TU layout: consolidated -O2 struct destructors for three distinct
// owners (CameraRun, PrinterStatus, AppPrintingInfo), VA-sorted
// (0x000f83bc, 0x0010afb4, 0x001d19e8). Shared std::string member
// layout only; no cross-class helpers, not one original TU.

// Layouts canonicalized to ff_batch8_ui_dialogs.cpp (CameraRun:
// m_dev "/dev/video0" @+0x00, m_fd -1 @+0x04 in its ctor
// 0x000f8378), ff_batch8_structs.cpp/ff_batch9_o0_sdk.cpp
// (StatusDetail: s0-s15/i6-i25, sizeof 0x70) and
// ff_batch10_net_cloud.cpp (AppPrintingInfo: thumUrl @+0x08,
// u0-u14 typed float/int, s4/s5 @+0x4c/+0x50, sizeof 0x54);
// PrinterStatus per ff_batch8_structs.cpp (s0-s4,i5,s6,detail,s7,
// sizeof 0x90). Same sizeof/offsets (all fields 4B on ARM32).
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
// ADDRESS: FIRMWAREEXE 0x000f83bc
// SYMBOL: _ZN9CameraRunD1Ev
CameraRun::~CameraRun() {}

// Canonical StatusDetail layout (ff_batch8_structs.cpp/ff_batch9_o0_sdk.cpp):
// pad_18/pad_2c/pad_40 were int members i6-i8, i11, i16-i25 (sizeof 0x70).
struct StatusDetail { // canonical name (ff_batch8_structs.cpp StatusDetail; was StatusDetailInl)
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
    int i25;         // +0x6c (sizeof = 0x70, ff_batch8_structs.cpp)
};

struct PrinterStatus { // canonical offsets ff_batch8_structs.cpp
    std::string s0;      // +0x00
    std::string s1;      // +0x04
    std::string s2;      // +0x08
    std::string s3;      // +0x0c
    std::string s4;      // +0x10
    int i5;              // +0x14
    std::string s6;      // +0x18
    StatusDetail detail; // +0x1c (0x70 -> +0x8c)
    std::string s7;      // +0x8c (sizeof = 0x90)
    ~PrinterStatus();
};
// ADDRESS: FIRMWAREEXE 0x0010afb4
// SYMBOL: _ZN13PrinterStatusD1Ev
PrinterStatus::~PrinterStatus() {}
// Canonical layout (ff_batch10_net_cloud.cpp): pad_10 was
// float/int members u0..u14 (sizeof 0x54, s4 at +0x4c).
struct AppPrintingInfo {
    std::string s0;      // +0x00
    std::string s1;      // +0x04
    std::string thumUrl; // +0x08
    std::string s3;      // +0x0c
    float u0;            // +0x10
    int u1, u2, u3, u4, u5, u6; // +0x14..0x28
    float u7;            // +0x2c
    int u8, u9, u10, u11; // +0x30..0x3c
    float u12, u13, u14; // +0x40..0x48
    std::string s4;      // +0x4c
    std::string s5;      // +0x50
    ~AppPrintingInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d19e8
// SYMBOL: _ZN15AppPrintingInfoD1Ev
AppPrintingInfo::~AppPrintingInfo() {}

