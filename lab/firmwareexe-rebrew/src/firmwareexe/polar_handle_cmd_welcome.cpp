#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cassert>
#include <cstdint>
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
    virtual const std::string &get_string() const { return _v; }
    static message::ptr create(const std::string &v) { return message::ptr(new string_message(v)); }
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
    Q_OBJECT
public:
    uint8_t pad08[0x26 - 0x08];       // +0x08..+0x25
    bool m_cloudStarted;              // +0x26
    uint8_t pad27[0x38 - 0x27];       // +0x27..+0x37
    std::string m_polarCloudSerialNo; // +0x38

    void registerDevice();
    void hello(std::string sig);
    void execOut(QString &cmd, QString &out);
    void handleCmdWelcome(const std::string &name,
                          const std::shared_ptr<ssio::message> &data,
                          bool isAck, ssio::message::list &ack_resp);
signals:
    void sig_start_Register(QString _t1);
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_hcw() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00167464
// SYMBOL: _ZN11PolarClient16handleCmdWelcomeERKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listE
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
        emit sig_start_Register(tr("Waiting for connection"));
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
// Keep std::map<std::string, message::ptr>::operator[](std::string&&) out-of-line.
static ssio::message::ptr &__attribute__((used)) _ctx_map_ix(std::map<std::string, ssio::message::ptr> &m, const char *k)
{
    return m[std::string(k)];
}
static ssio::message::ptr &__attribute__((used)) _ctx_map_ix2(std::map<std::string, ssio::message::ptr> &m, const char *k)
{
    return m[std::string(k)];
}
// Keep QDebug(QtMsgType) selectable out-of-line on the second call site.
static void __attribute__((used)) _ctx_qdebug_ctor()
{
    qDebug() << "a";
    qDebug() << "b";
    qDebug() << "c";
}
