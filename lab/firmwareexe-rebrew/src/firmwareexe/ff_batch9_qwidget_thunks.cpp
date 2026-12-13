// TU: ff_batch9_qwidget_thunks.cpp - QWidget multiple-inheritance destructor thunk cluster (all -O2). Each class block defines an empty destructor whose compiler-emitted _ZThn8_ adjustment thunks are the matched bodies (D1/D0 pairs, 8B each); primary D1/D0/D2 bodies live in ff_batch7_dtors.cpp / moc_metacall.cpp and slot bodies in ff_batch7_ui2.cpp / ff_batch11_dialogs.cpp. Consolidation boundary (original-link .symtab VA): QWidget/QDialog/QMainWindow thunk pairs run @0x49128..0x265f20 strictly VA-ordered (each pair is the _ZThn8_ emitted alongside its class's primary dtor in the defining TU, grouped here by thunk kind only). The ServerListener ffsdk CommServer::CommListener secondary-vtable analogue (dataReceived @0xfff28, cmdReceived @0x1020a0) sits at its VA home between the Keyboard pair (@0xe5a44) and NetworkEth pair (@0x10bf88); its primary bodies ServerListener::dataReceived @0xffc64 / cmdReceived @0x101d04 bracket those VAs in .symtab. Its ffsdk::CommServer declaration follows the QWidget stubs above. Per-file rebrew test cannot bind dual-anchor thunks (each definition carries two ADDRESS anchors); verify via rebrew test --all --no-promote or single-VA test with --symbol/--size.
#include <stdint.h>
#include <string>

// Layout note (canonical vs stub): real Qt 4.8.6 QWidget inherits
// QObject+QPaintDevice with a large member block; the stubs below
// model only the MI shape (QObject primary at +0, QPaintDevice at
// +8) that yields the _ZThn8_ adjustment. Swapping in real
// <QtGui/QWidget> would change secondary-base offsets/sizes and
// regress the thunk matches, so keep stubs here (cf. ff_batch7_ui.cpp
// widget stubs); QObject d_ptr@+0x04 and QPaintDevice painters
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
// ADDRESS: FIRMWAREEXE 0x00049128
// SYMBOL: _ZThn8_N10MainWindowD1Ev
// ADDRESS: FIRMWAREEXE 0x00049144
// SYMBOL: _ZThn8_N10MainWindowD0Ev
MainWindow::~MainWindow() {}

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Home();
};
// ADDRESS: FIRMWAREEXE 0x00062484
// SYMBOL: _ZThn8_N4HomeD1Ev
// ADDRESS: FIRMWAREEXE 0x000624a0
// SYMBOL: _ZThn8_N4HomeD0Ev
Home::~Home() {}

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowFileList();
};
// ADDRESS: FIRMWAREEXE 0x00068ae4
// SYMBOL: _ZThn8_N12ShowFileListD1Ev
// ADDRESS: FIRMWAREEXE 0x00068b00
// SYMBOL: _ZThn8_N12ShowFileListD0Ev
ShowFileList::~ShowFileList() {}

class Settings : public QDialog { // _ZTI8Settings base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Settings();
};
// ADDRESS: FIRMWAREEXE 0x0007d428
// SYMBOL: _ZThn8_N8SettingsD1Ev
// ADDRESS: FIRMWAREEXE 0x0007d444
// SYMBOL: _ZThn8_N8SettingsD0Ev
Settings::~Settings() {}

class Filament : public QDialog { // _ZTI8Filament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Filament();
};
// ADDRESS: FIRMWAREEXE 0x0008b634
// SYMBOL: _ZThn8_N8FilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x0008b650
// SYMBOL: _ZThn8_N8FilamentD0Ev
Filament::~Filament() {}

