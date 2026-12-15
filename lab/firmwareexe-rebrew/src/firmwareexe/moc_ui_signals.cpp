// TU layout (consolidated): moc UI signal-emitter cluster -O2, bodies in
// firmwareExe VA order grouped by owning class (ShowFileList
// 0x00267c50 through CloudSliceProgressDialog 0x00272200, 68 emitters).
// STT_FILE provenance (cpp_elf_import.py tus): 33 moc units --
// moc_Wifi.cpp x7, moc_nimManager.cpp x6, moc_guiderLevelPrint.cpp
// x5, moc_machineInfo.cpp x5, moc_preBuild.cpp x4,
// moc_updateMainDialog.cpp x4, moc_showFileList.cpp x3,
// moc_printCompleteDialog.cpp x3, x2 each moc_hotPlug/
// showCameraPicture/showBigPicture/playCameraVideo/CameraFacade/
// completePrintDialog, x1 each moc_moreInfo/Serial/confirmDialog/
// networkWifi/networkHot/setTempDialog/selectFilament/language/
// setParameter/clientAPI/customTemp/scanner/GlobalDomainManager/
// extruderTypeInfo/errorDialog/guiderWifi/cancelDialog/
// cloudSliceQueueDialog/cloudSliceProgressDialog. These are the
// signal halves of those moc_<Class>.cpp units; each class's
// qt_static_metacall/qt_metacall/metaObject/qt_metacast live in
// ff_batch9_moc*.cpp / moc_metacall.cpp / moc_meta_object.cpp /
// moc_metacast.cpp and slot bodies in class TUs - not moved here.
// Per-class moc split needs `rebrew source rehome` (refuses C++
// methods; `binding rebind` refuses .cpp -- re-probed 2026-12-14,
// rebrew 6.154.0, see ff_batch9_final_o2.cpp). Default -O2 cflags
// (toml). Bodies unchanged; do not merge -O0 bodies. All class
// decls hoisted above; bodies in VA order (33 classes).
// LIBRARY attribution re-probed 2026-12-14 (AUTO_FIX, rebrew
// 6.154.0, bound -O2): match-lib --dry-run matches all 68 bound
// emitters (0 EXACT + 68 RELOC, 1470B), all first-party FUNCTION
// in toml (moc-generated FlashForge signals, not Qt LIBRARY);
// 0 new LIBRARY, 0 emitted weak helpers beyond the 68.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): 68 anchors
// strictly VA-ordered 0x00267c50..0x00272200, uniform -O2; splitting
// into 33 per-class moc_<Class>.cpp TUs still needs rehome-per-VA
// (C++-method refusal above; toml + donor moc files outside this
// lane's writable scope), so signal halves stay co-located here
// and metacall/metaObject halves stay in ff_batch9_moc*/moc_*.
// Bodies/anchors unchanged; do not merge -O0 bodies.

