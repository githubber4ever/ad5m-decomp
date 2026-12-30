#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <map>
#include <iostream>
#include <deque>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QMutex>
#include <QtCore/QString>

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14

    Value(ValueType type = nullValue);
    Value(bool value);
    Value(int value);
    Value(long long value);
    Value(unsigned long long value);
    Value(double value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isString() const;
    bool isBool() const;
    bool isInt() const;
    bool isDouble() const;
    bool isArray() const;
    bool isNull() const;
    bool asBool() const;
    int asInt() const;
    unsigned int asUInt() const;
    double asDouble() const;
    float asFloat() const;
    unsigned long long asUInt64() const;
    long long asInt64() const;
    std::string asString() const;
    void clear();
    std::string toStyledString() const;
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(std::istream &is, Value &root, bool collectComments = true);
};
} // namespace Json

struct region_domains {
    std::string appUrl;
    std::string sliceWeb;
    std::string web;
    std::string version;
    std::string report;
};

struct ConfigTypedLayout {
            uint8_t m_rootJson[0x18];              // +0x000
            int m_logLevel;                            // +0x018
            uint8_t m_logSaveDir[4];               // +0x01c std::string slot
            uint8_t m_logJson[0x18];               // +0x020
            bool m_leftFilamentDetect;                 // +0x038
            bool m_rightFilamentDetect;                // +0x039
            bool m_buzzerStatus;                       // +0x03a
            bool m_ledStatus;                          // +0x03b
            uint8_t m_lanModeCode[4];              // +0x03c std::string slot
            double m_extruderCalibrationValue;          // +0x040 (ff_batch9_config_str typed)
            float m_filamentCumulative;                // +0x048
            int m_nozzleTempDifferentValue;            // +0x04c
            int m_printerTotalTime;                    // +0x050
            int m_xyzProtectTotalTime;                 // +0x054
            uint8_t m_printerLanguage[4];          // +0x058 std::string slot
            uint8_t m_printerSerialNumber[4];      // +0x05c std::string slot
            uint8_t m_printerName[4];              // +0x060 std::string slot
            uint8_t m_selectExtruder[4];           // +0x064 std::string slot
            uint8_t m_printerLocalName[4];         // +0x068 std::string slot
            uint8_t m_extruderTypeInfo[4];         // +0x06c std::string slot
            uint8_t m_fileModifyTime[4];           // +0x070 std::string slot
            int m_brightness;                          // +0x074
            bool m_fanStatus;                          // +0x078
            uint8_t m_reserved79_[0x3];                // +0x079..0x07b alignment gap (typed view never accessed; getters use raw+off)
            int m_fanSpeed;                            // +0x07c
            bool m_guideStatus;                        // +0x080
            bool m_firstBuild;                         // +0x081
            uint8_t m_reserved82_[0x2];                // +0x082..0x083 alignment gap
            int m_extruderLight;                       // +0x084
            int m_keepTempTime;                        // +0x088
            int m_offsetBuild;                         // +0x08c (getOffsetBuild raw+0x8c)
            int m_powerDelayTime;                      // +0x090
            bool m_recoverStatus;                      // +0x094
            bool m_powerStatus;                      // +0x095
            bool m_lcdProtect;                         // +0x096
            bool m_airStatus;                          // +0x097
            bool m_autoCalibratonEveryPrint;           // +0x098
            bool m_autoCalibratonAppData;              // +0x099
            bool m_internalFilter;                     // +0x09a
            bool m_externalFilter;                     // +0x09b
            bool m_checkZFrist;                        // +0x09c
            bool m_checkAppFrist;                        // +0x09d
            uint8_t m_reserved9e_[0x2];                // +0x09e..0x09f alignment gap
            float m_levelPrintPointZ;                  // +0x0a0
            uint8_t m_reservedA4_[0x4];                // +0x0a4..0x0a7 alignment gap
            unsigned long long m_cmdLastMsgId;         // +0x0a8 (ff_batch9_config_str typed)
            uint8_t m_generalJson[0x18];           // +0x0b0
            bool m_flashCloudStatus;                   // +0x0c8
            uint8_t m_reservedC9_[0x3];                // +0x0c9..0x0cb alignment gap
            uint8_t m_flashCloudAccount[4];        // +0x0cc std::string slot
            uint8_t m_flashCloudRegCode[4];        // +0x0d0 std::string slot
            uint8_t m_flashCloudServerUrl[4];      // +0x0d4 std::string slot
            uint8_t m_flashCloudJson[0x18];        // +0x0d8
            bool m_polarCloudStatus;                   // +0x0f0
            uint8_t m_reservedF1_[0x3];                // +0x0f1..0x0f3 alignment gap
            uint8_t m_polarCloudAccount[4];        // +0x0f4 std::string slot
            uint8_t m_polarCloudPINCode[4];        // +0x0f8 std::string slot
            uint8_t m_polarCloudSerialNo[4];       // +0x0fc std::string slot
            uint8_t m_polarCloudJson[0x18];        // +0x100
            bool m_printerOsStatus;                    // +0x118
            uint8_t m_reserved119_[0x3];               // +0x119..0x11b alignment gap
            uint8_t m_printerOsCode[4];            // +0x11c std::string slot
            uint8_t m_printerOsToken[4];           // +0x120 std::string slot
            uint8_t m_reserved124_[0x4];               // +0x124..0x127 alignment gap
            uint8_t m_printerOsJson[0x18];         // +0x128
            float m_cameraDelay;                       // +0x140
            bool m_cameraStatus;                       // +0x144
            bool m_cameraVideoStatus;                  // +0x145
            uint8_t m_reserved146_[0x2];               // +0x146..0x147 alignment gap
            uint8_t m_cameraJson[0x18];            // +0x148
            bool m_wifiHotspotStatus;                  // +0x160
            bool m_wifiStationStatus;                // +0x161
            bool m_ethernetStatus;                     // +0x162
            bool m_lanModeStatus;                      // +0x163
            bool m_networkUdhcpcStatus;                // +0x164
            bool m_networkManualStatus;                // +0x165
            uint8_t m_reserved166_[0x2];               // +0x166..0x167 alignment gap
            uint8_t m_networkIp[4];                // +0x168 std::string slot
            uint8_t m_networkGateway[4];           // +0x16c std::string slot
            uint8_t m_networkNetmask[4];           // +0x170 std::string slot
            uint8_t m_networkDns[4];               // +0x174 std::string slot
            uint8_t m_networkJson[0x18];           // +0x178
            float m_leftExtruderXOffset;               // +0x190
            float m_leftExtruderYOffset;               // +0x194
            float m_leftExtruderZOffset;                 // +0x198
            float m_zProbeOffset;                      // +0x19c
            uint8_t m_leftExtruderOffsetJson[0x18]; // +0x1a0
            bool m_webConsoleFirst;                    // +0x1b8
            uint8_t m_reserved1B9_[0x3];               // +0x1b9..0x1bb alignment gap
            uint8_t m_webConsoleUser[4];           // +0x1bc std::string slot
            uint8_t m_webConsolePass[4];           // +0x1c0 std::string slot
            uint8_t m_reserved1C4_[0x4];               // +0x1c4..0x1c7 alignment gap
            uint8_t m_webConsoleJson[0x18];        // +0x1c8
            // +0x1e0..0x267 web-console-info/user block, named per
            // ff_batch9_config_str typed view (8B slots, offsets exact).
            uint8_t m_info_str_1e0[4];               // +0x1e0 string slot
            uint8_t m_info_str_1e4[4];               // +0x1e4 string slot
            uint8_t m_info_str_1e8[4];               // +0x1e8 string slot
            int m_info_int_1ec[7];                       // +0x1ec..0x207
            int m_info_int_208;                          // +0x208
            uint8_t m_info_str_20c[4];               // +0x20c string slot (canonical m_info_str_20c, ff_batch9_config_str.cpp/ff_batch8_config_set.cpp)
            uint8_t m_info_str_210[4];               // +0x210 string slot
            uint8_t m_info_str_214[4];               // +0x214 string slot
            int m_info_int_218;                          // +0x218 (=200, canonical m_info_int_218)
            uint8_t m_info_str_21c[4];               // +0x21c string slot ("success")
            int m_info_int_220;                          // +0x220
            uint8_t m_info_str_224[4];               // +0x224 string slot
            int m_filamentType;                          // +0x228
            uint8_t m_filament[4];                   // +0x22c string slot
            uint8_t m_filamentConfigJson[0x18];      // +0x230 Json::Value slot
            uint8_t m_userName[4];                   // +0x248 string slot
            uint8_t m_userImage[4];                  // +0x24c string slot
            uint8_t m_appUserInfoJson[0x18];         // +0x250 Json::Value slot
            uint8_t m_platformAppUrl[4];           // +0x268 std::string slot
            uint8_t m_platformHealthxUrl[4];       // +0x26c std::string slot
            uint8_t m_bootstrapUrl[4];             // +0x270 std::string slot (canonical m_bootstrapUrl, ff_batch10_small.cpp)
            uint8_t m_cloudDomain[4];               // +0x274 std::string slot (region_domains s0 cloud_domain; also second write slot of setPlatformAppUrl, ff_batch8_config_set.cpp:1068)
            uint8_t m_mqttDomain[4];                 // +0x278 (region_domains s1 mqtt_domain)
            uint8_t m_ossDomain[4];                  // +0x27c (s2 oss_domain)
            uint8_t m_cdnDomain[4];                  // +0x280 (s3 cdn_domain)
            uint8_t m_apiDomain[4];                  // +0x284 (s4 api_domain)
            long long m_lastDomainSyncMs;              // +0x288
            uint8_t m_platformJson[0x18];          // +0x290
            bool m_updateTestEnv;                      // +0x2a8
            bool m_manualEnvLock;                      // +0x2a9
            uint8_t m_reserved2AA_[0x46];              // +0x2aa..0x2ef reserved tail before m_mutex @+0x2f0
        };
