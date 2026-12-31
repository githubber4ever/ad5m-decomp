#include <iostream>
#include <memory>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QPalette>
#include <QtGui/QSizePolicy>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtGui/QApplication>
// Whole-TU recombination of settings.cpp (0x000755ec..0x00080fc4).
// All already-matched/unrelated Settings methods are included in original VA order as
// CONTEXT-ONLY (no // ADDRESS: or // UNPROMOTED: tags).
// Target functions (3):
//   0x0007934c  _ZN8Settings12doRemainTimeEv
//   0x0007ef18  _ZN8Settings16on_start_clickedEv
//   0x0008090c  _ZN8SettingsC2EP7QWidget

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <string>
#include <string.h>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QRect>
#include <QtCore/QRegExp>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum APIType {
    API_0 = 0,
    API_1 = 1,
    API_2 = 2,
    API_3 = 3,
    API_4 = 4,
    API_5 = 5
};

enum Machine_Status {
    MACHINE_STATUS_0 = 0,
    MACHINE_STATUS_1 = 1
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum ShowCameraImageVideo {
    ShowCameraImageVideo_Picture = 0,
    ShowCameraImageVideo_Video = 1
};

void *pthreadSaveCfg(void *arg);
void *pthreadShaperXY(void *arg);
void *pthreadSettingsCalibration(void *arg);
void *pthreadPidCalibrate(void *arg);

QString ParseXYZEFField(QString resp, QString field);

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
private:
    char pad[24];
};
class MutexLocker {
public:
    MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};

template <typename T>
class Singleton {
public:
    static T *getInstance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
    static T *instance() { return getInstance(); }
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};
template <typename T> std::unique_ptr<T> Singleton<T>::m_instance;
template <typename T> Mutex Singleton<T>::m_mutex;
} // namespace ffsdk

class CameraFacade : public QObject {
public:
    CameraFacade();
    virtual ~CameraFacade();
    bool getCameraRunning();
private:
    char pad[0xa0 - sizeof(QObject)]; // sizeof(CameraFacade) == 0xa0 (160)
};

class SerialObject : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = API_0, bool a = false, bool b = false);
    void homeManager(bool x, bool y, bool z);
    void setSaveConfig(bool save);
    void cmdPidCalibration();
    QString cmdShaperCalibration();
    QString cmdBedCalibration();
    void setNozzleHeat(int temp);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void setCanPoweroff(bool can);
    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
    bool checkLevelPinStatus();
    int apiClientOpen();
    void closeLoopFan();
    void openInternalLoopFan();
    void openExternalLoopFan();
    static SerialObject *getInstance(const QString &port, int baud);
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

enum Move_Mode { MOVE_MODE_HOME = 4 };
void *pthreadGoHome(void *arg);

class MainWindow : public QMainWindow {
public:
    void setMoveMode(Move_Mode mode);
    void setPrinterStatus(bool busy, bool status);
    void setMainMachineStatus(Machine_Status status);
    bool getOpenLed();
    bool getHomeCompleted();
    bool isCameraOpBusy();
    void openCamera();
    void closeCamera();
    static MainWindow *instMainWindow;
};

class Config {
public:
    bool getInternalFilter();
    void setInternalFilter(bool v);
    bool getExternalFilter();
    void setExternalFilter(bool v);
    bool getCameraStatus();
    void setCameraStatus(bool v);
    bool getCameraVideoStatus();
    void setCameraVideoStatus(bool v);
    bool getFlashCloudStatus();
    bool getPrinterOsStatus();
    void setLevelPrintPointZ(float v);
    void setCheckZFrist(bool v);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    static WaitMovieDialog *instWaitMovieDialog;
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    AutoCloseDialog(QString msg, int sec, QWidget *parent = 0);
};

class NetworkWifi : public QWidget {
public:
    static NetworkWifi *instNetworkWifi;
    NetworkWifi(QWidget *parent = 0);
};

class NetworkEth : public QWidget {
public:
    static NetworkEth *instNetworkEth;
    NetworkEth(QWidget *parent = 0);
};

class NetworkHot : public QWidget {
public:
    static NetworkHot *instNetworkHot;
    NetworkHot(QWidget *parent = 0);
};

class NetworkStatic : public QWidget {
public:
    static NetworkStatic *instNetworkStatic;
    NetworkStatic(QWidget *parent = 0);
};

class NetworkMode : public QWidget {
public:
    static NetworkMode *instNetworkMode;
    NetworkMode(QWidget *parent = 0);
};

class FlashConfig : public QWidget {
public:
    static FlashConfig *instFlashConfig;
    FlashConfig(QWidget *parent = 0);
};

class PolarConfig : public QWidget {
public:
    static PolarConfig *instPolarConfig;
    PolarConfig(QWidget *parent = 0);
};

class ShowCameraPicture : public QWidget {
public:
    static ShowCameraPicture *instShowCameraPicture;
    ShowCameraPicture(ShowCameraImageVideo mode, QWidget *parent = 0);
    void showPicturePage();
    void showVideoPage();
};

