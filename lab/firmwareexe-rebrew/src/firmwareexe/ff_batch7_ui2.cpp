#include <stdint.h>

class QCloseEvent {
public:
    uint8_t pad[10];
    uint8_t m_flags; // +10, bit 2 = accept
};

class QTimer {
public:
    void stop();
};

class QWidget {
public:
    virtual void v0();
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
    virtual void v12();
    virtual void setVisible(bool visible); // +0x34
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54();
    virtual void accept(); // +0xdc (slot 55)

    uint8_t pad[0x10]; // vptr(4) + 0x10 = 0x14

    bool close();
    void update();
    QWidget *parentWidget() const;
};

class QDialog : public QWidget {
public:
    void closeEvent(QCloseEvent *e);
};

class AppClient {
public:
    void asyncGetUserInfo();
};

class MainWindow {
public:
    uint8_t pad[0x144];
    AppClient *m_appClient; // +0x144

    void mainStartAppClient();
    void showGuiderWidget();
    void guiderCompleteGoBuild();
    void guiderCompleteGoMain();
    void guiderPrintWidget();
};

class CloudDownLoadProgress;

extern MainWindow *g_mainWindow;
extern QWidget *g_waitMovieDialog;
// Same symbol as ff_batch8_ui_extra.cpp: CloudDownLoadProgress* (not QWidget*).
// Mangled name is just `g_cloudDownloadProgress`, but C++ type must agree
// across TUs; the pointee class is defined below (closeEvent).
extern CloudDownLoadProgress *g_cloudDownloadProgress;

class ShowFileList {
public:
    void copyProcess(int a, int b);
};

struct ShowFileListHolder {
    uint8_t pad[16];
    ShowFileList *ptr;
};
extern ShowFileListHolder g_showFileListHolder;

class ShowCameraPicture {
public:
    void copyProcess(int a, int b);
};

struct ShowCameraHolder {
    uint8_t pad[16];
    ShowCameraPicture *ptr;
};
extern ShowCameraHolder g_showCameraHolder;

// ============================================================
// Home / Copy callbacks
// ============================================================

struct Ui_Home {
    QWidget *w0;      // +0x00
    uint8_t pad[0x50];
    QWidget *w54;     // +0x54
};

