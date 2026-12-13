#include <string.h>

class QObject {
public:
    virtual ~QObject();
    virtual void *qt_metacast(const char *_clname);
};

class QWidget : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
};

static const char qt_meta_stringdata_MainWindow[] = "MainWindow";
class MainWindow : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00267918
void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow))
        return static_cast<void*>(const_cast<MainWindow*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Home[] = "Home";
class Home : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002679ec
void *Home::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Home))
        return static_cast<void*>(const_cast<Home*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowFileList[] = "ShowFileList";
class ShowFileList : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00267c80
void *ShowFileList::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowFileList))
        return static_cast<void*>(const_cast<ShowFileList*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Settings[] = "Settings";
class Settings : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268124
void *Settings::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Settings))
        return static_cast<void*>(const_cast<Settings*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Filament[] = "Filament";
class Filament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002681b4
void *Filament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Filament))
        return static_cast<void*>(const_cast<Filament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MoreInfo[] = "MoreInfo";
class MoreInfo : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002685b4
void *MoreInfo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MoreInfo))
        return static_cast<void*>(const_cast<MoreInfo*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PreBuild[] = "PreBuild";
class PreBuild : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268c10
void *PreBuild::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PreBuild))
        return static_cast<void*>(const_cast<PreBuild*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PrintList[] = "PrintList";
class PrintList : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268c84
void *PrintList::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PrintList))
        return static_cast<void*>(const_cast<PrintList*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Serial[] = "Serial";
class Serial : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00268d64
void *Serial::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Serial))
        return static_cast<void*>(const_cast<Serial*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SerialObject[] = "SerialObject";
class SerialObject : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002696cc
void *SerialObject::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SerialObject))
        return static_cast<void*>(const_cast<SerialObject*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_HotPlug[] = "HotPlug";
class HotPlug : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269854
void *HotPlug::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_HotPlug))
        return static_cast<void*>(const_cast<HotPlug*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SelectDialog[] = "SelectDialog";
class SelectDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002698dc
void *SelectDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SelectDialog))
        return static_cast<void*>(const_cast<SelectDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ConfirmDialog[] = "ConfirmDialog";
class ConfirmDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269978
void *ConfirmDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ConfirmDialog))
        return static_cast<void*>(const_cast<ConfirmDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PrintCompleteDialog[] = "PrintCompleteDialog";
class PrintCompleteDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269a68
void *PrintCompleteDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PrintCompleteDialog))
        return static_cast<void*>(const_cast<PrintCompleteDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WaitMovieDialog[] = "WaitMovieDialog";
class WaitMovieDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269adc
void *WaitMovieDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaitMovieDialog))
        return static_cast<void*>(const_cast<WaitMovieDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ProgressDialog[] = "ProgressDialog";
class ProgressDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00269b2c
void *ProgressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ProgressDialog))
        return static_cast<void*>(const_cast<ProgressDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WIFINAMESPACE_Wifi[] = "WIFINAMESPACE::Wifi";
namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};
} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x00269f64
void *WIFINAMESPACE::Wifi::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WIFINAMESPACE_Wifi))
        return static_cast<void*>(const_cast<WIFINAMESPACE::Wifi*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkWifi[] = "NetworkWifi";
class NetworkWifi : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026a1e4
void *NetworkWifi::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkWifi))
        return static_cast<void*>(const_cast<NetworkWifi*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_OneLableDialog[] = "OneLableDialog";
class OneLableDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026a258
void *OneLableDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_OneLableDialog))
        return static_cast<void*>(const_cast<OneLableDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Keyboard[] = "Keyboard";
class Keyboard : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026a450
void *Keyboard::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Keyboard))
        return static_cast<void*>(const_cast<Keyboard*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkEth[] = "NetworkEth";
class NetworkEth : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026aec0
void *NetworkEth::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkEth))
        return static_cast<void*>(const_cast<NetworkEth*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkHot[] = "NetworkHot";
class NetworkHot : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026afc8
void *NetworkHot::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkHot))
        return static_cast<void*>(const_cast<NetworkHot*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkStatic[] = "NetworkStatic";
class NetworkStatic : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b0b0
void *NetworkStatic::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkStatic))
        return static_cast<void*>(const_cast<NetworkStatic*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SetTempDialog[] = "SetTempDialog";
class SetTempDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b208
void *SetTempDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SetTempDialog))
        return static_cast<void*>(const_cast<SetTempDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SelectFilament[] = "SelectFilament";
class SelectFilament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b300
void *SelectFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SelectFilament))
        return static_cast<void*>(const_cast<SelectFilament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_LoadFilament[] = "LoadFilament";
class LoadFilament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b3a8
void *LoadFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_LoadFilament))
        return static_cast<void*>(const_cast<LoadFilament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UnloadFilament[] = "UnloadFilament";
class UnloadFilament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b498
void *UnloadFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UnloadFilament))
        return static_cast<void*>(const_cast<UnloadFilament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ClearFilament[] = "ClearFilament";
class ClearFilament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b508
void *ClearFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ClearFilament))
        return static_cast<void*>(const_cast<ClearFilament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_FlashConfig[] = "FlashConfig";
class FlashConfig : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b56c
void *FlashConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_FlashConfig))
        return static_cast<void*>(const_cast<FlashConfig*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Language[] = "Language";
class Language : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b6f4
void *Language::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Language))
        return static_cast<void*>(const_cast<Language*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SetParameter[] = "SetParameter";
class SetParameter : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b7dc
void *SetParameter::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SetParameter))
        return static_cast<void*>(const_cast<SetParameter*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudDownLoadProgress[] = "CloudDownLoadProgress";
class CloudDownLoadProgress : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026b868
void *CloudDownLoadProgress::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudDownLoadProgress))
        return static_cast<void*>(const_cast<CloudDownLoadProgress*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Print[] = "Print";
class Print : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026c10c
void *Print::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Print))
        return static_cast<void*>(const_cast<Print*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ClientAPI[] = "ClientAPI";
class ClientAPI : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026c218
void *ClientAPI::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ClientAPI))
        return static_cast<void*>(const_cast<ClientAPI*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PolarConfig[] = "PolarConfig";
class PolarConfig : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026c3e0
void *PolarConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PolarConfig))
        return static_cast<void*>(const_cast<PolarConfig*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowCameraPicture[] = "ShowCameraPicture";
class ShowCameraPicture : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cafc
void *ShowCameraPicture::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowCameraPicture))
        return static_cast<void*>(const_cast<ShowCameraPicture*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowBigPicture[] = "ShowBigPicture";
class ShowBigPicture : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cbcc
void *ShowBigPicture::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowBigPicture))
        return static_cast<void*>(const_cast<ShowBigPicture*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_PlayCameraVideo[] = "PlayCameraVideo";
class PlayCameraVideo : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026ccb0
void *PlayCameraVideo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PlayCameraVideo))
        return static_cast<void*>(const_cast<PlayCameraVideo*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CustomTemp[] = "CustomTemp";
class CustomTemp : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cdfc
void *CustomTemp::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CustomTemp))
        return static_cast<void*>(const_cast<CustomTemp*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WaitTempArrive[] = "WaitTempArrive";
class WaitTempArrive : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026ce88
void *WaitTempArrive::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaitTempArrive))
        return static_cast<void*>(const_cast<WaitTempArrive*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UpdateFirmwareDialog[] = "UpdateFirmwareDialog";
class UpdateFirmwareDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026cf10
void *UpdateFirmwareDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UpdateFirmwareDialog))
        return static_cast<void*>(const_cast<UpdateFirmwareDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UpdateMainDialog[] = "UpdateMainDialog";
class UpdateMainDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d04c
void *UpdateMainDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UpdateMainDialog))
        return static_cast<void*>(const_cast<UpdateMainDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ShowFirmwareLogs[] = "ShowFirmwareLogs";
class ShowFirmwareLogs : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d0c0
void *ShowFirmwareLogs::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ShowFirmwareLogs))
        return static_cast<void*>(const_cast<ShowFirmwareLogs*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_Scanner[] = "Scanner";
class Scanner : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d21c
void *Scanner::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Scanner))
        return static_cast<void*>(const_cast<Scanner*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WeightAdjust[] = "WeightAdjust";
class WeightAdjust : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d2cc
void *WeightAdjust::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WeightAdjust))
        return static_cast<void*>(const_cast<WeightAdjust*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_DelayDialog[] = "DelayDialog";
class DelayDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d354
void *DelayDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_DelayDialog))
        return static_cast<void*>(const_cast<DelayDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderStart[] = "GuiderStart";
class GuiderStart : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d3dc
void *GuiderStart::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderStart))
        return static_cast<void*>(const_cast<GuiderStart*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderFilament[] = "GuiderFilament";
class GuiderFilament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d498
void *GuiderFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderFilament))
        return static_cast<void*>(const_cast<GuiderFilament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderLevelPrint[] = "GuiderLevelPrint";
class GuiderLevelPrint : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d72c
void *GuiderLevelPrint::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderLevelPrint))
        return static_cast<void*>(const_cast<GuiderLevelPrint*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderPrintState[] = "GuiderPrintState";
class GuiderPrintState : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d7b4
void *GuiderPrintState::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderPrintState))
        return static_cast<void*>(const_cast<GuiderPrintState*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderComplete[] = "GuiderComplete";
class GuiderComplete : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d82c
void *GuiderComplete::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderComplete))
        return static_cast<void*>(const_cast<GuiderComplete*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_AutoCloseDialog[] = "AutoCloseDialog";
class AutoCloseDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d8a0
void *AutoCloseDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_AutoCloseDialog))
        return static_cast<void*>(const_cast<AutoCloseDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_License[] = "License";
class License : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d930
void *License::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_License))
        return static_cast<void*>(const_cast<License*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_SetFanDialog[] = "SetFanDialog";
class SetFanDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026d9c0
void *SetFanDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SetFanDialog))
        return static_cast<void*>(const_cast<SetFanDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MachineInfo[] = "MachineInfo";
class MachineInfo : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026de30
void *MachineInfo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MachineInfo))
        return static_cast<void*>(const_cast<MachineInfo*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ChangeFilament[] = "ChangeFilament";
class ChangeFilament : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026dedc
void *ChangeFilament::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ChangeFilament))
        return static_cast<void*>(const_cast<ChangeFilament*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MaintenanceDialog[] = "MaintenanceDialog";
class MaintenanceDialog : public QDialog {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026df6c
void *MaintenanceDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MaintenanceDialog))
        return static_cast<void*>(const_cast<MaintenanceDialog*>(this));
    return QDialog::qt_metacast(_clname);
}

