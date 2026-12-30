#include <string.h>
#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFrame>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum APIType { API_TYPE_0 = 0, API_TYPE_1 = 1, API_TYPE_5 = 5 };
enum Icon_Type { ICON_WARN = 1 };

void *pthreadGuiderSaveCfg(void *arg);
void *pthreadAutoCalibration(void *arg);
extern void *pthreadTestShaper(void *arg);

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    void setPrinterStatus(bool b1, bool b2);
    bool getOpenLed();
};

class GuiderFilament : public QDialog {
public:
    static GuiderFilament *instGuiderFilament;
    explicit GuiderFilament(QWidget *parent = 0);
};

class GuiderStart : public QDialog {
public:
    static GuiderStart *instGuiderStart;
    explicit GuiderStart(QWidget *parent = 0);
};

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &name, int id);
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    void setPlatformHeat(int temperature);
    void setRightNozzleTemp(int temperature);
    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
    bool checkLevelPinStatus();
    QString sendGcodeCmd(QString command, bool wait, APIType api, bool flag1, bool flag2);
    void homeManager(bool x, bool y, bool z);
    QString cmdBedCalibration();
    void cmdShaperCalibration();
    void setCanPoweroff(bool enabled);
    void setSaveConfig(bool enabled);
    int apiClientOpen();
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ConfirmDialog(Icon_Type icon, QString message, QString button, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString message);

private:
    char reserved[0x18 - sizeof(QDialog)];
};

class Config {
public:
    void setLevelPrintPointZ(float value);
    void setCheckZFrist(bool enabled);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Ui_GuiderLevelPrint {
public:
    QPushButton *drop;         // +0x00
    QLabel *title;             // +0x04
    QWidget *warnWidget;       // +0x08
    QLabel *warnRed;           // +0x0c
    QLabel *warn;              // +0x10
    QToolButton *zAutoStop;    // +0x14
    QToolButton *zAutoAgain;   // +0x18
    QToolButton *back;         // +0x1c
    QWidget *calibrateWidget;  // +0x20
    QLabel *remain;            // +0x24
    QLabel *stepTip;           // +0x28
    QFrame *framePrePrint;     // +0x2c
    QLabel *step2_tip;         // +0x30
    QToolButton *step1;        // +0x34
    QToolButton *step3;        // +0x38
    QLabel *step3_tip;         // +0x3c
    QToolButton *step2;        // +0x40
    QLabel *step1_tip;         // +0x44
    QLabel *line;              // +0x48
    QToolButton *step4;        // +0x4c
    QLabel *step4_tip;         // +0x50

    void setupUi(QDialog *GuiderLevelPrint);
    void retranslateUi(QDialog *GuiderLevelPrint);
};

namespace Ui {
class GuiderLevelPrint : public Ui_GuiderLevelPrint {};
}

class GuiderLevelPrint : public QDialog {
public:
    static GuiderLevelPrint *instGuiderLevelPrint;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit GuiderLevelPrint(QWidget *parent = 0);
    virtual ~GuiderLevelPrint();

