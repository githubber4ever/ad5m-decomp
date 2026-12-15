#include <stdint.h>
#include <stddef.h>

// Minimal QWidget/QObject stubs: only the members used by the
// functions below (Settings::closeAllWidget, MainWindow::*,
// Print::mainDoPrintSetControl).
// TU boundary: this file owns MainWindow::guiderPrintResult
// (0x449e0), MainWindow::showCloudDownloadProgress (0x460a0),
// MainWindow::setPrinterStatus (0x4bd98),
// Print::mainDoPrintSetControl (0x13b028) and
// Settings::closeAllWidget (0x7c1b4, original settings.cpp, -O2;
// settings.cpp TU spans 0x35c20..0x834c4, settings_ui.cpp);
// definitions VA-ordered 0x449e0..0x13b028 (Settings block moved
// before Print so 0x7c1b4 precedes 0x13b028; no
// -ffunction-sections here: per-function compile makes order
// codegen-neutral, verified by rebrew test 5 RELOC). The
// rebrew-functions.toml
// bindings for those five VAs name this file, so they are defined
// here with anchors. The former unanchored duplicate bodies in
// ff_batch10_ui_core.cpp / ff_batch11_print_wifi.cpp have been
// removed (verified: no other definition of these symbols in
// those TUs); the single anchored copies here are canonical.
// Consolidation blocked (re-probed 2026-12-15 with rebrew
// 6.154.0): cross-TU short-name rehome dry-run refused
// (`0x449e0=src/firmwareexe/ff_batch11_mainwindow.cpp:guiderPrintResult`
// -> "does not define guiderPrintResult"). Cross-TU moves still
// need the body present in the destination (stub-Qt bodies here
// vs Qt-include rows in ff_batch11_mainwindow.cpp / ff_batch11_print_wifi.cpp:
// different cflags) plus a toml-owner rehome write, both outside
// this lane's writable scope; `binding rebind` additionally
// refuses paths outside its discovery roots. Bodies stay put; no VA moved.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): all five bound bodies here
// (MainWindow::guiderPrintResult/showCloudDownloadProgress/setPrinterStatus,
// Print::mainDoPrintSetControl, Settings::closeAllWidget; `rebrew test` 5 RELOC) are
// first-party FUNCTION, never LIBRARY, and no LIBRARY row is bound to this TU. Qt 4.8.6 is
// DT_NEEDED (stub-Qt here emits no Qt LIBRARY rows); toolchain archives (libstdc++.a
// 5/170B already LIBRARY, libc_nonshared.a 5/96B untomled, libgcc.a 0) and upstream
// source-dir dry-runs (zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2, paho-mqtt-c
// 156/-O3 -fPIC -- all already LIBRARY) touch none of this TU's VAs. Do not hand-edit toml;
// LIBRARY registration is match-lib --apply in toml lane only.
// Consolidation lane 2026-12-15 (scoped files only): per-class
// banners below now name STT_FILE originals (mainwindow.cpp /
// settings.cpp / print.cpp); no body, anchor, flag, or order
// changed, so 5 anchored rows stay 5 RELOC. Cross-file moves
// remain blocked: rehome probes refuse stub-Qt bodies (dest
// TUs are Qt-include / plain -O2 with different cflags) and
// binding rebind refuses out-of-root paths; toml is out of
// scope. Banners only; keep mixed TU.
// Minimal QWidget/QObject stubs below (no Qt headers): stock
// FlashClient cflags include a Qt path, but this TU's five bound
// rows are stub-Qt; mixing Qt headers in changed their codegen.
struct QMetaObject {
    // Real Qt 4.8.6 qobjectdefs.h Call (10 values); stock symbol is
    // _ZN7QObject11qt_metacallEN11QMetaObject4CallEiPPv (UND,
    // .dynsym), so the first parameter must mangle as QMetaObject::Call,
    // not int (_ZN7QObject11qt_metacallEiPPv is absent from .symtab).
    // Only the type name matters here: no qt_metacall is called or
    // defined in this TU, so codegen is unchanged.
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
};
class QObject {
public:
    // Stock QObject slot order (slots 0..4 = metaObject, qt_metacast,
    // qt_metacall, D1, D0 per _ZTV10MainWindow @0x3d4808 /
    // _ZTV14UnloadFilament @0x3dbd78 heads); declarations only.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

class QPoint {
public:
    int xp;
    int yp;
    QPoint(int xpos, int ypos) : xp(xpos), yp(ypos) {}
};

class QWidget : public QObject {
public:
    // Stock QWidget slots 5..12 (event, eventFilter, timerEvent,
    // childEvent, customEvent, connectNotify, disconnectNotify,
    // devType per _ZTV10MainWindow slots 5..12) precede
    // setVisible at slot 13 (+0x34); filler decls only.
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void setVisible(bool visible); // +0x34 (slot 13)
    bool close();
    void setEnabled(bool enable);
    void move(const QPoint &p);
    inline void move(int x, int y) { move(QPoint(x, y)); }
};

// Hoisted stub (was in the Settings block, now after Print):
// MainWindow/Print blocks above Settings derive QDialog, so the
// empty stub must precede them; definitions below unchanged.
class QDialog : public QWidget {};

// ============================================================
// MainWindow (mainwindow.cpp)
// ============================================================

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    void lock();
    void unlock();
};
}

