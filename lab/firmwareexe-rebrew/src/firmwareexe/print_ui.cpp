// TU layout (consolidated Print TU, plain -O2 project default):
// print.cpp block 0x0012f108..0x001479d8 (doPrintStateClear ..
// completeDialogNext, anchored rows in VA order) + moc_print.cpp
// block 0x0026b8c4..0x0026c138 (metaObject/activate stubs +
// qt_metacall, anchored). initPrintStep @0x0012f334 and trim
// @0x00131960 bodies are verbatim copies interleaved at their stock
// VAs but stay unanchored: their toml rows name ff_batch10_ui_core.cpp
// (-O2 -std=gnu++11 -ffunction-sections) and `rebrew source rehome`
// refuses C++ qualified names, so anchoring here without a rebind
// would duplicate-anchor; do not anchor or rename them in this file.
#include <stdint.h>
#include <cctype>
#include <string>

// Real Qt 4.8.6 QString/QMutex when built with the Qt include path
// (ff_batch11_print_wifi.cpp pattern: QMutex single d pointer at
// Print +0x50, QString by value in signals below); minimal stubs
// preserve matches under the plain -O2 rows in rebrew-functions.toml,
// which carry no Qt -I flags. Stub fallback keeps identical layout.
#if defined(__has_include) && __has_include(<QtCore/QMutex>) && __has_include(<QtCore/QString>)
#include <QtCore/QMutex>
#include <QtCore/QString>
#else
#define PRINT_QT_STUBS 1
class QString;
#endif

class QPushButton;
class QToolButton;

struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    enum Call {
        InvokeMetaMethod = 0
    };

    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
    QString tr(const char *s, const char *c) const;
};

