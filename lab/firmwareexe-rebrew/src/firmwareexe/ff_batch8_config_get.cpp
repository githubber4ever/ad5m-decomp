// TU layout (getter half of Config.cpp, plain -O2, 49 anchored rows):
// getPlatformAppUrl @0xecba8 .. getLcdProtect @0xf20a8 in VA order.
// Pair with ff_batch8_config_set.cpp (setter half, -O2 -std=gnu++11,
// VA-contiguous interleaved 0xed010..0xf4928) and typed-layout
// offshoots getBootstrapUrl/setRegionDomains in ff_batch10_small.cpp
// (-O2 -std=gnu++11 -ffunction-sections). The three Config layouts
// and per-row cflags differ intentionally; unifying them needs
// firmwareexe-qt-and-types + a rebrew rebind, so do not merge/move
// definitions across the three files without re-verify. This TU keeps
// the raw-union Config layout (mutex @+0x2f0). getBootstrapUrl
// @0x000ecc30 (ff_batch10_small.cpp, typed layout) lies between
// getPlatformHealthxUrl @0x000ecbec and getRegionDomains @0x000ecc9c
// (ff_batch9_polish.cpp) in .symtab VA order: same original Config TU,
// split only by layout + per-row cflags.
#include <stdint.h>
#include <pthread.h>
#include <string>

namespace ffsdk {
// Canonical layout per ffsdk.cpp:162: one pthread_mutex_t (24B on
// ARM32; Mutex::Mutex/lock/unlock pass &m_mutex). Same size as the
// former opaque uint8_t[0x18], so Config m_mutex stays at +0x2f0.
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    void lock();
    void unlock();
};
}

namespace Json {
class Value {
public:
    uint8_t pad[0x18];
    bool isMember(const char *key) const;
    Value &operator[](const char *key);
    Value &operator=(const Value &other);
    int asInt() const;
    unsigned int asUInt() const;
    bool asBool() const;
    float asFloat() const;
    double asDouble() const;
};
}

class Config {
// Canonical offsets (ff_batch10_small.cpp Config: m_s0_copy +0x268,
// m_bootstrapUrl +0x270, m_s0 +0x274; ff_batch8_config_set.cpp setters:
// appUrl/healthxUrl/bootstrapUrl -> raw+0x268/0x26c/0x270, appUrl also
// -> raw+0x274, platform json at raw+0x290, mutex at +0x2f0). The
// union keeps raw[0x2f0] layout-identical while naming the string
// slots evidenced above; all other raw+off accesses are unchanged.
public:
    union {
        uint8_t raw[0x2f0];
        struct {
            uint8_t pad268[0x268];
            // Cast-view members via raw in the getters below instead of
            // typed members: sizeof(std::string) is ABI-dependent (4B
            // old-ABI spacing 0x268/0x26c/0x270 here; see ff_batch9_polish:
            // new-ABI string moves mutex 0x2f0->0x358), so a second typed
            // member would land at 0x268+sizeof(string), not reliably 0x26c.
            uint8_t m_platformAppUrl_raw[4];     // +0x268 (appUrl)
            uint8_t m_platformHealthxUrl_raw[4]; // +0x26c (healthxUrl)
        } strings;
    };
    ffsdk::Mutex m_mutex; // +0x2f0

    void setLeftExtruderXOffset(float);
    void setLeftExtruderYOffset(float);
    void setLeftExtruderZOffset(float);
    void setzProbeOffset(float);
    void setLogLevel(int);
    void setExtruderLight(int);
    void setKeepTempTime(int);
    void setFanSpeed(int);
    void setFanStatus(bool);
    void setGuideStatus(bool);
    void setFirstBuild(bool);
    void setRecoverStatus(bool);
    void setAirStatus(bool);
    void setBrightness(int);
    void setLeftFilamentDetect(bool);
    void setBuzzerStatus(bool);
    void setLedStatus(bool);
    void setFilamentCumulative(float);
    void setNozzleTempDifferentValue(int);
    void setPrinterTotalTime(int);
    void setWebConsoleFirst(bool);
    void setRightFilamentDetect(bool);
    void setPowerStatus(bool);
    void setPowerDelayTime(int);
    void setAutoCalibratonAppData(bool);
    void setAutoCalibratonEveryPrint(bool);
    void setXYZProtectTotalTime(int);
    void setFlashCloudStatus(bool);
    void setPolarCloudStatus(bool);
    void setPrinterOsStatus(bool);
    void setWifiHotspotStatus(bool);
    void setEthernetStatus(bool);
    void setWifiStationStatus(bool);
    void setNetworkUdhcpcStatus(bool);
    void setLanModeStatus(bool);
    void setNetworkManualStatus(bool);
    void setCameraDelay(float);
    void setCameraStatus(bool);
    void setCameraVideoStatus(bool);
    void setInternalFilter(bool);
    void setExternalFilter(bool);
    void setLevelPrintPointZ(float);
    void setCheckZFrist(bool);
    void setCheckAppFrist(bool);
    void setLcdProtect(bool);

