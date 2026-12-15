#ifndef REBREW_SCAFFOLD_INPUTCAMERA_H
#define REBREW_SCAFFOLD_INPUTCAMERA_H

#include <QtCore/QMetaObject>
#include <QtCore/QObject>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5c64) & vtable (_ZTV @ 0x003e5c70)
// LIBRARY audit 2026-12-15: InputCamera is first-party FUNCTION
// (FlashForge camera QObject; m_rtmp* members are its own state),
// never librtmp LIBRARY (third_party/rtmpdump, toml notes
// 'librtmp (rtmpdump 2.4)'/'librtmp (amf.c)' etc. in lib_batch7_rtmp.c).
class InputCamera : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5bf8, super=QObject)
public:
    // .symtab: staticMetaObject @0x3e5bf8 16B .rodata sec15
    // (super _ZN7QObject16staticMetaObjectE @0x6a14b8 .bss sec26);
    // staticMetaObjectExtraData @0x3e5ca8 8B HIDDEN .rodata sec15
    // (canonical sibling spelling; declared-only, no definition here).
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall@0x271509} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
    // Members (canonical camera_ui.cpp / ff_batch10_camera.cpp,
    // from real QObject 8B head): m_rtmpStreamStatus +0x20 bool,
    // m_rtmpMutex +0x24 (24B), m_fd +0x58 int, m_fmtDesc +0xcc,
    // m_clientInfo +0x304, m_snapMutex +0x308 / m_openMutex +0x320
    // (24B each), m_snapShot +0x338 / m_cameraOpenStatus +0x339,
    // m_snapDir +0x33c / m_snapFileName +0x340 std::string,
    // m_cameraCaptureWaitTime +0x344 int (ctor 0x21ec02 =0x4e20;
    // set/get @0x21dec8/0x21ded0), m_transforImageError +0x348,
    // m_streamFlag +0x34c, m_canSendFrame +0x350, m_errorMutex
    // +0x354, m_cameraRunning +0x36c, m_runningMutex +0x370,
    // m_cameraThreadExited +0x388, m_exitMutex +0x38c.
    // Full typed layout: camera_ui.cpp InputCamera.
    // Typed members (offsets from QObject 8B head, ARM32):
    //   bool m_rtmpStreamStatus;          // +0x20
    //   ffsdk::Mutex m_rtmpMutex;         // +0x24 (24B)
    //   int m_fd;                         // +0x58
    //   V4l2FmtDesc m_fmtDesc;            // +0xcc (64B)
    //   CameraClientInfo *m_clientInfo;   // +0x304
    //   pthread_mutex_t m_snapMutex;      // +0x308 (24B)
    //   pthread_mutex_t m_openMutex;      // +0x320 (24B)
    //   bool m_snapShot;                  // +0x338
    //   bool m_cameraOpenStatus;          // +0x339
    //   std::string m_snapDir;            // +0x33c
    //   std::string m_snapFileName;       // +0x340
    //   int m_cameraCaptureWaitTime;      // +0x344
    //   bool m_transforImageError;        // +0x348
    //   int m_streamFlag;                 // +0x34c
    //   bool m_canSendFrame;              // +0x350
    //   ffsdk::Mutex m_errorMutex;        // +0x354 (24B)
    //   bool m_cameraRunning;             // +0x36c
    //   ffsdk::Mutex m_runningMutex;      // +0x370 (24B)
    //   bool m_cameraThreadExited;        // +0x388
    //   ffsdk::Mutex m_exitMutex;         // +0x38c (24B)
    // Padding between members is unnamed reserved storage in
    // camera_ui.cpp (pad0..pad9); declared typed here would need
    // V4l2FmtDesc/CameraClientInfo/ffsdk::Mutex complete types,
    // so this header stays declaration-only (no includer in src/).
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0027150c: InputCamera::metaObject() const
    // slot[ 1] @ 0x00271520: InputCamera::qt_metacast(char const*)
    // slot[ 2] @ 0x0027154c: InputCamera::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00221dd8: InputCamera::~InputCamera()
    // slot[ 4] @ 0x002222f4: InputCamera::~InputCamera()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x0021dc44 (92 B) _ZN11InputCamera24checkCameraSupportFormatEv
    //   InputCamera::checkCameraSupportFormat();
    // 0x0021dca0 (30 B) _ZN11InputCamera24getConnectedClientNumberEv
    //   InputCamera::getConnectedClientNumber();
    // 0x0021dcc0 (30 B) _ZN11InputCamera11setSnapShotEb
    //   InputCamera::setSnapShot(bool);
    // 0x0021dce0 (28 B) _ZN11InputCamera11getSnapShotEv
    //   InputCamera::getSnapShot();
    // 0x0021dcfc (164 B) _ZN11InputCamera19setSnapShotFileNameERKSs
    //   InputCamera::setSnapShotFileName(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0021dda0 (296 B) _ZN11InputCamera23getSnapShotFilePathNameERSs
    //   InputCamera::getSnapShotFilePathName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x0021dec8 (8 B) _ZN11InputCamera24setCameraCaptureWaitTimeEi
    //   InputCamera::setCameraCaptureWaitTime(int);
    // 0x0021ded0 (6 B) _ZN11InputCamera24getCameraCaptureWaitTimeEv
    //   InputCamera::getCameraCaptureWaitTime();
    // 0x0021ded8 (30 B) _ZN11InputCamera19setCameraOpenStatusEb
    //   InputCamera::setCameraOpenStatus(bool);
    // 0x0021def8 (28 B) _ZN11InputCamera19getCameraOpenStatusEv
    //   InputCamera::getCameraOpenStatus();
    // 0x0021df14 (28 B) _ZN11InputCamera21getTransforImageErrorEv
    //   InputCamera::getTransforImageError();
    // 0x0021df30 (28 B) _ZN11InputCamera19getRtmpStreamStatusEv
    //   InputCamera::getRtmpStreamStatus();
    // 0x0021df4c (28 B) _ZN11InputCamera16getCameraRunningEv
    //   InputCamera::getCameraRunning();
    // 0x0021df68 (30 B) _ZN11InputCamera21setCameraThreadExitedEb
    //   InputCamera::setCameraThreadExited(bool);
    // 0x0021df88 (28 B) _ZN11InputCamera21getCameraThreadExitedEv
    //   InputCamera::getCameraThreadExited();
    // 0x0021dfc8 (262 B) _ZN11InputCamera14setSnapshotDirERKSs
    //   InputCamera::setSnapshotDir(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0021e0d0 (420 B) _ZN11InputCamera17getUserBufferInfoER16user_buffer_info
    //   InputCamera::getUserBufferInfo(user_buffer_info&);
    // 0x0021e274 (504 B) _ZN11InputCamera16stopCameraThreadEv
    //   InputCamera::stopCameraThread();
    // 0x0021e46c (548 B) _ZN11InputCamera18transforImageErrorEb
    //   InputCamera::transforImageError(bool);
    // 0x0021e690 (568 B) _ZN11InputCamera20sendVideoStreamErrorEv
    //   InputCamera::sendVideoStreamError();
    // 0x0021e8c8 (104 B) _ZN11InputCamera9sendFrameEPhi
    //   InputCamera::sendFrame(unsigned char*, int);
    // 0x0021e930 (608 B) _ZN11InputCamera19setRtmpStreamStatusEb
    //   InputCamera::setRtmpStreamStatus(bool);
    // 0x0021eb90 (744 B) _ZN11InputCameraC1EP21global_control_cameraP7QObject
    //   InputCamera::InputCamera(global_control_camera*, QObject*);
    // 0x0021eb90 (744 B) _ZN11InputCameraC2EP21global_control_cameraP7QObject
    //   InputCamera::InputCamera(global_control_camera*, QObject*);
    // 0x0021ee78 (1020 B) _ZN11InputCamera17closeCameraDeviceEv
    //   InputCamera::closeCameraDevice();
    // 0x0021f274 (564 B) _ZN11InputCamera19getCameraCaptureFpsEv
    //   InputCamera::getCameraCaptureFps();
    // 0x0021f4a8 (672 B) _ZN11InputCamera22startCaptureImageErrorEv
    //   InputCamera::startCaptureImageError();
    // 0x0021f748 (972 B) _ZN11InputCamera20getCameraFrameFormatEv
    //   InputCamera::getCameraFrameFormat();
    // 0x0021fb14 (476 B) _ZN11InputCamera20setCameraFrameFormatEv
    //   InputCamera::setCameraFrameFormat();
    // 0x0021fcf0 (1784 B) _ZN11InputCamera21checkCameraCapabilityEv
    //   InputCamera::checkCameraCapability();
    // 0x002203e8 (2072 B) _ZN11InputCamera16openCameraDeviceEv
    //   InputCamera::openCameraDevice();
    // 0x00220c00 (1990 B) _ZN11InputCamera22detectingCameraDevicesEv
    //   InputCamera::detectingCameraDevices();
    // 0x002213c8 (908 B) _ZN11InputCamera19setCameraCaptureFpsEv
    //   InputCamera::setCameraCaptureFps();
    // 0x00221754 (1668 B) _ZN11InputCamera23stopCameraThreadAndWaitEv
    //   InputCamera::stopCameraThreadAndWait();
    // 0x00221dd8 (1308 B) _ZN11InputCameraD2Ev
    //   InputCamera::~InputCamera();
    // 0x00221dd8 (1308 B) _ZN11InputCameraD1Ev
    //   InputCamera::~InputCamera();
    // 0x002222f4 (18 B) _ZN11InputCameraD0Ev
    //   InputCamera::~InputCamera();
    // 0x00222308 (3828 B) _ZN11InputCamera16stopCaptureImageEv
    //   InputCamera::stopCaptureImage();
    // 0x002231fc (1182 B) _ZN11InputCamera10stopCameraEv
    //   InputCamera::stopCamera();
    // 0x0022369c (2006 B) _ZN11InputCamera17startCaptureImageEv
    //   InputCamera::startCaptureImage();
    // 0x00223e74 (912 B) _ZN11InputCamera31requestVideoBufferFromTheKernelEv
    //   InputCamera::requestVideoBufferFromTheKernel();
    // 0x00224204 (1924 B) _ZN11InputCamera25mapVideoBufferToUserSpaceEv
    //   InputCamera::mapVideoBufferToUserSpace();
    // 0x00224988 (2282 B) _ZN11InputCamera9runCameraEv
    //   InputCamera::runCamera();
    // 0x00271508 (2 B) _ZN11InputCamera18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   InputCamera::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0027150c (20 B) _ZNK11InputCamera10metaObjectEv
    //   InputCamera::metaObject() const;
    // 0x00271520 (44 B) _ZN11InputCamera11qt_metacastEPKc
    //   InputCamera::qt_metacast(char const*);
    // 0x0027154c (4 B) _ZN11InputCamera11qt_metacallEN11QMetaObject4CallEiPPv
    //   InputCamera::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_INPUTCAMERA_H
