#include <QCryptographicHash>
#include <QUuid>
#include <QTimer>
#include <sys/statfs.h>
#include <QtCore/QBuffer>
#include <QtCore/QCoreApplication>
#include <ctime>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QFileInfo>
#include <QtCore/QStringList>
#include <QtCore/QUrl>
#include <QtGui/QDialog>
#include <QtGui/QImage>
#include <QtGui/QPixmap>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <functional>
#include <list>
#include <map>
#include <memory>
static const QString ICON_PATH = ":/res/icon/";
#include <iostream>
#include <mutex>
#include <new>
#include <pthread.h>
#include <string>
#include <unistd.h>
#include <vector>

extern "C" {
typedef void CURL;
typedef int CURLcode;
CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
CURLcode curl_easy_getinfo(CURL *curl, int info, ...);
struct curl_slist;
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
void curl_slist_free_all(struct curl_slist *list);
size_t curlWriteDiscard(void *ptr, size_t size, size_t nmemb, void *stream);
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


struct thumbnailMgr {
    QString name;
    QString thumPath;
    QString objectName;
    QString ossUrl;
};

QImage readFileGetImage(const QString &filePath, int width, int height, bool flag);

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
    uint8_t pad[0x30];
    bool verifySSL;
    uint8_t pad2[0x64 - 0x31];
    ClientConfiguration();
    ~ClientConfiguration();
};
class ServiceRequest {
public:
    virtual ~ServiceRequest() = default;
    void setTransferProgress(const TransferProgress &arg);
protected:
    int flags_;
    std::string path_;
    std::function<std::shared_ptr<std::iostream>()> responseStreamFactory_;
    TransferProgress transferProgress_;
};
class OssRequest : public ServiceRequest {
public:
    OssRequest(const std::string &bucket, const std::string &key);
    virtual ~OssRequest() = default;
protected:
    std::string bucket_;
    std::string key_;
};
class OssBucketRequest : public OssRequest {
public:
    explicit OssBucketRequest(const std::string &bucket) : OssRequest(bucket, "") {}
    virtual ~OssBucketRequest() = default;
};
class OssObjectRequest : public OssRequest {
public:
    OssObjectRequest(const std::string &bucket, const std::string &key)
        : OssRequest(bucket, key), requestPayer_(0), versionId_() {}
    virtual ~OssObjectRequest() = default;
protected:
    int requestPayer_;
    std::string versionId_;
};
class OssResult {
public:
    virtual ~OssResult() = default;
protected:
    bool parseDone_;
    std::string requestId_;
};
class OssObjectResult : public OssResult {
public:
    virtual ~OssObjectResult() = default;
protected:
    std::string versionId_;
};
class DeleteObjectResult : public OssObjectResult {
public:
    bool deleteMarker_;
};
class ObjectMetaData {
public:
    ObjectMetaData() = default;
private:
    HeaderCollection userMetaData_;
    HeaderCollection metaData_;
};
class PutObjectRequest : public OssObjectRequest {
public:
    PutObjectRequest(const std::string &bucket, const std::string &key,
                     const std::shared_ptr<std::iostream> &content);
    virtual ~PutObjectRequest() = default;
private:
    std::shared_ptr<std::iostream> content_;
    ObjectMetaData metaData_;
};
class OssError {
public:
    std::string code_;
    std::string message_;
    std::string requestId_;
    std::string host_;
    ~OssError() = default;
    const std::string &Code() const { return code_; }
    const std::string &Message() const { return message_; }
    const std::string &RequestId() const { return requestId_; }
};
class PutObjectResult : public OssObjectResult {
public:
    virtual ~PutObjectResult() {}
    const std::string &ETag() const { return eTag_; }
private:
    std::string eTag_;
    uint64_t crc64_;
    std::shared_ptr<std::iostream> content_;
};
struct PutObjectOutcome {
    bool success_;
    OssError error_;
    PutObjectResult result_;
    bool isSuccess() const { return success_; }
    const OssError &error() const { return error_; }
    const PutObjectResult &result() const { return result_; }
};
class ObjectSummary {
public:
    std::string key_;
    std::string eTag_;
    int64_t size_;
    std::string lastModified_;
    std::string storageClass_;
    std::string type_;
    std::string ownerId_;
    std::string ownerDisplayName_;
    const std::string &Key() const { return key_; }
};
class ListObjectsResult : public OssResult {
public:
    std::string name_;
    std::string prefix_;
    std::string marker_;
    std::string delimiter_;
    std::string nextMarker_;
    std::string encodingType_;
    bool isTruncated_;
    int maxKeys_;
    std::vector<std::string> commonPrefixes_;
    std::vector<ObjectSummary> objectSummarys_;
    const std::vector<ObjectSummary> &ObjectSummarys() const { return objectSummarys_; }
    const std::string &NextMarker() const { return nextMarker_; }
    bool IsTruncated() const { return isTruncated_; }
};
class ListObjectsRequest : public OssBucketRequest {
public:
    std::string delimiter_;
    bool delimiterIsSet_;
    std::string marker_;
    bool markerIsSet_;
    int maxKeys_;
    bool maxKeysIsSet_;
    std::string prefix_;
    bool prefixIsSet_;
    std::string encodingType_;
    bool encodingTypeIsSet_;
    int requestPayer_;
    ListObjectsRequest(const std::string &bucket)
        : OssBucketRequest(bucket),
          delimiterIsSet_(false),
          markerIsSet_(false),
          maxKeysIsSet_(false),
          prefixIsSet_(false),
          encodingTypeIsSet_(false),
          requestPayer_(0) {}
    ~ListObjectsRequest() = default;
    void setPrefix(const std::string &prefix) { prefix_ = prefix; prefixIsSet_ = true; }
    void setMarker(const std::string &marker) { marker_ = marker; markerIsSet_ = true; }
};
class DeleteObjectRequest : public OssObjectRequest {
public:
    DeleteObjectRequest(const std::string &bucket, const std::string &key)
        : OssObjectRequest(bucket, key) {}
    ~DeleteObjectRequest() = default;
};
struct ListObjectsOutcome {
    bool success_;
    OssError error_;
    ListObjectsResult result_;
    bool isSuccess() const { return success_; }
    const OssError &error() const { return error_; }
    const ListObjectsResult &result() const { return result_; }
    ~ListObjectsOutcome() = default;
};
struct DeleteObjectOutcome {
    bool success_;
    OssError error_;
    DeleteObjectResult result_;
    ~DeleteObjectOutcome() = default;
};
class OssClient {
public:
    uint8_t pad[0x0c];
    OssClient(const std::string &endpoint, const std::string &accessKeyId,
              const std::string &accessKeySecret, const ClientConfiguration &configuration);
    ~OssClient();
    PutObjectOutcome PutObject(const PutObjectRequest &request) const;
    ListObjectsOutcome ListObjects(const ListObjectsRequest &request) const;
    DeleteObjectOutcome DeleteObject(const DeleteObjectRequest &request) const;
};
void InitializeSdk();
void ShutdownSdk();
} // namespace OSS
} // namespace AlibabaCloud

namespace ffsdk {
enum FileType { TYPE_NONE, TYPE_FILE, TYPE_DIR };

struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};

class FileManager {
public:
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb = std::function<void(int, int)>());
    static bool removeDir(const std::string &path, bool recursive = true);
    static std::string fileName(const std::string &path);
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
};

class Mutex {
    pthread_mutex_t native_;
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

class MutexLocker {
    Mutex *m_;
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    void unlock();
};
} // namespace ffsdk

struct compare_character_time {
    bool operator()(const ffsdk::FileInfo &left, const ffsdk::FileInfo &right) const
    {
        return left.mtime < right.mtime;
    }
};


enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_Busy = 1,
    Machine_Status_Pause = 2,
    Machine_Status_Pausing = 3,
    Machine_Status_Canceling = 4,
    Machine_Status_Printing = 5,
    Machine_Status_Heating = 6,
    Machine_Status_Printing7 = 7,
    Machine_Status_Error = 8,
    Machine_Status_Cancel = 9,
    Machine_Status_CalibrateDoing = 10,
    Machine_Status_Ready11 = 11,
    Machine_Status_Ready12 = 12,
    Machine_Status_Completed = 13,
    Machine_Status_Downloading = 14,
    Machine_Status_CloudSlicing = 15,
    Machine_Status_Sending = 16,
    Machine_Status_Unzipping = 17
};

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
};

namespace WIFINAMESPACE { class Wifi { public: void checkAndSetWifiCountry(); }; }
class ServerListener;
class MainWindow {
public:
    static MainWindow *instMainWindow;
    Machine_Status getMainMachineStatus();
    void setMainMachineStatus(Machine_Status status);
    QString getErrorCode();
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    float getTvocValue();
    void actionVideoStream(std::string action);
    void setOpenLed(bool open);
    void mainDoCircleFanControl(std::string a, std::string b);
    void mainDoCalibration(std::string a, std::string b);
    void setPrinterName();
    ServerListener *m_serverListener;
    uint8_t pad_cam[0x20];
    bool m_cameraExist;
    QString getPrintFileName();
    QString getMainNetworkIp();
    uint8_t pad_mw0[0x160 - 0x28];
    QString m_streamAddr;
    QString m_hlsStreamAddr;
    uint8_t pad_mw1[0x1b4 - 0x168];
    WIFINAMESPACE::Wifi *m_wifi;
    int m_i1b8;
    int m_i1bc;
    bool m_b1c0;
    uint8_t pad_mw2[3];
    float m_f1c4;
};

struct EXCLUDE_OBJECT {
    std::string name;
    uint8_t pad_04[0x0c];
    bool excluded;
};


struct PrintSetInfo {
    std::string m_s0;
    int m_pad04, m_pad08;
    int m_layer, m_f10, m_f14, m_f18, m_f1c;
    float m_f20;
    int m_chamberFan, m_f28;
    float m_f2c;
    std::string m_s1, m_s2;
    ~PrintSetInfo() {}
};
static_assert(sizeof(PrintSetInfo) == 0x38, "PrintSetInfo size");

class Print {
    uint8_t pad00[0x110];
public:
    static Print *instPrint;
    enum State { Playing = 2, Paused = 4 };
    State m_printState;
    uint8_t pad114[0x424 - 0x114];
    QList<EXCLUDE_OBJECT> m_excludeObjects;
    void mainDoPrintSetControl(float offset, int speed, int chamber, int cooling);
    void getPrintSetInfo(PrintSetInfo &info);
};

struct GcodeFileInfo {
    int f00;           // +0x00 printingTime
    int f04;           // +0x04 gcodeToolCnt
    int f08;           // +0x08 useMatlStation
    uint8_t pad0c[0x10];
    float arr2[4];     // +0x1c..+0x2b (arr2[0] = filamentWeight)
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
    GcodeFileInfo getFileInfoOrParse(const QString &filePath);
    GcodeFileInfo getFileInfo(const QString &name);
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
    Value(long long value);
    Value(unsigned long long value);
    Value(double value);
    Value(bool value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    Value &append(const Value &value);
    Value &append(Value &&value);
    bool isNull() const;
    bool isMember(const char *key) const;
    bool isMember(const std::string &key) const;
    bool empty() const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
    bool isArray() const;
    unsigned int size() const;
    int asInt() const;
    int64_t asInt64() const;
    bool asBool() const;
    float asFloat() const;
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

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
    AppPrintingInfo() {}
    ~AppPrintingInfo() {}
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

struct AppDownloadInfo {
    std::string jobId;
    std::string filepath;
    std::string filename;
    std::string thumbPath;
    std::string digest;
    bool printNow;
    bool leveling;
    AppDownloadInfo() {}
    AppDownloadInfo(const AppDownloadInfo &o)
        : jobId(o.jobId), filepath(o.filepath), filename(o.filename),
          thumbPath(o.thumbPath), digest(o.digest),
          printNow(o.printNow), leveling(o.leveling) {}
    ~AppDownloadInfo() {}
};

struct AppDelayVideoInfo {
    std::string jobID;     // +0x00
    std::string authToken; // +0x04
    std::string s2;        // +0x08
    std::string deviceId;  // +0x0c
    std::string s4;        // +0x10
};
static_assert(sizeof(AppDelayVideoInfo) == 0x14, "AppDelayVideoInfo size");

struct AppLocalIDInfo {
    std::string token;
    std::string thumb;
    std::string sn;
    std::string filename;
    AppLocalIDInfo() {}
    AppLocalIDInfo(const AppLocalIDInfo &o)
        : token(o.token), thumb(o.thumb), sn(o.sn), filename(o.filename) {}
    ~AppLocalIDInfo() {}
};

struct OssUploadInfo {
    std::string accessKeySecret;
    std::string accessKeyId;
    std::string bucket;
    std::string endpoint;
    OssUploadInfo() {}
    ~OssUploadInfo();
};

struct NimRegInfo {
    std::string a, b;
    int64_t id;
    std::string c, d, e;
    NimRegInfo() {}
    ~NimRegInfo();
};

static_assert(sizeof(AppRegInfo) == 0x80, "AppRegInfo size");
static_assert(sizeof(AppPrintingInfo) == 0x54, "AppPrintingInfo size");
static_assert(sizeof(AppPostStatus) == 0x108, "AppPostStatus size");
static_assert(sizeof(AppLocalIDInfo) == 0x10, "AppLocalIDInfo size");
static_assert(sizeof(ffsdk::FileInfo) == 0x14, "FileInfo size");

class Config {
public:
    std::string getExtruderTypeInfo();
    std::string getPrinterSerialNumber();
    int64_t getCmdLastMsgId();
    std::string getUserName();
    void setUserInfo(const std::string &userImage, const std::string &userName);
    std::string getPrinterLanguage();
    int getPrinterTotalTime();
    bool getPowerStatus();
    int getPowerDelayTime();
    std::string getPrinterLocalName();
    std::string getPolarCloudSerialNo();
    std::string getFlashCloudRegCode();
    void setPowerStatus(bool on);
    void setPowerDelayTime(int delay);
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
    bool getInternalFilter();
    bool getExternalFilter();
    float getFilamentCumulative();
    std::string getFilament();
    std::string getPlatformHealthxUrl();
    bool getLanModeStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
unsigned long long getDeviceCapability();
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

struct MqttMgrRegInfo;
class MqttManager : public QObject {
    uint8_t pad_mm[0x50];
public:
    MqttManager(QObject *parent = 0);
    ~MqttManager();
    static MqttManager &getInstance() {
        static MqttManager instance;
        return instance;
    }
    MqttMgrRegInfo getRegInfo();
    void sendTeamDataMsg(const std::string &message);
    void stopConnectMqtt();
    bool getMqttCntStatus();
    void getMqttConnectInfo();
    void setRegInfo(const MqttMgrRegInfo &info);
    void startConnectMqttAsync();
};

class HttpCmdManager : public QObject {
    uint8_t pad_hcm[0x58 - sizeof(QObject)];
public:
    HttpCmdManager(QObject *parent = 0);
    void updateAuthToken(const std::string &token);
    void ackMsg(const std::string &a, const std::string &b,
                const std::string &c, const std::string &d,
                const std::string &e);
    void stop();
    void setMqttOnline(bool online);
    void start(const std::string &baseUrl, const std::string &token, const std::string &clientId, unsigned long long lastMsgId);
};

class GlobalDomainManager : public QObject {
    uint8_t pad_gdm[0x60 - sizeof(QObject)];
public:
    GlobalDomainManager(QObject *parent = 0);
    void setDeviceInfo(const std::string &a, const std::string &b, const std::string &c);
    void stop();
    void setAccelerate(bool enable);
    void requestRefreshNow();
};

class AppNetworkManager {
    uint8_t pad_anm[0x20];
public:
    AppNetworkManager(long retryCount);
    int get(const std::string &url, std::string &response);
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCallback)(void *, double, double, double, double), void *context);
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int port);
    QString sendGcodeCmd(QString cmd, bool wait, int type, bool b1, bool b2);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    float getCurrentPrintFilamentLength();
};

void *downloadUserInfoThread(void *arg);
void *appDownloadFileThread(void *argument);
void *appLocalIDThread(void *arg);
void *appPostVideoThread(void *arg);
int appDownloadProgress(void *context, double, double, double, double);



struct FanInfo_B69 { uint8_t pad[0x20]; bool light; };
class FanRunInfo { public: FanRunInfo(); ~FanRunInfo(); FanInfo_B69 *getFanInfo(); };
namespace ffsdk {
template <class T> class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker lock(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
private:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};
template <class T> std::unique_ptr<T> Singleton<T>::m_instance;
template <class T> Mutex Singleton<T>::m_mutex;
}
class ServerListener { public: void setBindStatus(bool b); };
struct MqttMgrRegInfo {
    std::string server, sn, gTopic, mqttName, mqttPassword, deviceId, pTopic, s7, s8, s9;
    ~MqttMgrRegInfo() {}
};
void *appRegThread(void *arg);
class NimManager : public QObject {
    uint8_t pad_nm[0x38 - sizeof(QObject)];
public:
    NimManager();
    void setConnectStatus(bool status);
    bool getNimCntStatus();
    void stopConnectNim();
};
void *getUserInfoThread(void *arg);
void *uploadFileListThread(void *arg);
void *appPostStatuThread(void *arg);
void *existOutThread(void *arg);
static void *pthreadCopyLogfiles(void *arg);
void *appLocalFileListThread(void *arg);


class OssLogUploader : public QObject {
public:
    OssLogUploader(QObject *parent = 0);
    ~OssLogUploader();
    int uploadLogFile(const QString &path, QString authToken);
};

