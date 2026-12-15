// First-party FlashForge deleting destructors (D0Ev)
//
// Each class below is intentionally a dtor-only stub: only the D0Ev symbol
// is recovered in this TU, so no data members or base classes are declared.
// Stock vtables all carry the Qt spine (metaObject/qt_metacast/qt_metacall
// slots 0-2, then D1/D0; e.g. _ZTV11MqttManager @0x3d7608 56B OBJECT
// .rodata, _ZTV10MainWindow @0x3d4808 256B -- verified vs firmwareExe
// .symtab/.rodata words), but D0Ev bodies here call D1Ev directly and
// dispatch through no vtable slot, so the stub's truncated vtable is
// codegen-neutral for the bound rows (verified: adding spine decls to
// MqttManager kept rebrew 92/92 RELOC; kept minimal to avoid implying
// full layouts). Canonical layouts live in the TUs that recover
// ctors/bodies (e.g. Serial/QtLog in ff_batch10_serial_qtlog.cpp,
// Keyboard in keyboard_ui.cpp); keep these stubs in sync by class name only.
// TU boundary (consolidation review): single dtor-only TU, 92 rows -O2
// (rebrew-functions.toml verification cflags; no top-level cflags),
// bodies in strict stock VA order 0x0003e474..0x00265f0c, one stub
// class per D0Ev. Already the consolidated home for this cluster:
// do not split per-class (each D0Ev is a 1-symbol stub) and do not
// merge -O0 ffsdk TUs here. Per-class homes (mainwindow.cpp etc.)
// would need `rebrew source rehome` per VA (writes
// rebrew-functions.toml) plus flag reconciliation with each class
// TU (plain -O2 here vs -std=gnu++11/-ffunction-sections/-O0 there),
// scattering 92 one-symbol stubs across 92 class TUs for no TU gain.
// Verified:
// rebrew test --no-promote here 92/92 RELOC. Keep single TU.
// Consolidation re-probed 2026-12-15: each D0Ev is the sole
// scoped row in its STT_FILE plan (e.g. mainWindow movable=124
// across 15 sources) -- per-class homes are outside this TU's
// scope and `source rehome` refuses C++ destructors (see
// ff_batch9_moc02.cpp probe), so 92 stubs stay here.
//
// D0Ev body shape (verified vs stock .text/.symtab, e.g.
// _ZN11MqttManagerD0Ev @0x3e474 18B: push{r4,lr}; mov r4,r0;
// bl _ZN11MqttManagerD1Ev; mov r0,r4; blx PLT; mov r0,r4; pop{r4,pc}):
// the PLT stub @0x2fdc4 loads GOT slot 0x69f364 = R_ARM_JUMP_SLOT
// _ZdlPv (operator delete(void*), dynsym UND). There is no symbol
// `dtor_cleanup`/`_Z12dtor_cleanupPv` in firmwareExe .symtab/.dynsym;
// the former `extern void dtor_cleanup(void*)` emitted that phantom
// undefined reference from every D1 body (rebrew RELOC compare masks
// reloc target names, so it passed byte-compare while naming a
// non-existent callee). Spelling ~Class body as `operator delete(this)`
// makes the compiler-generated D0Ev call _ZdlPv exactly as stock, and
// the (unbound here) D1Ev is the stock vptr-store + _ZdlPv shape.
// Do not reintroduce a named cleanup extern.
// Attribution (2026-12-14): all 92 D0Ev rows here are first-party
// FUNCTION (kind="FUNCTION" in rebrew-functions.toml), never
// LIBRARY -- incl. SetFanDialogD0Ev @0x19a994, NetworkEthD0Ev
// @0x10bf90, CompletePrintDialogD0Ev @0x235688, GuiderQrencodeD0Ev
// @0x23f6b0, CloudSliceProgressDialogD0Ev @0x264c0c. The _ZdlPv
// PLT callee is DT_NEEDED libstdc++/libgcc glue, not the D0 body;
// do not match-lib these VAs against toolchain archives.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (92 FUNCTION/RELOC first-party D0Ev rows);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.
// LIBRARY re-audit 2026-12-15 (lane 28): same archive/source-dir
// counts re-verified (libstdc++ 5/170B, libgcc 0, libc_nonshared
// 5/96B, zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2); zero
// LIBRARY rows bound here; SetFanDialog/NetworkEth/
// CompletePrintDialog/GuiderQrencode/CloudSliceProgressDialog
// D0Ev rows above stay FUNCTION/RELOC.

