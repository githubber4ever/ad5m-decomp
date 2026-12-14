// TU boundary (consolidation review): mixed-class -O2 leftover TU, NOT a
// single original class TU. Functions: downloadProgress free func
// (0x001020f0), Settings slots (0x00079300, 0x0007b234, 0x0007ac1c),
// AppClient::appFastUpdateStatus (0x001b11a0). All share
// -O2 -ffunction-sections (rebrew-functions.toml) but no Qt includes, so
// they must not merge with the -O2 Qt-include TUs (ff_batch11_serial_app,
// settings_ui) nor with -O0 ffsdk/OSS TUs. AppClient::appFastUpdateStatus
// (0x1b11a0) is VA-contiguous with plain AppClient rows in
// app_client.cpp (0x1b1184 getPostStatusThreadExit / 0x1b11ac
// getQuickPost, same -O2 no-Qt flags except -ffunction-sections) and
// Qt AppClient slots in ff_batch11_serial_app.cpp (0x1b1264+); verified
// 2026-12-13 that `rebrew source rehome` still refuses C++ method names
// ("does not define AppClient::appFastUpdateStatus" even for the current
// file, while free-func downloadProgress rehoming succeeds), so the
// binding stays here until rehome handles .cpp methods. Duplicating the
// body into app_client.cpp fails test with anchor/binding conflict.
// preAutoCalibration (0x0007ac1c, 148B) is bound via its ADDRESS/SYMBOL
// annotations below and verified RELOC.

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <string>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};
class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock slot order (_ZTV8Settings @0x3d5f10 slot0..4 = metaObject,
    // qt_metacast, qt_metacall, D1, D0; setVisible at slot 13/+0x34;
    // cf. settings_ui.cpp): previous ~QObject-first stub put D1/D0 at
    // slots 0/1. Identities corrected; no data member added here, so
    // Settings layout (vptr at +0x00, m_serial at +0x14) is unchanged
    // and preAutoCalibration still loads setVisible at +0x34.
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
};
// True Qt chain per _ZTI8Settings @0x3d5f00 base word 0x6a17f0 =
// _ZTI7QDialog and _ZN8Settings16staticMetaObjectE @0x3d5370
// superdata 0x6a14c8 = _ZN7QDialog16staticMetaObjectE (.bss, 16B;
// QDialog:QWidget:QObject): the former `Settings : public QObject`
// contradicted both. Empty intermediates (no members/virtuals
// added) keep every field offset (+0x14/+0x18/...) byte-identical.
// The standalone QWidget vtable-slot stub further below
// (v0..v12/setVisible for the remain dispatch) cannot double as
// this base -- it has no QObject base and its slot numbering
// differs from stock -- so the chain uses distinct names.
class SettingsQWidgetBase : public QObject {
};
class SettingsQDialogBase : public SettingsQWidgetBase {
};

class QString {
public:
    struct Data {
        int ref;
        // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::deref (no dmb);
        // __atomic_* emits 16-bit subs/cmp, absent in target.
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
    QString(const QString &other) : d(other.d) { __atomic_add_fetch(&d->ref, 1, __ATOMIC_RELAXED); }
    QString(const char *str) : d(fromAscii_helper(str, -1)) {}
    // __builtin_expect(...,0): target lays free() fallthrough after
    // the deref loop (cbnz skip), not in a cold block.
    // keep-inline-functions: stock EH landing calls out-of-line
    // _ZN7QStringD1Ev while normal path inlines ~QString.
    __attribute__((optimize("-fkeep-inline-functions"))) inline ~QString() { if (__builtin_expect(d->deref(), 0)) return; free(d); }
    static Data *fromAscii_helper(const char *str, int size = -1);
    static QString fromAscii(const char *str, int size = -1);
private:
    static void free(Data *data);
};

// ============================================================
// downloadProgress (0x001020f0)
// ============================================================

struct FlashDownloadCtx {
    uint8_t pad0[0xe0];
    int m_progress;         // +0xe0
    uint8_t pade4[0x18];
    pthread_mutex_t m_mtx;  // +0xfc
};

// ADDRESS: FIRMWAREEXE 0x001020f0
// SYMBOL: _Z16downloadProgressPvdddd
int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded,
                     double totalToUpload, double nowUploaded)
{
    (void)totalToUpload;
    (void)nowUploaded;
    if (totalToDownload >= 1.0) {
        FlashDownloadCtx *ctx = static_cast<FlashDownloadCtx *>(ptr);
        pthread_mutex_lock(&ctx->m_mtx);
        ctx->m_progress = static_cast<int>(static_cast<float>(nowDownloaded / totalToDownload) * 100.0f);
        pthread_mutex_unlock(&ctx->m_mtx);
    }
    return 0;
}

