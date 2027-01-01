#include <iostream>
#include <pthread.h>
#include <stdint.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QMovie>
#include <QtGui/QProgressBar>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_Print {
public:
    QWidget *widgetCalData; // +0x0
    QWidget *dataWidget; // +0x4
    QLabel *min; // +0x8
    QLabel *max; // +0xc
    QLabel *dataInfo; // +0x10
    QToolButton *dataCancel; // +0x14
    QToolButton *dataReply; // +0x18
    QWidget *widget; // +0x1c
    QLabel *point4; // +0x20
    QLabel *point5; // +0x24
    QLabel *point1; // +0x28
    QLabel *point3; // +0x2c
    QLabel *point2; // +0x30
    QLabel *point9; // +0x34
    QLabel *point6; // +0x38
    QLabel *point10; // +0x3c
    QLabel *point8; // +0x40
    QLabel *point7; // +0x44
    QLabel *point11; // +0x48
    QLabel *point12; // +0x4c
    QLabel *point13; // +0x50
    QLabel *point14; // +0x54
    QLabel *point15; // +0x58
    QLabel *point18; // +0x5c
    QLabel *point17; // +0x60
    QLabel *point19; // +0x64
    QLabel *point16; // +0x68
    QLabel *point20; // +0x6c
    QLabel *point23; // +0x70
    QLabel *point25; // +0x74
    QLabel *point24; // +0x78
    QLabel *point21; // +0x7c
    QLabel *point22; // +0x80
    QLabel *labelValueShow; // +0x84
    QLabel *labelRealStep; // +0x88
    QLabel *labelStepTotal; // +0x8c
    QLabel *labelValue; // +0x90
    QLabel *autoWarn; // +0x94
    QLabel *before; // +0x98
    QLabel *end; // +0x9c
    QLabel *set; // +0xa0
    QWidget *widgetAllPrint; // +0xa4
    QWidget *widgetPrint; // +0xa8
    QLabel *fileName; // +0xac
    QToolButton *pause; // +0xb0
    QToolButton *stop; // +0xb4
    QLabel *thumbnail; // +0xb8
    QToolButton *resume; // +0xbc
    QProgressBar *progressBar; // +0xc0
    QLabel *status; // +0xc4
    QLabel *showProgress; // +0xc8
    QLabel *buildTimelabel; // +0xcc
    QToolButton *exclude; // +0xd0
    QFrame *framePrePrint; // +0xd4
    QLabel *prePrint; // +0xd8
    QToolButton *step1; // +0xdc
    QToolButton *step2; // +0xe0
    QToolButton *step3; // +0xe4
    QToolButton *step4; // +0xe8
    QLabel *line; // +0xec
    QLabel *step1_tip; // +0xf0
    QLabel *step2_tip; // +0xf4
    QLabel *step3_tip; // +0xf8
    QLabel *step4_tip; // +0xfc
    QLabel *line2; // +0x100
    QLabel *line3; // +0x104
    QWidget *widgetADMPRO; // +0x108
    QToolButton *platform; // +0x10c
    QToolButton *extruderL; // +0x110
    QToolButton *led; // +0x114
    QToolButton *info; // +0x118
    QLabel *fan; // +0x11c
    QLabel *extruderT; // +0x120
    QLabel *bedT; // +0x124
    QWidget *widgetADM; // +0x128
    QToolButton *platformAdm; // +0x12c
    QToolButton *extruderAdm; // +0x130
    QToolButton *infoAdm; // +0x134
    QLabel *bedTAdm; // +0x138
    QLabel *extruderTAdm; // +0x13c
    QWidget *widgetTwo; // +0x140
    QFrame *framePrint; // +0x144
    QToolButton *detail; // +0x148
    QWidget *onePage; // +0x14c
    QLabel *labelSpeed; // +0x150
    QLabel *labelFill; // +0x154
    QToolButton *speedInc; // +0x158
    QLabel *showZ; // +0x15c
    QLabel *showFilamentType; // +0x160
    QLabel *labelLayerTotal; // +0x164
    QLabel *showLayerTotal; // +0x168
    QToolButton *speedDec; // +0x16c
    QToolButton *zDec; // +0x170
    QLabel *showFill; // +0x174
    QLabel *labelZ; // +0x178
    QToolButton *zInc; // +0x17c
    QLabel *labelRealSpeed; // +0x180
    QLabel *showSpeed; // +0x184
    QLabel *labelFilamentType; // +0x188
    QLabel *showRealSpeed; // +0x18c
    QToolButton *coolRightFanInc; // +0x190
    QToolButton *coolRightFanDec; // +0x194
    QLabel *coolRightFan; // +0x198
    QLabel *labelCoolRightFan; // +0x19c
    QLabel *chamberFan; // +0x1a0
    QToolButton *chamberDec; // +0x1a4
    QToolButton *chamberInc; // +0x1a8
    QLabel *labelChamberFan; // +0x1ac
    QToolButton *back; // +0x1b0
    QLabel *label; // +0x1b4

    void setupUi(QDialog *Print);
    void retranslateUi(QDialog *Print);
};

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();

