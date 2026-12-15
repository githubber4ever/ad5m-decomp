#include <stdint.h>

// TU layout: metaObject() accessors in VA order (one class block
// each). Original layout is one moc_<Class>.cpp TU per class (FILE
// symbols, e.g. moc_customTemp.cpp, moc_nimManager.cpp); the matching
// qt_static_metacall dispatches live in ff_batch9_mocNN.cpp /
// ff_batch10_net_cloud2.cpp, qt_metacall in moc_metacall.cpp and
// qt_metacast in moc_metacast.cpp. Keep this TU metaObject-only (see below).
// Consolidation (done): GuiderFilament metaObject @0x0026d430 moved
// to ff_batch9_moc20.cpp (contiguous VA run 0x26d430/0x26d444/
// 0x26d488, plain -O2, STT_FILE moc_guiderFilament.cpp) via
// `rebrew source rehome`; 84 rows stay bound here. Nearest VA
// neighbours GuiderStart @0x0026d3a8 and GuiderLevelPrint
// @0x0026d4f0 flank that run but are NOT merged: readelf STT_FILE
// moc_guiderStart.cpp / moc_guiderLevelPrint.cpp separate them into
// distinct original moc TUs, and their qt_static_metacall homes
// (ff_batch9_moc07.cpp @0x0026d3bc/0x0026d3d4, ff_batch11_dialogs.cpp
// @0x0026d504) are outside this lane's writable scope — moving only
// metaObject would strand them split from their class TU. Keep here
// until those destinations are in scope for a `source rehome`.
// Consolidation (staged): DelayDialog metaObject @0x0026d320 is
// additionally staged unanchored in ff_batch9_moc06.cpp (both
// endpoints in the same lane, plain -O2; explicit
// --symbol/--va/--size test RELOC 20/20B there). The bound row
// stays here until a toml-owner rebinds; do not anchor the
// staged copy. GuiderStart/ResumeDialog metaObjects stay
// un-staged here: their other moc endpoints sit in out-of-scope
// TUs (ff_batch9_moc07.cpp / ff_batch7_moc.cpp), see
// skeletons/moc_guiderStart.cpp / moc_resumeDialog.cpp notes.
// First-party FlashForge FUNCTIONs: moc-generated metaObject()
// accessors (moc_*.cpp counts as first-party per DEPENDENCIES.md),
// not LIBRARY -- every row bound here is kind="FUNCTION" (84 RELOC).
// Qt 4.8.6 QObjectData/QMetaObject below are stub layouts only; no
// Qt template/inline weak symbol is defined in this TU. Bases
// verified against stock _ZTI (QWidget:QObject, QDialog:QWidget,
// QMainWindow:QWidget, QApplication:QObject; WIFINAMESPACE::Wifi:
// QObject via _ZTIN13WIFINAMESPACE4WifiE @0x3d9018).

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Real Qt 4.8.6 layout (qobjectdefs.h:468): nested `d` struct,
    // same offsets/size (16B) as flat spelling.
    struct {
        const QMetaObject *superdata;
        const char *stringdata;
        const uint32_t *data;
        const void *extradata;
    } d;
};
// Qt 4.8.6 QObjectData (third_party/qt/src/corelib/kernel/qobject.h):
// vptr +0x00, q_ptr +0x04, parent +0x08, children +0x0c (QList 4B),
// flags word +0x10 (isWidget/pendTimer/blockSig/...:1 bits),
// postedEvents +0x14, metaObject +0x18. Only metaObject is touched
// by these accessors; naming the prefix preserves offsets exactly.
class QObject;
struct QObjectData {
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    uint32_t flags;          // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};
class QObject {
public:
    // Stock _ZTV* slot order (e.g. _ZTV14GuiderFilament @0x3e0c00,
    // _ZTV12SerialObject @0x3d8218): metaObject, qt_metacast,
    // qt_metacall, then D1/D0 owned by the key-function TU. No
    // virtual ~QObject here (ff_batch9_moc05/ff_batch9_moc08/
    // ff_batch9_moc20 precedent): declaring it makes GCC emit local
    // dtor thunks shifting qt_static_metacall .part. splits, and
    // stock moc TUs never declare it.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    QObjectData *d_ptr;
};

// True Qt base chain per ff_batch9_qwidget_thunks.cpp (_ZTI* bases +
// staticMetaObject superdata) and moc_metacall.cpp qt_metacall hops
// (QDialog::/QWidget::/QMainWindow::/QApplication::qt_metacall):
// QWidget:QObject, QDialog:QWidget, QMainWindow:QWidget,
// QApplication:QObject. Empty intermediate bases preserve the
// QObject::d_ptr access in every metaObject() below (offset unchanged:
// vptr + d_ptr at +4, no added members). Formerly nearly every class
// here spelled QObject directly, contradicting both sources; only
// UpdateMainDialog had been corrected (mid-file chain, now removed).
class QWidget : public QObject {};
class QDialog : public QWidget {};
class QMainWindow : public QWidget {};
class QApplication : public QObject {};

// In-class metaObject() bodies only emit when instantiated; force
// emission of each in-class body below so its section exists for
// matching.
template <typename T>
struct ForceMetaObject {
    static const QMetaObject *emit(const T *self) { return self->metaObject(); }
};

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908 8B HIDDEN .rodata (SMO word3)
// ADDRESS: FIRMWAREEXE 0x002666a0
// SYMBOL: _ZNK10MainWindow10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00267974
// SYMBOL: _ZNK4Home10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00267a44
// SYMBOL: _ZNK12ShowFileList10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class Filament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00268180
// SYMBOL: _ZNK8Filament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class MoreInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00268208
// SYMBOL: _ZNK8MoreInfo10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00268a10
// SYMBOL: _ZNK8PreBuild10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class PrintList : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00268c70
// SYMBOL: _ZNK9PrintList10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00268cb4
// SYMBOL: _ZNK6Serial10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class SerialObject : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00268dbc
// SYMBOL: _ZNK12SerialObject10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00269728
// SYMBOL: _ZNK7HotPlug10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN12SelectDialog25staticMetaObjectExtraDataE @0x3d8590 8B HIDDEN .rodata (SMO word3)
// ADDRESS: FIRMWAREEXE 0x002698b0
// SYMBOL: _ZNK12SelectDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00269934
// SYMBOL: _ZNK13ConfirmDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class PrintCompleteDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002699d4
// SYMBOL: _ZNK19PrintCompleteDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class WaitMovieDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00269ac8
// SYMBOL: _ZNK15WaitMovieDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00269b0c
// SYMBOL: _ZNK14ProgressDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00269b80
// SYMBOL: _ZNK13WIFINAMESPACE4Wifi10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};
} // namespace WIFINAMESPACE

