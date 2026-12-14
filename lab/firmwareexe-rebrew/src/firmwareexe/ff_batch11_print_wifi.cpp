#include <QtCore/QCoreApplication>
// TU boundary (consolidation review): mixed-class -O2 Qt-include
// fragment; definitions within each class block are VA-ordered
// (WifiInfo operator= 0xdc54c after connect getter 0xdc534,
// ShowFileList copyFail 0x6a4a4 before copySuccessful 0x6a5ec,
// NetworkWifi trim 0xdc78c before hideOneLableDialog 0xdf9fc;
// -ffunction-sections makes order codegen-neutral, verified by
// rebrew test: 42 anchored, 4 EXACT + 38 RELOC, 0 failures).
// (WifiInfo/Wifi 0xdc23c.., HotPlug 0xcd434.., PreBuild
// 0x99a18.., ShowFileList 0x67988.., NetworkWifi 0xdc690..,
// ShowCameraPicture 0x16cdcc.., PlayCameraVideo 0x178720/0x178788,
// Print 0x12f0b4.., HttpCmdManager 0x1d58e0), all rows
// -O2 -ffunction-sections with real Qt 4.8.6 headers per
// rebrew-functions.toml. Splitting per class into wifi_info.cpp/
// print_ui.cpp/settings_ui.cpp needs a rebrew rehome. Re-probed
// with rebrew 6.154.0: bare `0xVA=<path>` still fails on C++
// methods ("does not define <Class>::<method>", even for the
// current file); `:NAME` works only for plain names (mangled /
// `Class::method` NAMEs rejected, and six rows here are
// scaffold-only with no full toml entry to rebind). Keep as-is
// until rehome binds .cpp methods; do not merge -O0 ffsdk or stub-Qt TUs here
// (different cflags). Print::mainDoPrintSetControl (0x13b028) is
// defined once, anchored in ff_batch8_ui_extra.cpp; see Print block.
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QCheckBox>
#include <QtGui/QIcon>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <list>
#include <memory>
#include <pthread.h>
#include <stdint.h>
#include <string>
#include <cctype>
#include <unistd.h>
#include <vector>

#include <QtCore/QTextStream>

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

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

namespace WIFINAMESPACE {

enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };

