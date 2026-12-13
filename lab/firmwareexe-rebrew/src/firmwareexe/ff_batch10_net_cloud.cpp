#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <iostream>
#include <string>
#include <vector>

extern "C" {
typedef void CURL;
struct curl_slist;
struct curl_httppost;
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
int curl_formadd(struct curl_httppost **httppost, struct curl_httppost **last_post, ...);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *string);
void curl_slist_free_all(struct curl_slist *list);
void curl_global_cleanup(void);
int curl_global_init(long flags);
}

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Stock staticMetaObject symbols are 16B (.rodata), e.g.
    // _ZN19GlobalDomainManager16staticMetaObjectE @0x3e4da0,
    // _ZN14HttpCmdManager16staticMetaObjectE @0x3e4cb0,
    // _ZN11MqttManager16staticMetaObjectE @0x3d7398:
    // {superdata, stringdata, data, extraData}.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    void *extraData;
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QObject {
public:
    void *d_ptr;
    explicit QObject(QObject *parent = 0);
    virtual ~QObject();
};

class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void *d;
};

namespace ffsdk {
// Canonical per ffsdk.cpp: single pthread_mutex_t member (0x18 on
// ARM32), lock/unlock wrap pthread_mutex_lock/unlock on it.
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (0x18)
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

class AppNetworkManager {
public:
    long m_timeout;
    uint8_t pad[0x1c];
    explicit AppNetworkManager(long timeout);
    ~AppNetworkManager();
    static size_t write_file_func(void *ptr, size_t size, size_t nmemb, void *userdata);
    int download(const std::string &url, const std::string &savePath, int (*progressCb)(void *, double, double, double, double), void *progressData);
};

// Canonical per ff_batch9_polish.cpp/ff_batch9_app_o2.cpp: api is the
// evidenced name (cloud_domain); s1..s4 have no cross-TU names.
struct region_domains {
    std::string api; // +0x00
    std::string s1;  // +0x04
    std::string s2;  // +0x08
    std::string s3;  // +0x0c
    std::string s4;  // +0x10
};

static inline uint64_t nowMs() {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return static_cast<uint64_t>(tv.tv_sec) * 1000 + static_cast<uint64_t>(tv.tv_usec / 1000);
}

class GlobalDomainManager : public QObject {
public:
    bool m_stop;                  // +0x08
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::string m_s18;            // +0x18
    std::string m_deviceId;       // +0x1c
    std::string m_deviceType;     // +0x20
    std::string m_checkCode;      // +0x24
    region_domains m_domains;     // +0x28
    bool m_forceRefresh;          // +0x3c
    bool m_b3d;                   // +0x3d
    bool m_fastRefresh;           // +0x3e
    uint32_t m_failCount;         // +0x40
    uint64_t m_nextRefreshMs;     // +0x48
    uint64_t m_rngState;          // +0x50
    uint32_t m_emptyDataCount;    // +0x58
    AppNetworkManager *m_net;     // +0x5c

