#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cassert>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

class Print {
public:
    static Print *instPrint;
};

class MainWindow {
public:
    uint8_t pad0[0x130];
    int m_cloudState; // +0x130
    static MainWindow *instMainWindow;
};

class SerialObject {
public:
    static SerialObject *getInstance(const QString &name, int line);
    void setPlatformHeat(int temp);
    void setRightNozzleTemp(int temp);
    void setLeftNozzleTemp(int temp);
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
    };
    flag _flag;
    message(flag f) : _flag(f) {}
    virtual ~message() {}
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
} // namespace ssio

class PolarClient : public QObject {
public:
    uint8_t pad08[0x38 - sizeof(QObject)];
    std::string m_polarCloudSerialNo; // +0x38

    void handleCmdTemperature(const std::string &name, const std::shared_ptr<ssio::message> &data,
                              bool isAck, ssio::message::list &ack_resp);
};

static const char *__attribute__((used)) s_rodata_anchor_hct() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x0016191c
// SYMBOL: _ZN11PolarClient20handleCmdTemperatureERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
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

static void __attribute__((used)) _ctx_sd_0(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_1(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_2(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_3(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_4(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_5(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_6(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static void __attribute__((used)) _ctx_sd_7(std::string &a, std::string &b) { std::string t1 = a, t2 = b; t1.clear(); t2.clear(); }
static ssio::message::ptr __attribute__((used)) _ctx_map_ix_0(std::map<std::string, ssio::message::ptr> &m)
{
    return m["k1"] ? m["k2"] : m["k3"];
}
static ssio::message::ptr __attribute__((used)) _ctx_map_ix_1(std::map<std::string, ssio::message::ptr> &m)
{
    return m["k4"] ? m["k5"] : m["k6"];
}
