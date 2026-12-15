// MainWindow batch TU: 53 bound bodies + 25 VA-ordered bodies
// below (53 ADDRESS anchors, strict VA order; the 25 unbound
// bodies carry no anchor, see audit below), all in stock
// mainWindow.cpp (anchored range 0x00044968..0x0005b82c), -O2 Qt
// flags in rebrew-functions.toml (same flag family as
// main_window.cpp, which holds the interleaved VA-interior bodies
// 0x00044910..0x0005a408 plus initFanRunInfo 0x00044cb0; its rows
// record bare Qt include roots, this TU also QtCore/QtGui/
// QtNetwork subdirs). Split is by bound-row ownership, not
// flag/class: merging into main_window.cpp needs a binding-owned
// rebrew rehome per VA (toml not hand-edited, target not in
// writable scope this run); until then this TU stays the
// VA-ordered complement, sharing no VA with it.
// startOpenShotPicture 0x000457d4 / startCamera 0x00055754 (MainWindow
// bodies between this TU's flanks) stay bound in
// ff_batch8_singletons.cpp (short-name rehome dry-runs pass same-file,
// but a cross-TU move still needs a toml-owner write + this TU's Qt
// cflags; see main_window.cpp header). moc_main_window/moc_meta_object/
// moc_metacall stay separate generated moc TUs (stock
// moc_mainWindow.cpp).
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): this TU and
// main_window.cpp share the same -O2 Qt flag family (this TU's rows
// add QtCore/QtGui/QtNetwork include subdirs; main_window.cpp rows
// record bare Qt roots) and one stock mainWindow.cpp STT_FILE range
// (interleaved VAs, no overlap), so a per-class merge is flag-safe
// modulo those include roots. Short-name rehome dry-runs now pass
// (0x44968=...:doErrorKlipper, same-file no-op), but a real move still
// writes rebrew-functions.toml and edits main_window.cpp -- both
// outside this lane's writable scope (duplicating a body first would
// create a duplicate-VA definition). Bodies stay put; no VA moved.
// Re-verified 2026-12-14 (lane-16): same-file :startOpenShotPicture /
// :qt_static_metacall rehome dry-runs pass in ff_batch8_singletons.cpp /
// ff_batch9_moc16.cpp, confirming the short-name form; qualified/
// mangled forms still refuse. Merge remains toml+target scoped.
// Bodies re-sorted 2026-12-14 into strict VA order (75 bodies,
// 0x44968..0x5b82c): tail inversions interleaved at stock VA
// positions, bodies byte-identical, no VA added/removed/duped.
// Bodies re-sorted 2026-12-14 (lane-16): the 3 near-miss bodies
// added after that sort (checkAppTip 0x44b60, doMainAppDisconnect-
// Failed 0x4563c, dialogOneButtonShow 0x53dd4) were out of VA order
// while the header claimed strict order at 75 bodies; moved
// byte-identical to stock VA positions (78 bodies, 53 anchored
// RELOC unchanged, verified this run). No VA added/removed/duped;
// cross-TU merge to main_window.cpp still needs toml+target edits
// outside this run's scope.
// Library-attribution audit 2026-12-14, re-verified lane-16
// 2026-12-14, re-verified 2026-12-14 (lane-16 repeat): the 22
// audited unbound bodies (0x49674..0x59a0c, 4,872B by nm -S; 25
// unbound total with the 3 near-miss bodies above) are
// first-party MainWindow functions, not library rows; each
// matched RELOC individually this run under this TU's stored Qt
// cflags (`rebrew test <file> --va <VA> --size <nm size>
// --symbol <mangled> --no-promote`, no explicit --cflags needed:
// bound rows supply them), all 22 RELOC-NORMALIZED MATCH at full
// size (readyKlipper 208B/19, lowerLcdDisplay 208B/19,
// higherLcdDisplay 200B/18, doMainFlashMachineInfo 216B/21,
// doClearUserThum 216B/20, doRegTimeOut 240B/24,
// delayNotifyWanBind 224B/20, doMainNimLoginFailed 224B/19,
// startPrinterOs 200B/18, slot_connected 200B/18,
// printerOSRegisterSuccessful 200B/18,
// cloudConnectedSuccessful 232B/22, cloudProgressClose
// 248B/22, slot_disconnected 224B/22, setPrinterStatusManager
// 228B/20, doMemInfoMin 212B/21, dropCaches 212B/21,
// closeHomeWidget 236B/22, closeFileListWidget 256B/25,
// closeInfoWidget 256B/25, doPintBuildToMain 208B/18,
// doPrintPauseToMain 224B/19 relocs); bodies unchanged.
// They now carry no ADDRESS anchor (d1b2dfe2 pattern): an anchor
// on an unbound VA yields an invalid zero size and drags the
// whole-file compile group into project-default cflags (no Qt
// -I), failing `#include <QtCore/QCoreApplication>` before any
// comparison. With anchors removed, whole-file `rebrew test
// <file> --no-promote` compiles under the 53 bound rows' Qt
// cflags and all 53 are RELOC (verified lane-16; --va lookup for
// the 25 unbound needs their anchors/rows back, tracked below). No
// third-party symbol is anchored
// here, and no LIBRARY row is bound to this TU (53 rows all
// FUNCTION/RELOC). Registering the 25 rows (`source register`,
// dry-run functions=75 then; now 78 with the 3 near-miss bodies
// above, still unbound) writes rebrew-functions.toml, outside
// this lane's writable scope; still pending there.
// match-lib dry-runs re-verified 2026-12-15 (toml writes outside
// this lane's scope, no --apply taken; `rebrew match-lib --archive
// <libstdc++.a|libgcc.a|libc_nonshared.a> --note ... --dry-run`
// in lab/firmwareexe-rebrew with REBREW_TOOLCHAIN_OVERLAY_DIR):
// libgcc.a 0 matched, libstdc++.a 5 already-LIBRARY (0x33054/
// 0x33184 .part RELOC 76B, 0x42fec EXACT 10B, 0x5dbd0/0x1f3370
// std::ctype do_widen/do_narrow EXACT 4B each -- the last two
// mis-noted `Qt 4.8.6` in toml, actually libstdc++ 0073_ctype.o;
// note fix needs a toml-owner `match-lib --apply` rewrite, NOT
// a hand-edit), libc_nonshared.a 5 still-unmatched sourceless
// (__libc_csu_init 0x3975d0 RELOC 64B, __libc_csu_fini 0x397610
// EXACT 2B, __stat 0x397614/__fstat 0x397620/stat64 0x39762c
// RELOC 10B each, 96B total; no toml row for any of the five) --
// registering those 5 needs the same toml-owner --apply write;
// pending there, not mis-tagged FUNCTION anywhere in this TU.
// zlib flag-grid dry-run (third_party/zlib, -O3 winning cflags)
// re-matches this TU-adjacent zutil wrappers (zlibVersion/zError/
// zcalloc/zcfree) already LIBRARY-bound in lib_batch7_zlib_minizip.c
// at -O2; no new attribution taken here.
#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QProcess>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QGridLayout>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <memory>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

// QToolButton/QLabel/QPushButton/QWidget/QGridLayout below are real
// Qt 4.8.6 headers (see includes); Ui_MainWindow uses them.
//
// QDebug below is a deliberate stock-faithful local stub, NOT the
// staged qt-4.8.6 qdebug.h: stock bodies insert QLatin1String
// operands via QString::fromAscii with NO surrounding quotes
// (readyKlipper @0x49674: fromAscii PLT @0x496d0 r1=addr,r2=-1,
// then __func__ via _ZN6QDebuglsEPKc @0x49704 -- no '"' stores),
// whereas qdebug.h:114 wraps QLatin1String in '"'...'"'. Swapping
// to the real header grows every qDebug chain in this TU.
// Stream layout/+0x08 buffer/+0x0c ref/+0x10 type/+0x14 space/
// +0x15 message_output matches qdebug.h Stream and stock stores
// (str [r4,#8] buffer, [r4,#12]=1 ref, [r4,#16] type, strb
// [r4,#20]/[r4,#21] @0x497a8..0x497b4). Declared-only dtor and
// const char* insert resolve to stock _ZN6QDebugD1Ev/_lsEPKc PLTs.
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
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned long t) { stream->ts << t; return maybeSpace(); }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(const QLatin1String &t) { stream->ts << QString::fromAscii(t.latin1()); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

// s_rodata_anchor_fn retained (measured): removing it shrinks
// doReadyKlipper 220B->102B (RELOC->STUB @0x49764) -- GCC 4.9 uses
// the used() __func__ string anchor to keep the qDebug()/
// __func__ .rodata pool feeding that body. No .symtab symbol
// (grep 0); kept as codegen seed only, does not name binary data.
static const char *__attribute__((used)) s_rodata_anchor_fn() { return __func__; }

namespace ffsdk {

class Mutex {
public:
    // Canonical per main_window.cpp / ff_batch8_ffsdk.cpp
    // (pthread_mutex_t sole member, 0x18). Unaccessed as a member
    // in this TU; size/offsets unchanged.
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};

template <typename T>
class Singleton {
public:
    static T *instance()
    {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }

    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};

} // namespace ffsdk

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1
};

class CameraControl;
class CameraFacade : public QObject {
public:
    // Six-Mutex canonical layout per camera_ui.cpp /
    // ff_batch8_singletons.cpp (real-Qt QObject is 8B, so pad0 is
    // 0x18 here vs 0x1c in the stub-Qt TU): ctor @0x230e60 runs
    // ffsdk::Mutex ctors at +0x08/+0x20/+0x38/+0x50/+0x68/+0x80
    // (verified asm), D1 @0x23153c reverse dtors; m_shotMutex
    // +0x38 locks doShotPicture, m_shotThreadMutex +0x80 guards
    // m_shotThreadStarted +0x9b (ctor strb 0 @0x230eb0). The
    // +0x08/+0x50 slots have no locker in any CameraFacade method,
    // so they are m_mutex0/m_mutex3 per camera_ui.cpp canonical
    // (24B Mutex type/offset is the verified part; no name guessed
    // beyond that TU's slot spelling). m_cameraRunning
    // +0x98, m_control +0x9c, total 0xa0. No member dereferenced
    // in this TU beyond the declared methods; offsets/sizes
    // unchanged. Typed +0x08 split re-verified 2026-12-14 lane-16
    // (rebrew 6.154.0): doFacadeStopStreamer/doCloseCameraSync/
    // slot_cameraNotifyEvent still RELOC-normalized match -- prior
    // 0xa0->0xb8 new-size inflation does not reproduce.
    ffsdk::Mutex m_mutex0;          // +0x08 (unnamed Mutex slot; 24B -> +0x20)
    ffsdk::Mutex m_openMutex;       // +0x20 (size 0x18 -> 0x38)
    ffsdk::Mutex m_shotMutex;       // +0x38 (doShotPicture MutexLocker)
    ffsdk::Mutex m_mutex3;          // +0x50 (unnamed Mutex slot)
    ffsdk::Mutex m_runningMutex;    // +0x68 (size 0x18 -> 0x80)
    ffsdk::Mutex m_shotThreadMutex; // +0x80 (startShotPictureThread guard)
    bool m_cameraRunning;           // +0x98
    uint8_t pad_99[0x02];           // +0x99..+0x9a
    bool m_shotThreadStarted;       // +0x9b (ctor strb 0 @0x230eb0)
    CameraControl *m_control;       // +0x9c
    CameraFacade();
    bool getCameraRunning();
    void setRtmpStreamStatus(bool enable);
    void closeCamera();
    void startShotPictureThread();
};