class WifiInfo {
public:
    // Canonical order per wifi_info.cpp / ff_batch8_settings_ui.cpp
    // (sizeof 0x24 on ARM32): m_ssid+0x00, m_password+0x04,
    // m_identity+0x08, m_eapMethod+0x0c, m_eapPhase2+0x10,
    // m_locked+0x14, m_signalLevel+0x18, m_wifiMgmt+0x1c,
    // m_connect+0x20. Init-lists below use this declaration order.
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

// Layout s_0@+0x00, pad@+0x04, s_1@+0x0c, s_2@+0x10 per
// ff_batch9_struct_dtors.cpp wifi_ap_t dtor (0x000db7c8); only the
// first string is accessed in this TU, rest kept as sized padding.
struct wifi_ap_t {
    std::string ssid;   // +0x00
    uint8_t pad_04[0x08];
    std::string s_1;    // +0x0c
    std::string s_2;    // +0x10
};

// (SavedWifiItem removed: Wifi dtor @0xd3ca4 destroys +0x28 via
// _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEED1Ev, so the element type
// is wifi_ap_t, not a saved-item struct.)

class Wifi : public QObject {
public:
    // Layout per Wifi ctor @0xd3d9c (string copies to +0x08/+0x0c
    // @0xd3db4/0xd3dbc, strb/str stores @0xd3dd8..0xd3de2,
    // QString shared_null stores @0xd3dd6/0xd3df6) and dtor @0xd3ca4
    // (member destroys in reverse order). Names for the +0x10..+0x18
    // scalar slots are unattested (no metaObject/UI strings in this
    // TU), so they keep neutral type-accurate spellings; none is
    // accessed in this TU, offsets unchanged.
    // Typed split (std::string@+0x08/+0x0c, scalars@+0x10..+0x17,
    // QString@+0x20 per ctor @0xd3d9c) regresses getScanResult to
    // NEAR_MATCHING 155/158B (extra cleanup), verified by rebrew
    // test; pad kept until the cleanup emission matches.
    uint8_t pad_08[0x28 - 0x08];
    QList<wifi_ap_t> m_savedList; // +0x28 (Wifi dtor @0xd3ca4:
                                  // QList<wifi_ap_t>::~QList on
                                  // this+0x28; ctor @0xd3e12 +0x28)
    QTimer *m_wifiTimer;          // +0x2c (ctor: new(24) ->
                                  // QTimer(0) @0xd3e76 stored +0x2c,
                                  // setInterval(30000) @0xd3e7e)
    QMutex m_mutex;               // +0x30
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

// ADDRESS: FIRMWAREEXE 0x000d3f44
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getScanResultERSt4listINS_9wifi_ap_tESaIS2_EE
void WIFINAMESPACE::Wifi::getScanResult(std::list<WIFINAMESPACE::wifi_ap_t> &result)
{
    QMutexLocker locker(&m_mutex);
    result = m_scanResult;
}

// ============================================================
// HotPlug
// ============================================================

// Canonical spellings DEV_ADD/DEV_REMOVE per ff_batch11_mainwindow.cpp,
// moc_main_window.cpp, ff_batch8_singletons.cpp (slot_cameraNotifyEvent
// @0x55618 compares action==0). Third value 2 evidenced by
// HotPlug::emitUsbNotifyEvent immediates (movs r2,#0/#1/#2 before
// usbNotifyEvent @0xce858/0xce992/0xce9d0) and slot_mountfailed
// (movs r2,#2 @0xcd514); stock name for 2 unattested, kept neutral.
enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1,
    DEV_ACTION_2 = 2
};

class HotPlug : public QObject {
public:
    // firmwareExe HotPlug::slot_mountfailed (0xcd4dc) reads the
    // QString d-pointer at this+0xc ([r0,#0xc] then [r3,#8] isEmpty
    // check), i.e. m_devName starts at +0xc: QObject base is 8B
    // (vptr + d_ptr), pthread_t thread id occupies +8 (4B). The
    // constructor stores 0 there, ~HotPlug cancels via +8.
    pthread_t m_thread;    // +8
    QString m_devName;     // +0xc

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

class SerialObject;

struct Ui_PreBuild {
    // btnCopy@+0x08 per flashforge_app_extra.cpp flashCopyButton
    // (loads ui+8); slots +0x20/+0x24 per ff_batch7_extra.cpp
    // doEndUncompress @0x9f494 (setVisible/setEnabled, names
    // unattested). Pointer-sized: offsets/codegen unchanged.
    uint8_t pad_00[0x08];
    QPushButton *btnCopy;         // +0x08
    uint8_t pad_0c[0x0c];
    QPushButton *btnBoxLevel;     // +0x18
    uint8_t pad_1c[0x04];
    QWidget *w20;                 // +0x20
    QWidget *w24;                 // +0x24
};

// Binary TI evidence (firmwareExe .symtab/.rodata): _ZTI8PreBuild,
// _ZTI13ConfirmDialog, _ZTI12ShowFileList, _ZTI15WaitMovieDialog,
// _ZTI15PlayCameraVideo, _ZTI11NetworkWifi, _ZTI17ShowCameraPicture,
// _ZTI15AutoCloseDialog, _ZTI10DrawWidget, _ZTI5Print all have base
// pointer 0x6a17f0 == _ZTI7QDialog (12B OBJECT sec26 .bss), not
// _ZTI7QWidget (32B OBJECT sec26 .bss @0x6a1188). QDialog is empty
// over QWidget in Qt4.8.6, so member
// offsets (+0x14 first field) and emitted code are unchanged.
class PreBuild : public QDialog {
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

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad_14[0x18 - 0x14];
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

// Stock ShowFileList TU owns a file-local copy (_ZL9ICON_PATH, 4B LOCAL
// .bss, e.g. 0x6a18e8 referenced by on_listTime_clicked); no GLOBAL
// _Z9ICON_PATH exists in .symtab (173 local copies). Keep file-local,
// as in ff_batch11_moreinfo.cpp.
static QString ICON_PATH;

// Field names are Ui_ShowFileList::setupUi (0x72d24) objectNames
// stored at these offsets (setObjectName strings): +0x7c groupBox,
// +0x84 listChara, +0x88 listTime, +0x8c groupBox2, +0x9c selectAllBtn,
// +0xa4 local, +0xa8 usb. Prior spellings (pageBar/listTimeBtn/
// listCharaBtn/selectBar/selectBtn/localBtn/usbBtn) had the first
// two button names swapped vs setupUi; on_listTime/on_listChara
// loads (+0x84/+0x88 in binary) follow the binary, not the slot name.
struct Ui_ShowFileList {
    uint8_t pad_00[0x7c];
    QWidget *groupBox;       // +0x7c (was pageBar)
    uint8_t pad_80[4];
    QPushButton *listChara;  // +0x84 (was listTimeBtn)
    QPushButton *listTime;   // +0x88 (was listCharaBtn)
    QWidget *groupBox2;      // +0x8c (was selectBar)
    uint8_t pad_90[0x0c];
    QWidget *selectAllBtn;   // +0x9c (was selectBtn)
    uint8_t pad_a0[4];
    QWidget *local;          // +0xa4 (was localBtn)
    QWidget *usb;            // +0xa8 (was usbBtn)
};

class ShowFileList : public QDialog {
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
    void copySuccessful();
    void copyFail();
    void sig_copySuccessful();
    void sig_copyFail();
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
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->groupBox->show();
    ui->groupBox2->hide();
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
    ui->local->setStyleSheet("background-image: url(:/res/icon/build/local_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    ui->usb->setStyleSheet("background-image: url(:/res/icon/build/usb.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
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
    ui->listChara->setIcon(QIcon(ICON_PATH + "build/charD.png"));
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
    ui->listTime->setIcon(QIcon(ICON_PATH + "build/timeA.png"));
    getDiskFileList(m_diskPath);
    update();
}

// ADDRESS: FIRMWAREEXE 0x0006a4a4
// SYMBOL: _ZN12ShowFileList8copyFailEv
void ShowFileList::copyFail()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bSubDir = false;
    m_bPreBuildCopy = false;
    m_curPath = "";
    sig_copyFail();
}

// ADDRESS: FIRMWAREEXE 0x0006a5ec
// SYMBOL: _ZN12ShowFileList14copySuccessfulEv
void ShowFileList::copySuccessful()
{
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_bPreBuildCopy = false;
    sig_copySuccessful();
}


// ============================================================
// PlayCameraVideo & NetworkWifi
// ============================================================

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad_14[0x28 - 0x14];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    void oneButtonDialogShow(Icon_Type icon, QString msg);
    void slot_copyFinished();
    void slot_copyFail();
};

class NetworkWifi : public QDialog {
public:
    static NetworkWifi *instNetworkWifi;
    // Ui_NetworkWifi::setupUi (0xe3acc) stores objectName "widgetPage"
    // at ui+0x14; hideOneLableDialog (0xdf9fc) loads [this+0x14] then
    // [ui+0x14] and calls setVisible (vtable +0x34).
    struct Ui {
        uint8_t pad_00[0x14];
        QWidget *widgetPage; // +0x14 (was w14)
    };
    Ui *ui;             // +0x14 (QWidget base is 0x14 bytes here:
                        // vptr/d-ptr + pad as in sibling stub classes)
    uint8_t pad_18[0x24 - 0x18];
    // +0x18/+0x1c: two QString members per ctor @0xdd068 (stores
    // QStringData singleton ptr + refcount++). Kept as pad: real
    // QString here regresses hideOneLableDialog to NEAR_MATCHING
    // 92/94B (extra cleanup), verified by rebrew test.
    // NetworkWifi ctor (0xdd038) stores Config::getWifiStationStatus()
    // here (dd41c/dd4fe) and 1 when that status is 0; hideOneLableDialog
    // and getWifiScanResult (0xe1be4) bail when it == 1. Named after
    // that evidenced source (ff_batch8_config_get.cpp
    // Config::getWifiStationStatus / m_wifiStationStatus); int: ctor
    // widens the bool return (ldrb @0xf09f6) to a full-word store.
    int m_wifiStationStatusCache; // +0x24 (was m_field24)
    uint8_t pad_28[0x3c - 0x28];
    WIFINAMESPACE::WifiInfo m_info; // +0x3c (ctor add r4,#0x3c -> WifiInfo C1
                        // @0xdc23c; ff_batch8_settings_ui.cpp canonical)
    QTimer *m_wifiTimer; // +0x60 (ctor: new(24) -> QTimer(0)
                        // @0xdd372 stored +0x60, setInterval(600)
                        // @0xdd388; timerOut @0xe1416 stops it)
    WIFINAMESPACE::Wifi *m_wifi; // +0x64 (ctor copies MainWindow
                        // +0x1b0 Wifi* @0xdd2b2; settings_ui.cpp m_wifi)
    // +0x68..+0x6c: five bool flags zeroed by the ctor
    // (@0xdd302..0xdd342) and used as state bits below; no more
    // specific name is attested in the binary for any of them.
    bool m_flag68;      // +0x68 (closeMovieDialog @0xdfa5c
                        // early-outs while set; getWifiScanResult
                        // @0xe1d74 clears it; on_switchWifi_clicked
                        // @0xe2cc2 sets it before wifiStaStart)
    bool m_flag69;      // +0x69 (startSearchWifi @0xdd634 bails
                        // while set, sets it @0xdd652)
    bool m_flag6a;      // +0x6a (timerOut @0xe1418 clears it
                        // while stopping m_wifiTimer; itemDoClicked
                        // @0xe34c4 reads it)
    bool m_flag6b;      // +0x6b (timerOut @0xe1420: if set, clear
                        // and return before itemClicked)
    bool m_flag6c;      // +0x6c (set by getShowList/showList/
                        // closeMovieDialog after a list refresh;
                        // itemClicked @0xe0a16 bails while set)
    uint8_t pad_6d[0x70 - 0x6d];
    int m_curPage;      // +0x70 (ctor 0 @0xdd2ae; on_up_pressed
                        // @0xe00be: if >0, -- and getShowList(page);
                        // on_down_pressed @0xe15ce: if < pageCount-1,
                        // ++; showList logs it after
                        // "[DEBUG] button at row=" @0xdedb6)
    int m_perPage;      // +0x74 (ctor stores 6 @0xdd1dc;
                        // getShowList @0xddcae uses it as the
                        // page size: pageCount = size/perPage + 1)
    int m_wifiListSize; // +0x78 (getShowList @0xddcc2 stores the
                        // scan-list size; ctor 0 @0xdd2b0)
    int m_pageCount;    // +0x7c (ctor stores 1 @0xdd2b4; getShowList
                        // @0xddcd2 stores size/perPage+1; showList
                        // logs it after " pageCount=" @0xdedd8;
                        // hideOneLableDialog @0xdfa1e branches <=1)
    QList<WIFINAMESPACE::WifiInfo *> m_showList; // +0x80 (ctor:
                        // new(36) -> WifiInfo(4-arg) @0xdd2cc stored
                        // +0x80, deleted by dtor @0xe18d6; getShowList
                        // @0xddd10 appends QList<WifiInfo*>::append
                        // of element pointers from the +0x28 list)
    int m_connectState; // +0x84 (ctor 0 @0xdd2f8; closeKeyboard
                        // @0xdc754 zeroes it; handleReceiveData
                        // @0xe2106 branches on 1/2; onAddOtherNetworkClicked
                        // @0xe02f4 stores r3)

