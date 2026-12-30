#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <deque>
#include <map>
#include <stack>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";
static const QString OSS_APP_KEY = "A7dK9xP2LmQ4sT8Z";
static const QString OSS_APP_SECRET = "s9Kf3Lx2Pq8Vn4TzA1mR6YwB";

typedef void CURL;
typedef int CURLcode;
typedef int64_t curl_off_t;
struct curl_slist;

enum {
    CURLE_OK = 0
};

enum {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_UPLOAD = 46,
    CURLOPT_POST = 47,
    CURLOPT_PUT = 54,
    CURLOPT_POSTFIELDSIZE = 60,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_READDATA = 10009,
    CURLOPT_POSTFIELDS = 10015,
    CURLOPT_HTTPHEADER = 10023,
    CURLOPT_WRITEFUNCTION = 20011,
    CURLOPT_READFUNCTION = 20012,
    CURLOPT_INFILESIZE_LARGE = 30115
};

enum {
    CURLINFO_RESPONSE_CODE = 0x200002
};

extern "C" {
CURL *curl_easy_init();
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
CURLcode curl_easy_getinfo(CURL *curl, int info, ...);
void curl_easy_cleanup(CURL *curl);
const char *curl_easy_strerror(CURLcode code);
curl_slist *curl_slist_append(curl_slist *list, const char *string);
void curl_slist_free_all(curl_slist *list);
}

static size_t onWriteData(void *ptr, size_t size, size_t nmemb, std::string *data) {
    size_t total = size * nmemb;
    try {
        data->append(static_cast<const char *>(ptr), total);
        return total;
    } catch (...) {
        return 0;
    }
}

static size_t onReadFileData(void *buffer, size_t size, size_t nitems, void *userdata) {
    return fread(buffer, size, nitems, static_cast<FILE *>(userdata));
}

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue = 1,
    uintValue = 2,
    realValue = 3,
    stringValue = 4,
    booleanValue = 5,
    arrayValue = 6,
    objectValue = 7
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(const char *value);
    Value(const Value &other);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &operator[](int index);
    Value &append(Value &&value);
    bool isMember(const char *key) const;
    bool empty() const;
    int asInt() const;
    const char *asCString() const;
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter() {}
    void omitEndingLineFeed();
    virtual std::string write(const Value &root);

private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};

class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    bool features_[4];
    bool collectComments_;
};
} // namespace Json

class AesGcmUtil {
public:
    static QByteArray encrypt(const QByteArray &plain, const QByteArray &key);
    static QString generateSign(const QString &dataBase64, qint64 timestamp, const QString &secret);
};