class MoreInfo : public QDialog { // _ZTI8MoreInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MoreInfo();
};
// ADDRESS: FIRMWAREEXE 0x00092530
// SYMBOL: _ZThn8_N8MoreInfoD1Ev
// ADDRESS: FIRMWAREEXE 0x0009254c
// SYMBOL: _ZThn8_N8MoreInfoD0Ev
MoreInfo::~MoreInfo() {}

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PreBuild();
};
// ADDRESS: FIRMWAREEXE 0x0009ba38
// SYMBOL: _ZThn8_N8PreBuildD1Ev
// ADDRESS: FIRMWAREEXE 0x0009ba54
// SYMBOL: _ZThn8_N8PreBuildD0Ev
PreBuild::~PreBuild() {}

class SelectDialog : public QDialog { // _ZTI12SelectDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SelectDialog();
};
// ADDRESS: FIRMWAREEXE 0x000cf328
// SYMBOL: _ZThn8_N12SelectDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x000cf344
// SYMBOL: _ZThn8_N12SelectDialogD0Ev
SelectDialog::~SelectDialog() {}

class ConfirmDialog : public QDialog { // _ZTI13ConfirmDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ConfirmDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d0688
// SYMBOL: _ZThn8_N13ConfirmDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x000d06a4
// SYMBOL: _ZThn8_N13ConfirmDialogD0Ev
ConfirmDialog::~ConfirmDialog() {}

class PrintCompleteDialog : public QDialog { // _ZTI19PrintCompleteDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PrintCompleteDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d1660
// SYMBOL: _ZThn8_N19PrintCompleteDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x000d167c
// SYMBOL: _ZThn8_N19PrintCompleteDialogD0Ev
PrintCompleteDialog::~PrintCompleteDialog() {}

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WaitMovieDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d22fc
// SYMBOL: _ZThn8_N15WaitMovieDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x000d2318
// SYMBOL: _ZThn8_N15WaitMovieDialogD0Ev
WaitMovieDialog::~WaitMovieDialog() {}

class ProgressDialog : public QDialog { // _ZTI14ProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ProgressDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d2e3c
// SYMBOL: _ZThn8_N14ProgressDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x000d2e58
// SYMBOL: _ZThn8_N14ProgressDialogD0Ev
ProgressDialog::~ProgressDialog() {}

class NetworkWifi : public QDialog { // _ZTI11NetworkWifi base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkWifi();
};
// ADDRESS: FIRMWAREEXE 0x000e1bc0
// SYMBOL: _ZThn8_N11NetworkWifiD1Ev
// ADDRESS: FIRMWAREEXE 0x000e1bdc
// SYMBOL: _ZThn8_N11NetworkWifiD0Ev
NetworkWifi::~NetworkWifi() {}

class OneLableDialog : public QDialog { // _ZTI14OneLableDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~OneLableDialog();
};
// ADDRESS: FIRMWAREEXE 0x000e4aa8
// SYMBOL: _ZThn8_N14OneLableDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x000e4ac4
// SYMBOL: _ZThn8_N14OneLableDialogD0Ev
OneLableDialog::~OneLableDialog() {}

class Keyboard : public QDialog { // _ZTI8Keyboard base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Keyboard();
};
// ADDRESS: FIRMWAREEXE 0x000e5a44
// SYMBOL: _ZThn8_N8KeyboardD1Ev
// ADDRESS: FIRMWAREEXE 0x000e5a60
// SYMBOL: _ZThn8_N8KeyboardD0Ev
Keyboard::~Keyboard() {}

namespace ffsdk {
class CommServer {
public:
    struct DeviceEvent {
    };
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

// ADDRESS: FIRMWAREEXE 0x000fff28
// SYMBOL: _ZThn8_N14ServerListener12dataReceivedEPKciRb
void ServerListener::dataReceived(const char *data, int len, bool &ok) { (void)data; (void)len; (void)ok; }
// ADDRESS: FIRMWAREEXE 0x001020a0
// SYMBOL: _ZThn8_N14ServerListener11cmdReceivedERKSsiS1_RSsRb
void ServerListener::cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled) { (void)ip; (void)port; (void)cmd; (void)rsp; (void)handled; }

class NetworkEth : public QDialog { // _ZTI10NetworkEth base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkEth();
};
// ADDRESS: FIRMWAREEXE 0x0010bf88
// SYMBOL: _ZThn8_N10NetworkEthD1Ev
// ADDRESS: FIRMWAREEXE 0x0010bfa4
// SYMBOL: _ZThn8_N10NetworkEthD0Ev
NetworkEth::~NetworkEth() {}

class NetworkHot : public QDialog { // _ZTI10NetworkHot base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkHot();
};
// ADDRESS: FIRMWAREEXE 0x0010e8b0
// SYMBOL: _ZThn8_N10NetworkHotD1Ev
// ADDRESS: FIRMWAREEXE 0x0010e8cc
// SYMBOL: _ZThn8_N10NetworkHotD0Ev
NetworkHot::~NetworkHot() {}

class NetworkStatic : public QDialog { // _ZTI13NetworkStatic base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkStatic();
};
// ADDRESS: FIRMWAREEXE 0x001128f4
// SYMBOL: _ZThn8_N13NetworkStaticD1Ev
// ADDRESS: FIRMWAREEXE 0x00112910
// SYMBOL: _ZThn8_N13NetworkStaticD0Ev
NetworkStatic::~NetworkStatic() {}

class SetTempDialog : public QDialog { // _ZTI13SetTempDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SetTempDialog();
};
// ADDRESS: FIRMWAREEXE 0x001178d4
// SYMBOL: _ZThn8_N13SetTempDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x001178f0
// SYMBOL: _ZThn8_N13SetTempDialogD0Ev
SetTempDialog::~SetTempDialog() {}

class SelectFilament : public QDialog { // _ZTI14SelectFilament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SelectFilament();
};
// ADDRESS: FIRMWAREEXE 0x00119888
// SYMBOL: _ZThn8_N14SelectFilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x001198a4
// SYMBOL: _ZThn8_N14SelectFilamentD0Ev
SelectFilament::~SelectFilament() {}

class LoadFilament : public QWidget { // _ZTI12LoadFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~LoadFilament();
};
// ADDRESS: FIRMWAREEXE 0x0011bb44
// SYMBOL: _ZThn8_N12LoadFilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x0011bb60
// SYMBOL: _ZThn8_N12LoadFilamentD0Ev
LoadFilament::~LoadFilament() {}

class UnloadFilament : public QWidget { // _ZTI14UnloadFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~UnloadFilament();
};
// ADDRESS: FIRMWAREEXE 0x0011fa0c
// SYMBOL: _ZThn8_N14UnloadFilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x0011fa28
// SYMBOL: _ZThn8_N14UnloadFilamentD0Ev
UnloadFilament::~UnloadFilament() {}

class ClearFilament : public QWidget { // _ZTI13ClearFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~ClearFilament();
};
// ADDRESS: FIRMWAREEXE 0x00121abc
// SYMBOL: _ZThn8_N13ClearFilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x00121ad8
// SYMBOL: _ZThn8_N13ClearFilamentD0Ev
ClearFilament::~ClearFilament() {}

class FlashConfig : public QWidget { // _ZTI11FlashConfig base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~FlashConfig();
};
// ADDRESS: FIRMWAREEXE 0x00122574
// SYMBOL: _ZThn8_N11FlashConfigD1Ev
// ADDRESS: FIRMWAREEXE 0x00122590
// SYMBOL: _ZThn8_N11FlashConfigD0Ev
FlashConfig::~FlashConfig() {}

class Language : public QDialog { // _ZTI8Language base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Language();
};
// ADDRESS: FIRMWAREEXE 0x00127130
// SYMBOL: _ZThn8_N8LanguageD1Ev
// ADDRESS: FIRMWAREEXE 0x0012714c
// SYMBOL: _ZThn8_N8LanguageD0Ev
Language::~Language() {}

class SetParameter : public QDialog { // _ZTI12SetParameter base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SetParameter();
};
// ADDRESS: FIRMWAREEXE 0x00128578
// SYMBOL: _ZThn8_N12SetParameterD1Ev
// ADDRESS: FIRMWAREEXE 0x00128594
// SYMBOL: _ZThn8_N12SetParameterD0Ev
SetParameter::~SetParameter() {}

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudDownLoadProgress();
};
// ADDRESS: FIRMWAREEXE 0x0012e30c
// SYMBOL: _ZThn8_N21CloudDownLoadProgressD1Ev
// ADDRESS: FIRMWAREEXE 0x0012e328
// SYMBOL: _ZThn8_N21CloudDownLoadProgressD0Ev
CloudDownLoadProgress::~CloudDownLoadProgress() {}

class Print : public QDialog { // _ZTI5Print base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Print();
};
// ADDRESS: FIRMWAREEXE 0x00133598
// SYMBOL: _ZThn8_N5PrintD1Ev
// ADDRESS: FIRMWAREEXE 0x001335b4
// SYMBOL: _ZThn8_N5PrintD0Ev
Print::~Print() {}

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PolarConfig();
};
// ADDRESS: FIRMWAREEXE 0x0015cc18
// SYMBOL: _ZThn8_N11PolarConfigD1Ev
// ADDRESS: FIRMWAREEXE 0x0015cc34
// SYMBOL: _ZThn8_N11PolarConfigD0Ev
PolarConfig::~PolarConfig() {}

class ShowCameraPicture : public QDialog { // _ZTI17ShowCameraPicture base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowCameraPicture();
};
// ADDRESS: FIRMWAREEXE 0x0016d7bc
// SYMBOL: _ZThn8_N17ShowCameraPictureD1Ev
// ADDRESS: FIRMWAREEXE 0x0016d7d8
// SYMBOL: _ZThn8_N17ShowCameraPictureD0Ev
ShowCameraPicture::~ShowCameraPicture() {}

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowBigPicture();
};
// ADDRESS: FIRMWAREEXE 0x00176698
// SYMBOL: _ZThn8_N14ShowBigPictureD1Ev
// ADDRESS: FIRMWAREEXE 0x001766b4
// SYMBOL: _ZThn8_N14ShowBigPictureD0Ev
ShowBigPicture::~ShowBigPicture() {}

class PlayCameraVideo : public QDialog { // _ZTI15PlayCameraVideo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~PlayCameraVideo();
};
// ADDRESS: FIRMWAREEXE 0x00178a1c
// SYMBOL: _ZThn8_N15PlayCameraVideoD1Ev
// ADDRESS: FIRMWAREEXE 0x00178a38
// SYMBOL: _ZThn8_N15PlayCameraVideoD0Ev
PlayCameraVideo::~PlayCameraVideo() {}

class CustomTemp : public QDialog { // _ZTI10CustomTemp base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CustomTemp();
};
// ADDRESS: FIRMWAREEXE 0x0017db04
// SYMBOL: _ZThn8_N10CustomTempD1Ev
// ADDRESS: FIRMWAREEXE 0x0017db20
// SYMBOL: _ZThn8_N10CustomTempD0Ev
CustomTemp::~CustomTemp() {}

class WaitTempArrive : public QDialog { // _ZTI14WaitTempArrive base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WaitTempArrive();
};
// ADDRESS: FIRMWAREEXE 0x0017fbc4
// SYMBOL: _ZThn8_N14WaitTempArriveD1Ev
// ADDRESS: FIRMWAREEXE 0x0017fbe0
// SYMBOL: _ZThn8_N14WaitTempArriveD0Ev
WaitTempArrive::~WaitTempArrive() {}

class UpdateFirmwareDialog : public QDialog { // _ZTI20UpdateFirmwareDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UpdateFirmwareDialog();
};
// ADDRESS: FIRMWAREEXE 0x00180774
// SYMBOL: _ZThn8_N20UpdateFirmwareDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00180790
// SYMBOL: _ZThn8_N20UpdateFirmwareDialogD0Ev
UpdateFirmwareDialog::~UpdateFirmwareDialog() {}

class UpdateMainDialog : public QDialog { // _ZTI16UpdateMainDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UpdateMainDialog();
};
// ADDRESS: FIRMWAREEXE 0x001826bc
// SYMBOL: _ZThn8_N16UpdateMainDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x001826d8
// SYMBOL: _ZThn8_N16UpdateMainDialogD0Ev
UpdateMainDialog::~UpdateMainDialog() {}

class ShowFirmwareLogs : public QDialog { // _ZTI16ShowFirmwareLogs base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ShowFirmwareLogs();
};
// ADDRESS: FIRMWAREEXE 0x00184d68
// SYMBOL: _ZThn8_N16ShowFirmwareLogsD1Ev
// ADDRESS: FIRMWAREEXE 0x00184d84
// SYMBOL: _ZThn8_N16ShowFirmwareLogsD0Ev
ShowFirmwareLogs::~ShowFirmwareLogs() {}

class Scanner : public QDialog { // _ZTI7Scanner base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~Scanner();
};
// ADDRESS: FIRMWAREEXE 0x001862a0
// SYMBOL: _ZThn8_N7ScannerD1Ev
// ADDRESS: FIRMWAREEXE 0x001862bc
// SYMBOL: _ZThn8_N7ScannerD0Ev
Scanner::~Scanner() {}

class WeightAdjust : public QDialog { // _ZTI12WeightAdjust base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WeightAdjust();
};
// ADDRESS: FIRMWAREEXE 0x0018a774
// SYMBOL: _ZThn8_N12WeightAdjustD1Ev
// ADDRESS: FIRMWAREEXE 0x0018a790
// SYMBOL: _ZThn8_N12WeightAdjustD0Ev
WeightAdjust::~WeightAdjust() {}

class DelayDialog : public QDialog { // _ZTI11DelayDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~DelayDialog();
};
// ADDRESS: FIRMWAREEXE 0x0018bcbc
// SYMBOL: _ZThn8_N11DelayDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x0018bcd8
// SYMBOL: _ZThn8_N11DelayDialogD0Ev
DelayDialog::~DelayDialog() {}

class GuiderStart : public QDialog { // _ZTI11GuiderStart base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderStart();
};
// ADDRESS: FIRMWAREEXE 0x0018c7a8
// SYMBOL: _ZThn8_N11GuiderStartD1Ev
// ADDRESS: FIRMWAREEXE 0x0018c7c4
// SYMBOL: _ZThn8_N11GuiderStartD0Ev
GuiderStart::~GuiderStart() {}

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderFilament();
};
// ADDRESS: FIRMWAREEXE 0x0018de98
// SYMBOL: _ZThn8_N14GuiderFilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x0018deb4
// SYMBOL: _ZThn8_N14GuiderFilamentD0Ev
GuiderFilament::~GuiderFilament() {}

