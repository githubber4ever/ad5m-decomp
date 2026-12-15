#include <QtCore/QCoreApplication>
// TU boundary (consolidation review): mixed-class -O2 Qt-include
// fragment, class-owned clusters (ORIGINAL TU / VA range inlined
// per-cluster below: WifiInfo wifiinfo.cpp, HotPlug hotPlug.cpp,
// PreBuild preBuild.cpp, ShowFileList showFileList.cpp,
// NetworkWifi networkWifi.cpp, PlayCameraVideo
// playCameraVideo.cpp, ShowCameraPicture showCameraPicture.cpp, Print print.cpp,
// HttpCmdManager HttpCmdManager.cpp); definitions within each
// class block are VA-ordered
// (WifiInfo 0xdc23c..0xdc54c ascending; ShowFileList
// 0x67988..0x6fd5c ascending in file order: slot_click_btn_pressed
// 0x67988, slot_click_btn_released 0x67a34, on_selectCancel 0x68420,
// copyFail 0x6a4a4, copySuccessful 0x6a5ec, initLocalFileWidget
// 0x6e174, on_listTime 0x6fc48, on_listChara 0x6fd5c; NetworkWifi
// 0xdc690..0xdf9fc ascending: openOneLabelDialog 0xdc690, trim
// 0xdc78c, hideOneLableDialog 0xdf9fc; Wifi getScanResult 0xd3f44
// before qt_static_metacall 0x269b94 with unanchored moc emitters
// between them; -ffunction-sections makes order codegen-neutral,
// verified by rebrew test: 44 anchored, 4 EXACT + 40 RELOC,
// 0 failures).
// Class-split consolidation remains blocked: re-probed 2026-12-15
// with rebrew 6.154.0, bare `rehome 0xVA=<path>` still refuses every
// C++ method here ("does not define <Class>::<method>", even for
// this owning file, e.g. WifiInfo::ssid 0xdc4ec, Print::
// doTranslationLabel 0x12f0b4) and `binding rebind` refuses paths
// outside its discovery roots, so no VA can move to wifi_info.cpp/
// print_ui.cpp/settings_ui.cpp without corrupting symbol rows.
// Cross-file consolidation of this TU (or ff_batch9_app_o2c.cpp)
// also needs a destination file outside this file's binding store:
// rebrew-functions.toml rows for these VAs still name this batch
// file, and rehome (above) cannot retarget them, so creating a
// class-owned .cpp here would leave duplicate/stale bindings.
// Keep this mixed TU until rebrew binds .cpp methods by mangled
// symbol; do not merge -O0 ffsdk or stub-Qt TUs here (different
// cflags).
// (WifiInfo/Wifi 0xdc23c.., HotPlug 0xcd434.., PreBuild
// 0x99a18.., ShowFileList 0x67988.., NetworkWifi 0xdc690..,
// ShowCameraPicture 0x16cdcc.., PlayCameraVideo 0x178720/0x178788,
// Print 0x12f0b4.., HttpCmdManager 0x1d58e0), all rows
// -O2 -ffunction-sections with real Qt 4.8.6 headers per
// rebrew-functions.toml. The six formerly scaffold-only rows here
// (operator= 0xdc54c, copyFail/copySuccessful, trim/
// hideOneLableDialog, slot_beforeM114) test RELOC via this file but
// have no file= binding row yet (8 anchors lack one: those six plus
// Wifi::qt_static_metacall 0x269b94 and Print::qt_static_metacall
// 0x26ba1c; toml rows carry cflags/status only, see
// rebrew-functions.toml) -- do not cite them as bound rows.
// Weak/library symbols emitted by this TU against staged Qt 4.8.6
// headers (LIBRARY audit 2026-12-15, rebrew 6.154.0: `match-lib
// --dry-run --cflags "<base> -O2 -ffunction-sections
// -I../../build/upstream-libs/qt-4.8.6/include"` on this TU: 52
// matched, 4 EXACT + 48 RELOC, 5,688B; toolchain-archive probes
// libstdc++.a 5/170B, libgcc.a 0, upstream zlib 29/-O3,
// libqrencode 32/-O2, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC
// already LIBRARY) stay LIBRARY in toml, never FUNCTION here:
// e.g. QStringD1 0x3ca10, QList<QString> D2/detach_helper/free,
// QMutex::unlockInline 0x432d0 (Qt 4.8.6, toml kind=LIBRARY
// verified) and std::string _M_dispose part @0x3288c (toml
// kind=LIBRARY but note="boost 1.58.0" is stale: libstdc++ 4.9.4
// _Rep clone, cf. ff_batch9_polish.cpp; toml owner to retag).
// Two emitted weak helpers have NO toml row at any VA (verified
// 2026-12-15): std::_List_base<wifi_ap_t>::_M_clear @0xdb9c8
// (libstdc++ GCC 4.9.4) and QList<EXCLUDE_OBJECT> D1 @0x1503e4
// (Qt 4.8.6 template); both stay unmatched sourceless until the
// toml lane runs `match-lib --apply` for them -- do not cite
// them as LIBRARY rows. EXCLUDE_OBJECT D1 @0x150340 is
// first-party FUNCTION (defined in ff_batch9_struct_dtors.cpp,
// toml file= that TU), distinct from the QList template above.
// Print::mainDoPrintSetControl (0x13b028) is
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
#include <QtGui/QProgressBar>
#include <QtGui/QFrame>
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
// Offset pins (sizeof 0x24 per wifi_info.cpp canonical order).
typedef char WifiInfo_ssid_at_0x00[__builtin_offsetof(WifiInfo, m_ssid) == 0x00 ? 1 : -1];
typedef char WifiInfo_identity_at_0x08[__builtin_offsetof(WifiInfo, m_identity) == 0x08 ? 1 : -1];
typedef char WifiInfo_locked_at_0x14[__builtin_offsetof(WifiInfo, m_locked) == 0x14 ? 1 : -1];
typedef char WifiInfo_connect_at_0x20[__builtin_offsetof(WifiInfo, m_connect) == 0x20 ? 1 : -1];
typedef char WifiInfo_size_0x24[(sizeof(WifiInfo) == 0x24) ? 1 : -1];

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
    // _ZN13WIFINAMESPACE4Wifi16staticMetaObjectE @0x3d8d20 (16B
    // .rodata sec15); _ZTVN13WIFINAMESPACE4WifiE @0x3d9028 (56B)
    // slots 0-4 moc/D1/D0. Declaration-only (sole def in moc TU).
    // NOTE: adding virtual overrides here regresses ShowFileList::
    // copyFail to SIZE_MISMATCH 153/328B (verified 2026-12-14);
    // keep staticMetaObject naming only until that TU interaction
    // is understood. inst/globals unchanged.
    static const QMetaObject staticMetaObject;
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
    void evt_wificonnecting(QString _t1);
    void evt_wificonnect_success(QString _t1);
    void evt_wificonnect_failed(QString _t1);
    void evt_wifidisconnect(QString _t1);
    void evt_delay_start();
    void emitScanFinished(int _t1);
    void sigWifiNoNet(bool _t1);
    void send_evt_wificonnecting(QString);
    void send_evt_wificonnect_success(QString);
    void send_evt_wificonnect_failed(QString);
    void send_evt_wifidisconnect(QString);
    void send_evt_delay_start();
    void slt_dhcp_check();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

} // namespace WIFINAMESPACE

// --- WifiInfo bodies (wifiinfo.cpp, 0x000dc23c..0x000dc54c) ---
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

// --- Wifi::getScanResult body (Wifi.cpp, 0x000d3f44) ---
// ADDRESS: FIRMWAREEXE 0x000d3f44
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getScanResultERSt4listINS_9wifi_ap_tESaIS2_EE
void WIFINAMESPACE::Wifi::getScanResult(std::list<WIFINAMESPACE::wifi_ap_t> &result)
{
    QMutexLocker locker(&m_mutex);
    result = m_scanResult;
}

