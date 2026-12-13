#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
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
    // Reconciled with camera_ui.cpp's fuller InputCamera (verified
    // against firmwareExe): m_snapMutex@+0x308 (pthread_mutex_t, 24B),
    // m_openMutex@+0x320 (24B), m_snapShot@+0x338, m_cameraOpenStatus@
    // +0x339 (set/getSnapShot 0x21dcc0/0x21dce0: add r?,#0x308 +
    // strb/ldrb [this,#0x338]; set/getCameraOpenStatus 0x21ded8/
    // 0x21def8: add.w #0x320 + strb/ldrb [this,#0x339]). The strings
    // then follow: C2 0x21ebe0/0x21ebee and D2 0x221f3e/0x221f30 prove
    // std::string @+0x33c (snapshot dir, default "/data/camera" in
    // setSnapshotDir 0x21dfc8: add.w r4,r0,#0x33c) and @+0x340
    // (snapshot file name, default "camera.jpg" in
    // setSnapShotFileName 0x21dcfc: add.w r4,r0,#0x340;
    // getSnapShotFilePathName 0x21dda0: add.w #0x33c/#0x340).
    // +0x344 is m_cameraCaptureWaitTime (flashforge_ui.cpp / ctor
    // 0x21ec02 str.w [r4,#0x344]=0x4e20; set/get 0x21dec8/0x21ded0),
    // +0x348 m_transforImageError (0x21df14 ldrb [r4,#0x348] under
    // mutex +0x354), +0x34c m_streamFlag (D2 0x221f02 str.w 0),
    // +0x350 m_canSendFrame (camera_ui sendFrame).
    uint8_t pad0[0x308];
    pthread_mutex_t m_snapMutex;    // +0x308 (24B -> 0x320)
    pthread_mutex_t m_openMutex;    // +0x320 (24B -> 0x338)
    bool m_snapShot;                // +0x338
    bool m_cameraOpenStatus;        // +0x339
    uint8_t pad33a[2];
    std::string m_snapDir;          // +0x33c
    std::string m_snapFileName;     // +0x340
    int m_cameraCaptureWaitTime;    // +0x344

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
        m_snapFileName = std::string("camera.jpg");
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dfc8
// SYMBOL: _ZN11InputCamera14setSnapshotDirERKSs
int InputCamera::setSnapshotDir(const std::string &dir)
{
    m_snapDir = dir;
    if (m_snapDir == "") {
        m_snapDir = std::string("/data/camera");
    }
    if (access(m_snapDir.c_str(), F_OK) < 0) {
        if (mkdir(m_snapDir.c_str(), 0775) < 0) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << "setSnapshotDir" << "mkdir error.";
            return -1;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dda0
// SYMBOL: _ZN11InputCamera23getSnapShotFilePathNameERSs
int InputCamera::getSnapShotFilePathName(std::string &out)
{
    std::string path = m_snapDir;
    path.append("/", 1);
    path.append(m_snapFileName);
    out = path;
    return 0;
}
