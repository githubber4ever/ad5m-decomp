// TU: ff_batch9_qwidget_thunks.cpp - QWidget multiple-inheritance destructor thunk cluster (all -O2). Each class block defines an empty destructor whose compiler-emitted _ZThn8_ adjustment thunks are the matched bodies (D1/D0 pairs, 8B each); primary D1/D0/D2 bodies live in ff_batch7_dtors.cpp / moc_metacall.cpp and slot bodies in ff_batch7_ui2.cpp / ff_batch11_dialogs.cpp. Consolidation boundary (original-link .symtab VA): QWidget/QDialog/QMainWindow thunk pairs run @0x49128..0x265f20 strictly VA-ordered (each pair is the _ZThn8_ emitted alongside its class's primary dtor in the defining TU, grouped here by thunk kind only). The ServerListener ffsdk CommServer::CommListener secondary-vtable analogue (dataReceived @0xfff28, cmdReceived @0x1020a0) sits at its VA home between the Keyboard pair (@0xe5a44) and NetworkEth pair (@0x10bf88); its primary bodies ServerListener::dataReceived @0xffc64 / cmdReceived @0x101d04 bracket those VAs in .symtab. Its ffsdk::CommServer declaration follows the QWidget stubs above. No ADDRESS/SYMBOL anchors in this TU: an anchor binds the following primary definition (e.g. MainWindow::~MainWindow), which conflicts with the toml thunk record name ("non-virtual thunk to ...") and made every record skipped (per-file rebrew test exited 2, "Could not derive symbol"). Rows bind by their toml file/symbol/size instead; verify via rebrew test <this file> --no-promote.
#include <stdint.h>
#include <string>

// Layout note (canonical vs stub): stock Qt 4.8.6
// `class QWidget : public QObject, public QPaintDevice`
// (qwidget.h:150) with `QWidgetData *data` as sole private member
// after the bases (qwidget.h:815) -- secondary base at +8 in the
// full layout too. The stubs below model only that MI shape
// (QObject primary at +0, QPaintDevice at +8) that yields the
// _ZThn8_ adjustment. Swapping in real <QtGui/QWidget> would
// change secondary-base offsets/sizes and regress the thunk
// matches, so keep stubs here (cf. ff_batch7_ui.cpp widget
// stubs); QObject d_ptr@+0x04 and QPaintDevice painters
// (ushort, qpaintdevice.h) are the offset-verified fragments.
class QObject {
public:
    void *d_ptr;
    virtual ~QObject();
};

class QPaintDevice {
public:
    // Qt 4.8.6 qpaintdevice.h:109 `ushort painters; // refcount`
    // (protected, after vptr; QPaintDevice itself is 8B). Was `int`
    // (4B) here, inflating every QWidget-derived size by 2B; no
    // member in this TU is accessed through QPaintDevice, so the
    // _ZThn8_ thunk codegen below is unaffected.
    uint16_t painters; // Qt `ushort`
    virtual ~QPaintDevice();
};

class QWidget : public QObject, public QPaintDevice {
public:
    virtual ~QWidget();
};

class QDialog : public QWidget {
public:
    virtual ~QDialog();
};

class QMainWindow : public QWidget {
public:
    virtual ~QMainWindow();
};
// TU boundary (consolidation review): thunk-kind batch TU, not one
// original class TU. Verified in firmwareExe .symtab (STT_FILE
// locals + nm -S): 146 thunks span 73 original TUs (mainWindow.cpp
// 0x49128..0x49144, home.cpp 0x62484..0x624a0, filament.cpp
// 0x8b634..0x8b650, ..., cloudDecompressingDialog.cpp
// 0x265f04..0x265f20), each emitted beside its class's primary
// dtor in the defining TU. Blocks are VA-ordered (Recovery-
// ProgressDialog 0x25341c precedes CancelDialog 0x253f98); all
// 146 rows share one -O2 flag set. Rejoining per class needs
// rebrew-functions.toml rebinding (outside this lane's writable
// scope); primary D1/D0/D2 bodies stay in ff_batch7_dtors.cpp.