    std::string getPlatformAppUrl();
    std::string getPlatformHealthxUrl();
    void initLeftExtruderOffset();
    void initCameraConfig();
    float getLeftExtruderXOffset();
    float getLeftExtruderYOffset();
    float getLeftExtruderZOffset();
    float getzProbeOffset();
    int getLogLevel();
    int getExtruderLight();
    int getKeepTempTime();
    int getFanSpeed();
    bool getFanStatus();
    bool getGuideStatus();
    bool getFirstBuild();
    bool getRecoverStatus();
    bool getAirStatus();
    int getBrightness();
    bool getLeftFilamentDetect();
    bool getBuzzerStatus();
    bool getLedStatus();
    float getFilamentCumulative();
    int getNozzleTempDifferentValue();
    int getPrinterTotalTime();
    bool getWebConsoleFirst();
    bool getRightFilamentDetect();
    bool getPowerStatus();
    int getPowerDelayTime();
    bool getAutoCalibratonAppData();
    bool getAutoCalibratonEveryPrint();
    int getXYZProtectTotalTime();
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
    bool getInternalFilter();
    bool getExternalFilter();
    float getLevelPrintPointZ();
    bool getCheckZFrist();
    bool getCheckAppFrist();
    bool getLcdProtect();
};

// ADDRESS: FIRMWAREEXE 0x000ecba8
// SYMBOL: _ZN6Config17getPlatformAppUrlEv
std::string Config::getPlatformAppUrl() {
    m_mutex.lock();
    std::string r = *reinterpret_cast<std::string *>(strings.m_platformAppUrl_raw); // +0x268 (appUrl)
    m_mutex.unlock();
    return r;
}

// ADDRESS: FIRMWAREEXE 0x000ecbec
// SYMBOL: _ZN6Config21getPlatformHealthxUrlEv
std::string Config::getPlatformHealthxUrl() {
    m_mutex.lock();
    std::string r = *reinterpret_cast<std::string *>(strings.m_platformHealthxUrl_raw); // +0x26c (healthxUrl)
    m_mutex.unlock();
    return r;
}

// ADDRESS: FIRMWAREEXE 0x000ed0a0
// SYMBOL: _ZN6Config22getLeftExtruderXOffsetEv
float Config::getLeftExtruderXOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x190);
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

// ADDRESS: FIRMWAREEXE 0x000ed194
// SYMBOL: _ZN6Config22getLeftExtruderYOffsetEv
float Config::getLeftExtruderYOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x194);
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

// ADDRESS: FIRMWAREEXE 0x000ed288
// SYMBOL: _ZN6Config22getLeftExtruderZOffsetEv
float Config::getLeftExtruderZOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x198);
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

// ADDRESS: FIRMWAREEXE 0x000ed2ec
// SYMBOL: _ZN6Config22initLeftExtruderOffsetEv
void Config::initLeftExtruderOffset() {
    Json::Value &root = *(Json::Value *)raw;
    if (root.isMember("leftExtruderOffset")) {
        *(Json::Value *)(raw + 0x1a0) = root["leftExtruderOffset"];
        getLeftExtruderXOffset();
        getLeftExtruderYOffset();
        getLeftExtruderZOffset();
    } else {
        setLeftExtruderXOffset(0.0f);
        setLeftExtruderYOffset(0.0f);
        setLeftExtruderZOffset(0.0f);
    }
}

// ADDRESS: FIRMWAREEXE 0x000ed3d8
// SYMBOL: _ZN6Config15getzProbeOffsetEv
float Config::getzProbeOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x19c);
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

// ADDRESS: FIRMWAREEXE 0x000ed4c0
// SYMBOL: _ZN6Config11getLogLevelEv
int Config::getLogLevel() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x20);
    int &fld = *(int *)(raw + 0x18);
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