class QObjectData {
public:
    void *vptr;
    QObject *parent;
    uint8_t pad[0x10];
    QMetaObject *metaObject; // +0x18
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QMouseEvent;
class QWheelEvent;
class QKeyEvent;
class QFocusEvent;
class QPaintEvent;
class QMoveEvent;
class QResizeEvent;
class QCloseEvent;
class QContextMenuEvent;
class QTabletEvent;
class QActionEvent;
class QDragEnterEvent;
class QDragMoveEvent;
class QDragLeaveEvent;
class QDropEvent;
class QShowEvent;
class QHideEvent;
class QWSEvent;
class QInputMethodEvent;
class QStyle;
class QPalette;
class QFont;
class QSize;
namespace Qt { enum InputMethodQuery { }; }
class QPaintEngine;
class QPaintDevice {
public:
    enum PaintDeviceMetric { };
    virtual ~QPaintDevice();
    virtual int devType() const;
    virtual QPaintEngine *paintEngine() const;
    virtual int metric(PaintDeviceMetric metric) const;
};
class QObject {
public:
    // Stock slot order (_ZTV5Print @0x3ddd38 (264B), _ZTV10NetworkEth):
    // metaObject/qt_metacast/qt_metacall/~QObject D1/D0, then the
    // QObject event slots. In stock Qt 4.8.6 those slots after
    // disconnectNotify are QWidget/QDialog overrides (see QWidget
    // below); the prior spelling declared event..setVisible plus
    // invented w1..w50 on QWidget, so slots 8..58 named
    // _ZN7QWidget11eventFilterE.../_ZN7QWidget3w1Ev...
    // instead of the stock _ZNDialog/QObject/QWidget symbols
    // (verified against _ZTV5Print PLT entries). Names are mangled
    // into the vtable relocs only; no Print member offset moves.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    // QObject event slots (stock slots 7..13 of _ZTV5Print are the
    // QWidget/QDialog/QObject overrides below).
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    QObjectData *d_ptr; // +0x04
};

class QWidget : public QObject, public QPaintDevice {
public:
    // Stock _ZTV5Print slots 7..58 (264B total, secondary QPaintDevice
    // vtable at +8 with _ZThn8_ devType/paintEngine/metric thunks)
    // and _ZTI7QWidget @0x6a1188 (32B __vmi_class_type_info: QObject
    // @+0, QPaintDevice @+8). QWidget size incl. d_ptr pad stays
    // 0x14 (this+0x00 vptr, +0x04 d_ptr, +0x08 QPaintDevice vptr,
    // +0x0c..+0x13 pad) -- the QPaintDevice vptr replaces 4B of the
    // former widget_pad, so Print member offsets are unchanged.
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual int devType() const;
    virtual void setVisible(bool visible);
    virtual const QSize *sizeHint() const;
    virtual const QSize *minimumSizeHint() const;
    virtual int heightForWidth(int) const;
    virtual QPaintEngine *paintEngine() const;
    virtual void mousePressEvent(QMouseEvent *);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mouseDoubleClickEvent(QMouseEvent *);
    virtual void mouseMoveEvent(QMouseEvent *);
    virtual void wheelEvent(QWheelEvent *);
    virtual void keyPressEvent(QKeyEvent *);
    virtual void keyReleaseEvent(QKeyEvent *);
    virtual void focusInEvent(QFocusEvent *);
    virtual void focusOutEvent(QFocusEvent *);
    virtual void enterEvent(QEvent *);
    virtual void leaveEvent(QEvent *);
    virtual void paintEvent(QPaintEvent *);
    virtual void moveEvent(QMoveEvent *);
    virtual void resizeEvent(QResizeEvent *);
    virtual void closeEvent(QCloseEvent *);
    virtual void contextMenuEvent(QContextMenuEvent *);
    virtual void tabletEvent(QTabletEvent *);
    virtual void actionEvent(QActionEvent *);
    virtual void dragEnterEvent(QDragEnterEvent *);
    virtual void dragMoveEvent(QDragMoveEvent *);
    virtual void dragLeaveEvent(QDragLeaveEvent *);
    virtual void dropEvent(QDropEvent *);
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);
    virtual void qwsEvent(QWSEvent *);
    virtual void changeEvent(QEvent *);
    virtual int metric(PaintDeviceMetric metric) const;
    virtual void inputMethodEvent(QInputMethodEvent *);
    virtual Qt::InputMethodQuery inputMethodQuery(Qt::InputMethodQuery) const;
    virtual bool focusNextPrevChild(bool);
    virtual void styleChange(QStyle &);
    virtual void enabledChange(bool);
    virtual void paletteChange(const QPalette &);
    virtual void fontChange(const QFont &);
    virtual void windowActivationChange(bool);
    virtual void languageChange();
    uint8_t widget_pad[0x08]; // +0x0c..+0x13 (QWidget total 0x14)
    bool close();
    void update();
    // initPrintStep (0x12f334, consolidated from ff_batch10_ui_core.cpp)
    // uses the real Qt show()/hide() inline spelling; ff_batch10 spells
    // them on QWidget as setVisible wrappers (vtable +0x34, slot 13).
    inline void show() { setVisible(true); }
    inline void hide() { setVisible(false); }
    void setStyleSheet(const QString &styleSheet);
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual bool eventFilter(QObject *, QEvent *); // _ZN7QDialog11eventFilterE... slot 8
    virtual void setVisible(bool visible); // _ZN7QDialog10setVisibleEb @0x31c1c slot 15
    virtual const QSize *sizeHint() const; // _ZNK7QDialog8sizeHintEv slot 16
    virtual const QSize *minimumSizeHint() const; // _ZNK7QDialog15minimumSizeHintEv slot 17
    virtual void keyPressEvent(QKeyEvent *); // _ZN7QDialog13keyPressEventE... slot 25
    virtual void resizeEvent(QResizeEvent *); // _ZN7QDialog11resizeEventE... slot 33
    virtual void closeEvent(QCloseEvent *); // _ZN7QDialog10closeEventE... slot 34
    virtual void contextMenuEvent(QContextMenuEvent *); // _ZN7QDialog16contextMenuEventE... slot 35
    virtual void showEvent(QShowEvent *); // _ZN7QDialog9showEventE... slot 42
    virtual void done(int); // _ZN7QDialog4doneEi slot 56
    virtual void accept(); // _ZN7QDialog6acceptEv slot 57
    virtual void reject(); // _ZN7QDialog6rejectEv slot 58
};