// ============================================================
// QWidget / QDialog / QMainWindow multiple-inheritance destructor thunks
// Bases verified against firmwareExe _ZTI* (12B si_class_type_info) and
// staticMetaObject superdata: 64 classes are QDialog-derived (not QWidget),
// MainWindow is QMainWindow-derived; 7 classes are QWidget-derived
// (LoadFilament, UnloadFilament, ClearFilament, FlashConfig,
// ChangeFilament, QrencodeApp, GuiderQrencode).
// ============================================================

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow; staticMetaObject superdata _ZN11QMainWindow16staticMetaObjectE
public:
    virtual ~MainWindow();
};
MainWindow::~MainWindow() {}

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Home();
};
Home::~Home() {}

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowFileList();
};
ShowFileList::~ShowFileList() {}

class Settings : public QDialog { // _ZTI8Settings base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Settings();
};
Settings::~Settings() {}

class Filament : public QDialog { // _ZTI8Filament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Filament();
};
Filament::~Filament() {}

class MoreInfo : public QDialog { // _ZTI8MoreInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MoreInfo();
};
MoreInfo::~MoreInfo() {}

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PreBuild();
};
PreBuild::~PreBuild() {}

class SelectDialog : public QDialog { // _ZTI12SelectDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SelectDialog();
};
SelectDialog::~SelectDialog() {}

class ConfirmDialog : public QDialog { // _ZTI13ConfirmDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ConfirmDialog();
};
ConfirmDialog::~ConfirmDialog() {}

class PrintCompleteDialog : public QDialog { // _ZTI19PrintCompleteDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PrintCompleteDialog();
};
PrintCompleteDialog::~PrintCompleteDialog() {}

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WaitMovieDialog();
};
WaitMovieDialog::~WaitMovieDialog() {}

class ProgressDialog : public QDialog { // _ZTI14ProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ProgressDialog();
};
ProgressDialog::~ProgressDialog() {}

class NetworkWifi : public QDialog { // _ZTI11NetworkWifi base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkWifi();
};
NetworkWifi::~NetworkWifi() {}

class OneLableDialog : public QDialog { // _ZTI14OneLableDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~OneLableDialog();
};
OneLableDialog::~OneLableDialog() {}

class Keyboard : public QDialog { // _ZTI8Keyboard base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Keyboard();
};
Keyboard::~Keyboard() {}

namespace ffsdk {
// Stock DeviceEvent is ffsdk::DeviceEvent (ffsdk.cpp:21 canonical),
// not nested in CommServer: binary
// _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
// demangles to ffsdk::DeviceEvent const&. Nesting here mangled the
// CommListener deviceEvent slot as CommServer::DeviceEvent
// (cf. ff_batch10_small.cpp:85-90).
struct DeviceEvent; // forward-only: no fields evidenced in any TU
class CommServer {
public:
    // Binary _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8,
    // _ZTIN5ffsdk10CommServer12CommListenerE @0x60ab18 (8B):
    // slots D1(0), D0(0), cmdReceived, dataReceived(pure), deviceEvent,
    // cmd_default. ServerListener secondary vtable (@-8) mirrors this
    // order with _ZThn8_ thunks for cmdReceived/dataReceived.
    class CommListener {
    public:
        virtual ~CommListener();
        // Param names/types canonical per ffsdk.cpp CommListener
        // (ip/port/cmd/rsp/handled; mangling ERKSsiS3_RSsRb identical).
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        // int return per binary _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
        // @0x272440 (ffsdk.cpp def); void here mangled same symbol with
        // conflicting return type across TUs. Vtable (32B @0x60aad8:
        // [0,TI,0,0,cmdReceived,pure_virtual,deviceEvent,cmd_default])
        // dataReceived slot holds __cxa_pure_virtual PLT @0x314dc.
        virtual int cmd_default(const std::string &ip, int port,
                                  const std::string &cmd, std::string &rsp);
    };
};
}

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    virtual ~ServerListener();
    virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
    virtual void dataReceived(const char *data, int len, bool &ok);
};

void ServerListener::dataReceived(const char *data, int len, bool &ok) { (void)data; (void)len; (void)ok; }
void ServerListener::cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled) { (void)ip; (void)port; (void)cmd; (void)rsp; (void)handled; }

