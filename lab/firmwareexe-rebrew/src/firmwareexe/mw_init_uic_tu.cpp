#include <QtCore/QMetaObject>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QFont>
#include <QtGui/QFrame>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QMainWindow>
#include <QtGui/QPalette>
#include <QtGui/QProgressBar>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaType>
#include <QtGui/QLayout>
#include <QtGui/QMainWindow>

static const char *__attribute__((used)) mainWindowLogAnchor() { return __func__; }

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
    static bool mkdir(const std::string &path);
};
}

class Config {
public:
    bool getWifiHotspotStatus();
    bool getWifiStationStatus();
    bool getEthernetStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
bool ethInsertStatus();

namespace WIFINAMESPACE {
class Wifi : public QObject {
    char reserved[0x48 - sizeof(QObject)];

public:
    Wifi(const std::string &, const std::string &, QObject *);
    void wifiApStart();
    void wifiStaStart();
    void wifiAutoConnect();
    QString getCurConnect();
    void startWifiNoNetMonitor();
};
}

class UpdateManager : public QObject {
    char reserved[0xe4 - sizeof(QObject)];

public:
    UpdateManager();
};

enum dev_action_t { DEV_ADD, DEV_REMOVE };
enum Filament_Type { Filament_Type_0 };
enum ExtruderType { ExtruderType_Default };
enum Icon_Type { Icon_Type_0 };
enum Move_Mode { Move_Mode_Default };
enum NetworkType { NetworkType_Default, NetworkType_Station, NetworkType_Ethernet, NetworkType_Hotspot };

class Ui_MainWindow {
public:
    QWidget *centralWidget; // +0x0
    QWidget *guiderWidget; // +0x4
    QToolButton *Next; // +0x8
    QWidget *languageWidget; // +0xc
    QToolButton *btnChinese; // +0x10
    QToolButton *btnEnglish; // +0x14
    QToolButton *btnJapanese; // +0x18
    QToolButton *btnGerman; // +0x1c
    QToolButton *btnFrence; // +0x20
    QToolButton *btnSpanish; // +0x24
    QToolButton *btnKorean; // +0x28
    QToolButton *btnItaliano; // +0x2c
    QToolButton *btnPortuguese; // +0x30
    QToolButton *btnTurkish; // +0x34
    QToolButton *btnRussian; // +0x38
    QToolButton *btnChineseTra; // +0x3c
    QToolButton *btnPolish; // +0x40
    QPushButton *drop; // +0x44
    QLabel *selectLan; // +0x48
    QWidget *mainWidget; // +0x4c
    QWidget *gridLayoutWidget; // +0x50
    QGridLayout *gridLayout; // +0x54
    QWidget *widgetbar; // +0x58
    QLabel *printerName; // +0x5c
    QToolButton *top_wifi; // +0x60
    QToolButton *top_bed; // +0x64
    QToolButton *top_R; // +0x68
    QToolButton *top_usb; // +0x6c
    QToolButton *top_cloud; // +0x70
    QToolButton *top_camera; // +0x74
    QToolButton *paValue; // +0x78
    QPushButton *pushButton; // +0x7c
    QPushButton *memInfo; // +0x80
    QWidget *widgetBtn; // +0x84
    QToolButton *home; // +0x88
    QToolButton *settings; // +0x8c
    QToolButton *filament; // +0x90
    QToolButton *calibration; // +0x94
    QToolButton *build; // +0x98
    QToolButton *info; // +0x9c

    void setupUi(QMainWindow *MainWindow);
    void retranslateUi(QMainWindow *MainWindow);
};

struct CameraRun {
    uint8_t reserved[8];
    bool m_isCameraOpen;
};

class PrinterStatusManager {
public:
    int value;
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    void initMainWindow();
    void setMainNetworkIp(std::string ip);

