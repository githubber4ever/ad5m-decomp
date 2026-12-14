#include <stdint.h>
#include <string>

// Consolidation re-verified 2026-12-14 (rebrew --no-promote = pass):
// already class-grouped -O2 Qt TU (27 anchored bodies, VA-ordered
// 0x00062288-0x00254fe8 across Home/ShowFileList/PreBuild/
// NetworkWifi/SetTempDialog/SetParameter/UpdateMainDialog/
// NimManager sections below, no other in-scope TU defines these
// symbols). No merge here: splitting per class or renaming would
// need a rebrew rehome per VA (never hand-edited toml) + target
// files out of writable scope this run; -O0 ffsdk/OSS TUs stay
// separate. Bodies stay put, no VA moved, no duplicate VA created.
// Multi-class app-extra TU (consolidated slot thunks): Home
// (0x00062288-0x000622b8), ShowFileList (0x00067904-0x0006e7d0),
// PreBuild (0x000999dc-0x0009a0dc), NetworkWifi (0x000dc750-0x000dc760),
// SetTempDialog (0x00116820-0x00116824), SetParameter
// (0x001283c0-0x001283d4), UpdateMainDialog (0x001823d8-0x001824cc),
// NimManager (0x00254f30-0x00254fe8) in VA order. All share -O2 Qt flags (see
// rebrew-functions.toml); -O0 ffsdk/OSS TUs must not be merged here.
// NimManager layout here matches nim_manager.cpp's canonical offsets
// (+0x28 m_connectStatus, +0x29 m_kickout, +0x34 m_delayLogin); the
// remaining NimManager slots live across nim_manager.cpp and the
// ff_batch7/8/10 + moc_* TUs by VA (see rebrew-functions.toml).
// Bases below are the canonical Qt 4.8.6 chains verified in
// ff_batch9_qwidget_thunks.cpp against _ZTI*/staticMetaObject superdata
// (_ZTI4Home->_ZTI7QDialog, _ZTI12ShowFileList->_ZTI7QDialog,
// _ZTI8PreBuild->_ZTI7QDialog, _ZTI11NetworkWifi->_ZTI7QDialog,
// _ZTI10MainWindow->_ZTI11QMainWindow); the empty QDialog/QMainWindow
// stubs add no data members, so every member offset is unchanged.
// The QObject/QWidget/QAbstractButton stubs are a local projection of
// the Qt 4.8.6 hierarchy (cf. ff_batch9_qwidget_thunks.cpp) and the
// real headers are not on this TU's recorded include path
// (rebrew-functions.toml default flags, no Qt -I), so they are kept
// here rather than replaced: a __has_include fallback as in
// ff_batch9_moc10.cpp would never select the real headers here.

class QObject {
public:
    virtual ~QObject();
};

class QWidget : public QObject {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    // QDialog::setVisible (_ZN7QDialog10setVisibleEb, UND PLT 0x31c1c)
    // is the override installed in every QDialog-derived vtable in
    // firmwareExe at slot 13 (+0x34): _ZTV4Home @0x3d4bb8 (264B),
    // _ZTV8PreBuild @0x3d7928, _ZTV12SetFanDialog @0x3e1b18 all hold
    // 0x31c1c there, not QWidget::setVisible (PLT 0x30cb4, absent).
    // Declared here (QWidget) only so stub slot numbering lands on
    // +0x34; calls through QDialog/QPushButton* in this TU therefore
    // emit the stock +0x34 load. Do not retarget to QWidget's symbol.
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)

    bool close();
    void setEnabled(bool enable);
    void update();
};

class QDialog : public QWidget {
};

class QMainWindow : public QWidget {
};

class QAbstractButton : public QWidget {
public:
    void setChecked(bool checked);
    // No _ZN15QAbstractButton10setVisibleEb symbol exists in firmwareExe
    // .symtab/.dynsym (QAbstractButton does not override setVisible in
    // Qt 4.8.6; only QWidget/QDialog do), so none is declared here:
    // calls through QPushButton*/QCheckBox* dispatch via the slot-13
    // QWidget/QDialog virtual above (same vslot +0x34).
};

