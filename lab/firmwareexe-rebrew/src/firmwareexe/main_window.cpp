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
    uint8_t pad4[0x10];
    int m_printBuildTime;     // +0x1b8
    int m_printTimeUsed;      // +0x1bc

    void resetIsError();
    int setPrintTimeUsed(int sec);
    void setPrintBuildTime(int sec);
    void cameraOpenDelay();
    void getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6);
};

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
