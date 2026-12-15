#ifndef REBREW_SCAFFOLD_SETTINGS_H
#define REBREW_SCAFFOLD_SETTINGS_H
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): canonical
// Settings/Ui_Settings layout header (STT_FILE settings.cpp TU,
// 72/104 matched per tu-coverage.txt). Bodies stay split:
// settings_ui.cpp (34 bound rows) + ff_batch8_settings_ui.cpp
// (12) + ff_batch11_kb_temp.cpp Ui pins under differing per-row
// flags; folding them into one settings.cpp TU needs
// rehome-per-VA (C++-method refusal, toml outside this header's
// writable scope). This header is decl-only; do not define
// bodies here.

#include <QtCore/QMutex>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QLabel>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class SerialObject;

// Stock Ui_Settings (_ZN11Ui_Settings7setupUiEP7QDialog @0x834c4,
// 504B alloc == Settings sizeof): widget pointer slots proven by
// setupUi ctor/setObjectName pairs; full typed map per
// settings_ui.cpp (tabWidget@+0x00..hideCamera@+0x1f4, contiguous
// 4B slots, types from setupUi ctor PLTs there) and
// ff_batch11_kb_temp.cpp Ui::Settings pins. Global spelling
// matches stock mangling; Ui::Settings is the uic namespace
// alias only.
struct Ui_Settings {
    QTabWidget *tabWidget;       // +0x00 "tabWidget"
    QWidget *tabManual;          // +0x04 "tabManual"
    QWidget *moveWidget;         // +0x08 "moveWidget"
    QPushButton *move_y_up;      // +0x0c "move_y_up"
    QPushButton *move_x_left;    // +0x10 "move_x_left"
    QPushButton *move_x_right;   // +0x14 "move_x_right"
    QPushButton *move_y_down;    // +0x18 "move_y_down"
    QPushButton *move_z_up;      // +0x1c "move_z_up"
    QPushButton *move_z_down;    // +0x20 "move_z_down"
    QToolButton *xyIcon;         // +0x24 "xyIcon"
    QToolButton *move_10;        // +0x28 "move_10"
    QToolButton *move_50;        // +0x2c "move_50"
    QToolButton *move_100;       // +0x30 "move_100"
    QToolButton *move_home;      // +0x34 "move_home"
    QToolButton *zIcon;          // +0x38 "zIcon"
    QToolButton *xyzMutex;       // +0x3c "xyzMutex" (widget, not QMutex)
    QPushButton *pos;            // +0x40 "pos"
    QPushButton *yAxis;          // +0x44 "yAxis"
    QPushButton *zAxis;          // +0x48 "zAxis"
    QPushButton *xAxis;          // +0x4c "xAxis"
    QPushButton *xAxis_2;        // +0x50 "xAxis_2"
    QPushButton *yAxis_2;        // +0x54 "yAxis_2"
    QPushButton *zAxis_2;        // +0x58 "zAxis_2"
    QToolButton *move_test;      // +0x5c "move_test"
    QToolButton *move_1;         // +0x60 "move_1"
    QWidget *tabNetwork;         // +0x64 "tabNetwork"
    QWidget *widget_3;           // +0x68 "widget_3"
    QToolButton *network_eth;    // +0x6c "network_eth"
    QToolButton *network_wifi;   // +0x70 "network_wifi"
    QToolButton *network_host;   // +0x74 "network_host"
    QToolButton *network_static; // +0x78 "network_static"
    QLabel *network_wifi_icon;   // +0x7c "network_wifi_icon"
    QLabel *network_eth_icon;    // +0x80 "network_eth_icon"
    QLabel *network_host_icon;   // +0x84 "network_host_icon"
    QLabel *network_static_icon; // +0x88 "network_static_icon"
    QLabel *network_mode_icon;   // +0x8c "network_mode_icon"
    QToolButton *network_mode;   // +0x90 "network_mode"
    QWidget *tabCloud;           // +0x94 "tabCloud"
    QWidget *widget_10;          // +0x98 "widget_10"
    QLabel *boxPrinterOs;        // +0x9c "boxPrinterOs"
    QLabel *boxFlashCloud;       // +0xa0 "boxFlashCloud"
    QToolButton *btnPrinterOs;   // +0xa4 "btnPrinterOs"
    QToolButton *btnFlashCloud;  // +0xa8 "btnFlashCloud"
    QToolButton *btnApp;         // +0xac "btnApp"
    QWidget *tabCalibration;     // +0xb0 "tabCalibration"
    QWidget *readyWidget;        // +0xb4 "readyWidget"
    QLabel *readyTip;            // +0xb8 "readyTip"
    QToolButton *start;          // +0xbc "start"
    QPushButton *btnBoxLevel;    // +0xc0 "btnBoxLevel"
    QPushButton *btnBoxVitration;// +0xc4 "btnBoxVitration" (stock spelling)
    QToolButton *boxLevel;       // +0xc8 "boxLevel"
    QToolButton *boxVitration;   // +0xcc "boxVitration"
    QToolButton *boxPid;         // +0xd0 "boxPid"
    QPushButton *btnBoxPid;      // +0xd4 "btnBoxPid"
    QWidget *calibrateWidget;    // +0xd8 "calibrateWidget"
    QLabel *stepTip;             // +0xdc "stepTip" (label, setText target)
    QFrame *framePrePrint;       // +0xe0 "framePrePrint"
    QLabel *step2_tip;           // +0xe4 "step2_tip"
    QToolButton *step1;          // +0xe8 "step1"
    QToolButton *step3;          // +0xec "step3"
    QLabel *step3_tip;           // +0xf0 "step3_tip"
    QToolButton *step2;          // +0xf4 "step2"
    QLabel *step1_tip;           // +0xf8 "step1_tip"
    QLabel *line;                // +0xfc "line"
    QToolButton *step4;          // +0x100 "step4"
    QLabel *step4_tip;           // +0x104 "step4_tip"
    QLabel *remain;              // +0x108 "remain"
    QWidget *dataWidget;         // +0x10c "dataWidget"
    QLabel *point4;              // +0x110 "point4"
    QLabel *point5;              // +0x114 "point5"
    QLabel *point1;              // +0x118 "point1"
    QLabel *point3;              // +0x11c "point3"
    QLabel *point2;              // +0x120 "point2"
    QLabel *point9;              // +0x124 "point9"
    QLabel *point6;              // +0x128 "point6"
    QLabel *point10;             // +0x12c "point10"
    QLabel *point8;              // +0x130 "point8"
    QLabel *point7;              // +0x134 "point7"
    QLabel *point11;             // +0x138 "point11"
    QLabel *point12;             // +0x13c "point12"
    QLabel *point13;             // +0x140 "point13"
    QLabel *point14;             // +0x144 "point14"
    QLabel *point15;             // +0x148 "point15"
    QLabel *point18;             // +0x14c "point18"
    QLabel *point17;             // +0x150 "point17"
    QLabel *point19;             // +0x154 "point19"
    QLabel *point16;             // +0x158 "point16"
    QLabel *point20;             // +0x15c "point20"
    QLabel *point23;             // +0x160 "point23"
    QLabel *point25;             // +0x164 "point25"
    QLabel *point24;             // +0x168 "point24"
    QLabel *point21;             // +0x16c "point21"
    QLabel *point22;             // +0x170 "point22"
    QWidget *errorWidget;        // +0x174 "errorWidget"
    QToolButton *zAutoStop;      // +0x178 "zAutoStop"
    QLabel *warn;                // +0x17c "warn"
    QToolButton *zAutoAgain;     // +0x180 "zAutoAgain"
    QLabel *warnRed;             // +0x184 "warnRed"
    QWidget *pidWidget;          // +0x188 "pidWidget"
    QWidget *doWidget;           // +0x18c "doWidget"
    QLabel *pidTip;              // +0x190 "pidTip"
    QLabel *tempTip;             // +0x194 "tempTip"
    QWidget *comWidget;          // +0x198 "comWidget"
    QLabel *comIcon;             // +0x19c "comIcon"
    QLabel *comTip;              // +0x1a0 "comTip"
    QWidget *tabCamera;          // +0x1a4 "tabCamera"
    QWidget *widget_11;          // +0x1a8 "widget_11"
    QToolButton *cameraVideo;    // +0x1ac "cameraVideo"
    QToolButton *cameraSwitch;   // +0x1b0 "cameraSwitch"
    QToolButton *videoSwitch;    // +0x1b4 "videoSwitch"
    QToolButton *camera;         // +0x1b8 "camera"
    QToolButton *cameraPicture;  // +0x1bc "cameraPicture"
    QToolButton *video;          // +0x1c0 "video"
    QLabel *pictureIcon;         // +0x1c4 "pictureIcon"
    QLabel *videoIcon;           // +0x1c8 "videoIcon"
    QWidget *tabFilter;          // +0x1cc "tabFilter"
    QLabel *levelTip1;           // +0x1d0 "levelTip1"
    QWidget *widget;             // +0x1d4 "widget"
    QToolButton *internal;       // +0x1d8 "internal"
    QLabel *internalTip;         // +0x1dc "internalTip"
    QWidget *widget_2;           // +0x1e0 "widget_2"
    QLabel *externalTip;         // +0x1e4 "externalTip"
    QToolButton *external;       // +0x1e8 "external"
    QLabel *levelTip1_2;         // +0x1ec "levelTip1_2"
    QLabel *hideFilter;          // +0x1f0 "hideFilter"
    QLabel *hideCamera;          // +0x1f4 "hideCamera"
    void setupUi(QDialog *);

};
namespace Ui { typedef ::Ui_Settings Settings; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d5f00) & vtable (_ZTV @ 0x003d5f10)
class Settings : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d5370, super=QDialog)
public:
    // _ZN8Settings16staticMetaObjectE @0x003d5370, 16B OBJECT GLOBAL
    // sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata @0x003d5380, data qt_meta_data_Settings
    // @0x003d5990 (rev6, methodCount 66 = 8 signals + 58 slots
    // below), extradata
    // _ZN8Settings25staticMetaObjectExtraDataE @0x003d6018 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // _ZN8Settings25staticMetaObjectExtraDataE @0x003d6018, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x00267d6d} (word1 0x267d6d == @0x267d6c+Thumb; SMO word4
    // @0x3d5370+12 points here, verified in firmwareExe .rodata).
    // Real Qt 4.8.6 type is QMetaObjectExtraData
    // {objects*, static_metacall} (8B ARM32, qobjectdefs.h:478),
    // not void*const[2]; nested spelling matches Serial.h /
    // DelayDialog.h / settings_ui.cpp:1062 precedent (decl-only,
    // codegen-neutral: no member of this header is defined here).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN8Settings12instSettingsE @0x006a190c, 4B OBJECT
    // GLOBAL sec26 (.bss) = Settings* (.symtab-verified; zero-init,
    // decl-only in this header).
    static Settings *instSettings;
    // Verified layout (real Qt 4.8.6: QDialog ends +0x14, sizeof 0x1f8
    // per ctor _ZN8SettingsC1EP7QWidget @0x8090c movw r0,#504 @0x80924):
    // +0x14 SerialObject* (ctor str @0x80d26 sibling rtol; canonical
    // settings_ui.cpp/ff_batch11_kb_temp.cpp m_serial),
    // +0x18 Ui_Settings* (ctor new(504)->ui alloc str [r4,#24] @0x80938;
    // Ui_Settings::setupUi @0x834c4 widgets tabWidget@ui+0x00..hideCamera
    // @ui+0x1f4 per settings_ui.cpp pins),
    // +0x1c QTimer* (ctor new(24) @0x80d5e, QTimerC1 @0x80d68, str
    // [r4,#28] @0x80d6c, connect timeout->doRemainTime; pads in
    // settings_ui.cpp were pad1[0x04] here),
    // +0x20 int m_moveStep, +0x24 bool m_cameraStatus, +0x28..+0x44
    // floats x/y/z pos+limits+recommend, +0x48 int m_remainSeconds
    // (doRemainTime @0x7935c), +0x4c MeshPoint[25] (12B each, ctor loop
    // @0x80d44..0x80d52), +0x178 QLabel*[25], +0x1dc.. bools,
    // +0x1f4 QMutex (ctor add.w r8,r4,#500 @0x80934 -> QMutexC1
    // RecursionMode @0x8093e; dtor QMutexD1). interior names/offsets
    // canonical per settings_ui.cpp/ff_batch11_kb_temp.cpp; pad bytes
    // only where no member is evidenced in ctor/init*Widget.
    SerialObject *m_serial;          // +0x14
    Ui_Settings *ui;                 // +0x18
    QTimer *m_timer;                 // +0x1c (was pad1; doRemainTime timer)
    int m_moveStep;                  // +0x20
    bool m_cameraStatus;             // +0x24
    bool m_cameraVideoStatus;        // +0x25
    unsigned char pad_26[2];         // +0x26..+0x28
    float m_xPos;                    // +0x28
    float m_yPos;                    // +0x2c
    float m_zPos;                    // +0x30
    float m_xLimit;                  // +0x34
    float m_yLimit;                  // +0x38
    float m_zLimit;                  // +0x3c
    float m_recommendX;              // +0x40
    float m_recommendY;              // +0x44
    int m_remainSeconds;             // +0x48
    struct MeshPoint { float x; float y; float z; };
    MeshPoint m_mesh[25];            // +0x4c..+0x178
    QLabel *m_meshLabels[25];        // +0x178..+0x1dc
    bool m_levelChecked;             // +0x1dc
    bool m_vitrationChecked;         // +0x1dd (stock spelling)
    bool m_pidChecked;               // +0x1de
    unsigned char pad_1df[0x1e8 - 0x1df];
    bool m_calibrating;              // +0x1e8
    unsigned char pad_1e9[0x1f0 - 0x1e9];
    bool m_cameraWidgetInited;       // +0x1f0
    bool m_isCameraInit;             // +0x1f1
    bool m_cameraOpenRequested;      // +0x1f2
    unsigned char pad_1f3;           // +0x1f3 align to QMutex
    QMutex m_cameraMutex;            // +0x1f4 (4B d-pointer)
    Settings(QWidget *parent = 0);
    virtual ~Settings();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_homeFinished();
    void sig_doAutoCalibrationMesh(QString);
    void setMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_PidComplete();
    void sig_saveCfg();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_homeFinished()
    //   signal: sig_doAutoCalibrationMesh(QString)
    //   signal: setMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)
    //   signal: sig_recommendX()
    //   signal: sig_recommendY()
    //   signal: sig_shapeComplete()
    //   signal: sig_PidComplete()
    //   signal: sig_saveCfg()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   doTranslationLabel()
    //   slot:   doHomeFinished()
    //   slot:   on_btnFlashCloud_clicked()
    //   slot:   on_btnPrinterOs_clicked()
    //   slot:   on_move_10_clicked()
    //   slot:   on_move_50_clicked()
    //   slot:   on_move_100_clicked()
    //   slot:   on_move_y_up_clicked()
    //   slot:   on_move_y_down_clicked()
    //   slot:   on_move_x_left_clicked()
    //   slot:   on_move_x_right_clicked()
    //   slot:   on_move_home_clicked()
    //   slot:   on_move_z_up_clicked()
    //   slot:   on_move_z_down_clicked()
    //   slot:   on_network_wifi_clicked()
    //   slot:   on_network_eth_clicked()
    //   slot:   on_network_host_clicked()
    //   slot:   on_network_static_clicked()
    //   slot:   on_network_mode_clicked()
    //   slot:   on_tabWidget_currentChanged(int)
    //   slot:   on_cameraPicture_clicked()
    //   slot:   on_cameraVideo_clicked()
    //   slot:   on_camera_clicked()
    //   slot:   on_cameraSwitch_clicked()
    //   slot:   on_video_clicked()
    //   slot:   on_xyzMutex_clicked()
    //   slot:   on_videoSwitch_clicked()
    //   slot:   doCameraOpFinished(bool,bool)
    //   slot:   on_start_clicked()
    //   slot:   homeFirst()
    //   slot:   doZCalibrationShowUI()
    //   slot:   preAutoCalibration()
    //   slot:   doAutoCalibration()
    //   slot:   slot_doAutoCalibrationMesh(QString)
    //   slot:   showBedMeshInfo(QString)
    //   slot:   startSavePrinter()
    //   slot:   on_zAutoStop_clicked()
    //   slot:   on_zAutoAgain_clicked()
    //   slot:   on_internal_clicked()
    //   slot:   on_external_clicked()
    //   slot:   preTestShaper()
    //   slot:   startTestShaper()
    //   slot:   completeTestShaper()
    //   slot:   completePidCalibrate()
    //   slot:   doRecommendX()
    //   slot:   doRecommendY()
    //   slot:   on_btnBoxLevel_clicked()
    //   slot:   on_btnBoxVitration_clicked()
    //   slot:   doRemainTime()
    //   slot:   doSaveCfg()
    //   slot:   on_boxVitration_clicked()
    //   slot:   on_boxLevel_clicked()
    //   slot:   on_btnApp_clicked()
    //   slot:   closeWaitDialog()
    //   slot:   on_btnBoxPid_clicked()
    //   slot:   on_boxPid_clicked()
    //   slot:   on_move_test_clicked()
    //   slot:   on_move_1_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00267cdc: Settings::metaObject() const
    // slot[ 1] @ 0x00268124: Settings::qt_metacast(char const*)
    // slot[ 2] @ 0x00268150: Settings::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0007d24c: Settings::~Settings()
    // slot[ 4] @ 0x0007d430: Settings::~Settings()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x00031f34: QDialog::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00031c1c: QDialog::setVisible(bool)
    // slot[14] @ 0x000305b8: QDialog::sizeHint() const
    // slot[15] @ 0x00032494: QDialog::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x00031fcc: QDialog::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0003086c: QDialog::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031b64: QDialog::closeEvent(QCloseEvent*)
    // slot[33] @ 0x0002ea5c: QDialog::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x000317fc: QDialog::showEvent(QShowEvent*)
    // slot[41] @ 0x00030460: QWidget::hideEvent(QHideEvent*)
    // slot[42] @ 0x0002e744: QWidget::qwsEvent(QWSEvent*)
    // slot[43] @ 0x0002fc78: QWidget::changeEvent(QEvent*)
    // slot[44] @ 0x00030cc0: QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // slot[45] @ 0x0002ee44: QWidget::inputMethodEvent(QInputMethodEvent*)
    // slot[46] @ 0x0002f848: QWidget::inputMethodQuery(Qt::InputMethodQuery) const
    // slot[47] @ 0x0002fff4: QWidget::focusNextPrevChild(bool)
    // slot[48] @ 0x0002eef0: QWidget::styleChange(QStyle&)
    // slot[49] @ 0x0003057c: QWidget::enabledChange(bool)
    // slot[50] @ 0x000322e4: QWidget::paletteChange(QPalette const&)
    // slot[51] @ 0x00030ac8: QWidget::fontChange(QFont const&)
    // slot[52] @ 0x0002e714: QWidget::windowActivationChange(bool)
    // slot[53] @ 0x00031838: QWidget::languageChange()
    // slot[54] @ 0x00030754: QDialog::done(int)
    // slot[55] @ 0x0002f3a8: QDialog::accept()
    // slot[56] @ 0x0002f8fc: QDialog::reject()
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI8Settings @0x003d5f00,
    // then D1 thunk _ZThn8_N8SettingsD1Ev @0x0007d428,
    // D0 thunk _ZThn8_N8SettingsD0Ev @0x0007d444,
    // QWidget::~QWidget thunks @0x0002e6e4/@0x0002ebb8/@0x000303e8.
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x00075460 (68 B) _ZN8Settings25setCalibratonButtonEnableEbb.part.4
    //   Settings::setCalibratonButtonEnable(bool, bool) [clone .part.4];
    // 0x000755ec (136 B) _ZN8Settings16updateCameraPageEb
    //   Settings::updateCameraPage(bool);
    // 0x00075674 (82 B) _ZN8Settings18doTranslationLabelEv
    //   Settings::doTranslationLabel();
    // 0x000756c8 (8 B) _ZN8Settings22initSettingMaualWidgetEv
    //   Settings::initSettingMaualWidget();
    // 0x000756d0 (8 B) _ZN8Settings24initSettingNetworkWidgetEv
    //   Settings::initSettingNetworkWidget();
    // 0x000756d8 (404 B) _ZN8Settings28initSettingCalibrationWidgetEv
    //   Settings::initSettingCalibrationWidget();
    // 0x0007586c (680 B) _ZN8Settings23initSettingFilterWidgetEv
    //   Settings::initSettingFilterWidget();
    // 0x00075b14 (986 B) _ZN8Settings23initSettingCameraWidgetEv
    //   Settings::initSettingCameraWidget();
    // 0x00075ef0 (146 B) _ZN8Settings15showNetworkWifiEv
    //   Settings::showNetworkWifi();
    // 0x00075f84 (4 B) _ZN8Settings15showNetworkNoneEv
    //   Settings::showNetworkNone();
    // 0x00075f88 (146 B) _ZN8Settings14showNetworkEthEv
    //   Settings::showNetworkEth();
    // 0x0007601c (146 B) _ZN8Settings18showNetworkHotspotEv
    //   Settings::showNetworkHotspot();
    // 0x000760b0 (146 B) _ZN8Settings17showNetworkStaticEv
    //   Settings::showNetworkStatic();
    // 0x00076144 (44 B) _ZN8Settings17on_btnApp_clickedEv
    //   Settings::on_btnApp_clicked();
    // 0x00076170 (88 B) _ZN8Settings14showFlashCloudEv
    //   Settings::showFlashCloud();
    // 0x000761c8 (386 B) _ZN8Settings24on_btnFlashCloud_clickedEv
    //   Settings::on_btnFlashCloud_clicked();
    // 0x0007634c (88 B) _ZN8Settings18showPrinterOsCloudEv
    //   Settings::showPrinterOsCloud();
    // 0x000763a4 (386 B) _ZN8Settings23on_btnPrinterOs_clickedEv
    //   Settings::on_btnPrinterOs_clicked();
    // 0x00076528 (62 B) _ZN8Settings22initSettingCloudWidgetEv
    //   Settings::initSettingCloudWidget();
    // 0x00076568 (266 B) _ZN8Settings17on_move_1_clickedEv
    //   Settings::on_move_1_clicked();
    // 0x00076674 (266 B) _ZN8Settings18on_move_10_clickedEv
    //   Settings::on_move_10_clicked();
    // 0x00076780 (266 B) _ZN8Settings18on_move_50_clickedEv
    //   Settings::on_move_50_clicked();
    // 0x0007688c (266 B) _ZN8Settings19on_move_100_clickedEv
    //   Settings::on_move_100_clicked();
    // 0x00076998 (4 B) _ZN8Settings14goHomeFinishedEv
    //   Settings::goHomeFinished();
    // 0x0007699c (120 B) _ZN8Settings18calibrateMoveLimitEv
    //   Settings::calibrateMoveLimit();
    // 0x00076a14 (1230 B) _ZN8Settings20printingManualEnableEv
    //   Settings::printingManualEnable();
    // 0x00076ee4 (1056 B) _ZN8Settings14doHomeFinishedEv
    //   Settings::doHomeFinished();
    // 0x00077304 (286 B) _ZN8Settings11checkGoHomeEv
    //   Settings::checkGoHome();
    // 0x00077424 (876 B) _ZN8Settings23on_network_wifi_clickedEv
    //   Settings::on_network_wifi_clicked();
    // 0x00077790 (876 B) _ZN8Settings22on_network_eth_clickedEv
    //   Settings::on_network_eth_clicked();
    // 0x00077afc (876 B) _ZN8Settings23on_network_host_clickedEv
    //   Settings::on_network_host_clicked();
    // 0x00077e68 (876 B) _ZN8Settings25on_network_static_clickedEv
    //   Settings::on_network_static_clicked();
    // 0x000781d4 (146 B) _ZN8Settings15showNetworkModeEv
    //   Settings::showNetworkMode();
    // 0x00078268 (876 B) _ZN8Settings23on_network_mode_clickedEv
    //   Settings::on_network_mode_clicked();
    // 0x000785d4 (38 B) _ZN8Settings27on_tabWidget_currentChangedEi
    //   Settings::on_tabWidget_currentChanged(int);
    // 0x000785fc (450 B) _ZN8Settings24on_cameraPicture_clickedEv
    //   Settings::on_cameraPicture_clicked();
    // 0x000787c0 (448 B) _ZN8Settings22on_cameraVideo_clickedEv
    //   Settings::on_cameraVideo_clicked();
    // 0x00078980 (698 B) _ZN8Settings17on_camera_clickedEv
    //   Settings::on_camera_clicked();
    // 0x00078c3c (766 B) _ZN8Settings18doCameraOpFinishedEbb
    //   Settings::doCameraOpFinished(bool, bool);
    // 0x00078f3c (24 B) _ZN8Settings15closeWaitDialogEv
    //   Settings::closeWaitDialog();
    // 0x00078f54 (224 B) _ZN8Settings16changeCameraPageEb
    //   Settings::changeCameraPage(bool);
    // 0x00079034 (4 B) _ZN8Settings23on_cameraSwitch_clickedEv
    //   Settings::on_cameraSwitch_clicked();
    // 0x00079038 (706 B) _ZN8Settings16on_video_clickedEv
    //   Settings::on_video_clicked();
    // 0x000792fc (4 B) _ZN8Settings22on_videoSwitch_clickedEv
    //   Settings::on_videoSwitch_clicked();
    // 0x00079300 (74 B) _ZN8Settings25setCalibratonButtonEnableEbb
    //   Settings::setCalibratonButtonEnable(bool, bool);
    // 0x0007934c (2002 B) _ZN8Settings12doRemainTimeEv
    //   Settings::doRemainTime();
    // 0x00079b20 (160 B) _ZN8Settings14showStepDetailEv
    //   Settings::showStepDetail();
    // 0x00079bc0 (206 B) _ZN8Settings19checkAllowOperationEv
    //   Settings::checkAllowOperation();
    // 0x00079c90 (566 B) _ZN8Settings20on_move_y_up_clickedEv
    //   Settings::on_move_y_up_clicked();
    // 0x00079ec8 (572 B) _ZN8Settings22on_move_y_down_clickedEv
    //   Settings::on_move_y_down_clicked();
    // 0x0007a104 (572 B) _ZN8Settings22on_move_x_left_clickedEv
    //   Settings::on_move_x_left_clicked();
    // 0x0007a340 (566 B) _ZN8Settings23on_move_x_right_clickedEv
    //   Settings::on_move_x_right_clicked();
    // 0x0007a578 (570 B) _ZN8Settings20on_move_z_up_clickedEv
    //   Settings::on_move_z_up_clicked();
    // 0x0007a7b4 (570 B) _ZN8Settings22on_move_z_down_clickedEv
    //   Settings::on_move_z_down_clicked();
    // 0x0007a9f0 (128 B) _ZN8Settings19on_xyzMutex_clickedEv
    //   Settings::on_xyzMutex_clicked();
    // 0x0007aa70 (426 B) _ZN8Settings20doZCalibrationShowUIEv
    //   Settings::doZCalibrationShowUI();
    // 0x0007ac1c (148 B) _ZN8Settings18preAutoCalibrationEv
    //   Settings::preAutoCalibration();
    // 0x0007acb0 (274 B) _ZN8Settings7saveCfgEv
    //   Settings::saveCfg();
    // 0x0007add0 (1124 B) _ZN8Settings9doSaveCfgEv
    //   Settings::doSaveCfg();
    // 0x0007b234 (20 B) _ZN8Settings20on_zAutoStop_clickedEv
    //   Settings::on_zAutoStop_clicked();
    // 0x0007b248 (32 B) _ZN8Settings21on_zAutoAgain_clickedEv
    //   Settings::on_zAutoAgain_clicked();
    // 0x0007b268 (926 B) _ZN8Settings13preTestShaperEv
    //   Settings::preTestShaper();
    // 0x0007b608 (2 B) _ZN8Settings12doRecommendXEv
    //   Settings::doRecommendX();
    // 0x0007b60c (2 B) _ZN8Settings12doRecommendYEv
    //   Settings::doRecommendY();
    // 0x0007b610 (52 B) _ZN8Settings13doStartShaperEv
    //   Settings::doStartShaper();
    // 0x0007b650 (582 B) _ZN8Settings19on_internal_clickedEv
    //   Settings::on_internal_clicked();
    // 0x0007b898 (582 B) _ZN8Settings19on_external_clickedEv
    //   Settings::on_external_clicked();
    // 0x0007bae0 (238 B) _ZN8Settings22on_btnBoxLevel_clickedEv
    //   Settings::on_btnBoxLevel_clicked();
    // 0x0007bbd0 (226 B) _ZN8Settings26on_btnBoxVitration_clickedEv
    //   Settings::on_btnBoxVitration_clicked();
    // 0x0007bcb4 (230 B) _ZN8Settings20on_btnBoxPid_clickedEv
    //   Settings::on_btnBoxPid_clicked();
    // 0x0007bd9c (4 B) _ZN8Settings17on_boxPid_clickedEv
    //   Settings::on_boxPid_clicked();
    // 0x0007bda0 (4 B) _ZN8Settings23on_boxVitration_clickedEv
    //   Settings::on_boxVitration_clicked();
    // 0x0007bda4 (4 B) _ZN8Settings19on_boxLevel_clickedEv
    //   Settings::on_boxLevel_clicked();
    // 0x0007bda8 (1036 B) _ZN8Settings21appDoCircleFanControlESsSs
    //   Settings::appDoCircleFanControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0007c1b4 (164 B) _ZN8Settings14closeAllWidgetEv
    //   Settings::closeAllWidget();
    // 0x0007c258 (1056 B) _ZN8Settings20on_move_test_clickedEv
    //   Settings::on_move_test_clicked();
    // 0x0007c678 (2180 B) _ZN8Settings21doAutoCalibrationMeshEv
    //   Settings::doAutoCalibrationMesh();
    // 0x0007cf08 (416 B) _ZN8Settings20completePidCalibrateEv
    //   Settings::completePidCalibrate();
    // 0x0007d0a8 (408 B) _ZN8Settings19doStartPidCalibrateEv
    //   Settings::doStartPidCalibrate();
    // 0x0007d24c (476 B) _ZN8SettingsD1Ev
    //   Settings::~Settings();
    // 0x0007d24c (476 B) _ZN8SettingsD2Ev
    //   Settings::~Settings();
    // 0x0007d428 (8 B) _ZThn8_N8SettingsD1Ev
    //   non-virtual thunk to Settings::~Settings();
    // 0x0007d430 (18 B) _ZN8SettingsD0Ev
    //   Settings::~Settings();
    // 0x0007d444 (8 B) _ZThn8_N8SettingsD0Ev
    //   non-virtual thunk to Settings::~Settings();
    // 0x0007d44c (1218 B) _ZN8Settings9homeFirstEv
    //   Settings::homeFirst();
    // 0x0007d910 (992 B) _ZN8Settings16startSavePrinterEv
    //   Settings::startSavePrinter();
    // 0x0007dcf0 (1188 B) _ZN8Settings17doAutoCalibrationEv
    //   Settings::doAutoCalibration();
    // 0x0007e194 (1218 B) _ZN8Settings20on_move_home_clickedEv
    //   Settings::on_move_home_clicked();
    // 0x0007e658 (1090 B) _ZN8Settings15startTestShaperEv
    //   Settings::startTestShaper();
    // 0x0007ea9c (1148 B) _ZN8Settings14doPidCalibrateEv
    //   Settings::doPidCalibrate();
    // 0x0007ef18 (1520 B) _ZN8Settings16on_start_clickedEv
    //   Settings::on_start_clicked();
    // 0x0007f508 (1090 B) _ZN8Settings16appDoCalibrationESsSs
    //   Settings::appDoCalibration(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0007f94c (3092 B) _ZN8Settings26slot_doAutoCalibrationMeshE7QString
    //   Settings::slot_doAutoCalibrationMesh(QString);
    // 0x00080560 (938 B) _ZN8Settings18completeTestShaperEv
    //   Settings::completeTestShaper();
    // 0x0008090c (1718 B) _ZN8SettingsC1EP7QWidget
    //   Settings::Settings(QWidget*);
    // 0x0008090c (1718 B) _ZN8SettingsC2EP7QWidget
    //   Settings::Settings(QWidget*);
    // 0x00080fc4 (3576 B) _ZN8Settings15showBedMeshInfoE7QString
    //   Settings::showBedMeshInfo(QString);
    // 0x00267cdc (20 B) _ZNK8Settings10metaObjectEv
    //   Settings::metaObject() const;
    // 0x00267cf0 (16 B) _ZN8Settings16sig_homeFinishedEv
    //   Settings::sig_homeFinished();
    // 0x00267d00 (30 B) _ZN8Settings25sig_doAutoCalibrationMeshE7QString
    //   Settings::sig_doAutoCalibrationMesh(QString);
    // 0x00267d20 (74 B) _ZN8Settings25setMainWindowButtonEnableEbbbbbb
    //   Settings::setMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    // 0x00267d6c (870 B) _ZN8Settings18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Settings::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002680d4 (16 B) _ZN8Settings14sig_recommendXEv
    //   Settings::sig_recommendX();
    // 0x002680e4 (16 B) _ZN8Settings14sig_recommendYEv
    //   Settings::sig_recommendY();
    // 0x002680f4 (16 B) _ZN8Settings17sig_shapeCompleteEv
    //   Settings::sig_shapeComplete();
    // 0x00268104 (16 B) _ZN8Settings15sig_PidCompleteEv
    //   Settings::sig_PidComplete();
    // 0x00268114 (16 B) _ZN8Settings11sig_saveCfgEv
    //   Settings::sig_saveCfg();
    // 0x00268124 (44 B) _ZN8Settings11qt_metacastEPKc
    //   Settings::qt_metacast(char const*);
    // 0x00268150 (48 B) _ZN8Settings11qt_metacallEN11QMetaObject4CallEiPPv
    //   Settings::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char settings_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char settings_assert_serial[( __builtin_offsetof(Settings, m_serial) == 0x14) ? 1 : -1];