    uint8_t reserved14[0x90 - 0x14];
    Move_Mode m_moveMode;
    uint8_t reserved94[0xac - 0x94];
    pthread_mutex_t m_pmtx_ac;
    uint8_t reservedc4[0xfc - 0xc4];
    uint8_t pad_fc[4];
    uint8_t reserved100[0x174 - 0x100];
    pthread_mutex_t m_camMutex;
    uint8_t reserved18c[4];
    int m_field190;
    bool m_field194;
    uint8_t reserved195[3];
    Ui_MainWindow *ui;
    uint8_t reserved19c[0x1a8 - 0x19c];
    bool m_printStatus;
    bool m_b_1a9;
    uint8_t reserved1aa[0x1b0 - 0x1aa];
    WIFINAMESPACE::Wifi *m_wifi;
    NetworkType m_networkType;
    int m_printBuildTime;
    int m_printTimeUsed;
    bool m_field1c0;
    uint8_t reserved1c1[3];
    float m_field1c4;
    bool m_field1c8;
    uint8_t reserved1c9[0x1d4 - 0x1c9];
    PrinterStatusManager m_printerStatusManager;
    QString m_networkIp;
    uint8_t reserved1dc[4];
    int m_wifiFailCount;
    uint8_t reserved1e4[4];
    QString m_wifiSsid;
    uint8_t reserved1ec[0x200 - 0x1ec];
    CameraRun m_cameraRun;
    uint8_t reserved209[3];
    pthread_mutex_t m_netMutex;
    pthread_mutex_t m_ipMutex;
    pthread_mutex_t m_psMutex;
    pthread_mutex_t m_extMutex;
    pthread_mutex_t m_pageMutex;
    ExtruderType m_extruderType;
    pthread_mutex_t m_homeMutex;
    pthread_mutex_t m_ledMutex;
    bool m_openLed;
    uint8_t reserved2b9[0x2c0 - 0x2b9];
    QWidget *m_barLabels[4];
    uint8_t reserved2d0[0x2e4 - 0x2d0];
    UpdateManager *m_updateManager;
};

// Draft for 0x00050788. Startup field scheduling differs from stock.
void MainWindow::initMainWindow()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    ui->gridLayout->setGeometry(QRect(110, 70, 910, 530));
    ui->calibration->setVisible(false);
    ui->info->setVisible(true);
    system("rm /data/camera/jpeg/*.jpg");

    m_field194 = false;
    m_printStatus = false;
    instMainWindow = this;
    m_networkIp = "";
    m_wifiFailCount = 0;
    auto *bar0 = ui->top_wifi;
    auto *bar1 = ui->top_usb;
    auto *bar2 = ui->top_cloud;
    auto *bar3 = ui->top_camera;
    m_barLabels[0] = bar0;
    m_b_1a9 = false;
    m_openLed = false;
    m_cameraRun.m_isCameraOpen = false;
    m_field1c0 = false;
    m_printBuildTime = 0;
    m_printTimeUsed = 0;
    m_field1c8 = false;
    m_moveMode = Move_Mode_Default;
    m_field190 = 0;
    m_networkType = NetworkType_Default;
    m_printerStatusManager = PrinterStatusManager{};
    m_extruderType = ExtruderType_Default;
    m_barLabels[2] = bar1;
    m_barLabels[3] = bar3;
    pad_fc[0] = 0;
    pad_fc[1] = 0;
    m_barLabels[1] = bar2;
    m_field1c4 = 0;
    m_wifiSsid = "";
    ui->top_wifi->setVisible(false);
    ui->top_cloud->setVisible(false);
    ui->top_usb->setVisible(false);
    ui->top_camera->setVisible(false);