struct general_config {
    bool m_leftFilamentDetect;           // +0x38
    bool m_rightFilamentDetect;          // +0x39
    bool m_buzzerStatus;                 // +0x3a
    bool m_ledStatus;                    // +0x3b
    std::string m_lanModeCode;           // +0x3c
    double m_extruderCalibrationValue;   // +0x40
    float m_filamentCumulative;          // +0x48
    int m_nozzleTempDifferentValue;      // +0x4c
    int m_printerTotalTime;              // +0x50
    int m_xyzProtectTotalTime;           // +0x54
    std::string m_printerLanguage;       // +0x58
    std::string m_printerSerialNumber;   // +0x5c
    std::string m_printerName;           // +0x60
    std::string m_selectExtruder;        // +0x64
    std::string m_printerLocalName;      // +0x68
    std::string m_extruderTypeInfo;      // +0x6c
    std::string m_fileModifyTime;        // +0x70
    int m_brightness;                    // +0x74
    bool m_fanStatus;                    // +0x78
    int m_fanSpeed;                      // +0x7c
    bool m_guideStatus;                  // +0x80
    bool m_firstBuild;                   // +0x81
    int m_extruderLight;                 // +0x84
    int m_keepTempTime;                  // +0x88
    int m_offsetBuild;                   // +0x8c
    int m_powerDelayTime;                // +0x90
    bool m_recoverStatus;                // +0x94
    bool m_powerStatus;                  // +0x95
    bool m_lcdProtect;                   // +0x96
    bool m_airStatus;                    // +0x97
    bool m_autoCalibratonEveryPrint;     // +0x98
    bool m_autoCalibratonAppData;        // +0x99
    bool m_internalFilter;               // +0x9a
    bool m_externalFilter;               // +0x9b
    bool m_checkZFrist;                  // +0x9c
    bool m_checkAppFrist;                // +0x9d
    float m_levelPrintPointZ;            // +0xa0
    unsigned long long m_cmdLastMsgId;   // +0xa8
};

struct flash_cloud_config {
    bool m_flashCloudStatus;             // +0xc8
    std::string m_flashCloudAccount;     // +0xcc
    std::string m_flashCloudRegCode;     // +0xd0
    std::string m_flashCloudServerUrl;   // +0xd4
};

struct polar_cloud_config {
    bool m_polarCloudStatus;             // +0xf0
    std::string m_polarCloudAccount;     // +0xf4
    std::string m_polarCloudPINCode;     // +0xf8
    std::string m_polarCloudSerialNo;    // +0xfc
};

struct printeros_cloud_config {
    bool m_printerOsStatus;              // +0x118
    std::string m_printerOsCode;         // +0x11c
    std::string m_printerOsToken;        // +0x120
    uint32_t m_posPad;                   // +0x124
};

struct network_config {
    bool m_wifiHotspotStatus;            // +0x160
    bool m_wifiStationStatus;            // +0x161
    bool m_ethernetStatus;               // +0x162
    bool m_lanModeStatus;                // +0x163
    bool m_networkUdhcpcStatus;          // +0x164
    bool m_networkManualStatus;          // +0x165
    std::string m_networkIp;             // +0x168
    std::string m_networkGateway;        // +0x16c
    std::string m_networkNetmask;        // +0x170
    std::string m_networkDns;            // +0x174
};

struct web_console_config {
    bool m_webConsoleFirst;              // +0x1b8
    std::string m_webConsoleUser;        // +0x1bc
    std::string m_webConsolePass;        // +0x1c0
    uint32_t m_wcPad;                    // +0x1c4
};

struct webConsole_info {
    std::string m_info_str_1e0;          // +0x1e0
    std::string m_info_str_1e4;          // +0x1e4
    std::string m_info_str_1e8;          // +0x1e8
    int m_info_int_1ec[7];               // +0x1ec..+0x207
    int m_info_int_208;                  // +0x208
    std::string m_info_str_20c;          // +0x20c
    std::string m_info_str_210;          // +0x210
    std::string m_info_str_214;          // +0x214
    int m_info_int_218;                  // +0x218
    std::string m_info_str_21c;          // +0x21c
    int m_info_int_220;                  // +0x220
    std::string m_info_str_224;          // +0x224
};

struct app_user_config {
    std::string m_userName;              // +0x248
    std::string m_userImage;             // +0x24c
};

struct platform_config {
    std::string m_platformAppUrl;        // +0x268
    std::string m_platformHealthxUrl;    // +0x26c
    std::string m_bootstrapUrl;          // +0x270
    std::string m_appUrl;                // +0x274
    std::string m_sliceWeb;              // +0x278
    std::string m_web;                   // +0x27c
    std::string m_version;               // +0x280
    std::string m_report;                // +0x284
    int64_t m_lastDomainSyncMs;          // +0x288
};

class Config : public Json::Value {
public:
    std::string m_logSaveDir;            // +0x1c
    Json::Value m_log;                   // +0x20
    general_config m_general_cfg;        // +0x38
    Json::Value m_general;               // +0xb0
    flash_cloud_config m_flash_cfg;      // +0xc8
    Json::Value m_flashCloudJson;        // +0xd8
    polar_cloud_config m_polar_cfg;      // +0xf0
    Json::Value m_polarCloudJson;        // +0x100
    printeros_cloud_config m_pos_cfg;    // +0x118
    Json::Value m_printerOsJson;         // +0x128
    float m_cameraDelay;                 // +0x140
    bool m_cameraStatus;                 // +0x144
    bool m_cameraVideoStatus;            // +0x145
    Json::Value m_cameraJson;            // +0x148
    network_config m_net_cfg;            // +0x160
    Json::Value m_networkJson;           // +0x178
    float m_leftExtruderXOffset;         // +0x190
    float m_leftExtruderYOffset;         // +0x194
    float m_leftExtruderZOffset;         // +0x198
    float m_zProbeOffset;                // +0x19c
    Json::Value m_leftExtruderOffsetJson;// +0x1a0
    web_console_config m_wc_cfg;         // +0x1b8
    Json::Value m_webConsoleJson;        // +0x1c8
    webConsole_info m_wci_cfg;           // +0x1e0
    int m_filamentType;                  // +0x228
    std::string m_filament;              // +0x22c
    Json::Value m_filamentConfigJson;    // +0x230
    app_user_config m_app_cfg;           // +0x248
    Json::Value m_appUserInfoJson;       // +0x250
    platform_config m_plat_cfg;          // +0x268
    Json::Value m_platformJson;          // +0x290
    bool m_updateTestEnv;                // +0x2a8
    bool m_manualEnvLock;                // +0x2a9
    uint8_t m_pad2aa[0x2ac - 0x2aa];
    int m_softwareId;                    // +0x2ac
    int m_libraryId;                     // +0x2b0
    int m_controlId;                     // +0x2b4
    int m_kernelId;                      // +0x2b8
    int m_platformId;                    // +0x2bc
    Json::Value m_updateJson;            // +0x2c0
    static Config *m_singletonConfig;
    static std::string TEST_BOOTSTRAP_URL;
    ffsdk::Mutex m_fileMutex;            // +0x2d8
    uint8_t m_pad2dc[0x2f0 - 0x2d8 - sizeof(ffsdk::Mutex)];
    ffsdk::Mutex m_mutex;                // +0x2f0

    static std::string DEFAULT_PLATFORM_APP_URL;
    static std::string DEFAULT_PLATFORM_HEALTHX_URL;
    static std::string DEFAULT_BOOTSTRAP_URL;
    static std::string TEST_PLATFORM_APP_URL;

    void setFanSpeed(int);
    void setFanStatus(bool);
    void setLeftFilamentDetect(bool);
    void setRightFilamentDetect(bool);
    void setBuzzerStatus(bool);
    void setLedStatus(bool);
    void setExtruderCalibrationValue(double);
    void setFilamentCumulative(float);
    void setNozzleTempDifferentValue(int);
    void setPrinterTotalTime(int);
    void setPrinterLanguage(const std::string &);
    void setPrinterSerialNumber(const std::string &);
    void setPrinterName(const std::string &);
    void setSelectExtruder(const std::string &);
    void setGuideStatus(bool);
    void setFirstBuild(bool);
    void setExtruderLight(int);
    void setOffsetBuild(int offset);
    int getOffsetBuild();
    void setRecoverStatus(bool);
    void setPowerStatus(bool);
    void setLcdProtect(bool);
    void setKeepTempTime(int);
    void setAirStatus(bool);
    void setXYZProtectTotalTime(int);
    void setAutoCalibratonAppData(bool);
    void setAutoCalibratonEveryPrint(bool);
    void setInternalFilter(bool);
    void setExternalFilter(bool);
    void setLevelPrintPointZ(float);
    void setExtruderTypeInfo(const std::string &);
    void setPrinterLocalName(const std::string &);
    void setPowerDelayTime(int);
    void setCheckZFrist(bool);
    void setCheckAppFrist(bool);
    bool getBuzzerStatus();
    bool getLedStatus();
    bool getLeftFilamentDetect();
    bool getRightFilamentDetect();
    double getExtruderCalibrationValue();
    float getFilamentCumulative();
    int getNozzleTempDifferentValue();
    int getPrinterTotalTime();
    std::string getPrinterLanguage();
    std::string getPrinterSerialNumber();
    std::string getPrinterName();
    std::string getSelectExtruder();
    int getBrightness();
    int getFanSpeed();
    bool getFanStatus();
    bool getGuideStatus();
    bool getFirstBuild();
    int getExtruderLight();
    bool getRecoverStatus();
    bool getPowerStatus();
    bool getLcdProtect();
    int getPowerDelayTime();
    int getKeepTempTime();
    bool getAirStatus();
    int getXYZProtectTotalTime();
    bool getAutoCalibratonAppData();
    bool getAutoCalibratonEveryPrint();
    bool getInternalFilter();
    bool getExternalFilter();
    float getLevelPrintPointZ();
    std::string getExtruderTypeInfo();
    std::string getPrinterLocalName();
    bool getCheckZFrist();
    bool getCheckAppFrist();
    uint64_t getCmdLastMsgId();
    void initGeneralConfig();
    int writeToConfig();
    void initLogConfig();
    int getLogLevel();
    std::string getLogSaveDir();
    void setLogLevel(int level);
    void setLogSaveDir(const std::string &dir);

