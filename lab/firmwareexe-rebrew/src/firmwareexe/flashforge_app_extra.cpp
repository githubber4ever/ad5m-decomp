#include <pthread.h>
#include <stdint.h>
#include <string>
#include <vector>

// Consolidation re-verified 2026-12-15 (rebrew --no-promote per-file
// pass: 27 RELOC; tools/cpp_elf_import.py consolidate read-only plan
// re-run same day, 0 conflicts): class-grouped -O2 Qt TU (27 anchored
// bodies, VA-ordered 0x00062288-0x00254fe8 across
// Home/ShowFileList/PreBuild/NetworkWifi/SetTempDialog/
// SetParameter/UpdateMainDialog/NimManager sections; all 27 VAs
// unique across src/firmwareexe, 27 toml rows FUNCTION/RELOC bound
// to this file, one -O2 cflags family via nested verification).
// NetworkWifi::qt_static_metacall @0x00269fd4 (510B) anchors only in
// moc_network_wifi.cpp, its STT_FILE moc_networkWifi.cpp home (see
// NetworkWifi section note; toml row there carries no file= field).
// Never tag these FlashForge FUNCTIONs as LIBRARY. Bodies stay put:
// VA order here is not original-TU order (8 STT_FILEs below), and
// splitting per class into home.cpp/showfilelist.cpp/prebuild.cpp/
// networkwifi.cpp/settempdialog.cpp/setparameter.cpp/
// updatemaindialog.cpp/nimmanager.cpp needs a `rebrew source rehome`
// per VA (plan emits commands; never hand-edit the toml) plus those
// target bodies -- a cross-TU move this lane cannot do from this
// file alone. -O0 ffsdk/OSS TUs stay separate (never merge -O0 into
// this -O2 TU). No VA moved, no anchor added/removed.
// STT_FILE spans 8 original TUs here, not one: home.cpp,
// showFileList.cpp, preBuild.cpp, networkWifi.cpp, setTempDialog.cpp,
// setParameter.cpp, updateMainDialog.cpp, nimManager.cpp
// (tools/cpp_elf_import.py tus, re-verified 2026-12-15).
// Multi-class app-extra TU (consolidated slot thunks): Home
// (0x00062288-0x000622b8), ShowFileList (0x00067904-0x0006e7d0),
// PreBuild (0x000999dc-0x0009a0dc), NetworkWifi (0x000dc750-0x000dc760
// slot thunks only; moc dispatcher @0x00269fd4 lives in
// moc_network_wifi.cpp),
// SetTempDialog (0x00116820-0x00116824), SetParameter
// (0x001283c0-0x001283d4), UpdateMainDialog (0x001823d8-0x001824cc),
// NimManager (0x00254f30-0x00254fe8) in VA order. All share -O2 Qt flags (see
// rebrew-functions.toml); -O0 ffsdk/OSS TUs must not be merged here.
// NimManager layout here matches nim_manager.cpp's canonical offsets
// (+0x28 m_connectStatus, +0x29 m_kickout, +0x34 m_delayLogin); the
// remaining NimManager slots live across nim_manager.cpp and the
// ff_batch7/8/10 + moc_* TUs by VA (see rebrew-functions.toml).
// Bases below are the canonical Qt 4.8.6 chains verified in
// ff_batch9_qwidget_thunks.cpp against _ZTI*/staticMetaObject superdata
// (_ZTI4Home->_ZTI7QDialog, _ZTI12ShowFileList->_ZTI7QDialog,
// _ZTI8PreBuild->_ZTI7QDialog, _ZTI11NetworkWifi->_ZTI7QDialog,
// _ZTI10MainWindow->_ZTI11QMainWindow); the empty QDialog/QMainWindow
// stubs add no data members, so every member offset is unchanged.
// The QObject/QWidget/QAbstractButton stubs are a local projection of
// the Qt 4.8.6 hierarchy (cf. ff_batch9_qwidget_thunks.cpp) and the
// real headers are not on this TU's recorded include path
// (rebrew-functions.toml default flags, no Qt -I), so they are kept
// here rather than replaced: a __has_include fallback as in
// ff_batch9_moc10.cpp would never select the real headers here.

class QObject {
public:
    virtual ~QObject();
};

class QWidget : public QObject {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    // QDialog::setVisible (_ZN7QDialog10setVisibleEb, UND PLT 0x31c1c)
    // is the override installed in every QDialog-derived vtable in
    // firmwareExe at slot 13 (+0x34): _ZTV4Home @0x3d4bb8 (264B),
    // _ZTV8PreBuild @0x3d7928, _ZTV12SetFanDialog @0x3e1b18 all hold
    // 0x31c1c there, not QWidget::setVisible (UND PLT 0x30cb4, present in
    // .dynsym but not installed in QDialog-derived vtables).
    // Declared here (QWidget) only so stub slot numbering lands on
    // +0x34; calls through QDialog/QPushButton* in this TU therefore
    // emit the stock +0x34 load. Do not retarget to QWidget's symbol.
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)

    bool close();
    void setEnabled(bool enable);
    void update();
};

class QDialog : public QWidget {
};

class QMainWindow : public QWidget {
};

class QAbstractButton : public QWidget {
public:
    void setChecked(bool checked);
    // No _ZN15QAbstractButton10setVisibleEb symbol exists in firmwareExe
    // .symtab/.dynsym (QAbstractButton does not override setVisible in
    // Qt 4.8.6; only QWidget/QDialog do), so none is declared here:
    // calls through QPushButton*/QCheckBox* dispatch via the slot-13
    // QWidget/QDialog virtual above (same vslot +0x34).
};

class QCheckBox : public QAbstractButton {
};

class QPushButton : public QAbstractButton {
};

class QToolButton : public QAbstractButton {
};

class QLabel : public QWidget {
};

class QTimer : public QObject {
public:
    void stop();
};

// Real Qt 4.8.6 QMutex/QList when built with the Qt include path
// (__has_include pattern as ff_batch7_ui.cpp QString below);
// stub fallback preserves RELOC matches under the default no-Qt
// cflags recorded in rebrew-functions.toml. Real QMutex/QList
// are single d_ptr words (4B, ARM32; verified sizeof==4 with
// Linaro GCC 4.9.4 + build/upstream-libs/qt-4.8.6/include),
// matching the stubs. MainWindow::m_errorCodeMutex (+0xc8) is
// QMutex in canonical ff_batch11_mainwindow.cpp; layout-only
// here (no access in this TU, 4B like the former padc8, so no
// offset or codegen change). QList: ShowFileList::m_selectedList
// (+0x14) is QList<QString> and NetworkWifi::m_showList (+0x80)
// is QList<WifiInfo*> in canonical ff_batch11_print_wifi.cpp;
// pointer-sized here, no access in this TU to either.
#if defined(__has_include) && __has_include(<QtCore/QMutex>) && __has_include(<QtCore/QList>) && __has_include(<QtCore/QPair>)
#include <QtCore/QMutex>
#include <QtCore/QList>
#include <QtCore/QPair>
#else
class QMutex {
public:
    void *d;
};
template <typename T>
class QList {
public:
    void *d;
};
// Qt 4.8.6 qpair.h:54 QPair<T1,T2> (first/second); trivial stub
// spelling (no ctor/dtor) needed only as QList element type for
// ShowFileList m_pairList below (include/classes/ShowFileList.h
// +0x18); 4B QList slot unchanged, no body touches it. Matches
// flashforge_ui.cpp stub and real header under the Qt include path.
template <typename T1, typename T2>
struct QPair {
    T1 first;
    T2 second;
};
#endif