struct Ui_Settings {
    QTabWidget *tabWidget;       // +0x00
    QWidget *tabManual;          // +0x04
    QWidget *moveWidget;         // +0x08
    QPushButton *move_y_up;      // +0x0c
    QPushButton *move_x_left;    // +0x10
    QPushButton *move_x_right;   // +0x14
    QPushButton *move_y_down;    // +0x18
    QPushButton *move_z_up;      // +0x1c
    QPushButton *move_z_down;    // +0x20
    QToolButton *xyIcon;         // +0x24
    QToolButton *move_10;        // +0x28
    QToolButton *move_50;        // +0x2c
    QToolButton *move_100;       // +0x30
    QToolButton *move_home;      // +0x34
    QToolButton *zIcon;          // +0x38
    QToolButton *xyzMutex;       // +0x3c
    QPushButton *pos;            // +0x40
    QPushButton *yAxis;          // +0x44
    QPushButton *zAxis;          // +0x48
    QPushButton *xAxis;          // +0x4c
    QPushButton *xAxis_2;        // +0x50
    QPushButton *yAxis_2;        // +0x54
    QPushButton *zAxis_2;        // +0x58
    QToolButton *move_test;      // +0x5c
    QToolButton *move_1;         // +0x60
    QWidget *tabNetwork;         // +0x64
    QWidget *widget_3;           // +0x68
    QToolButton *network_eth;    // +0x6c
    QToolButton *network_wifi;   // +0x70
    QToolButton *network_host;   // +0x74
    QToolButton *network_static; // +0x78
    QLabel *network_wifi_icon;   // +0x7c
    QLabel *network_eth_icon;    // +0x80
    QLabel *network_host_icon;   // +0x84
    QLabel *network_static_icon; // +0x88
    QLabel *network_mode_icon;   // +0x8c
    QToolButton *network_mode;   // +0x90
    QWidget *tabCloud;           // +0x94
    QWidget *widget_10;          // +0x98
    QLabel *boxPrinterOs;        // +0x9c
    QLabel *boxFlashCloud;       // +0xa0
    QToolButton *btnPrinterOs;   // +0xa4
    QToolButton *btnFlashCloud;  // +0xa8
    QToolButton *btnApp;         // +0xac
    QWidget *tabCalibration;     // +0xb0
    QWidget *readyWidget;        // +0xb4
    QLabel *readyTip;            // +0xb8
    QToolButton *start;          // +0xbc
    QPushButton *btnBoxLevel;    // +0xc0
    QPushButton *btnBoxVitration;// +0xc4
    QToolButton *boxLevel;       // +0xc8
    QToolButton *boxVitration;   // +0xcc
    QToolButton *boxPid;         // +0xd0
    QPushButton *btnBoxPid;      // +0xd4
    QWidget *calibrateWidget;    // +0xd8
    QLabel *stepTip;             // +0xdc
    QFrame *framePrePrint;       // +0xe0
    QLabel *step2_tip;           // +0xe4
    QToolButton *step1;          // +0xe8
    QToolButton *step3;          // +0xec
    QLabel *step3_tip;           // +0xf0
    QToolButton *step2;          // +0xf4
    QLabel *step1_tip;           // +0xf8
    QLabel *line;                // +0xfc
    QToolButton *step4;          // +0x100
    QLabel *step4_tip;           // +0x104
    QLabel *remain;              // +0x108
    QWidget *dataWidget;         // +0x10c
    QLabel *point4;              // +0x110
    QLabel *point5;              // +0x114
    QLabel *point1;              // +0x118
    QLabel *point3;              // +0x11c
    QLabel *point2;              // +0x120
    QLabel *point9;              // +0x124
    QLabel *point6;              // +0x128
    QLabel *point10;             // +0x12c
    QLabel *point8;              // +0x130
    QLabel *point7;              // +0x134
    QLabel *point11;             // +0x138
    QLabel *point12;             // +0x13c
    QLabel *point13;             // +0x140
    QLabel *point14;             // +0x144
    QLabel *point15;             // +0x148
    QLabel *point18;             // +0x14c
    QLabel *point17;             // +0x150
    QLabel *point19;             // +0x154
    QLabel *point16;             // +0x158
    QLabel *point20;             // +0x15c
    QLabel *point23;             // +0x160
    QLabel *point25;             // +0x164
    QLabel *point24;             // +0x168
    QLabel *point21;             // +0x16c
    QLabel *point22;             // +0x170
    QWidget *errorWidget;        // +0x174
    QToolButton *zAutoStop;      // +0x178
    QLabel *warn;                // +0x17c
    QToolButton *zAutoAgain;     // +0x180
    QLabel *warnRed;             // +0x184
    QWidget *pidWidget;          // +0x188
    QWidget *doWidget;           // +0x18c
    QLabel *pidTip;              // +0x190
    QLabel *tempTip;             // +0x194
    QWidget *comWidget;          // +0x198
    QLabel *comIcon;             // +0x19c
    QLabel *comTip;              // +0x1a0
    QWidget *tabCamera;          // +0x1a4
    QWidget *widget_11;          // +0x1a8
    QToolButton *cameraVideo;    // +0x1ac
    QToolButton *cameraSwitch;   // +0x1b0
    QToolButton *videoSwitch;    // +0x1b4
    QToolButton *camera;         // +0x1b8
    QToolButton *cameraPicture;  // +0x1bc
    QToolButton *video;          // +0x1c0
    QLabel *pictureIcon;         // +0x1c4
    QLabel *videoIcon;           // +0x1c8
    QWidget *tabFilter;          // +0x1cc
    QLabel *levelTip1;           // +0x1d0
    QWidget *widget;             // +0x1d4
    QToolButton *internal;       // +0x1d8
    QLabel *internalTip;         // +0x1dc
    QWidget *widget_2;           // +0x1e0
    QLabel *externalTip;         // +0x1e4
    QToolButton *external;       // +0x1e8
    QLabel *levelTip1_2;         // +0x1ec
    QLabel *hideFilter;          // +0x1f0
    QLabel *hideCamera;          // +0x1f4


void setupUi(QDialog *Settings) {
    if (Settings->objectName().isEmpty())
        Settings->setObjectName(QString::fromUtf8("Settings"));
    Settings->resize(720, 440);
    Settings->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    tabWidget = new QTabWidget(Settings);
    tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
    tabWidget->setGeometry(QRect(10, 0, 720, 440));
    tabWidget->setStyleSheet(QString::fromUtf8("QTabBar::tab{width:115px;height:60px;background-color: #3E3E3E;border-top-left-radius:5px;border-top-right-radius:5px;padding-left:0px;border-bottom:2px solid rgb(85, 87, 83);}\nQTabWidget::pane{ border:none; }\nQTabBar::tab:selected{background-color:#3E3E3E;border-top-left-radius:5px;border-top-right-radius:5px;border-bottom:2px solid #328DF8}\nQWidget#tabManual,#tabNetwork,#tabCloud,#tabCamera{\n\tbackground-color: #3E3E3E;\n  border-bottom-left-radius:10px;\nborder-bottom-right-radius:10px;\nborder-top-left-radius:0px;\nborder-top-right-radius:10px;\n}"));
    tabWidget->setIconSize(QSize(115, 60));
    tabManual = new QWidget();
    tabManual->setObjectName(QString::fromUtf8("tabManual"));
    tabManual->setStyleSheet(QString::fromUtf8("QTabWidget::tab-bar{width:100px;}"));
    moveWidget = new QWidget(tabManual);
    moveWidget->setObjectName(QString::fromUtf8("moveWidget"));
    moveWidget->setGeometry(QRect(0, 10, 691, 351));
    moveWidget->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    move_y_up = new QPushButton(moveWidget);
    move_y_up->setObjectName(QString::fromUtf8("move_y_up"));
    move_y_up->setGeometry(QRect(388, 100, 60, 60));
    move_y_up->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/behind.png);\nborder:none;\n}\nQPushButton:pressed{\nbackground-image: url(:/res/icon/settings/manual/behind_c.png);\nborder:none;\n}\nQPushButton:released{\nbackground-image: url(:/res/icon/settings/manual/behind.png);\nborder:none;\n}\nQPushButton:focus{outline:none;}"));
    move_x_left = new QPushButton(moveWidget);
    move_x_left->setObjectName(QString::fromUtf8("move_x_left"));
    move_x_left->setGeometry(QRect(310, 160, 60, 60));
    move_x_left->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/left.png);\nborder:none;\n}\nQPushButton:pressed{\nbackground-image: url(:/res/icon/settings/manual/left_c.png);\nborder:none;\n}\nQPushButton:released{\nbackground-image: url(:/res/icon/settings/manual/left.png);\nborder:none;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    move_x_right = new QPushButton(moveWidget);
    move_x_right->setObjectName(QString::fromUtf8("move_x_right"));
    move_x_right->setGeometry(QRect(463, 160, 60, 60));
    move_x_right->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/right.png);\nborder:none;\n}\nQPushButton:pressed{\nbackground-image: url(:/res/icon/settings/manual/right_c.png);\nborder:none;\n}\nQPushButton:released{\nbackground-image: url(:/res/icon/settings/manual/right.png);\nborder:none;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    move_y_down = new QPushButton(moveWidget);
    move_y_down->setObjectName(QString::fromUtf8("move_y_down"));
    move_y_down->setGeometry(QRect(390, 220, 60, 60));
    move_y_down->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/front.png);\nborder:none;\n}\nQPushButton:pressed{\nbackground-image: url(:/res/icon/settings/manual/front_c.png);\nborder:none;\n}\nQPushButton:released{\nbackground-image: url(:/res/icon/settings/manual/front.png);\nborder:none;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    move_z_up = new QPushButton(moveWidget);
    move_z_up->setObjectName(QString::fromUtf8("move_z_up"));
    move_z_up->setGeometry(QRect(580, 100, 60, 60));
    move_z_up->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/up.png);\nborder:none;\n}\nQPushButton:pressed{\nbackground-image: url(:/res/icon/settings/manual/up_c.png);\nborder:none;\n}\nQPushButton:released{\nbackground-image: url(:/res/icon/settings/manual/up.png);\nborder:none;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    move_z_down = new QPushButton(moveWidget);
    move_z_down->setObjectName(QString::fromUtf8("move_z_down"));
    move_z_down->setGeometry(QRect(580, 220, 60, 60));
    move_z_down->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/down.png);\nborder:none;\n}\nQPushButton:pressed{\nbackground-image: url(:/res/icon/settings/manual/down_c.png);\nborder:none;\n}\nQPushButton:released{\nbackground-image: url(:/res/icon/settings/manual/down.png);\nborder:none;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    xyIcon = new QToolButton(moveWidget);
    xyIcon->setObjectName(QString::fromUtf8("xyIcon"));
    xyIcon->setGeometry(QRect(388, 175, 60, 31));
    xyIcon->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/settings/manual/extruder.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\nborder:0px;"));
    move_10 = new QToolButton(moveWidget);
    move_10->setObjectName(QString::fromUtf8("move_10"));
    move_10->setGeometry(QRect(360, 22, 86, 44));
    move_10->setStyleSheet(QString::fromUtf8("font:22px;\nborder:1px solid;\nbackground-color: #328DF8;\ncolor:#FFFFFF;\nborder-radius:8px;"));
    move_50 = new QToolButton(moveWidget);
    move_50->setObjectName(QString::fromUtf8("move_50"));
    move_50->setGeometry(QRect(445, 22, 86, 44));
    move_50->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nbackground-color:rgb(85, 87, 83);\nborder-radius:8px;"));
    move_100 = new QToolButton(moveWidget);
    move_100->setObjectName(QString::fromUtf8("move_100"));
    move_100->setGeometry(QRect(530, 22, 86, 44));
    move_100->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:22px;\nbackground-color:rgb(85, 87, 83);\nborder-radius:8px;"));
    move_home = new QToolButton(moveWidget);
    move_home->setObjectName(QString::fromUtf8("move_home"));
    move_home->setGeometry(QRect(10, 240, 80, 80));
    move_home->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/settings/manual/home.png);\nbackground-color: #3E3E3E;\nborder-radius:10px;\n}\nQToolButton:pressed\n{\n\tbackground-image: url(:/res/icon/settings/manual/home_c.png);\nbackground-color: #3E3E3E;\nborder-radius:10px;\n}"));
    zIcon = new QToolButton(moveWidget);
    zIcon->setObjectName(QString::fromUtf8("zIcon"));
    zIcon->setGeometry(QRect(580, 180, 60, 31));
    zIcon->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/settings/manual/platform.png);\nbackground-repeat: no-repeat;\nbackground-position: center;\nborder:0px;"));
    xyzMutex = new QToolButton(moveWidget);
    xyzMutex->setObjectName(QString::fromUtf8("xyzMutex"));
    xyzMutex->setGeometry(QRect(120, 240, 80, 80));
    xyzMutex->setStyleSheet(QString::fromUtf8("QToolButton\n{\nbackground-image: url(:/res/icon/settings/manual/unlock.png);\nbackground-color: #3E3E3E;\nborder-radius:10px;\n}\nQToolButton:pressed\n{\n\tbackground-image: url(:/res/icon/settings/manual/unlock_c.png);\nbackground-color: #3E3E3E;\nborder-radius:10px;\n}"));
    pos = new QPushButton(moveWidget);
    pos->setObjectName(QString::fromUtf8("pos"));
    pos->setGeometry(QRect(20, 0, 261, 51));
    pos->setStyleSheet(QString::fromUtf8("QPushButton{\nborder:0px;\ncolor:#FFFFFF;\nfont:22px;\ntext-align:left;\nborder-top:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    yAxis = new QPushButton(moveWidget);
    yAxis->setObjectName(QString::fromUtf8("yAxis"));
    yAxis->setGeometry(QRect(70, 122, 150, 40));
    yAxis->setStyleSheet(QString::fromUtf8("QPushButton{\nborder:0px;\ncolor:#FFFFFF;\nfont:22px;\ntext-align:left;\nborder-top:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    zAxis = new QPushButton(moveWidget);
    zAxis->setObjectName(QString::fromUtf8("zAxis"));
    zAxis->setGeometry(QRect(70, 172, 150, 40));
    zAxis->setStyleSheet(QString::fromUtf8("QPushButton{\nborder:0px;\ncolor:#FFFFFF;\nfont:22px;\ntext-align:left;\nborder-top:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    xAxis = new QPushButton(moveWidget);
    xAxis->setObjectName(QString::fromUtf8("xAxis"));
    xAxis->setGeometry(QRect(70, 73, 150, 40));
    xAxis->setStyleSheet(QString::fromUtf8("QPushButton{\nborder:0px;\ncolor:#FFFFFF;\nfont:22px;\ntext-align:left;\nborder-top:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    xAxis_2 = new QPushButton(moveWidget);
    xAxis_2->setObjectName(QString::fromUtf8("xAxis_2"));
    xAxis_2->setGeometry(QRect(20, 80, 32, 25));
    xAxis_2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/x-m.png);\nborder:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    yAxis_2 = new QPushButton(moveWidget);
    yAxis_2->setObjectName(QString::fromUtf8("yAxis_2"));
    yAxis_2->setGeometry(QRect(20, 130, 32, 25));
    yAxis_2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/y-m.png);\nborder:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    zAxis_2 = new QPushButton(moveWidget);
    zAxis_2->setObjectName(QString::fromUtf8("zAxis_2"));
    zAxis_2->setGeometry(QRect(20, 180, 32, 25));
    zAxis_2->setStyleSheet(QString::fromUtf8("QPushButton{\nbackground-image: url(:/res/icon/settings/manual/z-m.png);\nborder:0px;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    move_test = new QToolButton(moveWidget);
    move_test->setObjectName(QString::fromUtf8("move_test"));
    move_test->setGeometry(QRect(260, 250, 86, 44));
    move_test->setStyleSheet(QString::fromUtf8("font:22px;\nborder:1px solid;\nbackground-color: #328DF8;\ncolor:#FFFFFF;\nborder-radius:8px;"));
    move_1 = new QToolButton(moveWidget);
    move_1->setObjectName(QString::fromUtf8("move_1"));
    move_1->setGeometry(QRect(276, 22, 86, 44));
    move_1->setStyleSheet(QString::fromUtf8("font:22px;\nborder:1px solid;\nbackground-color: #328DF8;\ncolor:#FFFFFF;\nborder-radius:8px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/move.png"), QSize(), QIcon::Normal, QIcon::Off);
    icon.addFile(QString::fromUtf8(":/res/icon/settings/move_c.png"), QSize(), QIcon::Active, QIcon::On);
    tabWidget->addTab(tabManual, icon, QString());
    tabNetwork = new QWidget();
    tabNetwork->setObjectName(QString::fromUtf8("tabNetwork"));
    tabNetwork->setStyleSheet(QString::fromUtf8("background-color: #3E3E3E;"));
    widget_3 = new QWidget(tabNetwork);
    widget_3->setObjectName(QString::fromUtf8("widget_3"));
    widget_3->setGeometry(QRect(0, 0, 240, 380));
    widget_3->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    network_eth = new QToolButton(widget_3);
    network_eth->setObjectName(QString::fromUtf8("network_eth"));
    network_eth->setGeometry(QRect(30, 70, 200, 60));
    network_eth->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/settings/network/eth.png"), QSize(), QIcon::Normal, QIcon::Off);
    network_eth->setIcon(icon1);
    network_eth->setIconSize(QSize(28, 28));
    network_eth->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    network_wifi = new QToolButton(widget_3);
    network_wifi->setObjectName(QString::fromUtf8("network_wifi"));
    network_wifi->setGeometry(QRect(30, 10, 200, 60));
    network_wifi->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/settings/network/wifi.png"), QSize(), QIcon::Normal, QIcon::Off);
    network_wifi->setIcon(icon2);
    network_wifi->setIconSize(QSize(28, 28));
    network_wifi->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    network_host = new QToolButton(widget_3);
    network_host->setObjectName(QString::fromUtf8("network_host"));
    network_host->setGeometry(QRect(30, 130, 200, 60));
    network_host->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon3;
    icon3.addFile(QString::fromUtf8(":/res/icon/settings/network/hotspot.png"), QSize(), QIcon::Normal, QIcon::Off);
    network_host->setIcon(icon3);
    network_host->setIconSize(QSize(28, 28));
    network_host->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    network_static = new QToolButton(widget_3);
    network_static->setObjectName(QString::fromUtf8("network_static"));
    network_static->setGeometry(QRect(30, 190, 200, 60));
    network_static->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon4;
    icon4.addFile(QString::fromUtf8(":/res/icon/settings/network/static.png"), QSize(), QIcon::Normal, QIcon::Off);
    network_static->setIcon(icon4);
    network_static->setIconSize(QSize(28, 28));
    network_static->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    network_wifi_icon = new QLabel(widget_3);
    network_wifi_icon->setObjectName(QString::fromUtf8("network_wifi_icon"));
    network_wifi_icon->setGeometry(QRect(10, 30, 4, 20));
    network_wifi_icon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    network_eth_icon = new QLabel(widget_3);
    network_eth_icon->setObjectName(QString::fromUtf8("network_eth_icon"));
    network_eth_icon->setGeometry(QRect(10, 90, 4, 20));
    network_eth_icon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    network_host_icon = new QLabel(widget_3);
    network_host_icon->setObjectName(QString::fromUtf8("network_host_icon"));
    network_host_icon->setGeometry(QRect(10, 149, 4, 20));
    network_host_icon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    network_static_icon = new QLabel(widget_3);
    network_static_icon->setObjectName(QString::fromUtf8("network_static_icon"));
    network_static_icon->setGeometry(QRect(10, 207, 4, 20));
    network_static_icon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    network_mode_icon = new QLabel(widget_3);
    network_mode_icon->setObjectName(QString::fromUtf8("network_mode_icon"));
    network_mode_icon->setGeometry(QRect(10, 267, 4, 20));
    network_mode_icon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    network_mode = new QToolButton(widget_3);
    network_mode->setObjectName(QString::fromUtf8("network_mode"));
    network_mode->setGeometry(QRect(30, 250, 200, 60));
    network_mode->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon5;
    icon5.addFile(QString::fromUtf8(":/res/icon/settings/network/mode.png"), QSize(), QIcon::Normal, QIcon::Off);
    network_mode->setIcon(icon5);
    network_mode->setIconSize(QSize(28, 28));
    network_mode->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    network_static->raise();
    network_wifi->raise();
    network_eth->raise();
    network_host->raise();
    network_wifi_icon->raise();
    network_eth_icon->raise();
    network_host_icon->raise();
    network_static_icon->raise();
    network_mode_icon->raise();
    network_mode->raise();
    QIcon icon6;
    icon6.addFile(QString::fromUtf8(":/res/icon/settings/network.png"), QSize(), QIcon::Normal, QIcon::Off);
    icon6.addFile(QString::fromUtf8(":/res/icon/settings/network_c.png"), QSize(), QIcon::Active, QIcon::On);
    icon6.addFile(QString::fromUtf8(":/res/icon/settings/network_c.png"), QSize(), QIcon::Selected, QIcon::On);
    tabWidget->addTab(tabNetwork, icon6, QString());
    tabCloud = new QWidget();
    tabCloud->setObjectName(QString::fromUtf8("tabCloud"));
    widget_10 = new QWidget(tabCloud);
    widget_10->setObjectName(QString::fromUtf8("widget_10"));
    widget_10->setGeometry(QRect(0, 0, 240, 380));
    widget_10->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    boxPrinterOs = new QLabel(widget_10);
    boxPrinterOs->setObjectName(QString::fromUtf8("boxPrinterOs"));
    boxPrinterOs->setGeometry(QRect(10, 90, 4, 20));
    boxPrinterOs->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    boxFlashCloud = new QLabel(widget_10);
    boxFlashCloud->setObjectName(QString::fromUtf8("boxFlashCloud"));
    boxFlashCloud->setGeometry(QRect(10, 30, 4, 20));
    boxFlashCloud->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    btnPrinterOs = new QToolButton(widget_10);
    btnPrinterOs->setObjectName(QString::fromUtf8("btnPrinterOs"));
    btnPrinterOs->setGeometry(QRect(30, 70, 201, 60));
    btnPrinterOs->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon7;
    icon7.addFile(QString::fromUtf8(":/res/icon/settings/cloud/polarcloud.png"), QSize(), QIcon::Normal, QIcon::Off);
    btnPrinterOs->setIcon(icon7);
    btnPrinterOs->setIconSize(QSize(28, 28));
    btnPrinterOs->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    btnFlashCloud = new QToolButton(widget_10);
    btnFlashCloud->setObjectName(QString::fromUtf8("btnFlashCloud"));
    btnFlashCloud->setGeometry(QRect(30, 10, 201, 60));
    btnFlashCloud->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon8;
    icon8.addFile(QString::fromUtf8(":/res/icon/settings/cloud/flashcloud.png"), QSize(), QIcon::Normal, QIcon::Off);
    btnFlashCloud->setIcon(icon8);
    btnFlashCloud->setIconSize(QSize(28, 28));
    btnFlashCloud->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    btnApp = new QToolButton(widget_10);
    btnApp->setObjectName(QString::fromUtf8("btnApp"));
    btnApp->setGeometry(QRect(30, 130, 201, 60));
    btnApp->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    btnApp->setIcon(icon7);
    btnApp->setIconSize(QSize(28, 28));
    btnApp->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    QIcon icon9;
    icon9.addFile(QString::fromUtf8(":/res/icon/settings/cloud.png"), QSize(), QIcon::Normal, QIcon::Off);
    icon9.addFile(QString::fromUtf8(":/res/icon/settings/cloud_c.png"), QSize(), QIcon::Active, QIcon::On);
    icon9.addFile(QString::fromUtf8(":/res/icon/settings/cloud_c.png"), QSize(), QIcon::Selected, QIcon::On);
    tabWidget->addTab(tabCloud, icon9, QString());
    tabCalibration = new QWidget();
    tabCalibration->setObjectName(QString::fromUtf8("tabCalibration"));
    readyWidget = new QWidget(tabCalibration);
    readyWidget->setObjectName(QString::fromUtf8("readyWidget"));
    readyWidget->setGeometry(QRect(0, 15, 700, 350));
    readyTip = new QLabel(readyWidget);
    readyTip->setObjectName(QString::fromUtf8("readyTip"));
    readyTip->setGeometry(QRect(20, 20, 671, 61));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    font.setWeight(50);
    readyTip->setFont(font);
    readyTip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;"));
    readyTip->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    start = new QToolButton(readyWidget);
    start->setObjectName(QString::fromUtf8("start"));
    start->setGeometry(QRect(520, 290, 160, 51));
    start->setStyleSheet(QString::fromUtf8("font:22px;\nborder:1px solid;\nbackground-color: #328DF8;\ncolor:#FFFFFF;\nborder-radius:10px;"));
    btnBoxLevel = new QPushButton(readyWidget);
    btnBoxLevel->setObjectName(QString::fromUtf8("btnBoxLevel"));
    btnBoxLevel->setGeometry(QRect(70, 90, 521, 60));
    btnBoxLevel->setStyleSheet(QString::fromUtf8("QPushButton\n{background-color: #3E3E3E;\nborder:0px;\ncolor:#FFFFFF;\nfont:25px;\ntext-align:left;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    btnBoxVitration = new QPushButton(readyWidget);
    btnBoxVitration->setObjectName(QString::fromUtf8("btnBoxVitration"));
    btnBoxVitration->setGeometry(QRect(70, 160, 521, 60));
    btnBoxVitration->setStyleSheet(QString::fromUtf8("QPushButton\n{background-color: #3E3E3E;\nborder:0px;\ncolor:#FFFFFF;\nfont:25px;\ntext-align:left;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    boxLevel = new QToolButton(readyWidget);
    boxLevel->setObjectName(QString::fromUtf8("boxLevel"));
    boxLevel->setGeometry(QRect(10, 90, 50, 60));
    boxLevel->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/settings/checked.png);\nbackground-color: #3E3E3E;\nborder:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    boxVitration = new QToolButton(readyWidget);
    boxVitration->setObjectName(QString::fromUtf8("boxVitration"));
    boxVitration->setGeometry(QRect(10, 160, 50, 60));
    boxVitration->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/settings/checked.png);\nbackground-color: #3E3E3E;\nborder:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    boxPid = new QToolButton(readyWidget);
    boxPid->setObjectName(QString::fromUtf8("boxPid"));
    boxPid->setGeometry(QRect(10, 230, 50, 60));
    boxPid->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/settings/checked.png);\nbackground-color: #3E3E3E;\nborder:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    btnBoxPid = new QPushButton(readyWidget);
    btnBoxPid->setObjectName(QString::fromUtf8("btnBoxPid"));
    btnBoxPid->setGeometry(QRect(70, 230, 431, 60));
    btnBoxPid->setStyleSheet(QString::fromUtf8("QPushButton\n{background-color: #3E3E3E;\nborder:0px;\ncolor:#FFFFFF;\nfont:25px;\ntext-align:left;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    calibrateWidget = new QWidget(tabCalibration);
    calibrateWidget->setObjectName(QString::fromUtf8("calibrateWidget"));
    calibrateWidget->setGeometry(QRect(0, 15, 700, 350));
    stepTip = new QLabel(calibrateWidget);
    stepTip->setObjectName(QString::fromUtf8("stepTip"));
    stepTip->setGeometry(QRect(0, 5, 694, 61));
    stepTip->setFont(font);
    stepTip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    stepTip->setAlignment(Qt::AlignCenter);
    framePrePrint = new QFrame(calibrateWidget);
    framePrePrint->setObjectName(QString::fromUtf8("framePrePrint"));
    framePrePrint->setGeometry(QRect(0, 160, 701, 161));
    framePrePrint->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;"));
    framePrePrint->setFrameShape(QFrame::StyledPanel);
    framePrePrint->setFrameShadow(QFrame::Raised);
    step2_tip = new QLabel(framePrePrint);
    step2_tip->setObjectName(QString::fromUtf8("step2_tip"));
    step2_tip->setGeometry(QRect(180, 60, 151, 90));
    step2_tip->setFont(font);
    step2_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step2_tip->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step1 = new QToolButton(framePrePrint);
    step1->setObjectName(QString::fromUtf8("step1"));
    step1->setGeometry(QRect(62, 7, 28, 28));
    step1->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step1.png);\n}"));
    step3 = new QToolButton(framePrePrint);
    step3->setObjectName(QString::fromUtf8("step3"));
    step3->setGeometry(QRect(422, 8, 28, 28));
    step3->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step3.png);\n}"));
    step3_tip = new QLabel(framePrePrint);
    step3_tip->setObjectName(QString::fromUtf8("step3_tip"));
    step3_tip->setGeometry(QRect(347, 60, 181, 90));
    step3_tip->setFont(font);
    step3_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step3_tip->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step2 = new QToolButton(framePrePrint);
    step2->setObjectName(QString::fromUtf8("step2"));
    step2->setGeometry(QRect(242, 7, 28, 28));
    step2->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step2.png);\ncolor:rgba(255,255,255,95);\n}"));
    step1_tip = new QLabel(framePrePrint);
    step1_tip->setObjectName(QString::fromUtf8("step1_tip"));
    step1_tip->setGeometry(QRect(0, 60, 151, 90));
    step1_tip->setFont(font);
    step1_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:#FFFFFF;"));
    step1_tip->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    line = new QLabel(framePrePrint);
    line->setObjectName(QString::fromUtf8("line"));
    line->setGeometry(QRect(77, 20, 540, 1));
    line->setStyleSheet(QString::fromUtf8("background-color:#008245;"));
    step4 = new QToolButton(framePrePrint);
    step4->setObjectName(QString::fromUtf8("step4"));
    step4->setGeometry(QRect(600, 8, 28, 28));
    step4->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/home/step4.png);\n}"));
    step4_tip = new QLabel(framePrePrint);
    step4_tip->setObjectName(QString::fromUtf8("step4_tip"));
    step4_tip->setGeometry(QRect(539, 60, 150, 90));
    step4_tip->setFont(font);
    step4_tip->setStyleSheet(QString::fromUtf8("font:20px;\nborder:0px;\ncolor:rgba(255,255,255,95);"));
    step4_tip->setAlignment(Qt::AlignHCenter|Qt::AlignTop);
    step3_tip->raise();
    step1_tip->raise();
    line->raise();
    step2->raise();
    step3->raise();
    step1->raise();
    step4->raise();
    step4_tip->raise();
    step2_tip->raise();
    remain = new QLabel(calibrateWidget);
    remain->setObjectName(QString::fromUtf8("remain"));
    remain->setGeometry(QRect(130, 80, 441, 71));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(62, 62, 62, 255));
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
    remain->setPalette(palette);
    QFont font1;
    font1.setWeight(75);
    font1.setItalic(false);
    font1.setWeight(75);
    remain->setFont(font1);
    remain->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 23px;\nfont-weight:bold;"));
    remain->setAlignment(Qt::AlignCenter);
    stepTip->raise();
    remain->raise();
    framePrePrint->raise();
    dataWidget = new QWidget(tabCalibration);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(900, 60, 370, 221));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color: #1E1E1E;"));
    point4 = new QLabel(dataWidget);
    point4->setObjectName(QString::fromUtf8("point4"));
    point4->setGeometry(QRect(221, 170, 70, 40));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush2(QColor(0, 0, 0, 255));
    brush2.setStyle(Qt::SolidPattern);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point4->setPalette(palette1);
    point4->setFont(font);
    point4->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point4->setAlignment(Qt::AlignCenter);
    point5 = new QLabel(dataWidget);
    point5->setObjectName(QString::fromUtf8("point5"));
    point5->setGeometry(QRect(297, 170, 70, 40));
    QPalette palette2;
    palette2.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Text, brush);
    palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette2.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point5->setPalette(palette2);
    point5->setFont(font);
    point5->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point5->setAlignment(Qt::AlignCenter);
    point1 = new QLabel(dataWidget);
    point1->setObjectName(QString::fromUtf8("point1"));
    point1->setGeometry(QRect(1, 170, 70, 40));
    QPalette palette3;
    palette3.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette3.setBrush(QPalette::Active, QPalette::Text, brush);
    palette3.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette3.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette3.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette3.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette3.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette3.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette3.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette3.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point1->setPalette(palette3);
    point1->setFont(font);
    point1->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point1->setAlignment(Qt::AlignCenter);
    point3 = new QLabel(dataWidget);
    point3->setObjectName(QString::fromUtf8("point3"));
    point3->setGeometry(QRect(148, 170, 70, 40));
    QPalette palette4;
    palette4.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette4.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette4.setBrush(QPalette::Active, QPalette::Text, brush);
    palette4.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette4.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette4.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette4.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette4.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette4.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette4.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette4.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette4.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette4.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette4.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette4.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette4.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette4.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point3->setPalette(palette4);
    point3->setFont(font);
    point3->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point3->setAlignment(Qt::AlignCenter);
    point2 = new QLabel(dataWidget);
    point2->setObjectName(QString::fromUtf8("point2"));
    point2->setGeometry(QRect(74, 170, 70, 40));
    QPalette palette5;
    palette5.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette5.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette5.setBrush(QPalette::Active, QPalette::Text, brush);
    palette5.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette5.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette5.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette5.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette5.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette5.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette5.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette5.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette5.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette5.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette5.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette5.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette5.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette5.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point2->setPalette(palette5);
    point2->setFont(font);
    point2->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point2->setAlignment(Qt::AlignCenter);
    point9 = new QLabel(dataWidget);
    point9->setObjectName(QString::fromUtf8("point9"));
    point9->setGeometry(QRect(74, 127, 70, 40));
    QPalette palette6;
    palette6.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette6.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette6.setBrush(QPalette::Active, QPalette::Text, brush);
    palette6.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette6.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette6.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette6.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette6.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette6.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette6.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette6.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette6.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette6.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette6.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette6.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette6.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette6.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette6.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point9->setPalette(palette6);
    point9->setFont(font);
    point9->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point9->setAlignment(Qt::AlignCenter);
    point6 = new QLabel(dataWidget);
    point6->setObjectName(QString::fromUtf8("point6"));
    point6->setGeometry(QRect(297, 127, 70, 40));
    QPalette palette7;
    palette7.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette7.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette7.setBrush(QPalette::Active, QPalette::Text, brush);
    palette7.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette7.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette7.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette7.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette7.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette7.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette7.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette7.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette7.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette7.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette7.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette7.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette7.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette7.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette7.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point6->setPalette(palette7);
    point6->setFont(font);
    point6->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point6->setAlignment(Qt::AlignCenter);
    point10 = new QLabel(dataWidget);
    point10->setObjectName(QString::fromUtf8("point10"));
    point10->setGeometry(QRect(1, 127, 70, 40));
    QPalette palette8;
    palette8.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette8.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette8.setBrush(QPalette::Active, QPalette::Text, brush);
    palette8.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette8.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette8.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette8.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette8.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette8.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette8.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette8.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette8.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette8.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette8.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette8.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette8.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette8.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette8.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point10->setPalette(palette8);
    point10->setFont(font);
    point10->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point10->setAlignment(Qt::AlignCenter);
    point8 = new QLabel(dataWidget);
    point8->setObjectName(QString::fromUtf8("point8"));
    point8->setGeometry(QRect(148, 127, 70, 40));
    QPalette palette9;
    palette9.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette9.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette9.setBrush(QPalette::Active, QPalette::Text, brush);
    palette9.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette9.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette9.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette9.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette9.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette9.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette9.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette9.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette9.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette9.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette9.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette9.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette9.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette9.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette9.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point8->setPalette(palette9);
    point8->setFont(font);
    point8->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point8->setAlignment(Qt::AlignCenter);
    point7 = new QLabel(dataWidget);
    point7->setObjectName(QString::fromUtf8("point7"));
    point7->setGeometry(QRect(221, 127, 70, 40));
    QPalette palette10;
    palette10.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette10.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette10.setBrush(QPalette::Active, QPalette::Text, brush);
    palette10.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette10.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette10.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette10.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette10.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette10.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette10.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette10.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette10.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette10.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette10.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette10.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette10.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette10.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette10.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point7->setPalette(palette10);
    point7->setFont(font);
    point7->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point7->setAlignment(Qt::AlignCenter);
    point11 = new QLabel(dataWidget);
    point11->setObjectName(QString::fromUtf8("point11"));
    point11->setGeometry(QRect(1, 85, 70, 40));
    QPalette palette11;
    palette11.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette11.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette11.setBrush(QPalette::Active, QPalette::Text, brush);
    palette11.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette11.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette11.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette11.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette11.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette11.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette11.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette11.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette11.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette11.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette11.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette11.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette11.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette11.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette11.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point11->setPalette(palette11);
    point11->setFont(font);
    point11->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point11->setAlignment(Qt::AlignCenter);
    point12 = new QLabel(dataWidget);
    point12->setObjectName(QString::fromUtf8("point12"));
    point12->setGeometry(QRect(74, 85, 70, 40));
    QPalette palette12;
    palette12.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette12.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette12.setBrush(QPalette::Active, QPalette::Text, brush);
    palette12.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette12.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette12.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette12.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette12.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette12.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette12.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette12.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette12.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette12.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette12.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette12.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette12.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette12.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette12.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point12->setPalette(palette12);
    point12->setFont(font);
    point12->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point12->setAlignment(Qt::AlignCenter);
    point13 = new QLabel(dataWidget);
    point13->setObjectName(QString::fromUtf8("point13"));
    point13->setGeometry(QRect(148, 85, 70, 40));
    QPalette palette13;
    palette13.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette13.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette13.setBrush(QPalette::Active, QPalette::Text, brush);
    palette13.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette13.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette13.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette13.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette13.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette13.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette13.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette13.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette13.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette13.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette13.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette13.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette13.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette13.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette13.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point13->setPalette(palette13);
    point13->setFont(font);
    point13->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point13->setAlignment(Qt::AlignCenter);
    point14 = new QLabel(dataWidget);
    point14->setObjectName(QString::fromUtf8("point14"));
    point14->setGeometry(QRect(221, 85, 70, 40));
    QPalette palette14;
    palette14.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette14.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette14.setBrush(QPalette::Active, QPalette::Text, brush);
    palette14.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette14.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette14.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette14.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette14.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette14.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette14.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette14.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette14.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette14.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette14.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette14.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette14.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette14.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette14.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point14->setPalette(palette14);
    point14->setFont(font);
    point14->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point14->setAlignment(Qt::AlignCenter);
    point15 = new QLabel(dataWidget);
    point15->setObjectName(QString::fromUtf8("point15"));
    point15->setGeometry(QRect(296, 85, 70, 40));
    QPalette palette15;
    palette15.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette15.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette15.setBrush(QPalette::Active, QPalette::Text, brush);
    palette15.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette15.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette15.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette15.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette15.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette15.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette15.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette15.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette15.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette15.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette15.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette15.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette15.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette15.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette15.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point15->setPalette(palette15);
    point15->setFont(font);
    point15->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point15->setAlignment(Qt::AlignCenter);
    point18 = new QLabel(dataWidget);
    point18->setObjectName(QString::fromUtf8("point18"));
    point18->setGeometry(QRect(148, 43, 70, 40));
    QPalette palette16;
    palette16.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette16.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette16.setBrush(QPalette::Active, QPalette::Text, brush);
    palette16.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette16.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette16.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette16.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette16.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette16.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette16.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette16.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette16.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette16.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette16.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette16.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette16.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette16.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette16.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point18->setPalette(palette16);
    point18->setFont(font);
    point18->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point18->setAlignment(Qt::AlignCenter);
    point17 = new QLabel(dataWidget);
    point17->setObjectName(QString::fromUtf8("point17"));
    point17->setGeometry(QRect(221, 43, 70, 40));
    QPalette palette17;
    palette17.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette17.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette17.setBrush(QPalette::Active, QPalette::Text, brush);
    palette17.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette17.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette17.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette17.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette17.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette17.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette17.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette17.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette17.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette17.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette17.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette17.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette17.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette17.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette17.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point17->setPalette(palette17);
    point17->setFont(font);
    point17->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point17->setAlignment(Qt::AlignCenter);
    point19 = new QLabel(dataWidget);
    point19->setObjectName(QString::fromUtf8("point19"));
    point19->setGeometry(QRect(74, 43, 70, 40));
    QPalette palette18;
    palette18.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette18.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette18.setBrush(QPalette::Active, QPalette::Text, brush);
    palette18.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette18.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette18.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette18.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette18.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette18.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette18.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette18.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette18.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette18.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette18.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette18.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette18.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette18.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette18.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point19->setPalette(palette18);
    point19->setFont(font);
    point19->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point19->setAlignment(Qt::AlignCenter);
    point16 = new QLabel(dataWidget);
    point16->setObjectName(QString::fromUtf8("point16"));
    point16->setGeometry(QRect(297, 43, 70, 40));
    QPalette palette19;
    palette19.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette19.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette19.setBrush(QPalette::Active, QPalette::Text, brush);
    palette19.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette19.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette19.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette19.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette19.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette19.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette19.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette19.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette19.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette19.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette19.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette19.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette19.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette19.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette19.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point16->setPalette(palette19);
    point16->setFont(font);
    point16->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point16->setAlignment(Qt::AlignCenter);
    point20 = new QLabel(dataWidget);
    point20->setObjectName(QString::fromUtf8("point20"));
    point20->setGeometry(QRect(1, 43, 70, 40));
    QPalette palette20;
    palette20.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette20.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette20.setBrush(QPalette::Active, QPalette::Text, brush);
    palette20.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette20.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette20.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette20.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette20.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette20.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette20.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette20.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette20.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette20.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette20.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette20.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette20.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette20.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette20.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point20->setPalette(palette20);
    point20->setFont(font);
    point20->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point20->setAlignment(Qt::AlignCenter);
    point23 = new QLabel(dataWidget);
    point23->setObjectName(QString::fromUtf8("point23"));
    point23->setGeometry(QRect(148, 1, 70, 40));
    QPalette palette21;
    palette21.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette21.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette21.setBrush(QPalette::Active, QPalette::Text, brush);
    palette21.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette21.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette21.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette21.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette21.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette21.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette21.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette21.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette21.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette21.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette21.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette21.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette21.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette21.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette21.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point23->setPalette(palette21);
    point23->setFont(font);
    point23->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point23->setAlignment(Qt::AlignCenter);
    point25 = new QLabel(dataWidget);
    point25->setObjectName(QString::fromUtf8("point25"));
    point25->setGeometry(QRect(297, 1, 70, 40));
    QPalette palette22;
    palette22.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette22.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette22.setBrush(QPalette::Active, QPalette::Text, brush);
    palette22.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette22.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette22.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette22.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette22.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette22.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette22.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette22.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette22.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette22.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette22.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette22.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette22.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette22.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette22.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point25->setPalette(palette22);
    point25->setFont(font);
    point25->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point25->setAlignment(Qt::AlignCenter);
    point24 = new QLabel(dataWidget);
    point24->setObjectName(QString::fromUtf8("point24"));
    point24->setGeometry(QRect(221, 1, 70, 40));
    QPalette palette23;
    palette23.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette23.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette23.setBrush(QPalette::Active, QPalette::Text, brush);
    palette23.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette23.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette23.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette23.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette23.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette23.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette23.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette23.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette23.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette23.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette23.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette23.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette23.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette23.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette23.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point24->setPalette(palette23);
    point24->setFont(font);
    point24->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point24->setAlignment(Qt::AlignCenter);
    point21 = new QLabel(dataWidget);
    point21->setObjectName(QString::fromUtf8("point21"));
    point21->setGeometry(QRect(1, 1, 70, 40));
    QPalette palette24;
    palette24.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette24.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette24.setBrush(QPalette::Active, QPalette::Text, brush);
    palette24.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette24.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette24.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette24.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette24.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette24.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette24.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette24.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette24.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette24.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette24.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette24.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette24.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette24.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette24.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point21->setPalette(palette24);
    point21->setFont(font);
    point21->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point21->setAlignment(Qt::AlignCenter);
    point22 = new QLabel(dataWidget);
    point22->setObjectName(QString::fromUtf8("point22"));
    point22->setGeometry(QRect(74, 1, 70, 40));
    QPalette palette25;
    palette25.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette25.setBrush(QPalette::Active, QPalette::Button, brush2);
    palette25.setBrush(QPalette::Active, QPalette::Text, brush);
    palette25.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette25.setBrush(QPalette::Active, QPalette::Base, brush2);
    palette25.setBrush(QPalette::Active, QPalette::Window, brush2);
    palette25.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette25.setBrush(QPalette::Inactive, QPalette::Button, brush2);
    palette25.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette25.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette25.setBrush(QPalette::Inactive, QPalette::Base, brush2);
    palette25.setBrush(QPalette::Inactive, QPalette::Window, brush2);
    palette25.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette25.setBrush(QPalette::Disabled, QPalette::Button, brush2);
    palette25.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette25.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette25.setBrush(QPalette::Disabled, QPalette::Base, brush2);
    palette25.setBrush(QPalette::Disabled, QPalette::Window, brush2);
    point22->setPalette(palette25);
    point22->setFont(font);
    point22->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 18px;\nbackground-color: #000000;\nborder-radius:0px;"));
    point22->setAlignment(Qt::AlignCenter);
    errorWidget = new QWidget(tabCalibration);
    errorWidget->setObjectName(QString::fromUtf8("errorWidget"));
    errorWidget->setGeometry(QRect(0, 15, 700, 350));
    zAutoStop = new QToolButton(errorWidget);
    zAutoStop->setObjectName(QString::fromUtf8("zAutoStop"));
    zAutoStop->setGeometry(QRect(355, 290, 160, 48));
    zAutoStop->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:20px;\nbackground-color:#ED516D;\nborder-radius:10px;\nborder:0px;\n}"));
    zAutoStop->setToolButtonStyle(Qt::ToolButtonIconOnly);
    warn = new QLabel(errorWidget);
    warn->setObjectName(QString::fromUtf8("warn"));
    warn->setGeometry(QRect(0, 190, 691, 81));
    QPalette palette26;
    palette26.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette26.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette26.setBrush(QPalette::Active, QPalette::Text, brush);
    palette26.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette26.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette26.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette26.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette26.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette26.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette26.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette26.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette26.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette26.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette26.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette26.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette26.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette26.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette26.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    warn->setPalette(palette26);
    warn->setFont(font);
    warn->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\n"));
    warn->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    warn->setWordWrap(true);
    zAutoAgain = new QToolButton(errorWidget);
    zAutoAgain->setObjectName(QString::fromUtf8("zAutoAgain"));
    zAutoAgain->setGeometry(QRect(520, 290, 160, 48));
    zAutoAgain->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:20px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    zAutoAgain->setToolButtonStyle(Qt::ToolButtonIconOnly);
    warnRed = new QLabel(errorWidget);
    warnRed->setObjectName(QString::fromUtf8("warnRed"));
    warnRed->setGeometry(QRect(0, 0, 700, 181));
    QPalette palette27;
    QBrush brush3(QColor(237, 81, 109, 255));
    brush3.setStyle(Qt::SolidPattern);
    palette27.setBrush(QPalette::Active, QPalette::WindowText, brush3);
    palette27.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette27.setBrush(QPalette::Active, QPalette::Text, brush3);
    palette27.setBrush(QPalette::Active, QPalette::ButtonText, brush3);
    palette27.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette27.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette27.setBrush(QPalette::Inactive, QPalette::WindowText, brush3);
    palette27.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette27.setBrush(QPalette::Inactive, QPalette::Text, brush3);
    palette27.setBrush(QPalette::Inactive, QPalette::ButtonText, brush3);
    palette27.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette27.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette27.setBrush(QPalette::Disabled, QPalette::WindowText, brush3);
    palette27.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette27.setBrush(QPalette::Disabled, QPalette::Text, brush3);
    palette27.setBrush(QPalette::Disabled, QPalette::ButtonText, brush3);
    palette27.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette27.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    warnRed->setPalette(palette27);
    warnRed->setFont(font);
    warnRed->setStyleSheet(QString::fromUtf8("color: #ED516D;\nfont: 20px;\n"));
    warnRed->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    warnRed->setWordWrap(true);
    pidWidget = new QWidget(tabCalibration);
    pidWidget->setObjectName(QString::fromUtf8("pidWidget"));
    pidWidget->setGeometry(QRect(0, 15, 700, 350));
    doWidget = new QWidget(pidWidget);
    doWidget->setObjectName(QString::fromUtf8("doWidget"));
    doWidget->setGeometry(QRect(30, 20, 631, 301));
    pidTip = new QLabel(doWidget);
    pidTip->setObjectName(QString::fromUtf8("pidTip"));
    pidTip->setGeometry(QRect(20, 40, 601, 61));
    pidTip->setFont(font);
    pidTip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    pidTip->setAlignment(Qt::AlignCenter);
    tempTip = new QLabel(doWidget);
    tempTip->setObjectName(QString::fromUtf8("tempTip"));
    tempTip->setGeometry(QRect(20, 110, 601, 61));
    tempTip->setFont(font1);
    tempTip->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:red;\nborder:0px;\nfont-weight:bold;"));
    tempTip->setAlignment(Qt::AlignCenter);
    comWidget = new QWidget(pidWidget);
    comWidget->setObjectName(QString::fromUtf8("comWidget"));
    comWidget->setGeometry(QRect(30, 20, 631, 301));
    comIcon = new QLabel(comWidget);
    comIcon->setObjectName(QString::fromUtf8("comIcon"));
    comIcon->setGeometry(QRect(270, 20, 120, 120));
    comIcon->setFont(font);
    comIcon->setStyleSheet(QString::fromUtf8("font:22px;\nbackground-image: url(:/res/icon/guider/Load_OK.png);\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    comIcon->setAlignment(Qt::AlignCenter);
    comTip = new QLabel(comWidget);
    comTip->setObjectName(QString::fromUtf8("comTip"));
    comTip->setGeometry(QRect(115, 162, 431, 61));
    comTip->setFont(font);
    comTip->setStyleSheet(QString::fromUtf8("font:22px;\nborder:0px;\ncolor:#FFFFFF;\nborder:0px;"));
    comTip->setAlignment(Qt::AlignCenter);
    comWidget->raise();
    doWidget->raise();
    QIcon icon10;
    icon10.addFile(QString::fromUtf8(":/res/icon/settings/calibration.png"), QSize(), QIcon::Normal, QIcon::Off);
    icon10.addFile(QString::fromUtf8(":/res/icon/settings/calibration_c.png"), QSize(), QIcon::Active, QIcon::On);
    tabWidget->addTab(tabCalibration, icon10, QString());
    dataWidget->raise();
    errorWidget->raise();
    readyWidget->raise();
    pidWidget->raise();
    calibrateWidget->raise();
    tabCamera = new QWidget();
    tabCamera->setObjectName(QString::fromUtf8("tabCamera"));
    widget_11 = new QWidget(tabCamera);
    widget_11->setObjectName(QString::fromUtf8("widget_11"));
    widget_11->setGeometry(QRect(0, 0, 240, 380));
    widget_11->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;"));
    cameraVideo = new QToolButton(widget_11);
    cameraVideo->setObjectName(QString::fromUtf8("cameraVideo"));
    cameraVideo->setGeometry(QRect(21, 190, 210, 60));
    cameraVideo->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon11;
    icon11.addFile(QString::fromUtf8(":/res/icon/settings/camera/video2.png"), QSize(), QIcon::Normal, QIcon::Off);
    cameraVideo->setIcon(icon11);
    cameraVideo->setIconSize(QSize(28, 28));
    cameraVideo->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    cameraSwitch = new QToolButton(widget_11);
    cameraSwitch->setObjectName(QString::fromUtf8("cameraSwitch"));
    cameraSwitch->setGeometry(QRect(160, 21, 81, 41));
    cameraSwitch->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nborder-radius:0px;\n}"));
    QIcon icon12;
    icon12.addFile(QString::fromUtf8(":/res/icon/ON.png"), QSize(), QIcon::Normal, QIcon::Off);
    cameraSwitch->setIcon(icon12);
    cameraSwitch->setIconSize(QSize(128, 64));
    videoSwitch = new QToolButton(widget_11);
    videoSwitch->setObjectName(QString::fromUtf8("videoSwitch"));
    videoSwitch->setGeometry(QRect(160, 84, 81, 41));
    videoSwitch->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nborder-radius:0px;\n}"));
    videoSwitch->setIcon(icon12);
    videoSwitch->setIconSize(QSize(86, 56));
    camera = new QToolButton(widget_11);
    camera->setObjectName(QString::fromUtf8("camera"));
    camera->setGeometry(QRect(20, 10, 210, 60));
    camera->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon13;
    icon13.addFile(QString::fromUtf8(":/res/icon/settings/camera/camera.png"), QSize(), QIcon::Normal, QIcon::Off);
    camera->setIcon(icon13);
    camera->setIconSize(QSize(28, 28));
    camera->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    cameraPicture = new QToolButton(widget_11);
    cameraPicture->setObjectName(QString::fromUtf8("cameraPicture"));
    cameraPicture->setGeometry(QRect(21, 130, 210, 60));
    cameraPicture->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon14;
    icon14.addFile(QString::fromUtf8(":/res/icon/settings/camera/picture.png"), QSize(), QIcon::Normal, QIcon::Off);
    cameraPicture->setIcon(icon14);
    cameraPicture->setIconSize(QSize(28, 28));
    cameraPicture->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    video = new QToolButton(widget_11);
    video->setObjectName(QString::fromUtf8("video"));
    video->setGeometry(QRect(20, 70, 210, 60));
    video->setStyleSheet(QString::fromUtf8("border-top:1px solid;\nborder-bottom:1px solid;\nborder-color:#343434;\ncolor:#BBBBBB;\nfont:18px;"));
    QIcon icon15;
    icon15.addFile(QString::fromUtf8(":/res/icon/settings/camera/video.png"), QSize(), QIcon::Normal, QIcon::Off);
    video->setIcon(icon15);
    video->setIconSize(QSize(28, 28));
    video->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    pictureIcon = new QLabel(widget_11);
    pictureIcon->setObjectName(QString::fromUtf8("pictureIcon"));
    pictureIcon->setGeometry(QRect(7, 150, 4, 20));
    pictureIcon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    videoIcon = new QLabel(widget_11);
    videoIcon->setObjectName(QString::fromUtf8("videoIcon"));
    videoIcon->setGeometry(QRect(7, 210, 4, 20));
    videoIcon->setStyleSheet(QString::fromUtf8("background-color: #328DFB;\nborder-radius:2px;"));
    cameraVideo->raise();
    camera->raise();
    cameraPicture->raise();
    video->raise();
    pictureIcon->raise();
    videoIcon->raise();
    cameraSwitch->raise();
    videoSwitch->raise();
    QIcon icon16;
    icon16.addFile(QString::fromUtf8(":/res/icon/settings/camera.png"), QSize(), QIcon::Normal, QIcon::Off);
    icon16.addFile(QString::fromUtf8(":/res/icon/settings/camera_c.png"), QSize(), QIcon::Active, QIcon::On);
    icon16.addFile(QString::fromUtf8(":/res/icon/settings/camera_c.png"), QSize(), QIcon::Selected, QIcon::On);
    tabWidget->addTab(tabCamera, icon16, QString());
    tabFilter = new QWidget();
    tabFilter->setObjectName(QString::fromUtf8("tabFilter"));
    levelTip1 = new QLabel(tabFilter);
    levelTip1->setObjectName(QString::fromUtf8("levelTip1"));
    levelTip1->setGeometry(QRect(10, 297, 671, 61));
    QPalette palette28;
    QBrush brush4(QColor(142, 162, 191, 255));
    brush4.setStyle(Qt::SolidPattern);
    palette28.setBrush(QPalette::Active, QPalette::WindowText, brush4);
    palette28.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette28.setBrush(QPalette::Active, QPalette::Text, brush4);
    palette28.setBrush(QPalette::Active, QPalette::ButtonText, brush4);
    palette28.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette28.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette28.setBrush(QPalette::Inactive, QPalette::WindowText, brush4);
    palette28.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette28.setBrush(QPalette::Inactive, QPalette::Text, brush4);
    palette28.setBrush(QPalette::Inactive, QPalette::ButtonText, brush4);
    palette28.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette28.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette28.setBrush(QPalette::Disabled, QPalette::WindowText, brush4);
    palette28.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette28.setBrush(QPalette::Disabled, QPalette::Text, brush4);
    palette28.setBrush(QPalette::Disabled, QPalette::ButtonText, brush4);
    palette28.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette28.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    levelTip1->setPalette(palette28);
    levelTip1->setFont(font);
    levelTip1->setStyleSheet(QString::fromUtf8("color: #8EA2BF;\nfont: 17px;"));
    levelTip1->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    levelTip1->setWordWrap(true);
    widget = new QWidget(tabFilter);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(10, 11, 671, 66));
    widget->setStyleSheet(QString::fromUtf8("border-bottom:2px solid rgb(85, 87, 83);"));
    internal = new QToolButton(widget);
    internal->setObjectName(QString::fromUtf8("internal"));
    internal->setGeometry(QRect(550, 0, 120, 64));
    internal->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon17;
    icon17.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    internal->setIcon(icon17);
    internal->setIconSize(QSize(120, 64));
    internalTip = new QLabel(widget);
    internalTip->setObjectName(QString::fromUtf8("internalTip"));
    internalTip->setGeometry(QRect(0, 7, 541, 50));
    QPalette palette29;
    palette29.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette29.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette29.setBrush(QPalette::Active, QPalette::Text, brush);
    palette29.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette29.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette29.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette29.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette29.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette29.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette29.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette29.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette29.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette29.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette29.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette29.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette29.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette29.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette29.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    internalTip->setPalette(palette29);
    internalTip->setFont(font);
    internalTip->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 21px;border:0px;"));
    internalTip->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    internalTip->raise();
    internal->raise();
    widget_2 = new QWidget(tabFilter);
    widget_2->setObjectName(QString::fromUtf8("widget_2"));
    widget_2->setGeometry(QRect(10, 80, 671, 66));
    widget_2->setStyleSheet(QString::fromUtf8("border-bottom:2px solid rgb(85, 87, 83);"));
    externalTip = new QLabel(widget_2);
    externalTip->setObjectName(QString::fromUtf8("externalTip"));
    externalTip->setGeometry(QRect(0, 6, 531, 50));
    QPalette palette30;
    palette30.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette30.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette30.setBrush(QPalette::Active, QPalette::Text, brush);
    palette30.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette30.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette30.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette30.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette30.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette30.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette30.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette30.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette30.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette30.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette30.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    externalTip->setPalette(palette30);
    externalTip->setFont(font);
    externalTip->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 21px;border:0px"));
    externalTip->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
    external = new QToolButton(widget_2);
    external->setObjectName(QString::fromUtf8("external"));
    external->setGeometry(QRect(550, 0, 120, 64));
    external->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    external->setIcon(icon17);
    external->setIconSize(QSize(120, 64));
    levelTip1_2 = new QLabel(tabFilter);
    levelTip1_2->setObjectName(QString::fromUtf8("levelTip1_2"));
    levelTip1_2->setGeometry(QRect(10, 154, 671, 141));
    QPalette palette31;
    palette31.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette31.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette31.setBrush(QPalette::Active, QPalette::Text, brush);
    palette31.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette31.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette31.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette31.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette31.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette31.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette31.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette31.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette31.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette31.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette31.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    levelTip1_2->setPalette(palette31);
    levelTip1_2->setFont(font);
    levelTip1_2->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 17px;"));
    levelTip1_2->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
    levelTip1_2->setWordWrap(true);
    QIcon icon18;
    icon18.addFile(QString::fromUtf8(":/res/icon/settings/filter.png"), QSize(), QIcon::Normal, QIcon::Off);
    icon18.addFile(QString::fromUtf8(":/res/icon/settings/filter_c.png"), QSize(), QIcon::Active, QIcon::On);
    tabWidget->addTab(tabFilter, icon18, QString());
    hideFilter = new QLabel(Settings);
    hideFilter->setObjectName(QString::fromUtf8("hideFilter"));
    hideFilter->setGeometry(QRect(590, 0, 115, 62));
    hideFilter->setStyleSheet(QString::fromUtf8("color:#FFFFFF;border-bottom:2px solid rgb(85, 87, 83);"));
    hideCamera = new QLabel(Settings);
    hideCamera->setObjectName(QString::fromUtf8("hideCamera"));
    hideCamera->setGeometry(QRect(470, 0, 115, 62));
    hideCamera->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nborder-bottom:2px solid rgb(85, 87, 83);"));
    retranslateUi(Settings);
    tabWidget->setCurrentIndex(0);
    QMetaObject::connectSlotsByName(Settings);
}

