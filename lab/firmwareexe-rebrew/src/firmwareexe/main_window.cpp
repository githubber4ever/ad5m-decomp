#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <string>
#include <memory>
#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtCore/QTimer>

// TU ownership: MainWindow app TU (class-owned first-party bodies;
// 65 anchored bodies VA 0x00044910-0x0005a408 in file order, 64 of
// them bound in rebrew-functions.toml; the 65th anchor
// initFanRunInfo @0x44cb0 has a toml row with no name/symbol/file/
// kind (verification-only), see note at its body). Third-party
// Qt/libstdc++ weak helpers instantiated here (e.g. the
// std::default_delete<FanRunInfo> deletor called by
// Singleton<FanRunInfo>::instance) are not bound in this TU and
// stay third-party/sourceless elsewhere; do not retag them
// first-party here. Singleton<FanRunInfo>::instance itself
// @0xcc92c is a first-party weak body (W in .symtab) whose
// explicit-specialization definition lives in this TU; its toml
// row is bound in ff_batch10_o0_sdk_o2.cpp (file= there), so do
// not duplicate the definition elsewhere.
// MainWindow::startOpenShotPicture (0x000457d4, between cameraOpenDelay
// @0x457cc and dialogUpdateProcess @0x45888 in this file) and
// startCamera (0x00055754, between slot_cameraNotifyEvent @0x55618 in
// ff_batch11_mainwindow.cpp and initLed @0x55c80 there; in this file
// the flanking bodies are checkWifiSuccess @0x536a8 and
// on_calibration_clicked @0x58f14) also belong to this
// original cluster but stay bound in ff_batch8_singletons.cpp: their
// bodies match here under this TU's -O2 -ffunction-sections Qt cflags.
// Do not duplicate them here.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): qualified/
// mangled rehome forms refuse C++ methods ("does not define
// MainWindow::mainUploadFileList" same-file), but the short-name
// form (0x44910=<this file>:mainUploadFileList) dry-runs as a no-op
// -- i.e. rehome discovery works, yet any real rehome writes
// rebrew-functions.toml, outside this lane's writable scope, and
// rebind still refuses .cpp targets ("replacement is outside the
// target/shared source discovery roots", incl. the
// verification-only initFanRunInfo row 0x44cb0), so both stray
// bindings + that row stay put until a toml-scoped lane rehomes them.
// (Bodies are not defined here, so even short-name rehome to this
// file correctly refuses: "does not define startOpenShotPicture".)
// Helper stub classes (ffsdk::Mutex/Singleton,
// SerialObject/AppClient, dialog stubs) are declarations for this TU's
// MainWindow bodies only -- canonical definitions live in their own
// TUs (moc_main_window.cpp for moc signals, serial_object.cpp,
// ff_batch11_mainwindow.cpp). Do not merge moc bodies into this file.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (64 file= FUNCTION rows + verification-
// only initFanRunInfo @0x44cb0, all first-party MainWindow; Qt/
// libstdc++ weak helpers instantiated here stay sourceless
// LIBRARY elsewhere, never FUNCTION here); toolchain-archive
// probes (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a
// 5/96B untomled, libgcc.a 0; upstream source-dir dry-runs zlib
// 29/-O3, librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC, libqrencode
// 79/-O2 with version defines -- all already LIBRARY) touch none
// of this TU's VAs. Do not hand-edit toml.

// Real Qt 4.8.6 QWidget (staged headers): isEnabled() inlines
// !d_func()->widget_attributes&1 exactly as stock
// getEnableWhenWaitMovie @0x465c0 (ldr [btn,#16]; ldr [d,#4]; and #1;
// eor #1) and close() is _ZN7QWidget5closeEv UND. Hand stub removed;
// Synthetic QWidgetData struct gone; d pointer is
// QWidgetPrivate* in real header (same +0x10 offset).
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>

// Pointer-only (ff_batch11_mainwindow.cpp QLabel* slots; no member
// accessed through these in this TU). Real Qt 4.8.6 QLabel/QGridLayout
// headers (staged -I) replace the former forward declarations: same
// 4B pointer size, no object is instantiated/accessed in this TU.
#include <QtGui/QLabel>
#include <QtGui/QGridLayout>

namespace Ui { class Print; }

// Real Qt 4.8.6 QDialog/QMainWindow (included above) replace the
// hand stubs: _ZTI15WaitMovieDialog/_ZTI10MainWindow base chains
// (_ZTI7QDialog/_ZTI11QMainWindow) now match stock; QWidget base
// subobject is 0x14 (QObject vptr+dptr layout), so MainWindow
// member offsets (+0x14 m_serial ...) are unchanged. Verified by
// rebrew test below (all rows EXACT/RELOC).

// SerialObject/AppClient/RTMPControl below spell : public QObject
// (real QtCore header included above): stock _ZTI12SerialObject/
// _ZTI9AppClient/_ZTI11RTMPControl -> _ZTI7QObject, each _ZTV* 56B
// (QObject-only vtable). Only non-virtual methods are called through
// these pointers in this TU (no delete/virtual call/RTTI) and the
// stubs declare no data members, so the base is codegen-neutral.

namespace ffsdk {
// ffsdk::Mutex is 0x18 bytes wrapping pthread_mutex_t (stock ctor
// _ZN5ffsdk5MutexC1Ev calls pthread_mutex_init(&m_mutex);
// ff_batch8_singletons.cpp/ff_batch7_extra.cpp canonical spelling).
// Only lock()/unlock() are called through this stub in this TU, so
// typing the member is codegen-neutral (sizeof stays 0x18).
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

class FanRunInfo {
public:
    // Canonical 12-bool block (ff_batch7_extra.cpp/ff_batch10_o0_sdk_o2.cpp:
    // chamberFan +0x02, light +0x04, tvocFanOn +0x0a; ctor clears all but
    // +0x04/+0x0a). Unaccessed in this TU (only Singleton/initFanInfo via
    // pointer), so spelling the bools is codegen-neutral; sizeof stays 0x24.
    bool b0, b1;
    bool chamberFan; // +0x02
    bool b3;
    bool light; // +0x04
    bool b5, b6, b7, b8, b9;
    bool tvocFanOn; // +0x0a
    bool b11;
    ffsdk::Mutex m_mutex; // +0x0c
    FanRunInfo();
    ~FanRunInfo();
    void initFanInfo();
};

// This TU's initFanRunInfo row (0x00044cb0) has a verification-only
// toml row (no name/symbol/file/kind, RELOC) while this TU carries
// its ADDRESS anchor below with mangled
// _ZN10MainWindow14initFanRunInfoEv;
// `rebrew source register` binds file/kind but derives the
// unmangled "_MainWindow::initFanRunInfo", and rebind refuses
// .cpp targets ("replacement is outside the target/shared source
// discovery roots", verified 2026-12-14 rebrew 6.154.0 with the
// binary and toolchain overlay present), so the row is left
// as-is -- do not hand-edit toml.
// Row pinned -std=gnu++11 (real unique_ptr);
// other rows compile pre-C++11 with the shim below. Target instance()
// @0xcc92c calls a deletor that GCC isr. clones / does not inline into the
// caller (cf. ff_batch10_o0_sdk_o2.cpp, which matches at same size):
// stock libstdc++ default_delete<FanRunInfo> inlines `delete p` here,
// giving an extra r6 + 8-byte-larger frame. Specialize deletor with a
// noinline destroy() (sdk_o2 pattern) so reset() emits a bl to it.
#if __cplusplus >= 201103L
#include <memory>
namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const { destroy(p); }
};
}
#endif
#if __cplusplus < 201103L
namespace std {
template <typename T>
struct default_delete {
    void operator()(T *p) const { delete p; }
};
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const { destroy(p); }
};
template <typename T, typename D = default_delete<T> >
class unique_ptr {
public:
    unique_ptr() : p_(0) {}
    explicit unique_ptr(T *p) : p_(p) {}
    ~unique_ptr() { if (p_) D()(p_); }
    void reset(T *p = 0) {
        T *old = p_;
        p_ = p;
        if (old) D()(old);
    }
    T *get() const { return p_; }
    operator bool() const { return p_ != 0; }
private:
    T *p_;
    unique_ptr(const unique_ptr &);
    unique_ptr &operator=(const unique_ptr &);
};
} // namespace std
#endif

