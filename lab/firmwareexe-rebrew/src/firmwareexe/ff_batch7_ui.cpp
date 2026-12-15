#include <stdint.h>

// Real Qt 4.8.6 QString when built with the Qt include path (same
// __has_include pattern as moc_serial_object.cpp); stub fallback
// preserves RELOC matches under the default no-Qt cflags. Real
// QString is a single Data* (4B, ARM32), matching the stub. The
// QWidget stub below mirrors the real Qt 4.8.6 head shape exactly:
// QObject 8B (vptr+d_ptr), QPaintDevice 8B (vptr+ushort painters,
// qpaintdevice.h:109) at +8, QWidgetData *data at +0x10 (qwidget.h
// private `data`), sizeof 0x14 -- which is why every dialog `ui`
// member sits at +0x14 (e.g. MaintenanceDialog ctor str [r5,#20]).
// Swapping in real <QtGui/QWidget> wholesale is still avoided here:
// its full vtable/member declarations would pull in far more than
// these TU bodies use and risks codegen drift, so only the
// offset-verified head fragments are modelled.
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#else
class QString {
public:
    void *d;
    ~QString();
};
#endif

class QObject {
public:
    void *d_ptr; // +0x04
    virtual ~QObject();
};

class QPaintDevice {
public:
    uint16_t painters; // protected ushort painters (qpaintdevice.h:109)
    virtual ~QPaintDevice();
};

class QWidget : public QObject, public QPaintDevice {
public:
    void *data; // +0x10 QWidgetData* (qwidget.h private `data`)
    bool close();
    void repaint(); // _ZN7QWidget7repaintEv UND in firmwareExe; no QProgressBar::repaint exists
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
// Consolidation (in-TU only): pinned Qt head + shared Ui views
// (multiple owners) precede VA-ordered clusters; each sole-owner
// decl (MoreInfoUi, UiUpdateFirmware, UiGuiderPrintState,
// UiNetworkMode, Enum_Maintenance_Page, UiRecoveryProgress,
// UiTitle12, UiProgress, SerialObject, MainWindow) sits above
// its one owning cluster so a future per-class split moves
// declaration with bodies.
// No body moved across files; toml unchanged.
// Consolidation re-verified 2026-12-15 (rebrew 6.154.0,
// REBREW_TOOLCHAIN_OVERLAY_DIR=toolchains): `cpp_elf_import.py
// consolidate --rebrew-toml rebrew-functions.toml` still plans
// every cluster here to a class-owned target outside this lane
// (filament/moreInfo/selectDialog/progressdialog/delayDialog/
// resumeDialog/... .cpp, none writable here), so no VA moves
// and no new file are taken; `rebrew test
// src/firmwareexe/ff_batch7_ui.cpp --no-promote` re-confirms
// 52/52 anchored bodies with zero duplicate VAs.
// Consolidation 2026-12-15 (in-TU): MainWindow/QMainWindow sole-owner
// decl for GlobalApplication::onTimeOut @0x001a9ce4 now sits directly
// above its cluster (was above the QApplication chain); no VA moved,
// decls-only reorder, toml unchanged.
// Attribution: first-party UI slots (not library rows). All 52
// anchored bodies are kind="FUNCTION" bound to this file in
// rebrew-functions.toml (48 RELOC + 2 EXACT, 296B, plus
// ProgressDialog::setValue @0x000d2a5c and
// RecoveryProgressDialog::setValue @0x00253040, 82B RELOC each,
// byte-identical bodies, shared progressPercent helper above),
// bound via `rebrew source register` on this file -- do not retag
// as LIBRARY --
// symbols _ZN14ProgressDialog8setValueEi /
// _ZN22RecoveryProgressDialog8setValueEi are first-party
// (GLOBAL FUNC in .symtab, progressdialog/recovery TUs).
// Qt 4.8.6
// headers staged in build/upstream-libs/qt-4.8.6/include; Qt is
// DT_NEEDED, so no Qt library rows here despite the Qt-head
// stubs above.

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
    // repaint() inherited from QWidget (_ZN7QWidget7repaintEv UND;
    // _ZN12QProgressBar7repaintEv absent from firmwareExe .symtab).
};