void retranslateUi(QDialog *Settings) {
    Settings->setWindowTitle(QApplication::translate("Settings", "Dialog", 0, QApplication::UnicodeUTF8));
    move_y_up->setText(QString());
    move_x_left->setText(QString());
    move_x_right->setText(QString());
    move_y_down->setText(QString());
    move_z_up->setText(QString());
    move_z_down->setText(QString());
    xyIcon->setText(QString());
    move_10->setText(QApplication::translate("Settings", "10", 0, QApplication::UnicodeUTF8));
    move_50->setText(QApplication::translate("Settings", "50", 0, QApplication::UnicodeUTF8));
    move_100->setText(QApplication::translate("Settings", "100", 0, QApplication::UnicodeUTF8));
    move_home->setText(QString());
    zIcon->setText(QString());
    xyzMutex->setText(QString());
    pos->setText(QApplication::translate("Settings", "Position:", 0, QApplication::UnicodeUTF8));
    yAxis->setText(QApplication::translate("Settings", "0.0", 0, QApplication::UnicodeUTF8));
    zAxis->setText(QApplication::translate("Settings", "0.0", 0, QApplication::UnicodeUTF8));
    xAxis->setText(QApplication::translate("Settings", "0.0", 0, QApplication::UnicodeUTF8));
    xAxis_2->setText(QString());
    yAxis_2->setText(QString());
    zAxis_2->setText(QString());
    move_test->setText(QApplication::translate("Settings", "10", 0, QApplication::UnicodeUTF8));
    move_1->setText(QApplication::translate("Settings", "1", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(tabManual), QString());
    network_eth->setText(QApplication::translate("Settings", "  Ethernet", 0, QApplication::UnicodeUTF8));
    network_wifi->setText(QApplication::translate("Settings", "  Wi-Fi", 0, QApplication::UnicodeUTF8));
    network_host->setText(QApplication::translate("Settings", "  Hotspot", 0, QApplication::UnicodeUTF8));
    network_static->setText(QApplication::translate("Settings", "  Static IP", 0, QApplication::UnicodeUTF8));
    network_wifi_icon->setText(QString());
    network_eth_icon->setText(QString());
    network_host_icon->setText(QString());
    network_static_icon->setText(QString());
    network_mode_icon->setText(QString());
    network_mode->setText(QApplication::translate("Settings", "  Network Mode", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(tabNetwork), QString());
    boxPrinterOs->setText(QString());
    boxFlashCloud->setText(QString());
    btnPrinterOs->setText(QApplication::translate("Settings", "  Polar 3D", 0, QApplication::UnicodeUTF8));
    btnFlashCloud->setText(QApplication::translate("Settings", "  FlashCloud", 0, QApplication::UnicodeUTF8));
    btnApp->setText(QApplication::translate("Settings", "  FlashApp", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(tabCloud), QString());
    readyTip->setText(QApplication::translate("Settings", "Please make sure the nozzle and platform is clean \nand click [Start] \n", 0, QApplication::UnicodeUTF8));
    start->setText(QApplication::translate("Settings", "Start", 0, QApplication::UnicodeUTF8));
    btnBoxLevel->setText(QApplication::translate("Settings", "Leveling", 0, QApplication::UnicodeUTF8));
    btnBoxVitration->setText(QApplication::translate("Settings", "Vibration test", 0, QApplication::UnicodeUTF8));
    boxLevel->setText(QString());
    boxVitration->setText(QString());
    boxPid->setText(QString());
    btnBoxPid->setText(QApplication::translate("Settings", "PID calibrate", 0, QApplication::UnicodeUTF8));
    stepTip->setText(QApplication::translate("Settings", "The printer is under self-detecting and it may take \nseveral minutes", 0, QApplication::UnicodeUTF8));
    step2_tip->setText(QApplication::translate("Settings", "Leveling", 0, QApplication::UnicodeUTF8));
    step1->setText(QString());
    step3->setText(QString());
    step3_tip->setText(QApplication::translate("Settings", "Completed", 0, QApplication::UnicodeUTF8));
    step2->setText(QString());
    step1_tip->setText(QApplication::translate("Settings", "Homing", 0, QApplication::UnicodeUTF8));
    line->setText(QString());
    step4->setText(QString());
    step4_tip->setText(QApplication::translate("Settings", "Completed", 0, QApplication::UnicodeUTF8));
    remain->setText(QApplication::translate("Settings", "5:00", 0, QApplication::UnicodeUTF8));
    point4->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point5->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point1->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point3->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point2->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point9->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point6->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point10->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point8->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point7->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point11->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point12->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point13->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point14->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point15->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point18->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point17->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point19->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point16->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point20->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point23->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point25->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point24->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point21->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    point22->setText(QApplication::translate("Settings", "0.00", 0, QApplication::UnicodeUTF8));
    zAutoStop->setText(QApplication::translate("Settings", "Cancel", 0, QApplication::UnicodeUTF8));
    warn->setText(QApplication::translate("Settings", "Please click [Recalibration]. If still fails, please contact after-sales team.", 0, QApplication::UnicodeUTF8));
    zAutoAgain->setText(QApplication::translate("Settings", "Recalibration", 0, QApplication::UnicodeUTF8));
    warnRed->setText(QApplication::translate("Settings", "Abnormal leveling data. Please check:\n\n1. Whether there are residues left on the nozzle;\n2. Whether the platform is clean or not;\n3. Whether the flexible plate is properly installed;\n4. Whether it is clean between the flexible plate and magnetic sheet.", 0, QApplication::UnicodeUTF8));
    pidTip->setText(QApplication::translate("Settings", "Nozzle temperature calibrating...", 0, QApplication::UnicodeUTF8));
    tempTip->setText(QApplication::translate("Settings", "20/200", 0, QApplication::UnicodeUTF8));
    comIcon->setText(QString());
    comTip->setText(QApplication::translate("Settings", "Completed !", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(tabCalibration), QString());
    cameraVideo->setText(QApplication::translate("Settings", "  Video", 0, QApplication::UnicodeUTF8));
    cameraSwitch->setText(QString());
    videoSwitch->setText(QString());
    camera->setText(QApplication::translate("Settings", "  Camera", 0, QApplication::UnicodeUTF8));
    cameraPicture->setText(QApplication::translate("Settings", "  Picture", 0, QApplication::UnicodeUTF8));
    video->setText(QApplication::translate("Settings", "  Video", 0, QApplication::UnicodeUTF8));
    pictureIcon->setText(QString());
    videoIcon->setText(QString());
    tabWidget->setTabText(tabWidget->indexOf(tabCamera), QString());
    levelTip1->setText(QApplication::translate("Settings", "Note: When the chamber is heated during printing, internal\ncirculation filtration is enabled by default.", 0, QApplication::UnicodeUTF8));
    internal->setText(QString());
    internalTip->setText(QApplication::translate("Settings", "Internal circulation filtration", 0, QApplication::UnicodeUTF8));
    externalTip->setText(QApplication::translate("Settings", "External circulation filtration", 0, QApplication::UnicodeUTF8));
    external->setText(QString());
    levelTip1_2->setText(QApplication::translate("Settings", "When printing materials like ABS/ASA that require specific chamber temperature, \nthe device activates internal circulation filtration. \nWhen printing PLA/PETG, the device activates external circulation filtration. \nThe filtration system automatically turns off after a certain\nperiod once printing is completed.", 0, QApplication::UnicodeUTF8));
    tabWidget->setTabText(tabWidget->indexOf(tabFilter), QString());
    hideFilter->setText(QApplication::translate("Settings", "Hide", 0, QApplication::UnicodeUTF8));
    hideCamera->setText(QApplication::translate("Settings", "Hide", 0, QApplication::UnicodeUTF8));
}
};

class Settings : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    static Settings *instSettings;
    SerialObject *m_serial;          // +0x14
    Ui_Settings *ui;                 // +0x18
    QTimer *m_timer;                 // +0x1c
    int m_moveStep;                  // +0x20
    bool m_cameraStatus;             // +0x24
    bool m_cameraVideoStatus;        // +0x25
    uint8_t pad_26[2];               // +0x26..+0x28
    float m_xPos;                    // +0x28
    float m_yPos;                    // +0x2c
    float m_zPos;                    // +0x30
    float m_xLimit;                  // +0x34
    float m_yLimit;                  // +0x38
    float m_zLimit;                  // +0x3c
    int m_row;                       // +0x40
    int m_col;                       // +0x44
    int m_remainSeconds;             // +0x48
    float m_mesh[25][3];             // +0x4c..+0x178
    QLabel *m_meshLabels[25];        // +0x178..+0x1dc
    bool m_levelChecked;             // +0x1dc
    bool m_vitrationChecked;         // +0x1dd
    bool m_pidChecked;               // +0x1de
    bool m_hasZ;                     // +0x1df
    bool m_singleZ;                  // +0x1e0
    uint8_t pad_1e1[3];              // +0x1e1..+0x1e3
    float m_zVal;                    // +0x1e4
    bool m_calibrating;              // +0x1e8
    uint8_t pad_1e9[3];              // +0x1e9..+0x1eb
    int m_field1ec;                  // +0x1ec
    bool m_cameraWidgetInited;       // +0x1f0
    bool m_isCameraInit;             // +0x1f1
    bool m_cameraOpenRequested;      // +0x1f2
    uint8_t pad_1f3;                 // +0x1f3
    QMutex m_cameraMutex;            // +0x1f4

    Settings(QWidget *parent = 0);
    virtual ~Settings();

    void sig_homeFinished();
    void sig_doAutoCalibrationMesh(QString msg);
    void setMainWindowButtonEnable(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_PidComplete();
    void sig_saveCfg();

    void showMoveBoundaryWarning();
    void updateCameraPage(bool hasCamera);
    void doTranslationLabel();
    void initSettingMaualWidget();
    void initSettingNetworkWidget();
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void showNetworkWifi();
    void showNetworkNone();
    void showNetworkEth();
    void showNetworkHotspot();
    void showNetworkStatic();
    void on_btnApp_clicked();
    void showFlashCloud();
    void on_btnFlashCloud_clicked();
    void showPrinterOsCloud();
    void on_btnPrinterOs_clicked();
    void initSettingCloudWidget();
    void on_move_1_clicked();
    void on_move_10_clicked();
    void on_move_50_clicked();
    void on_move_100_clicked();
    void goHomeFinished();
    void calibrateMoveLimit();
    void printingManualEnable();
    void doHomeFinished();
    bool checkGoHome();
    void on_network_wifi_clicked();
    void on_network_eth_clicked();
    void on_network_host_clicked();
    void on_network_static_clicked();
    void showNetworkMode();
    void on_network_mode_clicked();
    void on_tabWidget_currentChanged(int index);
    void on_cameraPicture_clicked();
    void on_cameraVideo_clicked();
    void on_camera_clicked();
    void closeWaitDialog();
    void changeCameraPage(bool status);
    void on_cameraSwitch_clicked();
    void on_video_clicked();
    void on_videoSwitch_clicked();
    void setCalibratonButtonEnable(bool enable, bool status);
    void doRemainTime();
    void showStepDetail();
    bool checkAllowOperation();
    void on_move_y_up_clicked();
    void on_move_y_down_clicked();
    void on_move_x_left_clicked();
    void on_move_x_right_clicked();
    void on_move_z_up_clicked();
    void on_move_z_down_clicked();
    void on_xyzMutex_clicked();
    void doZCalibrationShowUI();
    void preAutoCalibration();
    void saveCfg();
    void doSaveCfg();
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void preTestShaper();
    void doRecommendX();
    void doRecommendY();
    void doStartShaper();
    void on_internal_clicked();
    void on_external_clicked();
    void on_btnBoxLevel_clicked();
    void on_btnBoxVitration_clicked();
    void on_btnBoxPid_clicked();
    void on_boxPid_clicked();
    void on_boxVitration_clicked();
    void on_boxLevel_clicked();
    void appDoCircleFanControl(std::string a, std::string b);
    void closeAllWidget();
    void on_move_test_clicked();
    void doAutoCalibrationMesh();
    void completePidCalibrate();
    void doStartPidCalibrate();
    void homeFirst();
    void startSavePrinter();
    void doAutoCalibration();
    void startTestShaper();
    void doPidCalibrate();
    void doCameraOpFinished(bool success, bool running);
    void appDoCalibration(std::string level, std::string vibration);
    void on_move_home_clicked();
    void on_start_clicked();
    void slot_doAutoCalibrationMesh(QString msg);
    void completeTestShaper();
    void showBedMeshInfo(QString info);
};

static QString ICON_PATH = ":/res/icon/";
namespace mqtt {
static const std::string VERSION_STR("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");
}
Settings *Settings::instSettings = 0;

// ============================================================
// Context functions in original VA order (NO ADDRESS:/UNPROMOTED:)
// ============================================================

// CONTEXT-ONLY (0x000755ec)
void Settings::setCalibratonButtonEnable(bool enable, bool status)
{
    if (enable) {
        setMainWindowButtonEnable(true, true, true, true, true, true);
        ui->tabWidget->setEnabled(true);
        m_serial->setCanPoweroff(true);
        MainWindow::instMainWindow->setPrinterStatus(false, status);
    } else {
        setMainWindowButtonEnable(false, false, false, false, false, false);
        ui->tabWidget->setEnabled(false);
        m_serial->setCanPoweroff(false);
        MainWindow::instMainWindow->setPrinterStatus(true, status);
    }
}

void *pthreadGoHome(void *arg) {
    Settings *s = static_cast<Settings *>(arg);
    s->m_serial->homeManager(true, true, true);
    sleep(1);
    s->sig_homeFinished();
    return 0;
}

__attribute__((used))
static void showMoveBoundaryWarning()
{
    QString msg = QObject::tr("Axis limit reached, can't move any further.");
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"));
    }
    ConfirmDialog::instConfirmDialog->show();
}

void Settings::updateCameraPage(bool hasCamera)
{
    if (hasCamera) {
        ui->hideCamera->setVisible(false);
        getConfigFile()->configFile()->setCameraStatus(false);
        getConfigFile()->configFile()->setCameraVideoStatus(false);
    } else {
        ui->hideCamera->setVisible(true);
        MainWindow::instMainWindow->closeCamera();
        getConfigFile()->configFile()->setCameraStatus(hasCamera);
        getConfigFile()->configFile()->setCameraVideoStatus(hasCamera);
        if (m_cameraWidgetInited) {
            ui->tabWidget->setCurrentIndex(0);
            update();
        }
    }
}

void Settings::doTranslationLabel()
{
    ui->pos->setText(tr("Position:"));
}

void Settings::initSettingMaualWidget()
{
    m_cameraWidgetInited = false;
}

void Settings::initSettingNetworkWidget()
{
    m_cameraWidgetInited = false;
}

void Settings::initSettingCalibrationWidget()
{
    m_cameraWidgetInited = false;
    ui->readyWidget->setVisible(true);
    ui->start->setVisible(true);
    ui->calibrateWidget->setVisible(false);
    ui->errorWidget->setVisible(false);
    ui->pidWidget->setVisible(false);
    ui->boxLevel->setEnabled(true);
    ui->boxVitration->setEnabled(true);
    ui->boxPid->setEnabled(true);
    ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    m_levelChecked = true;
    m_vitrationChecked = true;
    m_pidChecked = false;
    ui->stepTip->setText(tr("The printer is under self-detecting and it may take \nseveral minutes"));
}

void Settings::initSettingFilterWidget()
{
    m_cameraWidgetInited = false;
    if (getConfigFile()->configFile()->getInternalFilter()) {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getExternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

void Settings::initSettingCameraWidget()
{
    m_cameraWidgetInited = 1;
    m_cameraStatus = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    if (m_cameraStatus) {
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    m_cameraVideoStatus = getConfigFile()->configFile()->getCameraVideoStatus();
    if (m_cameraVideoStatus) {
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    ui->pictureIcon->setVisible(false);
    ui->videoIcon->setVisible(false);
    if (m_cameraVideoStatus) {
        if (ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning()) {
            return;
        }
        if (m_isCameraInit) {
            return;
        }
        if (MainWindow::instMainWindow->isCameraOpBusy()) {
            return;
        }
        m_cameraStatus = false;
        m_cameraOpenRequested = true;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    }
}

void Settings::showNetworkWifi()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi = new NetworkWifi(ui->tabNetwork);
        NetworkWifi::instNetworkWifi->setVisible(true);
        update();
    }
}

void Settings::showNetworkNone()
{
    showNetworkWifi();
}

void Settings::showNetworkEth()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkEth::instNetworkEth) {
        NetworkEth::instNetworkEth = new NetworkEth(ui->tabNetwork);
        NetworkEth::instNetworkEth->setVisible(true);
        update();
    }
}

void Settings::showNetworkHotspot()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkHot::instNetworkHot) {
        NetworkHot::instNetworkHot = new NetworkHot(ui->tabNetwork);
        NetworkHot::instNetworkHot->setVisible(true);
        update();
    }
}