class Home : public QWidget {
public:
    Ui_Home *ui; // +0x14
    void initWidget();
    void on_info_clicked();
    void on_infoAdm_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00064c8c
void Home::on_info_clicked()
{
    initWidget();
    ui->w0->setVisible(false);
    ui->w54->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00064cb0
void Home::on_infoAdm_clicked()
{
    initWidget();
    ui->w0->setVisible(false);
    ui->w54->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x0006ac68
void CopyProgressCBResult(int a, int b)
{
    g_showFileListHolder.ptr->copyProcess(a, b);
}

// ADDRESS: FIRMWAREEXE 0x0016f61c
void CameraCopyProgressCB(int a, int b)
{
    g_showCameraHolder.ptr->copyProcess(a, b);
}

// ============================================================
// Dialog accept/close/refresh slots
// ============================================================

class SelectDialog : public QWidget {
public:
    void on_confirm_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000cf16c
void SelectDialog::on_confirm_clicked()
{
    accept();
    close();
}

class ConfirmDialog : public QWidget {
public:
    void sigClose();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000d04cc
void ConfirmDialog::on_close_clicked()
{
    accept();
    sigClose();
    close();
}

class NetworkWifi : public QWidget {
public:
    void closeOneLabelDialog();
};

// ADDRESS: FIRMWAREEXE 0x000dc678
void NetworkWifi::closeOneLabelDialog()
{
    if (g_waitMovieDialog) {
        QWidget *w = g_waitMovieDialog;
        g_waitMovieDialog = 0;
        w->v4();
    }
}

class NetworkStatic : public QWidget {
public:
    void closeWaitMovieDialog();
};

// ADDRESS: FIRMWAREEXE 0x00112738
void NetworkStatic::closeWaitMovieDialog()
{
    if (g_waitMovieDialog) {
        g_waitMovieDialog->close();
        g_waitMovieDialog = 0;
    }
}

enum Filament_Type {};

class LoadFilament : public QWidget {
public:
    void *ui;           // +0x14
    QTimer *m_timer;    // +0x18
    uint8_t pad1[0x18];
    int m_step;         // +0x34
    uint8_t pad2[0x08];
    Filament_Type m_type; // +0x40

    void showFilamentType(Filament_Type t, bool flag);
    void on_start_clicked();
    void on_again_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0011b944
void LoadFilament::on_again_clicked()
{
    m_step = 0;
    m_timer->stop();
    showFilamentType(m_type, false);
    on_start_clicked();
}

class CloudDownLoadProgress : public QWidget {
public:
    void closeEvent(QCloseEvent *e);
};

// ADDRESS: FIRMWAREEXE 0x0012dea4
void CloudDownLoadProgress::closeEvent(QCloseEvent *e)
{
    g_cloudDownloadProgress = 0;
    e->m_flags |= 4;
}

class UpdateFirmwareDialog : public QWidget {
public:
    void on_ok_clicked();
    void on_forceUpgrade_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001804d0
void UpdateFirmwareDialog::on_ok_clicked()
{
    accept();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00180524
void UpdateFirmwareDialog::on_forceUpgrade_clicked()
{
    accept();
    close();
}

class DelayDialog : public QWidget {
public:
    void on_confirm_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018b8b8
void DelayDialog::on_confirm_clicked()
{
    accept();
    close();
}

class GuiderStart : public QWidget {
public:
    void on_back_clicked();
    void on_drop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0018c5d8
void GuiderStart::on_back_clicked()
{
    close();
    g_mainWindow->showGuiderWidget();
}

// ADDRESS: FIRMWAREEXE 0x0018c5f0
void GuiderStart::on_drop_clicked()
{
    close();
    g_mainWindow->guiderCompleteGoMain();
}

class GuiderPrintState : public QWidget {
public:
    void on_home_clicked();
    void on_again_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00197374
void GuiderPrintState::on_home_clicked()
{
    g_mainWindow->guiderCompleteGoMain();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00197390
void GuiderPrintState::on_again_clicked()
{
    g_mainWindow->guiderPrintWidget();
    close();
}

class GuiderComplete : public QWidget {
public:
    void on_home_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001980e4
void GuiderComplete::on_home_clicked()
{
    g_mainWindow->guiderCompleteGoBuild();
    close();
}

class License : public QWidget {
public:
    uint8_t pad1[0x0d];
    bool m_closed;   // +0x21
    bool m_canClose; // +0x22
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00199234
void License::on_close_clicked()
{
    if (m_canClose)
        close();
    m_closed = true;
}

class ChangeFilament : public QWidget {
public:
    void *ui;             // +0x14
    QTimer *m_timer;      // +0x18
    uint8_t pad1[0x18];
    Filament_Type m_type; // +0x34
    int m_step;           // +0x38

    void showFilamentType(Filament_Type t, bool flag);
    void on_start_clicked();
    void on_again_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a6a90
void ChangeFilament::on_again_clicked()
{
    m_step = 0;
    m_timer->stop();
    showFilamentType(m_type, false);
    on_start_clicked();
}

class QrencodeApp : public QWidget {
public:
    void createQrencode();
    void updateUserInfo();
    void on_refresh_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001aa538
void QrencodeApp::updateUserInfo()
{
    g_mainWindow->m_appClient->asyncGetUserInfo();
}

// ADDRESS: FIRMWAREEXE 0x001af578
void QrencodeApp::on_refresh_clicked()
{
    g_mainWindow->mainStartAppClient();
    createQrencode();
}

class ErrorDialog : public QWidget {
public:
    void sigClose();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x002366d4
void ErrorDialog::on_close_clicked()
{
    sigClose();
    close();
}

class GuiderQrencode : public QWidget {
public:
    void createQrencode();
    void on_refresh_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00242b74
void GuiderQrencode::on_refresh_clicked()
{
    g_mainWindow->mainStartAppClient();
    createQrencode();
}

class DrawWidget : public QWidget {
public:
    uint8_t pad1[0x0c];
    float m_x; // +0x20
    float m_y; // +0x24
    void on_xLeft_clicked();
    void on_xRight_clicked();
    void on_yUp_clicked();
    void on_yDown_clicked();
};

// ADDRESS: FIRMWAREEXE 0x002444c4
void DrawWidget::on_xLeft_clicked()
{
    m_x -= 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x002444e0
void DrawWidget::on_xRight_clicked()
{
    m_x += 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x002444fc
void DrawWidget::on_yUp_clicked()
{
    m_y += 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x00244518
void DrawWidget::on_yDown_clicked()
{
    m_y -= 20.0f;
    update();
}

class CancelDialog : public QWidget {
public:
    void sig_close();
    void setStateClear();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00253dd0
void CancelDialog::setStateClear()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00253de4
void CancelDialog::on_close_clicked()
{
    sig_close();
    close();
}

class CloudSliceQueueDialog : public QDialog {
public:
    uint8_t pad1[4];
    bool m_closed; // +0x18
    void closeEvent(QCloseEvent *e);
};

// ADDRESS: FIRMWAREEXE 0x00264230
void CloudSliceQueueDialog::closeEvent(QCloseEvent *e)
{
    m_closed = true;
    if (QWidget *p = parentWidget())
        p->close();
    QDialog::closeEvent(e);
}

class CloudSliceProgressDialog : public QDialog {
public:
    uint8_t pad1[4];
    bool m_closed; // +0x18
    void closeEvent(QCloseEvent *e);
};

// ADDRESS: FIRMWAREEXE 0x00264f28
void CloudSliceProgressDialog::closeEvent(QCloseEvent *e)
{
    m_closed = true;
    if (QWidget *p = parentWidget())
        p->close();
    QDialog::closeEvent(e);
}
