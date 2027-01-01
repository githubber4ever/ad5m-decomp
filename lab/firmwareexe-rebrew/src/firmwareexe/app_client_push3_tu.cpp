#include <QtCore/QBuffer>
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
    ~OssError() = default;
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
    void lock();
    void unlock();
};

class MutexLocker {
    Mutex *m_;
public:
    explicit MutexLocker(Mutex *m) : m_(m) { m_->lock(); }
    ~MutexLocker() { m_->unlock(); }
    void unlock() { m_->unlock(); }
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
};

struct EXCLUDE_OBJECT {
    std::string name;
    uint8_t pad_04[0x0c];
    bool excluded;
};

class Print {
    uint8_t pad00[0x110];
public:
    static Print *instPrint;
    enum State { Playing = 2, Paused = 4 };
    State m_printState;
    uint8_t pad114[0x424 - 0x114];
    QList<EXCLUDE_OBJECT> m_excludeObjects;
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
    AppLocalIDInfo(const AppLocalIDInfo &o)
        : token(o.token), thumb(o.thumb), sn(o.sn), filename(o.filename) {}
    ~AppLocalIDInfo() {}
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
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
unsigned long long getDeviceCapability();
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

class MqttManager {
public:
    void sendTeamDataMsg(const std::string &message);
};

class HttpCmdManager {
public:
    void updateAuthToken(const std::string &token);
};

class GlobalDomainManager {
public:
    void setAccelerate(bool enable);
    void requestRefreshNow();
};

class AppNetworkManager {
public:
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCallback)(void *, double, double, double, double), void *context);
};

class SerialObject;

void *downloadUserInfoThread(void *arg);
void *appDownloadFileThread(void *argument);
void *appLocalIDThread(void *arg);
void *appPostVideoThread(void *arg);
int appDownloadProgress(void *context, double, double, double, double);

class AppClient : public QObject {
    friend void *downloadUserInfoThread(void *arg);
    friend void *appDownloadFileThread(void *argument);
    friend void *appLocalIDThread(void *arg);
    friend void *appPostVideoThread(void *arg);
    uint8_t pad08[0x198 - sizeof(QObject)];
    AppDownloadInfo m_downloadInfo;     // +0x198
    uint8_t pad1b0[0x204 - 0x1b0];
    AppDelayVideoInfo m_delayVideoInfo; // +0x204
    AppLocalIDInfo m_localIdInfo;       // +0x218
    std::string m_ossAccessKeySecret;   // +0x228
    std::string m_ossAccessKeyId;       // +0x22c
    std::string m_ossBucket;            // +0x230
    std::string m_ossEndpoint;          // +0x234
    uint8_t pad238[0x250 - 0x238];
    ffsdk::Mutex m_cmdMutex;            // +0x250
    uint8_t pad268[0x26a - 0x268];
    bool m_isDownloading;               // +0x26a
    uint8_t pad26b[0x26d - 0x26b];
    std::atomic<bool> m_needRebind;     // +0x26d
    uint8_t pad26e[0x298 - 0x26e];
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdMgr;       // +0x29c
    uint8_t pad2a0[0x2c8 - 0x2a0];
    std::string m_strUploadStatus;      // +0x2c8
    std::string m_previousStatus;       // +0x2cc
    uint8_t pad2d0[0x2d4 - 0x2d0];
    int m_downloadProgress;             // +0x2d4
    int m_downloadState;                // +0x2d8
    uint8_t pad2dc[0x2fc - 0x2dc];
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    uint8_t pad300[0x34c - 0x300];
    ffsdk::Mutex m_statusMutex;         // +0x34c
    ffsdk::Mutex m_newJobMutex;         // +0x364
    SerialObject *m_serial;             // +0x37c
    uint8_t pad380[0x3cc - 0x380];
    std::string m_sliceTaskId;          // +0x3cc
    std::string m_sliceStatus;          // +0x3d0
    uint8_t pad3d4[0x3d8 - 0x3d4];
    int64_t m_sliceTimestamp;           // +0x3d8
    QString m_videoPath;                // +0x3e0
    uint8_t pad3e4[0x3f4 - 0x3e4];
    AppNetworkManager *m_netMgr;        // +0x3f4
    uint8_t pad3f8[0x420 - 0x3f8];
    std::string m_deviceSN;             // +0x420
    std::string m_storageUrl;           // +0x424
    uint8_t pad428[0x440 - 0x428];
    union { bool m_connected; std::atomic<bool> m_isPost; }; // +0x440

public:
    void getAppRegInfo(AppRegInfo &info);
    int setAppRegInfo(AppRegInfo &info);
    void getAppPostStatus(AppPostStatus &status);
    void setAppPostStatus(AppPostStatus &status);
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
};

