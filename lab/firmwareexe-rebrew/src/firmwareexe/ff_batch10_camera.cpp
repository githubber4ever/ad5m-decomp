#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>

enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg };

class QDebug {
public:
    void *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *t);
};

static inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

class InputCamera {
public:
    // Offsets proven by the three RELOC bodies below. camera_ui.cpp's
    // fuller InputCamera puts m_snapShot@+0x338 / m_cameraOpenStatus@
    // +0x339 then pad[0x0e] to +0x348: +0x33c/+0x340 here land inside
    // that pad, so the two spellings are not reconciled field-by-field;
    // keep the byte-proven +0x33c/+0x340 (see camera_ui.cpp) until
    // setSnapshotDir disassembly is re-checked.
    uint8_t pad00[0x33c];
    std::string m_snapDir;      // +0x33c
    std::string m_snapFileName; // +0x340

    int setSnapShotFileName(const std::string &name);
    int setSnapshotDir(const std::string &dir);
    int getSnapShotFilePathName(std::string &out);
};

// ADDRESS: FIRMWAREEXE 0x0021dcfc
// SYMBOL: _ZN11InputCamera19setSnapShotFileNameERKSs
int InputCamera::setSnapShotFileName(const std::string &name)
{
    m_snapFileName = name;
    if (m_snapFileName == "") {
        m_snapFileName = std::string("snapshot.jpg");
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dfc8
// SYMBOL: _ZN11InputCamera14setSnapshotDirERKSs
int InputCamera::setSnapshotDir(const std::string &dir)
{
    m_snapDir = dir;
    if (m_snapDir == "") {
        m_snapDir = std::string("/tmp");
    }
    if (access(m_snapDir.c_str(), F_OK) < 0) {
        if (mkdir(m_snapDir.c_str(), 0775) < 0) {
            qCritical() << "mkdir failed" << __func__ << "error";
            return -1;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dda0
// SYMBOL: _ZN11InputCamera23getSnapShotFilePathNameERSs
int InputCamera::getSnapShotFilePathName(std::string &out)
{
    out = m_snapDir + "/" + m_snapFileName;
    return 0;
}