class QCheckBox : public QAbstractButton {
};

class QPushButton : public QAbstractButton {
};

class QToolButton : public QAbstractButton {
};

class QLabel : public QWidget {
};

class QTimer : public QObject {
public:
    void stop();
};

// Canonical 4B QString stub (Qt 4.8.6 QString is a single d_ptr word;
// same spelling as ff_batch7_app.cpp/ff_batch8_final_o2.cpp/
// ff_batch9_app_o2c.cpp stubs). ShowFileList::m_curPath (+0x38) and
// PreBuild::m_filePath (+0x1c) are QString in canonical
// ff_batch11_print_wifi.cpp; neither is accessed in this TU, so
// typing them QString (4B, like the former void*) changes no offset
// or emitted code.
class QString {
public:
    void *d;
};

class QMovie; // pointer-only (ff_batch8_ui_dialogs.cpp canonical)
class SerialObject; // pointer-only (ff_batch8_ui_dialogs.cpp canonical)

// ============================================================
// Home
// ============================================================

class AppClient {
public:
    void ossSendLocalFileList(int count);
    void ossRemoveLocalFileList();
    void ossInfo();
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
    // Head per canonical ff_batch11_mainwindow.cpp/MainWindow
    // (m_serial +0x14, m_appOpen +0x140); stub QMainWindow is 4B
    // here vs 0x14 real, so pad0 is 0x10. Only m_appClient is
    // accessed in this TU; m_serial/m_appOpen are layout-only
    // (pointer/bool, no ctor code emitted here).
    uint8_t pad0[0x10];
    SerialObject *m_serial; // +0x14 (main_window.cpp)
    uint8_t pad_18[0x140 - 0x18];
    bool m_appOpen;      // +0x140 (main_window.cpp/ff_batch11_mainwindow.cpp)
    uint8_t pad_141[3];
    AppClient *m_appClient; // +0x144 (QMainWindow vptr at +0; also main_window.cpp:246)
    // firmwareExe .symtab: _ZN10MainWindow14instMainWindowE @0x6a1878,
    // OBJECT GLOBAL sec26 (.bss), size 4. No g_mainWindow symbol exists;
    // Home::on_fileList_clicked loads 0x6a1878 (movw 0x1878/movt 0x6a).
    static MainWindow *instMainWindow;
};

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog (ff_batch9_moc17.cpp _ZTV4Home)
// No data members accessed in this TU; canonical head (ff_batch11_print_wifi.cpp
// ShowFileList m_selectedList +0x14 etc.) is not spelled here to avoid
// adding members no function in this TU touches.
public:
    void on_extruderL_clicked();
    void on_platform_clicked();
    void on_extruderAdm_clicked();
    void on_platformAdm_clicked();
    void on_fileList_clicked();
    void on_remove_clicked();
    void on_ossInfo_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00062288
// SYMBOL: _ZN4Home22on_extruderAdm_clickedEv
void Home::on_extruderAdm_clicked()
{
    on_extruderL_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0006228c
// SYMBOL: _ZN4Home22on_platformAdm_clickedEv
void Home::on_platformAdm_clicked()
{
    on_platform_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00062290
// SYMBOL: _ZN4Home19on_fileList_clickedEv
void Home::on_fileList_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossSendLocalFileList(10);
}

// ADDRESS: FIRMWAREEXE 0x000622a4
// SYMBOL: _ZN4Home17on_remove_clickedEv
void Home::on_remove_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossRemoveLocalFileList();
}

// ADDRESS: FIRMWAREEXE 0x000622b8
// SYMBOL: _ZN4Home18on_ossInfo_clickedEv
void Home::on_ossInfo_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossInfo();
}