typedef char settings_assert_ui[( __builtin_offsetof(Settings, ui) == 0x18) ? 1 : -1];
typedef char settings_assert_timer[( __builtin_offsetof(Settings, m_timer) == 0x1c) ? 1 : -1];
typedef char settings_assert_movestep[( __builtin_offsetof(Settings, m_moveStep) == 0x20) ? 1 : -1];
typedef char settings_assert_remain[( __builtin_offsetof(Settings, m_remainSeconds) == 0x48) ? 1 : -1];
typedef char settings_assert_mesh[( __builtin_offsetof(Settings, m_mesh) == 0x4c) ? 1 : -1];
typedef char settings_assert_meshlabels[( __builtin_offsetof(Settings, m_meshLabels) == 0x178) ? 1 : -1];
typedef char settings_assert_mutex[( __builtin_offsetof(Settings, m_cameraMutex) == 0x1f4) ? 1 : -1];
typedef char settings_assert_size[(sizeof(Settings) == 0x1f8) ? 1 : -1];
typedef char settings_assert_ui_tabwidget[( __builtin_offsetof(Ui_Settings, tabWidget) == 0x00) ? 1 : -1];
typedef char settings_assert_ui_btnboxlevel[( __builtin_offsetof(Ui_Settings, btnBoxLevel) == 0xc0) ? 1 : -1];
typedef char settings_assert_ui_step4[( __builtin_offsetof(Ui_Settings, step4) == 0x100) ? 1 : -1];
typedef char settings_assert_ui_remain[( __builtin_offsetof(Ui_Settings, remain) == 0x108) ? 1 : -1];
typedef char settings_assert_ui_hidecamera[( __builtin_offsetof(Ui_Settings, hideCamera) == 0x1f4) ? 1 : -1];
typedef char settings_assert_ui_size[(sizeof(Ui_Settings) == 0x1f8) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_SETTINGS_H