void Settings::showNetworkStatic()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkStatic::instNetworkStatic) {
        NetworkStatic::instNetworkStatic = new NetworkStatic(ui->tabNetwork);
        NetworkStatic::instNetworkStatic->setVisible(true);
        update();
    }
}

void Settings::on_btnApp_clicked()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
}

void Settings::showFlashCloud()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (!FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig = new FlashConfig(ui->tabCloud);
        FlashConfig::instFlashConfig->show();
        update();
    }
}

void Settings::on_btnFlashCloud_clicked()
{
    ui->boxFlashCloud->show();
    ui->boxPrinterOs->hide();
    ui->btnFlashCloud->setIcon(QIcon(":/res/icon/settings/cloud/flashcloud_c.png"));
    ui->btnFlashCloud->setIconSize(QSize(28, 28));
    ui->btnFlashCloud->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->btnPrinterOs->setIcon(QIcon(":/res/icon/settings/cloud/polarcloud.png"));
    ui->btnPrinterOs->setIconSize(QSize(28, 28));
    ui->btnPrinterOs->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showFlashCloud();
}

void Settings::showPrinterOsCloud()
{
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
    if (!PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig = new PolarConfig(ui->tabCloud);
        PolarConfig::instPolarConfig->show();
        update();
    }
}