// ============================================================
// ShowFileList
// ============================================================

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    // Canonical head per ff_batch11_print_wifi.cpp ShowFileList
    // (m_selectedList +0x14 QList 4B, m_queue +0x20 vector 12B,
    // m_fromWhere +0x2c, m_bSubDir +0x32, m_bPreBuildCopy +0x33,
    // m_curPath +0x38, ui +0x40, m_clickBtns +0x44, m_bgFrames +0x5c,
    // m_checkBox +0x74). Size-typed pads here: no member before
    // m_checkBox is accessed in this TU, and QList<QString> needs
    // the real Qt headers (not on this TU's recorded include path).
    uint8_t pad0[0x28];
    int m_fromWhere;           // +0x2c (canonical, ff_batch11_print_wifi.cpp)
    uint8_t pad_30[2];
    bool m_bSubDir;            // +0x32 (canonical)
    bool m_bPreBuildCopy;      // +0x33 (canonical)
    uint8_t pad_34[4];
    QString m_curPath;         // +0x38 (ff_batch11_print_wifi.cpp canonical)
    uint8_t pad_3c[4];
    void *ui;                  // +0x40 Ui_ShowFileList* (canonical)
    QPushButton *m_clickBtns[6]; // +0x44 (canonical)
    QWidget *m_bgFrames[6];    // +0x5c (canonical)
    QCheckBox *m_checkBox[6];  // +0x74..0x88 (canonical)

    void initLocalFileWidget();
    void initUsbFileWidget();
    void disableBox();
    void selectBox(bool checked);
    void delayClose();
    void flashUDiskFileList(bool flag);
};

// ADDRESS: FIRMWAREEXE 0x00067904
// SYMBOL: _ZN12ShowFileList10disableBoxEv
void ShowFileList::disableBox()
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x00067940
// SYMBOL: _ZN12ShowFileList9selectBoxEb
void ShowFileList::selectBox(bool checked)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(checked);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006e698
// SYMBOL: _ZN12ShowFileList10delayCloseEv
void ShowFileList::delayClose()
{
    initLocalFileWidget();
}

// ADDRESS: FIRMWAREEXE 0x0006e7d0
// SYMBOL: _ZN12ShowFileList18flashUDiskFileListEb
void ShowFileList::flashUDiskFileList(bool)
{
    if (m_fromWhere == 0) {
        initUsbFileWidget();
    }
}

// ============================================================
// PreBuild
// ============================================================

struct Ui_PreBuild {
    // Canonical per ff_batch11_print_wifi.cpp/ff_batch7_extra.cpp
    // Ui_PreBuild. Slots per Ui_PreBuild::setupUi
    // _ZN11Ui_PreBuild7setupUiEP7QDialog @0xa0c60: [ui,#0]
    // "dataWidget" @0xa0d14 (QWidgetC1 PLT 0x313e8), [ui,#4]
    // "picture" @0xa0db2 (QLabelC1 PLT 0x30cd8), [ui,#8] "copy"
    // @0xa0e58, [ui,#0xc] "print", [ui,#0x10] "remove",
    // [ui,#0x14] "close" @0xa1044, [ui,#0x18] "boxLevel"
    // @0xa113e (QToolButtonC1 PLT 0x2efc8, .rodata 0x3a2304),
    // [ui,#0x1c] "btnBoxLevel" @0xa11d8 (QPushButtonC1 PLT 0x322c8,
    // str [ui,#0x1c], .rodata 0x3a2260). Former spelling put
    // btnBoxLevel at +0x18; corrected here (pointer-sized, no
    // function in this TU touches +0x18/+0x1c, codegen unchanged).
    // flashCopyButton loads ui+8, so +0x08 is `copy`, not btnCopy
    // (no such objectName in setupUi).
    QWidget *dataWidget;     // +0x00
    QLabel *picture;         // +0x04
    QToolButton *copy;       // +0x08
    QToolButton *print;      // +0x0c
    QToolButton *remove;     // +0x10
    QToolButton *close;      // +0x14
    QToolButton *boxLevel;   // +0x18 (setupUi "boxLevel")
    QPushButton *btnBoxLevel; // +0x1c (setupUi "btnBoxLevel")
};

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog
public:
    uint8_t pad0[0x10];
    Ui_PreBuild *ui; // +0x14 (canonical, ff_batch11_print_wifi.cpp PreBuild ui +0x14)
    uint8_t pad_18[4];       // +0x18
    QString m_filePath;      // +0x1c (ff_batch11_print_wifi.cpp canonical)

    void sig_endUncompress();
    void on_btnBoxLevel_clicked();
    void flashCopyButton(bool flag);
    void on_close_clicked();
    void endUncompress();
    void on_boxLevel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000999dc
