#include <stdint.h>

// Settings TU (settings.cpp + moc_settings.cpp consolidated): body slots
// at 0x00075xxx-0x0007bxxx followed by moc-generated meta-object methods
// (metaObject/signals/qt_metacall) at 0x00267xxx-0x00268150, in .symtab
// VA order. Both groups share the -O2 Qt flags recorded in
// rebrew-functions.toml, so they stay in this one class-owned TU.
// Remaining Settings slots live in sibling batch TUs (ff_batch8/ff_batch9/
// ff_batch11) outside this consolidation; do not merge -O0 SDK TUs here.
//
// Qt 4.8.6 QMetaObject is 16B: Settings::staticMetaObject
// (_ZN8Settings16staticMetaObjectE, .rodata 0x3d5370, size 16) =
// {superdata=_ZN7QDialog16staticMetaObjectE (0x6a14c8),
//  stringdata=_ZL27qt_meta_stringdata_Settings (0x3d5380, 1550B),
//  data=_ZL21qt_meta_data_Settings (0x3d5990, 1380B: revision 6,
//    66 methods, signalCount 8),
//  extradata=_ZN8Settings25staticMetaObjectExtraDataE (0x3d6018, 8B)}.
// Peer bases: PolarConfig/WaitMovieDialog are QDialog per
// _ZTI11PolarConfig/_ZTI15WaitMovieDialog (ff_batch9_qwidget_thunks.cpp,
// ff_batch11_moreinfo.cpp wait-movie note). FlashConfig stays QWidget:
// ff_batch9_qwidget_thunks.cpp lists it QWidget, conflicting with
// ff_batch9_moc03.cpp's QDialog qt_metacall stub; binary absent in this
// worktree, so no guess (empty stubs: sizeof unchanged either way).
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    enum Call {
        InvokeMetaMethod = 0
    };

    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QObjectData {
public:
    void *vptr;
    QObject *parent;
    uint8_t pad[0x10];
    QMetaObject *metaObject; // +0x18
};

class QObject {
public:
    virtual ~QObject();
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
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)
    QObjectData *d_ptr; // +0x04
};

class QWidget : public QObject {
public:
    bool close();
    void update();
    void setEnabled(bool enable);
    inline void show() { setVisible(true); }
};

class QDialog : public QWidget {
public:
    void *qt_metacast(const char *_clname);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QTimer {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

class QString {
public:
    void *d;
    QString(const QString &other);
    ~QString();
};

class FlashConfig : public QWidget {
public:
    uint8_t pad[0x18]; // sizeof(FlashConfig) == 32 (0x20)
    FlashConfig(QWidget *parent);
    static FlashConfig *instFlashConfig; // _ZN11FlashConfig15instFlashConfigE
};

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog
public:
    uint8_t pad[0x20]; // sizeof(PolarConfig) == 40 (0x28)
    PolarConfig(QWidget *parent);
    static PolarConfig *instPolarConfig; // _ZN11PolarConfig15instPolarConfigE
};

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog
public:
    static WaitMovieDialog *instWaitMovieDialog; // _ZN15WaitMovieDialog19instWaitMovieDialogE
};

class Config {
public:
    bool getFlashCloudStatus();
    bool getPrinterOsStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class SerialObject {
public:
    void setCanPoweroff(bool can);
};

class MainWindow {
public:
    void setPrinterStatus(bool busy, bool status);
    static MainWindow *instMainWindow; // _ZN10MainWindow14instMainWindowE
};

struct Ui_Settings {
    QWidget *tabWidget;    // +0x00
    uint8_t pad0[0x90];
    QWidget *cloudPage;    // +0x94
};

class Settings : public QDialog {
public:
    uint8_t pad0[0x0c];
    SerialObject *m_serial; // +0x14
    Ui_Settings *ui;        // +0x18
    uint8_t pad1[0x1d4];
    bool m_cloudFlag;       // +0x1f0

    static const QMetaObject staticMetaObject;

