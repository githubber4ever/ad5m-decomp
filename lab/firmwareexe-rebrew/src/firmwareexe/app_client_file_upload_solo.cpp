#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QUrl>
#include <QtGui/QImage>
#include <unistd.h>

#include <cstdint>
#include <cstdio>
#include <deque>
#include <functional>
#include <list>
#include <string>
#include <vector>

// Forward declarations matching stock ABI.
extern "C" {
typedef void CURL;
typedef int CURLcode;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
CURLcode curl_easy_getinfo(CURL *curl, int info, ...);
void curl_easy_cleanup(CURL *curl);
}

enum {
    CURLOPT_UPLOAD = 46,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_URL = 10002,
    CURLOPT_READDATA = 10009,
    CURLOPT_INFILESIZE_LARGE = 30115,
    CURLINFO_RESPONSE_CODE = 0x200002
};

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
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool isMember(const std::string &key) const;
    bool isObject() const;
    bool isInt() const;
    bool isString() const;
    bool empty() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](const std::string &key);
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

struct GcodeFileInfo {
    int printingTime;          // +0x00
    int gcodeToolCnt;          // +0x04
    int useMatlStation;        // +0x08
    uint8_t pad_0c[0x10];      // +0x0c..0x1b
    float filamentWeight;      // +0x1c
    uint8_t pad_20[0x0c];      // +0x20..0x2b
    float totalFilamentWeight; // +0x2c
    QString fileName;          // +0x30
    QString materialName;      // +0x34
    QString materialColor;     // +0x38
    ~GcodeFileInfo();
};

class PrintList {
public:
    static PrintList *getInstance();
    GcodeFileInfo getFileInfoOrParse(const QString &filePath);
};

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

QImage readFileGetImage(const QString &filePath, int width, int height, bool flag);

class AppClient : public QObject {
public:
    std::string getBaseUrl();
    int getAppRegInfo(AppRegInfo &info);
    int postWithTokenRetry(const std::string &url, const std::string &body,
                           std::string &response, int &httpStatus);
    Json::Value getGcodeListDetail(GcodeFileInfo info, std::string storageUrl,
                                   std::string storageKey);
    int fileUploadList(int mode);
};

static const char *__attribute__((used)) s_rodata_anchor_ful() { return __func__; }