void Settings::on_btnPrinterOs_clicked()
{
    ui->boxFlashCloud->hide();
    ui->boxPrinterOs->show();
    ui->btnFlashCloud->setIcon(QIcon(":/res/icon/settings/cloud/flashcloud.png"));
    ui->btnFlashCloud->setIconSize(QSize(28, 28));
    ui->btnFlashCloud->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->btnPrinterOs->setIcon(QIcon(":/res/icon/settings/cloud/polarcloud_c.png"));
    ui->btnPrinterOs->setIconSize(QSize(28, 28));
    ui->btnPrinterOs->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    showPrinterOsCloud();
}

void Settings::initSettingCloudWidget()
{
    m_cameraWidgetInited = false;
    bool flash = getConfigFile()->configFile()->getFlashCloudStatus();
    bool polar = getConfigFile()->configFile()->getPrinterOsStatus();
    if (flash) {
        on_btnFlashCloud_clicked();
    } else if (polar) {
        on_btnPrinterOs_clicked();
    }
}

void Settings::on_move_1_clicked()
{
    m_moveStep = 1;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
}

void Settings::on_move_10_clicked()
{
    m_moveStep = 10;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

void Settings::on_move_50_clicked()
{
    m_moveStep = 50;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

void Settings::on_move_100_clicked()
{
    m_moveStep = 100;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

void Settings::goHomeFinished()
{
    sig_homeFinished();
}

void Settings::calibrateMoveLimit()
{
    if (qAbs(m_xPos) > m_xLimit) {
        m_xLimit = qAbs(m_xPos);
    }
    if (qAbs(m_yPos) > m_yLimit) {
        m_yLimit = qAbs(m_yPos);
    }
}

void Settings::printingManualEnable()
{
    if (Print::instPrint) {
        ui->xAxis->setText("0.0");
        ui->yAxis->setText("0.0");
        ui->zAxis->setText("0.0");
        return;
    }
    QString resp = m_serial->sendGcodeCmd("M114", true, API_0, false, false);
    m_xPos = ParseXYZEFField(resp, "X:").toDouble();
    m_yPos = ParseXYZEFField(resp, "Y:").toDouble();
    m_zPos = ParseXYZEFField(resp, "Z:").toDouble();
    calibrateMoveLimit();
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

void Settings::doHomeFinished()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QString resp = m_serial->sendGcodeCmd("M114", true, API_0, false, false);
    m_xPos = ParseXYZEFField(resp, "X:").toDouble();
    m_yPos = ParseXYZEFField(resp, "Y:").toDouble();
    m_zPos = ParseXYZEFField(resp, "Z:").toDouble();
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
    calibrateMoveLimit();
    MainWindow::instMainWindow->setMainMachineStatus(MACHINE_STATUS_0);
}

bool Settings::checkGoHome()
{
    bool isHome = MainWindow::instMainWindow->getHomeCompleted();
    if (!isHome) {
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please go home first"), ConfirmDialog::tr("Ok"));
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Please go home first"));
        }
        ConfirmDialog::instConfirmDialog->show();
    }
    return isHome;
}

void Settings::on_network_wifi_clicked()
{
    ui->network_wifi_icon->show();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi_c.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkWifi();
}

void Settings::on_network_eth_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->show();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth_c.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkEth();
}

void Settings::on_network_host_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->show();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot_c.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkHotspot();
}

