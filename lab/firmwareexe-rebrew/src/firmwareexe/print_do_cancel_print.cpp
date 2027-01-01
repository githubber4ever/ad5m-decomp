#include <pthread.h>
#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor_dcp() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();

private:
    pthread_mutex_t m_mutex;
};
} // namespace ffsdk

enum APIType { DefaultApi = 0 };
enum Machine_Status { CancelPrintStatus = 4 };
enum Enum_Print_State { PrintStateCancel = 6, PrintStateComplete = 7 };

class SerialObject : public QObject {
public:
    void setNozzleHeat(int temp);
    void setPlatformHeat(int temp);
    void clearRecoveryExcludeObjects();
    void stopBuild();
    QString sendGcodeCmd(QString command, bool wait, APIType type, bool check, bool trace);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
};

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

class ResumeDialog : public QWidget {
public:
    static ResumeDialog *instResumeDialog;
};

class OneLableDialog : public QWidget {
public:
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString text, QWidget *parent);
    void setLabelText(QString text);
};

struct PrintContinueConfig {
    QString powerFlag;          // +0x00
    QString fileName;           // +0x04
    QString position;           // +0x08
    QString position2;          // +0x0c
    int lineNum;                // +0x10
    float zOffset;              // +0x14
    float eOffset;              // +0x18
    int speedOffset;            // +0x1c
    int nozzleLeftTemp;         // +0x20
    int nozzleRightTemp;        // +0x24
    int bedTemp;                // +0x28
    int chamberTemp;            // +0x2c
    int extruderUsed;           // +0x30
    QString polarId;            // +0x34
    QString leftFan;            // +0x38
    QString rightFan;           // +0x3c
    QString chamberFan;         // +0x40
    QString clearFan;           // +0x44
    QString zAdjust;            // +0x48
    int gcodeTime;              // +0x4c
    QString appJobId;           // +0x50
    QString appThum;            // +0x54
    QString absolute_extrude;   // +0x58
    QString levelPrint;         // +0x5c
    int platerId;               // +0x60
    int filePos;                // +0x64
    QString excludeObjects;     // +0x68
};

class CPowerSavingModeFile {
public:
    int getPowerSavingMode(PrintContinueConfig &cfg);
    int setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

class Print : public QDialog {
    Q_OBJECT

public:
    void doCancelPrint();
    void showPrintState(Enum_Print_State state);
    void homePrintCancel();

    uint8_t pad14[0x38 - sizeof(QDialog)];
    ffsdk::Mutex m_mutex;           // +0x38
    uint8_t pad50[0x60 - 0x50];
    SerialObject *m_serial;         // +0x60
    bool m_flag64;                  // +0x64
    bool m_flag65;                  // +0x65
    uint8_t pad66[0xab - 0x66];
    bool m_flagab;                  // +0xab
    uint8_t padac[0x110 - 0xac];
    Enum_Print_State m_printState;  // +0x110
    int m_printMode;                // +0x114
};

static_assert(sizeof(PrintContinueConfig) == 0x6c, "PrintContinueConfig size");
static_assert(__builtin_offsetof(Print, m_mutex) == 0x38, "m_mutex offset");
static_assert(__builtin_offsetof(Print, m_serial) == 0x60, "m_serial offset");
static_assert(__builtin_offsetof(Print, m_flag65) == 0x65, "m_flag65 offset");
static_assert(__builtin_offsetof(Print, m_flagab) == 0xab, "m_flagab offset");
static_assert(__builtin_offsetof(Print, m_printState) == 0x110, "m_printState offset");
static_assert(__builtin_offsetof(Print, m_printMode) == 0x114, "m_printMode offset");

// Draft for 0x001426dc (_ZN5Print13doCancelPrintEv)
void Print::doCancelPrint()
{
    m_mutex.lock();
    showPrintState(m_printState);
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = nullptr;
        QCoreApplication::processEvents();
    }
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = nullptr;
    }
    if (!m_flag65) {
        m_flagab = true;
        if (m_printState == PrintStateCancel) {
            m_mutex.unlock();
            return;
        }
        m_printState = PrintStateCancel;
        QString msg = tr("Cancel printing...");
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->setLabelText(msg);
        } else {
            OneLableDialog::instOneLableDialog = new OneLableDialog(msg, nullptr);
        }
        OneLableDialog::instOneLableDialog->setVisible(true);
        qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "!readyWork";
        m_mutex.unlock();
        return;
    }
    if (m_printMode == 0 || m_printState == PrintStateCancel || m_printState == PrintStateComplete) {
        m_mutex.unlock();
        return;
    }
    m_flagab = true;
    m_printState = PrintStateCancel;
    m_serial->setNozzleHeat(0);
    m_serial->setPlatformHeat(0);
    PrintContinueConfig cfg;
    PowerSavingModeFile().getPowerSavingMode(cfg);
    cfg.powerFlag = "OFF";
    cfg.gcodeTime = 0;
    cfg.levelPrint = "OFF";
    cfg.excludeObjects = "";
    PowerSavingModeFile().setPowerSavingMode(cfg);
    if (m_serial) {
        m_serial->clearRecoveryExcludeObjects();
    }
    QString msg = tr("Cancel printing...");
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->setLabelText(msg);
    } else {
        OneLableDialog::instOneLableDialog = new OneLableDialog(msg, nullptr);
    }
    OneLableDialog::instOneLableDialog->setVisible(true);
    MainWindow::instMainWindow->setMainMachineStatus(CancelPrintStatus);
    if (m_printMode == 1) {
        qDebug() << __FUNCTION__ << "PRINT_FILE_NO_SEND";
        m_printMode = 0;
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, DefaultApi, false, false);
        m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, DefaultApi, false, false);
        m_serial->sendGcodeCmd("G1 Z200 F2000", true, DefaultApi, false, false);
        m_mutex.unlock();
        homePrintCancel();
        return;
    }
    qDebug() << __FUNCTION__ << "!PRINT_FILE_NO_SEND " << m_printMode;
    m_printState = PrintStateCancel;
    m_serial->stopBuild();
    m_mutex.unlock();
}
