#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cassert>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <pthread.h>
#include <string>
#include <vector>

class Print {
public:
    static Print *instPrint;
    float getProgressValue();
    QString getPrintFilePathName();
};

class MainWindow {
public:
    uint8_t pad0[0x130];
    int m_cloudState; // +0x130
    uint8_t pad1[0x5c];
    int m_polarState; // +0x190
    uint8_t paddingToPrintTime[0x24];
    int m_printBuildTime;
    int m_printTimeUsed;
    bool m_useReportedTime;

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool getNetworkConnectStatus();
    static MainWindow *instMainWindow;
};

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

class int_message : public message {
public:
    int64_t _v;
    int_message(int64_t v) : message(flag_integer), _v(v) {}
    virtual int64_t get_int() const { return _v; }
    virtual double get_double() const { return static_cast<double>(_v); }
    static message::ptr create(int64_t v) { return message::ptr(new int_message(v)); }
};

class double_message : public message {
public:
    double _v;
    double_message(double v) : message(flag_double), _v(v) {}
    virtual double get_double() const { return _v; }
    static message::ptr create(double v) { return message::ptr(new double_message(v)); }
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
    void io_emit(const std::string &name, const message::list &msglist = message::list(),
                 const std::function<void(const message::list &)> &ack = nullptr);
};

class client {
public:
    const std::shared_ptr<ssio::socket> &socket(const std::string &nsp = "");
};
} // namespace ssio

class PolarClient : public QObject {
public:
    uint8_t pad08[0x18 - 0x08];       // +0x08..+0x17
    std::string m_printerJobId;       // +0x18
    uint8_t pad1c[0x24 - 0x1c];       // +0x1c..+0x23
    bool m_stopFlag;                  // +0x24
    uint8_t pad25[0x2c - 0x25];       // +0x25..+0x2b
    int m_currentPrintState;          // +0x2c
    uint8_t pad30[0x38 - 0x30];       // +0x30..+0x37
    std::string m_polarCloudSerialNo; // +0x38
    uint8_t pad3c[0x44 - 0x3c];       // +0x3c..+0x43
    pthread_mutex_t m_videoMutex;     // +0x44
    uint8_t pad5c[0x100 - 0x5c];      // +0x5c..+0xff
    struct ClientGroup {
        QMutex m_clientMutex;
        std::shared_ptr<ssio::socket> m_socket;
        ssio::client *m_clientObject;
    } m_client;                       // +0x100..+0x110

    void statusUpdate();
};

extern const char *Cloud_Print_State_String[];

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_su() { return __func__; }