enum Icon_Type { Icon_Type_Error = 1 };
class WaitMovieDialog : public QDialog {
    uint8_t pad_wmd[0x28 - sizeof(QDialog)];
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class AppClient : public QObject {
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    friend void *downloadUserInfoThread(void *arg);
    friend void *appDownloadFileThread(void *argument);
    friend void *appLocalIDThread(void *arg);
    friend void *appPostVideoThread(void *arg);
    friend void *existOutThread(void *arg);
    friend void *getUserInfoThread(void *arg);
    friend void *appLocalFileListThread(void *arg);
    friend void *uploadFileListThread(void *arg);
    friend void *appRegThread(void *arg);
    friend void *appPostStatuThread(void *arg);
    friend int appDownloadProgress(void *ctx, double, double, double, double);
    bool m_isCnt;                       // +0x08
    uint8_t pad09[0x10 - 0x09];
    AppRegInfo m_appRegInfo;            // +0x10 (0x80 -> +0x90)
    AppPostStatus m_appPostStatus;      // +0x90 (0x108 -> +0x198)
    AppDownloadInfo m_downloadInfo;     // +0x198 (0x18 -> +0x1b0)
    AppPrintingInfo m_printingInfo;     // +0x1b0 (0x54 -> +0x204)
    AppDelayVideoInfo m_delayVideoInfo; // +0x204
    AppLocalIDInfo m_localIdInfo;       // +0x218
    OssUploadInfo m_ossInfo;            // +0x228..+0x237
    ffsdk::Mutex m_mutex238;            // +0x238
    ffsdk::Mutex m_cmdMutex;            // +0x250
    bool m_nimBind;                     // +0x268
    bool m_nimOnline;                   // +0x269
    bool m_isDownloading;               // +0x26a
    bool m_downloadingUser;             // +0x26b
    std::atomic<bool> m_stopReg;        // +0x26c
    union { std::atomic<bool> m_needRebind; std::atomic<bool> m_accountCleared; }; // +0x26d
    uint8_t pad26e[2];
    NimManager *m_nimManager;           // +0x270
    uint32_t m_pad274;                  // +0x274
    NimRegInfo m_nimInfo;               // +0x278..+0x297 (sizeof=0x20 incl. tail pad)
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdMgr;       // +0x29c
    MqttMgrRegInfo m_mqttRegInfo;       // +0x2a0..+0x2c7
    std::string m_strUploadStatus;      // +0x2c8
    std::string m_previousStatus;       // +0x2cc
    pthread_t m_tidPostStatus;          // +0x2d0
    int m_downloadProgress;             // +0x2d4
    int m_downloadState;                // +0x2d8
    bool m_quickPost;                   // +0x2dc
    uint8_t pad2dd[0x2e0 - 0x2dd];
    std::string m_baseUrl;
    pthread_mutex_t m_baseUrlMutex;
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    pthread_t m_tidReg;                 // +0x300
    pthread_mutex_t m_regMutex;         // +0x304
    pthread_mutex_t m_mutex31c;         // +0x31c
    pthread_mutex_t m_quickPostMutex;   // +0x334
    ffsdk::Mutex m_statusMutex;         // +0x34c
    ffsdk::Mutex m_newJobMutex;         // +0x364
    SerialObject *m_serial;             // +0x37c
    pthread_mutex_t m_downloadMutex;
    ffsdk::Mutex m_printingMutex;
    ffsdk::Mutex m_jobMutex;
    std::string m_jobId;
    std::string m_sliceStatus;          // +0x3cc
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t pad3d4[0x3d8 - 0x3d4];
    int64_t m_sliceTimestamp;           // +0x3d8
    QString m_videoPath;                // +0x3e0
    std::string m_s3e4;
    std::string m_s3e8;
    bool m_b3ec;                        // +0x3ec
    uint8_t pad3ed[0x3f0 - 0x3ed];
    int m_retryTimes;                   // +0x3f0
    AppNetworkManager *m_netMgr;        // +0x3f4
    QTimer *m_timer3f8;                 // +0x3f8
    int m_i3fc;                         // +0x3fc
    int m_pad400;                       // +0x400
    bool m_postStatusThreadExit;        // +0x404
    uint8_t pad405[3];
    ffsdk::Mutex m_postStatusMutex;     // +0x408
    std::string m_deviceSN;             // +0x420
    std::string m_storageUrl;           // +0x424
    Json::Value m_json428;              // +0x428
    bool m_connected;                   // +0x440
    bool m_getUserInfoRunning;          // +0x441

public:
    int getAppRegInfo(AppRegInfo &info);
    int setAppRegInfo(AppRegInfo &info);
    int getAppPostStatus(AppPostStatus &status);
    int setAppPostStatus(AppPostStatus &status);
    void getPrintingInfo(AppPrintingInfo &info);
    void setPrintingInfo(AppPrintingInfo &info);
    void setJobID(std::string id);
    std::string getBaseUrl();
    std::string timeToString(long time);
    std::string getIpAddress();
    std::string getStreamAddress();
    std::string getHlsStreamAddress();
    std::string getLightStatus();
    std::string getInternalStatus();
    std::string getExternalStatus();
    float getCumulativeFilament();
    float getDiskFree();
    int printerInfoTojson(const AppPostStatus &status, std::string &output);
    void startPrintFile(QString path, bool printNow, bool leveling);
    void reportJobDownload(const std::string &id, const std::string &status,
                           int percentage, const std::string &error);
    void emitCloudDownloadProgressShow(QString title, QString message);
    void emitCloudDownloadErrorDialogShow(QString title, QString message);
    void emitRegisterSuccess();
    void sig_cloudDownloadProgressClose();
    void sig_DownloadUserFail();
    void sig_DownloadUserSuccess();

    std::string getStatusString();
    Json::Value getGcodeDetail(GcodeFileInfo info);
    bool checkNeedUploadStatus(std::string status);
    std::string getUserThumName();
    int reportPrintJobReturn(const std::string &jobId, const std::string &result,
                             const std::string &errorCode);
    int appExistOut();
    int appRegisterPrinter();
    int getUserInfo();
    int refreshAuthToken();
    int postWithTokenRetry(const std::string &url, const std::string &body,
                           std::string &rsp, int &code);
    bool doUploadStatus(std::string status);
    int doNewjob(std::string id, std::string filepath, std::string filename,
                 std::string thumbPath, std::string digest, bool printNow, bool leveling);
    int appStartPostStatus();
    int ossInfo();
    Json::Value getGcodeListDetail(GcodeFileInfo info, std::string storageUrl,
                                   std::string storageKey);
    int fileUploadList(int mode);
    void doLocalFileUpdate();
    void ackCmdResult(const std::string &msgId, const std::string &cmdId,
                      const std::string &status, const std::string &errCode,
                      const std::string &errMsg);
    void setSliceTaskId(std::string taskId);
    void createUploadLogPthread();
    void emitNewjob(std::string id, std::string filepath, std::string filename,
                    std::string thumbPath, std::string md5, bool printNow, bool leveling);
    void emitReName(std::string name);
    void emitPowerOff(std::string mode, int afterTime);
    void emitCalibration(std::string leveling, std::string vibration);
    void emitPrintAction(std::string jobId, std::string action);
    void emitLightControl(std::string status);
    void emitStateControl(std::string status);
    void emitUpdateDetail();
    void emitCameraControl(std::string status);
    void emitCloudSliceEnd();
    void emitChangeUserInfo(std::string name, std::string avatar);
    void emitCloudSliceStart(std::string sliceTaskId);
    void emitPrintSetControl(float zOffset, int speed, int chamberFan, int coolingFan);
    void emitCircleFanControl(std::string internal, std::string external);
    void emitRemoveFromServer();
    void sig_excludeObjectsCmd(std::string objects);
    void emitCloudSliceTaskSame(std::string sliceTaskId);
    void emitTemperatureControl(int platform, int rightNozzle, int leftNozzle, int chamber);
    void emitCloudSliceCompleted();
    void emitCloudSliceQueueStart(std::string sliceTaskId, int queueNumber);
    void emitCloudSliceCancelSlice(std::string sliceTaskId);
    void emitCloudSliceQueueUpdate(int queueNumber);
    void emitCloudSliceProgressUpdate(int progress);
    void emitCloudSliceStartDeviceRet(std::string taskId, std::string ret);
    void parseResponse(std::string msg, std::string src);
    int ossSendLocalFileList(int mode);
    int ossRemoveLocalFileList();
    int logFileUpload(QString path);
    void doReName(std::string name);
    void sig_cloudDownloadProgressValue(int v);
    AppClient(const AppRegInfo &info, const std::string &url, int retryCount);
    virtual ~AppClient();
    void initData();
    void setBaseUrl(const std::string &url);
    void sig_printAction(std::string action);
    void sig_printStateClear(std::string action);
    void sig_regSuccess();
    void sigGetUserInfoResult(int res);
    void sig_cloudstartprint(QString file, bool b1, bool b2, bool b3);
    void sigConnectLost();
    void privateNoticeMsg(QString a, QString b, QString c);
    void tellMainFlashUserThum();
    void tellMainExistOut();
    void tellMainFlashMachineInfo();
    void tellMainDisconnect();
    void tellMainDisconnectFailed();
    void tellExistOutFinished();
    void appNimStop();
    void closeNim();
    int appStartRegister();
    void appFastUpdateStatus();
    void downloadUserInfo();
    void clearPrintThum();
    std::string getPrintThumUrl();
    void setRecoveryThum(QString thumUrl);
    void deleteLogFile(QString path);
    void reportJobUnzip(const std::string &jobId, const std::string &status);
    void slotAccountCleared();
    void existThread();
    void asyncGetUserInfo();
    void uploadOssFileList();
    std::string getUserName();
    void doDownloadUserSuccess();
    void doDownloadUserFail();
    void startPostStatus();
    void nimStopFromMain(bool notNetwork);
    void existOut();
    void doExistOut();
    void doConnectLost();
    void slotSPrivateNoticeMsg(std::string s1, std::string s2, std::string s3);
    void doRegionSwitchReconnect();
    void slotDomainChanged(std::string api);
    void slotCheckExistFromServer();
    void slotExistOutFinished();
    void changePrinterName();
    void threadLocalFileUpdate();
    void doChangeUserInfo(std::string name, std::string thum);
    void doNimUpdateMsg();
    void sendCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void doCloudSliceTaskSame(std::string sliceTaskId);
    void doCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void doCloudSliceCancel(std::string sliceTaskId, std::string result);
    void doDeviceSliceCancel();
    void doPrintAction(std::string id, std::string action);
    void doStateControl(std::string action);
    void doCircleFanControl(std::string a, std::string b);
    void doPrintSetControl(float offset, int speed, int chamber, int cooling);
    void doTemperatureControl(int bed, int right, int left, int chamber);
    void doPowerOff(std::string cmd, int time);
    void doLightControl(std::string status);
    void doCalibration(std::string a, std::string b);
    void doCameraControl(std::string action);
    void tellMainRegTimeOut();
    void tellMainFlashUserName();
    void tellMainClearUserThum();
    void tellMainConnect();
    void emitRetryTimes(int n);
    int setLocalPrintId(QString id, QString jobName);
    std::string getJobId();
    std::string getSliceTaskId();
    void getDelayVideoInfo(AppDelayVideoInfo &info);
    void testMqttConfigInfo();
    Json::Value getIndepMatlInfo();
    Json::Value getExcludeObjects();
    void registerTimeOut();
    void initStr();
    bool checkNetworkConnection();
    void setMqttConnectInfo(AppRegInfo info);
    void doRegSuccess();
    void doNimConnected();
    void doRemoveFromServer();
    void doNimLogoutPre();
    void doNimLogouted();
    void doNimDisconnected();
    void updatePrivateMessage(std::string id, std::string msgType);
    void slotCheckLocalPrintId();
    void setDelayVideoInfo();
    void uploadDelayVideo(QString file);
    void slotMqttMsg(std::string msg);
    void slotHttpCmdMsg(std::string msg);
    QString getFileMd5(QString filePath);
    bool getAppConnection();
    void resetGetUserInfoRunning();
    void emitGetUserInfoResult(int res);
    void emitDownloadUserFail();
    void emitDownloadUserSuccess();
    void setPostStatusThreadExit(bool exit);
    bool getPostStatusThreadExit();
    bool getQuickPost();
    void setQuickPost(bool val);
    void doNimLoginFailed();
    void tellMainNimLoginFailed();
    void systemNoticeMsg(QString a, QString b);
    void slotSystemNoticeMsg(std::string a, std::string b);
    void doExistOutFinished();
    void clearJobId();
    void setLocalFileUpdateStatus(bool status);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    void emitStartCheckMd5();
    void startCheckMd5();
    void emitEndCheckMd5();
    void endCheckMd5();
    void doStartCheckMd5();
    void doEndCheckMd5();
    void emitCloudDownloadProgressClose();
    void emitCloudDownloadProgressValue(int val);
    void sig_cloudDownloadProgressShow(QString a, QString b, bool c);
    void sig_cloudDownloadErrorDialogShow(Icon_Type t, QString msg);
};

namespace mqtt {
static const std::string VERSION_STR = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}
extern const std::string g_Base64Chars;

static inline bool is_base64(unsigned char c)
{
    return (isalnum(c) || (c == '+') || (c == '/'));
}

int base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret)
{
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];
    ret = "";
    while (in_len--) {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;
            for (i = 0; i < 4; i++)
                ret += g_Base64Chars[char_array_4[i]];
            i = 0;
        }
    }
    if (i) {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;
        for (j = 0; j < i + 1; j++)
            ret += g_Base64Chars[char_array_4[j]];
        while (i++ < 3)
            ret += '=';
    }
    return 0;
}

int base64Decode(const std::string &encoded_string, std::string &ret)
{
    int in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];
    ret = "";
    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_];
        in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++)
                char_array_4[i] = g_Base64Chars.find(char_array_4[i]);
            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
            for (i = 0; i < 3; i++)
                ret += char_array_3[i];
            i = 0;
        }
    }
    if (i) {
        for (j = i; j < 4; j++)
            char_array_4[j] = 0;
        for (j = 0; j < 4; j++)
            char_array_4[j] = g_Base64Chars.find(char_array_4[j]);
        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
        for (j = 0; j < i - 1; j++)
            ret += char_array_3[j];
    }
    return 0;
}

static size_t videoOnReadFileData(void *ptr, size_t size, size_t nmemb, FILE *fp)
{
    if (!fp)
        return 0;
    return fread(ptr, size, nmemb, fp);
}

void ProgressCallback(size_t increment, int64_t transfered, int64_t total, void *userData)
{
    std::cout << "ProgressCallback[" << userData << "] => " << increment << " ," << transfered << "," << total << std::endl;
}

std::string AppClient::getBaseUrl()
{
    std::string ret;
    pthread_mutex_lock(&m_baseUrlMutex);
    ret = m_baseUrl;
    pthread_mutex_unlock(&m_baseUrlMutex);
    return ret;
}

void AppClient::setBaseUrl(const std::string &url)
{
    pthread_mutex_lock(&m_baseUrlMutex);
    m_baseUrl = url;
    pthread_mutex_unlock(&m_baseUrlMutex);
}

void AppClient::initData()
{
    m_nimInfo.c = "";
    m_nimInfo.a = "";
    m_nimInfo.b = "";
    m_nimInfo.id = 0;
    m_nimInfo.d = "";
    m_nimInfo.e = "";
    m_mqttRegInfo.server = "";
    m_mqttRegInfo.sn = "";
    m_mqttRegInfo.gTopic = "";
    m_mqttRegInfo.mqttName = "";
    m_mqttRegInfo.mqttPassword = "";
    m_mqttRegInfo.deviceId = "";
    m_mqttRegInfo.s7 = "";
    m_mqttRegInfo.s8 = "";
    m_retryTimes = 0;
    m_ossInfo.bucket = "";
    m_ossInfo.accessKeySecret = "";
    m_ossInfo.endpoint = "";
    m_ossInfo.accessKeyId = "";

    m_printingInfo.s0 = "";
    m_printingInfo.s1 = "";
    m_printingInfo.thumUrl = "";
    m_printingInfo.s3 = "";
    m_printingInfo.u0 = 0.0f;
    m_printingInfo.u1 = 0;
    m_printingInfo.u2 = 0;
    m_printingInfo.u3 = 0;
    m_printingInfo.u4 = 0;
    m_printingInfo.u5 = 0;
    m_printingInfo.u6 = 0;
    m_printingInfo.u7 = 0.0f;
    m_printingInfo.u8 = 0;
    m_printingInfo.u9 = 0;
    m_printingInfo.u10 = 0;
    m_printingInfo.u14 = 0.0f;
    m_printingInfo.u12 = 0.0f;
    m_printingInfo.u13 = 0.0f;
    m_printingInfo.s4 = "";
    m_printingInfo.s5 = "";

    m_delayVideoInfo.jobID = "";
    m_delayVideoInfo.authToken = "";
    m_delayVideoInfo.s2 = "";
    m_delayVideoInfo.deviceId = "";
    m_delayVideoInfo.s4 = "";
    m_localIdInfo.token = "";
    m_localIdInfo.thumb = "";
    m_localIdInfo.sn = "";
    m_localIdInfo.filename = "";
    m_downloadInfo.jobId = "";
    m_downloadInfo.filename = "";
    m_downloadInfo.filepath = "";
    m_storageUrl = "";

    m_appPostStatus.s00 = "";
    m_appPostStatus.s04 = "";
    m_appPostStatus.s08 = "";
    m_appPostStatus.s10 = "";
    m_appPostStatus.s0c = "";
    m_appPostStatus.s14 = "";
    m_appPostStatus.s18 = "";
    m_appPostStatus.s1c = "";
    m_appPostStatus.s20 = "";
    m_appPostStatus.s38 = "";
    m_appPostStatus.s3c = "";
    m_appPostStatus.s24 = "";
    m_appPostStatus.s28 = "";
    m_appPostStatus.s2c = "";
    m_appPostStatus.s30 = "";
    m_appPostStatus.s34 = "";
    m_appPostStatus.i40 = 0;
    m_appPostStatus.i44 = 0;
    m_appPostStatus.i48 = 0.0f;
    m_appPostStatus.i4c = 0;
    m_appPostStatus.i50 = 0;
    m_appPostStatus.i54 = 0;
    m_appPostStatus.i58 = 0;
    m_appPostStatus.i5c = 0;
    m_appPostStatus.i60 = 0;
    m_appPostStatus.i64 = 0;
    m_appPostStatus.i68 = 0;
    m_appPostStatus.i6c = 0;
    m_appPostStatus.i70 = 0;
    m_appPostStatus.i74 = 0;
    m_appPostStatus.i78 = 0;
    m_appPostStatus.i7c = 0;
    m_appPostStatus.s80 = "";
    m_appPostStatus.s84 = "";
    m_appPostStatus.i88 = 0;
    m_appPostStatus.i8c = 0.0f;
    m_appPostStatus.s90 = "";
    m_appPostStatus.s94 = "";
    m_appPostStatus.s98 = "";
    m_appPostStatus.s9c = "";
    m_appPostStatus.sa4 = "";
    m_appPostStatus.iac = 0;
    m_appPostStatus.b104 = false;
    m_appPostStatus.b105 = false;
    m_appPostStatus.printingInfo = m_printingInfo;
}