    void savePlatformConfig();
    void setPlatformAppUrl(const std::string &url);
    void setPlatformHealthxUrl(const std::string &url);
    void setBootstrapUrl(const std::string &url);
    void setRegionDomains(const region_domains &d);
    void setLastDomainSyncMs(long long ms);
    void initPlatformConfig();
    void initUpdateConfig();
    void saveUpdateConfig();
    void setManualEnvLock(bool lock);
    std::string getFileModifyTime();
    void setFileModifyTime(const std::string &v);
    void updateFileModifyTime(const std::string &fileName);
    void setUpdateTestEnv(bool testEnv);
    int readFromConfig();
    bool getUpdateTestEnv();
    bool getManualEnvLock();
    bool *getUpdateConfig();
    std::string getBootstrapUrl();
    region_domains getRegionDomains();
    int64_t getLastDomainSyncMs();
    static Config *getInstance();
    void initWebConsoleInfo();
    int getFilamentType();
    void setFlashCloudAccount(const std::string &);
    ~Config();
    Config();
    void initRootConfig();
    int getSelectExtruderTemp();
    void setCmdLastMsgId(unsigned long long v);
    std::string getWebConsoleUser();
    std::string getWebConsolePass();
    void initWebConsoleConfig();
    std::string getFlashCloudRegCode();
    std::string getFlashCloudServerUrl();
    std::string getPolarCloudAccount();
    std::string getPolarCloudPINCode();
    std::string getPolarCloudSerialNo();
    void initPolarCloudConfig();
    std::string getPrinterOsCode();
    std::string getPrinterOsToken();
    void initPrinterosCloudConfig();
    std::string getNetworkIp();
    std::string getNetworkGateway();
    std::string getNetworkNetmask();
    std::string getNetworkDns();
    void initNetworkConfig();
    std::string getLanModeCode();
    void setFilament(std::string v);
    std::string getFilament();
    void setFilamentType(int v);
    void initFilamentConfig();
    void setUserInfo(const std::string &thum, const std::string &name);
    std::string getUserName();
    std::string getUserImage();
    void initAppUserInfoConfig();
    std::string getFlashCloudAccount();
    void initFlashCloudConfig();
    std::string getPlatformAppUrl();
    std::string getPlatformHealthxUrl();
    float getLeftExtruderXOffset();
    float getLeftExtruderYOffset();
    float getLeftExtruderZOffset();
    void initLeftExtruderOffset();
    float getzProbeOffset();
    bool getWebConsoleFirst();
    bool getFlashCloudStatus();
    bool getPolarCloudStatus();
    bool getPrinterOsStatus();
    bool getWifiHotspotStatus();
    bool getEthernetStatus();
    bool getWifiStationStatus();
    bool getNetworkUdhcpcStatus();
    bool getLanModeStatus();
    bool getNetworkManualStatus();
    float getCameraDelay();
    bool getCameraStatus();
    bool getCameraVideoStatus();
    void initCameraConfig();
    void setLeftExtruderXOffset(float v);
    void setLeftExtruderYOffset(float v);
    void setLeftExtruderZOffset(float v);
    void setzProbeOffset(float v);
    void setBrightness(int v);
    void setWebConsoleUser(const std::string & v);
    void setWebConsolePass(const std::string & v);
    void setWebConsoleFirst(bool v);
    void setFlashCloudStatus(bool v);
    void setFlashCloudRegCode(const std::string & v);
    void setFlashCloudServerUrl(const std::string & v);
    void setPolarCloudStatus(bool v);
    void setPolarCloudAccount(const std::string & v);
    void setPolarCloudPINCode(const std::string & v);
    void setPolarCloudSerialNo(const std::string & v);
    void setPrinterOsStatus(bool v);
    void setPrinterOsCode(const std::string & v);
    void setPrinterOsToken(const std::string & v);
    void setWifiHotspotStatus(bool v);
    void setEthernetStatus(bool v);
    void setWifiStationStatus(bool v);
    void setNetworkUdhcpcStatus(bool v);
    void setLanModeStatus(bool v);
    void setNetworkManualStatus(bool v);
    void setNetworkIp(const std::string & v);
    void setNetworkGateway(const std::string & v);
    void setNetworkNetmask(const std::string & v);
    void setNetworkDns(const std::string & v);
    void setCameraDelay(float v);
    void setCameraStatus(bool v);
    void setCameraVideoStatus(bool v);
    void setLanModeCode(const std::string & v);
};

std::string Config::DEFAULT_PLATFORM_APP_URL = "https://api.voxelshare.com";
std::string Config::DEFAULT_PLATFORM_HEALTHX_URL = "https://api.fdmcloud.flashforge.com/healthx/liveness";
std::string Config::TEST_PLATFORM_APP_URL = "https://api.flash3dcloud.com:32443";
std::string Config::TEST_BOOTSTRAP_URL = "https://center.voxelshare.com";
std::string Config::DEFAULT_BOOTSTRAP_URL = "https://api.flash3dcloud.com:32443";
static const QString ICON_PATH = ":/res/icon/";
Config *Config::m_singletonConfig;

static_assert(offsetof(Config, m_general_cfg) == 0x38, "m_general_cfg");
static_assert(offsetof(Config, m_general) == 0xb0, "m_general");
static_assert(offsetof(Config, m_flash_cfg) == 0xc8, "m_flash_cfg");
static_assert(offsetof(Config, m_polar_cfg) == 0xf0, "m_polar_cfg");
static_assert(offsetof(Config, m_pos_cfg) == 0x118, "m_pos_cfg");
static_assert(offsetof(Config, m_net_cfg) == 0x160, "m_net_cfg");
static_assert(offsetof(Config, m_wc_cfg) == 0x1b8, "m_wc_cfg");
static_assert(offsetof(Config, m_wci_cfg) == 0x1e0, "m_wci_cfg");
static_assert(offsetof(Config, m_filamentType) == 0x228, "m_filamentType");
static_assert(offsetof(Config, m_app_cfg) == 0x248, "m_app_cfg");
static_assert(offsetof(Config, m_plat_cfg) == 0x268, "m_plat_cfg");
static_assert(offsetof(Config, m_platformJson) == 0x290, "m_platformJson");
static_assert(offsetof(Config, m_updateJson) == 0x2c0, "m_updateJson");
static_assert(offsetof(Config, m_fileMutex) == 0x2d8, "m_fileMutex");
static_assert(offsetof(Config, m_mutex) == 0x2f0, "m_mutex");

Config::~Config() {
}

void Config::initWebConsoleInfo()
{
    // .rodata @0x3ad734/0x3ad744/0x3ad754 (verified in firmwareExe).
    // Pre-C++11 std::string is a single pointer (4B on ARM32): the
    // 0x1e0/0x1e4/0x1e8 slots are consecutive string members, packed
    // at 4B stride -- not a single string with subfield offsets.
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1e0)).assign("50-300 microns", 14);
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1e4)).assign("Bed 0-100 \xe2\x84\x83", 13);
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1e8)).assign("Nozzle 0-280 \xe2\x84\x83", 16);
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[0] = 0;
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[1] = 0;
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[2] = 0;
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[3] = 0;
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[4] = 0;
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[5] = 0;
    (reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x1ec))[6] = 0;
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x20c)).assign("", 0);
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x210)).assign("", 0);
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x214)).assign("", 0);
    (*reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x218)) = 200;
    // .rodata "success" @0x39cc5c, "idle" @0x3ad768.
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x21c)).assign("success", 7);
    (*reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x208)) = 0;
    (*reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x220)) = 0;
    (*reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x224)).assign("idle", 4);
}

void Config::initRootConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root.clear();
    root["log"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x020));
    root["general"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0));
    root["flashcloud"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0d8));
    root["polarcloud"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x100));
    root["cameraInfo"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x148));
    root["network"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x178));
    root["leftExtruderOffset"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x1a0));
    root["webConsole"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x1c8));
    root["FilamentInfo"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x230));
    root["AppUserInfo"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x250));
    root["platform"] = Json::Value(*reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x290));
}

uint64_t Config::getCmdLastMsgId() {
    m_mutex.lock();
    if (m_general.isMember("cmdLastMsgId")) m_general_cfg.m_cmdLastMsgId = m_general["cmdLastMsgId"].asUInt64();
    else m_general_cfg.m_cmdLastMsgId = 0;
    m_mutex.unlock();
    return m_general_cfg.m_cmdLastMsgId;
}