#include <string>
#include <pthread.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp/ff_batch9_free_funcs.cpp);
// stub fallback preserves RELOC matches under the default no-Qt cflags
// recorded in rebrew-functions.toml. Real QString is a single Data* (4B,
// ARM32), matching the stub layout; real QMetaObject is 16B (see below).
// QtGui/QWidget+QDialog are required in Qt mode: most emitters derive
// from QDialog, which QtCore alone does not declare (QObject-derived
// emitters then also fail to convert `this` to QObject* for activate).
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QMetaObject>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#define MOC_UI_SIGNALS_QT 1
#else
#define MOC_UI_SIGNALS_QT 0
// Stock QObject (Qt 4.8.6 qobject.h): polymorphic, vptr@+0x00,
// d_ptr@+0x04 (QObjectData*). Mirrors moc_metacall.cpp spine.
// Signal emitters only pass `this` to QMetaObject::activate, so
// adding the vptr/d_ptr words is codegen-neutral here.
// Stock staticMetaObject: 16B OBJECT GLOBAL .rodata (e.g.
// _ZN12ShowFileList16staticMetaObjectE, _ZN11FlashConfig16staticMetaObjectE
// @0x3dc000) = {superdata, stringdata, data, extraData} per Qt 4.8.6
// qobjectdefs.h QMetaObject::d { const QMetaObject *superdata;
// const char *stringdata; const uint *data; const void *extradata; }
// (4 words, 16B on ARM32). An empty struct (sizeof 1) misstates the
// size/type for any other TU taking its address/size; only the address
// is used here, so codegen is unchanged.
class QObject {
public:
    virtual ~QObject();
    void *d_ptr; // +0x04 QObjectData* (qobject.h)
};
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
// Stock bases per _ZTI<cls> base slot in firmwareExe .rodata (12B
// __si_class_type_info: vtable, name, base): QDialog-derived classes
// below have base _ZTI7QDialog@0x6a17f0 (e.g. ShowFileList
// _ZTI12ShowFileList@0x3d5250, MachineInfo, SetTempDialog); the rest
// base _ZTI7QObject@0x6a14d8 (Serial, HotPlug, ClientAPI,
// GlobalDomainManager, CameraFacade, NimManager, WIFINAMESPACE::Wifi).
// Mirrors ff_batch9_qwidget_thunks.cpp / moc_metacall.cpp.
// Real Qt 4.8.6 signatures are qt_metacall(QMetaObject::Call,int,void**)
// (UND _ZN7QWidget11qt_metacallEN11QMetaObject4CallEiPPv /
// _ZN7QDialog11qt_metacallEN11QMetaObject4CallEiPPv in firmwareExe
// .dynsym); the former void* spelling mangled to a phantom
// _ZN7QWidget11qt_metacallEPviPPv absent from the binary. No vtable
// is emitted from this TU (no key function defined here), so only
// the declared type changes; emitter codegen is unchanged.
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QString {
public:
    void *d;
    QString(const QString &);
    ~QString();
};
#endif
enum dev_action_t { DEV_ACTION_0 = 0 };
enum Filament_Type { FILAMENT_TYPE_0 = 0 };
enum Language_Type { LANGUAGE_TYPE_0 = 0 };

// ============================================================
// Class declarations (hoisted; bodies below in VA order grouped
// by owning class -- same layout as ff_batch7_extra.cpp /
// ff_batch9_final_o2.cpp: all decls above, only ADDRESS/SYMBOL
// bodies follow; bodies grouped by owning class below.)
// ============================================================

// --- class ShowFileList : public QDialog (moc signal emitters) ---
class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN12ShowFileList25staticMetaObjectExtraDataE @0x003d5368 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_copySuccessful();
    void sig_copyFail();
    void sig_endUncompress();
};

// --- class MoreInfo : public QDialog (moc signal emitters) ---
class MoreInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN8MoreInfo25staticMetaObjectExtraDataE @0x003d7390 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_pidComplete();
};

// --- class PreBuild : public QDialog (moc signal emitters) ---
class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN8PreBuild25staticMetaObjectExtraDataE @0x003d7a30 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_print(QString _t1, bool _t2, int _t3);
    void sig_remove(QString _t1);
    void sig_copy(QString _t1);
    void sig_endUncompress();
};

// --- class Serial : public QObject (moc signal emitters) ---
class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN6Serial25staticMetaObjectExtraDataE @0x003d7bb8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_bedMesh(QString _t1);
};

// --- class HotPlug : public QObject (moc signal emitters) ---
class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN7HotPlug25staticMetaObjectExtraDataE @0x003d83b8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
    void cameraNotifyEvent(dev_action_t _t1);
};

// --- class ConfirmDialog : public QDialog (moc signal emitters) ---
class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN13ConfirmDialog25staticMetaObjectExtraDataE @0x003d8760 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sigClose();
};

// --- class PrintCompleteDialog : public QDialog (moc signal emitters) ---
class PrintCompleteDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN19PrintCompleteDialog25staticMetaObjectExtraDataE @0x003d89d0 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_confirm();
    void sig_next();
    void sig_close();
};

// --- namespace WIFINAMESPACE (moc signal emitters) ---
namespace WIFINAMESPACE {
// --- class Wifi : public QObject (moc signal emitters) ---
class Wifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN13WIFINAMESPACE4Wifi25staticMetaObjectExtraDataE @0x3d9060 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void evt_wificonnecting(QString _t1);
    void evt_wificonnect_success(QString _t1);
    void evt_wificonnect_failed(QString _t1);
    void evt_wifidisconnect(QString _t1);
    void evt_delay_start();
    void emitScanFinished(int _t1);
    void sigWifiNoNet(bool _t1);
};
} // namespace WIFINAMESPACE

// --- class NetworkWifi : public QDialog (moc signal emitters) ---
class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN11NetworkWifi25staticMetaObjectExtraDataE @0x003d95d8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_hideOneLableDialog();
};