bool AppClient::getAppConnection() { return m_connected; }
void AppClient::resetGetUserInfoRunning() { pthread_mutex_lock(&m_regMutex); m_getUserInfoRunning = false; pthread_mutex_unlock(&m_regMutex); }
void AppClient::emitGetUserInfoResult(int res) { sigGetUserInfoResult(res); }
void AppClient::emitDownloadUserFail() { sig_DownloadUserFail(); }
void AppClient::emitDownloadUserSuccess() { sig_DownloadUserSuccess(); }
void AppClient::initStr() { m_previousStatus = ""; m_strUploadStatus = ""; }
void AppClient::setPostStatusThreadExit(bool exit) { m_postStatusMutex.lock(); m_postStatusThreadExit = exit; m_postStatusMutex.unlock(); }
bool AppClient::getPostStatusThreadExit() { m_postStatusMutex.lock(); bool ret = m_postStatusThreadExit; m_postStatusMutex.unlock(); return ret; }
void AppClient::appFastUpdateStatus() { if (!m_connected) return; pthread_mutex_lock(&m_quickPostMutex); m_quickPost = true; pthread_mutex_unlock(&m_quickPostMutex); }
bool AppClient::getQuickPost() { pthread_mutex_lock(&m_quickPostMutex); bool ret = m_quickPost; pthread_mutex_unlock(&m_quickPostMutex); return ret; }
void AppClient::setQuickPost(bool val) { pthread_mutex_lock(&m_quickPostMutex); m_quickPost = val; pthread_mutex_unlock(&m_quickPostMutex); }
void AppClient::closeNim() {
    if (m_nimManager && m_nimManager->getNimCntStatus()) m_nimManager->stopConnectNim();
    if (m_mqttManager && m_mqttManager->getMqttCntStatus()) m_mqttManager->stopConnectMqtt();
}
void AppClient::doNimLoginFailed() {
    m_previousStatus = "";
    m_strUploadStatus = "";
    m_connected = false;
    if (m_domainMgr) m_domainMgr->requestRefreshNow();
    tellMainNimLoginFailed();
}
void AppClient::slotSystemNoticeMsg(std::string a, std::string b) {
    systemNoticeMsg(QString::fromStdString(a), QString::fromStdString(b));
}
void AppClient::doExistOutFinished() { tellExistOutFinished(); }
int AppClient::getAppRegInfo(AppRegInfo &info) {
    pthread_mutex_lock(&m_regMutex);
    info = m_appRegInfo;
    pthread_mutex_unlock(&m_regMutex);
    return 0;
}
int AppClient::getAppPostStatus(AppPostStatus &status) {
    pthread_mutex_lock(&m_mutex31c);
    status = m_appPostStatus;
    pthread_mutex_unlock(&m_mutex31c);
    return 0;
}
int AppClient::setAppPostStatus(AppPostStatus &status) {
    pthread_mutex_lock(&m_mutex31c);
    m_appPostStatus = status;
    pthread_mutex_unlock(&m_mutex31c);
    return 0;
}
void AppClient::clearJobId() { m_jobId = ""; }
void AppClient::ackCmdResult(const std::string &a, const std::string &b,
                             const std::string &c, const std::string &d,
                             const std::string &e) {
    if (!a.empty() && m_httpCmdMgr) m_httpCmdMgr->ackMsg(a, b, c, d, e);
}
std::string AppClient::timeToString(long t) {
    char buf[32];
    bzero(buf, 32);
    struct tm *tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buf);
}
void AppClient::setLocalFileUpdateStatus(bool status) { m_b3ec = status; }
void AppClient::setCurrentDownloadProgress(int val) { pthread_mutex_lock(&m_downloadMutex); m_downloadProgress = val; pthread_mutex_unlock(&m_downloadMutex); }
void AppClient::getCurrentDownloadProgress(int &val) { pthread_mutex_lock(&m_downloadMutex); val = m_downloadProgress; pthread_mutex_unlock(&m_downloadMutex); }
void AppClient::startCheckMd5() { emitStartCheckMd5(); }
void AppClient::endCheckMd5() { emitEndCheckMd5(); }
void AppClient::doStartCheckMd5() {
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("The file already exists.\nChecking it is the same as local file."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("The file already exists.\nChecking it is the same as local file."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    QCoreApplication::processEvents();
}
void AppClient::doEndCheckMd5() {
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}
void AppClient::emitCloudDownloadProgressClose() { sig_cloudDownloadProgressClose(); }
void AppClient::emitCloudDownloadProgressValue(int val) { sig_cloudDownloadProgressValue(val); }
void AppClient::emitCloudDownloadProgressShow(QString a, QString b) { sig_cloudDownloadProgressShow(a, b, true); }
void AppClient::emitCloudDownloadErrorDialogShow(QString, QString msg) {
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadErrorDialogShow(Icon_Type_Error, msg);
}
void AppClient::setPrintingInfo(AppPrintingInfo &info) {
    m_printingMutex.lock();
    m_printingInfo = info;
    m_printingMutex.unlock();
}
std::string AppClient::getIpAddress() {
    return MainWindow::instMainWindow->getMainNetworkIp().toStdString();
}
std::string AppClient::getStreamAddress() {
    QString s = MainWindow::instMainWindow->m_streamAddr;
    return s.toStdString();
}
std::string AppClient::getHlsStreamAddress() {
    QString s = MainWindow::instMainWindow->m_hlsStreamAddr;
    return s.toStdString();
}

// Forward declarations for exact stock VA ordering
void *downloadUserInfoThread(void *arg);
void *appDownloadFileThread(void *argument);
void *appLocalIDThread(void *arg);
void *appPostVideoThread(void *arg);
void *existOutThread(void *arg);
void *appRegThread(void *arg);
void *getUserInfoThread(void *arg);
void *appPostStatuThread(void *arg);
void *uploadFileListThread(void *arg);
void *appLocalFileListThread(void *arg);
int appDownloadProgress(void *ctx, double, double, double, double);

// Copy of 0x001b1e4c (AppClient::getLightStatus)
std::string AppClient::getLightStatus()
{
    std::string res;
    if (ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->light) {
        res = "open";
    } else {
        res = "close";
    }
    return res;
}

// Copy of 0x001b1f04 (AppClient::getInternalStatus)
std::string AppClient::getInternalStatus()
{
    bool on = getConfigFile()->configFile()->getInternalFilter();
    std::string ret;
    if (on) {
        ret = "open";
    } else {
        ret = "close";
    }
    return ret;
}

// Copy of 0x001b1f68 (AppClient::getExternalStatus)
std::string AppClient::getExternalStatus()
{
    bool on = getConfigFile()->configFile()->getExternalFilter();
    std::string ret;
    if (on) {
        ret = "open";
    } else {
        ret = "close";
    }
    return ret;
}

// Copy of 0x001b1fcc (AppClient::getCumulativeFilament)
float AppClient::getCumulativeFilament()
{
    return getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f;
}

// Draft for 0x001b1fe8 (_ZN9AppClient15getStatusStringEv)
std::string AppClient::getStatusString()
{
    if (ErrorDialog::instErrorDialog) {
        return std::string("error");
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case Machine_Status_Printing:
    case Machine_Status_Printing7:
        status = "printing";
        break;
    case Machine_Status_Idle:
    case Machine_Status_Ready11:
    case Machine_Status_Ready12:
        status = "ready";
        break;
    case Machine_Status_Heating:
        status = "heating";
        break;
    case Machine_Status_Sending:
        status = "sending";
        break;
    case Machine_Status_Error:
        status = "error";
        break;
    case Machine_Status_Cancel:
        status = "cancel";
        break;
    case Machine_Status_CalibrateDoing:
        status = "calibrate_doing";
        break;
    case Machine_Status_Completed:
        status = "completed";
        break;
    case Machine_Status_Pausing:
        status = "pausing";
        break;
    case Machine_Status_Canceling:
        status = "canceling";
        break;
    case Machine_Status_Pause:
        status = "pause";
        break;
    case Machine_Status_Downloading:
        status = "downloading";
        break;
    case Machine_Status_CloudSlicing:
        status = "cloud_slicing";
        break;
    case Machine_Status_Unzipping:
        status = "unzipping";
        break;
    case Machine_Status_Busy:
        status = "busy";
        break;
    default:
        status = "ready";
        break;
    }
    return status;
}

// Copy of 0x001b2150 (AppClient::setLocalPrintId)
int AppClient::setLocalPrintId(QString id, QString jobName) {
    m_i3fc = 0;
    m_storageUrl = "";
    AppRegInfo info;
    getAppRegInfo(info);
    m_localIdInfo.token = id.toStdString();
    m_localIdInfo.sn = info.s10;
    m_localIdInfo.thumb = info.s34;
    m_localIdInfo.filename = jobName.toStdString();
    m_timer3f8->stop();
    m_timer3f8->start(1000);
    return 0;
}

// Copy of 0x001b22cc (AppClient::setJobID)
void AppClient::setJobID(std::string id)
{
    m_jobMutex.lock();
    m_jobId = id;
    m_jobMutex.unlock();
}

// Copy of 0x001b22f0 (AppClient::getJobId)
std::string AppClient::getJobId()
{
    std::string ret;
    m_jobMutex.lock();
    ret = m_jobId;
    m_jobMutex.unlock();
    return ret;
}

void AppClient::getPrintingInfo(AppPrintingInfo &info) {
    m_printingMutex.lock();
    if (Print::instPrint != 0) {
        MainWindow *mw = MainWindow::instMainWindow;
        const float progress = mw->m_f1c4;
        if (mw->m_b1c0) {
            m_printingInfo.u10 = (int)((float)mw->m_i1bc * (1.0 - (double)progress));
        } else {
            m_printingInfo.u10 = 0;
        }
        m_printingInfo.u1 = mw->m_i1b8;
        const volatile int &elapsed = mw->m_i1b8;
        m_printingInfo.u11 = elapsed;
        m_printingInfo.u0 = progress;
        m_printingInfo.s3 = QFileInfo(mw->getPrintFileName()).fileName().toStdString();
        m_printingInfo.u12 = m_serial->getCurrentPrintFilamentLength();
        PrintSetInfo setInfo;
        Print::instPrint->getPrintSetInfo(setInfo);
        m_printingInfo.u2 = setInfo.m_layer;
        m_printingInfo.u3 = setInfo.m_f10;
        m_printingInfo.u4 = setInfo.m_f14;
        m_printingInfo.u5 = setInfo.m_f18;
        m_printingInfo.u6 = setInfo.m_f1c;
        m_printingInfo.u8 = setInfo.m_chamberFan;
        m_printingInfo.u9 = setInfo.m_f28;
        m_printingInfo.u7 = setInfo.m_f20;
        m_printingInfo.s0 = getJobId();
        m_printingInfo.s4 = setInfo.m_s1;
        m_printingInfo.s5 = setInfo.m_s2;
        m_printingInfo.u14 = setInfo.m_f2c;
    } else {
        m_printingInfo.s0 = "";
        m_printingInfo.u0 = 0.0f;
        m_printingInfo.u1 = 0;
        m_printingInfo.u10 = 0;
        m_printingInfo.u11 = 0;
        m_printingInfo.s3 = "";
        m_printingInfo.u12 = 0.0f;
        m_printingInfo.u7 = 0.0f;
        m_printingInfo.u2 = 0;
        m_printingInfo.u3 = 0;
        m_printingInfo.u4 = 0;
        m_printingInfo.u5 = 0;
        m_printingInfo.u6 = 0;
        m_printingInfo.u8 = 0;
        m_printingInfo.u9 = 0;
        m_printingInfo.s4 = "";
        m_printingInfo.s5 = "";
        m_printingInfo.u14 = 0.0f;
    }
    m_printingInfo.s1 = "";
    m_printingInfo.u13 = 0.0f;
    info = m_printingInfo;
    m_printingMutex.unlock();
}

// Copy of 0x001b26f0 (AppClient::clearPrintThum)
void AppClient::clearPrintThum() {
    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = "";
    setPrintingInfo(info);
}

// Copy of 0x001b27bc (AppClient::setSliceTaskId)
void AppClient::setSliceTaskId(std::string id)
{
    m_jobMutex.lock();
    m_sliceTaskId = id;
    m_jobMutex.unlock();
}

// Copy of 0x001b27e0 (AppClient::getSliceTaskId)
std::string AppClient::getSliceTaskId()
{
    std::string ret;
    m_jobMutex.lock();
    ret = m_sliceTaskId;
    m_jobMutex.unlock();
    return ret;
}

// Copy of 0x001b282c (AppClient::getPrintThumUrl)
std::string AppClient::getPrintThumUrl() {
    std::string url = "";
    AppPrintingInfo info;
    getPrintingInfo(info);
    url = info.thumUrl;
    return url;
}

// Copy of 0x001b2914 (AppClient::setRecoveryThum)
void AppClient::setRecoveryThum(QString thumUrl) {
    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = thumUrl.toStdString();
    setPrintingInfo(info);
}

// Copy of 0x001b2a3c (AppClient::getDelayVideoInfo)
void AppClient::getDelayVideoInfo(AppDelayVideoInfo &info)
{
    info = m_delayVideoInfo;
}

// Copy of 0x001b2a80 (AppClient::testMqttConfigInfo)
void AppClient::testMqttConfigInfo()
{
    if (m_mqttManager) {
        m_mqttManager->getMqttConnectInfo();
    }
}

// Copy of 0x001b2a8c (AppClient::deleteLogFile)
void AppClient::deleteLogFile(QString path) {
    QFileInfo fileInfo(path);
    if (fileInfo.exists() && fileInfo.isFile()) {
        QString cmd = "rm " + path;
        system(cmd.toStdString().c_str());
        sync();
    }
}

// Copy of 0x001b2b80 (AppClient::getIndepMatlInfo)
Json::Value AppClient::getIndepMatlInfo() {
    Json::Value obj;
    obj["stateAction"] = 0;
    obj["stateStep"] = 0;
    std::string filament = getConfigFile()->configFile()->getFilament();
    obj["materialName"] = filament;
    obj["materialColor"] = "";
    if (obj.isNull()) {
        return Json::Value(Json::nullValue);
    }
    return obj;
}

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

// Draft for 0x001b3254 (_ZN9AppClient21checkNeedUploadStatusESs)
bool AppClient::checkNeedUploadStatus(std::string status)
{
    if (m_strUploadStatus.empty()) {
        m_strUploadStatus = status;
        return true;
    }
    if (m_strUploadStatus == status) {
        return false;
    }

    Json::Reader oldReader;
    Json::Value oldStatus;
    if (!oldReader.parse(m_strUploadStatus, oldStatus)) {
        m_strUploadStatus = status;
        return false;
    }

    Json::Reader newReader;
    Json::Value newStatus;
    if (!newReader.parse(status, newStatus)) {
        return false;
    }

    m_strUploadStatus = status;
    if (!oldStatus.isMember("payload") || !newStatus.isMember("payload")) {
        return false;
    }

    if (oldStatus["payload"]["data"]["printerName"].asString() != newStatus["payload"]["data"]["printerName"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["deviceID"].asString() != newStatus["payload"]["data"]["deviceID"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["status"].asString() != newStatus["payload"]["data"]["status"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["nozzleModel"].asString() != newStatus["payload"]["data"]["nozzleModel"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["jobID"].asString() != newStatus["payload"]["data"]["jobID"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["location"].asString() != newStatus["payload"]["data"]["location"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["errorCode"].asString() != newStatus["payload"]["data"]["errorCode"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["language"].asString() != newStatus["payload"]["data"]["language"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["modelWeight"].asFloat() != newStatus["payload"]["data"]["modelWeight"].asFloat()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["rightFilamentType"].asString() != newStatus["payload"]["data"]["rightFilamentType"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["LeftFilamentType"].asString() != newStatus["payload"]["data"]["LeftFilamentType"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["delayClose"].asString() != newStatus["payload"]["data"]["delayClose"].asString()) {
        return true;
    }
    if (oldStatus["payload"]["data"]["delayTime"].asInt() != newStatus["payload"]["data"]["delayTime"].asInt()) {
        return true;
    }
    return false;
}

// Copy of 0x001b3bf0 (AppClient::getExcludeObjects)
Json::Value AppClient::getExcludeObjects() {
    Json::Value arr(Json::arrayValue);
    if (Print::instPrint == NULL) {
        return arr;
    }
    QList<EXCLUDE_OBJECT> list = Print::instPrint->m_excludeObjects;
    for (int i = 0; i < list.size(); ++i) {
        if (list.at(i).excluded) {
            arr.append(Json::Value(list.at(i).name));
        }
    }
    return arr;
}

// Copy of 0x001b3ca8 (AppClient::reportJobUnzip)
void AppClient::reportJobUnzip(const std::string &jobId, const std::string &status) {
    if (m_mqttManager == NULL) {
        return;
    }
    MqttMgrRegInfo reg = m_mqttManager->getRegInfo();
    Json::Value root;
    root["eventType"] = "job_unzip";
    Json::Value &payload = root["payload"];
    payload["jobId"] = jobId;
    payload["deviceId"] = reg.deviceId;
    payload["status"] = status;
    Json::FastWriter writer;
    std::string msg = writer.write(root);
    m_mqttManager->sendTeamDataMsg(msg);
}

// Copy of 0x001b3ecc (AppClient::reportJobDownload)
void AppClient::reportJobDownload(const std::string &jobId, const std::string &status, int percentage, const std::string &errorCode) {
    if (m_mqttManager == NULL) {
        return;
    }
    MqttMgrRegInfo reg = m_mqttManager->getRegInfo();
    Json::Value root;
    root["eventType"] = "job_download";
    Json::Value &payload = root["payload"];
    payload["jobId"] = jobId;
    payload["deviceId"] = reg.deviceId;
    payload["status"] = status;
    payload["percentage"] = percentage;
    payload["errorCode"] = errorCode;
    Json::FastWriter writer;
    std::string msg = writer.write(root);
    m_mqttManager->sendTeamDataMsg(msg);
}

// Copy of 0x001b414c (appDownloadProgress)
int appDownloadProgress(void *clientp, double dltotal, double dlnow, double ultotal, double ulnow)
{
    (void)ultotal;
    (void)ulnow;
    AppClient *client = (AppClient *)clientp;
    if (dltotal > 1.0) {
        int progress = (int)((float)(dlnow / dltotal) * 100.0f);
        pthread_mutex_lock(&client->m_downloadMutex);
        client->m_downloadProgress = progress;
        pthread_mutex_unlock(&client->m_downloadMutex);
        client->sig_cloudDownloadProgressValue(progress);
        time_t now = time(NULL);
        time_t last = client->m_downloadState;
        if (now != last) {
            client->m_downloadState = now;
            client->reportJobDownload(client->m_downloadInfo.jobId, std::string("downloading"), progress, std::string(""));
        }
    }
    return 0;
}

// Copy of 0x001b424c (AppClient::printerInfoTojson)
int AppClient::printerInfoTojson(const AppPostStatus &status, std::string &output)
{
    Json::Value root;
    Json::Value data;
    const AppPrintingInfo &printing = status.printingInfo;
    data["moveCtrl"] = 1;
    data["extrudeCtrl"] = 1;
    data["nozzleCount"] = status.i78;
    data["nozzleStyle"] = status.i7c;
    data["measure"] = status.s28;
    data["sn"] = status.s08;
    data["mac"] = status.s0c;
    data["printerName"] = status.s00;
    data["deviceID"] = status.s04;
    data["pid"] = status.s10;
    data["authToken"] = status.s14;
    data["status"] = status.s18;
    data["errorCode"] = status.s1c;
    data["firmwareVersion"] = status.s24;
    data["capability"] = getDeviceCapability();
    data["ipAddress"] = status.s2c;
    data["door"] = status.s30;
    data["light"] = status.s34;
    data["language"] = status.s94;
    data["rightFilament"] = status.i40;
    data["leftFilament"] = status.i44;
    data["cumulativeFilament"] = static_cast<double>(QString().number(status.i48, 'f', 2).toFloat());
    data["cumulativePrintTime"] = status.i4c;
    data["cumulativePrintTimeSecond"] = status.i50;
    data["stream"] = status.s38;
    data["hlsStream"] = status.s3c;
    data["rightTemperature"] = status.i54;
    data["leftTemperature"] = status.i58;
    data["rightTargetTemperature"] = status.i5c;
    data["leftTargetTemperature"] = status.i60;
    data["platformCurTemperature"] = status.i64;
    data["platformTargetTemperature"] = status.i68;
    data["remainMemory"] = static_cast<double>(QString().number(status.i8c, 'f', 2).toFloat());
    data["nozzleModel"] = status.s90;
    data["delayClose"] = status.sa4;
    data["delayTime"] = status.iac;
    data["internal"] = status.s98;
    data["external"] = status.s9c;
    data["location"] = status.sa0;
    data["tvoc"] = status.i74;
    data["polarRegisterCode"] = status.s80;
    data["flashRegisterCode"] = status.s84;
    data["actualDuration"] = printing.u11;
    data["duration"] = printing.u1;
    data["estimateLengthLeft"] = static_cast<double>(printing.u13);
    data["estimateLengthRight"] = static_cast<double>(printing.u12);
    data["estimateTime"] = printing.u10;
    data["fileName"] = printing.s3;
    data["filePath"] = printing.s1;
    data["jobID"] = printing.s0;
    data["progress"] = static_cast<double>(printing.u0);
    data["thumbnailPath"] = printing.thumUrl;
    data["printLayer"] = printing.u2;
    data["targetLayer"] = printing.u3;
    data["currentSpeed"] = printing.u4;
    data["entiretySpeed"] = printing.u5;
    data["fillingAmount"] = printing.u6;
    data["chamberFan"] = printing.u8;
    data["coolingFan"] = printing.u9;
    data["zAxisCompensation"] = static_cast<double>(printing.u7);
    data["rightFilamentType"] = printing.s4;
    data["leftFilamentType"] = printing.s5;
    data["modelWeight"] = static_cast<double>(printing.u14);
    data["chamberTemp"] = status.i6c;
    data["chamberTargetTemp"] = status.i70;

    if (MainWindow::instMainWindow) {
        data["camera"] = MainWindow::instMainWindow->m_cameraExist ? 1 : 2;
    } else {
        data["camera"] = 0;
    }
    if (m_serial) {
        data["indepMatlInfo"] = getIndepMatlInfo();
    } else {
        data["indepMatlInfo"] = Json::Value(Json::nullValue);
    }
    data["excludeObjectEnable"] = status.b104;
    data["excludeGcodeEnable"] = status.b105;
    data["excludeObjects"] = getExcludeObjects();
    if (Print::instPrint && MainWindow::instMainWindow) {
        const GcodeFileInfo info = PrintList::getInstance()->getFileInfo(
            MainWindow::instMainWindow->getPrintFileName());
        data["FileDetail"] = getGcodeDetail(info);
    } else {
        data["FileDetail"] = Json::Value(Json::nullValue);
    }

    Json::Value payload;
    payload["data"] = data;
    payload["action_type"] = "device_status";
    root["eventType"] = "device_action";
    root["payload"] = payload;
    Json::FastWriter writer;
    std::string serialized = writer.write(root);
    output.swap(serialized);
    return 0;
}

// Copy of 0x001b54a4 (AppClient::AppClient)
AppClient::AppClient(const AppRegInfo &info, const std::string &url, int retryCount)
    : QObject(0),
      m_appRegInfo(info),
      m_baseUrl(url),
      m_retryTimes(retryCount),
      m_json428(Json::nullValue)
{
    qCritical() << "../source/app/appClient.cpp" << "AppClient" << " cloudseverurl " << QString::fromStdString(m_baseUrl);
    std::cout << "appclient url = " << m_baseUrl << std::endl;
    m_tidReg = 0;
    m_b3ec = true;
    m_isCnt = false;
    m_nimBind = false;
    m_nimOnline = false;
    m_i3fc = 0;
    m_getUserInfoRunning = false;
    m_isDownloading = false;
    m_downloadingUser = false;
    m_stopReg = false;
    m_needRebind = false;
    m_connected = false;
    m_strUploadStatus = "";
    m_tidPostStatus = 0;
    m_previousStatus = "";
    m_deviceSN = m_appRegInfo.s10;
    m_sliceTaskId = "";
    m_sliceTimestamp = 0;
    m_sliceStatus = "";

    pthread_mutex_init(&m_regMutex, 0);
    pthread_mutex_init(&m_downloadMutex, 0);
    pthread_mutex_init(&m_mutex31c, 0);
    pthread_mutex_init(&m_quickPostMutex, 0);
    pthread_mutex_init(&m_baseUrlMutex, 0);

    m_serial = SerialObject::getInstance(QString(""), 202);
    m_netMgr = new AppNetworkManager(m_retryTimes);
    m_domainMgr = new GlobalDomainManager(this);
    m_domainMgr->setDeviceInfo(m_appRegInfo.s10, m_appRegInfo.s18, m_appRegInfo.s30);
    connect(m_domainMgr, "2sigDomainChanged(std::string)", this, "1slotDomainChanged(std::string)");
    connect(m_domainMgr, "2sigAccountCleared()", this, "1slotAccountCleared()");

    m_postStatusMutex.lock();
    m_postStatusThreadExit = false;
    m_postStatusMutex.unlock();

    connect(this, "2sig_regSuccess()", this, "1doRegSuccess()");
    connect(this, "2emitLightControl(std::string)", this, "1doLightControl(std::string)");
    connect(this, "2emitCalibration(std::string,std::string)", this, "1doCalibration(std::string,std::string)");
    connect(this, "2emitReName(std::string)", this, "1doReName(std::string)");
    connect(this, "2emitUpdateDetail()", this, "1doNimUpdateMsg()");
    connect(this, "2emitCircleFanControl(std::string,std::string)", this, "1doCircleFanControl(std::string,std::string)");
    connect(this, "2emitTemperatureControl(int,int,int,int)", this, "1doTemperatureControl(int,int,int,int)");
    connect(this, "2emitNewjob(std::string,std::string,std::string,std::string,std::string,bool,bool)", this, "1doNewjob(std::string,std::string,std::string,std::string,std::string,bool,bool)");
    connect(this, "2emitPrintAction(std::string,std::string)", this, "1doPrintAction(std::string,std::string)");
    connect(this, "2emitPrintSetControl(float,int,int,int)", this, "1doPrintSetControl(float,int,int,int)");
    connect(this, "2emitCameraControl(std::string)", this, "1doCameraControl(std::string)");
    connect(this, "2sig_DownloadUserSuccess()", this, "1doDownloadUserSuccess()");
    connect(this, "2sig_DownloadUserFail()", this, "1doDownloadUserFail()");
    connect(this, "2emitPowerOff(std::string,int)", this, "1doPowerOff(std::string,int)");
    connect(this, "2emitChangeUserInfo(std::string,std::string)", this, "1doChangeUserInfo(std::string,std::string)");
    connect(this, "2emitRemoveFromServer()", this, "1doRemoveFromServer()");
    connect(this, "2emitLocalFileUpdate()", this, "1threadLocalFileUpdate()");
    connect(this, "2tellExistOutFinished()", this, "1slotExistOutFinished()");
    connect(this, "2emitStateControl(std::string)", this, "1doStateControl(std::string)");
    connect(this, "2emitStartCheckMd5()", this, "1doStartCheckMd5()");
    connect(this, "2emitEndCheckMd5()", this, "1doEndCheckMd5()");
    connect(this, "2emitCloudSliceTaskSame(std::string)", this, "1doCloudSliceTaskSame(std::string)");
    connect(this, "2emitCloudSliceStartDeviceRet(std::string, std::string)", this, "1doCloudSliceStartDeviceRet(std::string, std::string)");

    m_nimManager = new NimManager();
    connect(m_nimManager, "2sigNimConnected()", this, "1doNimConnected()");
    connect(m_nimManager, "2sigLogoutPre()", this, "1doNimLogoutPre()");
    connect(m_nimManager, "2sigLogouted()", this, "1doNimLogouted()");
    connect(m_nimManager, "2sigNimDisconnected()", this, "1doNimDisconnected()");
    connect(m_nimManager, "2sigUpdateMsg()", this, "1doNimUpdateMsg()");
    connect(m_nimManager, "2sigNimRecvMsg(std::string)", this, "1slotMqttMsg(std::string)");
    connect(m_nimManager, "2sigNimLoginFailed()", this, "1doNimLoginFailed()");

    m_mqttManager = &MqttManager::getInstance();
    m_httpCmdMgr = new HttpCmdManager(this);

    connect(m_mqttManager, "2sigMqttConnected()", this, "1doNimConnected()");
    connect(m_mqttManager, "2sigNimRecvMsg(std::string)", this, "1slotMqttMsg(std::string)");
    connect(m_httpCmdMgr, "2sigCmdMsg(std::string)", this, "1slotHttpCmdMsg(std::string)");
    connect(m_mqttManager, "2sigLogouted()", this, "1doNimLogouted()");
    connect(m_mqttManager, "2sigMqttLoginFailed()", this, "1doNimLoginFailed()");
    connect(m_mqttManager, "2sigMqttDisconnected()", this, "1doNimDisconnected()");
    connect(m_mqttManager, "2sigUpdateMsg()", this, "1doNimUpdateMsg()");
    connect(m_mqttManager, "2sigMqttConnectLost()", this, "1doConnectLost()");
    connect(m_mqttManager, "2sigSystemNoticeMsg(std::string,std::string)", this, "1slotSystemNoticeMsg(std::string,std::string)");
    connect(m_mqttManager, "2sigPrivateNoticeMsg(std::string,std::string,std::string)", this, "1slotSPrivateNoticeMsg(std::string,std::string,std::string)");

    m_timer3f8 = new QTimer(0);
    connect(m_timer3f8, "2timeout()", this, "1slotCheckLocalPrintId()");
    initData();
}

// Copy of 0x001b5ff4 (AppClient::~AppClient)
AppClient::~AppClient() {
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (m_httpCmdMgr != NULL) {
        m_httpCmdMgr->stop();
    }
    if (m_domainMgr != NULL) {
        m_domainMgr->stop();
    }
    pthread_mutex_destroy(&m_regMutex);
    pthread_mutex_destroy(&m_downloadMutex);
    pthread_mutex_destroy(&m_mutex31c);
    pthread_mutex_destroy(&m_quickPostMutex);
    pthread_mutex_destroy(&m_baseUrlMutex);
}

// Copy of 0x001b66b8 (AppClient::slotAccountCleared)
void AppClient::slotAccountCleared() {
    qCritical() << __FUNCTION__ << "account info cleared by domain manager (device unbound)";
    m_accountCleared = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(true);
    }
    sigGetUserInfoResult(-2);
}

// Copy of 0x001b67a4 (AppClient::registerTimeOut)
void AppClient::registerTimeOut()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    if (m_domainMgr) {
        m_domainMgr->requestRefreshNow();
    }
    tellMainRegTimeOut();
}

// Copy of 0x001b6880 (AppClient::existThread)
void AppClient::existThread() {
    m_isCnt = false;
    if (m_tidReg != 0) {
        m_stopReg = true;
        for (int i = 0; i < 10 && m_stopReg; ++i) {
            usleep(100000);
        }
        m_tidReg = 0;
    }
    qDebug() << __FUNCTION__ << "\xe6\xb3\xa8\xe5\x86\x8c\xe7\xba\xbf\xe7\xa8\x8b\xe5\xb7\xb2\xe5\x81\x9c\xe6\xad\xa2";
    m_postStatusMutex.lock();
    m_postStatusThreadExit = true;
    m_postStatusMutex.unlock();
    appFastUpdateStatus();
    m_tidPostStatus = 0;
    if (m_httpCmdMgr != NULL) {
        m_httpCmdMgr->stop();
    }
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << " end";
}

// Copy of 0x001b69e4 (AppClient::checkNetworkConnection)
bool AppClient::checkNetworkConnection() {
    std::string url = getConfigFile()->configFile()->getPlatformHealthxUrl();
    std::string response = "";
    int ret = m_netMgr->get(url, response);
    qDebug() << __FUNCTION__ << "rsp: " << QString().fromStdString(response) << "ret : " << ret;
    bool ok = QString().fromStdString(response).contains("success") &&
              QString().fromStdString(response).contains("ok");
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "checkNetworkConnection: " << ok;
    return ok;
}

// Copy of 0x001b6d04 (AppClient::asyncGetUserInfo)
void AppClient::asyncGetUserInfo() {
    pthread_mutex_lock(&m_regMutex);
    bool running = m_getUserInfoRunning;
    pthread_mutex_unlock(&m_regMutex);
    if (running) {
        qDebug() << __FUNCTION__ << 971 << " getUserInfo already running";
        return;
    }
    pthread_mutex_lock(&m_regMutex);
    m_getUserInfoRunning = true;
    pthread_mutex_unlock(&m_regMutex);
    pthread_t tid = 0;
    if (pthread_create(&tid, NULL, getUserInfoThread, this) != 0) {
        qCritical() << __FUNCTION__ << 981 << " create getUserInfo pthread error";
        pthread_mutex_lock(&m_regMutex);
        m_getUserInfoRunning = false;
        pthread_mutex_unlock(&m_regMutex);
        return;
    }
    pthread_detach(tid);
}

// Copy of 0x001b6e8c (AppClient::emitRegisterSuccess)
void AppClient::emitRegisterSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_tidReg = 0;
    m_isCnt = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(false);
    }
    sig_regSuccess();
}

// Copy of 0x001b6f70 (AppClient::uploadOssFileList)
void AppClient::uploadOssFileList() {
    if (!m_isCnt) {
        qWarning() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_appConnectedStatus: " << m_isCnt;
        return;
    }
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, uploadFileListThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// Copy of 0x001b70f4 (AppClient::setMqttConnectInfo)
void AppClient::setMqttConnectInfo(AppRegInfo info) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (m_mqttManager == NULL) {
        return;
    }
    m_mqttRegInfo.server = info.s60;
    m_mqttRegInfo.sn = info.s10;
    m_mqttRegInfo.gTopic = info.s6c;
    m_mqttRegInfo.mqttName = info.s68;
    m_mqttRegInfo.mqttPassword = info.s64;
    m_mqttRegInfo.deviceId = info.s38;
    m_mqttRegInfo.pTopic = info.s70;
    m_mqttRegInfo.s8 = info.s78;
    m_mqttRegInfo.s7 = info.s7c;
    m_mqttRegInfo.s9 = info.s34;
    m_mqttManager->setRegInfo(m_mqttRegInfo);
    m_mqttManager->startConnectMqttAsync();
    std::cout << "m_mqttManaget successful" << std::endl;
}

// Copy of 0x001b7270 (AppClient::doRegSuccess)
void AppClient::doRegSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (getConfigFile()->configFile()->getLanModeStatus()) {

        qDebug() << __FUNCTION__ << __LINE__ << " is Lan mode";

        return;
    }
    QString str = QUuid::createUuid().toString();
    str = str.remove('{');
    str = str.remove('}');
    m_s3e4 = ("device_" + str.trimmed()).toStdString();
    AppRegInfo info;
    getAppRegInfo(info);
    m_s3e8 = info.s38;
    m_previousStatus = "";
    m_strUploadStatus = "";
    m_retryTimes = 0;
    uploadOssFileList();
    setMqttConnectInfo(info);
}

// Copy of 0x001b7534 (AppClient::getUserName)
std::string AppClient::getUserName() {
    AppRegInfo info;
    getAppRegInfo(info);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << QString().fromStdString(info.s20);
    return info.s20;
}

// CTX-copy of 0x001b76a4 (original in app_client_get_user_thum_name.cpp)
std::string AppClient::getUserThumName()
{
    AppRegInfo info;
    getAppRegInfo(info);
    std::string img;
    try {
        img = info.s24;
    } catch (...) {
        qDebug() << __func__ << "错误：info.UserImage 已损坏！";
        return "";
    }

    if (img.empty()) {
        qDebug() << __func__ << "info.UserImage 为空";
        return "";
    }

    QString url = QString::fromStdString(img);
    url = url.split("/").last();
    qDebug() << "../source/app/appClient.cpp" << __func__ << "最终头像名：" << url;
    return url.toStdString();
}

// Copy of 0x001b79a8 (AppClient::downloadUserInfo)
void AppClient::downloadUserInfo() {
    AppRegInfo info;
    getAppRegInfo(info);
    if (!info.s20.empty()) {
        tellMainFlashUserName();
    }
    if (info.s24.empty()) {
        return;
    }
    if (m_downloadingUser) {
        qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_downloadingUser: " << m_downloadingUser;
        std::cout << "m_downloadingUser------" << m_downloadingUser << std::endl;
        return;
    }
    tellMainClearUserThum();
    m_downloadingUser = true;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    pthread_t tid;
    int ret = pthread_create(&tid, &attr, downloadUserInfoThread, this);
    if (ret != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        std::cout << "create pthread error-----------" << std::endl;
        pthread_attr_destroy(&attr);
        m_downloadingUser = false;
        return;
    }
    size_t stackSize;
    pthread_attr_getstacksize(&attr, &stackSize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stackSize;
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

// Copy of 0x001b81ec (AppClient::doDownloadUserSuccess)
void AppClient::doDownloadUserSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    tellMainFlashUserThum();
    m_downloadingUser = false;
}

// Copy of 0x001b82c4 (AppClient::doDownloadUserFail)
void AppClient::doDownloadUserFail() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_downloadingUser = false;
}

// Copy of 0x001b8394 (AppClient::startPostStatus)
void AppClient::startPostStatus() {
    if (m_tidPostStatus != 0) {
        qCritical() << __FUNCTION__ << "m_tidPostStatus is :  " << m_tidPostStatus;
        return;
    }
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = false;
    pthread_mutex_unlock(&m_quickPostMutex);
    m_postStatusMutex.lock();
    m_postStatusThreadExit = false;
    m_postStatusMutex.unlock();
    if (pthread_create(&m_tidPostStatus, NULL, appPostStatuThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        return;
    }
    pthread_detach(m_tidPostStatus);
}

// Copy of 0x001b84f4 (AppClient::doNimConnected)
void AppClient::doNimConnected() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    std::cout << "\xe8\xa7\xa6\xe5\x8f\x91\xe7\x99\xbb\xe5\xbd\x95\xe6\x88\x90\xe5\x8a\x9f" << std::endl;
    m_statusMutex.lock();
    m_previousStatus = "";
    m_strUploadStatus = "";
    m_statusMutex.unlock();
    m_connected = true;
    tellMainConnect();
    downloadUserInfo();
    startPostStatus();
    MainWindow::instMainWindow->m_serverListener->setBindStatus(true);
    if (m_httpCmdMgr != NULL) {
        AppRegInfo info;
        getAppRegInfo(info);
        unsigned long long lastMsgId = getConfigFile()->configFile()->getCmdLastMsgId();

        qDebug() << __FUNCTION__ << __LINE__ << "mqtt connected, set online and keep ack flush";

        m_httpCmdMgr->setMqttOnline(true);
        m_httpCmdMgr->start(getBaseUrl(), info.s34, info.s10, lastMsgId);
    }
    if (m_domainMgr != NULL) {
        m_domainMgr->requestRefreshNow();
    }
}

// CTX-copy of 0x001b8798 (original in appclient_report_print_job.cpp)
int AppClient::reportPrintJobReturn(const std::string &jobId, const std::string &result,
                                    const std::string &errorCode)
{
    AppPostStatus status;
    getAppPostStatus(status);
    Json::Value data;
    data["jobId"] = jobId;
    data["deviceId"] = status.s04;
    data["result"] = result;
    data["errorCode"] = errorCode;
    Json::FastWriter writer;
    const std::string body = writer.write(data);

    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    headers.emplace_back("authToken: " + status.s14);
    std::string response;
    const std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/print_job_return";

    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    qDebug() << __func__ << "data: " << QString().fromStdString(body);
    const int postResult = m_netMgr->post(url, headers, body, response);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(response);

    if (postResult != 0) {
        qDebug() << __func__ << "report print job return failed";
        return -1;
    }
    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return -1;

    Json::Reader reader;
    if (!reader.parse(response, data)) {
        return -1;
    }
    if (data.isMember("code") && data["code"].isInt()) {
        if (data["code"].asInt() == 0)
            return 0;
        if (data.isMember("msg") && data["msg"].isString()) {
            const std::string message = data["msg"].asString();
            qDebug() << __func__ << "error message: " << QString().fromStdString(message);
        }
        return -1;
    }
    return 0;
}

// Copy of 0x001b8e58 (AppClient::appNimStop)
void AppClient::appNimStop()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    m_nimBind = false;
    m_nimOnline = false;
    m_previousStatus = "";
    m_strUploadStatus = "";
    existThread();
}

// Copy of 0x001b8f0c (AppClient::nimStopFromMain)
void AppClient::nimStopFromMain(bool notNetwork) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "notNetwork:" << notNetwork;
    appNimStop();
    closeNim();
    if (m_nimManager != NULL) {
        m_nimManager->setConnectStatus(false);
    }
}

// Copy of 0x001b8fe0 (AppClient::doRemoveFromServer)
void AppClient::doRemoveFromServer()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    appNimStop();
    closeNim();
    if (m_httpCmdMgr) {
        m_httpCmdMgr->stop();
    }
    tellMainDisconnect();
    QTimer::singleShot(1000, this, "1slotCheckExistFromServer()");
}

// Copy of 0x001b9090 (AppClient::existOut)
void AppClient::existOut() {
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&tid, &attr, existOutThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// COPY-ADDR: FIRMWAREEXE 0x001b91ec
// COPY-SYM: _ZN9AppClient11appExistOutEv
int AppClient::appExistOut()
{
    AppPostStatus status;
    getAppPostStatus(status);
    Json::Value root(Json::nullValue);
    root["deviceID"] = status.s04;
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    headers.emplace_back("authToken: " + status.s14);
    std::string rsp;
    std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/unregister";
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "unregister url: " << QString().fromStdString(url);
    for (const auto &header : headers) {
        std::cout << "  " << header << std::endl;
    }
    int ret = m_netMgr->post(url, headers, body, rsp);
    qDebug() << __FUNCTION__ << "unregister rsp: " << QString().fromStdString(rsp);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << "app register printer failed";
        return -1;
    }
    if (QString().fromStdString(rsp).contains("page not found") || rsp.empty()) {
        return -1;
    }
    Json::Reader reader;
    if (!reader.parse(rsp, root))
        return -1;
    if (root.isMember("code") && root["code"].isInt()) {
        if (root["code"].asInt() == 0)
            return 0;
        if (root.isMember("msg") && root["msg"].isString()) {
            std::string msg = root["msg"].asString();
        }
    }
    return -1;
}

// Copy of 0x001b97a4 (AppClient::doExistOut)
void AppClient::doExistOut() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    m_nimBind = false;
    m_nimOnline = false;
    int retry = 3;
    while (appExistOut() < 0) {
        sleep(5);
        if (--retry == 0) {
            tellMainDisconnectFailed();
            return;
        }
    }
    int wait = 50;
    while (!m_nimOnline) {
        usleep(100000);
        if (--wait == 0) {
            break;
        }
    }
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_isLogoutedNim: " << m_nimOnline;
    if (!m_nimOnline) {
        tellMainDisconnect();
        tellExistOutFinished();
    }
}

// Copy of 0x001b9920 (existOutThread)
void *existOutThread(void *arg)
{
    static_cast<AppClient *>(arg)->doExistOut();
    return 0;
}

// Copy of 0x001b992c (AppClient::doNimLogoutPre)
void AppClient::doNimLogoutPre()
{
    m_nimBind = true;
    qDebug() << "../source/app/appClient.cpp" << __func__;
}

// Copy of 0x001b99fc (AppClient::doNimLogouted)
void AppClient::doNimLogouted()
{
    m_nimOnline = true;
    m_connected = false;
    qDebug() << "../source/app/appClient.cpp" << __func__;
    MainWindow::instMainWindow->m_serverListener->setBindStatus(0);
}

// Copy of 0x001b9ae4 (AppClient::doNimDisconnected)
void AppClient::doNimDisconnected()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    m_previousStatus = "";
    m_strUploadStatus = "";
    m_connected = false;
    m_isCnt = false;
    ++m_retryTimes;
    emitRetryTimes(m_retryTimes);
}

// Copy of 0x001b9ba0 (AppClient::doConnectLost)
void AppClient::doConnectLost() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_connected = false;
    sigConnectLost();
    if (m_httpCmdMgr != NULL) {
        AppRegInfo info;
        getAppRegInfo(info);
        unsigned long long lastMsgId = getConfigFile()->configFile()->getCmdLastMsgId();
        qDebug() << __FUNCTION__ << 1666 << "mqtt connect lost, start http cmd fallback, lastMsgId=" << lastMsgId;
        m_httpCmdMgr->setMqttOnline(false);
        m_httpCmdMgr->start(getBaseUrl(), info.s34, info.s10, lastMsgId);
    }
}

// Copy of 0x001b9dd0 (AppClient::slotSPrivateNoticeMsg)
void AppClient::slotSPrivateNoticeMsg(std::string s1, std::string s2, std::string s3) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "end";
    privateNoticeMsg(QString::fromStdString(s1), QString::fromStdString(s2), QString::fromStdString(s3));
}

