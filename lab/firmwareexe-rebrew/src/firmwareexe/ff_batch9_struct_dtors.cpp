#include <stdint.h>
#include <string>

class UpdateManager {
public:
    struct download_packet_info {
        uint8_t pad_0[0x4];
        std::string s_0; // +0x4
        std::string s_1; // +0x8
        std::string s_2; // +0xc
        ~download_packet_info();
    };
};
// ADDRESS: FIRMWAREEXE 0x0015ada0
UpdateManager::download_packet_info::~download_packet_info() = default;

class HttpCmdManager {
public:
    struct AckItem {
        std::string s_0; // +0x0
        std::string s_1; // +0x4
        std::string s_2; // +0x8
        std::string s_3; // +0xc
        std::string s_4; // +0x10
        ~AckItem();
    };
};
// ADDRESS: FIRMWAREEXE 0x001ddf90
HttpCmdManager::AckItem::~AckItem() = default;

struct web_console_config {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    ~web_console_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7b44
web_console_config::~web_console_config() = default;

struct app_user_config {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    ~app_user_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7e60
app_user_config::~app_user_config() = default;

struct printeros_cloud_config {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    ~printeros_cloud_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7968
printeros_cloud_config::~printeros_cloud_config() = default;

namespace ffsdk {
struct FileInfo {
    uint8_t pad_0[0xc];
    std::string s_0; // +0xc
    std::string s_1; // +0x10
    ~FileInfo();
};
// ADDRESS: FIRMWAREEXE 0x00074980
FileInfo::~FileInfo() = default;
}

struct EXCLUDE_OBJECT {
    std::string s_0; // +0x0
    uint8_t pad_4[0x10];
    std::string s_1; // +0x14
    ~EXCLUDE_OBJECT();
};
// ADDRESS: FIRMWAREEXE 0x00150340
EXCLUDE_OBJECT::~EXCLUDE_OBJECT() = default;

struct ThreadDownloadFileArg {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    ~ThreadDownloadFileArg();
};
// ADDRESS: FIRMWAREEXE 0x0016b3bc
ThreadDownloadFileArg::~ThreadDownloadFileArg() = default;

struct flash_cloud_config {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    std::string s_2; // +0xc
    ~flash_cloud_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7790
flash_cloud_config::~flash_cloud_config() = default;

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string s_0; // +0x0
    uint8_t pad_4[0x8];
    std::string s_1; // +0xc
    std::string s_2; // +0x10
    ~wifi_ap_t();
};
// ADDRESS: FIRMWAREEXE 0x000db7c8
wifi_ap_t::~wifi_ap_t() = default;
}

struct polar_cloud_config {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    std::string s_2; // +0xc
    ~polar_cloud_config();
};
// ADDRESS: FIRMWAREEXE 0x000f787c
polar_cloud_config::~polar_cloud_config() = default;

namespace ffupserver {
struct PkgDownloadInfo {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    std::string s_2; // +0xc
    ~PkgDownloadInfo();
};
// ADDRESS: FIRMWAREEXE 0x0015acb4
PkgDownloadInfo::~PkgDownloadInfo() = default;
}

struct PrintSetInfo {
    std::string s_0; // +0x0
    uint8_t pad_4[0x2c];
    std::string s_1; // +0x30
    std::string s_2; // +0x34
    ~PrintSetInfo();
};
// ADDRESS: FIRMWAREEXE 0x00150254
PrintSetInfo::~PrintSetInfo() = default;

struct network_config {
    uint8_t pad_0[0x8];
    std::string s_0; // +0x8
    std::string s_1; // +0xc
    std::string s_2; // +0x10
    std::string s_3; // +0x14
    ~network_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7a0c
network_config::~network_config() = default;

struct OssUploadInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    ~OssUploadInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d2364
OssUploadInfo::~OssUploadInfo() = default;

struct AppLocalIDInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    ~AppLocalIDInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d222c
AppLocalIDInfo::~AppLocalIDInfo() = default;

struct region_domains {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~region_domains();
};
// ADDRESS: FIRMWAREEXE 0x000f7f04
region_domains::~region_domains() = default;

struct current_version {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~current_version();
};
// ADDRESS: FIRMWAREEXE 0x00060588
current_version::~current_version() = default;

struct NimRegInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    uint8_t pad_8[0x8];
    std::string s_2; // +0x10
    std::string s_3; // +0x14
    std::string s_4; // +0x18
    ~NimRegInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d249c
NimRegInfo::~NimRegInfo() = default;

struct AppDownloadInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~AppDownloadInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d1f2c
AppDownloadInfo::~AppDownloadInfo() = default;

namespace ffupserver {
struct PackageInfo {
    uint8_t pad_0[0xc];
    std::string s_0; // +0xc
    std::string s_1; // +0x10
    std::string s_2; // +0x14
    std::string s_3; // +0x18
    std::string s_4; // +0x1c
    ~PackageInfo();
};
// ADDRESS: FIRMWAREEXE 0x0015a530
PackageInfo::~PackageInfo() = default;
}

struct AppDelayVideoInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~AppDelayVideoInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d20ac
AppDelayVideoInfo::~AppDelayVideoInfo() = default;

struct platform_config {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    std::string s_5; // +0x14
    std::string s_6; // +0x18
    std::string s_7; // +0x1c
    ~platform_config();
};
// ADDRESS: FIRMWAREEXE 0x000f8084
platform_config::~platform_config() = default;

struct general_config {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    uint8_t pad_8[0x18];
    std::string s_1; // +0x20
    std::string s_2; // +0x24
    std::string s_3; // +0x28
    std::string s_4; // +0x2c
    std::string s_5; // +0x30
    std::string s_6; // +0x34
    std::string s_7; // +0x38
    ~general_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7518
general_config::~general_config() = default;

struct webConsole_info {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    uint8_t pad_c[0x20];
    std::string s_3; // +0x2c
    std::string s_4; // +0x30
    std::string s_5; // +0x34
    uint8_t pad_38[0x4];
    std::string s_6; // +0x3c
    uint8_t pad_40[0x4];
    std::string s_7; // +0x44
    ~webConsole_info();
};
// ADDRESS: FIRMWAREEXE 0x000f7be8
webConsole_info::~webConsole_info() = default;

struct MqttMgrRegInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    std::string s_5; // +0x14
    std::string s_6; // +0x18
    std::string s_7; // +0x1c
    std::string s_8; // +0x20
    std::string s_9; // +0x24
    ~MqttMgrRegInfo();
};
// ADDRESS: FIRMWAREEXE 0x000434e8
MqttMgrRegInfo::~MqttMgrRegInfo() = default;

struct ThreadArg {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    std::string s_2; // +0xc
    uint8_t pad_10[0x4];
    std::string s_3; // +0x14
    std::string s_4; // +0x18
    std::string s_5; // +0x1c
    std::string s_6; // +0x20
    std::string s_7; // +0x24
    std::string s_8; // +0x28
    std::string s_9; // +0x2c
    ~ThreadArg();
};
// ADDRESS: FIRMWAREEXE 0x0010a5b8
ThreadArg::~ThreadArg() = default;

struct PrinterInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    std::string s_5; // +0x14
    std::string s_6; // +0x18
    std::string s_7; // +0x1c
    uint8_t pad_20[0x8];
    std::string s_8; // +0x28
    std::string s_9; // +0x2c
    ~PrinterInfo();
};
// ADDRESS: FIRMWAREEXE 0x0005f9e8
PrinterInfo::~PrinterInfo() = default;

struct StatusRsp {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    uint8_t pad_c[0x4];
    std::string s_3; // +0x10
    std::string s_4; // +0x14
    std::string s_5; // +0x18
    std::string s_6; // +0x1c
    std::string s_7; // +0x20
    std::string s_8; // +0x24
    std::string s_9; // +0x28
    ~StatusRsp();
};
// ADDRESS: FIRMWAREEXE 0x0010a8d4
StatusRsp::~StatusRsp() = default;


struct StatusDetail {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    std::string s_5; // +0x14
    uint8_t pad_18[0xc];
    std::string s_6; // +0x24
    std::string s_7; // +0x28
    uint8_t pad_2c[0x4];
    std::string s_8; // +0x30
    std::string s_9; // +0x34
    std::string s_10; // +0x38
    std::string s_11; // +0x3c
    uint8_t pad_40[0x30];
    ~StatusDetail();
};
// ADDRESS: FIRMWAREEXE 0x0010abf0
StatusDetail::~StatusDetail() = default;

struct AppRegInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    std::string s_5; // +0x14
    std::string s_6; // +0x18
    std::string s_7; // +0x1c
    std::string s_8; // +0x20
    std::string s_9; // +0x24
    uint8_t pad_28[0x8];
    std::string s_10; // +0x30
    std::string s_11; // +0x34
    std::string s_12; // +0x38
    std::string s_13; // +0x3c
    std::string s_14; // +0x40
    uint8_t pad_44[0xc];
    std::string s_15; // +0x50
    std::string s_16; // +0x54
    std::string s_17; // +0x58
    std::string s_18; // +0x5c
    std::string s_19; // +0x60
    std::string s_20; // +0x64
    std::string s_21; // +0x68
    std::string s_22; // +0x6c
    std::string s_23; // +0x70
    std::string s_24; // +0x74
    std::string s_25; // +0x78
    std::string s_26; // +0x7c
    ~AppRegInfo();
};
// ADDRESS: FIRMWAREEXE 0x0005fd04
AppRegInfo::~AppRegInfo() = default;


