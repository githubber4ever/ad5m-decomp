#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string>

class QObject {
public:
    void *d_ptr;
    QObject(QObject *parent = 0);
    virtual ~QObject();
};

class Serial : public QObject {
public:
    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c
    std::string m_s2;            // +0x10
    std::string m_s3;            // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    void *m_buf;                 // +0x90
    int m_bufSize;               // +0x94
    int m_f98;                   // +0x98
    int m_f9c;                   // +0x9c
    int m_fa0;                   // +0xa0
    int m_fa4;                   // +0xa4

    Serial(const std::string &dev, const std::string &s2, const std::string &s3);
    virtual ~Serial();
    static int open(const char *path, int flags);
    int open();
};

// Helper to trigger std::string::_Rep::_M_dispose.part.0
void _force_dispose_serial(std::string a, std::string b) { (void)a; (void)b; }

// ADDRESS: FIRMWAREEXE 0x000b2dc8
// SYMBOL: _ZN6SerialC2ERKSsS1_S1_
Serial::Serial(const std::string &dev, const std::string &s2, const std::string &s3)
    : QObject(0), m_fd(-1), m_dev(dev), m_s2(s2), m_s3(s3)
{
    m_buf = 0;
    m_bufSize = 4096;
    m_f98 = 0;
    m_f9c = 0;
    memset(&m_oldTermios, 0, sizeof(m_oldTermios));
    memset(&m_newTermios, 0, sizeof(m_newTermios));
    m_buf = new char[m_bufSize];
    m_fa0 = 5;
    m_fa4 = 0;
}

// ADDRESS: FIRMWAREEXE 0x000b3720
// SYMBOL: _ZN6Serial4openEv
int Serial::open()
{
    if (m_fd >= 0) {
        puts("serial already opened");
        return 0;
    }
    int fd = ::open(m_dev.c_str(), O_RDWR);
    if (fd < 0) {
        printf("open %s failed: %s\n", m_dev.c_str(), strerror(errno));
        return -errno;
    }
    if (tcgetattr(fd, &m_oldTermios) < 0) {
        printf("tcgetattr failed: %s\n", strerror(errno));
        return -errno;
    }
    m_newTermios = m_oldTermios;
    m_newTermios.c_oflag &= ~ONLCR;
    m_newTermios.c_iflag &= ~ICRNL;
    m_newTermios.c_lflag &= ~(ICANON | ECHO);
    m_newTermios.c_cc[VMIN] = 0;
    m_newTermios.c_cc[VTIME] = 0;
    cfsetispeed(&m_newTermios, B230400);
    cfsetospeed(&m_newTermios, B230400);
    if (tcsetattr(fd, TCSANOW, &m_newTermios) < 0) {
        printf("tcsetattr failed: %s\n", strerror(errno));
        return -errno;
    }
    m_fd = fd;
    return 0;
}

class QtLog {
public:
    std::string m_s0;    // +0x00
    std::string m_s1;    // +0x04
    int m_maxSize;       // +0x08
    int m_maxFiles;      // +0x0c
    int m_fd;            // +0x10
    std::string m_path;  // +0x14

    QtLog(const char *dir, const char *name, int maxSize, int maxFiles);
    int shiftFiles();
};

// ADDRESS: FIRMWAREEXE 0x000cc98c
// SYMBOL: _ZN5QtLogC2EPKcS1_ii
QtLog::QtLog(const char *dir, const char *name, int maxSize, int maxFiles)
    : m_s0(dir), m_s1(name), m_maxSize(maxSize), m_maxFiles(maxFiles), m_fd(-1)
{
    m_path = m_s0 + "/" + m_s1;
}

// ADDRESS: FIRMWAREEXE 0x000cccd0
// SYMBOL: _ZN5QtLog10shiftFilesEv
int QtLog::shiftFiles()
{
    char oldName[256];
    char newName[256];
    for (int i = m_maxFiles; i > 0; --i) {
        snprintf(oldName, 256, "%s.%d", m_path.c_str(), i);
        if (access(oldName, F_OK) == 0) {
            if (i == m_maxFiles) {
                if (remove(oldName) < 0) {
                    fprintf(stderr, "remove failed: %s\n", strerror(errno));
                    return -errno;
                }
            } else {
                snprintf(newName, 256, "%s.%d", m_path.c_str(), i + 1);
                if (rename(oldName, newName) < 0) {
                    fprintf(stderr, "rename %s failed: %s\n", m_path.c_str(), strerror(errno));
                    return -errno;
                }
            }
        }
    }
    if (m_fd >= 0) {
        close(m_fd);
        m_fd = -1;
    }
    snprintf(newName, 256, "%s.1", m_path.c_str());
    if (rename(m_path.c_str(), newName) < 0) {
        fprintf(stderr, "rename %s failed: %s\n", m_path.c_str(), strerror(errno));
        return -errno;
    }
    return 0;
}
