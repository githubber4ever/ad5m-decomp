#include <stdint.h>

// TU layout: metaObject() accessors in VA order (one class block
// each). Original layout is one moc_<Class>.cpp TU per class (FILE
// symbols, e.g. moc_customTemp.cpp, moc_nimManager.cpp); the matching
// qt_static_metacall dispatches live in ff_batch9_mocNN.cpp /
// ff_batch10_net_cloud2.cpp, qt_metacall in moc_metacall.cpp and
// qt_metacast in moc_metacast.cpp. Keep this TU metaObject-only.

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};
// Qt 4.8.6 QObjectData: metaObject field is the only member these
// metaObject() accessors touch; the 0x18 prefix holds the earlier
// QObjectData fields (unnamed here, offsets preserved).
struct QObjectData {
    uint8_t reserved[0x18]; // +0x00..0x17
    QMetaObject *metaObject; // +0x18
};
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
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

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002666a0
// SYMBOL: _ZNK10MainWindow10metaObjectEv
const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Home : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00267974
// SYMBOL: _ZNK4Home10metaObjectEv
const QMetaObject *Home::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00267a44
// SYMBOL: _ZNK12ShowFileList10metaObjectEv
const QMetaObject *ShowFileList::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Filament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268180
// SYMBOL: _ZNK8Filament10metaObjectEv
const QMetaObject *Filament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MoreInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268208
// SYMBOL: _ZNK8MoreInfo10metaObjectEv
const QMetaObject *MoreInfo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268a10
// SYMBOL: _ZNK8PreBuild10metaObjectEv
const QMetaObject *PreBuild::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PrintList : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268c70
// SYMBOL: _ZNK9PrintList10metaObjectEv
const QMetaObject *PrintList::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268cb4
// SYMBOL: _ZNK6Serial10metaObjectEv
const QMetaObject *Serial::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SerialObject : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268dbc
// SYMBOL: _ZNK12SerialObject10metaObjectEv
const QMetaObject *SerialObject::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269728
// SYMBOL: _ZNK7HotPlug10metaObjectEv
const QMetaObject *HotPlug::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002698b0
// SYMBOL: _ZNK12SelectDialog10metaObjectEv
const QMetaObject *SelectDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269934
// SYMBOL: _ZNK13ConfirmDialog10metaObjectEv
const QMetaObject *ConfirmDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PrintCompleteDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002699d4
// SYMBOL: _ZNK19PrintCompleteDialog10metaObjectEv
const QMetaObject *PrintCompleteDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WaitMovieDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269ac8
// SYMBOL: _ZNK15WaitMovieDialog10metaObjectEv
const QMetaObject *WaitMovieDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269b0c
// SYMBOL: _ZNK14ProgressDialog10metaObjectEv
const QMetaObject *ProgressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};
} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x00269b80
// SYMBOL: _ZNK13WIFINAMESPACE4Wifi10metaObjectEv
const QMetaObject *WIFINAMESPACE::Wifi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269fc0
// SYMBOL: _ZNK11NetworkWifi10metaObjectEv
const QMetaObject *NetworkWifi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class OneLableDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026a244
// SYMBOL: _ZNK14OneLableDialog10metaObjectEv
const QMetaObject *OneLableDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkEth : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026ae94
// SYMBOL: _ZNK10NetworkEth10metaObjectEv
const QMetaObject *NetworkEth::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkHot : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026af18
// SYMBOL: _ZNK10NetworkHot10metaObjectEv
const QMetaObject *NetworkHot::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkStatic : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b024
// SYMBOL: _ZNK13NetworkStatic10metaObjectEv
const QMetaObject *NetworkStatic::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SetTempDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b10c
// SYMBOL: _ZNK13SetTempDialog10metaObjectEv
const QMetaObject *SetTempDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SelectFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b260
// SYMBOL: _ZNK14SelectFilament10metaObjectEv
const QMetaObject *SelectFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class LoadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b358
// SYMBOL: _ZNK12LoadFilament10metaObjectEv
const QMetaObject *LoadFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UnloadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b404
// SYMBOL: _ZNK14UnloadFilament10metaObjectEv
const QMetaObject *UnloadFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ClearFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b4f4
// SYMBOL: _ZNK13ClearFilament10metaObjectEv
const QMetaObject *ClearFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class FlashConfig : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b538
// SYMBOL: _ZNK11FlashConfig10metaObjectEv
const QMetaObject *FlashConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Language : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b5c0
// SYMBOL: _ZNK8Language10metaObjectEv
const QMetaObject *Language::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SetParameter : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b74c
// SYMBOL: _ZNK12SetParameter10metaObjectEv
const QMetaObject *SetParameter::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudDownLoadProgress : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b838
// SYMBOL: _ZNK21CloudDownLoadProgress10metaObjectEv
const QMetaObject *CloudDownLoadProgress::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026c168
// SYMBOL: _ZNK9ClientAPI10metaObjectEv
const QMetaObject *ClientAPI::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PolarConfig : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026c344
// SYMBOL: _ZNK11PolarConfig10metaObjectEv
const QMetaObject *PolarConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowCameraPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026ca58
// SYMBOL: _ZNK17ShowCameraPicture10metaObjectEv
const QMetaObject *ShowCameraPicture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowBigPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cb50
// SYMBOL: _ZNK14ShowBigPicture10metaObjectEv
const QMetaObject *ShowBigPicture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cc28
// SYMBOL: _ZNK15PlayCameraVideo10metaObjectEv
const QMetaObject *PlayCameraVideo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CustomTemp : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cd04
// SYMBOL: _ZNK10CustomTemp10metaObjectEv
const QMetaObject *CustomTemp::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WaitTempArrive : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026ce54
// SYMBOL: _ZNK14WaitTempArrive10metaObjectEv
const QMetaObject *WaitTempArrive::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UpdateFirmwareDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cedc
// SYMBOL: _ZNK20UpdateFirmwareDialog10metaObjectEv
const QMetaObject *UpdateFirmwareDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cf64
// SYMBOL: _ZNK16UpdateMainDialog10metaObjectEv
const QMetaObject *UpdateMainDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowFirmwareLogs : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d0a0
// SYMBOL: _ZNK16ShowFirmwareLogs10metaObjectEv
const QMetaObject *ShowFirmwareLogs::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Scanner : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d114
// SYMBOL: _ZNK7Scanner10metaObjectEv
const QMetaObject *Scanner::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WeightAdjust : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d278
// SYMBOL: _ZNK12WeightAdjust10metaObjectEv
const QMetaObject *WeightAdjust::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class DelayDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d320
// SYMBOL: _ZNK11DelayDialog10metaObjectEv
const QMetaObject *DelayDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderStart : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d3a8
// SYMBOL: _ZNK11GuiderStart10metaObjectEv
const QMetaObject *GuiderStart::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d430
// SYMBOL: _ZNK14GuiderFilament10metaObjectEv
const QMetaObject *GuiderFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d4f0
// SYMBOL: _ZNK16GuiderLevelPrint10metaObjectEv
const QMetaObject *GuiderLevelPrint::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderPrintState : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d788
// SYMBOL: _ZNK16GuiderPrintState10metaObjectEv
const QMetaObject *GuiderPrintState::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderComplete : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d80c
// SYMBOL: _ZNK14GuiderComplete10metaObjectEv
const QMetaObject *GuiderComplete::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class AutoCloseDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d880
// SYMBOL: _ZNK15AutoCloseDialog10metaObjectEv
const QMetaObject *AutoCloseDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class License : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d8f4
// SYMBOL: _ZNK7License10metaObjectEv
const QMetaObject *License::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SetFanDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d984
// SYMBOL: _ZNK12SetFanDialog10metaObjectEv
const QMetaObject *SetFanDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026da14
// SYMBOL: _ZNK11MachineInfo10metaObjectEv
const QMetaObject *MachineInfo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026de8c
// SYMBOL: _ZNK14ChangeFilament10metaObjectEv
const QMetaObject *ChangeFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MaintenanceDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026df38
// SYMBOL: _ZNK17MaintenanceDialog10metaObjectEv
const QMetaObject *MaintenanceDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MakeImg : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026dfc4
// SYMBOL: _ZNK7MakeImg10metaObjectEv
const QMetaObject *MakeImg::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GlobalApplication : public QApplication {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e008
// SYMBOL: _ZNK17GlobalApplication10metaObjectEv
const QMetaObject *GlobalApplication::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class LcdProtect : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e07c
// SYMBOL: _ZNK10LcdProtect10metaObjectEv
const QMetaObject *LcdProtect::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class QrencodeApp : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e0f0
// SYMBOL: _ZNK11QrencodeApp10metaObjectEv
const QMetaObject *QrencodeApp::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e190
// SYMBOL: _ZNK9AppClient10metaObjectEv
const QMetaObject *AppClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class HttpCmdManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026fecc
// SYMBOL: _ZNK14HttpCmdManager10metaObjectEv
const QMetaObject *HttpCmdManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027002c
// SYMBOL: _ZNK19GlobalDomainManager10metaObjectEv
const QMetaObject *GlobalDomainManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ExtruderTypeInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002701b4
// SYMBOL: _ZNK16ExtruderTypeInfo10metaObjectEv
const QMetaObject *ExtruderTypeInfo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkMode : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002702f0
// SYMBOL: _ZNK11NetworkMode10metaObjectEv
const QMetaObject *NetworkMode::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class InputCamera : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027150c
// SYMBOL: _ZNK11InputCamera10metaObjectEv
const QMetaObject *InputCamera::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class RTMPControl : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271554
// SYMBOL: _ZNK11RTMPControl10metaObjectEv
const QMetaObject *RTMPControl::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CameraControl : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027159c
// SYMBOL: _ZNK13CameraControl10metaObjectEv
const QMetaObject *CameraControl::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CameraFacade : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002715e0
// SYMBOL: _ZNK12CameraFacade10metaObjectEv
const QMetaObject *CameraFacade::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class TestQrencode : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002716d0
// SYMBOL: _ZNK12TestQrencode10metaObjectEv
const QMetaObject *TestQrencode::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CompletePrintDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271714
// SYMBOL: _ZNK19CompletePrintDialog10metaObjectEv
const QMetaObject *CompletePrintDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ErrorDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002717dc
// SYMBOL: _ZNK11ErrorDialog10metaObjectEv
const QMetaObject *ErrorDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027187c
// SYMBOL: _ZNK10GuiderWifi10metaObjectEv
const QMetaObject *GuiderWifi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderQrencode : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271b00
// SYMBOL: _ZNK14GuiderQrencode10metaObjectEv
const QMetaObject *GuiderQrencode::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class DrawWidget : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271b94
// SYMBOL: _ZNK10DrawWidget10metaObjectEv
const QMetaObject *DrawWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ResumeDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271c38
// SYMBOL: _ZNK12ResumeDialog10metaObjectEv
const QMetaObject *ResumeDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UncompressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271cb0
// SYMBOL: _ZNK16UncompressDialog10metaObjectEv
const QMetaObject *UncompressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UncompressPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271cf8
// SYMBOL: _ZNK15UncompressPrint10metaObjectEv
const QMetaObject *UncompressPrint::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class RecoveryProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271d40
// SYMBOL: _ZNK22RecoveryProgressDialog10metaObjectEv
const QMetaObject *RecoveryProgressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CancelDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271d84
// SYMBOL: _ZNK12CancelDialog10metaObjectEv
const QMetaObject *CancelDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271e24
// SYMBOL: _ZNK10NimManager10metaObjectEv
const QMetaObject *NimManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WaitMovieBtn : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00272070
// SYMBOL: _ZNK12WaitMovieBtn10metaObjectEv
const QMetaObject *WaitMovieBtn::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class OssLogUploader : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002720e8
// SYMBOL: _ZNK14OssLogUploader10metaObjectEv
const QMetaObject *OssLogUploader::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027212c
// SYMBOL: _ZNK21CloudSliceQueueDialog10metaObjectEv
const QMetaObject *CloudSliceQueueDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudSliceProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002721cc
// SYMBOL: _ZNK24CloudSliceProgressDialog10metaObjectEv
const QMetaObject *CloudSliceProgressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudTaskLoadingDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00272270
// SYMBOL: _ZNK22CloudTaskLoadingDialog10metaObjectEv
const QMetaObject *CloudTaskLoadingDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudDecompressingDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002722b8
// SYMBOL: _ZNK24CloudDecompressingDialog10metaObjectEv
const QMetaObject *CloudDecompressingDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}