class QProgressBar : public QWidget {
};

// Pointer-only fwd decls: WIFINAMESPACE::Wifi is the typed
// NetworkWifi::m_wifi target in canonical ff_batch11_print_wifi.cpp
// (ctor copies MainWindow +0x1b0 Wifi*); Ui::Home/Ui::SetTempDialog
// are Ui::* pointer members in ff_batch11_mainwindow.cpp /
// ff_batch11_kb_temp.cpp. All pointer-sized, no access in this TU.
namespace WIFINAMESPACE {
class Wifi;
class WifiInfo; // full definition after QString below (by-value member)
} // namespace WIFINAMESPACE

namespace Ui {
class Home;
// Ui::SetTempDialog per Ui_SetTempDialog::setupUi @0x1182b0:
// store [ui,#off] before setObjectName, ctor PLT in parens
// (QWidget 0x313e8, QLabel 0x30cd8, QToolButton 0x2efc8) --
// widget@+0x00, title@+0x04, cancel@+0x08, ok@+0x0c, label@+0x10,
// decrease@+0x14, increase@+0x18, temp@+0x1c (QLabel;
// on_decrease ldr r1,[r3,#28] @0x116636 through ui+0x1c, so the
// former `label` spelling at +0x1c is that QLabel slot; setupUi
// names it "temp" @0x118944), stop@+0x20, widgetNumber@+0x24,
// number1@+0x28, number2@+0x2c, number3@+0x30, number6@+0x34,
// number4@+0x38, number5@+0x3c, number9@+0x40, number7@+0x44,
// number8@+0x48, number0@+0x4c, numberDelete@+0x50,
// numberClear@+0x54 (on_numberClear ldr [ui,#0x54] @0x1175b8).
// All slots 4B pointers; spelling the +0x00..+0x10 and
// +0x20..+0x50 heads (was pad0/pad1) changes no offset/codegen
// in this TU (only close/sig_sendValue bodies here). Two distinct
// QLabel slots: +0x10 is setupUi "label" (named `label` here);
// +0x1c is setupUi "temp" (named `temp` here). ff_batch11_kb_temp.cpp
// calls +0x1c `label` (it derefs it as the temp display); that TU-local
// spelling does not rename +0x10 here.
class SetTempDialog {
public:
    QWidget *widget;         // +0x00 "widget" (setupUi @0x118378)
    QLabel *title;           // +0x04 "title" (setupUi @0x118418)
    QToolButton *cancel;     // +0x08 "cancel" (setupUi @0x1184e2)
    QToolButton *ok;         // +0x0c "ok" (setupUi @0x118588)
    QLabel *label;           // +0x10 "label" (setupUi @0x118632)
    QToolButton *decrease;   // +0x14 "decrease" (setupUi @0x11880e)
    QToolButton *increase;   // +0x18 "increase" (setupUi @0x1188a4)
    QLabel *temp;            // +0x1c "temp" (setupUi @0x118944; ff_batch11_kb_temp.cpp `label` +0x1c deref)
    QToolButton *stop;       // +0x20 "stop" (setupUi @0x1189e8)
    QWidget *widgetNumber;   // +0x24 "widgetNumber" (setupUi @0x118a92)
    QToolButton *number1;    // +0x28 "number1" (setupUi @0x118b2c)
    QToolButton *number2;    // +0x2c "number2" (setupUi @0x118bcc)
    QToolButton *number3;    // +0x30 "number3" (setupUi @0x118c6c)
    QToolButton *number6;    // +0x34 "number6" (setupUi @0x118d10)
    QToolButton *number4;    // +0x38 "number4" (setupUi @0x118db0)
    QToolButton *number5;    // +0x3c "number5" (setupUi @0x118e54)
    QToolButton *number9;    // +0x40 "number9" (setupUi @0x118ef4)
    QToolButton *number7;    // +0x44 "number7" (setupUi @0x118f98)
    QToolButton *number8;    // +0x48 "number8" (setupUi @0x11903c)
    QToolButton *number0;    // +0x4c "number0" (setupUi @0x1190e0)
    QToolButton *numberDelete; // +0x50 "numberDelete" (setupUi @0x119180)
    QPushButton *numberClear;  // +0x54 "numberClear" (setupUi @0x119286; type per ff_batch11 canonical QPushButton*)
};
} // namespace Ui

// Real Qt 4.8.6 QString when built with the Qt include path
// (__has_include pattern as ff_batch7_ui.cpp/orca_server.cpp);
// stub fallback preserves RELOC matches under the default no-Qt
// cflags. Real QString is a single Data* (4B, ARM32; verified
// sizeof==4 with Linaro GCC 4.9.4 + Qt headers), matching stub.
// ShowFileList::m_curPath (+0x38) and PreBuild::m_filePath (+0x1c)
// are QString in canonical ff_batch11_print_wifi.cpp; neither is
// accessed in this TU, so typing them QString (4B, like former
// void*) changes no offset or emitted code.
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#else
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    static int activate(QObject *, const QMetaObject *, int, void **);
};
class QString {
public:
    void *d;
    QString(const char *);
    ~QString();
    QString(const QString &);
};
#endif

// Canonical per ff_batch11_print_wifi.cpp / wifi_info.cpp (sizeof
// 0x24). Enum tags are 4B; only size matters here (no access in
// this TU), so NetworkWifi::m_info below is typed, not raw bytes.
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
    ~WifiInfo();
};
} // namespace WIFINAMESPACE
typedef char WifiInfo_size_0x24[sizeof(WIFINAMESPACE::WifiInfo) == 0x24 ? 1 : -1];

// ffsdk::Mutex canonical spelling per ff_batch11_mainwindow.cpp /
// main_window.cpp (sole pthread_mutex_t member, 0x18B, alignment 4;
// m_machineStatus at +0x28, mutexes at +0x2c/+0x60/+0x78/+0x94).
// Layout-only here (no lock/unlock call in this TU); the real
// <pthread.h> type pins the same 0x18B size the former blob spelled.
namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
struct FileInfo {
    // Canonical per ff_batch11_print_wifi.cpp ffsdk::FileInfo
    // (vector<FileInfo> is 12B; only the size matters here, no
    // access in this TU).
    int type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};
} // namespace ffsdk
typedef char FfsdkMutex_size_0x18[sizeof(ffsdk::Mutex) == 0x18 ? 1 : -1];

