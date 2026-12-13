#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>

class QObject {
public:
    virtual ~QObject() {}
};

class QString {
public:
    static QString fromAscii(const char *str, int size = -1);
};

// ============================================================
// downloadProgress (0x001020f0)
// ============================================================

struct FlashDownloadCtx {
    uint8_t pad0[0xe0];
    int m_progress;         // +0xe0
    uint8_t pade4[0x18];
    pthread_mutex_t m_mtx;  // +0xfc
};

// ADDRESS: FIRMWAREEXE 0x001020f0
// SYMBOL: _Z16downloadProgressPvdddd
int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded,
                     double totalToUpload, double nowUploaded)
{
    (void)totalToUpload;
    (void)nowUploaded;
    if (totalToDownload >= 1.0) {
        FlashDownloadCtx *ctx = static_cast<FlashDownloadCtx *>(ptr);
        pthread_mutex_lock(&ctx->m_mtx);
        ctx->m_progress = static_cast<int>(static_cast<float>(nowDownloaded / totalToDownload) * 100.0f);
        pthread_mutex_unlock(&ctx->m_mtx);
    }
    return 0;
}

// ============================================================
// Settings::setCalibratonButtonEnable & on_zAutoStop_clicked
// ============================================================

class QWidget {
public:
    void setEnabled(bool enable);
    void setVisible(bool visible);
};

class QLabel {
public:
    void setText(const QString &text);
};

struct SettingsUi {
    QWidget *tabWidget; // +0x00
    uint8_t pad04[0x108 - 0x04];
    QWidget *widget108; // +0x108
};

class SerialObject {
public:
    void setCanPoweroff(bool enable);
};

class MainWindow {
public:
    void setPrinterStatus(bool busy, bool flag);
};

extern MainWindow *g_mainWindow;

class Settings : public QObject {
public:
    uint8_t pad0[0x14];
    SerialObject *m_serial; // +0x14
    SettingsUi *ui;         // +0x18
    uint8_t pad1c[0x40 - 0x1c];
    int m_unk40;            // +0x40
    int m_unk44;            // +0x44
    int m_unk48;            // +0x48
    float m_mesh[75];       // +0x4c
    QLabel *m_meshLabels[25]; // +0x178
    uint8_t pad1dc[0x1e8 - 0x1dc];
    bool m_unk1e8;          // +0x1e8
    uint8_t pad1e9[0x1f0 - 0x1e9];
    bool m_unk1f0;          // +0x1f0

    void setMainWindowButtonEnable(bool a, bool b, bool c, bool d, bool e, bool f);
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void initSettingCloudWidget();
    void setCalibratonButtonEnable(bool enable, bool flag);
    void on_zAutoStop_clicked();
    void on_tabWidget_currentChanged(int index);
    void preAutoCalibration();
};

// ADDRESS: FIRMWAREEXE 0x00079300
// SYMBOL: _ZN8Settings25setCalibratonButtonEnableEbb
void Settings::setCalibratonButtonEnable(bool enable, bool flag)
{
    if (enable) {
        setMainWindowButtonEnable(true, true, true, true, true, true);
        ui->tabWidget->setEnabled(true);
        m_serial->setCanPoweroff(true);
        g_mainWindow->setPrinterStatus(false, flag);
    } else {
        setMainWindowButtonEnable(false, false, false, false, false, false);
        ui->tabWidget->setEnabled(false);
        m_serial->setCanPoweroff(false);
        g_mainWindow->setPrinterStatus(true, flag);
    }
}

// ADDRESS: FIRMWAREEXE 0x0007b234
// SYMBOL: _ZN8Settings20on_zAutoStop_clickedEv
void Settings::on_zAutoStop_clicked()
{
    setCalibratonButtonEnable(true, false);
    initSettingCalibrationWidget();
}

// ============================================================
// AppClient::appFastUpdateStatus
// ============================================================

class AppClient {
public:
    uint8_t pad0[0x2dc];
    bool m_fastUpdate;      // +0x2dc
    uint8_t pad2dd[0x57];
    pthread_mutex_t m_mtx;  // +0x334
    uint8_t pad34c[0xf4];
    bool m_connected;       // +0x440

    void appFastUpdateStatus();
};

// ADDRESS: FIRMWAREEXE 0x001b11a0
// SYMBOL: _ZN9AppClient19appFastUpdateStatusEv
void AppClient::appFastUpdateStatus()
{
    if (!m_connected)
        return;
    pthread_mutex_lock(&m_mtx);
    m_fastUpdate = true;
    pthread_mutex_unlock(&m_mtx);
}

void _trigger_appFastUpdateStatus1(AppClient *c, int k)
{
    if (k == 1) c->appFastUpdateStatus();
    if (k == 2) c->appFastUpdateStatus();
    if (k == 3) c->appFastUpdateStatus();
    if (k == 4) c->appFastUpdateStatus();
    if (k == 5) c->appFastUpdateStatus();
}

class QTimer {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

// ============================================================
// Settings::on_tabWidget_currentChanged (0x000785d4)
// ============================================================
// TBB dispatch: index 0/1 fall through to the m_unk1f0 clear; 2 tails to
// initSettingCloudWidget, 3 to initSettingCalibrationWidget, 4 to
// initSettingCameraWidget, 5 to initSettingFilterWidget.

// ADDRESS: FIRMWAREEXE 0x000785d4
// SYMBOL: _ZN8Settings25on_tabWidget_currentChangedEi
void Settings::on_tabWidget_currentChanged(int index)
{
    switch (index) {
    case 2:
        initSettingCloudWidget();
        return;
    case 3:
        initSettingCalibrationWidget();
        return;
    case 4:
        initSettingCameraWidget();
        return;
    case 5:
        initSettingFilterWidget();
        return;
    default:
        break;
    }
    m_unk1f0 = false;
}

// ADDRESS: FIRMWAREEXE 0x0007ac1c
// SYMBOL: _ZN8Settings18preAutoCalibrationEv
void Settings::preAutoCalibration()
{
    m_unk40 = 0;
    m_unk44 = 0;
    for (int i = 0; i < 25; ++i) {
        m_mesh[i * 3] = 0.0f;
        m_mesh[i * 3 + 1] = 0.0f;
        m_mesh[i * 3 + 2] = 0.0f;
        m_meshLabels[i]->setText(QString::fromAscii("0.00"));
    }
    m_unk1e8 = true;
    ui->widget108->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}
