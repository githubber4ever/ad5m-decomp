#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <string>
#include <unistd.h>
#include <vector>

extern "C" {
typedef void CURL;
typedef int CURLcode;
struct curl_slist;
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
CURLcode curl_easy_perform(CURL *curl);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_getinfo(CURL *curl, int info, ...);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
void curl_slist_free_all(struct curl_slist *list);
size_t curlWriteDiscard(void *ptr, size_t size, size_t nmemb, void *stream);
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
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(long long value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &append(Value &&value);
    bool isString() const;
    bool isObject() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](const std::string &key);
};

class Writer {
public:
    virtual ~Writer();
};

class FastWriter : public Writer {
public:
    FastWriter();
    void omitEndingLineFeed();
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

struct AppDelayVideoInfo {
    std::string jobID;     // +0x00
    std::string authToken; // +0x04
    std::string s2;        // +0x08
    std::string deviceId;  // +0x0c
    std::string s4;        // +0x10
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

static_assert(sizeof(AppDelayVideoInfo) == 0x14, "delay video info layout");
static_assert(sizeof(AppPostStatus) == 0x108, "post status layout");

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
public:
    uint8_t pad08[0x204 - sizeof(QObject)];
    AppDelayVideoInfo m_delayVideoInfo; // +0x204
    uint8_t pad218[0x3e0 - 0x218];
    QString m_videoPath;                // +0x3e0
    uint8_t pad3e4[0x3f4 - 0x3e4];
    AppNetworkManager *m_netMgr;        // +0x3f4
    uint8_t pad3f8[0x440 - 0x3f8];
    std::atomic<bool> m_isPost;         // +0x440

    std::string getBaseUrl();
    void getAppPostStatus(AppPostStatus &status);
};

static const char *__attribute__((used)) s_rodata_anchor_apvt() { return __func__; }

// Draft for 0x001c2658 (_Z18appPostVideoThreadPv)
void *appPostVideoThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    int retry = 20;
    while (!client->m_isPost.load()) {
        sleep(1);
        if (--retry == 0) {
            qDebug() << __func__ << 3810 << "isPost: " << false;
            return nullptr;
        }
    }

    QString videoPath = client->m_videoPath;
    if (videoPath.isEmpty()) {
        qWarning() << __func__ << 3816 << "video path is empty";
        return nullptr;
    }

    AppPostStatus status;
    client->getAppPostStatus(status);
    AppDelayVideoInfo videoInfo;
    videoInfo.jobID = client->m_delayVideoInfo.jobID;
    videoInfo.authToken = client->m_delayVideoInfo.authToken;
    videoInfo.s2 = client->m_delayVideoInfo.s2;
    videoInfo.deviceId = client->m_delayVideoInfo.deviceId;
    videoInfo.s4 = client->m_delayVideoInfo.s4;
    videoInfo.authToken = status.s9c;

    qDebug() << __func__ << 3827 << "video path: " << videoPath;
    qDebug() << __func__ << 3828 << "VideoInfo.jobID: " << QString::fromStdString(videoInfo.jobID);
    qDebug() << __func__ << 3829 << "VideoInfo.authToken: " << QString::fromStdString(videoInfo.authToken);
    qDebug() << __func__ << 3830 << "VideoInfo.deviceId: " << QString::fromStdString(videoInfo.deviceId);

    std::string filename = QFileInfo(videoPath).fileName().toStdString();
    std::string ossUrl, objectKey, bucket, endpoint;
    std::string key = "video/delayVideo/" + videoInfo.deviceId + "/" + videoInfo.jobID + ".mp4";

    int presignRet = -1;
    {
        std::string url = client->getBaseUrl() + "/api/v2/external/truck/device/upload/config";
        Json::Value req(Json::objectValue);
        req["keys"] = Json::Value(Json::arrayValue);
        req["keys"].append(Json::Value(key));
        req["opType"] = "common";
        req["contentType"] = "video/mp4";
        Json::FastWriter writer;
        writer.omitEndingLineFeed();
        std::string body = writer.write(req);
        std::vector<std::string> headers;
        headers.emplace_back(std::string("Content-Type: application/json"));
        headers.emplace_back("authToken: " + videoInfo.authToken);
        std::string rsp;
        int ret = client->m_netMgr->post(url, headers, body, rsp);
        qDebug() << __func__ << 3670 << "presign resp: " << QString::fromStdString(rsp);
        if (ret != 0) {
            qDebug() << __func__ << 3672 << "get presign url failed, ret:" << ret;
            presignRet = ret;
        } else {
            Json::Reader reader;
            Json::Value root;
            if (!reader.parse(rsp, root, true)) {
                qDebug() << __func__ << 3677 << "parse presign response failed";
                presignRet = -1;
            } else if (!root["data"].isObject()) {
            presign_no_data:
                qDebug() << __func__ << 3682 << "presign response no data";
                presignRet = -1;
            } else {
                Json::Value data = root["data"];
                if (!data["keyMap"].isObject())
                    goto presign_no_data;
                Json::Value keyMap = data["keyMap"];
                if (keyMap[key].isString())
                    ossUrl = keyMap[key].asString();
                bucket = data["bucket"].asString();
                endpoint = data["endpoint"].asString();
                objectKey = key;
                qDebug() << __func__ << 3690 << "ossUrl: " << QString::fromStdString(ossUrl);
                qDebug() << __func__ << 3691 << "objectKey: " << QString::fromStdString(objectKey);
                qDebug() << __func__ << 3692 << "bucket: " << QString::fromStdString(bucket);
                presignRet = 0;
            }
        }
    }
    if (presignRet != 0) {
        qDebug() << __func__ << 3840 << "getPresignedUrl failed";
        return nullptr;
    }

