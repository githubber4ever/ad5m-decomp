#ifndef REBREW_SCAFFOLD_CAMERACONTROL_H
#define REBREW_SCAFFOLD_CAMERACONTROL_H

#include <QtCore/QObject>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5dd4) & vtable (_ZTV @ 0x003e5de0)
class CameraControl : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5d68, super=QObject)
    // .symtab: staticMetaObject @0x3e5d68 16B .rodata sec15 (super _ZN7QObject16staticMetaObjectE @0x6a14b8 .bss sec26); qt_meta_stringdata_CameraControl @0x3e5d78 15B, qt_meta_data_CameraControl @0x3e5d88 60B (0 methods); no inst* singleton in .symtab.
    static const QMetaObject staticMetaObject;
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0027159c: CameraControl::metaObject() const
    // slot[ 1] @ 0x002715b0: CameraControl::qt_metacast(char const*)
    // slot[ 2] @ 0x002715dc: CameraControl::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0022fcc0: CameraControl::~CameraControl()
    // slot[ 4] @ 0x0022fe94: CameraControl::~CameraControl()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x0022f720 (30 B) _ZN13CameraControl18stopShotnapPictureEb
    //   CameraControl::stopShotnapPicture(bool);
    // 0x0022f740 (28 B) _ZN13CameraControl21getStopShotnapPictureEv
    //   CameraControl::getStopShotnapPicture();
    // 0x0022f75c (12 B) _ZN13CameraControl19getCameraOpenStatusEv
    //   CameraControl::getCameraOpenStatus();
    // 0x0022f768 (12 B) _ZN13CameraControl20getCameraErrorStatusEv
    //   CameraControl::getCameraErrorStatus();
    // 0x0022f774 (20 B) _ZN13CameraControl14setSnapshotDirERKSs
    //   CameraControl::setSnapshotDir(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0022f788 (20 B) _ZN13CameraControl19setSnapShotFileNameERKSs
    //   CameraControl::setSnapShotFileName(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0022f79c (20 B) _ZN13CameraControl23getSnapShotFilePathNameERSs
    //   CameraControl::getSnapShotFilePathName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x0022f7b0 (20 B) _ZN13CameraControl24setCameraCaptureWaitTimeEi
    //   CameraControl::setCameraCaptureWaitTime(int);
    // 0x0022f7c4 (414 B) _ZN13CameraControl19clearCameraStreamerEv
    //   CameraControl::clearCameraStreamer();
    // 0x0022f964 (432 B) _ZN13CameraControl26destroyInputAndOutputClassEv
    //   CameraControl::destroyInputAndOutputClass();
    // 0x0022fb14 (428 B) _ZN13CameraControl11closeCameraEv
    //   CameraControl::closeCamera();
    // 0x0022fcc0 (468 B) _ZN13CameraControlD1Ev
    //   CameraControl::~CameraControl();
    // 0x0022fcc0 (468 B) _ZN13CameraControlD2Ev
    //   CameraControl::~CameraControl();
    // 0x0022fe94 (18 B) _ZN13CameraControlD0Ev
    //   CameraControl::~CameraControl();
    // 0x0022fea8 (540 B) _ZN13CameraControl19setRtmpStreamStatusEb
    //   CameraControl::setRtmpStreamStatus(bool);
    // 0x002300c4 (496 B) _ZN13CameraControl25createInputAndOutputClassEv
    //   CameraControl::createInputAndOutputClass();
    // 0x002302b4 (588 B) _ZN13CameraControl16suspendForEncodeEb
    //   CameraControl::suspendForEncode(bool);
    // 0x00230500 (664 B) _ZN13CameraControlC2Ev
    //   CameraControl::CameraControl();
    // 0x00230500 (664 B) _ZN13CameraControlC1Ev
    //   CameraControl::CameraControl();
    // 0x00230798 (972 B) _ZN13CameraControl10openCameraEv
    //   CameraControl::openCamera();
    // 0x00230b64 (692 B) _ZN13CameraControl18syncCreateSnapShotEv
    //   CameraControl::syncCreateSnapShot();
    // 0x00271598 (2 B) _ZN13CameraControl18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CameraControl::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0027159c (20 B) _ZNK13CameraControl10metaObjectEv
    //   CameraControl::metaObject() const;
    // 0x002715b0 (44 B) _ZN13CameraControl11qt_metacastEPKc
    //   CameraControl::qt_metacast(char const*);
    // 0x002715dc (4 B) _ZN13CameraControl11qt_metacallEN11QMetaObject4CallEiPPv
    //   CameraControl::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_CAMERACONTROL_H
