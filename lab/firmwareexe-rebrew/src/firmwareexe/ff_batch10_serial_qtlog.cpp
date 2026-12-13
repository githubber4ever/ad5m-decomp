// Consolidated class TU: two distinct original units, same flags, kept in
// one file only because rebrew bindings for all 4 rows live here:
//   Serial  0x000b2dc8-0x000b3720 (+ open(path,flags) decl 0xb3568, defined elsewhere)
//   QtLog   0x000cc98c-0x000cccd0
// Both halves -O2 -std=gnu++11 -ffunction-sections (verified in rebrew-functions.toml);
// VA ranges are non-adjacent distinct classes. Splitting to serial.cpp/qtlog.cpp
// needs `rebrew source rehome` for the 4 VAs; do not hand-edit the toml.
// _ZTV6Serial 0x3d7b80 56B; QtLog canonical in ff_batch9_dtors_extra.cpp/ff_batch9_utils_app.cpp.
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

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};

class QObject {
public:
    // Slot order per _ZTV6Serial (0x3d7b80, 56B): metaObject,
    // qt_metacast, qt_metacall, D1, D0, then inherited QObject slots.
    // vptr (+0x00) + d_ptr (+0x04) keep m_fd at +0x08 below.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr;
    QObject(QObject *parent = 0);
};

// Canonical Serial layout, cross-checked across TUs (offsets unchanged):
//   +0x08 m_fd        ff_batch7_controllers.cpp / ff_batch8_app_helpers.cpp Serial::close
//   +0x0c..0x17 strs  ctor params (dev, s2, s3); ff_batch9_dtors_extra.cpp s0/s1/s2
//   +0x18 m_oldTermios 60B, restored by Serial::close (ff_batch8_app_helpers.cpp)
//   +0x54 m_newTermios 60B, programmed by Serial::open below
//   +0x90 m_buf       char[] buffer (new char[] here, delete[] in ~Serial TU)
//   +0x94 m_bufSize   init 4096 below
//   +0x98/+0x9c/+0xa4 zero-init only; no cross-TU name evidence, do not guess
//   (ff_batch9_dtors_extra.cpp ~Serial touches only m_buf at +0x90)
//   +0xa0             init 5 below; no cross-TU name evidence, do not guess
//   +0xa8 m_shutDown  flashforge_ui.cpp Serial::setShutDown(bool): m_shutDown = flag
class Serial : public QObject {
public:
    // Stock SMO _ZN6Serial16staticMetaObjectE @0x3d7ae8 (16B .rodata
    // sec15 OBJECT GLOBAL): {super _ZN7QObject16staticMetaObjectE
    // @0x6a14b8, stringdata _ZL25qt_meta_stringdata_Serial @0x3d7af8
    // (34B), data _ZL19qt_meta_data_Serial @0x3d7b1c (80B: 1 signal
    // `msg`), extra @0x3d7bb8}. Decl only here (ctor TU, cf.
    // moc_meta_object.cpp metaObject()): definition owned by moc TU.
    static const QMetaObject staticMetaObject;
    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c
    std::string m_s2;            // +0x10
    std::string m_s3;            // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    char *m_buf;                 // +0x90
    int m_bufSize;               // +0x94
    int m_f98;                   // +0x98
    int m_f9c;                   // +0x9c
    int m_fa0;                   // +0xa0
    int m_fa4;                   // +0xa4
    int m_shutDown;              // +0xa8

    Serial(const std::string &dev, const std::string &s2, const std::string &s3);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();
    // _ZN6Serial4openEPKci (0xb3568, 440B, .text): non-static member
    // overload (this + path + flags). Declaring it static would demangle
    // identically but emit a different `this` parameter type; keep the
    // member form evidenced by the symbol (no static in _symtab).
    int open(const char *path, int flags);
    int open();
};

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
        puts("Serial: device already opened");
        return 0;
    }
    int fd = ::open(m_dev.c_str(), O_RDWR);
    if (fd < 0) {
        printf("Serial: serial (%s) open fail, %s\n", m_dev.c_str(), strerror(errno));
        return -errno;
    }
    if (tcgetattr(fd, &m_oldTermios) < 0) {
        printf("Serial: tcgetattr error, %s\n", strerror(errno));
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
        printf("Serial: tcsetattr error, %s\n", strerror(errno));
        return -errno;
    }
    m_fd = fd;
    return 0;
}

// ============================================================
// QtLog (0x000cc98c-0x000cccd0) - distinct class from Serial above,
// separate original TU (non-adjacent VA), same -O2 flags.
// ============================================================

// Canonical QtLog layout, identical in ff_batch9_dtors_extra.cpp (~QtLog)
// and ff_batch9_utils_app.cpp (openLog/closeLog/getFileSize) — m_dir/m_name
// are the ctor dir/name params (_ZN5QtLogC2EPKcS1_ii below), m_path =
// dir + "/" + name below.
class QtLog {
public:
    std::string m_dir;   // +0x00
    std::string m_name;  // +0x04
    int m_maxSize;       // +0x08
    int m_maxFiles;      // +0x0c
    int m_fd;            // +0x10
    std::string m_path;  // +0x14

    QtLog(const char *dir, const char *name, int maxSize, int maxFiles);
    int shiftFiles();
    int openLog();
    int getFileSize();
};

// ADDRESS: FIRMWAREEXE 0x000cc98c
// SYMBOL: _ZN5QtLogC2EPKcS1_ii
QtLog::QtLog(const char *dir, const char *name, int maxSize, int maxFiles)
    : m_dir(dir), m_name(name), m_maxSize(maxSize), m_maxFiles(maxFiles), m_fd(-1)
{
    m_path = m_dir + "/" + m_name;
}

// ADDRESS: FIRMWAREEXE 0x000cccd0
// SYMBOL: _ZN5QtLog10shiftFilesEv
int QtLog::shiftFiles()
{
    char oldName[256];
    char newName[256];
    for (int i = m_maxFiles; i > 0; --i) {
        snprintf(oldName, 256, "%s.%d", m_path.c_str(), i);
        if (access(oldName, F_OK) != 0)
            continue;
        if (i == m_maxFiles) {
            if (unlink(oldName) < 0) {
                fprintf(stderr, "unlink file failed: %s\n", strerror(errno));
                return -errno;
            }
        } else {
            snprintf(newName, 256, "%s.%d", m_path.c_str(), i + 1);
            if (rename(oldName, newName) < 0) {
                fprintf(stderr, "rename file %s failed: %s\n", m_path.c_str(), strerror(errno));
                return -errno;
            }
        }
    }
    if (m_fd >= 0) {
        close(m_fd);
        m_fd = -1;
    }
    snprintf(newName, 256, "%s.1", m_path.c_str());
    if (rename(m_path.c_str(), newName) >= 0)
        return 0;
    fprintf(stderr, "rename file %s failed: %s\n", m_path.c_str(), strerror(errno));
    return -errno;
}