    int64_t fileSize = 0;
    bool uploadOk = false;
    {
        FILE *fp = fopen(videoPath.toStdString().c_str(), "rb");
        if (!fp) {
            qWarning() << __func__ << 3701 << "open video file failed:" << videoPath;
        } else {
            fseek(fp, 0, SEEK_END);
            fileSize = ftell(fp);
            fseek(fp, 0, SEEK_SET);
            if (fileSize <= 0) {
                qWarning() << __func__ << 3709 << "video file is empty";
                fclose(fp);
            } else {
                CURL *curl = curl_easy_init();
                if (!curl) {
                    qWarning() << __func__ << 3718 << "curl_easy_init failed for oss upload";
                    fclose(fp);
                } else {
                    struct curl_slist *slist = curl_slist_append(nullptr, "Content-Type: video/mp4");
                    curl_easy_setopt(curl, 10002, ossUrl.c_str());
                    curl_easy_setopt(curl, 10023, slist);
                    curl_easy_setopt(curl, 54, 1L);
                    curl_easy_setopt(curl, 46, 1L);
                    curl_easy_setopt(curl, 10009, fp);
                    curl_easy_setopt(curl, 20012, &curlWriteDiscard);
                    curl_easy_setopt(curl, 30115, fileSize);
                    curl_easy_setopt(curl, 64, 0L);
                    curl_easy_setopt(curl, 81, 0L);
                    curl_easy_setopt(curl, 13, 60L);
                    CURLcode res = curl_easy_perform(curl);
                    long httpCode = 0;
                    curl_easy_getinfo(curl, 0x200002, &httpCode);
                    curl_slist_free_all(slist);
                    curl_easy_cleanup(curl);
                    fclose(fp);
                    qDebug() << __func__ << 3743 << "oss upload res: " << res << " httpCode: " << httpCode;
                    if (res == 0 && (httpCode == 200 || httpCode == 204))
                        uploadOk = true;
                    else
                        qWarning() << __func__ << 3747 << "oss upload failed";
                }
            }
        }
    }
    if (!uploadOk) {
        qDebug() << __func__ << 3847 << "uploadToOss failed";
        return nullptr;
    }

    int notifyRet = -1;
    {
        std::string url = client->getBaseUrl() + "/api/v2/external/truck/firmware/device/delay_video2";
        Json::Value req(Json::objectValue);
        req["deviceId"] = videoInfo.deviceId;
        req["jobId"] = videoInfo.jobID;
        Json::Value meta(Json::objectValue);
        meta["fileSize"] = static_cast<long long>(fileSize);
        meta["contentType"] = "video/mp4";
        meta["codecType"] = Json::Value(Json::nullValue);
        Json::Value storageFile(Json::objectValue);
        storageFile["meta"] = meta;
        storageFile["key"] = objectKey;
        storageFile["bucket"] = bucket;
        storageFile["endPoint"] = endpoint;
        storageFile["filename"] = filename;
        req["storageFile"] = storageFile;
        Json::FastWriter writer;
        writer.omitEndingLineFeed();
        std::string body = writer.write(req);
        std::vector<std::string> headers;
        headers.emplace_back(std::string("Content-Type: application/json"));
        headers.emplace_back("authToken: " + videoInfo.authToken);
        std::string rsp;
        notifyRet = client->m_netMgr->post(url, headers, body, rsp);
        qDebug() << __func__ << 3790 << "save result resp: " << QString::fromStdString(rsp);
    }
    if (notifyRet != 0) {
        qDebug() << __func__ << 3854 << "notifyUploadResult failed";
        return nullptr;
    }
    qDebug() << __func__ << 3858 << "delay video upload complete";
    return nullptr;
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
static std::string __attribute__((used)) _ctx_tss_0(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static std::string __attribute__((used)) _ctx_tss_1(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