private:
    pthread_mutex_t m_mutex;
};
}

enum APIType { DefaultApi = 0 };
enum Machine_Status { Printing = 5 };
enum Move_Mode { PrintMove = 4 };

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &device, int port);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    QString sendGcodeCmd(QString command, bool wait, APIType type, bool check, bool trace);
};

class FlashClient : public QObject {
public:
    void startPrint(QString path);
};

class PolarClient : public QObject {
public:
    void sendPrintingStatus(QString path);
};

class MainWindow : public QMainWindow {
    uint8_t padToAppClient[0x144 - sizeof(QMainWindow)];

public:
    QObject *m_appClient;
    QObject *m_orcaServer;

private:
    uint8_t pad14c[0x2d0 - 0x14c];

public:
    QObject *m_serverListener;
    uint8_t pad2d4[4];
    PolarClient *m_polarClient;
    uint8_t pad2dc[4];
    FlashClient *m_flashClient;

    static MainWindow *instMainWindow;
    void setMoveMode(Move_Mode mode);
    void setMainMachineStatus(Machine_Status status);
    void setPrintFileName(QString path);
    void setPrintTimeUsed(int time);
    void setPrintBuildTime(int time);
    void setPrintProgressValue(float value);
    void setPrintFilamentStatus(bool status);
};

class Config {
public:
    float getzProbeOffset();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class LcdProtect : public QWidget {
public:
    static LcdProtect *instLcdProtect;
};

struct EXCLUDE_OBJECT {
    std::string name;
    bool flag04;
    int field08;
    int field0c;
    bool flag10;
    std::string path;
};

template <> void QList<EXCLUDE_OBJECT>::clear();

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    float m_f2c;             // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
};

struct PrintContinueConfig {
    PrintContinueConfig();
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

class Print : public QDialog {
    Q_OBJECT

public:
    Print(QString path, bool isLocalPrint, bool isPrint, int platerId, QWidget *parent);
    ~Print();
    static Print *instPrint;
    void initFanControl();
    void initPrintStep();
    void showDetailWidget(bool visible);
    void printBuildToMain();
    void setPrintSetInfo(PrintSetInfo &info);
    void checkLevelEachPrint();