class MqttManager {
public:
    virtual ~MqttManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0003e474
// SYMBOL: _ZN11MqttManagerD0Ev
MqttManager::~MqttManager()
{
    operator delete(this);
}

class MainWindow {
public:
    virtual ~MainWindow() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00049130
// SYMBOL: _ZN10MainWindowD0Ev
MainWindow::~MainWindow()
{
    operator delete(this);
}

class Home {
public:
    virtual ~Home() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0006248c
// SYMBOL: _ZN4HomeD0Ev
Home::~Home()
{
    operator delete(this);
}

class ShowFileList {
public:
    virtual ~ShowFileList() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00068aec
// SYMBOL: _ZN12ShowFileListD0Ev
ShowFileList::~ShowFileList()
{
    operator delete(this);
}

class Settings {
public:
    virtual ~Settings() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0007d430
// SYMBOL: _ZN8SettingsD0Ev
Settings::~Settings()
{
    operator delete(this);
}

class Filament {
public:
    virtual ~Filament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0008b63c
// SYMBOL: _ZN8FilamentD0Ev
Filament::~Filament()
{
    operator delete(this);
}

class MoreInfo {
public:
    virtual ~MoreInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00092538
// SYMBOL: _ZN8MoreInfoD0Ev
MoreInfo::~MoreInfo()
{
    operator delete(this);
}

class PreBuild {
public:
    virtual ~PreBuild() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0009ba40
// SYMBOL: _ZN8PreBuildD0Ev
PreBuild::~PreBuild()
{
    operator delete(this);
}

class PrintList {
public:
    virtual ~PrintList() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000aa7ec
// SYMBOL: _ZN9PrintListD0Ev
PrintList::~PrintList()
{
    operator delete(this);
}

class Serial {
public:
    virtual ~Serial() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000b31d4
// SYMBOL: _ZN6SerialD0Ev
Serial::~Serial()
{
    operator delete(this);
}

class SerialObject {
public:
    virtual ~SerialObject() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000b8b60
// SYMBOL: _ZN12SerialObjectD0Ev
SerialObject::~SerialObject()
{
    operator delete(this);
}

class HotPlug {
public:
    virtual ~HotPlug() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000cd4a8
// SYMBOL: _ZN7HotPlugD0Ev
HotPlug::~HotPlug()
{
    operator delete(this);
}

class SelectDialog {
public:
    virtual ~SelectDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000cf330
// SYMBOL: _ZN12SelectDialogD0Ev
SelectDialog::~SelectDialog()
{
    operator delete(this);
}

class ConfirmDialog {
public:
    virtual ~ConfirmDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d0690
// SYMBOL: _ZN13ConfirmDialogD0Ev
ConfirmDialog::~ConfirmDialog()
{
    operator delete(this);
}

class PrintCompleteDialog {
public:
    virtual ~PrintCompleteDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d1668
// SYMBOL: _ZN19PrintCompleteDialogD0Ev
PrintCompleteDialog::~PrintCompleteDialog()
{
    operator delete(this);
}

class WaitMovieDialog {
public:
    virtual ~WaitMovieDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d2304
// SYMBOL: _ZN15WaitMovieDialogD0Ev
WaitMovieDialog::~WaitMovieDialog()
{
    operator delete(this);
}

class ProgressDialog {
public:
    virtual ~ProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000d2e44
// SYMBOL: _ZN14ProgressDialogD0Ev
ProgressDialog::~ProgressDialog()
{
    operator delete(this);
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
    operator delete(this);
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
    operator delete(this);
}

class OneLableDialog {
public:
    virtual ~OneLableDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e4ab0
// SYMBOL: _ZN14OneLableDialogD0Ev
OneLableDialog::~OneLableDialog()
{
    operator delete(this);
}

class Keyboard {
public:
    virtual ~Keyboard() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000e5a4c
// SYMBOL: _ZN8KeyboardD0Ev
Keyboard::~Keyboard()
{
    operator delete(this);
}

class ServerListener {
public:
    virtual ~ServerListener() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x000ffc48
// SYMBOL: _ZN14ServerListenerD0Ev
ServerListener::~ServerListener()
{
    operator delete(this);
}

class FlashClient {
public:
    virtual ~FlashClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00103a48
// SYMBOL: _ZN11FlashClientD0Ev
FlashClient::~FlashClient()
{
    operator delete(this);
}

// Stock base QDialog (_ZTI10NetworkEth -> _ZTI7QDialog; canonical
// layout ui +0x14/m_timer +0x18 in include/classes/NetworkEth.h and
// ff_batch11_dialogs.cpp). Stub stays dtor-only (D0Ev touches no member).
class NetworkEth {
public:
    virtual ~NetworkEth() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0010bf90
// SYMBOL: _ZN10NetworkEthD0Ev
NetworkEth::~NetworkEth()
{
    operator delete(this);
}

class NetworkHot {
public:
    virtual ~NetworkHot() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0010e8b8
// SYMBOL: _ZN10NetworkHotD0Ev
NetworkHot::~NetworkHot()
{
    operator delete(this);
}

class NetworkStatic {
public:
    virtual ~NetworkStatic() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001128fc
// SYMBOL: _ZN13NetworkStaticD0Ev
NetworkStatic::~NetworkStatic()
{
    operator delete(this);
}

class SetTempDialog {
public:
    virtual ~SetTempDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001178dc
// SYMBOL: _ZN13SetTempDialogD0Ev
SetTempDialog::~SetTempDialog()
{
    operator delete(this);
}

class SelectFilament {
public:
    virtual ~SelectFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00119890
// SYMBOL: _ZN14SelectFilamentD0Ev
SelectFilament::~SelectFilament()
{
    operator delete(this);
}

class LoadFilament {
public:
    virtual ~LoadFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0011bb4c
// SYMBOL: _ZN12LoadFilamentD0Ev
LoadFilament::~LoadFilament()
{
    operator delete(this);
}

class UnloadFilament {
public:
    virtual ~UnloadFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0011fa14
// SYMBOL: _ZN14UnloadFilamentD0Ev
UnloadFilament::~UnloadFilament()
{
    operator delete(this);
}

class ClearFilament {
public:
    virtual ~ClearFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00121ac4
// SYMBOL: _ZN13ClearFilamentD0Ev
ClearFilament::~ClearFilament()
{
    operator delete(this);
}

class FlashConfig {
public:
    virtual ~FlashConfig() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0012257c
// SYMBOL: _ZN11FlashConfigD0Ev
FlashConfig::~FlashConfig()
{
    operator delete(this);
}

class Language {
public:
    virtual ~Language() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00127138
// SYMBOL: _ZN8LanguageD0Ev
Language::~Language()
{
    operator delete(this);
}

class SetParameter {
public:
    virtual ~SetParameter() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00128580
// SYMBOL: _ZN12SetParameterD0Ev
SetParameter::~SetParameter()
{
    operator delete(this);
}

class CloudDownLoadProgress {
public:
    virtual ~CloudDownLoadProgress() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0012e314
// SYMBOL: _ZN21CloudDownLoadProgressD0Ev
CloudDownLoadProgress::~CloudDownLoadProgress()
{
    operator delete(this);
}

class Print {
public:
    virtual ~Print() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001335a0
// SYMBOL: _ZN5PrintD0Ev
Print::~Print()
{
    operator delete(this);
}

class ClientAPI {
public:
    virtual ~ClientAPI() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00150980
// SYMBOL: _ZN9ClientAPID0Ev
ClientAPI::~ClientAPI()
{
    operator delete(this);
}

class UpdateManager {
public:
    virtual ~UpdateManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00155a74
// SYMBOL: _ZN13UpdateManagerD0Ev
UpdateManager::~UpdateManager()
{
    operator delete(this);
}

class PolarConfig {
public:
    virtual ~PolarConfig() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0015cc20
// SYMBOL: _ZN11PolarConfigD0Ev
PolarConfig::~PolarConfig()
{
    operator delete(this);
}

class PolarClient {
public:
    virtual ~PolarClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0015fbf0
// SYMBOL: _ZN11PolarClientD0Ev
PolarClient::~PolarClient()
{
    operator delete(this);
}

class ShowCameraPicture {
public:
    virtual ~ShowCameraPicture() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0016d7c4
// SYMBOL: _ZN17ShowCameraPictureD0Ev
ShowCameraPicture::~ShowCameraPicture()
{
    operator delete(this);
}

class ShowBigPicture {
public:
    virtual ~ShowBigPicture() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001766a0
// SYMBOL: _ZN14ShowBigPictureD0Ev
ShowBigPicture::~ShowBigPicture()
{
    operator delete(this);
}

class PlayCameraVideo {
public:
    virtual ~PlayCameraVideo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00178a24
// SYMBOL: _ZN15PlayCameraVideoD0Ev
PlayCameraVideo::~PlayCameraVideo()
{
    operator delete(this);
}

class CustomTemp {
public:
    virtual ~CustomTemp() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0017db0c
// SYMBOL: _ZN10CustomTempD0Ev
CustomTemp::~CustomTemp()
{
    operator delete(this);
}

class WaitTempArrive {
public:
    virtual ~WaitTempArrive() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0017fbcc
// SYMBOL: _ZN14WaitTempArriveD0Ev
WaitTempArrive::~WaitTempArrive()
{
    operator delete(this);
}

class UpdateFirmwareDialog {
public:
    virtual ~UpdateFirmwareDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018077c
// SYMBOL: _ZN20UpdateFirmwareDialogD0Ev
UpdateFirmwareDialog::~UpdateFirmwareDialog()
{
    operator delete(this);
}

class UpdateMainDialog {
public:
    virtual ~UpdateMainDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001826c4
// SYMBOL: _ZN16UpdateMainDialogD0Ev
UpdateMainDialog::~UpdateMainDialog()
{
    operator delete(this);
}

class ShowFirmwareLogs {
public:
    virtual ~ShowFirmwareLogs() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00184d70
// SYMBOL: _ZN16ShowFirmwareLogsD0Ev
ShowFirmwareLogs::~ShowFirmwareLogs()
{
    operator delete(this);
}

class Scanner {
public:
    virtual ~Scanner() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001862a8
// SYMBOL: _ZN7ScannerD0Ev
Scanner::~Scanner()
{
    operator delete(this);
}

class WeightAdjust {
public:
    virtual ~WeightAdjust() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018a77c
// SYMBOL: _ZN12WeightAdjustD0Ev
WeightAdjust::~WeightAdjust()
{
    operator delete(this);
}

class DelayDialog {
public:
    virtual ~DelayDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018bcc4
// SYMBOL: _ZN11DelayDialogD0Ev
DelayDialog::~DelayDialog()
{
    operator delete(this);
}

class GuiderStart {
public:
    virtual ~GuiderStart() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018c7b0
// SYMBOL: _ZN11GuiderStartD0Ev
GuiderStart::~GuiderStart()
{
    operator delete(this);
}

class GuiderFilament {
public:
    virtual ~GuiderFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0018dea0
// SYMBOL: _ZN14GuiderFilamentD0Ev
GuiderFilament::~GuiderFilament()
{
    operator delete(this);
}

class GuiderLevelPrint {
public:
    virtual ~GuiderLevelPrint() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00191e3c
// SYMBOL: _ZN16GuiderLevelPrintD0Ev
GuiderLevelPrint::~GuiderLevelPrint()
{
    operator delete(this);
}

class GuiderPrintState {
public:
    virtual ~GuiderPrintState() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00197554
// SYMBOL: _ZN16GuiderPrintStateD0Ev
GuiderPrintState::~GuiderPrintState()
{
    operator delete(this);
}

class GuiderComplete {
public:
    virtual ~GuiderComplete() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001982a8
// SYMBOL: _ZN14GuiderCompleteD0Ev
GuiderComplete::~GuiderComplete()
{
    operator delete(this);
}

class AutoCloseDialog {
public:
    virtual ~AutoCloseDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00198c38
// SYMBOL: _ZN15AutoCloseDialogD0Ev
AutoCloseDialog::~AutoCloseDialog()
{
    operator delete(this);
}

class License {
public:
    virtual ~License() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001993fc
// SYMBOL: _ZN7LicenseD0Ev
License::~License()
{
    operator delete(this);
}

// Stock base QDialog (canonical ui +0x14/m_chamberSpeed +0x1c/
// m_serial +0x20 in include/classes/SetFanDialog.h). Dtor-only stub.
class SetFanDialog {
public:
    virtual ~SetFanDialog() __attribute__((noinline));
}; // tail-anchor

// ADDRESS: FIRMWAREEXE 0x0019a994
// SYMBOL: _ZN12SetFanDialogD0Ev
SetFanDialog::~SetFanDialog()
{
    operator delete(this);
}

class MachineInfo {
public:
    virtual ~MachineInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a1098
// SYMBOL: _ZN11MachineInfoD0Ev
MachineInfo::~MachineInfo()
{
    operator delete(this);
}

class ChangeFilament {
public:
    virtual ~ChangeFilament() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a6c98
// SYMBOL: _ZN14ChangeFilamentD0Ev
ChangeFilament::~ChangeFilament()
{
    operator delete(this);
}

class MaintenanceDialog {
public:
    virtual ~MaintenanceDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a8088
// SYMBOL: _ZN17MaintenanceDialogD0Ev
MaintenanceDialog::~MaintenanceDialog()
{
    operator delete(this);
}

class MakeImg {
public:
    virtual ~MakeImg() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001a8aa4
// SYMBOL: _ZN7MakeImgD0Ev
MakeImg::~MakeImg()
{
    operator delete(this);
}

class LcdProtect {
public:
    virtual ~LcdProtect() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001aa0b8
// SYMBOL: _ZN10LcdProtectD0Ev
LcdProtect::~LcdProtect()
{
    operator delete(this);
}

class QrencodeApp {
public:
    virtual ~QrencodeApp() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001ab090
// SYMBOL: _ZN11QrencodeAppD0Ev
QrencodeApp::~QrencodeApp()
{
    operator delete(this);
}

class AppClient {
public:
    virtual ~AppClient() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001b66a4
// SYMBOL: _ZN9AppClientD0Ev
AppClient::~AppClient()
{
    operator delete(this);
}

class HttpCmdManager {
public:
    virtual ~HttpCmdManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001d7d14
// SYMBOL: _ZN14HttpCmdManagerD0Ev
HttpCmdManager::~HttpCmdManager()
{
    operator delete(this);
}

class GlobalDomainManager {
public:
    virtual ~GlobalDomainManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001dfe20
// SYMBOL: _ZN19GlobalDomainManagerD0Ev
GlobalDomainManager::~GlobalDomainManager()
{
    operator delete(this);
}

class ExtruderTypeInfo {
public:
    virtual ~ExtruderTypeInfo() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e5b00
// SYMBOL: _ZN16ExtruderTypeInfoD0Ev
ExtruderTypeInfo::~ExtruderTypeInfo()
{
    operator delete(this);
}

class NetworkMode {
public:
    virtual ~NetworkMode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e6a58
// SYMBOL: _ZN11NetworkModeD0Ev
NetworkMode::~NetworkMode()
{
    operator delete(this);
}

class OrcaServer {
public:
    virtual ~OrcaServer() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x001e8c74
// SYMBOL: _ZN10OrcaServerD0Ev
OrcaServer::~OrcaServer()
{
    operator delete(this);
}

class InputCamera {
public:
    virtual ~InputCamera() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002222f4
// SYMBOL: _ZN11InputCameraD0Ev
InputCamera::~InputCamera()
{
    operator delete(this);
}

class RTMPControl {
public:
    virtual ~RTMPControl() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00227c04
// SYMBOL: _ZN11RTMPControlD0Ev
RTMPControl::~RTMPControl()
{
    operator delete(this);
}

class CameraControl {
public:
    virtual ~CameraControl() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0022fe94
// SYMBOL: _ZN13CameraControlD0Ev
CameraControl::~CameraControl()
{
    operator delete(this);
}

class CameraFacade {
public:
    virtual ~CameraFacade() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002315a0
// SYMBOL: _ZN12CameraFacadeD0Ev
CameraFacade::~CameraFacade()
{
    operator delete(this);
}

class TestQrencode {
public:
    virtual ~TestQrencode() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002348a4
// SYMBOL: _ZN12TestQrencodeD0Ev
TestQrencode::~TestQrencode()
{
    operator delete(this);
}

// Stock base QDialog (canonical sole member ui +0x14,
// Ui_CompletePrintDialog @0x235b58, in
// include/classes/CompletePrintDialog.h). Dtor-only stub.
class CompletePrintDialog {
public:
    virtual ~CompletePrintDialog() __attribute__((noinline));
}; // tail-anchor

// ADDRESS: FIRMWAREEXE 0x00235688
// SYMBOL: _ZN19CompletePrintDialogD0Ev
CompletePrintDialog::~CompletePrintDialog()
{
    operator delete(this);
}

class ErrorDialog {
public:
    virtual ~ErrorDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00236890
// SYMBOL: _ZN11ErrorDialogD0Ev
ErrorDialog::~ErrorDialog()
{
    operator delete(this);
}

class GuiderWifi {
public:
    virtual ~GuiderWifi() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00238fec
// SYMBOL: _ZN10GuiderWifiD0Ev
GuiderWifi::~GuiderWifi()
{
    operator delete(this);
}

// Stock base QWidget (canonical sole member ui +0x14,
// Ui_GuiderQrencode @0x242b90, in
// include/classes/GuiderQrencode.h). Dtor-only stub.
class GuiderQrencode {
public:
    virtual ~GuiderQrencode() __attribute__((noinline));
}; // tail-anchor

// ADDRESS: FIRMWAREEXE 0x0023f6b0
// SYMBOL: _ZN14GuiderQrencodeD0Ev
GuiderQrencode::~GuiderQrencode()
{
    operator delete(this);
}

class DrawWidget {
public:
    virtual ~DrawWidget() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002449d8
// SYMBOL: _ZN10DrawWidgetD0Ev
DrawWidget::~DrawWidget()
{
    operator delete(this);
}

class ResumeDialog {
public:
    virtual ~ResumeDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00247b28
// SYMBOL: _ZN12ResumeDialogD0Ev
ResumeDialog::~ResumeDialog()
{
    operator delete(this);
}

class UncompressDialog {
public:
    virtual ~UncompressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00251fcc
// SYMBOL: _ZN16UncompressDialogD0Ev
UncompressDialog::~UncompressDialog()
{
    operator delete(this);
}

class UncompressPrint {
public:
    virtual ~UncompressPrint() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002528f0
// SYMBOL: _ZN15UncompressPrintD0Ev
UncompressPrint::~UncompressPrint()
{
    operator delete(this);
}

class RecoveryProgressDialog {
public:
    virtual ~RecoveryProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00253424
// SYMBOL: _ZN22RecoveryProgressDialogD0Ev
RecoveryProgressDialog::~RecoveryProgressDialog()
{
    operator delete(this);
}

class CancelDialog {
public:
    virtual ~CancelDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00253fa0
// SYMBOL: _ZN12CancelDialogD0Ev
CancelDialog::~CancelDialog()
{
    operator delete(this);
}

class NimManager {
public:
    virtual ~NimManager() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x002556d0
// SYMBOL: _ZN10NimManagerD0Ev
NimManager::~NimManager()
{
    operator delete(this);
}

class WaitMovieBtn {
public:
    virtual ~WaitMovieBtn() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x0025c978
// SYMBOL: _ZN12WaitMovieBtnD0Ev
WaitMovieBtn::~WaitMovieBtn()
{
    operator delete(this);
}

class CloudSliceQueueDialog {
public:
    virtual ~CloudSliceQueueDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00263e98
// SYMBOL: _ZN21CloudSliceQueueDialogD0Ev
CloudSliceQueueDialog::~CloudSliceQueueDialog()
{
    operator delete(this);
}

class CloudSliceProgressDialog {
public:
    virtual ~CloudSliceProgressDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00264c0c
// SYMBOL: _ZN24CloudSliceProgressDialogD0Ev
CloudSliceProgressDialog::~CloudSliceProgressDialog()
{
    operator delete(this);
}

class CloudTaskLoadingDialog {
public:
    virtual ~CloudTaskLoadingDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00265624
// SYMBOL: _ZN22CloudTaskLoadingDialogD0Ev
CloudTaskLoadingDialog::~CloudTaskLoadingDialog()
{
    operator delete(this);
}

class CloudDecompressingDialog {
public:
    virtual ~CloudDecompressingDialog() __attribute__((noinline));
};

// ADDRESS: FIRMWAREEXE 0x00265f0c
// SYMBOL: _ZN24CloudDecompressingDialogD0Ev
CloudDecompressingDialog::~CloudDecompressingDialog()
{
    operator delete(this);
}
