#include <stdint.h>
#include <stddef.h>
#include <string>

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
    void closeCamera();
};

extern MainWindow *g_mainWindow;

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
        g_mainWindow->closeCamera();
        getConfigFile()->configFile()->setCameraStatus(false);
        getConfigFile()->configFile()->setCameraVideoStatus(false);
        if (m_cameraTabActive) {
            ui->tabWidget->setCurrentIndex(0);
            update();
        }
    }
}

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
    QList<QString> m_selectedFiles; // +0x14
    uint8_t pad18[0x1b];
    bool m_copyFlag;                // +0x33

    void on_deleteBtn_clicked();
    void on_copyBtn_clicked();
    void preBuildRemove(QString file);
    void preBuildCopy(QString file);
};

// ADDRESS: FIRMWAREEXE 0x0006fbd4
// SYMBOL: _ZN12ShowFileList14preBuildRemoveE7QString
void ShowFileList::preBuildRemove(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1slot1()");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1slot2()");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_endUncompress()", this, "1slot3()");
    m_selectedFiles.clear();
    m_selectedFiles.append(file);
    on_deleteBtn_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0006a2fc
// SYMBOL: _ZN12ShowFileList12preBuildCopyE7QString
void ShowFileList::preBuildCopy(QString file)
{
    QObject::disconnect(PreBuild::instPreBuild, "2sig_remove(QString)", this, "1slot1()");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_copy(QString)", this, "1slot2()");
    QObject::disconnect(PreBuild::instPreBuild, "2sig_endUncompress()", this, "1slot3()");
    m_copyFlag = true;
    m_selectedFiles.clear();
    m_selectedFiles.append(file);
    on_copyBtn_clicked();
}