class GuiderLevelPrint : public QDialog { // _ZTI16GuiderLevelPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderLevelPrint();
};
// ADDRESS: FIRMWAREEXE 0x00191e34
// SYMBOL: _ZThn8_N16GuiderLevelPrintD1Ev
// ADDRESS: FIRMWAREEXE 0x00191e50
// SYMBOL: _ZThn8_N16GuiderLevelPrintD0Ev
GuiderLevelPrint::~GuiderLevelPrint() {}

class GuiderPrintState : public QDialog { // _ZTI16GuiderPrintState base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderPrintState();
};
// ADDRESS: FIRMWAREEXE 0x0019754c
// SYMBOL: _ZThn8_N16GuiderPrintStateD1Ev
// ADDRESS: FIRMWAREEXE 0x00197568
// SYMBOL: _ZThn8_N16GuiderPrintStateD0Ev
GuiderPrintState::~GuiderPrintState() {}

class GuiderComplete : public QDialog { // _ZTI14GuiderComplete base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderComplete();
};
// ADDRESS: FIRMWAREEXE 0x001982a0
// SYMBOL: _ZThn8_N14GuiderCompleteD1Ev
// ADDRESS: FIRMWAREEXE 0x001982bc
// SYMBOL: _ZThn8_N14GuiderCompleteD0Ev
GuiderComplete::~GuiderComplete() {}

