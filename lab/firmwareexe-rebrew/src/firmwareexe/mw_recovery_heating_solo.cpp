#include <stdint.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

enum APIType { API_TYPE_0 = 0 };

class SerialObject {
public:
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool, bool);
    void setRightNozzleTemp(int temperature);
};

class OneLableDialog : public QWidget {
public:
    static OneLableDialog *instOneLableDialog;
    uint8_t pad[0x1c - sizeof(QWidget)];

    OneLableDialog(QString text, QWidget *parent);
    void setLabelText(QString text);
};

struct PrintContinueConfig {
    PrintContinueConfig();
    ~PrintContinueConfig();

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
    int getPowerSavingMode(PrintContinueConfig &cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class MainWindow : public QMainWindow {
    SerialObject *m_serial;
    uint8_t reserved[0x1d1 - 0x18];
    bool m_isRecoveryPrint;

public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *message) { return staticMetaObject.tr(message, 0); }
    void recoveryPrintHeating();
    void showPrintWidget(QString file, bool level, bool recovery, int fileType);
};

void deleteLevelPrintData();

static const char *__attribute__((used)) s_rodata_anchor_rh() { return __func__; }

// QString cleanup and the recovery branch layout still differ.
// UNPROMOTED: FIRMWAREEXE 0x0005a888
// UNPROMOTED_SYMBOL: _ZN10MainWindow20recoveryPrintHeatingEv
void MainWindow::recoveryPrintHeating()
{
    const int realTemp = m_serial->getNozzleRightRealTemp();
    const int targetTemp = m_serial->getNozzleRightTargetTemp();
    const QString label = tr("Please wait the temperature.") + "\n" + tr("Extruder: ")
                          + QString().number(realTemp) + " / " + QString().number(targetTemp);
    if (OneLableDialog::instOneLableDialog)
        OneLableDialog::instOneLableDialog->setLabelText(label);
    update();

    if (targetTemp != 0 && realTemp >= targetTemp - 2) {
        m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("G1 E-1 F1000", true, API_TYPE_0, false, false);
        m_serial->setRightNozzleTemp(0);
        if (OneLableDialog::instOneLableDialog) {
            OneLableDialog::instOneLableDialog->close();
            OneLableDialog::instOneLableDialog = 0;
        }

        if (m_isRecoveryPrint) {
            PrintContinueConfig cfg;
            PowerSavingModeFile().getPowerSavingMode(cfg);
            const bool levelPrint = cfg.levelPrint == "ON";
            showPrintWidget(cfg.fileName, levelPrint, true, cfg.platerId);
        } else {
            PrintContinueConfig cfg;
            PowerSavingModeFile().getPowerSavingMode(cfg);
            qDebug() << "../source/mainWindow.cpp" << __func__ << "powerOff: " << cfg.powerFlag;
            if (cfg.levelPrint == "ON")
                deleteLevelPrintData();
            sync();

            const QString homing = tr("Go Homing...");
            if (WaitMovieDialog::instWaitMovieDialog)
                WaitMovieDialog::instWaitMovieDialog->setLabelText(homing);
            else
                WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(homing);
            WaitMovieDialog::instWaitMovieDialog->setVisible(true);
            repaint();
            QCoreApplication::processEvents();
            QTimer::singleShot(20, this, SLOT(goHome()));
        }
        m_isRecoveryPrint = false;
    } else {
        QTimer::singleShot(1000, this, SLOT(recoveryPrintHeating()));
    }
}
