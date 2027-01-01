#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <string>
#include <unistd.h>
#include <vector>

namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
};
} // namespace ffsdk

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_Downloading = 14,
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
};

struct GcodeFileInfo {
    int f00;           // +0x00 printingTime
    int f04;           // +0x04 gcodeToolCnt
    int f08;           // +0x08 useMatlStation
    uint8_t pad0c[0x10];
    float arr2[4];     // +0x1c..+0x2b
    float f2c;         // +0x2c totalFilamentWeight
    QString s30;       // +0x30 fileName
    QString s34;       // +0x34 materialColor
    QString s38;       // +0x38 materialName
};

class PrintList {
public:
    static PrintList *getInstance();
    bool getFileIfsEnable(QString fileName);
    QString getFileSlotId(QString fileName);
};

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(unsigned long long value);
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

struct AppDownloadInfo {
    std::string jobId;
    std::string filepath;
    std::string filename;
    std::string thumbPath;
    std::string digest;
    bool printNow;
    bool leveling;
    AppDownloadInfo(const AppDownloadInfo &o)
        : jobId(o.jobId), filepath(o.filepath), filename(o.filename),
          thumbPath(o.thumbPath), digest(o.digest),
          printNow(o.printNow), leveling(o.leveling) {}
    ~AppDownloadInfo();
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
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCallback)(void *, double, double, double, double), void *context);
};

void *appDownloadFileThread(void *argument);
void *downloadUserInfoThread(void *arg);
int appDownloadProgress(void *context, double, double, double, double);

class AppClient : public QObject {
    friend void *appDownloadFileThread(void *argument);
    friend void *downloadUserInfoThread(void *arg);
    uint8_t pad08[0x198 - sizeof(QObject)];
    AppDownloadInfo m_downloadInfo;     // +0x198
    uint8_t pad1b0[0x228 - 0x1b0];
    std::string m_ossAccessKeySecret;   // +0x228
    std::string m_ossAccessKeyId;       // +0x22c
    std::string m_ossBucket;            // +0x230
    std::string m_ossEndpoint;          // +0x234
    uint8_t pad238[0x26a - 0x238];
    bool m_isDownloading;               // +0x26a
    uint8_t pad26b[0x26d - 0x26b];
    std::atomic<bool> m_needRebind;     // +0x26d
    uint8_t pad26e[0x29c - 0x26e];
    HttpCmdManager *m_httpCmdMgr;       // +0x29c
    uint8_t pad2a0[0x2fc - 0x2a0];
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    uint8_t pad300[0x3f4 - 0x300];
    AppNetworkManager *m_netMgr;        // +0x3f4
    uint8_t pad3f8[0x424 - 0x3f8];
    std::string m_storageUrl;           // +0x424

public:
    void getAppRegInfo(AppRegInfo &info);
    int setAppRegInfo(AppRegInfo &info);
    std::string getBaseUrl();
    int reportPrintJobReturn(const std::string &id, const std::string &result, const std::string &error);
    void startPrintFile(QString path, bool printNow, bool leveling);
    void reportJobDownload(const std::string &id, const std::string &status,
                           int percentage, const std::string &error);
    void emitCloudDownloadProgressShow(QString title, QString message);
    void emitCloudDownloadErrorDialogShow(QString title, QString message);
    void emitRegisterSuccess();
    void sig_cloudDownloadProgressClose();
    void sig_DownloadUserFail();
    void sig_DownloadUserSuccess();
    Json::Value getGcodeDetail(GcodeFileInfo info);
    int appRegisterPrinter();
    int getUserInfo();
    int ossInfo();
};