class AppClient {
public:
    void getCurrentDownloadProgress(int &progress);
};

class OrcaServer {
public:
    void getCurrentDownloadProgress(int &progress);
};

class QThread;
// QWidget-derived pointer-only stubs (complete here so inherited
// setVisible is callable without casts; vtable slot +0x34 inherited).
class QLabel : public QWidget {};
class QMovie;
class QPushButton : public QWidget {};
class QTimer;
class QToolButton : public QWidget {};

// Canonical: include/classes/FlashClient.h (QObject-derived,
    // SMO @0x3da380, ctor @0x102b64: std::string slots from +0x0c,
    // m_downloadProgress +0xe0, m_statusMutex +0xe4 (24B),
    // m_dlMutex +0xfc (24B), sizeof 0x114 + m_word08..m_str_a0[3]/
    // m_wordsB8[8] gaps per polar_flash_client.cpp memberful
    // interior). Stub-Qt TU keeps this
    // non-polymorphic pointer-only decl (methods non-virtual,
    // m_flashClient +0x2e0 pinned below); no codegen change.
class FlashClient {
public:
    void setPrinterBusy();
    void setPrinterReady();
    void getCurrentDownloadProgress(int &progress);
    // Declarations only: stock emitSig* @0x105210/0x10539c (396B) are
    // pure qDebug() bodies with no toml row here; defining them in
    // this stub TU yields SKIP/no SIZE and, under Qt cflags, a
    // SIZE_MISMATCH pools differ. They belong in the FlashClient
    // TU (polar_flash_client.cpp) with a toml row, not here.
};

class PolarClient {
public:
    void sendPauseStatus();
    void sendIdleStatus();
    void getCurrentDownloadProgress(int &progress);
};

class CloudDownLoadProgress : public QDialog {
public:
    void setValue(int val);
    static CloudDownLoadProgress *instCloudDownLoadProgress;
};

struct UiGuiderPrintState {
    // Ui::GuiderPrintState slots per Ui_GuiderPrintState::setupUi
    // @0x1977a8 in ff_batch7_ui.cpp (setObjectName at each store;
    // all 4B pointers, sizeof 0x24; only showMessage accessed via
    // setLabelText there). Pointer types below are stub-QWidget
    // compatible (QToolButton* needs fwd decl here); offsets/codegen
    // unchanged -- guiderPrintResult touches no Ui member in this TU.
    QWidget *errorWidget;   // +0x00 "errorWidget"
    QLabel *msg;            // +0x04 "msg"
    QToolButton *again;     // +0x08 "again"
    QLabel *title;          // +0x0c "title"
    QWidget *successWidget; // +0x10 "successWidget"
    QToolButton *home;      // +0x14 "home"
    QLabel *title_2;        // +0x18 "title_2"
    QLabel *label;          // +0x1c "label"
    QLabel *showMessage; // +0x20 QLabel* (ff_batch7_ui.cpp setLabelText; setupUi @0x1977a8)
};

