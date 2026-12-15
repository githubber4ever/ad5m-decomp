#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>

// First-party FlashForge FUNCTIONs: every row bound to this file in
// rebrew-functions.toml is kind="FUNCTION" (3 RELOC); Qt 4.8.6 types
// below are stub declarations only, no LIBRARY row in this TU.
// TU boundary (consolidation review): -O2 leftover TU, 3 fns / 2 classes
// (ShowFileList::preBuildCopy @0x0006a2fc, ShowFileList::preBuildRemove
// @0x0006fbd4, Settings::updateCameraPage @0x000755ec, VA-ordered below).
// Class clusters inline below: ShowFileList (showFileList.cpp,
// 0x0006a2fc..0x0006fbd4) then Settings (settings.cpp, 0x000755ec);
// cross-file split blocked (see probes below).
// Stub layouts are unified with ff_batch7_app.cpp (same -O2 flags,
// VA-interleaved with its ShowFileList::on_local/on_usb @0x6e69c/
// 0x6e7dc), so the only blocker to folding this TU into that file is
// the toml binding store. Re-checked 2026-12-14 (rebrew 6.154.0):
// `source rehome 0x6a2fc=<dest>:preBuildCopy` accepts the short-name
// form but truncates the toml row to name="preBuildCopy"/
// symbol="_preBuildCopy", and `rebrew test` then skips the row
// ("address anchor names another function"); qualified/mangled
// forms are refused. `source binding rebind` fails with
// "replacement is outside the target/shared source discovery
// roots". Not a plain file move here (anchor/binding conflict
// otherwise). Keep this 3-fn TU intact until rehome preserves
// qualified C++ names.
// Root cause (re-probed 2026-12-14): rebrew-project.toml sets no
// source_ext, so discovery is .c-only -- rebind refuses even a
// self-rebind of 0x6a2fc and merge skips .cpp inputs. The clean
// split (preBuild* -> showFileList TU, updateCameraPage ->
// settings TU) needs source_ext=".cpp" plus qualified-name
// rehome from the toml/config owner; flags are already
// compatible (-O2 default, same as ff_batch7_app.cpp).
// Re-probed 2026-12-14 (AUTO_FIX consolidation run, rebrew 6.154.0):
// untried paths also fail -- `source rehome --from
// ff_batch9_app_o2c.cpp --to ff_batch7_app.cpp` (also no-colon VA
// form, and with the three bodies duplicated unanchored into
// ff_batch7_app.cpp) still reports "does not define
// ShowFileList::preBuildCopy" even for a self-rehome
// (0x6a2fc -> this file, body present and anchored); `source
// organize review` on the pair returns safe_to_reorganize=false
// (C-parse errors on both .cpp files; every member binding "has
// no bounded selected definition" -- the .c-only parser cannot
// bound C++ member definitions). Anchoring the bodies in
// ff_batch7_app.cpp is refused by `test` ("address anchor
// conflicts with the stored source binding ...ff_batch9_app_o2c.cpp").
// No TU move is available until the toml/config owner adds
// source_ext=".cpp" (plus C++-aware definition binding).
// Re-probed again 2026-12-14 (AUTO_FIX consolidation run, rebrew
// 6.154.0, scratch copies): short-name rehome into
// ff_batch7_app.cpp rewrites all three rows to unqualified
// name/symbol ("_preBuildCopy" etc.) and `test` skips them;
// `source rename` to a qualified name is refused (not a valid
// C identifier), then steers to `rebind`, which still refuses
// .cpp ("outside the target/shared source discovery roots";
// with source_ext=".cpp" in a scratch project: "must compile
// one unambiguous definition"); `source merge -o ...` refuses
// ("QObject in ff_batch9_app_o2c.cpp has no function row").
// So config alone is insufficient: rebrew needs C++-aware
// member binding before any row here can move.
// Do not merge with -O0 ffsdk TUs.
// Original ownership (firmwareExe .symtab STT_FILE): the two
// ShowFileList bodies belong to showFileList.cpp (group idx 5047+,
// $t @0x6a2fc/0x6fbd4; neighbours preBuildPrint @0x6a374,
// on_local/on_usb in ff_batch7_app.cpp), while updateCameraPage
// belongs to settings.cpp (group idx 5215+, $t 0x75460..0x756d8
// incl. setCalibratonButtonEnable.part.4, showMoveBoundaryWarning,
// doTranslationLabel, initSetting*Widget). So this file must not
// survive as a class-owned TU: when rebind works, preBuild* go to
// the ShowFileList TU and updateCameraPage to the Settings TU
// (not both to ff_batch7_app.cpp). See ff_batch7_app.cpp header for
// the 2026-12-14 rehome/rebind probe results.
// ============================================================
// Shared stub declarations (ShowFileList + Settings clusters)
// ============================================================

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // 16B per .symtab: every staticMetaObject is sec15 OBJECT 16B.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};
class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock slots 0..4 (_ZTV* = metaObject, qt_metacast, qt_metacall,
    // D1, D0; _ZTV15PlayCameraVideo @0x3df128 slot13 = setVisible);
    // fillers 5..12 (event..devType), setVisible at slot 13/+0x34.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QWidget : public QObject {
public:
    virtual void setVisible(bool visible); // +0x34 (slot 13)
    void update();
};