#ifdef PRINT_QT_STUBS
class QString {
public:
    struct Data;
    Data *d;
    static Data *fromAscii_helper(const char *str, int size = -1);
    inline QString(const char *ch) : d(fromAscii_helper(ch)) {}
    QString(const QString &other);
    ~QString();
};
#endif

class QMovie {
public:
    void setFileName(const QString &fileName);
};

class QLabel : public QWidget {
public:
    QString text() const;
    void setText(const QString &text);
};

class QToolButton : public QWidget {
};

class QTimer {
public:
    void stop();
    static void singleShot(int msec, QObject *receiver, const char *member);
};

#ifdef PRINT_QT_STUBS
class QMutex { public: void *d; };
#endif

struct QListData {
    struct Data {
        int ref;
        int alloc;
        int begin;
        int end;
    };
    Data *d;
    inline int size() const { return d->end - d->begin; }
};

// Canonical element per ff_batch9_struct_dtors.cpp EXCLUDE_OBJECT
// (dtor @0x150340) / ff_batch11_print_wifi.cpp m_exclude; this TU
// only needs the list header (d pointer, 4B) and size().
struct EXCLUDE_OBJECT {
    std::string s_0; // +0x00
    uint8_t pad_4[0x10];
    std::string s_1; // +0x14
};
template <typename T> struct QList : QListData {
    T *begin() const { return reinterpret_cast<T *>(d->begin); }
    T *end() const { return reinterpret_cast<T *>(d->end); }
};

class CancelDialog : public QDialog { // _ZTI12CancelDialog base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN12CancelDialog16instCancelDialogE @0x6a2560, .bss, 4B GLOBAL.
    static CancelDialog *instCancelDialog;
    void setStateClear();
};

class CompletePrintDialog : public QDialog { // _ZTI19CompletePrintDialog base _ZTI7QDialog class (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN19CompletePrintDialog23instCompletePrintDialogE @0x6a24c8, .bss, 4B.
    static CompletePrintDialog *instCompletePrintDialog;
    void setStateClear();
};

class RecoveryProgressDialog : public QDialog { // _ZTI22RecoveryProgressDialog base _ZTI7QDialog (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN22RecoveryProgressDialog26instRecoveryProgressDialogE @0x6a2558, .bss, 4B.
    static RecoveryProgressDialog *instRecoveryProgressDialog;
    void setValue(int val);
};

class ResumeDialog : public QDialog { // _ZTI12ResumeDialog base _ZTI7QDialog class (ff_batch9_qwidget_thunks.cpp)
public:
    // _ZN12ResumeDialog16instResumeDialogE @0x6a2514, .bss, 4B.
    static ResumeDialog *instResumeDialog;
};

class FlashClient {
public:
    void doCmdPause();
    void doCmdResume();
};

class PolarClient {
public:
    void sendPauseStatus();
    void sendResumeStatus();
};

class MainWindow {
public:
    // _ZN10MainWindow14instMainWindowE @0x6a1878, .bss, 4B GLOBAL.
    static MainWindow *instMainWindow;
    uint8_t pad0[0x2d8];
    PolarClient *m_polarClient; // +0x2d8
    uint8_t pad1[0x04];
    FlashClient *m_flashClient; // +0x2e0
};

class SerialObject {
public:
    int getRecoveryPrintSize();
};

enum ExtruderType {
    EXTRUDER_LEFT = 0
};

// Consolidation note: Print::initPrintStep (0x12f334) and Print::trim
// (0x131960) moved here from ff_batch10_ui_core.cpp (same -O2 Print TU:
// VA-interleaved with this file's 0x12f108..0x13432c block; bodies
// verbatim, anchors omitted pending rehome). Their toml rows still name
// ff_batch10_ui_core.cpp -- rehome via `rebrew source rehome` where
// toml is in scope. Print::tr inline added for initPrintStep.
class Config {
public:
    bool getAutoCalibratonEveryPrint();
};