class GuiderPrintState : public QDialog {
public:
    // Canonical ui slot +0x14 per ff_batch7_ui.cpp GuiderPrintState
    // (UiGuiderPrintState *ui; setLabelText loads ui+0x14). Stub
    // QDialog/QWidget here is vptr-only (4B), so pad[0x10] keeps the
    // stock +0x14 offset; stock size 24B (new(24) in
    // guiderPrintResult @0x449e0) is preserved (4+0x10+4).
    // No member accessed in this TU.
    uint8_t pad[0x10];
    UiGuiderPrintState *ui; // +0x14
    GuiderPrintState(QWidget *parent, bool flag);
    static GuiderPrintState *instGuiderPrintState;
};

enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_1 = 1,
    Machine_Status_10 = 10,
    Machine_Status_CloudLoading = 16
};

// Canonical names/types per Ui_MainWindow::setupUi @0x5e304
// (ff_batch11_mainwindow.cpp/ff_batch10_ui_core.cpp Ui::MainWindow:
// ctor PLT + setObjectName at each store): +0x00 centralWidget
// QWidget, +0x04 guiderWidget QWidget, +0x08 btnNext08 QToolButton
// "Next", +0x44 drop QPushButton, +0x48 selectLan QLabel,
// +0x4c mainWidget QWidget. guiderPrintResult @0x449e0 loads
// ui+0x4c/0x04/0x44/0x48/0x08 in that order (setVisible/move).
// QPushButton/QLabel/QToolButton stubs derive QWidget above, so
// inherited setVisible (+0x34) is called directly (no casts).
struct Ui_MainWindow {
    QWidget *centralWidget;      // +0x00 (was w_00)
    QWidget *guiderWidget;       // +0x04 (was w04)
    QToolButton *btnNext08;      // +0x08 "Next" (ff_batch11_mainwindow.cpp, setupUi @0x5e304)
    QWidget *languageWidget;     // +0x0c (ff_batch11_mainwindow.cpp)
    // Language buttons +0x10..+0x40 are QToolButton (setupUi ctor PLT
    // 0x2efc8 -> _ZN11QToolButtonC1EP7QWidget at each store, e.g.
    // +0x10 @0x5e524; canonical main_window.cpp/ff_batch11_mainwindow.cpp).
    QToolButton *btnChinese;     // +0x10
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
    QToolButton *btnPolish;      // +0x40
    QPushButton *drop;           // +0x44 (was btnSkip44)
    QLabel *selectLan;           // +0x48 (was label48)
    QWidget *mainWidget;         // +0x4c (was w4c)
};

// Member offsets are the stock MainWindow offsets (ff_batch10_ui_core.cpp
// canonical layout): m_printerState +0x90, m_stateMutex +0x94,
// m_cloudState +0x130, m_downloadProgress +0x134, m_appDownloading
// +0x138, m_appClient +0x144, m_orcaServer +0x148, m_orcaDownloading
// +0x14c, ui +0x198, m_polarClient +0x2d8, m_flashClient +0x2e0.
// Declared non-polymorphic here (pads from +0): none of the three
// functions below touches a vtable slot of MainWindow itself, and
// setPrinterStatus goes through instMainWindow in the binary
// (loads _ZN10MainWindow14instMainWindowE @0x6a1878 repeatedly).
class SerialObject;