bool Config::getUpdateTestEnv() {
    m_mutex.lock();
    bool v = m_updateTestEnv;
    m_mutex.unlock();
    return v;
}

bool Config::getManualEnvLock() {
    m_mutex.lock();
    bool v = m_manualEnvLock;
    m_mutex.unlock();
    return v;
}

bool *Config::getUpdateConfig() {
    return &m_updateTestEnv;
}

std::string Config::getPlatformAppUrl() {
    m_mutex.lock();
    std::string r = *reinterpret_cast<std::string *>(reinterpret_cast<ConfigTypedLayout *>(this)->m_platformAppUrl); // +0x268 (appUrl)
    m_mutex.unlock();
    return r;
}

std::string Config::getPlatformHealthxUrl() {
    m_mutex.lock();
    std::string r = *reinterpret_cast<std::string *>(reinterpret_cast<ConfigTypedLayout *>(this)->m_platformHealthxUrl); // +0x26c (healthxUrl)
    m_mutex.unlock();
    return r;
}

std::string Config::getBootstrapUrl() {
    m_mutex.lock();
    std::string url = m_updateTestEnv ? TEST_BOOTSTRAP_URL : m_plat_cfg.m_bootstrapUrl;
    m_mutex.unlock();
    if (url.empty()) url = DEFAULT_BOOTSTRAP_URL;
    return url;
}

region_domains Config::getRegionDomains() {
    m_mutex.lock();
    region_domains r = *reinterpret_cast<region_domains *>(&m_plat_cfg.m_appUrl);
    m_mutex.unlock();
    return r;
}

int64_t Config::getLastDomainSyncMs() {
    m_mutex.lock();
    int64_t v = m_plat_cfg.m_lastDomainSyncMs;
    m_mutex.unlock();
    return v;
}

int Config::writeToConfig() {
    std::fstream ofs;
    ofs.open("/opt/config/Adventurer5M.json", std::ios::out);
    if (!ofs.is_open()) {
        qDebug() << "open config file error.";
        return -1;
    }
    ofs << toStyledString();
    ofs.close();
    sync();
    return 0;
}