extern const QString ICON_PATH;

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
    const int oldTime = oldStatus["payload"]["data"]["delayTime"].asInt();
    return oldTime != newStatus["payload"]["data"]["delayTime"].asInt();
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

static bool isJobFileName(const std::string &name)
{
    return !name.empty() && name != "." && name != ".." &&
           name.find_first_of("/\\") == std::string::npos && name.find('\0') == std::string::npos;
}

// Draft for 0x001be2d0 (_ZN9AppClient8doNewjobESsSsSsSsSsbb)
int AppClient::doNewjob(std::string id, std::string filepath, std::string filename,
                        std::string thumbPath, std::string digest, bool printNow, bool leveling)
{
    ffsdk::MutexLocker lock(&m_newJobMutex);
    qDebug() << "../source/app/appClient.cpp" << __func__;
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog)
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();

    const Machine_Status state = MainWindow::instMainWindow->getMainMachineStatus();
    if (m_isDownloading || (state != Machine_Status_Idle && state != Machine_Status_CloudSlicing && state != Machine_Status_Sending)) {
        qDebug() << __func__ << " m_isDownloading: " << m_isDownloading << " or is not ready";
        reportPrintJobReturn(id, "failed", "E0001");
        return -1;
    }
    if (filepath.empty() && !filename.empty() && !isJobFileName(filename)) {
        reportPrintJobReturn(id, "failed", "E0001");
        return -1;
    }

    m_isDownloading = true;
    qDebug() << __func__ << " id: " << QString().fromStdString(id);
    qDebug() << __func__ << " filename: " << QString().fromStdString(filename);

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

    if (!filepath.empty() || filename.empty()) {
        pthread_attr_t attributes;
        pthread_attr_init(&attributes);
        pthread_attr_setstacksize(&attributes, 0x800000);
        pthread_t thread;
        if (pthread_create(&thread, &attributes, appDownloadFileThread, this) != 0) {
            qCritical() << "../source/app/appClient.cpp" << __func__ << "create pthread error";
            pthread_attr_destroy(&attributes);
            m_isDownloading = false;
            lock.unlock();
            return -1;
        }
        size_t stackSize;
        pthread_attr_getstacksize(&attributes, &stackSize);
        pthread_attr_destroy(&attributes);
        qDebug() << "../source/app/appClient.cpp" << __func__ << "pthread size: " << stackSize;
        pthread_detach(thread);
        lock.unlock();
        return 0;
    }

    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    const QString filePath = QString("/data") + "/" + QString().fromStdString(filename);
    startPrintFile(filePath, printNow, leveling);
    m_isDownloading = false;
    reportPrintJobReturn(id, "success", "");
    lock.unlock();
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

