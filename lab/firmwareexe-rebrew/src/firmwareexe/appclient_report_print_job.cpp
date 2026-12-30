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
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    std::string asString() const;
    Value &operator=(Value &&other);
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
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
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
} // namespace Json

class AppNetworkManager {
public:
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &response);
};

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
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
    ~AppPostStatus();
};

class AppClient : public QObject {
    unsigned char padToNetworkManager[0x3f4 - sizeof(QObject)];
    AppNetworkManager *m_netMgr;

public:
    void getAppPostStatus(AppPostStatus &status);
    std::string getBaseUrl();
    int reportPrintJobReturn(const std::string &jobId, const std::string &result,
                             const std::string &errorCode);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_rpjr() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001b8798
// SYMBOL: _ZN9AppClient20reportPrintJobReturnERKSsS1_S1_
int AppClient::reportPrintJobReturn(const std::string &jobId, const std::string &result,
                                    const std::string &errorCode)
{
    AppPostStatus status;
    getAppPostStatus(status);
    Json::Value data;
    data["jobId"] = jobId;
    data["deviceId"] = status.s04;
    data["result"] = result;
    data["errorCode"] = errorCode;
    Json::FastWriter writer;
    const std::string body = writer.write(data);

    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    headers.emplace_back("authToken: " + status.s14);
    std::string response;
    const std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/print_job_return";

    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    qDebug() << __func__ << "data: " << QString().fromStdString(body);
    const int postResult = m_netMgr->post(url, headers, body, response);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(response);

    if (postResult != 0) {
        qDebug() << __func__ << "report print job return failed";
        return -1;
    }
    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return -1;

    Json::Reader reader;
    if (!reader.parse(response, data)) {
        return -1;
    }
    if (data.isMember("code") && data["code"].isInt()) {
        if (data["code"].asInt() == 0)
            return 0;
        if (data.isMember("msg") && data["msg"].isString()) {
            const std::string message = data["msg"].asString();
            qDebug() << __func__ << "error message: " << QString().fromStdString(message);
        }
        return -1;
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
