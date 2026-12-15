#ifndef REBREW_SCAFFOLD_CAMERACONTROL_H
#define REBREW_SCAFFOLD_CAMERACONTROL_H

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <stdint.h>
#include <string>

namespace ffsdk {
// Canonical 24B Mutex (ffsdk.cpp: pthread_mutex_t member; size 24B
// on arm32, ctor/dtor calls @0x278e00/@0x278e1c verified in
// CameraControl ctor @0x230500/D1 @0x22fcc0 below). Defined here
// (not merely forward-declared) so CameraControl can spell
// m_stopMutex by value; includers defining _ZN5ffsdk5Mutex* bodies
// must not include this header (see ffsdk.cpp own spelling).
class Mutex {
public:
    uint8_t m_mutex[24]; // +0x00 pthread_mutex_t storage (24B arm32)
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk
class InputCamera;
class OutputHttp;

// TU provenance (lane-17 consolidation, re-verified 2026-12-15):
// class TU CameraControl.cpp (10/20 matched per tu-coverage.txt) --
// small accessors/setters +
// clearCameraStreamer/closeCamera/setRtmpStreamStatus bodies in
// camera_ui.cpp (those three toml RELOC rows carry no file= bind,
// bodies anchored there); destroyInputAndOutputClass @0x22f964,
// D1 @0x22fcc0, createInputAndOutputClass @0x2300c4,
// suspendForEncode @0x2302b4, ctor @0x230500, openCamera
// @0x230798, syncCreateSnapShot @0x230b64 have no toml row (see
// skeletons/CameraControl.cpp). Moc TU moc_CameraControl.cpp
// (4/4): qt_static_metacall @0x271598 (ff_batch7_moc.cpp),
// metaObject @0x27159c (moc_meta_object.cpp), qt_metacast
// @0x2715b0 (moc_metacast.cpp), qt_metacall @0x2715dc
// (moc_metacall.cpp) -- keep separate from this class TU.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5dd4) & vtable (_ZTV @ 0x003e5de0)
class CameraControl : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5d68, super=QObject)
    // .symtab: staticMetaObject @0x3e5d68 16B .rodata sec15 (super _ZN7QObject16staticMetaObjectE @0x6a14b8 .bss sec26); qt_meta_stringdata_CameraControl @0x3e5d78 15B, qt_meta_data_CameraControl @0x3e5d88 60B (0 methods); no inst* singleton in .symtab.
    static const QMetaObject staticMetaObject;
    // _ZN13CameraControl25staticMetaObjectExtraDataE @0x3e5e18 8B HIDDEN .rodata (SMO word3 extradata={0,qt_static_metacall@0x271599 Thumb}; Qt 4.8.6 moc extra-data block, paired with SMO @0x3e5d68 16B).
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
public:
    // Canonical tail (camera_ui.cpp, RELOC-verified there; real Qt
    // QObject head 8B): m_reservedHead keeps m_inputCamera at
    // +0x88, sizeof 0xc8 (ff_batch9_final_o2.cpp
    // pad[0xc8-sizeof(QObject)]).
    // m_mtx1 @+0x90 / m_mtx2 @+0xb0 are 24B ffsdk::Mutex slots:
    // ctor @0x230500 calls Mutex::Mutex @0x278e00 on &this+0x90
    // (@0x230534) and &this+0xb0 (@0x230554); D1 @0x22fcc0 calls
    // Mutex::~Mutex @0x278e1c on +0xb0 (@0x22fdbc) then +0x90
    // (@0x22fde4), reverse order. +0xa8 shared_null word between
    // them (ctor str @0x230538, D1 ldr @0x22fdc4) is a Qt4 QString
    // (4B Data* head, _ZN7QString11shared_nullE @0x6a1598) slot;
    // m_stopSnapshot @+0xac is locked via m_stopMutex in
    // camera_ui.cpp stop/getStop bodies. +0x08 slot: ctor stores
    // QString::shared_null at +0x08 (@0x230518) and D1 @0x22fcc0
    // runs the full QString dtor inlined on this+0x08 (refcount
    // ldrex/strex on [this+8] @0x22fdec..22fe02, then the Mutex
    // dtors on +0xb0/+0x90 above), so it is typed QString below.
    // No recovered body names any +0x0c..+0x87 interior slot
    // beyond this head (openCamera/syncCreateSnapShot touch only
    // +0x88/+0x8c/+0xac/+0xb0), so that span stays reserved
    // storage, not a guessed member.
    QString m_headText;         // +0x08 (4B QString head; ctor @0x230518, D1 @0x22fdec)
    uint8_t m_reservedHead[0x88 - sizeof(QObject) - sizeof(QString)]; // +0x0c..+0x87 (unaccessed gap)
    InputCamera *m_inputCamera; // +0x88 (ctor str @0x23064e)
    OutputHttp *m_outputHttp;   // +0x8c (ctor str @0x230656; closeCamera ldr @0x22fc0c)
    ffsdk::Mutex m_mtx1;        // +0x90 (24B -> +0xa8; ctor/D1 above)
    QString m_stopText;         // +0xa8 (4B QString head; ctor @0x230538, D1 @0x22fdc4)
    bool m_stopSnapshot;        // +0xac (ctor strb @0x2306c8)
    uint8_t m_reserved_ad[3];   // +0xad..+0xaf (alignment before m_stopMutex)
    ffsdk::Mutex m_stopMutex;   // +0xb0 (24B -> +0xc8; camera_ui.cpp lock/unlock)
    CameraControl();
    ~CameraControl();
    void suspendForEncode(bool suspend);
    void createInputAndOutputClass();
    void destroyInputAndOutputClass();
    // Seven setters/open/close return int (canonical camera_ui.cpp
    // spellings, RELOC-verified there): bodies end `movs r0,#0`
    // (e.g. setSnapshotDir @0x22f774, setSnapShotFileName
    // @0x22f788, getSnapShotFilePathName @0x22f79c) and
    // CameraFacade::openCamera @0x231324 consumes openCamera's
    // return (`ret = m_control->openCamera(); if (ret < 0)`).
    // Return type is not mangled (non-template members), so this
    // corrects the header without changing any symbol.
    int openCamera();
    int closeCamera();
    void clearCameraStreamer();
    void syncCreateSnapShot();
    int setRtmpStreamStatus(bool status);
    void stopShotnapPicture(bool stop);
    bool getStopShotnapPicture();
    bool getCameraOpenStatus();
    bool getCameraErrorStatus();
    int setSnapshotDir(const std::string &dir);
    int setSnapShotFileName(const std::string &name);
    int getSnapShotFilePathName(std::string &path);
    int setCameraCaptureWaitTime(int waitTime);
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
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
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char cameracontrol_assert_qobject_end[(sizeof(QObject) == 0x08) ? 1 : -1];
typedef char cameracontrol_assert_mutex[(sizeof(ffsdk::Mutex) == 0x18) ? 1 : -1];
typedef char cameracontrol_assert_qstring[(sizeof(QString) == 0x04) ? 1 : -1];
typedef char cameracontrol_assert_input[( __builtin_offsetof(CameraControl, m_inputCamera) == 0x88) ? 1 : -1];
typedef char cameracontrol_assert_output[( __builtin_offsetof(CameraControl, m_outputHttp) == 0x8c) ? 1 : -1];
typedef char cameracontrol_assert_mtx1[( __builtin_offsetof(CameraControl, m_mtx1) == 0x90) ? 1 : -1];
typedef char cameracontrol_assert_stoptext[( __builtin_offsetof(CameraControl, m_stopText) == 0xa8) ? 1 : -1];
typedef char cameracontrol_assert_headtext[( __builtin_offsetof(CameraControl, m_headText) == 0x08) ? 1 : -1];
typedef char cameracontrol_assert_stopflag[( __builtin_offsetof(CameraControl, m_stopSnapshot) == 0xac) ? 1 : -1];
typedef char cameracontrol_assert_stopmutex[( __builtin_offsetof(CameraControl, m_stopMutex) == 0xb0) ? 1 : -1];
typedef char cameracontrol_assert_size[(sizeof(CameraControl) == 0xc8) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_CAMERACONTROL_H