class NetworkEth : public QDialog { // _ZTI10NetworkEth base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkEth();
};
NetworkEth::~NetworkEth() {}

class NetworkHot : public QDialog { // _ZTI10NetworkHot base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkHot();
};
NetworkHot::~NetworkHot() {}

class NetworkStatic : public QDialog { // _ZTI13NetworkStatic base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkStatic();
};
NetworkStatic::~NetworkStatic() {}

class SetTempDialog : public QDialog { // _ZTI13SetTempDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SetTempDialog();
};
SetTempDialog::~SetTempDialog() {}

class SelectFilament : public QDialog { // _ZTI14SelectFilament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SelectFilament();
};
SelectFilament::~SelectFilament() {}

class LoadFilament : public QWidget { // _ZTI12LoadFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~LoadFilament();
};
LoadFilament::~LoadFilament() {}

class UnloadFilament : public QWidget { // _ZTI14UnloadFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~UnloadFilament();
};
UnloadFilament::~UnloadFilament() {}

class ClearFilament : public QWidget { // _ZTI13ClearFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~ClearFilament();
};
ClearFilament::~ClearFilament() {}

class FlashConfig : public QWidget { // _ZTI11FlashConfig base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~FlashConfig();
};
FlashConfig::~FlashConfig() {}

class Language : public QDialog { // _ZTI8Language base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Language();
};
Language::~Language() {}

class SetParameter : public QDialog { // _ZTI12SetParameter base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SetParameter();
};
SetParameter::~SetParameter() {}

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudDownLoadProgress();
};
CloudDownLoadProgress::~CloudDownLoadProgress() {}

class Print : public QDialog { // _ZTI5Print base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Print();
};
Print::~Print() {}

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PolarConfig();
};
PolarConfig::~PolarConfig() {}

class ShowCameraPicture : public QDialog { // _ZTI17ShowCameraPicture base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowCameraPicture();
};
ShowCameraPicture::~ShowCameraPicture() {}

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowBigPicture();
};
ShowBigPicture::~ShowBigPicture() {}

class PlayCameraVideo : public QDialog { // _ZTI15PlayCameraVideo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PlayCameraVideo();
};
PlayCameraVideo::~PlayCameraVideo() {}

class CustomTemp : public QDialog { // _ZTI10CustomTemp base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CustomTemp();
};
CustomTemp::~CustomTemp() {}

class WaitTempArrive : public QDialog { // _ZTI14WaitTempArrive base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WaitTempArrive();
};
WaitTempArrive::~WaitTempArrive() {}

class UpdateFirmwareDialog : public QDialog { // _ZTI20UpdateFirmwareDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UpdateFirmwareDialog();
};
UpdateFirmwareDialog::~UpdateFirmwareDialog() {}

class UpdateMainDialog : public QDialog { // _ZTI16UpdateMainDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UpdateMainDialog();
};
UpdateMainDialog::~UpdateMainDialog() {}

class ShowFirmwareLogs : public QDialog { // _ZTI16ShowFirmwareLogs base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowFirmwareLogs();
};
ShowFirmwareLogs::~ShowFirmwareLogs() {}

class Scanner : public QDialog { // _ZTI7Scanner base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Scanner();
};
Scanner::~Scanner() {}

class WeightAdjust : public QDialog { // _ZTI12WeightAdjust base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WeightAdjust();
};
WeightAdjust::~WeightAdjust() {}

class DelayDialog : public QDialog { // _ZTI11DelayDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~DelayDialog();
};
DelayDialog::~DelayDialog() {}

class GuiderStart : public QDialog { // _ZTI11GuiderStart base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderStart();
};
GuiderStart::~GuiderStart() {}

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderFilament();
};
GuiderFilament::~GuiderFilament() {}

class GuiderLevelPrint : public QDialog { // _ZTI16GuiderLevelPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderLevelPrint();
};
GuiderLevelPrint::~GuiderLevelPrint() {}

class GuiderPrintState : public QDialog { // _ZTI16GuiderPrintState base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderPrintState();
};
GuiderPrintState::~GuiderPrintState() {}

class GuiderComplete : public QDialog { // _ZTI14GuiderComplete base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderComplete();
};
GuiderComplete::~GuiderComplete() {}

