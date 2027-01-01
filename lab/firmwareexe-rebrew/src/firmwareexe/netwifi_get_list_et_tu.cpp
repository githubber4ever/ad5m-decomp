#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QHeaderView>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QTableWidget>
#include <QtGui/QTableWidgetItem>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>
#include <unistd.h>
#include <cstdlib>
#include <list>
#include <string>

static const char *__attribute__((used)) s_rodata_anchor_h20_s13_nw() { return __func__; }
static const QString ICON_PATH = ":/res/icon/";

enum NetworkType {
    NetworkType_0 = 0
};

namespace WIFINAMESPACE {
class Wifi;
}

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
};
class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};
}

class CameraFacade : public QObject {
public:
    CameraFacade();
    static ffsdk::Mutex s_mutex;
    static CameraFacade *s_inst;
    static CameraFacade *getInstance() {
        if (s_inst == 0) {
            ffsdk::MutexLocker locker(&s_mutex);
            if (s_inst == 0) {
                CameraFacade *n = new CameraFacade();
                CameraFacade *old = s_inst;
                s_inst = n;
                if (old != 0) {
                    delete old;
                }
            }
        }
        return s_inst;
    }
    void clearCameraStreamer();
private:
    uint8_t pad[0xa0 - sizeof(QObject)];
};

class Config {
public:
    int getWifiStationStatus();
    void setWifiStationStatus(bool);
    void setWifiHotspotStatus(bool);
    void setEthernetStatus(bool);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1b0 - sizeof(QWidget)];
    WIFINAMESPACE::Wifi *m_wifi;  // +0x1b0
    QString getMainNetworkIp();
    void setNetworkType(NetworkType);
    void setMainNetworkIp(std::string);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

namespace WIFINAMESPACE {
enum WifiSignalLevel {
    SIGNAL_LEVEL_0 = 0,
    SIGNAL_LEVEL_1 = 1,
    SIGNAL_LEVEL_2 = 2,
    SIGNAL_LEVEL_3 = 3
};

enum WifiLockFlag {
    LOCK_FLAG_0 = 0,
    LOCK_FLAG_1 = 1
};

enum WI_FI_key_mgmt {
    KEY_MGMT_0 = 0,
    KEY_MGMT_1 = 1,
    KEY_MGMT_2 = 2,
    KEY_MGMT_3 = 3,
    KEY_MGMT_4 = 4
};

enum eap_method {
    EAP_METHOD_0 = 0
};

enum eap_phase_authentication {
    EAP_PHASE2_0 = 0
};

struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int signal;
    std::string flags;
    std::string auth;
};

class WifiInfo {
public:
    QString m_ssid;
    QString m_password;
    QString m_identity;
    eap_method m_eapMethod;
    eap_phase_authentication m_eapPhase2;
    WifiLockFlag m_locked;
    WifiSignalLevel m_signalLevel;
    WI_FI_key_mgmt m_wifiMgmt;
    QString m_connect;

    WifiInfo();
    WifiInfo(QString ssid, WifiLockFlag lock, WifiSignalLevel level, WI_FI_key_mgmt mgmt);
    ~WifiInfo();
    WifiInfo &operator=(const WifiInfo &other);
    void setSSIDName(QString ssid);
    void setPassword(QString password);
    void setWifiMgmt(WI_FI_key_mgmt mgmt);
    void setConnect(QString connect);
    QString ssid() const;
};

class Wifi : public QObject {
public:
    bool startWifiPthread();
    void getScanResult(std::list<wifi_ap_t> &list);
    void removeSsid(QString ssid);
    void wifiStaStop();
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
    void wifiAutoConnect();
    QString getCurConnect();
};
}

class Ui_NetworkWifi {
public:
    QWidget *heatWidget;
    QLabel *label_2;
    QTableWidget *tableWidget;
    QLabel *chooseTip;
    QLabel *showIp;
    QWidget *widgetPage;
    QToolButton *labelPage;
    QToolButton *up;
    QToolButton *down;
    QToolButton *switchWifi;
    QLabel *label;
    QPushButton *title;

    void setupUi(QDialog *NetworkWifi);
};

namespace Ui {
class NetworkWifi : public Ui_NetworkWifi {};
}

class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    explicit NetworkWifi(QWidget *parent = 0);
    virtual ~NetworkWifi();

    static NetworkWifi *instNetworkWifi;

    Ui::NetworkWifi *ui;                               // +0x14
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18; // +0x18
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c; // +0x1c
    QTableWidgetItem *m_curItem;                       // +0x20
    int m_wifiStationStatusCache;                      // +0x24
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList;      // +0x28 (8B)
    uint8_t pad_30[0x34 - 0x30];
    QString m_receiveData;                             // +0x34
    QString m_ssid38;                                  // +0x38
    WIFINAMESPACE::WifiInfo m_info;                    // +0x3c
    QTimer *m_wifiTimer;                               // +0x60
    WIFINAMESPACE::Wifi * volatile m_wifi;              // +0x64
    volatile bool m_flag68;                            // +0x68
    bool m_flag69;                                     // +0x69
    bool m_flag6a;                                     // +0x6a
    bool m_flag6b;                                     // +0x6b
    bool m_flag6c;                                     // +0x6c
    uint8_t pad_6d[0x70 - 0x6d];
    int m_curPage;                                     // +0x70
    int m_perPage;                                     // +0x74
    int m_wifiListSize;                                // +0x78
    int m_pageCount;                                   // +0x7c
    WIFINAMESPACE::WifiInfo *m_otherWifiInfo;          // +0x80
    int m_connectState;                                // +0x84

    void getWIFIList();
    void ensureConnectedWifiListed();
    void changeUIForWIFIConnecting();
    void on_switchWifi_clicked();
};