// Copy of 0x001b9f08 (AppClient::updatePrivateMessage)
void AppClient::updatePrivateMessage(std::string id, std::string msgType) {
    (void)msgType;
    AppPostStatus status;
    getAppPostStatus(status);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + status.s14);
    QString ver = QString("5.2.0 20261110").section(' ', 0, 0).trimmed();
    headers.push_back("User-Agen: Flashforge-3DPrinter/ " + ver.toStdString() + "(Adventurer 5M Pro)");
    std::string rsp;
    std::string url = getBaseUrl() + "/api/v3/message/device/event?id=" + id + "&messageType=system&eventType=read";
    qDebug() << __FUNCTION__ << "url: " << QString().fromStdString(url);
    m_netMgr->post(url, headers, "", rsp);
    qDebug() << __FUNCTION__ << "rsp: " << QString().fromStdString(rsp);
}

// Copy of 0x001ba47c (AppClient::setAppRegInfo)
int AppClient::setAppRegInfo(AppRegInfo &info) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    pthread_mutex_lock(&m_regMutex);
    m_appRegInfo = info;
    pthread_mutex_unlock(&m_regMutex);
    return 0;
}

// Copy of 0x001ba664 (AppClient::appStartRegister)
int AppClient::appStartRegister() {
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__
                << "tidReg: " << m_tidReg
                << " getAppConnection() : " << m_connected
                << " m_isCnt: " << m_isCnt;
    if (getBaseUrl().empty()) {
        qDebug() << __FUNCTION__ << "not landed yet, request domain refresh instead of register";
        if (m_domainMgr != NULL) {
            m_domainMgr->setAccelerate(true);
            m_domainMgr->requestRefreshNow();
        }
        return 0;
    }
    if (m_tidReg != 0 || m_isCnt) {
        m_accountCleared = true;
        return 0;
    }
    m_b3ec = true;
    AppRegInfo info;
    getAppRegInfo(info);
    info.s34 = "";
    setAppRegInfo(info);
    m_nimBind = false;
    m_nimOnline = false;
    m_isCnt = false;
    m_stopReg = false;
    m_accountCleared = false;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    size_t stacksize;
    if (pthread_create(&m_tidReg, &attr, appRegThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return -1;
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(m_tidReg);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    return 0;
}

// Copy of 0x001ba98c (AppClient::doRegionSwitchReconnect)
void AppClient::doRegionSwitchReconnect() {
    qCritical() << __FUNCTION__ << "region switch reconnect, new baseurl: [" << QString::fromStdString(getBaseUrl()) << "]";
    if (m_mqttManager != NULL) {
        m_mqttManager->stopConnectMqtt();
    }
    m_isCnt = false;
    if (m_tidReg != 0) {
        m_stopReg = true;
        for (int i = 0; i < 10 && m_stopReg; ++i) {
            usleep(100000);
        }
        m_tidReg = 0;
    }
    appStartRegister();
}

// Copy of 0x001bab04 (AppClient::slotDomainChanged)
void AppClient::slotDomainChanged(std::string api) {
    qCritical() << __FUNCTION__ << "apiDomain: " << QString::fromStdString(api);
    if (api.empty()) {
        return;
    }
    std::string oldUrl = getBaseUrl();
    if (oldUrl == api) {
        qDebug() << __FUNCTION__ << "api domain unchanged, skip";
        return;
    }
    setBaseUrl(api);
    qCritical() << __FUNCTION__ << "baseurl updated: [" << QString::fromStdString(oldUrl) << "] -> [" << QString::fromStdString(api) << "]";
    if (m_isCnt || m_tidReg != 0) {
        doRegionSwitchReconnect();
    } else {
        appStartRegister();
    }
}

// Copy of 0x001bad50 (AppClient::slotCheckExistFromServer)
void AppClient::slotCheckExistFromServer() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_isLogoutedNim: " << m_nimOnline;
    tellMainExistOut();
    appStartRegister();
}

// Copy of 0x001bae1c (AppClient::slotExistOutFinished)
void AppClient::slotExistOutFinished() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    appStartRegister();
    tellMainExistOut();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << " end";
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

// Copy of 0x001bbd94 (appRegThread)
void *appRegThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    qDebug() << __FUNCTION__ << "注册线程启动";
    int retryCount = 0;
    bool timedOut = false;
    while (!client->m_stopReg.load()) {
        if (client->appRegisterPrinter() >= 0) {
            qDebug() << __FUNCTION__ << "注册成功，线程退出";
            if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_wifi) {
                MainWindow::instMainWindow->m_wifi->checkAndSetWifiCountry();
            }
            break;
        }
        const int delaySteps = retryCount < 31 ? 50 : 600;
        retryCount++;
        if (retryCount > 30 && !timedOut) {
        timeout: __attribute__((cold));
            timedOut = true;
            client->registerTimeOut();
        }
        for (int i = 0; i < delaySteps && !client->m_stopReg.load(); i++) {
            usleep(100000);
            if (client->m_needRebind.load()) {
                retryCount = 0;
                timedOut = false;
                client->m_needRebind.store(false);
            }
        }
    }
    client->m_needRebind.store(false);
    client->m_stopReg.store(false);
    pthread_exit(nullptr);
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

