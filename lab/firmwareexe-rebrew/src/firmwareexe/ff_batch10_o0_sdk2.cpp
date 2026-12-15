// TU layout (consolidated): ffupserver -O0 -std=gnu++11 cluster, bodies
// VA-sorted by original TU (firmwareExe): UpdateServerImpl.cpp subset
// 0x002cb548..0x002ce70c + checkUpdateForNewServer 0x002cba50 (contiguous
// UpdateServerImpl.o range interleaved with ffupserver.cpp /
// ff_batch8_o0_extra.cpp / ff_batch8_ffsdk2.cpp companions bound there -
// not moved, toml file bindings must not be hand-edited), then
// NetworkManager.cpp subset 0x002d2740..0x002d2c08 (get/post/download;
// ctor @0x2d2604 in ffupserver.cpp, write_func_common @0x2d2648 and
// write_func_download @0x2d26e4 companions in ff_batch8_ffsdk2.cpp /
// ff_batch8_cloud_upserver.cpp). All 11 rows share identical -O0 -std=gnu++11
// cflags (toml). Bodies unchanged; do not merge with -O2 Qt TUs.
// Interleaved UpdateServerImpl neighbours in 0x2cb548..0x2ce70c not
// held here (verified nm -S; canonical bodies in the sibling TUs
// above): D1/D2 @0x2cb870, setErrorCB @0x2cb930, checkUpdate(CheckParam)
// @0x2cb94c, checkUpdate(CheckParam,cb) @0x2cb9b0, errorOccured
// @0x2cdb64, parserPackageInfo @0x2cdb94, checkThreadFunc @0x2cde2c,
// downloadCB @0x2cdeb4, kernel/control/library/softwareDownloadCB
// @0x2cdee4..0x2cdf8c, downloadProgressCB @0x2cdfc4,
// checkDownloadResult @0x2ce4b4, download(3-arg) @0x2ce560,
// stopDownload @0x2ce630, downloadThreadFunc @0x2ce64c. Moving any
// of them here needs rebrew-functions.toml rebinding (outside scope);
// this TU deliberately stays an 11-row VA-sorted subset, not the
// whole original UpdateServerImpl.cpp TU.
// Re-verified 2026-12-14 (scoped consolidation lane): splitting the
// 8 UpdateServerImpl rows (@0x2cb548..0x2ce70c) from the 3
// NetworkManager rows (@0x2d2740..0x2d2c08) into class-owned
// update_server_impl.cpp / network_manager.cpp is blocked by the
// same .cpp rebind barrier as ff_batch9_moc10.cpp (`source rehome`
// without :NAME refuses C++ methods; with :NAME it rewrites
// name/symbol to unqualified forms and the anchor check then skips
// the rows; `source binding rebind` refuses .cpp replacements as
// outside discovery roots). All 11 rows share -O0 -std=gnu++11, so
// flags are compatible; the barrier is tooling, not layout. Keep
// this VA-sorted subset until the toml-owning lane rebinds.
// Re-probed 2026-12-15 (scoped lane): `source rehome` without
// :NAME refuses C++ methods in-place (current file), with short
// :NAME rewrites name/symbol unqualified and test skips the row
// (verified on moc_metacast 0x26d9c0, reverted); `binding rebind`
// refuses .cpp discovery roots. Flags remain compatible (-O0
// -std=gnu++11 all 11); barrier is tooling only. No VA moved.

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <functional>
#include <map>

