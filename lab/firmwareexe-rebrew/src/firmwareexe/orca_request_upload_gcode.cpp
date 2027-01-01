// Draft for 0x001f1320 (_ZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderE)

#include <cstdint>
#include <cstdlib>
#include <functional>
#include <string>
#include <unistd.h>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_orug()
{
    return __func__;
}

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

enum Icon_Type {
    Icon_Type_Error = 1,
    Icon_Type_Success = 2
};

class Config {
public:
    std::string getLanModeCode();
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
    alignas(double) uint8_t storage[0x18];

public:
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
    FastWriter();
    virtual ~FastWriter() {}
    std::string write(const Value &root);
};
} // namespace Json

namespace httplib {
struct MultipartFormData {
    std::string name;
    std::string content;
    std::string filename;
    std::string content_type;
};

typedef std::vector<MultipartFormData> MultipartFormDataItems;
typedef std::function<bool(const char *data, size_t data_length)> ContentReceiver;
typedef std::function<bool(const MultipartFormData &file)> MultipartContentHeader;

struct ContentReader {
    std::function<bool(ContentReceiver receiver)> reader;
    std::function<bool(MultipartContentHeader header, ContentReceiver receiver)> form_data_reader;

    bool operator()(MultipartContentHeader header, ContentReceiver receiver) const
    {
        return form_data_reader(header, receiver);
    }
};

struct Request {
    std::string get_header_value(const std::string &key, size_t id = 0) const;
    bool is_multipart_form_data() const;
};

struct Response {
    void set_content(const char *s, size_t n, const std::string &content_type);
    void set_content(const std::string &s, const std::string &content_type)
    {
        set_content(s.data(), s.size(), content_type);
    }
};
} // namespace httplib

extern int g_orcaBusyFlag;

class OrcaServer : public QObject {
    Q_OBJECT
public:
    uint8_t pad_08[0x1ac - 0x08];
    std::string m_printerSerialNumber; // +0x1ac
    std::string m_str_1b0;             // +0x1b0
    std::string m_etcMacAddress;       // +0x1b4
    ffsdk::Mutex m_mutex_1b8;          // +0x1b8
    ffsdk::Mutex m_mutex_1d0;          // +0x1d0

    void request_upload_gcode(const httplib::Request &req, httplib::Response &res,
                              const httplib::ContentReader &content_reader);

signals:
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadErrorDialogShow(Icon_Type type, QString msg);
    void sig_cloudstartprint(QString fileName, bool a, bool printNow, bool levelingBeforePrint);
};

void OrcaServer::request_upload_gcode(const httplib::Request &req, httplib::Response &res,
                                      const httplib::ContentReader &content_reader)
{
    m_mutex_1d0.lock();
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__;
    system("echo 3 > /proc/sys/vm/drop_caches");

    if (g_orcaBusyFlag != 0) {
        Json::Value root;
        root["code"] = 2;
        root["message"] = "Printer is busy";
        Json::FastWriter writer;
        std::string data = writer.write(root);
        qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "finished " << "data:"
                 << QString().fromStdString(data);
        res.set_content(data, "appliation/json");
        m_mutex_1d0.unlock();
        return;
    }

    std::string serialNumber = req.get_header_value("serialNumber", 0);
    std::string checkCode = req.get_header_value("checkCode", 0);
    int fileSize = QString().fromStdString(req.get_header_value("fileSize", 0)).toInt();
    std::string printNowStr = req.get_header_value("printNow", 0);
    std::string levelingStr = req.get_header_value("levelingBeforePrint", 0);

    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "serialNumber: "
             << QString().fromStdString(serialNumber);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "checkCode: "
             << QString().fromStdString(checkCode);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "fileSize: " << fileSize;
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "printNow: "
             << QString().fromStdString(printNowStr);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "levelingBeforePrint: "
             << QString().fromStdString(levelingStr);

    bool printNow = (printNowStr == "true");
    bool levelingBeforePrint = (levelingStr == "true");
    bool hasError = false;
    Json::Value root;
    std::string localCode = getConfigFile()->configFile()->getLanModeCode();

    if (serialNumber != m_printerSerialNumber) {
        root["code"] = 1;
        root["message"] = "SN is different";
        hasError = true;
    } else if (checkCode != localCode) {
        root["code"] = 1;
        root["message"] = "Access code is different";
        hasError = true;
    } else if (fileSize == 0) {
        root["code"] = -1;
        root["message"] = "File size is 0";
        hasError = true;
    } else if (printNow && g_orcaBusyFlag != 0) {
        root["code"] = 2;
        root["message"] = "Printer is busy";
        hasError = true;
    } else {
        root["code"] = 0;
        root["message"] = "Success";
        hasError = false;
    }

    qDebug() << __func__ << "serialNumber: " << QString().fromStdString(serialNumber)
             << " checkCode: " << QString().fromStdString(checkCode)
             << " localCode: " << QString().fromStdString(localCode);
    qDebug() << __func__ << "fileSize: " << fileSize
             << " printNow: " << QString().fromStdString(printNowStr)
             << " beforePrint: " << QString().fromStdString(levelingStr);

    if (req.is_multipart_form_data()) {
        int receivedBytes = 0;
        httplib::MultipartFormDataItems files;
        QFile file;
        QString fileName("");
        QString filePath("");
        QString fileDir("");

        auto onHeader = [&hasError, &files, &filePath, &fileDir, this, &fileName, &file](
                            const httplib::MultipartFormData &item) -> bool {
            (void)hasError;
            (void)files;
            (void)filePath;
            (void)fileDir;
            (void)fileName;
            (void)file;
            (void)item;
            return true;
        };

        auto onData = [&hasError, &receivedBytes, &file, &fileSize, this](
                          const char *data, size_t len) -> bool {
            (void)hasError;
            (void)receivedBytes;
            (void)file;
            (void)fileSize;
            (void)data;
            (void)len;
            return true;
        };

        content_reader(onHeader, onData);
        file.close();
        sync();
        system("echo 3 > /proc/sys/vm/drop_caches");

        if (!hasError) {
            if (receivedBytes == fileSize) {
                root["code"] = 0;
                root["message"] = "Success";
                qDebug() << "../source/httplib/orcaServer.cpp" << __func__
                         << "multipart_form_data upload file sucessful ";
                sig_cloudDownloadProgressClose();
                getConfigFile()->configFile()->updateFileModifyTime(fileName.toStdString());
                sig_cloudstartprint(fileName, false, printNow, levelingBeforePrint);
            } else {
                file.remove();
                sync();
                sig_cloudDownloadProgressClose();
                sig_cloudDownloadErrorDialogShow(Icon_Type_Error, tr("Fail to download model"));
                root["code"] = -1;
                root["message"] = "Send file error";
                qDebug() << "../source/httplib/orcaServer.cpp" << __func__
                         << "multipart_form_data upload file failed ";
            }
        }
    } else {
        root["code"] = -1;
        root["message"] = "Content-type is error";
    }

    Json::FastWriter writer;
    std::string data = writer.write(root);
    qDebug() << "../source/httplib/orcaServer.cpp" << __func__ << "finished " << "data:"
             << QString().fromStdString(data);
    res.set_content(data, "appliation/json");
    m_mutex_1d0.unlock();
}