// Signal emitter bodies (moc_Wifi.cpp, unanchored here: owned by
// moc_ui_signals.cpp; defined in this TU so -O2 inlines the
// activate() call into qt_static_metacall as in firmwareExe).
void WIFINAMESPACE::Wifi::evt_wificonnecting(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
void WIFINAMESPACE::Wifi::evt_wificonnect_success(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
void WIFINAMESPACE::Wifi::evt_wificonnect_failed(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
void WIFINAMESPACE::Wifi::evt_wifidisconnect(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
void WIFINAMESPACE::Wifi::evt_delay_start()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}
void WIFINAMESPACE::Wifi::emitScanFinished(int _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
void WIFINAMESPACE::Wifi::sigWifiNoNet(bool _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// ADDRESS: FIRMWAREEXE 0x00269b94
// SYMBOL: _ZN13WIFINAMESPACE4Wifi18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void WIFINAMESPACE::Wifi::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Wifi *_t = static_cast<Wifi *>(_o);
        switch (_id) {
        case 0: _t->evt_wificonnecting((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->evt_wificonnect_success((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->evt_wificonnect_failed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->evt_wifidisconnect((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 4: _t->evt_delay_start(); break;
        case 5: _t->emitScanFinished((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->sigWifiNoNet((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 7: _t->send_evt_wificonnecting((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 8: _t->send_evt_wificonnect_success((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 9: _t->send_evt_wificonnect_failed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 10: _t->send_evt_wifidisconnect((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 11: _t->send_evt_delay_start(); break;
        case 12: _t->slt_dhcp_check(); break;
        default: ;
        }
    }
}

// ============================================================
// HotPlug (hotPlug.cpp)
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
    // _ZN7HotPlug16staticMetaObjectE @0x3d8258 (16B .rodata sec15);
    // _ZTV7HotPlug @0x3d8380 (56B) slots 0-4 moc/D2/D0. Decl-only.
    static const QMetaObject staticMetaObject;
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

// --- HotPlug bodies (hotPlug.cpp, 0x000cd434..0x000cd4dc) ---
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
// PreBuild (preBuild.cpp)
// ============================================================

// Canonical ShowFilesFromWhere (include/classes/ShowFileList.h /
// PreBuild.h guarded enum; ff_batch10_ui_core.cpp staged value):
// SHOW_FILES_LOCAL attested there, other enumerators unattested.
#ifndef REBREW_SHOW_FILES_FROM_WHERE_DEFINED
#define REBREW_SHOW_FILES_FROM_WHERE_DEFINED 1
enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};
#endif

class SerialObject;

struct Ui_PreBuild {
    // Ui_PreBuild::setupUi @0xa0c60 stores + PLT ctors + objectNames:
    // +0x00 "dataWidget" QWidgetC1, +0x04 "picture" QLabelC1,
    // +0x08 "copy" QToolButtonC1, +0x0c "print"/+0x10 "remove"/
    // +0x14 "close" QToolButtonC1, +0x18 "boxLevel" QToolButtonC1
    // (PLT 0x2efc8, str [ui,#24] @0xa113e, string @0x3a2304),
    // +0x1c "btnBoxLevel" QPushButtonC1 (PLT 0x322c8, str [ui,#28]
    // @0xa11d8, string @0x3a2260), +0x20 "up"/+0x24 "down"
    // QToolButtonC1 (str @0xa1274/@0xa1324, strings @0x39edf8/
    // @0x62b840). Rectifies former btnCopy@+0x08 (no such
    // objectName; flashCopyButton loads ui+8 = copy) and
    // btnBoxLevel@+0x18 (real slot +0x1c; on_btnBoxLevel_clicked
    // @0x9a028 loads [ui,#24]=+0x18, i.e. boxLevel). Pointer-sized,
    // offsets/codegen unchanged; setStyleSheet via QToolButton*
    // resolves to same QWidget PLT as QPushButton* did.
    QWidget *dataWidget;     // +0x00
    QLabel *picture;         // +0x04
    QToolButton *copy;       // +0x08 (was btnCopy)
    QToolButton *print;      // +0x0c
    QToolButton *remove;     // +0x10
    QToolButton *close;      // +0x14
    QToolButton *boxLevel;   // +0x18 (was btnBoxLevel)
    QPushButton *btnBoxLevel; // +0x1c (real btnBoxLevel slot)
    QToolButton *up;         // +0x20 (was w20; doEndUncompress @0x9f494)
    QToolButton *down;       // +0x24 (was w24)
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
    // _ZN8PreBuild16staticMetaObjectE @0x3d7648 (16B .rodata sec15);
    // _ZTV8PreBuild @0x3d7928 (264B) slots 0-4 moc/D2/D0. Decl-only.
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~PreBuild();
    static PreBuild *instPreBuild;
    Ui_PreBuild *ui;                 // +0x14
    // Canonical PreBuild.h (ctor @0x9affc): arg1 fromWhere str
    // [r5,#0x18] @0x9b02e, QString shared_null stores +0x20/+0x24
    // @0x9b04c/@0x9b060. Typed spellings replace pad_18/pad_20 at
    // identical offsets/sizes; no body in this TU touches them,
    // so codegen is unchanged.
    ShowFilesFromWhere m_fromWhere; // +0x18 (ctor arg1; canonical PreBuild.h type, same 4B width)
    QString m_filePath;              // +0x1c
    QString m_qstr20;                // +0x20
    QString m_qstr24;                // +0x24
    int m_count;                     // +0x28 (ff_batch7_extra.cpp
                                     // PreBuild::doEndUncompress
                                     // @0x9f494: m_count>1 gates
                                     // ui->up/down; getFileInfo
                                     // _ZN8PreBuild11getFileInfoEv)
    // Canonical PreBuild.h: QMapData* d slot +0x2c (shared_null
    // 0x6a15d8 @0x9b07c), int -1 @+0x64 (@0x9b210), QString
    // shared_null slots +0x68..+0x74 (@0x9b094-@0x9b0d0). Same
    // offsets/sizes as pad_2c; untouched here, codegen unchanged.
    void *m_qmapData2c;              // +0x2c (QMapData* d; 4B slot)
    uint8_t pad_30[0x64 - 0x30];     // +0x30 (unattested slots)
    int m_field64;                   // +0x64 (-1 @0x9b210)
    QString m_qstr68;                // +0x68
    QString m_qstr6c;                // +0x6c
    QString m_qstr70;                // +0x70
    QString m_qstr74;                // +0x74
    uint8_t pad_78[0x7c - 0x78];     // +0x78 (unattested slot)
    bool m_bLevel;                   // +0x7c

    void sig_remove(QString file);
    void sig_copy(QString file);
    void on_remove_clicked();
    void on_copy_clicked();
    void on_btnBoxLevel_clicked();
};
// Offset pins (real QDialog base ends +0x14).
typedef char PreBuild_ui_at_0x14[__builtin_offsetof(PreBuild, ui) == 0x14 ? 1 : -1];
typedef char PreBuild_path_at_0x1c[__builtin_offsetof(PreBuild, m_filePath) == 0x1c ? 1 : -1];
typedef char PreBuild_count_at_0x28[__builtin_offsetof(PreBuild, m_count) == 0x28 ? 1 : -1];
typedef char PreBuild_level_at_0x7c[__builtin_offsetof(PreBuild, m_bLevel) == 0x7c ? 1 : -1];

// --- PreBuild bodies (preBuild.cpp, 0x00099a18..0x0009a028) ---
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
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_bLevel = false;
    } else {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_bLevel = true;
    }
}

// ============================================================
// ShowFileList (showFileList.cpp)
// ============================================================

enum Icon_Type {
    Icon_Type_Error = 1,
    Icon_Type_Success = 2
};

namespace Ui {
struct ConfirmDialog; // canonical Ui::ConfirmDialog* member type
                      // (ff_batch11_kb_temp.cpp; never dereferenced here)
}

class ConfirmDialog : public QDialog {
public:
    // _ZN13ConfirmDialog16staticMetaObjectE @0x3d8598 (16B .rodata
    // sec15); _ZTV13ConfirmDialog @0x3d8658 (264B) slots 0-4
    // metaObject/qt_metacast/qt_metacall/D1/D0 (classes-rtti.json).
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~ConfirmDialog();
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    // ui +0x14, sizeof 0x18 per ff_batch10_ui_core.cpp/
    // ff_batch11_dialogs.cpp (ctor @0xd06ac new Ui str [r4,#20]);
    // replaces the unattributed pad_14 (same 4B slot, no body in
    // this TU touches it, codegen unchanged).
    Ui::ConfirmDialog *ui; // +0x14
    ConfirmDialog(Icon_Type icon, QString msg, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

// Stock ShowFileList TU owns a file-local copy (_ZL9ICON_PATH, 4B LOCAL
// .bss sec26, e.g. 0x6a18e8 referenced by on_listTime_clicked); no
// GLOBAL _Z9ICON_PATH exists in .symtab (173 local copies). This TU's
// copy is the NetworkWifi TU's: _ZL9ICON_PATH @0x6a1e1c, 4B LOCAL .bss
// (sec26), referenced by hideOneLableDialog @0xdfa08 as [ICON_PATH,#16]
// to reach instNetworkWifi @0x6a1e2c. Kept `static` (internal linkage
// mangles _ZL9ICON_PATH); untyped `void*` extern here emitted phantom
// GLOBAL _Z9ICON_PATH absent from .symtab. Keep file-local, as in
// ff_batch11_moreinfo.cpp.
static QString ICON_PATH;

// Field names are Ui_ShowFileList::setupUi (0x72d24) objectNames
// stored at these offsets (setObjectName strings): +0x7c groupBox,
// +0x84 listChara, +0x88 listTime, +0x8c groupBox2, +0x9c selectAllBtn,
// +0xa4 local, +0xa8 usb. Prior spellings (pageBar/listTimeBtn/
// listCharaBtn/selectBar/selectBtn/localBtn/usbBtn) had the first
// two button names swapped vs setupUi; on_listTime/on_listChara
// loads (+0x84/+0x88 in binary) follow the binary, not the slot name.
// Head/gap slots +0x00..+0x78/+0x80/+0x90/+0xa0 typed as QWidget*
// per ff_batch8_final_o2.cpp Ui_ShowFileList (setupUi @0x72d24
// store+setObjectName pairs, e.g. +0x00 "widget" store @0x72db0,
// +0x18 "back" store @0x73060, +0xa4 "local" store @0x74178): every
// slot is a 4B widget pointer, offset/size identical (sizeof 0xac);
// only groupBox/groupBox2/selectAllBtn/local/usb are dereferenced
// in this TU, so codegen is unchanged.
struct Ui_ShowFileList {
    QWidget *widget;         // +0x00 "widget"
    QWidget *widgetFile;     // +0x04 "widgetFile"
    QWidget *label2;         // +0x08 "label2"
    QWidget *box2;           // +0x0c "box2"
    QWidget *tbtn2;          // +0x10 "tbtn2"
    QWidget *box5;           // +0x14 "box5"
    QWidget *back;           // +0x18 "back"
    QWidget *tbtn3;          // +0x1c "tbtn3"
    QWidget *tbtn4;          // +0x20 "tbtn4"
    QWidget *tbtn5;          // +0x24 "tbtn5"
    QWidget *printed2;       // +0x28 "printed2"
    QWidget *label3;         // +0x2c "label3"
    QWidget *label6;         // +0x30 "label6"
    QWidget *box3;           // +0x34 "box3"
    QWidget *printed4;       // +0x38 "printed4"
    QWidget *tbtn1;          // +0x3c "tbtn1"
    QWidget *printed3;       // +0x40 "printed3"
    QWidget *box6;           // +0x44 "box6"
    QWidget *label4;         // +0x48 "label4"
    QWidget *label5;         // +0x4c "label5"
    QWidget *printed6;       // +0x50 "printed6"
    QWidget *label1;         // +0x54 "label1"
    QWidget *box1;           // +0x58 "box1"
    QWidget *box4;           // +0x5c "box4"
    QWidget *tbtn6;          // +0x60 "tbtn6"
    QWidget *printed1;       // +0x64 "printed1"
    QWidget *printed5;       // +0x68 "printed5"
    QWidget *pageWidget;     // +0x6c "pageWidget"
    QWidget *label;          // +0x70 "label"
    QWidget *up;             // +0x74 "up"
    QWidget *down;           // +0x78 "down"
    QWidget *groupBox;       // +0x7c (was pageBar)
    QWidget *select;         // +0x80 "select"
    QPushButton *listChara;  // +0x84 (was listTimeBtn)
    QPushButton *listTime;   // +0x88 (was listCharaBtn)
    QWidget *groupBox2;      // +0x8c (was selectBar)
    QWidget *selectCancel;   // +0x90 "selectCancel"
    QWidget *deleteBtn;      // +0x94 "deleteBtn"
    QWidget *copyBtn;        // +0x98 "copyBtn"
    QWidget *selectAllBtn;   // +0x9c (was selectBtn)
    QWidget *widget_2;       // +0xa0 "widget_2"
    QWidget *local;          // +0xa4 (was localBtn)
    QWidget *usb;            // +0xa8 (was usbBtn)
};
// Offset pins (sizeof 0xac; head slots per ff_batch8_final_o2.cpp).
typedef char UiShowFileListPW_widget_at_0x00[__builtin_offsetof(Ui_ShowFileList, widget) == 0x00 ? 1 : -1];
typedef char UiShowFileListPW_back_at_0x18[__builtin_offsetof(Ui_ShowFileList, back) == 0x18 ? 1 : -1];
typedef char UiShowFileListPW_select_at_0x80[__builtin_offsetof(Ui_ShowFileList, select) == 0x80 ? 1 : -1];
typedef char UiShowFileListPW_selectCancel_at_0x90[__builtin_offsetof(Ui_ShowFileList, selectCancel) == 0x90 ? 1 : -1];
typedef char UiShowFileListPW_selectAll_at_0x9c[__builtin_offsetof(Ui_ShowFileList, selectAllBtn) == 0x9c ? 1 : -1];
typedef char UiShowFileListPW_usb_at_0xa8[__builtin_offsetof(Ui_ShowFileList, usb) == 0xa8 ? 1 : -1];
typedef char UiShowFileListPW_size_0xac[(sizeof(Ui_ShowFileList) == 0xac) ? 1 : -1];

class ShowFileList : public QDialog {
public:
    // _ZN12ShowFileList16staticMetaObjectE @0x3d4cc8 (16B .rodata
    // sec15); _ZTV12ShowFileList @0x3d5260 (264B) slots 0-4 moc/D1/D0.
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~ShowFileList();
    QList<QString> m_selectedList;        // +0x14
    // Canonical ShowFileList.h (ctor @0x6e24c): QListData shared_null
    // @0x6a17fc stored +0x18 (@0x6e28c) and +0x1c (@0x6e2a0);
    // ctor cleanup calls QList<QPair<QString,QString>>D1 on +0x18
    // (@0x6e64c) and QList<QString>D1 on +0x1c (@0x6e640). Typed
    // spellings replace pad_18 at identical offsets/sizes; no body
    // in this TU touches them, so codegen is unchanged.
    QList<QPair<QString, QString> > m_pairList; // +0x18 (4B)
    QList<QString> m_strList1c;            // +0x1c (4B)
    std::vector<ffsdk::FileInfo> m_queue; // +0x20
    ShowFilesFromWhere m_fromWhere; // +0x2c (canonical ShowFileList.h type, same 4B width)
    uint8_t pad_30[2];                    // +0x30
    bool m_bSubDir;                       // +0x32
    bool m_bPreBuildCopy;                 // +0x33
    uint8_t pad_34[4];                    // +0x34
    QString m_curPath;                    // +0x38
    bool m_flag3c;                        // +0x3c (strb 0 @0x6e3e0; was pad_3c)
    bool m_flag3d;                        // +0x3d (strb 0 @0x6e3a6)
    uint8_t pad_3e[2];                    // +0x3e
    Ui_ShowFileList *ui;                  // +0x40
    QPushButton *m_clickBtns[6];          // +0x44
    QWidget *m_bgFrames[6];               // +0x5c
    QCheckBox *m_checkBox[6];             // +0x74
    // Canonical ShowFileList.h: ctor copies six Ui widget pointers
    // to +0x8c..+0xa0 (@0x6e420-@0x6e440); ctor cleanup calls
    // vector<FileInfo>D1 on +0xa4 (@0x6e678) and +0xb0 (@0x6e670).
    // Same span as pad_8c; untouched here, codegen unchanged.
    QWidget *m_wdg8c[6];                  // +0x8c
    std::vector<ffsdk::FileInfo> m_queueA; // +0xa4 (12B)
    std::vector<ffsdk::FileInfo> m_queueB; // +0xb0 (12B, -> +0xbc)
    int m_sortType;                       // +0xbc
    QString m_diskPath;                   // +0xc0
    uint8_t pad_c4[0xd8 - 0xc4];          // +0xc4
    bool m_bSelectMode;                   // +0xd8
    bool m_flagd9;                        // +0xd9 (strb 0 @0x6e3b6)
    uint8_t pad_da[2];                    // +0xda (sizeof = 0xdc)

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
// Offset pins (real QDialog base ends +0x14; +0x14 is m_selectedList).
typedef char ShowFileList_list_at_0x14[__builtin_offsetof(ShowFileList, m_selectedList) == 0x14 ? 1 : -1];
typedef char ShowFileList_queue_at_0x20[__builtin_offsetof(ShowFileList, m_queue) == 0x20 ? 1 : -1];
typedef char ShowFileList_from_at_0x2c[__builtin_offsetof(ShowFileList, m_fromWhere) == 0x2c ? 1 : -1];
typedef char ShowFileList_path_at_0x38[__builtin_offsetof(ShowFileList, m_curPath) == 0x38 ? 1 : -1];
typedef char ShowFileList_ui_at_0x40[__builtin_offsetof(ShowFileList, ui) == 0x40 ? 1 : -1];
typedef char ShowFileList_sort_at_0xbc[__builtin_offsetof(ShowFileList, m_sortType) == 0xbc ? 1 : -1];
typedef char ShowFileList_mode_at_0xd8[__builtin_offsetof(ShowFileList, m_bSelectMode) == 0xd8 ? 1 : -1];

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

// ADDRESS: FIRMWAREEXE 0x0006e174
// SYMBOL: _ZN12ShowFileList19initLocalFileWidgetEv
void ShowFileList::initLocalFileWidget()
{
    ui->local->setStyleSheet("background-image: url(:/res/icon/build/local_c.png);border:0px;background-color: #3E3E3E;border-bottom:2px solid #328DF8;");
    ui->usb->setStyleSheet("background-image: url(:/res/icon/build/usb.png);background-color: #3E3E3E;border:0px;border-bottom:2px solid rgb(85, 87, 83);");
    m_fromWhere = SHOW_FILES_LOCAL;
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



// ============================================================
// PlayCameraVideo (playCameraVideo.cpp)
// ============================================================

class WaitMovieDialog : public QDialog {
public:
    // _ZN15WaitMovieDialog16staticMetaObjectE @0x3d89d8 (16B .rodata
    // sec15, superdata/stringdata/data @0x3d89e8 17B/@0x3d89fc 60B
    // rev6 0 methods, extradata @0x3d8b60); _ZTV15WaitMovieDialog
    // @0x3d8a58 (264B) slots 0-4 metaObject/qt_metacast/qt_metacall/
    // D2/D0. Declaration-only (sole definition in moc TU); inst
    // @0x6a1dfc (.bss 4B). Naming it pins the .symtab identity for
    // slot_copyFinished/slot_copyFail singleton uses below.
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~WaitMovieDialog();
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad_14[0x28 - 0x14];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class PlayCameraVideo : public QDialog {
public:
    // _ZN15PlayCameraVideo16staticMetaObjectE @0x3def68 (16B .rodata
    // sec15); _ZTV15PlayCameraVideo @0x3df128 (264B) slots 0-4
    // metaObject/qt_metacast/qt_metacall/D2/D0 (classes-rtti.json).
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~PlayCameraVideo();
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

    void oneButtonDialogShow(Icon_Type icon, QString msg);
    void slot_copyFinished();
    void slot_copyFail();
};

// --- PlayCameraVideo bodies (playCameraVideo.cpp, 0x00178720..0x00178788) ---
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
// NetworkWifi (networkWifi.cpp)
// ============================================================

class NetworkWifi : public QDialog {
public:
    // _ZN11NetworkWifi16staticMetaObjectE @0x3d9068 (16B .rodata
    // sec15); _ZTV11NetworkWifi @0x3d94d0 (264B) slots 0-4 moc/D2/D0.
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~NetworkWifi();
    static NetworkWifi *instNetworkWifi;
    // Ui_NetworkWifi::setupUi (0xe3acc) stores objectName "widgetPage"
    // at ui+0x14; hideOneLableDialog (0xdf9fc) loads [this+0x14] then
    // [ui+0x14] and calls setVisible (vtable +0x34).
    struct Ui_NetworkWifi {
        uint8_t pad_00[0x14];
        QWidget *widgetPage; // +0x14 (setupUi objectName @0xe3acc)
    };
    Ui_NetworkWifi *ui; // +0x14 (QWidget base is 0x14 bytes here:
                        // vptr/d-ptr + pad as in sibling stub classes)
    // Canonical NetworkWifi.h: QList<WifiInfo*> lists at +0x18/+0x1c
    // (dtor @0xe180c QList<WifiInfo*>D1 on both; ctor QListData
    // shared_null stores @0xdd068/@0xdd07c). Former pad also recorded
    // two QString members per ctor @0xdd068; real QString regressed
    // hideOneLableDialog (verified), QList spelling is dtor-evidenced.
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18; // +0x18 (4B)
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c; // +0x1c (4B)
    uint8_t pad_20[0x24 - 0x20];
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
// Offset pins (real Qt base ends +0x14; see ui note above).
typedef char NetworkWifi_ui_at_0x14[__builtin_offsetof(NetworkWifi, ui) == 0x14 ? 1 : -1];
typedef char NetworkWifi_status_at_0x24[__builtin_offsetof(NetworkWifi, m_wifiStationStatusCache) == 0x24 ? 1 : -1];
typedef char NetworkWifi_info_at_0x3c[__builtin_offsetof(NetworkWifi, m_info) == 0x3c ? 1 : -1];
typedef char NetworkWifi_timer_at_0x60[__builtin_offsetof(NetworkWifi, m_wifiTimer) == 0x60 ? 1 : -1];
typedef char NetworkWifi_wifi_at_0x64[__builtin_offsetof(NetworkWifi, m_wifi) == 0x64 ? 1 : -1];
typedef char NetworkWifi_state_at_0x84[__builtin_offsetof(NetworkWifi, m_connectState) == 0x84 ? 1 : -1];

// --- NetworkWifi bodies (networkWifi.cpp, 0x000dc690..0x000df9fc) ---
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
    // @0x6a1e2c, 4B GLOBAL OBJECT .bss sec26) sits 16B after the TU's
    // file-local ICON_PATH QString (_ZL9ICON_PATH @0x6a1e1c, 4B LOCAL
    // OBJECT .bss sec26; `static QString` above -- internal linkage,
    // no GLOBAL _Z9ICON_PATH exists in .symtab); reference encodes
    // the load as [ICON_PATH,#16]. Load-bearing: spelling via the
    // typed static emits [inst,#0] (93/94B NEAR, verified rebrew
    // test --instructions) vs stock relocation; keep the
    // ICON_PATH-relative form until rebrew can prove the two symbols
    // adjacent (they are, per .symtab above).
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
// ShowCameraPicture (showCameraPicture.cpp)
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
    // _ZN17ShowCameraPicture16staticMetaObjectE (16B .rodata sec15);
    // _ZTV17ShowCameraPicture @0x3debb0 (264B) slots 0-4
    // metaObject/qt_metacast/qt_metacall/D1/D0 (classes-rtti.json).
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~ShowCameraPicture();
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
    uint8_t pad_70[0x7c - 0x70];       // +0x70..+0x7b (ctor zeroes words; unnamed)
    bool m_bSelectMode;               // +0x7c
    bool m_bSelectAll;                // +0x7d (on_selectAllBtn ldrb/strb @0x16d0fa/@0x16d10c; on_back strb 0 @0x172176; ShowCameraPicture.h canonical)
    uint8_t pad_7e[2];                // +0x7e (sizeof = 0x80)

    void initWidgetShow(ShowCameraImageVideo mode);
    void getDiskFileList(QString path, bool flag);
    void pictureBtnStyle();
    void videoBtnStyle();
    void on_select_clicked();
    void on_selectCancel_clicked();
    void showVideoInfo();
    void showAlbumInfo();
};

// --- ShowCameraPicture bodies (showCameraPicture.cpp, 0x0016cdcc..0x001725e4) ---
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

// ============================================================
// Print (print.cpp) + moc_print block
// ============================================================

class AutoCloseDialog : public QDialog {
public:
    // _ZN15AutoCloseDialog16staticMetaObjectE @0x3e1620 (16B .rodata
    // sec15); _ZTV15AutoCloseDialog @0x3e16c0 (264B) slots 0-4 moc/D1/D0.
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~AutoCloseDialog();
    static AutoCloseDialog *instAutoCloseDialog;
    uint8_t pad_14[0x1c - 0x14];
    AutoCloseDialog(QString text, int secs, QWidget *parent = 0);
};

// Canonical EXCLUDE_OBJECT per print_ui.cpp / Print.h (0x18B total):
// s_0@+0x00, b_04@+0x04 (strb @0x13ca58/@0x13ba2a), s_2@+0x08
// (ldmia/stmia @0x13ca48/@0x13ba1a), s_3@+0x0c, b_10@+0x10
// (strb @0x13ca62/@0x13ba34), s_1@+0x14; dtor @0x150340. Splitting
// pad_04 at identical offsets/sizes; no body here touches it.
struct EXCLUDE_OBJECT {
    std::string s_0;    // +0x00
    bool b_04;          // +0x04 (strb @0x13ca58/@0x13ba2a)
    std::string s_2;    // +0x08 (ldmia/stmia copy @0x13ca48/@0x13ba1a)
    std::string s_3;    // +0x0c
    bool b_10;          // +0x10 (strb @0x13ca62/@0x13ba34)
    uint8_t reserved_11[0x03]; // +0x11..+0x13 (no access evidenced)
    std::string s_1;    // +0x14
};
typedef char EXCLUDE_OBJECT_b_04_at_0x04[__builtin_offsetof(EXCLUDE_OBJECT, b_04) == 0x04 ? 1 : -1];
typedef char EXCLUDE_OBJECT_s_2_at_0x08[__builtin_offsetof(EXCLUDE_OBJECT, s_2) == 0x08 ? 1 : -1];
typedef char EXCLUDE_OBJECT_s_1_at_0x14[__builtin_offsetof(EXCLUDE_OBJECT, s_1) == 0x14 ? 1 : -1];
typedef char EXCLUDE_OBJECT_size_must_be_0x18[sizeof(EXCLUDE_OBJECT) == 0x18 ? 1 : -1];

class DrawWidget : public QDialog {
public:
    // _ZN10DrawWidget16staticMetaObjectE @0x3e6c90 (16B .rodata sec15);
    // _ZTV10DrawWidget @0x3e6e38 (264B) slots 0-4 moc/D2/D0. Decl-only.
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~DrawWidget();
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
// Canonical Ui_Print per print_ui.cpp (Ui_Print::setupUi @0x148ec0
// PLT ctor + setObjectName at each store; 110 pointer slots
// +0x00..+0x1b4, sizeof 0x1b8). Formerly 17 slots + opaque pads hid
// the rest; all pointer-sized, offsets/codegen unchanged. Only
// before/status/widgetTwo/back are accessed in this TU.
struct Ui_Print {
    QWidget *widgetCalData; // +0x00 (setupUi objectName "widgetCalData", QWidget ctor)
    QWidget *dataWidget; // +0x04 (setupUi objectName "dataWidget", QWidget ctor)
    QLabel *min; // +0x08 (setupUi objectName "min", QLabel ctor)
    QLabel *max; // +0x0c (setupUi objectName "max", QLabel ctor)
    QLabel *dataInfo; // +0x10 (setupUi objectName "dataInfo", QLabel ctor)
    QToolButton *dataCancel; // +0x14 (setupUi objectName "dataCancel", QToolButton ctor)
    QToolButton *dataReply; // +0x18 (setupUi objectName "dataReply", QToolButton ctor)
    QWidget *widget; // +0x1c (setupUi objectName "widget", QWidget ctor)
    QLabel *point4; // +0x20 (setupUi objectName "point4", QLabel ctor)
    QLabel *point5; // +0x24 (setupUi objectName "point5", QLabel ctor)
    QLabel *point1; // +0x28 (setupUi objectName "point1", QLabel ctor)
    QLabel *point3; // +0x2c (setupUi objectName "point3", QLabel ctor)
    QLabel *point2; // +0x30 (setupUi objectName "point2", QLabel ctor)
    QLabel *point9; // +0x34 (setupUi objectName "point9", QLabel ctor)
    QLabel *point6; // +0x38 (setupUi objectName "point6", QLabel ctor)
    QLabel *point10; // +0x3c (setupUi objectName "point10", QLabel ctor)
    QLabel *point8; // +0x40 (setupUi objectName "point8", QLabel ctor)
    QLabel *point7; // +0x44 (setupUi objectName "point7", QLabel ctor)
    QLabel *point11; // +0x48 (setupUi objectName "point11", QLabel ctor)
    QLabel *point12; // +0x4c (setupUi objectName "point12", QLabel ctor)
    QLabel *point13; // +0x50 (setupUi objectName "point13", QLabel ctor)
    QLabel *point14; // +0x54 (setupUi objectName "point14", QLabel ctor)
    QLabel *point15; // +0x58 (setupUi objectName "point15", QLabel ctor)
    QLabel *point18; // +0x5c (setupUi objectName "point18", QLabel ctor)
    QLabel *point17; // +0x60 (setupUi objectName "point17", QLabel ctor)
    QLabel *point19; // +0x64 (setupUi objectName "point19", QLabel ctor)
    QLabel *point16; // +0x68 (setupUi objectName "point16", QLabel ctor)
    QLabel *point20; // +0x6c (setupUi objectName "point20", QLabel ctor)
    QLabel *point23; // +0x70 (setupUi objectName "point23", QLabel ctor)
    QLabel *point25; // +0x74 (setupUi objectName "point25", QLabel ctor)
    QLabel *point24; // +0x78 (setupUi objectName "point24", QLabel ctor)
    QLabel *point21; // +0x7c (setupUi objectName "point21", QLabel ctor)
    QLabel *point22; // +0x80 (setupUi objectName "point22", QLabel ctor)
    QLabel *labelValueShow; // +0x84 (setupUi objectName "labelValueShow", QLabel ctor)
    QLabel *labelRealStep; // +0x88 (setupUi objectName "labelRealStep", QLabel ctor)
    QLabel *labelStepTotal; // +0x8c (setupUi objectName "labelStepTotal", QLabel ctor)
    QLabel *labelValue; // +0x90 (setupUi objectName "labelValue", QLabel ctor)
    QLabel *autoWarn; // +0x94 (setupUi objectName "autoWarn", QLabel ctor)
    QLabel *before; // +0x98 (setupUi objectName "before", QLabel ctor)
    QLabel *end; // +0x9c (setupUi objectName "end", QLabel ctor)
    QLabel *set; // +0xa0 (setupUi objectName "set", QLabel ctor)
    QWidget *widgetAllPrint; // +0xa4 (setupUi objectName "widgetAllPrint", QWidget ctor)
    QWidget *widgetPrint; // +0xa8 (setupUi objectName "widgetPrint", QWidget ctor)
    QLabel *fileName; // +0xac (setupUi objectName "fileName", QLabel ctor)
    QToolButton *pause; // +0xb0 (setupUi objectName "pause", QToolButton ctor)
    QToolButton *stop; // +0xb4 (setupUi objectName "stop", QToolButton ctor)
    QLabel *thumbnail; // +0xb8 (setupUi objectName "thumbnail", QLabel ctor)
    QToolButton *resume; // +0xbc (setupUi objectName "resume", QToolButton ctor)
    QProgressBar *progressBar; // +0xc0 (setupUi objectName "progressBar", QProgressBar ctor)
    QLabel *status; // +0xc4 (setupUi objectName "status", QLabel ctor)
    QLabel *showProgress; // +0xc8 (setupUi objectName "showProgress", QLabel ctor)
    QLabel *buildTimelabel; // +0xcc (setupUi objectName "buildTimelabel", QLabel ctor)
    QToolButton *exclude; // +0xd0 (setupUi objectName "exclude", QToolButton ctor)
    QFrame *framePrePrint; // +0xd4 (setupUi objectName "framePrePrint", QFrame ctor)
    QLabel *prePrint; // +0xd8 (setupUi objectName "prePrint", QLabel ctor)
    QToolButton *step1; // +0xdc (setupUi objectName "step1", QToolButton ctor)
    QToolButton *step2; // +0xe0 (setupUi objectName "step2", QToolButton ctor)
    QToolButton *step3; // +0xe4 (setupUi objectName "step3", QToolButton ctor)
    QToolButton *step4; // +0xe8 (setupUi objectName "step4", QToolButton ctor)
    QLabel *line; // +0xec (setupUi objectName "line", QLabel ctor)
    QLabel *step1_tip; // +0xf0 (setupUi objectName "step1_tip", QLabel ctor)
    QLabel *step2_tip; // +0xf4 (setupUi objectName "step2_tip", QLabel ctor)
    QLabel *step3_tip; // +0xf8 (setupUi objectName "step3_tip", QLabel ctor)
    QLabel *step4_tip; // +0xfc (setupUi objectName "step4_tip", QLabel ctor)
    QLabel *line2; // +0x100 (setupUi objectName "line2", QLabel ctor)
    QLabel *line3; // +0x104 (setupUi objectName "line3", QLabel ctor)
    QWidget *widgetADMPRO; // +0x108 (setupUi objectName "widgetADMPRO", QWidget ctor)
    QToolButton *platform; // +0x10c (setupUi objectName "platform", QToolButton ctor)
    QToolButton *extruderL; // +0x110 (setupUi objectName "extruderL", QToolButton ctor)
    QToolButton *led; // +0x114 (setupUi objectName "led", QToolButton ctor)
    QToolButton *info; // +0x118 (setupUi objectName "info", QToolButton ctor)
    QLabel *fan; // +0x11c (setupUi objectName "fan", QLabel ctor)
    QLabel *extruderT; // +0x120 (setupUi objectName "extruderT", QLabel ctor)
    QLabel *bedT; // +0x124 (setupUi objectName "bedT", QLabel ctor)
    QWidget *widgetADM; // +0x128 (setupUi objectName "widgetADM", QWidget ctor)
    QToolButton *platformAdm; // +0x12c (setupUi objectName "platformAdm", QToolButton ctor)
    QToolButton *extruderAdm; // +0x130 (setupUi objectName "extruderAdm", QToolButton ctor)
    QToolButton *infoAdm; // +0x134 (setupUi objectName "infoAdm", QToolButton ctor)
    QLabel *bedTAdm; // +0x138 (setupUi objectName "bedTAdm", QLabel ctor)
    QLabel *extruderTAdm; // +0x13c (setupUi objectName "extruderTAdm", QLabel ctor)
    QWidget *widgetTwo; // +0x140 (setupUi objectName "widgetTwo", QWidget ctor)
    QFrame *framePrint; // +0x144 (setupUi objectName "framePrint", QFrame ctor)
    QToolButton *detail; // +0x148 (setupUi objectName "detail", QToolButton ctor)
    QWidget *onePage; // +0x14c (setupUi objectName "onePage", QWidget ctor)
    QLabel *labelSpeed; // +0x150 (setupUi objectName "labelSpeed", QLabel ctor)
    QLabel *labelFill; // +0x154 (setupUi objectName "labelFill", QLabel ctor)
    QToolButton *speedInc; // +0x158 (setupUi objectName "speedInc", QToolButton ctor)
    QLabel *showZ; // +0x15c (setupUi objectName "showZ", QLabel ctor)
    QLabel *showFilamentType; // +0x160 (setupUi objectName "showFilamentType", QLabel ctor)
    QLabel *labelLayerTotal; // +0x164 (setupUi objectName "labelLayerTotal", QLabel ctor)
    QLabel *showLayerTotal; // +0x168 (setupUi objectName "showLayerTotal", QLabel ctor)
    QToolButton *speedDec; // +0x16c (setupUi objectName "speedDec", QToolButton ctor)
    QToolButton *zDec; // +0x170 (setupUi objectName "zDec", QToolButton ctor)
    QLabel *showFill; // +0x174 (setupUi objectName "showFill", QLabel ctor)
    QLabel *labelZ; // +0x178 (setupUi objectName "labelZ", QLabel ctor)
    QToolButton *zInc; // +0x17c (setupUi objectName "zInc", QToolButton ctor)
    QLabel *labelRealSpeed; // +0x180 (setupUi objectName "labelRealSpeed", QLabel ctor)
    QLabel *showSpeed; // +0x184 (setupUi objectName "showSpeed", QLabel ctor)
    QLabel *labelFilamentType; // +0x188 (setupUi objectName "labelFilamentType", QLabel ctor)
    QLabel *showRealSpeed; // +0x18c (setupUi objectName "showRealSpeed", QLabel ctor)
    QToolButton *coolRightFanInc; // +0x190 (setupUi objectName "coolRightFanInc", QToolButton ctor)
    QToolButton *coolRightFanDec; // +0x194 (setupUi objectName "coolRightFanDec", QToolButton ctor)
    QLabel *coolRightFan; // +0x198 (setupUi objectName "coolRightFan", QLabel ctor)
    QLabel *labelCoolRightFan; // +0x19c (setupUi objectName "labelCoolRightFan", QLabel ctor)
    QLabel *chamberFan; // +0x1a0 (setupUi objectName "chamberFan", QLabel ctor)
    QToolButton *chamberDec; // +0x1a4 (setupUi objectName "chamberDec", QToolButton ctor)
    QToolButton *chamberInc; // +0x1a8 (setupUi objectName "chamberInc", QToolButton ctor)
    QLabel *labelChamberFan; // +0x1ac (setupUi objectName "labelChamberFan", QLabel ctor)
    QToolButton *back; // +0x1b0 (setupUi objectName "back", QToolButton ctor)
    QLabel *label; // +0x1b4 (setupUi objectName "label", QLabel ctor)
};


enum ExtruderType { EXTRUDER_LEFT = 0 };

// SetTempType (print_ui.cpp / Print.h canonical): values 2/3 stored
// full-word at Print +0x118 by on_extruderL/on_platform.
enum SetTempType { TEMP_EXTRUDER_L = 2, TEMP_PLATFORM = 3 };

class Print : public QDialog {
public:
    // _ZN5Print16staticMetaObjectE @0x3dcca8 (16B .rodata sec15);
    // _ZTV5Print @0x3ddd38 (264B) slots 0-4
    // metaObject/qt_metacast/qt_metacall/D1/D0 (classes-rtti.json).
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~Print();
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
    uint8_t pad_114[4];              // +0x114..+0x117
    SetTempType m_tempType;          // +0x118 (print_ui.cpp: on_extruderL str.w 2, on_platform str.w 3)
    uint8_t pad_11c[0x3dc - 0x11c];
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
    void beforeM114(QString _t1);
    void endM114(QString _t1);
    void setM114(QString _t1);
    void closeDataWidget();
    void noFilament(ExtruderType _t1);
    void sig_autoCalibrationComplete();
    void printPauseToMain();
    void printBuildToMain();
    void setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6);
    void sig_preparationFinished();
    void sig_endUncompress(int _t1);
    void showPrintProgress(float, bool);
    void homePrintLayer(int);
    void homePrintRealSpeed(int);
    void homePrintPause();
    void homePrintStartSendGcode();
    void homeGcodeLoadedDoRecoveryExclude();
    void homePrintPauseFinish();
    void homePrintResume();
    void homePrintResumeFinish(bool);
    void homePrintCancel();
    void homePrintCompleted();
    void homePrintHappendError();
    void clearLevelPrintData();
    void filamentTotalCount(float);
    void printCompleteConfirm();
    void printCompleteNext();
    void printCompleteClose();
    void getTempValue(int);
    void doAutoCalibrationComplete();
    void delayPauseStatus();
    void delayResumeStatus();
    void doCoolLeftFanValue(float);
    void doCoolRightFanValue(float);
    void doChamberFanValue(float);
    void doClearFanValue(float);
    void updateExcludeList(QList<EXCLUDE_OBJECT>);
    void doAppExcludeObjects(std::string);
    void doEndUncompress(int);
    void doPrintFileDetailMsg();
    void completeDialogNext();
    void completeDialogClose();
    void cancelDialogClose();
    void doOpenRecoveryProgressDialog(int);
    void doCloseRecoveryProgressDialog();
    void getRecoveryProgress();
    void doAppPrintAction(std::string);
    void doPrintStateClear(std::string);
    void doCancelPrint();
    void doFlashPrintSetSpeed(int);
    void on_stop_clicked();
    void preStartPrint();
    void preHeatingPrint();
    void preHeatingPrintDo();
    void hideDataWidget();
    void resetZcheck(bool, bool, bool);
    void slot_preparationFinished();
    void startPrint();
    void delayStartPrint();
    void getTemperature();
    void on_pause_clicked();
    void on_resume_clicked();
    void on_detail_clicked();
    void on_speedDec_clicked();
    void on_speedInc_clicked();
    void on_zDec_clicked();
    void on_zInc_clicked();
    void initWidget();
    void showBedMeshInfo(QString);
    void slot_endM114(QString);
    void slot_setM114(QString);
    void slot_closeDataWidget();
    void on_dataCancel_clicked();
    void on_dataReply_clicked();
    void doNoFilament(ExtruderType);
    void on_extruderL_clicked();
    void on_platform_clicked();
    void printCompletedPowerOff();
    void on_coolRightFanDec_clicked();
    void on_coolRightFanInc_clicked();
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void on_back_clicked();
    void on_led_clicked();
    void on_extruderAdm_clicked();
    void on_platformAdm_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// Offset pins (mirrors print_ui.cpp Print pins; real QDialog base).
typedef char PrintPW_ui_at_0x2c[__builtin_offsetof(Print, ui) == 0x2c ? 1 : -1];
typedef char PrintPW_mutex_at_0x50[__builtin_offsetof(Print, m_mutex) == 0x50 ? 1 : -1];
typedef char PrintPW_speed_at_0xb8[__builtin_offsetof(Print, m_speed) == 0xb8 ? 1 : -1];
typedef char PrintPW_tempType_at_0x118[__builtin_offsetof(Print, m_tempType) == 0x118 ? 1 : -1];
typedef char PrintPW_coolFan_at_0x3dc[__builtin_offsetof(Print, m_coolFan) == 0x3dc ? 1 : -1];
typedef char PrintPW_chamberFan_at_0x3e4[__builtin_offsetof(Print, m_chamberFan) == 0x3e4 ? 1 : -1];
typedef char PrintPW_setInfo_at_0x3ec[__builtin_offsetof(Print, m_printSetInfo) == 0x3ec ? 1 : -1];
typedef char PrintPW_exclude_at_0x424[__builtin_offsetof(Print, m_exclude) == 0x424 ? 1 : -1];
typedef char UiPrintPW_back_at_0x1b0[__builtin_offsetof(Ui_Print, back) == 0x1b0 ? 1 : -1];
typedef char UiPrintPW_size_0x1b8[(sizeof(Ui_Print) == 0x1b8) ? 1 : -1];

// --- Print bodies (print.cpp, 0x0012f0b4..0x00135670) ---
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
// Consolidation (2026-12-15): moc_print emitter/qt_static_metacall
// block grouped directly after the Print bodies above (was after
// the unrelated HttpCmdManager block at file tail); VA-ordered
// within the Print cluster, --ffunction-sections per-function
// compile keeps every row 4 EXACT + 40 RELOC identical (verified
// by rebrew test; see header).
// Consolidation lane 2026-12-15 (scoped files only): class banners
// split the former joint PlayCameraVideo/NetworkWifi banner into
// per-class banners naming STT_FILE originals (playCameraVideo.cpp /
// networkWifi.cpp / showCameraPicture.cpp / print.cpp+moc_print /
// HttpCmdManager.cpp); no body, anchor, flag, or order changed, so
// 44 anchored rows stay 4 EXACT + 40 RELOC. Cross-file moves remain
// blocked: source rehome 0xdc4ec refuses (does not define
// WIFINAMESPACE::WifiInfo::ssid), same-file :ssid form also refuses,
// source binding rebind refuses outside discovery roots, 8 file-less
// rows have no file= to retarget; dest TUs (wifi_info stub-Qt -O2,
// print_ui plain -O2) carry incompatible cflags vs this
// -O2 -ffunction-sections Qt-include TU. Banners only; keep mixed TU.

// Signal emitter bodies (moc_print.cpp, unanchored here: owned by
// print_ui.cpp; defined so -O2 inlines activate() into
// qt_static_metacall as in firmwareExe).
void Print::beforeM114(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
void Print::endM114(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
void Print::setM114(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
void Print::closeDataWidget()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}
void Print::noFilament(ExtruderType _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
void Print::sig_autoCalibrationComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}
void Print::printPauseToMain()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}
void Print::printBuildToMain()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}
void Print::setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6)
{
    void *_a[] = { 0, static_cast<void*>(&_t1), static_cast<void*>(&_t2), static_cast<void*>(&_t3), static_cast<void*>(&_t4), static_cast<void*>(&_t5), static_cast<void*>(&_t6) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
void Print::sig_preparationFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}
void Print::sig_endUncompress(int _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026ba1c
// SYMBOL: _ZN5Print18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Print::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Print *_t = static_cast<Print *>(_o);
        switch (_id) {
        case 0: _t->beforeM114((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->endM114((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 2: _t->setM114((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->closeDataWidget(); break;
        case 4: _t->noFilament((*reinterpret_cast< ExtruderType(*)>(_a[1]))); break;
        case 5: _t->sig_autoCalibrationComplete(); break;
        case 6: _t->printPauseToMain(); break;
        case 7: _t->printBuildToMain(); break;
        case 8: _t->setMainWindowButtonEnable((*reinterpret_cast< bool(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4])), (*reinterpret_cast< bool(*)>(_a[5])), (*reinterpret_cast< bool(*)>(_a[6]))); break;
        case 9: _t->sig_preparationFinished(); break;
        case 10: _t->sig_endUncompress((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 11: _t->showPrintProgress((*reinterpret_cast< float(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 12: _t->homePrintLayer((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 13: _t->homePrintRealSpeed((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 14: _t->homePrintPause(); break;
        case 15: _t->homePrintStartSendGcode(); break;
        case 16: _t->homeGcodeLoadedDoRecoveryExclude(); break;
        case 17: _t->homePrintPauseFinish(); break;
        case 18: _t->homePrintResume(); break;
        case 19: _t->homePrintResumeFinish((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 20: _t->homePrintCancel(); break;
        case 21: _t->homePrintCompleted(); break;
        case 22: _t->homePrintHappendError(); break;
        case 23: _t->clearLevelPrintData(); break;
        case 24: _t->filamentTotalCount((*reinterpret_cast< float(*)>(_a[1]))); break;
        case 25: _t->printCompleteConfirm(); break;
        case 26: _t->printCompleteNext(); break;
        case 27: _t->printCompleteClose(); break;
        case 28: _t->homePrintRightExtruder(); break;
        case 29: _t->homePrintLeftExtruder(); break;
        case 30: _t->getTempValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 31: _t->doAutoCalibrationComplete(); break;
        case 32: _t->delayPauseStatus(); break;
        case 33: _t->delayResumeStatus(); break;
        case 34: _t->doTranslationLabel(); break;
        case 35: _t->doCoolLeftFanValue((*reinterpret_cast< float(*)>(_a[1]))); break;
        case 36: _t->doCoolRightFanValue((*reinterpret_cast< float(*)>(_a[1]))); break;
        case 37: _t->doChamberFanValue((*reinterpret_cast< float(*)>(_a[1]))); break;
        case 38: _t->doClearFanValue((*reinterpret_cast< float(*)>(_a[1]))); break;
        case 39: _t->updateExcludeList((*reinterpret_cast< QList<EXCLUDE_OBJECT>(*)>(_a[1]))); break;
        case 40: _t->doAppExcludeObjects((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 41: _t->doEndUncompress((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 42: _t->doPrintFileDetailMsg(); break;
        case 43: _t->completeDialogNext(); break;
        case 44: _t->completeDialogClose(); break;
        case 45: _t->cancelDialogClose(); break;
        case 46: _t->doOpenRecoveryProgressDialog((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 47: _t->doCloseRecoveryProgressDialog(); break;
        case 48: _t->getRecoveryProgress(); break;
        case 49: _t->doAppPrintAction((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 50: _t->doPrintStateClear((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 51: _t->doCancelPrint(); break;
        case 52: _t->doFlashPrintSetSpeed((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 53: _t->on_stop_clicked(); break;
        case 54: _t->preStartPrint(); break;
        case 55: _t->preHeatingPrint(); break;
        case 56: _t->preHeatingPrintDo(); break;
        case 57: _t->hideDataWidget(); break;
        case 58: _t->resetZcheck((*reinterpret_cast< bool(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 59: _t->slot_preparationFinished(); break;
        case 60: _t->startPrint(); break;
        case 61: _t->delayStartPrint(); break;
        case 62: _t->getTemperature(); break;
        case 63: _t->on_pause_clicked(); break;
        case 64: _t->on_resume_clicked(); break;
        case 65: _t->on_detail_clicked(); break;
        case 66: _t->on_speedDec_clicked(); break;
        case 67: _t->on_speedInc_clicked(); break;
        case 68: _t->on_zDec_clicked(); break;
        case 69: _t->on_zInc_clicked(); break;
        case 70: _t->initWidget(); break;
        case 71: _t->showBedMeshInfo((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 72: _t->slot_beforeM114((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 73: _t->slot_endM114((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 74: _t->slot_setM114((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 75: _t->slot_closeDataWidget(); break;
        case 76: _t->on_dataCancel_clicked(); break;
        case 77: _t->on_dataReply_clicked(); break;
        case 78: _t->doNoFilament((*reinterpret_cast< ExtruderType(*)>(_a[1]))); break;
        case 79: _t->on_extruderL_clicked(); break;
        case 80: _t->on_platform_clicked(); break;
        case 81: _t->printCompletedPowerOff(); break;
        case 82: _t->on_coolRightFanDec_clicked(); break;
        case 83: _t->on_coolRightFanInc_clicked(); break;
        case 84: _t->on_chamberDec_clicked(); break;
        case 85: _t->on_chamberInc_clicked(); break;
        case 86: _t->on_back_clicked(); break;
        case 87: _t->on_info_clicked(); break;
        case 88: _t->on_led_clicked(); break;
        case 89: _t->on_infoAdm_clicked(); break;
        case 90: _t->on_extruderAdm_clicked(); break;
        case 91: _t->on_platformAdm_clicked(); break;
        case 92: _t->on_exclude_clicked(); break;
        default: ;
        }
    }
}

// ============================================================
// HttpCmdManager (HttpCmdManager.cpp)
// ============================================================

// Layout mirrors ff_batch10_net_cloud.cpp HttpCmdManager:
// m_stop@+0x08, m_mqttOnline@+0x09, m_mutex@+0x14. isMqttOnline()
// reads m_mqttOnline under m_mutex exactly as in ff_batch10_net_cloud.cpp.
// m_mqttOnline stays volatile: target emits `ldrb`+`uxtb` for the read
// (verified via rebrew --instructions); dropping volatile changes codegen.
class HttpCmdManager : public QObject {
public:
    // _ZN14HttpCmdManager16staticMetaObjectE @0x3e4cb0 (16B .rodata
    // sec15); _ZTV14HttpCmdManager @0x3e4d60 (56B) slots 0-4 moc/D1/D0;
    // _ZTI14HttpCmdManager @0x3e4d50 12B base _ZTI7QObject @0x6a14d8.
    // qt_meta_data_HttpCmdManager @0x3e4cec (80B): 1 method, 1 signal
    // sigCmdMsg(std::string) at local index 0 (binary .rodata).
    static const QMetaObject staticMetaObject;
    bool m_stop;                     // +0x08
    volatile bool m_mqttOnline;      // +0x09
    // Canonical HttpCmdManager.h slots (ctor @0x001d5a40): pthread_t
    // m_thread +0x0c, m_threadStarted +0x10; same span as former
    // pad_0a, untouched by bodies here, codegen unchanged.
    uint8_t pad_0a[0x0c - 0x0a];
    pthread_t m_thread;              // +0x0c
    bool m_threadStarted;            // +0x10
    uint8_t pad_11[0x14 - 0x11];
    QMutex m_mutex;                  // +0x14

    bool isMqttOnline();
    void sigCmdMsg(std::string _t1); // signal idx 0; body in ff_batch7_moc.cpp
};
// Offset pins (real QObject base ends +0x08).
typedef char HttpCmdManager_stop_at_0x08[__builtin_offsetof(HttpCmdManager, m_stop) == 0x08 ? 1 : -1];
typedef char HttpCmdManager_mqtt_at_0x09[__builtin_offsetof(HttpCmdManager, m_mqttOnline) == 0x09 ? 1 : -1];
typedef char HttpCmdManager_mutex_at_0x14[__builtin_offsetof(HttpCmdManager, m_mutex) == 0x14 ? 1 : -1];
typedef char HttpCmdManager_thread_at_0x0c[__builtin_offsetof(HttpCmdManager, m_thread) == 0x0c ? 1 : -1];

// --- HttpCmdManager body (HttpCmdManager.cpp, 0x001d58e0) ---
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

