#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <string>
#include <vector>

namespace ffupserver {

struct CheckParam {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string s2;        // +0x08
    std::string s3;        // +0x0c
    std::string s4;        // +0x10
    uint8_t pad14[0x1c];
    std::vector<int> pkgs; // +0x30

    ~CheckParam();
};

// ADDRESS: FIRMWAREEXE 0x0015a3a8
// SYMBOL: _ZN10ffupserver10CheckParamD1Ev
CheckParam::~CheckParam() = default;

struct PkgDownloadInfoInl {
    int type;
    std::string s1;
    std::string s2;
    std::string s3;
};

struct DownloadParam {
    std::string s0;                       // +0x00
    std::string s1;                       // +0x04
    std::string s2;                       // +0x08
    std::vector<PkgDownloadInfoInl> pkgs; // +0x0c

    ~DownloadParam();
};

// ADDRESS: FIRMWAREEXE 0x0015aac0
// SYMBOL: _ZN10ffupserver13DownloadParamD1Ev
DownloadParam::~DownloadParam() = default;

} // namespace ffupserver

class QtLog {
public:
    std::string s0;     // +0x00
    std::string s1;     // +0x04
    uint8_t pad8[0x08];
    int m_fd;           // +0x10
    std::string s2;     // +0x14

    ~QtLog();
};

// ADDRESS: FIRMWAREEXE 0x000ccb18
// SYMBOL: _ZN5QtLogD1Ev
QtLog::~QtLog()
{
    if (m_fd >= 0) {
        close(m_fd);
    }
}

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    ~Mutex();
};
}

class OrcaMulticast {
public:
    std::string s0;     // +0x00
    std::string s1;     // +0x04
    std::string s2;     // +0x08
    std::string s3;     // +0x0c
    uint8_t pad10[0x14];
    ffsdk::Mutex m_mtx; // +0x24

    void stop();
    ~OrcaMulticast();
};

// ADDRESS: FIRMWAREEXE 0x0020ffd4
// SYMBOL: _ZN13OrcaMulticastD1Ev
OrcaMulticast::~OrcaMulticast()
{
    stop();
}

class QObject {
public:
    void *d_ptr;
    virtual ~QObject();
};

class Serial : public QObject {
public:
    uint32_t pad8;      // +0x08
    std::string s0;     // +0x0c
    std::string s1;     // +0x10
    std::string s2;     // +0x14
    uint8_t pad18[0x78];
    char *m_buf;        // +0x90

    void close();
    virtual ~Serial();
};

// ADDRESS: FIRMWAREEXE 0x000b30c8
// SYMBOL: _ZN6SerialD1Ev
Serial::~Serial()
{
    if (m_buf) {
        delete[] m_buf;
    }
    close();
}