NetworkWifi *__attribute__((aligned(16))) NetworkWifi::instNetworkWifi = 0;

// CONTEXT-ONLY
// CONTEXT-SYMBOL
NetworkWifi::NetworkWifi(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::NetworkWifi)
{
    qCritical() << "../source/UI/networkWifi.cpp" << "NetworkWifi";
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instNetworkWifi = this;
    move(250, 2);
    m_perPage = 6;
    ui->tableWidget->horizontalHeader()->setVisible(false);
    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setIconSize(QSize(40, 40));
    ui->tableWidget->setShowGrid(false);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setFocusPolicy(Qt::NoFocus);
    ui->tableWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableWidget->setColumnWidth(0, 1);
    ui->tableWidget->setColumnWidth(1, 40);
    ui->tableWidget->setColumnWidth(2, 250);
    ui->tableWidget->setColumnWidth(3, 40);
    WIFINAMESPACE::Wifi *wifi = MainWindow::instMainWindow->m_wifi;
    m_curPage = 0;
    m_wifiListSize = 0;
    m_wifi = wifi;
    m_pageCount = 1;
    m_otherWifiInfo = new WIFINAMESPACE::WifiInfo(
        QString("add_other_network"),
        WIFINAMESPACE::LOCK_FLAG_0,
        WIFINAMESPACE::SIGNAL_LEVEL_0,
        WIFINAMESPACE::KEY_MGMT_0);
    m_curItem = 0;
    m_connectState = 0;
    m_flag6c = false;
    m_flag68 = false;
    m_flag69 = false;
    ui->chooseTip->setVisible(false);
    ui->showIp->setVisible(false);
    ui->label_2->setVisible(false);
    ui->widgetPage->setVisible(false);
    m_flag6a = false;
    m_flag6b = false;
    m_receiveData = "";
    m_wifiTimer = new QTimer;
    m_wifiTimer->start(600);
    m_wifiTimer->stop();
    connect(m_wifiTimer, SIGNAL(timeout()), this, SLOT(timerOut()));
    connect(ui->tableWidget, SIGNAL(itemClicked(QTableWidgetItem*)), this, SLOT(itemDoClicked(QTableWidgetItem*)));
    connect(m_wifi, SIGNAL(emitScanFinished(int)), this, SLOT(getWifiScanResult(int)));
    connect(this, SIGNAL(sig_hideOneLableDialog()), this, SLOT(hideOneLableDialog()));
    int status = getConfigFile()->configFile()->getWifiStationStatus();
    if (status) {
        m_wifiStationStatusCache = 0;
        ui->label_2->setVisible(false);
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        QTimer::singleShot(1, this, SLOT(getInitWIFIList()));
    } else {
        m_wifiStationStatusCache = 1;
        if (WaitMovieDialog::instWaitMovieDialog) {
            WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
            WaitMovieDialog::instWaitMovieDialog = 0;
            delete w;
        }
        ui->label_2->setVisible(false);
        ui->tableWidget->clear();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->tableWidget->setVisible(false);
        ui->widgetPage->setVisible(false);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000de260
// UNPROMOTED_SYMBOL: _ZN11NetworkWifi25ensureConnectedWifiListedEv
void NetworkWifi::ensureConnectedWifiListed() {
#line 344 "../source/UI/networkWifi.cpp"
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "connectedSSID:" << m_ssid38;
    if (m_ssid38.isEmpty()) {
        return;
    }

    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        if (m_wifiInfoList18.at(i) && m_wifiInfoList18.at(i)->ssid() == m_ssid38) {
            if (i > 0) {
                m_wifiInfoList18.move(i, 0);
            }
            return;
        }
    }

    WIFINAMESPACE::WifiInfo *info = new WIFINAMESPACE::WifiInfo(
        m_ssid38,
        WIFINAMESPACE::LOCK_FLAG_1,
        WIFINAMESPACE::SIGNAL_LEVEL_3,
        WIFINAMESPACE::KEY_MGMT_2);
    info->setConnect("connected");
    m_wifiInfoList18.insert(0, info);
}

// UNPROMOTED: FIRMWAREEXE 0x000de580
// UNPROMOTED_SYMBOL: _ZN11NetworkWifi11getWIFIListEv

extern template void QList<WIFINAMESPACE::WifiInfo *>::clear();
extern template void QList<WIFINAMESPACE::WifiInfo *>::append(WIFINAMESPACE::WifiInfo *const &);
void NetworkWifi::getWIFIList() {
#line 270 "../source/UI/networkWifi.cpp"
    qCritical() << __FILE__ << __FUNCTION__;
    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        if (m_wifiInfoList18.at(i)) {
            delete m_wifiInfoList18.at(i);
        }
    }
    m_wifiInfoList18.clear();
    m_ssid38 = m_wifi->getCurConnect();
    qCritical() << __FILE__ << __FUNCTION__ << 290 << m_ssid38;
    for (std::list<WIFINAMESPACE::wifi_ap_t>::iterator it = m_apList.begin(); it != m_apList.end(); ++it) {
        WIFINAMESPACE::WifiLockFlag locked = (it->flags != "none") ? WIFINAMESPACE::LOCK_FLAG_1 : WIFINAMESPACE::LOCK_FLAG_0;
        WIFINAMESPACE::WifiSignalLevel level;
        if (it->signal <= 14) {
            level = WIFINAMESPACE::SIGNAL_LEVEL_0;
        } else if (it->signal <= 49) {
            level = WIFINAMESPACE::SIGNAL_LEVEL_1;
        } else if (it->signal < 75) {
            level = WIFINAMESPACE::SIGNAL_LEVEL_2;
        } else {
            level = WIFINAMESPACE::SIGNAL_LEVEL_3;
        }
        WIFINAMESPACE::WI_FI_key_mgmt mgmt = WIFINAMESPACE::KEY_MGMT_0;
        if (it->flags == std::string("WPA") || it->flags == std::string("PSK") || QString::fromStdString(std::string(it->flags)).contains("PSK")) {
            mgmt = WIFINAMESPACE::KEY_MGMT_1;
        } else if (it->flags == std::string("WPA2")) {
            mgmt = WIFINAMESPACE::KEY_MGMT_2;
        } else if (it->flags == std::string("mixed")) {
            mgmt = WIFINAMESPACE::KEY_MGMT_3;
        } else if (it->flags == std::string("802.1X") || it->flags == std::string("802.1x")) {
            mgmt = WIFINAMESPACE::KEY_MGMT_4;
        }
        WIFINAMESPACE::WifiInfo *info = new WIFINAMESPACE::WifiInfo(
            QString::fromStdString(it->ssid), locked, level, mgmt);
        if (!m_ssid38.isEmpty() && m_ssid38 == info->ssid()) {
            info->setConnect("connected");
            m_wifiInfoList18.prepend(info);
        } else {
            m_wifiInfoList18.append(info);
        }
    }
    ensureConnectedWifiListed();
}

