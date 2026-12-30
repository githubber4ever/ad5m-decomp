#include <atomic>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QProgressBar>

static const char progressAnchor[] = "x";
extern "C" const char *printProgressAnchor() { return progressAnchor; }

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setPrintProgressValue(float value);
};

class Config {
public:
    int getCameraVideoStatus();
    int getCameraStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    int m_f20;               // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    int m_f2c;               // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0xc0];
    QProgressBar *progressBar;
    uint8_t padc4[4];
    QLabel *label_progress;
};
} // namespace Ui

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - 0x14];
    Ui::Print *ui;
    uint8_t pad30[0x100 - 0x30];
    float m_progress;

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void collectPrintImage(int progress, bool flag);
    void showPrintProgress(float progress, bool flag);
};

// ADDRESS: FIRMWAREEXE 0x001379bc
// SYMBOL: _ZN5Print17showPrintProgressEfb
void Print::showPrintProgress(float progress, bool flag)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "progress: " << progress;
    if (progress > 0.99) {
        m_progress = 1.0f;
    } else {
        m_progress = progress;
    }
    MainWindow::instMainWindow->setPrintProgressValue(m_progress);
    // Preserve the stock ordering of the progress reload.
    std::atomic_signal_fence(std::memory_order_acquire);
    int pct = (int)(m_progress * 100.0f);
    if (pct < 1) {
        pct = 1;
    }
    ui->progressBar->setValue(pct);
    ui->label_progress->setText(QString().number(pct) + "%");
    if (getConfigFile()->configFile()->getCameraVideoStatus()
        && getConfigFile()->configFile()->getCameraStatus()) {
        collectPrintImage(pct, flag);
    }
    PrintSetInfo info;
    getPrintSetInfo(info);
    info.m_progress = m_progress;
    setPrintSetInfo(info);
    update();
}