class QTableWidgetItem;
class QMovie; // pointer-only (ff_batch8_ui_dialogs.cpp canonical)
class SerialObject; // pointer-only (ff_batch8_ui_dialogs.cpp canonical)

// Ui_ShowFileList is opaque here (pointer-sized member below;
// canonical full head in ff_batch11_print_wifi.cpp).
struct Ui_ShowFileList;

// ============================================================
// Home
// ============================================================

// Canonical RTTI base (_ZTI9AppClient base _ZTI7QObject,
// include/classes/AppClient.h); methods are .symtab-evidenced
// (_ZN9AppClient20ossSendLocalFileListEi @0x1cd7b4 etc.).
// Pointer-only here: the QObject base adds no member (stub Qt
// head 8B) and Home derefs m_appClient only, so codegen is
// unchanged (cf. main_window.cpp AppClient:QObject).
class AppClient : public QObject {
public:
    void ossSendLocalFileList(int count);
    void ossRemoveLocalFileList();
    void ossInfo();
};

// Canonical enum tags per main_window.cpp / ff_batch11_mainwindow.cpp
// (mangled setters setMainMachineStatus/setMoveMode). 4B each.
enum Machine_Status {
    Machine_Status_Idle = 0,
    Machine_Status_CloudLoading = 16
};
enum Move_Mode {
    MOVE_MODE_0 = 0
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
    // Head per canonical ff_batch11_mainwindow.cpp/MainWindow
    // (m_serial +0x14, m_appOpen +0x140); stub QMainWindow is 4B
    // here vs 0x14 real, so pad0 is 0x10. Only m_appClient is
    // accessed in this TU; the split below spells the canonical
    // ff_batch11_mainwindow.cpp members at identical offsets
    // (QString 4B, Machine_Status int 4B, ffsdk::Mutex 0x18B)
    // without adding any ctor code here.
    uint8_t pad0[0x10];
    SerialObject *m_serial; // +0x14 (main_window.cpp)
    QString m_videoFile;    // +0x18 (ff_batch11_mainwindow.cpp)
    uint8_t pad1c[0x0c];    // +0x1c..+0x28
    Machine_Status m_machineStatus; // +0x28 (main_window.cpp Machine_Status)
    ffsdk::Mutex m_fileNameMutex; // +0x2c (ff_batch11_mainwindow.cpp, 0x18B)
    uint8_t pad44[0x18];    // +0x44..+0x5c
    QString m_printFileName; // +0x5c (ff_batch11_mainwindow.cpp)
    ffsdk::Mutex m_statusMutex; // +0x60 (0x18B)
    ffsdk::Mutex m_calMutex;    // +0x78 (0x18B -> +0x90)
    Move_Mode m_moveMode;   // +0x90 (main_window.cpp Move_Mode)
    ffsdk::Mutex m_moveMutex;   // +0x94 (0x18B -> +0xac)
    uint8_t padac[0x18];    // +0xac..+0xc4
    QString m_errorCodeStr; // +0xc4 (ff_batch11_mainwindow.cpp)
    QMutex m_errorCodeMutex; // +0xc8 (ff_batch11_mainwindow.cpp/main_window.cpp)
    ffsdk::Mutex m_streamMutex; // +0xcc (0x18B -> +0xe4)
    ffsdk::Mutex m_orcaMutex;   // +0xe4 (0x18B -> +0xfc)
    uint8_t padfc[0x34];    // +0xfc..+0x130
    // +0x130 canonical name m_cloudState per ff_batch11_mainwindow.cpp /
    // ff_batch8_ui_extra.cpp (showCloudDownloadProgress @0x460a0 compares
    // ==1 Flash / ==3 Polar at this slot); former m_cloudRunFlag here was
    // the same storage, less specific. Same 4B width, layout-only here.
    int m_cloudState;       // +0x130 (alias m_cloudRunFlag, superseded)
    // +0x134 int m_downloadProgress per ff_batch11_mainwindow.cpp /
    // ff_batch8_ui_extra.cpp (showCloudDownloadProgress @0x460a0 max-tracks
    // this slot; cloudProgressShow zeroes it with +0x138). Former pad134
    // was the same 4B slot, unnamed. Splitting keeps all later offsets.
    int m_downloadProgress; // +0x134 (cloudProgressShow zeroes)
    // +0x138 canonical name m_appDownloading per ff_batch11_mainwindow.cpp /
    // ff_batch8_ui_extra.cpp (showCloudDownloadProgress @0x460a0 ldrb gates
    // AppClient branch; appProgressShow @0x539e4 sets only this byte).
    // Same offset/type; former m_cloudProgressFlag was the same storage.
    bool m_appDownloading;  // +0x138 (alias m_cloudProgressFlag, superseded)
    uint8_t pad139[0x03];   // +0x139..+0x13c
    QTimer *m_cloudTimer;     // +0x13c (ff_batch11_mainwindow.cpp cloudProgressClose)
    bool m_appOpen;      // +0x140 (main_window.cpp/ff_batch11_mainwindow.cpp)
    uint8_t pad_141[3];
    AppClient *m_appClient; // +0x144 (QMainWindow vptr at +0; also main_window.cpp:246)
    // firmwareExe .symtab: _ZN10MainWindow14instMainWindowE @0x6a1878,
    // OBJECT GLOBAL sec26 (.bss), size 4. No g_mainWindow symbol exists;
    // Home::on_fileList_clicked loads 0x6a1878 (movw 0x1878/movt 0x6a).
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getBedRealTemp();
};

// SetTempType (Home.h/SetTempDialog.h canonical; TEMP_EXTRUDER_L=2,
// TEMP_PLATFORM=3 per ff_batch8_settings_ui.cpp Home handlers,
// stored at +0x1c by on_extruderL/on_platform). 0/1 not evidenced.
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