class GetConfigFile {
public:
    // Binary singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT; ff_batch9_config_str.cpp): ctor stores
    // Config* at +0, configFile() loads [this+0]. Empty class was 1B.
    Config *m_cfg; // +0x00
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

// No g_*Dialog or g_mainWindow symbols exist in firmwareExe .symtab; the
// originals load the class-static inst* singletons above via MOVW/MOVT
// (e.g. doPrintStateClear loads 0x6a2560/0x6a24c8, delayPauseStatus
// loads 0x6a1878, homePrintStartSendGcode loads 0x6a2514).

struct Ui_Print {
    uint8_t pad_00[0x98];
    QLabel *before; // +0x98 (Ui_Print::setupUi @0x148ec0 objectName "before", QLabel ctor)
    uint8_t pad_9c[0xc4 - 0x9c];
    QLabel *status; // +0xc4 (setupUi objectName "status", QLabel ctor)
    uint8_t pad_c8[0xd0 - 0xc8];
    // Renamed to setupUi objectNames (uic member names); widget
    // classes from the setupUi allocation ctor at each store
    // (QToolButton/QLabel/QWidget PLT-resolved). Name/type-only:
    // offsets and sizes unchanged, codegen unaffected.
    QToolButton *exclude; // +0xd0 (was btnExclude; setupUi "exclude")
    uint8_t pad_d4[0xe8 - 0xd4];
    QToolButton *step4;     // +0xe8 (was stepIcon_e8; setupUi "step4")
    QLabel *line;           // +0xec (was pad_ec; setupUi "line")
    QLabel *step1_tip;      // +0xf0 (was stepLabel1)
    QLabel *step2_tip;      // +0xf4 (was stepLabel2)
    QLabel *step3_tip;      // +0xf8 (was stepLabel3)
    QLabel *step4_tip;      // +0xfc (was stepLabel4)
    QLabel *line2;          // +0x100 (was pad_100; setupUi "line2")
    QLabel *line3;          // +0x104 (was stepLine_104; setupUi "line3")
    uint8_t pad_108[0x0c];
    QToolButton *led;       // +0x114 (was btnLed; setupUi "led")
    uint8_t pad_118[0x04];
    QLabel *fan;            // +0x11c (was tvocLabel; setupUi "fan")
    uint8_t pad_120[0x140 - 0x120];
    QWidget *widgetTwo;  // +0x140 (setupUi "widgetTwo", QWidget ctor)
    uint8_t pad_144[0x164 - 0x144];
    QLabel *labelLayerTotal;  // +0x164 (was labelLayer; setupUi "labelLayerTotal")
    uint8_t pad_168[0x1b0 - 0x168];
    QToolButton *back;   // +0x1b0 (setupUi "back", QToolButton ctor; was QPushButton)
};

// ff_batch11_print_wifi.cpp PrintSetInfo (included Qt headers there);
// embedded at Print +0x3ec, size 0x38 -> ends +0x424 (m_exclude).
// u0..u10 are the 11 int words +0x04..+0x2c in the canonical spelling
// (ff_batch11_print_wifi.cpp / ff_batch8_settings_ui.cpp); int[11] is
// offset- and alignment-identical to the prior byte pad.
struct PrintSetInfo {
    std::string s_0;    // +0x00
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10; // +0x04..+0x2c
    std::string s_1;    // +0x30
    std::string s_2;    // +0x34
};

class Print : public QDialog {
public:
    uint8_t pad0[0x00]; // QWidget base is 0x14 (vptr+d_ptr+pad); timer at +0x14
    QTimer *m_recoveryTimer;  // +0x14
    uint8_t pad1[0x14];
    Ui_Print *ui;             // +0x2c
    uint8_t pad2[0x20];
    QMutex m_mutex;           // +0x50 (ff_batch11_print_wifi.cpp)
    uint8_t pad3[0x0c];
    SerialObject *m_serial;   // +0x60
    uint8_t pad4[0x01];
    bool m_bPrepared;         // +0x65 (ff_batch11_print_wifi.cpp)
    uint8_t pad5[0x32];
    bool m_autoCalibEveryPrint; // +0x98 (initPrintStep strb/ldrb
                                // [this+0x98] @0x12f350/0x12f39c;
                                // ff_batch10_ui_core.cpp Print)
    bool m_detailShown;       // +0x99
    uint8_t pad6[0x0b];
    bool m_dataReply;         // +0xa5
    // +0xa6/+0xa7/+0xa8: doAutoCalibrationComplete's OR-branch flags
    // (ldrb a6/a8/a7 @0x13432c); doAutoCalibration writes a7 @0x12fb8e
    // and a6 @0x12fc38, ctor zeroes all three. a8's writer is unattested
    // beyond ctor/reader, so it keeps the _a8 suffix; no TU attests a
    // more specific name for a6/a7 either (ff_batch10_ui_core.cpp Print
    // now uses these same names/offsets).
    bool m_autoCalibClose_a6; // +0xa6
    bool m_autoCalibClose_a7; // +0xa7
    bool m_autoCalibClose_a8; // +0xa8
    uint8_t pad7[0x07];
    // checkTvocFan @0x12f140 (ff_batch10_ui_core.cpp Print): +0xb0 movie
    // plays tvoc_green.gif when tvoc>0x1d (+0xb5 clear) and
    // tvoc_orange.gif when tvoc<=0x1d (+0xb4 clear).
    QMovie *m_tvocMovie;       // +0xb0
    bool m_tvocOrangeShown;    // +0xb4 (set on orange path @0x12f2d2)
    bool m_tvocGreenShown;     // +0xb5 (set on green path @0x12f1f8)
    uint8_t pad7b[0x02];
    int m_speed;              // +0xb8
    float m_zOffset;          // +0xbc
    float m_zOffsetBase;      // +0xc0 (mainDoPrintSetControl in
                              // ff_batch11_print_wifi.cpp; was in pad8)
    uint8_t pad8[0x3c];
    int m_progressValue;      // +0x100 (flashforge_ui.cpp Print::getProgressValue)
    uint8_t pad9[0x0c];
    int m_printStatus;        // +0x110
    uint8_t pad10[0x2c8];
    float m_coolFan;          // +0x3dc
    uint8_t pad11[0x01];
    bool m_coolFanFlag;       // +0x3e1
    uint8_t pad12[0x02];
    float m_chamberFan;       // +0x3e4
    bool m_chamberFanFlag;    // +0x3e8
    uint8_t pad13[0x03];
    PrintSetInfo m_printSetInfo; // +0x3ec (ff_batch11_print_wifi.cpp)
    QList<EXCLUDE_OBJECT> m_exclude;  // +0x424 (sizeof QListData == 4B header)