void Settings::on_network_static_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->show();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static_c.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkStatic();
}

void Settings::showNetworkMode()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (!NetworkMode::instNetworkMode) {
        NetworkMode::instNetworkMode = new NetworkMode(ui->tabNetwork);
        NetworkMode::instNetworkMode->setVisible(true);
        update();
    }
}

void Settings::on_network_mode_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->show();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode_c.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    showNetworkMode();
}

void Settings::on_tabWidget_currentChanged(int index)
{
    switch (index) {
    case 0:
        m_cameraWidgetInited = false;
        break;
    case 1:
        m_cameraWidgetInited = false;
        break;
    case 2:
        initSettingCloudWidget();
        break;
    case 3:
        initSettingCalibrationWidget();
        break;
    case 4:
        initSettingCameraWidget();
        break;
    case 5:
        initSettingFilterWidget();
        break;
    default:
        m_cameraWidgetInited = false;
        break;
    }
}

void Settings::on_cameraPicture_clicked()
{
    ui->pictureIcon->show();
    ui->videoIcon->hide();
    ui->cameraPicture->setIcon(QIcon(":/res/icon/settings/camera/picture_c.png"));
    ui->cameraPicture->setIconSize(QSize(28, 28));
    ui->cameraPicture->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->cameraVideo->setIcon(QIcon(":/res/icon/settings/camera/video2.png"));
    ui->cameraVideo->setIconSize(QSize(28, 28));
    ui->cameraVideo->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    if (ShowCameraPicture::instShowCameraPicture != NULL) {
        ShowCameraPicture::instShowCameraPicture->showPicturePage();
    } else {
        ShowCameraPicture::instShowCameraPicture = new ShowCameraPicture(ShowCameraImageVideo_Picture, ui->tabCamera);
        ShowCameraPicture::instShowCameraPicture->show();
        update();
    }
}

