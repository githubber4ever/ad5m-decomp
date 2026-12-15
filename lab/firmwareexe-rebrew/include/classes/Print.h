#ifndef REBREW_SCAFFOLD_PRINT_H
#define REBREW_SCAFFOLD_PRINT_H

#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtGui/QDialog>
#include <stdint.h>
#include <string>
// LIBRARY attribution (re-verified 2026-12-15): Print::/Ui_Print::
// bodies are first-party FlashForge FUNCTION, never LIBRARY;
// QList<EXCLUDE_OBJECT> weak instantiations (member m_exclude)
// are Qt 4.8.6 LIBRARY when matched (see skeletons/print.cpp).

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003ddd2c) & vtable (_ZTV @ 0x003ddd38)

// Forward declarations for canonical member types (declaration-only
// header: no TU odr-uses these members through it, so spelling the
// table emits no code and cannot regress bound bodies in
// ff_batch11_print_wifi.cpp / print_ui.cpp).
class QTimer;
class QMovie;
class QString;
class SerialObject;
class SettingButton;
class PrintTemp;

// SetTempType (print_ui.cpp canonical: values 2/3 stored at Print
// +0x118 by on_extruderL_clicked / on_platform_clicked).
enum SetTempType { TEMP_EXTRUDER_L = 2, TEMP_PLATFORM = 3 };

// Ui::Print is the per-TU nested Ui struct in canonical TUs
// (ff_batch10_ui_core.cpp, ff_batch11_print_wifi.cpp); forward
// declared here as the ui member type pointee.
namespace Ui { class Print; }

// EXCLUDE_OBJECT / PrintSetInfo canonical spellings (print_ui.cpp:
// EXCLUDE_OBJECT b_04/s_2/s_3/b_10 strb+ldmia evidence @0x13ca48;
// PrintSetInfo s_1@+0x30 per ff_batch11_print_wifi.cpp). Sizes
// 0x18 / 0x38 ARM32, pinned below and in canonical TUs.
struct EXCLUDE_OBJECT {
    std::string s_0;    // +0x00
    bool b_04;          // +0x04 (strb @0x13ca58/@0x13ba2a)
    std::string s_2;    // +0x08 (ldmia/stmia copy @0x13ca48/@0x13ba1a)
    std::string s_3;    // +0x0c
    bool b_10;          // +0x10 (strb @0x13ca62/@0x13ba34)
    uint8_t reserved_11[0x03];
    std::string s_1;    // +0x14
};
struct PrintSetInfo {
    std::string s_0;    // +0x00
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10; // +0x04..+0x2c
    std::string s_1;    // +0x30
    std::string s_2;    // +0x34
};

