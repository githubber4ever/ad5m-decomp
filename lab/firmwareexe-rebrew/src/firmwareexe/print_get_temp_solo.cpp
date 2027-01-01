#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

#include <cstdint>
#include <unistd.h>

enum APIType { API_TYPE_0 = 0 };
enum ExtruderType { EXTRUDER_2 = 2 };

class Config {
public:
    void setPrinterTotalTime(int inc);
    bool getRightFilamentDetect();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void setPrintBuildTime(int t);
};

class SerialObject {
public:
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    int getRealPrintSpeed();
    bool getE0Filament();
    void setRightNozzleTemp(int temp);
    bool waitArriveTemperature(bool b1, bool b2, bool b3);
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
};

namespace Ui {
class Print {
public:
    uint8_t pad00[0x110];
    QLabel *extruderL;    // +0x110
    uint8_t pad114[0x130 - 0x114];
    QLabel *extruderAdm;  // +0x130
    QLabel *extruderTAdm;
    QLabel *extruderT;
    QLabel *platform;
    QLabel *platformAdm;
    QLabel *bedTAdm;
    QLabel *bedT;
    QLabel *label_time;
};
} // namespace Ui

class Print : public QObject {
public:
    uint8_t pad08[0x2c - sizeof(QObject)];
    Ui::Print *ui;           // +0x2c
    uint8_t pad30[0x60 - 0x30];
    SerialObject *m_serial;  // +0x60
    int m_printState;
    int m_printMode;
    int m_buildTime;
    int m_minCounter;
    int m_totalTime;
    float m_progress;
    bool m_showRemaining;
    bool m_isRecovery;
    int m_pauseNozzleTemp;
    bool m_aa;
    bool m_ac;
    bool m_ad;
    QMutex m_qtMutex;

    void checkTvocFan();
    void homePrintRealSpeed(int speed);
    void noFilament(ExtruderType type);
    void startPrint();
    void getTemperature();
};

static const char *__attribute__((used)) s_rodata_anchor_gt() { return __func__; }

// Draft for 0x00134800 (_ZN5Print14getTemperatureEv)
void Print::getTemperature()
{
    int curExt = m_serial->getNozzleRightRealTemp();
    int tarExt = m_serial->getNozzleRightTargetTemp();
    int curBed = m_serial->getBedRealTemp();
    int tarBed = m_serial->getBedTargetTemp();

    if (tarExt == 0) {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        if (ui->extruderTAdm->isVisible() || ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(false);
            ui->extruderT->setVisible(false);
        }
    } else {
        ui->extruderL->setText(QString().number(curExt) + "℃");
        ui->extruderAdm->setText(QString().number(curExt) + "℃");
        ui->extruderTAdm->setText(QString().number(tarExt) + "℃");
        ui->extruderT->setText(QString().number(tarExt) + "℃");
        if (!ui->extruderTAdm->isVisible() || !ui->extruderT->isVisible()) {
            ui->extruderTAdm->setVisible(true);
            ui->extruderT->setVisible(true);
        }
    }

    if (tarBed == 0) {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        if (ui->bedTAdm->isVisible() || ui->bedT->isVisible()) {
            ui->bedT->setVisible(false);
            ui->bedTAdm->setVisible(false);
        }
    } else {
        ui->platform->setText(QString().number(curBed) + "℃");
        ui->platformAdm->setText(QString().number(curBed) + "℃");
        ui->bedTAdm->setText(QString().number(tarBed) + "℃");
        ui->bedT->setText(QString().number(tarBed) + "℃");
        if (!ui->bedTAdm->isVisible() || !ui->bedT->isVisible()) {
            ui->bedT->setVisible(true);
            ui->bedTAdm->setVisible(true);
        }
    }

    checkTvocFan();
    homePrintRealSpeed(m_serial->getRealPrintSpeed());

    if (m_aa && (curBed - tarBed) <= 6) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0");
        m_aa = false;
    }

    if (m_printState == 2) {
        m_qtMutex.lock();
        m_buildTime++;
        m_qtMutex.unlock();
        MainWindow::instMainWindow->setPrintBuildTime(m_buildTime);

        m_minCounter++;
        if (m_minCounter >= 60) {
            m_minCounter = 0;
            getConfigFile()->configFile()->setPrinterTotalTime(1);
        }

        if (m_showRemaining) {
            int rem = m_totalTime * (1.0 - m_progress);
            ui->label_time->setText(staticMetaObject.tr("Remaining: ", 0) +
                                    QString::number(rem / 3600) + "h " +
                                    QString::number((rem % 3600) / 60) + "min");
        } else {
            ui->label_time->setText(staticMetaObject.tr("Printing: ", 0) +
                                    QString::number(m_buildTime / 3600) + "h " +
                                    QString::number((m_buildTime % 3600) / 60) + "min");
        }

        if (!m_serial->getE0Filament() && getConfigFile()->configFile()->getRightFilamentDetect()) {
            noFilament(EXTRUDER_2);
            sleep(1);
        }
    }

    if (m_printMode == 1 && !m_ac) {
        if (m_serial->waitArriveTemperature(false, false, true) && !m_ad) {
            m_ad = true;
            if (m_isRecovery) {
                m_serial->setRightNozzleTemp(m_pauseNozzleTemp - 40);
            } else {
                m_serial->setRightNozzleTemp(m_pauseNozzleTemp);
            }
            sleep(1);
            QCoreApplication::processEvents();
            sleep(1);
            QCoreApplication::processEvents();
        }
        if (m_serial->waitArriveTemperature(false, true, false) && m_ad) {
            m_printMode = 2;
            startPrint();
        }
    }

    QTimer::singleShot(1000, this, SLOT(getTemperature()));
}