void Settings::on_cameraVideo_clicked()
{
    ui->pictureIcon->hide();
    ui->videoIcon->show();
    ui->cameraPicture->setIcon(QIcon(":/res/icon/settings/camera/picture.png"));
    ui->cameraPicture->setIconSize(QSize(28, 28));
    ui->cameraPicture->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->cameraVideo->setIcon(QIcon(":/res/icon/settings/camera/video2_c.png"));
    ui->cameraVideo->setIconSize(QSize(28, 28));
    ui->cameraVideo->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    if (ShowCameraPicture::instShowCameraPicture != NULL) {
        ShowCameraPicture::instShowCameraPicture->showVideoPage();
    } else {
        ShowCameraPicture::instShowCameraPicture = new ShowCameraPicture(ShowCameraImageVideo_Video, ui->tabCamera);
        ShowCameraPicture::instShowCameraPicture->show();
        update();
    }
}

void Settings::on_camera_clicked()
{
    m_cameraMutex.lock();
    if (m_isCameraInit || MainWindow::instMainWindow->isCameraOpBusy()) {
        m_cameraMutex.unlock();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog == 0) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Please wait..."), 0);
        WaitMovieDialog::instWaitMovieDialog->show();
    }
    repaint();
    if (ffsdk::Singleton<CameraFacade>::getInstance()->getCameraRunning()) {
        m_cameraStatus = false;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->closeCamera();
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
        m_cameraVideoStatus = false;
        m_cameraOpenRequested = false;
        getConfigFile()->configFile()->setCameraVideoStatus(false);
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    } else {
        m_cameraStatus = false;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    }
    QTimer::singleShot(2000, this, SLOT(closeWaitDialog()));
    m_cameraMutex.unlock();
}

void Settings::doCameraOpFinished(bool success, bool running)
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    m_isCameraInit = false;
    ui->cameraSwitch->setEnabled(true);
    if (success) {
        if (running) {
            m_cameraStatus = true;
            getConfigFile()->configFile()->setCameraStatus(true);
            ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
            m_cameraOpenRequested = false;
        } else {
            m_cameraStatus = false;
            ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
        }
    } else {
        m_cameraStatus = false;
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    if (m_cameraWidgetInited && m_cameraOpenRequested && m_cameraVideoStatus &&
        !ffsdk::Singleton<CameraFacade>::getInstance()->getCameraRunning() &&
        !m_isCameraInit && !MainWindow::instMainWindow->isCameraOpBusy()) {
        m_cameraOpenRequested = false;
        m_cameraStatus = false;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    } else {
        update();
    }
}

void Settings::closeWaitDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

void Settings::changeCameraPage(bool status)
{
    if (status && m_cameraWidgetInited) {
        m_cameraStatus = true;
        getConfigFile()->configFile()->setCameraStatus(true);
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    }
}

void Settings::on_cameraSwitch_clicked()
{
    on_camera_clicked();
}

void Settings::on_video_clicked()
{
    if (m_cameraVideoStatus) {
        m_cameraVideoStatus = false;
        m_cameraOpenRequested = false;
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    } else {
        m_cameraVideoStatus = true;
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
        m_cameraOpenRequested = true;
        if (!ffsdk::Singleton<CameraFacade>::getInstance()->getCameraRunning()) {
            if (!m_isCameraInit && !MainWindow::instMainWindow->isCameraOpBusy()) {
                m_cameraStatus = false;
                on_camera_clicked();
            }
        } else if (!getConfigFile()->configFile()->getCameraStatus()) {
            m_cameraStatus = true;
            getConfigFile()->configFile()->setCameraStatus(true);
            ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
        }
    }
    getConfigFile()->configFile()->setCameraVideoStatus(m_cameraVideoStatus);
}

void Settings::on_videoSwitch_clicked()
{
    on_video_clicked();
}

void Settings::doRemainTime()
{
    if (m_calibrating) {
        float nozReal = m_serial->getNozzleRightRealTemp();
        int nozTarget = (int)m_serial->getNozzleRightTargetTemp();
        int bedReal = (int)m_serial->getBedRealTemp();
        int bedTarget = (int)m_serial->getBedTargetTemp();
        QLabel *label = ui->remain;
        label->setText(tr("Extruder: ") + QString().number((int)nozReal) + "/" + QString().number(nozTarget) + "\xe2\x84\x83" + "\n" +
                            tr("Platform: ") + QString().number(bedReal) + "/" + QString().number(bedTarget) + "\xe2\x84\x83");
        ui->remain->setStyleSheet("color: #FFFFFF;font: 23px;font-weight:bold;");
        update();
    } else {
        m_remainSeconds--;
        if (m_remainSeconds == 0) {
            m_timer->stop();
        }
        int min = m_remainSeconds / 60;
        int sec = m_remainSeconds % 60;
        QString secStr = "";
        if (sec < 10) {
            secStr = "0" + QString().number(sec);
        } else {
            secStr = QString().number(sec);
        }
        QLabel *label = ui->remain;
        label->setText(QString().number(min) + " : " + secStr);
        ui->remain->setStyleSheet("color: #FFFFFF;font: 28px;font-weight:bold;");
        update();
    }
}

void Settings::showStepDetail()
{
    if (m_levelChecked && m_vitrationChecked) {
        ui->framePrePrint->move(0, 160);
        ui->step4->setVisible(true);
        ui->step4_tip->setVisible(true);
        ui->line->setGeometry(QRect(77, 20, 540, 1));
    } else {
        ui->framePrePrint->move(80, 160);
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        ui->line->setGeometry(QRect(77, 20, 360, 1));
    }
}

bool Settings::checkAllowOperation()
{
    if (Print::instPrint != NULL) {
        QString msg = tr("Printing,operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2);
        AutoCloseDialog::instAutoCloseDialog->show();
        return false;
    }
    return true;
}

void Settings::on_move_y_up_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_yPos + m_moveStep > m_yLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_yPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 Y" + QString().number(m_yPos) + " F2000", true, API_0, false, false);
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
}

void Settings::on_move_y_down_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_yPos - m_moveStep < -m_yLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_yPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 Y" + QString().number(m_yPos) + " F2000", true, API_0, false, false);
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
}

void Settings::on_move_x_left_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_xPos - m_moveStep < -m_xLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_xPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 X" + QString().number(m_xPos) + " F2000", true, API_0, false, false);
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
}

void Settings::on_move_x_right_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_xPos + m_moveStep > m_xLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_xPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 X" + QString().number(m_xPos) + " F2000", true, API_0, false, false);
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
}

void Settings::on_move_z_up_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_zPos - m_moveStep < -0.5f) {
        showMoveBoundaryWarning();
        return;
    }
    m_zPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_zPos) + " F800", true, API_0, false, false);
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

void Settings::on_move_z_down_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_zPos + m_moveStep > 220.0f) {
        showMoveBoundaryWarning();
        return;
    }
    m_zPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_zPos) + " F800", true, API_0, false, false);
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

void Settings::on_xyzMutex_clicked()
{
    if (!checkAllowOperation()) {
        return;
    }
    m_serial->sendGcodeCmd("M18", true, API_0, false, false);
}

void Settings::doZCalibrationShowUI()
{
    m_serial->sendGcodeCmd("G1 Z50 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-20 Y111 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    QTimer::singleShot(200, this, SLOT(preAutoCalibration()));
}

void Settings::preAutoCalibration()
{
    m_row = 0;
    m_col = 0;
    for (int i = 0; i < 25; ++i) {
        *reinterpret_cast<int *>(&m_mesh[i][0]) = 0;
        *reinterpret_cast<int *>(&m_mesh[i][1]) = 0;
        *reinterpret_cast<int *>(&m_mesh[i][2]) = 0;
        m_meshLabels[i]->setText(QString("0.00"));
    }
    m_calibrating = true;
    ui->remain->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}

void Settings::saveCfg()
{
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, API_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, API_1, false, false);
    m_serial->setSaveConfig(false);
    sync();
    sig_saveCfg();
}

void *pthreadSaveCfg(void *arg) {
    static_cast<Settings *>(arg)->saveCfg();
    return 0;
}

void Settings::doSaveCfg()
{
    m_serial->setSaveConfig(false);
    if (MainWindow::instMainWindow->getOpenLed()) {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, API_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, API_0, false, false);
    }
    if (m_pidChecked) {
        ui->doWidget->hide();
        ui->comWidget->show();
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->stepTip->setText(tr("Completed") + " !");
    }
    setCalibratonButtonEnable(true, false);
    m_timer->stop();
    m_remainSeconds = 0;
    m_calibrating = false;
    ui->remain->hide();
}

void Settings::on_zAutoStop_clicked()
{
    setCalibratonButtonEnable(true, false);
    initSettingCalibrationWidget();
}

