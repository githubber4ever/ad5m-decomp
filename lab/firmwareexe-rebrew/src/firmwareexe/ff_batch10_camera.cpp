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

namespace ffsdk {
// Canonical layout per ffsdk.cpp (also ff_batch7_controllers.cpp):
// one pthread_mutex_t (24B on ARM32). Used only for InputCamera's
// tail mutexes below, whose offsets were proven in camera_ui.cpp.
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
} // namespace ffsdk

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
    // std::string is 4B (single _M_dataplus ptr, pre-C++11 ABI):
    // m_snapDir@0x33c (add.w #0x33c in setSnapshotDir 0x21dfc8),
    // m_snapFileName@0x340 (add.w #0x340 in setSnapShotFileName
    // 0x21dcfc). Size 4 verified; total tail unchanged.
    std::string m_snapDir;          // +0x33c
    std::string m_snapFileName;     // +0x340
    int m_cameraCaptureWaitTime;    // +0x344
    // Tail reconciled with camera_ui.cpp's InputCamera (same
    // offsets; this TU's three methods do not touch it, so adding
    // it changes no codegen here, only sizeof):
    // getTransforImageError 0x21df14 ldrb [this,#0x348] under
    // m_errorMutex@+0x354; D2 0x221f02 str.w 0 @+0x34c;
    // sendFrame 0x21e8c8 tests m_streamFlag/m_canSendFrame;
    // getCameraRunning 0x21df4c / getCameraThreadExited
    // 0x21df88 prove +0x36c/+0x370 and +0x388/+0x38c.
    bool m_transforImageError;      // +0x348
    uint8_t pad348[3];
    int m_streamFlag;               // +0x34c
    bool m_canSendFrame;            // +0x350
    uint8_t pad350[3];
    ffsdk::Mutex m_errorMutex;      // +0x354 (24B -> 0x36c)
    bool m_cameraRunning;           // +0x36c
    uint8_t pad36c[3];
    ffsdk::Mutex m_runningMutex;    // +0x370 (24B -> 0x388)
    bool m_cameraThreadExited;      // +0x388
    uint8_t pad388[3];
    ffsdk::Mutex m_exitMutex;       // +0x38c (24B -> 0x3a4)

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
    out = m_snapDir + "/" + m_snapFileName;
    return 0;
}