// --- class NetworkHot : public QDialog (moc signal emitters) ---
class NetworkHot : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN10NetworkHot25staticMetaObjectExtraDataE @0x003dac88 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void apThreadEnd();
};

// --- class SetTempDialog : public QDialog (moc signal emitters) ---
class SetTempDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN13SetTempDialog25staticMetaObjectExtraDataE @0x003db398 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_sendValue(int _t1);
};

// --- class SelectFilament : public QDialog (moc signal emitters) ---
class SelectFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN14SelectFilament25staticMetaObjectExtraDataE @0x003db730 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void confirmType(Filament_Type _t1, int _t2);
};

// --- class Language : public QDialog (moc signal emitters) ---
class Language : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN8Language25staticMetaObjectExtraDataE @0x003dc860 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void confirmLanguage(Language_Type _t1);
};

// --- class SetParameter : public QDialog (moc signal emitters) ---
class SetParameter : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN12SetParameter25staticMetaObjectExtraDataE @0x003dcab8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_sendValue(int _t1);
};

// --- class ClientAPI : public QObject (moc signal emitters) ---
class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN9ClientAPI25staticMetaObjectExtraDataE @0x003ddf20 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_bedMesh(QString _t1);
};

// --- class ShowCameraPicture : public QDialog (moc signal emitters) ---
class ShowCameraPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN17ShowCameraPicture25staticMetaObjectExtraDataE @0x003decb8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_copySuccessful();
    void sig_copyFailed();
};

// --- class ShowBigPicture : public QDialog (moc signal emitters) ---
class ShowBigPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN14ShowBigPicture25staticMetaObjectExtraDataE @0x003def60 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_copySuccessful();
    void sig_copyFailed();
};

#if MOC_UI_SIGNALS_QT
// Canonical class-owned header under real Qt 4.8.6 (same guarded
// pattern as SerialObject.h in serial_object.cpp/ff_batch11_qt_core.cpp):
// PlayCameraVideo/Ui_PlayCameraVideo layout (m_filePath +0x14 ctor
// @0x179890, ui +0x18 new(28) @0x1798ac, sizeof 0x1c, real QDialog
// ends +0x14) is defined once in include/classes/PlayCameraVideo.h;
// this TU keeps only the two signal emitters + singleton definition
// below. Emitters access no field, so codegen is unchanged (verified
// by rebrew test under bound no-Qt cflags, stub arm below).
#include "../../include/classes/PlayCameraVideo.h"
#else
// Forward-declared at global scope: stock type is ::Ui_PlayCameraVideo
// (_ZN18Ui_PlayCameraVideo7setupUiEP7QDialog @0x17c7d8; canonical
// include/classes/PlayCameraVideo.h / camera_ui.cpp). A nested
// `struct Ui_PlayCameraVideo;` inside PlayCameraVideo would name a
// distinct PlayCameraVideo::Ui_PlayCameraVideo type, incompatible
// with any ::Ui_PlayCameraVideo* assignment from the owning TU.
struct Ui_PlayCameraVideo;

// --- class PlayCameraVideo : public QDialog (moc signal emitters) ---
// Verified layout (include/classes/PlayCameraVideo.h canonical):
// real QDialog ends +0x14; ctor @0x17986c stores QString arg rep
// at [this,#20] @0x179890 as m_filePath +0x14, new(28) Ui alloc at
// [this,#24] @0x1798ac as ui* +0x18, sizeof 0x1c. Ui type is the
// stock global Ui_PlayCameraVideo (setupUi @0x17c7d8 stores
// dataWidget/playBtn/exportBtn/back/label/fileName/delectBtn at
// +0x00..+0x18; canonical in PlayCameraVideo.h, not re-spelled
// here). Stub QDialog is 0x10, so the sized pad keeps m_filePath/ui
// at +0x14/+0x18; emitters access no field, codegen-neutral.
class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN15PlayCameraVideo25staticMetaObjectExtraDataE @0x003df230 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    static PlayCameraVideo *instPlayCameraVideo;
    unsigned char qpaintdevice_vptr2[0x14 - sizeof(QDialog)];
    QString m_filePath;          // +0x14 (ctor @0x179890)
    ::Ui_PlayCameraVideo *ui;    // +0x18 (ctor @0x1798ac)
    void sig_copyFinished();
    void sig_copyFail();
};
#endif

// --- class CustomTemp : public QDialog (moc signal emitters) ---
class CustomTemp : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN10CustomTemp25staticMetaObjectExtraDataE @0x003df6d8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_sendValue(int _t1);
};

