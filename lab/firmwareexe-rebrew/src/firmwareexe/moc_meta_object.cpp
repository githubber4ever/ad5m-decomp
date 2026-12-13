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
struct QObjectData {
    uint8_t pad[0x18];
    QMetaObject *metaObject;
};
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    QObjectData *d_ptr;
};

class MainWindow : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002666a0
const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Home : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00267974
const QMetaObject *Home::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowFileList : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00267a44
const QMetaObject *ShowFileList::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Filament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268180
const QMetaObject *Filament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MoreInfo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268208
const QMetaObject *MoreInfo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PreBuild : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00268a10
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
const QMetaObject *HotPlug::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SelectDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002698b0
const QMetaObject *SelectDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ConfirmDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269934
const QMetaObject *ConfirmDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PrintCompleteDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002699d4
const QMetaObject *PrintCompleteDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WaitMovieDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269ac8
const QMetaObject *WaitMovieDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ProgressDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269b0c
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
const QMetaObject *WIFINAMESPACE::Wifi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkWifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00269fc0
const QMetaObject *NetworkWifi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class OneLableDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026a244
const QMetaObject *OneLableDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkEth : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026ae94
const QMetaObject *NetworkEth::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkHot : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026af18
const QMetaObject *NetworkHot::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkStatic : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b024
const QMetaObject *NetworkStatic::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SetTempDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b10c
const QMetaObject *SetTempDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SelectFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b260
const QMetaObject *SelectFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class LoadFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b358
const QMetaObject *LoadFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UnloadFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b404
const QMetaObject *UnloadFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ClearFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b4f4
const QMetaObject *ClearFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class FlashConfig : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b538
const QMetaObject *FlashConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Language : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b5c0
const QMetaObject *Language::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SetParameter : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b74c
const QMetaObject *SetParameter::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudDownLoadProgress : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026b838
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
const QMetaObject *ClientAPI::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PolarConfig : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026c344
const QMetaObject *PolarConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowCameraPicture : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026ca58
const QMetaObject *ShowCameraPicture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowBigPicture : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cb50
const QMetaObject *ShowBigPicture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class PlayCameraVideo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cc28
const QMetaObject *PlayCameraVideo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CustomTemp : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cd04
const QMetaObject *CustomTemp::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WaitTempArrive : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026ce54
const QMetaObject *WaitTempArrive::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UpdateFirmwareDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cedc
const QMetaObject *UpdateFirmwareDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UpdateMainDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026cf64
const QMetaObject *UpdateMainDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ShowFirmwareLogs : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d0a0
const QMetaObject *ShowFirmwareLogs::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class Scanner : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d114
const QMetaObject *Scanner::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WeightAdjust : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d278
const QMetaObject *WeightAdjust::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class DelayDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d320
const QMetaObject *DelayDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderStart : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d3a8
const QMetaObject *GuiderStart::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d430
const QMetaObject *GuiderFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderLevelPrint : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d4f0
const QMetaObject *GuiderLevelPrint::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderPrintState : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d788
const QMetaObject *GuiderPrintState::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderComplete : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d80c
const QMetaObject *GuiderComplete::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class AutoCloseDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d880
const QMetaObject *AutoCloseDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class License : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d8f4
const QMetaObject *License::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class SetFanDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026d984
const QMetaObject *SetFanDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MachineInfo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026da14
const QMetaObject *MachineInfo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ChangeFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026de8c
const QMetaObject *ChangeFilament::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MaintenanceDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026df38
const QMetaObject *MaintenanceDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class MakeImg : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026dfc4
const QMetaObject *MakeImg::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GlobalApplication : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e008
const QMetaObject *GlobalApplication::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class LcdProtect : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e07c
const QMetaObject *LcdProtect::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class QrencodeApp : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0026e0f0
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
const QMetaObject *GlobalDomainManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ExtruderTypeInfo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002701b4
const QMetaObject *ExtruderTypeInfo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class NetworkMode : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002702f0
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
const QMetaObject *CameraFacade::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class TestQrencode : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002716d0
const QMetaObject *TestQrencode::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CompletePrintDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271714
const QMetaObject *CompletePrintDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ErrorDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002717dc
const QMetaObject *ErrorDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderWifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027187c
const QMetaObject *GuiderWifi::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class GuiderQrencode : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271b00
const QMetaObject *GuiderQrencode::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class DrawWidget : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271b94
const QMetaObject *DrawWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class ResumeDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271c38
const QMetaObject *ResumeDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UncompressDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271cb0
const QMetaObject *UncompressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class UncompressPrint : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271cf8
const QMetaObject *UncompressPrint::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class RecoveryProgressDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271d40
const QMetaObject *RecoveryProgressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CancelDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00271d84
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
const QMetaObject *NimManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class WaitMovieBtn : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00272070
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
const QMetaObject *OssLogUploader::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudSliceQueueDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x0027212c
const QMetaObject *CloudSliceQueueDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudSliceProgressDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002721cc
const QMetaObject *CloudSliceProgressDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudTaskLoadingDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x00272270
const QMetaObject *CloudTaskLoadingDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

class CloudDecompressingDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
};

// ADDRESS: FIRMWAREEXE 0x002722b8
const QMetaObject *CloudDecompressingDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}