    void doStartLeveling();
    void doZCalibrationShowUI();
    void preAutoCalibration();
    void doSaveCfg();
    void saveCfg();
    void doRemainTime();
    void goLoadFilament();
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void preTestShaper();
    void doRecommendX();
    void doRecommendY();
    void completeTestShaper();
    void doStartShaper();
    void on_back_clicked();
    void on_drop_clicked();
    void slot_doAutoCalibrationMesh(QString message);
    void startSavePrinter();
    void homeFirst();
    void doAutoCalibration();
    void startTestShaper();
    void showBedMeshInfo(QString info);
    void doAutoCalibrationMesh();
    void sig_doAutoCalibrationMesh(QString msg);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_saveCfg();

private:
    Ui::GuiderLevelPrint *ui;  // +0x14
    SerialObject *m_serial;    // +0x18
    float m_pts[25][3];        // +0x1c..+0x147
    int m_148;                 // +0x148
    int m_14c;                 // +0x14c
    QTimer *m_timer;           // +0x150
    int m_154;                 // +0x154
    int m_158;                 // +0x158
    bool m_15c;                // +0x15c
    bool m_15d;                // +0x15d
    uint8_t pad_15e[2];        // +0x15e..+0x15f
    float m_160;               // +0x160
    bool m_164;                // +0x164
};

GuiderLevelPrint *GuiderLevelPrint::instGuiderLevelPrint = 0;

// COPY-ADDR: 0x001901a8
void GuiderLevelPrint::doStartLeveling() {
    m_serial->setCanPoweroff(false);
    ui->calibrateWidget->show();
    ui->warnWidget->hide();
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/step1.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step1_tip->setText(tr("Homing"));
    ui->step2_tip->setText(tr("Leveling"));
    ui->step3_tip->setText(tr("Vibration"));
    ui->step4_tip->setText(tr("Completed"));
    ui->step4->show();
    ui->step4_tip->show();
    m_154 = 490;
    m_158 = 0;
    ui->remain->setText("");
    QTimer::singleShot(100, this, "1homeFirst()");
}

// COPY-ADDR: 0x00190538
void GuiderLevelPrint::doZCalibrationShowUI() {
    m_serial->sendGcodeCmd("G1 Z50 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    QTimer::singleShot(200, this, "1preAutoCalibration()");
}

// COPY-ADDR: 0x001906e4
void GuiderLevelPrint::preAutoCalibration() {
    m_148 = 0;
    m_14c = 0;
    for (int i = 0; i < 25; ++i) {
        m_pts[i][0] = 0.0f;
        m_pts[i][1] = 0.0f;
        m_pts[i][2] = 0.0f;
    }
    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    ui->remain->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}

// COPY-ADDR: 0x0019073c
void GuiderLevelPrint::doSaveCfg() {
    m_serial->setSaveConfig(false);
    if (MainWindow::instMainWindow->getOpenLed()) {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, API_TYPE_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, API_TYPE_0, false, false);
    }
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->stepTip->setText(tr("Completed") + " !");
    m_serial->setCanPoweroff(true);
    QTimer::singleShot(3000, this, "1goLoadFilament()");
}

// COPY-ADDR: 0x00190b18
void GuiderLevelPrint::saveCfg() {
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, API_TYPE_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, API_TYPE_1, false, false);
    m_serial->setSaveConfig(false);
    sync();
    sig_saveCfg();
}

// COPY-ADDR: 0x00190c38
void GuiderLevelPrint::doRemainTime() {
    if (!m_164) {
        m_154--;
        if (m_154 == 0) {
            m_timer->stop();
        }
        int min = m_154 / 60;
        int sec = m_154 % 60;
        QString s = "";
        if (sec < 10) {
            s = "0" + QString().number(sec, 10);
        } else {
            s = QString().number(sec, 10);
        }
        ui->remain->setText(QString().number(min, 10) + " : " + s);
        ui->remain->setStyleSheet("color: #FFFFFF;font: 28px;font-weight:bold;");
        update();
    } else {
        float nozzleReal = m_serial->getNozzleRightRealTemp();
        int nozzleTarget = (int)m_serial->getNozzleRightTargetTemp();
        int bedReal = (int)m_serial->getBedRealTemp();
        int bedTarget = (int)m_serial->getBedTargetTemp();
        ui->remain->setText(
            tr("Extruder: ") + QString().number((int)nozzleReal, 10) + "/" + QString().number(nozzleTarget, 10) + "\xe2\x84\x83" + "\n"
            + tr("Platform: ") + QString().number(bedReal, 10) + "/" + QString().number(bedTarget, 10) + "\xe2\x84\x83");
        ui->remain->setStyleSheet("color: #FFFFFF;font: 23px;font-weight:bold;");
        update();
    }
}

// COPY-ADDR: 0x001916a8
void GuiderLevelPrint::goLoadFilament() {
    m_timer->stop();
    ui->remain->setVisible(false);
    m_154 = 0;
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
    }
    GuiderFilament::instGuiderFilament->setVisible(true);
    close();
}