// Copy of 0x001bcc98 (getUserInfoThread)
void *getUserInfoThread(void *arg)
{
    if (!arg)
        return 0;
    AppClient *self = static_cast<AppClient *>(arg);
    int ret = self->getUserInfo();
    pthread_mutex_lock(&self->m_regMutex);
    self->m_getUserInfoRunning = false;
    pthread_mutex_unlock(&self->m_regMutex);
    self->sigGetUserInfoResult(ret);
    return 0;
}

// CTX-copy of 0x001bcccc (original in app_client_refresh_token.cpp)
int AppClient::refreshAuthToken()
{
    AppRegInfo info;
    getAppRegInfo(info);
    if (info.s08.empty() || info.s0c.empty() || info.s10.empty() ||
        info.s30.empty() || info.s18.empty()) {
        qDebug() << __func__ << 846 << "invalid printer info";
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
    root["capability"] = getDeviceCapability();

    Json::FastWriter writer;
    const std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string response;
    const std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/register";
    const int postRet = m_netMgr->post(url, headers, body, response);
    if (postRet != 0 || response.empty() ||
        QString::fromStdString(response).indexOf("page not found") != -1) {
        qWarning() << __func__ << 872 << "refresh token network error, ret=" << postRet;
        return -1;
    }

    Json::Reader reader;
    Json::Value rsp;
    if (!reader.parse(response, rsp, true)) {
        qWarning() << __func__ << 879 << "refresh token rsp not json";
        return -1;
    }

    if (rsp.isMember("code") && rsp["code"].isInt() && __builtin_expect(rsp["code"].asInt() != 0, 1)) {
        qWarning() << __func__ << 883 << "refresh token failed, code=" << rsp["code"].asInt();
        return -1;
    }

    if (!rsp.isMember("data") || !rsp["data"].isObject()) {
        qWarning() << __func__ << 887 << "refresh token rsp has no data";
        return -1;
    }

    Json::Value data = rsp["data"];
    if (!data.isMember("authToken") || !data["authToken"].isString() ||
        data["authToken"].asString().empty()) {
        qWarning() << __func__ << 893 << "refresh token rsp has no valid authToken";
        return -1;
    }

    AppRegInfo updated;
    getAppRegInfo(updated);
    updated.s34 = data["authToken"].asString();
    setAppRegInfo(updated);
    qDebug() << __func__ << 902 << "auth token refreshed";
    return 0;
}

// Draft for 0x001bd4d0 (_ZN9AppClient18postWithTokenRetryERKSsS1_RSsRi)
int AppClient::postWithTokenRetry(const std::string &url, const std::string &body,
                                  std::string &rsp, int &code)
{
    code = -1;
    for (int attempt = 0; attempt < 2; ++attempt) {
        AppRegInfo info;
        getAppRegInfo(info);

        std::vector<std::string> headers;
        headers.emplace_back(std::string("Content-Type: application/json"));
        headers.emplace_back("authToken: " + info.s34);

        rsp.clear();
        const int ret = m_netMgr->post(url, headers, body, rsp);
        if (ret != 0)
            return ret;
        if (rsp.empty())
            return -1;

        Json::Reader reader;
        Json::Value root;
        if (__builtin_expect(reader.parse(rsp, root, true), 1)) {
            if (root.isMember("code") && root["code"].isInt())
                code = root["code"].asInt();
            if (code != 110001 || attempt != 0)
                return 0;
            qWarning() << __func__ << 941 << "device token invalid, try refresh token";
            if (refreshAuthToken() == 0)
                continue;
        }
        return 0;
    }
    return 0;
}

// Copy of 0x001bd838 (AppClient::changePrinterName)
void AppClient::changePrinterName() {
    std::string name = getConfigFile()->configFile()->getPrinterName();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << " name: " << QString().fromStdString(name);
    AppRegInfo info;
    getAppRegInfo(info);
    info.s04 = name;
    setAppRegInfo(info);
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = true;
    pthread_mutex_unlock(&m_quickPostMutex);
}

// CTX-copy of 0x001bda0c (original in app_client_do_upload_status.cpp)
bool AppClient::doUploadStatus(std::string status)
{
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string response;
    const std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/device/status/upload";
    const int ret = m_netMgr->post(url, headers, status, response);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(response);
    if (ret != 0)
        return false;

    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return false;

    Json::Reader reader;
    Json::Value root;
    if (reader.parse(response, root, true)) {
        if (root.isMember("code") && root["code"].isInt()) {
            if (root["code"].asInt() != 0) {
                if (root.isMember("msg") && root["msg"].isString()) {
                    const std::string msg = root["msg"].asString();
                }
                return false;
            }
        }
        return true;
    }
    return false;
}

// Copy of 0x001bddc8 (AppClient::threadLocalFileUpdate)
void AppClient::threadLocalFileUpdate() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (!m_b3ec) {
        return;
    }
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&tid, &attr, appLocalFileListThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// Copy of 0x001bdf94 (AppClient::doChangeUserInfo)
void AppClient::doChangeUserInfo(std::string name, std::string thum) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "name: " << QString().fromStdString(name);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "thum: " << QString().fromStdString(thum);
    AppRegInfo info;
    getAppRegInfo(info);
    info.s24 = thum;
    info.s20 = name;
    getConfigFile()->configFile()->setUserInfo(info.s24, info.s20);
    setAppRegInfo(info);
    downloadUserInfo();
}

// Copy of 0x001be1e8 (AppClient::startPrintFile)
void AppClient::startPrintFile(QString fileName, bool isLeveling, bool isTimeLapse) {
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "signal start cloud print";
    sync();
    sig_cloudstartprint(fileName, false, isLeveling, isTimeLapse);
}

// Draft for 0x001be2d0 (_ZN9AppClient8doNewjobESsSsSsSsSsbb)
int AppClient::doNewjob(std::string id, std::string filepath, std::string filename,
                        std::string thumbPath, std::string digest, bool printNow, bool leveling)
{
    m_newJobMutex.lock();
    qDebug() << "../source/app/appClient.cpp" << __func__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog)
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();

    const Machine_Status state = MainWindow::instMainWindow->getMainMachineStatus();
    if (m_isDownloading || (state != Machine_Status_Idle && state != Machine_Status_CloudSlicing && state != Machine_Status_Sending)) {
        qDebug() << __func__ << " m_isDownloading: " << m_isDownloading << " or is not ready";
        reportPrintJobReturn(id, "failed", "E0001");
        m_newJobMutex.unlock();
        return -1;
    }

    m_isDownloading = true;
    qDebug() << __func__ << " id: " << QString().fromStdString(id);
    qDebug() << __func__ << " filename: " << QString().fromStdString(filename);
    qDebug() << __func__ << " filepath: " << QString().fromStdString(filepath);

    m_downloadInfo.jobId = id;
    setJobID(id);
    m_downloadInfo.filepath = filepath;
    m_downloadInfo.filename = filename;
    m_downloadInfo.thumbPath = thumbPath;
    m_downloadInfo.digest = digest;
    m_downloadInfo.printNow = printNow;
    m_downloadInfo.leveling = leveling;
    m_storageUrl = filepath;

    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = thumbPath;
    setPrintingInfo(info);
    m_downloadProgress = 0;
    m_downloadState = 0;

    if (filepath != "" || filename == "") {
        pthread_attr_t attributes;
        pthread_attr_init(&attributes);
        pthread_attr_setstacksize(&attributes, 0x800000);
        pthread_t thread;
        if (pthread_create(&thread, &attributes, appDownloadFileThread, this) != 0) {
            qCritical() << "../source/app/appClient.cpp" << __func__ << "create pthread error";
            pthread_attr_destroy(&attributes);
            m_newJobMutex.unlock();
            return -1;
        }
        size_t stackSize;
        pthread_attr_getstacksize(&attributes, &stackSize);
        pthread_attr_destroy(&attributes);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "pthread size: " << stackSize;
        pthread_detach(thread);
        m_newJobMutex.unlock();
        return 0;
    }

    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    const QString filePath = QString("/data") + "/" + QString().fromStdString(filename);
    startPrintFile(filePath, printNow, leveling);
    m_isDownloading = false;
    reportPrintJobReturn(id, "success", "");
    m_newJobMutex.unlock();
    return 0;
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
    if (info.filename.empty() || info.filepath.empty()) {
        client->emitCloudDownloadErrorDialogShow(QString(""), QObject::tr("Fail to download model"));
        client->reportJobDownload(info.jobId, "failed", 0, "E0002");
        client->m_isDownloading = false;
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        return nullptr;
    }

    client->reportJobDownload(info.jobId, "downloading", 0, "");
    client->emitCloudDownloadProgressShow(QString::fromStdString(info.filename),
                                          QObject::tr("Cloud tasks downloading..."));

    if (client->m_netMgr->download(info.filepath, destination, appDownloadProgress, client) < 0) {
        std::string cmd = "rm " + destination;
        std::system(cmd.c_str());
        client->sig_cloudDownloadProgressClose();
        client->emitCloudDownloadErrorDialogShow(QString(""), QObject::tr("Fail to download model"));
        client->reportJobDownload(info.jobId, "failed", 0, "E0003");
        client->m_isDownloading = false;
        std::system("echo 3 > /proc/sys/vm/drop_caches");
        return nullptr;
    }
    sync();
    client->reportJobDownload(info.jobId, "success", 100, "");
    client->m_isDownloading = false;
    client->sig_cloudDownloadProgressClose();
    std::system("echo 3 > /proc/sys/vm/drop_caches");
    client->startPrintFile(QString::fromStdString(destination), info.printNow, info.leveling);
    client->reportPrintJobReturn(info.jobId, "success", "");
    qCritical() << "App download: " << QString().fromStdString(destination) << "\n";
    return nullptr;
}

// Copy of 0x001bf2f8 (AppClient::doPrintAction)
void AppClient::doPrintAction(std::string id, std::string action) {
    qDebug() << __FUNCTION__ << " id: " << QString().fromStdString(id);
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sig_printAction(action);
}

// Copy of 0x001bf534 (AppClient::doStateControl)
void AppClient::doStateControl(std::string action) {
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sig_printStateClear(action);
}

// Copy of 0x001bf694 (AppClient::doCircleFanControl)
void AppClient::doCircleFanControl(std::string a, std::string b) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    MainWindow::instMainWindow->mainDoCircleFanControl(a, b);
    appFastUpdateStatus();
}

// Copy of 0x001bf7a8 (AppClient::doPrintSetControl)
void AppClient::doPrintSetControl(float offset, int speed, int chamber, int cooling) {
    qDebug() << __FUNCTION__ << "offset: " << offset;
    qDebug() << __FUNCTION__ << "speed: " << speed;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    qDebug() << __FUNCTION__ << "cooling: " << cooling;
    if (Print::instPrint != NULL) {
        Print::instPrint->mainDoPrintSetControl(offset, speed, chamber, cooling);
        appFastUpdateStatus();
    }
}

// Copy of 0x001bf9cc (AppClient::doTemperatureControl)
void AppClient::doTemperatureControl(int bed, int right, int left, int chamber) {
    qDebug() << __FUNCTION__ << "bed: " << bed;
    qDebug() << __FUNCTION__ << "right: " << right;
    qDebug() << __FUNCTION__ << "left: " << left;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    if (bed >= 0) {
        m_serial->setPlatformHeat(bed);
    }
    if (right >= 0) {
        m_serial->setNozzleHeat(right);
    }
    appFastUpdateStatus();
}

// Copy of 0x001bfbec (AppClient::doPowerOff)
void AppClient::doPowerOff(std::string cmd, int time) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "cmd: " << QString().fromStdString(cmd) << "  time: " << time;
    if (cmd == "open") {
        getConfigFile()->configFile()->setPowerStatus(true);
        getConfigFile()->configFile()->setPowerDelayTime(time);
    } else if (cmd == "close") {
        getConfigFile()->configFile()->setPowerStatus(false);
    }
    appFastUpdateStatus();
    tellMainFlashMachineInfo();
}

// Copy of 0x001bfda0 (AppClient::doLightControl)
void AppClient::doLightControl(std::string status) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (status == "open") {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, 0, false, false);
    } else if (status == "close") {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, 0, false, false);
    }
    appFastUpdateStatus();
}

// Copy of 0x001bff2c (AppClient::doCalibration)
void AppClient::doCalibration(std::string a, std::string b) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    MainWindow::instMainWindow->mainDoCalibration(a, b);
    appFastUpdateStatus();
}

// Copy of 0x001c0040 (AppClient::doReName)
void AppClient::doReName(std::string name)
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    getConfigFile()->configFile()->setPrinterName(name);
    MainWindow::instMainWindow->setPrinterName();
    appFastUpdateStatus();
}

// Copy of 0x001c00ec (AppClient::doCameraControl)
void AppClient::doCameraControl(std::string action) {
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sync();
    system("echo 3 > /proc/sys/vm/drop_caches");
    MainWindow::instMainWindow->actionVideoStream(action);
}

// Copy of 0x001c0264 (AppClient::getDiskFree)
float AppClient::getDiskFree() {
    struct statfs diskInfo;
    if (statfs("/data", &diskInfo) < 0) {
        qDebug() << "check space failed";
    }
    long long freeDisk = (long long)diskInfo.f_bavail * (long long)diskInfo.f_bsize;
    float freeGB = (float)freeDisk / (1024.0f * 1024.0f * 1024.0f);
    return QString().number(freeGB, 'f', 2).toFloat();
}