class RTMPControl : public QObject {
public:
};

enum APIType {
    APIType_0 = 0
};

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};

enum MainWidget {
    MAIN_WIDGET_HOME = 0,
    MAIN_WIDGET_BUILD = 1,
    MAIN_WIDGET_SETTINGS = 2,
    MAIN_WIDGET_FILAMENT = 3,
    MAIN_WIDGET_CALIBRATION = 4,
    MAIN_WIDGET_INFO = 5
};

enum NetworkType {
    NETWORK_TYPE_0 = 0
};

// Canonical names per main_window.cpp (only value 0 evidenced
// there for ExtruderType/Move_Mode; mangling uses the tag, not
// enumerators). Language_Type values per main_window.cpp
// chooseLanguage setters (LANG_CHINESE_TRA etc. there).
enum ExtruderType {
    EXTRUDER_TYPE_0 = 0
};

enum Move_Mode {
    MOVE_MODE_0 = 0
};

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

class Config {
public:
    void setGuideStatus(bool status);
    bool getRightFilamentDetect();
    bool getLanModeStatus();
    bool getCheckAppFrist();
    void setCheckAppFrist(bool status);
    bool getCameraStatus();
    void setCameraStatus(bool status);
    bool getCameraVideoStatus();
    void setInternalFilter(bool enable);
    void setExternalFilter(bool enable);
    bool getLcdProtect();
    bool getFlashCloudStatus();
};

class GetConfigFile {
public:
    // Binary singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT); ctor _ZN13GetConfigFileC1Ev @0xf8358
    // stores Config* at +0, configFile() @0xf8374 loads [this+0]
    // (canonical ff_batch8_ui_dialogs/ff_batch9_config_str/print_ui).
    // Empty class was 1B vs stock 4B; codegen-neutral here (only
    // getConfigFile()->configFile() chain touched, m_cfg unaccessed).
    Config *m_cfg; // +0x00
    Config *configFile();
};

extern GetConfigFile *getConfigFile();
extern bool ethInsertStatus();
extern void *facadeOpenStreamer(void *arg);
extern void *facadeStopStreamer(void *arg);
extern void *cameraHappendError(void *arg);
extern void *pthreadUpdateMainwindow(void *arg);
extern void *threadSnapShotVideo(void *arg);

class SerialObject : public QObject { // _ZTI12SerialObject @0x3d820c base _ZTI7QObject @0x6a14d8; _ZTV12SerialObject 56B @0x3d8218 (moc_meta_object.cpp canonical spelling); canonical layout serial_object.cpp
public:
    static const QMetaObject staticMetaObject; // 16B .rodata @0x3d7bc0 {super _ZN7QObject16staticMetaObjectE @0x6a14b8, _ZL31qt_meta_stringdata_SerialObject 840B @0x3d7bd0, _ZL25qt_meta_data_SerialObject 740B @0x3d7f18, extra _ZN12SerialObject25staticMetaObjectExtraDataE @0x3d8250}; declared-only here
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // 8B GLOBAL HIDDEN .rodata sec15 @0x3d8250 (SMO word3)
    static SerialObject *getInstance(const QString &path, int baud);
    void setRightFilamentDetect(bool enable);
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool b1, bool b2);
    void openExternalLoopFan();
    void openInternalLoopFan();
    void closeLoopFan();
};

class HotPlug : public QObject {
public:
    // Canonical per ff_batch11_print_wifi.cpp (slot_mountfailed
    // @0xcd4dc reads QString at +0xc; ctor zeroes thread at +8):
    // pthread_t m_thread +8, QString m_devName +0xc, total 0x10.
    pthread_t m_thread; // +8
    QString m_devName;  // +0xc
    HotPlug(QObject *parent = 0);
    void start();
};

class GlobalDomainManager : public QObject { // _ZTI19GlobalDomainManager @0x3e4e80 base _ZTI7QObject @0x6a14d8; _ZTV19GlobalDomainManager 56B @0x3e4e90 (moc_meta_object.cpp canonical spelling; declared-only here, m_domainMgr pointer use unchanged)
public:
    static const QMetaObject staticMetaObject; // 16B .rodata @0x3e4da0 {super _ZN7QObject16staticMetaObjectE @0x6a14b8, _ZL38qt_meta_stringdata_GlobalDomainManager 82B @0x3e4db0, _ZL32qt_meta_data_GlobalDomainManager 100B @0x3e4e04 (2 signals: sigDomainChanged idx0, sigAccountCleared idx1), extra _ZN19GlobalDomainManager25staticMetaObjectExtraDataE @0x3e4ec8}; declared-only here
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // 8B GLOBAL HIDDEN .rodata sec15 @0x3e4ec8 (SMO word3)
    void requestRefreshNow();
};

class AppClient : public QObject { // _ZTI9AppClient base _ZTI7QObject @0x6a14d8; _ZTV9AppClient 56B @0x3e4c70, staticMetaObject 16B .rodata @0x3e3770 (moc_app_client.cpp canonical spelling; real-Qt QObject base is 8B here so pad0 shrinks 8B->0 with m_isCnt staying +0x08 -- see below)
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // _ZN9AppClient25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3e4ca8 (SMO word3 extradata={0,0x26e751}); declared-only here
    uint8_t pad0[sizeof(QObject) == 8 ? 0 : 0x08];
    bool m_isCnt;                       // +0x08
    uint8_t pad1[0x2f3];
    GlobalDomainManager *m_domainMgr;   // +0x2fc (canonical app_client.cpp)
    // +0x300 was `unsigned long m_tid`: app_client.cpp canonical
    // names this slot pad3[0x04] ahead of m_regMutex +0x304
    // (getAppRegInfo locks +0x304); no tid use evidenced at +0x300
    // in either TU (no access here). Keep as pad, do not rename
    // without binary evidence.
    uint8_t pad2[0x04];                 // +0x300 (app_client.cpp pad3)

    bool getAppConnection();
    void appStartRegister();
    void setDelayVideoInfo();
    void doDeviceSliceCancel();
};

// Pointer-only forward decls for MainWindow tail slots below
// (canonical main_window.cpp spellings; never dereferenced here).
class ServerListener;
class UpdateManager;
namespace WIFINAMESPACE {
class Wifi;
} // namespace WIFINAMESPACE

class OrcaServer : public QObject { // _ZTI10OrcaServer @0x3e5bac base _ZTI7QObject @0x6a14d8; _ZTV10OrcaServer 56B @0x3e5bb8; _ZL29qt_meta_stringdata_OrcaServer 1255B @0x3e5420, _ZL23qt_meta_data_OrcaServer 660B @0x3e5908; delete in startOrcaServerAlwayOpen dispatches via vtable
public:
    static const QMetaObject staticMetaObject; // 16B .rodata @0x3e5410 {super _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata @0x3e5420, data @0x3e5908, extra _ZN10OrcaServer25staticMetaObjectExtraDataE @0x3e5bf0}; declared-only here
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // 8B GLOBAL HIDDEN .rodata sec15 @0x3e5bf0 (SMO word3)
    void setLanMode(bool lan);
    void stopServer();
    // signals received via disconnect(SIGNAL(...)) in startOrcaServerAlwayOpen
};

namespace Ui { class Home; }

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE
public:
    // ui +0x14 per ff_batch11_dialogs.cpp canonical Home
    // (Ui::Home *ui; dialogs ctor sets it; no access in this TU
    // beyond construction/show). Tail pad preserves the proven
    // +0x28 allocation size (former pad[0x28-sizeof(QDialog)]).
    Ui::Home *ui; // +0x14 (canonical ff_batch11_dialogs.cpp)
    uint8_t padTail[0x28 - 0x18]; // +0x18..+0x28
    static Home *instHome;
    Home(QWidget *parent = 0);
};

class NetworkWifi : public QDialog { // _ZTI11NetworkWifi base _ZTI7QDialog
public:
    static NetworkWifi *instNetworkWifi;
    void changeUIForWIFIDisconnect();
};

class NetworkEth : public QDialog { // _ZTI10NetworkEth base _ZTI7QDialog
public:
    static NetworkEth *instNetworkEth;
};

class NetworkHot : public QDialog { // _ZTI10NetworkHot base _ZTI7QDialog
public:
    static NetworkHot *instNetworkHot;
};

class NetworkStatic : public QDialog { // _ZTI13NetworkStatic base _ZTI7QDialog
public:
    static NetworkStatic *instNetworkStatic;
};

class NetworkMode : public QDialog { // _ZTI11NetworkMode base _ZTI7QDialog
public:
    static NetworkMode *instNetworkMode;
};

class FlashConfig : public QWidget {
public:
    static FlashConfig *instFlashConfig;
};

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog
public:
    static PolarConfig *instPolarConfig;
};

class ShowCameraPicture : public QDialog { // _ZTI17ShowCameraPicture base _ZTI7QDialog
public:
    static ShowCameraPicture *instShowCameraPicture;
};

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture base _ZTI7QDialog
public:
    static ShowBigPicture *instShowBigPicture;
};

class PlayCameraVideo : public QDialog { // _ZTI15PlayCameraVideo base _ZTI7QDialog
public:
    static PlayCameraVideo *instPlayCameraVideo;
};

namespace Ui { class LcdProtect; }
class LcdProtect : public QDialog {
public:
    // ui +0x14 (ctor @0x1aa0fe str [r5,#20] after new(4) for Ui,
    // setupUi), QString message +0x18 (ctor @0x1aa104 str
    // shared_null @0x6a1598 at [r5,#24]); total 0x1c (caller
    // new @0x499f6 r0=28 in showLcdProtect). No member access
    // here beyond construction; offsets unchanged.
    Ui::LcdProtect *ui; // +0x14
    QString m_message;  // +0x18 (QString shared_null init in ctor)
    static LcdProtect *instLcdProtect;
    LcdProtect(QWidget *parent = 0);
};

class QrencodeApp : public QWidget {
public:
    static QrencodeApp *instQrencodeApp;
    void showNoNetwork();
    void showUserName(bool show);
    void showUserThum(bool show);
    void clearUserThum();
    void registerTimeOut();
    void showExistOutFailed();
};

class GuiderQrencode : public QWidget {
public:
    static GuiderQrencode *instGuiderQrencode;
    void showUserName(bool show);
    void showUserThum(bool show);
    void registerTimeOut();
};

