#include <stdint.h>
#include <stddef.h>
#include <string>

// -O2 TU: ShowFileList::preBuildCopy @0x0006a2fc, ShowFileList::preBuildRemove
// @0x0006fbd4, Settings::updateCameraPage @0x000755ec (VA-ordered below).
// Class-owned homes (settings_ui.cpp / ff_batch11_print_wifi.cpp) are outside
// this TU; definitions stay here per stored rebrew bindings at -O2.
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

class QTabWidget : public QWidget {
public:
    void setCurrentIndex(int index);
};

struct SettingsUi {
    QTabWidget *tabWidget;  // +0x00
    uint8_t pad4[0x1f0];
    QWidget *noCameraLabel; // +0x1f4
};

class MainWindow {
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

class Settings : public QWidget {
public:
    uint8_t pad0[0x14];
    SettingsUi *ui;         // +0x18
    uint8_t pad1c[0x1d4];
    bool m_cameraTabActive; // +0x1f0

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

class PreBuild : public QObject {
public:
    static PreBuild *instPreBuild; // _ZN8PreBuild12instPreBuildE, see ff_batch11_print_wifi.cpp
};

class ShowFileList : public QWidget {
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
        ui->noCameraLabel->setVisible(false);
        getConfigFile()->configFile()->setCameraStatus(false);
        getConfigFile()->configFile()->setCameraVideoStatus(false);
    } else {
        ui->noCameraLabel->setVisible(true);
        MainWindow::instMainWindow->closeCamera();
        // Binary @0x75618/0x75626: movs r1,#0 before both calls (hasCamera
        // is 0 in this branch; r4-relative form would not match).
        getConfigFile()->configFile()->setCameraStatus(hasCamera);
        getConfigFile()->configFile()->setCameraVideoStatus(hasCamera);
        if (m_cameraTabActive) {
            ui->tabWidget->setCurrentIndex(0);
            update();
        }
    }
}