class AutoCloseDialog : public QDialog { // _ZTI15AutoCloseDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~AutoCloseDialog();
};
AutoCloseDialog::~AutoCloseDialog() {}

class License : public QDialog { // _ZTI7License base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~License();
};
License::~License() {}

class SetFanDialog : public QDialog { // _ZTI12SetFanDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SetFanDialog();
};
SetFanDialog::~SetFanDialog() {}

class MachineInfo : public QDialog { // _ZTI11MachineInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MachineInfo();
};
MachineInfo::~MachineInfo() {}

class ChangeFilament : public QWidget { // _ZTI14ChangeFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~ChangeFilament();
};
ChangeFilament::~ChangeFilament() {}

class MaintenanceDialog : public QDialog { // _ZTI17MaintenanceDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MaintenanceDialog();
};
MaintenanceDialog::~MaintenanceDialog() {}

class MakeImg : public QDialog { // _ZTI7MakeImg base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MakeImg();
};
MakeImg::~MakeImg() {}

class LcdProtect : public QDialog { // _ZTI10LcdProtect base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~LcdProtect();
};
LcdProtect::~LcdProtect() {}

class QrencodeApp : public QWidget { // _ZTI11QrencodeApp base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~QrencodeApp();
};
QrencodeApp::~QrencodeApp() {}

class ExtruderTypeInfo : public QDialog { // _ZTI16ExtruderTypeInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ExtruderTypeInfo();
};
ExtruderTypeInfo::~ExtruderTypeInfo() {}

class NetworkMode : public QDialog { // _ZTI11NetworkMode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkMode();
};
NetworkMode::~NetworkMode() {}

class TestQrencode : public QDialog { // _ZTI12TestQrencode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~TestQrencode();
};
TestQrencode::~TestQrencode() {}

class CompletePrintDialog : public QDialog { // _ZTI19CompletePrintDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CompletePrintDialog();
};
CompletePrintDialog::~CompletePrintDialog() {}

class ErrorDialog : public QDialog { // _ZTI11ErrorDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ErrorDialog();
};
ErrorDialog::~ErrorDialog() {}

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderWifi();
};
GuiderWifi::~GuiderWifi() {}

class GuiderQrencode : public QWidget { // _ZTI14GuiderQrencode base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~GuiderQrencode();
};
GuiderQrencode::~GuiderQrencode() {}

class DrawWidget : public QDialog { // _ZTI10DrawWidget base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~DrawWidget();
};
DrawWidget::~DrawWidget() {}

class ResumeDialog : public QDialog { // _ZTI12ResumeDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ResumeDialog();
};
ResumeDialog::~ResumeDialog() {}

class UncompressDialog : public QDialog { // _ZTI16UncompressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UncompressDialog();
};
UncompressDialog::~UncompressDialog() {}

class UncompressPrint : public QDialog { // _ZTI15UncompressPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UncompressPrint();
};
UncompressPrint::~UncompressPrint() {}

class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~RecoveryProgressDialog();
};
RecoveryProgressDialog::~RecoveryProgressDialog() {}

class CancelDialog : public QDialog { // _ZTI12CancelDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CancelDialog();
};
CancelDialog::~CancelDialog() {}

class WaitMovieBtn : public QDialog { // _ZTI12WaitMovieBtn base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WaitMovieBtn();
};
WaitMovieBtn::~WaitMovieBtn() {}

class CloudSliceQueueDialog : public QDialog { // _ZTI21CloudSliceQueueDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudSliceQueueDialog();
};
CloudSliceQueueDialog::~CloudSliceQueueDialog() {}

class CloudSliceProgressDialog : public QDialog { // _ZTI24CloudSliceProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudSliceProgressDialog();
};
CloudSliceProgressDialog::~CloudSliceProgressDialog() {}

class CloudTaskLoadingDialog : public QDialog { // _ZTI22CloudTaskLoadingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudTaskLoadingDialog();
};
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() {}

class CloudDecompressingDialog : public QDialog { // _ZTI24CloudDecompressingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudDecompressingDialog();
};
CloudDecompressingDialog::~CloudDecompressingDialog() {}