// COPY-ADDR: 0x00191704
void GuiderLevelPrint::on_zAutoStop_clicked() {
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// COPY-ADDR: 0x0019174c
void GuiderLevelPrint::on_zAutoAgain_clicked() {
    ui->calibrateWidget->setVisible(true);
    ui->warnWidget->setVisible(false);
    ui->drop->setVisible(false);
    QTimer::singleShot(10, this, "1doStartLeveling()");
}

// COPY-ADDR: 0x00191788
void GuiderLevelPrint::preTestShaper() {
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    QTimer::singleShot(50, this, "1startTestShaper()");
}

// COPY-ADDR: 0x00191990
void GuiderLevelPrint::doRecommendX() {}

// COPY-ADDR: 0x00191994
void GuiderLevelPrint::doRecommendY() {}

// COPY-ADDR: 0x00191998
void GuiderLevelPrint::completeTestShaper() {
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    QTimer::singleShot(500, this, "1startSavePrinter()");
}

// COPY-ADDR: 0x00191ba0
void GuiderLevelPrint::doStartShaper() {
    m_serial->cmdShaperCalibration();
    sig_shapeComplete();
}

// COPY-ADDR: 0x00191be0
void GuiderLevelPrint::on_back_clicked() {
    if (!GuiderStart::instGuiderStart) {
        GuiderStart::instGuiderStart = new GuiderStart(0);
    }
    GuiderStart::instGuiderStart->setVisible(true);
    close();
}

// COPY-ADDR: 0x00191c24
void GuiderLevelPrint::on_drop_clicked() {
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// COPY-ADDR: 0x00191c6c
GuiderLevelPrint::~GuiderLevelPrint() {
    qCritical() << "../source/guider/guiderLevelPrint.cpp" << "~GuiderLevelPrint";
    MainWindow::instMainWindow->setPrinterStatus(false, false);
    if (m_timer != 0) {
        delete m_timer;
        m_timer = 0;
    }
    instGuiderLevelPrint = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00191e58
// SYMBOL: _ZN16GuiderLevelPrint26slot_doAutoCalibrationMeshE7QString
void GuiderLevelPrint::slot_doAutoCalibrationMesh(QString message) {
    QString tip;
    bool isErr = true;
    float points[25];
    m_15c = false;
    m_15d = false;
    m_serial->setPlatformHeat(0);
    m_serial->setRightNozzleTemp(0);
    m_serial->sendGcodeCmd("G1 Z100 F3000", true, API_TYPE_0, false, false);

    if (message.contains("No trigger")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else if (message.contains("Probe triggered prior to movement")) {
        tip = tr("Probe triggered prior to movement.\nplease check level sensor.");
    } else if (message.contains("Endstop x still triggered")) {
        tip = tr("Endstop x still triggered after retract.");
    } else if (message.contains("Endstop y still triggered")) {
        tip = tr("Endstop y still triggered after retract.");
    } else if (message.contains("Endstop z still triggered")) {
        tip = tr("Endstop z still triggered after retract.");
    } else if (message.contains("!!")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else {
        isErr = false;
        memset(points, 0, sizeof(points));
    }
    if (isErr) {
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, tip);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, QString(tip), ConfirmDialog::tr("Ok"), nullptr);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
    repaint();
    QCoreApplication::processEvents();
    m_serial->sendGcodeCmd("G1 Z100 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    ui->drop->setVisible(true);
    m_timer->stop();
    ui->remain->setVisible(false);
    m_154 = 0;
    m_serial->setCanPoweroff(true);
    ui->calibrateWidget->setVisible(false);
    ui->warnWidget->setVisible(true);
        return;
    }
        for (int i = 0; i < 25; ++i) {
            points[i] = (m_pts[i][0] + m_pts[i][1] + m_pts[i][2]) / 3.0f;
            qDebug() << __FUNCTION__ << "value: " << points[i];
        }
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 24 - i; ++j) {
                if (points[j] > points[j + 1]) {
                    float tmp = points[j];
                    points[j] = points[j + 1];
                    points[j + 1] = tmp;
                }
            }
        }
        if (points[0] > 4.0f || points[24] - points[0] > 4.0f) {
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
        ui->drop->setVisible(true);
        m_timer->stop();
        ui->remain->setVisible(false);
        m_154 = 0;
        ui->calibrateWidget->setVisible(false);
        ui->warnWidget->setVisible(true);
        m_serial->setCanPoweroff(true);
        m_164 = false;
        } else {
            ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
            ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
            ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
            ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
            ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
            ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
            ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
            const float center = (m_pts[12][0] + m_pts[12][1] + m_pts[12][2]) / 3.0f;
            getConfigFile()->configFile()->setLevelPrintPointZ(center);
            getConfigFile()->configFile()->setCheckZFrist(false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE SAVE=MESH_DATA", true, API_TYPE_0, false, false);
            m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
            QTimer::singleShot(100, this, SLOT(preTestShaper()));
        }
}

// COPY-ADDR: 0x00192aac
void GuiderLevelPrint::startSavePrinter() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadGuiderSaveCfg, this) != 0) {
        qCritical() << "../source/guider/guiderLevelPrint.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// COPY-ADDR: 0x00192d10
void GuiderLevelPrint::homeFirst() {
    qDebug() << "../source/guider/guiderLevelPrint.cpp" << __func__;
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_TYPE_0, false, false);
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    m_15c = false;
    m_15d = false;
    m_164 = true;
    QTimer::singleShot(100, this, "1doZCalibrationShowUI()");
}

// COPY-ADDR: 0x0019318c
void GuiderLevelPrint::doAutoCalibration() {
    QString msg = "";
    if (!m_serial->checkLevelPinStatus()) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
        if (!ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_WARN, msg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_WARN, msg);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        m_serial->sendGcodeCmd("G1 Z150 F6000", true, API_TYPE_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
        ui->drop->setVisible(true);
        m_timer->stop();
        ui->remain->setVisible(false);
        m_154 = 0;
        m_164 = false;
        m_serial->setCanPoweroff(true);
        ui->calibrateWidget->setVisible(false);
        ui->warnWidget->setVisible(true);
        return;
    }

    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadAutoCalibration, this) != 0) {
        qCritical() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// COPY-ADDR: 0x001936b8
void GuiderLevelPrint::startTestShaper() {
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadTestShaper, this);
    if (ret != 0) {
        qCritical() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}

// COPY-ADDR: 0x00193afc
GuiderLevelPrint::GuiderLevelPrint(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::GuiderLevelPrint)
{
    qCritical() << "../source/guider/guiderLevelPrint.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instGuiderLevelPrint = this;
    m_serial = SerialObject::getInstance("", 202);
    m_148 = 0;
    m_14c = 0;
    for (int i = 0; i < 25; ++i) {
        m_pts[i][0] = 0;
        m_pts[i][1] = 0;
        m_pts[i][2] = 0;
    }
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showBedMeshInfo(QString)));
    connect(this, SIGNAL(sig_doAutoCalibrationMesh(QString)), this, SLOT(slot_doAutoCalibrationMesh(QString)));
    connect(this, SIGNAL(sig_recommendX()), this, SLOT(doRecommendX()));
    connect(this, SIGNAL(sig_recommendY()), this, SLOT(doRecommendY()));
    connect(this, SIGNAL(sig_shapeComplete()), this, SLOT(completeTestShaper()));
    connect(this, SIGNAL(sig_saveCfg()), this, SLOT(doSaveCfg()));
    ui->drop->setVisible(false);
    ui->back->setVisible(false);
    ui->calibrateWidget->setVisible(true);
    ui->warnWidget->setVisible(false);
    m_164 = false;
    m_160 = 0;
    m_15c = false;
    m_15d = false;
    ui->remain->setVisible(false);
    m_154 = 540;
    m_158 = 0;
    m_timer = new QTimer();
    m_timer->stop();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doRemainTime()));
    ui->stepTip->setText(tr("The printer is under self-detecting and it may take several minutes"));
    MainWindow::instMainWindow->setPrinterStatus(true, true);
    QTimer::singleShot(20, this, SLOT(doStartLeveling()));
}