class Settings : public QDialog { // _ZTI8Settings base _ZTI7QDialog
public:
    static Settings *instSettings;
    void updateCameraPage(bool exist);
    void changeCameraPage(bool status);
    void appDoCircleFanControl(std::string internal, std::string external);
    void appDoCalibration(std::string a, std::string b);
};

class Print : public QDialog { // _ZTI5Print base _ZTI7QDialog
public:
    static Print *instPrint;
    void connectOrcaServer(bool enable);
};

// Canonical interior per include/classes/LoadFilament.h +
// ChangeFilament.h + ff_batch11_dialogs.cpp (memberful twins):
// LoadFilament ctor @0x11bb68: ui +0x14, m_timer +0x18, m_serial
// +0x1c, m_targetTemp +0x20, m_retryCount +0x24, m_elapsedSec +0x28,
// m_isIdle +0x2c, pad +0x2d..0x33, m_state +0x34, m_stateCountdown
// +0x38, m_extrudeAmount +0x3c, m_filType +0x40 (Filament_Type).
// ChangeFilament ctor @0x1a6cb4: same head through m_isIdle, then
// m_filType +0x34, m_state +0x38, m_extrudeAmount +0x3c, m_feedRate
// +0x40 (interior order differs from Load at +0x34). Pointer-only
// here (only inst*/close used below); interior unaccessed, so no
// member spelling is emitted and -O2 codegen is unchanged.
class LoadFilament : public QWidget {
public:
    static LoadFilament *instLoadFilament; // _ZN12LoadFilament16instLoadFilamentE 4B GLOBAL .bss sec26 @0x6a207c
    static const QMetaObject staticMetaObject; // 16B @0x3db738, super _ZN7QWidget16staticMetaObjectE @0x6a1820, stringdata _ZL31qt_meta_stringdata_LoadFilament 187B @0x3db748, data _ZL25qt_meta_data_LoadFilament 220B @0x3db804
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // _ZN12LoadFilament25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3db9fc (SMO word3 extradata={0,0x26b36d})
};

class ChangeFilament : public QWidget {
public:
    static ChangeFilament *instChangeFilament; // _ZN14ChangeFilament18instChangeFilamentE 4B GLOBAL .bss sec26 @0x6a22c0
    static const QMetaObject staticMetaObject; // 16B @0x3e2c00, super _ZN7QWidget16staticMetaObjectE @0x6a1820, stringdata _ZL33qt_meta_stringdata_ChangeFilament 189B @0x3e2c10, data _ZL27qt_meta_data_ChangeFilament 220B @0x3e2cd0
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // _ZN14ChangeFilament25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3e2ecc (SMO word3 extradata={0,0x26dea1})
};

class ClearFilament : public QWidget {
public:
    static ClearFilament *instClearFilament; // _ZN13ClearFilament17instClearFilamentE 4B GLOBAL .bss sec26 @0x6a209c
};

class Filament : public QDialog { // _ZTI8Filament base _ZTI7QDialog
public:
    static Filament *instFilament; // _ZN8Filament12instFilamentE 4B GLOBAL .bss sec26 @0x6a1920
};

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog
public:
    static PreBuild *instPreBuild; // _ZN8PreBuild12instPreBuildE 4B GLOBAL .bss sec26 @0x6a1948
};

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    static ShowFileList *instShowFileList; // _ZN12ShowFileList16instShowFileListE 4B GLOBAL .bss sec26 @0x6a18f8
};

class MachineInfo : public QDialog { // _ZTI11MachineInfo base _ZTI7QDialog
public:
    static MachineInfo *instMachineInfo; // _ZN11MachineInfo15instMachineInfoE 4B GLOBAL .bss sec26 @0x6a22ac
    void updatePowerOff();
};

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject; // 16B @0x3da380, super _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata _ZL30qt_meta_stringdata_FlashClient 636B @0x3da390, data _ZL24qt_meta_data_FlashClient 500B @0x3da60c
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // _ZN11FlashClient25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3da858 (SMO word3 extradata={0,0x26aa2d})
    // Canonical interior per include/classes/FlashClient.h +
    // polar_flash_client.cpp FlashClient (QObject 8B base):
    // +0x08 word, std::string slots m_str_0c/m_str_14("/data")/
    // m_str_20[12]/m_str_50[5]/m_str_68[7]/m_str_90.. (ctor empty-rep
    // 0x6a12ac, not QString shared_null 0x6a1598), raw word gaps
    // +0x10/+0x18/+0x1c/+0x64/+0x84..+0x8c/+0x98/+0xac/+0xb0/+0xb4/
    // +0xb8..0xd7 (m_wordsB8[8], memset 32B @0x102c54)/+0xd8/+0xdc,
    // +0xe0 int m_downloadProgress, +0xe4 pthread_mutex_t (24B)
    // m_statusMutex, +0xfc pthread_mutex_t (24B) m_dlMutex, 0x114.
    // Only cloudRun
    // called here (m_flashClient->cloudRun), so no interior access
    // and no codegen change.
    void cloudRun();
};

// PrinterStatusManager: 4B trivially-copyable by-value class.
// Evidence: setter _ZN10MainWindow23setPrinterStatusManagerE20PrinterStatusManager
// @0x55d78 takes it in r1 and stores one word (str.w r8,[r7,#468]
// @0x55e22, +0x1d4 under m_psMutex +0x23c); getter
// _ZN10MainWindow23getPrinterStatusManagerEv @0x461e8 returns the
// +0x1d4 word directly in r0 (ldr.w [r4,#468] @0x461f6, no sret).
// No accessor dereferences a named subfield in either body (whole-
// word copy only), so no DWARF/meta name is evidenced for the sole
// 4B slot; `value` is an un-evidenced placeholder name kept only
// to give the class its proven 4B size -- do not read semantics
// into it. Distinct from PrinterStatus (large status struct,
// _Z11status2jsonRK13PrinterStatusRSs), which this is not.
// main_window.cpp spells the +0x1d4 slot/return as int (ABI-
// identical 4B, RELOC there); this TU keeps the class spelling
// its setter mangling requires.
class PrinterStatusManager {
public:
    int value; // +0x00 sole 4B slot (whole-word copy only; name un-evidenced)
};

// UiLabel4 view per ff_batch7_ui.cpp (canonical OneLableDialog
// ui type): widget@+0, label@+4; ctor new(8) @0xe4ae8 stored
// at [this,#20] @0xe4afa, setLabelText @0xe48e0 ldr [this,#20]
// then [ui,#4] -> QLabel::setText. Local spelling: this TU's
// real-Qt build has no Ui::OneLableDialog declared elsewhere.
struct UiLabel4_OneLable {
    QWidget *widget; // +0x00 "widget" (setupUi store)
    QLabel *label;   // +0x04 "label" (setLabelText @0xe48e0)
};

class OneLableDialog : public QDialog { // _ZTI14OneLableDialog base _ZTI7QDialog
public:
    // ui +0x14 (ctor @0xe4afa str [r5,#20]; setLabelText @0xe48e0
    // ldr [r0,#0x14] then [ui,#4] label per ff_batch7_ui.cpp
    // UiLabel4), QString message +0x18 (ctor @0xe4b00 str
    // shared_null @0x6a1598 at [r5,#24]); total 0x1c. No member
    // access here beyond construction; offsets unchanged.
    UiLabel4_OneLable *ui; // +0x14 (UiLabel4* in ff_batch7_ui.cpp)
    QString m_message;  // +0x18 (ctor arg stored, shared_null init)
    static OneLableDialog *instOneLableDialog;
    OneLableDialog(QString msg, QWidget *parent = 0);
};

namespace Ui { class SelectDialog; }
class SelectDialog : public QDialog { // _ZTI12SelectDialog base _ZTI7QDialog
public:
    // ui +0x14 per ff_batch11_dialogs.cpp canonical SelectDialog
    // (ctor @0xcf34c str [r4,#20] after new 0x14, setupUi
    // @0xcfa14); total 0x18 there. No member access here beyond
    // close() on the singleton; size grows from QDialog 0x14 to
    // the canonical 0x18 -- no allocation of SelectDialog occurs
    // in this TU, so no codegen changes.
    Ui::SelectDialog *ui; // +0x14 (canonical ff_batch11_dialogs.cpp)
    static SelectDialog *instSelectDialog;
};

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3
};