// Draft for 0x001ca210 (_ZN9AppClient14fileUploadListEi)
int AppClient::fileUploadList(int mode)
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    (void)mode;

    AppRegInfo regInfo;
    getAppRegInfo(regInfo);

    // Step 1: delete existing remote thumbnails.
    {
        std::string delUrl = getBaseUrl() + "/api/v2/external/truck/firmware/device/thumbnail/delete";
        std::string delBody("{}");
        std::string delRsp;
        int httpStatus = 0;
        int ret = postWithTokenRetry(delUrl, delBody, delRsp, httpStatus);
        qDebug() << __func__ << ret << "Thumbnail delete interface response:" << QString::fromStdString(delRsp);
    }

    // Step 2: clear local thumbnail cache and enumerate local print files.
    QString thumbDir("/data/uploadThumbnail");
    ffsdk::FileManager::removeDir(thumbDir.toStdString(), true);

    QString dataDir("/data");
    std::vector<ffsdk::FileInfo> files;
    std::vector<std::string> suffixes = { ".g", ".gx", ".gcode", ".3mf" };
    int entryRet = ffsdk::FileManager::entryList(files, dataDir.toStdString(), false, true, false,
                                                 std::string(""), suffixes);
    if (entryRet != 0) {
        qWarning() << __func__ << "筛选本地文件失败，ret=" << entryRet;
        return -1;
    }

    std::list<ffsdk::FileInfo> fileList(files.begin(), files.end());
    fileList.sort(compare_character_time());
    files.assign(fileList.begin(), fileList.end());

    // Step 3: prepare local thumbnails.
    QList<thumbnailMgr> thumbnailList;
    for (size_t i = 0; i < files.size(); ++i) {
        QString filePath = QString::fromStdString(files[i].name);
        QString fileName = QString::fromStdString(ffsdk::FileManager::fileName(files[i].name));
        QFileInfo fi(filePath);
        QString suffix = fi.suffix().toLower();
        QString baseName = fi.completeBaseName();

        thumbnailMgr mgr;
        mgr.name = fileName;
        QString ext = (suffix == "3mf") ? ".png" : ".bmp";
        mgr.thumPath = thumbDir + "/" + baseName + ext;

        if (suffix == "3mf") {
            QString srcPng = QString("/data/3mf/thum") + "/" + baseName + ".png";
            if (!QFile::exists(srcPng)) {
                srcPng = QString("/data/3mf/thum") + "/" + "G_File.png";
            }
            ffsdk::FileManager::copy(srcPng.toStdString(), mgr.thumPath.toStdString());
        } else {
            QImage img = readFileGetImage(filePath, 0, 0, true);
            if (!img.isNull()) {
                img.save(mgr.thumPath, "BMP", -1);
                sync();
                qDebug() << __func__ << mgr.thumPath;
            } else {
                QString defBmp = thumbDir + "/" + "G_File.bmp";
                QFile::copy(defBmp, mgr.thumPath);
                sync();
                qDebug() << __func__ << mgr.thumPath;
            }
        }
        thumbnailList.append(mgr);
    }

    // Step 4: request pre-signed PUT URLs.
    if (thumbnailList.isEmpty()) {
        qDebug() << __func__ << "无符合条件的文件或缩略图，无需上传";
        return 0;
    }
    Json::Value keys(Json::arrayValue);
    for (int i = 0; i < thumbnailList.size(); ++i) {
        QFileInfo fi(thumbnailList[i].thumPath);
        QString encoded = QString::fromUtf8(QUrl::toPercentEncoding(fi.fileName().trimmed()));
        std::string key = std::string("device/thumbnail/") + regInfo.s00 + "/"
                        + encoded.toStdString();
        thumbnailList[i].objectName = QString::fromStdString(key);
        keys.append(Json::Value(key));
    }

    Json::Value cfgReq(Json::objectValue);
    cfgReq["storageKeys"] = keys;
    cfgReq["opType"] = "common";

    std::string cfgUrl = getBaseUrl() + "/api/v2/external/truck/device/upload/config";
    Json::FastWriter cfgWriter;
    std::string cfgBody = cfgWriter.write(cfgReq);
    std::string cfgRsp;
    int cfgStatus = 0;
    int cfgRet = postWithTokenRetry(cfgUrl, cfgBody, cfgRsp, cfgStatus);
    qDebug() << __func__ << cfgRet << "Pre-signed URL interface response:" << QString::fromStdString(cfgRsp);
    if (cfgRet != 0) {
        qDebug() << __func__ << "Failed to obtain the pre-signed URL. Network error. ret=" << cfgRet;
        return -1;
    }

    Json::Reader cfgReader;
    Json::Value cfgRoot(Json::objectValue);
    if (!cfgReader.parse(cfgRsp, cfgRoot, false)) {
        qDebug() << __func__ << "Error occurred while parsing the pre-signed URL response (not in JSON format)";
        return -1;
    }

    if (cfgRoot["code"].isInt()) {
        int code = cfgRoot["code"].asInt();
        if (code != 0) {
            std::string msg = cfgRoot["message"].isString() ? cfgRoot["message"].asString() : "Unknow";
            qDebug() << __func__ << "The interface returned an error, code=" << code
                     << QString::fromStdString(msg);
            return -1;
        }
    }

    Json::Value data = cfgRoot["data"];
    Json::Value urls = data["urls"];
    std::string method = data["method"].asString();
    if (method != "PUT") {
        qDebug() << __func__ << "Unsupported upload method:" << QString::fromStdString(method);
        return -1;
    }

    if (!urls.isObject() || urls.empty()) {
        qWarning() << __func__ << "The keyMap returned by the interface is either empty or has an incorrect format.";
        return -1;
    }

    if (!data.isMember("bucket") || !data["bucket"].isString()) {
        qDebug() << __func__ << "The bucket field is missing in the data returned by the interface.";
        return -1;
    }
    std::string bucket = data["bucket"].asString();

    if (!data.isMember("endpoint") || !data["endpoint"].isString()) {
        qDebug() << __func__ << "The endpoint field is missing in the data returned by the interface.";
        return -1;
    }
    std::string endpoint = data["endpoint"].asString();

    // Step 5: upload each thumbnail with libcurl HTTP PUT and build callback JSON.
    Json::Value fileMeta(Json::arrayValue);
    Json::Value fileDetail(Json::arrayValue);
    for (int i = 0; i < thumbnailList.size(); ++i) {
        thumbnailMgr &item = thumbnailList[i];
        QFileInfo fi(item.thumPath);
        std::string key = std::string("device/thumbnail/") + regInfo.s00 + "/"
                        + fi.fileName().toStdString();
        bool uploadOk = false;

        if (urls.isMember(key)) {
            std::string putUrl = urls[key].asString();
            if (fi.exists() && fi.isFile()) {
                FILE *fp = std::fopen(item.thumPath.toStdString().c_str(), "rb");
                if (fp) {
                    CURL *curl = curl_easy_init();
                    if (curl) {
                        curl_easy_setopt(curl, CURLOPT_URL, putUrl.c_str());
                        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
                        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
                        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
                        std::fseek(fp, 0, SEEK_END);
                        long fsz = std::ftell(fp);
                        std::fseek(fp, 0, SEEK_SET);
                        curl_easy_setopt(curl, CURLOPT_INFILESIZE_LARGE, static_cast<long long>(fsz));
                        curl_easy_setopt(curl, CURLOPT_READDATA, fp);
                        CURLcode res = curl_easy_perform(curl);
                        long httpCode = 0;
                        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
                        if (res == 0 && (httpCode == 200 || httpCode == 204)) {
                            uploadOk = true;
                            std::string ossUrl = std::string("https://") + bucket + "." + endpoint + "/" + key;
                            item.ossUrl = QString::fromStdString(ossUrl);
                        }
                        curl_easy_cleanup(curl);
                    }
                    std::fclose(fp);
                }
            }
        }

        qDebug() << __func__ << "开始向服务器同步上传结果";
        Json::Value meta(Json::objectValue);
        meta["contentType"] = "image/png";
        meta["size"] = static_cast<long long>(fi.size());
        meta["storageKey"] = item.objectName.toStdString();
        meta["storageUrl"] = item.ossUrl.toStdString();
        meta["uploadStatus"] = uploadOk ? "success" : "failed";
        meta["name"] = item.name.toStdString();
        fileMeta.append(meta);

        QString fullPath = QString("/data") + "/" + item.name;
        fileDetail[i] = getGcodeListDetail(
            PrintList::getInstance()->getFileInfoOrParse(fullPath),
            item.ossUrl.toStdString(),
            item.objectName.toStdString());
    }

    // Step 6: callback with upload results.
    getAppRegInfo(regInfo);
    qDebug() << __func__ << 4264 << "callbackDevInfo.AuthToken:"
             << QString::fromStdString(regInfo.s04);

    Json::Value cbReq(Json::objectValue);
    cbReq["deviceID"] = regInfo.s00;
    cbReq["bucket"] = bucket;
    cbReq["endpoint"] = endpoint;
    cbReq["fileMeta"] = fileMeta;
    cbReq["fileDetail"] = fileDetail;

    Json::FastWriter cbWriter;
    std::string cbBody = cbWriter.write(cbReq);
    std::string cbUrl = getBaseUrl() + "/api/v2/external/truck/firmware/device/local_file/callback";
    std::string cbRsp;
    int cbStatus = 0;
    int cbRet = postWithTokenRetry(cbUrl, cbBody, cbRsp, cbStatus);
    qDebug() << __func__ << "Callback request URL:" << cbRet << QString::fromStdString(cbUrl);
    qDebug() << __func__ << "Callback request body:" << QString::fromStdString(cbBody);

    if (cbRet != 0) {
        qDebug() << __func__ << "Failed to upload results synchronously: Network request error, ret=" << cbRet;
        return -1;
    }
    if (cbRsp.empty() || QString::fromStdString(cbRsp).contains("page not found")) {
        qDebug() << __func__ << "Failed to synchronize upload results: The server is unresponsive or the interface does not exist.";
        qDebug() << __func__ << "Server callback response:" << QString::fromStdString(cbRsp);
        return -1;
    }

    Json::Reader cbReader;
    Json::Value cbRoot(Json::objectValue);
    if (!cbReader.parse(cbRsp, cbRoot, false)) {
        qDebug() << __func__ << "Failed to upload results synchronously: Server response is not in JSON format";
        qDebug() << __func__ << "Server callback response:" << QString::fromStdString(cbRsp);
        return -1;
    }

    if (cbRoot.isMember("code") && cbRoot["code"].isInt() && cbRoot["code"].asInt() == 0) {
        qDebug() << __func__ << "The results were successfully uploaded to the server for synchronization.";
        qDebug() << __func__ << "Server callback response:" << QString::fromStdString(cbRsp);
        return 0;
    }

    int errCode = cbRoot["code"].isInt() ? cbRoot["code"].asInt() : -1;
    std::string errMsg = cbRoot.isMember("message") && cbRoot["message"].isString()
                             ? cbRoot["message"].asString()
                             : std::string("Unknow");
    qDebug() << __func__ << errCode << QString::fromStdString(errMsg);
    return -1;
}