    void openOneLabelDialog(QString text);
    void showList();
    void hideOneLableDialog();
    std::string trim(const std::string &str);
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

// ADDRESS: FIRMWAREEXE 0x000dc78c
// SYMBOL: _ZN11NetworkWifi4trimERKSs
std::string NetworkWifi::trim(const std::string &str)
{
    if (str.empty()) {
        return str;
    }
    std::string::const_iterator first = str.begin();
    while (first != str.end() && std::isspace(static_cast<unsigned char>(*first))) {
        ++first;
    }
    std::string::const_iterator last = str.end();
    while ((last - 1) - first > 0 && std::isspace(static_cast<unsigned char>(*(last - 1)))) {
        --last;
    }
    return std::string(first, last);
}

// ADDRESS: FIRMWAREEXE 0x000df9fc
// SYMBOL: _ZN11NetworkWifi18hideOneLableDialogEv
void NetworkWifi::hideOneLableDialog()
{
    // Stock networkWifi.cpp TU: instNetworkWifi (_ZN11NetworkWifi15instNetworkWifiE
    // @0x6a1e2c, 4B GLOBAL .bss sec26) sits 16B after the file-local
    // ICON_PATH QString (_ZL9ICON_PATH @0x6a1e1c, 4B LOCAL .bss);
    // reference encodes the load as [ICON_PATH,#16]. Load-bearing:
    // spelling via the typed static emits [inst,#0] (93/94B NEAR,
    // verified rebrew test --instructions) vs stock relocation;
    // keep the ICON_PATH-relative form until rebrew can prove the
    // two symbols adjacent (they are, per .symtab above).
    NetworkWifi **instSlot = reinterpret_cast<NetworkWifi **>(reinterpret_cast<char *>(&ICON_PATH) + 16);
    if (*instSlot == 0)
        return;
    if (m_wifiStationStatusCache == 1)
        return;
    showList();
    sleep(1);
    if (m_pageCount <= 1)
        ui->widgetPage->setVisible(false);
    else
        ui->widgetPage->setVisible(true);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        delete w;
    }
    QCoreApplication::processEvents();
}


// ============================================================
// ShowCameraPicture
// ============================================================

// Canonical names per camera_ui.cpp ShowCameraImageVideo
// (ShowCamera_Image/Video); values 0/1 verified there by
// showVideoInfo/showAlbumInfo assignments in this TU.
enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};

struct CameraFileItem {
    uint8_t data[20];
};

// Field names are Ui_ShowCameraPicture::setupUi (0x174da0) objectNames:
// +0x18 back, +0x4c widgetTip, +0x50 groupBox2, +0x60 selectAllBtn,
// +0x64 groupBox. showVideoInfo (0x17251c) loads ui+0x18/+0x4c/+0x50/
// +0x64 in that order (hide/setText("Videos")/hide/show).
struct Ui_ShowCameraPicture {
    uint8_t pad_00[0x18];
    QWidget *back;         // +0x18 (was w18; hide() in showVideoInfo/showAlbumInfo)
    uint8_t pad_1c[0x30];
    QPushButton *widgetTip;// +0x4c (was titleBtn; setText tr("Videos"/"Pictures") target is a QPushButton-typed load slot, objectName widgetTip)
    QWidget *groupBox2;    // +0x50 (was selectBar)
    uint8_t pad_54[0x0c];
    QWidget *selectAllBtn; // +0x60 (was selectBtn)
    QWidget *groupBox;     // +0x64 (was pageBar)
};

class ShowCameraPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    uint8_t pad_14[0x0c];
    // +0x18 QList<QString> m_selectedList per camera_ui.cpp canonical
    // (initWidgetShow add r0,#0x18 -> QList::clear). Kept as pad here:
    // real QList regresses all 6 ShowCameraPicture rows to
    // NEAR_MATCHING (dtor/cleanup emission), verified by rebrew test.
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
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    m_bSelectMode = !m_bSelectMode;
    if (m_bSelectMode) {
        for (int i = 0; i < 4; ++i)
            m_checkBoxes[i]->setChecked(false);
        ui->groupBox->hide();
        ui->groupBox2->show();
        int count = (int)m_files.size() - m_page * 4;
        count = (count >= 4) ? 4 : count;
        for (int i = 0; i < count; ++i) {
            m_checkBoxes[i]->setVisible(m_picBtns[i]->isVisible());
        }
    } else {
        ui->groupBox->show();
        ui->groupBox2->hide();
    }
}

// ADDRESS: FIRMWAREEXE 0x0016d034
// SYMBOL: _ZN17ShowCameraPicture23on_selectCancel_clickedEv
void ShowCameraPicture::on_selectCancel_clicked()
{
    ui->selectAllBtn->setStyleSheet("border:0px;background-image: url(:/res/icon/build/select.png);background-repeat: no-repeat;background-position: center;");
    ui->groupBox->show();
    ui->groupBox2->hide();
    initWidgetShow(m_mode);
}

// ADDRESS: FIRMWAREEXE 0x0017251c
// SYMBOL: _ZN17ShowCameraPicture13showVideoInfoEv
void ShowCameraPicture::showVideoInfo()
{
    ui->back->hide();
    ui->groupBox->show();
    ui->groupBox2->hide();
    videoBtnStyle();
    m_mode = ShowCamera_Video;
    ui->widgetTip->setText(tr("Videos"));
    getDiskFileList("/data/camera/video", true);
    update();
}

// ADDRESS: FIRMWAREEXE 0x001725e4
// SYMBOL: _ZN17ShowCameraPicture13showAlbumInfoEv
void ShowCameraPicture::showAlbumInfo()
{
    ui->back->hide();
    m_mode = ShowCamera_Image;
    ui->groupBox->show();
    ui->groupBox2->hide();
    pictureBtnStyle();
    ui->widgetTip->setText(tr("Pictures"));
    getDiskFileList("/data/camera/jpeg", true);
    update();
}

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

// ============================================================
// Print
// ============================================================

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad_14[0x1c - 0x14];
    AutoCloseDialog(QString text, int secs, QWidget *parent = 0);
};

