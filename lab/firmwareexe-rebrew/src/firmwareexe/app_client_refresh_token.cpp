#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <deque>
#include <new>
#include <string>
#include <vector>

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
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(unsigned long long value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer();
};

class FastWriter : public Writer {
public:
    FastWriter();
    std::string write(const Value &root);
private:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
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
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
} // namespace Json

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo() {}
    AppRegInfo(const AppRegInfo &other);
    ~AppRegInfo();
};

class Config {
public:
    std::string getExtruderTypeInfo();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
unsigned long long getDeviceCapability();

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
    uint8_t pad08[0x3f4 - sizeof(QObject)];
    AppNetworkManager *m_netMgr;

public:
    void getAppRegInfo(AppRegInfo &info);
    int setAppRegInfo(AppRegInfo &info);
    std::string getBaseUrl();
    int refreshAuthToken();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_rat() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001bcccc
// SYMBOL: _ZN9AppClient16refreshAuthTokenEv
int AppClient::refreshAuthToken()
{
    AppRegInfo info;
    getAppRegInfo(info);
    if (info.s08.empty() || info.s0c.empty() || info.s10.empty() ||
        info.s30.empty() || info.s18.empty()) {
        qDebug() << __func__ << 846 << "invalid printer info";
        return -1;
    }

    Json::Value root;
    root["printerName"] = info.s04;
    root["vid"] = info.s08;
    root["pid"] = info.s0c;
    root["sn"] = info.s10;
    root["mac"] = info.s14;
    root["printerType"] = info.s18;
    root["measure"] = info.s1c;
    root["version"] = info.s30;
    root["nozzleModel"] = getConfigFile()->configFile()->getExtruderTypeInfo();
    root["capability"] = getDeviceCapability();

    Json::FastWriter writer;
    const std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string response;
    const std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/register";
    const int postRet = m_netMgr->post(url, headers, body, response);
    if (postRet != 0 || response.empty() ||
        QString::fromStdString(response).indexOf("page not found") != -1) {
        qWarning() << __func__ << 872 << "refresh token network error, ret=" << postRet;
        return -1;
    }

    Json::Reader reader;
    Json::Value rsp;
    if (!reader.parse(response, rsp, true)) {
        qWarning() << __func__ << 879 << "refresh token rsp not json";
        return -1;
    }

    if (rsp.isMember("code") && rsp["code"].isInt() && __builtin_expect(rsp["code"].asInt() != 0, 1)) {
        qWarning() << __func__ << 883 << "refresh token failed, code=" << rsp["code"].asInt();
        return -1;
    }

    if (!rsp.isMember("data") || !rsp["data"].isObject()) {
        qWarning() << __func__ << 887 << "refresh token rsp has no data";
        return -1;
    }

    Json::Value data = rsp["data"];
    if (!data.isMember("authToken") || !data["authToken"].isString() ||
        data["authToken"].asString().empty()) {
        qWarning() << __func__ << 893 << "refresh token rsp has no valid authToken";
        return -1;
    }

    AppRegInfo updated;
    getAppRegInfo(updated);
    updated.s34 = data["authToken"].asString();
    setAppRegInfo(updated);
    qDebug() << __func__ << 902 << "auth token refreshed";
    return 0;
}

// Keep std::vector<std::string>::emplace_back out-of-line.
static void __attribute__((used)) _ctx_emplace_back(std::vector<std::string> &v, const char *s)
{
    v.emplace_back(std::string(s));
    v.emplace_back(std::string("a"));
    v.emplace_back(std::string("b"));
    v.emplace_back(std::string("c"));
}
static void __attribute__((used)) _ctx_emplace_back2(std::vector<std::string> &v, const char *s)
{
    v.emplace_back(std::string(s));
    v.emplace_back(std::string("d"));
}
// Keep second AppRegInfo default ctor out-of-line.
static void __attribute__((used)) _ctx_reginfo(AppRegInfo &a, AppRegInfo &b)
{
    new (&a) AppRegInfo();
    new (&b) AppRegInfo();
}
static void __attribute__((used)) _ctx_reginfo2(AppRegInfo &a, AppRegInfo &b)
{
    new (&a) AppRegInfo();
    new (&b) AppRegInfo();
}
