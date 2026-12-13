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

// 0x0015a3a8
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

// 0x0015aac0
DownloadParam::~DownloadParam() = default;

} // namespace ffupserver

class QtLog {
public:
    // Layout per ctor TU ff_batch10_serial_qtlog.cpp (QtLog(dir,name,maxSize,maxFiles)):
    // +0x00/+0x04 dir/name strings, +0x08 maxSize, +0x0c maxFiles, +0x10 fd, +0x14 path.
    std::string m_s0;     // +0x00
    std::string m_s1;     // +0x04
    int m_maxSize;        // +0x08
    int m_maxFiles;       // +0x0c
    int m_fd;             // +0x10
    std::string m_path;   // +0x14

    ~QtLog();
};

// QtLog dtor (openLog/closeLog/getFileSize in ff_batch9_utils_app.cpp).
// 0x000ccb18
QtLog::~QtLog()
{
    if (m_fd >= 0) {
        close(m_fd);
    }
}

namespace ffsdk {
class Mutex {
public:
    // Single pthread_mutex_t member per canonical ffsdk.cpp definition
    // (0x18 on ARM32); opaque here to preserve OrcaMulticast layout.
    uint8_t m_mutex[0x18]; // +0x00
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

// 0x0020ffd4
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

// 0x000b30c8
Serial::~Serial()
{
    if (m_buf) {
        delete[] m_buf;
    }
    close();
}