namespace ffsdk {

// Storage verified in firmwareExe .symtab sec26 (.bss), UNIQUE OBJECT:
// _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE 24B @0x6a189c,
// _ZN5ffsdk9SingletonI10FanRunInfoE10m_instanceE 4B @0x6a18b4.
// Stock instance() @0xcc92c calls
// _ZNKSt14default_deleteI10FanRunInfoEclEPS0_ on replacement.
template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance();
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

template <>
inline FanRunInfo *Singleton<FanRunInfo>::instance()
{
    if (!Singleton<FanRunInfo>::m_instance) {
        MutexLocker locker(&Singleton<FanRunInfo>::m_mutex);
        if (!Singleton<FanRunInfo>::m_instance) {
            Singleton<FanRunInfo>::m_instance.reset(new FanRunInfo());
        }
    }
    return Singleton<FanRunInfo>::m_instance.get();
}

} // namespace ffsdk

class SerialObject : public QObject {
public:
    // _ZN12SerialObject16staticMetaObjectE @0x3d7bc0 16B OBJECT GLOBAL .rodata sec15;
    // _ZN12SerialObject25staticMetaObjectExtraDataE @0x3d8250 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void closeRealPthread();
    int getNozzleRightRealTemp();
    int getNozzleRightTargetTemp();
    int getWeightValue();
    int getTvocValue();
    int getBedRealTemp();
    int getBedTargetTemp();
    bool getHomedStatus();
    void homeManager(bool x, bool y, bool z);
};

class AppClient : public QObject {
public:
    // _ZN9AppClient16staticMetaObjectE @0x3e3770 16B OBJECT GLOBAL .rodata sec15;
    // _ZN9AppClient25staticMetaObjectExtraDataE @0x3e4ca8 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void uploadOssFileList();
    void appFastUpdateStatus();
    void appStartRegister();
    void existOut();
    void clearJobId();
};

class ServerListener {
public:
    void setBindStatus(unsigned char status);
};

class FlashClient : public QObject {
public:
    // _ZN11FlashClient16staticMetaObjectE @0x3da380 16B OBJECT GLOBAL .rodata sec15;
    // _ZN11FlashClient25staticMetaObjectExtraDataE @0x3da858 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void cloudRun();
};

// Canonical 4B by-value class per ff_batch11_mainwindow.cpp
// (setter _ZN10MainWindow23setPrinterStatusManagerE20PrinterStatusManager
// @0x55d78 stores one word to +0x1d4; getter @0x461e8 returns it
// in r0). Sole slot name is un-evidenced (whole-word copy only);
// main_window.cpp previously spelled the slot/return as int
// (ABI-identical 4B) -- canonical class spelling used here.
class PrinterStatusManager {
public:
    int value; // +0x00 sole 4B slot (whole-word copy only; name un-evidenced)
};

class UpdateManager : public QObject {
public:
    // _ZN13UpdateManager16staticMetaObjectE @0x3ddf28 16B OBJECT GLOBAL .rodata sec15;
    // _ZN13UpdateManager25staticMetaObjectExtraDataE @0x3de060 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void startInstallUpdatePackets();
    void getCurrentPacketDownloadProgress(int &type, int &progress);
    void versionDetail(const QString &version, int &major, int &minor, int &patch);
};

namespace WIFINAMESPACE {
class Wifi {
public:
    void wifiApStop();
    void wifiStaStop();
};
} // namespace WIFINAMESPACE

class QrencodeApp : public QWidget { // _ZTI11QrencodeApp base _ZTI7QWidget (ff_batch9_polish.cpp 252B _ZTV11QrencodeApp)
public:
    // _ZN11QrencodeApp16staticMetaObjectE @0x3e3500 16B OBJECT GLOBAL .rodata sec15;
    // _ZN11QrencodeApp25staticMetaObjectExtraDataE @0x3e3764 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static QrencodeApp *instQrencodeApp;
    void connectLost();
};

class RTMPControl : public QObject {
public:
    // _ZN11RTMPControl16staticMetaObjectE @0x3e5cb0 16B OBJECT GLOBAL .rodata sec15;
    // _ZN11RTMPControl25staticMetaObjectExtraDataE @0x3e5d60 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    bool sendVideoByRtmp(unsigned char *data, int flag, int len);
};

// Pointer-only declarations for MainWindow fields below (same
// spellings as ff_batch11_mainwindow.cpp HotPlug/OrcaServer; no
// member accessed through them in this TU).
class HotPlug : public QObject {
public:
    // _ZN7HotPlug16staticMetaObjectE @0x3d8258 16B OBJECT GLOBAL .rodata sec15;
    // _ZN7HotPlug25staticMetaObjectExtraDataE @0x3d83b8 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    HotPlug(QObject *parent = 0);
    void start();
};

class OrcaServer : public QObject {
public:
    // _ZN10OrcaServer16staticMetaObjectE @0x3e5410 16B OBJECT GLOBAL .rodata sec15;
    // _ZN10OrcaServer25staticMetaObjectExtraDataE @0x3e5bf0 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void setLanMode(bool lan);
    void stopServer();
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog (ff_batch7_ui.cpp/ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN21CloudDownLoadProgress16staticMetaObjectE @0x3dcac0 16B OBJECT GLOBAL .rodata sec15;
    // _ZN21CloudDownLoadProgress25staticMetaObjectExtraDataE @0x3dcca0 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static CloudDownLoadProgress *instCloudDownLoadProgress;
    // Stock _ZTV21CloudDownLoadProgress slot 32 override
    // (_ZN21CloudDownLoadProgress10closeEventEP11QCloseEvent @0x12dea4, 22B);
    // declared so this TU's class shape matches stock vtable (cf.
    // ff_batch11_dialogs.cpp CloudSlice* closeEvent decls). Pointer-only
    // use here, so codegen-neutral.
    virtual void closeEvent(QCloseEvent *e);
    void setValue(int val);
};

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog (ff_batch9_moc17.cpp _ZTV4Home 264B)
public:
    // _ZN4Home16staticMetaObjectE @0x3d4910 16B OBJECT GLOBAL .rodata sec15;
    // _ZN4Home25staticMetaObjectExtraDataE @0x3d4cc0 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void updateLedStatus();
    static Home *instHome;
};