    // Stock SMO _ZN5Print16staticMetaObjectE (16B, superdata
    // _ZN7QDialog16staticMetaObjectE); signal local indices 0..10
    // below (beforeM114..sig_endUncompress, activate calls at
    // 0x26b8d8..0x26b9f8) match qt_meta_data_Print order, and
    // qt_metacall @0x26c138 subtracts 93 total methods -- the
    // declarations after metaObject() are in that qt_meta_data order.
    static const QMetaObject staticMetaObject;
    static Print *instPrint;
    // Canonical Qt moc spelling (ff_batch11_print_wifi.cpp Print /
    // ff_batch10_ui_core.cpp): delegates to staticMetaObject.tr, not
    // bare QString(s); initPrintStep tr() calls must inline identically.
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void initPrintStep();
    std::string trim(const std::string &str);
    void doPrintStateClear(std::string state);
    void checkLevelEachPrint();
    void preparationFinished();
    void on_dataReply_clicked();
    QString getLayerValue();
    void delayPauseStatus();
    void homePrintStartSendGcode();
    void cancelDialogClose();
    void delayResumeStatus();
    void showDetailWidget(bool show);
    void on_detail_clicked();
    void resetSpeed();
    void on_speedDec_clicked();
    void on_speedInc_clicked();
    void doCloseRecoveryProgressDialog();
    void getRecoveryProgress();
    void on_extruderL_clicked();
    void on_extruderAdm_clicked();
    void on_platform_clicked();
    void on_platformAdm_clicked();
    void resetZcheck(bool a, bool b, bool c);
    void doAutoCalibrationComplete();
    void resetZOffset();
    // Stock VA 0x13a4b0 is 8-aligned; pinning entry alignment prevents
    // the trailing .align 3 double pool from emitting a 4B pad in this
    // TU layout (trim above ends at mod-8=4 here).
    void on_zDec_clicked() __attribute__((aligned(8)));
    void on_zInc_clicked();
    void resetChamberFan();
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void resetCoollingFan();
    void on_coolRightFanDec_clicked();
    void on_coolRightFanInc_clicked();
    void continuePrint();
    void completeDialogNext();