    QTimer *m_recoveryTimer; // +0x14
    bool m_flag18; // +0x18
    bool m_flag19; // +0x19
    uint8_t pad1a[0xa];
    QString m_title; // +0x24
    bool m_flag28; // +0x28
    uint8_t pad29[0x3];
    Ui_Print *ui; // +0x2c
    bool m_isCancel; // +0x30
    uint8_t pad31[0x3];
    int m_platerId; // +0x34
    ffsdk::Mutex m_mutex; // +0x38
    QMutex m_qtMutex; // +0x50
    QString m_printFilePath; // +0x54
    QString m_file58; // +0x58
    QString m_file5c; // +0x5c
    SerialObject *m_serial; // +0x60
    bool m_flag64; // +0x64
    bool m_flag65; // +0x65
    bool m_flag66; // +0x66
    uint8_t pad67[0x1];
    pthread_mutex_t m_startMutex; // +0x68
    pthread_mutex_t m_progressMutex; // +0x80
    bool m_flag98; // +0x98
    bool m_showDetails; // +0x99
    bool m_isRecovery; // +0x9a
    bool m_isLevelRecovery; // +0x9b
    bool m_flag9c; // +0x9c
    bool m_isLocalPrint; // +0x9d
    uint8_t pad9e[0x2];
    int m_printMode; // +0xa0
    bool m_flaga4; // +0xa4
    bool m_flaga5; // +0xa5
    bool m_flaga6; // +0xa6
    bool m_flaga7; // +0xa7
    bool m_flaga8; // +0xa8
    bool m_flaga9; // +0xa9
    bool m_flagaa; // +0xaa
    bool m_flagab; // +0xab
    bool m_flagac; // +0xac
    bool m_flagad; // +0xad
    uint8_t padae[0x2];
    QMovie *m_tvocMovie; // +0xb0
    bool m_flagb4; // +0xb4
    bool m_flagb5; // +0xb5
    uint8_t padb6[0x2];
    int m_speedPercent; // +0xb8
    float m_zOffset; // +0xbc
    float m_zAdjust; // +0xc0
    int m_valuec4; // +0xc4
    int m_valuec8; // +0xc8
    uint8_t padcc[0x10];
    QString m_textDc; // +0xdc
    uint8_t pade0[0x8];
    int m_valuee8; // +0xe8
    int m_valueec; // +0xec
    int m_valuef0; // +0xf0
    int m_valuef4; // +0xf4
    int m_valuef8; // +0xf8
    bool m_flagfc; // +0xfc
    uint8_t padfd[0x7];
    bool m_isPrint; // +0x104
    uint8_t pad105[0x3];
    QString m_text108; // +0x108
    QString m_filamentType; // +0x10c
    int m_value110; // +0x110
    int m_value114; // +0x114
    int m_value118; // +0x118
    QLabel *m_meshLabels[25]; // +0x11c
    float m_levelData[25][3]; // +0x180
    uint8_t pad2ac[0x120];
    int m_value3cc; // +0x3cc
    int m_value3d0; // +0x3d0
    QTimer *m_powerOffTimer; // +0x3d4
    uint8_t pad3d8[0x11];
    bool m_flag3e9; // +0x3e9
    uint8_t pad3ea[0x2];
    std::string m_string3ec; // +0x3ec
    uint8_t pad3f0[0x2c];
    std::string m_string41c; // +0x41c
    std::string m_string420; // +0x420
    QList<EXCLUDE_OBJECT> m_exclude; // +0x424
    bool m_hasExclude; // +0x428
};

static_assert(sizeof(Ui_Print) == 0x1b8, "Print UI size");
static_assert(__builtin_offsetof(Print, ui) == 0x2c, "Print UI offset");
static_assert(__builtin_offsetof(Print, m_printFilePath) == 0x54, "Print path offset");
static_assert(__builtin_offsetof(Print, m_serial) == 0x60, "Serial object offset");
static_assert(__builtin_offsetof(Print, m_startMutex) == 0x68, "Start mutex offset");
static_assert(__builtin_offsetof(Print, m_progressMutex) == 0x80, "Progress mutex offset");
static_assert(__builtin_offsetof(Print, m_meshLabels) == 0x11c, "Mesh labels offset");
static_assert(__builtin_offsetof(Print, m_levelData) == 0x180, "Level data offset");
static_assert(__builtin_offsetof(Print, m_powerOffTimer) == 0x3d4, "Power timer offset");
static_assert(__builtin_offsetof(Print, m_exclude) == 0x424, "Print exclude list offset");
static_assert(sizeof(PrintContinueConfig) == 0x6c, "Recovery configuration size");
static_assert(__builtin_offsetof(PrintContinueConfig, levelPrint) == 0x5c, "Level recovery flag offset");
static_assert(__builtin_offsetof(MainWindow, m_appClient) == 0x144, "App client offset");
static_assert(__builtin_offsetof(MainWindow, m_orcaServer) == 0x148, "Orca server offset");
static_assert(__builtin_offsetof(MainWindow, m_serverListener) == 0x2d0, "Server listener offset");
static_assert(__builtin_offsetof(MainWindow, m_polarClient) == 0x2d8, "Polar client offset");
static_assert(__builtin_offsetof(MainWindow, m_flashClient) == 0x2e0, "Flash client offset");

static const QString ICON_PATH = ":/res/icon/";

namespace mqtt {
static const std::string VERSION_STR = "1.0.0";
static const std::string COPYRIGHT = "Copyright";
}

Print *Print::instPrint = nullptr;

Print::Print(QString path, bool isLocalPrint, bool isPrint, int platerId, QWidget *parent)
    : QDialog(parent), ui(new Ui_Print)
{
    qCritical() << "../source/UI/print.cpp" << __func__ << " platerId:" << platerId;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    move(QPoint(0, 0));
    initFanControl();
    instPrint = this;
    m_platerId = platerId;
    m_zOffset = 0;
    m_zAdjust = 0;
    m_isLocalPrint = isLocalPrint;
    m_flag64 = false;
    m_flag65 = false;
    m_flagfc = false;
    m_flag66 = false;
    m_isCancel = false;
    m_valuef8 = 0;
    m_valuec8 = 0;
    m_valuec4 = 0;
    m_value3cc = 0;
    m_value3d0 = 0;
    m_isRecovery = false;
    m_hasExclude = false;
    m_flag9c = false;
    m_valueec = 0;
    m_valuee8 = 0;
    m_valuef0 = 0;
    m_valuef4 = 0;
    m_flaga6 = false;
    m_flaga9 = false;
    m_flaga8 = false;
    m_flaga7 = false;
    m_value110 = 0;
    m_value118 = 0;
    m_flaga4 = false;
    m_flaga5 = false;
    m_flagab = false;
    m_speedPercent = 100;
    m_flagac = false;
    m_flag3e9 = false;
    m_flagaa = false;
    m_flag98 = false;
    m_flag18 = false;
    m_flag19 = false;
    m_flagad = false;
    m_flag28 = false;
    m_value114 = 0;
    m_isPrint = isPrint;
    m_flagb4 = true;
    m_flagb5 = true;
    MainWindow::instMainWindow->setMoveMode(PrintMove);
    MainWindow::instMainWindow->setMainMachineStatus(Printing);
    ui->labelSpeed->setText("100%");
    ui->labelZ->setText("0.0mm");
    m_printFilePath = path;
    pthread_mutex_init(&m_startMutex, nullptr);
    pthread_mutex_init(&m_progressMutex, nullptr);
    m_serial = SerialObject::getInstance("", 202);
    ui->thumbnail->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    m_showDetails = false;
    ui->widgetCalData->setVisible(false);
    ui->widgetAllPrint->setVisible(true);
    ui->dataCancel->setVisible(false);
    ui->dataReply->setVisible(false);
    ui->dataInfo->setText("");
    ui->widgetTwo->setVisible(false);
    ui->widgetTwo->move(QPoint(0, 0));
    m_printMode = 6;
    ui->framePrint->setVisible(true);
    ui->framePrePrint->setVisible(false);
    ui->stop->setEnabled(false);
    ui->pause->setEnabled(false);
    MainWindow::instMainWindow->setPrintFileName(m_printFilePath);
    MainWindow::instMainWindow->setPrintTimeUsed(0);
    MainWindow::instMainWindow->setPrintBuildTime(0);
    MainWindow::instMainWindow->setPrintProgressValue(0);
    MainWindow::instMainWindow->setPrintFilamentStatus(false);
    initPrintStep();
    m_meshLabels[0] = ui->point1;
    m_meshLabels[1] = ui->point2;
    m_meshLabels[2] = ui->point3;
    m_meshLabels[3] = ui->point4;
    m_meshLabels[4] = ui->point5;
    m_meshLabels[5] = ui->point6;
    m_meshLabels[6] = ui->point7;
    m_meshLabels[7] = ui->point8;
    m_meshLabels[8] = ui->point9;
    m_meshLabels[9] = ui->point10;
    m_meshLabels[10] = ui->point11;
    m_meshLabels[11] = ui->point12;
    m_meshLabels[12] = ui->point13;
    m_meshLabels[13] = ui->point14;
    m_meshLabels[14] = ui->point15;
    m_meshLabels[15] = ui->point16;
    m_meshLabels[16] = ui->point17;
    m_meshLabels[17] = ui->point18;
    m_meshLabels[18] = ui->point19;
    m_meshLabels[19] = ui->point20;
    m_meshLabels[20] = ui->point21;
    m_meshLabels[21] = ui->point22;
    m_meshLabels[22] = ui->point23;
    m_meshLabels[23] = ui->point24;
    m_meshLabels[24] = ui->point25;

    m_exclude.clear();
    for (int i = 0; i < 25; ++i) {
        m_levelData[i][0] = 0;
        m_levelData[i][1] = 0;
        m_levelData[i][2] = 0;
    }
    ui->before->setVisible(false);
    ui->end->setVisible(false);
    ui->set->setVisible(false);
    showDetailWidget(m_showDetails);
    connect(m_serial, SIGNAL(sendPrintPersent(float,bool)), this, SLOT(showPrintProgress(float,bool)));
    connect(m_serial, SIGNAL(printCancel()), this, SLOT(homePrintCancel()));
    connect(m_serial, SIGNAL(printCompleted()), this, SLOT(homePrintCompleted()));
    connect(m_serial, SIGNAL(printHappendError()), this, SLOT(homePrintHappendError()));
    connect(m_serial, SIGNAL(printPause()), this, SLOT(homePrintPause()));
    connect(m_serial, SIGNAL(printStartSendGcode()), this, SLOT(homePrintStartSendGcode()));
    connect(m_serial, SIGNAL(printGcodeLoaded()), this, SLOT(homeGcodeLoadedDoRecoveryExclude()));
    connect(m_serial, SIGNAL(printPauseFinish()), this, SLOT(homePrintPauseFinish()));
    connect(m_serial, SIGNAL(printResume()), this, SLOT(homePrintResume()));
    connect(m_serial, SIGNAL(printResumeFinish(bool)), this, SLOT(homePrintResumeFinish(bool)));
    connect(m_serial, SIGNAL(printLeftExtruder()), this, SLOT(homePrintLeftExtruder()));
    connect(m_serial, SIGNAL(printRightExtruder()), this, SLOT(homePrintRightExtruder()));
    connect(m_serial, SIGNAL(printRealLayer(int)), this, SLOT(homePrintLayer(int)));
    connect(m_serial, SIGNAL(printRealSpeed(int)), this, SLOT(homePrintRealSpeed(int)));
    connect(m_serial, SIGNAL(filamentTotal(float)), this, SLOT(filamentTotalCount(float)));
    connect(m_serial, SIGNAL(readM25()), this, SLOT(on_pause_clicked()));
    connect(m_serial, SIGNAL(openRecoveryProgressDialog(int)), this, SLOT(doOpenRecoveryProgressDialog(int)));
    connect(m_serial, SIGNAL(closeRecoveryProgressDialog()), this, SLOT(doCloseRecoveryProgressDialog()));
    connect(m_serial, SIGNAL(coolLeftFanValue(float)), this, SLOT(doCoolLeftFanValue(float)));
    connect(m_serial, SIGNAL(coolRightFanValue(float)), this, SLOT(doCoolRightFanValue(float)));
    connect(m_serial, SIGNAL(chamberFanValue(float)), this, SLOT(doChamberFanValue(float)));
    connect(m_serial, SIGNAL(clearFanValue(float)), this, SLOT(doClearFanValue(float)));
    connect(this, SIGNAL(beforeM114(QString)), this, SLOT(slot_beforeM114(QString)));
    connect(this, SIGNAL(endM114(QString)), this, SLOT(slot_endM114(QString)));
    connect(this, SIGNAL(setM114(QString)), this, SLOT(slot_setM114(QString)));
    connect(this, SIGNAL(closeDataWidget()), this, SLOT(slot_closeDataWidget()));
    connect(this, SIGNAL(noFilament(ExtruderType)), this, SLOT(doNoFilament(ExtruderType)));
    connect(this, SIGNAL(sig_autoCalibrationComplete()), this, SLOT(doAutoCalibrationComplete()));
    connect(this, SIGNAL(sig_preparationFinished()), this, SLOT(slot_preparationFinished()));
    connect(this, SIGNAL(sig_endUncompress(int)), this, SLOT(doEndUncompress(int)));
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showBedMeshInfo(QString)));

    ui->exclude->setVisible(false);
    m_recoveryTimer = new QTimer;
    m_recoveryTimer->stop();
    connect(m_recoveryTimer, SIGNAL(timeout()), this, SLOT(getRecoveryProgress()));
    m_powerOffTimer = new QTimer;
    m_powerOffTimer->stop();
    connect(m_powerOffTimer, SIGNAL(timeout()), this, SLOT(printCompletedPowerOff()));

    if (MainWindow::instMainWindow->m_flashClient) {
        MainWindow::instMainWindow->m_flashClient->startPrint(m_printFilePath);
        connect(MainWindow::instMainWindow->m_flashClient, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(m_serial, SIGNAL(printResume()), MainWindow::instMainWindow->m_flashClient, SLOT(doCmdResume()));
    }
    if (MainWindow::instMainWindow->m_polarClient) {
        MainWindow::instMainWindow->m_polarClient->sendPrintingStatus(m_printFilePath);
        connect(MainWindow::instMainWindow->m_polarClient, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(m_serial, SIGNAL(printResume()), MainWindow::instMainWindow->m_polarClient, SLOT(sendResumeStatus()));
    }
    if (MainWindow::instMainWindow->m_serverListener) {
        connect(MainWindow::instMainWindow->m_serverListener, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(MainWindow::instMainWindow->m_serverListener, SIGNAL(sig_printSpeed(int)), this, SLOT(doFlashPrintSetSpeed(int)));
    }
    if (MainWindow::instMainWindow->m_appClient) {
        connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sig_printStateClear(std::string)),
                this, SLOT(doPrintStateClear(std::string)));
        connect(MainWindow::instMainWindow->m_appClient, SIGNAL(sig_excludeObjectsCmd(std::string)),
                this, SLOT(doAppExcludeObjects(std::string)));
    }
    if (MainWindow::instMainWindow->m_orcaServer) {
        connect(MainWindow::instMainWindow->m_orcaServer, SIGNAL(sig_printAction(std::string)),
                this, SLOT(doAppPrintAction(std::string)));
        connect(MainWindow::instMainWindow->m_orcaServer, SIGNAL(sig_printStateClear(std::string)),
                this, SLOT(doPrintStateClear(std::string)));
    }
    connect(MainWindow::instMainWindow, SIGNAL(sig_errorCancelPrint()), m_serial, SLOT(hostHappendError()));
    connect(this, SIGNAL(printPauseToMain()), MainWindow::instMainWindow, SLOT(doPrintPauseToMain()));
    connect(this, SIGNAL(printBuildToMain()), MainWindow::instMainWindow, SLOT(doPintBuildToMain()));
    connect(this, SIGNAL(setMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)),
            MainWindow::instMainWindow, SLOT(doSetMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)));

    m_serial->setRightNozzleTemp(0);
    m_serial->setPlatformHeat(0);
    m_serial->sendGcodeCmd("G90", true, DefaultApi, false, false);
    m_serial->sendGcodeCmd("M82", true, DefaultApi, false, false);
    m_flag3e9 = false;
    printBuildToMain();
    ui->stop->setStyleSheet("background-image: url(:/res/icon/home/stop_d.png);border:0px;");
    ui->pause->setStyleSheet("background-image: url(:/res/icon/home/paused_d.png);border:0px;");
    ui->stop->setEnabled(false);
    ui->pause->setEnabled(false);
    ui->info->setEnabled(true);
    ui->infoAdm->setEnabled(true);

    PrintContinueConfig recovery;
    PowerSavingModeFile().getPowerSavingMode(recovery);
    qDebug() << "../source/UI/print.cpp" << __func__ << "powerOff: " << recovery.powerFlag;
    if (recovery.powerFlag == "ON") {
        m_isRecovery = true;
        m_isLevelRecovery = recovery.levelPrint == "ON";
    } else {
        m_isRecovery = false;
        m_isLevelRecovery = false;
    }

    m_tvocMovie = new QMovie;
    m_tvocMovie->stop();
    ui->widgetADMPRO->setVisible(true);
    ui->widgetADM->setVisible(false);
    ui->chamberDec->setVisible(false);
    ui->chamberFan->setVisible(true);
    ui->chamberInc->setVisible(false);
    ui->labelChamberFan->setVisible(true);
    ui->labelChamberFan->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->status->setText(tr("- Ready -"));
    m_zAdjust = 0;
    m_zOffset = getConfigFile()->configFile()->getzProbeOffset();
    ui->labelZ->setText(QString().number(m_zOffset, 'f', 3) + "mm");
    PrintSetInfo info;
    info.m_s0.assign("");
    info.m_f1c = 0;
    info.m_zOffset = m_zOffset;
    info.m_progress = 0;
    info.m_f2c = 0;
    info.m_f10 = 0;
    info.m_layer = 0;
    info.m_f08 = 0;
    info.m_f14 = 0;
    info.m_chamberFan = 0;
    info.m_f28 = 0;
    info.m_f18 = 100;
    setPrintSetInfo(info);
    checkLevelEachPrint();
    if (LcdProtect::instLcdProtect) {
        LcdProtect::instLcdProtect->close();
        LcdProtect::instLcdProtect = nullptr;
        QCoreApplication::processEvents();
    }
}