class QTextEdit : public QWidget {
public:
    void clear();
    void setText(const QString &text);
};

class QTabWidget; // pointer slot only in MoreInfoUi below (ff_batch11_moreinfo.cpp canonical QTabWidget*)

// Consolidated button widgets: single complete types serve
// UiUpdateFirmware, UiGuiderPrintState, UiMaintenanceDialog and
// UiNetworkMode pointer slots. No member added; QToolButton ctor
// cited at UiMaintenanceDialog below (PLT 0x2efc8), QPushButton
// ctor at UiNetworkMode below (PLT 0x322c8). QPushButton was a
// late forward-decl above UiNetworkMode; consolidated here with
// QToolButton (pointer slot only, offsetof unchanged).
class QToolButton : public QWidget {
};

class QPushButton : public QWidget {
};

// SerialObject/MainWindow decl-only stubs sit adjacent to their
// sole-owner clusters (MoreInfo/GlobalApplication) below.

// ============================================================

// Ui view structs: only the widgets actually dereferenced by this TU are
// named (inferred owners differ per dialog). Pointer slots keep their
// verified offsets. Widget names below are the setObjectName strings
// stored to that ui slot by the owning Ui::*::setupUi in firmwareExe
// (store [ui,#off] immediately before QObject::setObjectName(name)):
//   OneLableDialog/AutoCloseDialog ctor (setupUi inlined,
//   @0xe4acc/@0x198c54): widget@+0, label@+4.
//   WaitMovieDialog/UncompressDialog/UncompressPrint ctor (inlined,
//   @0xd2320/@0x251fe8/@0x25290c): widget@+0, label@+4, showMessage@+8.
//   SelectDialog Ui setupUi @0xcfa14: widget@+0, close@+4, confirm@+8,
//   label@+12, icon@+16. DelayDialog @0x18bf3c: +12 is likewise label.
//   CloudDownLoadProgress @0x12e5fc: widget@+0, progressBar@+4,
//   label@+8, title@+12, progressNum@+16.
// The shared UiLabel4-style views therefore cannot carry one name
// for every owner: +8 is label for CloudDownLoadProgress but
// showMessage for WaitMovie/Uncompress, +12 is label for
// Select/Delay but title for CloudDownLoadProgress. Keep per-offset
// views split by evidenced name; layouts are identical (pointer at
// the same offset), so codegen is unchanged.
struct UiLabel4 {
    QWidget *widget; // +0 "widget" (setupUi store before setObjectName; see above)
    QLabel *label; // +4 "label" (OneLableDialog/AutoCloseDialog)
};

struct UiShowMessage8 {
    QWidget *widget;       // +0 "widget"
    QLabel *label;         // +4 "label" (WaitMovie/Uncompress setupUi; unused here)
    QLabel *showMessage; // +8 "showMessage" (WaitMovieDialog/Uncompress*)
};

struct UiLabel12 {
    QWidget *widget; // +0 "widget" (SelectDialog setupUi @0xcfa14)
    QWidget *close;  // +4 "close" (SelectDialog setupUi @0xcfa14)
    QWidget *confirm; // +8 "confirm" (SelectDialog setupUi @0xcfa14)
    QLabel *label; // +12 "label" (SelectDialog/DelayDialog)
};