class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00269fc0
// SYMBOL: _ZNK11NetworkWifi10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class OneLableDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026a244
// SYMBOL: _ZNK14OneLableDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class NetworkEth : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026ae94
// SYMBOL: _ZNK10NetworkEth10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class NetworkHot : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026af18
// SYMBOL: _ZNK10NetworkHot10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class NetworkStatic : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b024
// SYMBOL: _ZNK13NetworkStatic10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class SetTempDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b10c
// SYMBOL: _ZNK13SetTempDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class SelectFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b260
// SYMBOL: _ZNK14SelectFilament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class LoadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b358
// SYMBOL: _ZNK12LoadFilament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class UnloadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b404
// SYMBOL: _ZNK14UnloadFilament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ClearFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b4f4
// SYMBOL: _ZNK13ClearFilament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class FlashConfig : public QWidget {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b538
// SYMBOL: _ZNK11FlashConfig10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class Language : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b5c0
// SYMBOL: _ZNK8Language10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class SetParameter : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b74c
// SYMBOL: _ZNK12SetParameter10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CloudDownLoadProgress : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026b838
// SYMBOL: _ZNK21CloudDownLoadProgress10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026c168
// SYMBOL: _ZNK9ClientAPI10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class PolarConfig : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026c344
// SYMBOL: _ZNK11PolarConfig10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ShowCameraPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026ca58
// SYMBOL: _ZNK17ShowCameraPicture10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ShowBigPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026cb50
// SYMBOL: _ZNK14ShowBigPicture10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026cc28
// SYMBOL: _ZNK15PlayCameraVideo10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CustomTemp : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026cd04
// SYMBOL: _ZNK10CustomTemp10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class WaitTempArrive : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026ce54
// SYMBOL: _ZNK14WaitTempArrive10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class UpdateFirmwareDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026cedc
// SYMBOL: _ZNK20UpdateFirmwareDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026cf64
// SYMBOL: _ZNK16UpdateMainDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ShowFirmwareLogs : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d0a0
// SYMBOL: _ZNK16ShowFirmwareLogs10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class Scanner : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d114
// SYMBOL: _ZNK7Scanner10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class WeightAdjust : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d278
// SYMBOL: _ZNK12WeightAdjust10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class DelayDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d320
// SYMBOL: _ZNK11DelayDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GuiderStart : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d3a8
// SYMBOL: _ZNK11GuiderStart10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d4f0
// SYMBOL: _ZNK16GuiderLevelPrint10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GuiderPrintState : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d788
// SYMBOL: _ZNK16GuiderPrintState10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GuiderComplete : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d80c
// SYMBOL: _ZNK14GuiderComplete10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class AutoCloseDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d880
// SYMBOL: _ZNK15AutoCloseDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class License : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d8f4
// SYMBOL: _ZNK7License10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class SetFanDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026d984
// SYMBOL: _ZNK12SetFanDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026da14
// SYMBOL: _ZNK11MachineInfo10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN14ChangeFilament25staticMetaObjectExtraDataE @0x3e2ecc 8B HIDDEN .rodata (SMO word3)
// ADDRESS: FIRMWAREEXE 0x0026de8c
// SYMBOL: _ZNK14ChangeFilament10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class MaintenanceDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026df38
// SYMBOL: _ZNK17MaintenanceDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class MakeImg : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026dfc4
// SYMBOL: _ZNK7MakeImg10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GlobalApplication : public QApplication {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026e008
// SYMBOL: _ZNK17GlobalApplication10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class LcdProtect : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026e07c
// SYMBOL: _ZNK10LcdProtect10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class QrencodeApp : public QWidget {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026e0f0
// SYMBOL: _ZNK11QrencodeApp10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026e190
// SYMBOL: _ZNK9AppClient10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class HttpCmdManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0026fecc
// SYMBOL: _ZNK14HttpCmdManager10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0027002c
// SYMBOL: _ZNK19GlobalDomainManager10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ExtruderTypeInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002701b4
// SYMBOL: _ZNK16ExtruderTypeInfo10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class NetworkMode : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002702f0
// SYMBOL: _ZNK11NetworkMode10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class InputCamera : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0027150c
// SYMBOL: _ZNK11InputCamera10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class RTMPControl : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271554
// SYMBOL: _ZNK11RTMPControl10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CameraControl : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0027159c
// SYMBOL: _ZNK13CameraControl10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CameraFacade : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002715e0
// SYMBOL: _ZNK12CameraFacade10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class TestQrencode : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002716d0
// SYMBOL: _ZNK12TestQrencode10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CompletePrintDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271714
// SYMBOL: _ZNK19CompletePrintDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ErrorDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002717dc
// SYMBOL: _ZNK11ErrorDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GuiderWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0027187c
// SYMBOL: _ZNK10GuiderWifi10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class GuiderQrencode : public QWidget {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271b00
// SYMBOL: _ZNK14GuiderQrencode10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class DrawWidget : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271b94
// SYMBOL: _ZNK10DrawWidget10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class ResumeDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271c38
// SYMBOL: _ZNK12ResumeDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class UncompressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271cb0
// SYMBOL: _ZNK16UncompressDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class UncompressPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271cf8
// SYMBOL: _ZNK15UncompressPrint10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class RecoveryProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271d40
// SYMBOL: _ZNK22RecoveryProgressDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CancelDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271d84
// SYMBOL: _ZNK12CancelDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00271e24
// SYMBOL: _ZNK10NimManager10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class WaitMovieBtn : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00272070
// SYMBOL: _ZNK12WaitMovieBtn10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class OssLogUploader : public QObject {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002720e8
// SYMBOL: _ZNK14OssLogUploader10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x0027212c
// SYMBOL: _ZNK21CloudSliceQueueDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CloudSliceProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002721cc
// SYMBOL: _ZNK24CloudSliceProgressDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CloudTaskLoadingDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x00272270
// SYMBOL: _ZNK22CloudTaskLoadingDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

class CloudDecompressingDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
// ADDRESS: FIRMWAREEXE 0x002722b8
// SYMBOL: _ZNK24CloudDecompressingDialog10metaObjectEv
    virtual const QMetaObject *metaObject() const { return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject; }
};

template struct ForceMetaObject<MainWindow>;
template struct ForceMetaObject<Home>;
template struct ForceMetaObject<ShowFileList>;
template struct ForceMetaObject<Filament>;
template struct ForceMetaObject<MoreInfo>;
template struct ForceMetaObject<PreBuild>;
template struct ForceMetaObject<PrintList>;
template struct ForceMetaObject<Serial>;
template struct ForceMetaObject<SerialObject>;
template struct ForceMetaObject<HotPlug>;
template struct ForceMetaObject<SelectDialog>;
template struct ForceMetaObject<ConfirmDialog>;
template struct ForceMetaObject<PrintCompleteDialog>;
template struct ForceMetaObject<WaitMovieDialog>;
template struct ForceMetaObject<ProgressDialog>;
template struct ForceMetaObject<WIFINAMESPACE::Wifi>;
template struct ForceMetaObject<NetworkWifi>;
template struct ForceMetaObject<OneLableDialog>;
template struct ForceMetaObject<NetworkEth>;
template struct ForceMetaObject<NetworkHot>;
template struct ForceMetaObject<NetworkStatic>;
template struct ForceMetaObject<SetTempDialog>;
template struct ForceMetaObject<SelectFilament>;
template struct ForceMetaObject<LoadFilament>;
template struct ForceMetaObject<UnloadFilament>;
template struct ForceMetaObject<ClearFilament>;
template struct ForceMetaObject<FlashConfig>;
template struct ForceMetaObject<Language>;
template struct ForceMetaObject<SetParameter>;
template struct ForceMetaObject<CloudDownLoadProgress>;
template struct ForceMetaObject<ClientAPI>;
template struct ForceMetaObject<PolarConfig>;
template struct ForceMetaObject<ShowCameraPicture>;
template struct ForceMetaObject<ShowBigPicture>;
template struct ForceMetaObject<PlayCameraVideo>;
template struct ForceMetaObject<CustomTemp>;
template struct ForceMetaObject<WaitTempArrive>;
template struct ForceMetaObject<UpdateFirmwareDialog>;
template struct ForceMetaObject<UpdateMainDialog>;
template struct ForceMetaObject<ShowFirmwareLogs>;
template struct ForceMetaObject<Scanner>;
template struct ForceMetaObject<WeightAdjust>;
template struct ForceMetaObject<DelayDialog>;
template struct ForceMetaObject<GuiderStart>;
template struct ForceMetaObject<GuiderLevelPrint>;
template struct ForceMetaObject<GuiderPrintState>;
template struct ForceMetaObject<GuiderComplete>;
template struct ForceMetaObject<AutoCloseDialog>;
template struct ForceMetaObject<License>;
template struct ForceMetaObject<SetFanDialog>;
template struct ForceMetaObject<MachineInfo>;
template struct ForceMetaObject<ChangeFilament>;
template struct ForceMetaObject<MaintenanceDialog>;
template struct ForceMetaObject<MakeImg>;
template struct ForceMetaObject<GlobalApplication>;
template struct ForceMetaObject<LcdProtect>;
template struct ForceMetaObject<QrencodeApp>;
template struct ForceMetaObject<AppClient>;
template struct ForceMetaObject<HttpCmdManager>;
template struct ForceMetaObject<GlobalDomainManager>;
template struct ForceMetaObject<ExtruderTypeInfo>;
template struct ForceMetaObject<NetworkMode>;
template struct ForceMetaObject<InputCamera>;
template struct ForceMetaObject<RTMPControl>;
template struct ForceMetaObject<CameraControl>;
template struct ForceMetaObject<CameraFacade>;
template struct ForceMetaObject<TestQrencode>;
template struct ForceMetaObject<CompletePrintDialog>;
template struct ForceMetaObject<ErrorDialog>;
template struct ForceMetaObject<GuiderWifi>;
template struct ForceMetaObject<GuiderQrencode>;
template struct ForceMetaObject<DrawWidget>;
template struct ForceMetaObject<ResumeDialog>;
template struct ForceMetaObject<UncompressDialog>;
template struct ForceMetaObject<UncompressPrint>;
template struct ForceMetaObject<RecoveryProgressDialog>;
template struct ForceMetaObject<CancelDialog>;
template struct ForceMetaObject<NimManager>;
template struct ForceMetaObject<WaitMovieBtn>;
template struct ForceMetaObject<OssLogUploader>;
template struct ForceMetaObject<CloudSliceQueueDialog>;
template struct ForceMetaObject<CloudSliceProgressDialog>;
template struct ForceMetaObject<CloudTaskLoadingDialog>;
template struct ForceMetaObject<CloudDecompressingDialog>;