// Canonical Qt 4.8.6 chains (settings_ui.cpp / ff_batch11_print_wifi.cpp):
// QPushButton : QAbstractButton : QWidget, QLabel : QWidget. Empty
// stubs (no virtuals/members) -- pointer types only below; the only
// dereferences here are inherited QWidget::setVisible (slot 13) on
// hideCamera, so codegen is unchanged.
class QAbstractButton : public QWidget {
};
class QPushButton : public QAbstractButton {
};
class QLabel : public QWidget {
};

class QDialog : public QWidget {
};

class QTabWidget : public QWidget {
public:
    void setCurrentIndex(int index); // _ZN10QTabWidget15setCurrentIndexEi
};

// Declared only to name ShowFileList's canonical tail slots below
// (ff_batch11_print_wifi.cpp: m_clickBtns QPushButton*, m_checkBox
// QCheckBox*). Pointer elements only; no body in this TU touches
// them, so codegen is unchanged.
class QCheckBox : public QAbstractButton {
};

namespace ffsdk {
struct FileInfo; // canonical ff_batch11_print_wifi.cpp (12B vector element)
} // namespace ffsdk

// Ui::Settings (Ui_Settings::setupUi @0x834c4): +0x00 "tabWidget"
// @0x3a0d44 stored [r4]; +0x1f4 "hideCamera" @0x3a2d8c stored
// [r4,#0x1f4] @0x8a5d8. Canonical map: ff_batch11_kb_temp.cpp Ui::Settings
// (+0x64 tabNetwork in ff_batch8_settings_ui.cpp is aliases/same widget).
// hideCamera is QLabel* in canonical Ui_Settings (settings_ui.cpp:
// QLabel C1 + setObjectName @0x834c4); setVisible below resolves to
// the inherited QWidget virtual slot 13 either way.
struct SettingsUi {
    QTabWidget *tabWidget; // +0x00 "tabWidget"
    uint8_t pad4[0x1f0 - 4]; // +0x04..+0x1ef (unattested slots; canonical Ui_Settings pins tabWidget@+0x00/hideCamera@+0x1f4)
    QLabel *hideFilter;  // +0x1f0 "hideFilter" (setupUi @0x834c4)
    QLabel *hideCamera; // +0x1f4 "hideCamera" (setupUi @0x834c4; setVisible in updateCameraPage)
};
typedef char SettingsUiPW_tabWidget_at_0x00[__builtin_offsetof(SettingsUi, tabWidget) == 0x00 ? 1 : -1];
typedef char SettingsUiPW_hideCamera_at_0x1f4[__builtin_offsetof(SettingsUi, hideCamera) == 0x1f4 ? 1 : -1];
typedef char SettingsUiPW_size_0x1f8[(sizeof(SettingsUi) == 0x1f8) ? 1 : -1];