void Config::setLeftExtruderXOffset(float v) {
    m_mutex.lock();
    *(float *)(reinterpret_cast<uint8_t *>(this) + 0x190) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    sec["xOffset"] = Json::Value((double)v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getLeftExtruderXOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x190);
    if (sec.isMember("xOffset")) {
        fld = sec["xOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLeftExtruderXOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLeftExtruderYOffset(float v) {
    m_mutex.lock();
    *(float *)(reinterpret_cast<uint8_t *>(this) + 0x194) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    sec["yOffset"] = Json::Value((double)v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getLeftExtruderYOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x194);
    if (sec.isMember("yOffset")) {
        fld = sec["yOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLeftExtruderYOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLeftExtruderZOffset(float v) {
    m_mutex.lock();
    *(float *)(reinterpret_cast<uint8_t *>(this) + 0x198) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    sec["zOffset"] = Json::Value((double)v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getLeftExtruderZOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x198);
    if (sec.isMember("zOffset")) {
        fld = sec["zOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLeftExtruderZOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::initLeftExtruderOffset() {
    Json::Value &root = *(Json::Value *)reinterpret_cast<uint8_t *>(this);
    if (root.isMember("leftExtruderOffset")) {
        *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0) = root["leftExtruderOffset"];
        getLeftExtruderXOffset();
        getLeftExtruderYOffset();
        getLeftExtruderZOffset();
    } else {
        setLeftExtruderXOffset(0.0f);
        setLeftExtruderYOffset(0.0f);
        setLeftExtruderZOffset(0.0f);
    }
}

void Config::setzProbeOffset(float v) {
    m_mutex.lock();
    *(float *)(reinterpret_cast<uint8_t *>(this) + 0x19c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    sec["zProbeOffset"] = Json::Value((double)v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getzProbeOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1a0);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x19c);
    if (sec.isMember("zProbeOffset")) {
        fld = sec["zProbeOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setzProbeOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLogLevel(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x18) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x20);
    sec["logLevel"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["log"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getLogLevel() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x20);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x18);
    if (sec.isMember("logLevel")) {
        fld = sec["logLevel"].asInt();
    } else {
        m_mutex.unlock();
        setLogLevel(1);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLogSaveDir(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x1c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x20);
    sec["logSaveDir"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["log"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getLogSaveDir()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x020);
    if (j.isMember("logSaveDir")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x01c) = j["logSaveDir"].asString();
    } else {
        m_mutex.unlock();
        setLogSaveDir("/opt/test.log");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x01c);
}

void Config::initLogConfig() {
    if (isMember("log")) {
        m_log = (*this)["log"];
        getLogLevel();
        getLogSaveDir();
        return;
    }
    setLogLevel(1);
    setLogSaveDir("/opt/test.log");
}

void Config::setFileModifyTime(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x70) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["modifyTime"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getFileModifyTime()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("modifyTime")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x070) = j["modifyTime"].asString();
    } else {
        m_mutex.unlock();
        setFileModifyTime("202001010101.01");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x070);
}

void Config::setExtruderLight(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x84) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["extruderLight"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getExtruderLight() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x84);
    if (sec.isMember("extruderLight")) {
        fld = sec["extruderLight"].asInt();
    } else {
        m_mutex.unlock();
        setExtruderLight(100);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setKeepTempTime(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x88) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["keepTime"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getKeepTempTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x88);
    if (sec.isMember("keepTime")) {
        fld = sec["keepTime"].asInt();
    } else {
        m_mutex.unlock();
        setKeepTempTime(5);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setFanSpeed(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x7c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["fanSpeed"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getFanSpeed() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x7c);
    if (sec.isMember("fanSpeed")) {
        fld = sec["fanSpeed"].asInt();
    } else {
        m_mutex.unlock();
        setFanSpeed(10);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setFanStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x78) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["fanSwitch"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getFanStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x78);
    if (sec.isMember("fanSwitch")) {
        fld = sec["fanSwitch"].asBool();
    } else {
        m_mutex.unlock();
        setFanStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setGuideStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x80) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["guide"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getGuideStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x80);
    if (sec.isMember("guide")) {
        fld = sec["guide"].asBool();
    } else {
        m_mutex.unlock();
        setGuideStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setFirstBuild(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x81) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["firstBuild"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getFirstBuild() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x81);
    if (sec.isMember("firstBuild")) {
        fld = sec["firstBuild"].asBool();
    } else {
        m_mutex.unlock();
        setFirstBuild(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setRecoverStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x94) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["recover"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getRecoverStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x94);
    if (sec.isMember("recover")) {
        fld = sec["recover"].asBool();
    } else {
        m_mutex.unlock();
        setRecoverStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setAirStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x97) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["filterAir"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getAirStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x97);
    if (sec.isMember("filterAir")) {
        fld = sec["filterAir"].asBool();
    } else {
        m_mutex.unlock();
        setAirStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setBrightness(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x74) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["brightNess"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getBrightness() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x74);
    if (sec.isMember("brightNess")) {
        fld = sec["brightNess"].asInt();
    } else {
        m_mutex.unlock();
        setBrightness(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setSelectExtruder(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x64) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["extruderType"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getSelectExtruder()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("extruderType")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x064) = j["extruderType"].asString();
    } else {
        m_mutex.unlock();
        setSelectExtruder("0.4-300");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x064);
}

int Config::getSelectExtruderTemp()
{
    // Stock (0xee260) locks m_mutex around the whole body, including
    // the nested getSelectExtruder() call (which unlocks/relocks only
    // on its setSelectExtruder("0.4-300") fallback path).
    m_mutex.lock();
    std::string tmp = getSelectExtruder();
    QString s = QString::fromAscii(tmp.c_str(), tmp.size());
    if (s.size() == 7) {
        // Stock @0xee260 spells this as one nested mid() call: the
        // first indexOf's QChar temp lives at sp+4, s.size() is
        // loaded into r4 before the second indexOf (QChar at sp+8),
        // and from (indexOf+1) is kept in r6 across the second call.
        // Named from/to locals reuse one QChar slot / r4 instead.
        int result = s.mid(s.indexOf(QChar('-'), 0, Qt::CaseSensitive) + 1,
                           s.size() - s.indexOf(QChar('-'), 0, Qt::CaseSensitive) - 1).toInt(0, 10);
        m_mutex.unlock();
        return result;
    }
    return 265;
}

void Config::setLeftFilamentDetect(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x38) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["leftFilamentDetect"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getLeftFilamentDetect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x38);
    if (sec.isMember("leftFilamentDetect")) {
        fld = sec["leftFilamentDetect"].asBool();
    } else {
        m_mutex.unlock();
        setLeftFilamentDetect(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setBuzzerStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x3a) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["buzzerStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getBuzzerStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x3a);
    if (sec.isMember("buzzerStatus")) {
        fld = sec["buzzerStatus"].asBool();
    } else {
        m_mutex.unlock();
        setBuzzerStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLedStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x3b) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["ledStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getLedStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x3b);
    if (sec.isMember("ledStatus")) {
        fld = sec["ledStatus"].asBool();
    } else {
        m_mutex.unlock();
        setLedStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setExtruderCalibrationValue(double v)
{
    m_mutex.lock();
    *reinterpret_cast<double *>(reinterpret_cast<uint8_t *>(this) + 0x040) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    j["extruderCalibrationValue"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

double Config::getExtruderCalibrationValue()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("extruderCalibrationValue")) {
        *reinterpret_cast<double *>(reinterpret_cast<uint8_t *>(this) + 0x040) = j["extruderCalibrationValue"].asDouble();
    } else {
        m_mutex.unlock();
        setExtruderCalibrationValue(-3.0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<double *>(reinterpret_cast<uint8_t *>(this) + 0x040);
}

void Config::setFilamentCumulative(float v) {
    m_mutex.lock();
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x48);
    fld += v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["filamentCumulative"] = Json::Value((double)fld);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getFilamentCumulative() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x48);
    if (sec.isMember("filamentCumulative")) {
        fld = static_cast<float>(sec["filamentCumulative"].asInt());
    } else {
        m_mutex.unlock();
        setFilamentCumulative(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setNozzleTempDifferentValue(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x4c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["nozzleTempDifferentValue"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getNozzleTempDifferentValue() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x4c);
    if (sec.isMember("nozzleTempDifferentValue")) {
        fld = sec["nozzleTempDifferentValue"].asInt();
    } else {
        m_mutex.unlock();
        setNozzleTempDifferentValue(10);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setPrinterTotalTime(int v)
{
    m_mutex.lock();
    *reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x050) += v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    j["printerTotalTime"] = Json::Value(*reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x050));
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getPrinterTotalTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x50);
    if (sec.isMember("printerTotalTime")) {
        fld = sec["printerTotalTime"].asInt();
    } else {
        m_mutex.unlock();
        setPrinterTotalTime(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setCmdLastMsgId(unsigned long long v)
{
    m_mutex.lock();
    *reinterpret_cast<unsigned long long *>(reinterpret_cast<uint8_t *>(this) + 0x0a8) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    j["cmdLastMsgId"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

void Config::setPrinterLanguage(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x58) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["printerLanguage"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPrinterLanguage()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("printerLanguage")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x058) = j["printerLanguage"].asString();
    } else {
        m_mutex.unlock();
        setPrinterLanguage("english");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x058);
}

void Config::setPrinterSerialNumber(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x5c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["printerSerialNumber"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPrinterSerialNumber()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("printerSerialNumber")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x05c) = j["printerSerialNumber"].asString();
    } else {
        m_mutex.unlock();
        setPrinterSerialNumber("123456");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x05c);
}

void Config::setWebConsoleUser(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x1bc) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1c8);
    sec["userID"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["webConsole"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getWebConsoleUser()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x1c8);
    if (j.isMember("userID")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1bc) = j["userID"].asString();
    } else {
        m_mutex.unlock();
        setWebConsoleUser("admin");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1bc);
}

void Config::setWebConsolePass(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x1c0) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1c8);
    sec["userPass"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["webConsole"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getWebConsolePass()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x1c8);
    if (j.isMember("userPass")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1c0) = j["userPass"].asString();
    } else {
        m_mutex.unlock();
        setWebConsolePass("ff123456");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x1c0);
}

void Config::setWebConsoleFirst(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x1b8) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1c8);
    sec["isFirstLogin"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["webConsole"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getWebConsoleFirst() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x1c8);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x1b8);
    if (sec.isMember("isFirstLogin")) {
        fld = sec["isFirstLogin"].asBool();
    } else {
        m_mutex.unlock();
        setWebConsoleFirst(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::initWebConsoleConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("webConsole")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x1c8) = root["webConsole"];
        getWebConsoleFirst();
        getWebConsoleUser();
        getWebConsolePass();
    } else {
        setWebConsoleFirst(true);
        setWebConsoleUser("admin");
        setWebConsolePass("ff123456");
    }
}

void Config::setRightFilamentDetect(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x39) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["rightFilamentDetect"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getRightFilamentDetect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x39);
    if (sec.isMember("rightFilamentDetect")) {
        fld = sec["rightFilamentDetect"].asBool();
    } else {
        m_mutex.unlock();
        setRightFilamentDetect(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setPrinterName(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x60) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["printerName"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPrinterName()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("printerName")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x060) = j["printerName"].asString();
    } else {
        m_mutex.unlock();
        setPrinterName("Adventurer 5M Pro");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x060);
}

void Config::setPowerStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x95) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["powerOff"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getPowerStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x95);
    if (sec.isMember("powerOff")) {
        fld = sec["powerOff"].asBool();
    } else {
        m_mutex.unlock();
        setPowerStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setPowerDelayTime(int v) {
    m_mutex.lock();
    *(int *)(reinterpret_cast<uint8_t *>(this) + 0x90) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["powerTime"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getPowerDelayTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x90);
    if (sec.isMember("powerTime")) {
        fld = sec["powerTime"].asInt();
    } else {
        m_mutex.unlock();
        setPowerDelayTime(30);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setAutoCalibratonAppData(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x99) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["autoAppData"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getAutoCalibratonAppData() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x99);
    if (sec.isMember("autoAppData")) {
        fld = sec["autoAppData"].asBool();
    } else {
        m_mutex.unlock();
        setAutoCalibratonAppData(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setAutoCalibratonEveryPrint(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x98) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["autoEveryPrint"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getAutoCalibratonEveryPrint() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x98);
    if (sec.isMember("autoEveryPrint")) {
        fld = sec["autoEveryPrint"].asBool();
    } else {
        m_mutex.unlock();
        setAutoCalibratonEveryPrint(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setXYZProtectTotalTime(int v)
{
    m_mutex.lock();
    *reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x054) += v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    j["protectTotalTime"] = Json::Value(*reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x054));
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getXYZProtectTotalTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    int &fld = *(int *)(reinterpret_cast<uint8_t *>(this) + 0x54);
    if (sec.isMember("protectTotalTime")) {
        fld = sec["protectTotalTime"].asInt();
    } else {
        m_mutex.unlock();
        setXYZProtectTotalTime(1);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setFlashCloudStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0xc8) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xd8);
    sec["flashCloudStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["flashcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getFlashCloudStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xd8);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0xc8);
    if (sec.isMember("flashCloudStatus")) {
        fld = sec["flashCloudStatus"].asBool();
    } else {
        m_mutex.unlock();
        setFlashCloudStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setFlashCloudRegCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0xd0) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xd8);
    sec["flashCloudRegCode"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["flashcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getFlashCloudRegCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0d8);
    if (j.isMember("flashCloudRegCode")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0d0) = j["flashCloudRegCode"].asString();
    } else {
        m_mutex.unlock();
        setFlashCloudRegCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0d0);
}

void Config::setFlashCloudServerUrl(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0xd4) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xd8);
    sec["flashCloudServerUrl"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["flashcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getFlashCloudServerUrl()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0d8);
    if (j.isMember("flashCloudServerUrl")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0d4) = j["flashCloudServerUrl"].asString();
    } else {
        m_mutex.unlock();
        setFlashCloudServerUrl("https://cloud.sz3dp.com");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0d4);
}

void Config::setPolarCloudStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0xf0) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x100);
    sec["polarCloudStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getPolarCloudStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x100);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0xf0);
    if (sec.isMember("polarCloudStatus")) {
        fld = sec["polarCloudStatus"].asBool();
    } else {
        m_mutex.unlock();
        setPolarCloudStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setPolarCloudAccount(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0xf4) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x100);
    sec["polarCloudAccount"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPolarCloudAccount()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x100);
    if (j.isMember("polarCloudAccount")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0f4) = j["polarCloudAccount"].asString();
    } else {
        m_mutex.unlock();
        setPolarCloudAccount("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0f4);
}

void Config::setPolarCloudPINCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0xf8) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x100);
    sec["polarCloudPINCode"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPolarCloudPINCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x100);
    if (j.isMember("polarCloudPINCode")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0f8) = j["polarCloudPINCode"].asString();
    } else {
        m_mutex.unlock();
        setPolarCloudPINCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0f8);
}

void Config::setPolarCloudSerialNo(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0xfc) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x100);
    sec["polarCloudSerialNo"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPolarCloudSerialNo()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x100);
    if (j.isMember("polarCloudSerialNo")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0fc) = j["polarCloudSerialNo"].asString();
    } else {
        m_mutex.unlock();
        setPolarCloudSerialNo("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0fc);
}

void Config::initPolarCloudConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("polarcloud")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x100) = root["polarcloud"];
        getPolarCloudStatus();
        getPolarCloudAccount();
        getPolarCloudPINCode();
        getPolarCloudSerialNo();
    } else {
        setPolarCloudStatus(false);
        setPolarCloudAccount("");
        setPolarCloudPINCode("");
        setPolarCloudSerialNo("");
    }
}

void Config::setPrinterOsStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x118) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x128);
    sec["printerosStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["printeroscloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getPrinterOsStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x128);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x118);
    if (sec.isMember("printerosStatus")) {
        fld = sec["printerosStatus"].asBool();
    } else {
        m_mutex.unlock();
        setPrinterOsStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setPrinterOsCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x11c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x128);
    sec["printerosCode"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["printeroscloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPrinterOsCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x128);
    if (j.isMember("printerosCode")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x11c) = j["printerosCode"].asString();
    } else {
        m_mutex.unlock();
        setPrinterOsCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x11c);
}

void Config::setPrinterOsToken(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x120) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x128);
    sec["printerosToken"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["printeroscloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPrinterOsToken()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x128);
    if (j.isMember("printerosToken")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x120) = j["printerosToken"].asString();
    } else {
        m_mutex.unlock();
        setPrinterOsToken("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x120);
}

void Config::initPrinterosCloudConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("printeroscloud")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x128) = root["printeroscloud"];
        getPrinterOsStatus();
        getPrinterOsCode();
        getPrinterOsToken();
    } else {
        setPrinterOsStatus(false);
        setPrinterOsCode("");
        setPrinterOsToken("");
    }
}

void Config::setWifiHotspotStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x160) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["wifiHotspotStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getWifiHotspotStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x160);
    if (sec.isMember("wifiHotspotStatus")) {
        fld = sec["wifiHotspotStatus"].asBool();
    } else {
        m_mutex.unlock();
        setWifiHotspotStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setEthernetStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x162) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["ethernetStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getEthernetStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x162);
    if (sec.isMember("ethernetStatus")) {
        fld = sec["ethernetStatus"].asBool();
    } else {
        m_mutex.unlock();
        setEthernetStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setWifiStationStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x161) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["wifiStationStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getWifiStationStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x161);
    if (sec.isMember("wifiStationStatus")) {
        fld = sec["wifiStationStatus"].asBool();
    } else {
        m_mutex.unlock();
        setWifiStationStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setNetworkUdhcpcStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x164) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["isUdhcpc"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getNetworkUdhcpcStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x164);
    if (sec.isMember("isUdhcpc")) {
        fld = sec["isUdhcpc"].asBool();
    } else {
        m_mutex.unlock();
        setNetworkUdhcpcStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLanModeStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x163) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["lanStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getLanModeStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x163);
    if (sec.isMember("lanStatus")) {
        fld = sec["lanStatus"].asBool();
    } else {
        m_mutex.unlock();
        setLanModeStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setNetworkManualStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x165) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["isManual"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getNetworkManualStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x165);
    if (sec.isMember("isManual")) {
        fld = sec["isManual"].asBool();
    } else {
        m_mutex.unlock();
        setNetworkManualStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setNetworkIp(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x168) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["configIp"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getNetworkIp()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x178);
    if (j.isMember("configIp")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x168) = j["configIp"].asString();
    } else {
        m_mutex.unlock();
        setNetworkIp("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x168);
}

void Config::setNetworkGateway(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x16c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["configGateway"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getNetworkGateway()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x178);
    if (j.isMember("configGateway")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x16c) = j["configGateway"].asString();
    } else {
        m_mutex.unlock();
        setNetworkGateway("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x16c);
}

void Config::setNetworkNetmask(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x170) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["configNetmask"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getNetworkNetmask()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x178);
    if (j.isMember("configNetmask")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x170) = j["configNetmask"].asString();
    } else {
        m_mutex.unlock();
        setNetworkNetmask("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x170);
}

void Config::setNetworkDns(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x174) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x178);
    sec["configDns"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getNetworkDns()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x178);
    if (j.isMember("configDns")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x174) = j["configDns"].asString();
    } else {
        m_mutex.unlock();
        setNetworkDns("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x174);
}

void Config::initNetworkConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("network")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x178) = root["network"];
        getWifiHotspotStatus();
        getWifiStationStatus();
        getEthernetStatus();
        getNetworkUdhcpcStatus();
        getNetworkIp();
        getNetworkGateway();
        getNetworkNetmask();
        getNetworkDns();
        getLanModeStatus();
    } else {
        setWifiHotspotStatus(false);
        setWifiStationStatus(false);
        setEthernetStatus(false);
        setNetworkUdhcpcStatus(true);
        setNetworkManualStatus(false);
        setLanModeStatus(false);
        setNetworkIp("");
        setNetworkGateway("");
        setNetworkNetmask("");
        setNetworkDns("");
    }
}

void Config::setCameraDelay(float v) {
    m_mutex.lock();
    *(float *)(reinterpret_cast<uint8_t *>(this) + 0x140) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148);
    sec["cameraDelay"] = Json::Value((double)v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["cameraInfo"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getCameraDelay() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0x140);
    if (sec.isMember("cameraDelay")) {
        fld = sec["cameraDelay"].asFloat();
    } else {
        m_mutex.unlock();
        setCameraDelay(1.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setCameraStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x144) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148);
    sec["cameraStatus"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["cameraInfo"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getCameraStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x144);
    if (sec.isMember("cameraStatus")) {
        fld = sec["cameraStatus"].asBool();
    } else {
        m_mutex.unlock();
        setCameraStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setCameraVideoStatus(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x145) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148);
    sec["cameraVideo"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["cameraInfo"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getCameraVideoStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x145);
    if (sec.isMember("cameraVideo")) {
        fld = sec["cameraVideo"].asBool();
    } else {
        m_mutex.unlock();
        setCameraVideoStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::initCameraConfig() {
    Json::Value &root = *(Json::Value *)reinterpret_cast<uint8_t *>(this);
    if (root.isMember("cameraInfo")) {
        *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0x148) = root["cameraInfo"];
        getCameraStatus();
        getCameraVideoStatus();
        getCameraDelay();
    } else {
        setCameraStatus(true);
        setCameraVideoStatus(false);
        setCameraDelay(1.0f);
    }
}

void Config::setInternalFilter(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9a) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["internalFan"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getInternalFilter() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9a);
    if (sec.isMember("internalFan")) {
        fld = sec["internalFan"].asBool();
    } else {
        m_mutex.unlock();
        setInternalFilter(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setExternalFilter(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9b) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["externalFan"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getExternalFilter() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9b);
    if (sec.isMember("externalFan")) {
        fld = sec["externalFan"].asBool();
    } else {
        m_mutex.unlock();
        setExternalFilter(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setLevelPrintPointZ(float v) {
    m_mutex.lock();
    *(float *)(reinterpret_cast<uint8_t *>(this) + 0xa0) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["zLevelOffset"] = Json::Value((double)v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

float Config::getLevelPrintPointZ() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    float &fld = *(float *)(reinterpret_cast<uint8_t *>(this) + 0xa0);
    if (sec.isMember("zLevelOffset")) {
        fld = sec["zLevelOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLevelPrintPointZ(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setCheckZFrist(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["CheckZFrist"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getCheckZFrist() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9c);
    if (sec.isMember("CheckZFrist")) {
        fld = sec["CheckZFrist"].asBool();
    } else {
        m_mutex.unlock();
        setCheckZFrist(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setCheckAppFrist(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9d) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["CheckAppFrist"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getCheckAppFrist() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x9d);
    if (sec.isMember("CheckAppFrist")) {
        fld = sec["CheckAppFrist"].asBool();
    } else {
        m_mutex.unlock();
        setCheckAppFrist(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setPrinterLocalName(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x68) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["localName"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getPrinterLocalName()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("localName")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x068) = j["localName"].asString();
    } else {
        m_mutex.unlock();
        setPrinterLocalName("Group A");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x068);
}

void Config::setExtruderTypeInfo(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x6c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["extruderTypeInfo"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getExtruderTypeInfo()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("extruderTypeInfo")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x06c) = j["extruderTypeInfo"].asString();
    } else {
        m_mutex.unlock();
        setExtruderTypeInfo("0.4mm");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x06c);
}

void Config::setLanModeCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(reinterpret_cast<uint8_t *>(this) + 0x3c) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["lanCode"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getLanModeCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0b0);
    if (j.isMember("lanCode")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x03c) = j["lanCode"].asString();
    } else {
        m_mutex.unlock();
        setLanModeCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x03c);
}

void Config::setLcdProtect(bool v) {
    m_mutex.lock();
    *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x96) = v;
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    sec["lcdProtect"] = Json::Value(v);
    (*(Json::Value *)reinterpret_cast<uint8_t *>(this))["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

bool Config::getLcdProtect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(reinterpret_cast<uint8_t *>(this) + 0xb0);
    bool &fld = *(bool *)(reinterpret_cast<uint8_t *>(this) + 0x96);
    if (sec.isMember("lcdProtect")) {
        fld = sec["lcdProtect"].asBool();
    } else {
        m_mutex.unlock();
        setLcdProtect(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

void Config::setFilament(std::string v)
{
    *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x22c) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x230);
    j["Filament"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["FilamentInfo"] = Json::Value(j);
    writeToConfig();
}

std::string Config::getFilament()
{
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x230);
    if (j.isMember("Filament")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x22c) = j["Filament"].asString();
    } else {
        setFilament("PLA");
    }
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x22c);
}

void Config::setFilamentType(int v)
{
    *reinterpret_cast<int *>(reinterpret_cast<uint8_t *>(this) + 0x228) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x230);
    j["FilamentType"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["FilamentInfo"] = Json::Value(j);
    writeToConfig();
}

int Config::getFilamentType() {
    if (m_filamentConfigJson.isMember("FilamentType")) m_filamentType = m_filamentConfigJson["FilamentType"].asInt();
    else setFilamentType(1);
    return m_filamentType;
}

void Config::initFilamentConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("FilamentInfo")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x230) = root["FilamentInfo"];
        getFilament();
        getFilamentType();
    } else {
        setFilament("PLA");
        setFilamentType(1);
    }
}

void Config::setUserInfo(const std::string &thum, const std::string &name)
{
    *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x24c) = thum;
    *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x248) = name;
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x250);
    j["UserName"] = Json::Value(name);
    j["UserImage"] = Json::Value(thum);
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    root["AppUserInfo"] = Json::Value(j);
    writeToConfig();
}

std::string Config::getUserName()
{
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x250);
    if (j.isMember("UserName")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x248) = j["UserName"].asString();
    } else {
        setUserInfo("", "");
    }
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x248);
}

std::string Config::getUserImage()
{
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x250);
    if (j.isMember("UserImage")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x24c) = j["UserImage"].asString();
    } else {
        setUserInfo("", "");
    }
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x24c);
}

