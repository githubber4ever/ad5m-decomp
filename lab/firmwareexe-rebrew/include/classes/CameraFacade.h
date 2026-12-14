#ifndef REBREW_SCAFFOLD_CAMERAFACADE_H
#define REBREW_SCAFFOLD_CAMERAFACADE_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5ef0) & vtable (_ZTV @ 0x003e5f00)
class CameraFacade : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5e20, super=QObject)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_mainCameraStatus(bool)
    //   signal: sig_cameraHappendError()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002715e0: CameraFacade::metaObject() const
    // slot[ 1] @ 0x00271670: CameraFacade::qt_metacast(char const*)
    // slot[ 2] @ 0x0027169c: CameraFacade::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0023153c: CameraFacade::~CameraFacade()
    // slot[ 4] @ 0x002315a0: CameraFacade::~CameraFacade()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x00230e60 (192 B) _ZN12CameraFacadeC1Ev
    //   CameraFacade::CameraFacade();
    // 0x00230e60 (192 B) _ZN12CameraFacadeC2Ev
    //   CameraFacade::CameraFacade();
    // 0x00230f20 (48 B) _ZN12CameraFacade16emitSigOpenErrorEv
    //   CameraFacade::emitSigOpenError();
    // 0x00230f50 (12 B) _ZN12CameraFacade19clearCameraStreamerEv
    //   CameraFacade::clearCameraStreamer();
    // 0x00230f5c (30 B) _ZN12CameraFacade16setCameraRunningEb
    //   CameraFacade::setCameraRunning(bool);
    // 0x00230f7c (28 B) _ZN12CameraFacade16getCameraRunningEv
    //   CameraFacade::getCameraRunning();
    // 0x00230f98 (12 B) _ZN12CameraFacade19setRtmpStreamStatusEb
    //   CameraFacade::setRtmpStreamStatus(bool);
    // 0x00230fa4 (12 B) _ZN12CameraFacade20getCameraErrorStatusEv
    //   CameraFacade::getCameraErrorStatus();
    // 0x00230fb0 (4 B) _ZN12CameraFacade18cameraHappendErrorEv
    //   CameraFacade::cameraHappendError();
    // 0x00230fb4 (424 B) _ZN12CameraFacade18emitSigCloseCameraEv
    //   CameraFacade::emitSigCloseCamera();
    // 0x0023115c (456 B) _ZN12CameraFacade17emitSigOpenCameraEv
    //   CameraFacade::emitSigOpenCamera();
    // 0x00231324 (64 B) _ZN12CameraFacade10openCameraEv
    //   CameraFacade::openCamera();
    // 0x00231364 (472 B) _ZN12CameraFacade11closeCameraEv
    //   CameraFacade::closeCamera();
    // 0x0023153c (100 B) _ZN12CameraFacadeD1Ev
    //   CameraFacade::~CameraFacade();
    // 0x0023153c (100 B) _ZN12CameraFacadeD2Ev
    //   CameraFacade::~CameraFacade();
    // 0x002315a0 (18 B) _ZN12CameraFacadeD0Ev
    //   CameraFacade::~CameraFacade();
    // 0x002315b4 (1106 B) _ZN12CameraFacade19createSnapShotVideoE7QString
    //   CameraFacade::createSnapShotVideo(QString);
    // 0x00231a08 (1294 B) _ZN12CameraFacade22startShotPictureThreadEv
    //   CameraFacade::startShotPictureThread();
    // 0x00231f18 (1554 B) _ZN12CameraFacade13doShotPictureEv
    //   CameraFacade::doShotPicture();
    // 0x002715e0 (20 B) _ZNK12CameraFacade10metaObjectEv
    //   CameraFacade::metaObject() const;
    // 0x002715f4 (68 B) _ZN12CameraFacade18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CameraFacade::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271638 (38 B) _ZN12CameraFacade20sig_mainCameraStatusEb
    //   CameraFacade::sig_mainCameraStatus(bool);
    // 0x00271660 (16 B) _ZN12CameraFacade22sig_cameraHappendErrorEv
    //   CameraFacade::sig_cameraHappendError();
    // 0x00271670 (44 B) _ZN12CameraFacade11qt_metacastEPKc
    //   CameraFacade::qt_metacast(char const*);
    // 0x0027169c (46 B) _ZN12CameraFacade11qt_metacallEN11QMetaObject4CallEiPPv
    //   CameraFacade::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_CAMERAFACADE_H