class ConfirmDialog : public QDialog { // _ZTI13ConfirmDialog base _ZTI7QDialog
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

class UncompressDialog : public QDialog { // _ZTI16UncompressDialog base _ZTI7QDialog
public:
    static UncompressDialog *instUncompressDialog;
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog
public:
    static CloudDownLoadProgress *instCloudDownLoadProgress;
};

class CloudDecompressingDialog : public QDialog { // _ZTI24CloudDecompressingDialog @0x3e8214 (12B OBJECT GLOBAL sec15) base _ZTI7QDialog
public:
    // FirmwareExe .symtab: _ZN24CloudDecompressingDialog28instCloudDecompressingDialogE
    // @0x6a25c8 4B OBJECT GLOBAL .bss (same 4B singleton pattern as
    // sibling instCloudSliceQueueDialog @0x6a25a8 / instCloudTaskLoadingDialog
    // @0x6a25c4 in this TU); was undeclared here (only closeDialog()).
    // No member access in this TU, so codegen-neutral until a body reads it.
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    static void closeDialog();
};

class CloudSliceQueueDialog : public QDialog { // _ZTI21CloudSliceQueueDialog base _ZTI7QDialog
public:
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
    void setQueueNumber(int num);
};

class CloudSliceProgressDialog : public QDialog { // _ZTI24CloudSliceProgressDialog base _ZTI7QDialog
public:
    static CloudSliceProgressDialog *instCloudSliceProgressDialog;
    void setProgressValue(int val);
};

namespace Ui { class CloudTaskLoadingDialog; }
class CloudTaskLoadingDialog : public QDialog { // _ZTI22CloudTaskLoadingDialog base _ZTI7QDialog
public:
    // ui +0x14 (ctor @0x26566a str [r5,#20] after new(12) for Ui,
    // setupUi); +0x18 tail preserves total 0x1c (no second field
    // evidenced in ctor/dtor -- dtor @0x265474 touches only Ui).
    Ui::CloudTaskLoadingDialog *ui; // +0x14
    uint8_t padTail[0x1c - 0x18];   // +0x18..+0x1c
    static CloudTaskLoadingDialog *instCloudTaskLoadingDialog;
    CloudTaskLoadingDialog(QWidget *parent = 0);
};

struct Ui_MainWindow {
    // Layout proven by Ui_MainWindow::setupUi @0x5e304: each field's
    // ctor PLT + setObjectName string at its [r4,#imm] store.
    // +0x08 QToolButton "Next", +0x0c QWidget "languageWidget",
    // +0x44 QPushButton "drop", +0x48 QLabel "selectLan", +0x50
    // QWidget "gridLayoutWidget", +0x5c QLabel "printerName".
    // Sibling ff_batch10_ui_core.cpp names (w_08/label48/stacked5c)
    // are superseded by this evidence.
    QWidget *centralWidget;         // +0x00 "centralWidget" QWidget C1 @0x5e390
    QWidget *guiderWidget;          // +0x04 "guiderWidget" QWidget C1 @0x5e3e8
    QToolButton *btnNext08;         // +0x08 "Next" QToolButton C1 @0x5e436
    QWidget *languageWidget;        // +0x0c "languageWidget" QWidget C1 @0x5e4b6
    // Language buttons +0x10..+0x40 are QToolButton (setupUi ctor
    // PLT 0x2efc8 -> GOT 0x69eecc _ZN11QToolButtonC1EP7QWidget at
    // each [r4,#imm] store, e.g. +0x10 @0x5e524, +0x40 @0x5eab8;
    // matches main_window.cpp Ui_MainWindow).
    QToolButton *btnChinese;        // +0x10
    QToolButton *btnEnglish;        // +0x14
    QToolButton *btnJapanese;       // +0x18
    QToolButton *btnGerman;         // +0x1c
    QToolButton *btnFrence;         // +0x20 (stock spelling)
    QToolButton *btnSpanish;        // +0x24
    QToolButton *btnKorean;         // +0x28
    QToolButton *btnItaliano;       // +0x2c
    QToolButton *btnPortuguese;     // +0x30
    QToolButton *btnTurkish;        // +0x34
    QToolButton *btnRussian;        // +0x38
    QToolButton *btnChineseTra;     // +0x3c
    QToolButton *btnPolish;         // +0x40 "btnPolish" QToolButton C1 @0x5eab8
    QPushButton *drop;              // +0x44 "drop" QPushButton C1 @0x5eb2e (canonical ff_batch10_ui_core.cpp; was btnSkip44)
    QLabel *selectLan;              // +0x48 "selectLan" QLabel C1 @0x5eba2
    QWidget *mainWidget;            // +0x4c "mainWidget" QWidget C1 @0x5ec42
    QWidget *gridLayoutWidget;      // +0x50 "gridLayoutWidget" QWidget C1 @0x5ec92
    QGridLayout *gridLayout;        // +0x54 QGridLayout C1 @0x5ecda
    QWidget *widgetbar;             // +0x58 "widgetbar" QWidget C1 @0x5ed3a
    QLabel *printerName;            // +0x5c "printerName" QLabel C1 @0x5edaa
    // +0x60..+0x78 QToolButton (ctor PLT 0x2efc8 at each store,
    // e.g. top_wifi @0x5ee14, paValue @0x5f270).
    QToolButton *top_wifi;               // +0x60
    QToolButton *top_bed;                // +0x64
    QToolButton *top_R;                  // +0x68
    QToolButton *top_usb;                // +0x6c
    QToolButton *top_cloud;              // +0x70
    QToolButton *top_camera;             // +0x74
    QToolButton *paValue;                // +0x78 "paValue" (setupUi @0x5f270 store, setObjectName @0x399c0c; main_window.cpp)
    // +0x7c/+0x80 QPushButton (ctor PLT 0x322c8 -> GOT 0x69ff7c):
    // doRetryTimes/doDebugMemInfo call QAbstractButton::setText
    // PLT 0x316b0 on these (QLabel::setText is PLT 0x300f8 instead).
    QPushButton *pushButton;             // +0x7c (setupUi: setObjectName "pushButton"; doRetryTimes writes retry count)
    QPushButton *memInfo;                // +0x80 (setupUi: setObjectName "memInfo"; doDebugMemInfo writes it)
    QWidget *widgetBtn;             // +0x84 (setupUi: setObjectName "widgetBtn", QWidget ctor)
    // +0x88..+0x9c QToolButton (ctor PLT 0x2efc8, e.g. btnHome @0x5f43e).
    QToolButton *btnHome;           // +0x88
    QToolButton *btnSettings;       // +0x8c
    QToolButton *btnFilament;       // +0x90
    QToolButton *btnCalibration;    // +0x94
    QToolButton *btnBuild;          // +0x98
    QToolButton *btnInfo;           // +0x9c
};

class FanRunInfo {
public:
    // Canonical layout per main_window.cpp / ff_batch10_o0_sdk_o2.cpp
    // (12-bool block, ctor clears all but +0x04/+0x0a; chamberFan
    // +0x02, light +0x04, tvocFanOn +0x0a). Unaccessed in this TU
    // (no Singleton<FanRunInfo> use here), so spelling the bools is
    // codegen-neutral; sizeof stays 0x24.
    bool b0, b1;
    bool chamberFan; // +0x02
    bool b3;
    bool light; // +0x04
    bool b5, b6, b7, b8, b9;
    bool tvocFanOn; // +0x0a
    bool b11;
    ffsdk::Mutex m_mutex; // +0x0c (size 0x18 -> 0x24)
    FanRunInfo();
    void initFanInfo();
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow 12B @0x3d47fc base _ZTI11QMainWindow @0x6a12f8; _ZTV10MainWindow 256B @0x3d4808; staticMetaObject 16B .rodata sec15 @0x3d2c20 {super _ZN11QMainWindow16staticMetaObjectE @0x6a1260, _ZL29qt_meta_stringdata_MainWindow 4060B @0x3d2c30, _ZL23qt_meta_data_MainWindow 3040B @0x3d3c0c, extra _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908} (ff_batch8_singletons.cpp canonical spelling)
public:
    static MainWindow *instMainWindow; // _ZN10MainWindow14instMainWindowE 4B GLOBAL .bss sec26 @0x6a1878
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B) // _ZN10MainWindow25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3d4908 (SMO word3 extradata={0,0x266895}); declared-only here
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    SerialObject *m_serial;         // +0x14
    QString m_videoFile;            // +0x18
    uint8_t pad0[0x0c];
    Machine_Status m_machineStatus; // +0x28
    ffsdk::Mutex m_fileNameMutex;   // +0x2c
    uint8_t pad1[0x18];
    QString m_printFileName;        // +0x5c
    ffsdk::Mutex m_statusMutex;     // +0x60
    ffsdk::Mutex m_calMutex;        // +0x78
    // pad2 split per canonical main_window.cpp (setMoveMode/getMoveMode
    // @0x45xxx lock m_moveMutex +0x94 around m_moveMode +0x90; enum
    // Move_Mode there). No access in this TU; offsets unchanged.
    Move_Mode m_moveMode;           // +0x90 (canonical type per main_window.cpp setMoveMode)
    ffsdk::Mutex m_moveMutex;       // +0x94 (size 0x18 -> 0xac)
    uint8_t pad2c0[0x18];           // +0xac..+0xc4 (remainder of former pad2)
    QString m_errorCodeStr;         // +0xc4
    QMutex m_errorCodeMutex;        // +0xc8
    ffsdk::Mutex m_streamMutex;     // +0xcc (size 0x18 -> 0xe4)
    ffsdk::Mutex m_orcaMutex;       // +0xe4 (size 0x18 -> 0xfc)
    uint8_t pad2b[0x34];
    // +0x130 canonical name m_cloudState per ff_batch8_ui_extra.cpp /
    // ff_batch10_ui_core.cpp / polar_flash_client.cpp (showCloudDownloadProgress
    // @0x460a0 compares ==1 Flash / ==3 Polar branches at this slot;
    // cloudConnectedSuccessful below stores 1 on cloudRun). Same 4B slot;
    // former m_cloudRunFlag here was the same storage, less specific.
    int m_cloudState;               // +0x130 (alias m_cloudRunFlag, superseded)
    // +0x134 int m_downloadProgress per ff_batch8_ui_extra.cpp /
    // ff_batch10_ui_core.cpp MainWindow view (showCloudDownloadProgress
    // @0x460a0 max-tracks this slot across Flash/App/Orca branches;
    // cloudProgressShow zeroes it with +0x138). Former pad2b2 was the
    // same 4B slot, unnamed. Splitting keeps all later offsets.
    int m_downloadProgress;         // +0x134 (cloudProgressShow zeroes)
    // +0x138 canonical name m_appDownloading per ff_batch8_ui_extra.cpp
    // (showCloudDownloadProgress @0x460a0 ldrb gates AppClient branch;
    // appProgressShow @0x53b6a sets this byte only on app path;
    // cloudProgressClose clears it as generic close). Same offset/type.
    bool m_appDownloading;          // +0x138 (cloudProgressClose clears)
    uint8_t pad2b3[0x03];           // +0x139..+0x13c
    QTimer *m_cloudTimer;           // +0x13c (cloudProgressClose)
    bool m_appOpen;                 // +0x140
    uint8_t pad2c[0x03];
    AppClient *m_appClient;         // +0x144
    OrcaServer *m_orcaServer;       // +0x148
    // Split per canonical main_window.cpp: m_cameraOpenDelay @0x14d
    // (cameraOpenDelay @0x457cc strb.w [r0,#0x14d]); no access here.
    // +0x14c canonical name m_orcaDownloading per ff_batch8_ui_extra.cpp
    // (showCloudDownloadProgress @0x460b0 ldrb gates OrcaServer branch;
    // cloudProgressShow @0x5397c zeroes this byte with +0x138).
    bool m_orcaDownloading;         // +0x14c (cloudProgressClose clears)
    bool m_cameraOpenDelay;         // +0x14d
    uint8_t pad2d1[0x02];           // +0x14e..+0x150
    QTimer *m_facadeTimer;          // +0x150
    int m_facadeRetryCount;         // +0x154
    bool m_videoOpen;               // +0x158
    uint8_t pad2e[0x03];
    QString m_pushUrl;              // +0x15c
    // +0x160/+0x164 stream addresses per main_window.cpp:
    // AppClient::getStreamAddress @0x1b1d3c ldr [r3,#0x160] and
    // getHlsStreamAddress @0x1b1dcc ldr [r3,#0x164] (QString
    // refcount copy) prove 4B QString slots; they split former
    // pad2f[0x08] at identical offsets, unaccessed in this TU.
    QString m_streamAddr;           // +0x160
    QString m_hlsStreamAddr;        // +0x164
    QMutex m_ailiMutex;             // +0x168
    RTMPControl *m_rtmpControl;     // +0x16c
    QMutex m_rtmpMutex;             // +0x170
    // Pad splits per canonical main_window.cpp (same offsets; no access
    // in this TU except m_cameraExist/m_wifiNoNetStatus/m_ntpThread).
    // +0x1d0 is m_fanRunInit (initFanRunInfo @0x44cb0: strb.w 1,
    // [r0,#0x1d0]); formerly misnamed m_isPausePrint, no access either TU.
    pthread_mutex_t m_cameraMutex;  // +0x174 (size 0x18 -> 0x18c)
    bool m_cameraOpBusy;            // +0x18c
    uint8_t pad3a[0x0b];            // +0x18d..+0x198
    Ui_MainWindow *ui;              // +0x198
    MainWidget m_mainWidget;        // +0x19c
    bool m_isError;                 // +0x1a0 (main_window.cpp resetIsError)
    uint8_t pad4a0[0x03];           // +0x1a1..+0x1a4
    int m_errorCode;                // +0x1a4
    bool m_printStatus;             // +0x1a8
    // +0x1a9 USB-inserted bool per ff_batch10_ui_core.cpp MainWindow
    // (slot_usbNotifyEvent @0x557d4 strb/ldrb [this,#0x1a9];
    // MoreInfo::on_getCfg/on_putCfg_clicked gate /media cp on it).
    // Splits former pad4a1 at identical offset; unaccessed here.
    bool m_usbInserted;             // +0x1a9 (ff_batch10_ui_core.cpp)
    bool m_cameraExist;             // +0x1aa
    uint8_t pad4a[0x01];
    HotPlug *m_hotPlug;             // +0x1ac
    // +0x1b0 m_wifi per main_window.cpp / ff_batch11_dialogs.cpp
    // (WIFINAMESPACE::Wifi*, wifiApStop/wifiStaStop call sites):
    // 4B pointer splits former pad4b at identical offset,
    // unaccessed in this TU.
    WIFINAMESPACE::Wifi *m_wifi;       // +0x1b0
    NetworkType m_networkType;      // +0x1b4
    int m_printBuildTime;           // +0x1b8 (main_window.cpp setPrintBuildTime)
    int m_printTimeUsed;            // +0x1bc
    uint8_t pad5[0x0c];             // +0x1c0..+0x1cc
    int m_readyKlipperFlag;         // +0x1cc
    bool m_fanRunInit;              // +0x1d0 (initFanRunInfo @0x44cb0 strb.w [r0,#0x1d0])
    // Split per canonical main_window.cpp (same offsets; no access
    // here except m_networkIp/m_wifiFailCount): m_opFilament @0x1d2
    // (setOperationFilament @0x465a8),
    // m_printerStatusManager @0x1d4 (getPrinterStatusManager
    // @0x461e8), m_timer @0x1dc (stopRealPthread @0x44c98),
    // m_wifiSsid @0x1e8 (checkWifiSuccess @0x536a8).
    uint8_t pad6[0x01];             // +0x1d1
    bool m_opFilament;              // +0x1d2
    uint8_t pad6a[0x01];            // +0x1d3
    PrinterStatusManager m_printerStatusManager;     // +0x1d4
    QString m_networkIp;            // +0x1d8
    QTimer *m_timer;                // +0x1dc
    int m_wifiFailCount;            // +0x1e0
    bool m_wifiDisconnected;        // +0x1e4
    uint8_t pad7a[0x03];            // +0x1e5..+0x1e8
    QString m_wifiSsid;             // +0x1e8
    uint8_t pad7[0x08];             // +0x1ec..+0x1f4
    pthread_t m_ntpThread;          // +0x1f4
    bool m_ntpSyncStarted;          // +0x1f8
    uint8_t pad7b[0x01];
    bool m_wifiNoNetStatus;         // +0x1fa
    uint8_t pad8[0x01];
    QMutex m_wifiNoNetMutex;        // +0x1fc
    uint8_t pad8b[0x08];
    bool m_cameraStatus;            // +0x208
    uint8_t pad9[0x03];
    pthread_mutex_t m_netMutex;     // +0x20c (size 0x18 -> 0x224)
    pthread_mutex_t m_ipMutex;      // +0x224 (size 0x18 -> 0x23c)
    pthread_mutex_t m_psMutex;      // +0x23c (size 0x18 -> 0x254; main_window.cpp)
    pthread_mutex_t m_extMutex;     // +0x254 (size 0x18 -> 0x26c)
    pthread_mutex_t m_pageMutex;    // +0x26c (size 0x18 -> 0x284)
    // Tail per canonical main_window.cpp (setExtruderType
    // _ZN10MainWindow15setExtruderTypeE12ExtruderType; setters there).
    // No access in this TU; offsets unchanged.
    ExtruderType m_extruderType;   // +0x284 (main_window.cpp)
    pthread_mutex_t m_homeMutex;   // +0x288 (size 0x18 -> 0x2a0)
    pthread_mutex_t m_ledMutex;    // +0x2a0 (size 0x18 -> 0x2b8)
    bool m_openLed;                // +0x2b8
    // Tail per main_window.cpp: m_serverListener +0x2d0
    // (ff_batch8_ui_dialogs.cpp MainWindow; AppClient::
    // doNimLogouted @0x1b99fc setBindStatus(0) on it) and
    // m_updateManager +0x2e4 (ff_batch11_dialogs.cpp): 4B
    // pointers split former pad9b at identical offsets,
    // unaccessed in this TU.
    uint8_t pad9b[0x17];           // +0x2b9..+0x2d0
    ServerListener *m_serverListener; // +0x2d0
    uint8_t pad9c[0x0c];           // +0x2d4..+0x2e0
    FlashClient *m_flashClient;       // +0x2e0 (cloudConnectedSuccessful)
    UpdateManager *m_updateManager;   // +0x2e4
    Language_Type m_language;      // +0x2e8 (main_window.cpp)