// COPY-ADDR: 0x00193f04
void GuiderLevelPrint::showBedMeshInfo(QString info) {
    qDebug() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "bedInfo: " << info;
    if (info.contains("z=")) {
        float z = info.section(QRegExp("[=/]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
        if (m_15d) {
            m_160 = z;
            m_15c = true;
        } else {
            if (m_148 >= 25) {
                return;
            }
            m_pts[m_148][m_14c] = z;
            m_14c++;
            if (m_14c >= 3) {
                m_14c = 0;
                m_148++;
            }
        }
    }
    if (info.contains("Calculating the best", Qt::CaseInsensitive) && info.contains("for x axis", Qt::CaseInsensitive)) {
        sig_recommendX();
    }
    if (info.contains("Calculating the best", Qt::CaseInsensitive) && info.contains("for y axis", Qt::CaseInsensitive)) {
        sig_recommendY();
    }
    if (info.contains("Recommended", Qt::CaseInsensitive)) {
        QStringList parts = info.split(',');
        if (parts.size() >= 2) {
            QString type = parts.at(0).trimmed();
            type = type.mid(type.indexOf('=') + 1, type.length()).trimmed();
            qDebug() << "type: " << type;
            QString hz = parts.at(1).trimmed();
            hz = hz.mid(hz.indexOf('=') + 1, hz.length()).replace("Hz", "").trimmed();
            qDebug() << "Hz: " << hz;
            if (info.contains("shaper_type_y")) {
                QString cmd = "SHAPER_FREQ_Y=" + hz + " SHAPER_TYPE_Y=" + type;
            }
            if (info.contains("shaper_type_x")) {
                QString cmd = "SHAPER_FREQ_X=" + hz + " SHAPER_TYPE_X=" + type;
            }
        }
    }
}

// COPY-ADDR: 0x00194c20
void GuiderLevelPrint::doAutoCalibrationMesh() {
    m_15c = false;
    m_15d = true;
    m_160 = 0.0f;
    m_serial->setPlatformHeat(60);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, false, true)) {
        sleep(1);
    }
    m_serial->setRightNozzleTemp(230);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    m_serial->checkLevelPinStatus();
    sleep(1);
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true, API_TYPE_0, false, false);
    if (ret.contains("No trigger") || ret.contains("Probe triggered prior to movement") || ret.contains("!!")) {
        sig_doAutoCalibrationMesh(ret);
        return;
    }
    do {
        sleep(1);
    } while (!m_15c);
    m_15c = false;
    m_15d = false;
    qDebug() << __func__ << "probe calibrate z: " << m_160;
    m_serial->sendGcodeCmd("ABORT", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M106 P0 S255", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_TYPE_0, false, false);
    float z = m_160 + 0.15;
    m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(z) + " F3000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_TYPE_0, false, false);
    float z2 = z - 0.1;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(z2) + " F3000", true, API_TYPE_0, false, false);
    m_serial->setRightNozzleTemp(120);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    sleep(1);
    m_158 = m_154;
    m_serial->sendGcodeCmd("G1 X-20 Y107 F1200", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_TYPE_0, false, false);
    m_serial->checkLevelPinStatus();
    sleep(1);
    m_164 = false;
    ret = m_serial->cmdBedCalibration();
    sig_doAutoCalibrationMesh(ret);
}