extern "C" {
enum CURLcode {
    CURLE_OK = 0,
    CURLE_ABORTED_BY_CALLBACK = 42
};
struct curl_slist;
void *curl_easy_init();
int curl_easy_setopt(void *curl, int option, ...);
CURLcode curl_easy_perform(void *curl);
int curl_easy_getinfo(void *curl, int info, ...);
const char *curl_easy_strerror(CURLcode code);
void curl_easy_cleanup(void *curl);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *str);
void curl_slist_free_all(struct curl_slist *list);
}

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    class CZString {
    public:
        const char *cstr_;
        unsigned int storage_;
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    // Canonical Json::Value layout (jsoncpp.cpp / lib_batch7_jsoncpp.cpp
    // / lib_batch8_jsoncpp.cpp): value_ union 8B @+0x00, bits_
    // bitfield word @+0x08, comments_ @+0x0c, start_ @+0x10,
    // limit_ @+0x14; sizeof 0x18. Same 24B span the former
    // uint64_t m_pad[3] held, so -O0 bodies here are codegen-identical;
    // named so this TU reads identically to canonical TUs. map_/
    // comments_ typed to canonical ObjectValues*/CommentInfo*
    // (jsoncpp.cpp ValueHolder, ff_batch10_small.cpp) -- same 4B
    // slots, no access in this TU, no codegen change.
    union {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(int value);
    Value(unsigned int value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    bool isMember(const char *key) const;
    bool isObject() const;
    bool isArray() const;
    unsigned int size() const;
    int asInt() const;
    unsigned int asUInt() const;
    bool asBool() const;
    std::string asString() const;
};

// Stock _ZTVN4Json10FastWriterE @0x6168d8 OBJECT 20B .rodata:
// {0, _ZTIN4Json10FastWriterE @0x6169a0, D1 @0x1d3429, D0 @0x1d3495,
// write @0x2c312d} -- FastWriter : Writer (jsoncpp.cpp canonical
// spelling: virtual ~Writer()=0, virtual write()=0) with vptr +0x00,
// document_ string +0x04, bools +0x08/+0x09/+0x0a, sizeof 12B (was
// pad[3] with non-virtual dtor/write: same span, wrong vtable/type).
// Callers here use a concrete FastWriter, so GCC still emits direct
// C1/write/D1 calls (stock getCheckParamJson @0x2cd648: bl C1 @0x2cda70,
// bl write @0x2cda84, bl D1 @0x2cda90); vtable stays external (key
// function write() is defined in jsoncpp.cpp).
class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;              // +0x04 (vptr +0x00 from Writer)
    bool yamlCompatibilityEnabled_;     // +0x08
    bool dropNullPlaceholders_;         // +0x09
    bool omitEndingLineFeed_;           // +0x0a
    FastWriter();
    virtual ~FastWriter();
    std::string write(const Value &root);
};

class Reader {
public:
    // Canonical full Reader layout (jsoncpp.cpp / lib_batch7_jsoncpp.cpp
    // Reader ctor @0x2b6604: stack nodes_ @+0x00 (0x28), errors_ deque
    // @+0x28 (0x28), document_ string @+0x50, begin_/end_/current_/
    // lastValueBegin_ @+0x54..+0x60, lastValue_ @+0x64, comment_
    // @+0x68, features word @+0x6c, collectComments_ @+0x70; stock
    // sizeof 0x74). Typed here with the same 4B-word span the former
    // uint32_t m_pad[29] (0x74) held, so this TU's -O0 bodies keeping
    // only Reader()/parse() declarations are codegen-identical; the
    // layout now reads identically to the canonical TUs instead of
    // as an opaque pad. Members are private at the same offsets.
    struct Token {
        unsigned int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    Reader();
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
    bool good() const;

private:
    // stack/deque headers modelled as sized storage (libstdc++ 0x28
    // each on this target, as in lib_batch7_jsoncpp.cpp): naming the
    // storage keeps sizeof/offsets canonical without pulling
    // <stack>/<deque> element instantiation into this -O0 TU.
    uint8_t nodes_[0x28];              // +0x00 std::stack<Value*> (0x28)
    uint8_t errors_[0x28];             // +0x28 std::deque<ErrorInfo> (0x28)
    std::string document_;             // +0x50
    const char *begin_;                // +0x54
    const char *end_;                  // +0x58
    const char *current_;              // +0x5c
    const char *lastValueBegin_;       // +0x60
    Value *lastValue_;                 // +0x64
    std::string comment_;              // +0x68
    Features features_;                // +0x6c (4B)
    bool collectComments_;             // +0x70 (sizeof 0x74)
};
} // namespace Json

namespace ffupserver {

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
    int appId;      // +0x10 (sent as ?app_id= in download query)
    int platform;   // +0x14 (sent as &platform= in download query)
    time_t buildTime; // +0x18
};

struct CheckParam {
    std::string sn;                       // +0x00
    std::string vid;                      // +0x04
    std::string pid;                      // +0x08
    std::string name;                     // +0x0c
    std::string oemName;                  // +0x10
    PkgVersionInfo hardwareVersion;       // +0x14 (size 0x1c -> ends at 0x30)
    std::vector<PkgVersionInfo> versions; // +0x30 (size 0x0c -> ends at 0x3c)

    CheckParam();
    ~CheckParam();
    CheckParam &operator=(const CheckParam &other);
};

struct PkgDownloadInfo {
    PackageType type;   // +0x00
    std::string ver;    // +0x04 (feedback() "Version" arg)
    std::string url;    // +0x08 (NetworkManager::download url)
    std::string savePath; // +0x0c (NetworkManager::download savePath)

    PkgDownloadInfo(const PkgDownloadInfo &other);
    ~PkgDownloadInfo();
    PkgDownloadInfo &operator=(const PkgDownloadInfo &other);
};

struct DownloadParam {
    std::string vid;                   // +0x00 (feedback JSON "VID")
    std::string pid;                   // +0x04 (feedback JSON "PID")
    std::string sessionId;             // +0x08 ("SessionID=" cookie)
    std::vector<PkgDownloadInfo> pkgs; // +0x0c

    DownloadParam();
    ~DownloadParam();
    DownloadParam &operator=(const DownloadParam &other);
};

struct PackageInfo {
    PackageType type;              // +0x00
    int forceUpdate;               // +0x04 ("force_update" JSON)
    time_t buildTime;               // +0x08 (parserPackageInfo @0x2cdb94 reads
                                   // JSON "BuildTime" @0x6177e8, strptime
                                   // "%Y-%m-%d %H:%M:%S" @0x6177d4, then
                                   // str [r3,#8] @0x2cdc5e; zeroed with md5
                                   // at pkg construction)
    std::string ver;               // +0x0c (newVer.substr(1))
    std::string md5;               // +0x10 (getUpdateDownLoadUrl md5 out-param)
    std::string url;               // +0x14 (getUpdateDownLoadUrl result)
    std::string changelistZhCN;    // +0x18 ("changelist" detail language "zh-CN")
    std::string changelistEn;      // +0x1c ("changelist" detail language "en")

    PackageInfo();
    PackageInfo(const PackageInfo &other);
    PackageInfo(PackageInfo &&other);
    ~PackageInfo();
    PackageInfo &operator=(const PackageInfo &other);
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c

    PackageUpdateInfo();
    ~PackageUpdateInfo();
    PackageUpdateInfo &operator=(const PackageUpdateInfo &other);
};

struct RequestParam {
    int timeout;                               // +0x00
    bool isPut;                                // +0x04
    std::string cookie;                        // +0x08
    std::vector<std::string> headers;          // +0x0c
    int retry;                                 // +0x18
    int (*progressCb)(void *, double, double); // +0x1c
    void *progressData;                        // +0x20

    RequestParam();
    ~RequestParam();
};

struct ResponseResult {
    int code;
    std::string body;

    ResponseResult();
    ~ResponseResult();
};

struct MemoryStruct {
    char *memory;
    size_t size;
    size_t cap;
};

int progressCB(void *clientp, double dltotal, double dlnow, double ultotal, double ulnow);
int kernelDownloadCB(void *ctx, double dlTotal, double dlNow);
int controlDownloadCB(void *ctx, double dlTotal, double dlNow);
int libraryDownloadCB(void *ctx, double dlTotal, double dlNow);
int softwareDownloadCB(void *ctx, double dlTotal, double dlNow);

class NetworkManager {
public:
    // Layout is also the ffupserver::progressCB context (this is passed
    // as curl userdata 10057): progressCB @0x002d2fb8 reads +0x08
    // (lastNow), +0x14 (cb), +0x18 (ctx); ctor @0x002d2604 zeroes
    // +0x00/+0x08, sets +0x10 = 1, zeroes +0x14/+0x18 (ffupserver.cpp).
    double m_resumeFrom;                         // +0x00 (download(): (double)pos, curl resume 30116)
    double m_lastNow;                            // +0x08 (progressCB lastNow)
    int m_field10;                               // +0x10 (ctor @0x2d2604 str #1 [r3,#0x10]
                                   // @0x2d262c; progressCB reads +0x08/+0x14/+0x18
                                   // only — name not evidenced (ffupserver.cpp
                                   // canonical spelling, keep m_field10)
    int (*m_progressCb)(void *, double, double); // +0x14
    void *m_progressCtx;                         // +0x18

    NetworkManager();
    int get(const std::string &url, const RequestParam &param, ResponseResult &result);
    int post(const std::string &url, const std::string &data, const RequestParam &param, ResponseResult &result);
    int download(const std::string &url, const std::string &savePath, const RequestParam &param, ResponseResult &result);
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *stream);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *stream);
};

