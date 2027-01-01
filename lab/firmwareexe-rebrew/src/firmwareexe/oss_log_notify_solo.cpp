#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

extern "C" {
enum CURLcode {
    CURLE_OK = 0,
    CURLE_OUT_OF_MEMORY = 27
};
typedef void CURL;
struct curl_slist {
    char *data;
    struct curl_slist *next;
};
enum {
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_POSTFIELDS = 10015,
    CURLOPT_HTTPHEADER = 10023,
    CURLOPT_TIMEOUT = 13,
    CURLOPT_POST = 47,
    CURLOPT_POSTFIELDSIZE = 60,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_PROTOCOLS = 181,
    CURLOPT_WRITEFUNCTION = 20011,
    CURLPROTO_HTTPS = 2,
    CURLINFO_RESPONSE_CODE = 0x200002
};
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
CURLcode curl_easy_getinfo(CURL *curl, int info, ...);
void curl_easy_cleanup(CURL *curl);
const char *curl_easy_strerror(CURLcode code);
curl_slist *curl_slist_append(curl_slist *list, const char *data);
void curl_slist_free_all(curl_slist *list);
}

#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <string>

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
    Value &append(Value &&value);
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
} // namespace Json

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
    bool notifyUploadSuccess(const QString &key, const QString &source,
                             const QString &bucket, QString authToken);
};

static size_t appendResponse(char *buffer, size_t size, size_t count, void *context)
{
    if (size != 0 && count > std::numeric_limits<size_t>::max() / size)
        return 0;
    const size_t length = size * count;
    try {
        static_cast<std::string *>(context)->append(buffer, length);
        return length;
    } catch (...) {
        return 0;
    }
}

// Draft for 0x0025f684. Keep TLS verification and omit credential logging.
bool OssLogUploader::notifyUploadSuccess(const QString &key, const QString &source,
                                         const QString &bucket, QString authToken)
{
    CURL *curl = curl_easy_init();
    if (!curl) {
        qCritical() << "notifyUploadSuccess: curl_easy_init error";
        return false;
    }

    Json::Value request;
    request["key"] = key.toUtf8().constData();
    request["source"] = source.toUtf8().constData();
    request["bucket"] = bucket.toUtf8().constData();
    Json::FastWriter writer;
    writer.omitEndingLineFeed();
    const std::string body = writer.write(request);
    const QByteArray postData(body.data(), body.size());
    const QString endpoint = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl()) +
                             "/api/v3/model/log/upload";
    const QByteArray url = endpoint.toUtf8();

    if (authToken.contains('\r') || authToken.contains('\n') || authToken.contains(QChar(ushort(0)))) {
        if (curl) curl_easy_cleanup(curl);
        return false;
    }
    const QByteArray tokenHeader = QByteArray("authToken: ") + authToken.toUtf8();
    const QString version = QString("5.2.0 20261110").section(' ', 0, 0).trimmed();
    const QString serial = QString::fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber());
    const QByteArray userAgent = (QString("User-Agent: Flashforge-3DPrinter/") + version +
                                  " (AD5MP;" + serial + ")").toAscii();
    const char *const headerValues[] = {
        "clientType: device",
        tokenHeader.constData(),
        userAgent.constData(),
        "Content-Type: application/json",
    };

    curl_slist *headers = nullptr;
    for (const char *value : headerValues) {
        curl_slist *list = curl_slist_append(headers, value);
        if (!list) {
            if (headers) curl_slist_free_all(headers);
            if (curl) curl_easy_cleanup(curl);
            return false;
        }
        headers = list;
    }

    std::string response;
    curl_easy_setopt(curl, CURLOPT_URL, url.constData());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.constData());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(postData.size()));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, appendResponse);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    if (curl_easy_setopt(curl, CURLOPT_PROTOCOLS, static_cast<long>(CURLPROTO_HTTPS)) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L) != CURLE_OK) {
        if (headers) curl_slist_free_all(headers);
        if (curl) curl_easy_cleanup(curl);
        return false;
    }
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    const CURLcode result = curl_easy_perform(curl);
    long status = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
    if (headers) curl_slist_free_all(headers);
    if (curl) curl_easy_cleanup(curl);
    if (result != CURLE_OK) {
        qCritical() << "notifyUploadSuccess:" << curl_easy_strerror(result);
        return false;
    }
    qDebug() << "notifyUploadSuccess: HTTP status" << status;
    return status == 200;
}