    if (!ffsdk::FileManager::exists(QString("/data/camera").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/uploadThumbnail").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/uploadThumbnail").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/jpeg").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/jpeg").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/jpeg-video").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/jpeg-video").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/video").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/video").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/camera/cloud").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/camera/cloud").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/model").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/model").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/temp").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/temp").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/thum").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/thum").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/usb").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/usb").toStdString());
        sync();
    }
    if (!ffsdk::FileManager::exists(QString("/data/3mf/usb/thum").toStdString())) {
        ffsdk::FileManager::mkdir(QString("/data/3mf/usb/thum").toStdString());
        sync();
    }

    m_updateManager = new UpdateManager;
    connect(m_updateManager, SIGNAL(sig_findNewVersion()), this, SLOT(findTheLatestFirmware()));
    pthread_mutex_init(&m_homeMutex, nullptr);
    pthread_mutex_init(&m_netMutex, nullptr);
    pthread_mutex_init(&m_ipMutex, nullptr);
    pthread_mutex_init(&m_psMutex, nullptr);
    pthread_mutex_init(&m_extMutex, nullptr);
    pthread_mutex_init(&m_pageMutex, nullptr);
    pthread_mutex_init(&m_ledMutex, nullptr);
    pthread_mutex_init(&m_pmtx_ac, nullptr);
    pthread_mutex_init(&m_camMutex, nullptr);
    qRegisterMetaType<dev_action_t>("dev_action_t");
    qRegisterMetaType<Filament_Type>("Filament_Type");
    qRegisterMetaType<ExtruderType>("ExtruderType");
    qRegisterMetaType<Icon_Type>("Icon_Type");
    qRegisterMetaType<std::string>("std::string");

    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_wifi = new WIFINAMESPACE::Wifi{"/sbin/iwlist", "wlan0", nullptr};
    connect(m_wifi, SIGNAL(evt_wificonnect_success(QString)), this, SLOT(checkWifiSuccess(QString)));
    connect(m_wifi, SIGNAL(evt_wificonnect_failed(QString)), this, SLOT(connectWifiFailed(QString)));
    connect(m_wifi, SIGNAL(evt_wifidisconnect(QString)), this, SLOT(connectWifiDisconnect(QString)));
    connect(m_wifi, SIGNAL(sigWifiNoNet(bool)), this, SLOT(slotWifiNoNet(bool)));
    connect(this, SIGNAL(sig_showHome()), this, SLOT(doShowHome()));
    connect(this, SIGNAL(emitEndUncompress(QString,bool,bool,bool)),
            this, SLOT(slotEndUncompress(QString,bool,bool,bool)));
    connect(this, SIGNAL(emitUncompressFinishedPrint(QString,bool,bool,int)),
            this, SLOT(uncompressFinishedPrint(QString,bool,bool,int)));

    if (getConfigFile()->configFile()->getWifiHotspotStatus()) {
        m_wifi->wifiApStart();
        m_networkType = NetworkType_Hotspot;
        m_networkIp = "192.168.0.240";
        setMainNetworkIp(m_networkIp.toStdString());
    } else if (getConfigFile()->configFile()->getWifiStationStatus()) {
        m_wifi->wifiStaStart();
        m_wifi->wifiAutoConnect();
        const QString connection = m_wifi->getCurConnect().trimmed();
        m_wifiSsid = connection;
        m_networkType = NetworkType_Station;
        m_wifiFailCount = 0;
        qCritical() << "../source/mainWindow.cpp" << __func__ << "start WIFI";
    } else if (getConfigFile()->configFile()->getEthernetStatus()) {
        system("ifconfig eth0 up");
        sleep(1);
        if (ethInsertStatus())
            pad_fc[0] = 1;
        m_networkType = NetworkType_Ethernet;
        qCritical() << "../source/mainWindow.cpp" << __func__ << "start ethetnet";
    } else {
        m_networkType = NetworkType_Default;
    }
    if (m_wifi)
        m_wifi->startWifiNoNetMonitor();
}