class UpdateServerImpl {
public:
    int m_timeout;                                                           // +0x00
    std::string m_serverUrl;                                                 // +0x04
    std::vector<std::string> m_serverUrls;                                   // +0x08
    std::function<void(int, const std::string &)> m_errorCb;                 // +0x14
    CheckParam m_checkParam;                                                 // +0x24
    pthread_mutex_t m_checkMutex;                                            // +0x60
    pthread_t m_checkThread;                                                 // +0x78
    std::function<void(const PackageUpdateInfo &)> m_checkCb;                // +0x7c
    DownloadParam m_downloadParam;                                           // +0x8c
    std::function<void(int, const std::string &)> m_downloadCb;              // +0xa4
    std::function<void(PackageType, double, double)> m_downloadProgressCb;   // +0xb4
    pthread_mutex_t m_downloadMutex;                                         // +0xc4
    pthread_t m_downloadThread;                                              // +0xdc
    bool m_stopDownload;                                                     // +0xe0
    bool m_checking;                                                          // +0xe1
    bool m_isTestServer;                                                     // +0xe2
    pthread_attr_t m_threadAttr;                                             // +0xe4

    // .bss 0x6a2cc8, 12 B OBJECT GLOBAL (_ZN10ffupserver16UpdateServerImpl11httpHeadersE,
    // sec 26 .bss): static vector<string> (old-ABI 3 words), populated
    // by UpdateServerImpl ctor. Sole definition is below this class;
    // sibling TUs (ff_batch8_cloud_upserver.cpp/ff_batch8_ffsdk2.cpp)
    // declare-only -- do not add a second definition (duplicate symbol).
    static std::vector<std::string> httpHeaders;

    UpdateServerImpl(int timeout, bool isTestServer);
    int checkUpdate(PackageUpdateInfo &info);
    int checkUpdateForNewServer(PackageUpdateInfo &info);
    int checkUpdate(PackageUpdateInfo &info, unsigned long &costTime, const std::string &serverUrl, const std::string &json);
    std::string getCheckParamJson(const CheckParam &param) const;
    std::string getUpdateDownLoadUrl(std::string appId, std::string platform, std::string version,
                                     std::string hwVersion, std::string entityId, std::string &md5);
    int download(const DownloadParam &param, const std::function<void(PackageType, double, double)> &cb);
    int checkDownloadResult(int ret, const std::string &url, const ResponseResult &result);
    void feedback(PackageType type, const std::string &ver, int status, const std::string &sessionId);
    void errorOccured(int code, const std::string &msg);
    bool parserPackageInfo(PackageInfo &info, const Json::Value &val);
    static bool isResponseCodeSuccess(int code);
};

std::vector<std::string> UpdateServerImpl::httpHeaders;

// ----- UpdateServerImpl.cpp (0x002cb548-0x002ce70c) -----
// ADDRESS: FIRMWAREEXE 0x002cb548
// SYMBOL: _ZN10ffupserver16UpdateServerImplC2Eib
ffupserver::UpdateServerImpl::UpdateServerImpl(int timeout, bool isTestServer)
    : m_timeout(timeout),
      m_checkThread(0),
      m_downloadThread(0),
      m_stopDownload(false),
      m_checking(false),
      m_isTestServer(isTestServer)
{
    if (isTestServer) {
        m_serverUrls.push_back("https://update.flash3dcloud.com:32445");
    } else {
        m_serverUrls.push_back("https://update.sz3dp.com:10443");
        m_serverUrls.push_back("https://update.cn.sz3dp.com:10443");
    }
    UpdateServerImpl::httpHeaders.push_back("Content-Type: application/json");
    UpdateServerImpl::httpHeaders.push_back("Connection: keep-alive");

    pthread_mutex_init(&m_checkMutex, 0);
    pthread_mutex_init(&m_downloadMutex, 0);
    pthread_attr_init(&m_threadAttr);
    if (pthread_attr_setstacksize(&m_threadAttr, 0x100000) != 0) {
        fprintf(stderr, "pthread_attr_setstacksize fail\n");
    }
}

