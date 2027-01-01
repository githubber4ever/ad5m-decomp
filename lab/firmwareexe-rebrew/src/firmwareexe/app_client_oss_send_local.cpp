#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QImage>
#include <unistd.h>

#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>

// Forward declarations matching stock ABI.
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
    Value(const char *value);
    Value(long long value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &append(const Value &value);
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(const Value &other);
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

namespace ffsdk {
struct FileInfo {
    int type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};
class FileManager {
public:
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb = std::function<void(int, int)>());
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
    static bool removeDir(const std::string &path, bool recursive = true);
};
} // namespace ffsdk

struct compare_character_time {
    bool operator()(const ffsdk::FileInfo &left, const ffsdk::FileInfo &right) const
    {
        return left.mtime < right.mtime;
    }
};

namespace AlibabaCloud {
namespace OSS {
struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
using HeaderCollection = std::map<std::string, std::string, caseInsensitiveLess>;

struct TransferProgress {
    std::function<void(size_t, int64_t, int64_t, void *)> Handler;
    void *UserData;
};

struct ClientConfiguration {
    uint8_t pad[0x34];
    ClientConfiguration();
    ~ClientConfiguration();
};

class ServiceRequest {
public:
    void setTransferProgress(const TransferProgress &arg);
};

class PutObjectRequest : public ServiceRequest {
public:
    virtual ~PutObjectRequest() {}
    uint8_t base_pad[0x40];
    HeaderCollection headers_;
    HeaderCollection metadata_;
    uint8_t tail_pad[0x0c];
    PutObjectRequest(const std::string &bucket, const std::string &key,
                     const std::shared_ptr<std::iostream> &content);
};

class OssError {
public:
    std::string code_;
    std::string message_;
    std::string requestId_;
    std::string host_;
    ~OssError();
    const std::string &Code() const { return code_; }
    const std::string &Message() const { return message_; }
    const std::string &RequestId() const { return requestId_; }
};

class PutObjectResult {
public:
    virtual ~PutObjectResult();
    uint8_t base_pad[0x0c];
    std::string eTag_;
    uint64_t crc64_;
    std::shared_ptr<std::iostream> content_;
    const std::string &ETag() const { return eTag_; }
};

struct PutObjectOutcome {
    bool success_;
    OssError error_;
    PutObjectResult result_;
    bool isSuccess() const { return success_; }
    const OssError &error() const { return error_; }
    const PutObjectResult &result() const { return result_; }
};

class OssClient {
public:
    uint8_t pad[0x38];
    OssClient(const std::string &endpoint, const std::string &accessKeyId,
              const std::string &accessKeySecret, const ClientConfiguration &configuration);
    ~OssClient();
    PutObjectOutcome PutObject(const PutObjectRequest &request) const;
};

void InitializeSdk();
void ShutdownSdk();
} // namespace OSS
} // namespace AlibabaCloud

struct thumbnailMgr {
    QString name;
    QString thumPath;
    QString objectName;
    QString ossUrl;
};

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo();
    ~AppRegInfo();
};

class Config {
public:
    std::string getPrinterSerialNumber();
};
class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

QImage readFileGetImage(const QString &filePath, int width, int height, bool flag);

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
public:
    uint8_t pad08[0x228 - sizeof(QObject)];
    std::string m_accessKeySecret; // +0x228
    std::string m_accessKeyId;     // +0x22c
    std::string m_bucket;          // +0x230
    std::string m_endpoint;        // +0x234
    uint8_t pad238[0x3f4 - 0x238];
    AppNetworkManager *m_networkMgr; // +0x3f4

    std::string getBaseUrl();
    int getAppRegInfo(AppRegInfo &info);
    int ossSendLocalFileList(int mode);
};

static const char *__attribute__((used)) s_rodata_anchor_osfl() { return __func__; }