// COPY-ADDR: 0x00195a38
void Ui_GuiderLevelPrint::retranslateUi(QDialog *GuiderLevelPrint) {
    GuiderLevelPrint->setWindowTitle(QApplication::translate("GuiderLevelPrint", "Dialog", 0, QApplication::UnicodeUTF8));
    drop->setText(QApplication::translate("GuiderLevelPrint", "Skip", 0, QApplication::UnicodeUTF8));
    title->setText(QApplication::translate("GuiderLevelPrint", "Calibration ", 0, QApplication::UnicodeUTF8));
    warnRed->setText(QApplication::translate("GuiderLevelPrint", "Abnormal leveling data. Please check:\n\n1. Whether there are residues left on the nozzle;\n2. Whether the platform is clean or not;\n3. Whether the flexible plate is properly installed;\n4. Whether it is clean between the flexible plate and magnetic sheet.", 0, QApplication::UnicodeUTF8));
    warn->setText(QApplication::translate("GuiderLevelPrint", "Please click [Recalibration]. If still fails, please contact after-sales team.", 0, QApplication::UnicodeUTF8));
    zAutoStop->setText(QApplication::translate("GuiderLevelPrint", "Cancel", 0, QApplication::UnicodeUTF8));
    zAutoAgain->setText(QApplication::translate("GuiderLevelPrint", "Recalibration", 0, QApplication::UnicodeUTF8));
    back->setText(QApplication::translate("GuiderLevelPrint", "Back", 0, QApplication::UnicodeUTF8));
    remain->setText(QApplication::translate("GuiderLevelPrint", "5:00", 0, QApplication::UnicodeUTF8));
    stepTip->setText(QApplication::translate("GuiderLevelPrint", "The printer is under self-detecting and it may take several minutes", 0, QApplication::UnicodeUTF8));
    step2_tip->setText(QApplication::translate("GuiderLevelPrint", "Leveling", 0, QApplication::UnicodeUTF8));
    step1->setText(QString());
    step3->setText(QString());
    step3_tip->setText(QApplication::translate("GuiderLevelPrint", "Completed", 0, QApplication::UnicodeUTF8));
    step2->setText(QString());
    step1_tip->setText(QApplication::translate("GuiderLevelPrint", "Homing", 0, QApplication::UnicodeUTF8));
    line->setText(QString());
    step4->setText(QString());
    step4_tip->setText(QApplication::translate("GuiderLevelPrint", "Completed", 0, QApplication::UnicodeUTF8));
}

