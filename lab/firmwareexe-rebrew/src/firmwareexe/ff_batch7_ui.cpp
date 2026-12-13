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

class QProgressBar : public QWidget {
public:
    void setValue(int value);
    void repaint();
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
// SYMBOL: _Z30BigCameraPictureCopyProgressCBii
void BigCameraPictureCopyProgressCB(int, int) {}

// ADDRESS: FIRMWAREEXE 0x001785e4
// SYMBOL: _Z25CameraVideoCopyProgressCBii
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
// SYMBOL: _ZN8Filament17on_unload_clickedEv
void Filament::on_unload_clicked() { initUnloadWidget(); }

// ADDRESS: FIRMWAREEXE 0x0008bd8c
// SYMBOL: _ZN8Filament15on_load_clickedEv
void Filament::on_load_clicked() { initLoadWidget(); }

// ADDRESS: FIRMWAREEXE 0x0008c3b8
// SYMBOL: _ZN8Filament16on_clear_clickedEv
void Filament::on_clear_clicked() { initClearWidget(); }

class LoadFilament : public QWidget {
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0011b8ac
// SYMBOL: _ZN12LoadFilament16on_close_clickedEv
void LoadFilament::on_close_clicked() { closeWidget(); }

class ChangeFilament : public QWidget {
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a69f8
// SYMBOL: _ZN14ChangeFilament16on_close_clickedEv
void ChangeFilament::on_close_clicked() { closeWidget(); }

class GuiderFilament : public QWidget {
public:
    void initWidget();
    void on_back2_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018d4a4
// SYMBOL: _ZN14GuiderFilament16on_back2_clickedEv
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
// SYMBOL: _ZN8MoreInfo22on_clearScreen_clickedEv
void MoreInfo::on_clearScreen_clicked() { ui->textEdit->clear(); }

// ADDRESS: FIRMWAREEXE 0x0008fd44
// SYMBOL: _ZN8MoreInfo16on_close_clickedEv
void MoreInfo::on_close_clicked() { close(); }

// ADDRESS: FIRMWAREEXE 0x0009009c
// SYMBOL: _ZN8MoreInfo15on_home_clickedEv
void MoreInfo::on_home_clicked() { m_serial->homeManager(true, true, true); }

// ADDRESS: FIRMWAREEXE 0x00091354
// SYMBOL: _ZN8MoreInfo19on_tempStop_clickedEv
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
// pad_00[4] then QProgressBar *progressBar at +4, and m_max at +0x18 in
// ff_batch11_dialogs.cpp. This TU's setLabelText dereferences +8 and
// setButtonText +12 through its own view -- neither matches that single
// +4 slot, so keep the verified offsets and name the slots by their use
// here rather than claiming the canonical widget type. setValue below
// uses the canonical +4 progressBar / +0x18 m_max pair.
struct UiProgress {
    void *p0;
    QProgressBar *progressBar; // +4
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
// SYMBOL: _ZN12SelectDialog12setLabelTextE7QString
void SelectDialog::setLabelText(QString text) { ui->label12->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000cf184
// SYMBOL: _ZN12SelectDialog16on_close_clickedEv
void SelectDialog::on_close_clicked() { close(); }

class WaitMovieDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000d2128
// SYMBOL: _ZN15WaitMovieDialog12setLabelTextE7QString
void WaitMovieDialog::setLabelText(QString text) { ui->label->setText(text); }

class ProgressDialog : public QWidget {
public:
    UiProgress *ui; // +0x14
    int m_max;      // +0x18
    void setButtonText(QString text);
    void setLabelText(QString text);
    void on_ok_clicked();
    void setValue(int value);
};

// ADDRESS: FIRMWAREEXE 0x000d2a4c
// SYMBOL: _ZN14ProgressDialog13setButtonTextE7QString
void ProgressDialog::setButtonText(QString text) { ui->btn->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2a54
// SYMBOL: _ZN14ProgressDialog12setLabelTextE7QString
void ProgressDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2a5c
// SYMBOL: _ZN14ProgressDialog8setValueEi
void ProgressDialog::setValue(int value)
{
    int percent;
    if (m_max > value) {
        percent = (int)((float)value / (float)m_max * 100.0f);
        if (percent <= 0)
            return;
    } else if (m_max == value) {
        percent = 100;
    } else {
        percent = 1;
    }
    ui->progressBar->setValue(percent);
    ui->progressBar->repaint();
}

// ADDRESS: FIRMWAREEXE 0x000d2ab0
// SYMBOL: _ZN14ProgressDialog13on_ok_clickedEv
void ProgressDialog::on_ok_clicked() { close(); }

class OneLableDialog : public QWidget {
public:
    UiLabel4 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000e48e0
// SYMBOL: _ZN14OneLableDialog12setLabelTextE7QString
void OneLableDialog::setLabelText(QString text) { ui->label->setText(text); }

class CloudDownLoadProgress : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void setTitle(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0012debc
// SYMBOL: _ZN21CloudDownLoadProgress12setLabelTextE7QString
void CloudDownLoadProgress::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0012dec4
// SYMBOL: _ZN21CloudDownLoadProgress8setTitleE7QString
void CloudDownLoadProgress::setTitle(QString text) { ui->label12->setText(text); }

class PolarConfig : public QWidget {
public:
    void polarSwitch();
    void on_polarSelectShowBtn_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0015da34
// SYMBOL: _ZN11PolarConfig29on_polarSelectShowBtn_clickedEv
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
// SYMBOL: _ZN14ShowBigPicture15on_back_clickedEv
void ShowBigPicture::on_back_clicked() { close(); }

// ADDRESS: FIRMWAREEXE 0x001760ac
// SYMBOL: _ZN14ShowBigPicture12copyFinishedEv
void ShowBigPicture::copyFinished() { sig_copySuccessful(); }

// ADDRESS: FIRMWAREEXE 0x001760b0
// SYMBOL: _ZN14ShowBigPicture8copyFailEv
void ShowBigPicture::copyFail() { sig_copyFailed(); }

class UpdateFirmwareDialog : public QWidget {
public:
    UiUpdateFirmware *ui; // +0x14
    void setDescription(QString text);
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001804e8
// SYMBOL: _ZN20UpdateFirmwareDialog14setDescriptionE7QString
void UpdateFirmwareDialog::setDescription(QString text) { ui->desc->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0018053c
// SYMBOL: _ZN20UpdateFirmwareDialog17on_cancel_clickedEv
void UpdateFirmwareDialog::on_cancel_clicked() { close(); }

class ShowFirmwareLogs : public QWidget {
public:
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00184ba4
// SYMBOL: _ZN16ShowFirmwareLogs15on_back_clickedEv
void ShowFirmwareLogs::on_back_clicked() { close(); }

class Scanner : public QWidget {
public:
    void on_clear_pressed();
    void on_lineEdit_pressed();
};

// ADDRESS: FIRMWAREEXE 0x001860d0
// SYMBOL: _ZN7Scanner19on_lineEdit_pressedEv
void Scanner::on_lineEdit_pressed() { on_clear_pressed(); }

class WeightAdjust : public QWidget {
public:
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00189974
// SYMBOL: _ZN12WeightAdjust16on_close_clickedEv
void WeightAdjust::on_close_clicked() { close(); }

class DelayDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018b8b0
// SYMBOL: _ZN11DelayDialog12setLabelTextE7QString
void DelayDialog::setLabelText(QString text) { ui->label12->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0018bb18
// SYMBOL: _ZN11DelayDialog16on_close_clickedEv
void DelayDialog::on_close_clicked() { close(); }

class GuiderPrintState : public QWidget {
public:
    UiGuiderPrintState *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0019736c
// SYMBOL: _ZN16GuiderPrintState12setLabelTextE7QString
void GuiderPrintState::setLabelText(QString text) { ui->label->setText(text); }

class AutoCloseDialog : public QWidget {
public:
    UiLabel4 *ui; // +0x14
    void setLabelText(QString text);
    void autoClose();
};

// ADDRESS: FIRMWAREEXE 0x00198a64
// SYMBOL: _ZN15AutoCloseDialog12setLabelTextE7QString
void AutoCloseDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x00198a6c
// SYMBOL: _ZN15AutoCloseDialog9autoCloseEv
void AutoCloseDialog::autoClose() { close(); }

class SetFanDialog : public QWidget {
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0019a3d4
// SYMBOL: _ZN12SetFanDialog21on_toolButton_clickedEv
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
// SYMBOL: _ZN17MaintenanceDialog15on_next_clickedEv
void MaintenanceDialog::on_next_clicked()
{
    page = MAINT_PAGE_1;
    setMaintenanceText(MAINT_PAGE_1);
}

// ADDRESS: FIRMWAREEXE 0x001a7eb4
// SYMBOL: _ZN17MaintenanceDialog16on_close_clickedEv
void MaintenanceDialog::on_close_clicked() { close(); }

// ADDRESS: FIRMWAREEXE 0x001a7eb8
// SYMBOL: _ZN17MaintenanceDialog19on_previous_clickedEv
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
// SYMBOL: _ZN17GlobalApplication9onTimeOutEv
void GlobalApplication::onTimeOut() { g_mainWindow->lowerLcdDisplay(); }

class QrencodeApp : public QWidget {
public:
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001aa5b8
// SYMBOL: _ZN11QrencodeApp15on_back_clickedEv
void QrencodeApp::on_back_clicked() { close(); }

class ExtruderTypeInfo : public QWidget {
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e5534
// SYMBOL: _ZN16ExtruderTypeInfo21on_toolButton_clickedEv
void ExtruderTypeInfo::on_toolButton_clicked() { close(); }

class NetworkMode : public QWidget {
public:
    UiNetworkMode *ui; // +0x14
    void createPrintId();
    void enableSwitch();
    void on_reflash_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e68a0
// SYMBOL: _ZN11NetworkMode12enableSwitchEv
void NetworkMode::enableSwitch() { ui->switchBtn->setEnabled(true); }

// ADDRESS: FIRMWAREEXE 0x001e68ac
// SYMBOL: _ZN11NetworkMode18on_reflash_clickedEv
void NetworkMode::on_reflash_clicked() { createPrintId(); }

class ResumeDialog : public QWidget {
public:
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0024797c
// SYMBOL: _ZN12ResumeDialog16on_close_clickedEv
void ResumeDialog::on_close_clicked() { close(); }

class UncompressDialog : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00251df0
// SYMBOL: _ZN16UncompressDialog12setLabelTextE7QString
void UncompressDialog::setLabelText(QString text) { ui->label->setText(text); }

class UncompressPrint : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00252714
// SYMBOL: _ZN15UncompressPrint12setLabelTextE7QString
void UncompressPrint::setLabelText(QString text) { ui->label->setText(text); }

struct UiRecoveryProgress {
    void *p0;
    QProgressBar *progressBar; // +4
    QLabel *label; // +8
};

class RecoveryProgressDialog : public QWidget {
public:
    UiRecoveryProgress *ui; // +0x14
    int m_max;              // +0x18
    void setLabelText(QString text);
    void setValue(int value);
};

// ADDRESS: FIRMWAREEXE 0x00253038
// SYMBOL: _ZN22RecoveryProgressDialog12setLabelTextE7QString
void RecoveryProgressDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x00253040
// SYMBOL: _ZN22RecoveryProgressDialog8setValueEi
void RecoveryProgressDialog::setValue(int value)
{
    int percent;
    if (m_max > value) {
        percent = (int)((float)value / (float)m_max * 100.0f);
        if (percent <= 0)
            return;
    } else if (m_max == value) {
        percent = 100;
    } else {
        percent = 1;
    }
    ui->progressBar->setValue(percent);
    ui->progressBar->repaint();
}

class WaitMovieBtn : public QWidget {
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0025c798
// SYMBOL: _ZN12WaitMovieBtn12setLabelTextE7QString
void WaitMovieBtn::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0025c7a0
// SYMBOL: _ZN12WaitMovieBtn16on_close_clickedEv
void WaitMovieBtn::on_close_clicked() { close(); }