class MainWindow {
public:
    // Head/pad splits per canonical main_window.cpp MainWindow
    // (same offsets; only POD members added here, none accessed
    // in this TU except the pre-existing ones).
    uint8_t pad_00[0x14];
    SerialObject *m_serial;          // +0x14 (main_window.cpp)
    uint8_t pad_18[0x28 - 0x18];
    Machine_Status m_machineStatus;  // +0x28 (canonical enum type per main_window.cpp/ff_batch10_ui_core.cpp; same 4B slot)
    uint8_t pad_2c[0x90 - 0x2c];
    int m_printerState;              // +0x90 (same storage as Move_Mode
                                     // m_moveMode in main_window.cpp:
                                     // setMoveMode @0x45185 locks +0x94
                                     // and stores +0x90, as does
                                     // setPrinterStatus @0x4bda8)
    ffsdk::Mutex m_stateMutex;       // +0x94
    uint8_t pad_ac[0x130 - 0xac];
    int m_cloudState;                // +0x130
    int m_downloadProgress;          // +0x134
    // Naming conflict reconciled (same storage, two names across
    // TUs): +0x138 is m_cloudProgressFlag in ff_batch11_mainwindow.cpp
    // (cloudProgressClose @0x53bfc strb [r7,#0x138]=0) and
    // m_appDownloading here/ui_core (showCloudDownloadProgress
    // @0x460a0 ldrb [r0,#0x138] gates AppClient branch).
    // Binary evidence: appProgressShow @0x539e4 strb.w #1,[r6,#0x138]
    // @0x53b6a immediately after AppClient connect (@0x53b60) and
    // str.w #0,[r6,#0x134] -- the flag is set only on the app path,
    // while cloudProgressShow @0x53874 zeroes both +0x138/+0x14c
    // (@0x53978/@0x5397c) and appProgressShow sets only +0x138. So
    // +0x138 is the app-progress active flag (m_appDownloading,
    // specific name kept); cloudProgressClose clearing it is the
    // generic close clearing the app flag. m_cloudProgressFlag in
    // batch11 is the less-specific alias for the same byte.
    bool m_appDownloading;           // +0x138 (alias m_cloudProgressFlag batch11)
    uint8_t pad_139[0x144 - 0x139];
    AppClient *m_appClient;          // +0x144
    OrcaServer *m_orcaServer;        // +0x148
    // +0x14c: m_orcaDownloading here/ui_core (showCloudDownloadProgress
    // ldrb [r0,#0x14c] @0x460b0 gates OrcaServer branch) vs
    // m_cloudCloseDelay in batch11 (cloudProgressClose strb 0
    // @0x53ca6). cloudProgressShow (Flash/cloud path) zeroes +0x14c
    // with +0x138 @0x5397c; no orcaProgressShow symbol exists in
    // .symtab, so +0x14c is set only via cloud close/show paths in
    // recovered TUs -- kept as m_orcaDownloading (gated reader is the
    // only typed use); batch11 name is the same byte, less specific.
    bool m_orcaDownloading;          // +0x14c (alias m_cloudCloseDelay batch11)
    // +0x14d per canonical main_window.cpp/ff_batch11_mainwindow.cpp
    // (cameraOpenDelay @0x457cc strb [r0,#0x14d]); layout only here.
    bool m_cameraOpenDelay;          // +0x14d
    uint8_t pad_14e[0x150 - 0x14e];
    QTimer *m_facadeTimer;           // +0x150 (main_window.cpp)
    int m_facadeRetryCount;          // +0x154 (main_window.cpp)
    bool m_videoOpen;                // +0x158 (main_window.cpp)
    uint8_t pad_159[0x198 - 0x159];
    Ui_MainWindow *ui;               // +0x198
    uint8_t pad_19c[0x2d8 - 0x19c];
    PolarClient *m_polarClient;      // +0x2d8
    QThread *m_polarThread;          // +0x2dc (startPolarCloud, ff_batch7_extra.cpp)
    FlashClient *m_flashClient;      // +0x2e0

    static MainWindow *instMainWindow;