// ADDRESS: FIRMWAREEXE 0x002cba50
// SYMBOL: _ZN10ffupserver16UpdateServerImpl23checkUpdateForNewServerERNS_17PackageUpdateInfoE
int ffupserver::UpdateServerImpl::checkUpdateForNewServer(PackageUpdateInfo &info)
{
    info.code = 0;
    info.msg.clear();
    info.sessionId.clear();
    info.pkgs.clear();

    if (m_checkParam.vid.empty() || m_checkParam.pid.empty() || m_checkParam.versions.empty()) {
        info.code = -1;
        info.msg = "invalid params(vid|pid|packageVersions)";
        fprintf(stderr, "checkUpdate invalid param\n");
        return -1;
    }

    info.pkgs.clear();
    info.code = -1;
    info.sessionId = "";
    info.msg = "";

    RequestParam reqParam;
    reqParam.timeout = m_timeout;
    reqParam.headers.clear();
    reqParam.cookie = "";

    ResponseResult result;
    unsigned long costTime = 0;

    for (auto &pkgVer : m_checkParam.versions) {
        char verBuf[32];
        snprintf(verBuf, sizeof(verBuf), "%d.%d.%d", pkgVer.major, pkgVer.minor, pkgVer.patch);
        std::string verStr(verBuf);

        char appIdBuf[32];
        snprintf(appIdBuf, sizeof(appIdBuf), "%d", pkgVer.appId);
        std::string appIdStr(appIdBuf);

        char platBuf[32];
        snprintf(platBuf, sizeof(platBuf), "%d", pkgVer.platform);
        std::string platStr(platBuf);

        char hwBuf[32];
        snprintf(hwBuf, sizeof(hwBuf), "%d.%d.%d",
                 m_checkParam.hardwareVersion.major,
                 m_checkParam.hardwareVersion.minor,
                 m_checkParam.hardwareVersion.patch);

        std::string query = "?app_id=" + appIdStr + "&platform=" + platStr + "&version=" + verStr +
                            "&entity_id=" + m_checkParam.sn + "&hardware_version=" + std::string(hwBuf);

        struct timeval startTime;
        struct timeval endTime;
        gettimeofday(&startTime, 0);

        int ret = NetworkManager().get(m_serverUrl + query, reqParam, result);
        if (ret != 0) {
            fprintf(stderr, "post check date to url(%s) error, %d, response data, (%s)\n",
                    m_serverUrl.c_str(), ret, result.body.c_str());
            errorOccured(ret, "post check data error");
            info.code = -1;
            break;
        } else {
            Json::Reader reader;
            Json::Value root;
            if (!reader.parse(result.body, root, false)) {
                fprintf(stderr, "json parse error");
                info.code = -1;
                break;
            }

            int code = root["code"].asInt();
            info.msg = root["message"].asString();
            if (!isResponseCodeSuccess(code)) {
                if (info.msg.empty()) {
                    errorOccured(code, "unknown error");
                } else {
                    errorOccured(code, info.msg);
                }
                result.code = code;
                info.code = code;
            } else if (root["data"].isObject() && root["data"]["list"].isArray()) {
                Json::Value list = root["data"]["list"];
                PackageInfo pkg;
                pkg.md5 = "";
                pkg.buildTime = 0;
                pkg.changelistZhCN = "";
                pkg.changelistEn = "";
                pkg.type = pkgVer.type;
                if (list.size() != 0) {
                    Json::Value item = list[0];
                    if (item["detail"].isArray()) {
                        Json::Value details = item["detail"];
                        for (int i = 0; i < details.size(); ++i) {
                            Json::Value detail = details[i];
                            std::string lang = detail["language"].asString();
                            if (lang == "zh-CN") {
                                pkg.changelistZhCN = detail["changelist"].asString();
                            } else if (lang == "en") {
                                pkg.changelistEn = detail["changelist"].asString();
                            }
                        }
                    }
                    pkg.forceUpdate = item["force_update"].asInt();
                    std::string newVer = item["version"].asString();
                    pkg.ver = newVer.substr(1);
                    pkg.url = getUpdateDownLoadUrl(appIdStr, platStr, newVer, hwBuf, m_checkParam.sn, pkg.md5);
                    if (!pkg.url.empty() && !pkg.md5.empty()) {
                        info.pkgs.push_back(pkg);
                        info.code = 0;
                    }
                }
            }
        }

        gettimeofday(&endTime, 0);
        costTime = (endTime.tv_sec - startTime.tv_sec) * 1000 + (endTime.tv_usec - startTime.tv_usec) / 1000;
    }

    return info.code;
}

