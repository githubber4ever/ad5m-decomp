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

struct Ui_MainWindow {
    uint8_t reserved00[0x54];
    QLayout *mainLayout;
    uint8_t reserved58[0x08];
    QWidget *topWifi;
    uint8_t reserved64[0x08];
    QWidget *topUsb;
    QWidget *topCloud;
    QWidget *topCamera;
    uint8_t reserved78[0x1c];
    QWidget *calibration;
    uint8_t reserved98[0x04];
    QWidget *info;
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
    ui->mainLayout->setGeometry(QRect(110, 70, 910, 530));
    ui->calibration->setVisible(false);
    ui->info->setVisible(true);
    system("rm /data/camera/jpeg/*.jpg");

    m_field194 = false;
    m_printStatus = false;
    instMainWindow = this;
    m_networkIp = "";
    m_wifiFailCount = 0;
    auto *bar0 = ui->topWifi;
    auto *bar1 = ui->topUsb;
    auto *bar2 = ui->topCloud;
    auto *bar3 = ui->topCamera;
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
    ui->topWifi->setVisible(false);
    ui->topCloud->setVisible(false);
    ui->topUsb->setVisible(false);
    ui->topCamera->setVisible(false);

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