// --- class UpdateMainDialog : public QDialog (moc signal emitters) ---
class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN16UpdateMainDialog25staticMetaObjectExtraDataE @0x003dff08 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_updateProgress();
    void sig_showProgressBar();
    void sig_hideProgressBar();
    void sig_findNewFirmware();
};

// --- class Scanner : public QDialog (moc signal emitters) ---
class Scanner : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN7Scanner25staticMetaObjectExtraDataE @0x003e0310 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_showScanStr(QString _t1);
};

// --- class GuiderLevelPrint : public QDialog (moc signal emitters) ---
class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN16GuiderLevelPrint25staticMetaObjectExtraDataE @0x003e1280 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_doAutoCalibrationMesh(QString _t1);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_saveCfg();
};

// --- class MachineInfo : public QDialog (moc signal emitters) ---
class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN11MachineInfo25staticMetaObjectExtraDataE @0x003e2bf8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_copySuccessful();
    void sig_copyFailed();
    void sig_uploadSuccessful();
    void sig_uploadFailed();
    void translationLabel();
};

// --- class GlobalDomainManager : public QObject (moc signal emitters) ---
class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN19GlobalDomainManager25staticMetaObjectExtraDataE @0x003e4ec8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    // sigDomainChanged(std::string) is moc index 0, defined in ff_batch7_moc.cpp (0x00270128).
    void sigDomainChanged(std::string _t1);
    void sigAccountCleared();
};

// --- class ExtruderTypeInfo : public QDialog (moc signal emitters) ---
class ExtruderTypeInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN16ExtruderTypeInfo25staticMetaObjectExtraDataE @0x003e5208 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void confirmTypeInfo(QString _t1);
};

// --- class CameraFacade : public QObject (moc signal emitters) ---
// Verified layout (camera_ui.cpp canonical, ctor @0x230e60):
// QObject head 8B, six 24B ffsdk::Mutex slots at
// +0x08/+0x20/+0x38/+0x50/+0x68/+0x80 (only +0x68 m_runningMutex
// locks m_cameraRunning at +0x98; +0x80 guards +0x9b
// m_shotThreadStarted), m_control CameraControl* at +0x9c
// (new 200 @0x230eb4). Typed layout below mirrors camera_ui.cpp
// canonical names/offsets (emitters access no field, so spelling
// the span is codegen-neutral; former pad_08 byte span removed).
class CameraFacade : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN12CameraFacade25staticMetaObjectExtraDataE @0x003e5f38 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    // Typed six-Mutex span per camera_ui.cpp canonical CameraFacade
    // (ctor @0x230e60 Mutex ctors at +0x08/+0x20/+0x38/+0x50/+0x68/
    // +0x80; pthread_mutex_t is the 24B ARM32 storage inside
    // ffsdk::Mutex there, identical offsets/size in both stub and
    // real-Qt modes since sizeof(QObject)==8 either way).
    pthread_mutex_t m_mutex0;       // +0x08 (unnamed slot; camera_ui m_mutex0)
    pthread_mutex_t m_openMutex;    // +0x20 (24B -> +0x38)
    pthread_mutex_t m_shotMutex;    // +0x38 (doShotPicture MutexLocker @0x231f26)
    pthread_mutex_t m_mutex3;       // +0x50 (unnamed slot; camera_ui m_mutex3)
    pthread_mutex_t m_runningMutex; // +0x68 (locks m_cameraRunning)
    pthread_mutex_t m_shotThreadMutex; // +0x80 (startShotPictureThread @0x231a08)
    bool m_cameraRunning;          // +0x98 (set/getCameraRunning @0x230f5c/0x230f7c)
    unsigned char pad99[2];        // +0x99..+0x9a (camera_ui.cpp spelling)
    bool m_shotThreadStarted;      // +0x9b (ctor strb 0 @0x230eb0)
    struct CameraControl;
    CameraControl *m_control;    // +0x9c (ctor new CameraControl @0x230eba)
    void sig_mainCameraStatus(bool _t1);
    void sig_cameraHappendError();
};