// ADDRESS: FIRMWAREEXE 0x002cc7ac
// SYMBOL: _ZN10ffupserver16UpdateServerImpl20getUpdateDownLoadUrlESsSsSsSsSsRSs
std::string ffupserver::UpdateServerImpl::getUpdateDownLoadUrl(std::string appId, std::string platform, std::string version,
                                                   std::string hwVersion, std::string entityId, std::string &md5)
{
    std::string url = "https://update.voxelshare.com/api/updates/v2/download_url";
    if (m_isTestServer) {
        url = "https://update.flash3dcloud.com:32445/api/updates/v2/download_url";
    }
    std::string query = "?app_id=" + appId + "&platform=" + platform + "&version=" + version +
                        "&entity_id=" + entityId + "&hardware_version=" + hwVersion + "&newVersion=1";

    RequestParam reqParam;
    reqParam.timeout = m_timeout;
    reqParam.headers.clear();
    reqParam.cookie = "";

    ResponseResult result;
    std::string retUrl;
    retUrl.clear();

    int ret = NetworkManager().get(url + query, reqParam, result);
    if (ret != 0) {
        fprintf(stderr, "get getUpdateDownLoadUrl to url(%s) error, %d, response data, (%s)\n",
                m_serverUrl.c_str(), ret, result.body.c_str());
        errorOccured(ret, "getUpdateDownLoadUrl error");
    } else {
        Json::Reader reader;
        Json::Value root;
        if (!reader.parse(result.body, root, false)) {
            fprintf(stderr, "json parse error");
        } else {
            int code = root["code"].asInt();
            result.code = code;
            if (!isResponseCodeSuccess(code)) {
                std::string msg = root["message"].asString();
                if (msg.empty()) {
                    errorOccured(code, "unknown error");
                } else {
                    errorOccured(code, msg);
                }
            } else if (root["data"].isObject() && root["data"]["list"].isArray()) {
                Json::Value list = root["data"]["list"];
                md5 = "";
                for (int i = 0; i < list.size(); ++i) {
                    Json::Value item = list[i];
                    retUrl = item["url"].asString();
                    md5 = item["md5"].asString();
                }
            }
        }
    }

    return retUrl;
}

// ADDRESS: FIRMWAREEXE 0x002cce8c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11checkUpdateERNS_17PackageUpdateInfoE
int ffupserver::UpdateServerImpl::checkUpdate(PackageUpdateInfo &info)
{
    info.code = 0;
    info.msg.clear();
    info.sessionId.clear();
    info.pkgs.clear();

    if (m_checkParam.vid.empty() || m_checkParam.pid.empty() || m_checkParam.versions.empty()) {
        info.code = -1;
        info.msg = "invalid params(vid|pid|packageVersions)";
        fprintf(stderr, "checkUpdate invalid param\n");
        return -1;
    }

    info.pkgs.clear();
    info.code = -1;
    info.sessionId = "";
    info.msg = "";

    std::string json = getCheckParamJson(m_checkParam);
    std::string bestUrl;
    unsigned long minTime = (unsigned long)-1;
    unsigned long costTime;
    PackageUpdateInfo tmpInfo;

    for (size_t i = 0; i < m_serverUrls.size(); ++i) {
        std::string url = m_serverUrls[i];
        checkUpdate(tmpInfo, costTime, m_serverUrls[i], json);
        if (i == 0) {
            if (tmpInfo.code == 0) {
                minTime = costTime;
                bestUrl = url;
            }
            info = tmpInfo;
        } else {
            if (tmpInfo.code == 0) {
                if (info.pkgs.empty() || (costTime < minTime && !tmpInfo.pkgs.empty())) {
                    minTime = costTime;
                    info = tmpInfo;
                    bestUrl = url;
                }
                info.code = 0;
            }
        }
    }

    m_serverUrl = bestUrl;
    return info.code;
}

// ADDRESS: FIRMWAREEXE 0x002cd104
// SYMBOL: _ZN10ffupserver16UpdateServerImpl11checkUpdateERNS_17PackageUpdateInfoERmRKSsS5_
int ffupserver::UpdateServerImpl::checkUpdate(PackageUpdateInfo &info, unsigned long &costTime, const std::string &serverUrl, const std::string &json)
{
    int ret = 0;
    std::string url = serverUrl + "/update";

    info.code = 0;
    info.pkgs.clear();
    info.sessionId = "";
    info.msg = "";

    struct timeval startTime;
    gettimeofday(&startTime, 0);

    RequestParam reqParam;
    reqParam.timeout = m_timeout;
    reqParam.headers = UpdateServerImpl::httpHeaders;

    ResponseResult result;
    ret = NetworkManager().post(url, json, reqParam, result);
    if (ret != 0) {
        fprintf(stderr, "post check date to url(%s) error, %d, response data, (%s)\n",
                serverUrl.c_str(), ret, result.body.c_str());
        errorOccured(ret, "post check data error");
        info.code = -1;
    } else {
        Json::Reader reader;
        Json::Value root;
        if (!reader.parse(result.body, root, false)) {
            fprintf(stderr, "json parse error");
            info.code = -1;
        } else {
            int code = root["ErrorCode"].asInt();
            if (!isResponseCodeSuccess(code)) {
                std::string msg = root["Message"].asString();
                if (msg.empty()) {
                    errorOccured(code, "unknown error");
                } else {
                    errorOccured(code, msg);
                }
                info.code = code;
            } else {
                info.code = 0;
                PackageInfo pkg;
                info.sessionId = root["SessionID"].asString();
                if (parserPackageInfo(pkg, root["KernelPackage"])) {
                    pkg.type = PKG_KERNEL;
                    info.pkgs.push_back(pkg);
                }
                if (parserPackageInfo(pkg, root["ControlPackage"])) {
                    pkg.type = PKG_CONTROL;
                    info.pkgs.push_back(pkg);
                }
                if (parserPackageInfo(pkg, root["LibraryPackage"])) {
                    pkg.type = PKG_LIBRARY;
                    info.pkgs.push_back(pkg);
                }
                if (parserPackageInfo(pkg, root["SoftwarePackage"])) {
                    pkg.type = PKG_SOFTWARE;
                    info.pkgs.push_back(pkg);
                }
            }
        }
    }

    struct timeval endTime;
    gettimeofday(&endTime, 0);
    costTime = (endTime.tv_sec - startTime.tv_sec) * 1000 + (endTime.tv_usec - startTime.tv_usec) / 1000;
    return info.code;
}

