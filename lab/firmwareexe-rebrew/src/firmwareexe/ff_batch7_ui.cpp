#include <stdint.h>

// Real Qt 4.8.6 QString when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp); stub fallback
// preserves RELOC matches under the default no-Qt cflags. Real
// QString is a single Data* (4B, ARM32), matching the stub. QWidget/
// QLabel/QProgressBar/QTextEdit stay stubs below: real QWidget is far
// larger than the 0x14 stub, which would shift every `ui` slot at
// +0x14 verified against asm, so those must not be swapped wholesale.
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#else
class QString {
public:
    void *d;
    ~QString();
};
#endif

class QWidget {
public:
    uint8_t pad[0x14];
    bool close();
    void setEnabled(bool enable);
};

class QDialog : public QWidget {
};
// TU boundary (consolidation review): VA-ordered batch TU, not one
// original class TU. Verified in firmwareExe .symtab (STT_FILE
// locals + nm -S): 52 bodies span 31 original TUs (filament.cpp
// 0x8b9f0..0x8c3b8, moreInfo.cpp 0x8e3b4..0x91354, selectDialog.cpp
// 0xcf164..0xcf184, progressdialog.cpp 0xd2a4c..0xd2ab0, ...,
// waitMovieBtn.cpp 0x25c798..0x25c7a0) -- each cluster is one
// class's small slots, disjoint from the next. Splitting per class
// needs new target files + rebrew-functions.toml rebinding
// (outside this lane's writable scope); bodies stay VA-ordered and
// grouped by owning class below. All 52 rows share one -O2 flag
// set; never merge -O0 ffsdk bodies here.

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
    // _ZN10MainWindow14instMainWindowE @0x006a1878 size 4 .bss (symtab);
    // no g_mainWindow symbol exists. onTimeOut loads 0x6a1878 then calls
    // lowerLcdDisplay (objdump 0x1a9ce4).
    static MainWindow *instMainWindow;
};


// ============================================================

// Ui::MoreInfo textEdit verified at +8 in ff_batch11_moreinfo.cpp
// (pad_00[0x08]; textEdit at 0x08) and ff_batch9_final_o2.cpp
// (btnEnv at +0x40 in the full Ui). Only +8 is used by this TU.
struct MoreInfoUi {
    uint8_t pad_00[0x08];
    QTextEdit *textEdit; // +8 (Ui::MoreInfo in ff_batch11_moreinfo.cpp)
};

// ============================================================

// Ui view structs: only the widgets actually dereferenced by this TU are
// named (inferred owners differ per dialog). Pointer slots keep their
// verified offsets; p0/p4 are unnamed widget pointers in Ui::* layouts.
struct UiLabel4 {
    uint8_t pad_00[0x04];
    QLabel *label_04; // +4
};

struct UiLabel8 {
    uint8_t pad_00[0x08];
    QLabel *label_08; // +8
    QLabel *label_0c; // +12
};

// Canonical ProgressDialog Ui (ff_batch11_dialogs.cpp Ui::ProgressDialog):
// pad_00[4] then QProgressBar *progressBar at +4, and m_max at +0x18 in
// ff_batch11_dialogs.cpp. This TU's setLabelText dereferences +8 and
// setButtonText +12 through its own view -- neither matches that single
// +4 slot, so keep the verified offsets (asm 0xd2a4c/0xd2a54: ldr [ui,#0xc]
// / [ui,#8]; setValue 0xd2a5c: [ui,#4] + m_max [this,#0x18]) and name the
// slots by offset rather than claiming the canonical widget type.
struct UiProgress {
    uint8_t pad_00[0x04];
    QProgressBar *progressBar; // +4
    QLabel *label_08; // +8
    QAbstractButton *btn_0c; // +12
};

struct UiUpdateFirmware {
    uint8_t pad_00[0x18];
    QTextEdit *desc; // +24 (0x1804e8: ldr [ui,#0x18])
};

struct UiGuiderPrintState {
    uint8_t pad_00[0x20];
    QLabel *label_20; // +32 (0x19736c: ldr [ui,#0x20])
};

struct UiNetworkMode {
    uint8_t pad_00[0x10];
    QWidget *btn_10; // +16 (0x1e68a0: ldr [ui,#0x10])
};

