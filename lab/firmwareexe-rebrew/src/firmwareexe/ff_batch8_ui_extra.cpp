#include <stdint.h>
#include <stddef.h>
#include <ctype.h>
#include <string>

class QObject {
public:
    virtual ~QObject();
};

class QPoint {
public:
    int xp, yp;
    QPoint(int x, int y) : xp(x), yp(y) {}
};

class QString {
public:
    void *d;
};

class QWidget : public QObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void setEnabled(bool enable);
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
};

class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    void lock();
    void unlock();
};
}

// ============================================================
// Settings::closeAllWidget
// ============================================================

extern QWidget *g_sw1, *g_sw2, *g_sw3, *g_sw4, *g_sw5, *g_sw6, *g_sw7, *g_sw8;

class Settings {
public:
    void closeAllWidget();
};

// ADDRESS: FIRMWAREEXE 0x0007c1b4
void Settings::closeAllWidget()
{
    if (g_sw1) { g_sw1->close(); g_sw1 = 0; }
    if (g_sw2) { g_sw2->close(); g_sw2 = 0; }
    if (g_sw3) { g_sw3->close(); g_sw3 = 0; }
    if (g_sw4) { g_sw4->close(); g_sw4 = 0; }
    if (g_sw5) { g_sw5->close(); g_sw5 = 0; }
    if (g_sw6) { g_sw6->close(); g_sw6 = 0; }
    if (g_sw7) { g_sw7->close(); g_sw7 = 0; }
    if (g_sw8) { g_sw8->close(); g_sw8 = 0; }
}

// ============================================================
// MainWindow::setPrinterStatus / showCloudDownloadProgress / guiderPrintResult
// ============================================================

enum Machine_Status {
    MS_IDLE = 0,
    MS_BUSY = 1,
    MS_PAUSED = 10
};

class FlashClient {
public:
    void setPrinterBusy();
    void setPrinterReady();
    void getCurrentDownloadProgress(int &progress);
};

class PolarClient {
public:
    void sendPauseStatus();
    void sendIdleStatus();
    void getCurrentDownloadProgress(int &progress);
};

class AppClient {
public:
    void getCurrentDownloadProgress(int &progress);
};

class OrcaServer {
public:
    void getCurrentDownloadProgress(int &progress);
};

class CloudDownLoadProgress : public QWidget {
public:
    void setValue(int val);
};
extern CloudDownLoadProgress *g_cloudDownloadProgress;

class GuiderPrintState : public QWidget {
public:
    uint8_t pad[0x14];
    GuiderPrintState(QWidget *parent, bool ok);
};
extern GuiderPrintState *g_guiderPrintState;

class MainWindow : public QWidget {
public:
    struct Ui {
        void *pad0;
        QWidget *w04; // +0x04
        QWidget *w08; // +0x08
        void *pad0c[14];
        QWidget *w44; // +0x44
        QWidget *w48; // +0x48
        QWidget *w4c; // +0x4c
    };
    uint8_t pad0[0x8c];
    int m_printerState;          // +0x90
    ffsdk::Mutex m_stateMutex;   // +0x94
    uint8_t pad1[0x84];
    int m_cloudSource;           // +0x130
    int m_downloadProgress;      // +0x134
    bool m_appDownloading;       // +0x138
    uint8_t pad2[0x0b];
    AppClient *m_appClient;      // +0x144
    OrcaServer *m_orcaServer;    // +0x148
    bool m_orcaDownloading;      // +0x14c
    uint8_t pad3[0x4b];
    Ui *ui;                      // +0x198
    uint8_t pad4[0x13c];
    PolarClient *m_polarClient;  // +0x2d8
    void *pad_2dc;
    FlashClient *m_flashClient;  // +0x2e0

    void setStateLocked(int s) {
        m_stateMutex.lock();
        m_printerState = s;
        m_stateMutex.unlock();
    }
    void setMainMachineStatus(Machine_Status status);
    void setPrinterStatus(bool busy, bool paused);
    void showCloudDownloadProgress();
    void guiderPrintResult(bool ok);
};

extern MainWindow *g_mainWindow;

// ADDRESS: FIRMWAREEXE 0x0004bd98
void MainWindow::setPrinterStatus(bool busy, bool paused)
{
    if (busy) {
        g_mainWindow->setStateLocked(2);
        if (paused) {
            g_mainWindow->setMainMachineStatus(MS_PAUSED);
        } else {
            g_mainWindow->setMainMachineStatus(MS_BUSY);
        }
        g_mainWindow->m_flashClient->setPrinterBusy();
        g_mainWindow->m_polarClient->sendPauseStatus();
    } else {
        g_mainWindow->setMainMachineStatus(MS_IDLE);
        g_mainWindow->setStateLocked(0);
        g_mainWindow->m_flashClient->setPrinterReady();
        g_mainWindow->m_polarClient->sendIdleStatus();
    }
}

// ADDRESS: FIRMWAREEXE 0x000460a0
void MainWindow::showCloudDownloadProgress()
{
    int progress = 0;
    if (m_appDownloading) {
        m_appClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_orcaDownloading) {
        m_orcaServer->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_cloudSource == 1) {
        m_flashClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_cloudSource == 3) {
        m_polarClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    }
    if (g_cloudDownloadProgress) {
        g_cloudDownloadProgress->setValue(m_downloadProgress);
    }
}

// ADDRESS: FIRMWAREEXE 0x000449e0
void MainWindow::guiderPrintResult(bool ok)
{
    ui->w4c->setVisible(false);
    ui->w04->setVisible(true);
    ui->w04->move(0, 0);
    ui->w4c->move(0, 0);
    ui->w44->setVisible(false);
    ui->w48->setVisible(false);
    ui->w08->setVisible(false);
    if (!g_guiderPrintState) {
        g_guiderPrintState = new GuiderPrintState(this, ok);
    }
    g_guiderPrintState->setVisible(true);
}

// ============================================================
// Print::mainDoPrintSetControl
// ============================================================

class Print {
public:
    uint8_t pad0[0xb8];
    int m_speed;          // +0xb8
    float m_zOffset;      // +0xbc
    float m_zOffsetBase;  // +0xc0
    uint8_t pad1[0x318];
    float m_coolFan;      // +0x3dc
    uint32_t pad_3e0;
    float m_chamberFan;   // +0x3e4

    void resetZOffset();
    void resetSpeed();
    void resetChamberFan();
    void resetCoollingFan();
    void mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan);
};

// ADDRESS: FIRMWAREEXE 0x0013b028
void Print::mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan)
{
    if (zOff >= -5.0f && zOff <= 5.0f) {
        m_zOffset = m_zOffsetBase + zOff;
        resetZOffset();
    }
    if (speed >= 0) {
        m_speed = speed;
        resetSpeed();
    }
    if (chamberFan >= 0) {
        m_chamberFan = (float)chamberFan / 100.0f;
        resetChamberFan();
    }
    if (coolFan >= 0) {
        m_coolFan = (float)coolFan / 100.0f;
        resetCoollingFan();
    }
}