// ADDRESS: FIRMWAREEXE 0x002cd648
// SYMBOL: _ZNK10ffupserver16UpdateServerImpl17getCheckParamJsonERKNS_10CheckParamE
std::string ffupserver::UpdateServerImpl::getCheckParamJson(const CheckParam &param) const
{
    Json::Value root;
    root["SN"] = param.sn;
    root["VID"] = param.vid.c_str();
    root["PID"] = param.pid;
    root["Name"] = param.name;
    root["OEMName"] = param.oemName;

    Json::Value hwVer;
    char buf[32];
    snprintf(buf, sizeof(buf), "%d.%d.%d",
             param.hardwareVersion.major,
             param.hardwareVersion.minor,
             param.hardwareVersion.patch);
    hwVer["Version"] = buf;
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", gmtime(&param.hardwareVersion.buildTime));
    hwVer["BuildTime"] = buf;
    root["HardwareVersion"] = hwVer;

    for (const auto &pkg : param.versions) {
        char pkgBuf[32];
        snprintf(pkgBuf, sizeof(pkgBuf), "%d.%d.%d", pkg.major, pkg.minor, pkg.patch);
        Json::Value pkgVer;
        pkgVer["Version"] = pkgBuf;
        strftime(pkgBuf, sizeof(pkgBuf), "%Y-%m-%d %H:%M:%S", gmtime(&pkg.buildTime));
        pkgVer["BuildTime"] = pkgBuf;

        if (pkg.type == PKG_KERNEL) {
            root["KernelVersion"] = pkgVer;
        } else if (pkg.type == PKG_CONTROL) {
            root["ControlVersion"] = pkgVer;
        } else if (pkg.type == PKG_LIBRARY) {
            root["LibraryVersion"] = pkgVer;
        } else if (pkg.type == PKG_SOFTWARE) {
            root["SoftwareVersion"] = pkgVer;
        }
    }

    Json::FastWriter writer;
    return writer.write(root);
}

// ADDRESS: FIRMWAREEXE 0x002ce014
// SYMBOL: _ZN10ffupserver16UpdateServerImpl8downloadERKNS_13DownloadParamERKSt8functionIFvNS_11PackageTypeEddEE
int ffupserver::UpdateServerImpl::download(const DownloadParam &param, const std::function<void(PackageType, double, double)> &cb)
{
    RequestParam reqParam;
    if (m_checking) {
        if (param.vid.empty() || param.pid.empty() || param.pkgs.empty()) {
            fprintf(stderr, "invaid param\n");
            return -1;
        }
        reqParam.timeout = 300;
        reqParam.retry = 100;
        reqParam.headers.clear();
        reqParam.cookie = "";
    } else {
        if (param.vid.empty() || param.pid.empty() || param.pkgs.empty() || param.sessionId.empty()) {
            fprintf(stderr, "invaid param\n");
            return -1;
        }
        reqParam.timeout = 60;
        reqParam.retry = 50;
        reqParam.headers = UpdateServerImpl::httpHeaders;
        if (!param.sessionId.empty()) {
            reqParam.cookie = "SessionID=" + param.sessionId;
        }
    }

    int ret = 0;
    m_downloadParam = param;
    m_downloadProgressCb = cb;
    reqParam.progressData = this;

    ResponseResult result;
    for (auto pkg : param.pkgs) {
        if (pkg.type == PKG_KERNEL) {
            reqParam.progressCb = kernelDownloadCB;
            ret = NetworkManager().download(pkg.url, pkg.savePath, reqParam, result);
            ret = checkDownloadResult(ret, pkg.url, result);
            if (!m_checking) {
                feedback(PKG_KERNEL, pkg.ver, ret, param.sessionId);
            }
        } else if (pkg.type == PKG_CONTROL) {
            reqParam.progressCb = controlDownloadCB;
            ret = NetworkManager().download(pkg.url, pkg.savePath, reqParam, result);
            ret = checkDownloadResult(ret, pkg.url, result);
            if (!m_checking) {
                feedback(PKG_CONTROL, pkg.ver, ret, param.sessionId);
            }
        } else if (pkg.type == PKG_LIBRARY) {
            reqParam.progressCb = libraryDownloadCB;
            ret = NetworkManager().download(pkg.url, pkg.savePath, reqParam, result);
            ret = checkDownloadResult(ret, pkg.url, result);
            if (!m_checking) {
                feedback(PKG_LIBRARY, pkg.ver, ret, param.sessionId);
            }
        } else if (pkg.type == PKG_SOFTWARE) {
            reqParam.progressCb = softwareDownloadCB;
            ret = NetworkManager().download(pkg.url, pkg.savePath, reqParam, result);
            ret = checkDownloadResult(ret, pkg.url, result);
            if (!m_checking) {
                feedback(PKG_SOFTWARE, pkg.ver, ret, param.sessionId);
            }
        }
        if (ret != 0) {
            break;
        }
    }

    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002ce70c
// SYMBOL: _ZN10ffupserver16UpdateServerImpl8feedbackENS_11PackageTypeERKSsiS3_
void ffupserver::UpdateServerImpl::feedback(PackageType type, const std::string &ver, int status, const std::string &sessionId)
{
    Json::Value root;
    root["VID"] = m_downloadParam.vid;
    root["PID"] = m_downloadParam.pid;
    root["Type"] = static_cast<int>(type);
    root["Version"] = ver;
    root["ClientSN"] = m_checkParam.sn;
    root["ClientName"] = m_checkParam.name;
    root["ClientOEM"] = m_checkParam.oemName;

    for (auto pkg : m_checkParam.versions) {
        if (pkg.type == type) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%d.%d.%d", pkg.major, pkg.minor, pkg.patch);
            root["ClientVersion"] = buf;
            strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", gmtime(&pkg.buildTime));
            root["ClientBuildTime"] = buf;
            break;
        }
    }

    char hwBuf[32];
    snprintf(hwBuf, sizeof(hwBuf), "%d.%d.%d",
             m_checkParam.hardwareVersion.major,
             m_checkParam.hardwareVersion.minor,
             m_checkParam.hardwareVersion.patch);
    root["ClientHardware"] = hwBuf;
    root["Result"] = status;

    Json::FastWriter writer;
    std::string json = writer.write(root);

    std::string url = m_serverUrl + "/download/feedback";
    RequestParam reqParam;
    reqParam.timeout = m_timeout;
    reqParam.headers = UpdateServerImpl::httpHeaders;
    if (!sessionId.empty()) {
        reqParam.cookie = "SessionID=" + sessionId;
    }

    ResponseResult result;
    int ret = NetworkManager().post(url, json, reqParam, result);
    if (ret != 0) {
        fprintf(stderr, "%s: post download feedback date error, %d\n", __func__, ret);
        errorOccured(ret, "post download feedfack data error");
        ret = -1;
    } else {
        Json::Reader reader;
        Json::Value rspRoot;
        if (!reader.parse(result.body, rspRoot, false)) {
            fprintf(stderr, "%s: json parse error", __func__);
        } else {
            int code = rspRoot["ErrorCode"].asInt();
            if (!isResponseCodeSuccess(code)) {
                fprintf(stderr, "%s: post feedback error, %d\n", __func__, code);
                std::string msg = rspRoot["Message"].asString();
                if (msg.empty()) {
                    errorOccured(code, "feedback unknown error");
                } else {
                    errorOccured(code, msg);
                }
                ret = code;
            }
        }
    }
}