class AutoCloseDialog : public QDialog { // _ZTI15AutoCloseDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~AutoCloseDialog();
};
// ADDRESS: FIRMWAREEXE 0x00198c30
// SYMBOL: _ZThn8_N15AutoCloseDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00198c4c
// SYMBOL: _ZThn8_N15AutoCloseDialogD0Ev
AutoCloseDialog::~AutoCloseDialog() {}

class License : public QDialog { // _ZTI7License base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~License();
};
// ADDRESS: FIRMWAREEXE 0x001993f4
// SYMBOL: _ZThn8_N7LicenseD1Ev
// ADDRESS: FIRMWAREEXE 0x00199410
// SYMBOL: _ZThn8_N7LicenseD0Ev
License::~License() {}

class SetFanDialog : public QDialog { // _ZTI12SetFanDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~SetFanDialog();
};
// ADDRESS: FIRMWAREEXE 0x0019a98c
// SYMBOL: _ZThn8_N12SetFanDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x0019a9a8
// SYMBOL: _ZThn8_N12SetFanDialogD0Ev
SetFanDialog::~SetFanDialog() {}

class MachineInfo : public QDialog { // _ZTI11MachineInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MachineInfo();
};
// ADDRESS: FIRMWAREEXE 0x001a1090
// SYMBOL: _ZThn8_N11MachineInfoD1Ev
// ADDRESS: FIRMWAREEXE 0x001a10ac
// SYMBOL: _ZThn8_N11MachineInfoD0Ev
MachineInfo::~MachineInfo() {}

