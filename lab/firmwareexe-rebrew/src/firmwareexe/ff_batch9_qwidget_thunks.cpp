#include <stdint.h>
#include <string>

class QObject {
public:
    void *d_ptr;
    virtual ~QObject();
};

class QPaintDevice {
public:
    int painters;
    virtual ~QPaintDevice();
};

class QWidget : public QObject, public QPaintDevice {
public:
    virtual ~QWidget();
};

// ============================================================
// QWidget / QDialog multiple-inheritance destructor thunks
// ============================================================

class MainWindow : public QWidget {
public:
    virtual ~MainWindow();
};
// ADDRESS: FIRMWAREEXE 0x00049128
// ADDRESS: FIRMWAREEXE 0x00049144
MainWindow::~MainWindow() {}

class Home : public QWidget {
public:
    virtual ~Home();
};
// ADDRESS: FIRMWAREEXE 0x00062484
// ADDRESS: FIRMWAREEXE 0x000624a0
Home::~Home() {}

class ShowFileList : public QWidget {
public:
    virtual ~ShowFileList();
};
// ADDRESS: FIRMWAREEXE 0x00068ae4
// ADDRESS: FIRMWAREEXE 0x00068b00
ShowFileList::~ShowFileList() {}

class Settings : public QWidget {
public:
    virtual ~Settings();
};
// ADDRESS: FIRMWAREEXE 0x0007d428
// ADDRESS: FIRMWAREEXE 0x0007d444
Settings::~Settings() {}

class Filament : public QWidget {
public:
    virtual ~Filament();
};
// ADDRESS: FIRMWAREEXE 0x0008b634
// ADDRESS: FIRMWAREEXE 0x0008b650
Filament::~Filament() {}

class MoreInfo : public QWidget {
public:
    virtual ~MoreInfo();
};
// ADDRESS: FIRMWAREEXE 0x00092530
// ADDRESS: FIRMWAREEXE 0x0009254c
MoreInfo::~MoreInfo() {}

class PreBuild : public QWidget {
public:
    virtual ~PreBuild();
};
// ADDRESS: FIRMWAREEXE 0x0009ba38
// ADDRESS: FIRMWAREEXE 0x0009ba54
PreBuild::~PreBuild() {}

class SelectDialog : public QWidget {
public:
    virtual ~SelectDialog();
};
// ADDRESS: FIRMWAREEXE 0x000cf328
// ADDRESS: FIRMWAREEXE 0x000cf344
SelectDialog::~SelectDialog() {}