// ----- NetworkManager.cpp (0x002d2740-0x002d2c08) -----
// ADDRESS: FIRMWAREEXE 0x002d2740
// SYMBOL: _ZN10ffupserver14NetworkManager3getERKSsRKNS_12RequestParamERNS_14ResponseResultE
int ffupserver::NetworkManager::get(const std::string &url, const RequestParam &param, ResponseResult &result)
{
    int ret = 0;
    MemoryStruct chunk;
    chunk.memory = 0;
    chunk.size = 0;

    result.code = 200;
    result.body = "";

    void *curl = curl_easy_init();
    if (!curl) {
        printf("curl_easy_init fail\n");
        return -1;
    }

    curl_easy_setopt(curl, 10002, url.c_str());
    if (param.timeout > 0) {
        curl_easy_setopt(curl, 13, param.timeout);
    }
    if (!param.cookie.empty()) {
        curl_easy_setopt(curl, 10022, param.cookie.c_str());
    }

    curl_slist *headers = 0;
    for (size_t i = 0; i < param.headers.size(); ++i) {
        if (!param.headers.empty()) {
            headers = curl_slist_append(headers, param.headers[i].c_str());
        }
    }
    if (headers) {
        curl_easy_setopt(curl, 10023, headers);
    }

    if (param.progressCb) {
        curl_easy_setopt(curl, 43, 0);
        curl_easy_setopt(curl, 20056, param.progressCb);
        curl_easy_setopt(curl, 10057, param.progressData);
    }

    curl_easy_setopt(curl, 64, 0);
    curl_easy_setopt(curl, 81, 0);
    curl_easy_setopt(curl, 80, 1);
    curl_easy_setopt(curl, 20011, write_func_common);
    curl_easy_setopt(curl, 10001, &chunk);

    CURLcode res = curl_easy_perform(curl);
    if (res == CURLE_OK) {
        if (chunk.memory) {
            chunk.memory[chunk.size] = '\0';
        }
        result.body = chunk.memory;
        ret = 0;
        if (curl_easy_getinfo(curl, 0x200002, &result.code) != 0) {
            result.code = 200;
        }
    } else {
        ret = -1;
        result.body = curl_easy_strerror(res);
    }

    if (chunk.memory) {
        free(chunk.memory);
    }
    if (headers) {
        curl_slist_free_all(headers);
    }
    if (curl) {
        curl_easy_cleanup(curl);
    }

    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002d2978
// SYMBOL: _ZN10ffupserver14NetworkManager4postERKSsS2_RKNS_12RequestParamERNS_14ResponseResultE
int ffupserver::NetworkManager::post(const std::string &url, const std::string &data, const RequestParam &param, ResponseResult &result)
{
    int ret = 0;
    MemoryStruct chunk;
    chunk.memory = 0;
    chunk.size = 0;

    result.code = 200;
    result.body = "";

    void *curl = curl_easy_init();
    if (!curl) {
        printf("curl_easy_init failed\n");
        return -1;
    }

    curl_easy_setopt(curl, 10002, url.c_str());
    curl_easy_setopt(curl, 64, 0);
    curl_easy_setopt(curl, 81, 0);

    curl_slist *headers = 0;
    for (size_t i = 0; i < param.headers.size(); ++i) {
        if (!param.headers[i].empty()) {
            headers = curl_slist_append(headers, param.headers[i].c_str());
        }
    }
    if (headers) {
        curl_easy_setopt(curl, 10023, headers);
    }

    if (param.timeout > 0) {
        curl_easy_setopt(curl, 13, param.timeout);
    }

    if (param.progressCb) {
        curl_easy_setopt(curl, 43, 0);
        curl_easy_setopt(curl, 20056, progressCB);
        curl_easy_setopt(curl, 10057, this);
    }

    if (param.isPut) {
        curl_easy_setopt(curl, 10036, "PUT");
    }

    curl_easy_setopt(curl, 20011, write_func_common);
    curl_easy_setopt(curl, 10001, &chunk);
    curl_easy_setopt(curl, 10015, data.c_str());
    curl_easy_setopt(curl, 60, static_cast<uint64_t>(data.size()));

    if (!param.cookie.empty()) {
        curl_easy_setopt(curl, 10022, param.cookie.c_str());
    }

    CURLcode res = curl_easy_perform(curl);
    if (res == CURLE_OK && chunk.memory != 0) {
        if (chunk.memory) {
            chunk.memory[chunk.size] = '\0';
        }
        result.body = chunk.memory;
        ret = 0;
        if (curl_easy_getinfo(curl, 0x200002, &result.code) != 0) {
            result.code = 200;
        }
    } else {
        printf("post failed: %d\n", res);
        ret = -1;
        result.body = curl_easy_strerror(res);
    }

    if (chunk.memory) {
        free(chunk.memory);
    }
    if (headers) {
        curl_slist_free_all(headers);
    }
    if (curl) {
        curl_easy_cleanup(curl);
    }

    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002d2c08
// SYMBOL: _ZN10ffupserver14NetworkManager8downloadERKSsS2_RKNS_12RequestParamERNS_14ResponseResultE
int ffupserver::NetworkManager::download(const std::string &url, const std::string &savePath, const RequestParam &param, ResponseResult &result)
{
    int ret = 0;
    void *curl = 0;
    FILE *fp = 0;
    std::string tmpPath = savePath + ".part";
    curl_slist *headers = 0;

    result.code = 200;
    result.body = "";

    int retry = param.retry;
    if (retry <= 1) {
        retry = 1;
    }

    fp = fopen(tmpPath.c_str(), "ab");
    if (!fp) {
        printf("fopen file (%s) fail\n", tmpPath.c_str());
        ret = -1;
    } else {
        for (size_t i = 0; i < param.headers.size(); ++i) {
            if (!param.headers.empty()) {
                headers = curl_slist_append(headers, param.headers[i].c_str());
            }
        }

        m_resumeFrom = 0;
        m_lastNow = 0;
        m_progressCb = param.progressCb;
        m_progressCtx = param.progressData;

        for (int i = 0; i < retry; ++i) {
            int64_t pos = ftell(fp);
            if (pos < 0) {
                printf("ftell error\n");
                ret = -1;
                break;
            }
            curl = curl_easy_init();
            if (!curl) {
                printf("crul_easy_init fail\n");
                ret = -1;
                break;
            }

            curl_easy_setopt(curl, 10002, url.c_str());
            if (param.timeout > 0) {
                curl_easy_setopt(curl, 13, param.timeout);
            }
            if (headers) {
                curl_easy_setopt(curl, 10023, headers);
            }
            if (!param.cookie.empty()) {
                curl_easy_setopt(curl, 10022, param.cookie.c_str());
            }
            if (param.progressCb) {
                curl_easy_setopt(curl, 43, 0);
                curl_easy_setopt(curl, 20056, progressCB);
                curl_easy_setopt(curl, 10057, this);
            }
            curl_easy_setopt(curl, 64, 0);
            curl_easy_setopt(curl, 81, 0);
            curl_easy_setopt(curl, 20011, write_func_download);
            curl_easy_setopt(curl, 10001, fp);
            curl_easy_setopt(curl, 30116, pos);

            m_resumeFrom = static_cast<double>(pos);

            CURLcode res = curl_easy_perform(curl);
            if (res == CURLE_OK) {
                ret = 0;
                if (curl_easy_getinfo(curl, 0x200002, &result.code) != 0) {
                    result.code = 200;
                }
                break;
            } else if (res == CURLE_ABORTED_BY_CALLBACK) {
                ret = 1;
                result.body = "download aborted by callback";
                printf("download aborted by callback\n");
                break;
            } else {
                ret = -1;
                result.body = curl_easy_strerror(res);
                printf("download failed: %d, will try again\n", res);
                if (i < retry) {
                    usleep(500);
                    continue;
                }
            }
        }
    }

    if (fp) {
        fclose(fp);
    }
    if (headers) {
        curl_slist_free_all(headers);
    }
    if (curl) {
        curl_easy_cleanup(curl);
    }

    if (ret == 0) {
        unlink(savePath.c_str());
        rename(tmpPath.c_str(), savePath.c_str());
    } else {
        unlink(tmpPath.c_str());
    }

    return ret;
}

} // namespace ffupserver
