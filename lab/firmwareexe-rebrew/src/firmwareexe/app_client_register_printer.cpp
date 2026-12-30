#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <atomic>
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
    Value(bool value);
    Value(unsigned long long value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
    bool isArray() const;
    unsigned int size() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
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

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo() {}
    ~AppRegInfo();
};

class Config {
public:
    std::string getExtruderTypeInfo();
    std::string getUserName();
    void setUserInfo(const std::string &userImage, const std::string &userName);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
unsigned long long getDeviceCapability();

class HttpCmdManager {
public:
    void updateAuthToken(const std::string &token);
};

class GlobalDomainManager {
public:
    void setAccelerate(bool enable);
};

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
    uint8_t pad08[0x26d - sizeof(QObject)];
    std::atomic<bool> m_needRebind; // +0x26d
    uint8_t pad26e[0x29c - 0x26e];
    HttpCmdManager *m_httpCmdMgr; // +0x29c
    uint8_t pad2a0[0x2fc - 0x2a0];
    GlobalDomainManager *m_domainMgr; // +0x2fc
    uint8_t pad300[0x3f4 - 0x300];
    AppNetworkManager *m_netMgr; // +0x3f4

public:
    void getAppRegInfo(AppRegInfo &info);
    int setAppRegInfo(AppRegInfo &info);
    std::string getBaseUrl();
    void emitRegisterSuccess();
    int appRegisterPrinter();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_arp() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001baf18
// SYMBOL: _ZN9AppClient18appRegisterPrinterEv
int AppClient::appRegisterPrinter()
{
    AppRegInfo info;
    getAppRegInfo(info);
    if (info.s08.empty() || info.s0c.empty() || info.s10.empty() ||
        info.s30.empty() || info.s18.empty() || info.s1c.empty() || info.s04.empty()) {
        qDebug() << __func__ << "invalid printer info";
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
    root["capabilities"]["supportHttpCallback"] = true;
    root["capability"] = getDeviceCapability();

    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string rsp;
    std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/register";
    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    int ret = m_netMgr->post(url, headers, body, rsp);
    qDebug() << __func__ << "register rsp: " << QString().fromStdString(rsp);
    if (ret != 0) {
        qDebug() << __func__ << "app register printer failed";
        return -1;
    }
    if (QString().fromStdString(rsp).contains("page not found") || rsp.empty()) {
        return -1;
    }

    Json::Reader reader;
    if (!reader.parse(rsp, root, true)) {
        return -1;
    }
    if (root.isMember("code") && root["code"].isInt()) {
        int code = root["code"].asInt();
        if (code != 0) {
            if (code == 110003) {
                if (!getConfigFile()->configFile()->getUserName().empty()) {
                    getConfigFile()->configFile()->setUserInfo("", "");
                }
                m_needRebind.store(true);
                if (m_domainMgr) {
                    m_domainMgr->setAccelerate(true);
                }
            }
            if (root.isMember("msg") && root["msg"].isString()) {
                std::string msg = root["msg"].asString();
            }
            return -1;
        }
    }

    Json::Value data;
    if (root.isMember("data") && root["data"].isObject()) {
        data = root["data"];
    }
    if (data.isMember("authToken") && data["authToken"].isString())
        info.s34 = data["authToken"].asString();
    if (data.isMember("printerName") && data["printerName"].isString())
        info.s04 = data["printerName"].asString();
    if (data.isMember("mac") && data["mac"].isString())
        info.s14 = data["mac"].asString();
    if (data.isMember("sn") && data["sn"].isString())
        info.s10 = data["sn"].asString();
    if (data.isMember("deviceId") && data["deviceId"].isString())
        info.s38 = data["deviceId"].asString();
    if (data.isMember("userName") && data["userName"].isString())
        info.s20 = data["userName"].asString();
    if (data.isMember("userImage") && data["userImage"].isString())
        info.s24 = data["userImage"].asString();
    if (data.isMember("server") && data["server"].isString())
        info.s60 = data["server"].asString();
    if (data.isMember("mqttPassword") && data["mqttPassword"].isString())
        info.s64 = data["mqttPassword"].asString();
    if (data.isMember("mqttName") && data["mqttName"].isString())
        info.s68 = data["mqttName"].asString();
    if (data.isMember("gTopic") && data["gTopic"].isString())
        info.s6c = data["gTopic"].asString();
    if (data.isMember("pTopic") && data["pTopic"].isString())
        info.s70 = data["pTopic"].asString();
    if (data.isMember("commonTopics") && data["commonTopics"].isArray()) {
        Json::Value topics = data["commonTopics"];
        for (unsigned int i = 0; i < topics.size(); ++i) {
            if (topics[i].isString()) {
                if (i == 0)
                    info.s78 = topics[i].asString();
                else
                    info.s7c = topics[i].asString();
            }
        }
    }

    getConfigFile()->configFile()->setUserInfo(info.s24, info.s20);
    if (!info.s60.empty() && !info.s10.empty() && !info.s64.empty() &&
        !info.s68.empty() && !info.s6c.empty()) {
        setAppRegInfo(info);
        if (m_httpCmdMgr)
            m_httpCmdMgr->updateAuthToken(info.s34);
        emitRegisterSuccess();
        return 0;
    }
    return -1;
}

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
static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_6(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_7(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_8(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_9(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_10(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_11(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