class ChangeFilament : public QWidget { // _ZTI14ChangeFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~ChangeFilament();
};
// ADDRESS: FIRMWAREEXE 0x001a6c90
// SYMBOL: _ZThn8_N14ChangeFilamentD1Ev
// ADDRESS: FIRMWAREEXE 0x001a6cac
// SYMBOL: _ZThn8_N14ChangeFilamentD0Ev
ChangeFilament::~ChangeFilament() {}

class MaintenanceDialog : public QDialog { // _ZTI17MaintenanceDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MaintenanceDialog();
};
// ADDRESS: FIRMWAREEXE 0x001a8080
// SYMBOL: _ZThn8_N17MaintenanceDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x001a809c
// SYMBOL: _ZThn8_N17MaintenanceDialogD0Ev
MaintenanceDialog::~MaintenanceDialog() {}

class MakeImg : public QDialog { // _ZTI7MakeImg base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~MakeImg();
};
// ADDRESS: FIRMWAREEXE 0x001a8a9c
// SYMBOL: _ZThn8_N7MakeImgD1Ev
// ADDRESS: FIRMWAREEXE 0x001a8ab8
// SYMBOL: _ZThn8_N7MakeImgD0Ev
MakeImg::~MakeImg() {}

class LcdProtect : public QDialog { // _ZTI10LcdProtect base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~LcdProtect();
};
// ADDRESS: FIRMWAREEXE 0x001aa0b0
// SYMBOL: _ZThn8_N10LcdProtectD1Ev
// ADDRESS: FIRMWAREEXE 0x001aa0cc
// SYMBOL: _ZThn8_N10LcdProtectD0Ev
LcdProtect::~LcdProtect() {}

