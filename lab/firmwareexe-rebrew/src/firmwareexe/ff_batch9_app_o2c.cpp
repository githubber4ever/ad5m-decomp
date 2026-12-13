#include <stdint.h>
#include <stddef.h>
#include <string>

// TU boundary (consolidation review): -O2 leftover TU, 3 fns / 2 classes
// (ShowFileList::preBuildCopy @0x0006a2fc, ShowFileList::preBuildRemove
// @0x0006fbd4, Settings::updateCameraPage @0x000755ec, VA-ordered below).
// Class-owned homes (settings_ui.cpp / ff_batch11_print_wifi.cpp) are outside
// this TU; definitions stay here per stored rebrew bindings at -O2.
// Consolidating them into the class-owned homes needs a rebrew rebind
// with binary+toolchain (rebrew source rehome) reconciling the per-TU
// Settings/ShowFileList stub layouts -- not a plain file move.
// ============================================================
// Settings::updateCameraPage
// ============================================================

class QObject {
public:
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QWidget : public QObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void setVisible(bool visible); // +0x34
    void update();
};

class QDialog : public QWidget {
};

class QTabWidget : public QWidget {
public:
    void setCurrentIndex(int index); // _ZN10QTabWidget15setCurrentIndexEi
};

// Ui::Settings (Ui_Settings::setupUi @0x834c4): +0x00 "tabWidget"
// @0x3a0d44 stored [r4]; +0x1f4 "hideCamera" @0x3a2d8c stored
// [r4,#0x1f4] @0x8a5d8. Canonical map: ff_batch11_kb_temp.cpp Ui::Settings
// (+0x64 tabNetwork in ff_batch8_settings_ui.cpp is aliases/same widget).
struct SettingsUi {
    QTabWidget *tabWidget; // +0x00
    uint8_t pad4[0x1f0];
    QWidget *hideCamera; // +0x1f4
};

class QMainWindow : public QWidget {
};

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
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

extern GetConfigFile *getConfigFile();

class Settings : public QDialog { // _ZTI8Settings base _ZTI7QDialog
public:
    uint8_t pad0[0x14];
    SettingsUi *ui;         // +0x18
    uint8_t pad1c[0x1d4];
    bool m_cameraWidgetInited; // +0x1f0 (ff_batch11_kb_temp.cpp canonical name)

    void updateCameraPage(bool hasCamera);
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

template <typename T>
class QList {
public:
    void *d;
    void clear();
    void append(const T &t);
};

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog (moc_metacall.cpp QDialog::qt_metacall, _id<15)
public:
    static PreBuild *instPreBuild; // _ZN8PreBuild12instPreBuildE, see ff_batch11_print_wifi.cpp
};

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    uint8_t pad0[0x10];
    QList<QString> m_selectedList; // +0x14
    uint8_t pad18[0x1b];
    bool m_bPreBuildCopy;           // +0x33

    void on_deleteBtn_clicked();
    void on_copyBtn_clicked();
    void preBuildRemove(QString file);
    void preBuildCopy(QString file);
};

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