class Config {
public:
    std::string getPlatformAppUrl();
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class OssLogUploader : public QObject {
public:
    explicit OssLogUploader(QObject *parent = 0);

    QByteArray makeRequestData(const QString &fileName);
    bool uploadFileToOss(const QString &ossUrl, const QString &zipFilePath);
    bool notifyUploadSuccess(const QString &key, const QString &source,
                             const QString &bucket, QString authToken);
    bool requestEncryptConfig(const QString &fileName, QString &ossUrl, QString &s2, QString &s3, QString &s4);
    bool uploadLogFile(const QString &zipFilePath, QString authToken);
};

QByteArray OssLogUploader::makeRequestData(const QString &fileName)
{
    Json::Value root;
    root["keys"] = Json::Value(Json::arrayValue);
    root["keys"].append(fileName.toUtf8().constData());
    root["opType"] = "model_log_upload";
    root["contentType"] = "application/zip";

    Json::FastWriter writer;
    writer.omitEndingLineFeed();
    std::string jsonStr = writer.write(root);

    QByteArray plainData(jsonStr.c_str(), jsonStr.size());
    QByteArray encryptedData = AesGcmUtil::encrypt(plainData, OSS_APP_KEY.toUtf8());
    QString dataBase64(encryptedData.toBase64());

    qDebug() << "jsonStr:" << QString::fromStdString(jsonStr);
    qint64 timestamp = 1775544860745LL;
    qDebug() << "timestamp(ms):" << timestamp;
    qDebug() << "dataBase64:" << dataBase64;

    QString sign = AesGcmUtil::generateSign(dataBase64, timestamp, OSS_APP_SECRET);
    qDebug() << "sign:" << sign;

    Json::Value reqRoot;
    reqRoot["data"] = dataBase64.toUtf8().constData();
    reqRoot["timestamp"] = QString::number(timestamp).toUtf8().constData();
    reqRoot["sign"] = sign.toUtf8().constData();

    Json::FastWriter reqWriter;
    reqWriter.omitEndingLineFeed();
    std::string reqStr = reqWriter.write(reqRoot);

    qDebug() << "reqStr:" << QString::fromStdString(reqStr);

    return QByteArray(reqStr.c_str(), reqStr.size());
}

bool OssLogUploader::uploadFileToOss(const QString &ossUrl, const QString &zipFilePath) {
    FILE *fp = fopen(zipFilePath.toUtf8().constData(), "rb");
    if (!fp) {
        qCritical() << "[uploadFileToOss] open file failed->" << zipFilePath;
        return false;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (fileSize <= 0) {
        qCritical() << "[uploadFileToOss] file null";
        fclose(fp);
        return false;
    }

    CURL *curl = curl_easy_init();
    if (!curl) {
        fclose(fp);
        qCritical() << "[uploadFileToOss] curl_easy_init failed";
        return false;
    }

    struct curl_slist *headers = 0;
    headers = curl_slist_append(headers, "clientType: device");

    QString userAgent = "User-Agent: Flashforge-3DPrinter/"
                        + QString("5.2.0 20261110").section(' ', 0, 0).trimmed()
                        + " (AD5MP;" + QString::fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()) + ")";
    headers = curl_slist_append(headers, userAgent.toStdString().c_str());
    headers = curl_slist_append(headers, "Content-Type: application/zip");

    curl_easy_setopt(curl, CURLOPT_URL, ossUrl.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_PUT, 1L);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    curl_easy_setopt(curl, CURLOPT_READDATA, fp);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, onReadFileData);
    curl_easy_setopt(curl, CURLOPT_INFILESIZE_LARGE, static_cast<curl_off_t>(fileSize));
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);

    CURLcode res = curl_easy_perform(curl);
    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    qCritical() << "uploadFileToOss:"
             << "\n  ossUrl: " << ossUrl
             << "\n  filePath: " << zipFilePath
             << "\n  fileSize: " << fileSize
             << "\n  res: " << res
             << "\n  httpCode: " << httpCode
             << "\n  ";

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    fclose(fp);

    bool ok = false;
    if (res == CURLE_OK && (httpCode == 200 || httpCode == 204)) {
        qCritical() << "../source/app/OssLogUploader.cpp" << "uploadFileToOss" << "[OSS upload] sucess!";
        ok = true;
    } else {
        qCritical() << "../source/app/OssLogUploader.cpp" << "uploadFileToOss" << "[OSS upload] failed!";
    }
    return ok;
}

