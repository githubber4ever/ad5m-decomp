#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <unistd.h>
#include <vector>

namespace ssio {
class message {
public:
    enum flag {
        flag_integer,
        flag_double,
        flag_string = 2,
        flag_binary,
        flag_array,
        flag_object,
        flag_boolean,
        flag_null
    };
    typedef std::shared_ptr<message> ptr;
    class list {
        std::vector<message::ptr> m_vector;
    public:
        list() {}
        list(const message::ptr &msg) {
            if (msg)
                m_vector.push_back(msg);
        }
    };

    flag _flag;
    message(flag f) : _flag(f) {}
    virtual ~message() {}
    flag get_flag() const { return _flag; }
    virtual bool get_bool() const { assert(false); return false; }
    virtual int64_t get_int() const { assert(false); return 0; }
    virtual double get_double() const { assert(false); return 0.0; }
    virtual const std::string &get_string() const { assert(false); static std::string s; return s; }
    virtual const std::shared_ptr<const std::string> &get_binary() const { assert(false); static std::shared_ptr<const std::string> s; return s; }
    virtual const std::vector<ptr> &get_vector() const { assert(false); static std::vector<ptr> v; return v; }
    virtual std::vector<ptr> &get_vector() { assert(false); static std::vector<ptr> v; return v; }
    virtual const std::map<std::string, ptr> &get_map() const { assert(false); static std::map<std::string, ptr> m; return m; }
    virtual std::map<std::string, ptr> &get_map() { assert(false); static std::map<std::string, ptr> m; return m; }
};

class string_message : public message {
public:
    std::string _v;
    string_message(const std::string &v) : message(flag_string), _v(v) {}
    string_message(std::string &&v) : message(flag_string), _v(std::move(v)) {}
    virtual const std::string &get_string() const { return _v; }
    static message::ptr create(const std::string &v) { return message::ptr(new string_message(v)); }
    static message::ptr create(std::string &&v) { return message::ptr(new string_message(std::move(v))); }
};

class object_message : public message {
public:
    std::map<std::string, message::ptr> _v;
    object_message() : message(flag_object) {}
    virtual std::map<std::string, message::ptr> &get_map() { return _v; }
    virtual const std::map<std::string, message::ptr> &get_map() const { return _v; }
    static message::ptr create() { return message::ptr(new object_message()); }
};

class socket {
public:
    void io_emit(const std::string &name,
                 const message::list &msglist = message::list(),
                 const std::function<void(const message::list &)> &ack = nullptr);
};

class client {
public:
    const std::shared_ptr<ssio::socket> &socket(const std::string &nsp = "");
};
} // namespace ssio

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad00[0x154];
    int m_cloudState;
};

class SerialObject {
public:
    static SerialObject *getInstance(const std::string &name, int port);
    void setPlatformHeat(int temp);
    void setRightNozzleTemp(int temp);
    void setLeftNozzleTemp(int temp);
};

class PolarClient : public QObject {
public:
    uint8_t pad08[0x14 - sizeof(QObject)]; // +0x08..+0x13
    std::string string_0x14;               // +0x14
    std::string m_printerJobId;            // +0x18
    uint8_t pad1c[0x26 - 0x1c];            // +0x1c..+0x25
    bool m_cloudStarted;                   // +0x26
    uint8_t pad27[0x38 - 0x27];            // +0x27..+0x37
    std::string m_polarCloudSerialNo;      // +0x38
    uint8_t pad3c[0x10c - 0x3c];           // +0x3c..+0x10b
    ssio::client *m_clientObject;          // +0x10c

    void func_emit_cloudPrint(QString filePath);
    void file_download_completed(QString gcodeFile);
    void getUrl(std::string type);
    void handleCmdTemperature(const std::string &name, const std::shared_ptr<ssio::message> &data,
                              bool isAck, ssio::message::list &ack_resp);
    void registerDevice();
    void hello(std::string sig);
    void execOut(QString &cmd, QString &out);
    void sig_start_Register(QString _t1);
    void handleCmdWelcome(const std::string &name, const std::shared_ptr<ssio::message> &data,
                          bool isAck, ssio::message::list &ack_resp);
};

static const char *__attribute__((used)) s_rodata_anchor_pfdc() { return __func__; }