class Print : public QDialog { // _ZTI5Print base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN5Print16staticMetaObjectE @0x3dcca8 16B OBJECT GLOBAL .rodata sec15;
    // _ZN5Print25staticMetaObjectExtraDataE @0x3dde40 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void updateLedStatus();
    static Print *instPrint;
    // Canonical head per include/classes/Print.h (QDialog ends +0x14):
    // m_recoveryTimer QTimer* +0x14, pad +0x18..0x2b, ui +0x2c,
    // pad +0x30..0x4f, m_mutex QMutex +0x50, pad +0x54..0x5f,
    // m_serial +0x60, pad +0x64, m_bPrepared +0x65. Only
    // m_bPrepared is accessed in this TU (ldrb +0x65); intermediate
    // fields are pointer-sized words here (no QTimer/QMutex/Ui
    // complete types needed). Only m_bPrepared (+0x65) is accessed
    // in this TU, so the TU-local tail (0x68 head span; full
    // sizeof is 0x438 per Print.h) does not affect codegen.
    QTimer *m_recoveryTimer;             // +0x14 QTimer* (Print.h canonical; real QtCore/QTimer above)
    uint8_t pad_18[0x2c - 0x18];         // +0x18..0x2b
    Ui::Print *ui;                       // +0x2c Ui::Print* (Print.h canonical)
    uint8_t pad_30[0x50 - 0x30];         // +0x30..0x4f
    QMutex m_mutex;                      // +0x50 QMutex value (Print.h canonical; 4B on ARM32, real QtCore/QMutex above)
    uint8_t pad_54[0x60 - 0x54];         // +0x54..0x5f
    class SerialObject *m_serial;        // +0x60 (Print.h)
    uint8_t pad_64;                      // +0x64
    bool m_bPrepared;                    // +0x65 (Print.h canonical)
    uint8_t pad_66[0x68 - 0x66];         // tail to sizeof 0x68 head span (Print.h continues; only head needed here)
};

class AutoCloseDialog : public QDialog {
public:
    // _ZN15AutoCloseDialog16staticMetaObjectE @0x3e1620 16B OBJECT GLOBAL .rodata sec15;
    // _ZN15AutoCloseDialog25staticMetaObjectExtraDataE @0x3e17c8 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static AutoCloseDialog *instAutoCloseDialog;
    // Canonical per include/classes/AutoCloseDialog.h: ui +0x14
    // (Ui::AutoCloseDialog*, ctor stores Ui* [this,#0x14] @0x198c54),
    // sizeof 0x18. Only ctor/show() used here; ui spelled as
    // pointer word (pointee incomplete), offsets unchanged.
    struct Ui_AutoCloseDialog_View { void *widget; void *label; };
    Ui_AutoCloseDialog_View *ui; // +0x14 Ui::AutoCloseDialog* (AutoCloseDialog.h)
    AutoCloseDialog(QString text, int secs, QWidget *parent = 0);
};

class Filament : public QDialog { // _ZTI8Filament @0x3d60f8 base _ZTI7QDialog (ff_batch7_ui.cpp)
public:
    // _ZN8Filament16staticMetaObjectE @0x3d6020 16B OBJECT GLOBAL .rodata sec15;
    // _ZN8Filament25staticMetaObjectExtraDataE @0x3d6210 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    void setOperationFilament(bool b);
    static Filament *instFilament;
};