void Ui_MainWindow::retranslateUi(QMainWindow *MainWindow) {
    MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", 0, QApplication::UnicodeUTF8));
    Next->setText(QApplication::translate("MainWindow", "Next", 0, QApplication::UnicodeUTF8));
    btnChinese->setText(QApplication::translate("MainWindow", "\344\270\255\346\226\207", 0, QApplication::UnicodeUTF8));
    btnEnglish->setText(QApplication::translate("MainWindow", "English", 0, QApplication::UnicodeUTF8));
    btnJapanese->setText(QApplication::translate("MainWindow", "\346\227\245\346\234\254\350\252\236", 0, QApplication::UnicodeUTF8));
    btnGerman->setText(QApplication::translate("MainWindow", "Deutsch", 0, QApplication::UnicodeUTF8));
    btnFrence->setText(QApplication::translate("MainWindow", "Fran\303\247ais", 0, QApplication::UnicodeUTF8));
    btnSpanish->setText(QApplication::translate("MainWindow", "Espa\303\261ol", 0, QApplication::UnicodeUTF8));
    btnKorean->setText(QApplication::translate("MainWindow", "\355\225\234\352\265\255\354\235\270", 0, QApplication::UnicodeUTF8));
    btnItaliano->setText(QApplication::translate("MainWindow", "Italiano", 0, QApplication::UnicodeUTF8));
    btnPortuguese->setText(QApplication::translate("MainWindow", "Portuguese", 0, QApplication::UnicodeUTF8));
    btnTurkish->setText(QApplication::translate("MainWindow", "Turkish", 0, QApplication::UnicodeUTF8));
    btnRussian->setText(QApplication::translate("MainWindow", "Russian", 0, QApplication::UnicodeUTF8));
    btnChineseTra->setText(QApplication::translate("MainWindow", "\347\271\201\344\275\223\344\270\255\346\226\207", 0, QApplication::UnicodeUTF8));
    btnPolish->setText(QApplication::translate("MainWindow", "Polski", 0, QApplication::UnicodeUTF8));
    drop->setText(QApplication::translate("MainWindow", "Skip", 0, QApplication::UnicodeUTF8));
    selectLan->setText(QApplication::translate("MainWindow", "Select the language", 0, QApplication::UnicodeUTF8));
    printerName->setText(QApplication::translate("MainWindow", "FlashForge", 0, QApplication::UnicodeUTF8));
    top_wifi->setText(QString());
    top_bed->setText(QString());
    top_R->setText(QString());
    top_usb->setText(QString());
    top_cloud->setText(QString());
    top_camera->setText(QString());
    paValue->setText(QApplication::translate("MainWindow", "PA:0.000 ST:0.000", 0, QApplication::UnicodeUTF8));
    pushButton->setText(QApplication::translate("MainWindow", "0", 0, QApplication::UnicodeUTF8));
    memInfo->setText(QApplication::translate("MainWindow", "0", 0, QApplication::UnicodeUTF8));
    home->setText(QString());
    settings->setText(QString());
    filament->setText(QString());
    calibration->setText(QString());
    build->setText(QString());
    info->setText(QString());
}