// Draft for 0x00160044 (_ZN11PolarClient23file_download_completedE7QString)
void PolarClient::file_download_completed(QString gcodeFile)
{
    qCritical() << "../source/cloud/PolarClient.cpp" << __func__ << 217 << "gcodeFile=" << gcodeFile;
    if (gcodeFile == QString("/data") + "/" + QString().fromStdString(string_0x14)) {
        QString filePath = QString("/data") + "/" + QString().fromStdString(string_0x14);
        QFileInfo fileInfo(filePath);
        if (fileInfo.suffix() != "gx") {
            std::rename(filePath.toStdString().c_str(), (filePath + ".g").toStdString().c_str());
            sync();
            filePath = filePath + ".g";
        }
        func_emit_cloudPrint(filePath);
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 231 << "func_emit_cloudPrint";
        string_0x14 = "";
    }
}

// CTX-copy of 0x001652b8 (_ZN11PolarClient6getUrlESs) for real-TU inlining context
void PolarClient::getUrl(std::string type)
{
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 1302 << "type=" << QString::fromStdString(type);
    ssio::message::ptr msg = ssio::object_message::create();
    std::map<std::string, ssio::message::ptr> &m = msg->get_map();
    m.insert(std::make_pair("serialNumber", ssio::string_message::create(m_polarCloudSerialNo)));
    m.insert(std::make_pair("method", ssio::string_message::create(std::string("post"))));
    m.insert(std::make_pair("type", ssio::string_message::create(type)));
    m.insert(std::make_pair("jobId", ssio::string_message::create(m_printerJobId)));
    m_clientObject->socket()->io_emit("getUrl", msg);
}

// CTX-copy of 0x0016191c (_ZN11PolarClient20handleCmdTemperature...) for real-TU inlining context
void PolarClient::handleCmdTemperature(const std::string &name, const std::shared_ptr<ssio::message> &data,
                                       bool isAck, ssio::message::list &ack_resp)
{
    (void)name;
    (void)isAck;
    (void)ack_resp;
    if (Print::instPrint == nullptr) {
        return;
    }
    std::string serialNumber = data->get_map()["serialNumber"]->get_string();
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 860 << "serialNumber=" << QString::fromStdString(serialNumber);
    if (serialNumber == m_polarCloudSerialNo) {
        MainWindow::instMainWindow->m_cloudState = 3;
    }
    auto itBed = data->get_map().find("bed");
    if (itBed != data->get_map().end()) {
        int bed = data->get_map()["bed"]->get_int();
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 869 << "bed=" << QString::number(bed);
        SerialObject::getInstance("", 202)->setPlatformHeat(bed);
    }
    auto itTool0 = data->get_map().find("tool0");
    if (itTool0 != data->get_map().end()) {
        int tool0 = data->get_map()["tool0"]->get_int();
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 877 << "tool0=" << QString::number(tool0);
        SerialObject::getInstance("", 202)->setRightNozzleTemp(tool0);
    }
    auto itTool1 = data->get_map().find("tool1");
    if (itTool1 != data->get_map().end()) {
        int tool1 = data->get_map()["tool1"]->get_int();
        qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 885 << "tool1=" << QString::number(tool1);
        SerialObject::getInstance("", 202)->setLeftNozzleTemp(tool1);
    }
}

// CTX-copy of 0x00167464 (_ZN11PolarClient16handleCmdWelcome...) for real-TU inlining context
void PolarClient::handleCmdWelcome(const std::string &name,
                                   const std::shared_ptr<ssio::message> &data,
                                   bool isAck, ssio::message::list &ack_resp)
{
    (void)name;
    (void)isAck;
    (void)ack_resp;
    std::string challenge = data->get_map()["challenge"]->get_string();
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 543 << "challenge=" << QString::fromStdString(challenge);
    if (m_polarCloudSerialNo.compare("") == 0) {
        sig_start_Register(tr("Waiting for connection"));
        registerDevice();
        m_cloudStarted = true;
        return;
    }
    QString cmdStr = QString("echo -n '%1' | openssl dgst -sign %2 | openssl base64")
        .arg(QString::fromStdString(challenge))
        .arg("/opt/key.priv");
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << 555 << "cmdStr=" << cmdStr;
    QString outStr;
    execOut(cmdStr, outStr);
    hello(outStr.toStdString());
}
