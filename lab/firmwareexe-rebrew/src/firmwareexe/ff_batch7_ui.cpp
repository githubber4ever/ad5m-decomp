#include <stdint.h>

class QString {
public:
    void *d;
    ~QString();
};

class QWidget {
public:
    uint8_t pad[0x14];
    bool close();
    void setEnabled(bool enable);
};

class QLabel : public QWidget {
public:
    void setText(const QString &text);
};

class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
};

class QTextEdit : public QWidget {
public:
    void clear();
    void setText(const QString &text);
};

class SerialObject {
public:
    void setNozzleHeat(int temp);
    void homeManager(bool x, bool y, bool z);
};

class MainWindow {
public:
    void lowerLcdDisplay();
};

extern MainWindow *g_mainWindow;

// ============================================================
// Free UI progress callbacks
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00175f78
void BigCameraPictureCopyProgressCB(int, int) {}

// ADDRESS: FIRMWAREEXE 0x001785e4
void CameraVideoCopyProgressCB(int, int) {}

// ============================================================
// Filament / LoadFilament / ChangeFilament / GuiderFilament
// ============================================================

class Filament : public QWidget {
public:
    void initUnloadWidget();
    void initLoadWidget();
    void initClearWidget();
    void on_unload_clicked();
    void on_load_clicked();
    void on_clear_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0008b9f0
void Filament::on_unload_clicked() { initUnloadWidget(); }

// ADDRESS: FIRMWAREEXE 0x0008bd8c
void Filament::on_load_clicked() { initLoadWidget(); }

// ADDRESS: FIRMWAREEXE 0x0008c3b8
void Filament::on_clear_clicked() { initClearWidget(); }

class LoadFilament : public QWidget {
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0011b8ac
void LoadFilament::on_close_clicked() { closeWidget(); }

class ChangeFilament : public QWidget {
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a69f8
void ChangeFilament::on_close_clicked() { closeWidget(); }

class GuiderFilament : public QWidget {
public:
    void initWidget();
    void on_back2_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018d4a4
void GuiderFilament::on_back2_clicked() { initWidget(); }

// ============================================================
// MoreInfo
// ============================================================

// Ui::MoreInfo textEdit verified at +8 in ff_batch11_moreinfo.cpp
// (pad_00[0x08]; textEdit at 0x08) and ff_batch9_final_o2.cpp
// (btnEnv at +0x40 in the full Ui). Only +8 is used by this TU.
struct MoreInfoUi {
    void *p0;
    void *p4;
    QTextEdit *textEdit; // +8
};

class MoreInfo : public QWidget {
public:
    MoreInfoUi *ui;        // +0x14
    SerialObject *m_serial; // +0x18
    void on_clearScreen_clicked();
    void on_close_clicked();
    void on_home_clicked();
    void on_tempStop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0008e3b4
void MoreInfo::on_clearScreen_clicked() { ui->textEdit->clear(); }

// ADDRESS: FIRMWAREEXE 0x0008fd44
void MoreInfo::on_close_clicked() { close(); }

// ADDRESS: FIRMWAREEXE 0x0009009c
void MoreInfo::on_home_clicked() { m_serial->homeManager(true, true, true); }

// ADDRESS: FIRMWAREEXE 0x00091354
void MoreInfo::on_tempStop_clicked() { m_serial->setNozzleHeat(0); }

// ============================================================
// Dialogs: SelectDialog, WaitMovieDialog, ProgressDialog, OneLableDialog,
//          CloudDownLoadProgress, UpdateFirmwareDialog, DelayDialog,
//          GuiderPrintState, AutoCloseDialog, UncompressDialog,
//          UncompressPrint, RecoveryProgressDialog, WaitMovieBtn
// ============================================================

// Ui view structs: only the widgets actually dereferenced by this TU are
// named (inferred owners differ per dialog). Pointer slots keep their
// verified offsets; p0/p4 are unnamed widget pointers in Ui::* layouts.
struct UiLabel4 {
    void *p0;
    QLabel *label; // +4
};

struct UiLabel8 {
    void *p0;
    void *p4;
    QLabel *label; // +8
    QLabel *label12; // +12
};

// Canonical ProgressDialog Ui (ff_batch11_dialogs.cpp Ui::ProgressDialog):
// pad_00[4] then QProgressBar *progressBar at +4. This TU's setLabelText
// dereferences +8 and setButtonText +12 through its own view -- neither
// matches that single +4 slot, so keep the verified offsets and name the
// slots by their use here rather than claiming the canonical widget type.
struct UiProgress {
    void *p0;
    void *p4;
    QLabel *label; // +8
    QAbstractButton *btn; // +12
};

struct UiUpdateFirmware {
    void *p[6];
    QTextEdit *desc; // +24
};

struct UiGuiderPrintState {
    void *p[8];
    QLabel *label; // +32
};

struct UiNetworkMode {
    void *p[4];
    QWidget *switchBtn; // +16
};

class SelectDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000cf164
void SelectDialog::setLabelText(QString text) { ui->label12->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000cf184
void SelectDialog::on_close_clicked() { close(); }

class WaitMovieDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000d2128
void WaitMovieDialog::setLabelText(QString text) { ui->label->setText(text); }

class ProgressDialog : public QWidget {
public:
    UiProgress *ui; // +0x14
    void setButtonText(QString text);
    void setLabelText(QString text);
    void on_ok_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000d2a4c
void ProgressDialog::setButtonText(QString text) { ui->btn->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2a54
void ProgressDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2ab0
void ProgressDialog::on_ok_clicked() { close(); }

class OneLableDialog : public QWidget {
public:
    UiLabel4 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000e48e0
void OneLableDialog::setLabelText(QString text) { ui->label->setText(text); }

class CloudDownLoadProgress : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void setTitle(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0012debc
void CloudDownLoadProgress::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0012dec4
void CloudDownLoadProgress::setTitle(QString text) { ui->label12->setText(text); }

class PolarConfig : public QWidget {
public:
    void polarSwitch();
    void on_polarSelectShowBtn_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0015da34
void PolarConfig::on_polarSelectShowBtn_clicked() { polarSwitch(); }

class ShowBigPicture : public QWidget {
public:
    void sig_copySuccessful();
    void sig_copyFailed();
    void on_back_clicked();
    void copyFinished();
    void copyFail();
};

// ADDRESS: FIRMWAREEXE 0x00175f7c
void ShowBigPicture::on_back_clicked() { close(); }

// ADDRESS: FIRMWAREEXE 0x001760ac
void ShowBigPicture::copyFinished() { sig_copySuccessful(); }

// ADDRESS: FIRMWAREEXE 0x001760b0
void ShowBigPicture::copyFail() { sig_copyFailed(); }

class UpdateFirmwareDialog : public QWidget {
public:
    UiUpdateFirmware *ui; // +0x14
    void setDescription(QString text);
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001804e8
void UpdateFirmwareDialog::setDescription(QString text) { ui->desc->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0018053c
void UpdateFirmwareDialog::on_cancel_clicked() { close(); }

class ShowFirmwareLogs : public QWidget {
public:
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00184ba4
void ShowFirmwareLogs::on_back_clicked() { close(); }

class Scanner : public QWidget {
public:
    void on_clear_pressed();
    void on_lineEdit_pressed();
};

// ADDRESS: FIRMWAREEXE 0x001860d0
void Scanner::on_lineEdit_pressed() { on_clear_pressed(); }

class WeightAdjust : public QWidget {
public:
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00189974
void WeightAdjust::on_close_clicked() { close(); }

class DelayDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018b8b0
void DelayDialog::setLabelText(QString text) { ui->label12->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0018bb18
void DelayDialog::on_close_clicked() { close(); }

class GuiderPrintState : public QWidget {
public:
    UiGuiderPrintState *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0019736c
void GuiderPrintState::setLabelText(QString text) { ui->label->setText(text); }

class AutoCloseDialog : public QWidget {
public:
    UiLabel4 *ui; // +0x14
    void setLabelText(QString text);
    void autoClose();
};

// ADDRESS: FIRMWAREEXE 0x00198a64
void AutoCloseDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x00198a6c
void AutoCloseDialog::autoClose() { close(); }

class SetFanDialog : public QWidget {
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0019a3d4
void SetFanDialog::on_toolButton_clicked() { close(); }

enum Enum_Maintenance_Page {
    MAINT_PAGE_0 = 0,
    MAINT_PAGE_1 = 1
};

class MaintenanceDialog : public QWidget {
public:
    void *ui;                   // +0x14
    void *pad18;                // +0x18
    Enum_Maintenance_Page page; // +0x1c
    void setMaintenanceText(Enum_Maintenance_Page p);
    void on_next_clicked();
    void on_close_clicked();
    void on_previous_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a7eac
void MaintenanceDialog::on_next_clicked()
{
    page = MAINT_PAGE_1;
    setMaintenanceText(MAINT_PAGE_1);
}

// ADDRESS: FIRMWAREEXE 0x001a7eb4
void MaintenanceDialog::on_close_clicked() { close(); }

// ADDRESS: FIRMWAREEXE 0x001a7eb8
void MaintenanceDialog::on_previous_clicked()
{
    page = MAINT_PAGE_0;
    setMaintenanceText(MAINT_PAGE_0);
}

class GlobalApplication {
public:
    void onTimeOut();
};

// ADDRESS: FIRMWAREEXE 0x001a9ce4
void GlobalApplication::onTimeOut() { g_mainWindow->lowerLcdDisplay(); }

class QrencodeApp : public QWidget {
public:
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001aa5b8
void QrencodeApp::on_back_clicked() { close(); }

class ExtruderTypeInfo : public QWidget {
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e5534
void ExtruderTypeInfo::on_toolButton_clicked() { close(); }

class NetworkMode : public QWidget {
public:
    UiNetworkMode *ui; // +0x14
    void createPrintId();
    void enableSwitch();
    void on_reflash_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e68a0
void NetworkMode::enableSwitch() { ui->switchBtn->setEnabled(true); }

// ADDRESS: FIRMWAREEXE 0x001e68ac
void NetworkMode::on_reflash_clicked() { createPrintId(); }

class ResumeDialog : public QWidget {
public:
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0024797c
void ResumeDialog::on_close_clicked() { close(); }

class UncompressDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00251df0
void UncompressDialog::setLabelText(QString text) { ui->label->setText(text); }

class UncompressPrint : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00252714
void UncompressPrint::setLabelText(QString text) { ui->label->setText(text); }

class RecoveryProgressDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00253038
void RecoveryProgressDialog::setLabelText(QString text) { ui->label->setText(text); }

class WaitMovieBtn : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0025c798
void WaitMovieBtn::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0025c7a0
void WaitMovieBtn::on_close_clicked() { close(); }
