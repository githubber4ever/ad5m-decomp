#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <alibabacloud/oss/OssClient.h>
#include <cstdint>
#include <iostream>
#include <string>

static const char *__attribute__((used)) s_rodata_anchor_oss_rm() { return __func__; }

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class AppClient : public QObject {
    uint8_t pad08[0x228 - sizeof(QObject)];
    std::string m_ossAccessKeySecret;
    std::string m_ossAccessKeyId;
    std::string m_ossBucket;
    std::string m_ossEndpoint;

public:
    void ossRemoveLocalFileList();
};

// Draft for 0x001cf7d8 (_ZN9AppClient22ossRemoveLocalFileListEv)
void AppClient::ossRemoveLocalFileList()
{
    using namespace AlibabaCloud::OSS;
    qDebug() << "../source/app/appClient.cpp" << __func__;

    std::string scheme = "https://";
    std::string ep = m_ossEndpoint;
    std::string endpoint = scheme + ep;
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