    void setStateLocked(int s) {
        m_stateMutex.lock();
        m_printerState = s;
        m_stateMutex.unlock();
    }
    void setMainMachineStatus(Machine_Status status);
    void guiderPrintResult(bool ok);
    void showCloudDownloadProgress();
    void setPrinterStatus(bool busy, bool paused);
};
// Offset pins (non-polymorphic stub: pads from +0 keep stock offsets).
typedef char UiMainWindow_drop_at_0x44[__builtin_offsetof(Ui_MainWindow, drop) == 0x44 ? 1 : -1];
typedef char UiMainWindow_mainWidget_at_0x4c[__builtin_offsetof(Ui_MainWindow, mainWidget) == 0x4c ? 1 : -1];
typedef char MainWindowUiExtra_ui_at_0x198[__builtin_offsetof(MainWindow, ui) == 0x198 ? 1 : -1];
typedef char MainWindowUiExtra_cloud_at_0x130[__builtin_offsetof(MainWindow, m_cloudState) == 0x130 ? 1 : -1];
typedef char MainWindowUiExtra_flash_at_0x2e0[__builtin_offsetof(MainWindow, m_flashClient) == 0x2e0 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x000449e0
// SYMBOL: _ZN10MainWindow17guiderPrintResultEb
void MainWindow::guiderPrintResult(bool ok)
{
    ui->mainWidget->setVisible(false);
    ui->guiderWidget->setVisible(true);
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->setVisible(false);
    ui->selectLan->setVisible(false);
    ui->btnNext08->setVisible(false);
    if (!GuiderPrintState::instGuiderPrintState) {
        GuiderPrintState::instGuiderPrintState = new GuiderPrintState(reinterpret_cast<QWidget *>(this), ok);
    }
    GuiderPrintState::instGuiderPrintState->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x000460a0
// SYMBOL: _ZN10MainWindow25showCloudDownloadProgressEv
void MainWindow::showCloudDownloadProgress()
{
    int progress = 0;
    if (m_appDownloading) {
        m_appClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_orcaDownloading) {
        m_orcaServer->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_cloudState == 1) {
        m_flashClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    } else if (m_cloudState == 3) {
        m_polarClient->getCurrentDownloadProgress(progress);
        if (m_downloadProgress > progress)
            return;
        m_downloadProgress = progress;
    }
    if (CloudDownLoadProgress::instCloudDownLoadProgress) {
        CloudDownLoadProgress::instCloudDownLoadProgress->setValue(m_downloadProgress);
    }
}

// ADDRESS: FIRMWAREEXE 0x0004bd98
// SYMBOL: _ZN10MainWindow16setPrinterStatusEbb
void MainWindow::setPrinterStatus(bool busy, bool paused)
{
    if (busy) {
        instMainWindow->setStateLocked(2);
        if (paused) {
            instMainWindow->setMainMachineStatus(Machine_Status_10);
        } else {
            instMainWindow->setMainMachineStatus(Machine_Status_1);
        }
        instMainWindow->m_flashClient->setPrinterBusy();
        instMainWindow->m_polarClient->sendPauseStatus();
    } else {
        instMainWindow->setMainMachineStatus(Machine_Status_Idle);
        instMainWindow->setStateLocked(0);
        instMainWindow->m_flashClient->setPrinterReady();
        instMainWindow->m_polarClient->sendIdleStatus();
    }
}

// ============================================================
// Settings::closeAllWidget (settings.cpp)
// ============================================================

// Target Settings::closeAllWidget (0x7c1b4) loads eight 4B GLOBAL
// .bss singletons (sec 26), in order: NetworkEth::instNetworkEth
// (0x6a2024), NetworkWifi::instNetworkWifi (0x6a1e2c),
// NetworkHot::instNetworkHot (0x6a2038), NetworkMode::instNetworkMode
// (0x6a239c), NetworkStatic::instNetworkStatic (0x6a204c),
// FlashConfig::instFlashConfig (0x6a20b0), PolarConfig::instPolarConfig
// (0x6a2128), ShowCameraPicture::instShowCameraPicture (0x6a2160,
// _ZN17ShowCameraPicture21instShowCameraPictureE -- 21-char member
// name in the mangling). Adjacent .bss singleton not touched here:
// DrawWidget::instDrawWidget (0x6a250c,
// _ZN10DrawWidget14instDrawWidgetE, 4B GLOBAL sec 26).
// No g_sw* symbols exist in .symtab; the prior externs were phantom.
// Binary TI evidence: Settings/NetworkWifi/NetworkHot/NetworkMode/
// NetworkStatic/PolarConfig/ShowCameraPicture derive QDialog
// (_ZTI* base _ZTI7QDialog in ff_batch9_qwidget_thunks.cpp,
// ff_batch7_ui.cpp, ff_batch9_moc21.cpp); FlashConfig derives QWidget
// (_ZTI11FlashConfig base _ZTI7QWidget, ff_batch9_moc03.cpp/
// ff_batch9_qwidget_thunks.cpp); NetworkEth derives QDialog
// (ff_batch9_moc14.cpp, ff_batch8_settings_ui.cpp). close() is
// QWidget::close() either way, so definitions below emit same code;
// bases recorded for canonical layout fidelity.
// (QDialog stub hoisted above MainWindow; see there.)
class NetworkEth : public QDialog { public: static NetworkEth *instNetworkEth; };
class NetworkWifi : public QDialog { public: static NetworkWifi *instNetworkWifi; };
class NetworkHot : public QDialog { public: static NetworkHot *instNetworkHot; };
class NetworkMode : public QDialog { public: static NetworkMode *instNetworkMode; };
class NetworkStatic : public QDialog { public: static NetworkStatic *instNetworkStatic; };
class FlashConfig : public QWidget { public: static FlashConfig *instFlashConfig; };
class PolarConfig : public QDialog { public: static PolarConfig *instPolarConfig; };
class ShowCameraPicture : public QDialog { public: static ShowCameraPicture *instShowCameraPicture; };

// Settings derives QDialog in the binary (_ZTI8Settings base
// _ZTI7QDialog; settings_ui.cpp): declared with the stock base here.
// closeAllWidget() touches no member (only the eight singleton
// globals above), so deriving emits identical code -- this class
// has no data members in this TU to shift (verified RELOC by
// rebrew test; the canonical memberful Settings in settings_ui.cpp
// keeps its real-Qt base there).
class Settings : public QDialog {
public:
    void closeAllWidget();
};

// ADDRESS: FIRMWAREEXE 0x0007c1b4
// SYMBOL: _ZN8Settings14closeAllWidgetEv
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
// ============================================================
// Print (print.cpp)
// ============================================================

// Member offsets per ff_batch11_print_wifi.cpp / print_ui.cpp:
// m_speed +0xb8, m_zOffset +0xbc, m_zOffsetBase +0xc0, m_coolFan
// +0x3dc, m_chamberFan +0x3e4. Declared non-polymorphic here (pads
// from +0): mainDoPrintSetControl touches no vtable slot.
class Print {
public:
    // Pad splits per canonical print_ui.cpp Print (same offsets;
    // only POD members added, none accessed in this TU).
    uint8_t pad_00[0x98];
    bool m_autoCalibEveryPrint;      // +0x98 (print_ui.cpp)
    bool m_detailShown;              // +0x99 (print_ui.cpp)
    uint8_t pad_9a[0xa5 - 0x9a];
    // Canonical print_ui.cpp/ff_batch11_print_wifi.cpp Print split
    // (layout only here; +0xb0 m_tvocMovie accessed below class).
    bool m_dataReply;                // +0xa5
    bool m_autoCalibClose_a6;        // +0xa6
    bool m_autoCalibClose_a7;        // +0xa7
    bool m_autoCalibClose_a8;        // +0xa8
    uint8_t pad_a9[0xb0 - 0xa9];
    QMovie *m_tvocMovie;             // +0xb0 (print_ui.cpp)
    bool m_tvocOrangeShown;          // +0xb4 (print_ui.cpp)
    bool m_tvocGreenShown;           // +0xb5 (print_ui.cpp)
    uint8_t pad_b6[0xb8 - 0xb6];
    int m_speed;                     // +0xb8
    float m_zOffset;                 // +0xbc
    float m_zOffsetBase;             // +0xc0
    uint8_t pad_c4[0x100 - 0xc4];
    int m_progressValue;             // +0x100 (print_ui.cpp)
    uint8_t pad_104[0x110 - 0x104];
    int m_printStatus;               // +0x110 (print_ui.cpp)
    uint8_t pad_114[4];              // +0x114..+0x117 (print_ui.cpp)
    int m_tempType;                  // +0x118 (print_ui.cpp: SetTempType
                                     // values stored as full word; int here)
    uint8_t pad_11c[0x3dc - 0x11c];
    float m_coolFan;                 // +0x3dc
    uint8_t pad_3e0[0x01];
    bool m_coolFanFlag;              // +0x3e1 (canonical print_ui.cpp)
    uint8_t pad_3e2[0x02];
    float m_chamberFan;              // +0x3e4
    bool m_chamberFanFlag;         // +0x3e8 (canonical print_ui.cpp)

    void resetZOffset();
    void resetSpeed();
    void resetChamberFan();
    void resetCoollingFan();
    void mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan);
};

// ADDRESS: FIRMWAREEXE 0x0013b028
// SYMBOL: _ZN5Print21mainDoPrintSetControlEfiii
void Print::mainDoPrintSetControl(float zOff, int speed, int chamberFan, int coolFan)
{
    if (zOff >= -5.0f && zOff <= 5.0f) {
        m_zOffset = m_zOffsetBase + zOff;
        resetZOffset();
    }
    if (speed >= 0) {
        m_speed = speed;
        resetSpeed();
    }
    if (chamberFan >= 0) {
        m_chamberFan = (float)chamberFan / 100.0f;
        resetChamberFan();
    }
    if (coolFan >= 0) {
        m_coolFan = (float)coolFan / 100.0f;
        resetCoollingFan();
    }
}