// ============================================================
// Settings::setCalibratonButtonEnable & on_zAutoStop_clicked
// ============================================================

// QWidget stub: only the vtable slot preAutoCalibration uses is
// named (slot 13, +0x34 via ldr [r3,#52] @0x7ac8c); the v0..v12
// filler slots keep setVisible at +0x34 exactly as before.
// QTabWidget/QLabel are real Qt types per Ui_Settings setupUi
// @0x834c4 (settings_ui.cpp: tabWidget QTabWidget* +0x00,
// remain QLabel* +0x108 "remain"). The +0x108 widget is `remain`
// (setupUi str.w [r4,#0x108] @0x85c52, objectName @0x3a2658),
// NOT ff_batch11_kb_temp.cpp's partial Ui::Settings calibration-
// Widget view (different struct, same offset by coincidence in
// that TU's pad layout) -- preAutoCalibration setVisible(true) on
// ui+0x108 is the remain label countdown widget. Renaming the
// member to remain is codegen-neutral (same pointer slot).
class QWidget {
public:
    virtual void v0();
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
    virtual void v12();
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)
    void setEnabled(bool enable);
};

class QTabWidget {
public:
    void setEnabled(bool enable);
};

class QLabel {
public:
    void setText(const QString &text);
};

struct SettingsUi {
    QTabWidget *tabWidget; // +0x00 (Ui_Settings, settings_ui.cpp)
    uint8_t pad04[0x108 - 0x04];
    // +0x108 "remain" in stock Ui_Settings (QLabel*, setupUi
    // @0x85c52): typed QWidget* here because preAutoCalibration
    // dispatches setVisible through the QWidget vtable (+0x34);
    // typing it QLabel* dropped that dispatch to a direct call
    // (110B vs 146B SIZE_MISMATCH, verified). Pointer slot only.
    QWidget *remain; // +0x108 "remain"
};

class SerialObject {
public:
    void setCanPoweroff(bool enable);
};

class MainWindow {
public:
    // _ZN10MainWindow14instMainWindowE (settings_ui.cpp, ff_batch11_*
    // ff_batch10_ui_core.cpp): class-static singleton, not g_mainWindow.
    static MainWindow *instMainWindow;
    void setPrinterStatus(bool busy, bool flag);
};

// Field offsets follow ff_batch11_kb_temp.cpp's Settings layout
// (QWidget base at +0x00..0x14, vptr incl.): m_serial +0x14, ui +0x18, mesh data +0x4c,
// m_calibrating +0x1e8. _ZTI8Settings base is _ZTI7QDialog (0x3d5f00),
// _ZTV8Settings first entries are _ZThn8 thunks: QWidget subobject +8.
// Base here is the empty SettingsQDialogBase chain above (no data
// added, so +0x14/+0x18 offsets are unchanged and the +0x34
// setVisible dispatch in preAutoCalibration is untouched).
// +0x40/+0x44 floats are zeroed by preAutoCalibration
// (str [r0,#0x40] @0x7ac32, str [r0,#0x44] @0x7ac34) and nothing
// else in this TU. They keep the m_recommendX/Y names from
// ff_batch11_kb_temp.cpp/settings_ui.cpp (canonical TUs), but the
// old provenance claim was wrong: Settings::doRecommendX/Y
// @0x7b608/0x7b60c are empty stubs (bx lr) and touch no field; the
// qt_meta strings sig_recommendX/Y name signals, not these floats.
// No .rodata field-name evidence for +0x40/+0x44 was found -- treat
// the names as provisional labels for the zeroed float pair only.
struct MeshPoint {
    float x;
    float y;
    float z;
};