    static void *ntpSyncThread(void *arg);

    void initFanRunInfo();
    void doErrorKlipper(QString msg);
    QString getErrorCode();
    void setWifiNoNetStatus(bool status);
    bool getWifiNoNetStatus();
    void mainClostHostpod();
    void setMainJustNetworkIp(std::string ip);
    QString getMainNetworkIp();
    bool getNetworkConnectStatus();
    void doRetryTimes(int times);
    void doDebugMemInfo(int mem);
    void doGuiderTranlate();
    QString getPrintFileName();
    void doReadyKlipper();
    void showLcdProtect();
    void initFilamentDetect();
    void initClearEthStatus();
    void setErrorCode(QString code);
    void setMainMachineStatus(Machine_Status status);
    void startHotPlug();
    void doChangeUserName();
    void doChangeUserThum();
    void startOrcaServerAlwayOpen();
    void doMainNimConnected();
    void stopOrcaServer();
    bool syncSystemTimeByNtpClient();
    void startNtpSyncAfterNetwork();
    void startAiliLive();
    void openVideoStream();
    void slotFacadeOpenFinish(bool isCnt);
    void closeVideoStream();
    void setMainNetworkIp(std::string ip);
    void doMainAppDisconnect();
    void doFacadeStopStreamer();
    void doCameraErrorReopen();
    void doSetCameraStatus(bool status);
    void doCloseCameraSync();
    void checkFirmwareVersion();
    void connectEthSuccess();
    void startConnectEth();
    void clearAgoState();
    void slot_cameraNotifyEvent(dev_action_t action);
    void setOpenLed(bool open);
    void initLed();
    void startPthread();
    void createPrintVideo(QString file);
    void updateStatusBarInfo();
    void slotWifiNoNet(bool noNet);
    void closeHomeWidget();
    void closeFileListWidget();
    void closeSettingsWidget();
    void closeFilamentWidget();
    void closeInfoWidget();
    void showMainIcon(MainWidget w);
    void changeMainwindow(MainWidget w);
    void on_settings_clicked();
    void showMainwindow();
    void guiderCompleteGoMain();
    void doShowHome();
    void setEnableWhenWaitMovie(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6);
    void closeCloudSliceWidget();
    void showPrintWidget(QString file, bool b1, bool b2, int idx);
    void guiderPrintWidget();
    void uncompressFinishedPrint(QString file, bool b1, bool b2, int idx);
    void doCloudSliceQueueUpdate(int num);
    void doCloudSliceProgressUpdate(int progress);
    void doDeviceCancelSlice();
    void doCloudSliceEnd();
    void doCloudSliceCompleted();
    void readyKlipper();
    void higherLcdDisplay();
    void lowerLcdDisplay();
    void doMemInfoMin();
    void dropCaches();
    void doMainFlashMachineInfo();
    void doClearUserThum();
    void delayNotifyWanBind();
    void doMainNimLoginFailed();
    void doRegTimeOut();
    void doPintBuildToMain();
    void doPrintPauseToMain();
    void cloudConnectedSuccessful();
    void cloudProgressClose();
    void slot_disconnected();
    void setPrinterStatusManager(PrinterStatusManager status);
    void startPrinterOs();
    void printerOSRegisterSuccessful();
    void slot_connected();
    void emitReadyKlipper();
    void emitShowLcdProtect();
    void checkAppTip();
    void doMainAppDisconnectFailed();
    void dialogOneButtonShow(Icon_Type icon, QString msg);
};

// initFanRunInfo (0x00044cb0) is bound in main_window.cpp; the duplicate
// ADDRESS body formerly here duplicated that VA across TUs. Kept out to
// zero duplicate VAs: this TU's row for 0x44cb0 in rebrew-functions.toml
// carries no file= and resolves via main_window.cpp.

// ADDRESS: FIRMWAREEXE 0x00044968
// SYMBOL: _ZN10MainWindow14doErrorKlipperE7QString
void MainWindow::doErrorKlipper(QString msg)
{
    OneLableDialog::instOneLableDialog = new OneLableDialog(msg, 0);
    OneLableDialog::instOneLableDialog->show();
}

// MainWindow::checkAppTip @0x00044b60 (276B, _ZN10MainWindow11checkAppTipEv; no ADDRESS anchor:
// unbound near-miss, cf. TU header -- GCC 4.9 hoists the shared tr() temp differently).
void MainWindow::checkAppTip()
{
    if (getConfigFile()->configFile()->getCheckAppFrist()) {
        if (ConfirmDialog::instConfirmDialog) {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Please upgrade the slicer software to version V1.7.3 or later."));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please upgrade the slicer software to version V1.7.3 or later."), ConfirmDialog::tr("Ok"), 0);
        }
        ConfirmDialog::instConfirmDialog->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x00044e48
// SYMBOL: _ZN10MainWindow12getErrorCodeEv
QString MainWindow::getErrorCode()
{
    QString code;
    m_errorCodeMutex.lock();
    code = m_errorCodeStr;
    m_errorCodeMutex.unlock();
    return code;
}

// ADDRESS: FIRMWAREEXE 0x00045024
// SYMBOL: _ZN10MainWindow18setWifiNoNetStatusEb
void MainWindow::setWifiNoNetStatus(bool status)
{
    QMutexLocker locker(&m_wifiNoNetMutex);
    m_wifiNoNetStatus = status;
}

// ADDRESS: FIRMWAREEXE 0x000450a8
// SYMBOL: _ZN10MainWindow18getWifiNoNetStatusEv
bool MainWindow::getWifiNoNetStatus()
{
    QMutexLocker locker(&m_wifiNoNetMutex);
    return m_wifiNoNetStatus;
}

