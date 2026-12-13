#include <QtCore/QCoreApplication>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QCheckBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>
#include <list>
#include <memory>
#include <pthread.h>
#include <stdint.h>
#include <string>
#include <vector>

extern template int QList<QString>::indexOf(const QString &, int) const;

namespace ffsdk {
class Mutex {
public:
    uint8_t data[24];
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;

    static T *instance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }
};

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10

    FileInfo();
    ~FileInfo();
};
}

namespace Json {
class Value {
public:
    uint64_t value_;
    uint32_t bits_;
    void *comments_;
    int start_;
    int limit_;

    Value(int v);
    Value(double v);
    Value(unsigned long long v);
    Value(const std::string &v);
    Value(const Value &other);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    std::string asString() const;
    double asDouble() const;
    int asInt() const;
    unsigned long long asUInt64() const;
    bool asBool() const;
};
}

namespace WIFINAMESPACE {

enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };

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
    WifiInfo(QString ssid, WifiLockFlag locked, WifiSignalLevel signal, WI_FI_key_mgmt mgmt);
    ~WifiInfo();
    WifiInfo &operator=(const WifiInfo &other);
    QString ssid() const;
    QString password() const;
    QString identity() const;
    QString connect() const;
};

struct wifi_ap_t {
    std::string ssid;
};

struct SavedWifiItem {
    std::string ssid;
    uint8_t pad[12];
    std::string flags;
};

class Wifi : public QObject {
public:
    uint8_t pad_08[0x28 - 0x08];
    QList<SavedWifiItem> m_savedList; // +0x28
    uint8_t pad_2c[4];                // +0x2c
    QMutex m_mutex;                   // +0x30
    std::list<wifi_ap_t> m_scanResult;// +0x34

    void getScanResult(std::list<wifi_ap_t> &result);
};

} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x000dc23c
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfoC1Ev
WIFINAMESPACE::WifiInfo::WifiInfo()
    : m_ssid("not set"), m_locked(WIFINAMESPACE::LOCK_FLAG_0), m_signalLevel(WIFINAMESPACE::SIGNAL_LEVEL_0), m_wifiMgmt(WIFINAMESPACE::KEY_MGMT_0)
{
    m_password = "";
    m_identity = "";
    m_eapMethod = WIFINAMESPACE::EAP_METHOD_0;
    m_eapPhase2 = WIFINAMESPACE::EAP_PHASE2_0;
}

// ADDRESS: FIRMWAREEXE 0x000dc334
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfoC1E7QStringNS_12WifiLockFlagENS_15WifiSignalLevelENS_14WI_FI_key_mgmtE
WIFINAMESPACE::WifiInfo::WifiInfo(QString ssid, WIFINAMESPACE::WifiLockFlag locked, WIFINAMESPACE::WifiSignalLevel signal, WIFINAMESPACE::WI_FI_key_mgmt mgmt)
    : m_ssid(ssid), m_locked(locked), m_signalLevel(signal), m_wifiMgmt(mgmt)
{
    m_password = "";
    m_identity = "";
    m_eapMethod = WIFINAMESPACE::EAP_METHOD_0;
    m_eapPhase2 = WIFINAMESPACE::EAP_PHASE2_0;
}

// ADDRESS: FIRMWAREEXE 0x000dc430
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfoD1Ev
WIFINAMESPACE::WifiInfo::~WifiInfo()
{
}