    const QMetaObject *metaObject() const;
    void beforeM114(QString _t1);
    void endM114(QString _t1);
    void setM114(QString _t1);
    __attribute__((noinline)) void closeDataWidget();
    void noFilament(ExtruderType _t1);
    void sig_autoCalibrationComplete();
    void printPauseToMain();
    void printBuildToMain();
    void setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6);
    __attribute__((noinline)) void sig_preparationFinished();
    void sig_endUncompress(int _t1);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0012f108
// SYMBOL: _ZN5Print17doPrintStateClearESs
void Print::doPrintStateClear(std::string state)
{
    if (state.compare("setClearPlatform") == 0) {
        if (CancelDialog::instCancelDialog) {
            CancelDialog::instCancelDialog->setStateClear();
        }
        if (CompletePrintDialog::instCompletePrintDialog) {
            CompletePrintDialog::instCompletePrintDialog->setStateClear();
        }
    }
}

// 0x0012f334 Print::initPrintStep (_ZN5Print13initPrintStepEv) bound to ff_batch10_ui_core.cpp in toml;
// definition consolidated here, anchor omitted pending rehome.
void Print::initPrintStep()
{
    m_autoCalibEveryPrint = getConfigFile()->configFile()->getAutoCalibratonEveryPrint();
    ui->step1_tip->setText(tr("Homing"));
    ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    if (m_autoCalibEveryPrint) {
        ui->step2_tip->setText(tr("Calibration"));
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step3_tip->setText(tr("Move to start position"));
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step4_tip->setText(tr("Preheating"));
        ui->step4_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->line3->show();
        ui->step4->show();
        ui->step4_tip->show();
    } else {
        ui->step2_tip->setText(tr("Move to start position"));
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step3_tip->setText(tr("Preheating"));
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->line3->hide();
        ui->step4->hide();
        ui->step4_tip->hide();
    }
}


// ADDRESS: FIRMWAREEXE 0x0012f5b8
// SYMBOL: _ZN5Print19checkLevelEachPrintEv
void Print::checkLevelEachPrint()
{
    QTimer::singleShot(10, this, "1getTemperature()");
    QTimer::singleShot(50, this, "1initWidget()");
}

// ADDRESS: FIRMWAREEXE 0x0012fdac
// SYMBOL: _ZN5Print19preparationFinishedEv
void Print::preparationFinished()
{
    sig_preparationFinished();
}

// ADDRESS: FIRMWAREEXE 0x00130150
// SYMBOL: _ZN5Print20on_dataReply_clickedEv
void Print::on_dataReply_clicked()
{
    m_dataReply = true;
    QTimer::singleShot(10, this, "1preHeatingPrint()");
}

// ADDRESS: FIRMWAREEXE 0x001305b0
// SYMBOL: _ZN5Print13getLayerValueEv
QString Print::getLayerValue()
{
    return ui->labelLayerTotal->text();
}

// ADDRESS: FIRMWAREEXE 0x00130a44
// SYMBOL: _ZN5Print16delayPauseStatusEv
void Print::delayPauseStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdPause();
    MainWindow::instMainWindow->m_polarClient->sendPauseStatus();
}

