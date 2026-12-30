#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cassert>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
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

class PolarClient : public QObject {
    uint8_t pad08[0x18 - sizeof(QObject)]; // +0x08..+0x17
    std::string m_printerJobId;            // +0x18
    uint8_t pad1c[0x38 - 0x1c];            // +0x1c..+0x37
    std::string m_polarCloudSerialNo;      // +0x38
    uint8_t pad3c[0x10c - 0x3c];           // +0x3c..+0x10b
    ssio::client *m_clientObject;          // +0x10c

public:
    void getUrl(std::string type);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_gu() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x001652b8
// SYMBOL: _ZN11PolarClient6getUrlESs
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

// Keep std::string::_Rep::_M_dispose out-of-line.
static void __attribute__((used)) _ctx_str_dispose(std::string &a, std::string &b, std::string &c)
{
    std::string t1 = a;
    std::string t2 = b;
    std::string t3 = c;
    t1.clear();
    t2.clear();
    t3.clear();
}
// Keep _Sp_counted_base::_M_release and _M_insert_unique out-of-line.
static void __attribute__((used)) _ctx_sp_release(ssio::message::ptr a, ssio::message::ptr b)
{
    a->get_map().insert(std::make_pair("k", b));
    a->get_map().insert(std::make_pair("k2", b));
}
static void __attribute__((used)) _ctx_sp_release2(ssio::message::ptr a, ssio::message::ptr b)
{
    a->get_map().insert(std::make_pair("k3", b));
    a->get_map().insert(std::make_pair("k4", b));
    a->get_map().insert(std::make_pair("k5", b));
}