class QrencodeApp : public QWidget { // _ZTI11QrencodeApp base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~QrencodeApp();
};
// ADDRESS: FIRMWAREEXE 0x001ab088
// SYMBOL: _ZThn8_N11QrencodeAppD1Ev
// ADDRESS: FIRMWAREEXE 0x001ab0a4
// SYMBOL: _ZThn8_N11QrencodeAppD0Ev
QrencodeApp::~QrencodeApp() {}

class ExtruderTypeInfo : public QDialog { // _ZTI16ExtruderTypeInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ExtruderTypeInfo();
};
// ADDRESS: FIRMWAREEXE 0x001e5af8
// SYMBOL: _ZThn8_N16ExtruderTypeInfoD1Ev
// ADDRESS: FIRMWAREEXE 0x001e5b14
// SYMBOL: _ZThn8_N16ExtruderTypeInfoD0Ev
ExtruderTypeInfo::~ExtruderTypeInfo() {}

class NetworkMode : public QDialog { // _ZTI11NetworkMode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~NetworkMode();
};
// ADDRESS: FIRMWAREEXE 0x001e6a50
// SYMBOL: _ZThn8_N11NetworkModeD1Ev
// ADDRESS: FIRMWAREEXE 0x001e6a6c
// SYMBOL: _ZThn8_N11NetworkModeD0Ev
NetworkMode::~NetworkMode() {}