// ADDRESS: FIRMWAREEXE 0x0025f684
// SYMBOL: _ZN14OssLogUploader19notifyUploadSuccessERK7QStringS2_S2_S0_
bool OssLogUploader::notifyUploadSuccess(const QString &key, const QString &source,
                                         const QString &bucket, QString authToken) {
    CURL *curl = curl_easy_init();
    if (!curl) {
        qDebug() << "notifyUploadSuccess: " << "\n  curl_easy_init error: ";
        return false;
    }

    std::string response;
    Json::Value reqObj;
    reqObj["key"] = key.toUtf8().constData();
    reqObj["source"] = source.toUtf8().constData();
    reqObj["bucket"] = bucket.toUtf8().constData();

    Json::FastWriter writer;
    writer.omitEndingLineFeed();
    std::string reqStr = writer.write(reqObj);
    QByteArray postData(reqStr.data(), reqStr.size());

    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl()) +
                  "/api/v3/model/log/upload";
    qCritical() << "notifyUploadSuccess:"
                << "\n  url: " << url
                << "\n  reqStr: " << QString::fromStdString(reqStr)
                << "\n  authToken: " << authToken;

    struct curl_slist *headers = 0;
    headers = curl_slist_append(headers, "clientType: device");
    QByteArray tokenHdr = "authToken: " + authToken.toUtf8();
    headers = curl_slist_append(headers, tokenHdr.constData());

    QString userAgent = "User-Agent: Flashforge-3DPrinter/"
                        + QString("5.2.0 20261110").section(' ', 0, 0).trimmed()
                        + " (AD5MP;" + QString::fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()) + ")";
    headers = curl_slist_append(headers, userAgent.toStdString().c_str());
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.constData());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(postData.size()));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, onWriteData);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        qDebug() << "notifyUploadSuccess: " << "\n  curl error: " << curl_easy_strerror(res);
    }

    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    qCritical() << "notifyUploadSuccess:"
                << "\n  resp: " << QString::fromStdString(response)
                << "\n  httpCode: " << httpCode
                << "\n  ";
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    bool ok = (res == CURLE_OK && httpCode == 200);
    if (ok) {
        qCritical() << "notifyUploadSuccess: sucess!";
    } else {
        qCritical() << "notifyUploadSuccess: failed!";
    }
    return ok;
}

bool OssLogUploader::requestEncryptConfig(const QString &fileName, QString &ossUrl, QString &s2, QString &s3, QString &s4) {
    CURL *curl = curl_easy_init();
    if (!curl) {
        qDebug() << "curl 初始化失败";
        return false;
    }

    std::string response;
    QByteArray postData = makeRequestData(fileName);
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl()) +
                  "/api/v3/model/upload/encryptConfig";

    qDebug() << "=== 请求URL ==> " << url;
    qDebug() << "=== 请求数据 ==> " << postData;

    struct curl_slist *headers = 0;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.constData());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, postData.size());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, onWriteData);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        qDebug() << "curl 执行失败：" << curl_easy_strerror(res);
    }

    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    qDebug() << "=== 返回结果 resp：" << QString::fromStdString(response);
    qDebug() << "=== HTTP 状态码：" << httpCode;

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK || httpCode != 200) {
        return false;
    }

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(response, root)) {
        qDebug() << "JSON parse failed";
        return false;
    }

    if (root["code"].asInt() != 0) {
        return false;
    }

    Json::Value data = root["data"];
    if (!data.isMember("items") || data["items"].empty()) {
        return false;
    }

    Json::Value item = data["items"][0];
    ossUrl = QString::fromUtf8(item["url"].asCString());
    s2 = QString::fromUtf8(item["key"].asCString());
    s3 = QString::fromUtf8(item["source"].asCString());
    s4 = QString::fromUtf8(data["bucket"].asCString());
    return true;
}

bool OssLogUploader::uploadLogFile(const QString &zipFilePath, QString authToken) {
    QFileInfo fileInfo(zipFilePath);
    QString fileName = fileInfo.fileName();
    qDebug() << "uploadLogFile:"
             << "\n  zipFilePath:" << zipFilePath
             << "\n  fileName:" << fileName
             << "\n  authToken:" << authToken;

    QString ossUrl, s2, s3, s4;
    if (!requestEncryptConfig(fileName, ossUrl, s2, s3, s4)) {
        qDebug() << "uploadLogFile: Failed to obtain the encrypted configuration.";
        return false;
    }

    qDebug() << "uploadLogFile:" << "\n Successfully obtained the OSS configuration:" << ossUrl;
    if (!uploadFileToOss(ossUrl, zipFilePath)) {
        return false;
    }
    return notifyUploadSuccess(s2, s3, s4, authToken);
}
