#include <stdint.h>
#include <stddef.h>
#include <ctype.h>
#include <time.h>
#include <string>

extern "C" void bzero(void *s, size_t n);

// ============================================================
// QrencodeApp::invertAndAddFive
// ============================================================

class QrencodeApp {
public:
    std::string invertAndAddFive(const std::string &str);
};

// ADDRESS: FIRMWAREEXE 0x001aa54c
std::string QrencodeApp::invertAndAddFive(const std::string &str)
{
    std::string res = str;
    for (char &c : res) {
        c = static_cast<char>(~c + 5);
    }
    return res;
}

// ============================================================
// AppClient::timeToString
// ============================================================

class AppClient {
public:
    std::string timeToString(long t);
};

// ADDRESS: FIRMWAREEXE 0x001b199c
std::string AppClient::timeToString(long t)
{
    char buf[32];
    bzero(buf, sizeof(buf));
    struct tm *tm_info = localtime(&t);
    if (tm_info != NULL)
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buf);
}

// ============================================================
// Config::getRegionDomains
// ============================================================

namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
};
}

struct region_domains {
    std::string s0;
    std::string s1;
    std::string s2;
    std::string s3;
    std::string s4;
    ~region_domains() = default;
};

class Config {
public:
    uint8_t raw[0x2f0];
    ffsdk::Mutex m_mutex;

    std::string getPrinterLanguage();
    region_domains getRegionDomains();
};

// ADDRESS: FIRMWAREEXE 0x000ecc9c
region_domains Config::getRegionDomains()
{
    struct MutexGuard {
        ffsdk::Mutex &mutex;
        explicit MutexGuard(ffsdk::Mutex &m) : mutex(m) { mutex.lock(); }
        ~MutexGuard() { mutex.unlock(); }
    } guard(m_mutex);
    return *reinterpret_cast<region_domains *>(raw + 0x274);
}

// ============================================================
// NimSendMsgCB
// ============================================================

class NimManager {
public:
    void doNimSendMsgCB(std::string s);
};

// ADDRESS: FIRMWAREEXE 0x00256444
void NimSendMsgCB(const char *json_extension, const void *user_data)
{
    if (json_extension == NULL || user_data == NULL)
        return;
    NimManager *mgr = static_cast<NimManager *>(const_cast<void *>(user_data));
    mgr->doNimSendMsgCB(std::string(json_extension));
}

// ============================================================
// NetworkHot::initShowMsgPage
// ============================================================

class GetConfigFile {
public:
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

struct QtAlignment {
    int i;
    QtAlignment(int f) : i(f) {}
};

class QLabel {
public:
    void setAlignment(const QtAlignment &align);
};

struct NetworkHotUi {
    uint8_t pad0[0x14];
    QLabel *label; // +0x14
};

class NetworkHot {
public:
    uint8_t pad0[0x18];
    NetworkHotUi *ui; // +0x18

    void initShowMsgPage();
};

// ADDRESS: FIRMWAREEXE 0x0010d0d4
void NetworkHot::initShowMsgPage()
{
    GetConfigFile *getter = getConfigFile();
    Config *config = getter != NULL ? getter->configFile() : NULL;
    if (config != NULL && config->getPrinterLanguage() == "Arabic") {
        ui->label->setAlignment(QtAlignment(0x82));
    } else {
        ui->label->setAlignment(QtAlignment(0x81));
    }
}
