#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <deque>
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
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    int asInt() const;
    Value &operator[](const char *key);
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
    int refreshAuthToken();
    int postWithTokenRetry(const std::string &url, const std::string &body,
                           std::string &rsp, int &code);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_pwtr() { return __func__; }

// Draft for 0x001bd4d0 (_ZN9AppClient18postWithTokenRetryERKSsS1_RSsRi)
int AppClient::postWithTokenRetry(const std::string &url, const std::string &body,
                                  std::string &rsp, int &code)
{
    code = -1;
    for (int attempt = 0; attempt < 2; ++attempt) {
        AppRegInfo info;
        getAppRegInfo(info);

        std::vector<std::string> headers;
        headers.emplace_back(std::string("Content-Type: application/json"));
        headers.emplace_back("authToken: " + info.s34);

        rsp.clear();
        const int ret = m_netMgr->post(url, headers, body, rsp);
        if (ret != 0)
            return ret;
        if (rsp.empty())
            return -1;

        Json::Reader reader;
        Json::Value root;
        if (__builtin_expect(reader.parse(rsp, root, true), 1)) {
            if (root.isMember("code") && root["code"].isInt())
                code = root["code"].asInt();
            if (code != 110001 || attempt != 0)
                return 0;
            qWarning() << __func__ << 941 << "device token invalid, try refresh token";
            if (refreshAuthToken() == 0)
                continue;
        }
        return 0;
    }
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
// Keep std::operator+(const char*, const std::string&) out-of-line.
static std::string __attribute__((used)) _ctx_str_plus(const char *a, const std::string &b)
{
    return a + b;
}
static std::string __attribute__((used)) _ctx_str_plus2(const char *a, const std::string &b)
{
    return a + b;
}
// Keep std::string::_Rep::_M_dispose out-of-line.
static void __attribute__((used)) _ctx_str_dispose(std::string &a, std::string &b, std::string &c)
{
    std::string t1 = a;
    std::string t2 = b;
    std::string t3 = c;
    t1.clear();
    t2.clear();
    t3.clear();
}