// Layout s_0@+0x00, pad@+0x04, s_1@+0x14 (0x18B total) per
// ff_batch9_struct_dtors.cpp EXCLUDE_OBJECT dtor (0x00150340).
struct EXCLUDE_OBJECT {
    std::string s_0;    // +0x00
    uint8_t pad_04[0x10];
    std::string s_1;    // +0x14
};

class DrawWidget : public QDialog {
public:
    static DrawWidget *instDrawWidget;
    uint8_t pad_14[0x30 - 0x14];
    DrawWidget(QList<EXCLUDE_OBJECT> list, QWidget *parent = 0);
};

// Layout s_0@+0x00, u0..u10@+0x04..+0x2c, s_1@+0x30, s_2@+0x34
// (0x38B total) per ff_batch9_struct_dtors.cpp PrintSetInfo dtor
// (0x00150254) and ff_batch8_settings_ui.cpp canonical spelling
// (s0, 11 ints, s1, s2). No field in the u-region is accessed in
// this TU, so codegen is unchanged vs the prior byte-pad spelling.
struct PrintSetInfo {
    std::string s_0;    // +0x00
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10; // +0x04..+0x2c
    std::string s_1;    // +0x30
    std::string s_2;    // +0x34
};

// Field names are Ui_Print::setupUi (0x148ec0) objectNames stored at
// these offsets: +0x98 before, +0xc4 status, +0x140 widgetTwo,
// +0x1b0 back (retranslateUi/doTranslationLabel setText "Details" on
// ui+0x1b0). Prior spellings beforeM114Label/statusLabel/infoPage/
// detailsBtn described use, not the ui member names.
struct Ui_Print {
    uint8_t pad_00[0x98];
    QLabel *before;           // +0x98 (was beforeM114Label)
    uint8_t pad_9c[0xc4 - 0x9c];
    QLabel *status;           // +0xc4 (was statusLabel)
    // Canonical print_ui.cpp Ui_Print (setupUi @0x148ec0 objectNames +
    // allocation ctor types: QToolButton/QLabel). Types/names only;
    // offsets unchanged, no field below accessed in this TU except
    // back (+0x1b0, doTranslationLabel loads [ui+0x1b0]).
    uint8_t pad_c8[0xd0 - 0xc8];
    QToolButton *exclude;     // +0xd0 (was btnExclude)
    uint8_t pad_d4[0xe8 - 0xd4];
    QToolButton *step4;       // +0xe8 (was stepIcon_e8)
    QLabel *line;             // +0xec (was pad_ec)
    QLabel *step1_tip;        // +0xf0 (was stepLabel1)
    QLabel *step2_tip;        // +0xf4 (was stepLabel2)
    QLabel *step3_tip;        // +0xf8 (was stepLabel3)
    QLabel *step4_tip;        // +0xfc (was stepLabel4)
    QLabel *line2;            // +0x100 (was pad_100)
    QLabel *line3;            // +0x104 (was stepLine_104)
    uint8_t pad_108[0x0c];
    QToolButton *led;         // +0x114 (was btnLed)
    uint8_t pad_118[0x04];
    QLabel *fan;              // +0x11c (was tvocLabel)
    uint8_t pad_120[0x140 - 0x120];
    QWidget *widgetTwo;       // +0x140 (was infoPage)
    uint8_t pad_144[0x164 - 0x144];
    QLabel *labelLayerTotal;  // +0x164 (was labelLayer)
    uint8_t pad_168[0x1b0 - 0x168];
    QToolButton *back;        // +0x1b0 (was detailsBtn; QPushButton)
};

