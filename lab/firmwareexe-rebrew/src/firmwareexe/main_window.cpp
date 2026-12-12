#include <stdint.h>

struct QWidgetData {
    uint32_t winid;
    uint32_t widget_attributes;
};

class QWidget {
public:
    uint8_t pad0[0x10];
    QWidgetData *data;

    bool isEnabled() const {
        return !(data->widget_attributes & 1);
    }
};

struct Ui_MainWindow {
    uint8_t pad0[0x88];
    QWidget *btn0; // +0x88
    QWidget *btn1; // +0x8c
    QWidget *btn2; // +0x90
    QWidget *btn3; // +0x94
    QWidget *btn4; // +0x98
    QWidget *btn5; // +0x9c
};

class MainWindow {
public:
    uint8_t pad0[0x14d];
    bool m_cameraOpenDelay;   // +0x14d
    uint8_t pad1[0x4a];
    Ui_MainWindow *ui;        // +0x198
    uint8_t pad2[0x04];
    bool m_isError;           // +0x1a0
    uint8_t pad3[0x03];
    int m_errorCode;          // +0x1a4
    bool m_printStatus;       // +0x1a8
    uint8_t pad4[0x0f];
    int m_printBuildTime;     // +0x1b8
    int m_printTimeUsed;      // +0x1bc

    void testPrint();
    void resetIsError();
    int setPrintTimeUsed(int sec);
    void setPrintBuildTime(int sec);
    void cameraOpenDelay();
    void slot_getShotPictureFromFlash();
    void updateMainwindow();
    void resetPrintStatus();
    void updatePrinterName();
    void getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6);
    void on_top_bed_clicked();
    void on_top_bed_pressed();
    void on_top_bed_released();
};

// ADDRESS: FIRMWAREEXE 0x000449dc
void MainWindow::testPrint()
{
}

// ADDRESS: FIRMWAREEXE 0x00044e94
void MainWindow::resetIsError()
{
    m_isError = false;
    m_errorCode = 0;
}

// ADDRESS: FIRMWAREEXE 0x00044ea0
int MainWindow::setPrintTimeUsed(int sec)
{
    m_printTimeUsed = sec;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00044ea8
void MainWindow::setPrintBuildTime(int sec)
{
    m_printBuildTime = sec;
}

// ADDRESS: FIRMWAREEXE 0x000457cc
void MainWindow::cameraOpenDelay()
{
    m_cameraOpenDelay = false;
}

// ADDRESS: FIRMWAREEXE 0x00046144
void MainWindow::slot_getShotPictureFromFlash()
{
}

// ADDRESS: FIRMWAREEXE 0x000464f4
void MainWindow::updateMainwindow()
{
}

// ADDRESS: FIRMWAREEXE 0x0004659c
void MainWindow::resetPrintStatus()
{
    m_printStatus = false;
}

// ADDRESS: FIRMWAREEXE 0x000465a4
void MainWindow::updatePrinterName()
{
}

// ADDRESS: FIRMWAREEXE 0x000465c0
void MainWindow::getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6)
{
    b1 = ui->btn0->isEnabled();
    b2 = ui->btn4->isEnabled();
    b3 = ui->btn1->isEnabled();
    b4 = ui->btn2->isEnabled();
    b5 = ui->btn3->isEnabled();
    b6 = ui->btn5->isEnabled();
}

// ADDRESS: FIRMWAREEXE 0x0004664c
void MainWindow::on_top_bed_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x00046650
void MainWindow::on_top_bed_pressed()
{
}

// ADDRESS: FIRMWAREEXE 0x00046654
void MainWindow::on_top_bed_released()
{
}