class TestQrencode : public QDialog { // _ZTI12TestQrencode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~TestQrencode();
};
// ADDRESS: FIRMWAREEXE 0x0023489c
// SYMBOL: _ZThn8_N12TestQrencodeD1Ev
// ADDRESS: FIRMWAREEXE 0x002348b8
// SYMBOL: _ZThn8_N12TestQrencodeD0Ev
TestQrencode::~TestQrencode() {}

class CompletePrintDialog : public QDialog { // _ZTI19CompletePrintDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CompletePrintDialog();
};
// ADDRESS: FIRMWAREEXE 0x00235680
// SYMBOL: _ZThn8_N19CompletePrintDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x0023569c
// SYMBOL: _ZThn8_N19CompletePrintDialogD0Ev
CompletePrintDialog::~CompletePrintDialog() {}

class ErrorDialog : public QDialog { // _ZTI11ErrorDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ErrorDialog();
};
// ADDRESS: FIRMWAREEXE 0x00236888
// SYMBOL: _ZThn8_N11ErrorDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x002368a4
// SYMBOL: _ZThn8_N11ErrorDialogD0Ev
ErrorDialog::~ErrorDialog() {}

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~GuiderWifi();
};
// ADDRESS: FIRMWAREEXE 0x00238fe4
// SYMBOL: _ZThn8_N10GuiderWifiD1Ev
// ADDRESS: FIRMWAREEXE 0x00239000
// SYMBOL: _ZThn8_N10GuiderWifiD0Ev
GuiderWifi::~GuiderWifi() {}

class GuiderQrencode : public QWidget { // _ZTI14GuiderQrencode base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE
public:
    virtual ~GuiderQrencode();
};
// ADDRESS: FIRMWAREEXE 0x0023f6a8
// SYMBOL: _ZThn8_N14GuiderQrencodeD1Ev
// ADDRESS: FIRMWAREEXE 0x0023f6c4
// SYMBOL: _ZThn8_N14GuiderQrencodeD0Ev
GuiderQrencode::~GuiderQrencode() {}

class DrawWidget : public QDialog { // _ZTI10DrawWidget base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~DrawWidget();
};
// ADDRESS: FIRMWAREEXE 0x002449d0
// SYMBOL: _ZThn8_N10DrawWidgetD1Ev
// ADDRESS: FIRMWAREEXE 0x002449ec
// SYMBOL: _ZThn8_N10DrawWidgetD0Ev
DrawWidget::~DrawWidget() {}

class ResumeDialog : public QDialog { // _ZTI12ResumeDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~ResumeDialog();
};
// ADDRESS: FIRMWAREEXE 0x00247b20
// SYMBOL: _ZThn8_N12ResumeDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00247b3c
// SYMBOL: _ZThn8_N12ResumeDialogD0Ev
ResumeDialog::~ResumeDialog() {}