class QMainWindow : public QWidget {
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
    // _ZN10MainWindow16staticMetaObjectE @0x3d2c20 (16B .rodata sec15);
    // _ZTV10MainWindow @0x3d4808 (256B) slots 0-4 moc/D1/D0. Decl-only
    // (sole def in moc TU); this TU touches only instMainWindow below.
    static const QMetaObject staticMetaObject;
    // firmwareExe .symtab sec26 (.bss) 4B OBJECT _ZN10MainWindow14instMainWindowE @0x6a1878;
    // updateCameraPage @0x755ec loads 0x6a1878 (movw 0x1878/movt 0x6a). No g_mainWindow symbol exists.
    static MainWindow *instMainWindow;
    void closeCamera();
};

class Config {
public:
    void setCameraStatus(bool v);
    void setCameraVideoStatus(bool v);
};

class GetConfigFile {
public:
    Config *configFile();
};

// _Z13getConfigFilev @0xf8300 (88B GLOBAL FUNC sec13): function-local
// static singleton (_ZZ13getConfigFilevE13getConfigFile @0x6a1fa8 4B
// LOCAL .bss + guard _ZGVZ13getConfigFilevE13getConfigFile @0x6a1fa4),
// not a global variable. `extern` here would emit a phantom GLOBAL
// OBJECT reference; a plain declaration (as in ff_batch11_mainwindow.cpp
// et al.) emits only the call to _Z13getConfigFilev.
GetConfigFile *getConfigFile();

class SerialObject; // settings_ui.cpp/ff_batch11_kb_temp.cpp Settings::m_serial type

class Settings : public QDialog { // _ZTI8Settings base _ZTI7QDialog
public:
    // _ZN8Settings16staticMetaObjectE @0x3d5370 (16B .rodata sec15);
    // _ZTV8Settings @0x3d5f10 (264B) slots 0-4 moc/D1/D0. Decl-only.
    static const QMetaObject staticMetaObject;
    // Canonical head per settings_ui.cpp (offset asserts there):
    // stub-QObject base is 4B here vs 8B real, so pad0[0x10] puts
    // m_serial at binary +0x14 and ui at +0x18 (both unchanged).
    uint8_t pad0[0x10];
    SerialObject *m_serial; // +0x14 (settings_ui.cpp/kb_temp canonical)
    SettingsUi *ui;         // +0x18
    uint8_t pad1c[0x1d4];
    bool m_cameraWidgetInited; // +0x1f0 (ff_batch11_kb_temp.cpp canonical name)

    void updateCameraPage(bool hasCamera);
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void initSettingCloudWidget();
    void on_tabWidget_currentChanged(int index);
};

// ============================================================
// ShowFileList::preBuildRemove & preBuildCopy
// ============================================================

class QString {
public:
    void *d;
    QString(const QString &other);
    ~QString();
};

template <typename T1, typename T2>
struct QPair { T1 first; T2 second; };

template <typename T>
class QList {
public:
    void *d;
    void clear();
    void append(const T &t);
};

// ShowFilesFromWhere (canonical ShowFileList.h/PreBuild.h enum;
// SHOW_FILES_LOCAL=1 stored by initLocalFileWidget @0x6e174).
enum ShowFilesFromWhere { SHOW_FILES_LOCAL = 1 };

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog (moc_metacall.cpp QDialog::qt_metacall, _id<15)
public:
    // _ZN8PreBuild16staticMetaObjectE @0x3d7648 (16B .rodata sec15);
    // _ZTV8PreBuild @0x3d7928 (264B) slots 0-4 moc/D1/D0. Decl-only.
    static const QMetaObject staticMetaObject;
    static PreBuild *instPreBuild; // _ZN8PreBuild12instPreBuildE, see ff_batch11_print_wifi.cpp
};