void Config::initAppUserInfoConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("AppUserInfo")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x250) = root["AppUserInfo"];
        getUserName();
        getUserImage();
    } else {
        setUserInfo("", "");
    }
}

void Config::updateFileModifyTime(const std::string &fileName)
{
    m_fileMutex.lock();
    std::string oldTime = getFileModifyTime();
    std::string newTime = oldTime;
    std::string cmd;
    QString qFileName = QString().fromStdString(fileName);

    if (QString().fromStdString(oldTime).indexOf('.') < 0) {
        qDebug() << "../source/config/Config.cpp" << __FUNCTION__ << "not find [.]";
        newTime = "202001010101.01";
    } else {
        std::string prefix;
        std::string suffix;
        size_t dot = oldTime.find('.');
        prefix = oldTime.substr(0, dot);
        suffix = oldTime.substr(dot + 1, oldTime.size() - dot - 1);
        int num = QString().fromStdString(suffix).toInt();
        num++;
        newTime = prefix + std::string(".") + QString().number(num).toStdString();
    }

    if (qFileName.contains(" ")) {
        qFileName = qFileName.replace(" ", "\\ ");
        qDebug() << "../source/config/Config.cpp" << "include space file name: " << qFileName;
    }
    if (qFileName.contains("(")) {
        qFileName = qFileName.replace("(", "\\(");
        qDebug() << "../source/config/Config.cpp" << "include space file name: " << qFileName;
    }
    if (qFileName.contains(")")) {
        qFileName = qFileName.replace(")", "\\)");
        qDebug() << "../source/config/Config.cpp" << "include space file name: " << qFileName;
    }

    cmd = std::string("touch -a -m -c -d ") + newTime + std::string(" ") + qFileName.toStdString();
    qDebug() << "../source/config/Config.cpp" << __FUNCTION__ << "cmd:"
             << QString().fromStdString(cmd) << "\n";
    int ret = system(cmd.c_str());
    qCritical() << "../source/config/Config.cpp" << __FUNCTION__ << "system ret : " << ret;
    setFileModifyTime(newTime);
    sync();
    m_fileMutex.unlock();
}