// COPY-ADDR: FIRMWAREEXE 0x0005e304
// COPY-SYM: _ZN13Ui_MainWindow7setupUiEP11QMainWindow
void Ui_MainWindow::setupUi(QMainWindow *MainWindow) {
    if (MainWindow->objectName().isEmpty())
        MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
    MainWindow->resize(800, 960);
    MainWindow->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    centralWidget = new QWidget(MainWindow);
    centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
    centralWidget->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    guiderWidget = new QWidget(centralWidget);
    guiderWidget->setObjectName(QString::fromUtf8("guiderWidget"));
    guiderWidget->setGeometry(QRect(0, 480, 800, 480));
    Next = new QToolButton(guiderWidget);
    Next->setObjectName(QString::fromUtf8("Next"));
    Next->setGeometry(QRect(580, 410, 180, 50));
    Next->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#FFFFFF;\nfont:22px;\nbackground-color:#3993FA;\nborder-radius:10px;\nborder:0px;\n}"));
    Next->setToolButtonStyle(Qt::ToolButtonIconOnly);
    languageWidget = new QWidget(guiderWidget);
    languageWidget->setObjectName(QString::fromUtf8("languageWidget"));
    languageWidget->setGeometry(QRect(90, 80, 600, 380));
    languageWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    btnChinese = new QToolButton(languageWidget);
    btnChinese->setObjectName(QString::fromUtf8("btnChinese"));
    btnChinese->setGeometry(QRect(30, 15, 160, 60));
    btnChinese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnChinese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnEnglish = new QToolButton(languageWidget);
    btnEnglish->setObjectName(QString::fromUtf8("btnEnglish"));
    btnEnglish->setGeometry(QRect(220, 15, 160, 60));
    btnEnglish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnEnglish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnJapanese = new QToolButton(languageWidget);
    btnJapanese->setObjectName(QString::fromUtf8("btnJapanese"));
    btnJapanese->setGeometry(QRect(410, 15, 160, 60));
    btnJapanese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnJapanese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnGerman = new QToolButton(languageWidget);
    btnGerman->setObjectName(QString::fromUtf8("btnGerman"));
    btnGerman->setGeometry(QRect(30, 90, 160, 60));
    btnGerman->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnGerman->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnFrence = new QToolButton(languageWidget);
    btnFrence->setObjectName(QString::fromUtf8("btnFrence"));
    btnFrence->setGeometry(QRect(220, 90, 160, 60));
    btnFrence->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnFrence->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnSpanish = new QToolButton(languageWidget);
    btnSpanish->setObjectName(QString::fromUtf8("btnSpanish"));
    btnSpanish->setGeometry(QRect(410, 90, 160, 60));
    btnSpanish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnSpanish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnKorean = new QToolButton(languageWidget);
    btnKorean->setObjectName(QString::fromUtf8("btnKorean"));
    btnKorean->setGeometry(QRect(30, 165, 160, 60));
    btnKorean->setLayoutDirection(Qt::LeftToRight);
    btnKorean->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnKorean->setIconSize(QSize(60, 52));
    btnKorean->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnItaliano = new QToolButton(languageWidget);
    btnItaliano->setObjectName(QString::fromUtf8("btnItaliano"));
    btnItaliano->setGeometry(QRect(220, 165, 160, 60));
    btnItaliano->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnItaliano->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPortuguese = new QToolButton(languageWidget);
    btnPortuguese->setObjectName(QString::fromUtf8("btnPortuguese"));
    btnPortuguese->setGeometry(QRect(410, 165, 160, 60));
    btnPortuguese->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnPortuguese->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnTurkish = new QToolButton(languageWidget);
    btnTurkish->setObjectName(QString::fromUtf8("btnTurkish"));
    btnTurkish->setGeometry(QRect(30, 240, 160, 60));
    btnTurkish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnTurkish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnRussian = new QToolButton(languageWidget);
    btnRussian->setObjectName(QString::fromUtf8("btnRussian"));
    btnRussian->setGeometry(QRect(220, 240, 160, 60));
    btnRussian->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnRussian->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnChineseTra = new QToolButton(languageWidget);
    btnChineseTra->setObjectName(QString::fromUtf8("btnChineseTra"));
    btnChineseTra->setGeometry(QRect(410, 240, 160, 60));
    btnChineseTra->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnChineseTra->setToolButtonStyle(Qt::ToolButtonTextOnly);
    btnPolish = new QToolButton(languageWidget);
    btnPolish->setObjectName(QString::fromUtf8("btnPolish"));
    btnPolish->setGeometry(QRect(30, 315, 160, 60));
    btnPolish->setStyleSheet(QString::fromUtf8("QToolButton{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}\nQToolButton:pressed{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#328DFB;\nborder: 0px;\n}\nQToolButton:released{\nfont:24px;\ncolor:#FFFFFF;\nborder-radius: 10px;\nbackground-color:#4B4B4B;\nborder: 0px;\n}"));
    btnPolish->setToolButtonStyle(Qt::ToolButtonTextOnly);
    drop = new QPushButton(guiderWidget);
    drop->setObjectName(QString::fromUtf8("drop"));
    drop->setGeometry(QRect(570, 20, 201, 50));
    drop->setStyleSheet(QString::fromUtf8("QPushButton{color:#3993FA;\nfont:25px;\nbackground-color:#303030;\nborder-radius:0px;\nborder:0px;\ntext-align:right;\n}\nQPushButton:focus{outline:none;}\n"));
    selectLan = new QLabel(guiderWidget);
    selectLan->setObjectName(QString::fromUtf8("selectLan"));
    selectLan->setGeometry(QRect(20, 20, 501, 51));
    QFont font;
    font.setWeight(50);
    font.setItalic(false);
    selectLan->setFont(font);
    selectLan->setStyleSheet(QString::fromUtf8("font:25px;\nborder:0px;\ncolor:#FFFFFF;"));
    languageWidget->raise();
    drop->raise();
    selectLan->raise();
    Next->raise();
    mainWidget = new QWidget(centralWidget);
    mainWidget->setObjectName(QString::fromUtf8("mainWidget"));
    mainWidget->setGeometry(QRect(0, 0, 800, 480));
    gridLayoutWidget = new QWidget(mainWidget);
    gridLayoutWidget->setObjectName(QString::fromUtf8("gridLayoutWidget"));
    gridLayoutWidget->setGeometry(QRect(82, 52, 711, 421));
    gridLayout = new QGridLayout(gridLayoutWidget);
    gridLayout->setSpacing(6);
    gridLayout->setContentsMargins(11, 11, 11, 11);
    gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
    gridLayout->setContentsMargins(0, 0, 0, 0);
    widgetbar = new QWidget(mainWidget);
    widgetbar->setObjectName(QString::fromUtf8("widgetbar"));
    widgetbar->setGeometry(QRect(0, 0, 800, 50));
    widgetbar->setStyleSheet(QString::fromUtf8("background-color:#303030;"));
    printerName = new QLabel(widgetbar);
    printerName->setObjectName(QString::fromUtf8("printerName"));
    printerName->setGeometry(QRect(9, 0, 211, 50));
    printerName->setStyleSheet(QString::fromUtf8("font:20px;\ncolor: #FFFFFF;"));
    top_wifi = new QToolButton(widgetbar);
    top_wifi->setObjectName(QString::fromUtf8("top_wifi"));
    top_wifi->setGeometry(QRect(632, 0, 50, 50));
    top_wifi->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/main/wifi.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_wifi->setIcon(icon);
    top_wifi->setIconSize(QSize(50, 50));
    top_bed = new QToolButton(widgetbar);
    top_bed->setObjectName(QString::fromUtf8("top_bed"));
    top_bed->setGeometry(QRect(692, 0, 50, 50));
    top_bed->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon1;
    icon1.addFile(QString::fromUtf8(":/res/icon/main/bed_green.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_bed->setIcon(icon1);
    top_bed->setIconSize(QSize(50, 50));
    top_R = new QToolButton(widgetbar);
    top_R->setObjectName(QString::fromUtf8("top_R"));
    top_R->setGeometry(QRect(740, 0, 50, 50));
    top_R->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon2;
    icon2.addFile(QString::fromUtf8(":/res/icon/main/extruder_green.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_R->setIcon(icon2);
    top_R->setIconSize(QSize(50, 50));
    top_usb = new QToolButton(widgetbar);
    top_usb->setObjectName(QString::fromUtf8("top_usb"));
    top_usb->setGeometry(QRect(512, 0, 50, 50));
    top_usb->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon3;
    icon3.addFile(QString::fromUtf8(":/res/icon/main/usb.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_usb->setIcon(icon3);
    top_usb->setIconSize(QSize(50, 50));
    top_cloud = new QToolButton(widgetbar);
    top_cloud->setObjectName(QString::fromUtf8("top_cloud"));
    top_cloud->setGeometry(QRect(572, 0, 50, 50));
    top_cloud->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon4;
    icon4.addFile(QString::fromUtf8(":/res/icon/main/printeros.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_cloud->setIcon(icon4);
    top_cloud->setIconSize(QSize(50, 50));
    top_camera = new QToolButton(widgetbar);
    top_camera->setObjectName(QString::fromUtf8("top_camera"));
    top_camera->setGeometry(QRect(452, 0, 50, 50));
    top_camera->setStyleSheet(QString::fromUtf8("border:none;"));
    QIcon icon5;
    icon5.addFile(QString::fromUtf8(":/res/icon/main/camera.png"), QSize(), QIcon::Normal, QIcon::Off);
    top_camera->setIcon(icon5);
    top_camera->setIconSize(QSize(50, 50));
    paValue = new QToolButton(widgetbar);
    paValue->setObjectName(QString::fromUtf8("paValue"));
    paValue->setGeometry(QRect(220, 0, 201, 50));
    paValue->setStyleSheet(QString::fromUtf8("border:none;\nfont:20px;\ncolor: rgb(239, 41, 41);"));
    paValue->setIconSize(QSize(50, 50));
    pushButton = new QPushButton(widgetbar);
    pushButton->setObjectName(QString::fromUtf8("pushButton"));
    pushButton->setGeometry(QRect(140, 5, 80, 21));
    pushButton->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nborder: 0px;"));
    memInfo = new QPushButton(widgetbar);
    memInfo->setObjectName(QString::fromUtf8("memInfo"));
    memInfo->setGeometry(QRect(140, 27, 80, 21));
    memInfo->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nborder: 0px;"));
    widgetBtn = new QWidget(mainWidget);
    widgetBtn->setObjectName(QString::fromUtf8("widgetBtn"));
    widgetBtn->setGeometry(QRect(0, 50, 80, 421));
    widgetBtn->setStyleSheet(QString::fromUtf8("background-color:#303030"));
    home = new QToolButton(widgetBtn);
    home->setObjectName(QString::fromUtf8("home"));
    home->setEnabled(true);
    home->setGeometry(QRect(0, 0, 80, 84));
    home->setFocusPolicy(Qt::NoFocus);
    home->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/home.png);\n\tborder:0px;\n}"));
    settings = new QToolButton(widgetBtn);
    settings->setObjectName(QString::fromUtf8("settings"));
    settings->setEnabled(true);
    settings->setGeometry(QRect(0, 252, 80, 84));
    settings->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/settings.png);\n\tborder:0px;\n}\n"));
    filament = new QToolButton(widgetBtn);
    filament->setObjectName(QString::fromUtf8("filament"));
    filament->setEnabled(true);
    filament->setGeometry(QRect(0, 168, 80, 84));
    filament->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/filament.png);\n\tborder:0px;\n}"));
    calibration = new QToolButton(widgetBtn);
    calibration->setObjectName(QString::fromUtf8("calibration"));
    calibration->setEnabled(true);
    calibration->setGeometry(QRect(0, 336, 80, 84));
    calibration->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/calibration.png);\n\tborder:0px;\n}"));
    build = new QToolButton(widgetBtn);
    build->setObjectName(QString::fromUtf8("build"));
    build->setEnabled(true);
    build->setGeometry(QRect(0, 84, 80, 84));
    build->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tborder:0px;\n\tbackground-image: url(:/res/icon/home/build.png);\n}"));
    info = new QToolButton(widgetBtn);
    info->setObjectName(QString::fromUtf8("info"));
    info->setEnabled(true);
    info->setGeometry(QRect(0, 336, 80, 84));
    info->setStyleSheet(QString::fromUtf8("QToolButton{\n\tbackground-color:#303030;\n\tbackground-image: url(:/res/icon/home/info.png);\n\tborder:0px;\n}"));
    MainWindow->setCentralWidget(centralWidget);
    retranslateUi(MainWindow);
    QMetaObject::connectSlotsByName(MainWindow);
}