class Print : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    // Pad splits per canonical print_ui.cpp Print (same offsets; no
    // added member is accessed in this TU, so codegen is unchanged).
    QTimer *m_recoveryTimer;         // +0x14 (print_ui.cpp)
    uint8_t pad_18[0x2c - 0x18];
    Ui_Print *ui;                    // +0x2c
    uint8_t pad_30[0x50 - 0x30];
    QMutex m_mutex;                  // +0x50
    uint8_t pad_54[0x60 - 0x54];
    SerialObject *m_serial;          // +0x60 (print_ui.cpp)
    uint8_t pad_64[0x65 - 0x64];
    bool m_bPrepared;                // +0x65
    uint8_t pad_66[0x98 - 0x66];
    bool m_autoCalibEveryPrint;      // +0x98 (print_ui.cpp)
    bool m_detailShown;              // +0x99 (print_ui.cpp)
    uint8_t pad_9a[0xa5 - 0x9a];
    bool m_dataReply;                // +0xa5 (print_ui.cpp)
    // Canonical vs print_ui.cpp Print layout / doAutoCalibrationComplete
    // (0x13432c) OR-branch; unused in this TU, offset-identical rename.
    bool m_autoCalibClose_a6;        // +0xa6 (was m_flagA6)
    bool m_autoCalibClose_a7;        // +0xa7 (was m_flagA7)
    bool m_autoCalibClose_a8;        // +0xa8 (was m_flagA8)
    uint8_t pad_a9[0xb0 - 0xa9];
    QMovie *m_tvocMovie;             // +0xb0 (print_ui.cpp)
    bool m_tvocOrangeShown;          // +0xb4 (print_ui.cpp)
    bool m_tvocGreenShown;           // +0xb5 (print_ui.cpp)
    uint8_t pad_b6[0xb8 - 0xb6];
    int m_speed;                     // +0xb8 (print_ui.cpp)
    float m_zOffset;                 // +0xbc (print_ui.cpp)
    float m_zOffsetBase;             // +0xc0 (mainDoPrintSetControl only;
                                     //      print_ui.cpp pad6 region)
    uint8_t pad_c4[0x100 - 0xc4];
    int m_progressValue;             // +0x100 (print_ui.cpp)
    uint8_t pad_104[0x110 - 0x104];
    int m_printStatus;               // +0x110 (print_ui.cpp)
    uint8_t pad_114[0x3dc - 0x114];
    float m_coolFan;                 // +0x3dc (print_ui.cpp)
    uint8_t pad_3e0[0x01];
    bool m_coolFanFlag;              // +0x3e1 (print_ui.cpp)
    uint8_t pad_3e2[0x02];
    float m_chamberFan;              // +0x3e4 (print_ui.cpp)
    bool m_chamberFanFlag;           // +0x3e8 (print_ui.cpp)
    uint8_t pad_3e9[0x3ec - 0x3e9];
    PrintSetInfo m_printSetInfo;     // +0x3ec
    QList<EXCLUDE_OBJECT> m_exclude; // +0x424

    void doTranslationLabel();
    void homePrintLeftExtruder();
    void homePrintRightExtruder();
    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void resetZOffset();
    void resetSpeed();
    void resetChamberFan();
    void resetCoollingFan();
    void mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan);
    void on_info_clicked();
    void on_infoAdm_clicked();
    void on_exclude_clicked();
    void slot_beforeM114(QString file);
};

