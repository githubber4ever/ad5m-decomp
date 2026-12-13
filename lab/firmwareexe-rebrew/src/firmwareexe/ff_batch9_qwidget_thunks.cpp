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
// 0x00049128
// 0x00049144
MainWindow::~MainWindow() {}

class Home : public QWidget {
public:
    virtual ~Home();
};
// 0x00062484
// 0x000624a0
Home::~Home() {}

class ShowFileList : public QWidget {
public:
    virtual ~ShowFileList();
};
// 0x00068ae4
// 0x00068b00
ShowFileList::~ShowFileList() {}

class Settings : public QWidget {
public:
    virtual ~Settings();
};
// 0x0007d428
// 0x0007d444
Settings::~Settings() {}

class Filament : public QWidget {
public:
    virtual ~Filament();
};
// 0x0008b634
// 0x0008b650
Filament::~Filament() {}

class MoreInfo : public QWidget {
public:
    virtual ~MoreInfo();
};
// 0x00092530
// 0x0009254c
MoreInfo::~MoreInfo() {}

class PreBuild : public QWidget {
public:
    virtual ~PreBuild();
};
// 0x0009ba38
// 0x0009ba54
PreBuild::~PreBuild() {}

class SelectDialog : public QWidget {
public:
    virtual ~SelectDialog();
};
// 0x000cf328
// 0x000cf344
SelectDialog::~SelectDialog() {}

class ConfirmDialog : public QWidget {
public:
    virtual ~ConfirmDialog();
};
// 0x000d0688
// 0x000d06a4
ConfirmDialog::~ConfirmDialog() {}

class PrintCompleteDialog : public QWidget {
public:
    virtual ~PrintCompleteDialog();
};
// 0x000d1660
// 0x000d167c
PrintCompleteDialog::~PrintCompleteDialog() {}

class WaitMovieDialog : public QWidget {
public:
    virtual ~WaitMovieDialog();
};
// 0x000d22fc
// 0x000d2318
WaitMovieDialog::~WaitMovieDialog() {}

class ProgressDialog : public QWidget {
public:
    virtual ~ProgressDialog();
};
// 0x000d2e3c
// 0x000d2e58
ProgressDialog::~ProgressDialog() {}

class NetworkWifi : public QWidget {
public:
    virtual ~NetworkWifi();
};
// 0x000e1bc0
// 0x000e1bdc
NetworkWifi::~NetworkWifi() {}

class OneLableDialog : public QWidget {
public:
    virtual ~OneLableDialog();
};
// 0x000e4aa8
// 0x000e4ac4
OneLableDialog::~OneLableDialog() {}

class Keyboard : public QWidget {
public:
    virtual ~Keyboard();
};
// 0x000e5a44
// 0x000e5a60
Keyboard::~Keyboard() {}

class NetworkEth : public QWidget {
public:
    virtual ~NetworkEth();
};
// 0x0010bf88
// 0x0010bfa4
NetworkEth::~NetworkEth() {}

class NetworkHot : public QWidget {
public:
    virtual ~NetworkHot();
};
// 0x0010e8b0
// 0x0010e8cc
NetworkHot::~NetworkHot() {}

class NetworkStatic : public QWidget {
public:
    virtual ~NetworkStatic();
};
// 0x001128f4
// 0x00112910
NetworkStatic::~NetworkStatic() {}

class SetTempDialog : public QWidget {
public:
    virtual ~SetTempDialog();
};
// 0x001178d4
// 0x001178f0
SetTempDialog::~SetTempDialog() {}

class SelectFilament : public QWidget {
public:
    virtual ~SelectFilament();
};
// 0x00119888
// 0x001198a4
SelectFilament::~SelectFilament() {}

class LoadFilament : public QWidget {
public:
    virtual ~LoadFilament();
};
// 0x0011bb44
// 0x0011bb60
LoadFilament::~LoadFilament() {}

class UnloadFilament : public QWidget {
public:
    virtual ~UnloadFilament();
};
// 0x0011fa0c
// 0x0011fa28
UnloadFilament::~UnloadFilament() {}

class ClearFilament : public QWidget {
public:
    virtual ~ClearFilament();
};
// 0x00121abc
// 0x00121ad8
ClearFilament::~ClearFilament() {}

class FlashConfig : public QWidget {
public:
    virtual ~FlashConfig();
};
// 0x00122574
// 0x00122590
FlashConfig::~FlashConfig() {}

class Language : public QWidget {
public:
    virtual ~Language();
};
// 0x00127130
// 0x0012714c
Language::~Language() {}

class SetParameter : public QWidget {
public:
    virtual ~SetParameter();
};
// 0x00128578
// 0x00128594
SetParameter::~SetParameter() {}

