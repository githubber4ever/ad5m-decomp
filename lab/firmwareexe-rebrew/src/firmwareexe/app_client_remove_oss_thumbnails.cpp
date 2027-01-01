#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <alibabacloud/oss/OssClient.h>
#include <cstdint>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    Value &append(Value &&value);
    bool isNull() const;
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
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

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    AppRegInfo() {}
    AppRegInfo(const AppRegInfo &other);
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

class AppNetworkManager {
public:
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
};

class AppClient : public QObject {
    uint8_t pad08[0x228 - sizeof(QObject)];
    std::string m_ossAccessKeySecret;
    std::string m_ossAccessKeyId;
    std::string m_ossBucket;
    std::string m_ossEndpoint;
    uint8_t pad238[0x3f4 - 0x238];
    AppNetworkManager *m_netMgr;

public:
    void getAppRegInfo(AppRegInfo &info);
    std::string getBaseUrl();
    int ossInfo();
    void ossRemoveLocalFileList();
};

// Draft for 0x001cf7d8. Keep TLS certificate verification enabled.
void AppClient::ossRemoveLocalFileList()
{
    using namespace AlibabaCloud::OSS;
    qDebug() << "../source/app/appClient.cpp" << __func__;

    const std::string scheme = "https://";
    const std::string host = m_ossEndpoint;
    const std::string endpoint = scheme + host;
    const std::string accessKeyId = m_ossAccessKeyId;
    const std::string accessKeySecret = m_ossAccessKeySecret;
    const std::string bucket = m_ossBucket;
    const std::string prefix = "device/thumbnail/" + getConfigFile()->configFile()->getPrinterSerialNumber() + "/";

    InitializeSdk();
    ClientConfiguration configuration;
    configuration.verifySSL = true;
    OssClient client(endpoint, accessKeyId, accessKeySecret, configuration);
    std::string marker;
    bool truncated;
    do {
        ListObjectsRequest request(bucket);
        request.setPrefix(prefix);
        request.setMarker(marker);
        const auto outcome = client.ListObjects(request);
        if (!outcome.isSuccess()) {
            const auto &error = outcome.error();
            std::cout << "ListObjects fail" << ",code:" << error.Code()
                      << ",message:" << error.Message() << ",requestId:" << error.RequestId() << std::endl;
            break;
        }

        const auto &result = outcome.result();
        for (const auto &object : result.ObjectSummarys())
            client.DeleteObject(DeleteObjectRequest(bucket, object.Key()));
        marker = result.NextMarker();
        truncated = result.IsTruncated();
    } while (truncated);
    ShutdownSdk();
}

// Draft for 0x001c3ca4. Keep the request token and returned credentials out of logs.
int AppClient::ossInfo()
{
    AppRegInfo registration;
    getAppRegInfo(registration);
    Json::Value root;
    const std::vector<std::string> headers;
    std::string response;
    const std::string endpoint = getBaseUrl() + "/api/v2/external/truck/firmware/device/oss_access";
    const std::string query = "?deviceID=" + registration.s38 + "&authToken=" + registration.s34;
    if (m_netMgr->get(endpoint + query, headers, response) != 0) {
        qDebug() << __func__ << "app ossInfo printer failed";
        return -1;
    }
    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return -1;

    Json::Reader reader;
    if (!reader.parse(response, root, true))
        return -1;
    if (root.isMember("code") && root["code"].isInt() && root["code"].asInt() != 0)
        return -1;

    Json::Value data;
    if (root.isMember("data") && root["data"].isObject())
        data = root["data"];
    if (data.isMember("accessKeySecret") && data["accessKeySecret"].isString())
        m_ossAccessKeySecret = data["accessKeySecret"].asString();
    if (data.isMember("accessKeyID") && data["accessKeyID"].isString())
        m_ossAccessKeyId = data["accessKeyID"].asString();
    if (data.isMember("bucket") && data["bucket"].isString())
        m_ossBucket = data["bucket"].asString();
    if (data.isMember("endpoint") && data["endpoint"].isString())
        m_ossEndpoint = data["endpoint"].asString();

    return m_ossAccessKeySecret.empty() || m_ossAccessKeyId.empty() ||
           m_ossBucket.empty() || m_ossEndpoint.empty() ? -1 : 0;
}