class Home : public QDialog { // _ZTI4Home base _ZTI7QDialog (ff_batch9_moc17.cpp _ZTV4Home)
    // Singleton: _ZN4Home8instHomeE @0x006a18e4, 4B OBJECT GLOBAL sec26 (.bss)
    // (.symtab). Decl-only here (no access in this TU); typed Home* 4B.
    static Home *instHome;
// No data members accessed in this TU. Canonical head per
// Home.h/ff_batch10_ui_core.cpp Home (sizeof 0x28; ctor
// _ZN4HomeC1EP7QWidget @0x646f0: Ui alloc str [this+0x14],
// SerialObject::getInstance() str [this+0x18] @0x648a4,
// SetTempType 0 str [this+0x1c] @0x64884, QMovie new str
// [this+0x20] @0x648e6). Ui::Home* is opaque here
// (pointer-sized, no member access in this TU);
// QMovie/SerialObject pointer-sized too.
public:
    uint8_t pad0[0x10]; // stub QDialog 4B vs 0x14 real
    Ui::Home *ui;   // +0x14 (ff_batch11_mainwindow.cpp canonical Ui::Home*)
    SerialObject *m_serial; // +0x18 (Home.h; ff_batch10_ui_core.cpp m_serial +0x18; was padTail)
    SetTempType m_tempType; // +0x1c (Home.h; ctor str @0x64884; was padTail)
    QMovie *m_movie;        // +0x20 (Home.h; ctor new+store @0x648e6; was padTail)
    // TVOC gif shown-flags (Home.h canonical,
    // ff_batch9_moc17.cpp/ff_batch10_ui_core.cpp): ctor strb 1
    // @0x64886/+0x25 @0x6488e; getTemperature entry ldrb +0x24
    // @0x6171e gates green/orange branches. Same 2B+tail-pad
    // size as former padTail, no member accessed here.
    bool m_tvocOrangeShown; // +0x24 (ctor strb 1 @0x64886; Home.h)
    bool m_tvocGreenShown;  // +0x25 (ctor strb 1 @0x6488e; Home.h)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28)
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QMetaObject>)
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
#endif
    bool checkNozzleTemperature();
    bool checkBedTemperature();
    void on_extruderL_clicked();
    void on_platform_clicked();
    void on_extruderAdm_clicked();
    void on_platformAdm_clicked();
    void on_fileList_clicked();
    void on_remove_clicked();
    void on_ossInfo_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00062288
// SYMBOL: _ZN4Home22on_extruderAdm_clickedEv
void Home::on_extruderAdm_clicked()
{
    on_extruderL_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0006228c
// SYMBOL: _ZN4Home22on_platformAdm_clickedEv
void Home::on_platformAdm_clicked()
{
    on_platform_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00062290
// SYMBOL: _ZN4Home19on_fileList_clickedEv
void Home::on_fileList_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossSendLocalFileList(10);
}

// ADDRESS: FIRMWAREEXE 0x000622a4
// SYMBOL: _ZN4Home17on_remove_clickedEv
void Home::on_remove_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossRemoveLocalFileList();
}

// ADDRESS: FIRMWAREEXE 0x000622b8
// SYMBOL: _ZN4Home18on_ossInfo_clickedEv
void Home::on_ossInfo_clicked()
{
    MainWindow::instMainWindow->m_appClient->ossInfo();
}

