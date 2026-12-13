// TU layout: consolidated -O2 struct destructors (CameraRun,
// PrinterStatus, AppPrintingInfo), VA-sorted. Shared std::string
// member layout only; no cross-class helpers.

#include <stdint.h>
#include <string>

struct CameraRun {
    std::string s_0; // +0x00
    ~CameraRun();
};
// ADDRESS: FIRMWAREEXE 0x000f83bc
// SYMBOL: _ZN9CameraRunD1Ev
CameraRun::~CameraRun() {}

struct StatusDetailInl {
    std::string s0;  // +0x00
    std::string s1;  // +0x04
    std::string s2;  // +0x08
    std::string s3;  // +0x0c
    std::string s4;  // +0x10
    std::string s5;  // +0x14
    uint8_t pad_18[0x0c];
    std::string s6;  // +0x24
    std::string s7;  // +0x28
    uint8_t pad_2c[0x04];
    std::string s8;  // +0x30
    std::string s9;  // +0x34
    std::string s10; // +0x38
    std::string s11; // +0x3c
    uint8_t pad_40[0x30];
};

struct PrinterStatus {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    int i5;
    std::string s6;
    StatusDetailInl detail;
    std::string s7;
    ~PrinterStatus();
};
// ADDRESS: FIRMWAREEXE 0x0010afb4
// SYMBOL: _ZN13PrinterStatusD1Ev
PrinterStatus::~PrinterStatus() {}
struct AppPrintingInfo {
    std::string s_0; // +0x00
    std::string s_1; // +0x04
    std::string s_2; // +0x08
    std::string s_3; // +0x0c
    uint8_t pad_10[0x3c];
    std::string s_4; // +0x4c
    std::string s_5; // +0x50
    ~AppPrintingInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d19e8
// SYMBOL: _ZN15AppPrintingInfoD1Ev
AppPrintingInfo::~AppPrintingInfo() {}