// ADDRESS: FIRMWAREEXE 0x00130a68
// SYMBOL: _ZN5Print23homePrintStartSendGcodeEv
void Print::homePrintStartSendGcode()
{
    m_printStatus = 2;
    if (ResumeDialog::instResumeDialog) {
        ResumeDialog::instResumeDialog->close();
        ResumeDialog::instResumeDialog = 0;
    }
    if (m_exclude.size() > 1) {
        ui->exclude->setVisible(true);
    } else {
        ui->exclude->setVisible(false);
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x00130b58
// SYMBOL: _ZN5Print17cancelDialogCloseEv
void Print::cancelDialogClose()
{
    close();
}

// ADDRESS: FIRMWAREEXE 0x00130c64
// SYMBOL: _ZN5Print17delayResumeStatusEv
void Print::delayResumeStatus()
{
    MainWindow::instMainWindow->m_flashClient->doCmdResume();
    MainWindow::instMainWindow->m_polarClient->sendResumeStatus();
}

// ADDRESS: FIRMWAREEXE 0x00130c88
// SYMBOL: _ZN5Print17on_detail_clickedEv
void Print::on_detail_clicked()
{
    if (m_detailShown) {
        m_detailShown = false;
        showDetailWidget(false);
    } else {
        m_detailShown = true;
        showDetailWidget(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x00130f90
// SYMBOL: _ZN5Print19on_speedDec_clickedEv
void Print::on_speedDec_clicked()
{
    m_speed -= 10;
    resetSpeed();
}

// ADDRESS: FIRMWAREEXE 0x00130fa0
// SYMBOL: _ZN5Print19on_speedInc_clickedEv
void Print::on_speedInc_clicked()
{
    m_speed += 10;
    resetSpeed();
}

// ADDRESS: FIRMWAREEXE 0x0013140c
// SYMBOL: _ZN5Print29doCloseRecoveryProgressDialogEv
void Print::doCloseRecoveryProgressDialog()
{
    if (m_recoveryTimer) {
        m_recoveryTimer->stop();
    }
    if (RecoveryProgressDialog::instRecoveryProgressDialog) {
        RecoveryProgressDialog::instRecoveryProgressDialog->close();
        RecoveryProgressDialog::instRecoveryProgressDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0013142c
// SYMBOL: _ZN5Print19getRecoveryProgressEv
void Print::getRecoveryProgress()
{
    if (RecoveryProgressDialog::instRecoveryProgressDialog) {
        RecoveryProgressDialog::instRecoveryProgressDialog->setValue(m_serial->getRecoveryPrintSize());
    }
}

// ADDRESS: FIRMWAREEXE 0x00131450
// SYMBOL: _ZN5Print22on_extruderAdm_clickedEv
void Print::on_extruderAdm_clicked()
{
    on_extruderL_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00131454
// SYMBOL: _ZN5Print22on_platformAdm_clickedEv
void Print::on_platformAdm_clicked()
{
    on_platform_clicked();
}

// 0x00131960 Print::trim (_ZN5Print4trimERKSs) bound to ff_batch10_ui_core.cpp in toml;
// definition consolidated here, anchor omitted pending rehome.
std::string Print::trim(const std::string &str)
{
    if (str.empty()) {
        return str;
    }
    std::string::const_iterator first = str.begin();
    while (first != str.end() && std::isspace(static_cast<unsigned char>(*first))) {
        ++first;
    }
    std::string::const_iterator last = str.end();
    while ((last - 1) - first > 0 && std::isspace(static_cast<unsigned char>(*(last - 1)))) {
        --last;
    }
    return std::string(first, last);
}

// ADDRESS: FIRMWAREEXE 0x0013432c
// SYMBOL: _ZN5Print25doAutoCalibrationCompleteEv
void Print::doAutoCalibrationComplete()
{
    if (m_autoCalibClose_a6 || m_autoCalibClose_a8 || m_autoCalibClose_a7) {
        closeDataWidget();
        QTimer::singleShot(10, this, "1hideDataWidget()");
    } else {
        resetZcheck(true, true, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0013a4b0
// SYMBOL: _ZN5Print15on_zDec_clickedEv
void Print::on_zDec_clicked()
{
    m_zOffset = m_zOffset - 0.01;
    resetZOffset();
}

// ADDRESS: FIRMWAREEXE 0x0013a4e0
// SYMBOL: _ZN5Print15on_zInc_clickedEv
void Print::on_zInc_clicked()
{
    m_zOffset = m_zOffset + 0.01;
    resetZOffset();
}

// ADDRESS: FIRMWAREEXE 0x0013aa18
// SYMBOL: _ZN5Print21on_chamberDec_clickedEv
void Print::on_chamberDec_clicked()
{
    m_chamberFanFlag = true;
    m_chamberFan = m_chamberFan - 0.099;
    resetChamberFan();
}

// ADDRESS: FIRMWAREEXE 0x0013aa50
// SYMBOL: _ZN5Print21on_chamberInc_clickedEv
void Print::on_chamberInc_clicked()
{
    m_chamberFanFlag = true;
    m_chamberFan = m_chamberFan + 0.1;
    resetChamberFan();
}

// 60B stock body = 46B code + 2B nop + 4B nop.w + 8B pool; GCC
// 8-aligns the literal pool, so the extra 4B pad appears only when
// the function enters at 4 mod 8 (stock 0x13b0bc). Every preceding
// function in this TU ends 0 mod 8 (dec at .o 0x628, adr #28/56B vs
// stock #32/60B), and a top-level asm directive emits at .text
// start in GCC 4.9, so a 4B unanchored pad function shifts dec to
// 4 mod 8; dec grows to 60B and on_coolRightFanInc_clicked returns
// to 0 mod 8. Fragile to preceding sizes; recheck via rebrew test.
__attribute__((used, noinline)) static void print_cool_dec_pad4() {}

// ADDRESS: FIRMWAREEXE 0x0013b0bc
// SYMBOL: _ZN5Print26on_coolRightFanDec_clickedEv
void Print::on_coolRightFanDec_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = static_cast<float>(m_coolFan - 0.099);
    resetCoollingFan();
}

// ADDRESS: FIRMWAREEXE 0x0013b0f8
// SYMBOL: _ZN5Print26on_coolRightFanInc_clickedEv
void Print::on_coolRightFanInc_clicked()
{
    m_coolFanFlag = true;
    m_coolFan = m_coolFan + 0.1;
    resetCoollingFan();
}

// ADDRESS: FIRMWAREEXE 0x001479d8
// SYMBOL: _ZN5Print18completeDialogNextEv
void Print::completeDialogNext()
{
    continuePrint();
}

// ADDRESS: FIRMWAREEXE 0x0026b8c4
// SYMBOL: _ZNK5Print10metaObjectEv
const QMetaObject *Print::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x0026b8d8
// SYMBOL: _ZN5Print10beforeM114E7QString
void Print::beforeM114(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b8f8
// SYMBOL: _ZN5Print7endM114E7QString
void Print::endM114(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b918
// SYMBOL: _ZN5Print7setM114E7QString
void Print::setM114(QString _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b938
// SYMBOL: _ZN5Print15closeDataWidgetEv
void Print::closeDataWidget()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b948
// SYMBOL: _ZN5Print10noFilamentE12ExtruderType
void Print::noFilament(ExtruderType _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b96c
// SYMBOL: _ZN5Print27sig_autoCalibrationCompleteEv
void Print::sig_autoCalibrationComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b97c
// SYMBOL: _ZN5Print16printPauseToMainEv
void Print::printPauseToMain()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b98c
// SYMBOL: _ZN5Print16printBuildToMainEv
void Print::printBuildToMain()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b99c
// SYMBOL: _ZN5Print25setMainWindowButtonEnableEbbbbbb
void Print::setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6)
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
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026b9e8
// SYMBOL: _ZN5Print23sig_preparationFinishedEv
void Print::sig_preparationFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 9, 0);
}

// ADDRESS: FIRMWAREEXE 0x0026b9f8
// SYMBOL: _ZN5Print17sig_endUncompressEi
void Print::sig_endUncompress(int _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// ADDRESS: FIRMWAREEXE 0x0026c138
// SYMBOL: _ZN5Print11qt_metacallEN11QMetaObject4CallEiPPv
int Print::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 93)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 93;
    }
    return _id;
}