// MainWindow::doMainAppDisconnectFailed @0x0004563c (296B, _ZN10MainWindow25doMainAppDisconnectFailedEv; no ADDRESS anchor:
// unbound near-miss, cf. TU header).
void MainWindow::doMainAppDisconnectFailed()
{
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->showExistOutFailed();
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_3, tr("Unbinding failed"));
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_3, tr("Unbinding failed"), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x00046204
// SYMBOL: _ZN10MainWindow16mainClostHostpodEv
void MainWindow::mainClostHostpod()
{
    pthread_mutex_lock(&m_ipMutex);
    m_networkIp = "";
    m_networkType = NETWORK_TYPE_0;
    ui->paValue->setText(m_networkIp);
    pthread_mutex_unlock(&m_ipMutex);
}

// ADDRESS: FIRMWAREEXE 0x0004626c
// SYMBOL: _ZN10MainWindow20setMainJustNetworkIpESs
void MainWindow::setMainJustNetworkIp(std::string ip)
{
    QString str;
    m_networkIp = str.fromStdString(ip);
}

// ADDRESS: FIRMWAREEXE 0x000462ec
// SYMBOL: _ZN10MainWindow16getMainNetworkIpEv
QString MainWindow::getMainNetworkIp()
{
    QString ip;
    pthread_mutex_lock(&m_ipMutex);
    ip = m_networkIp;
    pthread_mutex_unlock(&m_ipMutex);
    return ip;
}

// ADDRESS: FIRMWAREEXE 0x00046338
// SYMBOL: _ZN10MainWindow23getNetworkConnectStatusEv
bool MainWindow::getNetworkConnectStatus()
{
    QString ip = getMainNetworkIp().trimmed();
    return !ip.isEmpty() && ip != "192.168.0.240";
}

// ADDRESS: FIRMWAREEXE 0x00046418
// SYMBOL: _ZN10MainWindow12doRetryTimesEi
void MainWindow::doRetryTimes(int times)
{
    ui->pushButton->setText(QString().number(times));
    if (!getMainNetworkIp().isEmpty()) {
        if (m_appClient) {
            m_appClient->appStartRegister();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x000464f8
// SYMBOL: _ZN10MainWindow14doDebugMemInfoEi
void MainWindow::doDebugMemInfo(int mem)
{
    ui->memInfo->setText(QString().number(mem));
}

// ADDRESS: FIRMWAREEXE 0x00048820
// SYMBOL: _ZN10MainWindow16doGuiderTranlateEv
void MainWindow::doGuiderTranlate()
{
    ui->selectLan->setText(tr("Select the language"));
    ui->drop->setText(tr("Skip"));
    ui->btnNext08->setText(tr("Next"));
}

// ADDRESS: FIRMWAREEXE 0x00048b34
// SYMBOL: _ZN10MainWindow16getPrintFileNameEv
QString MainWindow::getPrintFileName()
{
    QString name;
    m_fileNameMutex.lock();
    name = m_printFileName;
    m_fileNameMutex.unlock();
    return name;
}

// MainWindow::readyKlipper @0x00049674 (208B, _ZN10MainWindow12readyKlipperEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::readyKlipper()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    emitReadyKlipper();
}

// ADDRESS: FIRMWAREEXE 0x00049764
// SYMBOL: _ZN10MainWindow14doReadyKlipperEv
void MainWindow::doReadyKlipper()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_readyKlipperFlag = 0;
    m_serial = SerialObject::getInstance("/tmp/printer", 202);
    QTimer::singleShot(1000, this, SLOT(checkSendCmd()));
}

// MainWindow::lowerLcdDisplay @0x00049840 (208B, _ZN10MainWindow15lowerLcdDisplayEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::lowerLcdDisplay()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    emitShowLcdProtect();
}

// ADDRESS: FIRMWAREEXE 0x00049910
// SYMBOL: _ZN10MainWindow14showLcdProtectEv
void MainWindow::showLcdProtect()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (getConfigFile()->configFile()->getLcdProtect()) {
        if (!LcdProtect::instLcdProtect) {
            LcdProtect::instLcdProtect = new LcdProtect(this);
            LcdProtect::instLcdProtect->setWindowModality(Qt::WindowModal);
            LcdProtect::instLcdProtect->setModal(true);
            LcdProtect::instLcdProtect->show();
            QCoreApplication::processEvents();
        }
    } else {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "lcd protect close";
    }
}

// MainWindow::higherLcdDisplay @0x00049a4c (200B, _ZN10MainWindow16higherLcdDisplayEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::higherLcdDisplay()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// ADDRESS: FIRMWAREEXE 0x0004a774
// SYMBOL: _ZN10MainWindow18initFilamentDetectEv
void MainWindow::initFilamentDetect()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        m_serial->setRightFilamentDetect(true);
    } else {
        m_serial->setRightFilamentDetect(false);
    }
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0", true, APIType_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x0004a884
// SYMBOL: _ZN10MainWindow18initClearEthStatusEv
void MainWindow::initClearEthStatus()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (ethInsertStatus()) {
        qDebug() << "../source/mainWindow.cpp" << __func__;
        system("killall udhcpc");
        system("ifconfig eth0 down");
        sleep(1);
        system("ifconfig eth0 up");
        sleep(1);
        system("ipaddr flush dev eth0");
        sleep(1);
    }
    system("rm /data/camera/*.jpg");
}

// ADDRESS: FIRMWAREEXE 0x0004aae8
// SYMBOL: _ZN10MainWindow12setErrorCodeE7QString
void MainWindow::setErrorCode(QString code)
{
    m_errorCodeMutex.lock();
    qDebug() << __func__ << "code: " << code;
    m_errorCodeStr = code;
    m_errorCodeMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0004be28
// SYMBOL: _ZN10MainWindow12startHotPlugEv
void MainWindow::startHotPlug()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_hotPlug = new HotPlug(0);
    connect(m_hotPlug, SIGNAL(usbNotifyEvent(QString, dev_action_t, QString)),
            this, SLOT(slot_usbNotifyEvent(QString, dev_action_t, QString)));
    connect(m_hotPlug, SIGNAL(cameraNotifyEvent(dev_action_t)),
            this, SLOT(slot_cameraNotifyEvent(dev_action_t)));
    m_hotPlug->start();
    connect(this, SIGNAL(ethNotifyEvent(QString, dev_action_t)),
            this, SLOT(slot_ethNotifyEvent(QString, dev_action_t)));
}

// MainWindow::doMainFlashMachineInfo @0x0004d6d0 (216B, _ZN10MainWindow22doMainFlashMachineInfoEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doMainFlashMachineInfo()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (MachineInfo::instMachineInfo) {
        MachineInfo::instMachineInfo->updatePowerOff();
    }
}

// ADDRESS: FIRMWAREEXE 0x0004d7a8
// SYMBOL: _ZN10MainWindow16doChangeUserNameEv
void MainWindow::doChangeUserName()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (m_appClient->getAppConnection()) {
        if (QrencodeApp::instQrencodeApp) {
            QrencodeApp::instQrencodeApp->showUserName(true);
        }
        if (GuiderQrencode::instGuiderQrencode) {
            GuiderQrencode::instGuiderQrencode->showUserName(true);
        }
    } else {
        qWarning() << "../source/mainWindow.cpp" << __func__ << " disconnect appclient";
    }
}

// ADDRESS: FIRMWAREEXE 0x0004d8bc
// SYMBOL: _ZN10MainWindow16doChangeUserThumEv
void MainWindow::doChangeUserThum()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (m_appClient->getAppConnection()) {
        if (QrencodeApp::instQrencodeApp) {
            QrencodeApp::instQrencodeApp->showUserThum(true);
        }
        if (GuiderQrencode::instGuiderQrencode) {
            GuiderQrencode::instGuiderQrencode->showUserThum(true);
        }
    } else {
        qWarning() << "../source/mainWindow.cpp" << __func__ << " disconnect appclient";
    }
}

// MainWindow::doClearUserThum @0x0004d9d0 (216B, _ZN10MainWindow15doClearUserThumEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doClearUserThum()
{
    // Stock: QDebug << QLatin1String(__func__) << 1672 (Stream.type
    // +0x10 = 0, alloc +0xc = 1, size +0x10-file slot = 0); the
    // __func__ conversion via fromAscii is the only QString temp,
    // with no "../source/mainWindow.cpp" literal in this body.
    qDebug() << QLatin1String(__func__) << 1672;
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->clearUserThum();
    }
}

// MainWindow::doRegTimeOut @0x0004daa8 (240B, _ZN10MainWindow12doRegTimeOutEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doRegTimeOut()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (GuiderQrencode::instGuiderQrencode) {
        GuiderQrencode::instGuiderQrencode->registerTimeOut();
    }
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->registerTimeOut();
    }
    m_appOpen = false;
}

// ADDRESS: FIRMWAREEXE 0x0004dd30
// SYMBOL: _ZN10MainWindow24startOrcaServerAlwayOpenEv
void MainWindow::startOrcaServerAlwayOpen()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_orcaMutex.lock();
    if (m_orcaServer) {
        disconnect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressShow(QString,QString,bool)),
                   this, SLOT(orcaStartDownload(QString,QString,bool)));
        disconnect(m_orcaServer, SIGNAL(sig_cloudDownloadProgressClose()),
                   this, SLOT(cloudProgressClose()));
        disconnect(m_orcaServer, SIGNAL(sig_cloudstartprint(QString,bool,bool,bool)),
                   this, SLOT(slot_ThreadM23(QString,bool,bool,bool)));
        disconnect(m_orcaServer, SIGNAL(sig_cloudDownloadErrorDialogShow(Icon_Type,QString)),
                   this, SLOT(dialogOneButtonShow(Icon_Type,QString)));
        disconnect(m_orcaServer, SIGNAL(sig_notifyWanBind()),
                   this, SLOT(doNotifyWanBind()));
        if (Print::instPrint) {
            Print::instPrint->connectOrcaServer(false);
        }
        m_orcaServer->stopServer();
        delete m_orcaServer;
        m_orcaServer = 0;
    }
    m_orcaMutex.unlock();
    QTimer::singleShot(1000, this, SLOT(doStartOrcaServer()));
}

// MainWindow::delayNotifyWanBind @0x0004e04c (224B, _ZN10MainWindow18delayNotifyWanBindEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::delayNotifyWanBind()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (!m_appClient->getAppConnection()) {
        if (m_appClient) {
            m_appClient->appStartRegister();
        }
    }
}

