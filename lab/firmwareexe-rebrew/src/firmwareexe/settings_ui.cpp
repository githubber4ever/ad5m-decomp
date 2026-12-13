#include <stdint.h>
#include <memory>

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
    static class QString tr(const char *s, const char *c);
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

class QString;
class QIcon;

class QWidget : public QObject {
public:
    bool close();
    void update();
    void setEnabled(bool enable);
    void setStyleSheet(const QString &styleSheet);
    inline void show() { setVisible(true); }
};

class QLabel : public QWidget {
public:
    void setText(const QString &text);
};

class QAbstractButton : public QWidget {
public:
    void setIcon(const QIcon &icon);
    void setText(const QString &text);
};

class QPushButton : public QAbstractButton {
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
    struct Data {
        int ref;
        // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::ref/deref (no dmb);
        // __atomic_* emits 16-bit subs/cmp, absent in target.
        inline void ref_atomic() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "add %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            (void)newValue;
        }
        inline bool deref() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "sub %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            return newValue != 0;
        }
    };
    Data *d;
    QString() : d(0) {}
    QString(const QString &other) : d(other.d) { d->ref_atomic(); }
    QString(const char *str) : d(fromAscii_helper(str, -1)) {}
    // __builtin_expect(...,0): target lays free() fallthrough after
    // the deref loop (cbnz skip), not in a cold block.
    ~QString() { if (__builtin_expect(d->deref(), 0)) return; free(d); }
    static Data *fromAscii_helper(const char *str, int size = -1);
    static QString fromAscii(const char *str, int size);
    QString &append(const QString &other);
    QString &operator+=(const QString &other) { return append(other); }
private:
    static void free(Data *data);
};

inline const QString operator+(const QString &s1, const char *s2)
{
    QString t(s1);
    t += QString::fromAscii(s2, -1);
    return t;
}

class QIcon {
public:
    QIcon(const QString &pixmapFileName);
    ~QIcon();
};

inline const QString operator+(const QString &s1, const QString &s2)
{
    QString t(s1);
    t.append(s2);
    return t;
}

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
    bool getInternalFilter();
    bool getExternalFilter();
    bool getCameraVideoStatus();
};

class CameraFacade {
public:
    CameraFacade();
    bool getCameraRunning();
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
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
#if defined(__GXX_EXPERIMENTAL_CXX0X__) || __cplusplus >= 201103L
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
#else
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance = new T();
            }
        }
        return m_instance;
#endif
    }
    static Mutex m_mutex;
#if defined(__GXX_EXPERIMENTAL_CXX0X__) || __cplusplus >= 201103L
    static std::unique_ptr<T> m_instance;
#else
    static T *m_instance;
#endif
};
} // namespace ffsdk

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
    bool isCameraOpBusy();
    void openCamera();
    static MainWindow *instMainWindow; // _ZN10MainWindow14instMainWindowE
};

struct Ui_Settings {
    QWidget *tabWidget;    // +0x00
    uint8_t pad0[0x94 - 0x04];
    QWidget *cloudPage;      // +0x94
    uint8_t pad1[0xb4 - 0x98];
    QWidget *btnStart;       // +0xb4
    uint8_t pad2[0xbc - 0xb8];
    QWidget *btnBoxLevel;    // +0xbc
    uint8_t pad3[0xc8 - 0xc0];
    QPushButton *move_1;     // +0xc8
    QPushButton *move_10;    // +0xcc
    QPushButton *move_50;    // +0xd0
    uint8_t pad4[0xd8 - 0xd4];
    QWidget *btnBoxVitration; // +0xd8
    QPushButton *btnPosition; // +0xdc
    uint8_t pad5[0x174 - 0xe0];
    QWidget *filterWidget;   // +0x174
    uint8_t pad6[0x188 - 0x178];
    QWidget *manualWidget;   // +0x188
    uint8_t pad7[0x1b0 - 0x18c];
    QPushButton *cameraVideo; // +0x1b0
    QPushButton *camera;      // +0x1b4
    uint8_t pad8[0x1c4 - 0x1b8];
    QWidget *widgetCameraVideo;   // +0x1c4
    QWidget *widgetCameraPicture; // +0x1c8
    uint8_t pad9[0x1d8 - 0x1cc];
    QPushButton *internal;   // +0x1d8
    uint8_t pad10[0x1e8 - 0x1dc];
    QPushButton *external;   // +0x1e8
};