// Field names are Ui_ShowFileList::setupUi @0x72d24 objectNames
// (canonical ff_batch11_print_wifi.cpp): +0x7c groupBox, +0x84
// listChara, +0x88 listTime, +0x8c groupBox2, +0x9c selectAllBtn,
// +0xa4 local, +0xa8 usb. No body in this TU touches ui, so codegen
// is unchanged. listChara/listTime are QPushButton* there
// (QPushButton C1 in setupUi); kept canonical here.
// Field names are Ui_ShowFileList::setupUi (0x72d24) objectNames
// stored at each offset (canonical ff_batch11_print_wifi.cpp
// Ui_ShowFileList, 43 widget-pointer slots, sizeof 0xac). Head
// slots typed QWidget* there (setupUi widget/tbtn/label ctor PLTs);
// only groupBox/groupBox2/selectAllBtn/local/usb are named here
// historically, expanded to the full canonical map at identical
// offsets; no body in this TU touches ui, so codegen is unchanged.
// listChara/listTime are QPushButton* there (QPushButton C1 in setupUi).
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
    QWidget *groupBox;       // +0x7c "groupBox"
    QWidget *select;         // +0x80 "select"
    QPushButton *listChara;  // +0x84 "listChara"
    QPushButton *listTime;   // +0x88 "listTime"
    QWidget *groupBox2;      // +0x8c "groupBox2"
    QWidget *selectCancel;   // +0x90 "selectCancel"
    QWidget *deleteBtn;      // +0x94 "deleteBtn"
    QWidget *copyBtn;        // +0x98 "copyBtn"
    QWidget *selectAllBtn;   // +0x9c "selectAllBtn"
    QWidget *widget_2;       // +0xa0 "widget_2"
    QWidget *local;          // +0xa4 "local"
    QWidget *usb;            // +0xa8 "usb"
};
typedef char UiShowFileListO2_widget_at_0x00[__builtin_offsetof(Ui_ShowFileList, widget) == 0x00 ? 1 : -1];
typedef char UiShowFileListO2_back_at_0x18[__builtin_offsetof(Ui_ShowFileList, back) == 0x18 ? 1 : -1];
typedef char UiShowFileListO2_usb_at_0xa8[__builtin_offsetof(Ui_ShowFileList, usb) == 0xa8 ? 1 : -1];
typedef char UiShowFileListO2_size_0xac[(sizeof(Ui_ShowFileList) == 0xac) ? 1 : -1];

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    // _ZN12ShowFileList16staticMetaObjectE @0x3d4cc8 (16B .rodata
    // sec15); _ZTV12ShowFileList @0x3d5260 (264B) slots 0-4 moc/D1/D0.
    static const QMetaObject staticMetaObject;
    // Unified with ff_batch7_app.cpp / ff_batch11_print_wifi.cpp
    // (offsets unchanged). Head slots m_queue@+0x20, m_fromWhere@+0x2c,
    // m_bSubDir@+0x32, m_curPath@+0x38 and tail m_clickBtns/m_bgFrames/
    // m_checkBox/m_sortType/m_diskPath/m_bSelectMode named per the
    // canonical print_wifi layout (slot_click_btn @0x67988,
    // on_selectCancel @0x68420); no body in this TU touches them
    // except m_selectedList/m_bPreBuildCopy/ui below, so codegen
    // is unchanged.
    uint8_t pad0[0x10];
    QList<QString> m_selectedList; // +0x14
    // Canonical ShowFileList.h (ctor @0x6e24c): QListData shared_null
    // @0x6a17fc stored +0x18 (@0x6e28c) and +0x1c (@0x6e2a0);
    // ctor cleanup calls QList<QPair<QString,QString>>D1 on +0x18
    // (@0x6e64c) and QList<QString>D1 on +0x1c (@0x6e640). Stub
    // QList<T> above supplies both 4B slots; untouched here, so
    // codegen is unchanged.
    QList<QPair<QString, QString> > m_pairList; // +0x18 (4B stub)
    QList<QString> m_strList1c;            // +0x1c (4B stub)
    std::vector<ffsdk::FileInfo> m_queue; // +0x20 (12B, canonical)
    ShowFilesFromWhere m_fromWhere; // +0x2c (canonical ShowFileList.h enum; initLocalFileWidget stores SHOW_FILES_LOCAL=1)
    uint8_t pad30[2];              // +0x30..+0x31
    bool m_bSubDir;                // +0x32
    bool m_bPreBuildCopy;          // +0x33
    uint8_t pad34[4];              // +0x34..+0x37
    QString m_curPath;             // +0x38 (4B stub, as in ff_batch7_app.cpp)
    bool m_flag3c;                 // +0x3c (strb 0 @0x6e3e0; was pad3c)
    bool m_flag3d;                 // +0x3d (strb 0 @0x6e3a6)
    uint8_t pad3e[2];              // +0x3e..+0x3f
    Ui_ShowFileList *ui; // +0x40
    QPushButton *m_clickBtns[6];   // +0x44 (print_wifi canonical)
    QWidget *m_bgFrames[6];        // +0x5c
    QCheckBox *m_checkBox[6];      // +0x74
    // Canonical ShowFileList.h: six Ui widget pointers +0x8c..+0xa0
    // (ctor @0x6e420-@0x6e440); vector<FileInfo> queues +0xa4/+0xb0
    // (cleanup @0x6e678/@0x6e670). Same span as pad8c, untouched here.
    QWidget *m_wdg8c[6];           // +0x8c
    std::vector<ffsdk::FileInfo> m_queueA; // +0xa4 (12B)
    std::vector<ffsdk::FileInfo> m_queueB; // +0xb0 (12B, -> +0xbc)
    int m_sortType;                // +0xbc
    QString m_diskPath;            // +0xc0 (4B stub)
    uint8_t padc4[0xd8 - 0xc4];    // +0xc4..+0xd7
    bool m_bSelectMode;            // +0xd8
    bool m_flagd9;                 // +0xd9 (strb 0 @0x6e3b6)
    uint8_t padd_a[2];             // +0xda (sizeof = 0xdc)

    void on_deleteBtn_clicked();
    void on_copyBtn_clicked();
    void preBuildRemove(QString file);
    void preBuildCopy(QString file);
    void initLocalFileWidget();
    void initUsbFileWidget();
    void on_local_clicked();
    void on_usb_clicked();
};