// Draft for 0x00167964 (_ZN11PolarClient12statusUpdateEv)
void PolarClient::statusUpdate()
{
    pthread_mutex_lock(&m_videoMutex);
    if (!m_stopFlag || !MainWindow::instMainWindow->getNetworkConnectStatus()) {
        qDebug() << "../source/cloud/PolarClient.cpp" << "Polar no open or no connect network";
        pthread_mutex_unlock(&m_videoMutex);
        return;
    }

    double progress = Print::instPrint ? Print::instPrint->getProgressValue() : 0.0;
    QString detail = "Percent Complete: " + QString::number(progress * 100.0, 'd', 1) + "%";
    int fileSize = 0;
    if (Print::instPrint) {
        const QString path = Print::instPrint->getPrintFilePathName().trimmed();
        QFile file(path);
        fileSize = file.size();
    }
    MainWindow *window = MainWindow::instMainWindow;
    if (window->m_polarState == 3) {
        if (window->m_useReportedTime)
            m_currentPrintState = window->m_printTimeUsed;
        else
            m_currentPrintState = progress > 0.0 ? static_cast<int>(window->m_printBuildTime / progress) : 0;
    }
    if (window->getNetworkConnectStatus()) {
        MainWindow::instMainWindow->m_cloudState = 3;
        ssio::message::ptr message = ssio::object_message::create();
        auto &fields = message->get_map();
        using ssio::int_message;
        using ssio::double_message;
        using ssio::string_message;
        fields.insert(std::make_pair("serialNumber", string_message::create(m_polarCloudSerialNo)));
        fields.insert(std::make_pair("status", int_message::create(static_cast<unsigned int>(MainWindow::instMainWindow->m_polarState))));
        fields.insert(std::make_pair("progress", string_message::create(std::string(Cloud_Print_State_String[MainWindow::instMainWindow->m_polarState]))));
        fields.insert(std::make_pair("progressDetail", string_message::create(detail.toStdString())));
        fields.insert(std::make_pair("estimatedTime", int_message::create(m_currentPrintState)));
        fields.insert(std::make_pair("filamentUsed", int_message::create(0)));
        fields.insert(std::make_pair("startTime", string_message::create(std::string(""))));
        fields.insert(std::make_pair("printSeconds", int_message::create(MainWindow::instMainWindow->m_printBuildTime)));
        fields.insert(std::make_pair("bytesRead", int_message::create(static_cast<int>(fileSize * progress))));
        fields.insert(std::make_pair("fileSize", int_message::create(fileSize)));
        const int nozzleReal = MainWindow::instMainWindow->getNozzleRightRealTemp();
        const int nozzleTarget = MainWindow::instMainWindow->getNozzleRightTargetTemp();
        fields.insert(std::make_pair("tool0", double_message::create(nozzleReal)));
        fields.insert(std::make_pair("tool1", double_message::create(0)));
        fields.insert(std::make_pair("targetTool0", double_message::create(nozzleTarget)));
        fields.insert(std::make_pair("targetTool1", double_message::create(0)));
        const int bedReal = MainWindow::instMainWindow->getBedRealTemp();
        const int bedTarget = MainWindow::instMainWindow->getBedTargetTemp();
        fields.insert(std::make_pair("bed", double_message::create(bedReal)));
        fields.insert(std::make_pair("targetBed", double_message::create(bedTarget)));
        fields.insert(std::make_pair("jobId", string_message::create(m_printerJobId)));
        fields.insert(std::make_pair("file", string_message::create(std::string(""))));
        fields.insert(std::make_pair("config", string_message::create(std::string(""))));
        fields.insert(std::make_pair("securityCode", string_message::create(std::string(""))));
        m_client.m_clientObject->socket()->io_emit("status", message);
        qCritical() << "../source/cloud/PolarClient.cpp" << __FUNCTION__ << "send finish"
                    << QString().fromStdString(m_polarCloudSerialNo) << "  jobId:"
                    << QString().fromStdString(m_printerJobId);
    } else {
        MainWindow::instMainWindow->m_cloudState = 0;
    }
    pthread_mutex_unlock(&m_videoMutex);
}

// Keep std::shared_ptr release and std::string::_Rep::_M_dispose out-of-line.
static void __attribute__((used)) _ctx_sp_release(ssio::message::ptr a, ssio::message::ptr b)
{
    ssio::message::ptr c = a;
    c = b;
}
static void __attribute__((used)) _ctx_sp_release2(ssio::message::ptr a, ssio::message::ptr b)
{
    ssio::message::ptr c = a;
    c = b;
}
static void __attribute__((used)) _ctx_str_dispose(std::string &a, std::string &b, std::string &c)
{
    std::string t1 = a, t2 = b, t3 = c;
    t1.clear(); t2.clear(); t3.clear();
}
static void __attribute__((used)) _ctx_spr_0(ssio::message::ptr a, ssio::message::ptr b) { ssio::message::ptr c = a; c = b; }
static void __attribute__((used)) _ctx_spr_1(ssio::message::ptr a, ssio::message::ptr b) { ssio::message::ptr c = a; c = b; }
static void __attribute__((used)) _ctx_spr_2(ssio::message::ptr a, ssio::message::ptr b) { ssio::message::ptr c = a; c = b; }
static void __attribute__((used)) _ctx_spr_3(ssio::message::ptr a, ssio::message::ptr b) { ssio::message::ptr c = a; c = b; }
static void __attribute__((used)) _ctx_spr_4(ssio::message::ptr a, ssio::message::ptr b) { ssio::message::ptr c = a; c = b; }
static void __attribute__((used)) _ctx_spr_5(ssio::message::ptr a, ssio::message::ptr b) { ssio::message::ptr c = a; c = b; }
static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_6(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_7(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static std::string __attribute__((used)) _ctx_tss_0(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static std::string __attribute__((used)) _ctx_tss_1(const QString &q1, const QString &q2, const QString &q3) { return q1.toStdString() + q2.toStdString() + q3.toStdString(); }
static ssio::message::ptr __attribute__((used)) _ctx_csm_0(const std::string &s) { return ssio::string_message::create(s); }
static ssio::message::ptr __attribute__((used)) _ctx_csm_1(const std::string &s) { return ssio::string_message::create(s); }