// MainWindow::doMainNimLoginFailed @0x0004e12c (224B, _ZN10MainWindow20doMainNimLoginFailedEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doMainNimLoginFailed()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (m_appOpen) {
        AppClient *client = m_appClient;
        m_appOpen = false;
        if (client) {
            client->appStartRegister();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x0004e20c
// SYMBOL: _ZN10MainWindow18doMainNimConnectedEv
void MainWindow::doMainNimConnected()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_appOpen = false;
    if (getConfigFile()->configFile()->getCheckAppFrist()) {
        getConfigFile()->configFile()->setCheckAppFrist(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0004e5c8
// SYMBOL: _ZN10MainWindow14stopOrcaServerEv
void MainWindow::stopOrcaServer()
{
    qDebug() << __func__ << 1901;
    if (m_appClient) {
        m_appClient->appStartRegister();
    }
    bool lanMode = getConfigFile()->configFile()->getLanModeStatus();
    if (m_orcaServer) {
        m_orcaServer->setLanMode(lanMode);
    } else {
        qDebug() << __func__ << 1907 << " no m_orcaServer";
    }
}

// ADDRESS: FIRMWAREEXE 0x0004f3cc
// SYMBOL: _ZN10MainWindow24startNtpSyncAfterNetworkEv
void MainWindow::startNtpSyncAfterNetwork()
{
    if (m_ntpSyncStarted) {
        return;
    }
    m_ntpSyncStarted = true;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&m_ntpThread, &attr, ntpSyncThread, this) != 0) {
        qCritical() << __func__ << 2115 << "create ntp sync pthread error";
        m_ntpSyncStarted = false;
    }
    pthread_attr_destroy(&attr);
}

// ADDRESS: FIRMWAREEXE 0x0004fc84
// SYMBOL: _ZN10MainWindow15openVideoStreamEv
void MainWindow::openVideoStream()
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    size_t stacksize;
    if (pthread_create(&pid, &attr, facadeOpenStreamer, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
}

// ADDRESS: FIRMWAREEXE 0x0004fd50
// SYMBOL: _ZN10MainWindow20slotFacadeOpenFinishEb
void MainWindow::slotFacadeOpenFinish(bool isCnt)
{
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isCnt: " << isCnt;
    m_facadeTimer->stop();
    m_facadeRetryCount = 0;
    if (isCnt && !m_facadeTimer->isActive()) {
        m_facadeTimer->start(1000);
    }
}

// ADDRESS: FIRMWAREEXE 0x000502e0
// SYMBOL: _ZN10MainWindow16closeVideoStreamEv
void MainWindow::closeVideoStream()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_facadeTimer->stop();
    m_facadeRetryCount = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    size_t stacksize;
    if (pthread_create(&pid, &attr, facadeStopStreamer, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
}

// ADDRESS: FIRMWAREEXE 0x000514b4
// SYMBOL: _ZN10MainWindow19doMainAppDisconnectEv
void MainWindow::doMainAppDisconnect()
{
    qDebug() << "../source/mainWindow.cpp" << __func__ << "will closeVideoStream. m_videoOpen: " << m_videoOpen;
    if (m_videoOpen) {
        closeVideoStream();
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->close();
    }
    CloudDecompressingDialog::closeDialog();
}

// ADDRESS: FIRMWAREEXE 0x000515d0
// SYMBOL: _ZN10MainWindow20doFacadeStopStreamerEv
void MainWindow::doFacadeStopStreamer()
{
    m_streamMutex.lock();
    qDebug() << "../source/mainWindow.cpp" << __func__ << " start";
    if (!m_videoOpen) {
        qDebug() << "../source/mainWindow.cpp" << __func__ << "m_videoOpen: " << m_videoOpen << " will return";
        m_streamMutex.unlock();
        return;
    }
    m_videoOpen = false;
    if (m_rtmpControl) {
        ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
        sleep(3);
        m_rtmpMutex.lock();
        if (m_rtmpControl) {
            delete m_rtmpControl;
            m_rtmpControl = 0;
        }
        m_rtmpMutex.unlock();
    }
    system("echo 3 > /proc/sys/vm/drop_caches");
    sleep(2);
    qDebug() << "../source/mainWindow.cpp" << __func__ << " end";
    m_streamMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0005183c
// SYMBOL: _ZN10MainWindow19doCameraErrorReopenEv
void MainWindow::doCameraErrorReopen()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    size_t stacksize;
    if (pthread_create(&pid, &attr, cameraHappendError, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
}

// ADDRESS: FIRMWAREEXE 0x00051974
// SYMBOL: _ZN10MainWindow17doSetCameraStatusEb
void MainWindow::doSetCameraStatus(bool status)
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_cameraStatus = status;
    getConfigFile()->configFile()->setCameraStatus(status);
    if (Settings::instSettings) {
        Settings::instSettings->changeCameraPage(m_cameraStatus);
    }
}

// ADDRESS: FIRMWAREEXE 0x000522d8
// SYMBOL: _ZN10MainWindow17doCloseCameraSyncEv
void MainWindow::doCloseCameraSync()
{
    bool isRunning = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    qDebug() << "../source/mainWindow.cpp" << __func__ << "isRunning:" << isRunning;
    if (!isRunning) {
        return;
    }
    doSetCameraStatus(false);
    ffsdk::Singleton<CameraFacade>::instance()->setRtmpStreamStatus(false);
    ffsdk::Singleton<CameraFacade>::instance()->closeCamera();
}

// MainWindow::startPrinterOs @0x00052580 (200B, _ZN10MainWindow14startPrinterOsEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::startPrinterOs()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// MainWindow::slot_connected @0x00052648 (200B, _ZN10MainWindow14slot_connectedEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::slot_connected()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// ADDRESS: FIRMWAREEXE 0x000531b8
// SYMBOL: _ZN10MainWindow15startConnectEthEv
void MainWindow::startConnectEth()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    m_wifiFailCount = 0;
    QProcess::startDetached("udhcpc -i eth0 -p /var/run/udhcpc.pid");
    connectEthSuccess();
}

// MainWindow::printerOSRegisterSuccessful @0x000536c4 (200B, _ZN10MainWindow27printerOSRegisterSuccessfulEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::printerOSRegisterSuccessful()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
}

// MainWindow::cloudConnectedSuccessful @0x0005378c (232B, _ZN10MainWindow24cloudConnectedSuccessfulEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::cloudConnectedSuccessful()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical(),
    // not qDebug() (type 0). File/func inserts unchanged.
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (getConfigFile()->configFile()->getFlashCloudStatus()) {
        m_flashClient->cloudRun();
        m_cloudState = 1;
    }
}

// MainWindow::cloudProgressClose @0x00053bfc (248B, _ZN10MainWindow18cloudProgressCloseEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::cloudProgressClose()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
    m_appDownloading = false;
    m_orcaDownloading = false;
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        if (m_cloudTimer) {
            m_cloudTimer->stop();
        }
        CloudDownLoadProgress::instCloudDownLoadProgress->close();
        CloudDownLoadProgress::instCloudDownLoadProgress = 0;
    }
}

// MainWindow::slot_disconnected @0x00053cf4 (224B, _ZN10MainWindow17slot_disconnectedEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::slot_disconnected()
{
    // Stock Stream.type +0x10 = 2 (QtCriticalMsg): qCritical().
    qCritical() << QLatin1String("../source/mainWindow.cpp") << __func__;
    cloudProgressClose();
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
    }
}

// MainWindow::dialogOneButtonShow @0x00053dd4 (344B, _ZN10MainWindow19dialogOneButtonShowE9Icon_Type7QString; no ADDRESS anchor:
// unbound near-miss, cf. TU header).
void MainWindow::dialogOneButtonShow(Icon_Type icon, QString msg)
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(icon, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(icon, msg, tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x000552a4
// SYMBOL: _ZN10MainWindow13clearAgoStateEv
void MainWindow::clearAgoState()
{
    if (OneLableDialog::instOneLableDialog) {
        OneLableDialog::instOneLableDialog->close();
        OneLableDialog::instOneLableDialog = 0;
    }
    if (SelectDialog::instSelectDialog) {
        SelectDialog::instSelectDialog->close();
        SelectDialog::instSelectDialog = 0;
    }
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->close();
        ConfirmDialog::instConfirmDialog = 0;
    }
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (UncompressDialog::instUncompressDialog) {
        UncompressDialog::instUncompressDialog->hide();
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
        qDebug() << "../source/mainWindow.cpp" << __func__ << "UncompressDialog::instUncompressDialog will close";
    }
}

// ADDRESS: FIRMWAREEXE 0x00055618
// SYMBOL: _ZN10MainWindow22slot_cameraNotifyEventE12dev_action_t
void MainWindow::slot_cameraNotifyEvent(dev_action_t action)
{
    if (action == DEV_ADD) {
        m_cameraExist = true;
        ffsdk::Singleton<CameraFacade>::instance()->startShotPictureThread();
    } else {
        m_cameraExist = false;
    }
    if (Settings::instSettings) {
        Settings::instSettings->updateCameraPage(m_cameraExist);
    }
    qDebug() << __func__ << "m_cameraExist: " << m_cameraExist;
}

// ADDRESS: FIRMWAREEXE 0x00055c80
// SYMBOL: _ZN10MainWindow7initLedEv
void MainWindow::initLed()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    setOpenLed(true);
    m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
}

// MainWindow::setPrinterStatusManager @0x00055d78 (228B, _ZN10MainWindow23setPrinterStatusManagerE20PrinterStatusManager; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::setPrinterStatusManager(PrinterStatusManager status)
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    pthread_mutex_lock(&m_psMutex);
    m_printerStatusManager = status;
    pthread_mutex_unlock(&m_psMutex);
}

// ADDRESS: FIRMWAREEXE 0x00055e5c
// SYMBOL: _ZN10MainWindow12startPthreadEv
void MainWindow::startPthread()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_t pid = 0;
    if (pthread_create(&pid, 0, pthreadUpdateMainwindow, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_detach(pid);
}

// MainWindow::doMemInfoMin @0x000562bc (212B, _ZN10MainWindow12doMemInfoMinEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doMemInfoMin()
{
    // Stock QDebug::Stream.type at +0x10 is 1 (QtWarningMsg) and
    // the flag/alloc slots at +0xc/+0x10 are both stored 1 (unlike
    // the type-0/type-2 bodies, where +0x10 holds 0/2): the two
    // const char* inserts (QDebuglsEPKc) precede the QString
    // temporary built from "../source/mainWindow.cpp" (movw 0xa244/
    // movt 0x39, fromAscii r2=0xffffffff) that feeds the QTextStream
    // -- i.e. qWarning() is constructed with the file string as its
    // first streamed operand via QLatin1String, then __func__ and
    // the message follow as const char*.
    qWarning() << QLatin1String("../source/mainWindow.cpp") << __func__ << "memory is limit";
}

// MainWindow::dropCaches @0x00056390 (212B, _ZN10MainWindow10dropCachesEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::dropCaches()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    system("echo 3 > /proc/sys/vm/drop_caches");
}

// ADDRESS: FIRMWAREEXE 0x000564ec
// SYMBOL: _ZN10MainWindow16createPrintVideoE7QString
void MainWindow::createPrintVideo(QString file)
{
    if (!getConfigFile()->configFile()->getCameraStatus() || !getConfigFile()->configFile()->getCameraVideoStatus()) {
        return;
    }
    m_videoFile = file;
    m_appClient->setDelayVideoInfo();
    pthread_attr_t attr;
    pthread_t pid = 0;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    if (pthread_create(&pid, &attr, threadSnapShotVideo, this) != 0) {
        qCritical() << "../source/mainWindow.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/mainWindow.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(pid);
}

// ADDRESS: FIRMWAREEXE 0x00056d14
// SYMBOL: _ZN10MainWindow13slotWifiNoNetEb
void MainWindow::slotWifiNoNet(bool noNet)
{
    setWifiNoNetStatus(noNet);
    qDebug() << __func__ << 1305 << "noNet:" << noNet;
    updateStatusBarInfo();
}

// MainWindow::closeHomeWidget @0x00057754 (236B, _ZN10MainWindow15closeHomeWidgetEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::closeHomeWidget()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (Home::instHome) {
        ui->gridLayout->removeWidget(Home::instHome);
        Home::instHome->close();
        Home::instHome = 0;
    }
}