class CloudDownLoadProgress : public QWidget {
public:
    virtual ~CloudDownLoadProgress();
};
// 0x0012e30c
// 0x0012e328
CloudDownLoadProgress::~CloudDownLoadProgress() {}

class Print : public QWidget {
public:
    virtual ~Print();
};
// 0x00133598
// 0x001335b4
Print::~Print() {}

class PolarConfig : public QWidget {
public:
    virtual ~PolarConfig();
};
// 0x0015cc18
// 0x0015cc34
PolarConfig::~PolarConfig() {}

class ShowCameraPicture : public QWidget {
public:
    virtual ~ShowCameraPicture();
};
// 0x0016d7bc
// 0x0016d7d8
ShowCameraPicture::~ShowCameraPicture() {}

class ShowBigPicture : public QWidget {
public:
    virtual ~ShowBigPicture();
};
// 0x00176698
// 0x001766b4
ShowBigPicture::~ShowBigPicture() {}

class PlayCameraVideo : public QWidget {
public:
    virtual ~PlayCameraVideo();
};
// 0x00178a1c
// 0x00178a38
PlayCameraVideo::~PlayCameraVideo() {}

class CustomTemp : public QWidget {
public:
    virtual ~CustomTemp();
};
// 0x0017db04
// 0x0017db20
CustomTemp::~CustomTemp() {}

class WaitTempArrive : public QWidget {
public:
    virtual ~WaitTempArrive();
};
// 0x0017fbc4
// 0x0017fbe0
WaitTempArrive::~WaitTempArrive() {}

class UpdateFirmwareDialog : public QWidget {
public:
    virtual ~UpdateFirmwareDialog();
};
// 0x00180774
// 0x00180790
UpdateFirmwareDialog::~UpdateFirmwareDialog() {}

class UpdateMainDialog : public QWidget {
public:
    virtual ~UpdateMainDialog();
};
// 0x001826bc
// 0x001826d8
UpdateMainDialog::~UpdateMainDialog() {}

class ShowFirmwareLogs : public QWidget {
public:
    virtual ~ShowFirmwareLogs();
};
// 0x00184d68
// 0x00184d84
ShowFirmwareLogs::~ShowFirmwareLogs() {}

class Scanner : public QWidget {
public:
    virtual ~Scanner();
};
// 0x001862a0
// 0x001862bc
Scanner::~Scanner() {}

class WeightAdjust : public QWidget {
public:
    virtual ~WeightAdjust();
};
// 0x0018a774
// 0x0018a790
WeightAdjust::~WeightAdjust() {}

class DelayDialog : public QWidget {
public:
    virtual ~DelayDialog();
};
// 0x0018bcbc
// 0x0018bcd8
DelayDialog::~DelayDialog() {}

class GuiderStart : public QWidget {
public:
    virtual ~GuiderStart();
};
// 0x0018c7a8
// 0x0018c7c4
GuiderStart::~GuiderStart() {}

class GuiderFilament : public QWidget {
public:
    virtual ~GuiderFilament();
};
// 0x0018de98
// 0x0018deb4
GuiderFilament::~GuiderFilament() {}

class GuiderLevelPrint : public QWidget {
public:
    virtual ~GuiderLevelPrint();
};
// 0x00191e34
// 0x00191e50
GuiderLevelPrint::~GuiderLevelPrint() {}

class GuiderPrintState : public QWidget {
public:
    virtual ~GuiderPrintState();
};
// 0x0019754c
// 0x00197568
GuiderPrintState::~GuiderPrintState() {}

class GuiderComplete : public QWidget {
public:
    virtual ~GuiderComplete();
};
// 0x001982a0
// 0x001982bc
GuiderComplete::~GuiderComplete() {}

class AutoCloseDialog : public QWidget {
public:
    virtual ~AutoCloseDialog();
};
// 0x00198c30
// 0x00198c4c
AutoCloseDialog::~AutoCloseDialog() {}

class License : public QWidget {
public:
    virtual ~License();
};
// 0x001993f4
// 0x00199410
License::~License() {}

class SetFanDialog : public QWidget {
public:
    virtual ~SetFanDialog();
};
// 0x0019a98c
// 0x0019a9a8
SetFanDialog::~SetFanDialog() {}

class MachineInfo : public QWidget {
public:
    virtual ~MachineInfo();
};
// 0x001a1090
// 0x001a10ac
MachineInfo::~MachineInfo() {}

class ChangeFilament : public QWidget {
public:
    virtual ~ChangeFilament();
};
// 0x001a6c90
// 0x001a6cac
ChangeFilament::~ChangeFilament() {}