class ConfirmDialog : public QWidget {
public:
    virtual ~ConfirmDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d0688
// ADDRESS: FIRMWAREEXE 0x000d06a4
ConfirmDialog::~ConfirmDialog() {}

class PrintCompleteDialog : public QWidget {
public:
    virtual ~PrintCompleteDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d1660
// ADDRESS: FIRMWAREEXE 0x000d167c
PrintCompleteDialog::~PrintCompleteDialog() {}

class WaitMovieDialog : public QWidget {
public:
    virtual ~WaitMovieDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d22fc
// ADDRESS: FIRMWAREEXE 0x000d2318
WaitMovieDialog::~WaitMovieDialog() {}

class ProgressDialog : public QWidget {
public:
    virtual ~ProgressDialog();
};
// ADDRESS: FIRMWAREEXE 0x000d2e3c
// ADDRESS: FIRMWAREEXE 0x000d2e58
ProgressDialog::~ProgressDialog() {}

class NetworkWifi : public QWidget {
public:
    virtual ~NetworkWifi();
};
// ADDRESS: FIRMWAREEXE 0x000e1bc0
// ADDRESS: FIRMWAREEXE 0x000e1bdc
NetworkWifi::~NetworkWifi() {}

class OneLableDialog : public QWidget {
public:
    virtual ~OneLableDialog();
};
// ADDRESS: FIRMWAREEXE 0x000e4aa8
// ADDRESS: FIRMWAREEXE 0x000e4ac4
OneLableDialog::~OneLableDialog() {}

class Keyboard : public QWidget {
public:
    virtual ~Keyboard();
};
// ADDRESS: FIRMWAREEXE 0x000e5a44
// ADDRESS: FIRMWAREEXE 0x000e5a60
Keyboard::~Keyboard() {}

class NetworkEth : public QWidget {
public:
    virtual ~NetworkEth();
};
// ADDRESS: FIRMWAREEXE 0x0010bf88
// ADDRESS: FIRMWAREEXE 0x0010bfa4
NetworkEth::~NetworkEth() {}

class NetworkHot : public QWidget {
public:
    virtual ~NetworkHot();
};
// ADDRESS: FIRMWAREEXE 0x0010e8b0
// ADDRESS: FIRMWAREEXE 0x0010e8cc
NetworkHot::~NetworkHot() {}

class NetworkStatic : public QWidget {
public:
    virtual ~NetworkStatic();
};
// ADDRESS: FIRMWAREEXE 0x001128f4
// ADDRESS: FIRMWAREEXE 0x00112910
NetworkStatic::~NetworkStatic() {}

class SetTempDialog : public QWidget {
public:
    virtual ~SetTempDialog();
};
// ADDRESS: FIRMWAREEXE 0x001178d4
// ADDRESS: FIRMWAREEXE 0x001178f0
SetTempDialog::~SetTempDialog() {}

class SelectFilament : public QWidget {
public:
    virtual ~SelectFilament();
};
// ADDRESS: FIRMWAREEXE 0x00119888
// ADDRESS: FIRMWAREEXE 0x001198a4
SelectFilament::~SelectFilament() {}

class LoadFilament : public QWidget {
public:
    virtual ~LoadFilament();
};
// ADDRESS: FIRMWAREEXE 0x0011bb44
// ADDRESS: FIRMWAREEXE 0x0011bb60
LoadFilament::~LoadFilament() {}

class UnloadFilament : public QWidget {
public:
    virtual ~UnloadFilament();
};
// ADDRESS: FIRMWAREEXE 0x0011fa0c
// ADDRESS: FIRMWAREEXE 0x0011fa28
UnloadFilament::~UnloadFilament() {}

class ClearFilament : public QWidget {
public:
    virtual ~ClearFilament();
};
// ADDRESS: FIRMWAREEXE 0x00121abc
// ADDRESS: FIRMWAREEXE 0x00121ad8
ClearFilament::~ClearFilament() {}

class FlashConfig : public QWidget {
public:
    virtual ~FlashConfig();
};
// ADDRESS: FIRMWAREEXE 0x00122574
// ADDRESS: FIRMWAREEXE 0x00122590
FlashConfig::~FlashConfig() {}

class Language : public QWidget {
public:
    virtual ~Language();
};
// ADDRESS: FIRMWAREEXE 0x00127130
// ADDRESS: FIRMWAREEXE 0x0012714c
Language::~Language() {}

class SetParameter : public QWidget {
public:
    virtual ~SetParameter();
};
// ADDRESS: FIRMWAREEXE 0x00128578
// ADDRESS: FIRMWAREEXE 0x00128594
SetParameter::~SetParameter() {}

class CloudDownLoadProgress : public QWidget {
public:
    virtual ~CloudDownLoadProgress();
};
// ADDRESS: FIRMWAREEXE 0x0012e30c
// ADDRESS: FIRMWAREEXE 0x0012e328
CloudDownLoadProgress::~CloudDownLoadProgress() {}

class Print : public QWidget {
public:
    virtual ~Print();
};
// ADDRESS: FIRMWAREEXE 0x00133598
// ADDRESS: FIRMWAREEXE 0x001335b4
Print::~Print() {}

class PolarConfig : public QWidget {
public:
    virtual ~PolarConfig();
};
// ADDRESS: FIRMWAREEXE 0x0015cc18
// ADDRESS: FIRMWAREEXE 0x0015cc34
PolarConfig::~PolarConfig() {}

class ShowCameraPicture : public QWidget {
public:
    virtual ~ShowCameraPicture();
};
// ADDRESS: FIRMWAREEXE 0x0016d7bc
// ADDRESS: FIRMWAREEXE 0x0016d7d8
ShowCameraPicture::~ShowCameraPicture() {}

class ShowBigPicture : public QWidget {
public:
    virtual ~ShowBigPicture();
};
// ADDRESS: FIRMWAREEXE 0x00176698
// ADDRESS: FIRMWAREEXE 0x001766b4
ShowBigPicture::~ShowBigPicture() {}

class PlayCameraVideo : public QWidget {
public:
    virtual ~PlayCameraVideo();
};
// ADDRESS: FIRMWAREEXE 0x00178a1c
// ADDRESS: FIRMWAREEXE 0x00178a38
PlayCameraVideo::~PlayCameraVideo() {}

class CustomTemp : public QWidget {
public:
    virtual ~CustomTemp();
};
// ADDRESS: FIRMWAREEXE 0x0017db04
// ADDRESS: FIRMWAREEXE 0x0017db20
CustomTemp::~CustomTemp() {}

class WaitTempArrive : public QWidget {
public:
    virtual ~WaitTempArrive();
};
// ADDRESS: FIRMWAREEXE 0x0017fbc4
// ADDRESS: FIRMWAREEXE 0x0017fbe0
WaitTempArrive::~WaitTempArrive() {}

class UpdateFirmwareDialog : public QWidget {
public:
    virtual ~UpdateFirmwareDialog();
};
// ADDRESS: FIRMWAREEXE 0x00180774
// ADDRESS: FIRMWAREEXE 0x00180790
UpdateFirmwareDialog::~UpdateFirmwareDialog() {}

class UpdateMainDialog : public QWidget {
public:
    virtual ~UpdateMainDialog();
};
// ADDRESS: FIRMWAREEXE 0x001826bc
// ADDRESS: FIRMWAREEXE 0x001826d8
UpdateMainDialog::~UpdateMainDialog() {}

class ShowFirmwareLogs : public QWidget {
public:
    virtual ~ShowFirmwareLogs();
};
// ADDRESS: FIRMWAREEXE 0x00184d68
// ADDRESS: FIRMWAREEXE 0x00184d84
ShowFirmwareLogs::~ShowFirmwareLogs() {}

class Scanner : public QWidget {
public:
    virtual ~Scanner();
};
// ADDRESS: FIRMWAREEXE 0x001862a0
// ADDRESS: FIRMWAREEXE 0x001862bc
Scanner::~Scanner() {}

class WeightAdjust : public QWidget {
public:
    virtual ~WeightAdjust();
};
// ADDRESS: FIRMWAREEXE 0x0018a774
// ADDRESS: FIRMWAREEXE 0x0018a790
WeightAdjust::~WeightAdjust() {}

class DelayDialog : public QWidget {
public:
    virtual ~DelayDialog();
};
// ADDRESS: FIRMWAREEXE 0x0018bcbc
// ADDRESS: FIRMWAREEXE 0x0018bcd8
DelayDialog::~DelayDialog() {}

class GuiderStart : public QWidget {
public:
    virtual ~GuiderStart();
};
// ADDRESS: FIRMWAREEXE 0x0018c7a8
// ADDRESS: FIRMWAREEXE 0x0018c7c4
GuiderStart::~GuiderStart() {}

class GuiderFilament : public QWidget {
public:
    virtual ~GuiderFilament();
};
// ADDRESS: FIRMWAREEXE 0x0018de98
// ADDRESS: FIRMWAREEXE 0x0018deb4
GuiderFilament::~GuiderFilament() {}

class GuiderLevelPrint : public QWidget {
public:
    virtual ~GuiderLevelPrint();
};
// ADDRESS: FIRMWAREEXE 0x00191e34
// ADDRESS: FIRMWAREEXE 0x00191e50
GuiderLevelPrint::~GuiderLevelPrint() {}

class GuiderPrintState : public QWidget {
public:
    virtual ~GuiderPrintState();
};
// ADDRESS: FIRMWAREEXE 0x0019754c
// ADDRESS: FIRMWAREEXE 0x00197568
GuiderPrintState::~GuiderPrintState() {}

class GuiderComplete : public QWidget {
public:
    virtual ~GuiderComplete();
};
// ADDRESS: FIRMWAREEXE 0x001982a0
// ADDRESS: FIRMWAREEXE 0x001982bc
GuiderComplete::~GuiderComplete() {}

class AutoCloseDialog : public QWidget {
public:
    virtual ~AutoCloseDialog();
};
// ADDRESS: FIRMWAREEXE 0x00198c30
// ADDRESS: FIRMWAREEXE 0x00198c4c
AutoCloseDialog::~AutoCloseDialog() {}

class License : public QWidget {
public:
    virtual ~License();
};
// ADDRESS: FIRMWAREEXE 0x001993f4
// ADDRESS: FIRMWAREEXE 0x00199410
License::~License() {}

class SetFanDialog : public QWidget {
public:
    virtual ~SetFanDialog();
};
// ADDRESS: FIRMWAREEXE 0x0019a98c
// ADDRESS: FIRMWAREEXE 0x0019a9a8
SetFanDialog::~SetFanDialog() {}

class MachineInfo : public QWidget {
public:
    virtual ~MachineInfo();
};
// ADDRESS: FIRMWAREEXE 0x001a1090
// ADDRESS: FIRMWAREEXE 0x001a10ac
MachineInfo::~MachineInfo() {}

class ChangeFilament : public QWidget {
public:
    virtual ~ChangeFilament();
};
// ADDRESS: FIRMWAREEXE 0x001a6c90
// ADDRESS: FIRMWAREEXE 0x001a6cac
ChangeFilament::~ChangeFilament() {}

class MaintenanceDialog : public QWidget {
public:
    virtual ~MaintenanceDialog();
};
// ADDRESS: FIRMWAREEXE 0x001a8080
// ADDRESS: FIRMWAREEXE 0x001a809c
MaintenanceDialog::~MaintenanceDialog() {}

class MakeImg : public QWidget {
public:
    virtual ~MakeImg();
};
// ADDRESS: FIRMWAREEXE 0x001a8a9c
// ADDRESS: FIRMWAREEXE 0x001a8ab8
MakeImg::~MakeImg() {}

class LcdProtect : public QWidget {
public:
    virtual ~LcdProtect();
};
// ADDRESS: FIRMWAREEXE 0x001aa0b0
// ADDRESS: FIRMWAREEXE 0x001aa0cc
LcdProtect::~LcdProtect() {}

class QrencodeApp : public QWidget {
public:
    virtual ~QrencodeApp();
};
// ADDRESS: FIRMWAREEXE 0x001ab088
// ADDRESS: FIRMWAREEXE 0x001ab0a4
QrencodeApp::~QrencodeApp() {}

class ExtruderTypeInfo : public QWidget {
public:
    virtual ~ExtruderTypeInfo();
};
// ADDRESS: FIRMWAREEXE 0x001e5af8
// ADDRESS: FIRMWAREEXE 0x001e5b14
ExtruderTypeInfo::~ExtruderTypeInfo() {}

class NetworkMode : public QWidget {
public:
    virtual ~NetworkMode();
};
// ADDRESS: FIRMWAREEXE 0x001e6a50
// ADDRESS: FIRMWAREEXE 0x001e6a6c
NetworkMode::~NetworkMode() {}

class TestQrencode : public QWidget {
public:
    virtual ~TestQrencode();
};
// ADDRESS: FIRMWAREEXE 0x0023489c
// ADDRESS: FIRMWAREEXE 0x002348b8
TestQrencode::~TestQrencode() {}

class CompletePrintDialog : public QWidget {
public:
    virtual ~CompletePrintDialog();
};
// ADDRESS: FIRMWAREEXE 0x00235680
// ADDRESS: FIRMWAREEXE 0x0023569c
CompletePrintDialog::~CompletePrintDialog() {}

class ErrorDialog : public QWidget {
public:
    virtual ~ErrorDialog();
};
// ADDRESS: FIRMWAREEXE 0x00236888
// ADDRESS: FIRMWAREEXE 0x002368a4
ErrorDialog::~ErrorDialog() {}

class GuiderWifi : public QWidget {
public:
    virtual ~GuiderWifi();
};
// ADDRESS: FIRMWAREEXE 0x00238fe4
// ADDRESS: FIRMWAREEXE 0x00239000
GuiderWifi::~GuiderWifi() {}

class GuiderQrencode : public QWidget {
public:
    virtual ~GuiderQrencode();
};
// ADDRESS: FIRMWAREEXE 0x0023f6a8
// ADDRESS: FIRMWAREEXE 0x0023f6c4
GuiderQrencode::~GuiderQrencode() {}

class DrawWidget : public QWidget {
public:
    virtual ~DrawWidget();
};
// ADDRESS: FIRMWAREEXE 0x002449d0
// ADDRESS: FIRMWAREEXE 0x002449ec
DrawWidget::~DrawWidget() {}

class ResumeDialog : public QWidget {
public:
    virtual ~ResumeDialog();
};
// ADDRESS: FIRMWAREEXE 0x00247b20
// ADDRESS: FIRMWAREEXE 0x00247b3c
ResumeDialog::~ResumeDialog() {}

class UncompressDialog : public QWidget {
public:
    virtual ~UncompressDialog();
};
// ADDRESS: FIRMWAREEXE 0x00251fc4
// ADDRESS: FIRMWAREEXE 0x00251fe0
UncompressDialog::~UncompressDialog() {}

class UncompressPrint : public QWidget {
public:
    virtual ~UncompressPrint();
};
// ADDRESS: FIRMWAREEXE 0x002528e8
// ADDRESS: FIRMWAREEXE 0x00252904
UncompressPrint::~UncompressPrint() {}

class RecoveryProgressDialog : public QWidget {
public:
    virtual ~RecoveryProgressDialog();
};
// ADDRESS: FIRMWAREEXE 0x0025341c
// ADDRESS: FIRMWAREEXE 0x00253438
RecoveryProgressDialog::~RecoveryProgressDialog() {}

class CancelDialog : public QWidget {
public:
    virtual ~CancelDialog();
};
// ADDRESS: FIRMWAREEXE 0x00253f98
// ADDRESS: FIRMWAREEXE 0x00253fb4
CancelDialog::~CancelDialog() {}

class WaitMovieBtn : public QWidget {
public:
    virtual ~WaitMovieBtn();
};
// ADDRESS: FIRMWAREEXE 0x0025c970
// ADDRESS: FIRMWAREEXE 0x0025c98c
WaitMovieBtn::~WaitMovieBtn() {}

class CloudSliceQueueDialog : public QWidget {
public:
    virtual ~CloudSliceQueueDialog();
};
// ADDRESS: FIRMWAREEXE 0x00263e90
// ADDRESS: FIRMWAREEXE 0x00263eac
CloudSliceQueueDialog::~CloudSliceQueueDialog() {}

class CloudSliceProgressDialog : public QWidget {
public:
    virtual ~CloudSliceProgressDialog();
};
// ADDRESS: FIRMWAREEXE 0x00264c04
// ADDRESS: FIRMWAREEXE 0x00264c20
CloudSliceProgressDialog::~CloudSliceProgressDialog() {}

class CloudTaskLoadingDialog : public QWidget {
public:
    virtual ~CloudTaskLoadingDialog();
};
// ADDRESS: FIRMWAREEXE 0x0026561c
// ADDRESS: FIRMWAREEXE 0x00265638
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() {}

class CloudDecompressingDialog : public QWidget {
public:
    virtual ~CloudDecompressingDialog();
};
// ADDRESS: FIRMWAREEXE 0x00265f04
// ADDRESS: FIRMWAREEXE 0x00265f20
CloudDecompressingDialog::~CloudDecompressingDialog() {}

class CommListenerBase {
public:
    virtual ~CommListenerBase();
    virtual void dataReceived(const char *data, int len, bool &ok);
    virtual void cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok);
};

class ServerListener : public QObject, public CommListenerBase {
public:
    virtual ~ServerListener();
    virtual void dataReceived(const char *data, int len, bool &ok);
    virtual void cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok);
};

// ADDRESS: FIRMWAREEXE 0x000fff28
void ServerListener::dataReceived(const char *data, int len, bool &ok) { (void)data; (void)len; (void)ok; }
// ADDRESS: FIRMWAREEXE 0x001020a0
void ServerListener::cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok) { (void)cmd; (void)id; (void)arg; (void)resp; (void)ok; }
