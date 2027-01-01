#include <atomic>
#include <cstdlib>
#include <stdint.h>
#include <unistd.h>
#include <pthread.h>
#include <string>

#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QTimer>
#include <QtGui/QPushButton>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtGui/QMainWindow>

extern "C" int curl_global_init(long flags);
void restartWifiDevice();

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};
} // namespace ffsdk

struct MainWindowBar {
    uint8_t data[0x10];
};
extern template class QList<MainWindowBar>;

class CameraRun {
public:
    uint8_t data[0x9];
    CameraRun();
    ~CameraRun();
};

class LcdDisplay {
public:
    uint8_t data[0x3];
    LcdDisplay();
    ~LcdDisplay();
    void initLcdDisplay();
    void setLcdDisplayLevel(int level);
};

class QGridLayout;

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


class Home {
public:
    static Home *instHome;
};

class Config {
public:
    bool getGuideStatus();
    void setWifiHotspotStatus(bool enabled);
    void setWifiStationStatus(bool enabled);
    void setEthernetStatus(bool enabled);
    bool getBuzzerStatus();
    std::string getPrinterName();
    void setPrinterName(const std::string &name);
};
class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

class buzzerPlay {
public:
    enum TuneId { StartupTune = 7 };

    static buzzerPlay *getInstance(std::string dev);
    void start();
    void play(TuneId id);
};

class CameraFacade;
namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance();
};
}

struct PrinterInfo {
    std::string field_00;   // +0x00
    std::string field_04;   // +0x04
    std::string pid;        // +0x08
    std::string sub_pid;    // +0x0c
    std::string sn;         // +0x10
    std::string mac;        // +0x14
    std::string name;       // +0x18
    std::string size;       // +0x1c
    int field_20;           // +0x20
    int field_24;           // +0x24
    std::string fw_ver;     // +0x28
    std::string field_2c;   // +0x2c
    int field_30;           // +0x30
    ~PrinterInfo();
};

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent);
    virtual ~MainWindow();
    void setErrorCode(QString code);

    uint8_t pad_14[0x18 - 0x14];
    QString m_str_18;                // +0x18
    std::atomic<bool> readyFlag;
    uint8_t pad_1d[0x20 - 0x1d];
    QString m_str_20;                // +0x20
    uint8_t pad_24[0x28 - 0x24];
    int machineStatus;
    ffsdk::Mutex m_mtx_2c;           // +0x2c
    ffsdk::Mutex m_mtx_44;           // +0x44
    QString m_str_5c;                // +0x5c
    ffsdk::Mutex m_mtx_60;           // +0x60
    ffsdk::Mutex m_mtx_78;           // +0x78
    uint8_t pad_90[0x94 - 0x90];
    ffsdk::Mutex m_mtx_94;           // +0x94
    pthread_mutex_t m_pmtx_ac;       // +0xac
    QString m_str_c4;                // +0xc4
    QMutex m_qmtx_c8;                // +0xc8
    ffsdk::Mutex m_mtx_cc;           // +0xcc
    ffsdk::Mutex m_mtx_e4;           // +0xe4
    uint8_t pad_fc[0x100 - 0xfc];
    PrinterInfo m_printerInfo;
    uint8_t pad_134[0x138 - 0x134];
    bool flag138;
    uint8_t pad_139[0x140 - 0x139];
    bool flag140;
    uint8_t pad_141[0x144 - 0x141];
    void *appClient;
    void *pointer148;
    bool flag14c;
    bool flag14d;
    uint8_t pad_14e[0x150 - 0x14e];
    QTimer *videoTimer;
    int flag154;
    bool flag158;
    uint8_t pad_159[0x15c - 0x159];
    QString m_str_15c;               // +0x15c
    QString m_str_160;               // +0x160
    QString m_str_164;               // +0x164
    QMutex m_qmtx_168;               // +0x168
    int state16c;
    QMutex m_qmtx_170;               // +0x170
    pthread_mutex_t m_pmtx_174;      // +0x174
    bool flag18c;
    uint8_t pad_18d[0x194 - 0x18d];
    bool flag194;
    uint8_t pad_195[0x198 - 0x195];
    Ui_MainWindow *ui;                 // +0x198
    uint8_t pad_19c[0x1aa - 0x19c];
    bool flag1aa;
    uint8_t pad_1ab[0x1cc - 0x1ab];
    int state1cc;
    uint8_t pad_1d0;
    bool flag1d1;
    bool flag1d2;
    uint8_t pad_1d3[0x1d8 - 0x1d3];
    QString m_str_1d8;               // +0x1d8
    uint8_t pad_1dc[0x1e4 - 0x1dc];
    bool flag1e4;
    uint8_t pad_1e5[0x1e8 - 0x1e5];
    QString m_str_1e8;               // +0x1e8
    QString m_str_1ec;               // +0x1ec
    QString m_str_1f0;               // +0x1f0
    int state1f4;
    bool flag1f8;
    bool flag1f9;
    bool flag1fa;
    uint8_t pad_1fb;
    QMutex m_qmtx_1fc;               // +0x1fc
    CameraRun m_cameraRun;           // +0x200
    LcdDisplay m_lcdDisplay;         // +0x209
    pthread_mutex_t m_pmtx_20c;      // +0x20c
    pthread_mutex_t m_pmtx_224;      // +0x224
    pthread_mutex_t m_pmtx_23c;      // +0x23c
    pthread_mutex_t m_pmtx_254;      // +0x254
    pthread_mutex_t m_pmtx_26c;      // +0x26c
    uint8_t pad_284[0x288 - 0x284];
    pthread_mutex_t m_pmtx_288;      // +0x288
    pthread_mutex_t m_pmtx_2a0;      // +0x2a0
    uint8_t pad_2b8[0x2bc - 0x2b8];
    QList<MainWindowBar> m_bars;     // +0x2bc
    uint8_t pad_2c0[0x2e0 - 0x2c0];
    int state2e0;
};

