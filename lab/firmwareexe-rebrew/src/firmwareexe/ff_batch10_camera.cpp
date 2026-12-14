#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>

// InputCamera TU (class-owned consolidation; 3 rows -O2 -std=gnu++11
// -ffunction-sections per rebrew-functions.toml): single InputCamera
// cluster 0x0021dcfc..0x0021dfc8. Bodies below in stock VA order
// (setSnapShotFileName 0x21dcfc, getSnapShotFilePathName 0x21dda0,
// setSnapshotDir 0x21dfc8); class stub reconciled with camera_ui.cpp
// (fuller InputCamera). VA-interleaved siblings stay in
// camera_ui.cpp (accessors/sendFrame) and flashforge_ui.cpp
// (wait-time set/get) at plain -O2 (no -std=gnu++11/
// -ffunction-sections: flag-incompatible with this TU), the D0Ev
// stub in ff_batch7_dtors.cpp, moc rows in ff_batch7_moc.cpp
// (qt_static_metacall 0x271508), moc_meta_object.cpp (metaObject
// 0x27150c), moc_metacast.cpp (qt_metacast 0x271520) and
// moc_metacall.cpp (qt_metacall 0x27154c) — do not merge -O0
// ffsdk TUs here.
// Cross-file rehome to a single inputcamera.cpp needs `rebrew source
// rehome` (writes rebrew-functions.toml) plus edits to camera_ui.cpp /
// flashforge_ui.cpp / ff_batch7_dtors.cpp, and flag reconciliation
// (this TU -O2 -std=gnu++11 -ffunction-sections vs plain -O2 there);
// verified with binary+toolchain present (rebrew test --no-promote on
// this TU: 3/3 RELOC) but not done here: destinations and toml are
// outside this run's in-scope file list, and merging would break the
// proven -ffunction-sections codegen. Keep this class-owned TU as-is.
// Return types: int here is binary-proven (setSnapshotDir -1 path
// mov.w r0,#-1 @0x21e098, success movs r0,#0 @0x21e020; same pattern
// 0x21dd1a/0x21ddfe in the other two). camera_ui.cpp previously
// spelled these three void (conflicting return type across TUs;
// mangled symbol identical, so link succeeded with UB); it now
// spells int, reconciled with this TU. Vtable/meta verified vs symtab:
// _ZTV11InputCamera @0x3e5c70 OBJECT 56 .rodata, _ZTI11InputCamera
// @0x3e5c64 OBJECT 12 (base _ZTI7QObject @0x6a14d8), SMO
// _ZN11InputCamera16staticMetaObjectE @0x3e5bf8 OBJECT 16 (super
// QObject @0x6a14b8, stringdata 13B @0x3e5c08, data 60B @0x3e5c18:
// revision 6, 0 methods/signals — qt_static_metacall @0x271508 is
// 2B bx lr, consistent). This TU defines no vtable/meta objects.

// Real Qt 4.8.6 headers when built with the Qt include path
// (ff_batch10_net_cloud.cpp precedent: no -I in this TU's recorded
// cflags, so the stub below is what verifies; stub layout matches
// upstream: QTextStream sole d_ptr 4B, QString sole Data* d 4B,
// QDebug::Stream {ts,buffer,ref,type,space,message_output}).
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
#include <QtCore/QDebug>
#else
enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg };
class QTextStreamPrivate;
class QTextStream {
    QTextStreamPrivate *d_ptr; // +0x00 (4B, qtextstream.h)
public:
    QTextStream();
    ~QTextStream();
};
class QString {
    struct Data *d; // +0x00 (4B, qstring.h)
public:
    QString();
    ~QString();
};
class QDebug {
public:
    struct Stream {
        QTextStream ts;      // +0x00 (4B)
        QString buffer;      // +0x04 (4B)
        int ref;             // +0x08
        QtMsgType type;      // +0x0c
        bool space;          // +0x10
        bool message_output; // +0x11
    } *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *t);
};

static inline QDebug qCritical() { return QDebug(QtCriticalMsg); }
#endif

