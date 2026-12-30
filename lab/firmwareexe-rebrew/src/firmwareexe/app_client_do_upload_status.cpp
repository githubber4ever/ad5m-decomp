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
    bool isString() const;
    int asInt() const;
    std::string asString() const;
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

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
    uint8_t pad08[0x3f4 - sizeof(QObject)];
    AppNetworkManager *m_netMgr;

public:
    std::string getBaseUrl();
    bool doUploadStatus(std::string status);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_dus() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001bda0c
// SYMBOL: _ZN9AppClient14doUploadStatusESs
bool AppClient::doUploadStatus(std::string status)
{
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string response;
    const std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/device/status/upload";
    const int ret = m_netMgr->post(url, headers, status, response);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(response);
    if (ret != 0)
        return false;

    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return false;

    Json::Reader reader;
    Json::Value root;
    if (reader.parse(response, root, true)) {
        if (root.isMember("code") && root["code"].isInt()) {
            if (root["code"].asInt() != 0) {
                if (root.isMember("msg") && root["msg"].isString()) {
                    const std::string msg = root["msg"].asString();
                }
                return false;
            }
        }
        return true;
    }
    return false;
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