void Config::setOffsetBuild(int offset) {
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << __FUNCTION__;
    m_general_cfg.m_offsetBuild = offset;
    m_general["buildOffset"] = Json::Value(offset);
    (*this)["general"] = Json::Value(m_general);
    writeToConfig();
    m_mutex.unlock();
}

int Config::getOffsetBuild() {
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << __FUNCTION__;
    if (m_general.isMember("buildOffset")) {
        m_general_cfg.m_offsetBuild = m_general["buildOffset"].asInt();
    } else {
        m_mutex.unlock();
        setOffsetBuild(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return m_general_cfg.m_offsetBuild;
}

void Config::initGeneralConfig() {
    m_general_cfg.m_printerTotalTime = 0;
    m_general_cfg.m_filamentCumulative = 0.0f;
    m_general_cfg.m_xyzProtectTotalTime = 0;
    if ((*this).isMember("general")) {
        m_general = (*this)["general"];
        getBuzzerStatus();
        getLedStatus();
        getLeftFilamentDetect();
        getRightFilamentDetect();
        getExtruderCalibrationValue();
        getFilamentCumulative();
        getNozzleTempDifferentValue();
        getPrinterTotalTime();
        getPrinterLanguage();
        getPrinterSerialNumber();
        getPrinterName();
        getSelectExtruder();
        getBrightness();
        getFanSpeed();
        getFanStatus();
        getGuideStatus();
        getFirstBuild();
        getExtruderLight();
        getOffsetBuild();
        getRecoverStatus();
        getPowerStatus();
        getLcdProtect();
        getPowerDelayTime();
        getKeepTempTime();
        getAirStatus();
        getXYZProtectTotalTime();
        getAutoCalibratonAppData();
        getAutoCalibratonEveryPrint();
        getInternalFilter();
        getExternalFilter();
        getLevelPrintPointZ();
        getExtruderTypeInfo();
        getPrinterLocalName();
        getCheckZFrist();
        getCheckAppFrist();
        getCmdLastMsgId();
    } else {
        setFanSpeed(10);
        setFanStatus(false);
        setLeftFilamentDetect(true);
        setRightFilamentDetect(true);
        setBuzzerStatus(true);
        setLedStatus(true);
        setExtruderCalibrationValue(-3.0);
        setFilamentCumulative(0.0f);
        setNozzleTempDifferentValue(10);
        setPrinterTotalTime(0);
        setPrinterLanguage("english");
        setPrinterSerialNumber("123456");
        setPrinterName("Adventurer 5M Pro");
        setSelectExtruder("0.4-300");
        getBrightness();
        setGuideStatus(true);
        setFirstBuild(false);
        setExtruderLight(100);
        setOffsetBuild(0);
        setRecoverStatus(false);
        setPowerStatus(false);
        setLcdProtect(false);
        setKeepTempTime(5);
        setAirStatus(false);
        setXYZProtectTotalTime(1);
        setAutoCalibratonAppData(false);
        setAutoCalibratonEveryPrint(false);
        setInternalFilter(false);
        setExternalFilter(false);
        setLevelPrintPointZ(0.0f);
        setExtruderTypeInfo("0.4mm");
        setPrinterLocalName("Group A");
        setPowerDelayTime(30);
        setCheckZFrist(true);
        setCheckAppFrist(true);
    }
}

void Config::setFlashCloudAccount(const std::string &v) {
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << __func__;
    m_flash_cfg.m_flashCloudAccount = v;
    m_flashCloudJson["flashCloudAccount"] = Json::Value(v);
    (*this)["flashcloud"] = Json::Value(m_flashCloudJson);
    writeToConfig();
    m_mutex.unlock();
}

std::string Config::getFlashCloudAccount()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0d8);
    if (j.isMember("flashCloudAccount")) {
        *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0cc) = j["flashCloudAccount"].asString();
    } else {
        m_mutex.unlock();
        setFlashCloudAccount("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(reinterpret_cast<uint8_t *>(this) + 0x0cc);
}

void Config::initFlashCloudConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x000);
    if (root.isMember("flashcloud")) {
        *reinterpret_cast<Json::Value *>(reinterpret_cast<uint8_t *>(this) + 0x0d8) = root["flashcloud"];
        getFlashCloudStatus();
        getFlashCloudAccount();
        getFlashCloudRegCode();
        getFlashCloudServerUrl();
    } else {
        setFlashCloudStatus(false);
        setFlashCloudAccount("");
        setFlashCloudRegCode("");
        setFlashCloudServerUrl("https://cloud.sz3dp.com");
    }
}

void Config::savePlatformConfig() {
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string configDir = baseDir + "/config";
    std::string serverJsonPath = configDir + "/server.json";
    QDir().mkpath(QString::fromStdString(configDir));

    Json::Value root;
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            if (!reader.parse(ifs, root, true)) {
                root = Json::Value();
            }
            ifs.close();
        }
    }

    root["platform"] = m_platformJson;

    std::fstream ofs(serverJsonPath.c_str(), std::ios::out | std::ios::trunc);
    if (ofs.is_open()) {
        ofs << root.toStyledString();
        sync();
        ofs.close();
    } else {
        qDebug() << "savePlatformConfig: open server.json for writing failed:" << serverJsonPath.c_str();
    }
}