// MainWindow::closeFileListWidget @0x00057840 (256B, _ZN10MainWindow19closeFileListWidgetEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::closeFileListWidget()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (PreBuild::instPreBuild) {
        PreBuild::instPreBuild->close();
        PreBuild::instPreBuild = 0;
    }
    if (ShowFileList::instShowFileList) {
        ui->gridLayout->removeWidget(ShowFileList::instShowFileList);
        ShowFileList::instShowFileList->close();
        ShowFileList::instShowFileList = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00057940
// SYMBOL: _ZN10MainWindow19closeSettingsWidgetEv
void MainWindow::closeSettingsWidget()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi->close();
        NetworkWifi::instNetworkWifi = 0;
    }
    if (NetworkEth::instNetworkEth) {
        NetworkEth::instNetworkEth->close();
        NetworkEth::instNetworkEth = 0;
    }
    if (NetworkHot::instNetworkHot) {
        NetworkHot::instNetworkHot->close();
        NetworkHot::instNetworkHot = 0;
    }
    if (NetworkStatic::instNetworkStatic) {
        NetworkStatic::instNetworkStatic->close();
        NetworkStatic::instNetworkStatic = 0;
    }
    if (NetworkMode::instNetworkMode) {
        NetworkMode::instNetworkMode->close();
        NetworkMode::instNetworkMode = 0;
    }
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (ShowCameraPicture::instShowCameraPicture) {
        ShowCameraPicture::instShowCameraPicture->close();
        ShowCameraPicture::instShowCameraPicture = 0;
    }
    if (ShowBigPicture::instShowBigPicture) {
        ShowBigPicture::instShowBigPicture->close();
        ShowBigPicture::instShowBigPicture = 0;
    }
    if (PlayCameraVideo::instPlayCameraVideo) {
        PlayCameraVideo::instPlayCameraVideo->close();
        PlayCameraVideo::instPlayCameraVideo = 0;
    }
    if (Settings::instSettings) {
        ui->gridLayout->removeWidget(Settings::instSettings);
        Settings::instSettings->close();
        Settings::instSettings = 0;
    }
    qDebug() << "../source/mainWindow.cpp" << __func__ << "end";
}

// ADDRESS: FIRMWAREEXE 0x00057b0c
// SYMBOL: _ZN10MainWindow19closeFilamentWidgetEv
void MainWindow::closeFilamentWidget()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (LoadFilament::instLoadFilament) {
        LoadFilament::instLoadFilament->close();
        LoadFilament::instLoadFilament = 0;
    }
    if (ChangeFilament::instChangeFilament) {
        ChangeFilament::instChangeFilament->close();
        ChangeFilament::instChangeFilament = 0;
    }
    if (ClearFilament::instClearFilament) {
        ClearFilament::instClearFilament->close();
        ClearFilament::instClearFilament = 0;
    }
    if (Filament::instFilament) {
        ui->gridLayout->removeWidget(Filament::instFilament);
        Filament::instFilament->close();
        Filament::instFilament = 0;
    }
}

// MainWindow::closeInfoWidget @0x00057be8 (256B, _ZN10MainWindow15closeInfoWidgetEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::closeInfoWidget()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->close();
        QrencodeApp::instQrencodeApp = 0;
    }
    if (MachineInfo::instMachineInfo) {
        ui->gridLayout->removeWidget(MachineInfo::instMachineInfo);
        MachineInfo::instMachineInfo->close();
        MachineInfo::instMachineInfo = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00059080
// SYMBOL: _ZN10MainWindow14showMainwindowEv
void MainWindow::showMainwindow()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_mutex_lock(&m_pageMutex);
    ui->mainWidget->show();
    ui->guiderWidget->hide();
    ui->mainWidget->move(0, 0);
    ui->widgetbar->show();
    ui->widgetBtn->show();
    ui->btnBuild->show();
    ui->btnFilament->show();
    ui->btnSettings->show();
    ui->btnInfo->show();
    ui->btnCalibration->hide();
    m_mainWidget = MAIN_WIDGET_HOME;
    changeMainwindow(MAIN_WIDGET_HOME);
    ui->printerName->setFocus(); // @0x5919c: ldr [ui,#0x5c]; movs r1,#7; blx QWidget::setFocus
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x000591c4
// SYMBOL: _ZN10MainWindow20guiderCompleteGoMainEv
void MainWindow::guiderCompleteGoMain()
{
    getConfigFile()->configFile()->setGuideStatus(false);
    showMainwindow();
    if (!getMainNetworkIp().isEmpty()) {
        checkFirmwareVersion();
    }
}

// ADDRESS: FIRMWAREEXE 0x000597d0
// SYMBOL: _ZN10MainWindow10doShowHomeEv
void MainWindow::doShowHome()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    pthread_mutex_lock(&m_pageMutex);
    ui->btnCalibration->setEnabled(false);
    ui->btnFilament->setEnabled(true);
    ui->widgetbar->show();
    ui->widgetBtn->show();
    ui->mainWidget->show();
    ui->guiderWidget->hide();
    closeFileListWidget();
    closeFilamentWidget();
    closeSettingsWidget();
    closeInfoWidget();
    ui->mainWidget->move(0, 0);
    m_mainWidget = MAIN_WIDGET_HOME;
    showMainIcon(MAIN_WIDGET_HOME);
    if (!Home::instHome) {
        Home::instHome = new Home(0);
    }
    Home::instHome->show();
    ui->gridLayout->addWidget(Home::instHome, 1, 1);
    pthread_mutex_unlock(&m_pageMutex);
}

// MainWindow::doPintBuildToMain @0x0005993c (208B, _ZN10MainWindow17doPintBuildToMainEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doPintBuildToMain()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    m_fanRunInit = false;
}

// MainWindow::doPrintPauseToMain @0x00059a0c (224B, _ZN10MainWindow18doPrintPauseToMainEv; no ADDRESS anchor:
// unbound, cf. TU header).
void MainWindow::doPrintPauseToMain()
{
    qDebug() << QLatin1String("../source/mainWindow.cpp") << __func__;
    ui->btnCalibration->setEnabled(false);
    m_fanRunInit = true;
}

// ADDRESS: FIRMWAREEXE 0x00059aec
// SYMBOL: _ZN10MainWindow22setEnableWhenWaitMovieEbbbbbb
void MainWindow::setEnableWhenWaitMovie(bool b1, bool b2, bool b3, bool b4, bool b5, bool b6)
{
    qDebug() << __func__ << b1 << b2 << b3 << b4 << b5 << b6;
    ui->btnHome->setEnabled(b1);
    ui->btnBuild->setEnabled(b2);
    ui->btnSettings->setEnabled(b3);
    ui->btnFilament->setEnabled(b4);
    ui->btnCalibration->setEnabled(b5);
    ui->btnInfo->setEnabled(b6);
}

// ADDRESS: FIRMWAREEXE 0x0005a414
// SYMBOL: _ZN10MainWindow21closeCloudSliceWidgetEv
void MainWindow::closeCloudSliceWidget()
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;
    }
    repaint();
}

// ADDRESS: FIRMWAREEXE 0x0005a7dc
// SYMBOL: _ZN10MainWindow17guiderPrintWidgetEv
void MainWindow::guiderPrintWidget()
{
    showMainwindow();
    ui->btnBuild->hide();
    ui->btnFilament->hide();
    ui->btnSettings->hide();
    ui->btnInfo->hide();
    ui->btnCalibration->hide();
    showPrintWidget("/opt/config/test.gx", false, true, -1);
}

// ADDRESS: FIRMWAREEXE 0x0005ad58
// SYMBOL: _ZN10MainWindow23uncompressFinishedPrintE7QStringbbi
void MainWindow::uncompressFinishedPrint(QString file, bool b1, bool b2, int idx)
{
    qDebug() << "../source/mainWindow.cpp" << __func__;
    clearAgoState();
    showPrintWidget(file, b1, b2, idx);
}

// ADDRESS: FIRMWAREEXE 0x0005b284
// SYMBOL: _ZN10MainWindow23doCloudSliceQueueUpdateEi
void MainWindow::doCloudSliceQueueUpdate(int num)
{
    qCritical() << "../source/mainWindow.cpp" << __func__ << "queueNumber:" << num;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->setQueueNumber(num);
    }
}

// ADDRESS: FIRMWAREEXE 0x0005b33c
// SYMBOL: _ZN10MainWindow26doCloudSliceProgressUpdateEi
void MainWindow::doCloudSliceProgressUpdate(int progress)
{
    qCritical() << "../source/mainWindow.cpp" << __func__ << "progress:" << progress;
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->setProgressValue(progress);
    }
}

// ADDRESS: FIRMWAREEXE 0x0005b6a0
// SYMBOL: _ZN10MainWindow19doDeviceCancelSliceEv
void MainWindow::doDeviceCancelSlice()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (m_appClient) {
        m_appClient->doDeviceSliceCancel();
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;
    }
    repaint();
    setMainMachineStatus(Machine_Status_Idle);
}

// ADDRESS: FIRMWAREEXE 0x0005b760
// SYMBOL: _ZN10MainWindow15doCloudSliceEndEv
void MainWindow::doCloudSliceEnd()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog->close();
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = 0;
    }
    repaint();
    setMainMachineStatus(Machine_Status_Idle);
}

// ADDRESS: FIRMWAREEXE 0x0005b82c
// SYMBOL: _ZN10MainWindow21doCloudSliceCompletedEv
void MainWindow::doCloudSliceCompleted()
{
    qCritical() << "../source/mainWindow.cpp" << __func__;
    if (CloudSliceQueueDialog::instCloudSliceQueueDialog) {
        CloudSliceQueueDialog::instCloudSliceQueueDialog->close();
        CloudSliceQueueDialog::instCloudSliceQueueDialog = 0;
    }
    if (CloudSliceProgressDialog::instCloudSliceProgressDialog) {
        CloudSliceProgressDialog::instCloudSliceProgressDialog->close();
        CloudSliceProgressDialog::instCloudSliceProgressDialog = 0;
    }
    if (!CloudTaskLoadingDialog::instCloudTaskLoadingDialog) {
        CloudTaskLoadingDialog::instCloudTaskLoadingDialog = new CloudTaskLoadingDialog(this);
    }
    CloudTaskLoadingDialog::instCloudTaskLoadingDialog->show();
    repaint();
    setMainMachineStatus(Machine_Status_CloudLoading);
}

