#include <QtCore/QBuffer>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QImage>
#include <QtGui/QPixmap>

#include <cstdint>
#include <string>
#include <unistd.h>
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
} // namespace Json

struct AppPrintingInfo {
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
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
    ~AppPostStatus();
};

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
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
};
}

class AppNetworkManager {
public:
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class AppClient : public QObject {
    uint8_t pad08[0x3f4 - sizeof(QObject)];
    AppNetworkManager *m_netMgr;

public:
    void getAppPostStatus(AppPostStatus &status);
    std::string getBaseUrl();
    std::string timeToString(long time);
    void doLocalFileUpdate();
};

QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

static const QString ICON_PATH = ":/res/icon/";

static_assert(sizeof(ffsdk::FileInfo) == 0x14, "file info layout");
static_assert(sizeof(AppPostStatus) == 0x108, "status layout");

static const char *__attribute__((used)) s_rodata_anchor_dlfu() { return __func__; }

// Draft for 0x001cc884 (_ZN9AppClient17doLocalFileUpdateEv); ratio 0.809, 3398/3370 B, 1220/1214 insns.

extern template std::vector<std::string>::~vector();
extern template void std::vector<std::string>::emplace_back<std::string>(std::string &&);
extern template std::vector<ffsdk::FileInfo>::~vector();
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
            QFile().copy(ICON_PATH + "G_File.bmp", imagePath);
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
        {
            const QByteArray encodedBytes = encoded.toAscii();
            thumbnailRequest["image"] = std::string(encodedBytes.constData(), encodedBytes.size());
        }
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