    void showNetworkWifi();
    void showNetworkNone();
    void on_btnApp_clicked();
    void showFlashCloud();
    void showPrinterOsCloud();
    void on_btnFlashCloud_clicked();
    void on_btnPrinterOs_clicked();
    __attribute__((noinline)) void initSettingCloudWidget();
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void goHomeFinished();
    void on_tabWidget_currentChanged(int index);
    void closeWaitDialog();
    void on_camera_clicked();
    void on_cameraSwitch_clicked();
    void on_video_clicked();
    void on_videoSwitch_clicked();
    void setCalibratonButtonEnable(bool enable, bool status);
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void on_btnBoxPid_clicked();
    void on_boxPid_clicked();
    void on_btnBoxVitration_clicked();
    void on_boxVitration_clicked();
    void on_btnBoxLevel_clicked();
    void on_boxLevel_clicked();
    void initSettingMaualWidget();
    void initSettingNetworkWidget();
    void doRecommendX();
    void doRecommendY();

    const QMetaObject *metaObject() const;
    // Signals 0..7 in qt_meta_data_Settings (flags=5), in order:
    // sig_homeFinished, sig_doAutoCalibrationMesh, setMainWindowButtonEnable,
    // sig_recommendX/Y, sig_shapeComplete, sig_PidComplete, sig_saveCfg.
    // Bodies below pass the same index to QMetaObject::activate.
    __attribute__((noinline)) void sig_homeFinished();
    void sig_doAutoCalibrationMesh(QString _t1);
    __attribute__((noinline)) void setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_PidComplete();
    void sig_saveCfg();
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x000756c8
void Settings::initSettingMaualWidget()
{
    m_cloudFlag = false;
}

// ADDRESS: FIRMWAREEXE 0x000756d0
void Settings::initSettingNetworkWidget()
{
    m_cloudFlag = false;
}

// ADDRESS: FIRMWAREEXE 0x00075f84
void Settings::showNetworkNone()
{
    showNetworkWifi();
}

// ADDRESS: FIRMWAREEXE 0x00076144
void Settings::on_btnApp_clicked()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00076170
void Settings::showFlashCloud()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (!FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig = new FlashConfig(ui->cloudPage);
        FlashConfig::instFlashConfig->show();
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007634c
void Settings::showPrinterOsCloud()
{
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
    if (!PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig = new PolarConfig(ui->cloudPage);
        PolarConfig::instPolarConfig->show();
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00076528
void Settings::initSettingCloudWidget()
{
    m_cloudFlag = false;
    bool flash = getConfigFile()->configFile()->getFlashCloudStatus();
    bool polar = getConfigFile()->configFile()->getPrinterOsStatus();
    if (flash) {
        on_btnFlashCloud_clicked();
    } else if (polar) {
        on_btnPrinterOs_clicked();
    }
}

// ADDRESS: FIRMWAREEXE 0x00076998
void Settings::goHomeFinished()
{
    sig_homeFinished();
}

// ADDRESS: FIRMWAREEXE 0x00078f3c
void Settings::closeWaitDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00079034
void Settings::on_cameraSwitch_clicked()
{
    on_camera_clicked();
}

// ADDRESS: FIRMWAREEXE 0x000792fc
void Settings::on_videoSwitch_clicked()
{
    on_video_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007b248
void Settings::on_zAutoAgain_clicked()
{
    setCalibratonButtonEnable(false, true);
    QTimer::singleShot(10, this, "1on_start_clicked()");
}

// ADDRESS: FIRMWAREEXE 0x0007b608
void Settings::doRecommendX()
{
}

// ADDRESS: FIRMWAREEXE 0x0007b60c
void Settings::doRecommendY()
{
}

// ADDRESS: FIRMWAREEXE 0x0007bd9c
void Settings::on_boxPid_clicked()
{
    on_btnBoxPid_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007bda0
void Settings::on_boxVitration_clicked()
{
    on_btnBoxVitration_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007bda4
void Settings::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00267cdc
const QMetaObject *Settings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x00267cf0
void Settings::sig_homeFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00267d00
void Settings::sig_doAutoCalibrationMesh(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00267d20
void Settings::setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6)
{
    void *_a[] = {
        0,
        const_cast<void*>(reinterpret_cast<const void*>(&_t1)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t2)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t3)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t4)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t5)),
        const_cast<void*>(reinterpret_cast<const void*>(&_t6))
    };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x002680d4
void Settings::sig_recommendX()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x002680e4
void Settings::sig_recommendY()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x002680f4
void Settings::sig_shapeComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268104
void Settings::sig_PidComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268114
void Settings::sig_saveCfg()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268150
int Settings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 66)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 66;
    }
    return _id;
}