class Print : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6: staticMetaObject @ 0x003dcca8, qt_meta_data @ 0x003dd5a4, qt_meta_stringdata @ 0x003dccb8, super=QDialog)
public:
    // _ZN5Print16staticMetaObjectE @0x003dcca8, 16B OBJECT (.rodata) =
    // {super _ZN7QDialog16staticMetaObjectE @0x006a14c8, stringdata
    // @0x003dccb8 (2281B), data @0x003dd5a4 (rev6, methodCount 93,
    // signalCount 11), extradata @0x003dde40 (8B)}. Declared-only here.
    static const QMetaObject staticMetaObject;
    // _ZN5Print25staticMetaObjectExtraDataE @0x003dde40, 8B OBJECT
    // GLOBAL HIDDEN (.rodata): {0, qt_static_metacall @0x0026ba1c}.
    // Declared-only here.
    static const void *const staticMetaObjectExtraData[2];
    // Singleton _ZN5Print9instPrintE @0x006a20fc, 4B OBJECT GLOBAL (.bss)
    // = Print* (.symtab-verified; decl-only here).
    static Print *instPrint;
    // --- Canonical member layout (QDialog 20B head; offsets per
    // ff_batch11_print_wifi.cpp Print / print_ui.cpp Print, spelling
    // the pad spans 1:1 at identical offsets/types so codegen parity
    // is preserved; declaration-only in this scaffold header) ---
    QTimer *m_recoveryTimer;         // +0x14
    uint8_t pad_18[0x2c - 0x18];     // +0x18..+0x2b (unnamed in canonical TUs)
    Ui::Print *ui;                   // +0x2c
    uint8_t pad_30[0x50 - 0x30];     // +0x30..+0x4f
    QMutex m_mutex;                  // +0x50 (4B value; canonical print_ui.cpp/ff_batch11_print_wifi.cpp)
    uint8_t pad_54[0x60 - 0x54];     // +0x54..+0x5f
    SerialObject *m_serial;          // +0x60
    uint8_t pad_64[0x65 - 0x64];     // +0x64
    bool m_bPrepared;                // +0x65
    uint8_t pad_66[0x98 - 0x66];     // +0x66..+0x97
    bool m_autoCalibEveryPrint;      // +0x98
    bool m_detailShown;              // +0x99
    uint8_t pad_9a[0xa5 - 0x9a];     // +0x9a..+0xa4
    bool m_dataReply;                // +0xa5
    bool m_autoCalibClose_a6;        // +0xa6
    bool m_autoCalibClose_a7;        // +0xa7
    bool m_autoCalibClose_a8;        // +0xa8
    uint8_t pad_a9[0xb0 - 0xa9];     // +0xa9..+0xaf
    QMovie *m_tvocMovie;             // +0xb0
    bool m_tvocOrangeShown;          // +0xb4
    bool m_tvocGreenShown;           // +0xb5
    uint8_t pad_b6[0xb8 - 0xb6];     // +0xb6..+0xb7
    int m_speed;                     // +0xb8
    float m_zOffset;                 // +0xbc
    float m_zOffsetBase;             // +0xc0
    uint8_t pad_c4[0x100 - 0xc4];    // +0xc4..+0xff
    int m_progressValue;             // +0x100
    uint8_t pad_104[0x110 - 0x104];  // +0x104..+0x10f
    int m_printStatus;               // +0x110
    uint8_t pad_114[4];              // +0x114..+0x117
    SetTempType m_tempType;          // +0x118 (print_ui.cpp canonical)
    uint8_t pad_11c[0x3dc - 0x11c];  // +0x11c..+0x3db
    float m_coolFan;                 // +0x3dc
    uint8_t pad_3e0[0x01];           // +0x3e0
    bool m_coolFanFlag;              // +0x3e1
    uint8_t pad_3e2[0x02];           // +0x3e2..+0x3e3
    float m_chamberFan;              // +0x3e4
    bool m_chamberFanFlag;           // +0x3e8
    uint8_t pad_3e9[0x3ec - 0x3e9];  // +0x3e9..+0x3eb
    PrintSetInfo m_printSetInfo;     // +0x3ec (0x38B; canonical TUs)
    QList<EXCLUDE_OBJECT> m_exclude; // +0x424 (sizeof 0x428)
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: beforeM114(QString)
    //   signal: endM114(QString)
    //   signal: setM114(QString)
    //   signal: closeDataWidget()
    //   signal: noFilament(ExtruderType)
    //   signal: sig_autoCalibrationComplete()
    //   signal: printPauseToMain()
    //   signal: printBuildToMain()
    //   signal: setMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)
    //   signal: sig_preparationFinished()
    //   signal: sig_endUncompress(int)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   showPrintProgress(float,bool)
    //   slot:   homePrintLayer(int)
    //   slot:   homePrintRealSpeed(int)
    //   slot:   homePrintPause()
    //   slot:   homePrintStartSendGcode()
    //   slot:   homeGcodeLoadedDoRecoveryExclude()
    //   slot:   homePrintPauseFinish()
    //   slot:   homePrintResume()
    //   slot:   homePrintResumeFinish(bool)
    //   slot:   homePrintCancel()
    //   slot:   homePrintCompleted()
    //   slot:   homePrintHappendError()
    //   slot:   clearLevelPrintData()
    //   slot:   filamentTotalCount(float)
    //   slot:   printCompleteConfirm()
    //   slot:   printCompleteNext()
    //   slot:   printCompleteClose()
    //   slot:   homePrintRightExtruder()
    //   slot:   homePrintLeftExtruder()
    //   slot:   getTempValue(int)
    //   slot:   doAutoCalibrationComplete()
    //   slot:   delayPauseStatus()
    //   slot:   delayResumeStatus()
    //   slot:   doTranslationLabel()
    //   slot:   doCoolLeftFanValue(float)
    //   slot:   doCoolRightFanValue(float)
    //   slot:   doChamberFanValue(float)
    //   slot:   doClearFanValue(float)
    //   slot:   updateExcludeList(QList<EXCLUDE_OBJECT>)
    //   slot:   doAppExcludeObjects(std::string)
    //   slot:   doEndUncompress(int)
    //   slot:   doPrintFileDetailMsg()
    //   slot:   completeDialogNext()
    //   slot:   completeDialogClose()
    //   slot:   cancelDialogClose()
    //   slot:   doOpenRecoveryProgressDialog(int)
    //   slot:   doCloseRecoveryProgressDialog()
    //   slot:   getRecoveryProgress()
    //   slot:   doAppPrintAction(std::string)
    //   slot:   doPrintStateClear(std::string)
    //   slot:   doCancelPrint()
    //   slot:   doFlashPrintSetSpeed(int)
    //   slot:   on_stop_clicked()
    //   slot:   preStartPrint()
    //   slot:   preHeatingPrint()
    //   slot:   preHeatingPrintDo()
    //   slot:   hideDataWidget()
    //   slot:   resetZcheck(bool,bool,bool)
    //   slot:   slot_preparationFinished()
    //   slot:   startPrint()
    //   slot:   delayStartPrint()
    //   slot:   getTemperature()
    //   slot:   on_pause_clicked()
    //   slot:   on_resume_clicked()
    //   slot:   on_detail_clicked()
    //   slot:   on_speedDec_clicked()
    //   slot:   on_speedInc_clicked()
    //   slot:   on_zDec_clicked()
    //   slot:   on_zInc_clicked()
    //   slot:   initWidget()
    //   slot:   showBedMeshInfo(QString)
    //   slot:   slot_beforeM114(QString)
    //   slot:   slot_endM114(QString)
    //   slot:   slot_setM114(QString)
    //   slot:   slot_closeDataWidget()
    //   slot:   on_dataCancel_clicked()
    //   slot:   on_dataReply_clicked()
    //   slot:   doNoFilament(ExtruderType)
    //   slot:   on_extruderL_clicked()
    //   slot:   on_platform_clicked()
    //   slot:   printCompletedPowerOff()
    //   slot:   on_coolRightFanDec_clicked()
    //   slot:   on_coolRightFanInc_clicked()
    //   slot:   on_chamberDec_clicked()
    //   slot:   on_chamberInc_clicked()
    //   slot:   on_back_clicked()
    //   slot:   on_info_clicked()
    //   slot:   on_led_clicked()
    //   slot:   on_infoAdm_clicked()
    //   slot:   on_extruderAdm_clicked()
    //   slot:   on_platformAdm_clicked()
    //   slot:   on_exclude_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b8c4: Print::metaObject() const
    // slot[ 1] @ 0x0026c10c: Print::qt_metacast(char const*)
    // slot[ 2] @ 0x0026c138: Print::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00133078: Print::~Print()
    // slot[ 4] @ 0x001335a0: Print::~Print()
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
    // Secondary QPaintDevice vtable @ _ZTV5Print+0xec (word59 offset-to-top=-8, word60 ZTI; 264B total):
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003ddd2c: _ZTI5Print
    // slot[59] @ 0x00133598: non-virtual thunk to Print::~Print() (_ZThn8_N5PrintD1Ev)
    // slot[60] @ 0x001335b4: non-virtual thunk to Print::~Print() (_ZThn8_N5PrintD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const (_ZThn8_NK7QWidget7devTypeEv)
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const (_ZThn8_NK7QWidget11paintEngineEv)
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const (_ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE)

    // --- Discovered methods (.symtab) ---
    // 0x0012f024 (144 B) _ZN5Print17connectOrcaServerEb
    //   Print::connectOrcaServer(bool);
    // 0x0012f0b4 (84 B) _ZN5Print18doTranslationLabelEv
    //   Print::doTranslationLabel();
    // 0x0012f108 (56 B) _ZN5Print17doPrintStateClearESs
    //   Print::doPrintStateClear(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0012f140 (500 B) _ZN5Print12checkTvocFanEv
    //   Print::checkTvocFan();
    // 0x0012f334 (644 B) _ZN5Print13initPrintStepEv
    //   Print::initPrintStep();
    // 0x0012f5b8 (40 B) _ZN5Print19checkLevelEachPrintEv
    //   Print::checkLevelEachPrint();
    // 0x0012f5e0 (538 B) _ZN5Print14initFanControlEv
    //   Print::initFanControl();
    // 0x0012f7fc (696 B) _ZN5Print16showDetailWidgetEb
    //   Print::showDetailWidget(bool);
    // 0x0012fab4 (752 B) _ZN5Print17doAutoCalibrationEv
    //   Print::doAutoCalibration();
    // 0x0012fdac (4 B) _ZN5Print19preparationFinishedEv
    //   Print::preparationFinished();
    // 0x0012fdb0 (532 B) _ZN5Print20checkBedMeshMapValueEv
    //   Print::checkBedMeshMapValue();
    // 0x0012ffc4 (394 B) _ZN5Print15preHeatingPrintEv
    //   Print::preHeatingPrint();
    // 0x00130150 (22 B) _ZN5Print20on_dataReply_clickedEv
    //   Print::on_dataReply_clicked();
    // 0x00130168 (128 B) _ZN5Print15getPrintSetInfoER12PrintSetInfo
    //   Print::getPrintSetInfo(PrintSetInfo&);
    // 0x001301e8 (128 B) _ZN5Print15setPrintSetInfoER12PrintSetInfo
    //   Print::setPrintSetInfo(PrintSetInfo&);
    // 0x00130268 (832 B) _ZN5Print14homePrintLayerEi
    //   Print::homePrintLayer(int);
    // 0x001305a8 (6 B) _ZN5Print16getProgressValueEv
    //   Print::getProgressValue();
    // 0x001305b0 (18 B) _ZN5Print13getLayerValueEv
    //   Print::getLayerValue();
    // 0x001305c4 (2 B) _ZN5Print15doClearFanValueEf
    //   Print::doClearFanValue(float);
    // 0x001305c8 (564 B) _ZN5Print19doCoolRightFanValueEf
    //   Print::doCoolRightFanValue(float);
    // 0x001307fc (584 B) _ZN5Print18homePrintRealSpeedEi
    //   Print::homePrintRealSpeed(int);
    // 0x00130a44 (34 B) _ZN5Print16delayPauseStatusEv
    //   Print::delayPauseStatus();
    // 0x00130a68 (70 B) _ZN5Print23homePrintStartSendGcodeEv
    //   Print::homePrintStartSendGcode();
    // 0x00130ab0 (84 B) _ZN5Print21homePrintLeftExtruderEv
    //   Print::homePrintLeftExtruder();
    // 0x00130b04 (84 B) _ZN5Print22homePrintRightExtruderEv
    //   Print::homePrintRightExtruder();
    // 0x00130b58 (4 B) _ZN5Print17cancelDialogCloseEv
    //   Print::cancelDialogClose();
    // 0x00130b5c (252 B) _ZN5Print19completeDialogCloseEv
    //   Print::completeDialogClose();
    // 0x00130c58 (2 B) _ZN5Print20printCompleteConfirmEv
    //   Print::printCompleteConfirm();
    // 0x00130c5c (2 B) _ZN5Print17printCompleteNextEv
    //   Print::printCompleteNext();
    // 0x00130c60 (2 B) _ZN5Print18printCompleteCloseEv
    //   Print::printCompleteClose();
    // 0x00130c64 (34 B) _ZN5Print17delayResumeStatusEv
    //   Print::delayResumeStatus();
    // 0x00130c88 (26 B) _ZN5Print17on_detail_clickedEv
    //   Print::on_detail_clicked();
    // 0x00130ca4 (746 B) _ZN5Print10resetSpeedEv
    //   Print::resetSpeed();
    // 0x00130f90 (14 B) _ZN5Print19on_speedDec_clickedEv
    //   Print::on_speedDec_clicked();
    // 0x00130fa0 (14 B) _ZN5Print19on_speedInc_clickedEv
    //   Print::on_speedInc_clicked();
    // 0x00130fb0 (314 B) _ZN5Print20on_extruderL_clickedEv
    //   Print::on_extruderL_clicked();
    // 0x001310ec (314 B) _ZN5Print19on_platform_clickedEv
    //   Print::on_platform_clicked();
    // 0x00131228 (482 B) _ZN5Print28doOpenRecoveryProgressDialogEi
    //   Print::doOpenRecoveryProgressDialog(int);
    // 0x0013140c (32 B) _ZN5Print29doCloseRecoveryProgressDialogEv
    //   Print::doCloseRecoveryProgressDialog();
    // 0x0013142c (34 B) _ZN5Print19getRecoveryProgressEv
    //   Print::getRecoveryProgress();
    // 0x00131450 (4 B) _ZN5Print22on_extruderAdm_clickedEv
    //   Print::on_extruderAdm_clicked();
    // 0x00131454 (4 B) _ZN5Print22on_platformAdm_clickedEv
    //   Print::on_platformAdm_clicked();
    // 0x00131458 (14 B) _ZN5Print15on_back_clickedEv
    //   Print::on_back_clicked();
    // 0x00131468 (208 B) _ZN5Print15on_info_clickedEv
    //   Print::on_info_clicked();
    // 0x00131538 (208 B) _ZN5Print18on_infoAdm_clickedEv
    //   Print::on_infoAdm_clicked();
    // 0x00131608 (588 B) _ZN5Print14on_led_clickedEv
    //   Print::on_led_clicked();
    // 0x00131854 (266 B) _ZN5Print15updateLedStatusEv
    //   Print::updateLedStatus();
    // 0x00131960 (168 B) _ZN5Print4trimERKSs
    //   Print::trim(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00131a08 (614 B) _ZN5Print19removeCommentPrefixERKSs
    //   Print::removeCommentPrefix(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00131c70 (388 B) _ZN5Print20getPrintFilePathNameEv
    //   Print::getPrintFilePathName();
    // 0x00131df4 (110 B) _ZN5Print18on_exclude_clickedEv
    //   Print::on_exclude_clicked();
    // 0x00131e64 (4626 B) _ZN5PrintC2E7QStringbbiP7QWidget
    //   Print::Print(QString, bool, bool, int, QWidget*);
    // 0x00131e64 (4626 B) _ZN5PrintC1E7QStringbbiP7QWidget
    //   Print::Print(QString, bool, bool, int, QWidget*);
    // 0x00133078 (1310 B) _ZN5PrintD1Ev
    //   Print::~Print();
    // 0x00133078 (1310 B) _ZN5PrintD2Ev
    //   Print::~Print();
    // 0x00133598 (8 B) _ZThn8_N5PrintD1Ev
    //   non-virtual thunk to Print::~Print();
    // 0x001335a0 (18 B) _ZN5PrintD0Ev
    //   Print::~Print();
    // 0x001335b4 (8 B) _ZThn8_N5PrintD0Ev
    //   non-virtual thunk to Print::~Print();
    // 0x001335bc (628 B) _ZN5Print26startAutoCalibrationThreadEv
    //   Print::startAutoCalibrationThread();
    // 0x00133830 (668 B) _ZN5Print13preStartPrintEv
    //   Print::preStartPrint();
    // 0x00133acc (1522 B) _ZN5Print18getBedMeshMapValueEv
    //   Print::getBedMeshMapValue();
    // 0x001340c0 (618 B) _ZN5Print11resetZcheckEbbb
    //   Print::resetZcheck(bool, bool, bool);
    // 0x0013432c (62 B) _ZN5Print25doAutoCalibrationCompleteEv
    //   Print::doAutoCalibrationComplete();
    // 0x0013436c (792 B) _ZN5Print20guiderPrintSaveValueEv
    //   Print::guiderPrintSaveValue();
    // 0x00134684 (380 B) _ZN5Print10startPrintEv
    //   Print::startPrint();
    // 0x00134800 (3042 B) _ZN5Print14getTemperatureEv
    //   Print::getTemperature();
    // 0x001353e4 (652 B) _ZN5Print15showBedMeshInfoE7QString
    //   Print::showBedMeshInfo(QString);
    // 0x00135670 (316 B) _ZN5Print15slot_beforeM114E7QString
    //   Print::slot_beforeM114(QString);
    // 0x001357ac (316 B) _ZN5Print12slot_endM114E7QString
    //   Print::slot_endM114(QString);
    // 0x001358e8 (316 B) _ZN5Print12slot_setM114E7QString
    //   Print::slot_setM114(QString);
    // 0x00135a24 (316 B) _ZN5Print20slot_closeDataWidgetEv
    //   Print::slot_closeDataWidget();
    // 0x00135b60 (1010 B) _ZN5Print22startPthreadUncompressEv
    //   Print::startPthreadUncompress();
    // 0x00135f54 (2522 B) _ZN5Print14do3MfPrintFileEv
    //   Print::do3MfPrintFile();
    // 0x00136930 (906 B) _ZN5Print15doEndUncompressEi
    //   Print::doEndUncompress(int);
    // 0x00136cbc (1272 B) _ZN5Print10makeJpgDirEv
    //   Print::makeJpgDir();
    // 0x001371b4 (2056 B) _ZN5Print17collectPrintImageEib
    //   Print::collectPrintImage(int, bool);
    // 0x001379bc (950 B) _ZN5Print17showPrintProgressEfb
    //   Print::showPrintProgress(float, bool);
    // 0x00137d74 (836 B) _ZN5Print17doChamberFanValueEf
    //   Print::doChamberFanValue(float);
    // 0x001380b8 (368 B) _ZN5Print18doCoolLeftFanValueEf
    //   Print::doCoolLeftFanValue(float);
    // 0x00138228 (296 B) _ZN5Print18filamentTotalCountEf
    //   Print::filamentTotalCount(float);
    // 0x00138350 (380 B) _ZN5Print17closePrintPthreadEm
    //   Print::closePrintPthread(unsigned long);
    // 0x001384cc (824 B) _ZN5Print14homePrintPauseEv
    //   Print::homePrintPause();
    // 0x00138804 (500 B) _ZN5Print20homePrintPauseFinishEv
    //   Print::homePrintPauseFinish();
    // 0x001389f8 (680 B) _ZN5Print15homePrintResumeEv
    //   Print::homePrintResume();
    // 0x00138ca0 (784 B) _ZN5Print21homePrintResumeFinishEb
    //   Print::homePrintResumeFinish(bool);
    // 0x00138fb0 (596 B) _ZN5Print22printCompletedPowerOffEv
    //   Print::printCompletedPowerOff();
    // 0x00139204 (1052 B) _ZN5Print14showPrintStateE16Enum_Print_State
    //   Print::showPrintState(Enum_Print_State);
    // 0x00139620 (826 B) _ZN5Print16on_pause_clickedEv
    //   Print::on_pause_clicked();
    // 0x0013995c (454 B) _ZN5Print12doNoFilamentE12ExtruderType
    //   Print::doNoFilament(ExtruderType);
    // 0x00139b24 (756 B) _ZN5Print17on_resume_clickedEv
    //   Print::on_resume_clicked();
    // 0x00139e18 (292 B) _ZN5Print20doFlashPrintSetSpeedEi
    //   Print::doFlashPrintSetSpeed(int);
    // 0x00139f3c (1394 B) _ZN5Print12resetZOffsetEv
    //   Print::resetZOffset();
    // 0x0013a4b0 (48 B) _ZN5Print15on_zDec_clickedEv
    //   Print::on_zDec_clicked();
    // 0x0013a4e0 (48 B) _ZN5Print15on_zInc_clickedEv
    //   Print::on_zInc_clicked();
    // 0x0013a510 (1288 B) _ZN5Print15resetChamberFanEv
    //   Print::resetChamberFan();
    // 0x0013aa18 (56 B) _ZN5Print21on_chamberDec_clickedEv
    //   Print::on_chamberDec_clicked();
    // 0x0013aa50 (56 B) _ZN5Print21on_chamberInc_clickedEv
    //   Print::on_chamberInc_clicked();
    // 0x0013aa88 (1440 B) _ZN5Print16resetCoollingFanEv
    //   Print::resetCoollingFan();
    // 0x0013b028 (148 B) _ZN5Print21mainDoPrintSetControlEfiii
    //   Print::mainDoPrintSetControl(float, int, int, int);
    // 0x0013b0bc (60 B) _ZN5Print26on_coolRightFanDec_clickedEv
    //   Print::on_coolRightFanDec_clicked();
    // 0x0013b0f8 (56 B) _ZN5Print26on_coolRightFanInc_clickedEv
    //   Print::on_coolRightFanInc_clicked();
    // 0x0013b130 (456 B) _ZN5Print12getTempValueEi
    //   Print::getTempValue(int);
    // 0x0013b2f8 (1106 B) _ZN5Print28saveExcludeObjectsToRecoveryEv
    //   Print::saveExcludeObjectsToRecovery();
    // 0x0013b74c (1160 B) _ZN5Print29restoreRecoveryExcludeObjectsEv
    //   Print::restoreRecoveryExcludeObjects();
    // 0x0013bbd4 (1670 B) _ZN5Print17updateExcludeListE5QListI14EXCLUDE_OBJECTE
    //   Print::updateExcludeList(QList<EXCLUDE_OBJECT>);
    // 0x0013c25c (368 B) _ZN5Print32homeGcodeLoadedDoRecoveryExcludeEv
    //   Print::homeGcodeLoadedDoRecoveryExclude();
    // 0x0013c3cc (2718 B) _ZN5Print19doAppExcludeObjectsESs
    //   Print::doAppExcludeObjects(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0013ce6c (3764 B) _ZN5Print20get13thPointFromFileERKSs
    //   Print::get13thPointFromFile(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0013dd20 (3242 B) _ZN5Print6checkZEv
    //   Print::checkZ();
    // 0x0013e9cc (416 B) _ZN5Print13endUncompressEi
    //   Print::endUncompress(int);
    // 0x0013eb80 (3050 B) _ZN5Print18saveLevelPrintDataEv
    //   Print::saveLevelPrintData();
    // 0x0013f76c (5382 B) _ZN5Print13doPreparationEv
    //   Print::doPreparation();
    // 0x00140c88 (2386 B) _ZN5Print15delayStartPrintEv
    //   Print::delayStartPrint();
    // 0x001415dc (592 B) _ZN5Print19clearLevelPrintDataEv
    //   Print::clearLevelPrintData();
    // 0x0014182c (616 B) _ZN5Print21homePrintHappendErrorEv
    //   Print::homePrintHappendError();
    // 0x00141a94 (1346 B) _ZN5Print15homePrintCancelEv
    //   Print::homePrintCancel();
    // 0x00141fd8 (362 B) _ZN5Print24slot_preparationFinishedEv
    //   Print::slot_preparationFinished();
    // 0x00142144 (580 B) _ZN5Print17preHeatingPrintDoEv
    //   Print::preHeatingPrintDo();
    // 0x00142388 (408 B) _ZN5Print21on_dataCancel_clickedEv
    //   Print::on_dataCancel_clicked();
    // 0x00142520 (444 B) _ZN5Print14hideDataWidgetEv
    //   Print::hideDataWidget();
    // 0x001426dc (2192 B) _ZN5Print13doCancelPrintEv
    //   Print::doCancelPrint();
    // 0x00142f6c (712 B) _ZN5Print16doAppPrintActionESs
    //   Print::doAppPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00143234 (1282 B) _ZN5Print15on_stop_clickedEv
    //   Print::on_stop_clicked();
    // 0x00143738 (1600 B) _ZN5Print18homePrintCompletedEv
    //   Print::homePrintCompleted();
    // 0x00143d78 (12910 B) _ZN5Print21getPrintFileDetailMsgE7QString
    //   Print::getPrintFileDetailMsg(QString);
    // 0x00146fe8 (430 B) _ZN5Print10initWidgetEv
    //   Print::initWidget();
    // 0x00147198 (388 B) _ZN5Print20doPrintFileDetailMsgEv
    //   Print::doPrintFileDetailMsg();
    // 0x0014731c (1722 B) _ZN5Print13continuePrintEv
    //   Print::continuePrint();
    // 0x001479d8 (4 B) _ZN5Print18completeDialogNextEv
    //   Print::completeDialogNext();
    // 0x0026b8c4 (20 B) _ZNK5Print10metaObjectEv
    //   Print::metaObject() const;
    // 0x0026b8d8 (30 B) _ZN5Print10beforeM114E7QString
    //   Print::beforeM114(QString);
    // 0x0026b8f8 (30 B) _ZN5Print7endM114E7QString
    //   Print::endM114(QString);
    // 0x0026b918 (30 B) _ZN5Print7setM114E7QString
    //   Print::setM114(QString);
    // 0x0026b938 (16 B) _ZN5Print15closeDataWidgetEv
    //   Print::closeDataWidget();
    // 0x0026b948 (34 B) _ZN5Print10noFilamentE12ExtruderType
    //   Print::noFilament(ExtruderType);
    // 0x0026b96c (16 B) _ZN5Print27sig_autoCalibrationCompleteEv
    //   Print::sig_autoCalibrationComplete();
    // 0x0026b97c (16 B) _ZN5Print16printPauseToMainEv
    //   Print::printPauseToMain();
    // 0x0026b98c (16 B) _ZN5Print16printBuildToMainEv
    //   Print::printBuildToMain();
    // 0x0026b99c (74 B) _ZN5Print25setMainWindowButtonEnableEbbbbbb
    //   Print::setMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    // 0x0026b9e8 (16 B) _ZN5Print23sig_preparationFinishedEv
    //   Print::sig_preparationFinished();
    // 0x0026b9f8 (34 B) _ZN5Print17sig_endUncompressEi
    //   Print::sig_endUncompress(int);
    // 0x0026ba1c (1774 B) _ZN5Print18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Print::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026c10c (44 B) _ZN5Print11qt_metacastEPKc
    //   Print::qt_metacast(char const*);
    // 0x0026c138 (48 B) _ZN5Print11qt_metacallEN11QMetaObject4CallEiPPv
    //   Print::qt_metacall(QMetaObject::Call, int, void**);
};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_Print_ui_0x2c[
    (__builtin_offsetof(Print, ui) == 0x2c) ? 1 : -1];
typedef char rebrew_assert_Print_m_mutex_0x50[
    (__builtin_offsetof(Print, m_mutex) == 0x50) ? 1 : -1];
typedef char rebrew_assert_Print_m_serial_0x60[
    (__builtin_offsetof(Print, m_serial) == 0x60) ? 1 : -1];
typedef char rebrew_assert_Print_m_tempType_0x118[
    (__builtin_offsetof(Print, m_tempType) == 0x118) ? 1 : -1];
typedef char rebrew_assert_Print_m_printSetInfo_0x3ec[
    (__builtin_offsetof(Print, m_printSetInfo) == 0x3ec) ? 1 : -1];
typedef char rebrew_assert_Print_m_exclude_0x424[
    (__builtin_offsetof(Print, m_exclude) == 0x424) ? 1 : -1];
typedef char rebrew_assert_Print_sizeof_0x428[
    (sizeof(Print) == 0x428) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_PRINT_H