class WaitMovieDialog : public QDialog {
public:
    // _ZN15WaitMovieDialog16staticMetaObjectE @0x3d89d8 16B OBJECT GLOBAL .rodata sec15;
    // _ZN15WaitMovieDialog25staticMetaObjectExtraDataE @0x3d8b60 8B OBJECT GLOBAL HIDDEN .rodata sec15 {0, qt_static_metacall} (SMO word3).
    static const QMetaObject staticMetaObject;
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void show();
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

enum Move_Mode {
    MOVE_MODE_0 = 0
};

enum NetworkType {
    NETWORK_TYPE_0 = 0
};

enum ExtruderType {
    EXTRUDER_TYPE_0 = 0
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

// Canonical Ui::MainWindow head (ff_batch10_ui_core.cpp /
// ff_batch11_mainwindow.cpp, setupUi @0x5e304 ctor PLT +
// setObjectName per [r4,#imm] store); only the +0x88..+0x9c
// buttons are accessed in this TU (getEnableWhenWaitMovie),
// so the head is spelled for layout fidelity only (pad0 was
// 0x88B opaque; sizes/offsets of accessed members unchanged).
struct Ui_MainWindow {
    QWidget *centralWidget;      // +0x00 "centralWidget"
    QWidget *guiderWidget;       // +0x04 "guiderWidget"
    QToolButton *btnNext08;      // +0x08 "Next" (setupUi @0x5e436 ctor PLT GOT 0x69eecc -> _ZN11QToolButtonC1EP7QWidget; ff_batch11_mainwindow.cpp)
    QWidget *languageWidget;     // +0x0c "languageWidget"
    QToolButton *btnChinese;     // +0x10 (language buttons +0x10..+0x40: setupUi ctor PLT 0x2efc8 -> QToolButtonC1, GOT 0x69eecc, at each store)
    QToolButton *btnEnglish;     // +0x14
    QToolButton *btnJapanese;    // +0x18
    QToolButton *btnGerman;      // +0x1c
    QToolButton *btnFrence;      // +0x20 (stock spelling)
    QToolButton *btnSpanish;     // +0x24
    QToolButton *btnKorean;      // +0x28
    QToolButton *btnItaliano;    // +0x2c
    QToolButton *btnPortuguese;  // +0x30
    QToolButton *btnTurkish;     // +0x34
    QToolButton *btnRussian;     // +0x38
    QToolButton *btnChineseTra;  // +0x3c
    QToolButton *btnPolish;      // +0x40 "btnPolish"
    QPushButton *drop;           // +0x44 "drop"
    QLabel *selectLan;           // +0x48 "selectLan" (setupUi @0x5eb94 ctor PLT 0x30cd8 GOT 0x69f858 -> _ZN6QLabelC1EP7QWidget6QFlagsIN2Qt10WindowTypeEE)
    QWidget *mainWidget;         // +0x4c "mainWidget"
    QWidget *gridLayoutWidget;   // +0x50 "gridLayoutWidget"
    QGridLayout *gridLayout;     // +0x54 QGridLayout* (.dynsym UND _ZN11QGridLayoutC1EP7QWidget; ff_batch10_ui_core.cpp/ff_batch11_mainwindow.cpp)
    QWidget *widgetbar;          // +0x58 "widgetbar"
    QLabel *printerName;         // +0x5c "printerName" (setupUi @0x5eda2 ctor PLT 0x30cd8 -> QLabel C1, same GOT 0x69f858; ff_batch11_mainwindow.cpp)
    QToolButton *top_wifi;       // +0x60 (+0x60..+0x78: setupUi ctor PLT 0x2efc8 -> QToolButtonC1 at each store)
    QToolButton *top_bed;             // +0x64
    QToolButton *top_R;               // +0x68
    QToolButton *top_usb;             // +0x6c
    QToolButton *top_cloud;           // +0x70
    QToolButton *top_camera;          // +0x74
    QToolButton *paValue;             // +0x78 (labelIp in ff_batch11_mainwindow.cpp)
    QPushButton *pushButton;     // +0x7c "pushButton" (setupUi @0x5f2ea ctor -> QPushButtonC1)
    QPushButton *memInfo;        // +0x80 "memInfo" (setupUi QPushButtonC1; canonical ff_batch11_mainwindow.cpp)
    QWidget *widgetBtn;          // +0x84 "widgetBtn"
    QToolButton *btnHome;        // +0x88 (setupUi QToolButtonC1 @0x5f43e; canonical ff_batch11_mainwindow.cpp)
    QToolButton *btnSettings;    // +0x8c (setupUi QToolButtonC1; w_8c/btnSettings, settings.png there)
    QToolButton *btnFilament;    // +0x90 (setupUi QToolButtonC1; w_90/btnFilament, filament.png there)
    QToolButton *btnCalibration; // +0x94 (setupUi QToolButtonC1; w_94/btnCalibration, calibration.png there)
    QToolButton *btnBuild;       // +0x98 (setupUi QToolButtonC1; w_98/btnBuild, build.png there)
    QToolButton *btnInfo;        // +0x9c (setupUi QToolButtonC1; w_9c/btnInfo, info.png there)
};

// Binary singletons are class statics, not g_* globals:
// _ZN10MainWindow14instMainWindowE @0x6a1878, size 4, .bss (polar_flash_client.cpp,
// orca_server.cpp: "No g_mainWindow symbol exists in firmwareExe .symtab");
// _ZN15WaitMovieDialog19instWaitMovieDialogE (settings_ui.cpp);
// QrencodeApp::instQrencodeApp / CloudDownLoadProgress::instCloudDownLoadProgress
// (ff_batch11_mainwindow.cpp). Home/Print/Filament likewise class statics below.

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow @0x6a12f8 (12B .bss sec26)
public:
    static const QMetaObject staticMetaObject;
    // _ZN10MainWindow25staticMetaObjectExtraDataE @0x3d4908 8B OBJECT GLOBAL HIDDEN .rodata sec15
    // {0, qt_static_metacall} (SMO word3; .rodata words {0, metacall}).
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    static MainWindow *instMainWindow;
    SerialObject *m_serial;           // +0x14
    QString m_videoFile;              // +0x18 (ff_batch11_mainwindow.cpp MainWindow)
    uint8_t pad0b[0x0c];
    Machine_Status m_machineStatus;   // +0x28 (ff_batch11_mainwindow.cpp; setMainMachineStatus)
    ffsdk::Mutex m_fileNameMutex;     // +0x2c (size 0x18 -> 0x44)
    uint8_t pad0c[0x18];
    QString m_printFileName;          // +0x5c
    ffsdk::Mutex m_statusMutex;       // +0x60 (size 0x18 -> 0x78)
    ffsdk::Mutex m_calMutex;          // +0x78 (size 0x18 -> 0x90; ff_batch11_mainwindow.cpp)
    Move_Mode m_moveMode;             // +0x90 (inside canonical pad2[0x34] at +0x90..+0xc4)
    ffsdk::Mutex m_moveMutex;         // +0x94 (size 0x18 -> 0xac)
    uint8_t pad0e[0x18];              // +0xac..+0xc4 (remainder of canonical pad2)
    QString m_errorCodeStr;           // +0xc4 (ff_batch11_mainwindow.cpp setErrorCode/getErrorCode)
    QMutex m_errorCodeMutex;          // +0xc8 (ff_batch11_mainwindow.cpp)
    ffsdk::Mutex m_streamMutex;       // +0xcc (size 0x18 -> 0xe4; ff_batch11_mainwindow.cpp)
    ffsdk::Mutex m_orcaMutex;         // +0xe4 (size 0x18 -> 0xfc; ff_batch11_mainwindow.cpp)
    uint8_t pad0e2[0x34];             // +0xfc..+0x130 (canonical ff_batch11_mainwindow.cpp pad2b)
    int m_cloudRunFlag;            // +0x130 (cloudConnectedSuccessful; ff_batch11_mainwindow.cpp)
    uint8_t pad0e3[0x04];           // +0x134..+0x138
    bool m_appDownloading;           // +0x138 (showCloudDownloadProgress @0x460a0 ldrb gates AppClient branch; appProgressShow @0x53b6a sets it only on app path; ff_batch8_ui_extra.cpp canonical, alias m_cloudProgressFlag batch11)
    uint8_t pad0e4[0x03];           // +0x139..+0x13c
    QTimer *m_cloudTimer;          // +0x13c (cloudProgressClose; ff_batch11_mainwindow.cpp)
    bool m_appOpen;                // +0x140
    uint8_t pad0f[0x03];
    AppClient *m_appClient;        // +0x144
    // Pad split per canonical ff_batch11_mainwindow.cpp MainWindow
    // (same offsets; no access in this TU except m_cameraOpenDelay
    // @0x14d: cameraOpenDelay @0x457cc strb [r0,#0x14d], inside the
    // batch11 pad2d word, and m_videoOpen below).
    OrcaServer *m_orcaServer;      // +0x148 (ff_batch11_mainwindow.cpp)
    bool m_orcaDownloading;          // +0x14c (showCloudDownloadProgress @0x460b0 ldrb gates OrcaServer branch; ff_batch8_ui_extra.cpp canonical, alias m_cloudCloseDelay batch11)
    bool m_cameraOpenDelay;        // +0x14d
    uint8_t pad0g1[0x02];          // +0x14e..+0x150
    QTimer *m_facadeTimer;         // +0x150 (ff_batch11_mainwindow.cpp)
    int m_facadeRetryCount;        // +0x154
    bool m_videoOpen;              // +0x158
    uint8_t pad0h[0x03];           // +0x159..+0x15c
    QString m_pushUrl;             // +0x15c (ff_batch11_mainwindow.cpp)
    // +0x160/+0x164 stream addresses (AppClient::getStreamAddress
    // @0x1b1d3c ldr [r3,#0x160], getHlsStreamAddress
    // ff_batch11_serial_app.cpp; ff_batch8_ui_dialogs.cpp spells
    // the same pair there). Unaccessed in this TU; QString (4B)
    // keeps offsets identical to the former pad1[0x08].
    QString m_streamAddr;          // +0x160
    QString m_hlsStreamAddr;       // +0x164
    QMutex m_ailiMutex;            // +0x168 (ff_batch11_mainwindow.cpp)
    RTMPControl *m_rtmpControl;    // +0x16c
    QMutex m_rtmpMutex;            // +0x170
    pthread_mutex_t m_cameraMutex; // +0x174 (size 0x18 -> 0x18c)
    bool m_cameraOpBusy;           // +0x18c
    uint8_t pad1b[0x0b];
    Ui_MainWindow *ui;             // +0x198
    MainWidget m_mainWidget;       // +0x19c
    bool m_isError;                // +0x1a0
    uint8_t pad3[0x03];
    int m_errorCode;               // +0x1a4
    bool m_printStatus;            // +0x1a8
    // Pad splits per canonical ff_batch11_mainwindow.cpp MainWindow
    // (same offsets; no access in this TU except m_fanRunInit.
    // m_opFilament @0x1d2 sits inside batch11 pad6[0x07]).
    uint8_t pad4a[0x01];           // +0x1a9
    bool m_cameraExist;            // +0x1aa (ff_batch11_mainwindow.cpp)
    uint8_t pad4b[0x01];
    HotPlug *m_hotPlug;            // +0x1ac (ff_batch11_mainwindow.cpp)
    // +0x1b0 m_wifi (WIFINAMESPACE::Wifi*; ff_batch11_dialogs.cpp
    // MainWindow m_wifi @0x1b0, wifiApStop/wifiStaStop call sites).
    // Unaccessed in this TU; pointer (4B) splits former pad4c[0x04].
    WIFINAMESPACE::Wifi *m_wifi;   // +0x1b0
    NetworkType m_networkType;     // +0x1b4
    int m_printBuildTime;          // +0x1b8
    int m_printTimeUsed;           // +0x1bc
    uint8_t pad5[0x0c];
    int m_readyKlipperFlag;        // +0x1cc (ff_batch11_mainwindow.cpp)
    bool m_fanRunInit;             // +0x1d0
    uint8_t pad5x[0x01];
    bool m_opFilament;             // +0x1d2
    uint8_t pad5a[0x01];
    PrinterStatusManager m_printerStatusManager; // +0x1d4 (canonical 4B class per ff_batch11_mainwindow.cpp)
    // m_networkIp @0x1d8 (ff_batch11_mainwindow.cpp; mainClostHostpod
    // @0x46204 lock [r0,#0x224]=m_ipMutex, QString assign [r4,#0x1d8])
    // precedes m_timer @0x1dc (stopRealPthread @0x44c9c ldr [r0,#0x1dc]).
    QString m_networkIp;           // +0x1d8
    QTimer *m_timer;               // +0x1dc
    int m_wifiFailCount;           // +0x1e0
    bool m_wifiDisconnected;       // +0x1e4 (ff_batch11_mainwindow.cpp)
    uint8_t pad5c[0x03];
    QString m_wifiSsid;            // +0x1e8
    uint8_t pad5d[0x08];           // +0x1ec..+0x1f4 (canonical pad7 tail)
    pthread_t m_ntpThread;         // +0x1f4 (ff_batch11_mainwindow.cpp)
    bool m_ntpSyncStarted;         // +0x1f8 (ff_batch11_mainwindow.cpp)
    uint8_t pad5d2[0x01];
    bool m_wifiNoNetStatus;        // +0x1fa (ff_batch11_mainwindow.cpp)
    uint8_t pad5d3[0x01];
    QMutex m_wifiNoNetMutex;       // +0x1fc (ff_batch11_mainwindow.cpp)
    uint8_t pad5d4[0x08];
    bool m_cameraStatus;           // +0x208 (ff_batch11_mainwindow.cpp)
    uint8_t pad5d5[0x03];
    pthread_mutex_t m_netMutex;    // +0x20c (size 0x18 -> 0x224)
    pthread_mutex_t m_ipMutex;     // +0x224 (size 0x18 -> 0x23c; ff_batch11_mainwindow.cpp)
    pthread_mutex_t m_psMutex;     // +0x23c (size 0x18 -> 0x254)
    pthread_mutex_t m_extMutex;    // +0x254 (size 0x18 -> 0x26c)
    pthread_mutex_t m_pageMutex;   // +0x26c (size 0x18 -> 0x284)
    ExtruderType m_extruderType;   // +0x284
    pthread_mutex_t m_homeMutex;   // +0x288 (size 0x18 -> 0x2a0)
    pthread_mutex_t m_ledMutex;    // +0x2a0 (size 0x18 -> 0x2b8)
    bool m_openLed;                // +0x2b8
    uint8_t pad5h[0x17];           // +0x2b9..+0x2d0
    ServerListener *m_serverListener; // +0x2d0 (ff_batch8_ui_dialogs.cpp
                                      // MainWindow m_serverListener,
                                      // AppClient::doNimLogouted
                                      // @0x1b99fc setBindStatus(0))
    uint8_t pad5i[0x0c];           // +0x2d4..+0x2e0
    FlashClient *m_flashClient;    // +0x2e0 (cloudConnectedSuccessful; ff_batch11_mainwindow.cpp)
    UpdateManager *m_updateManager; // +0x2e4 (ff_batch11_dialogs.cpp
                                      // m_updateManager/m_updateMgr;
                                      // ff_batch8_ui_dialogs.cpp)
    Language_Type m_language;      // +0x2e8