enum Enum_Maintenance_Page {
    MAINT_PAGE_0 = 0,
    MAINT_PAGE_1 = 1
};

struct UiRecoveryProgress {
    uint8_t pad_00[0x04];
    QProgressBar *progressBar; // +4
    QLabel *label_08; // +8
};

// ============================================================
// VA-ordered class clusters (ELF .symtab): unit sort key is its
// first ADDRESS VA; decl-only Ui structs/enum pinned above.
// Bases verified vs firmwareExe _ZTI* (12B si_class_type_info) +
// staticMetaObject superdata (16B; UND/B imports in .bss):
// QDialog-derived classes below have _ZTI base _ZTI7QDialog and
// superdata _ZN7QDialog16staticMetaObjectE @0x6a14c8 (.bss, 16B);
// in this TU LoadFilament, ChangeFilament, QrencodeApp keep
// _ZTI7QWidget (252B vtable, 61 slots vs QDialog 264B/64 slots;
// UnloadFilament also _ZTI7QWidget-based in binary, class stub
// lives in ff_batch9_qwidget_thunks.cpp). QDialog stub adds no members, so the
// +0x14 ui offsets (sizeof QWidget stub pad) are unchanged.
// ============================================================

class Filament : public QDialog { // _ZTI8Filament @0x3d60f8 base _ZTI7QDialog; SMO @0x3d6020 super QDialog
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

class MoreInfo : public QDialog { // _ZTI8MoreInfo @0x3d727c base _ZTI7QDialog; SMO @0x3d6218 super QDialog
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

class SelectDialog : public QDialog { // _ZTI12SelectDialog @0x3d847c base _ZTI7QDialog; SMO @0x3d83c0 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000cf164
// SYMBOL: _ZN12SelectDialog12setLabelTextE7QString
void SelectDialog::setLabelText(QString text) { ui->label_0c->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000cf184
// SYMBOL: _ZN12SelectDialog16on_close_clickedEv
void SelectDialog::on_close_clicked() { close(); }

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog @0x3d8a4c base _ZTI7QDialog; SMO @0x3d89d8 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000d2128
// SYMBOL: _ZN15WaitMovieDialog12setLabelTextE7QString
void WaitMovieDialog::setLabelText(QString text) { ui->label_08->setText(text); }

class ProgressDialog : public QDialog { // _ZTI14ProgressDialog @0x3d8c00 base _ZTI7QDialog; SMO @0x3d8b68 super QDialog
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
void ProgressDialog::setButtonText(QString text) { ui->btn_0c->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2a54
// SYMBOL: _ZN14ProgressDialog12setLabelTextE7QString
void ProgressDialog::setLabelText(QString text) { ui->label_08->setText(text); }

// ProgressDialog::setValue (0x000d2a5c, 82B): stock layout is
// float path cmp/bgt join with fallthrough return, else tail
// IT eq/moveq/beq/movs. Guard-at-end shape reproduces the head;
// the seq-cst signal fence in the else arm blocks GCC 4.9
// if-conversion to ITE so the then-store stays predicated with
// the branch retained (semantically a no-op; emits no code).
// ADDRESS: FIRMWAREEXE 0x000d2a5c
// SYMBOL: _ZN14ProgressDialog8setValueEi
void ProgressDialog::setValue(int value)
{
    int percent;
    if (m_max > value) {
        percent = (int)((float)value / (float)m_max * 100.0f);
    } else if (m_max == value) {
        percent = 100;
    } else {
        percent = 1;
        __atomic_signal_fence(__ATOMIC_SEQ_CST);
    }
    if (percent > 0) {
        ui->progressBar->setValue(percent);
        ui->progressBar->repaint();
    }
}

// ADDRESS: FIRMWAREEXE 0x000d2ab0
// SYMBOL: _ZN14ProgressDialog13on_ok_clickedEv
void ProgressDialog::on_ok_clicked() { close(); }

class OneLableDialog : public QDialog { // _ZTI14OneLableDialog @0x3d9650 base _ZTI7QDialog; SMO @0x3d95e0 super QDialog
public:
    UiLabel4 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000e48e0
// SYMBOL: _ZN14OneLableDialog12setLabelTextE7QString
void OneLableDialog::setLabelText(QString text) { ui->label_04->setText(text); }

class LoadFilament : public QWidget {
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0011b8ac
// SYMBOL: _ZN12LoadFilament16on_close_clickedEv
void LoadFilament::on_close_clicked() { closeWidget(); }

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress @0x3dcb88 base _ZTI7QDialog; SMO @0x3dcac0 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void setTitle(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0012debc
// SYMBOL: _ZN21CloudDownLoadProgress12setLabelTextE7QString
void CloudDownLoadProgress::setLabelText(QString text) { ui->label_08->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0012dec4
// SYMBOL: _ZN21CloudDownLoadProgress8setTitleE7QString
void CloudDownLoadProgress::setTitle(QString text) { ui->label_0c->setText(text); }

class PolarConfig : public QDialog { // _ZTI11PolarConfig @0x3de200 base _ZTI7QDialog; SMO @0x3de068 super QDialog
public:
    void polarSwitch();
    void on_polarSelectShowBtn_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0015da34
// SYMBOL: _ZN11PolarConfig29on_polarSelectShowBtn_clickedEv
void PolarConfig::on_polarSelectShowBtn_clicked() { polarSwitch(); }

// ADDRESS: FIRMWAREEXE 0x00175f78
// SYMBOL: _Z30BigCameraPictureCopyProgressCBii
void BigCameraPictureCopyProgressCB(int, int) {}

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture @0x3dee4c base _ZTI7QDialog; SMO @0x3decc0 super QDialog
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

// ADDRESS: FIRMWAREEXE 0x001785e4
// SYMBOL: _Z25CameraVideoCopyProgressCBii
void CameraVideoCopyProgressCB(int, int) {}

class UpdateFirmwareDialog : public QDialog { // _ZTI20UpdateFirmwareDialog @0x3df9d0 base _ZTI7QDialog; SMO @0x3df8d8 super QDialog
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

class ShowFirmwareLogs : public QDialog { // _ZTI16ShowFirmwareLogs @0x3dffac base _ZTI7QDialog; SMO @0x3dff10 super QDialog
public:
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00184ba4
// SYMBOL: _ZN16ShowFirmwareLogs15on_back_clickedEv
void ShowFirmwareLogs::on_back_clicked() { close(); }

class Scanner : public QDialog { // _ZTI7Scanner @0x3e01f8 base _ZTI7QDialog; SMO @0x3e00c8 super QDialog
public:
    void on_clear_pressed();
    void on_lineEdit_pressed();
};

// ADDRESS: FIRMWAREEXE 0x001860d0
// SYMBOL: _ZN7Scanner19on_lineEdit_pressedEv
void Scanner::on_lineEdit_pressed() { on_clear_pressed(); }

class WeightAdjust : public QDialog { // _ZTI12WeightAdjust @0x3e04dc base _ZTI7QDialog; SMO @0x3e0318 super QDialog
public:
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00189974
// SYMBOL: _ZN12WeightAdjust16on_close_clickedEv
void WeightAdjust::on_close_clicked() { close(); }

class DelayDialog : public QDialog { // _ZTI11DelayDialog @0x3e06d4 base _ZTI7QDialog; SMO @0x3e05f8 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018b8b0
// SYMBOL: _ZN11DelayDialog12setLabelTextE7QString
void DelayDialog::setLabelText(QString text) { ui->label_0c->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0018bb18
// SYMBOL: _ZN11DelayDialog16on_close_clickedEv
void DelayDialog::on_close_clicked() { close(); }

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament @0x3e0bf4 base _ZTI7QDialog; SMO @0x3e09e8 super QDialog
public:
    void initWidget();
    void on_back2_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018d4a4
// SYMBOL: _ZN14GuiderFilament16on_back2_clickedEv
void GuiderFilament::on_back2_clicked() { initWidget(); }

class GuiderPrintState : public QDialog { // _ZTI16GuiderPrintState @0x3e1348 base _ZTI7QDialog; SMO @0x3e1288 super QDialog
public:
    UiGuiderPrintState *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0019736c
// SYMBOL: _ZN16GuiderPrintState12setLabelTextE7QString
void GuiderPrintState::setLabelText(QString text) { ui->label_20->setText(text); }

class AutoCloseDialog : public QDialog { // _ZTI15AutoCloseDialog @0x3e16b4 base _ZTI7QDialog; SMO @0x3e1620 super QDialog
public:
    UiLabel4 *ui; // +0x14
    void setLabelText(QString text);
    void autoClose();
};

// ADDRESS: FIRMWAREEXE 0x00198a64
// SYMBOL: _ZN15AutoCloseDialog12setLabelTextE7QString
void AutoCloseDialog::setLabelText(QString text) { ui->label_04->setText(text); }

// ADDRESS: FIRMWAREEXE 0x00198a6c
// SYMBOL: _ZN15AutoCloseDialog9autoCloseEv
void AutoCloseDialog::autoClose() { close(); }

class SetFanDialog : public QDialog { // _ZTI12SetFanDialog @0x3e1b08 base _ZTI7QDialog; SMO @0x3e19e8 super QDialog
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0019a3d4
// SYMBOL: _ZN12SetFanDialog21on_toolButton_clickedEv
void SetFanDialog::on_toolButton_clicked() { close(); }

class ChangeFilament : public QWidget {
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a69f8
// SYMBOL: _ZN14ChangeFilament16on_close_clickedEv
void ChangeFilament::on_close_clicked() { closeWidget(); }

// Member evidence: ctor _ZN17MaintenanceDialogC1EP7QWidget @0x1a80a4
// stores Ui_MaintenanceDialog* at +0x14 (str r0,[r5,#20] @0x1a80ce,
// 20B alloc = sizeof Ui) and setMaintenanceText @0x1a7d9c reads it
// ([r4,#20] @0x1a7e04, then [ui,#4]/[ui,#8]/[ui,#12] setVisible) as
// Ui::MaintenanceDialog (nm _ZN20Ui_MaintenanceDialog7setupUiEP7QDialog
// @0x1a8305). on_next/previous store page enum at +0x1c
// (str r1,[r0,#28] @0x1a7eae/@0x1a7eba); +0x18 holds the QString
// null-rep singleton @0x6a1598 refcounted in ctor/setMaintenanceText,
// left as an opaque slot (no evidenced member name).
struct UiMaintenanceDialog {
    uint8_t pad_00[0x04];
    QWidget *widget_04; // +4 (setMaintenanceText [ui,#4])
    QWidget *widget_08; // +8 (setMaintenanceText [ui,#8])
    QWidget *widget_0c; // +12 (setMaintenanceText [ui,#12])
};

class MaintenanceDialog : public QDialog { // _ZTI17MaintenanceDialog @0x3e2fc4 base _ZTI7QDialog; SMO @0x3e2ed8 super QDialog
public:
    UiMaintenanceDialog *ui;    // +0x14
    void *pad_18;               // +0x18 (QString null-rep @0x6a1598 slot)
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

// Qt 4.8.6: QApplication : public QGuiApplication : public
// QCoreApplication : public QObject (UND in firmwareExe, from
// libQtGui/libQtCore). Former QWidget base was wrong: ctor
// _ZN17GlobalApplicationC1ERiPPc @0x1a9c20 (132B) calls
// UND _ZN12QApplicationC2ERiPPci (dynsym) via PLT,
// _ZTV17GlobalApplication is 68B/15 slots (QApplication-derived),
// and SMO superdata is _ZN12QApplication16staticMetaObjectE below.
// Stub chain adds no members, so onTimeOut codegen is unchanged.
// QCoreApplication derives from QObject in Qt 4.8.6 (vptr at +0,
// d_ptr at +4; _ZTV17GlobalApplication word1=_ZTI17GlobalApplication,
// word2=metaObject); declare the vptr so sizeof/offsets match.
// QGuiApplication intermediate (between QCoreApplication and
// QApplication) adds no members used here.
class QObject {
public:
    virtual ~QObject();
    void *d_ptr; // QObjectData* @+0x04 (after vptr)
};

class QCoreApplication : public QObject {
};

class QGuiApplication : public QCoreApplication {
};

class QApplication : public QGuiApplication {
};
// _ZTI17GlobalApplication @0x3e32f4 base _ZTI12QApplication; SMO @0x3e3260
// super _ZN12QApplication16staticMetaObjectE @0x6a1468; qt_meta_data_
// _ZL30qt_meta_data_GlobalApplication @0x3e3290: 1 method onTimeOut() slot.
class GlobalApplication : public QApplication {
public:
    void onTimeOut();
};

// ADDRESS: FIRMWAREEXE 0x001a9ce4
// SYMBOL: _ZN17GlobalApplication9onTimeOutEv
void GlobalApplication::onTimeOut() { MainWindow::instMainWindow->lowerLcdDisplay(); }

class QrencodeApp : public QWidget {
public:
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001aa5b8
// SYMBOL: _ZN11QrencodeApp15on_back_clickedEv
void QrencodeApp::on_back_clicked() { close(); }

class ExtruderTypeInfo : public QDialog { // _ZTI16ExtruderTypeInfo @0x3e50f4 base _ZTI7QDialog; SMO @0x3e4ed0 super QDialog
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e5534
// SYMBOL: _ZN16ExtruderTypeInfo21on_toolButton_clickedEv
void ExtruderTypeInfo::on_toolButton_clicked() { close(); }

class NetworkMode : public QDialog { // _ZTI11NetworkMode @0x3e52f4 base _ZTI7QDialog; SMO @0x3e5210 super QDialog
public:
    UiNetworkMode *ui; // +0x14
    void createPrintId();
    void enableSwitch();
    void on_reflash_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e68a0
// SYMBOL: _ZN11NetworkMode12enableSwitchEv
void NetworkMode::enableSwitch() { ui->btn_10->setEnabled(true); }

// ADDRESS: FIRMWAREEXE 0x001e68ac
// SYMBOL: _ZN11NetworkMode18on_reflash_clickedEv
void NetworkMode::on_reflash_clicked() { createPrintId(); }

class ResumeDialog : public QDialog { // _ZTI12ResumeDialog @0x3e6fdc base _ZTI7QDialog; SMO @0x3e6f48 super QDialog
public:
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0024797c
// SYMBOL: _ZN12ResumeDialog16on_close_clickedEv
void ResumeDialog::on_close_clicked() { close(); }

class UncompressDialog : public QDialog { // _ZTI16UncompressDialog @0x3e716c base _ZTI7QDialog; SMO @0x3e70f8 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00251df0
// SYMBOL: _ZN16UncompressDialog12setLabelTextE7QString
void UncompressDialog::setLabelText(QString text) { ui->label_08->setText(text); }

class UncompressPrint : public QDialog { // _ZTI15UncompressPrint @0x3e72fc base _ZTI7QDialog; SMO @0x3e7288 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00252714
// SYMBOL: _ZN15UncompressPrint12setLabelTextE7QString
void UncompressPrint::setLabelText(QString text) { ui->label_08->setText(text); }

class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog @0x3e7498 base _ZTI7QDialog; SMO @0x3e7418 super QDialog
public:
    UiRecoveryProgress *ui; // +0x14
    int m_max;              // +0x18
    void setLabelText(QString text);
    void setValue(int value);
};

// ADDRESS: FIRMWAREEXE 0x00253038
// SYMBOL: _ZN22RecoveryProgressDialog12setLabelTextE7QString
void RecoveryProgressDialog::setLabelText(QString text) { ui->label_08->setText(text); }

// RecoveryProgressDialog::setValue (0x00253040, 82B in binary;
// See ProgressDialog::setValue: guard-at-end + else-arm barrier
// reproduces stock IT eq/moveq/beq/movs tail (82B).
// ADDRESS: FIRMWAREEXE 0x00253040
// SYMBOL: _ZN22RecoveryProgressDialog8setValueEi
void RecoveryProgressDialog::setValue(int value)
{
    int percent;
    if (m_max > value) {
        percent = (int)((float)value / (float)m_max * 100.0f);
    } else if (m_max == value) {
        percent = 100;
    } else {
        percent = 1;
        __atomic_signal_fence(__ATOMIC_SEQ_CST);
    }
    if (percent > 0) {
        ui->progressBar->setValue(percent);
        ui->progressBar->repaint();
    }
}

class WaitMovieBtn : public QDialog { // _ZTI12WaitMovieBtn @0x3e7a2c base _ZTI7QDialog; SMO @0x3e7998 super QDialog
public:
    UiLabel8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0025c798
// SYMBOL: _ZN12WaitMovieBtn12setLabelTextE7QString
void WaitMovieBtn::setLabelText(QString text) { ui->label_08->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0025c7a0
// SYMBOL: _ZN12WaitMovieBtn16on_close_clickedEv
void WaitMovieBtn::on_close_clicked() { close(); }
