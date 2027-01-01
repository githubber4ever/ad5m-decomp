#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <deque>
#include <iostream>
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
    Value(const std::string &value);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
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
    std::deque<Value *> nodes_;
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

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
    AppPrintingInfo() {}
    ~AppPrintingInfo();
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
    AppPrintingInfo printingInfo;
    bool b104, b105;
    AppPostStatus() {}
    ~AppPostStatus();
};
static_assert(sizeof(AppPostStatus) == 0x108, "AppPostStatus size");

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
public:
    uint8_t pad08[0x3f4 - sizeof(QObject)];
    AppNetworkManager *m_netMgr; // +0x3f4

    std::string getBaseUrl();
    void getAppPostStatus(AppPostStatus &status);
    int appExistOut();
};

static const char *__attribute__((used)) s_rodata_anchor_aeo() { return __func__; }

// Draft for 0x001b91ec (_ZN9AppClient11appExistOutEv)
int AppClient::appExistOut()
{
    AppPostStatus status;
    getAppPostStatus(status);
    Json::Value root(Json::nullValue);
    root["deviceID"] = status.s04;
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    headers.emplace_back("authToken: " + status.s14);
    std::string rsp;
    std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/unregister";
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "unregister url: " << QString().fromStdString(url);
    for (const auto &header : headers) {
        std::cout << "  " << header << std::endl;
    }
    int ret = m_netMgr->post(url, headers, body, rsp);
    qDebug() << __FUNCTION__ << "unregister rsp: " << QString().fromStdString(rsp);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << "app register printer failed";
        return -1;
    }
    if (QString().fromStdString(rsp).indexOf("page not found") != -1 || rsp.empty()) {
        return -1;
    }
    Json::Reader reader;
    if (reader.parse(rsp, root) && root.isMember("code") && root["code"].isInt()) {
        if (root["code"].asInt() == 0) {
            return 0;
        }
        if (root.isMember("msg") && root["msg"].isString()) {
            std::string msg = root["msg"].asString();
        }
    }
    return -1;
}

static void __attribute__((used)) _ctx_emplace_back(std::vector<std::string> &v, const std::string &s)
{
    v.emplace_back(std::string(s));
}
static void __attribute__((used)) _ctx_emplace_back2(std::vector<std::string> &v, const std::string &s)
{
    v.emplace_back(std::string(s));
}
static std::string __attribute__((used)) _ctx_spl_0(const char *a, const std::string &b) { return a + b; }
static std::string __attribute__((used)) _ctx_spl_1(const char *a, const std::string &b) { return a + b; }
static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_6(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