// ADDRESS: FIRMWAREEXE 0x0012f0b4
// SYMBOL: _ZN5Print18doTranslationLabelEv
void Print::doTranslationLabel()
{
    ui->back->setText(tr("Details"));
}

// ADDRESS: FIRMWAREEXE 0x00130ab0
// SYMBOL: _ZN5Print21homePrintLeftExtruderEv
void Print::homePrintLeftExtruder()
{
    ui->status->setText(tr("- Printing -"));
}

// ADDRESS: FIRMWAREEXE 0x00130b04
// SYMBOL: _ZN5Print22homePrintRightExtruderEv
void Print::homePrintRightExtruder()
{
    ui->status->setText(tr("- Printing -"));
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
        ui->widgetTwo->show();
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
        ui->widgetTwo->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x00131df4
// SYMBOL: _ZN5Print18on_exclude_clickedEv
void Print::on_exclude_clicked()
{
    DrawWidget::instDrawWidget = new DrawWidget(m_exclude, 0);
    DrawWidget::instDrawWidget->show();
}

// ADDRESS: FIRMWAREEXE 0x00135670
// SYMBOL: _ZN5Print15slot_beforeM114E7QString
void Print::slot_beforeM114(QString file)
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << file;
    ui->before->setText(file);
    update();
}

