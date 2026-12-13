class QObject {};
struct QMetaObject {
    static void activate(QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QString {
public:
    void *d;
    QString(const QString &);
    ~QString();
};
enum dev_action_t { DEV_ACTION_0 = 0 };
enum Filament_Type { FILAMENT_TYPE_0 = 0 };
enum Language_Type { LANGUAGE_TYPE_0 = 0 };

class ShowFileList : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_copySuccessful();
    void sig_copyFail();
    void sig_endUncompress();
};

// ADDRESS: FIRMWAREEXE 0x00267c50
void ShowFileList::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00267c60
void ShowFileList::sig_copyFail()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00267c70
void ShowFileList::sig_endUncompress()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

class MoreInfo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_pidComplete();
};

// ADDRESS: FIRMWAREEXE 0x002685a4
void MoreInfo::sig_pidComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class PreBuild : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_print(QString _t1, bool _t2, int _t3);
    void sig_remove(QString _t1);
    void sig_copy(QString _t1);
    void sig_endUncompress();
};

// ADDRESS: FIRMWAREEXE 0x00268a24
void PreBuild::sig_print(QString _t1, bool _t2, int _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268bc0
void PreBuild::sig_remove(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268be0
void PreBuild::sig_copy(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x00268c00
void PreBuild::sig_endUncompress()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_bedMesh(QString _t1);
};

// ADDRESS: FIRMWAREEXE 0x00268d44
void Serial::sig_bedMesh(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
    void cameraNotifyEvent(dev_action_t _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026973c
void HotPlug::usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269830
void HotPlug::cameraNotifyEvent(dev_action_t _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

class ConfirmDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigClose();
};

// ADDRESS: FIRMWAREEXE 0x00269968
void ConfirmDialog::sigClose()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class PrintCompleteDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_confirm();
    void sig_next();
    void sig_close();
};

// ADDRESS: FIRMWAREEXE 0x00269a38
void PrintCompleteDialog::sig_confirm()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269a48
void PrintCompleteDialog::sig_next()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269a58
void PrintCompleteDialog::sig_close()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void evt_wificonnecting(QString _t1);
    void evt_wificonnect_success(QString _t1);
    void evt_wificonnect_failed(QString _t1);
    void evt_wifidisconnect(QString _t1);
    void evt_delay_start();
    void emitScanFinished(int _t1);
    void sigWifiNoNet(bool _t1);
};
} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x00269e88
void WIFINAMESPACE::Wifi::evt_wificonnecting(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269ea8
void WIFINAMESPACE::Wifi::evt_wificonnect_success(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269ec8
void WIFINAMESPACE::Wifi::evt_wificonnect_failed(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269ee8
void WIFINAMESPACE::Wifi::evt_wifidisconnect(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269f08
void WIFINAMESPACE::Wifi::evt_delay_start()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00269f18
void WIFINAMESPACE::Wifi::emitScanFinished(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269f3c
void WIFINAMESPACE::Wifi::sigWifiNoNet(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

class NetworkWifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_hideOneLableDialog();
};

// ADDRESS: FIRMWAREEXE 0x0026a1d4
void NetworkWifi::sig_hideOneLableDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class NetworkHot : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void apThreadEnd();
};

// ADDRESS: FIRMWAREEXE 0x0026afb8
void NetworkHot::apThreadEnd()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class SetTempDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_sendValue(int _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026b1e4
void SetTempDialog::sig_sendValue(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class SelectFilament : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void confirmType(Filament_Type _t1, int _t2);
};

// ADDRESS: FIRMWAREEXE 0x0026b274
void SelectFilament::confirmType(Filament_Type _t1, int _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class Language : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void confirmLanguage(Language_Type _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026b6d0
void Language::confirmLanguage(Language_Type _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class SetParameter : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_sendValue(int _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026b7b8
void SetParameter::sig_sendValue(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_bedMesh(QString _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026c1f8
void ClientAPI::sig_bedMesh(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class ShowCameraPicture : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_copySuccessful();
    void sig_copyFailed();
};

// ADDRESS: FIRMWAREEXE 0x0026cadc
void ShowCameraPicture::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026caec
void ShowCameraPicture::sig_copyFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

class ShowBigPicture : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_copySuccessful();
    void sig_copyFailed();
};

// ADDRESS: FIRMWAREEXE 0x0026cbac
void ShowBigPicture::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026cbbc
void ShowBigPicture::sig_copyFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

class PlayCameraVideo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_copyFinished();
    void sig_copyFail();
};

// ADDRESS: FIRMWAREEXE 0x0026cc90
void PlayCameraVideo::sig_copyFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026cca0
void PlayCameraVideo::sig_copyFail()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

class CustomTemp : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_sendValue(int _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026cdd8
void CustomTemp::sig_sendValue(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class UpdateMainDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_updateProgress();
    void sig_showProgressBar();
    void sig_hideProgressBar();
    void sig_findNewFirmware();
};

// ADDRESS: FIRMWAREEXE 0x0026d00c
void UpdateMainDialog::sig_updateProgress()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d01c
void UpdateMainDialog::sig_showProgressBar()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d02c
void UpdateMainDialog::sig_hideProgressBar()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d03c
void UpdateMainDialog::sig_findNewFirmware()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

class Scanner : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_showScanStr(QString _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026d1fc
void Scanner::sig_showScanStr(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class GuiderLevelPrint : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_doAutoCalibrationMesh(QString _t1);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_saveCfg();
};

// ADDRESS: FIRMWAREEXE 0x0026d6cc
void GuiderLevelPrint::sig_doAutoCalibrationMesh(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026d6ec
void GuiderLevelPrint::sig_recommendX()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d6fc
void GuiderLevelPrint::sig_recommendY()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d70c
void GuiderLevelPrint::sig_shapeComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026d71c
void GuiderLevelPrint::sig_saveCfg()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

class MachineInfo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_copySuccessful();
    void sig_copyFailed();
    void sig_uploadSuccessful();
    void sig_uploadFailed();
    void translationLabel();
};

// ADDRESS: FIRMWAREEXE 0x0026dde0
void MachineInfo::sig_copySuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026ddf0
void MachineInfo::sig_copyFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026de00
void MachineInfo::sig_uploadSuccessful()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026de10
void MachineInfo::sig_uploadFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026de20
void MachineInfo::translationLabel()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigAccountCleared();
};

// ADDRESS: FIRMWAREEXE 0x00270148
void GlobalDomainManager::sigAccountCleared()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

class ExtruderTypeInfo : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void confirmTypeInfo(QString _t1);
};

// ADDRESS: FIRMWAREEXE 0x00270274
void ExtruderTypeInfo::confirmTypeInfo(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class CameraFacade : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_mainCameraStatus(bool _t1);
    void sig_cameraHappendError();
};

// ADDRESS: FIRMWAREEXE 0x00271638
void CameraFacade::sig_mainCameraStatus(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x00271660
void CameraFacade::sig_cameraHappendError()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

class CompletePrintDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_next();
    void sig_close();
};

// ADDRESS: FIRMWAREEXE 0x00271760
void CompletePrintDialog::sig_next()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271770
void CompletePrintDialog::sig_close()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

class ErrorDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigClose();
};

// ADDRESS: FIRMWAREEXE 0x00271810
void ErrorDialog::sigClose()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class GuiderWifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_hideOneLableDialog();
};

// ADDRESS: FIRMWAREEXE 0x00271a94
void GuiderWifi::sig_hideOneLableDialog()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class CancelDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_close();
};

// ADDRESS: FIRMWAREEXE 0x00271db8
void CancelDialog::sig_close()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigNimConnected();
    void sigNimLoginFailed();
    void sigLogoutPre();
    void sigLogouted();
    void sigNimDisconnected();
    void sigUpdateMsg();
};

// ADDRESS: FIRMWAREEXE 0x00271f94
void NimManager::sigNimConnected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271fa4
void NimManager::sigNimLoginFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271fd4
void NimManager::sigLogoutPre()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271fe4
void NimManager::sigLogouted()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x00271ff4
void NimManager::sigNimDisconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00272004
void NimManager::sigUpdateMsg()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

class CloudSliceQueueDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_cancelQueue();
};

// ADDRESS: FIRMWAREEXE 0x00272160
void CloudSliceQueueDialog::sig_cancelQueue()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

class CloudSliceProgressDialog : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sig_cancelSlice();
};

// ADDRESS: FIRMWAREEXE 0x00272200
void CloudSliceProgressDialog::sig_cancelSlice()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}