// ADDRESS: FIRMWAREEXE 0x001c0390
// SYMBOL: _ZN9AppClient18appStartPostStatusEv
int AppClient::appStartPostStatus()
{
    if (!m_connected) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << " wifi down: ---------------------";
        return 0;
    }

    m_statusMutex.lock();
    AppRegInfo registration;
    getAppRegInfo(registration);
    AppPostStatus status;
    getAppPostStatus(status);
    status.s00 = registration.s04;
    status.s04 = registration.s38;
    status.s08 = registration.s10;
    status.s0c = registration.s14;
    status.s10 = QString("0024").toStdString();
    status.s14 = registration.s34;
    status.s24 = registration.s30;
    status.s28 = registration.s1c;
    status.s2c = getIpAddress();
    status.s30.assign("close", 5);
    const std::string errorCode = MainWindow::instMainWindow->getErrorCode().toStdString();
    if (!ErrorDialog::instErrorDialog) {
        if (errorCode == "E0018")
            status.s1c = errorCode;
        else
            status.s1c = "";
    } else {
        status.s1c = errorCode;
    }
    status.s18 = getStatusString();
    status.s38 = getStreamAddress();
    status.s3c = getHlsStreamAddress();
    status.s34 = getLightStatus();
    status.i40 = 0;
    status.i44 = 0;
    status.s94 = getConfigFile()->configFile()->getPrinterLanguage();
    status.i4c = getConfigFile()->configFile()->getPrinterTotalTime() / 60;
    status.i50 = static_cast<int>(static_cast<unsigned>(getConfigFile()->configFile()->getPrinterTotalTime()) * 60u);
    status.i48 = getCumulativeFilament();
    status.i54 = static_cast<int>(MainWindow::instMainWindow->getNozzleRightRealTemp());
    status.i58 = static_cast<int>(MainWindow::instMainWindow->getNozzleRightRealTemp());
    status.i5c = static_cast<int>(MainWindow::instMainWindow->getNozzleRightTargetTemp());
    status.i60 = static_cast<int>(MainWindow::instMainWindow->getNozzleRightTargetTemp());
    status.i64 = static_cast<int>(MainWindow::instMainWindow->getBedRealTemp());
    status.i68 = static_cast<int>(MainWindow::instMainWindow->getBedTargetTemp());
    status.s98 = getInternalStatus();
    status.s9c = getExternalStatus();
    const bool powerOn = getConfigFile()->configFile()->getPowerStatus();
    status.sa4.assign(powerOn ? "open" : "close", powerOn ? 4 : 5);
    status.iac = getConfigFile()->configFile()->getPowerDelayTime();
    status.sa0 = getConfigFile()->configFile()->getPrinterLocalName();
    status.i6c = 0;
    status.i70 = 0;
    status.i74 = static_cast<int>(MainWindow::instMainWindow->getTvocValue());
    status.i78 = 1;
    status.i7c = 0;
    status.s80 = getConfigFile()->configFile()->getPolarCloudSerialNo();
    status.s84 = getConfigFile()->configFile()->getFlashCloudRegCode();
    status.i88 = 0;
    status.i8c = getDiskFree();
    status.s90 = getConfigFile()->configFile()->getExtruderTypeInfo();
    status.b104 = true;
    status.b105 = false;
    if (Print::instPrint) {
        if (Print::instPrint->m_printState == Print::Playing || Print::instPrint->m_printState == Print::Paused) {
            QList<EXCLUDE_OBJECT> objects = Print::instPrint->m_excludeObjects;
            status.b105 = objects.size() >= 2;
        }
    }

    AppPrintingInfo printing;
    getPrintingInfo(printing);
    status.printingInfo = printing;
    qDebug() << "../source/app/appClient.cpp" << __func__ << " status.printingInfo = printingInfo end";
    setAppPostStatus(status);

    std::string request;
    printerInfoTojson(status, request);
    if (checkNeedUploadStatus(request)) {
        Json::Reader reader;
        Json::Value root;
        if (!reader.parse(request, root, true)) {
            return 0;
        }
        if (root.isMember("payload")) {
            Json::Value data = root["payload"]["data"];
            Json::FastWriter writer;
            const std::string message = writer.write(data);
            for (int attempts = 3; attempts > 0; --attempts) {
                qDebug() << __func__ << 1907 << " http upload status dataMsg:" << QString::fromStdString(message);
                if (doUploadStatus(message))
                    break;
                if (m_mqttManager) {
                    Json::Value event;
                    event["eventType"] = "device_keep_alive";
                    event["deviceID"] = registration.s38;
                    Json::FastWriter w;
                    std::string ka = w.write(event);
                    m_mqttManager->sendTeamDataMsg(ka);
                }
            }
        }
    }

    if (m_mqttManager) {
        if (m_previousStatus != request) {
            qDebug() << __func__ << 1928 << " mqtt post status reqstr:" << QString::fromStdString(request);
            if (m_previousStatus != "") {
                m_mqttManager->sendTeamDataMsg(request);
            } else {
                m_mqttManager->sendTeamDataMsg(request);
            }
            m_previousStatus = request;
        } else {
            Json::Value event;
            event["eventType"] = "device_keep_alive";
            event["deviceID"] = registration.s38;
            Json::FastWriter w;
            std::string ka = w.write(event);
            m_mqttManager->sendTeamDataMsg(ka);
        }
    }
    m_statusMutex.unlock();
    return 0;
}

// Copy of 0x001c0f8c (appPostStatuThread)
void *appPostStatuThread(void *arg)
{
    AppClient *client = (AppClient *)arg;
    while (true) {
        pthread_testcancel();
        int ret = client->appStartPostStatus();
        if (ret < 0) {
            break;
        } else if (ret == 1) {
            usleep(500000);
            continue;
        }
        for (int i = 0; i < 50; i++) {
            pthread_mutex_lock(&client->m_quickPostMutex);
            bool quick = client->m_quickPost;
            pthread_mutex_unlock(&client->m_quickPostMutex);
            if (quick) {
                qDebug() << __FUNCTION__ << " isQuick: " << quick;
                pthread_mutex_lock(&client->m_quickPostMutex);
                client->m_quickPost = false;
                pthread_mutex_unlock(&client->m_quickPostMutex);
                client->initStr();
                usleep(100000);
                break;
            }
            usleep(100000);
        }
        client->m_postStatusMutex.lock();
        bool stop = client->m_postStatusThreadExit;
        client->m_postStatusMutex.unlock();
        if (stop) {
            break;
        }
    }
    client->m_postStatusMutex.lock();
    client->m_postStatusThreadExit = false;
    client->m_postStatusMutex.unlock();
    pthread_exit(NULL);
}

// Copy of 0x001c10e4 (AppClient::doNimUpdateMsg)
void AppClient::doNimUpdateMsg() {
    m_previousStatus = "";
    appStartPostStatus();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
}

// Copy of 0x001c11c8 (AppClient::slotCheckLocalPrintId)
void AppClient::slotCheckLocalPrintId() {
    if (!m_connected) {
        m_i3fc++;
        if (m_i3fc > 19) {
            m_timer3f8->stop();
            m_i3fc = 0;
        }
        qDebug() << __FUNCTION__ << " no connect app : " << m_i3fc;
        return;
    }
    m_timer3f8->stop();
    m_i3fc = 0;
    AppRegInfo info;
    getAppRegInfo(info);
    m_localIdInfo.sn = info.s10;
    m_localIdInfo.thumb = info.s34;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&tid, &attr, appLocalIDThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// CTX-copy of 0x001c1454 (original in app_local_id_thread.cpp)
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

// Copy of 0x001c2018 (AppClient::sendCloudSliceStartDeviceRet)
void AppClient::sendCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    emitCloudSliceStartDeviceRet(sliceTaskId, result);
}

// Copy of 0x001c21b8 (AppClient::setDelayVideoInfo)
void AppClient::setDelayVideoInfo() {
    AppPostStatus status;
    getAppPostStatus(status);
    m_delayVideoInfo.jobID = status.printingInfo.s0;
    m_delayVideoInfo.authToken = status.s14;
    m_delayVideoInfo.deviceId = status.s04;
    m_delayVideoInfo.s2 = status.s08;
    qDebug() << __FUNCTION__ << "m_delayVideoInfo.jobID: " << QString().fromStdString(m_delayVideoInfo.jobID);
    qDebug() << __FUNCTION__ << "m_delayVideoInfo.authToken: " << QString().fromStdString(m_delayVideoInfo.authToken);
    qDebug() << __FUNCTION__ << "m_delayVideoInfo.deviceId: " << QString().fromStdString(m_delayVideoInfo.deviceId);
    std::cout << "------------set job id is" << m_delayVideoInfo.jobID << std::endl;
}

// Copy of 0x001c24f4 (AppClient::uploadDelayVideo)
void AppClient::uploadDelayVideo(QString file) {
    m_videoPath = file;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, appPostVideoThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

static bool getPresignedUrl(AppNetworkManager *netMgr, const std::string &baseUrl,
                            const std::string &authToken, const std::string &key,
                            std::string &ossUrl, std::string &objectKey,
                            std::string &bucket, std::string &endpoint)
{
    std::string url = baseUrl + "/api/v2/external/truck/device/upload/config";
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
    headers.emplace_back("authToken: " + authToken);
    std::string rsp;
    int ret = netMgr->post(url, headers, body, rsp);
    qDebug() << __func__ << 3661 << "presign resp: " << QString::fromStdString(rsp);
    if (ret != 0) {
        qDebug() << __func__ << 3663 << "get presign url failed, ret:" << ret;
        return false;
    }
    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(rsp, root, true)) {
        qDebug() << __func__ << 3671 << "parse presign response failed";
        return false;
    }
    if (!root["data"].isObject()) {
        qDebug() << __func__ << 3675 << "presign response no data";
        return false;
    }
    Json::Value data = root["data"];
    if (data["keyMap"].isObject()) {
        Json::Value keyMap = data["keyMap"];
        if (keyMap[key].isString())
            ossUrl = keyMap[key].asString();
    }
    bucket = data["bucket"].asString();
    endpoint = data["endpoint"].asString();
    objectKey = key;
    qDebug() << __func__ << 3690 << "ossUrl: " << QString::fromStdString(ossUrl);
    qDebug() << __func__ << 3691 << "objectKey: " << QString::fromStdString(objectKey);
    qDebug() << __func__ << 3692 << "bucket: " << QString::fromStdString(bucket);
    return true;
}

static bool uploadToOss(const std::string &filePath, const std::string &ossUrl, long &fileSize)
{
    FILE *fp = fopen(filePath.c_str(), "rb");
    if (!fp) {
        qCritical() << __func__ << 3701 << "open video file failed:" << QString::fromStdString(filePath);
        return false;
    }
    fseek(fp, 0, SEEK_END);
    fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (fileSize <= 0) {
        qCritical() << __func__ << 3710 << "video file is empty";
        fclose(fp);
        return false;
    }
    CURL *curl = curl_easy_init();
    if (!curl) {
        qCritical() << __func__ << 3718 << "curl_easy_init failed for oss upload";
        fclose(fp);
        return false;
    }
    struct curl_slist *slist = curl_slist_append(nullptr, "Content-Type: video/mp4");
    curl_easy_setopt(curl, 10002, ossUrl.c_str());
    curl_easy_setopt(curl, 10023, slist);
    curl_easy_setopt(curl, 54, 1L);
    curl_easy_setopt(curl, 46, 1L);
    curl_easy_setopt(curl, 10009, fp);
    curl_easy_setopt(curl, 20012, &curlWriteDiscard);
    curl_easy_setopt(curl, 30115, static_cast<long long>(fileSize));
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
    if (res != 0 || (httpCode != 200 && httpCode != 204)) {
        qWarning() << __func__ << 3747 << "oss upload failed";
        return false;
    }
    return true;
}

static bool notifyUploadResult(AppNetworkManager *netMgr, const std::string &baseUrl,
                               const std::string &authToken, const std::string &deviceId,
                               const std::string &jobId, const std::string &objectKey,
                               const std::string &bucket, const std::string &endpoint,
                               const std::string &filename, long fileSize)
{
    std::string url = baseUrl + "/api/v2/external/truck/firmware/device/delay_video2";
    Json::Value req(Json::objectValue);
    req["deviceId"] = deviceId;
    req["jobId"] = jobId;
    Json::Value storageFile(Json::objectValue);
    Json::Value meta(Json::objectValue);
    meta["fileSize"] = static_cast<long long>(fileSize);
    meta["contentType"] = "video/mp4";
    meta["codecType"] = Json::Value(Json::nullValue);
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
    headers.emplace_back("authToken: " + authToken);
    std::string rsp;
    int ret = netMgr->post(url, headers, body, rsp);
    qDebug() << __func__ << 3790 << "save result resp: " << QString::fromStdString(rsp);
    return ret == 0;
}

// Draft for 0x001c2658 (_Z18appPostVideoThreadPv)
void *appPostVideoThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    int retry = 20;
    while (!client->m_connected) {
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

    QString videoFileName = QFileInfo(videoPath).fileName();
    std::string ossUrl, objectKey, bucket, endpoint;
    std::string key = std::string("video/delayVideo/") + videoInfo.deviceId + "/" + videoInfo.jobID + ".mp4";

    if (!getPresignedUrl(client->m_netMgr, client->getBaseUrl(), videoInfo.authToken, key, ossUrl, objectKey, bucket, endpoint)) {
        qWarning() << __func__ << 3840 << "getPresignedUrl failed";
        return nullptr;
    }
    long fileSize = 0;
    if (!uploadToOss(videoPath.toStdString(), ossUrl, fileSize)) {
        qWarning() << __func__ << 3847 << "uploadToOss failed";
        return nullptr;
    }
    if (!notifyUploadResult(client->m_netMgr, client->getBaseUrl(), videoInfo.authToken, videoInfo.deviceId, videoInfo.jobID, objectKey, bucket, endpoint, videoFileName.toStdString(), fileSize)) {
        qWarning() << __func__ << 3854 << "notifyUploadResult failed";
        return nullptr;
    }
    qDebug() << __func__ << 3858 << "delay video upload complete";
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
    qDebug() << __func__ << "ossInfo rsp: " << QString().fromStdString(response);
    if (ret != 0) {
        qDebug() << __func__ << "app ossInfo printer failed";
        return -1;
    }
    if (QString().fromStdString(response).contains("page not found") || response.empty())
        return -1;

    Json::Reader reader;
    if (!reader.parse(response, root, true))
        return -1;
    if (root.isMember("code") && root["code"].isInt()) {
        if (root["code"].asInt() != 0) {
            if (root.isMember("msg") && root["msg"].isString()) {
                std::string msg = root["msg"].asString();
            }
            return -1;
        }
    }

    Json::Value data;
    if (root.isMember("data") && root["data"].isObject())
        data = root["data"];
    if (data.isMember("accessKeySecret") && data["accessKeySecret"].isString())
        m_ossInfo.accessKeySecret = data["accessKeySecret"].asString();
    if (data.isMember("accessKeyID") && data["accessKeyID"].isString())
        m_ossInfo.accessKeyId = data["accessKeyID"].asString();
    if (data.isMember("bucket") && data["bucket"].isString())
        m_ossInfo.bucket = data["bucket"].asString();
    if (data.isMember("endpoint") && data["endpoint"].isString())
        m_ossInfo.endpoint = data["endpoint"].asString();

    if (!m_ossInfo.accessKeySecret.empty() && !m_ossInfo.accessKeyId.empty() &&
        !m_ossInfo.bucket.empty() && !m_ossInfo.endpoint.empty()) {
        qDebug() << "../source/app/appClient.cpp" << __func__ << "secret: " << QString().fromStdString(m_ossInfo.accessKeySecret);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "keyId: " << QString().fromStdString(m_ossInfo.accessKeyId);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "bucket: " << QString().fromStdString(m_ossInfo.bucket);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "endPoint: " << QString().fromStdString(m_ossInfo.endpoint);
        return 0;
    }
    return -1;
}