// COPY-ADDR: 0x00195f2c
void Ui_GuiderLevelPrint::setupUi(QDialog *GuiderLevelPrint) {
    if (GuiderLevelPrint->objectName().isEmpty())
        GuiderLevelPrint->setObjectName(QString::fromUtf8("GuiderLevelPrint"));
    GuiderLevelPrint->resize(800, 480);
    GuiderLevelPrint->setStyleSheet(QString::fromUtf8("background-color: #000000;"));
    drop = new QPushButton(GuiderLevelPrint);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(580, 10, 200, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#000000;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    title = new QLabel(GuiderLevelPrint);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 501, 50));
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    title->setFont(font);
    title->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    warnWidget = new QWidget(GuiderLevelPrint);
    warnWidget->setObjectName(QString::fromUtf8("warnWidget"));
    warnWidget->setGeometry(QRect(10, 80, 761, 391));
    warnRed = new QLabel(warnWidget);
    warnRed->setObjectName(QString::fromUtf8("warnRed"));
    warnRed->setGeometry(QRect(20, 0, 741, 201));
    QPalette palette;
    QBrush brush(QColor(237, 81, 109, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(0, 0, 0, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    warnRed->setPalette(palette);
    warnRed->setFont(font);
    warnRed->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\n"));
    warnRed->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignTop);
    warn = new QLabel(warnWidget);
    warn->setObjectName(QString::fromUtf8("warn"));
    warn->setGeometry(QRect(20, 214, 741, 81));
    QPalette palette1;
    QBrush brush2(QColor(255, 255, 255, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    warn->setPalette(palette1);
    warn->setFont(font);
    warn->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\n"));
    warn->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    zAutoStop = new QToolButton(warnWidget);
    zAutoStop->setObjectName(QString::fromUtf8("zAutoStop"));
    zAutoStop->setGeometry(QRect(425, 330, 160, 48));
    zAutoStop->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:20px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}"));
    zAutoStop->setToolButtonStyle(Qt::ToolButtonIconOnly);
    zAutoAgain = new QToolButton(warnWidget);
    zAutoAgain->setObjectName(QString::fromUtf8("zAutoAgain"));
    zAutoAgain->setGeometry(QRect(590, 330, 160, 48));
    zAutoAgain->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:20px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    zAutoAgain->setToolButtonStyle(Qt::ToolButtonIconOnly);
    back = new QToolButton(warnWidget);
    back->setObjectName(QString::fromUtf8("back"));
    back->setGeometry(QRect(10, 323, 221, 68));
    back->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:25px;\nborder:none;\nbackground-color:#000000;\nborder-radius:10px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    back->setIcon(icon);
    back->setIconSize(QSize(68, 68));
    back->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    warn->raise();
    zAutoStop->raise();
    zAutoAgain->raise();
    back->raise();
    warnRed->raise();
    calibrateWidget = new QWidget(GuiderLevelPrint);
    calibrateWidget->setObjectName(QString::fromUtf8("calibrateWidget"));
    calibrateWidget->setGeometry(QRect(20, 70, 761, 321));
    remain = new QLabel(calibrateWidget);
    remain->setObjectName(QString::fromUtf8("remain"));
    remain->setGeometry(QRect(153, 80, 440, 71));
    QPalette palette2;
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    remain->setPalette(palette2);
    QFont font1;
    font1.setBold(true);
    font1.setStyle(QFont::StyleNormal);
    font1.setWeight(75);
    remain->setFont(font1);
    remain->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 23px;\nfont-weight:bold;"));
    remain->setAlignment(Qt::AlignCenter);
    stepTip = new QLabel(calibrateWidget);
    stepTip->setObjectName(QString::fromUtf8("stepTip"));
    stepTip->setGeometry(QRect(0, 27, 761, 50));
    stepTip->setFont(font);
    stepTip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    stepTip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    framePrePrint = new QFrame(calibrateWidget);
    framePrePrint->setObjectName(QString::fromUtf8("framePrePrint"));
    framePrePrint->setGeometry(QRect(0, 170, 771, 161));
    framePrePrint->setStyleSheet(QString::fromUtf8("background-color:#000000;\nborder:0px;"));
    framePrePrint->setFrameShape(QFrame::StyledPanel);
    framePrePrint->setFrameShadow(QFrame::Raised);
    step2_tip = new QLabel(framePrePrint);
    step2_tip->setObjectName(QString::fromUtf8("step2_tip"));
    step2_tip->setGeometry(QRect(204, 60, 161, 90));
    step2_tip->setFont(font);
    step2_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step2_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    step1 = new QToolButton(framePrePrint);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(90, 7, 28, 28));
    step1->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step1.png);\n}"));
    step3 = new QToolButton(framePrePrint);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(450, 8, 28, 28));
    step3->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step3.png);\n}"));
    step3_tip = new QLabel(framePrePrint);
    step3_tip->setObjectName(QString::fromUtf8("step3_tip"));
    step3_tip->setGeometry(QRect(374, 60, 181, 90));
    step3_tip->setFont(font);
    step3_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step3_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    step2 = new QToolButton(framePrePrint);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(270, 7, 28, 28));
    step2->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step2.png);\ncolor:rgba(255,255,255,95);\n}"));
    step1_tip = new QLabel(framePrePrint);
    step1_tip->setObjectName(QString::fromUtf8("step1_tip"));
    step1_tip->setGeometry(QRect(14, 60, 181, 90));
    step1_tip->setFont(font);
    step1_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;"));
    step1_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    line = new QLabel(framePrePrint);
    line->setObjectName(QString::fromUtf8("line"));
    line->setGeometry(QRect(105, 20, 540, 1));
    line->setStyleSheet(QString::fromUtf8("background-color:#008245;"));
    step4 = new QToolButton(framePrePrint);
    step4->setObjectName(QString::fromUtf8("step4"));
    step4->setGeometry(QRect(628, 8, 28, 28));
    step4->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step4.png);\n}"));
    step4_tip = new QLabel(framePrePrint);
    step4_tip->setObjectName(QString::fromUtf8("step4_tip"));
    step4_tip->setGeometry(QRect(560, 60, 181, 90));
    step4_tip->setFont(font);
    step4_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step4_tip->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    step3_tip->raise();
    step1_tip->raise();
    line->raise();
    step2->raise();
    step3->raise();
    step1->raise();
    step4->raise();
    step4_tip->raise();
    step2_tip->raise();
    stepTip->raise();
    remain->raise();
    framePrePrint->raise();

    retranslateUi(GuiderLevelPrint);

    QMetaObject::connectSlotsByName(GuiderLevelPrint);
}