// Sole-owner UiTitle12/UiProgress moved directly above their
// owning clusters below (CloudDownLoadProgress/ProgressDialog);
// only the multi-owner views above stay in this shared block.
// ============================================================
// VA-ordered class clusters (ELF .symtab): unit sort key is its
// first ADDRESS VA; sole-owner Ui structs/enum sit above their
// owning cluster below (UiTitle12, UiProgress, UiUpdateFirmware,
// UiGuiderPrintState, UiMaintenanceDialog, UiNetworkMode,
// UiResumeDialog, Enum_Maintenance_Page, UiRecoveryProgress).
// Bases verified vs firmwareExe _ZTI* (12B si_class_type_info for
// single inheritance; 32B __multi_class_type_info for _ZTI7QWidget,
// see below) +
// staticMetaObject superdata (16B; UND/B imports in .bss):
// QDialog-derived classes below have _ZTI base _ZTI7QDialog and
// superdata _ZN7QDialog16staticMetaObjectE @0x6a14c8 (.bss, 16B);
// in this TU LoadFilament, ChangeFilament, QrencodeApp keep
// _ZTI7QWidget (UND .bss, 32B multi-inheritance TI @0x6a1188;
// their _ZTVs are 252B, 61 slots vs QDialog-derived 264B/64 slots;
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

// Sole-owner decls for MoreInfo cluster (decl-only, codegen-neutral):
// Binary base: _ZTI12SerialObject @0x3d820c (12B) base _ZTI7QObject
// @0x6a14d8 (.bss sec26); SMO _ZN12SerialObject16staticMetaObjectE
// @0x3d7bc0 (.rodata, 16B) super _ZN7QObject16staticMetaObjectE
// @0x6a14b8 (.bss sec26, 16B).
// SMO words = {0x6a14b8, stringdata 0x3d7bd0, data 0x3d7f18,
// extradata 0x3d8250}. Pointer-only use here, so base adds no
// member/codegen.
class SerialObject : public QObject {
public:
    void setNozzleHeat(int temp);
    void homeManager(bool x, bool y, bool z);
};

// Ui::MoreInfo verified in ff_batch11_moreinfo.cpp (setupUi
// @0x950e8): QTabWidget *tabWidget @+0x00, QWidget *debug @+0x04,
// QTextEdit *textEdit @+0x08. Only textEdit is used by this TU;
// naming the two preceding pointer slots keeps the +8 offset
// evidenced instead of an opaque pad (all slots 4B pointers).
struct MoreInfoUi { // sole owner: MoreInfo (this TU)
    QTabWidget *tabWidget; // +0x00 "tabWidget" (Ui::MoreInfo setupUi @0x950e8; ff_batch11_moreinfo.cpp QTabWidget*)
    QWidget *debug;     // +0x04 "debug" (Ui::MoreInfo setupUi @0x950e8)
    QTextEdit *textEdit; // +8 (Ui::MoreInfo in ff_batch11_moreinfo.cpp)
};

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
    UiLabel12 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000cf164
// SYMBOL: _ZN12SelectDialog12setLabelTextE7QString
void SelectDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000cf184
// SYMBOL: _ZN12SelectDialog16on_close_clickedEv
void SelectDialog::on_close_clicked() { close(); }

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog @0x3d8a4c base _ZTI7QDialog; SMO @0x3d89d8 super QDialog
public:
    UiShowMessage8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000d2128
// SYMBOL: _ZN15WaitMovieDialog12setLabelTextE7QString
void WaitMovieDialog::setLabelText(QString text) { ui->showMessage->setText(text); }

// Shared percent computation: ProgressDialog::setValue (0xd2a5c)
// and RecoveryProgressDialog::setValue (0x253040) are byte-identical
// 82B bodies in firmwareExe (float path cmp/bgt join with
// fallthrough return, else tail IT eq/moveq/beq/movs) over the same
// m_max@+0x18 / Ui progressBar@+4 layout, so both delegate here.
// Guard-at-end shape reproduces the head; the seq-cst signal fence
// in the else arm blocks GCC 4.9 if-conversion to ITE so the
// then-store stays predicated with the branch retained
// (semantically a no-op; emits no code). Inlined at both sites.
static inline __attribute__((always_inline)) int progressPercent(int m_max, int value)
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
    return percent;
}