// Copy of 0x001c4600 (AppClient::createUploadLogPthread)
void AppClient::createUploadLogPthread() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x40000);
    if (pthread_create(&tid, &attr, pthreadCopyLogfiles, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << " \xe5\x88\x9b\xe5\xbb\xba\xe6\x97\xa5\xe5\xbf\x97\xe4\xb8\x8a\xe4\xbc\xa0\xe7\xba\xbf\xe7\xa8\x8b\xe5\xa4\xb1\xe8\xb4\xa5";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << " \xe7\xba\xbf\xe7\xa8\x8b\xe6\xa0\x88\xe5\xa4\xa7\xe5\xb0\x8f: " << stacksize;
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// Draft for 0x001c474c (_ZN9AppClient13parseResponseESsSs)
void AppClient::parseResponse(std::string msg, std::string src)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << QString().fromStdString(msg);

    ffsdk::MutexLocker lock(&m_cmdMutex);
    Json::Reader reader;
    Json::Value root;

    if (QString().fromStdString(msg).indexOf("page not found") != -1 || msg.empty()) {
        qDebug() << __func__ << " page not found";
        return;
    }

    if (!reader.parse(msg, root, true)) {
        qDebug() << __func__ << " jsonReader error";
        std::string msgId = "";
        {
            std::string msgIdKey("\"msgId\"");
            size_t pos = msg.find(msgIdKey);
            const std::string &rawMsg = msg;
            if (pos != std::string::npos) {
                pos += msgIdKey.size();
                while (pos < rawMsg.size() && (rawMsg[pos] == ' ' || rawMsg[pos] == '\t')) ++pos;
                if (pos < rawMsg.size() && rawMsg[pos] == ':') {
                    ++pos;
                    while (pos < rawMsg.size() && (rawMsg[pos] == ' ' || rawMsg[pos] == '\t')) ++pos;
                    if (pos < rawMsg.size() && rawMsg[pos] == '"') {
                        for (size_t i = pos + 1; i < rawMsg.size() && rawMsg[i] != '"'; ++i) {
                            if (rawMsg[i] == '\\' && i + 1 < rawMsg.size()) {
                                msgId += '\\';
                                msgId += rawMsg[++i];
                            } else {
                                msgId += rawMsg[i];
                            }
                        }
                    }
                }
            }
        }
        ackCmdResult(msgId, src, "RECEIVED", "PARSE_ERROR", "json parse failed");
        qDebug() << __func__ << 2249
                 << "parse failed, ack FAILED msgId=" << QString().fromStdString(msgId)
                 << " from=" << QString().fromStdString(src);
        return;
    }

    if (!root.isMember("cmd") && !root.isMember("eventType")) {
        std::string msgId = "";
        if (root.isMember("cmdId"))
            msgId = root["cmdId"].asString();
        ackCmdResult(msgId, src, "RECEIVED", "UNKNOWN_CMD", "no cmd or eventType");
        qDebug() << __func__ << 2261
                 << " no cmd or eventType field, ack FAILED msgId="
                 << QString().fromStdString(msgId);
        return;
    }

    std::string msgId = "";
    if (root.isMember("cmdId"))
        msgId = root["cmdId"].asString();
    else if (root.isMember("msgId"))
        msgId = root["msgId"].asString();
    uint64_t curId = msgId.empty() ? 0 : strtoull(msgId.c_str(), nullptr, 10);
    if (curId != 0) {
        uint64_t lastId = static_cast<uint64_t>(getConfigFile()->configFile()->getCmdLastMsgId());
        if (curId <= lastId) {
            qDebug() << __func__ << 2283
                     << "out of order: msgId=" << QString().fromStdString(msgId)
                     << " curId=" << curId << " lastId=" << lastId
                     << ", ack FAILED and discard";
            ackCmdResult(msgId, src, "FAILED", "OUT_OF_ORDER",
                         "msgId less than or equal to lastMsgId");
            return;
        }
    }

    ackCmdResult(msgId, src, "RECEIVED", "", "");
    qDebug() << __func__ << 2293
             << "cmd valid, ack RECEIVED msgId=" << QString().fromStdString(msgId)
             << " from=" << QString().fromStdString(src);

    std::string cmd = root["cmd"].asString();
    std::string eventType = root["eventType"].asString();
    qDebug() << __func__ << " cmd: " << QString().fromStdString(cmd);
    qDebug() << __func__ << " eventType: " << QString().fromStdString(eventType);

    if (cmd == "newJob_cmd") {
        std::string jobId = "";
        std::string filepath = "";
        bool hasJobRouter = root.isMember("jobRouter");
        if (!root.isMember("jobInfo")) {
            qWarning() << __func__ << " no deviceSN";
            ackCmdResult(msgId, src, "FAILED", "INVALID_MSG", "no jobInfo");
            return;
        }
        Json::Value jobInfo = root["jobInfo"];
        if (!jobInfo.isArray()) {
            qWarning() << __func__ << " deviceSN is not array";
            ackCmdResult(msgId, src, "FAILED", "INVALID_MSG", "jobInfo not array");
            return;
        }
        bool found = false;
        for (unsigned int i = 0; i < jobInfo.size(); ++i) {
            if (jobInfo[static_cast<int>(i)][0].asString() == m_deviceSN) {
                jobId = jobInfo[static_cast<int>(i)][1].asString();
                if (hasJobRouter) {
                    filepath = jobInfo[static_cast<int>(i)][2].asString();
                }
                found = true;
                break;
            }
        }
        if (!found) {
            qWarning() << __func__ << " not print this deviceSN";
            return;
        }
        if (!hasJobRouter) {
            filepath = root["args"]["filepath"].asString();
        }
        std::string filename = root["args"]["filename"].asString();
        std::string thumbPath = root["args"]["thumbPath"].asString();
        std::string fileMd5 = root["args"]["fileMd5"].asString();
        bool printNow = root["args"]["printNow"].asBool();
        bool leveling = root["args"]["leveling"].asBool();
        emitNewjob(jobId, filepath, filename, thumbPath, fileMd5, printNow, leveling);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
        sleep(1);
    } else if (eventType == "slice_status_update") {
        if (!root.isMember("payload"))
            return;
        Json::Value payload = root["payload"];
        std::string sliceTaskId = "";
        std::string status = "";
        if (payload.isMember("sliceTaskId"))
            sliceTaskId = payload["sliceTaskId"].asString();
        if (payload.isMember("status"))
            status = payload["status"].asString();
        int waitingCount = (payload.isMember("queueInfo") && payload["queueInfo"].isMember("waitingCount"))
                               ? payload["queueInfo"]["waitingCount"].asInt() : 0;
        int progress = (payload.isMember("sliceProgress") && payload["sliceProgress"].isMember("percentage"))
                           ? payload["sliceProgress"]["percentage"].asInt() : 0;
        int64_t timestamp = payload.isMember("timestamp") ? payload["timestamp"].asInt64() : 0;
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "sliceTaskId:" << QString().fromStdString(sliceTaskId)
                 << "status:" << QString().fromStdString(status)
                 << "waitingCount:" << waitingCount
                 << "progress:" << progress
                 << "timestamp:" << QString::number(timestamp, 10);

        if (timestamp >= m_sliceTimestamp) {
            if (!sliceTaskId.empty() && !(m_sliceTaskId == sliceTaskId)) {
                m_sliceStatus = "";
                m_sliceTimestamp = 0;
                setSliceTaskId(sliceTaskId);
            }
        } else {
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << "Ignore outdated message, current timestamp:" << m_sliceTimestamp
                     << ", new timestamp:" << timestamp;
            return;
        }
        if (timestamp > 0)
            m_sliceTimestamp = timestamp;
        if (m_sliceStatus == "COMPLETED" || m_sliceStatus == "CANCELED" || m_sliceStatus == "FAILED") {
            if (!sliceTaskId.empty() && sliceTaskId == m_sliceTaskId && (status == "QUEUE" || status == "SLICING")) {
                qDebug() << __func__ << 2421
                         << "Ignore status after terminal state"
                         << "sliceTaskId:" << QString().fromStdString(sliceTaskId)
                         << "status:" << QString().fromStdString(status)
                         << "m_sliceStatus:" << QString().fromStdString(m_sliceStatus);
                return;
            }
        }
        if (status == "QUEUE") {
            if (m_sliceStatus != "QUEUE") {
                if (m_sliceStatus == "SLICING") {
                    if (sliceTaskId == m_sliceTaskId) {
                        qDebug() << __func__ << 2433
                                 << "Ignore same slice task"
                                 << QString().fromStdString(sliceTaskId)
                                 << "m_sliceStatus:" << QString().fromStdString(m_sliceStatus);
                        return;
                    }
                } else {
                    m_sliceStatus = "QUEUE";
                    emitCloudSliceQueueStart(sliceTaskId, waitingCount);
                }
            }
        } else if (status == "SLICING") {
            if (m_sliceStatus != "SLICING") {
                m_sliceStatus = "SLICING";
                emitCloudSliceStart(sliceTaskId);
            }
        } else if (status == "COMPLETED") {
            m_sliceStatus = "COMPLETED";
            emitCloudSliceCompleted();
        } else if (status == "CANCELED") {
            m_sliceStatus = "CANCELED";
            emitCloudSliceCancelSlice(sliceTaskId);
        } else if (status == "FAILED") {
            m_sliceStatus = "FAILED";
            emitCloudSliceEnd();
        }
        if (status == "QUEUE" && waitingCount > 0) {
            emitCloudSliceQueueUpdate(waitingCount);
        } else if (status == "SLICING" && progress > 0) {
            emitCloudSliceProgressUpdate(progress);
        }
    } else if (cmd == "slice_start_cmd") {
        std::string sliceTaskId = "";
        if (root.isMember("payload") && root["payload"].isMember("sliceTaskId"))
            sliceTaskId = root["payload"]["sliceTaskId"].asString();
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
        if (m_sliceTaskId == sliceTaskId) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "same slice task";
            emitCloudSliceTaskSame(sliceTaskId);
            ackCmdResult(msgId, src, "SUCCESSED", "", "");
            return;
        }
        if (MainWindow::instMainWindow && MainWindow::instMainWindow->getMainMachineStatus() != 0) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "device busy";
            emitCloudSliceStartDeviceRet(sliceTaskId, "failed");
            ackCmdResult(msgId, src, "FAILED", "DEVICE_BUSY", "device not ready");
            return;
        }
        setSliceTaskId(sliceTaskId);
        emitCloudSliceStart(sliceTaskId);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "slice_cancel_cmd") {
        std::string sliceTaskId = "";
        if (root.isMember("payload") && root["payload"].isMember("sliceTaskId"))
            sliceTaskId = root["payload"]["sliceTaskId"].asString();
        m_sliceStatus = "CANCELED";
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "cancel sliceTaskId:" << QString().fromStdString(sliceTaskId);
        emitCloudSliceCancelSlice(sliceTaskId);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "lightControl_cmd") {
        std::string status = root["args"]["status"].asString();
        qDebug() << __func__
                 << " status: " << QString().fromStdString(status);
        emitLightControl(status);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "circulateCtl_cmd") {
        std::string internal = root["args"]["internal"].asString();
        std::string external = root["args"]["external"].asString();
        emitCircleFanControl(internal, external);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "temperatureCtl_cmd") {
        int platform = (root["args"].isMember("platform") && root["args"].isObject()) ? root["args"]["platform"].asInt() : 0;
        int rightNozzle = (root["args"].isMember("rightNozzle") && root["args"].isObject()) ? root["args"]["rightNozzle"].asInt() : 0;
        int leftNozzle = (root["args"].isMember("leftNozzle") && root["args"].isObject()) ? root["args"]["leftNozzle"].asInt() : 0;
        int chamber = (root["args"].isMember("chamber") && root["args"].isObject()) ? root["args"]["chamber"].asInt() : 0;
        emitTemperatureControl(platform, rightNozzle, leftNozzle, chamber);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "printerCtl_cmd") {
        float zOffset = (root["args"].isMember("zAxisCompensation") && root["args"].isObject()) ? root["args"]["zAxisCompensation"].asFloat() : 0.0f;
        if (zOffset > -190.0f && zOffset < -90.0f) {
            zOffset = 0.0f;
        }
        int speed = (root["args"].isMember("speed") && root["args"].isObject()) ? root["args"]["speed"].asInt() : 0;
        int chamberFan = (root["args"].isMember("chamberFan") && root["args"].isObject()) ? root["args"]["chamberFan"].asInt() : 0;
        int coolingFan = (root["args"].isMember("coolingFan") && root["args"].isObject()) ? root["args"]["coolingFan"].asInt() : 0;
        emitPrintSetControl(zOffset, speed, chamberFan, coolingFan);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "jobCtl_cmd") {
        std::string jobID = root["args"]["jobID"].asString();
        std::string action = root["args"]["action"].asString();
        emitPrintAction(jobID, action);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "delayClose_cmd") {
        std::string autoOff = root["args"]["automaticShutdown"].asString();
        int delayTime = root["args"]["shutdownAfterTime"].asInt();
        emitPowerOff(autoOff, delayTime);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "reName_cmd") {
        std::string name = root["args"]["name"].asString();
        emitReName(name);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "calibration_cmd") {
        std::string levelingDetection = root["args"]["levelingDetection"].asString();
        std::string vibrationCompensation = root["args"]["vibrationCompensation"].asString();
        emitCalibration(levelingDetection, vibrationCompensation);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "streamCtrl_cmd") {
        std::string action = root["args"]["action"].asString();
        emitCameraControl(action);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "userProfile_cmd") {
        std::string name = root["args"]["name"].asString();
        std::string avatar = root["args"]["avatar"].asString();
        emitChangeUserInfo(name, avatar);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "deviceUnregister_cmd") {
        emitRemoveFromServer();
    } else if (cmd == "stateCtrl_cmd") {
        std::string action = root["args"]["action"].asString();
        emitStateControl(action);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "deviceUpdateDetail_cmd") {
        emitUpdateDetail();
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "newLocalJob_cmd") {
        std::string jobId = root["args"]["jobId"].asString();
        std::string fileName = root["args"]["fileName"].asString();
        std::string filepath = "";
        std::string thumbPath = root["args"]["thumbPath"].asString();
        std::string fileMd5 = "";
        bool printNow = root["args"]["printNow"].asBool();
        bool leveling = root["args"]["leveling"].asBool();
        emitNewjob(jobId, filepath, fileName, thumbPath, fileMd5, printNow, leveling);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "upload_log_cmd") {
        std::string action = root["args"]["action"].asString();
        createUploadLogPthread();
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
    } else if (cmd == "excludeObjects_cmd") {
        Json::Value args = root["args"];
        Json::Value objs = args["objects"];
        Json::Value arr(Json::nullValue);
        if (objs.isArray() && objs.size() > 0) {
            for (unsigned int i = 0; i < objs.size(); ++i) {
                arr["objects"].append(Json::Value(objs[static_cast<int>(i)].asString()));
            }
        }
        Json::FastWriter writer;
        std::string payloadStr = writer.write(arr);
        sig_excludeObjectsCmd(payloadStr);
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
        appStartPostStatus();
        if (root.isMember("ackRequired") && root["ackRequired"].asBool() && !msgId.empty() && m_mqttManager) {
            Json::Value ack;
            ack["eventType"] = "cmd_ack";
            ack["payload"]["msgId"] = msgId;
            Json::FastWriter w2;
            m_mqttManager->sendTeamDataMsg(w2.write(ack));
        }
    } else if (cmd == "pull_global_domain_cmd") {
        if (!m_domainMgr) {
            ackCmdResult(msgId, src, "FAILED", "INTERNAL_ERROR", "domain manager unavailable");
            return;
        }
        m_domainMgr->requestRefreshNow();
        ackCmdResult(msgId, src, "SUCCESSED", "", "");
        qDebug() << __func__ << 2700
                 << "pull_global_domain_cmd, msgId=" << QString().fromStdString(msgId)
                 << " from=" << QString().fromStdString(src);
    }
}

// Copy of 0x001c88ac (AppClient::slotMqttMsg)
void AppClient::slotMqttMsg(std::string msg)
{
    parseResponse(msg, "MQTT");
}

// Copy of 0x001c89a0 (AppClient::slotHttpCmdMsg)
void AppClient::slotHttpCmdMsg(std::string msg)
{
    parseResponse(msg, "HTTP");
}

// Draft for 0x001c8a94 (_ZN9AppClient18getGcodeListDetailE13GcodeFileInfoSsSs)
Json::Value AppClient::getGcodeListDetail(GcodeFileInfo info, std::string storageUrl,
                                          std::string storageKey)
{
    Json::Value detail;
    detail["name"] = ffsdk::FileManager::fileName(info.s30.toStdString());
    detail["storageUrl"] = storageUrl;
    detail["storageKey"] = storageKey;
    detail["printingTime"] = info.f00;
    detail["totalFilamentWeight"] = static_cast<double>(info.f2c);
    qDebug() << __func__ << 4741 << "file:" << info.s30
             << "printingTime:" << info.f00
             << "totalFilamentWeight:" << info.f2c;

    Json::Value toolDatas(Json::arrayValue);
    const bool ifsEnabled = PrintList::getInstance()->getFileIfsEnable(info.s30);
    detail["useMatlStation"] = (info.f04 > 0 && ifsEnabled);
    detail["gcodeToolCnt"] = info.f04;

    Json::Value tool;
    const QString slotIds = PrintList::getInstance()->getFileSlotId(info.s30);
    int count = 0;
    for (int i = 0; i < 1; ++i) {
        if (info.f08 & (1 << i)) {
            const std::string materialColor = info.s34
                .section(QRegExp(";"), i, i, QString::SectionSkipEmpty).trimmed().toStdString();
            const std::string materialName = info.s38
                .section(QRegExp(";"), i, i, QString::SectionSkipEmpty).trimmed().toStdString();
            const QString slot = slotIds.section(QRegExp(";"), i, i, QString::SectionSkipEmpty).trimmed();

            tool["toolID"] = i;
            tool["slotID"] = slot.toInt();
            tool["materialName"] = materialName;
            tool["materialColor"] = materialColor;
            tool["filamentWeight"] = static_cast<double>(info.arr2[i]);
            toolDatas[count] = tool;
            qDebug() << __func__ << 4767 << "i:" << i << "count:" << count
                     << "filamentWeight:" << info.arr2[i];
            ++count;
        }
    }

    detail["gcodeToolDatas"] = toolDatas;
    return detail.isNull() ? Json::Value() : std::move(detail);
}