void Settings::doAutoCalibration()
{
    QString msg = "";
    if (!m_serial->checkLevelPinStatus()) {
        msg = tr("Level probe can not clear.\nPlease check the level probe.");
        if (ConfirmDialog::instConfirmDialog != 0) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
        m_serial->sendGcodeCmd("G1 Z150 F6000", true, API_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_0, false, false);
        ui->readyWidget->setVisible(true);
        ui->calibrateWidget->setVisible(false);
        ui->errorWidget->setVisible(false);
        m_timer->stop();
        m_remainSeconds = 0;
        m_calibrating = false;
        ui->remain->setVisible(false);
        setCalibratonButtonEnable(true, false);
        return;
    }

    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadSettingsCalibration, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

void Settings::on_zAutoAgain_clicked()
{
    setCalibratonButtonEnable(false, true);
    QTimer::singleShot(10, this, "1on_start_clicked()");
}

void Settings::preTestShaper()
{
    if (!m_levelChecked && m_vitrationChecked) {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    }
    ui->remain->setVisible(true);
    QTimer::singleShot(50, this, SLOT(startTestShaper()));
}

void Settings::doRecommendX()
{
}

void Settings::doRecommendY()
{
}

void Settings::doStartShaper()
{
    m_serial->cmdShaperCalibration();
    sig_shapeComplete();
}

void *pthreadShaperXY(void *arg) {
    static_cast<Settings *>(arg)->doStartShaper();
    return 0;
}

void Settings::on_internal_clicked()
{
    if (getConfigFile()->configFile()->getInternalFilter()) {
        m_serial->closeLoopFan();
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setInternalFilter(false);
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setInternalFilter(true);
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->openInternalLoopFan();
    }
}

void Settings::on_external_clicked()
{
    if (getConfigFile()->configFile()->getExternalFilter()) {
        m_serial->closeLoopFan();
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setExternalFilter(false);
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setExternalFilter(true);
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setInternalFilter(false);
        m_serial->openExternalLoopFan();
    }
}

void Settings::on_btnBoxLevel_clicked()
{
    if (m_levelChecked) {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = false;
    } else {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

void Settings::on_btnBoxVitration_clicked()
{
    if (m_vitrationChecked) {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = false;
    } else {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

void Settings::on_btnBoxPid_clicked()
{
    if (m_pidChecked) {
        ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_pidChecked = false;
    } else {
        ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_pidChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

void Settings::on_boxPid_clicked()
{
    on_btnBoxPid_clicked();
}

void Settings::on_boxVitration_clicked()
{
    on_btnBoxVitration_clicked();
}

void Settings::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

void Settings::appDoCircleFanControl(std::string a, std::string b)
{
    (void)a;
    (void)b;
    if (getConfigFile()->configFile()->getInternalFilter()) {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getExternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (!getConfigFile()->configFile()->getExternalFilter() &&
        !getConfigFile()->configFile()->getInternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

void Settings::closeAllWidget()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (FlashConfig::instFlashConfig) { FlashConfig::instFlashConfig->close(); FlashConfig::instFlashConfig = 0; }
    if (PolarConfig::instPolarConfig) { PolarConfig::instPolarConfig->close(); PolarConfig::instPolarConfig = 0; }
    if (ShowCameraPicture::instShowCameraPicture) { ShowCameraPicture::instShowCameraPicture->close(); ShowCameraPicture::instShowCameraPicture = 0; }
}

void Settings::on_move_test_clicked()
{
    m_serial->sendGcodeCmd("G1 X50 Y50 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    QString cmd = "";
    float pos = 50.0f;
    for (int i = 0; i < 80; ++i) {
        cmd = "G1 X" + QString().number(pos) + " Y" + QString().number(pos) + " F600";
        m_serial->sendGcodeCmd(cmd, true, API_0, false, false);
        m_serial->sendGcodeCmd("", true, API_3, false, false);
        pos -= 0.025;
    }
}

void Settings::doAutoCalibrationMesh()
{
    m_hasZ = false;
    m_singleZ = true;
    m_zVal = 0.0f;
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
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true, API_0, false, false);
    if (ret.contains("No trigger") || ret.contains("Probe triggered prior to movement") || ret.contains("!!")) {
        sig_doAutoCalibrationMesh(ret);
        return;
    }
    do {
        sleep(1);
    } while (!m_hasZ);
    m_hasZ = false;
    m_singleZ = false;
    qDebug() << "doAutoCalibrationMesh" << "probe calibrate z: " << m_zVal;
    m_serial->sendGcodeCmd("ABORT", true, API_0, false, false);
    m_serial->sendGcodeCmd("M106 P0 S255", true, API_0, false, false);
    m_serial->sendGcodeCmd("G92 E0", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 F3000", true, API_0, false, false);
    float z = m_zVal + 0.15;
    m_serial->sendGcodeCmd("G1 X-10 Y111 Z" + QString().number(z) + " F3000", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y110 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y110 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X0 Y109 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X20 Y109 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 X-10 Y108 F1200", true, API_0, false, false);
    float z2 = z - 0.1;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(z2) + " F3000", true, API_0, false, false);
    m_serial->setRightNozzleTemp(120);
    sleep(2);
    while (!m_serial->waitArriveTemperature(false, true, false)) {
        sleep(1);
    }
    sleep(1);
    m_field1ec = m_remainSeconds;
    m_serial->sendGcodeCmd("G1 X-20 Y107 F1200", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 Z5 F6000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    m_serial->checkLevelPinStatus();
    sleep(1);
    m_calibrating = false;
    ret = m_serial->cmdBedCalibration();
    sig_doAutoCalibrationMesh(ret);
}

void *pthreadSettingsCalibration(void *arg) {
    static_cast<Settings *>(arg)->doAutoCalibrationMesh();
    return 0;
}

void Settings::completePidCalibrate()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    QTimer::singleShot(500, this, SLOT(startSavePrinter()));
}

void Settings::doStartPidCalibrate()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_serial->cmdPidCalibration();
    sig_PidComplete();
}

void *pthreadPidCalibrate(void *arg) {
    static_cast<Settings *>(arg)->doStartPidCalibrate();
    return 0;
}

Settings::~Settings()
{
    qCritical() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_cameraWidgetInited = false;
    if (!Print::instPrint) {
        m_serial->setNozzleHeat(0);
        m_serial->setPlatformHeat(0);
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    instSettings = 0;
    delete ui;
}

void Settings::homeFirst()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_0, false, false);
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    if (m_levelChecked) {
        m_hasZ = false;
        m_singleZ = false;
        m_calibrating = true;
        QTimer::singleShot(100, this, SLOT(doZCalibrationShowUI()));
    } else if (m_vitrationChecked) {
        m_calibrating = false;
        if (!m_timer->isActive()) {
            m_timer->start(1000);
        }
        QTimer::singleShot(100, this, SLOT(preTestShaper()));
    }
}

void Settings::startSavePrinter()
{
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadSaveCfg, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}


void Settings::on_move_home_clicked()
{
    if (!checkAllowOperation())
        return;
    MainWindow::instMainWindow->setMoveMode(MOVE_MODE_HOME);
    MainWindow::instMainWindow->setMainMachineStatus(MACHINE_STATUS_1);
    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Homing, please wait."), 0);
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();

    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadGoHome, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

void Settings::startTestShaper()
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadShaperXY, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/settings.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

void Settings::doPidCalibrate()
{
    m_timer->stop();
    m_remainSeconds = 0;
    m_calibrating = false;
    ui->remain->setVisible(false);
    ui->calibrateWidget->setVisible(false);
    ui->errorWidget->setVisible(false);
    ui->pidWidget->setVisible(true);
    ui->doWidget->setVisible(true);
    ui->comWidget->setVisible(false);

    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, pthreadPidCalibrate, this) != 0) {
        qCritical() << "../source/UI/settings.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/settings.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

void Settings::on_start_clicked()
{
    if (!checkAllowOperation())
        return;
    setCalibratonButtonEnable(false, true);
    showStepDetail();
    ui->readyWidget->setVisible(false);
    ui->calibrateWidget->setVisible(true);
    ui->errorWidget->setVisible(false);
    ui->step1->setStyleSheet("background-image: url(:/res/icon/home/step1.png);");
    ui->step2->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->step2_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step3_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->remain->setVisible(false);
    ui->remain->setText("");
    m_calibrating = false;
    m_field1ec = 0;
    if (m_levelChecked && m_vitrationChecked) {
        ui->step1_tip->setText(tr("Homing"));
        ui->step2_tip->setText(tr("Leveling"));
        ui->step3_tip->setText(tr("Vibration"));
        ui->step4_tip->setText(tr("Completed"));
        ui->step4->setVisible(true);
        ui->step4_tip->setVisible(true);
        ui->dataWidget->setVisible(false);
        m_remainSeconds = 490;
        ui->remain->setText("");
        QTimer::singleShot(100, this, SLOT(homeFirst()));
    } else if (m_levelChecked) {
        ui->step1_tip->setText(tr("Homing"));
        ui->step2_tip->setText(tr("Leveling"));
        ui->step3_tip->setText(tr("Completed "));
        ui->step4_tip->setText(tr("Completed"));
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        ui->dataWidget->setVisible(false);
        m_remainSeconds = 140;
        ui->remain->setText("");
        QTimer::singleShot(100, this, SLOT(homeFirst()));
    } else if (m_vitrationChecked) {
        ui->step1_tip->setText(tr("Homing"));
        ui->step2_tip->setText(tr("Vibration"));
        ui->step3_tip->setText(tr("Completed "));
        ui->step4_tip->setText(tr("Completed"));
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        m_remainSeconds = 390;
        ui->remain->setText("6 : 30");
        QTimer::singleShot(100, this, SLOT(homeFirst()));
    } else if (m_pidChecked) {
        doPidCalibrate();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007f508
// SYMBOL: _ZN8Settings16appDoCalibrationESsSs
void Settings::appDoCalibration(std::string level, std::string vibration)
{
    qDebug() << __func__ << "level: " << QString().fromStdString(level)
             << "vibration: " << QString().fromStdString(vibration);
    ui->tabWidget->setCurrentIndex(3);
    initSettingCalibrationWidget();
    if (level == "open") {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = true;
    } else {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = false;
    }
    if (vibration == "open") {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = true;
    } else {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = false;
    }
    closeAllWidget();
    on_start_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007f94c
// SYMBOL: _ZN8Settings26slot_doAutoCalibrationMeshE7QString
void Settings::slot_doAutoCalibrationMesh(QString msg)
{
    QString tip;
    bool isErr = true;
    m_hasZ = false;
    m_singleZ = false;
    m_serial->setPlatformHeat(0);
    m_serial->setRightNozzleTemp(0);
    m_serial->sendGcodeCmd("G1 Z100 F3000", true, API_0, false, false);

    if (msg.contains("No trigger")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else if (msg.contains("Probe triggered prior to movement")) {
        tip = tr("Probe triggered prior to movement.\nplease check level sensor.");
    } else if (msg.contains("Endstop x still triggered")) {
        tip = tr("Endstop x still triggered after retract.");
    } else if (msg.contains("Endstop y still triggered")) {
        tip = tr("Endstop y still triggered after retract.");
    } else if (msg.contains("Endstop z still triggered")) {
        tip = tr("Endstop z still triggered after retract.");
    } else if (msg.contains("!!")) {
        tip = tr("No trigger on probe.\nplease check level sensor.");
    } else {
        isErr = false;
    }
    if (isErr) {
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tip);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(tip), ConfirmDialog::tr("Ok"), NULL);
        }
        ConfirmDialog::instConfirmDialog->show();
        repaint();
        QCoreApplication::processEvents();
        m_serial->sendGcodeCmd("G1 Z100 F6000", true, API_0, false, false);
        m_serial->sendGcodeCmd("M400", true, API_0, false, false);
        ui->readyWidget->setVisible(false);
        ui->calibrateWidget->setVisible(false);
        ui->errorWidget->setVisible(true);
        setCalibratonButtonEnable(true, false);
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        m_timer->stop();
        m_remainSeconds = 0;
        ui->remain->setVisible(false);
        return;
    }
    float arr[25] = {0};
    for (int i = 0; i < 25; ++i) {
        arr[i] = (m_mesh[i][0] + m_mesh[i][1] + m_mesh[i][2]) / 3.0f;
        qDebug() << __func__ << "value: " << arr[i];
    }
    for (int i = 0; i < 25; ++i) {
        for (int j = 0; j < 24 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                float tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
    if (arr[0] > 4.0f || arr[24] - arr[0] > 4.0f) {
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_0, false, false);
        m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_0, false, false);
        ui->readyWidget->setVisible(false);
        ui->calibrateWidget->setVisible(false);
        ui->errorWidget->setVisible(true);
        setCalibratonButtonEnable(true, false);
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        m_timer->stop();
        m_remainSeconds = 0;
        ui->remain->setVisible(false);
        m_calibrating = false;
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
        float centerZ = (m_mesh[12][0] + m_mesh[12][1] + m_mesh[12][2]) / 3.0f;
        getConfigFile()->configFile()->setLevelPrintPointZ(centerZ);
        getConfigFile()->configFile()->setCheckZFrist(false);
        m_serial->sendGcodeCmd("BED_MESH_PROFILE SAVE=MESH_DATA", true, API_0, false, false);
        m_serial->sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_0, false, false);
        if (m_vitrationChecked) {
            QTimer::singleShot(100, this, SLOT(preTestShaper()));
        } else if (m_pidChecked) {
            doPidCalibrate();
        } else {
            QTimer::singleShot(500, this, SLOT(startSavePrinter()));
        }
    }
}

void Settings::completeTestShaper()
{
    if (m_levelChecked && m_vitrationChecked) {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    } else {
        ui->step1->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step2->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
        ui->step3->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
        ui->step4->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
        ui->step1_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step2_tip->setStyleSheet("font:20px;border:0px;color:#00CD6D");
        ui->step3_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
        ui->step4_tip->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    }
    if (m_pidChecked) {
        doPidCalibrate();
    } else {
        QTimer::singleShot(500, this, SLOT(startSavePrinter()));
    }
}

Settings::Settings(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui_Settings)
{
    qCritical() << "../source/UI/settings.cpp" << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);
    instSettings = this;
    m_moveStep = 10;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");

    ui->network_eth_icon->setVisible(false);
    ui->network_host_icon->setVisible(false);
    ui->network_static_icon->setVisible(false);
    ui->network_wifi_icon->setVisible(false);
    ui->network_mode_icon->setVisible(false);
    ui->boxFlashCloud->setVisible(false);
    ui->boxPrinterOs->setVisible(false);
    ui->pictureIcon->setVisible(false);
    ui->videoIcon->setVisible(false);

    m_calibrating = false;
    m_cameraWidgetInited = false;
    m_isCameraInit = false;
    m_cameraOpenRequested = false;
    m_hasZ = false;
    m_singleZ = false;
    ui->move_test->setVisible(false);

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
    m_zVal = 0.0f;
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

    m_xPos = 0.0f;
    m_yPos = 0.0f;
    m_zPos = 0.0f;
    m_xLimit = 110.0f;
    m_yLimit = 110.0f;
    m_field1ec = 0;
    m_remainSeconds = 0;

    ui->xAxis->setText("0.0");
    ui->yAxis->setText("0.0");
    ui->zAxis->setText("0.0");

    m_row = 0;
    m_serial = SerialObject::getInstance("", 202);
    ui->remain->setVisible(false);
    m_col = 0;
    for (int i = 0; i < 25; ++i) {
        m_mesh[i][0] = 0.0f;
        m_mesh[i][1] = 0.0f;
        m_mesh[i][2] = 0.0f;
    }

    ui->tabWidget->setCurrentIndex(0);
    m_timer = new QTimer();
    m_timer->stop();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doRemainTime()));
    printingManualEnable();
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showBedMeshInfo(QString)));
    connect(MainWindow::instMainWindow, SIGNAL(sigCameraOpFinished(bool,bool)), this, SLOT(doCameraOpFinished(bool,bool)));
    connect(this, SIGNAL(sig_homeFinished()), this, SLOT(doHomeFinished()));
    connect(this, SIGNAL(sig_doAutoCalibrationMesh(QString)), this, SLOT(slot_doAutoCalibrationMesh(QString)));
    connect(this, SIGNAL(setMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)), MainWindow::instMainWindow, SLOT(doSetMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)));
    connect(this, SIGNAL(sig_recommendX()), this, SLOT(doRecommendX()));
    connect(this, SIGNAL(sig_recommendY()), this, SLOT(doRecommendY()));
    connect(this, SIGNAL(sig_shapeComplete()), this, SLOT(completeTestShaper()));
    connect(this, SIGNAL(sig_PidComplete()), this, SLOT(completePidCalibrate()));
    connect(this, SIGNAL(sig_saveCfg()), this, SLOT(doSaveCfg()));

    ui->dataWidget->setVisible(false);
    ui->hideCamera->setVisible(false);
    ui->hideFilter->setVisible(false);
    ui->btnApp->setVisible(false);
    ui->move_1->setVisible(false);
}

void Settings::showBedMeshInfo(QString info)
{
    qDebug() << "../source/UI/settings.cpp" << __func__ << "bedInfo: " << info;
    if (info.contains("z=")) {
        float z = info.section(QRegExp("[=/]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
        if (m_singleZ) {
            m_zVal = z;
            m_hasZ = true;
        } else {
            if (m_row >= 25) {
                return;
            }
            m_mesh[m_row][m_col] = z;
            m_meshLabels[m_row]->setText(QString().number(z, 'f', 2));
            m_col++;
            if (m_col >= 3) {
                m_col = 0;
                m_row++;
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
    if (info.contains("B:") && info.contains("T0:") && info.contains("V:")) {
        int start = info.indexOf("T0");
        int end = info.indexOf("V:");
        info = info.mid(start + 3, end - start - 3).trimmed();
        int slash = info.indexOf("/");
        int temp = info.mid(0, slash).trimmed().toFloat();
        int target = info.mid(slash + 1, info.length() - slash).trimmed().toFloat();
        QString str = QString().number(temp) + "/" + QString().number(target) + " \xe2\x84\x83";
        ui->tempTip->setText(str);
    }
}