// CONTEXT-ONLY
// CONTEXT-SYMBOL
NetworkWifi::~NetworkWifi() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "m_wifiList.size(): " << m_wifiInfoList18.size();
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog *dlg = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        delete dlg;
    }
    if (__builtin_expect(m_wifiInfoList18.size() > 0, 1)) {
        for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
            qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "i:" << i;
            if (m_wifiInfoList18.at(i)) {
                delete m_wifiInfoList18.at(i);
            }
        }
    }
    if (m_otherWifiInfo) {
        delete m_otherWifiInfo;
        m_otherWifiInfo = 0;
    }
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "end";
    instNetworkWifi = 0;
    delete ui;
}

// CONTEXT-ONLY
// CONTEXT-SYMBOL
void NetworkWifi::on_switchWifi_clicked() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    m_wifiTimer->stop();
    MainWindow::instMainWindow->setMainNetworkIp("");
    system("ipaddr flush dev wlan0");
    CameraFacade::getInstance()->clearCameraStreamer();
    switch (m_wifiStationStatusCache) {
    case 0:
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        MainWindow::instMainWindow->setMainNetworkIp("");
        getConfigFile()->configFile()->setWifiStationStatus(false);
        m_wifiStationStatusCache = 1;
        ui->label_2->hide();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->tableWidget->clear();
        ui->tableWidget->hide();
        ui->widgetPage->hide();
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        m_wifi->wifiStaStop();
        if (WaitMovieDialog::instWaitMovieDialog) {
            WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
            WaitMovieDialog::instWaitMovieDialog = 0;
            delete w;
        }
        m_flag68 = false;
        break;
    case 1:
        m_wifiStationStatusCache = 0;
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        MainWindow::instMainWindow->setMainNetworkIp("");
        getConfigFile()->configFile()->setWifiStationStatus(true);
        getConfigFile()->configFile()->setWifiHotspotStatus(false);
        getConfigFile()->configFile()->setEthernetStatus(false);
        ui->label_2->hide();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        ui->tableWidget->clear();
        ui->tableWidget->show();
        changeUIForWIFIConnecting();
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        if (instNetworkWifi == 0) {
            return;
        }
        m_flag68 = true;
        m_wifi->wifiStaStart();
        m_wifi->wifiAutoConnect();
        ui->tableWidget->setEnabled(true);
        m_curPage = 0;
        QTimer::singleShot(1000, this, SLOT(startSearchWifi()));
        break;
    default:
        break;
    }
}