    // Methods defined in this TU, in VA/definition order below
    // (0x00044910 mainUploadFileList .. 0x0005a408 on_btnPolish_clicked;
    // initFanRunInfo @0x44cb0 is the verification-only row noted above).
    void mainUploadFileList();
    void testPrint();
    void goHome();
    void stopRealPthread();
    void initFanRunInfo();
    void resetIsError();
    int setPrintTimeUsed(int sec);
    void setPrintBuildTime(int sec);
    int getNozzleRightRealTemp();
    int getNozzleRightTargetTemp();
    int getWeightValue();
    int getTvocValue();
    int getBedRealTemp();
    int getBedTargetTemp();
    void mainAppFastUpdateStatus();
    int getMainMachineStatus();
    void setMoveMode(Move_Mode mode);
    Move_Mode getMoveMode();
    void slotConnectLost();
    void mainStartAppClient();
    void mainAppCloseFromQrencode();
    void doFacadeOpenFinish(bool ok);
    bool sendRtmpH264Frame(unsigned char *data, int len);
    void cameraOpFinished(bool a, bool b);
    bool isCameraOpBusy();
    void cameraOpenDelay();
    void dialogUpdateProcess(int val);
    void slot_changePrinterName();
    void hideDynamicWaitingDialog();
    void mainClearAppJobId();
    void slot_getShotPictureFromFlash();
    bool getHomeCompleted();
    void doUpdateLedStatus();
    bool getOpenLed();
    void setNetworkType(NetworkType type);
    NetworkType getNetworkType();
    PrinterStatusManager getPrinterStatusManager();
    void setExtruderType(ExtruderType type);
    void updateMainwindow();
    void clearNimLog();
    void resetPrintStatus();
    void updatePrinterName();
    void setOperationFilament(bool b);
    void getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6);
    void on_top_bed_clicked();
    void on_top_bed_pressed();
    void on_top_bed_released();
    void setPrintFileName(QString name);
    void actionVideoStream(std::string action);
    void checkWifiSuccess(QString ssid);
    void on_filament_clicked();
    void on_build_clicked();
    void on_settings_clicked();
    void on_info_clicked();
    void on_calibration_clicked();
    void on_drop_clicked();
    void on_btnChineseTra_clicked();
    void on_btnRussian_clicked();
    void on_btnTurkish_clicked();
    void on_btnPortuguese_clicked();
    void on_btnItaliano_clicked();
    void on_btnChinese_clicked();
    void on_btnEnglish_clicked();
    void on_btnJapanese_clicked();
    void on_btnGerman_clicked();
    void on_btnFrence_clicked();
    void on_btnSpanish_clicked();
    void on_btnKorean_clicked();
    void on_btnPolish_clicked();

