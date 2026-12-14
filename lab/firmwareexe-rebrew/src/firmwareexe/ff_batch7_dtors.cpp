// First-party FlashForge deleting destructors (D0Ev)
//
// Each class below is intentionally a dtor-only stub: only the D0Ev symbol
// is recovered in this TU, so no data members or base classes are declared
// (adding a QObject/QDialog base would append vtable slots and change the
// D0 codegen). Canonical layouts live in the TUs that recover ctors/bodies
// (e.g. Serial/QtLog in ff_batch10_serial_qtlog.cpp, Keyboard in
// keyboard_ui.cpp); keep these stubs in sync by class name only.
// TU boundary (consolidation review): single dtor-only TU, 92 rows -O2
// (rebrew-functions.toml verification cflags; no top-level cflags),
// bodies in strict stock VA order 0x0003e474..0x00265f0c, one stub
// class per D0Ev. Already the consolidated home for this cluster:
// do not split per-class (each D0Ev is a 1-symbol stub) and do not
// merge -O0 ffsdk TUs here.

extern void dtor_cleanup(void *);

class MqttManager {
public:
    virtual ~MqttManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0003e474
// SYMBOL: _ZN11MqttManagerD0Ev
MqttManager::~MqttManager()
{
    dtor_cleanup(this);
}

class MainWindow {
public:
    virtual ~MainWindow() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00049130
// SYMBOL: _ZN10MainWindowD0Ev
MainWindow::~MainWindow()
{
    dtor_cleanup(this);
}

class Home {
public:
    virtual ~Home() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0006248c
// SYMBOL: _ZN4HomeD0Ev
Home::~Home()
{
    dtor_cleanup(this);
}

class ShowFileList {
public:
    virtual ~ShowFileList() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00068aec
// SYMBOL: _ZN12ShowFileListD0Ev
ShowFileList::~ShowFileList()
{
    dtor_cleanup(this);
}

class Settings {
public:
    virtual ~Settings() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0007d430
// SYMBOL: _ZN8SettingsD0Ev
Settings::~Settings()
{
    dtor_cleanup(this);
}

class Filament {
public:
    virtual ~Filament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0008b63c
// SYMBOL: _ZN8FilamentD0Ev
Filament::~Filament()
{
    dtor_cleanup(this);
}

class MoreInfo {
public:
    virtual ~MoreInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00092538
// SYMBOL: _ZN8MoreInfoD0Ev
MoreInfo::~MoreInfo()
{
    dtor_cleanup(this);
}

class PreBuild {
public:
    virtual ~PreBuild() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0009ba40
// SYMBOL: _ZN8PreBuildD0Ev
PreBuild::~PreBuild()
{
    dtor_cleanup(this);
}

class PrintList {
public:
    virtual ~PrintList() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000aa7ec
// SYMBOL: _ZN9PrintListD0Ev
PrintList::~PrintList()
{
    dtor_cleanup(this);
}

class Serial {
public:
    virtual ~Serial() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000b31d4
// SYMBOL: _ZN6SerialD0Ev
Serial::~Serial()
{
    dtor_cleanup(this);
}

class SerialObject {
public:
    virtual ~SerialObject() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000b8b60
// SYMBOL: _ZN12SerialObjectD0Ev
SerialObject::~SerialObject()
{
    dtor_cleanup(this);
}

class HotPlug {
public:
    virtual ~HotPlug() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000cd4a8
// SYMBOL: _ZN7HotPlugD0Ev
HotPlug::~HotPlug()
{
    dtor_cleanup(this);
}

class SelectDialog {
public:
    virtual ~SelectDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000cf330
// SYMBOL: _ZN12SelectDialogD0Ev
SelectDialog::~SelectDialog()
{
    dtor_cleanup(this);
}

class ConfirmDialog {
public:
    virtual ~ConfirmDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d0690
// SYMBOL: _ZN13ConfirmDialogD0Ev
ConfirmDialog::~ConfirmDialog()
{
    dtor_cleanup(this);
}

class PrintCompleteDialog {
public:
    virtual ~PrintCompleteDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d1668
// SYMBOL: _ZN19PrintCompleteDialogD0Ev
PrintCompleteDialog::~PrintCompleteDialog()
{
    dtor_cleanup(this);
}

class WaitMovieDialog {
public:
    virtual ~WaitMovieDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d2304
// SYMBOL: _ZN15WaitMovieDialogD0Ev
WaitMovieDialog::~WaitMovieDialog()
{
    dtor_cleanup(this);
}

class ProgressDialog {
public:
    virtual ~ProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d2e44
// SYMBOL: _ZN14ProgressDialogD0Ev
ProgressDialog::~ProgressDialog()
{
    dtor_cleanup(this);
}

namespace WIFINAMESPACE {
class Wifi {
public:
    virtual ~Wifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d3d88
// SYMBOL: _ZN13WIFINAMESPACE4WifiD0Ev
WIFINAMESPACE::Wifi::~Wifi()
{
    dtor_cleanup(this);
}
}

class NetworkWifi {
public:
    virtual ~NetworkWifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e1bc8
// SYMBOL: _ZN11NetworkWifiD0Ev
NetworkWifi::~NetworkWifi()
{
    dtor_cleanup(this);
}

class OneLableDialog {
public:
    virtual ~OneLableDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e4ab0
// SYMBOL: _ZN14OneLableDialogD0Ev
OneLableDialog::~OneLableDialog()
{
    dtor_cleanup(this);
}

class Keyboard {
public:
    virtual ~Keyboard() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e5a4c
// SYMBOL: _ZN8KeyboardD0Ev
Keyboard::~Keyboard()
{
    dtor_cleanup(this);
}

class ServerListener {
public:
    virtual ~ServerListener() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000ffc48
// SYMBOL: _ZN14ServerListenerD0Ev
ServerListener::~ServerListener()
{
    dtor_cleanup(this);
}

class FlashClient {
public:
    virtual ~FlashClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00103a48
// SYMBOL: _ZN11FlashClientD0Ev
FlashClient::~FlashClient()
{
    dtor_cleanup(this);
}

class NetworkEth {
public:
    virtual ~NetworkEth() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0010bf90
// SYMBOL: _ZN10NetworkEthD0Ev
NetworkEth::~NetworkEth()
{
    dtor_cleanup(this);
}

class NetworkHot {
public:
    virtual ~NetworkHot() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0010e8b8
// SYMBOL: _ZN10NetworkHotD0Ev
NetworkHot::~NetworkHot()
{
    dtor_cleanup(this);
}

class NetworkStatic {
public:
    virtual ~NetworkStatic() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001128fc
// SYMBOL: _ZN13NetworkStaticD0Ev
NetworkStatic::~NetworkStatic()
{
    dtor_cleanup(this);
}

class SetTempDialog {
public:
    virtual ~SetTempDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001178dc
// SYMBOL: _ZN13SetTempDialogD0Ev
SetTempDialog::~SetTempDialog()
{
    dtor_cleanup(this);
}

class SelectFilament {
public:
    virtual ~SelectFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00119890
// SYMBOL: _ZN14SelectFilamentD0Ev
SelectFilament::~SelectFilament()
{
    dtor_cleanup(this);
}

class LoadFilament {
public:
    virtual ~LoadFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0011bb4c
// SYMBOL: _ZN12LoadFilamentD0Ev
LoadFilament::~LoadFilament()
{
    dtor_cleanup(this);
}

class UnloadFilament {
public:
    virtual ~UnloadFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0011fa14
// SYMBOL: _ZN14UnloadFilamentD0Ev
UnloadFilament::~UnloadFilament()
{
    dtor_cleanup(this);
}

class ClearFilament {
public:
    virtual ~ClearFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00121ac4
// SYMBOL: _ZN13ClearFilamentD0Ev
ClearFilament::~ClearFilament()
{
    dtor_cleanup(this);
}

class FlashConfig {
public:
    virtual ~FlashConfig() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0012257c
// SYMBOL: _ZN11FlashConfigD0Ev
FlashConfig::~FlashConfig()
{
    dtor_cleanup(this);
}

class Language {
public:
    virtual ~Language() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00127138
// SYMBOL: _ZN8LanguageD0Ev
Language::~Language()
{
    dtor_cleanup(this);
}

class SetParameter {
public:
    virtual ~SetParameter() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00128580
// SYMBOL: _ZN12SetParameterD0Ev
SetParameter::~SetParameter()
{
    dtor_cleanup(this);
}

class CloudDownLoadProgress {
public:
    virtual ~CloudDownLoadProgress() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0012e314
// SYMBOL: _ZN21CloudDownLoadProgressD0Ev
CloudDownLoadProgress::~CloudDownLoadProgress()
{
    dtor_cleanup(this);
}

class Print {
public:
    virtual ~Print() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001335a0
// SYMBOL: _ZN5PrintD0Ev
Print::~Print()
{
    dtor_cleanup(this);
}

class ClientAPI {
public:
    virtual ~ClientAPI() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00150980
// SYMBOL: _ZN9ClientAPID0Ev
ClientAPI::~ClientAPI()
{
    dtor_cleanup(this);
}

class UpdateManager {
public:
    virtual ~UpdateManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00155a74
// SYMBOL: _ZN13UpdateManagerD0Ev
UpdateManager::~UpdateManager()
{
    dtor_cleanup(this);
}

class PolarConfig {
public:
    virtual ~PolarConfig() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0015cc20
// SYMBOL: _ZN11PolarConfigD0Ev
PolarConfig::~PolarConfig()
{
    dtor_cleanup(this);
}

class PolarClient {
public:
    virtual ~PolarClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0015fbf0
// SYMBOL: _ZN11PolarClientD0Ev
PolarClient::~PolarClient()
{
    dtor_cleanup(this);
}

class ShowCameraPicture {
public:
    virtual ~ShowCameraPicture() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0016d7c4
// SYMBOL: _ZN17ShowCameraPictureD0Ev
ShowCameraPicture::~ShowCameraPicture()
{
    dtor_cleanup(this);
}

class ShowBigPicture {
public:
    virtual ~ShowBigPicture() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001766a0
// SYMBOL: _ZN14ShowBigPictureD0Ev
ShowBigPicture::~ShowBigPicture()
{
    dtor_cleanup(this);
}

class PlayCameraVideo {
public:
    virtual ~PlayCameraVideo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00178a24
// SYMBOL: _ZN15PlayCameraVideoD0Ev
PlayCameraVideo::~PlayCameraVideo()
{
    dtor_cleanup(this);
}

class CustomTemp {
public:
    virtual ~CustomTemp() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0017db0c
// SYMBOL: _ZN10CustomTempD0Ev
CustomTemp::~CustomTemp()
{
    dtor_cleanup(this);
}

class WaitTempArrive {
public:
    virtual ~WaitTempArrive() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0017fbcc
// SYMBOL: _ZN14WaitTempArriveD0Ev
WaitTempArrive::~WaitTempArrive()
{
    dtor_cleanup(this);
}

class UpdateFirmwareDialog {
public:
    virtual ~UpdateFirmwareDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018077c
// SYMBOL: _ZN20UpdateFirmwareDialogD0Ev
UpdateFirmwareDialog::~UpdateFirmwareDialog()
{
    dtor_cleanup(this);
}

class UpdateMainDialog {
public:
    virtual ~UpdateMainDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001826c4
// SYMBOL: _ZN16UpdateMainDialogD0Ev
UpdateMainDialog::~UpdateMainDialog()
{
    dtor_cleanup(this);
}

class ShowFirmwareLogs {
public:
    virtual ~ShowFirmwareLogs() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00184d70
// SYMBOL: _ZN16ShowFirmwareLogsD0Ev
ShowFirmwareLogs::~ShowFirmwareLogs()
{
    dtor_cleanup(this);
}

class Scanner {
public:
    virtual ~Scanner() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001862a8
// SYMBOL: _ZN7ScannerD0Ev
Scanner::~Scanner()
{
    dtor_cleanup(this);
}

class WeightAdjust {
public:
    virtual ~WeightAdjust() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018a77c
// SYMBOL: _ZN12WeightAdjustD0Ev
WeightAdjust::~WeightAdjust()
{
    dtor_cleanup(this);
}

class DelayDialog {
public:
    virtual ~DelayDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018bcc4
// SYMBOL: _ZN11DelayDialogD0Ev
DelayDialog::~DelayDialog()
{
    dtor_cleanup(this);
}

class GuiderStart {
public:
    virtual ~GuiderStart() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018c7b0
// SYMBOL: _ZN11GuiderStartD0Ev
GuiderStart::~GuiderStart()
{
    dtor_cleanup(this);
}

class GuiderFilament {
public:
    virtual ~GuiderFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018dea0
// SYMBOL: _ZN14GuiderFilamentD0Ev
GuiderFilament::~GuiderFilament()
{
    dtor_cleanup(this);
}

class GuiderLevelPrint {
public:
    virtual ~GuiderLevelPrint() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00191e3c
// SYMBOL: _ZN16GuiderLevelPrintD0Ev
GuiderLevelPrint::~GuiderLevelPrint()
{
    dtor_cleanup(this);
}

class GuiderPrintState {
public:
    virtual ~GuiderPrintState() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00197554
// SYMBOL: _ZN16GuiderPrintStateD0Ev
GuiderPrintState::~GuiderPrintState()
{
    dtor_cleanup(this);
}

class GuiderComplete {
public:
    virtual ~GuiderComplete() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001982a8
// SYMBOL: _ZN14GuiderCompleteD0Ev
GuiderComplete::~GuiderComplete()
{
    dtor_cleanup(this);
}

class AutoCloseDialog {
public:
    virtual ~AutoCloseDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00198c38
// SYMBOL: _ZN15AutoCloseDialogD0Ev
AutoCloseDialog::~AutoCloseDialog()
{
    dtor_cleanup(this);
}

class License {
public:
    virtual ~License() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001993fc
// SYMBOL: _ZN7LicenseD0Ev
License::~License()
{
    dtor_cleanup(this);
}

class SetFanDialog {
public:
    virtual ~SetFanDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0019a994
// SYMBOL: _ZN12SetFanDialogD0Ev
SetFanDialog::~SetFanDialog()
{
    dtor_cleanup(this);
}

class MachineInfo {
public:
    virtual ~MachineInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a1098
// SYMBOL: _ZN11MachineInfoD0Ev
MachineInfo::~MachineInfo()
{
    dtor_cleanup(this);
}

class ChangeFilament {
public:
    virtual ~ChangeFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a6c98
// SYMBOL: _ZN14ChangeFilamentD0Ev
ChangeFilament::~ChangeFilament()
{
    dtor_cleanup(this);
}

class MaintenanceDialog {
public:
    virtual ~MaintenanceDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a8088
// SYMBOL: _ZN17MaintenanceDialogD0Ev
MaintenanceDialog::~MaintenanceDialog()
{
    dtor_cleanup(this);
}

class MakeImg {
public:
    virtual ~MakeImg() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a8aa4
// SYMBOL: _ZN7MakeImgD0Ev
MakeImg::~MakeImg()
{
    dtor_cleanup(this);
}

class LcdProtect {
public:
    virtual ~LcdProtect() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001aa0b8
// SYMBOL: _ZN10LcdProtectD0Ev
LcdProtect::~LcdProtect()
{
    dtor_cleanup(this);
}

class QrencodeApp {
public:
    virtual ~QrencodeApp() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001ab090
// SYMBOL: _ZN11QrencodeAppD0Ev
QrencodeApp::~QrencodeApp()
{
    dtor_cleanup(this);
}

class AppClient {
public:
    virtual ~AppClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001b66a4
// SYMBOL: _ZN9AppClientD0Ev
AppClient::~AppClient()
{
    dtor_cleanup(this);
}

class HttpCmdManager {
public:
    virtual ~HttpCmdManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001d7d14
// SYMBOL: _ZN14HttpCmdManagerD0Ev
HttpCmdManager::~HttpCmdManager()
{
    dtor_cleanup(this);
}

class GlobalDomainManager {
public:
    virtual ~GlobalDomainManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001dfe20
// SYMBOL: _ZN19GlobalDomainManagerD0Ev
GlobalDomainManager::~GlobalDomainManager()
{
    dtor_cleanup(this);
}

class ExtruderTypeInfo {
public:
    virtual ~ExtruderTypeInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e5b00
// SYMBOL: _ZN16ExtruderTypeInfoD0Ev
ExtruderTypeInfo::~ExtruderTypeInfo()
{
    dtor_cleanup(this);
}

class NetworkMode {
public:
    virtual ~NetworkMode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e6a58
// SYMBOL: _ZN11NetworkModeD0Ev
NetworkMode::~NetworkMode()
{
    dtor_cleanup(this);
}

class OrcaServer {
public:
    virtual ~OrcaServer() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e8c74
// SYMBOL: _ZN10OrcaServerD0Ev
OrcaServer::~OrcaServer()
{
    dtor_cleanup(this);
}

class InputCamera {
public:
    virtual ~InputCamera() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002222f4
// SYMBOL: _ZN11InputCameraD0Ev
InputCamera::~InputCamera()
{
    dtor_cleanup(this);
}

class RTMPControl {
public:
    virtual ~RTMPControl() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00227c04
// SYMBOL: _ZN11RTMPControlD0Ev
RTMPControl::~RTMPControl()
{
    dtor_cleanup(this);
}

class CameraControl {
public:
    virtual ~CameraControl() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0022fe94
// SYMBOL: _ZN13CameraControlD0Ev
CameraControl::~CameraControl()
{
    dtor_cleanup(this);
}

class CameraFacade {
public:
    virtual ~CameraFacade() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002315a0
// SYMBOL: _ZN12CameraFacadeD0Ev
CameraFacade::~CameraFacade()
{
    dtor_cleanup(this);
}

class TestQrencode {
public:
    virtual ~TestQrencode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002348a4
// SYMBOL: _ZN12TestQrencodeD0Ev
TestQrencode::~TestQrencode()
{
    dtor_cleanup(this);
}

class CompletePrintDialog {
public:
    virtual ~CompletePrintDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00235688
// SYMBOL: _ZN19CompletePrintDialogD0Ev
CompletePrintDialog::~CompletePrintDialog()
{
    dtor_cleanup(this);
}

class ErrorDialog {
public:
    virtual ~ErrorDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00236890
// SYMBOL: _ZN11ErrorDialogD0Ev
ErrorDialog::~ErrorDialog()
{
    dtor_cleanup(this);
}

class GuiderWifi {
public:
    virtual ~GuiderWifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00238fec
// SYMBOL: _ZN10GuiderWifiD0Ev
GuiderWifi::~GuiderWifi()
{
    dtor_cleanup(this);
}

class GuiderQrencode {
public:
    virtual ~GuiderQrencode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0023f6b0
// SYMBOL: _ZN14GuiderQrencodeD0Ev
GuiderQrencode::~GuiderQrencode()
{
    dtor_cleanup(this);
}

class DrawWidget {
public:
    virtual ~DrawWidget() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002449d8
// SYMBOL: _ZN10DrawWidgetD0Ev
DrawWidget::~DrawWidget()
{
    dtor_cleanup(this);
}

class ResumeDialog {
public:
    virtual ~ResumeDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00247b28
// SYMBOL: _ZN12ResumeDialogD0Ev
ResumeDialog::~ResumeDialog()
{
    dtor_cleanup(this);
}

class UncompressDialog {
public:
    virtual ~UncompressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00251fcc
// SYMBOL: _ZN16UncompressDialogD0Ev
UncompressDialog::~UncompressDialog()
{
    dtor_cleanup(this);
}

class UncompressPrint {
public:
    virtual ~UncompressPrint() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002528f0
// SYMBOL: _ZN15UncompressPrintD0Ev
UncompressPrint::~UncompressPrint()
{
    dtor_cleanup(this);
}

class RecoveryProgressDialog {
public:
    virtual ~RecoveryProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00253424
// SYMBOL: _ZN22RecoveryProgressDialogD0Ev
RecoveryProgressDialog::~RecoveryProgressDialog()
{
    dtor_cleanup(this);
}

class CancelDialog {
public:
    virtual ~CancelDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00253fa0
// SYMBOL: _ZN12CancelDialogD0Ev
CancelDialog::~CancelDialog()
{
    dtor_cleanup(this);
}

class NimManager {
public:
    virtual ~NimManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002556d0
// SYMBOL: _ZN10NimManagerD0Ev
NimManager::~NimManager()
{
    dtor_cleanup(this);
}

class WaitMovieBtn {
public:
    virtual ~WaitMovieBtn() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0025c978
// SYMBOL: _ZN12WaitMovieBtnD0Ev
WaitMovieBtn::~WaitMovieBtn()
{
    dtor_cleanup(this);
}

class CloudSliceQueueDialog {
public:
    virtual ~CloudSliceQueueDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00263e98
// SYMBOL: _ZN21CloudSliceQueueDialogD0Ev
CloudSliceQueueDialog::~CloudSliceQueueDialog()
{
    dtor_cleanup(this);
}

class CloudSliceProgressDialog {
public:
    virtual ~CloudSliceProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00264c0c
// SYMBOL: _ZN24CloudSliceProgressDialogD0Ev
CloudSliceProgressDialog::~CloudSliceProgressDialog()
{
    dtor_cleanup(this);
}

class CloudTaskLoadingDialog {
public:
    virtual ~CloudTaskLoadingDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00265624
// SYMBOL: _ZN22CloudTaskLoadingDialogD0Ev
CloudTaskLoadingDialog::~CloudTaskLoadingDialog()
{
    dtor_cleanup(this);
}

class CloudDecompressingDialog {
public:
    virtual ~CloudDecompressingDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00265f0c
// SYMBOL: _ZN24CloudDecompressingDialogD0Ev
CloudDecompressingDialog::~CloudDecompressingDialog()
{
    dtor_cleanup(this);
}