// SYMBOL: _ZN8PreBuild15flashCopyButtonEb
void PreBuild::flashCopyButton(bool)
{
    ui->copy->setVisible(true);
    update();
}

// ADDRESS: FIRMWAREEXE 0x000999fc
// SYMBOL: _ZN8PreBuild16on_close_clickedEv
void PreBuild::on_close_clicked()
{
    setVisible(false);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00099a14
// SYMBOL: _ZN8PreBuild13endUncompressEv
void PreBuild::endUncompress()
{
    sig_endUncompress();
}

// ADDRESS: FIRMWAREEXE 0x0009a0dc
// SYMBOL: _ZN8PreBuild19on_boxLevel_clickedEv
void PreBuild::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

// ============================================================
// NetworkWifi
// ============================================================

namespace Ui {
struct SetParameter {
    uint8_t pad_00[0x1c];
    QLabel *value; // +0x1c (ff_batch11_dialogs.cpp Ui::SetParameter value)
};
struct UpdateMainDialog {
    QWidget *widgetMain; // +0x00 (ff_batch11_dialogs.cpp Ui::UpdateMainDialog widgetMain)
    uint8_t pad_04[0x30];
    QWidget *widgetSearch; // +0x34 (ff_batch11_dialogs.cpp Ui::UpdateMainDialog widgetSearch)
    uint8_t pad_38[0x04];
    QLabel *searchTip; // +0x3c (ff_batch11_dialogs.cpp Ui::UpdateMainDialog searchTip)
};
} // namespace Ui

struct NetworkWifiUi {
    // Slot +0x24 per Ui_NetworkWifi::setupUi
    // _ZN14Ui_NetworkWifi7setupUiEP7QDialog @0xe3acc: QToolButtonC1
    // PLT 0x2efc8 @0xe420c, store [ui,#0x24] @0xe4214,
    // setObjectName "switchWifi" (VA 0x3ac32c) @0xe4218;
    // closeKeyboard/enableSwitch load ui+0x24 @0xdc750.
    uint8_t pad[0x24];
    QToolButton *switchWifi; // +0x24
};

class NetworkWifi : public QDialog { // _ZTI11NetworkWifi base _ZTI7QDialog
public:
    static NetworkWifi *instNetworkWifi; // _ZN11NetworkWifi15instNetworkWifiE @0x6a1e2c
    uint8_t pad0[0x10];
    NetworkWifiUi *ui; // +0x14 (target closeKeyboard ldr [r0,#0x14], then [ui,#0x24])
    uint8_t pad1[0x6c];
    // +0x84 is the integer connect-state mode, not a Keyboard*:
    // closeKeyboard zeroes it (str.w r2,[r0,#0x84] @0xdc754),
    // handleReceiveData loads/compares it against 1/2 @0xe2106,
    // and canonical ff_batch11_print_wifi.cpp spells it
    // int m_connectState +0x84 (ctor 0 @0xdd2f8). Former
    // Keyboard* m_keyboard here was a same-size guess with no
    // Keyboard ctor/read evidence; renames no emitted code (0 store).
    int m_connectState; // +0x84

    void closeKeyboard();
    void enableSwitch();
};

// ADDRESS: FIRMWAREEXE 0x000dc750
// SYMBOL: _ZN11NetworkWifi13closeKeyboardEv
void NetworkWifi::closeKeyboard()
{
    m_connectState = 0;
    ui->switchWifi->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x000dc760
// SYMBOL: _ZN11NetworkWifi12enableSwitchEv
void NetworkWifi::enableSwitch()
{
    ui->switchWifi->setEnabled(true);
}

// ============================================================
// SetTempDialog
// ============================================================

class SetTempDialog : public QDialog {
public:
    // Canonical head per ff_batch11_kb_temp.cpp SetTempDialog
    // (ui +0x14, m_maxTemp/m_minTemp/m_curTemp +0x18/+0x1c/+0x20;
    // Ui::SetTempDialog* opaque here, pointer-sized). Stub QDialog
    // base is 4B vs 0x14 real, so pad0 is 0x10. None accessed in
    // this TU (on_cancel/on_stop emit no member load), offsets
    // unchanged; names/types as in ff_batch11_kb_temp.cpp, not guessed.
    uint8_t pad0[0x10];
    void *ui;       // +0x14 Ui::SetTempDialog* (canonical)
    int m_maxTemp;  // +0x18 (ff_batch11_kb_temp.cpp)
    int m_minTemp;  // +0x1c
    int m_curTemp;  // +0x20

    void sig_sendValue(int val);
    void on_cancel_clicked();
    void on_stop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00116820
// SYMBOL: _ZN13SetTempDialog17on_cancel_clickedEv
void SetTempDialog::on_cancel_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x00116824
// SYMBOL: _ZN13SetTempDialog15on_stop_clickedEv
void SetTempDialog::on_stop_clicked()
{
    sig_sendValue(0);
    close();
}

// ============================================================
// SetParameter
// ============================================================

class SetParameter : public QDialog {
public:
    // Canonical per ff_batch11_dialogs.cpp SetParameter (ui +0x14,
    // m_max +0x18, m_min +0x1c, m_cur +0x20; ui typed opaque here).
    // Stub QDialog base is 4B here vs 0x14 real, so pad0 is 0x10.
    uint8_t pad0[0x10];
    Ui::SetParameter *ui; // +0x14 (ff_batch11_dialogs.cpp Ui::SetParameter*)
    int m_max;  // +0x18
    int m_min;  // +0x1c
    int m_cur;  // +0x20

    void sig_sendValue(int val);
    void on_ok_clicked();
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001283c0
// SYMBOL: _ZN12SetParameter13on_ok_clickedEv
void SetParameter::on_ok_clicked()
{
    sig_sendValue(m_cur);
    close();
}

// ADDRESS: FIRMWAREEXE 0x001283d4
// SYMBOL: _ZN12SetParameter17on_cancel_clickedEv
void SetParameter::on_cancel_clicked()
{
    close();
}

// ============================================================
// UpdateMainDialog
// ============================================================

class UpdateMainDialog : public QDialog {
public:
    // Canonical per ff_batch8_ui_dialogs.cpp UpdateMainDialog ctor
    // 0x183300 (ui +0x20, m_timer +0x28, m_first +0x2c).
    uint8_t pad0[0x10]; // stub QDialog 4B vs 0x14 real (see SetParameter)
    SerialObject *m_serial; // +0x14 (ctor getInstance @0x183300; ff_batch8_ui_dialogs.cpp)
    QMovie *m_movie;        // +0x18 (ctor new(8) @0x183300; ff_batch8_ui_dialogs.cpp)
    bool m_field1c;          // +0x1c (ctor bool arg1 @0x183300; ff_batch8_ui_dialogs.cpp m_field1c, no meta/UI name attested)
    bool m_isForce;          // +0x1d (ctor bool arg2)
    uint8_t pad1e[2];
    Ui::UpdateMainDialog *ui; // +0x20 (ff_batch8_ui_dialogs.cpp/ff_batch11_dialogs.cpp)
    bool m_showProgressBar;  // +0x24 (updateProcess gate @0x1826e0, ff_batch8_ui_dialogs.cpp)
    bool m_findNewFirmware;  // +0x25 (updateProcess gate @0x1826e0)
    uint8_t pad26[2];
    QTimer *m_timer;         // +0x28
    bool m_first;            // +0x2c

    void on_btnRecord_clicked();
    void on_btnUpdate_clicked();
    void on_btnLogs_clicked();
    void on_btnUpdateForce_clicked();
    void on_btnNo_clicked();
    void on_restart_clicked();
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001823d8
// SYMBOL: _ZN16UpdateMainDialog18on_btnLogs_clickedEv
void UpdateMainDialog::on_btnLogs_clicked()
{
    on_btnRecord_clicked();
}

// ADDRESS: FIRMWAREEXE 0x001824c0
// SYMBOL: _ZN16UpdateMainDialog25on_btnUpdateForce_clickedEv
void UpdateMainDialog::on_btnUpdateForce_clicked()
{
    on_btnUpdate_clicked();
}

// ADDRESS: FIRMWAREEXE 0x001824c4
// SYMBOL: _ZN16UpdateMainDialog16on_btnNo_clickedEv
void UpdateMainDialog::on_btnNo_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x001824c8
// SYMBOL: _ZN16UpdateMainDialog18on_restart_clickedEv
void UpdateMainDialog::on_restart_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x001824cc
// SYMBOL: _ZN16UpdateMainDialog17on_cancel_clickedEv
void UpdateMainDialog::on_cancel_clicked()
{
    m_timer->stop();
    close();
}

// ============================================================
// NimManager
// ============================================================

typedef void (*nim_logout_cb_t)(const char *, const void *);
extern "C" void nim_client_logout(int logout_type, const char *json_extension, nim_logout_cb_t cb, const void *user_data);

// Stock logout callback (_Z11NimLogoutCBPKcPKv @0x255360, defined in
// nim_manager.cpp; consolidated there from ff_batch7_net.cpp);
// no NimManager::onLogoutCallback symbol exists in firmwareExe .symtab.
void NimLogoutCB(const char *, const void *);

class NimManager : public QObject {
public:
    // Canonical per nim_manager.cpp (QObject 8B; m_regInfo_d/e
    // std::string targets of sendP2PDataMsg, m_b30 toggle there).
    // std::string is 4B on this target; only +0x28/+0x29/+0x34 are
    // touched here, and spelling the strings adds no ctor calls
    // (no NimManager ctor defined in this TU).
    uint8_t pad0[0x18];      // stub QObject 4B vs 8B real: +0x04..+0x1b
    std::string m_regInfo_d; // +0x1c (nim_manager.cpp m_regInfo.d, sendP2PDataMsg target)
    std::string m_regInfo_e; // +0x20 (nim_manager.cpp m_regInfo.e)
    uint8_t pad24[0x04];     // +0x24..+0x27
    bool m_connectStatus;    // +0x28
    bool m_kickout;          // +0x29
    uint8_t pad2a[0x06];
    bool m_b30;              // +0x30 (sendP2PDataMsg toggle)
    uint8_t pad31[0x03];
    bool m_delayLogin;       // +0x34

    void sigNimLoginFailed();
    void stopConnectNim();
    void nimLoginFailed();
    int nimLogout();
};

// ADDRESS: FIRMWAREEXE 0x00254f30
// SYMBOL: _ZN10NimManager14stopConnectNimEv
void NimManager::stopConnectNim()
{
    nim_client_logout(1, 0, &NimLogoutCB, this);
}

// ADDRESS: FIRMWAREEXE 0x00254fdc
// SYMBOL: _ZN10NimManager14nimLoginFailedEv
void NimManager::nimLoginFailed()
{
    m_connectStatus = false;
    sigNimLoginFailed();
}

// ADDRESS: FIRMWAREEXE 0x00254fe8
// SYMBOL: _ZN10NimManager9nimLogoutEv
int NimManager::nimLogout()
{
    nim_client_logout(1, 0, &NimLogoutCB, this);
    return 0;
}