    ~GlobalDomainManager();
    void stop();
    uint64_t nextRandom();
    uint64_t calcNextRefreshMs();
    static const QMetaObject staticMetaObject;
    inline void sigDomainChanged(std::string _t1) { void *_a[] = { 0, reinterpret_cast<void *>(&_t1) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    inline void sigAccountCleared() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x001dfb24
// SYMBOL: _ZN19GlobalDomainManagerD2Ev
GlobalDomainManager::~GlobalDomainManager()
{
    stop();
    delete m_net;
    m_net = 0;
}

// ADDRESS: FIRMWAREEXE 0x001df264
// SYMBOL: _ZN19GlobalDomainManager10nextRandomEv
uint64_t GlobalDomainManager::nextRandom()
{
    m_rngState = m_rngState * 0x5851f42d4c957f2dULL + 0x14057b7ef767814fULL;
    return m_rngState >> 33;
}

// ADDRESS: FIRMWAREEXE 0x001df2a8
// SYMBOL: _ZN19GlobalDomainManager17calcNextRefreshMsEv
uint64_t GlobalDomainManager::calcNextRefreshMs()
{
    uint64_t now = nowMs();
    if (m_fastRefresh) {
        return now + 30000ULL + nextRandom() % 7500ULL;
    }
    return now + 21600000ULL + nextRandom() % 1800000ULL;
}

class HttpCmdManager : public QObject {
public:
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };

    bool m_stop;                  // +0x08
    bool m_mqttOnline;            // +0x09
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::vector<AckItem> m_acks;  // +0x18 (size 0x0c -> 0x24)
    std::string m_s24;            // +0x24
    std::string m_s28;            // +0x28
    std::string m_s2c;            // +0x2c
    uint64_t m_u30;               // +0x30
    uint32_t m_u38;               // +0x38
    uint64_t m_u40;               // +0x40
    uint64_t m_u48;               // +0x48
    AppNetworkManager *m_net;     // +0x50

    ~HttpCmdManager();
    void stop();
    static const QMetaObject staticMetaObject;
    inline void sigCmdMsg(std::string _t1) { void *_a[] = { 0, reinterpret_cast<void *>(&_t1) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x001d7a48
// SYMBOL: _ZN14HttpCmdManagerD1Ev
HttpCmdManager::~HttpCmdManager()
{
    stop();
    delete m_net;
    m_net = 0;
}

struct FanInfo {
    uint8_t pad[4];
    bool light;
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
};

// Stock singleton is ffsdk::Singleton<FanRunInfo>, not FanRunInfo members:
// _ZN5ffsdk9SingletonI10FanRunInfoE10m_instanceE @0x006a18b4 (4B, .bss)
// _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE   @0x006a189c (24B, .bss)
// _ZN5ffsdk9SingletonI10FanRunInfoE8instanceEv @0x000cc92c (94B, .text)
// FanRunInfo::getInstance()/m_instance/m_mutex have no .symtab entry;
// canonical def in ff_batch10_o0_sdk_o2.cpp (unique_ptr<T> m_instance).
namespace ffsdk {
template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static T *m_instance;
    static T *instance();
};

template <>
inline FanRunInfo *Singleton<FanRunInfo>::instance()
{
    if (!m_instance) {
        MutexLocker locker(&m_mutex);
        if (!m_instance) {
            FanRunInfo *p = new FanRunInfo();
            FanRunInfo *old = m_instance;
            m_instance = p;
            if (old) {
                delete old;
            }
        }
    }
    return m_instance;
}
} // namespace ffsdk

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;

    AppRegInfo(const AppRegInfo &other);
};

// ADDRESS: FIRMWAREEXE 0x001d161c
// SYMBOL: _ZN10AppRegInfoC2ERKS_
AppRegInfo::AppRegInfo(const AppRegInfo &other)
    : s00(other.s00), s04(other.s04), s08(other.s08), s0c(other.s0c),
      s10(other.s10), s14(other.s14), s18(other.s18), s1c(other.s1c),
      s20(other.s20), s24(other.s24),
      i28(other.i28), i2c(other.i2c),
      s30(other.s30), s34(other.s34), s38(other.s38), s3c(other.s3c), s40(other.s40),
      u48(other.u48),
      s50(other.s50), s54(other.s54), s58(other.s58), s5c(other.s5c),
      s60(other.s60), s64(other.s64), s68(other.s68), s6c(other.s6c),
      s70(other.s70), s74(other.s74), s78(other.s78), s7c(other.s7c)
{
}

struct AppPrintingInfo {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string thumUrl;   // +0x08
    std::string s3;        // +0x0c
    float u0;              // +0x10
    int u1, u2, u3, u4, u5, u6; // +0x14..0x28
    float u7;              // +0x2c
    int u8, u9, u10, u11;  // +0x30..0x3c
    float u12, u13, u14;   // +0x40..0x48
    std::string s4;        // +0x4c
    std::string s5;        // +0x50
};

struct AppPostStatus {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c;
    std::string s20, s24, s28, s2c, s30, s34, s38, s3c;
    int i40, i44;
    float i48;
    int i4c, i50, i54, i58, i5c;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    std::string s80, s84;
    int i88;
    float i8c;
    std::string s90, s94, s98, s9c, sa0, sa4, sa8;
    int iac;
    AppPrintingInfo printingInfo; // +0xb0..0x100
    bool b104;
    bool b105;
};

class AppClient {
public:
    uint8_t pad0[0x10];
    AppRegInfo m_regInfo;           // +0x10 (size 0x80 -> 0x90)
    AppPostStatus m_postStatus;     // +0x90 (size 0x108 -> 0x198)
    std::string m_s198;             // +0x198
    std::string m_s19c;             // +0x19c
    std::string m_s1a0;             // +0x1a0
    uint8_t pad0b[0x0c];
    AppPrintingInfo m_printingInfo; // +0x1b0 (size 0x54 -> 0x204)
    std::string m_s204, m_s208, m_s20c, m_s210, m_s214; // +0x204..0x214
    std::string m_s218, m_s21c, m_s220, m_s224;         // +0x218..0x224
    std::string m_s228, m_s22c, m_s230, m_s234;         // +0x228..0x234
    uint8_t pad0c[0x40];
    std::string m_s278, m_s27c;     // +0x278..0x27c
    uint64_t m_u280;                // +0x280
    std::string m_s288, m_s28c, m_s290; // +0x288..0x290
    uint8_t pad0d[0x0c];
    std::string m_s2a0, m_s2a4, m_s2a8, m_s2ac, m_s2b0, m_s2b4; // +0x2a0..0x2b4
    uint8_t pad0e[0x04];
    std::string m_s2bc, m_s2c0;     // +0x2bc..0x2c0
    uint8_t pad1[0x40];
    pthread_mutex_t m_regMutex;     // +0x304 (size 0x18 -> 0x31c)
    pthread_mutex_t m_postMutex;    // +0x31c (size 0x18 -> 0x334)
    uint8_t pad2[0x64];
    ffsdk::Mutex m_printingMutex;   // +0x398 (size 0x18 -> 0x3b0)
    uint8_t pad3[0x50];
    int m_i400;                     // +0x400
    uint8_t pad4[0x20];
    std::string m_s424;             // +0x424

    void initData();
    void parseResponse(std::string msg, std::string src);
    int getAppRegInfo(AppRegInfo &info);
    int getAppPostStatus(AppPostStatus &status);
    int setAppPostStatus(AppPostStatus &status);
    void setPrintingInfo(AppPrintingInfo &info);
    std::string getLightStatus();
    void slotMqttMsg(std::string msg);
    void slotHttpCmdMsg(std::string msg);
};

// ADDRESS: FIRMWAREEXE 0x001b0ccc
// SYMBOL: _ZN9AppClient8initDataEv
void AppClient::initData()
{
    m_s288 = "";
    m_s278 = "";
    m_s27c = "";
    m_u280 = 0;
    m_s28c = "";
    m_s290 = "";
    m_s2a0 = "";
    m_s2a4 = "";
    m_s2a8 = "";
    m_s2ac = "";
    m_s2b0 = "";
    m_s2b4 = "";
    m_s2bc = "";
    m_s2c0 = "";
    m_i400 = 0;
    m_s230 = "";
    m_s228 = "";
    m_s234 = "";
    m_s22c = "";

    m_printingInfo.s0 = "";
    m_printingInfo.s1 = "";
    m_printingInfo.thumUrl = "";
    m_printingInfo.s3 = "";
    m_printingInfo.u0 = 0.0f;
    m_printingInfo.u1 = 0;
    m_printingInfo.u2 = 0;
    m_printingInfo.u3 = 0;
    m_printingInfo.u4 = 0;
    m_printingInfo.u5 = 0;
    m_printingInfo.u6 = 0;
    m_printingInfo.u7 = 0.0f;
    m_printingInfo.u8 = 0;
    m_printingInfo.u9 = 0;
    m_printingInfo.u10 = 0;
    m_printingInfo.u14 = 0.0f;
    m_printingInfo.u12 = 0.0f;
    m_printingInfo.u13 = 0.0f;
    m_printingInfo.s4 = "";
    m_printingInfo.s5 = "";

    m_s204 = "";
    m_s208 = "";
    m_s20c = "";
    m_s210 = "";
    m_s214 = "";
    m_s218 = "";
    m_s21c = "";
    m_s220 = "";
    m_s224 = "";
    m_s198 = "";
    m_s1a0 = "";
    m_s19c = "";
    m_s424 = "";

    m_postStatus.s00 = "";
    m_postStatus.s04 = "";
    m_postStatus.s08 = "";
    m_postStatus.s10 = "";
    m_postStatus.s0c = "";
    m_postStatus.s14 = "";
    m_postStatus.s18 = "";
    m_postStatus.s1c = "";
    m_postStatus.s20 = "";
    m_postStatus.s38 = "";
    m_postStatus.s3c = "";
    m_postStatus.s24 = "";
    m_postStatus.s28 = "";
    m_postStatus.s2c = "";
    m_postStatus.s30 = "";
    m_postStatus.s34 = "";
    m_postStatus.i40 = 0;
    m_postStatus.i44 = 0;
    m_postStatus.i48 = 0.0f;
    m_postStatus.i4c = 0;
    m_postStatus.i50 = 0;
    m_postStatus.i54 = 0;
    m_postStatus.i58 = 0;
    m_postStatus.i5c = 0;
    m_postStatus.i60 = 0;
    m_postStatus.i64 = 0;
    m_postStatus.i68 = 0;
    m_postStatus.i6c = 0;
    m_postStatus.i70 = 0;
    m_postStatus.i74 = 0;
    m_postStatus.i78 = 0;
    m_postStatus.i7c = 0;
    m_postStatus.s80 = "";
    m_postStatus.s84 = "";
    m_postStatus.i88 = 0;
    m_postStatus.i8c = 0.0f;
    m_postStatus.s90 = "";
    m_postStatus.s94 = "";
    m_postStatus.s98 = "";
    m_postStatus.s9c = "";
    m_postStatus.sa4 = "";
    m_postStatus.iac = 0;
    m_postStatus.b104 = false;
    m_postStatus.b105 = false;
    m_postStatus.printingInfo = m_printingInfo;
}

// ADDRESS: FIRMWAREEXE 0x001b12e0
// SYMBOL: _ZN9AppClient13getAppRegInfoER10AppRegInfo
int AppClient::getAppRegInfo(AppRegInfo &info)
{
    pthread_mutex_lock(&m_regMutex);
    info = m_regInfo;
    pthread_mutex_unlock(&m_regMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001b144c
// SYMBOL: _ZN9AppClient16getAppPostStatusER13AppPostStatus
int AppClient::getAppPostStatus(AppPostStatus &status)
{
    pthread_mutex_lock(&m_postMutex);
    status = m_postStatus;
    pthread_mutex_unlock(&m_postMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001b16dc
// SYMBOL: _ZN9AppClient16setAppPostStatusER13AppPostStatus
int AppClient::setAppPostStatus(AppPostStatus &status)
{
    pthread_mutex_lock(&m_postMutex);
    m_postStatus = status;
    pthread_mutex_unlock(&m_postMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001b1bf4
// SYMBOL: _ZN9AppClient15setPrintingInfoER15AppPrintingInfo
void AppClient::setPrintingInfo(AppPrintingInfo &info)
{
    m_printingMutex.lock();
    m_printingInfo = info;
    m_printingMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001b1e4c
// SYMBOL: _ZN9AppClient14getLightStatusEv
std::string AppClient::getLightStatus()
{
    std::string res;
    if (ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light) {
        res = "open";
    } else {
        res = "close";
    }
    return res;
}

// ADDRESS: FIRMWAREEXE 0x001c88ac
// SYMBOL: _ZN9AppClient11slotMqttMsgESs
void AppClient::slotMqttMsg(std::string msg)
{
    parseResponse(msg, "MQTT");
}

// ADDRESS: FIRMWAREEXE 0x001c89a0
// SYMBOL: _ZN9AppClient14slotHttpCmdMsgESs
void AppClient::slotHttpCmdMsg(std::string msg)
{
    parseResponse(msg, "HTTP");
}

struct UpdatePacket {
    int type;
    std::string path;
    std::string url;
    std::string md5;
};

class UpdateManager {
public:
    uint8_t pad[8];
    std::vector<UpdatePacket> m_packets; // +8
    int getFileMD5SUM(std::string &path, std::string &md5);
    int checkPacketDamage(std::string &path, std::string &expectedMd5);
    int checkAllPacketDamage();
};

// ADDRESS: FIRMWAREEXE 0x00156640
// SYMBOL: _ZN13UpdateManager17checkPacketDamageERSsS0_
int UpdateManager::checkPacketDamage(std::string &path, std::string &expectedMd5)
{
    int ret = access(path.c_str(), 0);
    if (ret != 0) {
        return ret;
    }
    std::string md5;
    getFileMD5SUM(path, md5);
    if (md5 != expectedMd5) {
        unlink(path.c_str());
        return -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00158ec8
// SYMBOL: _ZN13UpdateManager20checkAllPacketDamageEv
int UpdateManager::checkAllPacketDamage()
{
    std::vector<UpdatePacket>::iterator it = m_packets.begin();
    std::vector<UpdatePacket>::iterator end = m_packets.end();
    for (; it != end; ++it) {
        UpdatePacket item = *it;
        if (checkPacketDamage(item.path, item.md5) != 0) {
            unlink(item.path.c_str());
            return -1;
        }
    }
    return 0;
}

struct MemoryStruct {
    char *memory;
    size_t size;
    size_t pad;
};

class VideoNetwork {
public:
    long m_timeout;
    static size_t write_func(void *ptr, size_t size, size_t nmemb, void *userdata);
    int post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &out);
};

// ADDRESS: FIRMWAREEXE 0x0020fa80
// SYMBOL: _ZN12VideoNetwork4postERKSsRKSt6vectorISsSaISsEES1_RSs
int VideoNetwork::post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &out)
{
    MemoryStruct mem;
    mem.memory = 0;
    mem.size = 0;
    int ret = 0;
    CURL *curl = curl_easy_init();
    if (curl) {
        struct curl_slist *chunk = 0;
        for (std::vector<std::string>::const_iterator it = headers.begin(); it != headers.end(); ++it) {
            chunk = curl_slist_append(chunk, it->c_str());
        }
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        curl_easy_setopt(curl, 10002, url.c_str());
        if (chunk) {
            curl_easy_setopt(curl, 10023, chunk);
        }
        if (m_timeout > 0) {
            curl_easy_setopt(curl, 13, m_timeout);
        }
        curl_easy_setopt(curl, 20011, write_func);
        curl_easy_setopt(curl, 10015, body.c_str());
        curl_easy_setopt(curl, 60, static_cast<int64_t>(body.size()));
        curl_easy_setopt(curl, 10001, &mem);
        int res = curl_easy_perform(curl);
        if (res == 0) {
            if (mem.size == 0) {
                out = "";
            } else {
                mem.memory[mem.size] = '\0';
                out = mem.memory;
            }
        } else if (res == 27) {
            curl_global_cleanup();
            curl_global_init(3);
            out = "";
            ret = -1;
        } else {
            out = "";
            ret = -1;
        }
        if (mem.memory) {
            free(mem.memory);
        }
        if (chunk) {
            curl_slist_free_all(chunk);
        }
        curl_easy_cleanup(curl);
    } else {
        std::cout << "curl_easy_init failed" << std::endl;
    }
    return ret;
}

class DownLoadFile {
public:
    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    int postFormData(
        const std::string &key, const std::string &bucket, const std::string &acl,
        const std::string &alg, const std::string &cred, const std::string &date,
        const std::string &policy, const std::string &sig,
        std::string url, std::string filePath, char *outBuf);
};

// ADDRESS: FIRMWAREEXE 0x0016beb4
// SYMBOL: _ZN12DownLoadFile12postFormDataERKSsS1_S1_S1_S1_S1_S1_S1_SsSsPc
int DownLoadFile::postFormData(
    const std::string &key, const std::string &bucket, const std::string &acl,
    const std::string &alg, const std::string &cred, const std::string &date,
    const std::string &policy, const std::string &sig,
    std::string url, std::string filePath, char *outBuf)
{
    struct curl_httppost *post = 0;
    struct curl_httppost *last = 0;
    int ret = -1;
    CURL *curl = curl_easy_init();
    if (curl) {
        curl_formadd(&post, &last, 1, "key", 5, key.c_str(), 17);
        curl_formadd(&post, &last, 1, "bucket", 5, bucket.c_str(), 17);
        curl_formadd(&post, &last, 1, "acl", 5, acl.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Algorithm", 5, alg.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Credential", 5, cred.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Date", 5, date.c_str(), 17);
        curl_formadd(&post, &last, 1, "Policy", 5, policy.c_str(), 17);
        curl_formadd(&post, &last, 1, "X-Amz-Signature", 5, sig.c_str(), 17);
        curl_formadd(&post, &last, 1, "file", 10, filePath.c_str(), 14, "image/jpeg", 17);
        curl_easy_setopt(curl, 10002, url.c_str());
        curl_easy_setopt(curl, 10024, post);
        curl_easy_setopt(curl, 13, 20L);
        curl_easy_setopt(curl, 78, 5L);
        curl_easy_setopt(curl, 64, 0L);
        curl_easy_setopt(curl, 81, 0L);
        if (outBuf) {
            curl_easy_setopt(curl, 20011, write_func_buf);
            curl_easy_setopt(curl, 10001, outBuf);
        }
        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
        } else {
            if (res == 27) {
                curl_global_cleanup();
                curl_global_init(3);
            }
            ret = -1;
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

class NimManager {
public:
    uint8_t pad0[0x1c];
    std::string m_s1c; // +0x1c
    std::string m_s20; // +0x20
    uint8_t pad1[0x0c];
    bool m_b30;        // +0x30

    void nimP2PSendMessage(std::string msg, std::string target);
    void sendP2PDataMsg(std::string msg);
};

// ADDRESS: FIRMWAREEXE 0x00259fcc
// SYMBOL: _ZN10NimManager14sendP2PDataMsgESs
void NimManager::sendP2PDataMsg(std::string msg)
{
    m_b30 = false;
    nimP2PSendMessage(msg, m_s1c);
    m_b30 = true;
    nimP2PSendMessage(msg, m_s20);
}

class MqttManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    inline void sigMqttConnected() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
    inline void sigMqttDisconnected() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
    inline void sigMqttLoginFailed() { QMetaObject::activate(this, &staticMetaObject, 2, 0); }
    inline void sigLogouted() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
    inline void sigUpdateMsg() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
    void sigPrivateNoticeMsg(std::string a, std::string b, std::string c);
    void sigSystemNoticeMsg(std::string a, std::string b);
    inline void sigNimRecvMsg(const std::string &_t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 7, _a);
    }
    inline void sigMqttConnectLost() { QMetaObject::activate(this, &staticMetaObject, 8, 0); }
    void onReconnectedSuccess();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002686b8
// SYMBOL: _ZN11MqttManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MqttManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        MqttManager *_t = static_cast<MqttManager *>(_o);
        switch (_id) {
        case 0: _t->sigMqttConnected(); break;
        case 1: _t->sigMqttDisconnected(); break;
        case 2: _t->sigMqttLoginFailed(); break;
        case 3: _t->sigLogouted(); break;
        case 4: _t->sigUpdateMsg(); break;
        case 5: _t->sigPrivateNoticeMsg((*reinterpret_cast<std::string(*)>(_a[1])), (*reinterpret_cast<std::string(*)>(_a[2])), (*reinterpret_cast<std::string(*)>(_a[3]))); break;
        case 6: _t->sigSystemNoticeMsg((*reinterpret_cast<std::string(*)>(_a[1])), (*reinterpret_cast<std::string(*)>(_a[2]))); break;
        case 7: _t->sigNimRecvMsg((*reinterpret_cast<const std::string(*)>(_a[1]))); break;
        case 8: _t->sigMqttConnectLost(); break;
        case 9: _t->onReconnectedSuccess(); break;
        default: ;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x0026fee0
// SYMBOL: _ZN14HttpCmdManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void HttpCmdManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: {
            std::string t1 = (*reinterpret_cast<std::string *>(_a[1]));
            void *args[] = { 0, &t1 };
            QMetaObject::activate(_o, &staticMetaObject, 0, args);
            break;
        }
        default: ;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00270040
// SYMBOL: _ZN19GlobalDomainManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void GlobalDomainManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: {
            std::string t1 = (*reinterpret_cast<std::string *>(_a[1]));
            void *args[] = { 0, &t1 };
            QMetaObject::activate(_o, &staticMetaObject, 0, args);
            break;
        }
        case 1: QMetaObject::activate(_o, &staticMetaObject, 1, 0); break;
        default: ;
        }
    }
}