    // Called from this TU but defined in their owning TUs (declared
    // here only; do not define here -- VA bindings live there):
    // setPrinterName/openVideoStream/closeVideoStream/
    // guiderCompleteGoMain (ff_batch11_mainwindow.cpp),
    // changeMainwindow (ff_batch10_ui_core.cpp),
    // emitFacadeOpenFinish/sigCameraOpFinished (moc_main_window.cpp),
    // update (QWidget), connectWifiSuccess/chooseLanguage
    // (ff_batch11_mainwindow.cpp call sites below).
    void setPrinterName();
    void openVideoStream();
    void closeVideoStream();
    void changeMainwindow(MainWidget w);
    void update();
    void emitFacadeOpenFinish(bool ok);
    void sigCameraOpFinished(bool a, bool b);
    void connectWifiSuccess();
    void guiderCompleteGoMain();
    void chooseLanguage(Language_Type lang);
};

// ADDRESS: FIRMWAREEXE 0x00044910
// SYMBOL: _ZN10MainWindow18mainUploadFileListEv
void MainWindow::mainUploadFileList()
{
    m_appClient->uploadOssFileList();
}

// ADDRESS: FIRMWAREEXE 0x000449dc
// SYMBOL: _ZN10MainWindow9testPrintEv
void MainWindow::testPrint()
{
}