// Draft for 0x001c0390 (_ZN9AppClient18appStartPostStatusEv)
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
    if (ErrorDialog::instErrorDialog || errorCode == "E0018")
        status.s1c = errorCode;
    else
        status.s1c.assign("");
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
    if (Print::instPrint &&
        (Print::instPrint->m_printState == Print::Playing || Print::instPrint->m_printState == Print::Paused)) {
        QList<EXCLUDE_OBJECT> objects = Print::instPrint->m_excludeObjects;
        status.b105 = objects.end() - objects.begin() >= 2;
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
            m_statusMutex.unlock();
            return 0;
        }
        if (root.isMember("payload")) {
            Json::Value data = root["payload"]["data"];
            Json::FastWriter writer;
            const std::string message = writer.write(data);
            qDebug() << __func__ << 1907 << " http upload status dataMsg:" << QString().fromStdString(message);
            for (int attempts = 3; attempts > 0; --attempts) {
                if (doUploadStatus(message))
                    break;
                if (m_mqttManager) {
                    Json::Value event;
                    event["eventType"] = "device_keep_alive";
                    event["deviceID"] = registration.s38;
                    Json::FastWriter w;
                    m_mqttManager->sendTeamDataMsg(w.write(event));
                }
            }
        }
    }

    if (m_mqttManager) {
        if (m_previousStatus != request) {
            qDebug() << __func__ << 1928 << " mqtt post status reqstr:" << QString().fromStdString(request);
            m_previousStatus.assign("");
            m_mqttManager->sendTeamDataMsg(request);
            m_previousStatus = request;
        } else {
            Json::Value event;
            event["eventType"] = "device_keep_alive";
            event["deviceID"] = registration.s38;
            Json::FastWriter w;
            m_mqttManager->sendTeamDataMsg(w.write(event));
        }
    }
    m_statusMutex.unlock();
    return 0;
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

