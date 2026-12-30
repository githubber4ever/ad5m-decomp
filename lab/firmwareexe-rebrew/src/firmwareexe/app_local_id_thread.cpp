#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <string>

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
    Value &operator=(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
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

struct AppLocalIDInfo {
    std::string thumb;    // +0x00
    std::string token;    // +0x04
    std::string sn;       // +0x08
    std::string filename; // +0x0c
};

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

static_assert(sizeof(AppLocalIDInfo) == 0x10, "local id layout");
static_assert(sizeof(AppPrintingInfo) == 0x54, "printing info layout");
static_assert(sizeof(AppPostStatus) == 0x108, "status layout");

class AppClient : public QObject {
public:
    uint8_t pad08[0x218 - sizeof(QObject)];
    AppLocalIDInfo m_localIdInfo; // +0x218

    std::string getBaseUrl();
    void getAppPostStatus(AppPostStatus &status);
    void setAppPostStatus(AppPostStatus &status);
    void getPrintingInfo(AppPrintingInfo &info);
    void setPrintingInfo(AppPrintingInfo &info);
    void setJobID(std::string jobId);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_alid() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001c1454
// SYMBOL: _Z16appLocalIDThreadPv
void *appLocalIDThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    AppLocalIDInfo info = client->m_localIdInfo;
    Json::Value root;
    std::string url = client->getBaseUrl() + "/api/v2/external/truck/firmware/device/local_job";
    QString cmd = "curl -k -X POST -H 'authToken: " + QString::fromStdString(info.token)
        + "' -F 'thumb=@" + QString::fromStdString(info.thumb)
        + "' -F 'sn=" + QString::fromStdString(info.sn)
        + "' -F 'filename=" + QString::fromStdString(info.filename)
        + "' " + QString::fromStdString(url);
    cmd = cmd.trimmed();
    qDebug() << __func__ << "request: " << cmd;

    FILE *fp = popen(cmd.toStdString().c_str(), "r");
    if (!fp) {
        qCritical() << "../source/app/appClient.cpp" << __func__ << "upload localID error";
        return nullptr;
    }

    char buf[512];
    std::string raw;
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp))
            return nullptr;
        buf[n] = '\0';
        raw += buf;
    }
    pclose(fp);

    std::string rsp;
    rsp = QString().fromStdString(raw).trimmed().toStdString();
    qDebug() << __func__ << "rsp: " << QString().fromStdString(rsp);

    if (QString().fromStdString(rsp).contains("page not found") || rsp.empty()) {
        qDebug() << __func__ << "page not found";
        return nullptr;
    }

    Json::Reader reader;
    if (!reader.parse(rsp, root, true)) {
        qDebug() << __func__ << "rsp parse error";
        return nullptr;
    }

    if (root.isMember("code") && root["code"].isInt()) {
        if (root["code"].asInt() != 0) {
            if (root.isMember("msg") && root["msg"].isString()) {
                std::string msg = root["msg"].asString();
            }
            qDebug() << __func__ << "errorCode != 0";
            return nullptr;
        }
    }

    std::string jobID = "";
    std::string deviceID = "";
    std::string thumbPath = "";
    Json::Value data;
    if (root.isMember("data") && root["data"].isObject())
        data = root["data"];
    if (data.isMember("jobID") && data["jobID"].isString())
        jobID = data["jobID"].asString();
    if (data.isMember("deviceID") && data["deviceID"].isString())
        deviceID = data["deviceID"].asString();
    if (data.isMember("thumbPath") && data["thumbPath"].isString())
        thumbPath = data["thumbPath"].asString();

    if (!jobID.empty() && !deviceID.empty()) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << "local jobId: " << QString::fromStdString(jobID);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "local deviceId: " << QString::fromStdString(deviceID);
        AppPostStatus status;
        client->getAppPostStatus(status);
        status.printingInfo.s0 = jobID;
        status.s04 = deviceID;
        client->setAppPostStatus(status);
        AppPrintingInfo pinfo;
        client->getPrintingInfo(pinfo);
        pinfo.thumUrl = thumbPath;
        client->setPrintingInfo(pinfo);
        client->setJobID(jobID);
    }
    return nullptr;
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
// Keep QString::toStdString out-of-line.
static std::string __attribute__((used)) _ctx_to_std_string(const QString &q1, const QString &q2, const QString &q3)
{
    return q1.toStdString() + q2.toStdString() + q3.toStdString();
}
static std::string __attribute__((used)) _ctx_tss_0(const QString &q1, const QString &q2, const QString &q3)
{
    return q1.toStdString() + q2.toStdString() + q3.toStdString();
}
static std::string __attribute__((used)) _ctx_tss_1(const QString &q1, const QString &q2, const QString &q3)
{
    return q1.toStdString() + q2.toStdString() + q3.toStdString();
}
// Extra std::string disposal anchors so ~AppLocalIDInfo uses _M_dispose.part.0.
static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_6(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_7(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_8(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