// Draft for 0x001cd7b4 (_ZN9AppClient20ossSendLocalFileListEi)
int AppClient::ossSendLocalFileList(int mode)
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    (void)mode;

    std::string endpoint = std::string("https://") + m_endpoint;
    std::string accessKeyId = m_accessKeyId;
    std::string accessKeySecret = m_accessKeySecret;
    std::string bucket = m_bucket;
    std::string objectPrefix = std::string("device/thumbnail/") + getConfigFile()->configFile()->getPrinterSerialNumber() + "/";

    QString thumbDir("/data/uploadThumbnail");
    ffsdk::FileManager::removeDir(thumbDir.toStdString(), true);

    QString dataDir("/data");
    std::vector<ffsdk::FileInfo> files;
    std::vector<std::string> suffixes;
    suffixes.emplace_back(std::string(".g"));
    suffixes.emplace_back(std::string(".gx"));
    suffixes.emplace_back(std::string(".gcode"));
    suffixes.emplace_back(std::string(".3mf"));
    int ret = ffsdk::FileManager::entryList(files, dataDir.toStdString(), false, true, false, std::string(""), suffixes);
    if (ret != 0) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << "ffsdk::FileManager::entryList error";
        return -1;
    }

    std::list<ffsdk::FileInfo> fileList(files.begin(), files.end());
    fileList.sort(compare_character_time());
    files.clear();
    for (const ffsdk::FileInfo &entry : fileList) {
        files.push_back(entry);
    }

    QList<thumbnailMgr> thumbnailList;
    for (size_t i = 0; i < files.size(); ++i) {
        QString filePath = QString::fromStdString(files[i].name);
        QString fileName = QString::fromStdString(ffsdk::FileManager::fileName(files[i].name));
        QFileInfo fi(filePath);
        QString suffix = fi.suffix();
        QString baseName = fi.completeBaseName();

        thumbnailMgr mgr;
        mgr.name = fileName;
        if (suffix == "3mf") {
            QString srcPng = QString("/data/3mf/thum") + "/" + baseName + ".png";
            QString dstPng = thumbDir + "/" + baseName + ".png";
            if (!QFile(srcPng).exists()) {
                srcPng = QString("/data/3mf/thum") + "/" + "G_File.png";
            }
            ffsdk::FileManager::copy(srcPng.toStdString(), dstPng.toStdString());
            mgr.thumPath = dstPng;
            mgr.objectName = QString::fromStdString(objectPrefix) + baseName + ".png";
        } else {
            QImage img = readFileGetImage(filePath, 0, 0, true);
            QString dstBmp = thumbDir + "/" + baseName + ".bmp";
            if (!img.isNull()) {
                img.save(dstBmp, "BMP", -1);
                sync();
                qDebug() << "../source/app/appClient.cpp" << __func__ << "gcode image";
                mgr.thumPath = dstBmp;
            } else {
                QString defBmp = QString("/data/uploadThumbnail") + "/" + "G_File.bmp";
                QFile::copy(defBmp, dstBmp);
                sync();
                qDebug() << "../source/app/appClient.cpp" << __func__ << "gcode image error, go default image";
                mgr.thumPath = dstBmp;
            }
            mgr.objectName = QString::fromStdString(objectPrefix) + baseName + ".bmp";
        }
        mgr.ossUrl = QString("https://") + QString::fromStdString(bucket) + "." + QString::fromStdString(m_endpoint) + "/" + mgr.objectName;
        thumbnailList.append(mgr);
    }

    for (int i = 0; i < thumbnailList.size(); ++i) {
        const thumbnailMgr &item = thumbnailList.at(i);
        qDebug() << "\n";
        qDebug() << "thumbnailList name: " << item.name;
        qDebug() << "thumbnailList thumPath: " << item.thumPath;
        qDebug() << "thumbnailList objectName: " << item.objectName;
        qDebug() << "thumbnailList ossUrl: " << item.ossUrl;
    }

    AlibabaCloud::OSS::InitializeSdk();
    AlibabaCloud::OSS::ClientConfiguration conf;
    AlibabaCloud::OSS::OssClient client(endpoint, accessKeyId, accessKeySecret, conf);

    Json::Value fileMeta(Json::arrayValue);
    for (int i = 0; i < thumbnailList.size(); ++i) {
        thumbnailMgr item = thumbnailList[i];
        std::string thumPath = item.thumPath.toStdString();
        std::string objectName = item.objectName.toStdString();

        std::shared_ptr<std::iostream> content = std::make_shared<std::fstream>(
            thumPath, std::ios::in | std::ios::binary);
        AlibabaCloud::OSS::PutObjectRequest request(bucket, objectName, content);
        AlibabaCloud::OSS::TransferProgress progress = { nullptr, nullptr };
        request.setTransferProgress(progress);

        AlibabaCloud::OSS::PutObjectOutcome outcome = client.PutObject(request);
        if (!outcome.isSuccess()) {
            std::cout << "PutObject fail"
                      << ",code:" << outcome.error().Code()
                      << ",message:" << outcome.error().Message()
                      << ",requestId:" << outcome.error().RequestId()
                      << std::endl;
        } else {
            std::cout << " PutObject Success :" << outcome.result().ETag() << std::endl;
        }

        Json::Value meta(Json::objectValue);
        QFileInfo imgInfo(item.thumPath);
        meta["contentType"] = "";
        meta["size"] = static_cast<long long>(imgInfo.size());
        meta["storageKey"] = item.objectName.toStdString();
        meta["storageUrl"] = item.ossUrl.toStdString();
        meta["name"] = item.name.toStdString();
        fileMeta.append(meta);
    }
    AlibabaCloud::OSS::ShutdownSdk();

    AppRegInfo regInfo;
    getAppRegInfo(regInfo);

    Json::Value body(Json::objectValue);
    body["deviceID"] = regInfo.s00;
    body["authToken"] = regInfo.s04;
    body["bucket"] = bucket;
    body["endpoint"] = m_endpoint;
    body["fileMeta"] = fileMeta;

    Json::FastWriter writer;
    std::string reqBody = writer.write(body);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/device/local_file/callback";

    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    qDebug() << __func__ << "data: " << QString().fromStdString(reqBody);

    std::string rsp;
    int postRet = m_networkMgr->post(url, headers, reqBody, rsp);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(rsp);

    if (postRet != 0) {
        qDebug() << __func__ << "app ossInfo printer failed";
        return -1;
    }
    if (QString::fromStdString(rsp).contains("page not found")) {
        return -1;
    }

    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(rsp, root, false)) {
        return -1;
    }
    if (root.isMember("code") && root["code"].isInt()) {
        int code = root["code"].asInt();
        if (code != 0) {
            if (root.isMember("msg") && root["msg"].isString()) {
                (void)root["msg"].asString();
            }
            return code;
        }
    }
    return 0;
}

static void __attribute__((used)) _ctx_emplace_back(std::vector<std::string> &v, const std::string &s)
{
    v.emplace_back(std::string(s));
}
static void __attribute__((used)) _ctx_emplace_back2(std::vector<std::string> &v, const std::string &s)
{
    v.emplace_back(std::string(s));
}