// ADDRESS: FIRMWAREEXE 0x000ed940
// SYMBOL: _ZN6Config16getExtruderLightEv
int Config::getExtruderLight() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x84);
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

// ADDRESS: FIRMWAREEXE 0x000eda2c
// SYMBOL: _ZN6Config15getKeepTempTimeEv
int Config::getKeepTempTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x88);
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

// ADDRESS: FIRMWAREEXE 0x000edb14
// SYMBOL: _ZN6Config11getFanSpeedEv
int Config::getFanSpeed() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x7c);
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

// ADDRESS: FIRMWAREEXE 0x000edbfc
// SYMBOL: _ZN6Config12getFanStatusEv
bool Config::getFanStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x78);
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

// ADDRESS: FIRMWAREEXE 0x000edcec
// SYMBOL: _ZN6Config14getGuideStatusEv
bool Config::getGuideStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x80);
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

// ADDRESS: FIRMWAREEXE 0x000eddd8
// SYMBOL: _ZN6Config13getFirstBuildEv
bool Config::getFirstBuild() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x81);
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

// ADDRESS: FIRMWAREEXE 0x000edec8
// SYMBOL: _ZN6Config16getRecoverStatusEv
bool Config::getRecoverStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x94);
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

// ADDRESS: FIRMWAREEXE 0x000edfb8
// SYMBOL: _ZN6Config12getAirStatusEv
bool Config::getAirStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x97);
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

// ADDRESS: FIRMWAREEXE 0x000ee0a4
// SYMBOL: _ZN6Config13getBrightnessEv
int Config::getBrightness() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x74);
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

// ADDRESS: FIRMWAREEXE 0x000ee424
// SYMBOL: _ZN6Config21getLeftFilamentDetectEv
bool Config::getLeftFilamentDetect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x38);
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

// ADDRESS: FIRMWAREEXE 0x000ee510
// SYMBOL: _ZN6Config15getBuzzerStatusEv
bool Config::getBuzzerStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x3a);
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

// ADDRESS: FIRMWAREEXE 0x000ee5fc
// SYMBOL: _ZN6Config12getLedStatusEv
bool Config::getLedStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x3b);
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

// ADDRESS: FIRMWAREEXE 0x000ee7dc
// SYMBOL: _ZN6Config21getFilamentCumulativeEv
float Config::getFilamentCumulative() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    float &fld = *(float *)(raw + 0x48);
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

// ADDRESS: FIRMWAREEXE 0x000ee8c4
// SYMBOL: _ZN6Config27getNozzleTempDifferentValueEv
int Config::getNozzleTempDifferentValue() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x4c);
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

// ADDRESS: FIRMWAREEXE 0x000ee9a8
// SYMBOL: _ZN6Config19getPrinterTotalTimeEv
int Config::getPrinterTotalTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x50);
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

// ADDRESS: FIRMWAREEXE 0x000ef094
// SYMBOL: _ZN6Config18getWebConsoleFirstEv
bool Config::getWebConsoleFirst() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1c8);
    bool &fld = *(bool *)(raw + 0x1b8);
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

// ADDRESS: FIRMWAREEXE 0x000ef270
// SYMBOL: _ZN6Config22getRightFilamentDetectEv
bool Config::getRightFilamentDetect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x39);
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

// ADDRESS: FIRMWAREEXE 0x000ef4b8
// SYMBOL: _ZN6Config14getPowerStatusEv
bool Config::getPowerStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x95);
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

// ADDRESS: FIRMWAREEXE 0x000ef5a8
// SYMBOL: _ZN6Config17getPowerDelayTimeEv
int Config::getPowerDelayTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x90);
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

// ADDRESS: FIRMWAREEXE 0x000ef694
// SYMBOL: _ZN6Config24getAutoCalibratonAppDataEv
bool Config::getAutoCalibratonAppData() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x99);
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

// ADDRESS: FIRMWAREEXE 0x000ef784
// SYMBOL: _ZN6Config27getAutoCalibratonEveryPrintEv
bool Config::getAutoCalibratonEveryPrint() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x98);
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

// ADDRESS: FIRMWAREEXE 0x000ef870
// SYMBOL: _ZN6Config22getXYZProtectTotalTimeEv
int Config::getXYZProtectTotalTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x54);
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