// Print::mainDoPrintSetControl (0x0013b028,
// _ZN5Print21mainDoPrintSetControlEfiii): single definition is the
// format-3 anchored copy in ff_batch8_ui_extra.cpp (same -O2 Print
// TU; offsets +0xb8/+0xbc/+0xc0/+0x3dc/+0x3e4 per print_ui.cpp). The
// former unanchored duplicate body here is removed: duplicate-VA
// definitions across TUs are the fragmentation this consolidation
// eliminates. Rehoming the anchor to this Qt-header TU remains
// blocked (rebrew source rehome refuses C++ method definitions:
// "does not define Print::mainDoPrintSetControl", probed) and needs
// rebrew-functions.toml in scope; declaration above retained.

// ============================================================
// HttpCmdManager
// ============================================================

// Layout mirrors ff_batch10_net_cloud.cpp HttpCmdManager:
// m_stop@+0x08, m_mqttOnline@+0x09, m_mutex@+0x14. isMqttOnline()
// reads m_mqttOnline under m_mutex exactly as in ff_batch10_net_cloud.cpp.
// m_mqttOnline stays volatile: target emits `ldrb`+`uxtb` for the read
// (verified via rebrew --instructions); dropping volatile changes codegen.
class HttpCmdManager : public QObject {
public:
    bool m_stop;                     // +0x08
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