class UncompressDialog : public QDialog { // _ZTI16UncompressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UncompressDialog();
};
// ADDRESS: FIRMWAREEXE 0x00251fc4
// SYMBOL: _ZThn8_N16UncompressDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00251fe0
// SYMBOL: _ZThn8_N16UncompressDialogD0Ev
UncompressDialog::~UncompressDialog() {}

class UncompressPrint : public QDialog { // _ZTI15UncompressPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~UncompressPrint();
};
// ADDRESS: FIRMWAREEXE 0x002528e8
// SYMBOL: _ZThn8_N15UncompressPrintD1Ev
// ADDRESS: FIRMWAREEXE 0x00252904
// SYMBOL: _ZThn8_N15UncompressPrintD0Ev
UncompressPrint::~UncompressPrint() {}

class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~RecoveryProgressDialog();
};
// ADDRESS: FIRMWAREEXE 0x0025341c
// SYMBOL: _ZThn8_N22RecoveryProgressDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00253438
// SYMBOL: _ZThn8_N22RecoveryProgressDialogD0Ev
RecoveryProgressDialog::~RecoveryProgressDialog() {}

class CancelDialog : public QDialog { // _ZTI12CancelDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CancelDialog();
};
// ADDRESS: FIRMWAREEXE 0x00253f98
// SYMBOL: _ZThn8_N12CancelDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00253fb4
// SYMBOL: _ZThn8_N12CancelDialogD0Ev
CancelDialog::~CancelDialog() {}

class WaitMovieBtn : public QDialog { // _ZTI12WaitMovieBtn base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~WaitMovieBtn();
};
// ADDRESS: FIRMWAREEXE 0x0025c970
// SYMBOL: _ZThn8_N12WaitMovieBtnD1Ev
// ADDRESS: FIRMWAREEXE 0x0025c98c
// SYMBOL: _ZThn8_N12WaitMovieBtnD0Ev
WaitMovieBtn::~WaitMovieBtn() {}

class CloudSliceQueueDialog : public QDialog { // _ZTI21CloudSliceQueueDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudSliceQueueDialog();
};
// ADDRESS: FIRMWAREEXE 0x00263e90
// SYMBOL: _ZThn8_N21CloudSliceQueueDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00263eac
// SYMBOL: _ZThn8_N21CloudSliceQueueDialogD0Ev
CloudSliceQueueDialog::~CloudSliceQueueDialog() {}

class CloudSliceProgressDialog : public QDialog { // _ZTI24CloudSliceProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudSliceProgressDialog();
};
// ADDRESS: FIRMWAREEXE 0x00264c04
// SYMBOL: _ZThn8_N24CloudSliceProgressDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00264c20
// SYMBOL: _ZThn8_N24CloudSliceProgressDialogD0Ev
CloudSliceProgressDialog::~CloudSliceProgressDialog() {}

class CloudTaskLoadingDialog : public QDialog { // _ZTI22CloudTaskLoadingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudTaskLoadingDialog();
};
// ADDRESS: FIRMWAREEXE 0x0026561c
// SYMBOL: _ZThn8_N22CloudTaskLoadingDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00265638
// SYMBOL: _ZThn8_N22CloudTaskLoadingDialogD0Ev
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() {}

class CloudDecompressingDialog : public QDialog { // _ZTI24CloudDecompressingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    virtual ~CloudDecompressingDialog();
};
// ADDRESS: FIRMWAREEXE 0x00265f04
// SYMBOL: _ZThn8_N24CloudDecompressingDialogD1Ev
// ADDRESS: FIRMWAREEXE 0x00265f20
// SYMBOL: _ZThn8_N24CloudDecompressingDialogD0Ev
CloudDecompressingDialog::~CloudDecompressingDialog() {}

