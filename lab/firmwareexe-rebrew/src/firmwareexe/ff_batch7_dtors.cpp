// First-party FlashForge deleting destructors (D0Ev)

extern void dtor_cleanup(void *);

class MqttManager {
public:
    virtual ~MqttManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0003e474
MqttManager::~MqttManager() 
{
    dtor_cleanup(this);
}

class MainWindow {
public:
    virtual ~MainWindow() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00049130
MainWindow::~MainWindow() 
{
    dtor_cleanup(this);
}

class Home {
public:
    virtual ~Home() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0006248c
Home::~Home() 
{
    dtor_cleanup(this);
}

class ShowFileList {
public:
    virtual ~ShowFileList() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00068aec
ShowFileList::~ShowFileList() 
{
    dtor_cleanup(this);
}

class Settings {
public:
    virtual ~Settings() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0007d430
Settings::~Settings() 
{
    dtor_cleanup(this);
}

class Filament {
public:
    virtual ~Filament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0008b63c
Filament::~Filament() 
{
    dtor_cleanup(this);
}

class MoreInfo {
public:
    virtual ~MoreInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00092538
MoreInfo::~MoreInfo() 
{
    dtor_cleanup(this);
}

class PreBuild {
public:
    virtual ~PreBuild() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0009ba40
PreBuild::~PreBuild() 
{
    dtor_cleanup(this);
}

class PrintList {
public:
    virtual ~PrintList() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000aa7ec
PrintList::~PrintList() 
{
    dtor_cleanup(this);
}

class Serial {
public:
    virtual ~Serial() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000b31d4
Serial::~Serial() 
{
    dtor_cleanup(this);
}

class SerialObject {
public:
    virtual ~SerialObject() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000b8b60
SerialObject::~SerialObject() 
{
    dtor_cleanup(this);
}

class HotPlug {
public:
    virtual ~HotPlug() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000cd4a8
HotPlug::~HotPlug() 
{
    dtor_cleanup(this);
}

class SelectDialog {
public:
    virtual ~SelectDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000cf330
SelectDialog::~SelectDialog() 
{
    dtor_cleanup(this);
}

class ConfirmDialog {
public:
    virtual ~ConfirmDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d0690
ConfirmDialog::~ConfirmDialog() 
{
    dtor_cleanup(this);
}

class PrintCompleteDialog {
public:
    virtual ~PrintCompleteDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d1668
PrintCompleteDialog::~PrintCompleteDialog() 
{
    dtor_cleanup(this);
}

class WaitMovieDialog {
public:
    virtual ~WaitMovieDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d2304
WaitMovieDialog::~WaitMovieDialog() 
{
    dtor_cleanup(this);
}

class ProgressDialog {
public:
    virtual ~ProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d2e44
ProgressDialog::~ProgressDialog() 
{
    dtor_cleanup(this);
}

class NetworkWifi {
public:
    virtual ~NetworkWifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e1bc8
NetworkWifi::~NetworkWifi() 
{
    dtor_cleanup(this);
}

class OneLableDialog {
public:
    virtual ~OneLableDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e4ab0
OneLableDialog::~OneLableDialog() 
{
    dtor_cleanup(this);
}

class Keyboard {
public:
    virtual ~Keyboard() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e5a4c
Keyboard::~Keyboard() 
{
    dtor_cleanup(this);
}

class ServerListener {
public:
    virtual ~ServerListener() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000ffc48
ServerListener::~ServerListener() 
{
    dtor_cleanup(this);
}

class FlashClient {
public:
    virtual ~FlashClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00103a48
FlashClient::~FlashClient() 
{
    dtor_cleanup(this);
}

class NetworkEth {
public:
    virtual ~NetworkEth() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0010bf90
NetworkEth::~NetworkEth() 
{
    dtor_cleanup(this);
}

class NetworkHot {
public:
    virtual ~NetworkHot() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0010e8b8
NetworkHot::~NetworkHot() 
{
    dtor_cleanup(this);
}

class NetworkStatic {
public:
    virtual ~NetworkStatic() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001128fc
NetworkStatic::~NetworkStatic() 
{
    dtor_cleanup(this);
}

class SetTempDialog {
public:
    virtual ~SetTempDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001178dc
SetTempDialog::~SetTempDialog() 
{
    dtor_cleanup(this);
}

class SelectFilament {
public:
    virtual ~SelectFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00119890
SelectFilament::~SelectFilament() 
{
    dtor_cleanup(this);
}

class LoadFilament {
public:
    virtual ~LoadFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0011bb4c
LoadFilament::~LoadFilament() 
{
    dtor_cleanup(this);
}

class UnloadFilament {
public:
    virtual ~UnloadFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0011fa14
UnloadFilament::~UnloadFilament() 
{
    dtor_cleanup(this);
}

class ClearFilament {
public:
    virtual ~ClearFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00121ac4
ClearFilament::~ClearFilament() 
{
    dtor_cleanup(this);
}

class FlashConfig {
public:
    virtual ~FlashConfig() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0012257c
FlashConfig::~FlashConfig() 
{
    dtor_cleanup(this);
}

class Language {
public:
    virtual ~Language() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00127138
Language::~Language() 
{
    dtor_cleanup(this);
}

class SetParameter {
public:
    virtual ~SetParameter() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00128580
SetParameter::~SetParameter() 
{
    dtor_cleanup(this);
}

class CloudDownLoadProgress {
public:
    virtual ~CloudDownLoadProgress() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0012e314
CloudDownLoadProgress::~CloudDownLoadProgress() 
{
    dtor_cleanup(this);
}

class Print {
public:
    virtual ~Print() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001335a0
Print::~Print() 
{
    dtor_cleanup(this);
}

class ClientAPI {
public:
    virtual ~ClientAPI() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00150980
ClientAPI::~ClientAPI() 
{
    dtor_cleanup(this);
}

class UpdateManager {
public:
    virtual ~UpdateManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00155a74
UpdateManager::~UpdateManager() 
{
    dtor_cleanup(this);
}

class PolarConfig {
public:
    virtual ~PolarConfig() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0015cc20
PolarConfig::~PolarConfig() 
{
    dtor_cleanup(this);
}

class PolarClient {
public:
    virtual ~PolarClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0015fbf0
PolarClient::~PolarClient() 
{
    dtor_cleanup(this);
}

class ShowCameraPicture {
public:
    virtual ~ShowCameraPicture() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0016d7c4
ShowCameraPicture::~ShowCameraPicture() 
{
    dtor_cleanup(this);
}

class ShowBigPicture {
public:
    virtual ~ShowBigPicture() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001766a0
ShowBigPicture::~ShowBigPicture() 
{
    dtor_cleanup(this);
}

class PlayCameraVideo {
public:
    virtual ~PlayCameraVideo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00178a24
PlayCameraVideo::~PlayCameraVideo() 
{
    dtor_cleanup(this);
}

class CustomTemp {
public:
    virtual ~CustomTemp() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0017db0c
CustomTemp::~CustomTemp() 
{
    dtor_cleanup(this);
}

class WaitTempArrive {
public:
    virtual ~WaitTempArrive() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0017fbcc
WaitTempArrive::~WaitTempArrive() 
{
    dtor_cleanup(this);
}

class UpdateFirmwareDialog {
public:
    virtual ~UpdateFirmwareDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018077c
UpdateFirmwareDialog::~UpdateFirmwareDialog() 
{
    dtor_cleanup(this);
}

class UpdateMainDialog {
public:
    virtual ~UpdateMainDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001826c4
UpdateMainDialog::~UpdateMainDialog() 
{
    dtor_cleanup(this);
}

class ShowFirmwareLogs {
public:
    virtual ~ShowFirmwareLogs() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00184d70
ShowFirmwareLogs::~ShowFirmwareLogs() 
{
    dtor_cleanup(this);
}

class Scanner {
public:
    virtual ~Scanner() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001862a8
Scanner::~Scanner() 
{
    dtor_cleanup(this);
}

class WeightAdjust {
public:
    virtual ~WeightAdjust() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018a77c
WeightAdjust::~WeightAdjust() 
{
    dtor_cleanup(this);
}

class DelayDialog {
public:
    virtual ~DelayDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018bcc4
DelayDialog::~DelayDialog() 
{
    dtor_cleanup(this);
}

class GuiderStart {
public:
    virtual ~GuiderStart() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018c7b0
GuiderStart::~GuiderStart() 
{
    dtor_cleanup(this);
}

class GuiderFilament {
public:
    virtual ~GuiderFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018dea0
GuiderFilament::~GuiderFilament() 
{
    dtor_cleanup(this);
}

class GuiderLevelPrint {
public:
    virtual ~GuiderLevelPrint() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00191e3c
GuiderLevelPrint::~GuiderLevelPrint() 
{
    dtor_cleanup(this);
}

class GuiderPrintState {
public:
    virtual ~GuiderPrintState() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00197554
GuiderPrintState::~GuiderPrintState() 
{
    dtor_cleanup(this);
}

class GuiderComplete {
public:
    virtual ~GuiderComplete() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001982a8
GuiderComplete::~GuiderComplete() 
{
    dtor_cleanup(this);
}

class AutoCloseDialog {
public:
    virtual ~AutoCloseDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00198c38
AutoCloseDialog::~AutoCloseDialog() 
{
    dtor_cleanup(this);
}

class License {
public:
    virtual ~License() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001993fc
License::~License() 
{
    dtor_cleanup(this);
}

class SetFanDialog {
public:
    virtual ~SetFanDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0019a994
SetFanDialog::~SetFanDialog() 
{
    dtor_cleanup(this);
}

class MachineInfo {
public:
    virtual ~MachineInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a1098
MachineInfo::~MachineInfo() 
{
    dtor_cleanup(this);
}

class ChangeFilament {
public:
    virtual ~ChangeFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a6c98
ChangeFilament::~ChangeFilament() 
{
    dtor_cleanup(this);
}

class MaintenanceDialog {
public:
    virtual ~MaintenanceDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a8088
MaintenanceDialog::~MaintenanceDialog() 
{
    dtor_cleanup(this);
}

class MakeImg {
public:
    virtual ~MakeImg() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a8aa4
MakeImg::~MakeImg() 
{
    dtor_cleanup(this);
}

class LcdProtect {
public:
    virtual ~LcdProtect() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001aa0b8
LcdProtect::~LcdProtect() 
{
    dtor_cleanup(this);
}

class QrencodeApp {
public:
    virtual ~QrencodeApp() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001ab090
QrencodeApp::~QrencodeApp() 
{
    dtor_cleanup(this);
}

class AppClient {
public:
    virtual ~AppClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001b66a4
AppClient::~AppClient() 
{
    dtor_cleanup(this);
}

class HttpCmdManager {
public:
    virtual ~HttpCmdManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001d7d14
HttpCmdManager::~HttpCmdManager() 
{
    dtor_cleanup(this);
}

class GlobalDomainManager {
public:
    virtual ~GlobalDomainManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001dfe20
GlobalDomainManager::~GlobalDomainManager() 
{
    dtor_cleanup(this);
}

class ExtruderTypeInfo {
public:
    virtual ~ExtruderTypeInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e5b00
ExtruderTypeInfo::~ExtruderTypeInfo() 
{
    dtor_cleanup(this);
}

class NetworkMode {
public:
    virtual ~NetworkMode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e6a58
NetworkMode::~NetworkMode() 
{
    dtor_cleanup(this);
}

class OrcaServer {
public:
    virtual ~OrcaServer() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e8c74
OrcaServer::~OrcaServer() 
{
    dtor_cleanup(this);
}

class InputCamera {
public:
    virtual ~InputCamera() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002222f4
InputCamera::~InputCamera() 
{
    dtor_cleanup(this);
}

class RTMPControl {
public:
    virtual ~RTMPControl() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00227c04
RTMPControl::~RTMPControl() 
{
    dtor_cleanup(this);
}

class CameraControl {
public:
    virtual ~CameraControl() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0022fe94
CameraControl::~CameraControl() 
{
    dtor_cleanup(this);
}

class CameraFacade {
public:
    virtual ~CameraFacade() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002315a0
CameraFacade::~CameraFacade() 
{
    dtor_cleanup(this);
}

class TestQrencode {
public:
    virtual ~TestQrencode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002348a4
TestQrencode::~TestQrencode() 
{
    dtor_cleanup(this);
}

class CompletePrintDialog {
public:
    virtual ~CompletePrintDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00235688
CompletePrintDialog::~CompletePrintDialog() 
{
    dtor_cleanup(this);
}

class ErrorDialog {
public:
    virtual ~ErrorDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00236890
ErrorDialog::~ErrorDialog() 
{
    dtor_cleanup(this);
}

class GuiderWifi {
public:
    virtual ~GuiderWifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00238fec
GuiderWifi::~GuiderWifi() 
{
    dtor_cleanup(this);
}

class GuiderQrencode {
public:
    virtual ~GuiderQrencode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0023f6b0
GuiderQrencode::~GuiderQrencode() 
{
    dtor_cleanup(this);
}

class DrawWidget {
public:
    virtual ~DrawWidget() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002449d8
DrawWidget::~DrawWidget() 
{
    dtor_cleanup(this);
}

class ResumeDialog {
public:
    virtual ~ResumeDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00247b28
ResumeDialog::~ResumeDialog() 
{
    dtor_cleanup(this);
}

class UncompressDialog {
public:
    virtual ~UncompressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00251fcc
UncompressDialog::~UncompressDialog() 
{
    dtor_cleanup(this);
}

class UncompressPrint {
public:
    virtual ~UncompressPrint() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002528f0
UncompressPrint::~UncompressPrint() 
{
    dtor_cleanup(this);
}

class RecoveryProgressDialog {
public:
    virtual ~RecoveryProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00253424
RecoveryProgressDialog::~RecoveryProgressDialog() 
{
    dtor_cleanup(this);
}

class CancelDialog {
public:
    virtual ~CancelDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00253fa0
CancelDialog::~CancelDialog() 
{
    dtor_cleanup(this);
}

class NimManager {
public:
    virtual ~NimManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002556d0
NimManager::~NimManager() 
{
    dtor_cleanup(this);
}

class WaitMovieBtn {
public:
    virtual ~WaitMovieBtn() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0025c978
WaitMovieBtn::~WaitMovieBtn() 
{
    dtor_cleanup(this);
}

class CloudSliceQueueDialog {
public:
    virtual ~CloudSliceQueueDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00263e98
CloudSliceQueueDialog::~CloudSliceQueueDialog() 
{
    dtor_cleanup(this);
}

class CloudSliceProgressDialog {
public:
    virtual ~CloudSliceProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00264c0c
CloudSliceProgressDialog::~CloudSliceProgressDialog() 
{
    dtor_cleanup(this);
}

class CloudTaskLoadingDialog {
public:
    virtual ~CloudTaskLoadingDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00265624
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() 
{
    dtor_cleanup(this);
}

class CloudDecompressingDialog {
public:
    virtual ~CloudDecompressingDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00265f0c
CloudDecompressingDialog::~CloudDecompressingDialog() 
{
    dtor_cleanup(this);
}

namespace WIFINAMESPACE {
class Wifi {
public:
    virtual ~Wifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d3d88
Wifi::~Wifi() 
{
    dtor_cleanup(this);
}
}