// --- class CompletePrintDialog : public QDialog (moc signal emitters) ---
// Singleton _ZN19CompletePrintDialog23instCompletePrintDialogE
// @0x6a24c8 .bss (include/classes/CompletePrintDialog.h canonical);
// slots on_close_clicked/on_next_clicked bodies in printer_dialogs.cpp.
class CompletePrintDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN19CompletePrintDialog25staticMetaObjectExtraDataE @0x003e62e8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    static CompletePrintDialog *instCompletePrintDialog;
    void sig_next();
    void sig_close();
    void on_close_clicked();
    void on_next_clicked();
};
// Stock _ZN19CompletePrintDialog23instCompletePrintDialogE @0x6a24c8,
// 4B OBJECT GLOBAL sec26 (.bss, symtab-verified): zero-init singleton.
// Sole definition (cf. GuiderQrencode::instGuiderQrencode in
// ff_batch9_moc11.cpp); print_ui.cpp/printer_dialogs.cpp users resolve.
CompletePrintDialog *CompletePrintDialog::instCompletePrintDialog;

// --- class ErrorDialog : public QDialog (moc signal emitters) ---
class ErrorDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN11ErrorDialog25staticMetaObjectExtraDataE @0x003e64b8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sigClose();
};

// --- class GuiderWifi : public QDialog (moc signal emitters) ---
class GuiderWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN10GuiderWifi25staticMetaObjectExtraDataE @0x003e6a40 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_hideOneLableDialog();
};

// --- class CancelDialog : public QDialog (moc signal emitters) ---
class CancelDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN12CancelDialog25staticMetaObjectExtraDataE @0x003e7780 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_close();
};

// --- class NimManager : public QObject (moc signal emitters) ---
class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN10NimManager25staticMetaObjectExtraDataE @0x003e7990 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sigNimConnected();
    void sigNimLoginFailed();
    // sigNimRecvMsg(std::string) is moc index 2, defined in ff_batch7_moc.cpp (0x00271fb4).
    void sigLogoutPre();
    void sigLogouted();
    void sigNimDisconnected();
    void sigUpdateMsg();
};

// --- class CloudSliceQueueDialog : public QDialog (moc signal emitters) ---
class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN21CloudSliceQueueDialog25staticMetaObjectExtraDataE @0x003e7df0 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_cancelQueue();
};

// --- class CloudSliceProgressDialog : public QDialog (moc signal emitters) ---
class CloudSliceProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
#if !MOC_UI_SIGNALS_QT
    static const void *const staticMetaObjectExtraData[2]; // _ZN24CloudSliceProgressDialog25staticMetaObjectExtraDataE @0x003e7fe8 8B .rodata sec15 (SMO word3; lone void* would type it 4B)
#endif
    void sig_cancelSlice();
};


// ============================================================
// Bodies in VA order, one block per owning moc_<Class> unit
// (signal emitters only; qt_metacall/metaObject companions stay
// in ff_batch9_moc*.cpp / moc_metacall.cpp / moc_meta_object.cpp)
// ============================================================

