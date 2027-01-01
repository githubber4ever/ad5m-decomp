#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QWidget>

#include <cstdint>
#include <cstdlib>
#include <pthread.h>
#include <string>

enum APIType { API_TYPE_0 = 0 };
enum Move_Mode { MOVE_MODE_0 = 0 };
enum Machine_Status { MACHINE_STATUS_0 = 0 };
enum PrinterStatusManager { PRINTER_STATUS_MANAGER_0 = 0 };

namespace ffsdk {
class Mutex {
public:
    uint8_t data[0x18];
    ~Mutex();
};
} // namespace ffsdk

struct EXCLUDE_OBJECT {
    std::string s_0;
    bool b_04;
    struct {
        int a;
        int b;
    } p;
    ~EXCLUDE_OBJECT();
};

class Config {
public:
    bool getGuideStatus();
    void setGuideStatus(bool v);
};
class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

class OneLableDialog : public QDialog {
public:
    static OneLableDialog *instOneLableDialog;
};

class DrawWidget : public QWidget {
public:
    static DrawWidget *instDrawWidget;
};

class FlashClient {
public:
    void idlePrint();
};
class PolarClient {
public:
    void sendIdleStatus();
};
class AppClient {
public:
    void clearPrintThum();
};
class SerialObject {
public:
    void printFileTemperature(int);
    QString sendGcodeCmd(QString, bool, APIType, bool, bool);
    void setCurrentPrintFilamentLength(float);
};

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x144 - sizeof(QDialog)];
    AppClient *m_appClient; // +0x144
    uint8_t pad_148[0x2d8 - 0x148];
    PolarClient *m_polarClient; // +0x2d8
    uint8_t pad_2dc[0x2e0 - 0x2dc];
    FlashClient *m_flashClient; // +0x2e0

    QString getPrintFileName();
    void setPrintFilamentStatus(bool);
    void setMoveMode(Move_Mode);
    void setMainMachineStatus(Machine_Status);
    void setPrinterStatusManager(PrinterStatusManager);
    void setPrintFileName(QString);
    void setPrintTimeUsed(int);
    void setPrintBuildTime(int);
    void setPrintProgressValue(float);
    void printFinishShowHome();
    void checkFirmwareVersion();
};

namespace Ui {
class Print {
public:
    uint8_t pad_00[0x180];
};
} // namespace Ui

class Print : public QDialog {
public:
    static Print *instPrint;

    uint8_t pad_14[0x24 - sizeof(QDialog)];
    QString m_s24;                      // +0x24
    uint8_t pad_28[0x04];
    Ui::Print *ui;                      // +0x2c
    bool m_b30;                         // +0x30
    uint8_t pad_31[0x07];
    ffsdk::Mutex m_mutex38;             // +0x38
    QMutex m_mutex50;                   // +0x50
    QString m_printFilePath;            // +0x54
    QString m_s58;                      // +0x58
    QString m_s5c;                      // +0x5c
    SerialObject *m_serialObj;          // +0x60
    uint8_t pad_64;
    bool m_b65;                         // +0x65
    uint8_t pad_66[0x02];
    pthread_mutex_t m_pmutex68;         // +0x68
    pthread_mutex_t m_pmutex80;         // +0x80
    uint8_t pad_98[0x18];
    QMovie *m_tvocMovie;                // +0xb0
    bool m_bB4;                         // +0xb4
    bool m_bB5;                         // +0xb5
    uint8_t pad_b6[0x26];
    QString m_sdc;                      // +0xdc
    uint8_t pad_e0[0x28];
    QString m_s108;                     // +0x108
    QString m_s10c;                     // +0x10c
    int m_i110;                         // +0x110
    int m_printState;                   // +0x114
    uint8_t pad_118[0x3d4 - 0x118];
    QTimer *m_timer;                    // +0x3d4
    uint8_t pad_3d8[0x14];
    std::string m_str3ec;               // +0x3ec
    uint8_t pad_3f0[0x2c];
    std::string m_str41c;               // +0x41c
    std::string m_str420;               // +0x420
    QList<EXCLUDE_OBJECT> m_excludeObj; // +0x424

    virtual ~Print();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_pd() { return __func__; }

// Draft for 0x00133078 (_ZN5PrintD2Ev)
Print::~Print()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    pthread_mutex_destroy(&m_pmutex68);
    pthread_mutex_destroy(&m_pmutex80);
    Print::instPrint = nullptr;
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = nullptr;
    }
    QString baseName = QFileInfo(MainWindow::instMainWindow->getPrintFileName()).completeBaseName().trimmed();
    if (baseName.contains(" ")) {
        baseName.replace(" ", "\\ ");
    }
    std::system(("rm /data/" + baseName + ".bmp").toStdString().c_str());
    m_b30 = false;
    m_b65 = false;
    m_i110 = 0;
    m_serialObj->printFileTemperature(0);
    m_serialObj->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=600", true, API_TYPE_0, false, false);
    m_serialObj->setCurrentPrintFilamentLength(0.0f);
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
        m_timer = nullptr;
    }
    if (DrawWidget::instDrawWidget) {
        DrawWidget::instDrawWidget->close();
        DrawWidget::instDrawWidget = nullptr;
    }
    if (m_tvocMovie) {
        m_tvocMovie->stop();
        delete m_tvocMovie;
        m_tvocMovie = nullptr;
    }
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    MainWindow::instMainWindow->setMoveMode(MOVE_MODE_0);
    MainWindow::instMainWindow->setMainMachineStatus(MACHINE_STATUS_0);
    MainWindow::instMainWindow->m_flashClient->idlePrint();
    MainWindow::instMainWindow->m_polarClient->sendIdleStatus();
    MainWindow::instMainWindow->setPrinterStatusManager(PRINTER_STATUS_MANAGER_0);
    MainWindow::instMainWindow->m_appClient->clearPrintThum();
    MainWindow::instMainWindow->setPrintFileName("");
    MainWindow::instMainWindow->setPrintTimeUsed(0);
    MainWindow::instMainWindow->setPrintBuildTime(0);
    MainWindow::instMainWindow->setPrintProgressValue(0.0f);
    MainWindow::instMainWindow->printFinishShowHome();
    if (getConfigFile()->configFile()->getGuideStatus()) {
        getConfigFile()->configFile()->setGuideStatus(false);
        MainWindow::instMainWindow->checkFirmwareVersion();
    }
    delete ui;
}