// --- ShowFileList bodies (showFileList.cpp, 0x0006a2fc..0x0006fbd4) ---
// ADDRESS: FIRMWAREEXE 0x0006a2fc
// SYMBOL: _ZN12ShowFileList12preBuildCopyE7QString
// Same three .rodata disconnect pairs as preBuildRemove (@0x3a0090/0x3a00b4
// etc.); order in binary: sig_print, sig_copy, sig_remove.
void ShowFileList::preBuildCopy(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_print(QString,bool,int)", this, "1preBuildPrint(QString,bool,int)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1preBuildCopy(QString)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1preBuildRemove(QString)");
    m_bPreBuildCopy = true;
    m_selectedList.clear();
    m_selectedList.append(file);
    on_copyBtn_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0006fbd4
// SYMBOL: _ZN12ShowFileList14preBuildRemoveE7QString
// .rodata disconnect strings @0x3a0090/0x3a00b4, 0x3a00d4/0x3a00ec,
// 0x3a0100/0x3a011c (sender arg r3, receiver-member arg r1 per disasm).
void ShowFileList::preBuildRemove(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_print(QString,bool,int)", this, "1preBuildPrint(QString,bool,int)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1preBuildCopy(QString)");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1preBuildRemove(QString)");
    m_selectedList.clear();
    m_selectedList.append(file);
    on_deleteBtn_clicked();
}

// --- Settings body (settings.cpp, 0x000755ec; outlier, keep separate) ---
// ADDRESS: FIRMWAREEXE 0x000755ec
// SYMBOL: _ZN8Settings16updateCameraPageEb
void Settings::updateCameraPage(bool hasCamera)
{
    if (hasCamera) {
        ui->hideCamera->setVisible(false);
        getConfigFile()->configFile()->setCameraStatus(false);
        getConfigFile()->configFile()->setCameraVideoStatus(false);
    } else {
        ui->hideCamera->setVisible(true);
        MainWindow::instMainWindow->closeCamera();
        // Binary @0x75618/0x75626: movs r1,#0 before both calls (hasCamera
        // is 0 in this branch; r4-relative form would not match).
        getConfigFile()->configFile()->setCameraStatus(hasCamera);
        getConfigFile()->configFile()->setCameraVideoStatus(hasCamera);
        if (m_cameraWidgetInited) {
            ui->tabWidget->setCurrentIndex(0);
            update();
        }
    }
}