// ADDRESS: FIRMWAREEXE 0x00044c74
// SYMBOL: _ZN10MainWindow6goHomeEv
void MainWindow::goHome()
{
    m_serial->homeManager(true, true, true);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00044c98
// SYMBOL: _ZN10MainWindow15stopRealPthreadEv
void MainWindow::stopRealPthread()
{
    m_timer->stop();
    m_serial->closeRealPthread();
}

// ADDRESS: FIRMWAREEXE 0x00044cb0
// SYMBOL: _ZN10MainWindow14initFanRunInfoEv
void MainWindow::initFanRunInfo()
{
    m_fanRunInit = true;
    ffsdk::Singleton<FanRunInfo>::instance()->initFanInfo();
}

// ADDRESS: FIRMWAREEXE 0x00044e94
// SYMBOL: _ZN10MainWindow12resetIsErrorEv
void MainWindow::resetIsError()
{
    m_isError = false;
    m_errorCode = 0;
}

// ADDRESS: FIRMWAREEXE 0x00044ea0
// SYMBOL: _ZN10MainWindow16setPrintTimeUsedEi
int MainWindow::setPrintTimeUsed(int sec)
{
    m_printTimeUsed = sec;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00044ea8
// SYMBOL: _ZN10MainWindow17setPrintBuildTimeEi
void MainWindow::setPrintBuildTime(int sec)
{
    m_printBuildTime = sec;
}

// ADDRESS: FIRMWAREEXE 0x0004512c
// SYMBOL: _ZN10MainWindow22getNozzleRightRealTempEv
int MainWindow::getNozzleRightRealTemp()
{
    return m_serial->getNozzleRightRealTemp();
}

// ADDRESS: FIRMWAREEXE 0x00045134
// SYMBOL: _ZN10MainWindow24getNozzleRightTargetTempEv
int MainWindow::getNozzleRightTargetTemp()
{
    return m_serial->getNozzleRightTargetTemp();
}

// ADDRESS: FIRMWAREEXE 0x0004513c
// SYMBOL: _ZN10MainWindow14getWeightValueEv
int MainWindow::getWeightValue()
{
    return m_serial->getWeightValue();
}

// ADDRESS: FIRMWAREEXE 0x00045144
// SYMBOL: _ZN10MainWindow12getTvocValueEv
int MainWindow::getTvocValue()
{
    return m_serial->getTvocValue();
}

// ADDRESS: FIRMWAREEXE 0x0004514c
// SYMBOL: _ZN10MainWindow14getBedRealTempEv
int MainWindow::getBedRealTemp()
{
    return m_serial->getBedRealTemp();
}

// ADDRESS: FIRMWAREEXE 0x00045154
// SYMBOL: _ZN10MainWindow16getBedTargetTempEv
int MainWindow::getBedTargetTemp()
{
    return m_serial->getBedTargetTemp();
}

// ADDRESS: FIRMWAREEXE 0x0004515c
// SYMBOL: _ZN10MainWindow23mainAppFastUpdateStatusEv
void MainWindow::mainAppFastUpdateStatus()
{
    if (m_appClient) {
        m_appClient->appFastUpdateStatus();
    }
}

// ADDRESS: FIRMWAREEXE 0x00045168
// SYMBOL: _ZN10MainWindow20getMainMachineStatusEv
int MainWindow::getMainMachineStatus()
{
    m_statusMutex.lock();
    int ret = m_machineStatus;
    m_statusMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00045184
// SYMBOL: _ZN10MainWindow11setMoveModeE9Move_Mode
void MainWindow::setMoveMode(Move_Mode mode)
{
    m_moveMutex.lock();
    m_moveMode = mode;
    m_moveMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000451a4
// SYMBOL: _ZN10MainWindow11getMoveModeEv
Move_Mode MainWindow::getMoveMode()
{
    m_moveMutex.lock();
    Move_Mode ret = m_moveMode;
    m_moveMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000451c0
// SYMBOL: _ZN10MainWindow15slotConnectLostEv
void MainWindow::slotConnectLost()
{
    if (QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp->connectLost();
    }
}

// ADDRESS: FIRMWAREEXE 0x0004561c
// SYMBOL: _ZN10MainWindow18mainStartAppClientEv
void MainWindow::mainStartAppClient()
{
    if (m_appClient) {
        m_appClient->appStartRegister();
    }
}

// ADDRESS: FIRMWAREEXE 0x00045628
// SYMBOL: _ZN10MainWindow24mainAppCloseFromQrencodeEv
void MainWindow::mainAppCloseFromQrencode()
{
    m_appOpen = false;
    if (m_appClient) {
        m_appClient->existOut();
    }
}

// ADDRESS: FIRMWAREEXE 0x00045764
// SYMBOL: _ZN10MainWindow18doFacadeOpenFinishEb
void MainWindow::doFacadeOpenFinish(bool ok)
{
    emitFacadeOpenFinish(ok);
}

// ADDRESS: FIRMWAREEXE 0x00045768
// SYMBOL: _ZN10MainWindow17sendRtmpH264FrameEPhi
bool MainWindow::sendRtmpH264Frame(unsigned char *data, int len)
{
    m_rtmpMutex.lock();
    bool ret = false;
    if (data && len > 0) {
        if (m_rtmpControl) {
            ret = m_rtmpControl->sendVideoByRtmp(data, 0, len);
        }
    }
    m_rtmpMutex.unlock();
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000457ac
// SYMBOL: _ZN10MainWindow16cameraOpFinishedEbb
void MainWindow::cameraOpFinished(bool a, bool b)
{
    sigCameraOpFinished(a, b);
}

// ADDRESS: FIRMWAREEXE 0x000457b0
// SYMBOL: _ZN10MainWindow14isCameraOpBusyEv
bool MainWindow::isCameraOpBusy()
{
    pthread_mutex_lock(&m_cameraMutex);
    bool ret = m_cameraOpBusy;
    pthread_mutex_unlock(&m_cameraMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000457cc
// SYMBOL: _ZN10MainWindow15cameraOpenDelayEv
void MainWindow::cameraOpenDelay()
{
    m_cameraOpenDelay = false;
}

// ADDRESS: FIRMWAREEXE 0x00045888
// SYMBOL: _ZN10MainWindow19dialogUpdateProcessEi
void MainWindow::dialogUpdateProcess(int val)
{
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->setValue(val);
    }
}

// ADDRESS: FIRMWAREEXE 0x0004589c
// SYMBOL: _ZN10MainWindow22slot_changePrinterNameEv
void MainWindow::slot_changePrinterName()
{
    instMainWindow->setPrinterName();
}

// ADDRESS: FIRMWAREEXE 0x000458ac
// SYMBOL: _ZN10MainWindow24hideDynamicWaitingDialogEv
void MainWindow::hideDynamicWaitingDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00046138
// SYMBOL: _ZN10MainWindow17mainClearAppJobIdEv
void MainWindow::mainClearAppJobId()
{
    if (m_appClient) {
        m_appClient->clearJobId();
    }
}

// ADDRESS: FIRMWAREEXE 0x00046144
// SYMBOL: _ZN10MainWindow28slot_getShotPictureFromFlashEv
void MainWindow::slot_getShotPictureFromFlash()
{
}

// ADDRESS: FIRMWAREEXE 0x00046148
// SYMBOL: _ZN10MainWindow16getHomeCompletedEv
bool MainWindow::getHomeCompleted()
{
    pthread_mutex_lock(&m_homeMutex);
    bool ret = m_serial->getHomedStatus();
    pthread_mutex_unlock(&m_homeMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x00046168
// SYMBOL: _ZN10MainWindow17doUpdateLedStatusEv
void MainWindow::doUpdateLedStatus()
{
    if (Home::instHome) {
        Home::instHome->updateLedStatus();
    }
    if (Print::instPrint) {
        Print::instPrint->updateLedStatus();
    }
}

// ADDRESS: FIRMWAREEXE 0x00046190
// SYMBOL: _ZN10MainWindow10getOpenLedEv
bool MainWindow::getOpenLed()
{
    pthread_mutex_lock(&m_ledMutex);
    bool ret = m_openLed;
    pthread_mutex_unlock(&m_ledMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000461ac
// SYMBOL: _ZN10MainWindow14setNetworkTypeE11NetworkType
void MainWindow::setNetworkType(NetworkType type)
{
    pthread_mutex_lock(&m_netMutex);
    m_networkType = type;
    pthread_mutex_unlock(&m_netMutex);
}

// ADDRESS: FIRMWAREEXE 0x000461cc
// SYMBOL: _ZN10MainWindow14getNetworkTypeEv
NetworkType MainWindow::getNetworkType()
{
    pthread_mutex_lock(&m_netMutex);
    NetworkType ret = m_networkType;
    pthread_mutex_unlock(&m_netMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000461e8
// SYMBOL: _ZN10MainWindow23getPrinterStatusManagerEv
PrinterStatusManager MainWindow::getPrinterStatusManager()
{
    pthread_mutex_lock(&m_psMutex);
    PrinterStatusManager ret = m_printerStatusManager;
    pthread_mutex_unlock(&m_psMutex);
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000464d4
// SYMBOL: _ZN10MainWindow15setExtruderTypeE12ExtruderType
void MainWindow::setExtruderType(ExtruderType type)
{
    pthread_mutex_lock(&m_extMutex);
    m_extruderType = type;
    pthread_mutex_unlock(&m_extMutex);
}

// ADDRESS: FIRMWAREEXE 0x000464f4
// SYMBOL: _ZN10MainWindow16updateMainwindowEv
void MainWindow::updateMainwindow()
{
}

// ADDRESS: FIRMWAREEXE 0x00046580
// SYMBOL: _ZN10MainWindow11clearNimLogEv
void MainWindow::clearNimLog()
{
    if (!Print::instPrint) {
        system("/opt/freecach.sh");
    }
}

// ADDRESS: FIRMWAREEXE 0x0004659c
// SYMBOL: _ZN10MainWindow16resetPrintStatusEv
void MainWindow::resetPrintStatus()
{
    m_printStatus = false;
}

// ADDRESS: FIRMWAREEXE 0x000465a4
// SYMBOL: _ZN10MainWindow17updatePrinterNameEv
void MainWindow::updatePrinterName()
{
}

// ADDRESS: FIRMWAREEXE 0x000465a8
// SYMBOL: _ZN10MainWindow20setOperationFilamentEb
void MainWindow::setOperationFilament(bool b)
{
    m_opFilament = b;
    if (Filament::instFilament) {
        Filament::instFilament->setOperationFilament(b);
    }
}

// ADDRESS: FIRMWAREEXE 0x000465c0
// SYMBOL: _ZN10MainWindow22getEnableWhenWaitMovieERbS0_S0_S0_S0_S0_
void MainWindow::getEnableWhenWaitMovie(bool &b1, bool &b2, bool &b3, bool &b4, bool &b5, bool &b6)
{
    b1 = ui->btnHome->isEnabled();
    b2 = ui->btnBuild->isEnabled();
    b3 = ui->btnSettings->isEnabled();
    b4 = ui->btnFilament->isEnabled();
    b5 = ui->btnCalibration->isEnabled();
    b6 = ui->btnInfo->isEnabled();
}

// ADDRESS: FIRMWAREEXE 0x0004664c
// SYMBOL: _ZN10MainWindow18on_top_bed_clickedEv
void MainWindow::on_top_bed_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x00046650
// SYMBOL: _ZN10MainWindow18on_top_bed_pressedEv
void MainWindow::on_top_bed_pressed()
{
}

// ADDRESS: FIRMWAREEXE 0x00046654
// SYMBOL: _ZN10MainWindow19on_top_bed_releasedEv
void MainWindow::on_top_bed_released()
{
}

// ADDRESS: FIRMWAREEXE 0x00048b80
// SYMBOL: _ZN10MainWindow16setPrintFileNameE7QString
void MainWindow::setPrintFileName(QString name)
{
    m_fileNameMutex.lock();
    m_printFileName = name;
    m_fileNameMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x00050424
// SYMBOL: _ZN10MainWindow17actionVideoStreamESs
void MainWindow::actionVideoStream(std::string action)
{
    if (action == "open") {
        if (!m_videoOpen) {
            openVideoStream();
        }
    } else if (action == "close") {
        closeVideoStream();
    }
}

// ADDRESS: FIRMWAREEXE 0x000536a8
// SYMBOL: _ZN10MainWindow16checkWifiSuccessE7QString
void MainWindow::checkWifiSuccess(QString ssid)
{
    m_wifiFailCount = 0;
    m_wifiSsid = ssid;
    connectWifiSuccess();
}

// MainWindow::on_build_clicked @0x00058a94 candidate (no anchor row: stock calls
// QStringD1, Linaro -O2 inlines ~QString here; near-miss lane).
void MainWindow::on_build_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_BUILD) {
        m_mainWidget = MAIN_WIDGET_BUILD;
        changeMainwindow(MAIN_WIDGET_BUILD);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// MainWindow::on_settings_clicked @0x00058bcc candidate (no anchor row: stock calls
// QStringD1, Linaro -O2 inlines ~QString here; near-miss lane).
void MainWindow::on_settings_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_SETTINGS) {
        m_mainWidget = MAIN_WIDGET_SETTINGS;
        changeMainwindow(MAIN_WIDGET_SETTINGS);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// MainWindow::on_filament_clicked @0x00058e4c candidate (no anchor row: stock calls
// QStringD1, Linaro -O2 inlines ~QString here; near-miss lane).
void MainWindow::on_filament_clicked()
{
    if (Print::instPrint && !m_fanRunInit) {
        QString msg = tr("Please pause the print.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_FILAMENT) {
        m_mainWidget = MAIN_WIDGET_FILAMENT;
        changeMainwindow(MAIN_WIDGET_FILAMENT);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x00058f14
// SYMBOL: _ZN10MainWindow22on_calibration_clickedEv
void MainWindow::on_calibration_clicked()
{
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_CALIBRATION) {
        m_mainWidget = MAIN_WIDGET_CALIBRATION;
        changeMainwindow(MAIN_WIDGET_CALIBRATION);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// MainWindow::on_info_clicked @0x00058f48 candidate (no anchor row: stock calls
// QStringD1, Linaro -O2 inlines ~QString here; near-miss lane).
void MainWindow::on_info_clicked()
{
    if (Print::instPrint && !Print::instPrint->m_bPrepared) {
        QString msg = tr("Preparation. operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    if (m_opFilament) {
        QString msg = tr("Operation filament.Please wait.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_INFO) {
        m_mainWidget = MAIN_WIDGET_INFO;
        changeMainwindow(MAIN_WIDGET_INFO);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ADDRESS: FIRMWAREEXE 0x00059214
// SYMBOL: _ZN10MainWindow15on_drop_clickedEv
void MainWindow::on_drop_clicked()
{
    guiderCompleteGoMain();
}

// ADDRESS: FIRMWAREEXE 0x0005a378
// SYMBOL: _ZN10MainWindow24on_btnChineseTra_clickedEv
void MainWindow::on_btnChineseTra_clicked()
{
    m_language = LANG_CHINESE_TRA;
    chooseLanguage(LANG_CHINESE_TRA);
}

// ADDRESS: FIRMWAREEXE 0x0005a384
// SYMBOL: _ZN10MainWindow21on_btnRussian_clickedEv
void MainWindow::on_btnRussian_clicked()
{
    m_language = LANG_RUSSIAN;
    chooseLanguage(LANG_RUSSIAN);
}

// ADDRESS: FIRMWAREEXE 0x0005a390
// SYMBOL: _ZN10MainWindow21on_btnTurkish_clickedEv
void MainWindow::on_btnTurkish_clicked()
{
    m_language = LANG_TURKISH;
    chooseLanguage(LANG_TURKISH);
}

// ADDRESS: FIRMWAREEXE 0x0005a39c
// SYMBOL: _ZN10MainWindow24on_btnPortuguese_clickedEv
void MainWindow::on_btnPortuguese_clicked()
{
    m_language = LANG_PORTUGUESE;
    chooseLanguage(LANG_PORTUGUESE);
}

// ADDRESS: FIRMWAREEXE 0x0005a3a8
// SYMBOL: _ZN10MainWindow22on_btnItaliano_clickedEv
void MainWindow::on_btnItaliano_clicked()
{
    m_language = LANG_ITALIANO;
    chooseLanguage(LANG_ITALIANO);
}

// ADDRESS: FIRMWAREEXE 0x0005a3b4
// SYMBOL: _ZN10MainWindow21on_btnChinese_clickedEv
void MainWindow::on_btnChinese_clicked()
{
    m_language = LANG_CHINESE;
    chooseLanguage(LANG_CHINESE);
}

// ADDRESS: FIRMWAREEXE 0x0005a3c0
// SYMBOL: _ZN10MainWindow21on_btnEnglish_clickedEv
void MainWindow::on_btnEnglish_clicked()
{
    m_language = LANG_ENGLISH;
    chooseLanguage(LANG_ENGLISH);
}

// ADDRESS: FIRMWAREEXE 0x0005a3cc
// SYMBOL: _ZN10MainWindow22on_btnJapanese_clickedEv
void MainWindow::on_btnJapanese_clicked()
{
    m_language = LANG_JAPANESE;
    chooseLanguage(LANG_JAPANESE);
}

// ADDRESS: FIRMWAREEXE 0x0005a3d8
// SYMBOL: _ZN10MainWindow20on_btnGerman_clickedEv
void MainWindow::on_btnGerman_clicked()
{
    m_language = LANG_GERMAN;
    chooseLanguage(LANG_GERMAN);
}

// ADDRESS: FIRMWAREEXE 0x0005a3e4
// SYMBOL: _ZN10MainWindow20on_btnFrence_clickedEv
void MainWindow::on_btnFrence_clicked()
{
    m_language = LANG_FRENCH;
    chooseLanguage(LANG_FRENCH);
}

// ADDRESS: FIRMWAREEXE 0x0005a3f0
// SYMBOL: _ZN10MainWindow21on_btnSpanish_clickedEv
void MainWindow::on_btnSpanish_clicked()
{
    m_language = LANG_SPANISH;
    chooseLanguage(LANG_SPANISH);
}

// ADDRESS: FIRMWAREEXE 0x0005a3fc
// SYMBOL: _ZN10MainWindow20on_btnKorean_clickedEv
void MainWindow::on_btnKorean_clicked()
{
    m_language = LANG_KOREAN;
    chooseLanguage(LANG_KOREAN);
}

// ADDRESS: FIRMWAREEXE 0x0005a408
// SYMBOL: _ZN10MainWindow20on_btnPolish_clickedEv
void MainWindow::on_btnPolish_clicked()
{
    m_language = LANG_POLISH;
    chooseLanguage(LANG_POLISH);
}