static const char qt_meta_stringdata_MakeImg[] = "MakeImg";
class MakeImg : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026dfd8
void *MakeImg::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MakeImg))
        return static_cast<void*>(const_cast<MakeImg*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GlobalApplication[] = "GlobalApplication";
class GlobalApplication : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026e028
void *GlobalApplication::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GlobalApplication))
        return static_cast<void*>(const_cast<GlobalApplication*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_LcdProtect[] = "LcdProtect";
class LcdProtect : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026e09c
void *LcdProtect::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_LcdProtect))
        return static_cast<void*>(const_cast<LcdProtect*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_QrencodeApp[] = "QrencodeApp";
class QrencodeApp : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026e134
void *QrencodeApp::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_QrencodeApp))
        return static_cast<void*>(const_cast<QrencodeApp*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_AppClient[] = "AppClient";
class AppClient : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026fe70
void *AppClient::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_AppClient))
        return static_cast<void*>(const_cast<AppClient*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_HttpCmdManager[] = "HttpCmdManager";
class HttpCmdManager : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x0026ffd4
void *HttpCmdManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_HttpCmdManager))
        return static_cast<void*>(const_cast<HttpCmdManager*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GlobalDomainManager[] = "GlobalDomainManager";
class GlobalDomainManager : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00270158
void *GlobalDomainManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GlobalDomainManager))
        return static_cast<void*>(const_cast<GlobalDomainManager*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ExtruderTypeInfo[] = "ExtruderTypeInfo";
class ExtruderTypeInfo : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00270294
void *ExtruderTypeInfo::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ExtruderTypeInfo))
        return static_cast<void*>(const_cast<ExtruderTypeInfo*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NetworkMode[] = "NetworkMode";
class NetworkMode : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00270324
void *NetworkMode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NetworkMode))
        return static_cast<void*>(const_cast<NetworkMode*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_InputCamera[] = "InputCamera";
class InputCamera : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271520
void *InputCamera::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_InputCamera))
        return static_cast<void*>(const_cast<InputCamera*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_RTMPControl[] = "RTMPControl";
class RTMPControl : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271568
void *RTMPControl::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RTMPControl))
        return static_cast<void*>(const_cast<RTMPControl*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CameraControl[] = "CameraControl";
class CameraControl : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002715b0
void *CameraControl::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CameraControl))
        return static_cast<void*>(const_cast<CameraControl*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CameraFacade[] = "CameraFacade";
class CameraFacade : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271670
void *CameraFacade::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CameraFacade))
        return static_cast<void*>(const_cast<CameraFacade*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_TestQrencode[] = "TestQrencode";
class TestQrencode : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002716e4
void *TestQrencode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_TestQrencode))
        return static_cast<void*>(const_cast<TestQrencode*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CompletePrintDialog[] = "CompletePrintDialog";
class CompletePrintDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271780
void *CompletePrintDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CompletePrintDialog))
        return static_cast<void*>(const_cast<CompletePrintDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ErrorDialog[] = "ErrorDialog";
class ErrorDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271820
void *ErrorDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ErrorDialog))
        return static_cast<void*>(const_cast<ErrorDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderWifi[] = "GuiderWifi";
class GuiderWifi : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271aa4
void *GuiderWifi::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderWifi))
        return static_cast<void*>(const_cast<GuiderWifi*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_GuiderQrencode[] = "GuiderQrencode";
class GuiderQrencode : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271b40
void *GuiderQrencode::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_GuiderQrencode))
        return static_cast<void*>(const_cast<GuiderQrencode*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_DrawWidget[] = "DrawWidget";
class DrawWidget : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271be4
void *DrawWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_DrawWidget))
        return static_cast<void*>(const_cast<DrawWidget*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_ResumeDialog[] = "ResumeDialog";
class ResumeDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271c58
void *ResumeDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ResumeDialog))
        return static_cast<void*>(const_cast<ResumeDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UncompressDialog[] = "UncompressDialog";
class UncompressDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271cc4
void *UncompressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UncompressDialog))
        return static_cast<void*>(const_cast<UncompressDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_UncompressPrint[] = "UncompressPrint";
class UncompressPrint : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271d0c
void *UncompressPrint::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_UncompressPrint))
        return static_cast<void*>(const_cast<UncompressPrint*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_RecoveryProgressDialog[] = "RecoveryProgressDialog";
class RecoveryProgressDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271d54
void *RecoveryProgressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RecoveryProgressDialog))
        return static_cast<void*>(const_cast<RecoveryProgressDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CancelDialog[] = "CancelDialog";
class CancelDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00271dc8
void *CancelDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CancelDialog))
        return static_cast<void*>(const_cast<CancelDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_NimManager[] = "NimManager";
class NimManager : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272014
void *NimManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NimManager))
        return static_cast<void*>(const_cast<NimManager*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_WaitMovieBtn[] = "WaitMovieBtn";
class WaitMovieBtn : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272090
void *WaitMovieBtn::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaitMovieBtn))
        return static_cast<void*>(const_cast<WaitMovieBtn*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_OssLogUploader[] = "OssLogUploader";
class OssLogUploader : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002720fc
void *OssLogUploader::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_OssLogUploader))
        return static_cast<void*>(const_cast<OssLogUploader*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudSliceQueueDialog[] = "CloudSliceQueueDialog";
class CloudSliceQueueDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272170
void *CloudSliceQueueDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudSliceQueueDialog))
        return static_cast<void*>(const_cast<CloudSliceQueueDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudSliceProgressDialog[] = "CloudSliceProgressDialog";
class CloudSliceProgressDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272210
void *CloudSliceProgressDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudSliceProgressDialog))
        return static_cast<void*>(const_cast<CloudSliceProgressDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudTaskLoadingDialog[] = "CloudTaskLoadingDialog";
class CloudTaskLoadingDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x00272284
void *CloudTaskLoadingDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudTaskLoadingDialog))
        return static_cast<void*>(const_cast<CloudTaskLoadingDialog*>(this));
    return QObject::qt_metacast(_clname);
}

static const char qt_meta_stringdata_CloudDecompressingDialog[] = "CloudDecompressingDialog";
class CloudDecompressingDialog : public QObject {
public:
    virtual void *qt_metacast(const char *_clname);
};

// ADDRESS: FIRMWAREEXE 0x002722cc
void *CloudDecompressingDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_CloudDecompressingDialog))
        return static_cast<void*>(const_cast<CloudDecompressingDialog*>(this));
    return QObject::qt_metacast(_clname);
}