class MaintenanceDialog : public QWidget {
public:
    virtual ~MaintenanceDialog();
};
// 0x001a8080
// 0x001a809c
MaintenanceDialog::~MaintenanceDialog() {}

class MakeImg : public QWidget {
public:
    virtual ~MakeImg();
};
// 0x001a8a9c
// 0x001a8ab8
MakeImg::~MakeImg() {}

class LcdProtect : public QWidget {
public:
    virtual ~LcdProtect();
};
// 0x001aa0b0
// 0x001aa0cc
LcdProtect::~LcdProtect() {}

class QrencodeApp : public QWidget {
public:
    virtual ~QrencodeApp();
};
// 0x001ab088
// 0x001ab0a4
QrencodeApp::~QrencodeApp() {}

class ExtruderTypeInfo : public QWidget {
public:
    virtual ~ExtruderTypeInfo();
};
// 0x001e5af8
// 0x001e5b14
ExtruderTypeInfo::~ExtruderTypeInfo() {}

class NetworkMode : public QWidget {
public:
    virtual ~NetworkMode();
};
// 0x001e6a50
// 0x001e6a6c
NetworkMode::~NetworkMode() {}

class TestQrencode : public QWidget {
public:
    virtual ~TestQrencode();
};
// 0x0023489c
// 0x002348b8
TestQrencode::~TestQrencode() {}

class CompletePrintDialog : public QWidget {
public:
    virtual ~CompletePrintDialog();
};
// 0x00235680
// 0x0023569c
CompletePrintDialog::~CompletePrintDialog() {}

class ErrorDialog : public QWidget {
public:
    virtual ~ErrorDialog();
};
// 0x00236888
// 0x002368a4
ErrorDialog::~ErrorDialog() {}

class GuiderWifi : public QWidget {
public:
    virtual ~GuiderWifi();
};
// 0x00238fe4
// 0x00239000
GuiderWifi::~GuiderWifi() {}

class GuiderQrencode : public QWidget {
public:
    virtual ~GuiderQrencode();
};
// 0x0023f6a8
// 0x0023f6c4
GuiderQrencode::~GuiderQrencode() {}

class DrawWidget : public QWidget {
public:
    virtual ~DrawWidget();
};
// 0x002449d0
// 0x002449ec
DrawWidget::~DrawWidget() {}

class ResumeDialog : public QWidget {
public:
    virtual ~ResumeDialog();
};
// 0x00247b20
// 0x00247b3c
ResumeDialog::~ResumeDialog() {}

class UncompressDialog : public QWidget {
public:
    virtual ~UncompressDialog();
};
// 0x00251fc4
// 0x00251fe0
UncompressDialog::~UncompressDialog() {}

class UncompressPrint : public QWidget {
public:
    virtual ~UncompressPrint();
};
// 0x002528e8
// 0x00252904
UncompressPrint::~UncompressPrint() {}

class RecoveryProgressDialog : public QWidget {
public:
    virtual ~RecoveryProgressDialog();
};
// 0x0025341c
// 0x00253438
RecoveryProgressDialog::~RecoveryProgressDialog() {}

class CancelDialog : public QWidget {
public:
    virtual ~CancelDialog();
};
// 0x00253f98
// 0x00253fb4
CancelDialog::~CancelDialog() {}

class WaitMovieBtn : public QWidget {
public:
    virtual ~WaitMovieBtn();
};
// 0x0025c970
// 0x0025c98c
WaitMovieBtn::~WaitMovieBtn() {}

class CloudSliceQueueDialog : public QWidget {
public:
    virtual ~CloudSliceQueueDialog();
};
// 0x00263e90
// 0x00263eac
CloudSliceQueueDialog::~CloudSliceQueueDialog() {}

class CloudSliceProgressDialog : public QWidget {
public:
    virtual ~CloudSliceProgressDialog();
};
// 0x00264c04
// 0x00264c20
CloudSliceProgressDialog::~CloudSliceProgressDialog() {}

class CloudTaskLoadingDialog : public QWidget {
public:
    virtual ~CloudTaskLoadingDialog();
};
// 0x0026561c
// 0x00265638
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() {}

class CloudDecompressingDialog : public QWidget {
public:
    virtual ~CloudDecompressingDialog();
};
// 0x00265f04
// 0x00265f20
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

// 0x000fff28
void ServerListener::dataReceived(const char *data, int len, bool &ok) { (void)data; (void)len; (void)ok; }
// 0x001020a0
void ServerListener::cmdReceived(const std::string &cmd, int id, const std::string &arg, std::string &resp, bool &ok) { (void)cmd; (void)id; (void)arg; (void)resp; (void)ok; }
