#include <stdint.h>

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
    // Qt 4.8.6; only QWidget/QDialog do). This redeclaration is an
    // override of the slot-13 virtual declared on QWidget above (same
    // vslot +0x34, distinct mangled name); there is no such symbol to
    // emit, and virtual calls through QPushButton*/QCheckBox* dispatch
    // via slot 13, so no codegen change. Kept virtual to state it.
    virtual void setVisible(bool visible);
};

class QCheckBox : public QAbstractButton {
};

class QPushButton : public QAbstractButton {
};

class QTimer : public QObject {
public:
    void stop();
};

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
    uint8_t pad[0x140];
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
void Home::on_extruderAdm_clicked()
{
    on_extruderL_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0006228c
void Home::on_platformAdm_clicked()
{
    on_platform_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00062290
void Home::on_fileList_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossSendLocalFileList(10);
}

// ADDRESS: FIRMWAREEXE 0x000622a4
void Home::on_remove_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossRemoveLocalFileList();
}

// ADDRESS: FIRMWAREEXE 0x000622b8
void Home::on_ossInfo_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossInfo();
}

// ============================================================
// ShowFileList
// ============================================================

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    // Canonical head per ff_batch11_print_wifi.cpp ShowFileList:
    // QList<QString> m_selectedList +0x14 (4B), pad +0x18 (8B), vector
    // m_queue +0x20 (12B) -> m_fromWhere +0x2c. Typed as opaque bytes
    // here: no member before +0x2c is accessed in this TU.
    uint8_t pad0[0x28];
    int m_fromWhere;           // +0x2c (canonical, ff_batch11_print_wifi.cpp)
    // +0x30..+0x33 m_bSubDir/m_bPreBuildCopy, +0x38 m_curPath, +0x44
    // m_clickBtns[6], +0x5c m_bgFrames[6] (canonical) -- not accessed here.
    uint8_t pad1[0x44];
    QCheckBox *m_checkBox[6];  // +0x74..0x88 (canonical)

    void initLocalFileWidget();
    void initUsbFileWidget();
    void disableBox();
    void selectBox(bool checked);
    void delayClose();
    void flashUDiskFileList(bool flag);
};

// ADDRESS: FIRMWAREEXE 0x00067904
void ShowFileList::disableBox()
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x00067940
void ShowFileList::selectBox(bool checked)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(checked);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006e698
void ShowFileList::delayClose()
{
    initLocalFileWidget();
}

// ADDRESS: FIRMWAREEXE 0x0006e7d0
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
    // Canonical per ff_batch11_print_wifi.cpp Ui_PreBuild (btnBoxLevel
    // +0x18). btnCopy at +0x08 is this TU's evidenced slot
    // (flashCopyButton loads ui+8 then calls setVisible); widget at
    // +0x0c..+0x17 unattested here.
    uint8_t pad[0x08];
    QPushButton *btnCopy; // +0x08
};

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog
public:
    uint8_t pad0[0x10];
    Ui_PreBuild *ui; // +0x14 (canonical, ff_batch11_print_wifi.cpp PreBuild ui +0x14)

    void sig_endUncompress();
    void on_btnBoxLevel_clicked();
    void flashCopyButton(bool flag);
    void on_close_clicked();
    void endUncompress();
    void on_boxLevel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000999dc
void PreBuild::flashCopyButton(bool)
{
    ui->btnCopy->setVisible(true);
    update();
}

// ADDRESS: FIRMWAREEXE 0x000999fc
void PreBuild::on_close_clicked()
{
    setVisible(false);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00099a14
void PreBuild::endUncompress()
{
    sig_endUncompress();
}

// ADDRESS: FIRMWAREEXE 0x0009a0dc
void PreBuild::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

// ============================================================
// NetworkWifi
// ============================================================

struct NetworkWifiUi {
    uint8_t pad[0x24];
    QPushButton *btnSwitch; // +0x24
};

class NetworkWifi : public QDialog { // _ZTI11NetworkWifi base _ZTI7QDialog
public:
    uint8_t pad0[0x10];
    NetworkWifiUi *ui; // +0x14 (QWidget vptr+QObject dpointer; target closeKeyboard ldr [r0,#20])
    uint8_t pad1[0x6c];
    void *m_keyboard;  // +0x84

    void closeKeyboard();
    void enableSwitch();
};

// ADDRESS: FIRMWAREEXE 0x000dc750
void NetworkWifi::closeKeyboard()
{
    m_keyboard = 0;
    ui->btnSwitch->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x000dc760
void NetworkWifi::enableSwitch()
{
    ui->btnSwitch->setEnabled(true);
}

// ============================================================
// SetTempDialog
// ============================================================

class SetTempDialog : public QDialog {
public:
    void sig_sendValue(int val);
    void on_cancel_clicked();
    void on_stop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00116820
void SetTempDialog::on_cancel_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x00116824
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
    uint8_t pad0[0x1c];
    int m_cur; // +0x20

    void sig_sendValue(int val);
    void on_ok_clicked();
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001283c0
void SetParameter::on_ok_clicked()
{
    sig_sendValue(m_cur);
    close();
}

// ADDRESS: FIRMWAREEXE 0x001283d4
void SetParameter::on_cancel_clicked()
{
    close();
}

// ============================================================
// UpdateMainDialog
// ============================================================

class UpdateMainDialog : public QDialog {
public:
    uint8_t pad0[0x24];
    QTimer *m_timer; // +0x28

    void on_btnRecord_clicked();
    void on_btnUpdate_clicked();
    void on_btnLogs_clicked();
    void on_btnUpdateForce_clicked();
    void on_btnNo_clicked();
    void on_restart_clicked();
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001823d8
void UpdateMainDialog::on_btnLogs_clicked()
{
    on_btnRecord_clicked();
}

// ADDRESS: FIRMWAREEXE 0x001824c0
void UpdateMainDialog::on_btnUpdateForce_clicked()
{
    on_btnUpdate_clicked();
}

// ADDRESS: FIRMWAREEXE 0x001824c4
void UpdateMainDialog::on_btnNo_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x001824c8
void UpdateMainDialog::on_restart_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x001824cc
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

// Stock logout callback (_Z11NimLogoutCBPKcPKv, defined in ff_batch7_net.cpp);
// no NimManager::onLogoutCallback symbol exists in firmwareExe .symtab.
void NimLogoutCB(const char *, const void *);

class NimManager : public QObject {
public:
    uint8_t pad0[0x24];
    bool m_connectStatus; // +0x28 (canonical NimManager layout, nim_manager.cpp; QObject vptr at +0)
    bool m_kickout;       // +0x29 (nim_manager.cpp doKickout)
    uint8_t pad2[0x0a]; // +0x2a..+0x33; canonical nim_manager.cpp has
    // m_b30 bool at +0x30 here (ff_batch10_net_cloud sendP2PDataMsg toggle)
    bool m_delayLogin;    // +0x34 (nim_manager.cpp delayLogin)

    void sigNimLoginFailed();
    void stopConnectNim();
    void nimLoginFailed();
    int nimLogout();
};

// ADDRESS: FIRMWAREEXE 0x00254f30
void NimManager::stopConnectNim()
{
    nim_client_logout(1, 0, &NimLogoutCB, this);
}

// ADDRESS: FIRMWAREEXE 0x00254fdc
void NimManager::nimLoginFailed()
{
    m_connectStatus = false;
    sigNimLoginFailed();
}

// ADDRESS: FIRMWAREEXE 0x00254fe8
int NimManager::nimLogout()
{
    nim_client_logout(1, 0, &NimLogoutCB, this);
    return 0;
}