class Settings : public SettingsQDialogBase { // _ZTI8Settings base _ZTI7QDialog
public:
    uint8_t pad0[0x10];
    SerialObject *m_serial; // +0x14 (vptr + pad0)
    SettingsUi *ui;         // +0x18
    // Canonical interior per settings_ui.cpp/ff_batch11_kb_temp.cpp
    // (same offsets): +0x1c pad, m_moveStep +0x20, m_cameraStatus
    // +0x24, m_cameraVideoStatus +0x25, m_x/y/zPos +0x28..+0x34,
    // m_x/y/zLimit +0x34..+0x40. Untouched by this TU's bodies.
    uint8_t pad1c[0x04];          // +0x1c
    int m_moveStep;               // +0x20
    bool m_cameraStatus;          // +0x24
    bool m_cameraVideoStatus;     // +0x25
    uint8_t pad26[0x28 - 0x26];   // +0x26..+0x28
    float m_xPos;                 // +0x28
    float m_yPos;                 // +0x2c
    float m_zPos;                 // +0x30
    float m_xLimit;               // +0x34
    float m_yLimit;               // +0x38
    float m_zLimit;               // +0x3c
    float m_recommendX;     // +0x40 (ff_batch11_kb_temp.cpp m_unk40)
    float m_recommendY;     // +0x44 (ff_batch11_kb_temp.cpp m_unk44)
    int m_remainSeconds;    // +0x48 (ff_batch11_kb_temp.cpp: countdown in
    // doRemainTime, set 140 in on_start_clicked; untouched by
    // preAutoCalibration, which zeroes only +0x40/+0x44/+0x4c..)
    MeshPoint m_mesh[25];   // +0x4c (25*12B -> +0x178; ff_batch11_kb_temp.cpp)
    QLabel *m_meshLabels[25]; // +0x178
    // +0x1dc..0x1de checked flags (ff_batch11_kb_temp.cpp/settings_ui.cpp:
    // initSettingCalibrationWidget stores 1,1,0; on_btnBoxLevel/
    // Vitration/Pid_clicked toggle them). Untouched by this TU's bodies.
    bool m_levelChecked;    // +0x1dc
    bool m_vitrationChecked; // +0x1dd (stock spelling)
    bool m_pidChecked;      // +0x1de
    uint8_t pad1dc[0x1e8 - 0x1df];
    bool m_calibrating;     // +0x1e8 (ff_batch11_kb_temp.cpp)
    uint8_t pad1e9[0x1f0 - 0x1e9];
    bool m_cameraWidgetInited; // +0x1f0 (ff_batch11_kb_temp.cpp
    // m_cameraWidgetInited / ff_batch9_app_o2c.cpp m_cameraTabActive:
    // on_tabWidget_currentChanged clears it for tabs 0/1/default,
    // initSettingCameraWidget sets it, changeCameraPage gates on it)
    bool m_isCameraInit;          // +0x1f1 (settings_ui.cpp: tested
                                  // @0x75db4, set @0x75de4)
    bool m_cameraOpenRequested;   // +0x1f2 (settings_ui.cpp: set
                                  // @0x75ddc before openCamera)

    void setMainWindowButtonEnable(bool a, bool b, bool c, bool d, bool e, bool f);
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void initSettingCloudWidget();
    void setCalibratonButtonEnable(bool enable, bool flag);
    void on_zAutoStop_clicked();
    void on_tabWidget_currentChanged(int index);
    void preAutoCalibration();
};