// Draft for 0x0004abac. Constructor cleanup and stack layout differ.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui_MainWindow)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    ui->setupUi(this);
    move(QPoint(0, 0));
    curl_global_init(3);
    restartWifiDevice();
    Home::instHome = nullptr;

    pointer148 = nullptr;
    appClient = nullptr;
    state2e0 = 0;
    state16c = 0;
    flag194 = false;
    flag14d = false;
    flag18c = false;
    flag138 = false;
    flag14c = false;
    flag1e4 = false;
    flag1fa = false;
    flag140 = false;
    flag158 = false;
    state1cc = 0;
    flag1d1 = false;
    readyFlag.store(false);
    flag1d2 = false;
    flag1aa = true;
    m_str_5c = QString::fromAscii("");
    m_str_1ec = QString::fromAscii("");
    m_str_1f0 = QString::fromAscii("");
    state1f4 = 0;
    flag1f8 = false;
    flag1f9 = false;
    m_str_160 = QString::fromAscii("");
    m_str_164 = QString::fromAscii("");
    m_str_15c = QString::fromAscii("");

    ui->widgetbar->hide();
    ui->widgetBtn->hide();
    ui->drop->hide();
    if (getConfigFile()->configFile()->getGuideStatus()) {
        getConfigFile()->configFile()->setWifiHotspotStatus(false);
        getConfigFile()->configFile()->setWifiStationStatus(false);
        getConfigFile()->configFile()->setEthernetStatus(false);
    }
    ui->pushButton->setText("0");
    ui->pushButton->hide();
    ui->paValue->hide();
    ui->memInfo->hide();

    if (QFile("/usr/sbin/telnetd").exists())
        std::system("mv /usr/sbin/telnetd /usr/sbin/myBin");
    sync();
    setErrorCode("");
    machineStatus = 0;
    m_lcdDisplay.initLcdDisplay();
    m_lcdDisplay.setLcdDisplayLevel(0);
    buzzerPlay *buzzer = buzzerPlay::getInstance("pwm6");
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        buzzer->start();
        buzzer->play(buzzerPlay::StartupTune);
    }
    const QString name = QString().fromStdString(getConfigFile()->configFile()->getPrinterName());
    if (name.indexOf("Creator") != -1)
        getConfigFile()->configFile()->setPrinterName("Adventurer 5M Pro");

    std::system("rm /root/*.png");
    std::system("rm /root/*.jpg");
    std::system("rm /root/*.bmp");
    std::system("rm /data/logFiles/meminfo.log.main.*");
    std::system("rm /data/logFiles/meminfo.log.timeout.*");
    std::system("rm /data/logFiles/dmesg.log.main.*");
    std::system("rm /data/logFiles/dmesg.log.timeout.*");

    videoTimer = new QTimer(nullptr);
    connect(videoTimer, SIGNAL(timeout()), this, SLOT(doVideoTimeOut()));
    videoTimer->stop();
    flag154 = 0;
    connect(reinterpret_cast<QObject *>(ffsdk::Singleton<CameraFacade>::instance()),
            SIGNAL(sig_mainCameraStatus(bool)), this, SLOT(doSetCameraStatus(bool)));
    connect(reinterpret_cast<QObject *>(ffsdk::Singleton<CameraFacade>::instance()),
            SIGNAL(sig_cameraHappendError()), this, SLOT(doCameraErrorReopen()));
    connect(this, SIGNAL(emitReadyKlipper()), this, SLOT(doReadyKlipper()));
    connect(this, SIGNAL(emitErrorKlipper(QString)), this, SLOT(doErrorKlipper(QString)));
    connect(this, SIGNAL(emitFacadeOpenFinish(bool)), this, SLOT(slotFacadeOpenFinish(bool)));
    connect(this, SIGNAL(emitOpenCameraError()), this, SLOT(doShowOpenCameraError()));
    connect(this, SIGNAL(sig_updateLedStatus()), this, SLOT(doUpdateLedStatus()));
    connect(this, SIGNAL(emitMemInfoMin()), this, SLOT(doMemInfoMin()));
    connect(this, SIGNAL(emitDebugMemInfo(int)), this, SLOT(doDebugMemInfo(int)));
    connect(this, SIGNAL(emitShowLcdProtect()), this, SLOT(showLcdProtect()));
    QTimer::singleShot(50, this, SLOT(showScanner()));
}