void Config::setPlatformAppUrl(const std::string &v) {
    m_mutex.lock();
    m_plat_cfg.m_platformAppUrl = v;
    m_plat_cfg.m_appUrl = v;
    m_platformJson["appUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

void Config::setPlatformHealthxUrl(const std::string &v) {
    m_mutex.lock();
    m_plat_cfg.m_platformHealthxUrl = v;
    m_platformJson["healthxUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

void Config::setBootstrapUrl(const std::string &v) {
    m_mutex.lock();
    m_plat_cfg.m_bootstrapUrl = v;
    m_platformJson["bootstrapUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

void Config::setRegionDomains(const region_domains &d) {
    m_mutex.lock();
    m_plat_cfg.m_appUrl = d.appUrl;
    m_plat_cfg.m_sliceWeb = d.sliceWeb;
    m_plat_cfg.m_web = d.web;
    m_plat_cfg.m_version = d.version;
    m_plat_cfg.m_report = d.report;
    m_plat_cfg.m_platformAppUrl = d.appUrl;
    m_platformJson["appUrl"] = d.appUrl;
    m_platformJson["sliceWeb"] = d.sliceWeb;
    m_platformJson["web"] = d.web;
    m_platformJson["version"] = d.version;
    m_platformJson["report"] = d.report;
    savePlatformConfig();
    m_mutex.unlock();
}

void Config::setLastDomainSyncMs(long long v) {
    m_mutex.lock();
    m_plat_cfg.m_lastDomainSyncMs = v;
    m_platformJson["lastDomainSyncMs"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

void Config::initPlatformConfig() {
    m_platformJson.clear();
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string configDir = baseDir + "/config";
    std::string serverJsonPath = configDir + "/server.json";
    QDir().mkpath(QString::fromStdString(configDir));

    bool needSave = false;
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            Json::Value root;
            if (reader.parse(ifs, root, true)) {
                if (root.isMember("platform") && root["platform"].isObject()) {
                    m_platformJson = root["platform"];
                }
            } else {
                qDebug() << "initPlatformConfig: parse server.json failed, will rewrite with defaults";
                needSave = true;
            }
            ifs.close();
        }
    } else {
        needSave = true;
    }

    if (m_platformJson.isMember("bootstrapUrl") && m_platformJson["bootstrapUrl"].isString()
        && !m_platformJson["bootstrapUrl"].asString().empty()) {
        m_plat_cfg.m_bootstrapUrl = m_platformJson["bootstrapUrl"].asString();
    } else {
        m_plat_cfg.m_bootstrapUrl = DEFAULT_BOOTSTRAP_URL;
        m_platformJson["bootstrapUrl"] = Json::Value(m_plat_cfg.m_bootstrapUrl);
        needSave = true;
    }

    if (m_platformJson.isMember("appUrl") && m_platformJson["appUrl"].isString()) {
        m_plat_cfg.m_platformAppUrl = m_platformJson["appUrl"].asString();
    } else {
        m_plat_cfg.m_platformAppUrl.clear();
        m_platformJson["appUrl"] = Json::Value(m_plat_cfg.m_platformAppUrl);
        needSave = true;
    }

    if (m_platformJson.isMember("healthxUrl")) {
        m_plat_cfg.m_platformHealthxUrl = m_platformJson["healthxUrl"].asString();
    } else {
        m_plat_cfg.m_platformHealthxUrl = DEFAULT_PLATFORM_HEALTHX_URL;
        m_platformJson["healthxUrl"] = Json::Value(m_plat_cfg.m_platformHealthxUrl);
        needSave = true;
    }

    m_plat_cfg.m_appUrl = m_plat_cfg.m_platformAppUrl;

    if (m_platformJson.isMember("sliceWeb")) {
        m_plat_cfg.m_sliceWeb = m_platformJson["sliceWeb"].asString();
    }
    if (m_platformJson.isMember("web")) {
        m_plat_cfg.m_web = m_platformJson["web"].asString();
    }
    if (m_platformJson.isMember("version")) {
        m_plat_cfg.m_version = m_platformJson["version"].asString();
    }
    if (m_platformJson.isMember("report")) {
        m_plat_cfg.m_report = m_platformJson["report"].asString();
    }
    if (m_platformJson.isMember("lastDomainSyncMs")) {
        m_plat_cfg.m_lastDomainSyncMs = m_platformJson["lastDomainSyncMs"].asInt64();
    } else {
        m_plat_cfg.m_lastDomainSyncMs = 0;
        m_platformJson["lastDomainSyncMs"] = Json::Value((long long)0);
        needSave = true;
    }

    if (needSave) {
        savePlatformConfig();
    }
}

void Config::initUpdateConfig() {
    m_updateJson.clear();
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string serverJsonPath = baseDir + "/config/server.json";
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            Json::Value root;
            if (reader.parse(ifs, root, true)) {
                if (root.isMember("update") && root["update"].isObject()) {
                    m_updateJson = root["update"];
                }
            } else {
                qDebug() << "initUpdateConfig: parse server.json failed, use defaults";
            }
            ifs.close();
        }
    }

    if (m_updateJson.isMember("testEnv")) {
        m_updateTestEnv = m_updateJson["testEnv"].asBool();
    } else {
        m_updateTestEnv = false;
    }

    if (m_updateJson.isMember("manualEnvLock")) {
        m_manualEnvLock = m_updateJson["manualEnvLock"].asBool();
    } else {
        m_manualEnvLock = false;
    }

    if (m_updateTestEnv) {
        m_softwareId = 35;
        m_libraryId = 43;
        m_controlId = 44;
        m_kernelId = 42;
        m_platformId = 22;
    } else {
        m_softwareId = 35;
        m_libraryId = 36;
        m_controlId = 37;
        m_kernelId = 38;
        m_platformId = 29;
    }

    qDebug() << "initUpdateConfig: testEnv =" << m_updateTestEnv
             << ", softwareId =" << m_softwareId
             << ", libraryId =" << m_libraryId
             << ", controlId =" << m_controlId
             << ", kernelId =" << m_kernelId
             << ", platformId =" << m_platformId;
}

void Config::saveUpdateConfig() {
    std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    if (baseDir.empty()) {
        baseDir = ".";
    }
    std::string configDir = baseDir + "/config";
    std::string serverJsonPath = configDir + "/server.json";
    QDir().mkpath(QString::fromStdString(configDir));

    Json::Value root;
    if (access(serverJsonPath.c_str(), F_OK) == 0) {
        Json::Reader reader;
        std::fstream ifs;
        ifs.open(serverJsonPath.c_str(), std::ios::in);
        if (ifs.is_open()) {
            if (!reader.parse(ifs, root, true)) {
                root = Json::Value();
            }
            ifs.close();
        }
    }

    root["update"] = m_updateJson;

    std::fstream ofs(serverJsonPath.c_str(), std::ios::out | std::ios::trunc);
    if (ofs.is_open()) {
        ofs << root.toStyledString();
        sync();
        ofs.close();
    } else {
        qDebug() << "saveUpdateConfig: open server.json for writing failed:" << serverJsonPath.c_str();
    }
}

void Config::setManualEnvLock(bool v) {
    m_mutex.lock();
    m_manualEnvLock = v;
    m_updateJson["manualEnvLock"] = Json::Value(v);
    saveUpdateConfig();
    m_mutex.unlock();
    qDebug() << __func__ << 2533 << "manualEnvLock =" << v;
}

void Config::setUpdateTestEnv(bool testEnv) {
    m_mutex.lock();
    m_updateTestEnv = testEnv;
    m_updateJson["testEnv"] = Json::Value(testEnv);
    saveUpdateConfig();

    m_plat_cfg.m_platformAppUrl = testEnv ? TEST_PLATFORM_APP_URL : DEFAULT_PLATFORM_APP_URL;
    m_plat_cfg.m_appUrl = m_plat_cfg.m_platformAppUrl;
    m_platformJson["appUrl"] = Json::Value(m_plat_cfg.m_platformAppUrl);
    savePlatformConfig();

    std::string bootstrapUrl = m_plat_cfg.m_bootstrapUrl;
    std::string appUrl = m_plat_cfg.m_platformAppUrl;
    m_mutex.unlock();

    qDebug() << __FUNCTION__ << 2559
             << "testEnv =" << testEnv
             << ", bootstrapUrl =" << bootstrapUrl.c_str()
             << ", appUrl =" << appUrl.c_str();
}

static inline bool restoreConfigFromBackup(const char *configPath, const char *backupPath)
{
    unlink(configPath);
    sync();
    std::ifstream backup(backupPath, std::ios::binary);
    std::ofstream config(configPath, std::ios::binary);
    if (backup.is_open() && config.is_open()) {
        config << backup.rdbuf();
        config.close();
        backup.close();
        sync();
        qCritical() << "../source/config/Config.cpp" << __func__
                    << "config restored from backup:" << configPath;
        return true;
    }
    qCritical() << "../source/config/Config.cpp" << __func__
                << "restore open file error, backup:" << backupPath;
    return false;
}

int Config::readFromConfig()
{
    const char *const configPath = "/opt/config/Adventurer5M.json";
    const char *const backupPath = "/data/AppConfig/Adventurer5M.json.bak";
    const char *const sourceFile = "../source/config/Config.cpp";
    Json::Reader reader;
    if (access(configPath, F_OK) >= 0) {
        std::fstream config(configPath, std::ios::in);
        bool needRecovery = false;
        if (!config.is_open()) {
            qDebug() << sourceFile << __func__ << "open config file error.";
            needRecovery = true;
        } else {
            const bool parsed = reader.parse(config, static_cast<Json::Value &>(*this), true);
            config.close();
            if (!parsed) {
                qCritical() << sourceFile << __func__ << "parse json error, trying recovery.";
                needRecovery = true;
            }
        }
        if (!needRecovery)
            return 0;
    } else {
        qDebug() << sourceFile << __func__ << "No find config file";
    }

    if (access(backupPath, F_OK) >= 0 && restoreConfigFromBackup(configPath, backupPath)) {
            std::fstream config(configPath, std::ios::in);
            if (config.is_open()) {
                const bool parsed = reader.parse(config, static_cast<Json::Value &>(*this), true);
                config.close();
                if (!parsed) {
                    qCritical() << sourceFile << __func__ << "recovery from backup failed, using defaults.";
                    return -1;
                }
                qCritical() << sourceFile << __func__ << "recovery from backup success.";
                return 0;
            }
            return -1;
    }
    qCritical() << sourceFile << __func__ << "backup not available, using defaults.";
    return -1;
}

Config::Config()
{
    qDebug() << "../source/config/Config.cpp" << __func__;
    readFromConfig();
    initLogConfig();
    initGeneralConfig();
    initFlashCloudConfig();
    initPolarCloudConfig();
    initPrinterosCloudConfig();
    initCameraConfig();
    initFilamentConfig();
    initNetworkConfig();
    initLeftExtruderOffset();
    initWebConsoleConfig();
    initAppUserInfoConfig();
    initPlatformConfig();
    initUpdateConfig();
    initRootConfig();
    writeToConfig();
    initWebConsoleInfo();
}

Config *Config::getInstance() {
    static QMutex protectedMutex;
    if (m_singletonConfig == 0) {
        protectedMutex.lock();
        if (m_singletonConfig == 0) {
            m_singletonConfig = new Config();
        }
        protectedMutex.unlock();
    }
    return m_singletonConfig;
}


// ADDRESS: FIRMWAREEXE 0x000ec258
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.25
static void _anchor_000ec258() {}

// ADDRESS: FIRMWAREEXE 0x001b0b40
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.25
static void _anchor_001b0b40() {}