// CTX-copy of 0x001b2cbc (original in app_client_get_gcode_detail.cpp)
Json::Value AppClient::getGcodeDetail(GcodeFileInfo info)
{
    Json::Value detail(Json::nullValue);
    detail["name"] = ffsdk::FileManager::fileName(info.s30.toStdString());
    detail["printingTime"] = info.f00;
    detail["totalFilamentWeight"] = static_cast<double>(info.f2c);
    Json::Value datas;
    datas = Json::Value(Json::arrayValue);
    bool ifs = PrintList::getInstance()->getFileIfsEnable(info.s30);
    detail["useMatlStation"] = (info.f04 > 0 && ifs);
    detail["gcodeToolCnt"] = info.f04;
    Json::Value item(Json::nullValue);
    QString slotIds = PrintList::getInstance()->getFileSlotId(info.s30);
    for (int i = 0; i < 1; ++i) {
        if (info.f08 & (1 << i)) {
            std::string color = info.s34.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
            std::string mat = info.s38.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
            QString slot = slotIds.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed();
            item["toolID"] = 0;
            item["slotID"] = slot.toInt();
            item["materialName"] = mat;
            item["materialColor"] = color;
            item["filamentWeight"] = static_cast<double>(info.arr2[0]);
            datas[i] = item;
        }
    }
    detail["gcodeToolDatas"] = datas;
    detail["storageUrl"] = m_storageUrl;
    return detail;
}

// CTX-copy of 0x001b7d34 (original in app_download_user_info.cpp)
void *downloadUserInfoThread(void *arg)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << "start";
    AppClient *client = static_cast<AppClient *>(arg);
    AppRegInfo info;
    client->getAppRegInfo(info);
    QString fileName = QString().fromStdString(info.s24);
    fileName = fileName.split("/").last();
    if (fileName.isEmpty()) {
        client->sig_DownloadUserFail();
        qDebug() << "../source/app/appClient.cpp" << __func__ << " fail";
        return nullptr;
    }
    std::string savePath = QString("/root/").toStdString() + fileName.toStdString();
    std::string tmpPath = savePath + ".tmp";
    int ret = client->m_netMgr->download(info.s24, tmpPath, nullptr, client);
    if (ret < 0 || std::rename(tmpPath.c_str(), savePath.c_str()) != 0) {
        std::string cmd = "rm -f " + tmpPath;
        std::system(cmd.c_str());
        client->sig_DownloadUserFail();
        qDebug() << __func__ << 1232 << " fail, ret: " << ret;
    } else {
        client->sig_DownloadUserSuccess();
        qDebug() << "../source/app/appClient.cpp" << __func__ << " success";
    }
    return nullptr;
}

// CTX-copy of 0x001baf18 (original in app_client_register_printer.cpp)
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

// CTX-copy of 0x001bbebc (original in app_client_get_user_info.cpp)
int AppClient::getUserInfo()
{
    AppRegInfo info;
    getAppRegInfo(info);
    if (info.s08.empty() || info.s0c.empty() || info.s10.empty() ||
        info.s30.empty() || info.s18.empty()) {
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
    const std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string response;
    const std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/register";
    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    const int postRet = m_netMgr->post(url, headers, body, response);
    qDebug() << __func__ << "register rsp: " << QString().fromStdString(response);
    if (postRet != 0) {
        qDebug() << __func__ << "app register printer failed";
        return -1;
    }

    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return -1;

    Json::Reader reader;
    if (!reader.parse(response, root, true))
        return -1;
    int ret = -1;
    if (root.isMember("code") && root["code"].isInt()) {
        const int code = root["code"].asInt();
        if (code != 0) {
            if (code == 110003 && !getConfigFile()->configFile()->getUserName().empty()) {
                getConfigFile()->configFile()->setUserInfo("", "");
                return -2;
            }
            return -1;
        }
    }

    Json::Value data;
    if (root.isMember("data") && root["data"].isObject())
        data = root["data"];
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
            if (topics[static_cast<int>(i)].isString()) {
                if (i == 0)
                    info.s78 = topics[static_cast<int>(i)].asString();
                else
                    info.s7c = topics[static_cast<int>(i)].asString();
            }
        }
    }
    getConfigFile()->configFile()->setUserInfo(info.s24, info.s20);
    setAppRegInfo(info);
    if (m_httpCmdMgr != nullptr)
        m_httpCmdMgr->updateAuthToken(info.s34);
    return ret;
}