class Settings : public QDialog {
public:
    uint8_t pad0[0x0c];
    SerialObject *m_serial; // +0x14
    Ui_Settings *ui;        // +0x18
    uint8_t pad1[0x24 - 0x1c];
    bool m_cameraRunning;   // +0x24
    bool m_cameraVideoStatus; // +0x25
    uint8_t pad1a[0x1dc - 0x26];
    bool calibrationFlag;   // +0x1dc
    bool btnPositionFlag;   // +0x1dd
    bool preAutoCalibration; // +0x1de
    uint8_t pad1b[0x1f0 - 0x1df];
    bool m_cloudFlag;       // +0x1f0
    bool m_isCameraInit;    // +0x1f1
    bool m_cameraOpenRequested; // +0x1f2

    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }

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

static QString ICON_PATH;

// ADDRESS: FIRMWAREEXE 0x000756d8
// SYMBOL: _ZN8Settings28initSettingCalibrationWidgetEv
void Settings::initSettingCalibrationWidget()
{
    m_cloudFlag = false;
    ui->btnStart->setVisible(true);
    ui->btnBoxLevel->setVisible(true);
    ui->btnBoxVitration->setVisible(false);
    ui->filterWidget->setVisible(false);
    ui->manualWidget->setVisible(false);
    ui->move_1->setEnabled(true);
    ui->move_10->setEnabled(true);
    ui->move_50->setEnabled(true);
    ui->move_50->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->move_1->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->move_10->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    calibrationFlag = true;
    btnPositionFlag = true;
    preAutoCalibration = false;
    ui->btnPosition->setText(tr("0.00", ""));
}

// ADDRESS: FIRMWAREEXE 0x0007586c
// SYMBOL: _ZN8Settings23initSettingFilterWidgetEv
void Settings::initSettingFilterWidget()
{
    m_cloudFlag = false;
    if (getConfigFile()->configFile()->getInternalFilter()) {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getExternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

// ADDRESS: FIRMWAREEXE 0x00075b14
// SYMBOL: _ZN8Settings23initSettingCameraWidgetEv
void Settings::initSettingCameraWidget()
{
    m_cloudFlag = true;
    m_cameraRunning = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    if (m_cameraRunning) {
        ui->cameraVideo->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->cameraVideo->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    m_cameraVideoStatus = getConfigFile()->configFile()->getCameraVideoStatus();
    if (m_cameraVideoStatus) {
        ui->camera->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->camera->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    ui->widgetCameraVideo->setVisible(false);
    ui->widgetCameraPicture->setVisible(false);
    if (m_cameraVideoStatus) {
        if (ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning()) {
            return;
        }
        if (m_isCameraInit) {
            return;
        }
        if (MainWindow::instMainWindow->isCameraOpBusy()) {
            return;
        }
        m_cameraRunning = false;
        ui->cameraVideo->setEnabled(true);
        m_cameraOpenRequested = true;
        m_isCameraInit = true;
        MainWindow::instMainWindow->openCamera();
    }
}

// ADDRESS: FIRMWAREEXE 0x000785d4
// SYMBOL: _ZN8Settings27on_tabWidget_currentChangedEi
void Settings::on_tabWidget_currentChanged(int index)
{
    switch (index) {
    case 0:
    case 1:
        m_cloudFlag = false;
        break;
    case 2:
        initSettingCloudWidget();
        break;
    case 3:
        initSettingCalibrationWidget();
        break;
    case 4:
        initSettingCameraWidget();
        break;
    case 5:
        initSettingFilterWidget();
        break;
    default:
        m_cloudFlag = false;
        break;
    }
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