// --- ShowFileList (moc signal emitters, 0x00267c50..0x00267c70) ---
// ADDRESS: FIRMWAREEXE 0x00267c50
// SYMBOL: _ZN12ShowFileList18sig_copySuccessfulEv
void ShowFileList::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00267c60
// SYMBOL: _ZN12ShowFileList12sig_copyFailEv
void ShowFileList::sig_copyFail()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00267c70
// SYMBOL: _ZN12ShowFileList17sig_endUncompressEv
void ShowFileList::sig_endUncompress()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// --- MoreInfo (moc signal emitters, 0x002685a4) ---
// ADDRESS: FIRMWAREEXE 0x002685a4
// SYMBOL: _ZN8MoreInfo15sig_pidCompleteEv
void MoreInfo::sig_pidComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- PreBuild (moc signal emitters, 0x00268a24..0x00268c00) ---
// ADDRESS: FIRMWAREEXE 0x00268a24
// SYMBOL: _ZN8PreBuild9sig_printE7QStringbi
void PreBuild::sig_print(QString _t1, bool _t2, int _t3)
{
    void *_a[] = { 0, static_cast<void*>(&_t1), static_cast<void*>(&_t2), static_cast<void*>(&_t3) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268bc0
// SYMBOL: _ZN8PreBuild10sig_removeE7QString
void PreBuild::sig_remove(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268be0
// SYMBOL: _ZN8PreBuild8sig_copyE7QString
void PreBuild::sig_copy(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268c00
// SYMBOL: _ZN8PreBuild17sig_endUncompressEv
void PreBuild::sig_endUncompress()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// --- Serial (moc signal emitters, 0x00268d44) ---
// ADDRESS: FIRMWAREEXE 0x00268d44
// SYMBOL: _ZN6Serial11sig_bedMeshE7QString
void Serial::sig_bedMesh(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- HotPlug (moc signal emitters, 0x0026973c..0x00269830) ---
// ADDRESS: FIRMWAREEXE 0x0026973c
// SYMBOL: _ZN7HotPlug14usbNotifyEventE7QString12dev_action_tS0_
void HotPlug::usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3)
{
    void *_a[] = { 0, static_cast<void*>(&_t1), static_cast<void*>(&_t2), static_cast<void*>(&_t3) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269830
// SYMBOL: _ZN7HotPlug17cameraNotifyEventE12dev_action_t
void HotPlug::cameraNotifyEvent(dev_action_t _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// --- ConfirmDialog (moc signal emitters, 0x00269968) ---
// ADDRESS: FIRMWAREEXE 0x00269968
// SYMBOL: _ZN13ConfirmDialog8sigCloseEv
void ConfirmDialog::sigClose()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- PrintCompleteDialog (moc signal emitters, 0x00269a38..0x00269a58) ---
// ADDRESS: FIRMWAREEXE 0x00269a38
// SYMBOL: _ZN19PrintCompleteDialog11sig_confirmEv
void PrintCompleteDialog::sig_confirm()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269a48
// SYMBOL: _ZN19PrintCompleteDialog8sig_nextEv
void PrintCompleteDialog::sig_next()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269a58
// SYMBOL: _ZN19PrintCompleteDialog9sig_closeEv
void PrintCompleteDialog::sig_close()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// --- WIFINAMESPACE::Wifi (moc signal emitters, 0x00269e88..0x00269f3c) ---
// ADDRESS: FIRMWAREEXE 0x00269e88
// SYMBOL: _ZN13WIFINAMESPACE4Wifi18evt_wificonnectingE7QString
void WIFINAMESPACE::Wifi::evt_wificonnecting(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269ea8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi23evt_wificonnect_successE7QString
void WIFINAMESPACE::Wifi::evt_wificonnect_success(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269ec8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi22evt_wificonnect_failedE7QString
void WIFINAMESPACE::Wifi::evt_wificonnect_failed(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269ee8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi18evt_wifidisconnectE7QString
void WIFINAMESPACE::Wifi::evt_wifidisconnect(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269f08
// SYMBOL: _ZN13WIFINAMESPACE4Wifi15evt_delay_startEv
void WIFINAMESPACE::Wifi::evt_delay_start()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269f18
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16emitScanFinishedEi
void WIFINAMESPACE::Wifi::emitScanFinished(int _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269f3c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi12sigWifiNoNetEb
void WIFINAMESPACE::Wifi::sigWifiNoNet(bool _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// --- NetworkWifi (moc signal emitters, 0x0026a1d4) ---
// ADDRESS: FIRMWAREEXE 0x0026a1d4
// SYMBOL: _ZN11NetworkWifi22sig_hideOneLableDialogEv
void NetworkWifi::sig_hideOneLableDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- NetworkHot (moc signal emitters, 0x0026afb8) ---
// ADDRESS: FIRMWAREEXE 0x0026afb8
// SYMBOL: _ZN10NetworkHot11apThreadEndEv
void NetworkHot::apThreadEnd()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- SetTempDialog (moc signal emitters, 0x0026b1e4) ---
// ADDRESS: FIRMWAREEXE 0x0026b1e4
// SYMBOL: _ZN13SetTempDialog13sig_sendValueEi
void SetTempDialog::sig_sendValue(int _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- SelectFilament (moc signal emitters, 0x0026b274) ---
// ADDRESS: FIRMWAREEXE 0x0026b274
// SYMBOL: _ZN14SelectFilament11confirmTypeE13Filament_Typei
void SelectFilament::confirmType(Filament_Type _t1, int _t2)
{
    void *_a[] = { 0, static_cast<void*>(&_t1), static_cast<void*>(&_t2) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- Language (moc signal emitters, 0x0026b6d0) ---
// ADDRESS: FIRMWAREEXE 0x0026b6d0
// SYMBOL: _ZN8Language15confirmLanguageE13Language_Type
void Language::confirmLanguage(Language_Type _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- SetParameter (moc signal emitters, 0x0026b7b8) ---
// ADDRESS: FIRMWAREEXE 0x0026b7b8
// SYMBOL: _ZN12SetParameter13sig_sendValueEi
void SetParameter::sig_sendValue(int _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- ClientAPI (moc signal emitters, 0x0026c1f8) ---
// ADDRESS: FIRMWAREEXE 0x0026c1f8
// SYMBOL: _ZN9ClientAPI11sig_bedMeshE7QString
void ClientAPI::sig_bedMesh(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- ShowCameraPicture (moc signal emitters, 0x0026cadc..0x0026caec) ---
// ADDRESS: FIRMWAREEXE 0x0026cadc
// SYMBOL: _ZN17ShowCameraPicture18sig_copySuccessfulEv
void ShowCameraPicture::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026caec
// SYMBOL: _ZN17ShowCameraPicture14sig_copyFailedEv
void ShowCameraPicture::sig_copyFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// --- ShowBigPicture (moc signal emitters, 0x0026cbac..0x0026cbbc) ---
// ADDRESS: FIRMWAREEXE 0x0026cbac
// SYMBOL: _ZN14ShowBigPicture18sig_copySuccessfulEv
void ShowBigPicture::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026cbbc
// SYMBOL: _ZN14ShowBigPicture14sig_copyFailedEv
void ShowBigPicture::sig_copyFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// --- PlayCameraVideo (moc signal emitters, 0x0026cc90..0x0026cca0) ---
// Stock _ZN15PlayCameraVideo19instPlayCameraVideoE @0x6a2188, 4B
// OBJECT GLOBAL DEFAULT sec26 (.bss). Declared in
// include/classes/PlayCameraVideo.h:64 and ff_batch11_mainwindow.cpp:461
// (PlayCameraVideo* in both); defined here -- the moc TU owning this
// class's signal emitters, cf. instCompletePrintDialog above,
// instGuiderQrencode (ff_batch9_moc11.cpp), instGuiderPrintState
// (moc_guider_print_state.cpp).
PlayCameraVideo *PlayCameraVideo::instPlayCameraVideo;

// ADDRESS: FIRMWAREEXE 0x0026cc90
// SYMBOL: _ZN15PlayCameraVideo16sig_copyFinishedEv
void PlayCameraVideo::sig_copyFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026cca0
// SYMBOL: _ZN15PlayCameraVideo12sig_copyFailEv
void PlayCameraVideo::sig_copyFail()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// --- CustomTemp (moc signal emitters, 0x0026cdd8) ---
// ADDRESS: FIRMWAREEXE 0x0026cdd8
// SYMBOL: _ZN10CustomTemp13sig_sendValueEi
void CustomTemp::sig_sendValue(int _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- UpdateMainDialog (moc signal emitters, 0x0026d00c..0x0026d03c) ---
// ADDRESS: FIRMWAREEXE 0x0026d00c
// SYMBOL: _ZN16UpdateMainDialog18sig_updateProgressEv
void UpdateMainDialog::sig_updateProgress()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d01c
// SYMBOL: _ZN16UpdateMainDialog19sig_showProgressBarEv
void UpdateMainDialog::sig_showProgressBar()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d02c
// SYMBOL: _ZN16UpdateMainDialog19sig_hideProgressBarEv
void UpdateMainDialog::sig_hideProgressBar()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d03c
// SYMBOL: _ZN16UpdateMainDialog19sig_findNewFirmwareEv
void UpdateMainDialog::sig_findNewFirmware()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// --- Scanner (moc signal emitters, 0x0026d1fc) ---
// ADDRESS: FIRMWAREEXE 0x0026d1fc
// SYMBOL: _ZN7Scanner15sig_showScanStrE7QString
void Scanner::sig_showScanStr(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- GuiderLevelPrint (moc signal emitters, 0x0026d6cc..0x0026d71c) ---
// ADDRESS: FIRMWAREEXE 0x0026d6cc
// SYMBOL: _ZN16GuiderLevelPrint25sig_doAutoCalibrationMeshE7QString
void GuiderLevelPrint::sig_doAutoCalibrationMesh(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026d6ec
// SYMBOL: _ZN16GuiderLevelPrint14sig_recommendXEv
void GuiderLevelPrint::sig_recommendX()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d6fc
// SYMBOL: _ZN16GuiderLevelPrint14sig_recommendYEv
void GuiderLevelPrint::sig_recommendY()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d70c
// SYMBOL: _ZN16GuiderLevelPrint17sig_shapeCompleteEv
void GuiderLevelPrint::sig_shapeComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d71c
// SYMBOL: _ZN16GuiderLevelPrint11sig_saveCfgEv
void GuiderLevelPrint::sig_saveCfg()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// --- MachineInfo (moc signal emitters, 0x0026dde0..0x0026de20) ---
// ADDRESS: FIRMWAREEXE 0x0026dde0
// SYMBOL: _ZN11MachineInfo18sig_copySuccessfulEv
void MachineInfo::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026ddf0
// SYMBOL: _ZN11MachineInfo14sig_copyFailedEv
void MachineInfo::sig_copyFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026de00
// SYMBOL: _ZN11MachineInfo20sig_uploadSuccessfulEv
void MachineInfo::sig_uploadSuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026de10
// SYMBOL: _ZN11MachineInfo16sig_uploadFailedEv
void MachineInfo::sig_uploadFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026de20
// SYMBOL: _ZN11MachineInfo16translationLabelEv
void MachineInfo::translationLabel()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// --- GlobalDomainManager (moc signal emitters, 0x00270148) ---
// ADDRESS: FIRMWAREEXE 0x00270148
// SYMBOL: _ZN19GlobalDomainManager17sigAccountClearedEv
void GlobalDomainManager::sigAccountCleared()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// --- ExtruderTypeInfo (moc signal emitters, 0x00270274) ---
// ADDRESS: FIRMWAREEXE 0x00270274
// SYMBOL: _ZN16ExtruderTypeInfo15confirmTypeInfoE7QString
void ExtruderTypeInfo::confirmTypeInfo(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// --- CameraFacade (moc signal emitters, 0x00271638..0x00271660) ---
// ADDRESS: FIRMWAREEXE 0x00271638
// SYMBOL: _ZN12CameraFacade20sig_mainCameraStatusEb
void CameraFacade::sig_mainCameraStatus(bool _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00271660
// SYMBOL: _ZN12CameraFacade22sig_cameraHappendErrorEv
void CameraFacade::sig_cameraHappendError()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// --- CompletePrintDialog (moc signal emitters, 0x00271760..0x00271770) ---
// ADDRESS: FIRMWAREEXE 0x00271760
// SYMBOL: _ZN19CompletePrintDialog8sig_nextEv
void CompletePrintDialog::sig_next()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271770
// SYMBOL: _ZN19CompletePrintDialog9sig_closeEv
void CompletePrintDialog::sig_close()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// --- ErrorDialog (moc signal emitters, 0x00271810) ---
// ADDRESS: FIRMWAREEXE 0x00271810
// SYMBOL: _ZN11ErrorDialog8sigCloseEv
void ErrorDialog::sigClose()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- GuiderWifi (moc signal emitters, 0x00271a94) ---
// ADDRESS: FIRMWAREEXE 0x00271a94
// SYMBOL: _ZN10GuiderWifi22sig_hideOneLableDialogEv
void GuiderWifi::sig_hideOneLableDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- CancelDialog (moc signal emitters, 0x00271db8) ---
// ADDRESS: FIRMWAREEXE 0x00271db8
// SYMBOL: _ZN12CancelDialog9sig_closeEv
void CancelDialog::sig_close()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- NimManager (moc signal emitters, 0x00271f94..0x00272004) ---
// ADDRESS: FIRMWAREEXE 0x00271f94
// SYMBOL: _ZN10NimManager15sigNimConnectedEv
void NimManager::sigNimConnected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271fa4
// SYMBOL: _ZN10NimManager17sigNimLoginFailedEv
void NimManager::sigNimLoginFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271fd4
// SYMBOL: _ZN10NimManager12sigLogoutPreEv
void NimManager::sigLogoutPre()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271fe4
// SYMBOL: _ZN10NimManager11sigLogoutedEv
void NimManager::sigLogouted()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271ff4
// SYMBOL: _ZN10NimManager18sigNimDisconnectedEv
void NimManager::sigNimDisconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00272004
// SYMBOL: _ZN10NimManager12sigUpdateMsgEv
void NimManager::sigUpdateMsg()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// --- CloudSliceQueueDialog (moc signal emitters, 0x00272160) ---
// ADDRESS: FIRMWAREEXE 0x00272160
// SYMBOL: _ZN21CloudSliceQueueDialog15sig_cancelQueueEv
void CloudSliceQueueDialog::sig_cancelQueue()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// --- CloudSliceProgressDialog (moc signal emitters, 0x00272200) ---
// ADDRESS: FIRMWAREEXE 0x00272200
// SYMBOL: _ZN24CloudSliceProgressDialog15sig_cancelSliceEv
void CloudSliceProgressDialog::sig_cancelSlice()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}
