#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtGui/QDialog>

namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
};
}

enum Enum_Print_State { Print_State_Stop = 6, Print_State_Complete = 7 };
enum Machine_Status { Machine_Status_Canceling = 4 };
enum APIType { API_TYPE_0 = 0 };

class SerialObject {
public:
    void setNozzleHeat(int temperature);
    void setPlatformHeat(int temperature);
    void clearRecoveryExcludeObjects();
    void stopBuild();
    QString sendGcodeCmd(QString command, bool wait, APIType type, bool flag1, bool flag2);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
};

class LcdProtect : public QDialog {
public:
    static LcdProtect *instLcdProtect;
};

class ResumeDialog : public QDialog {
public:
    static ResumeDialog *instResumeDialog;
};

class OneLableDialog : public QDialog {
    char pad[0x1c - sizeof(QDialog)];

public:
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString text, QWidget *parent);
    void setLabelText(QString text);
};

struct PrintContinueConfig {
    QString powerFlag;
    QString fileName;
    QString position;
    QString position2;
    int lineNum;
    float zOffset;
    float eOffset;
    int speedOffset;
    int nozzleLeftTemp;
    int nozzleRightTemp;
    int bedTemp;
    int chamberTemp;
    int extruderUsed;
    QString polarId;
    QString leftFan;
    QString rightFan;
    QString chamberFan;
    QString clearFan;
    QString zAdjust;
    int gcodeTime;
    QString appJobId;
    QString appThum;
    QString absolute_extrude;
    QString levelPrint;
    int platerId;
    int filePos;
    QString excludeObjects;
};

class CPowerSavingModeFile {
public:
    int getPowerSavingMode(PrintContinueConfig &config);
    int setPowerSavingMode(PrintContinueConfig config);
};

CPowerSavingModeFile &PowerSavingModeFile();

class Print : public QDialog {
    char padToMutex[0x38 - sizeof(QDialog)];
    ffsdk::Mutex m_mutex;
    char padToSerial[0x60 - 0x38 - sizeof(ffsdk::Mutex)];
    SerialObject *m_serial;
    char pad64;
    bool m_prepared;
    char padToCancel[0xab - 0x66];
    bool m_ab;
    char padToState[0x110 - 0xac];
    Enum_Print_State m_printState;
    int m_printMode;

    void showPrintState(Enum_Print_State state);
    void homePrintCancel();

public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *message) { return staticMetaObject.tr(message, 0); }
    void doCancelPrint();
};

void Print::doCancelPrint()
{
    m_mutex.lock();
    showPrintState(m_printState);

    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = 0;
        QCoreApplication::processEvents();
    }
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }

    if (m_prepared) {
        if (m_printMode != 0 && m_printState != Print_State_Stop && m_printState != Print_State_Complete) {
            m_ab = true;
            m_printState = Print_State_Stop;
            m_serial->setNozzleHeat(0);
            m_serial->setPlatformHeat(0);
            PrintContinueConfig config;
            PowerSavingModeFile().getPowerSavingMode(config);
            config.powerFlag = "OFF";
            config.gcodeTime = 0;
            config.levelPrint = "OFF";
            config.excludeObjects = "";
            PowerSavingModeFile().setPowerSavingMode(config);
            if (m_serial) {
                m_serial->clearRecoveryExcludeObjects();
            }

            const QString message = tr("Cancel printing...");
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(message);
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(tr("Cancel printing..."), 0);
            }
            OneLableDialog::instOneLableDialog->show();
            MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Canceling);

            if (m_printMode != 1) {
                qDebug() << __func__ << "!PRINT_FILE_NO_SEND " << m_printMode;
                m_printState = Print_State_Stop;
                m_serial->stopBuild();
                m_mutex.unlock();
                return;
            }
            qDebug() << __func__ << "PRINT_FILE_NO_SEND";
            m_printMode = 0;
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("G1 Z200 F2000", true, API_TYPE_0, false, false);
            m_mutex.unlock();
            homePrintCancel();
            return;
        }
    } else {
        m_ab = true;
        if (m_printState != Print_State_Stop) {
            m_printState = Print_State_Stop;
            const QString message = tr("Cancel printing...");
            if (OneLableDialog::instOneLableDialog) {
                OneLableDialog::instOneLableDialog->setLabelText(message);
            } else {
                OneLableDialog::instOneLableDialog = new OneLableDialog(tr("Cancel printing..."), 0);
            }
            OneLableDialog::instOneLableDialog->show();
            qDebug() << "../source/UI/print.cpp" << __func__ << "!readyWork";
            m_mutex.unlock();
            return;
        }
    }
    m_mutex.unlock();
}