// ADDRESS: FIRMWAREEXE 0x000dc54c
// SYMBOL: _ZN13WIFINAMESPACE8WifiInfoaSERKS0_
WIFINAMESPACE::WifiInfo &WIFINAMESPACE::WifiInfo::operator=(const WifiInfo &other)
{
    {
        QString tmp(other.m_ssid);
        m_ssid = tmp;
    }
    m_locked = other.m_locked;
    m_signalLevel = other.m_signalLevel;
    m_wifiMgmt = other.m_wifiMgmt;
    {
        QString tmp(other.m_password);
        m_password = tmp;
    }
    {
        QString tmp(other.m_identity);
        m_identity = tmp;
    }
    m_eapMethod = other.m_eapMethod;
    m_eapPhase2 = other.m_eapPhase2;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x000dc4ec
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo4ssidEv
QString WIFINAMESPACE::WifiInfo::ssid() const
{
    return m_ssid;
}

// ADDRESS: FIRMWAREEXE 0x000dc504
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo8passwordEv
QString WIFINAMESPACE::WifiInfo::password() const
{
    return m_password;
}

// ADDRESS: FIRMWAREEXE 0x000dc51c
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo8identityEv
QString WIFINAMESPACE::WifiInfo::identity() const
{
    return m_identity;
}

// ADDRESS: FIRMWAREEXE 0x000dc534
// SYMBOL: _ZNK13WIFINAMESPACE8WifiInfo7connectEv
QString WIFINAMESPACE::WifiInfo::connect() const
{
    return m_connect;
}

// ADDRESS: FIRMWAREEXE 0x000d3f44
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getScanResultERSt4listINS_9wifi_ap_tESaIS2_EE
void WIFINAMESPACE::Wifi::getScanResult(std::list<WIFINAMESPACE::wifi_ap_t> &result)
{
    QMutexLocker locker(&m_mutex);
    result = m_scanResult;
}

class Config {
public:
    Json::Value m_root;                   // +0x000
    uint8_t pad_018[4];                   // +0x018
    std::string m_logSaveDir;             // +0x01c
    Json::Value m_logConfig;              // +0x020
    uint8_t pad_038[4];                   // +0x038
    std::string m_lanModeCode;            // +0x03c
    double m_extruderCalVal;              // +0x040
    uint8_t pad_048[8];                   // +0x048
    int m_printerTotalTime;               // +0x050
    int m_xyzProtectTotalTime;            // +0x054
    std::string m_printerLanguage;        // +0x058
    std::string m_printerSerialNumber;    // +0x05c
    std::string m_printerName;            // +0x060
    std::string m_selectExtruder;         // +0x064
    std::string m_printerLocalName;       // +0x068
    std::string m_extruderTypeInfo;       // +0x06c
    std::string m_fileModifyTime;         // +0x070
    uint8_t pad_074[0xa8 - 0x74];         // +0x074
    unsigned long long m_cmdLastMsgId;    // +0x0a8
    Json::Value m_generalConfig;          // +0x0b0
    uint8_t pad_0c8[4];                   // +0x0c8
    std::string m_flashCloudAccount;      // +0x0cc
    std::string m_flashCloudRegCode;      // +0x0d0
    std::string m_flashCloudServerUrl;    // +0x0d4
    Json::Value m_flashCloudConfig;       // +0x0d8
    uint8_t pad_0f0[4];                   // +0x0f0
    std::string m_polarCloudAccount;      // +0x0f4
    std::string m_polarCloudPINCode;      // +0x0f8
    std::string m_polarCloudSerialNo;     // +0x0fc
    Json::Value m_polarCloudConfig;       // +0x100
    uint8_t pad_118[4];                   // +0x118
    std::string m_printerOsCode;          // +0x11c
    std::string m_printerOsToken;         // +0x120
    uint8_t pad_124[4];                   // +0x124
    Json::Value m_printerOsCloudConfig;   // +0x128
    uint8_t pad_140[0x168 - 0x140];       // +0x140
    std::string m_networkIp;              // +0x168
    std::string m_networkGateway;         // +0x16c
    std::string m_networkNetmask;         // +0x170
    std::string m_networkDns;             // +0x174
    Json::Value m_networkConfig;          // +0x178
    uint8_t pad_190[0x1bc - 0x190];       // +0x190
    std::string m_webConsoleUser;         // +0x1bc
    std::string m_webConsolePass;         // +0x1c0
    uint8_t pad_1c4[4];                   // +0x1c4
    Json::Value m_webConsoleConfig;       // +0x1c8
    uint8_t pad_1e0[0x228 - 0x1e0];       // +0x1e0
    int m_filamentType;                   // +0x228
    std::string m_filament;               // +0x22c
    Json::Value m_filamentConfig;         // +0x230
    std::string m_userName;               // +0x248
    std::string m_userImage;              // +0x24c
    Json::Value m_appUserInfoConfig;      // +0x250
    std::string m_platformAppUrl;         // +0x268
    std::string m_platformHealthxUrl;     // +0x26c
    std::string m_bootstrapUrl;           // +0x270
    std::string m_platformAppUrl2;        // +0x274
    uint8_t pad_278[0x290 - 0x278];       // +0x278
    Json::Value m_platformConfig;         // +0x290
    uint8_t pad_2a8[0x2f0 - 0x2a8];       // +0x2a8
    ffsdk::Mutex m_mutex;                 // +0x2f0

    void writeToConfig();
    void savePlatformConfig();

    void setLogSaveDir(const std::string &dir);
    void setFileModifyTime(const std::string &val);
    void setSelectExtruder(const std::string &val);
    void setExtruderCalibrationValue(double val);
    double getExtruderCalibrationValue();
    void setPrinterTotalTime(int time);
    void setCmdLastMsgId(unsigned long long id);
    void setPrinterLanguage(const std::string &val);
    void setPrinterSerialNumber(const std::string &val);
    void setWebConsoleUser(const std::string &val);
    void setWebConsolePass(const std::string &val);
    void setPrinterName(const std::string &val);
    void setXYZProtectTotalTime(int time);
    void setFlashCloudRegCode(const std::string &val);
    void setFlashCloudServerUrl(const std::string &val);
    void setPolarCloudAccount(const std::string &val);
    void setPolarCloudPINCode(const std::string &val);
    void setPolarCloudSerialNo(const std::string &val);
    void setPrinterOsCode(const std::string &val);
    void setPrinterOsToken(const std::string &val);
    void setNetworkIp(const std::string &val);
    void setNetworkGateway(const std::string &val);
    void setNetworkNetmask(const std::string &val);
    void setNetworkDns(const std::string &val);
    void setPrinterLocalName(const std::string &val);
    void setExtruderTypeInfo(const std::string &val);
    void setLanModeCode(const std::string &val);
    void setFilament(std::string val);
    void setFilamentType(int type);
    void setUserInfo(const std::string &userImage, const std::string &userName);
    void setPlatformAppUrl(const std::string &url);
    void setPlatformHealthxUrl(const std::string &url);
    void setBootstrapUrl(const std::string &url);
};

// ============================================================
// HotPlug
// ============================================================

enum dev_action_t {
    DEV_ACTION_0 = 0,
    DEV_ACTION_1 = 1,
    DEV_ACTION_2 = 2
};

class HotPlug : public QObject {
public:
    pthread_t m_thread;
    QString m_devName;

    HotPlug(QObject *parent = 0);
    virtual ~HotPlug();
    void usbNotifyEvent(QString dev, dev_action_t action, QString mountPoint);
    void slot_mountfailed();
};

// ADDRESS: FIRMWAREEXE 0x000cd434
// SYMBOL: _ZN7HotPlugC1EP7QObject
HotPlug::HotPlug(QObject *parent)
    : QObject(parent), m_thread(0)
{
}

// ADDRESS: FIRMWAREEXE 0x000cd468
// SYMBOL: _ZN7HotPlugD1Ev
HotPlug::~HotPlug()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        m_thread = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x000cd4dc
// SYMBOL: _ZN7HotPlug16slot_mountfailedEv
void HotPlug::slot_mountfailed()
{
    if (!m_devName.isEmpty())
        return;
    usbNotifyEvent("/dev/sda", DEV_ACTION_2, "/media");
}

// ============================================================
// PreBuild
// ============================================================

struct Ui_PreBuild {
    uint8_t pad_00[0x18];
    QPushButton *btnBoxLevel; // +0x18
};

class PreBuild : public QWidget {
public:
    static PreBuild *instPreBuild;
    Ui_PreBuild *ui;                 // +0x14
    uint8_t pad_18[4];               // +0x18
    QString m_filePath;              // +0x1c
    uint8_t pad_20[0x7c - 0x20];     // +0x20
    bool m_bLevel;                   // +0x7c

    void sig_remove(QString file);
    void sig_copy(QString file);
    void on_remove_clicked();
    void on_copy_clicked();
    void on_btnBoxLevel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00099a18
// SYMBOL: _ZN8PreBuild17on_remove_clickedEv
void PreBuild::on_remove_clicked()
{
    hide();
    sig_remove(m_filePath);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00099a78
// SYMBOL: _ZN8PreBuild15on_copy_clickedEv
void PreBuild::on_copy_clicked()
{
    hide();
    sig_copy(m_filePath);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0009a028
// SYMBOL: _ZN8PreBuild22on_btnBoxLevel_clickedEv
void PreBuild::on_btnBoxLevel_clicked()
{
    if (m_bLevel) {
        ui->btnBoxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_bLevel = false;
    } else {
        ui->btnBoxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_bLevel = true;
    }
}

// ============================================================
// ShowFileList
// ============================================================

enum Icon_Type {
    Icon_Type_Error = 1,
    Icon_Type_Success = 2
};

class ConfirmDialog : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad_14[0x18 - 0x14];
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

QString ICON_PATH;

struct Ui_ShowFileList {
    uint8_t pad_00[0x7c];
    QWidget *pageBar;        // +0x7c
    uint8_t pad_80[4];
    QPushButton *listTimeBtn;// +0x84
    QPushButton *listCharaBtn;// +0x88
    QWidget *selectBar;      // +0x8c
    uint8_t pad_90[0x0c];
    QWidget *selectBtn;      // +0x9c
    uint8_t pad_a0[4];
    QWidget *localBtn;       // +0xa4
    QWidget *usbBtn;         // +0xa8
};

class ShowFileList : public QWidget {
public:
    QList<QString> m_selectedList;        // +0x14
    uint8_t pad_18[8];                    // +0x18
    std::vector<ffsdk::FileInfo> m_queue; // +0x20
    int m_fromWhere;                      // +0x2c
    uint8_t pad_30[2];                    // +0x30
    bool m_bSubDir;                       // +0x32
    bool m_bPreBuildCopy;                 // +0x33
    uint8_t pad_34[4];                    // +0x34
    QString m_curPath;                    // +0x38
    uint8_t pad_3c[4];                    // +0x3c
    Ui_ShowFileList *ui;                  // +0x40
    QPushButton *m_clickBtns[6];          // +0x44
    QWidget *m_bgFrames[6];               // +0x5c
    QCheckBox *m_checkBox[6];             // +0x74
    uint8_t pad_8c[0xbc - 0x8c];          // +0x8c
    int m_sortType;                       // +0xbc
    QString m_diskPath;                   // +0xc0
    uint8_t pad_c4[0xd8 - 0xc4];          // +0xc4
    bool m_bSelectMode;                   // +0xd8

    void initSearchFileList();
    void getDiskFileList(QString path);
    void getQueueListFile(std::vector<ffsdk::FileInfo> &out);
    void refreshCheckBox(int index, const QString &name);
    void oneButtonDialogShow(QString msg, QString btnText);
    void preBuildRemove(QString file);
    void preBuildCopy(QString file);
    void on_deleteBtn_clicked();
    void on_copyBtn_clicked();
    void on_selectCancel_clicked();
    void on_listTime_clicked();
    void on_listChara_clicked();
    void slot_click_btn_pressed();
    void slot_click_btn_released();
    void initLocalFileWidget();
};

// ADDRESS: FIRMWAREEXE 0x00067988
// SYMBOL: _ZN12ShowFileList22slot_click_btn_pressedEv
void ShowFileList::slot_click_btn_pressed()
{
    QPushButton *btn = (QPushButton *)sender();
    for (int i = 0; i < 6; ++i) {
        if (btn == m_clickBtns[i]) {
            btn->setStyleSheet("background-color: #343434;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
            m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #343434;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00067a34
// SYMBOL: _ZN12ShowFileList23slot_click_btn_releasedEv
void ShowFileList::slot_click_btn_released()
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setStyleSheet("background-color: #3E3E3E;border:0px ;font: 20px;border-top-right-radius:5px;border-top-left-radius:5px;border-bottom-right-radius:0px;border-bottom-left-radius:0px;");
        m_bgFrames[i]->setStyleSheet("border:0px solid;background-color: #3E3E3E;color:#FFFFFF;font:16px;border-bottom-right-radius:5px;border-bottom-left-radius:5px;border-top-right-radius:0px;border-top-left-radius:0px;");
    }
}

// ADDRESS: FIRMWAREEXE 0x00068420
// SYMBOL: _ZN12ShowFileList23on_selectCancel_clickedEv
void ShowFileList::on_selectCancel_clicked()
{
    ui->selectBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->pageBar->show();
    ui->selectBar->hide();
    m_bSelectMode = false;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->hide();
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006e174
// SYMBOL: _ZN12ShowFileList19initLocalFileWidgetEv
void ShowFileList::initLocalFileWidget()
{
    ui->localBtn->setStyleSheet("background-image: url(:/res/icon/build/local_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    ui->usbBtn->setStyleSheet("background-image: url(:/res/icon/build/usb.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
    m_fromWhere = 1;
    m_bSubDir = false;
    m_curPath = "";
    initSearchFileList();
}

// ADDRESS: FIRMWAREEXE 0x0006fc48
// SYMBOL: _ZN12ShowFileList19on_listTime_clickedEv
void ShowFileList::on_listTime_clicked()
{
    if (m_sortType == 2)
        m_sortType = 3;
    else
        m_sortType = 2;
    ui->listTimeBtn->setIcon(QIcon(ICON_PATH + "build/charD.png"));
    getDiskFileList(m_diskPath);
    update();
}

// ADDRESS: FIRMWAREEXE 0x0006fd5c
// SYMBOL: _ZN12ShowFileList20on_listChara_clickedEv
void ShowFileList::on_listChara_clicked()
{
    if (m_sortType == 0)
        m_sortType = 1;
    else
        m_sortType = 0;
    ui->listCharaBtn->setIcon(QIcon(ICON_PATH + "build/timeA.png"));
    getDiskFileList(m_diskPath);
    update();
}

// ============================================================
// PlayCameraVideo & NetworkWifi
// ============================================================

class WaitMovieDialog : public QWidget {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad_14[0x28 - 0x14];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class PlayCameraVideo : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    void oneButtonDialogShow(Icon_Type icon, QString msg);
    void slot_copyFinished();
    void slot_copyFail();
};

// ADDRESS: FIRMWAREEXE 0x00178720
// SYMBOL: _ZN15PlayCameraVideo17slot_copyFinishedEv
void PlayCameraVideo::slot_copyFinished()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    oneButtonDialogShow(Icon_Type_Success, tr("Copied"));
}

// ADDRESS: FIRMWAREEXE 0x00178788
// SYMBOL: _ZN15PlayCameraVideo13slot_copyFailEv
void PlayCameraVideo::slot_copyFail()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    oneButtonDialogShow(Icon_Type_Error, tr("Copy failed, please try again."));
}

class NetworkWifi : public QWidget {
public:
    void openOneLabelDialog(QString text);
};

// ADDRESS: FIRMWAREEXE 0x000dc690
// SYMBOL: _ZN11NetworkWifi18openOneLabelDialogE7QString
void NetworkWifi::openOneLabelDialog(QString text)
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    update();
}

// ============================================================
// ShowCameraPicture
// ============================================================

enum ShowCameraImageVideo {
    ShowCameraImageVideo_0 = 0,
    ShowCameraImageVideo_1 = 1
};

struct CameraFileItem {
    uint8_t data[20];
};

struct Ui_ShowCameraPicture {
    uint8_t pad_00[0x18];
    QWidget *w18;          // +0x18
    uint8_t pad_1c[0x30];
    QPushButton *titleBtn; // +0x4c
    QWidget *selectBar;    // +0x50
    uint8_t pad_54[0x0c];
    QWidget *selectBtn;    // +0x60
    QWidget *pageBar;      // +0x64
};

class ShowCameraPicture : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    uint8_t pad_14[0x0c];
    Ui_ShowCameraPicture *ui;         // +0x20
    std::vector<CameraFileItem> m_files; // +0x24 (12B)
    ShowCameraImageVideo m_mode;      // +0x30
    uint8_t pad_34[4];
    QPushButton *m_picBtns[4];        // +0x38
    QCheckBox *m_checkBoxes[4];       // +0x48
    uint8_t pad_58[0x6c - 0x58];
    int m_page;                       // +0x6c
    uint8_t pad_70[0x7c - 0x70];
    bool m_bSelectMode;               // +0x7c

    void initWidgetShow(ShowCameraImageVideo mode);
    void getDiskFileList(QString path, bool flag);
    void pictureBtnStyle();
    void videoBtnStyle();
    void on_select_clicked();
    void on_selectCancel_clicked();
    void showVideoInfo();
    void showAlbumInfo();
};

// ADDRESS: FIRMWAREEXE 0x0016cdcc
// SYMBOL: _ZN17ShowCameraPicture15pictureBtnStyleEv
void ShowCameraPicture::pictureBtnStyle()
{
    for (int i = 0; i < 4; ++i) {
        m_picBtns[i]->setIconSize(QSize(150, 130));
        m_picBtns[i]->setStyleSheet("color:#FFFFFF;background-color: #000000;boder:0px");
    }
}

// ADDRESS: FIRMWAREEXE 0x0016ce3c
// SYMBOL: _ZN17ShowCameraPicture13videoBtnStyleEv
void ShowCameraPicture::videoBtnStyle()
{
    for (int i = 0; i < 4; ++i) {
        m_picBtns[i]->setIcon(QIcon(""));
        m_picBtns[i]->setStyleSheet("color:#FFFFFF;background-color: #000000;boder:0px;background-image: url(:/res/icon/video.png)");
    }
}

// ADDRESS: FIRMWAREEXE 0x0016ceec
// SYMBOL: _ZN17ShowCameraPicture17on_select_clickedEv
void ShowCameraPicture::on_select_clicked()
{
    ui->selectBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    m_bSelectMode = !m_bSelectMode;
    if (m_bSelectMode) {
        for (int i = 0; i < 4; ++i)
            m_checkBoxes[i]->setChecked(false);
        ui->pageBar->hide();
        ui->selectBar->show();
        int count = (int)m_files.size() - m_page * 4;
        count = (count >= 4) ? 4 : count;
        for (int i = 0; i < count; ++i) {
            m_checkBoxes[i]->setVisible(m_picBtns[i]->isVisible());
        }
    } else {
        ui->pageBar->show();
        ui->selectBar->hide();
    }
}

// ADDRESS: FIRMWAREEXE 0x0016d034
// SYMBOL: _ZN17ShowCameraPicture23on_selectCancel_clickedEv
void ShowCameraPicture::on_selectCancel_clicked()
{
    ui->selectBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->pageBar->show();
    ui->selectBar->hide();
    initWidgetShow(m_mode);
}

// ADDRESS: FIRMWAREEXE 0x0017251c
// SYMBOL: _ZN17ShowCameraPicture13showVideoInfoEv
void ShowCameraPicture::showVideoInfo()
{
    ui->w18->hide();
    ui->pageBar->show();
    ui->selectBar->hide();
    videoBtnStyle();
    m_mode = ShowCameraImageVideo_1;
    ui->titleBtn->setText(tr("Videos"));
    getDiskFileList("/data/camera/video", true);
    update();
}

// ADDRESS: FIRMWAREEXE 0x001725e4
// SYMBOL: _ZN17ShowCameraPicture13showAlbumInfoEv
void ShowCameraPicture::showAlbumInfo()
{
    ui->w18->hide();
    m_mode = ShowCameraImageVideo_0;
    ui->pageBar->show();
    ui->selectBar->hide();
    pictureBtnStyle();
    ui->titleBtn->setText(tr("Pictures"));
    getDiskFileList("/data/camera/jpeg", true);
    update();
}

// ============================================================
// Print
// ============================================================

class AutoCloseDialog : public QWidget {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad_14[0x1c - 0x14];
    AutoCloseDialog(QString text, int secs, QWidget *parent = 0);
};

struct EXCLUDE_OBJECT {
    uint8_t data[32];
};

class DrawWidget : public QWidget {
public:
    static DrawWidget *instDrawWidget;
    uint8_t pad_14[0x30 - 0x14];
    DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent = 0);
};

struct PrintSetInfo {
    std::string s0;
    int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
    std::string s1;
    std::string s2;
};

struct Ui_Print {
    uint8_t pad_00[0xc4];
    QLabel *statusLabel;        // +0xc4
    uint8_t pad_c8[0x140 - 0xc8];
    QWidget *infoPage;          // +0x140
    uint8_t pad_144[0x1b0 - 0x144];
    QPushButton *detailsBtn;    // +0x1b0
};

class Print : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    uint8_t pad_14[0x2c - 0x14];
    Ui_Print *ui;                    // +0x2c
    uint8_t pad_30[0x50 - 0x30];
    QMutex m_mutex;                  // +0x50
    uint8_t pad_54[0x65 - 0x54];
    bool m_bPrepared;                // +0x65
    uint8_t pad_66[0x3ec - 0x66];
    PrintSetInfo m_printSetInfo;     // +0x3ec
    QList<EXCLUDE_OBJECT> m_exclude; // +0x424

    void doTranslationLabel();
    void homePrintLeftExtruder();
    void homePrintRightExtruder();
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void on_info_clicked();
    void on_infoAdm_clicked();
    void on_exclude_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0012f0b4
// SYMBOL: _ZN5Print18doTranslationLabelEv
void Print::doTranslationLabel()
{
    ui->detailsBtn->setText(tr("Details"));
}

// ADDRESS: FIRMWAREEXE 0x00130ab0
// SYMBOL: _ZN5Print21homePrintLeftExtruderEv
void Print::homePrintLeftExtruder()
{
    ui->statusLabel->setText(tr("- Printing -"));
}

// ADDRESS: FIRMWAREEXE 0x00130b04
// SYMBOL: _ZN5Print22homePrintRightExtruderEv
void Print::homePrintRightExtruder()
{
    ui->statusLabel->setText(tr("- Printing -"));
}

// ADDRESS: FIRMWAREEXE 0x00131468
// SYMBOL: _ZN5Print15on_info_clickedEv
void Print::on_info_clicked()
{
    if (!m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
    } else {
        ui->infoPage->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x00131538
// SYMBOL: _ZN5Print18on_infoAdm_clickedEv
void Print::on_infoAdm_clicked()
{
    if (!m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
    } else {
        ui->infoPage->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x00131df4
// SYMBOL: _ZN5Print18on_exclude_clickedEv
void Print::on_exclude_clicked()
{
    DrawWidget::instDrawWidget = new DrawWidget(m_exclude, 0);
    DrawWidget::instDrawWidget->show();
}

// ============================================================
// HttpCmdManager
// ============================================================

class HttpCmdManager : public QObject {
public:
    uint8_t pad_08;
    volatile bool m_mqttOnline;      // +0x09
    uint8_t pad_0a[0x14 - 0x0a];
    QMutex m_mutex;                  // +0x14

    bool isMqttOnline();
};

// ADDRESS: FIRMWAREEXE 0x001d58e0
// SYMBOL: _ZN14HttpCmdManager12isMqttOnlineEv
bool HttpCmdManager::isMqttOnline()
{
    QMutexLocker locker(&m_mutex);
    return m_mqttOnline;
}

void _keep_unlock_inline(QMutex &m, std::string &a, const std::string &b)
{
    QMutexLocker locker(&m);
    a = b;
}
