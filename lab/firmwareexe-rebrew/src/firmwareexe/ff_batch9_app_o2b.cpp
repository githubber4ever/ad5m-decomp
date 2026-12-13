#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>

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
};

struct SettingsUi {
    QWidget *tabWidget; // +0x00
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

class Settings {
public:
    uint8_t pad0[0x14];
    SerialObject *m_serial; // +0x14
    SettingsUi *ui;         // +0x18

    void setMainWindowButtonEnable(bool a, bool b, bool c, bool d, bool e, bool f);
    void initSettingCalibrationWidget();
    void setCalibratonButtonEnable(bool enable, bool flag);
    void on_zAutoStop_clicked();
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
