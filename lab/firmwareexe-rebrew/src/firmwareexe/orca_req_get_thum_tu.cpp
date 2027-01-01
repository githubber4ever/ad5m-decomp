#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <pthread.h>
#include <string>
#include <vector>

#include "httplib_v0142.h"

#include <QtCore/QBuffer>
#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QImage>

static const QString ICON_PATH = ":/res/icon/";
static const char *__attribute__((used)) s_rodata_anchor_orgt() { return __func__; }

namespace Json {
enum ValueType { nullValue = 0 };
class Value {
public:
    alignas(double) uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    ~Value();
    bool isMember(const char *key) const;
    bool isString() const;
    std::string asString() const;
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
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
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
class FileManager {
public:
    static bool copy(const std::string &src, const std::string &dst,
                     const std::function<void(int, int)> &cb = std::function<void(int, int)>());
};
} // namespace ffsdk

extern QImage readFileGetImage(QString path, int w, int h, bool flag);

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    QString getPrintFileName();
};

class OrcaServer : public QObject {
public:
    uint8_t pad08[0x200 - sizeof(QObject)];
    ffsdk::Mutex m_mutex_200; // +0x200

    bool check_sn_access(const httplib::Request &req, httplib::Response &res, std::string &errMsg, bool flag);
    void request_get_thum(const httplib::Request &req, httplib::Response &res);
    void request_gcode_thumb(const httplib::Request &req, httplib::Response &res);
};

// Draft for 0x001ecd40 (_ZN10OrcaServer16request_get_thumERKN7httplib7RequestERNS0_8ResponseE)
void OrcaServer::request_get_thum(const httplib::Request &req, httplib::Response &res) {
    (void)req;
    m_mutex_200.lock();
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    if (Print::instPrint) {
        QString filePath = MainWindow::instMainWindow->getPrintFileName();
        if (filePath.isEmpty()) {
            Json::Value out;
            out["code"] = -1;
            out["message"] = "thumbnail error";
            Json::FastWriter writer;
            std::string str = writer.write(out);
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
            res.set_content(str, "appliation/json");
            m_mutex_200.unlock();
            return;
        }
        QString fileName = QFileInfo(filePath).fileName();
        QString baseName = QFileInfo(fileName).completeBaseName().trimmed();
        QString bmpPath = "/data/" + baseName + ".bmp";
        QString disposition = "inline; filename=" + baseName + ".bmp";
        std::string bmpPathStr = bmpPath.toStdString();
        std::ifstream ifs(bmpPathStr.c_str(), std::ios::binary);
        if (!ifs) {
            Json::Value out;
            out["code"] = -1;
            out["message"] = "thumbnail error";
            Json::FastWriter writer;
            std::string str = writer.write(out);
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
            res.set_content(str, "appliation/json");
        } else {
            ifs.seekg(0, std::ios::end);
            size_t length = ifs.tellg();
            ifs.seekg(0, std::ios::beg);
            std::vector<char> buffer(length);
            ifs.read(buffer.data(), length);
            ifs.close();
            qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "length: " << length;
            res.set_header("Content-Type", "image/bmp");
            res.set_header("Content-Disposition", disposition.toStdString());
            res.set_content(buffer.data(), length, "image/bmp");
        }
    } else {
        Json::Value out;
        out["code"] = -1;
        out["message"] = "thumbnail error";
        Json::FastWriter writer;
        std::string str = writer.write(out);
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "finished " << "data:" << QString().fromStdString(str);
        res.set_content(str, "appliation/json");
    }
    m_mutex_200.unlock();
}

// Draft for 0x001f2600 (_ZN10OrcaServer19request_gcode_thumbERKN7httplib7RequestERNS0_8ResponseE)
void OrcaServer::request_gcode_thumb(const httplib::Request &req, httplib::Response &res) {
    qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__;
    std::string errMsg;
    if (!check_sn_access(req, res, errMsg, false)) {
        res.set_content(errMsg, "appliation/json");
        return;
    }
    std::string body = req.body;
    Json::Reader reader;
    Json::Value root;
    Json::Value out;
    if (!reader.parse(body, root)) {
        return;
    }
    QString fileName;
    QString suffix;
    QString thumPath;
    if (root.isMember("fileName") && root["fileName"].isString()) {
        fileName = QString::fromStdString(root["fileName"].asString());
        suffix = QFileInfo(fileName).suffix();
        if (suffix == "3mf") {
            QString pngPath = QString("/data/3mf/thum") + "/" + QFileInfo(fileName).fileName() + ".png";
            if (!QFile(pngPath).exists()) {
                pngPath = ICON_PATH + "G_File.png";
            }
            thumPath = QString("/data/uploadThumbnail") + "/" + QFileInfo(fileName).completeBaseName().trimmed() + ".png";
            ffsdk::FileManager::copy(pngPath.toStdString(), thumPath.toStdString(), std::function<void(int, int)>());
        } else {
            QString gcodePath = QString("/data") + "/" + fileName;
            QImage img = readFileGetImage(gcodePath, 140, 110, true);
            thumPath = QString("/data/uploadThumbnail") + "/" + QFileInfo(fileName).completeBaseName().trimmed() + ".bmp";
            if (!img.isNull()) {
                img.save(thumPath);
                qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "gcode image";
            } else {
                QFile file;
                file.copy(ICON_PATH + "G_File.bmp", thumPath);
                qWarning() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "gcode image error, go default image";
            }
        }
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "fileName: " << fileName;
        qDebug() << "../source/httplib/orcaServer.cpp" << __FUNCTION__ << "fileName thum: " << thumPath;
        QImage image(thumPath);
        QByteArray ba;
        QBuffer buffer(&ba);
        if (buffer.open(QIODevice::WriteOnly)) {
            if (QFileInfo(thumPath).suffix() == "png") {
                image.save(&buffer, "PNG");
            } else if (QFileInfo(thumPath).suffix() == "bmp") {
                image.save(&buffer, "BMP");
            }
            QString base64 = QString(ba.toBase64());
            out["code"] = 0;
            out["message"] = "Success";
            out["imageData"] = base64.toStdString();
        } else {
            out["code"] = -1;
            out["message"] = "File does not exist";
            out["imageData"] = "";
        }
        Json::FastWriter writer;
        std::string str = writer.write(out);
        res.set_content(str, "appliation/json");
        qDebug() << __FUNCTION__ << "data: " << QString::fromStdString(str);
    }
}