// Copy of 0x001c91e4 (AppClient::doCloudSliceTaskSame)
void AppClient::doCloudSliceTaskSame(std::string sliceTaskId) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root;
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = "success";
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_start_return";
    m_netMgr->post(url, headers, body, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// Copy of 0x001c9614 (AppClient::doCloudSliceStartDeviceRet)
void AppClient::doCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root;
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = result;
    root["errorCode"] = "E0000";
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_start_return";
    m_netMgr->post(url, headers, body, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// Copy of 0x001c9a74 (AppClient::doCloudSliceCancel)
void AppClient::doCloudSliceCancel(std::string sliceTaskId, std::string result) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root;
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = result;
    root["errorCode"] = "E0000";
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_cancel_return";
    m_netMgr->post(url, headers, body, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// Copy of 0x001c9ed4 (AppClient::doDeviceSliceCancel)
void AppClient::doDeviceSliceCancel() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(m_sliceTaskId);
    std::vector<std::string> headers;
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/cancel?sliceTaskId=" + m_sliceTaskId;
    m_netMgr->get(url, headers, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// Draft for 0x001ca210 (_ZN9AppClient14fileUploadListEi)
int AppClient::fileUploadList(int mode)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << "\xe5\xbc\x80\xe5\xa7\x8b\xe6\x89\xa7\xe8\xa1\x8c\xe6\x96\x87\xe4\xbb\xb6\xe4\xb8\x8a\xe4\xbc\xa0\xe6\xb5\x81\xe7\xa8\x8b";
    (void)mode;

    AppRegInfo regInfo;
    getAppRegInfo(regInfo);

    // Step 1: delete existing remote thumbnails.
    {
        std::string delUrl = getBaseUrl() + "/api/v2/external/truck/firmware/device/thumbnail/delete";
        std::string delBody("");
        std::string delRsp;
        int httpStatus = 0;
        int ret = postWithTokenRetry(delUrl, delBody, delRsp, httpStatus);
        qDebug() << __func__ << ret << "Thumbnail delete interface response:" << QString::fromStdString(delRsp);
    }

    // Step 2: clear local thumbnail cache and enumerate local print files.
    ffsdk::FileManager::removeDir(QString("/data/uploadThumbnail").toStdString(), true);
    sync();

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
    fileList.reverse();
    files.assign(fileList.begin(), fileList.end());

    // Step 3: prepare local thumbnails.
    QList<thumbnailMgr> thumbnailList;
    for (size_t i = 0; i < files.size(); ++i) {
        QString filePath = QString::fromStdString(files[i].name);
        QString fileName = QString::fromStdString(ffsdk::FileManager::fileName(files[i].name));
        QString suffix = QFileInfo(filePath).suffix().toLower();
        QString baseName = QFileInfo(filePath).completeBaseName().trimmed();

        thumbnailMgr mgr;
        mgr.name = fileName;
        QString outName = baseName + (suffix == "3mf" ? ".png" : ".bmp");
        mgr.thumPath = QString("/data/uploadThumbnail") + "/" + outName;

        if (suffix == "3mf") {
            QString srcPng = QString("/data/3mf/thum") + "/" + QFileInfo(filePath).fileName() + ".png";
            if (!QFile::exists(srcPng)) {
                srcPng = ICON_PATH + "G_File.png";
            }
            ffsdk::FileManager::copy(srcPng.toStdString(), mgr.thumPath.toStdString());
            sync();
        } else {
            QImage img = readFileGetImage(filePath, 0, 0, true);
            if (!img.isNull()) {
                img.save(mgr.thumPath, "BMP", -1);
                qDebug() << __func__ << "\xe6\x88\x90\xe5\x8a\x9f\xe7\x94\x9f\xe6\x88\x90G\xe4\xbb\xa3\xe7\xa0\x81\xe7\xbc\xa9\xe7\x95\xa5\xe5\x9b\xbe\xef\xbc\x9a" << mgr.thumPath;
            } else {
                QFile::copy(ICON_PATH + "G_File.bmp", mgr.thumPath);
                qDebug() << __func__ << "\xe7\x94\x9f\xe6\x88\x90G\xe4\xbb\xa3\xe7\xa0\x81\xe7\xbc\xa9\xe7\x95\xa5\xe5\x9b\xbe\xe5\xa4\xb1\xe8\xb4\xa5\xef\xbc\x8c\xe4\xbd\xbf\xe7\x94\xa8\xe9\xbb\x98\xe8\xae\xa4\xe5\x9b\xbe\xe6\xa0\x87\xef\xbc\x9a" << mgr.thumPath;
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
    for (thumbnailMgr &item : thumbnailList) {
        QString key = "device/thumbnail/" + QString::fromStdString(regInfo.s00) + "/" + QFileInfo(item.thumPath).fileName();
        keys.append(Json::Value(key.toStdString()));
    }

    Json::Value cfgReq(Json::objectValue);
    cfgReq["keys"] = keys;
    cfgReq["opType"] = "common";

    std::string cfgUrl = getBaseUrl() + "/api/v2/external/truck/device/upload/config";
    Json::FastWriter cfgWriter;
    std::string cfgBody = cfgWriter.write(cfgReq);
    std::string cfgRsp;
    int cfgStatus = 0;
    int cfgRet = postWithTokenRetry(cfgUrl, cfgBody, cfgRsp, cfgStatus);
    qDebug() << __func__ << cfgRet << "Pre-signed URL interface response:" << QString::fromStdString(cfgRsp);
    if (cfgRet != 0) {
        qWarning() << __func__ << "Failed to obtain the pre-signed URL. Network error. ret=" << cfgRet;
        return -1;
    }

    Json::Reader cfgReader;
    Json::Value cfgRoot(Json::objectValue);
    if (!cfgReader.parse(cfgRsp, cfgRoot, false)) {
        qWarning() << __func__ << "Error occurred while parsing the pre-signed URL response (not in JSON format)";
        return -1;
    }

    if (cfgRoot["code"].isInt() && cfgRoot["code"].asInt() != 0) {
        std::string msg = cfgRoot["message"].isString() ? cfgRoot["message"].asString() : "Unknow";
        qWarning() << __func__ << "The interface returned an error, code=" << cfgRoot["code"].asInt()
                   << "\xef\xbc\x8cmsg=" << QString::fromStdString(msg);
        return -1;
    }

    Json::Value data = cfgRoot["data"];
    Json::Value urls = data["keyMap"];
    std::string method = data["method"].asString();
    if (!urls.isObject() || urls.empty()) {
        qWarning() << __func__ << "The keyMap returned by the interface is either empty or has an incorrect format.";
        return -1;
    }
    if (method != "PUT") {
        qWarning() << __func__ << "Unsupported upload method:" << QString::fromStdString(method);
        return -1;
    }

    if (!data.isMember("bucket") || !data["bucket"].isString()) {
        qWarning() << __func__ << "The bucket field is missing in the data returned by the interface.";
        return -1;
    }
    std::string bucket = data["bucket"].asString();

    if (!data.isMember("endpoint") || !data["endpoint"].isString()) {
        qWarning() << __func__ << "The endpoint field is missing in the data returned by the interface.";
        return -1;
    }
    std::string endpoint = data["endpoint"].asString();

    // Step 5: upload each thumbnail with libcurl HTTP PUT.
    for (thumbnailMgr &item : thumbnailList) {
        QFileInfo fi(item.thumPath);
        QString fileName = fi.fileName();
        std::string key = "device/thumbnail/" + regInfo.s00 + "/" + fileName.toStdString();
        QString encoded = QString(QUrl::toPercentEncoding(fileName));
        std::string encodedKey = "device/thumbnail/" + regInfo.s00 + "/" + encoded.toStdString();
        std::string putUrl;
        if (urls.isMember(key)) {
            putUrl = urls[key].asString();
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
                            std::string ossUrl = "https://" + bucket + "." + endpoint + "/" + encodedKey;
                            item.ossUrl = QString::fromStdString(ossUrl);
                        }
                        curl_easy_cleanup(curl);
                    }
                    std::fclose(fp);
                }
            }
        }
    }

    // Step 6: build callback JSON.
    qDebug() << __func__ << "开始向服务器同步上传结果";
    Json::Value fileMeta(Json::arrayValue);
    Json::Value fileDetail(Json::arrayValue);
    Json::Value meta(Json::objectValue);
    int idx = 0;
    for (thumbnailMgr &item : thumbnailList) {
        meta["name"] = item.name.toStdString();
        meta["contentType"] = "";
        meta["size"] = static_cast<long long>(QFileInfo(item.thumPath).size());
        meta["storageKey"] = item.objectName.toStdString();
        meta["storageUrl"] = item.ossUrl.toStdString();
        meta["uploadStatus"] = item.ossUrl.isEmpty() ? "failed" : "success";
        fileMeta.append(meta);

        QString fullPath = (QString("/data") + "/") + item.name;
        fileDetail[idx++] = getGcodeListDetail(
            PrintList::getInstance()->getFileInfoOrParse(fullPath),
            item.ossUrl.toStdString(),
            item.objectName.toStdString());
    }

    // Step 6: callback with upload results.
    AppRegInfo callbackDevInfo;
    getAppRegInfo(callbackDevInfo);

    Json::Value cbReq(Json::objectValue);
    cbReq["deviceID"] = callbackDevInfo.s00;
    cbReq["bucket"] = bucket;
    cbReq["endpoint"] = endpoint;
    cbReq["fileMeta"] = fileMeta;
    cbReq["fileDetail"] = fileDetail;

    Json::FastWriter cbWriter;
    std::string cbBody = cbWriter.write(cbReq);
    std::string cbUrl = getBaseUrl() + "/api/v2/external/truck/firmware/device/local_file/callback";
    qDebug() << __func__ << 4264 << "callbackDevInfo.AuthToken:"
             << QString::fromStdString(callbackDevInfo.s04);
    qDebug() << __func__ << "Callback request URL:" << QString::fromStdString(cbUrl);
    qDebug() << __func__ << "Callback request body:" << QString::fromStdString(cbBody);
    std::string cbRsp;
    int cbStatus = 0;
    int cbRet = postWithTokenRetry(cbUrl, cbBody, cbRsp, cbStatus);

    if (cbRet != 0) {
        qWarning() << __func__ << "Failed to upload results synchronously: Network request error, ret=" << cbRet;
        return -1;
    }
    if (cbRsp.empty() || QString::fromStdString(cbRsp).contains("page not found")) {
        qWarning() << __func__ << "Failed to synchronize upload results: The server is unresponsive or the interface does not exist.";
        qDebug() << __func__ << "Server callback response:" << QString::fromStdString(cbRsp);
        return -1;
    }

    Json::Reader cbReader;
    Json::Value cbRoot(Json::objectValue);
    if (!cbReader.parse(cbRsp, cbRoot, false)) {
        qWarning() << __func__ << "Failed to upload results synchronously: Server response is not in JSON format";
        qDebug() << __func__ << "Server callback response:" << QString::fromStdString(cbRsp);
        return -1;
    }

    if (cbRoot.isMember("code") && cbRoot["code"].isInt()) {
        int code = cbRoot["code"].asInt();
        if (code == 0) {
            qDebug() << __func__ << "The results were successfully uploaded to the server for synchronization.";
            qDebug() << __func__ << "Server callback response:" << QString::fromStdString(cbRsp);
            return 0;
        }
        std::string errMsg = "Unknow";
        if (cbRoot.isMember("message") && cbRoot["message"].isString()) {
            errMsg = cbRoot["message"].asString();
        }
        qWarning() << __func__ << "Failed to synchronize upload results: The server returned an error\xef\xbc\x8c" "code=" << code
                   << "\xef\xbc\x8cmsg=" << QString::fromStdString(errMsg);
        return -1;
    }
    return -1;
}

// Copy of 0x001cc77c (uploadFileListThread)
void *uploadFileListThread(void *arg)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << "start";
    AppClient *self = static_cast<AppClient *>(arg);
    self->m_mutex238.lock();
    self->fileUploadList(10);
    self->m_mutex238.unlock();
    qDebug() << "../source/app/appClient.cpp" << __func__ << "end";
    return 0;
}

// Draft for 0x001cc884 (_ZN9AppClient17doLocalFileUpdateEv)
#ifdef USE_EXT_TPL
extern template std::vector<std::string>::~vector();
extern template void std::vector<std::string>::emplace_back<std::string>(std::string &&);
extern template std::vector<ffsdk::FileInfo>::~vector();
#endif
// COPY-ADDR: FIRMWAREEXE 0x001cc884
// COPY-SYM: _ZN9AppClient17doLocalFileUpdateEv
void AppClient::doLocalFileUpdate()
{
    std::vector<ffsdk::FileInfo> entries;
    std::vector<std::string> suffixes;
    suffixes.emplace_back(std::string(".g"));
    suffixes.emplace_back(std::string(".gx"));
    suffixes.emplace_back(std::string(".gcode"));
    suffixes.emplace_back(std::string(".3mf"));

    const int listRet = ffsdk::FileManager::entryList(entries, QString("/data").toStdString(),
                                                      false, true, true, "", suffixes);
    if (listRet != 0 || entries.size() == 0) {
        qDebug() << __func__ << "ffsdk::FileManager::entryList error or is empty";
        return;
    }

    AppPostStatus status;
    getAppPostStatus(status);
    Json::Value request;
    request["deviceID"] = status.s04;
    Json::Value files;
    Json::Value file;
    for (unsigned int i = 0; i < entries.size(); ++i) {
        file["name"] = entries[i].name;
        file["time"] = timeToString(entries[i].mtime);
        files[static_cast<int>(i)] = file;
    }
    request["files"] = files;
    Json::FastWriter writer;
    const std::string body = writer.write(request);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string response;
    const std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/device/localFileName";
    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    qDebug() << __func__ << "data: " << QString().fromStdString(body);
    m_netMgr->post(url, headers, body, response);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(response);

    for (unsigned int i = 0; i < entries.size(); ++i) {
        const QPixmap thumbnail = readFileGetPixmap(QString().fromStdString(entries[i].name), 200, 200, true);
        const QString imagePath = "/data/updateFile.bmp";
        if (!thumbnail.isNull()) {
            thumbnail.save(imagePath);
        } else {
            QFile f;
            f.copy(ICON_PATH + "G_File.bmp", imagePath);
        }
        sync();

        QImage image(imagePath);
        QByteArray bytes;
        QBuffer buffer(&bytes);
        image.save(&buffer, "BMP");
        const QByteArray base64 = bytes.toBase64();
        buffer.close();
        const QString encoded(base64);

        Json::Value thumbnailRequest;
        thumbnailRequest["deviceID"] = status.s04;
        thumbnailRequest["fileName"] = entries[i].name;
        thumbnailRequest["image"] = encoded.toStdString();
        Json::FastWriter thumbnailWriter;
        const std::string thumbnailBody = thumbnailWriter.write(thumbnailRequest);
        std::vector<std::string> thumbnailHeaders;
        thumbnailHeaders.emplace_back(std::string("Content-Type: application/json"));
        std::string thumbnailResponse;
        const std::string thumbnailUrl =
            getBaseUrl() + "/api/v2/external/truck/firmware/device/localFileThum";
        qDebug() << __func__ << "url: " << QString().fromStdString(thumbnailUrl);
        qDebug() << __func__ << "data: " << QString().fromStdString(thumbnailBody);
        const int result = m_netMgr->post(thumbnailUrl, thumbnailHeaders, thumbnailBody, thumbnailResponse);
        qDebug() << __func__ << "thum rsp: " << QString().fromStdString(thumbnailResponse);
        qDebug() << __func__ << "thum ret: " << result;
    }
}

// Copy of 0x001cd5b0 (appLocalFileListThread)
void *appLocalFileListThread(void *arg)
{
    AppClient *self = static_cast<AppClient *>(arg);
    self->m_b3ec = false;
    self->doLocalFileUpdate();
    self->m_b3ec = true;
    return 0;
}

// Copy of 0x001cd5c8 (AppClient::getFileMd5)
QString AppClient::getFileMd5(QString filePath)
{
    QFile file(filePath);
    QCryptographicHash md5(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray ba;
    md5.reset();
    do {
        md5.addData(file.read(4096));
        if (file.error() > 0) {
            qWarning() << "../source/app/appClient.cpp" << __FUNCTION__ << "read dst file error:" << file.error();
            return "";
        }
    } while (!file.atEnd());
    ba = md5.result();
    file.close();
    QString res(ba.toHex().constData());
    return res;
}

// Draft for 0x001cd7b4 (_ZN9AppClient20ossSendLocalFileListEi)
int AppClient::ossSendLocalFileList(int mode)
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    (void)mode;

    std::string scheme = "https://";
    std::string ep = m_ossInfo.endpoint;
    std::string endpoint = scheme + ep;
    std::string accessKeyId = m_ossInfo.accessKeyId;
    std::string accessKeySecret = m_ossInfo.accessKeySecret;
    std::string bucket = m_ossInfo.bucket;
    std::string objectPrefix = "device/thumbnail/" + getConfigFile()->configFile()->getPrinterSerialNumber() + "/";

    QString thumbDir("/data/uploadThumbnail");
    ffsdk::FileManager::removeDir(thumbDir.toStdString(), true);
    sync();

    QString dataDir("/data");
    std::vector<ffsdk::FileInfo> files;
    std::vector<std::string> suffixes;
    suffixes.emplace_back(std::string(".g"));
    suffixes.emplace_back(std::string(".gx"));
    suffixes.emplace_back(std::string(".gcode"));
    suffixes.emplace_back(std::string(".3mf"));
    int ret = ffsdk::FileManager::entryList(files, dataDir.toStdString(), false, true, false, std::string(""), suffixes);
    if (ret != 0) {
        qWarning() << "../source/app/appClient.cpp" << __func__ << "ffsdk::FileManager::entryList error";
        return -1;
    }

    std::list<ffsdk::FileInfo> fileList(files.begin(), files.end());
    files.clear();
    fileList.sort(compare_character_time());
    fileList.reverse();
    for (const ffsdk::FileInfo &entry : fileList) {
        files.push_back(entry);
    }
    fileList.clear();

    QList<thumbnailMgr> thumbnailList;
    thumbnailList.clear();
    thumbnailMgr mgr;
    for (size_t i = 0; i < files.size(); ++i) {
        QString filePath = QString::fromStdString(files[i].name);
        QString fileName = QString::fromStdString(ffsdk::FileManager::fileName(files[i].name));
        QString suffix = QFileInfo(filePath).suffix();
        QString dstPath;
        if (suffix == "3mf") {
            QString srcPng = (QString("/data/3mf/thum") + "/") + QFileInfo(filePath).fileName() + ".png";
            if (!QFile(srcPng).exists()) {
                srcPng = ICON_PATH + "G_File.png";
            }
            QString dstPng = (QString("/data/uploadThumbnail") + "/") + QFileInfo(filePath).completeBaseName().trimmed() + ".png";
            ffsdk::FileManager::copy(srcPng.toStdString(), dstPng.toStdString());
            dstPath = dstPng;
        } else {
            QImage img = readFileGetImage(filePath, 0, 0, true);
            QString dstBmp = (QString("/data/uploadThumbnail") + "/") + QFileInfo(filePath).completeBaseName().trimmed() + ".bmp";
            if (!img.isNull()) {
                img.save(dstBmp, "BMP", -1);
                qWarning() << "../source/app/appClient.cpp" << __func__ << "gcode image";
                dstPath = dstBmp;
            } else {
                QFile file;
                file.copy(ICON_PATH + "G_File.bmp", dstBmp);
                qWarning() << "../source/app/appClient.cpp" << __func__ << "gcode image error, go default image";
                dstPath = dstBmp;
            }
        }
        sync();
        mgr.name = fileName;
        mgr.thumPath = dstPath;
        mgr.objectName = QString::fromStdString(objectPrefix) + QFileInfo(dstPath).fileName();
        mgr.ossUrl = "https://" + QString().fromStdString(bucket) + "." + QString().fromStdString(m_ossInfo.endpoint) + "/" + mgr.objectName;
        thumbnailList.append(mgr);
    }

    for (int i = 0; i < thumbnailList.size(); ++i) {
        mgr = thumbnailList.at(i);
        qDebug() << "\n";
        qDebug() << "thumbnailList name: " << mgr.name;
        qDebug() << "thumbnailList thumPath: " << mgr.thumPath;
        qDebug() << "thumbnailList objectName: " << mgr.objectName;
        qDebug() << "thumbnailList ossUrl: " << mgr.ossUrl;
    }

    AlibabaCloud::OSS::InitializeSdk();
    AlibabaCloud::OSS::ClientConfiguration conf;
    AlibabaCloud::OSS::OssClient client(endpoint, accessKeyId, accessKeySecret, conf);
    AlibabaCloud::OSS::TransferProgress progress = { ProgressCallback, nullptr };

    for (int i = 0; i < thumbnailList.size(); ++i) {
        mgr = thumbnailList.at(i);
        std::string thumPath = mgr.thumPath.toStdString();
        std::string objectName = mgr.objectName.toStdString();

        std::shared_ptr<std::iostream> content = std::make_shared<std::fstream>(
            thumPath, std::ios::in | std::ios::binary);
        AlibabaCloud::OSS::PutObjectRequest request(bucket, objectName, content);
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
    }
    AlibabaCloud::OSS::ShutdownSdk();

    Json::Value body;
    Json::Value fileMeta;
    Json::Value meta;
    for (int i = 0; i < thumbnailList.size(); ++i) {
        mgr = thumbnailList.at(i);
        QFileInfo imgInfo(mgr.thumPath);
        meta["contentType"] = "";
        meta["size"] = static_cast<long long>(imgInfo.size());
        meta["storageKey"] = mgr.objectName.toStdString();
        meta["storageUrl"] = mgr.ossUrl.toStdString();
        meta["name"] = mgr.name.toStdString();
        fileMeta.append(meta);
    }

    AppRegInfo regInfo;
    getAppRegInfo(regInfo);
    body["deviceID"] = regInfo.s00;
    body["auth"] = regInfo.s04;
    body["bucket"] = bucket;
    body["endpoint"] = m_ossInfo.endpoint;
    body["fileMeta"] = fileMeta;

    Json::FastWriter writer;
    std::string reqBody = writer.write(body);
    std::vector<std::string> headers;
    headers.emplace_back(std::string("Content-Type: application/json"));
    std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/device/local_file/callback";

    qDebug() << __func__ << "url: " << QString().fromStdString(url);
    qDebug() << __func__ << "data: " << QString().fromStdString(reqBody);

    std::string rsp;
    int postRet = m_netMgr->post(url, headers, reqBody, rsp);
    qDebug() << __func__ << "rsp: " << QString().fromStdString(rsp);

    if (postRet != 0) {
        qDebug() << __func__ << "app ossInfo printer failed";
        return -1;
    }
    if (QString::fromStdString(rsp).contains("page not found")) {
        return -1;
    }

    Json::Reader reader;
    if (!reader.parse(rsp, body, false)) {
        return -1;
    }
    if (body.isMember("code") && body["code"].isInt()) {
        int code = body["code"].asInt();
        if (code != 0) {
            if (body.isMember("msg") && body["msg"].isString()) {
                (void)body["msg"].asString();
            }
            return code;
        }
    }
    return 0;
}

// Draft for 0x001cf7d8 (_ZN9AppClient22ossRemoveLocalFileListEv)
int AppClient::ossRemoveLocalFileList()
{
    using namespace AlibabaCloud::OSS;
    qDebug() << "../source/app/appClient.cpp" << __func__;

    std::string scheme = "https://";
    std::string ep = m_ossInfo.endpoint;
    std::string endpoint = scheme + ep;
    const std::string accessKeyId = m_ossInfo.accessKeyId;
    const std::string accessKeySecret = m_ossInfo.accessKeySecret;
    const std::string bucket = m_ossInfo.bucket;
    const std::string prefix = "device/thumbnail/" + getConfigFile()->configFile()->getPrinterSerialNumber() + "/";

    InitializeSdk();
    ClientConfiguration configuration;
    configuration.verifySSL = false;
    OssClient client(endpoint, accessKeyId, accessKeySecret, configuration);
    std::string marker = "";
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
        for (const auto &object : result.ObjectSummarys()) {
            DeleteObjectRequest req(bucket, object.Key());
            auto delOutcome = client.DeleteObject(req);
        }
        marker = result.NextMarker();
        truncated = result.IsTruncated();
    } while (truncated);
    ShutdownSdk();
    return 0;
}

// Copy of 0x001cffe8 (AppClient::logFileUpload)
int AppClient::logFileUpload(QString path)
{
    AppRegInfo info;
    getAppRegInfo(info);
    OssLogUploader uploader;
    QString authToken;
    authToken.clear();
    if (!info.s34.empty()) {
        authToken = QString::fromStdString(info.s34);
    } else {
        qDebug() << __FUNCTION__ << " AuthToken null!";
    }
    return uploader.uploadLogFile(path, authToken);
}

// Copy of 0x001d01c0 (pthreadCopyLogfiles)
static void *pthreadCopyLogfiles(void *arg) {
    AppClient *appClient = (AppClient *)arg;
    QString sn = QString().fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()).trimmed();
    QString machineName = "Adventurer5MPro";
    QString zipFile = "/data/" + machineName + "-" + sn + "-log.zip";
    appClient->deleteLogFile(zipFile);
    QString cmd = "zip -r -P'FFP0286&*%root' /data/" + machineName + "-" + sn + "-log.zip /data/logFiles/*.log";
    int ret = system(cmd.toStdString().c_str());
    sync();
    sleep(1);
    qDebug() << __FUNCTION__ << " \xE5\x8E\x8B\xE7\xBC\xA9\xE5\x91\xBD\xE4\xBB\xA4\xE6\x89\xA7\xE8\xA1\x8C\xE7\xBB\x93\xE6\x9E\x9C ret: " << ret;
    sync();
    sleep(1);
    appClient->logFileUpload("/data/" + machineName + "-" + sn + "-log.zip");
    return NULL;
}