// Draft for 0x001c2658 (_Z18appPostVideoThreadPv)
void *appPostVideoThread(void *arg)
{
    AppClient *client = static_cast<AppClient *>(arg);
    int retry = 20;
    while (!client->m_isPost.load()) {
        sleep(1);
        if (--retry == 0) {
            qDebug() << __func__ << 3810 << "isPost: " << "false";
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

    std::string ossUrl, objectKey, bucket, endpoint;
    std::string key = "video/delayVideo/";
    key.append(videoInfo.deviceId);
    key.append("/");
    key.append(videoInfo.jobID);
    key.append(".mp4");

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
            qCritical() << __func__ << 3701 << "open video file failed:" << videoPath;
        } else {
            fseek(fp, 0, SEEK_END);
            fileSize = ftell(fp);
            fseek(fp, 0, SEEK_SET);
            if (fileSize <= 0) {
                qCritical() << __func__ << 3709 << "video file is empty";
                fclose(fp);
            } else {
                CURL *curl = curl_easy_init();
                if (!curl) {
                    qCritical() << __func__ << 3718 << "curl_easy_init failed for oss upload";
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
        std::string filename = QFileInfo(videoPath).fileName().toStdString();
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

// Draft for 0x001c474c (_ZN9AppClient13parseResponseESsSs)
void AppClient::parseResponse(std::string msg, std::string src)
{
    qDebug() << "../source/app/appClient.cpp" << __func__ << QString().fromStdString(msg)
             << QString().fromStdString(src);

    ffsdk::MutexLocker lock(&m_cmdMutex);
    Json::Reader reader;
    Json::Value root;

    if (QString().fromStdString(msg).indexOf("page not found") != -1 || msg.empty()) {
        qDebug() << __func__ << " page not found";
        return;
    }

    if (!reader.parse(msg, root, false)) {
        qDebug() << __func__ << " jsonReader error";
        std::string msgIdKey("\"msgId\"");
        size_t pos = msg.find(msgIdKey);
        if (pos != std::string::npos) {
            std::string msgId = "";
            ackCmdResult(msgId, "", "RECEIVED", "PARSE_ERROR", "json parse failed");
            qDebug() << __func__
                     << "parse failed, ack FAILED msgId=" << QString().fromStdString(msgId)
                     << " from=" << QString().fromStdString(src);
        }
        return;
    }

    std::string msgId;
    std::string cmdId;
    std::string cmd;
    std::string eventType;
    uint64_t curId = 0;
    if (root.isMember("msgId")) {
        msgId = root["msgId"].asString();
        curId = msgId.empty() ? 0 : strtoull(msgId.c_str(), nullptr, 10);
    }
    if (root.isMember("cmd")) {
        std::string cmdIdLocal = "";
        if (root.isMember("cmdId"))
            cmdIdLocal = root["cmdId"].asString();
        cmdId = cmdIdLocal;
        cmd = root["cmd"].asString();
    } else if (root.isMember("eventType")) {
        std::string cmdIdLocal = "";
        if (root.isMember("cmdId"))
            cmdIdLocal = root["cmdId"].asString();
        cmdId = cmdIdLocal;
        eventType = root["eventType"].asString();
    }
    if (curId != 0) {
        uint64_t lastId = static_cast<uint64_t>(getConfigFile()->configFile()->getCmdLastMsgId());
        if (curId <= lastId) {
            qDebug() << __func__ << 2283
                     << "out of order: msgId=" << QString().fromStdString(msgId)
                     << " curId=" << curId << " lastId=" << lastId
                     << ", ack FAILED and discard";
            ackCmdResult(msgId, cmdId, "FAILED", "OUT_OF_ORDER",
                         "msgId less than or equal to lastMsgId");
            return;
        }
    }

    bool ackRequired = root.isMember("ackRequired") && root["ackRequired"].asBool();
    if (ackRequired && !msgId.empty()) {
        qDebug() << __func__ << 2293
                 << "cmd valid, ack RECEIVED msgId=" << QString().fromStdString(msgId)
                 << " from=" << QString().fromStdString(src);
        ackCmdResult(msgId, cmdId, "RECEIVED", "", "");
    }

    qDebug() << __func__
             << " cmd: " << QString().fromStdString(cmd);
    qDebug() << __func__
             << " eventType: " << QString().fromStdString(eventType);

    if (cmd.empty() && eventType.empty()) {
        if (!msgId.empty()) {
            ackCmdResult(msgId, cmdId, "RECEIVED", "UNKNOWN_CMD", "no cmd or eventType");
            qDebug() << __func__
                     << " no cmd or eventType field, ack FAILED msgId="
                     << QString().fromStdString(msgId);
        }
        return;
    }

    if (cmd == "newJob_cmd") {
        std::string jobId = "";
        std::string filepath = "";
        bool hasJobRouter = root.isMember("jobRouter");
        if (!root.isMember("jobInfo")) {
            qWarning() << __func__ << " no deviceSN";
            ackCmdResult(msgId, cmdId, "FAILED", "INVALID_MSG", "no jobInfo");
            return;
        }
        Json::Value jobInfo = root["jobInfo"];
        if (!jobInfo.isArray()) {
            qWarning() << __func__ << " deviceSN is not array";
            ackCmdResult(msgId, cmdId, "FAILED", "INVALID_MSG", "jobInfo not array");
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
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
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
                 << "timestamp:" << timestamp;

        if (m_sliceStatus == "COMPLETED" || m_sliceStatus == "CANCELED" || m_sliceStatus == "FAILED") {
            if (!sliceTaskId.empty() && (status == "QUEUE" || status == "SLICING")) {
                qDebug() << __func__ << 2421
                         << "Ignore status after terminal state"
                         << "sliceTaskId:" << QString().fromStdString(sliceTaskId)
                         << "status:" << QString().fromStdString(status)
                         << "m_sliceStatus:" << QString().fromStdString(m_sliceStatus);
                return;
            }
            if (sliceTaskId == m_sliceTaskId) {
                m_sliceStatus = "";
            }
        }
        if (timestamp < m_sliceTimestamp) {
            qDebug() << "../source/app/appClient.cpp" << __func__
                     << "Ignore outdated message, current timestamp:" << m_sliceTimestamp
                     << ", new timestamp:" << QString::number(timestamp, 10);
            return;
        }
        m_sliceTimestamp = timestamp;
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
        if (MainWindow::instMainWindow && MainWindow::instMainWindow->getMainMachineStatus() != 0) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "device busy";
            emitCloudSliceStartDeviceRet(sliceTaskId, "failed");
            ackCmdResult(msgId, cmdId, "FAILED", "DEVICE_BUSY", "device not ready");
            return;
        }
        if (sliceTaskId == m_sliceTaskId) {
            qDebug() << "../source/app/appClient.cpp" << __func__ << "same slice task";
            emitCloudSliceTaskSame(sliceTaskId);
            ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
            return;
        }
        setSliceTaskId(sliceTaskId);
        emitCloudSliceStart(sliceTaskId);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "slice_cancel_cmd") {
        std::string sliceTaskId = "";
        if (root.isMember("payload") && root["payload"].isMember("sliceTaskId"))
            sliceTaskId = root["payload"]["sliceTaskId"].asString();
        qDebug() << "../source/app/appClient.cpp" << __func__
                 << "cancel sliceTaskId:" << QString().fromStdString(sliceTaskId);
        setSliceTaskId("");
        m_sliceStatus = "CANCELED";
        emitCloudSliceCancelSlice(sliceTaskId);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "lightControl_cmd") {
        std::string status = root["args"]["status"].asString();
        qDebug() << __func__
                 << " status: " << QString().fromStdString(status);
        emitLightControl(status);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "circulateCtl_cmd") {
        std::string internal = root["args"]["internal"].asString();
        std::string external = root["args"]["external"].asString();
        emitCircleFanControl(internal, external);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "temperatureCtl_cmd") {
        int platform = (root["args"].isMember("platform") && root["args"].isObject()) ? root["args"]["platform"].asInt() : 0;
        int rightNozzle = (root["args"].isMember("rightNozzle") && root["args"].isObject()) ? root["args"]["rightNozzle"].asInt() : 0;
        int leftNozzle = (root["args"].isMember("leftNozzle") && root["args"].isObject()) ? root["args"]["leftNozzle"].asInt() : 0;
        int chamber = (root["args"].isMember("chamber") && root["args"].isObject()) ? root["args"]["chamber"].asInt() : 0;
        emitTemperatureControl(platform, rightNozzle, leftNozzle, chamber);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "printerCtl_cmd") {
        float zOffset = (root["args"].isMember("zAxisCompensation") && root["args"].isObject()) ? root["args"]["zAxisCompensation"].asFloat() : 0.0f;
        if (zOffset > -190.0f && zOffset < -90.0f) {
            zOffset = 0.0f;
        }
        int speed = (root["args"].isMember("speed") && root["args"].isObject()) ? root["args"]["speed"].asInt() : 0;
        int chamberFan = (root["args"].isMember("chamberFan") && root["args"].isObject()) ? root["args"]["chamberFan"].asInt() : 0;
        int coolingFan = (root["args"].isMember("coolingFan") && root["args"].isObject()) ? root["args"]["coolingFan"].asInt() : 0;
        emitPrintSetControl(zOffset, speed, chamberFan, coolingFan);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "jobCtl_cmd") {
        std::string jobID = root["args"]["jobID"].asString();
        std::string action = root["args"]["action"].asString();
        emitPrintAction(jobID, action);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "delayClose_cmd") {
        std::string autoOff = root["args"]["automaticShutdown"].asString();
        int delayTime = root["args"]["shutdownAfterTime"].asInt();
        emitPowerOff(autoOff, delayTime);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "reName_cmd") {
        std::string name = root["args"]["name"].asString();
        emitReName(name);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "calibration_cmd") {
        std::string levelingDetection = root["args"]["levelingDetection"].asString();
        std::string vibrationCompensation = root["args"]["vibrationCompensation"].asString();
        emitCalibration(levelingDetection, vibrationCompensation);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "streamCtrl_cmd") {
        std::string action = root["args"]["action"].asString();
        emitCameraControl(action);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "userProfile_cmd") {
        std::string name = root["args"]["name"].asString();
        std::string avatar = root["args"]["avatar"].asString();
        emitChangeUserInfo(name, avatar);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "deviceUnregister_cmd") {
        emitRemoveFromServer();
    } else if (cmd == "stateCtrl_cmd") {
        std::string action = root["args"]["action"].asString();
        emitStateControl(action);
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "deviceUpdateDetail_cmd") {
        emitUpdateDetail();
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "newLocalJob_cmd") {
        std::string jobId = root["args"]["jobId"].asString();
        std::string fileName = root["args"]["fileName"].asString();
        std::string thumbPath = root["args"]["thumbPath"].asString();
        emitNewjob(jobId, "", fileName, thumbPath, "",
                   root["args"]["printNow"].asBool(),
                   root["args"]["leveling"].asBool());
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "upload_log_cmd") {
        std::string action = root["args"]["action"].asString();
        createUploadLogPthread();
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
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
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "pull_global_domain_cmd") {
        qDebug() << __func__ << 2700
                 << "pull_global_domain_cmd, msgId=" << QString().fromStdString(msgId)
                 << " from=" << QString().fromStdString(src);
        if (!m_domainMgr) {
            ackCmdResult(msgId, cmdId, "FAILED", "INTERNAL_ERROR", "domain manager unavailable");
            return;
        }
        m_domainMgr->requestRefreshNow();
        ackCmdResult(msgId, cmdId, "SUCCESSED", "", "");
    } else if (cmd == "cmd_ack") {
        if (m_mqttManager) {
            Json::Value ack;
            ack["cmd"] = "cmd_ack";
            ack["msgId"] = msgId;
            Json::FastWriter writer;
            m_mqttManager->sendTeamDataMsg(writer.write(ack));
        }
    } else {
        appStartPostStatus();
    }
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
    detail["useMatlStation"] = info.f04 > 0 && ifsEnabled;
    detail["gcodeToolCnt"] = info.f04;

    Json::Value tool;
    const QString slotIds = PrintList::getInstance()->getFileSlotId(info.s30);
    if (info.f08 & 1) {
        const std::string materialColor = info.s34
            .section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        const std::string materialName = info.s38
            .section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed().toStdString();
        const QString slot = slotIds.section(QRegExp(";"), 0, 0, QString::SectionSkipEmpty).trimmed();

        tool["toolID"] = 0;
        tool["slotID"] = slot.toInt();
        tool["materialName"] = materialName;
        tool["materialColor"] = materialColor;
        tool["filamentWeight"] = static_cast<double>(info.arr2[0]);
        toolDatas[0] = tool;
        qDebug() << __func__ << 4767 << "i:" << 0 << "count:" << 0
                 << "filamentWeight:" << info.arr2[0];
    }

    detail["gcodeToolDatas"] = toolDatas;
    return detail.isNull() ? Json::Value() : std::move(detail);
}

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

// Draft for 0x001cd7b4 (_ZN9AppClient20ossSendLocalFileListEi)
int AppClient::ossSendLocalFileList(int mode)
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    (void)mode;

    std::string endpoint = std::string("https://") + m_ossEndpoint;
    std::string accessKeyId = m_ossAccessKeyId;
    std::string accessKeySecret = m_ossAccessKeySecret;
    std::string bucket = m_ossBucket;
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
        mgr.ossUrl = QString("https://") + QString::fromStdString(bucket) + "." + QString::fromStdString(m_ossEndpoint) + "/" + mgr.objectName;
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
    body["endpoint"] = m_ossEndpoint;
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

// Draft for 0x001cf7d8 (_ZN9AppClient22ossRemoveLocalFileListEv)
int AppClient::ossRemoveLocalFileList()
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
        for (const auto &object : result.ObjectSummarys())
            client.DeleteObject(DeleteObjectRequest(bucket, object.Key()));
        marker = result.NextMarker();
        truncated = result.IsTruncated();
    } while (truncated);
    ShutdownSdk();
    return 0;
}