// ============================================================
// ShowFileList
// ============================================================

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    // Singleton: _ZN12ShowFileList16instShowFileListE @0x006a18f8, 4B OBJECT
    // GLOBAL sec26 (.bss) (.symtab). Decl-only here; typed ShowFileList* 4B.
    static ShowFileList *instShowFileList;
    // Canonical head per ff_batch11_print_wifi.cpp ShowFileList
    // (m_selectedList +0x14 QList 4B, m_queue +0x20 vector 12B,
    // m_fromWhere +0x2c, m_bSubDir +0x32, m_bPreBuildCopy +0x33,
    // m_curPath +0x38, ui +0x40, m_clickBtns +0x44, m_bgFrames +0x5c,
    // m_checkBox +0x74). Size-typed pads here: no member before
    // m_checkBox is accessed in this TU, and QList<QString> needs
    // the real Qt headers (not on this TU's recorded include path).
    uint8_t pad0[0x10];        // stub QDialog 4B vs 0x14 real (-> +0x14)
    QList<QString> m_selectedList; // +0x14 (ff_batch11_print_wifi.cpp canonical)
    // Canonical ShowFileList.h (ctor @0x6e24c): QListData shared_null
    // @0x6a17fc stored +0x18 (@0x6e28c) and +0x1c (@0x6e2a0); ctor cleanup
    // calls QList<QPair<QString,QString>>D1 on +0x18 (@0x6e64c) and
    // QList<QString>D1 on +0x1c (@0x6e640). Typed spellings replace
    // pad18 at identical offsets/sizes; no body in this TU touches them,
    // so codegen is unchanged.
    QList<QPair<QString, QString> > m_pairList; // +0x18 (4B)
    QList<QString> m_strList1c;                 // +0x1c (4B)
    std::vector<ffsdk::FileInfo> m_queue; // +0x20 (ff_batch11_print_wifi.cpp canonical)
    int m_fromWhere;           // +0x2c (canonical, ff_batch11_print_wifi.cpp)
    uint8_t pad_30[2];
    bool m_bSubDir;            // +0x32 (canonical)
    bool m_bPreBuildCopy;      // +0x33 (canonical)
    uint8_t pad_34[4];
    QString m_curPath;         // +0x38 (ff_batch11_print_wifi.cpp canonical)
    // +0x3c/+0x3d bool flags per canonical ShowFileList.h (ctor strb 0
    // @0x6e3e0/@0x6e3a6); former pad_3c[4] was the same 4B span plus
    // pad_3e[2] to ui +0x40. Same offsets, untouched here.
    bool m_flag3c;             // +0x3c (strb 0 @0x6e3e0; was pad_3c)
    bool m_flag3d;             // +0x3d (strb 0 @0x6e3a6)
    uint8_t pad_3e[2];         // +0x3e
    Ui_ShowFileList *ui;       // +0x40 (ff_batch11_print_wifi.cpp canonical)
    QPushButton *m_clickBtns[6]; // +0x44 (canonical)
    QWidget *m_bgFrames[6];    // +0x5c (canonical)
    QCheckBox *m_checkBox[6];  // +0x74..0x88 (canonical)

    void initLocalFileWidget();
    void initUsbFileWidget();
    void disableBox();
    void selectBox(bool checked);
    void delayClose();
    void flashUDiskFileList(bool flag);
};
typedef char ShowFileList_from_at_0x2c[__builtin_offsetof(ShowFileList, m_fromWhere) == 0x2c ? 1 : -1];
typedef char ShowFileList_check_at_0x74[__builtin_offsetof(ShowFileList, m_checkBox) == 0x74 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x00067904
// SYMBOL: _ZN12ShowFileList10disableBoxEv
void ShowFileList::disableBox()
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setEnabled(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x00067940
// SYMBOL: _ZN12ShowFileList9selectBoxEb
void ShowFileList::selectBox(bool checked)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(checked);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006e698
// SYMBOL: _ZN12ShowFileList10delayCloseEv
void ShowFileList::delayClose()
{
    initLocalFileWidget();
}

// ADDRESS: FIRMWAREEXE 0x0006e7d0
// SYMBOL: _ZN12ShowFileList18flashUDiskFileListEb
void ShowFileList::flashUDiskFileList(bool)
{
    if (m_fromWhere == 0) {
        initUsbFileWidget();
    }
}

// ============================================================
// PreBuild
// ============================================================

struct Ui_PreBuild {
    // Canonical per ff_batch11_print_wifi.cpp/ff_batch7_extra.cpp
    // Ui_PreBuild. Slots per Ui_PreBuild::setupUi
    // _ZN11Ui_PreBuild7setupUiEP7QDialog @0xa0c60: [ui,#0]
    // "dataWidget" @0xa0d14 (QWidgetC1 PLT 0x313e8), [ui,#4]
    // "picture" @0xa0db2 (QLabelC1 PLT 0x30cd8), [ui,#8] "copy"
    // @0xa0e58, [ui,#0xc] "print", [ui,#0x10] "remove",
    // [ui,#0x14] "close" @0xa1044, [ui,#0x18] "boxLevel"
    // @0xa113e (QToolButtonC1 PLT 0x2efc8, .rodata 0x3a2304),
    // [ui,#0x1c] "btnBoxLevel" @0xa11d8 (QPushButtonC1 PLT 0x322c8,
    // str [ui,#0x1c], .rodata 0x3a2260). Former spelling put
    // btnBoxLevel at +0x18; corrected here (pointer-sized, no
    // function in this TU touches +0x18/+0x1c, codegen unchanged).
    // flashCopyButton loads ui+8, so +0x08 is `copy`, not btnCopy
    // (no such objectName in setupUi).
    QWidget *dataWidget;     // +0x00
    QLabel *picture;         // +0x04
    QToolButton *copy;       // +0x08
    QToolButton *print;      // +0x0c
    QToolButton *remove;     // +0x10
    QToolButton *close;      // +0x14
    QToolButton *boxLevel;   // +0x18 (setupUi "boxLevel")
    QPushButton *btnBoxLevel; // +0x1c (setupUi "btnBoxLevel")
    QToolButton *up;          // +0x20 (setupUi "up" @0xa1274; ff_batch11_print_wifi.cpp)
    QToolButton *down;        // +0x24 (setupUi "down" @0xa1324; ff_batch11_print_wifi.cpp)
};

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog
public:
    // Singleton: _ZN8PreBuild12instPreBuildE @0x006a1948, 4B OBJECT GLOBAL
    // sec26 (.bss) (.symtab). Decl-only here; typed PreBuild* 4B.
    static PreBuild *instPreBuild;
    uint8_t pad0[0x10];
    Ui_PreBuild *ui; // +0x14 (canonical, ff_batch11_print_wifi.cpp PreBuild ui +0x14)
    // Canonical PreBuild.h (ctor @0x9affc): arg1 fromWhere str [r5,#0x18]
    // @0x9b02e, QString shared_null stores +0x20/+0x24 @0x9b04c/@0x9b060,
    // QMapData shared_null 0x6a15d8 @+0x34 store +0x2c @0x9b07c (QMapData* d
    // slot), int -1 store +0x64 @0x9b210, QString shared_null stores
    // +0x68..+0x74 @0x9b094-@0x9b0d0. Typed spellings replace pads at
    // identical offsets/sizes; no body in this TU touches them, so
    // codegen is unchanged. (Canonical PreBuild.h types +0x18 as
    // ShowFilesFromWhere, same 4B width as int here and in
    // ff_batch11_print_wifi.cpp.)
    int m_fromWhere;         // +0x18 (ctor arg1; was pad_18)
    QString m_filePath;      // +0x1c (ff_batch11_print_wifi.cpp canonical)
    QString m_qstr20;        // +0x20 (ctor shared_null @0x9b04c; was pad20)
    QString m_qstr24;        // +0x24 (ctor shared_null @0x9b060)
    int m_count;             // +0x28 (PreBuild.h/ff_batch11_print_wifi.cpp: zeroes @ctor, gates ui->up/down; was inside pad20)
    void *m_qmapData2c;      // +0x2c (QMapData* d; 4B slot; was pad2c)
    uint8_t pad_30[0x64 - 0x30]; // +0x30 (unattested slots; was pad2c)
    int m_field64;           // +0x64 (-1 @0x9b210; was pad2c)
    QString m_qstr68;        // +0x68 (was pad2c)
    QString m_qstr6c;        // +0x6c (was pad2c)
    QString m_qstr70;        // +0x70 (was pad2c)
    QString m_qstr74;        // +0x74 (was pad2c)
    uint8_t pad_78[0x7c - 0x78]; // +0x78 (unattested slot; was pad2c)
    bool m_bLevel;           // +0x7c (ff_batch11_print_wifi.cpp; layout-only here)

    void sig_endUncompress();
    void on_btnBoxLevel_clicked();
    void flashCopyButton(bool flag);
    void on_close_clicked();
    void endUncompress();
    void on_boxLevel_clicked();
};
typedef char PreBuild_ui_at_0x14[__builtin_offsetof(PreBuild, ui) == 0x14 ? 1 : -1];
typedef char PreBuild_path_at_0x1c[__builtin_offsetof(PreBuild, m_filePath) == 0x1c ? 1 : -1];
typedef char PreBuild_count_at_0x28[__builtin_offsetof(PreBuild, m_count) == 0x28 ? 1 : -1];
typedef char PreBuild_level_at_0x7c[__builtin_offsetof(PreBuild, m_bLevel) == 0x7c ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x000999dc
// SYMBOL: _ZN8PreBuild15flashCopyButtonEb
void PreBuild::flashCopyButton(bool)
{
    ui->copy->setVisible(true);
    update();
}

// ADDRESS: FIRMWAREEXE 0x000999fc
// SYMBOL: _ZN8PreBuild16on_close_clickedEv
void PreBuild::on_close_clicked()
{
    setVisible(false);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00099a14
// SYMBOL: _ZN8PreBuild13endUncompressEv
void PreBuild::endUncompress()
{
    sig_endUncompress();
}

// ADDRESS: FIRMWAREEXE 0x0009a0dc
// SYMBOL: _ZN8PreBuild19on_boxLevel_clickedEv
void PreBuild::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

// ============================================================
// NetworkWifi
// ============================================================

// Ui::SetParameter / Ui::UpdateMainDialog are defined with their
// owning dialog classes below (SetParameter, UpdateMainDialog
// sections); no forward Ui decls needed here.
class NetworkWifi : public QDialog { // _ZTI11NetworkWifi base _ZTI7QDialog
public:
    // Nested Ui per Ui_NetworkWifi::setupUi @0xe3acc (store
    // [ui,#off] before setObjectName; ctor PLT in parens):
    // heatWidget@+0x00 (QWidget 0x313e8, "heatWidget" @0x3abc5c,
    // store @0xe3b58), label_2@+0x04 (QLabel 0x30cd8, @0xe3bca),
    // tableWidget@+0x08 (PLT 0x2fed8, @0xe3c42), chooseTip@+0x0c
    // (QLabel, @0xe3cc2), showIp@+0x10 (QLabel, @0xe3e7e),
    // widgetPage@+0x14 (QWidget, @0xe3fde; hideOneLableDialog
    // @0xdf9fc loads [this+0x14] then [ui+0x14]), labelPage@+0x18
    // (QToolButton 0x2efc8, @0xe4064), up@+0x1c (QToolButton,
    // @0xe4110), down@+0x20 (QToolButton, @0xe4192),
    // switchWifi@+0x24 (QToolButton, @0xe4214; closeKeyboard/
    // enableSwitch load ui+0x24 @0xdc750), label@+0x28 (QLabel,
    // @0xe42d6), title@+0x2c (PLT 0x322c8 QPushButton, @0xe4342).
    // All 4B pointers; spelling pads changes no offset/codegen
    // here (only switchWifi dereferenced in this TU). tableWidget
    // ctor PLT 0x2fed8 unidentified by name in this TU, typed as
    // QWidget* pointer slot (syntactic only, no deref here).
    struct Ui {
        QWidget *heatWidget;  // +0x00 "heatWidget" (setupUi @0xe3b58)
        QLabel *label_2;      // +0x04 "label_2" (setupUi @0xe3bca)
        QWidget *tableWidget; // +0x08 "tableWidget" (setupUi @0xe3c42; PLT 0x2fed8)
        QLabel *chooseTip;    // +0x0c "chooseTip" (setupUi @0xe3cc2)
        QLabel *showIp;       // +0x10 "showIp" (setupUi @0xe3e7e)
        QWidget *widgetPage;  // +0x14 "widgetPage" (setupUi @0xe3fde)
        QToolButton *labelPage; // +0x18 "labelPage" (setupUi @0xe4064)
        QToolButton *up;      // +0x1c "up" (setupUi @0xe4110)
        QToolButton *down;    // +0x20 "down" (setupUi @0xe4192)
        QToolButton *switchWifi; // +0x24 "switchWifi" (setupUi @0xe4214)
        QLabel *label;        // +0x28 "label" (setupUi @0xe42d6)
        QPushButton *title;   // +0x2c "title" (setupUi @0xe4342; QPushButton PLT 0x322c8)
    };
    // firmwareExe .symtab: _ZN11NetworkWifi15instNetworkWifiE @0x6a1e2c,
    // OBJECT GLOBAL sec26 (.bss), size 4 (cf. instMainWindow @0x6a1878
    // above; same typed spelling in ff_batch11_mainwindow.cpp).
    static NetworkWifi *instNetworkWifi;
    uint8_t pad0[0x10];
    Ui *ui; // +0x14 (target closeKeyboard ldr [r0,#0x14], then [ui,#0x24])
    // Canonical ff_batch11_print_wifi.cpp NetworkWifi head (same
    // offsets; QString slots at +0x18/+0x1c kept raw there because
    // typing them regresses hideOneLableDialog -- see that TU).
    uint8_t pad18[0x24 - 0x18]; // +0x18..+0x24 (two QString slots, raw per canonical)
    int m_wifiStationStatusCache; // +0x24 (ff_batch11_print_wifi.cpp)
    uint8_t pad28[0x3c - 0x28]; // +0x28..+0x3c
    WIFINAMESPACE::WifiInfo m_info; // +0x3c (ff_batch11_print_wifi.cpp canonical)
    QTimer *m_wifiTimer;        // +0x60 (ff_batch11_print_wifi.cpp canonical)
    WIFINAMESPACE::Wifi *m_wifi; // +0x64 (ff_batch11_print_wifi.cpp canonical)
    bool m_flag68; // +0x68 (ff_batch11_print_wifi.cpp)
    bool m_flag69; // +0x69
    bool m_flag6a; // +0x6a
    bool m_flag6b; // +0x6b
    bool m_flag6c; // +0x6c
    uint8_t pad6d[0x70 - 0x6d];
    int m_curPage;      // +0x70 (ff_batch11_print_wifi.cpp)
    int m_perPage;      // +0x74
    int m_wifiListSize; // +0x78
    int m_pageCount;    // +0x7c
    QList<WIFINAMESPACE::WifiInfo *> m_showList; // +0x80 (ff_batch11_print_wifi.cpp canonical)
    // +0x84 is the integer connect-state mode, not a Keyboard*:
    // closeKeyboard zeroes it (str.w r2,[r0,#0x84] @0xdc754),
    // handleReceiveData loads/compares it against 1/2 @0xe2106,
    // and canonical ff_batch11_print_wifi.cpp spells it
    // int m_connectState +0x84 (ctor 0 @0xdd2f8). Former
    // Keyboard* m_keyboard here was a same-size guess with no
    // Keyboard ctor/read evidence; renames no emitted code (0 store).
    int m_connectState; // +0x84

    static const QMetaObject staticMetaObject;
    void sig_hideOneLableDialog();
    void closeMovieDialog();
    void changeUIForWIFIConnected(QString text);
    void changeUIForWIFIConnected();
    void changeUIForWIFIConnectFailed(QString text);
    void changeUIForWIFIDisconnect();
    void changeUIForWIFIConnecting();
    void getInitWIFIList();
    void itemClicked(QTableWidgetItem *t1);
    void itemDoClicked(QTableWidgetItem *t1);
    void itemDoubleClicked(QTableWidgetItem *t1);
    void on_down_pressed();
    void on_up_pressed();
    void on_switchWifi_clicked();
    void receiveData(QString text);
    void closeKeyboard() __attribute__((noinline));
    void handleReceiveData();
    void timerOut();
    void hideOneLableDialog();
    void connectedEapWifi();
    void enableSwitch() __attribute__((noinline));
    void startSearchWifi();
    void getWifiScanResult(int t1);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
typedef char NetworkWifi_ui_at_0x14[__builtin_offsetof(NetworkWifi, ui) == 0x14 ? 1 : -1];
typedef char NetworkWifi_state_at_0x84[__builtin_offsetof(NetworkWifi, m_connectState) == 0x84 ? 1 : -1];
typedef char NetworkWifiUi_switch_at_0x24[__builtin_offsetof(NetworkWifi::Ui, switchWifi) == 0x24 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x000dc750
// SYMBOL: _ZN11NetworkWifi13closeKeyboardEv
void NetworkWifi::closeKeyboard()
{
    m_connectState = 0;
    ui->switchWifi->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x000dc760
// SYMBOL: _ZN11NetworkWifi12enableSwitchEv
void NetworkWifi::enableSwitch()
{
    ui->switchWifi->setEnabled(true);
}

// NetworkWifi::qt_static_metacall @0x00269fd4 (510B, STT_FILE
// moc_networkWifi.cpp, RELOC): canonical anchored body lives in
// moc_network_wifi.cpp (same VA/symbol, RELOC 510/510B verified
// there), so the duplicate anchored copy formerly here is removed
// -- consolidate plan flags this VA as duplicate-anchor conflict
// (flashforge_app_extra.cpp|moc_network_wifi.cpp). Declaration
// above stays (no body emitted from this TU). Meta evidence:
// _ZL30qt_meta_stringdata_NetworkWifi @0x3d9078 (563B),
// _ZL24qt_meta_data_NetworkWifi @0x3d92ac (520B, 23 methods):
// revision 6, 23 methods (1 signal sig_hideOneLableDialog index 0
// activated with null argv), 22 slots. staticMetaObject
// (_ZN11NetworkWifi16staticMetaObjectE @0x3d9068, 16B) =
// {&QDialog::staticMetaObject 0x6a14c8, stringdata, data,
// _ZN11NetworkWifi25staticMetaObjectExtraDataE @0x3d95d8 (8B,
// sec15; word[3] verified in file bytes, and 0x3d94d0 is
// _ZTV11NetworkWifi, 264B)}. Case 3 (no-arg overload) constructs
// QString("") from the empty .rodata string @0x3a7d10. Case 2/14
// pass (*reinterpret_cast<QString*>(_a[1])) by value. Cases
// 8/9/10/22 pass QTableWidgetItem* / int from _a[1].

// ============================================================
// SetTempDialog
// ============================================================

class SetTempDialog : public QDialog { // _ZTI13SetTempDialog base _ZTI7QDialog
public:
    // Singleton: _ZN13SetTempDialog17instSetTempDialogE @0x006a2054, 4B OBJECT
    // GLOBAL sec26 (.bss) (.symtab). Decl-only here; typed SetTempDialog* 4B.
    static SetTempDialog *instSetTempDialog;
    // Canonical head per ff_batch11_kb_temp.cpp SetTempDialog
    // (ui +0x14, m_maxTemp/m_minTemp/m_curTemp +0x18/+0x1c/+0x20;
    // Ui::SetTempDialog partial defined above). Stub QDialog
    // base is 4B vs 0x14 real, so pad0 is 0x10. None accessed in
    // this TU (on_cancel/on_stop emit no member load), offsets
    // unchanged; names/types as in ff_batch11_kb_temp.cpp, not guessed.
    uint8_t pad0[0x10];
    Ui::SetTempDialog *ui; // +0x14 (ff_batch11_kb_temp.cpp canonical)
    int m_maxTemp;  // +0x18 (ff_batch11_kb_temp.cpp)
    int m_minTemp;  // +0x1c
    int m_curTemp;  // +0x20

    void sig_sendValue(int val);
    void on_cancel_clicked();
    void on_stop_clicked();
};
typedef char SetTempDialog_ui_at_0x14[__builtin_offsetof(SetTempDialog, ui) == 0x14 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x00116820
// SYMBOL: _ZN13SetTempDialog17on_cancel_clickedEv
void SetTempDialog::on_cancel_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x00116824
// SYMBOL: _ZN13SetTempDialog15on_stop_clickedEv
void SetTempDialog::on_stop_clicked()
{
    sig_sendValue(0);
    close();
}

// ============================================================
// SetParameter
// ============================================================

namespace Ui {
struct SetParameter {
    // Ui_SetParameter::setupUi @0x1288b0 stores (ctor PLT):
    // widget@+0x00 (QWidget 0x313e8, @0x128978), title@+0x04
    // (QLabel 0x30cd8, @0x128a18), cancel@+0x08 (QToolButton,
    // @0x128ae2), ok@+0x0c, label@+0x10, decrease@+0x14,
    // increase@+0x18, value@+0x1c (QLabel, @0x128f3c). Was
    // pad_00 + QWidget* head -- same offsets/codegen here.
    QWidget *widget;    // +0x00 "widget" (setupUi @0x128978)
    QLabel *title;      // +0x04 "title" (setupUi @0x128a18)
    QWidget *cancel;    // +0x08 "cancel" (setupUi @0x128ae2)
    QWidget *ok;        // +0x0c "ok" (setupUi @0x128b84)
    QWidget *label;     // +0x10 "label" (setupUi @0x128c2a)
    QWidget *decrease;  // +0x14 "decrease" (setupUi @0x128e06)
    QWidget *increase;  // +0x18 "increase" (setupUi @0x128e9c)
    QLabel *value; // +0x1c "value" (setupUi @0x128f3c; ff_batch11_dialogs.cpp Ui::SetParameter value)
};
} // namespace Ui

class SetParameter : public QDialog { // _ZTI12SetParameter base _ZTI7QDialog
public:
    // Singleton: _ZN12SetParameter16instSetParameterE @0x006a20cc, 4B OBJECT
    // GLOBAL sec26 (.bss) (.symtab). Decl-only here; typed SetParameter* 4B.
    static SetParameter *instSetParameter;
    // Canonical per ff_batch11_dialogs.cpp SetParameter (ui +0x14,
    // m_max +0x18, m_min +0x1c, m_cur +0x20; ui typed opaque here).
    // Stub QDialog base is 4B here vs 0x14 real, so pad0 is 0x10.
    uint8_t pad0[0x10];
    Ui::SetParameter *ui; // +0x14 (ff_batch11_dialogs.cpp Ui::SetParameter*)
    int m_max;  // +0x18
    int m_min;  // +0x1c
    int m_cur;  // +0x20

    void sig_sendValue(int val);
    void on_ok_clicked();
    void on_cancel_clicked();
};

// _ZN12SetParameter16instSetParameterE storage (4B OBJECT GLOBAL
// sec26 .bss @0x006a20cc): decl-only would leave the symbol
// undefined. Definition here is codegen-neutral for the anchored
// bodies below (no ref in this TU; dtor store lives in
// ff_batch11_dialogs.cpp).
SetParameter *SetParameter::instSetParameter;

// ADDRESS: FIRMWAREEXE 0x001283c0
// SYMBOL: _ZN12SetParameter13on_ok_clickedEv
void SetParameter::on_ok_clicked()
{
    sig_sendValue(m_cur);
    close();
}

// ADDRESS: FIRMWAREEXE 0x001283d4
// SYMBOL: _ZN12SetParameter17on_cancel_clickedEv
void SetParameter::on_cancel_clicked()
{
    close();
}

// ============================================================
// UpdateMainDialog
// ============================================================

namespace Ui {
struct UpdateMainDialog {
    // Full canonical head per ff_batch11_dialogs.cpp Ui::UpdateMainDialog
    // (setupUi @0x183844 objectNames); only widgetMain/widgetSearch/
    // searchTip offsets are used by this TU via the dialog class below.
    QWidget *widgetMain;    // +0x00
    QLabel *labelMessage;   // +0x04
    QProgressBar *progressBar; // +0x08 (ff_batch11_dialogs.cpp Ui::UpdateMainDialog canonical)
    QWidget *btnRecord;     // +0x0c
    QWidget *btnNo;         // +0x10
    QWidget *btnUpdate;     // +0x14
    QWidget *btnUpdateForce; // +0x18
    QWidget *btnLogs;       // +0x1c
    QWidget *widgetComplete; // +0x20
    QWidget *title;         // +0x24
    QWidget *restart;       // +0x28
    QWidget *completeTip;   // +0x2c
    QWidget *icon;          // +0x30
    QWidget *widgetSearch;  // +0x34 (ff_batch11_dialogs.cpp Ui::UpdateMainDialog widgetSearch)
    QLabel *labelWait;      // +0x38
    QLabel *searchTip;      // +0x3c (ff_batch11_dialogs.cpp Ui::UpdateMainDialog searchTip)
};
} // namespace Ui

class UpdateMainDialog : public QDialog { // _ZTI16UpdateMainDialog base _ZTI7QDialog
public:
    // Singleton: _ZN16UpdateMainDialog20instUpdateMainDialogE @0x006a21b4, 4B
    // OBJECT GLOBAL sec26 (.bss) (.symtab). Decl-only here; typed ptr 4B.
    static UpdateMainDialog *instUpdateMainDialog;
    // Canonical per ff_batch8_ui_dialogs.cpp UpdateMainDialog ctor
    // 0x183300 (ui +0x20, m_timer +0x28, m_first +0x2c).
    uint8_t pad0[0x10]; // stub QDialog 4B vs 0x14 real (see SetParameter)
    SerialObject *m_serial; // +0x14 (ctor getInstance @0x183300; ff_batch8_ui_dialogs.cpp)
    QMovie *m_movie;        // +0x18 (ctor new(8) @0x183300; ff_batch8_ui_dialogs.cpp)
    bool m_field1c;          // +0x1c (ctor bool arg1 @0x183300; ff_batch8_ui_dialogs.cpp m_field1c, no meta/UI name attested)
    bool m_isForce;          // +0x1d (ctor bool arg2)
    uint8_t pad1e[2];
    Ui::UpdateMainDialog *ui; // +0x20 (ff_batch8_ui_dialogs.cpp/ff_batch11_dialogs.cpp)
    bool m_showProgressBar;  // +0x24 (updateProcess gate @0x1826e0, ff_batch8_ui_dialogs.cpp)
    bool m_findNewFirmware;  // +0x25 (updateProcess gate @0x1826e0)
    uint8_t pad26[2];
    QTimer *m_timer;         // +0x28
    bool m_first;            // +0x2c

    void on_btnRecord_clicked();
    void on_btnUpdate_clicked();
    void on_btnLogs_clicked();
    void on_btnUpdateForce_clicked();
    void on_btnNo_clicked();
    void on_restart_clicked();
    void on_cancel_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001823d8
// SYMBOL: _ZN16UpdateMainDialog18on_btnLogs_clickedEv
void UpdateMainDialog::on_btnLogs_clicked()
{
    on_btnRecord_clicked();
}

// ADDRESS: FIRMWAREEXE 0x001824c0
// SYMBOL: _ZN16UpdateMainDialog25on_btnUpdateForce_clickedEv
void UpdateMainDialog::on_btnUpdateForce_clicked()
{
    on_btnUpdate_clicked();
}

// ADDRESS: FIRMWAREEXE 0x001824c4
// SYMBOL: _ZN16UpdateMainDialog16on_btnNo_clickedEv
void UpdateMainDialog::on_btnNo_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x001824c8
// SYMBOL: _ZN16UpdateMainDialog18on_restart_clickedEv
void UpdateMainDialog::on_restart_clicked()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x001824cc
// SYMBOL: _ZN16UpdateMainDialog17on_cancel_clickedEv
void UpdateMainDialog::on_cancel_clicked()
{
    m_timer->stop();
    close();
}

// ============================================================
// NimManager
// ============================================================

typedef void (*nim_logout_cb_t)(const char *, const void *);
extern "C" void nim_client_logout(int logout_type, const char *json_extension, nim_logout_cb_t cb, const void *user_data);

// Stock logout callback (_Z11NimLogoutCBPKcPKv @0x255360, defined in
// nim_manager.cpp; consolidated there from ff_batch7_net.cpp);
// no NimManager::onLogoutCallback symbol exists in firmwareExe .symtab.
void NimLogoutCB(const char *, const void *);

class NimManager : public QObject { // _ZTI10NimManager base _ZTI7QObject
public:
    // Singleton: _ZN10NimManager14instNimManagerE @0x006a2574, 4B OBJECT GLOBAL
    // sec26 (.bss) (.symtab). Decl-only here; typed NimManager* 4B.
    static NimManager *instNimManager;
    // Canonical per nim_manager.cpp (QObject 8B; m_regInfo_d/e
    // std::string targets of sendP2PDataMsg, m_b30 toggle there).
    // std::string is 4B on this target; only +0x28/+0x29/+0x34 are
    // touched here, and spelling the strings adds no ctor calls
    // (no NimManager ctor defined in this TU).
    uint8_t pad0[0x18];      // stub QObject 4B vs 8B real: +0x04..+0x1b
    std::string m_regInfo_d; // +0x1c (nim_manager.cpp m_regInfo.d, sendP2PDataMsg target)
    std::string m_regInfo_e; // +0x20 (nim_manager.cpp m_regInfo.e)
    uint8_t pad24[0x04];     // +0x24..+0x27
    bool m_connectStatus;    // +0x28
    bool m_kickout;          // +0x29
    uint8_t pad2a[0x06];
    bool m_b30;              // +0x30 (sendP2PDataMsg toggle)
    bool m_b31;              // +0x31 (nim_manager.cpp ctor strb 0 @0x255e5c; name not evidenced)
    bool m_b32;              // +0x32 (nim_manager.cpp ctor strb 0 @0x255e62; name not evidenced)
    bool m_b33;              // +0x33 (nim_manager.cpp ctor strb 0 @0x255e68; name not evidenced)
    bool m_delayLogin;       // +0x34

    void sigNimLoginFailed();
    void stopConnectNim();
    void nimLoginFailed();
    int nimLogout();
};

// ADDRESS: FIRMWAREEXE 0x00254f30
// SYMBOL: _ZN10NimManager14stopConnectNimEv
void NimManager::stopConnectNim()
{
    nim_client_logout(1, 0, &NimLogoutCB, this);
}

// ADDRESS: FIRMWAREEXE 0x00254fdc
// SYMBOL: _ZN10NimManager14nimLoginFailedEv
void NimManager::nimLoginFailed()
{
    m_connectStatus = false;
    sigNimLoginFailed();
}

// ADDRESS: FIRMWAREEXE 0x00254fe8
// SYMBOL: _ZN10NimManager9nimLogoutEv
int NimManager::nimLogout()
{
    nim_client_logout(1, 0, &NimLogoutCB, this);
    return 0;
}