// Sole owner: ProgressDialog @0x000d2a4c (this TU).
// Canonical ProgressDialog Ui (ff_batch11_dialogs.cpp Ui::ProgressDialog):
// widget@+0 then QProgressBar *progressBar at +4, and m_max at +0x18 in
// ff_batch11_dialogs.cpp. This TU's setLabelText dereferences +8 and
// setButtonText +12 through its own view -- neither matches that single
// +4 slot, so keep the verified offsets (disasm 0xd2a4c/0xd2a54: ldr [ui,#0xc]
// / [ui,#8]; setValue 0xd2a5c: [ui,#4] + m_max [this,#0x18]) and name the
// slots by offset rather than claiming the canonical widget type.
// (+0 slot: Ui widget, setupUi @0xd3128.)
struct UiProgress {
    QWidget *widget;           // +0 "widget" (setupUi @0xd3128)
    QProgressBar *progressBar; // +4 "progressBar" (setupUi @0xd3128)
    QLabel *label;             // +8 "label"
    QAbstractButton *ok;       // +12 "ok" (setupUi @0xd3128 store [ui,#12])
};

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
void ProgressDialog::setButtonText(QString text) { ui->ok->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2a54
// SYMBOL: _ZN14ProgressDialog12setLabelTextE7QString
void ProgressDialog::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x000d2a5c
// SYMBOL: _ZN14ProgressDialog8setValueEi
void ProgressDialog::setValue(int value)
{
    int percent = progressPercent(m_max, value);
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
void OneLableDialog::setLabelText(QString text) { ui->label->setText(text); }

class LoadFilament : public QWidget { // _ZTI12LoadFilament @0x3db8f0 base _ZTI7QWidget; SMO _ZN12LoadFilament16staticMetaObjectE @0x3db738 (16B .rodata; words {0x6a1820 QWidget SMO, stringdata 0x3db748, data 0x3db804, extradata 0x3db9fc}) super QWidget
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0011b8ac
// SYMBOL: _ZN12LoadFilament16on_close_clickedEv
void LoadFilament::on_close_clicked() { closeWidget(); }

struct UiTitle12 { // sole owner: CloudDownLoadProgress @0x0012debc
    QWidget *widget;       // +0 "widget" (Ui_CloudDownLoadProgress::setupUi @0x12e5fc: QWidget ctor PLT 0x313e8, str [r5,#0])
    QProgressBar *progressBar; // +4 "progressBar" (setupUi @0x12e5fc: QProgressBar ctor PLT 0x2ea80, str [r5,#4])
    QLabel *label;        // +8 "label" (CloudDownLoadProgress)
    QLabel *title;        // +12 "title" (CloudDownLoadProgress)
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress @0x3dcb88 base _ZTI7QDialog; SMO @0x3dcac0 super QDialog
public:
    UiTitle12 *ui; // +0x14
    void setLabelText(QString text);
    void setTitle(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0012debc
// SYMBOL: _ZN21CloudDownLoadProgress12setLabelTextE7QString
void CloudDownLoadProgress::setLabelText(QString text) { ui->label->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0012dec4
// SYMBOL: _ZN21CloudDownLoadProgress8setTitleE7QString
void CloudDownLoadProgress::setTitle(QString text) { ui->title->setText(text); }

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

struct UiUpdateFirmware { // sole owner: UpdateFirmwareDialog @0x1804e8
    // Ui_UpdateFirmwareDialog::setupUi @0x180b0c stores in order
    // (store [ui,#off] before setObjectName; ctor PLT in parens):
    // widget@+0 (QWidget 0x313e8), title@+4 (QLabel 0x30cd8),
    // cancel@+8 (QToolButton 0x2efc8), ok@+12 (QToolButton),
    // label@+16 (QLabel), records@+20 (QLabel),
    // description@+24 (QTextEdit 0x2f52c), title_3@+28 (QLabel),
    // forceUpgrade@+32 (QToolButton). Cross-check:
    // flashforge_ui.cpp setForeUpgrade @0x1804f0 reads [ui,#8]/
    // [ui,#0xc]/[ui,#0x20] as cancel/ok/forceUpgrade. Full layout
    // canonical per flashforge_ui.cpp Ui_UpdateFirmwareDialog
    // (title_3/forceUpgrade tail completed here; all slots 4B
    // pointers, offsets unchanged, codegen-neutral in this TU).
    QWidget *widget;        // +0 "widget"
    QLabel *title;          // +4 "title"
    QToolButton *cancel;    // +8 "cancel"
    QToolButton *ok;        // +12 "ok"
    QLabel *label;          // +16 "label"
    QLabel *records;        // +20 "records"
    QTextEdit *description; // +24 "description" (setupUi @0x180b0c; 0x1804e8: ldr [ui,#0x18])
    QLabel *title_3;        // +28 "title_3" (flashforge_ui.cpp canonical tail)
    QToolButton *forceUpgrade; // +32 "forceUpgrade" (setForeUpgrade @0x1804f0 [ui,#0x20])
};

class UpdateFirmwareDialog : public QDialog { // _ZTI20UpdateFirmwareDialog @0x3df9d0 base _ZTI7QDialog; SMO @0x3df8d8 super QDialog
public:
    UiUpdateFirmware *ui; // +0x14
    void setDescription(QString text);
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001804e8
// SYMBOL: _ZN20UpdateFirmwareDialog14setDescriptionE7QString
void UpdateFirmwareDialog::setDescription(QString text) { ui->description->setText(text); }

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
    UiLabel12 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018b8b0
// SYMBOL: _ZN11DelayDialog12setLabelTextE7QString
void DelayDialog::setLabelText(QString text) { ui->label->setText(text); }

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

struct UiGuiderPrintState { // sole owner: GuiderPrintState @0x19736c
    // Ui_GuiderPrintState::setupUi @0x1977a8 stores in order
    // (store [ui,#off] before setObjectName; ctor PLT in parens):
    // errorWidget@+0 (QWidget 0x313e8), msg@+4 (QLabel 0x30cd8),
    // again@+8 (QToolButton 0x2efc8), title@+12 (QLabel),
    // successWidget@+16 (QWidget), home@+20 (QToolButton),
    // title_2@+24 (QLabel), label@+28 (QLabel),
    // showMessage@+32 (QLabel). All slots 4B pointers.
    QWidget *errorWidget;   // +0 "errorWidget"
    QLabel *msg;            // +4 "msg"
    QToolButton *again;     // +8 "again"
    QLabel *title;          // +12 "title"
    QWidget *successWidget; // +16 "successWidget"
    QToolButton *home;      // +20 "home"
    QLabel *title_2;        // +24 "title_2"
    QLabel *label;          // +28 "label"
    QLabel *showMessage;    // +32 "showMessage" (setupUi @0x1977a8; 0x19736c: ldr [ui,#0x20])
};

class GuiderPrintState : public QDialog { // _ZTI16GuiderPrintState @0x3e1348 base _ZTI7QDialog; SMO @0x3e1288 super QDialog
public:
    UiGuiderPrintState *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x0019736c
// SYMBOL: _ZN16GuiderPrintState12setLabelTextE7QString
void GuiderPrintState::setLabelText(QString text) { ui->showMessage->setText(text); }

class AutoCloseDialog : public QDialog { // _ZTI15AutoCloseDialog @0x3e16b4 base _ZTI7QDialog; SMO @0x3e1620 super QDialog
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

class SetFanDialog : public QDialog { // _ZTI12SetFanDialog @0x3e1b08 base _ZTI7QDialog; SMO @0x3e19e8 super QDialog
public:
    void on_toolButton_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0019a3d4
// SYMBOL: _ZN12SetFanDialog21on_toolButton_clickedEv
void SetFanDialog::on_toolButton_clicked() { close(); }

class ChangeFilament : public QWidget { // _ZTI14ChangeFilament @0x3e2dc0 base _ZTI7QWidget; SMO @0x3e2c00 super QWidget
public:
    void closeWidget();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a69f8
// SYMBOL: _ZN14ChangeFilament16on_close_clickedEv
void ChangeFilament::on_close_clicked() { closeWidget(); }

enum Enum_Maintenance_Page { // sole owner: MaintenanceDialog @0x1a7eac
    MAINT_PAGE_0 = 0,
    MAINT_PAGE_1 = 1
};

// Member evidence: ctor _ZN17MaintenanceDialogC1EP7QWidget @0x1a80a4
// stores Ui_MaintenanceDialog* at +0x14 (str r0,[r5,#20] @0x1a80ce,
// 20B alloc = sizeof Ui) and setMaintenanceText @0x1a7d9c reads it
// ([r4,#20] @0x1a7e04, then [ui,#4]/[ui,#8]/[ui,#12] setVisible) as
// Ui::MaintenanceDialog (nm _ZN20Ui_MaintenanceDialog7setupUiEP7QDialog
// @0x1a8305). on_next/previous store page enum at +0x1c
// (str r1,[r0,#28] @0x1a7eae/@0x1a7eba); +0x18 is a by-value QString
// (single Data* == void* layout): ctor @0x1a80f8 stores null-rep
// @0x6a1598 after an ldrex/strex ref-increment of its refcount, and
// the ctor epilogue @0x1a828c-0x1a8294 plus ~MaintenanceDialog
// @0x1a7ec0 both run the deref/free tail on [this,#0x18] -- the
// QString copy-assign/dtor sequences, not an opaque pad.
// Ui_MaintenanceDialog::setupUi @0x1a8304 stores, in order:
// widget@+0, label@+4, previous@+8, next@+12, close@+16 (store
// [ui,#off] before setObjectName). Widget types from ctor PLT
// calls in setupUi: widget@+0 via _ZN7QWidgetC1E PLT 0x313e8,
// label@+4 via _ZN6QLabelC1EP7QWidget PLT 0x30cd8, previous/next/
// close via _ZN11QToolButtonC1EP7QWidget... PLT 0x2efc8 (same ctor
// reused for all three). Names from string literals loaded before
// each store: "widget" @0x39e884, "label" @0x39ed8c,
// "previous" @0x3be61c, "next" @0x3aa074, "close" @0x39c19c.
// setMaintenanceText page1 (@0x1a7e04) sets label text via
// [ui,#4], hides next ([ui,#12] @0x1a7e14) and shows previous
// ([ui,#8] @0x1a7e1e) -- consistent with those names/types.
// close@+16 was previously omitted (struct truncated at next);
// no body in this TU dereferences close or previous/next as
// QToolButton, so adding the slot and narrowing the pointer
// types is codegen-neutral (all slots are 4B pointers).
struct UiMaintenanceDialog { // sole owner: MaintenanceDialog @0x001a7eac
    QWidget *widget;       // +0 "widget" (QWidget ctor)
    QLabel *label;         // +4 "label" (QLabel ctor)
    QToolButton *previous; // +8 "previous" (QToolButton ctor)
    QToolButton *next;     // +12 "next" (QToolButton ctor)
    QToolButton *close;    // +16 "close" (QToolButton ctor)
};

class MaintenanceDialog : public QDialog { // _ZTI17MaintenanceDialog @0x3e2fc4 base _ZTI7QDialog; SMO @0x3e2ed8 super QDialog
public:
    UiMaintenanceDialog *ui;    // +0x14
    QString maintenanceText;    // +0x18 (Data* only; refcounted in ctor/dtor)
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

// Qt 4.8.6: QApplication : public QCoreApplication : public QObject
// (third_party/qt qapplication.h:99; QCoreApplication/QObject typeinfo
// UND in firmwareExe, from libQtCore; _ZTI17GlobalApplication base
// _ZTI12QApplication @0x6a1438 and SMO superdata
// _ZN12QApplication16staticMetaObjectE @0x6a1468 are symtab-evidenced
// below. No QGuiApplication exists in Qt 4.8.6 -- that split is Qt 5;
// sibling TUs ff_batch9_final_o2.cpp/ff_batch7_moc.cpp spell the
// compressed stub QApplication : QObject, same sizeof/offsets).
// Former QWidget base was wrong: ctor
// _ZN17GlobalApplicationC1ERiPPc @0x1a9c20 (132B) calls
// UND _ZN12QApplicationC2ERiPPci (dynsym) via PLT,
// _ZTV17GlobalApplication is 68B/15 slots (QApplication-derived),
// and SMO superdata is _ZN12QApplication16staticMetaObjectE below.
// Stub chain adds no members, so onTimeOut codegen is unchanged.
// QCoreApplication derives from QObject in Qt 4.8.6 (vptr at +0,
// d_ptr at +4; _ZTV17GlobalApplication word1=_ZTI17GlobalApplication,
// word2=metaObject); declare the vptr so sizeof/offsets match.
// QObject stub is the one at the top of this TU (vptr+d_ptr, 8B);
// this chain adds no members, so onTimeOut codegen is unchanged.
class QCoreApplication : public QObject {
};

class QApplication : public QCoreApplication {
};
// Binary base: _ZTI10MainWindow @0x3d47fc (12B) word2=_ZTI11QMainWindow
// @0x6a12f8; SMO _ZN10MainWindow16staticMetaObjectE @0x3d2c20
// (.rodata, 16B) super _ZN11QMainWindow16staticMetaObjectE
// @0x6a1260. SMO words = {0x6a1260, stringdata 0x3d2c30,
// data 0x3d3c0c, extradata 0x3d4908}. Pointer-only use here
// (onTimeOut loads the singleton then
// direct-calls lowerLcdDisplay), so modelling the QMainWindow chain
// adds no member/codegen and matches ff_batch8_singletons.cpp.
class QMainWindow : public QWidget {
};
class MainWindow : public QMainWindow {
public:
    void lowerLcdDisplay();
    // _ZN10MainWindow14instMainWindowE @0x006a1878 size 4 .bss (symtab);
    // no g_mainWindow symbol exists. onTimeOut loads 0x6a1878 then calls
    // lowerLcdDisplay (objdump 0x1a9ce4).
    static MainWindow *instMainWindow;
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

class QrencodeApp : public QWidget { // _ZTI11QrencodeApp @0x3e365c base _ZTI7QWidget; SMO @0x3e3500 super QWidget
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

struct UiNetworkMode { // sole owner: NetworkMode @0x1e68a0
    // Ui_NetworkMode::setupUi @0x1e6f34 stores in order
    // (store [ui,#off] before setObjectName; ctor PLT in parens):
    // heatWidget@+0 (QWidget 0x313e8), description@+4 (QLabel 0x30cd8),
    // title@+8 (QPushButton 0x322c8), label@+12 (QLabel),
    // switchMode@+16 (QToolButton 0x2efc8); slots after switchMode
    // (title_2@+20, code@+24, reflash@+28, all QPushButton) omitted
    // here as unused by this TU. switchMode spelled QWidget earlier
    // because only setEnabled (slot inherited identically) is used.
    QWidget *heatWidget;  // +0 "heatWidget"
    QLabel *description;  // +4 "description"
    QPushButton *title;   // +8 "title"
    QLabel *label;        // +12 "label"
    QToolButton *switchMode; // +16 "switchMode" (setupUi @0x1e6f34; 0x1e68a0: ldr [ui,#0x10])
};

class NetworkMode : public QDialog { // _ZTI11NetworkMode @0x3e52f4 base _ZTI7QDialog; SMO @0x3e5210 super QDialog
public:
    UiNetworkMode *ui; // +0x14
    void createPrintId();
    void enableSwitch();
    void on_reflash_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e68a0
// SYMBOL: _ZN11NetworkMode12enableSwitchEv
void NetworkMode::enableSwitch() { ui->switchMode->setEnabled(true); }

// ADDRESS: FIRMWAREEXE 0x001e68ac
// SYMBOL: _ZN11NetworkMode18on_reflash_clickedEv
void NetworkMode::on_reflash_clicked() { createPrintId(); }

// Ui_ResumeDialog view per canonical include/classes/ResumeDialog.h
// (setupUi @0x247ff8, 20B: widget@+0x00 "widget", title@+0x04 "title"
// QLabel, close@+0x08 "close" QToolButton, label@+0x0c "label" QLabel,
// icon@+0x10 "icon" QLabel). Only the ui pointer slot is used by this
// TU's on_close_clicked body; view is layout-only (pointer slots).
struct UiResumeDialog { // sole owner: ResumeDialog @0x0024797c
    QWidget *widget;      // +0x00 "widget"
    QLabel *title;        // +0x04 "title"
    QToolButton *close;   // +0x08 "close"
    QLabel *label;        // +0x0c "label" (setLabelText [ui,#12] @0x2478a6)
    QLabel *icon;         // +0x10 "icon" (setLabelText [ui,#16] @0x24782e)
};

class ResumeDialog : public QDialog { // _ZTI12ResumeDialog @0x3e6fdc base _ZTI7QDialog; SMO @0x3e6f48 super QDialog
public:
    UiResumeDialog *ui; // +0x14 (ctor new(20) str [r4,#20] @0x247b72)
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0024797c
// SYMBOL: _ZN12ResumeDialog16on_close_clickedEv
void ResumeDialog::on_close_clicked() { close(); }

class UncompressDialog : public QDialog { // _ZTI16UncompressDialog @0x3e716c base _ZTI7QDialog; SMO @0x3e70f8 super QDialog
public:
    UiShowMessage8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00251df0
// SYMBOL: _ZN16UncompressDialog12setLabelTextE7QString
void UncompressDialog::setLabelText(QString text) { ui->showMessage->setText(text); }

class UncompressPrint : public QDialog { // _ZTI15UncompressPrint @0x3e72fc base _ZTI7QDialog; SMO @0x3e7288 super QDialog
public:
    UiShowMessage8 *ui; // +0x14
    void setLabelText(QString text);
};

// ADDRESS: FIRMWAREEXE 0x00252714
// SYMBOL: _ZN15UncompressPrint12setLabelTextE7QString
void UncompressPrint::setLabelText(QString text) { ui->showMessage->setText(text); }

struct UiRecoveryProgress { // sole owner: RecoveryProgressDialog @0x253038
    // Ui_RecoveryProgressDialog::setupUi @0x253708; setLabelText
    // @0x253038 loads [ui,#8] (ldr r0,[r3,#8] @0x25303a), setValue
    // @0x253040 loads [ui,#4] progressBar. Only slots dereferenced
    // by this TU named; further setupUi slots omitted (all 4B
    // pointers, offsets unchanged).
    QWidget *widget;           // +0 "widget" (setupUi @0x253708)
    QProgressBar *progressBar; // +4 "progressBar" (setupUi @0x253708; setValue [ui,#4])
    QLabel *label;             // +8 "label" (setLabelText [ui,#8] @0x25303a)
};

class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog @0x3e7498 base _ZTI7QDialog; SMO @0x3e7418 super QDialog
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
    int percent = progressPercent(m_max, value);
    if (percent > 0) {
        ui->progressBar->setValue(percent);
        ui->progressBar->repaint();
    }
}

class WaitMovieBtn : public QDialog { // _ZTI12WaitMovieBtn @0x3e7a2c base _ZTI7QDialog; SMO @0x3e7998 super QDialog
public:
    UiShowMessage8 *ui; // +0x14
    void setLabelText(QString text);
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0025c798
// SYMBOL: _ZN12WaitMovieBtn12setLabelTextE7QString
void WaitMovieBtn::setLabelText(QString text) { ui->showMessage->setText(text); }

// ADDRESS: FIRMWAREEXE 0x0025c7a0
// SYMBOL: _ZN12WaitMovieBtn16on_close_clickedEv
void WaitMovieBtn::on_close_clicked() { close(); }