namespace ffsdk {
// Canonical layout per ffsdk.cpp (also ff_batch7_controllers.cpp):
// one pthread_mutex_t (24B on ARM32). Used for InputCamera's
// m_rtmpMutex/m_errorMutex/m_runningMutex/m_exitMutex below, whose
// offsets were proven in camera_ui.cpp. Trivially-copyable member
// (no ctor/dtor declared): this TU touches only +0x33c/+0x340, so
// the member spelling changes no codegen; ffsdk.cpp owns the locks.
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
} // namespace ffsdk

// Head members per camera_ui.cpp canonical InputCamera (same
// offsets; this TU's three bodies touch only +0x33c/+0x340, so
// naming the head changes no codegen here, only documents sizeof):
// m_rtmpStreamStatus@+0x20 (getRtmpStreamStatus 0x21df30 locks
// m_rtmpMutex@+0x24, ffsdk::Mutex 24B),
// m_fd@+0x58 (checkCameraSupportFormat ioctl fd), m_fmtDesc@+0xcc
// (V4l2FmtDesc 64B, ioctl 0xc0405602), m_clientInfo@+0x304
// (getConnectedClientNumber locks m_clientInfo->mutex).
struct V4l2FmtDesc {
    uint32_t index;          // +0x00
    uint32_t type;           // +0x04
    uint32_t flags;          // +0x08
    uint8_t description[32]; // +0x0c
    uint32_t pixelformat;    // +0x2c
    uint32_t reserved[4];    // +0x30 (64B total)
};

struct CameraClientInfo {
    uint8_t pad0[8];       // +0x00 (unaccessed head; canonical camera_ui.cpp pad0)
    int clientCount;       // +0x08 (getConnectedClientNumber ldr @0x21dca0)
    pthread_mutex_t mutex; // +0x0c (24B)
};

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
    // Spelled vptr-first (not : public QObject) to keep this TU's
    // -ffunction-sections codegen: camera_ui.cpp's QObject base
    // would emit a derived vtable here. Same +0x00 word.
    void *vptr;                     // +0x00 (QObject vptr, camera_ui.cpp InputCamera : public QObject; _ZTV11InputCamera @0x3e5c70)
    uint8_t pad0[0x1c];             // +0x04..+0x1f
    bool m_rtmpStreamStatus;        // +0x20
    uint8_t pad21[3];               // +0x21..+0x23
    ffsdk::Mutex m_rtmpMutex;       // +0x24 (24B -> 0x3c)
    uint8_t pad3c[0x1c];            // +0x3c..+0x57
    int m_fd;                       // +0x58
    uint8_t pad5c[0x70];            // +0x5c..+0xcb
    V4l2FmtDesc m_fmtDesc;          // +0xcc (64B -> 0x10c)
    uint8_t pad10c[0x1f8];          // +0x10c..+0x303
    CameraClientInfo *m_clientInfo; // +0x304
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
    uint8_t pad349[3];              // +0x349..+0x34b alignment to m_streamFlag (was pad348)
    int m_streamFlag;               // +0x34c
    bool m_canSendFrame;            // +0x350
    uint8_t pad351[3];              // +0x351..+0x353 alignment to m_errorMutex (was pad350)
    ffsdk::Mutex m_errorMutex;      // +0x354 (24B -> 0x36c)
    bool m_cameraRunning;           // +0x36c
    uint8_t pad36d[3];              // +0x36d..+0x36f alignment to m_runningMutex (was pad36c)
    ffsdk::Mutex m_runningMutex;    // +0x370 (24B -> 0x388)
    bool m_cameraThreadExited;      // +0x388
    uint8_t pad389[3];              // +0x389..+0x38b alignment to m_exitMutex (was pad388)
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

// ADDRESS: FIRMWAREEXE 0x0021dda0
// SYMBOL: _ZN11InputCamera23getSnapShotFilePathNameERSs
int InputCamera::getSnapShotFilePathName(std::string &out)
{
    out = m_snapDir + "/" + m_snapFileName;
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