// ADDRESS: FIRMWAREEXE 0x000ef958
// SYMBOL: _ZN6Config19getFlashCloudStatusEv
bool Config::getFlashCloudStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xd8);
    bool &fld = *(bool *)(raw + 0xc8);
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

// ADDRESS: FIRMWAREEXE 0x000efd00
// SYMBOL: _ZN6Config19getPolarCloudStatusEv
bool Config::getPolarCloudStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x100);
    bool &fld = *(bool *)(raw + 0xf0);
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

// ADDRESS: FIRMWAREEXE 0x000f0338
// SYMBOL: _ZN6Config18getPrinterOsStatusEv
bool Config::getPrinterOsStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x128);
    bool &fld = *(bool *)(raw + 0x118);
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

// ADDRESS: FIRMWAREEXE 0x000f07d8
// SYMBOL: _ZN6Config20getWifiHotspotStatusEv
bool Config::getWifiHotspotStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x160);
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

// ADDRESS: FIRMWAREEXE 0x000f08c8
// SYMBOL: _ZN6Config17getEthernetStatusEv
bool Config::getEthernetStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x162);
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

// ADDRESS: FIRMWAREEXE 0x000f09b8
// SYMBOL: _ZN6Config20getWifiStationStatusEv
bool Config::getWifiStationStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x161);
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

// ADDRESS: FIRMWAREEXE 0x000f0aa8
// SYMBOL: _ZN6Config22getNetworkUdhcpcStatusEv
bool Config::getNetworkUdhcpcStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x164);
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

// ADDRESS: FIRMWAREEXE 0x000f0b94
// SYMBOL: _ZN6Config16getLanModeStatusEv
bool Config::getLanModeStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x163);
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

// ADDRESS: FIRMWAREEXE 0x000f0c84
// SYMBOL: _ZN6Config22getNetworkManualStatusEv
bool Config::getNetworkManualStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x165);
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

// ADDRESS: FIRMWAREEXE 0x000f14bc
// SYMBOL: _ZN6Config14getCameraDelayEv
float Config::getCameraDelay() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    float &fld = *(float *)(raw + 0x140);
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

// ADDRESS: FIRMWAREEXE 0x000f15ac
// SYMBOL: _ZN6Config15getCameraStatusEv
bool Config::getCameraStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    bool &fld = *(bool *)(raw + 0x144);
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

// ADDRESS: FIRMWAREEXE 0x000f1698
// SYMBOL: _ZN6Config20getCameraVideoStatusEv
bool Config::getCameraVideoStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    bool &fld = *(bool *)(raw + 0x145);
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

// ADDRESS: FIRMWAREEXE 0x000f1700
// SYMBOL: _ZN6Config16initCameraConfigEv
void Config::initCameraConfig() {
    Json::Value &root = *(Json::Value *)raw;
    if (root.isMember("camera")) {
        *(Json::Value *)(raw + 0x148) = root["camera"];
        getCameraStatus();
        getCameraVideoStatus();
        getCameraDelay();
    } else {
        setCameraStatus(true);
        setCameraVideoStatus(false);
        setCameraDelay(1.0f);
    }
}

// ADDRESS: FIRMWAREEXE 0x000f17e8
// SYMBOL: _ZN6Config17getInternalFilterEv
bool Config::getInternalFilter() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9a);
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

// ADDRESS: FIRMWAREEXE 0x000f18d8
// SYMBOL: _ZN6Config17getExternalFilterEv
bool Config::getExternalFilter() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9b);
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

// ADDRESS: FIRMWAREEXE 0x000f19d0
// SYMBOL: _ZN6Config19getLevelPrintPointZEv
float Config::getLevelPrintPointZ() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    float &fld = *(float *)(raw + 0xa0);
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

// ADDRESS: FIRMWAREEXE 0x000f1abc
// SYMBOL: _ZN6Config14getCheckZFristEv
bool Config::getCheckZFrist() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9c);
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

// ADDRESS: FIRMWAREEXE 0x000f1ba8
// SYMBOL: _ZN6Config16getCheckAppFristEv
bool Config::getCheckAppFrist() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9d);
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

// ADDRESS: FIRMWAREEXE 0x000f20a8
// SYMBOL: _ZN6Config13getLcdProtectEv
bool Config::getLcdProtect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x96);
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