// Draft for 0x001beafc (_Z21appDownloadFileThreadPv)
void *appDownloadFileThread(void *argument)
{
    AppClient *client = static_cast<AppClient *>(argument);
    AppDownloadInfo info = client->m_downloadInfo;

    std::system("echo 3 > /proc/sys/vm/drop_caches");
    std::string destination = QString("/data").toStdString() + "/" + info.filename;
    qDebug() << __func__ << "url: " << QString::fromStdString(info.filepath);
    qDebug() << __func__ << "save disk: " << QString::fromStdString(destination);
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Downloading);
    if (info.filepath.empty() || info.filename.empty()) {
        client->emitCloudDownloadErrorDialogShow(QString(), QObject::tr("Fail to download model"));
        client->reportJobDownload(info.jobId, "failed", 0, "E0002");
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        return nullptr;
    }

    client->reportJobDownload(info.jobId, "downloading", 0, "");
    client->emitCloudDownloadProgressShow(QString::fromStdString(info.filename),
                                          QObject::tr("Cloud tasks downloading..."));

    if (client->m_netMgr->download(info.filepath, destination, appDownloadProgress, client) >= 0) {
        sync();
        client->reportJobDownload(info.jobId, "success", 100, "");
        client->m_isDownloading = false;
        client->sig_cloudDownloadProgressClose();
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        client->startPrintFile(QString::fromStdString(destination), info.printNow, info.leveling);
        client->reportPrintJobReturn(info.jobId, "success", "");
        qCritical() << "App download: " << QString().fromStdString(destination) << "\n";
    } else {
        std::string cmd = "rm -f " + destination;
        std::system(cmd.c_str());
        client->sig_cloudDownloadProgressClose();
        client->emitCloudDownloadErrorDialogShow(QString(), QObject::tr("Fail to download model"));
        client->reportJobDownload(info.jobId, "failed", 0, "E0003");
        std::system("echo 3 > /proc/sys/vm/drop_caches");
    }
    return nullptr;
}

// Draft for 0x001c3ca4 (_ZN9AppClient7ossInfoEv). Keep request tokens and credentials out of logs.
int AppClient::ossInfo()
{
    AppRegInfo registration;
    getAppRegInfo(registration);
    Json::Value root;
    const std::vector<std::string> headers;
    std::string response;
    const std::string endpoint = getBaseUrl() + "/api/v2/external/truck/firmware/device/oss_access";
    const std::string query = "?deviceID=" + registration.s38 + "&authToken=" + registration.s34;
    qDebug() << __func__ << "url: " << QString().fromStdString(endpoint + query);
    int ret = m_netMgr->get(endpoint + query, headers, response);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(response);
    if (ret != 0) {
        qDebug() << __func__ << "app ossInfo printer failed";
        return -1;
    }
    if (QString().fromStdString(response).indexOf("page not found") != -1)
        return -1;
    if (response.empty())
        return -1;

    Json::Reader reader;
    if (!reader.parse(response, root, true))
        return -1;
    if (root.isMember("code") && root["code"].isInt() && root["code"].asInt() != 0) {
        if (root.isMember("msg") && root["msg"].isString()) {
            std::string msg = root["msg"].asString();
        }
        return -1;
    }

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

    if (m_ossAccessKeySecret.empty() || m_ossAccessKeyId.empty() ||
        m_ossBucket.empty() || m_ossEndpoint.empty())
        return -1;

    qDebug() << "../source/app/appClient.cpp" << __func__ << "m_ossAccessKeySecret: " << QString().fromStdString(m_ossAccessKeySecret);
    qDebug() << "../source/app/appClient.cpp" << __func__ << "m_ossAccessKeyId: " << QString().fromStdString(m_ossAccessKeyId);
    qDebug() << "../source/app/appClient.cpp" << __func__ << "m_ossBucket: " << QString().fromStdString(m_ossBucket);
    qDebug() << "../source/app/appClient.cpp" << __func__ << "m_ossEndpoint: " << QString().fromStdString(m_ossEndpoint);
    return 0;
}