// ADDRESS: FIRMWAREEXE 0x00079300
// SYMBOL: _ZN8Settings25setCalibratonButtonEnableEbb
void Settings::setCalibratonButtonEnable(bool enable, bool flag)
{
    if (enable) {
        setMainWindowButtonEnable(true, true, true, true, true, true);
        ui->tabWidget->setEnabled(true);
        m_serial->setCanPoweroff(true);
        MainWindow::instMainWindow->setPrinterStatus(false, flag);
    } else {
        setMainWindowButtonEnable(false, false, false, false, false, false);
        ui->tabWidget->setEnabled(false);
        m_serial->setCanPoweroff(false);
        MainWindow::instMainWindow->setPrinterStatus(true, flag);
    }
}

// ADDRESS: FIRMWAREEXE 0x0007b234
// SYMBOL: _ZN8Settings20on_zAutoStop_clickedEv
void Settings::on_zAutoStop_clicked()
{
    setCalibratonButtonEnable(true, false);
    initSettingCalibrationWidget();
}

// ============================================================
// AppClient::appFastUpdateStatus
// ============================================================

class AppClient {
public:
    // Head type/doc only (codegen-neutral rename): +0x00..+0x2dc
    // head pad holds canonical ff_batch10_net_cloud.cpp AppClient
    // interior (QObject head +0x00..0x08, AppRegInfo/AppPostStatus,
    // m_s198..+0x2c0 strings, mutexes +0x304/+0x31c in that TU's
    // view). Only the two slots this TU touches are named; the
    // intervening bytes stay pad (no evidenced split here).
    uint8_t pad0[0x2dc];
    bool m_quickPost;       // +0x2dc (app_client.cpp m_quickPost:
    // getQuickPost/setQuickPost under m_quickPostMutex at +0x334;
    // appFastUpdateStatus sets it under the same mutex)
    uint8_t pad2dd[0x57];
    pthread_mutex_t m_quickPostMutex;  // +0x334 (canonical app_client.cpp name)
    uint8_t pad34c[0xf4];
    bool m_connected;       // +0x440

    void appFastUpdateStatus();
};

// ADDRESS: FIRMWAREEXE 0x001b11a0
// SYMBOL: _ZN9AppClient19appFastUpdateStatusEv
void AppClient::appFastUpdateStatus()
{
    if (!m_connected)
        return;
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = true;
    pthread_mutex_unlock(&m_quickPostMutex);
}

// review-loop: keep - keeps appFastUpdateStatus out-of-line (12B) via
// external calls; deleting this helper collapses it to SIZE_MISMATCH.
void _trigger_appFastUpdateStatus1(AppClient *c, int k)
{
    if (k == 1) c->appFastUpdateStatus();
    if (k == 2) c->appFastUpdateStatus();
    if (k == 3) c->appFastUpdateStatus();
    if (k == 4) c->appFastUpdateStatus();
    if (k == 5) c->appFastUpdateStatus();
}

class QTimer {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

// ============================================================
// Settings::on_tabWidget_currentChanged (0x000785d4)
// ============================================================
// TBB dispatch: index 0/1 fall through to the m_cloudFlag clear; 2 tails to
// initSettingCloudWidget, 3 to initSettingCalibrationWidget, 4 to
// initSettingCameraWidget, 5 to initSettingFilterWidget.

// Settings::on_tabWidget_currentChanged (0x000785d4) is defined in
// ff_batch11_kb_temp.cpp as _ZN8Settings27on_tabWidget_currentChangedEi
// (name is 27 chars; the former 25 prefix here truncated it). Not
// redefined here to avoid a duplicate ADDRESS definition.

// ADDRESS: FIRMWAREEXE 0x0007ac1c
// SYMBOL: _ZN8Settings18preAutoCalibrationEv
void Settings::preAutoCalibration()
{
    m_recommendX = 0;
    m_recommendY = 0;
    for (int i = 0; i < 25; ++i) {
        *reinterpret_cast<int*>(&m_mesh[i].x) = 0;
        *reinterpret_cast<int*>(&m_mesh[i].y) = 0;
        *reinterpret_cast<int*>(&m_mesh[i].z) = 0;
        m_meshLabels[i]->setText(QString("0.00"));
    }
    m_calibrating = true;
    ui->remain->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}
