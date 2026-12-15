#ifndef REBREW_SCAFFOLD_MACHINEINFO_H
#define REBREW_SCAFFOLD_MACHINEINFO_H

#include <stddef.h>
#include <string>
#include <QtCore/QString>
#include <QtGui/QDialog>

class QTimer;
class QTranslator;
class SerialObject;

// Canonical values per main_window.cpp chooseLanguage setters and
// MachineInfo::chooseLanguage @0x1a0960 (cmp r1,#13 + tbh dispatch
// over 0..13; value 7 has no branch, LANG_ITALIANO=8). Former
// LANG_ENGLISH-only truncation hid 1..13.
enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

namespace Ui {
class MachineInfo;
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e2ae0) & vtable (_ZTV @ 0x003e2af0)
class MachineInfo : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e1c28, super=QDialog)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_copySuccessful()
    //   signal: sig_copyFailed()
    //   signal: sig_uploadSuccessful()
    //   signal: sig_uploadFailed()
    //   signal: translationLabel()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_btnUpdate_pressed()
    //   slot:   on_btnUpdate_clicked()
    //   slot:   on_btnUpdate_released()
    //   slot:   on_btnReset_pressed()
    //   slot:   on_btnReset_clicked()
    //   slot:   on_btnReset_released()
    //   slot:   on_btnAdmReset_pressed()
    //   slot:   on_btnAdmReset_clicked()
    //   slot:   on_btnAdmReset_released()
    //   slot:   on_btnLanguage_pressed()
    //   slot:   on_btnLanguage_clicked()
    //   slot:   on_btnLanguage_released()
    //   slot:   on_btnName_pressed()
    //   slot:   on_btnName_clicked()
    //   slot:   on_btnName_released()
    //   slot:   on_btnLicense_clicked()
    //   slot:   on_btnLicense_pressed()
    //   slot:   on_btnLicense_released()
    //   slot:   on_btnLogs_pressed()
    //   slot:   on_btnLogs_clicked()
    //   slot:   on_btnLogs_released()
    //   slot:   on_btnUpload_pressed()
    //   slot:   on_btnUpload_released()
    //   slot:   on_btnUpload_clicked()
    //   slot:   receiveData(QString)
    //   slot:   receiveLocal(QString)
    //   slot:   chooseLanguage(Language_Type)
    //   slot:   chooseExtruderInfo(QString)
    //   slot:   slot_copySuccessful()
    //   slot:   slot_copyFailed()
    //   slot:   slot_uploadSuccessful()
    //   slot:   slot_uploadFailed()
    //   slot:   doTranslationLabel()
    //   slot:   on_btnWeight_clicked()
    //   slot:   on_btnWeight_pressed()
    //   slot:   on_btnWeight_released()
    //   slot:   on_btnFilament_clicked()
    //   slot:   on_btnFilamentSwitch_clicked()
    //   slot:   slot_debug()
    //   slot:   on_back_pressed()
    //   slot:   on_back_released()
    //   slot:   on_btnSale_clicked()
    //   slot:   on_btnSale_pressed()
    //   slot:   on_btnSale_released()
    //   slot:   on_btnMaintain_clicked()
    //   slot:   on_btnMaintain_pressed()
    //   slot:   on_btnMaintain_released()
    //   slot:   on_btnSound_clicked()
    //   slot:   on_btnSoundSwitch_clicked()
    //   slot:   on_btnPower_clicked()
    //   slot:   on_btnPowerSwitch_clicked()
    //   slot:   on_btnLanguage2_clicked()
    //   slot:   on_btnUpdate2_clicked()
    //   slot:   on_btnName2_clicked()
    //   slot:   on_btnName2_pressed()
    //   slot:   on_btnName2_released()
    //   slot:   on_btnUpdate2_pressed()
    //   slot:   on_btnUpdate2_released()
    //   slot:   on_btnLanguage2_pressed()
    //   slot:   on_btnLanguage2_released()
    //   slot:   on_left_clicked()
    //   slot:   on_right_clicked()
    //   slot:   on_btnAccount_clicked()
    //   slot:   on_btnAccount_pressed()
    //   slot:   on_btnAccount_released()
    //   slot:   on_btnLocal_clicked()
    //   slot:   on_btnLocal_pressed()
    //   slot:   on_btnLocal_released()
    //   slot:   on_btnLocal2_clicked()
    //   slot:   on_btnLocal2_pressed()
    //   slot:   on_btnLocal2_released()
    //   slot:   on_btnExtruderType_clicked()
    //   slot:   on_btnExtruderType_pressed()
    //   slot:   on_btnExtruderType_released()
    //   slot:   on_btnExtruderType2_clicked()
    //   slot:   on_btnExtruderType2_pressed()
    //   slot:   on_btnExtruderType2_released()
    //   slot:   on_btnLcdSwitch_clicked()
    //   slot:   on_btnLcd_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026da14: MachineInfo::metaObject() const
    // slot[ 1] @ 0x0026de30: MachineInfo::qt_metacast(char const*)
    // slot[ 2] @ 0x0026de5c: MachineInfo::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001a0f10: MachineInfo::~MachineInfo()
    // slot[ 4] @ 0x001a1098: MachineInfo::~MachineInfo()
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
    // --- Secondary QPaintDevice vtable group in _ZTV11MachineInfo
    // (@0x3e2af0, 264B = 2 header words + 57 primary + 7 secondary):
    // word59 offset-to-top=-8, word60 typeinfo=_ZTI11MachineInfo
    // @0x3e2ae0. List numbering continues the flat _ZTV word index.
    // slot[57] @ 0xfffffff8: (offset-to-top -8 for QPaintDevice subobject)
    // slot[58] @ 0x003e2ae0: _ZTI11MachineInfo
    // slot[59] @ 0x001a1090: _ZThn8_N11MachineInfoD1Ev (D1/D2 thunk)
    // slot[60] @ 0x001a10ac: _ZThn8_N11MachineInfoD0Ev (D0 thunk)
    // slot[61] @ 0x0002e6e4: _ZThn8_NK7QWidget7devTypeEv
    // slot[62] @ 0x0002ebb8: _ZThn8_NK7QWidget11paintEngineEv
    // slot[63] @ 0x000303e8: _ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE

    // Attribution (2026-12-14): MachineInfo::* rows are first-party
    // FUNCTION (moc-generated dispatch included), never LIBRARY. Qt 4.8.6
    // weak/template helpers emitted by includers are LIBRARY candidates
    // for match-lib only; do not anchor them here.
    // --- Discovered methods (.symtab) ---
    // 0x0019b590 (2528 B) _ZN11MachineInfo10initWidgetEv
    //   MachineInfo::initWidget();
    // 0x0019bf70 (452 B) _ZN11MachineInfo17updatePrinterNameEv
    //   MachineInfo::updatePrinterName();
    // 0x0019c134 (880 B) _ZN11MachineInfo18doTranslationLabelEv
    //   MachineInfo::doTranslationLabel();
    // 0x0019c4a4 (202 B) _ZN11MachineInfo20on_btnUpdate_pressedEv
    //   MachineInfo::on_btnUpdate_pressed();
    // 0x0019c570 (4 B) _ZN11MachineInfo21on_btnUpdate2_pressedEv
    //   MachineInfo::on_btnUpdate2_pressed();
    // 0x0019c574 (202 B) _ZN11MachineInfo21on_btnUpdate_releasedEv
    //   MachineInfo::on_btnUpdate_released();
    // 0x0019c640 (4 B) _ZN11MachineInfo22on_btnUpdate2_releasedEv
    //   MachineInfo::on_btnUpdate2_released();
    // 0x0019c644 (448 B) _ZN11MachineInfo20on_btnUpdate_clickedEv
    //   MachineInfo::on_btnUpdate_clicked();
    // 0x0019c804 (4 B) _ZN11MachineInfo21on_btnUpdate2_clickedEv
    //   MachineInfo::on_btnUpdate2_clicked();
    // 0x0019c808 (146 B) _ZN11MachineInfo18on_btnLogs_pressedEv
    //   MachineInfo::on_btnLogs_pressed();
    // 0x0019c89c (146 B) _ZN11MachineInfo19on_btnLogs_releasedEv
    //   MachineInfo::on_btnLogs_released();
    // 0x0019c930 (146 B) _ZN11MachineInfo20on_btnUpload_pressedEv
    //   MachineInfo::on_btnUpload_pressed();
    // 0x0019c9c4 (146 B) _ZN11MachineInfo21on_btnUpload_releasedEv
    //   MachineInfo::on_btnUpload_released();
    // 0x0019ca58 (296 B) _ZN11MachineInfo13deleteLogFileE7QString
    //   MachineInfo::deleteLogFile(QString);
    // 0x0019cb80 (4 B) _ZN11MachineInfo14copySuccessfulEv
    //   MachineInfo::copySuccessful();
    // 0x0019cb84 (4 B) _ZN11MachineInfo10copyFailedEv
    //   MachineInfo::copyFailed();
    // 0x0019cb88 (4 B) _ZN11MachineInfo16uploadSuccessfulEv
    //   MachineInfo::uploadSuccessful();
    // 0x0019cb8c (4 B) _ZN11MachineInfo12uploadFailedEv
    //   MachineInfo::uploadFailed();
    // 0x0019cb90 (292 B) _ZN11MachineInfo15slot_copyFailedEv
    //   MachineInfo::slot_copyFailed();
    // 0x0019ccb4 (292 B) _ZN11MachineInfo19slot_copySuccessfulEv
    //   MachineInfo::slot_copySuccessful();
    // 0x0019cdd8 (292 B) _ZN11MachineInfo17slot_uploadFailedEv
    //   MachineInfo::slot_uploadFailed();
    // 0x0019cefc (292 B) _ZN11MachineInfo21slot_uploadSuccessfulEv
    //   MachineInfo::slot_uploadSuccessful();
    // 0x0019d020 (202 B) _ZN11MachineInfo18on_btnName_pressedEv
    //   MachineInfo::on_btnName_pressed();
    // 0x0019d0ec (202 B) _ZN11MachineInfo19on_btnName_releasedEv
    //   MachineInfo::on_btnName_released();
    // 0x0019d1b8 (4 B) _ZN11MachineInfo19on_btnName2_pressedEv
    //   MachineInfo::on_btnName2_pressed();
    // 0x0019d1bc (4 B) _ZN11MachineInfo20on_btnName2_releasedEv
    //   MachineInfo::on_btnName2_released();
    // 0x0019d1c0 (406 B) _ZN11MachineInfo18on_btnName_clickedEv
    //   MachineInfo::on_btnName_clicked();
    // 0x0019d358 (4 B) _ZN11MachineInfo19on_btnName2_clickedEv
    //   MachineInfo::on_btnName2_clicked();
    // 0x0019d35c (56 B) _ZN11MachineInfo21on_btnLicense_clickedEv
    //   MachineInfo::on_btnLicense_clicked();
    // 0x0019d394 (146 B) _ZN11MachineInfo21on_btnLicense_pressedEv
    //   MachineInfo::on_btnLicense_pressed();
    // 0x0019d428 (146 B) _ZN11MachineInfo22on_btnLicense_releasedEv
    //   MachineInfo::on_btnLicense_released();
    // 0x0019d4bc (202 B) _ZN11MachineInfo22on_btnLanguage_pressedEv
    //   MachineInfo::on_btnLanguage_pressed();
    // 0x0019d588 (4 B) _ZN11MachineInfo23on_btnLanguage2_pressedEv
    //   MachineInfo::on_btnLanguage2_pressed();
    // 0x0019d58c (202 B) _ZN11MachineInfo23on_btnLanguage_releasedEv
    //   MachineInfo::on_btnLanguage_released();
    // 0x0019d658 (4 B) _ZN11MachineInfo24on_btnLanguage2_releasedEv
    //   MachineInfo::on_btnLanguage2_released();
    // 0x0019d65c (90 B) _ZN11MachineInfo22on_btnLanguage_clickedEv
    //   MachineInfo::on_btnLanguage_clicked();
    // 0x0019d6b8 (4 B) _ZN11MachineInfo23on_btnLanguage2_clickedEv
    //   MachineInfo::on_btnLanguage2_clicked();
    // 0x0019d6bc (146 B) _ZN11MachineInfo20on_btnWeight_pressedEv
    //   MachineInfo::on_btnWeight_pressed();
    // 0x0019d750 (146 B) _ZN11MachineInfo21on_btnWeight_releasedEv
    //   MachineInfo::on_btnWeight_released();
    // 0x0019d7e4 (352 B) _ZN11MachineInfo20on_btnWeight_clickedEv
    //   MachineInfo::on_btnWeight_clicked();
    // 0x0019d944 (142 B) _ZN11MachineInfo22on_btnAdmReset_pressedEv
    //   MachineInfo::on_btnAdmReset_pressed();
    // 0x0019d9d4 (142 B) _ZN11MachineInfo23on_btnAdmReset_releasedEv
    //   MachineInfo::on_btnAdmReset_released();
    // 0x0019da64 (146 B) _ZN11MachineInfo19on_btnReset_pressedEv
    //   MachineInfo::on_btnReset_pressed();
    // 0x0019daf8 (146 B) _ZN11MachineInfo20on_btnReset_releasedEv
    //   MachineInfo::on_btnReset_released();
    // 0x0019db8c (3500 B) _ZN11MachineInfo19on_btnReset_clickedEv
    //   MachineInfo::on_btnReset_clicked();
    // 0x0019e938 (4 B) _ZN11MachineInfo22on_btnAdmReset_clickedEv
    //   MachineInfo::on_btnAdmReset_clicked();
    // 0x0019e93c (290 B) _ZN11MachineInfo22on_btnFilament_clickedEv
    //   MachineInfo::on_btnFilament_clicked();
    // 0x0019ea60 (4 B) _ZN11MachineInfo28on_btnFilamentSwitch_clickedEv
    //   MachineInfo::on_btnFilamentSwitch_clicked();
    // 0x0019ea64 (368 B) _ZN11MachineInfo14updatePowerOffEv
    //   MachineInfo::updatePowerOff();
    // 0x0019ebd4 (390 B) _ZN11MachineInfo19on_btnPower_clickedEv
    //   MachineInfo::on_btnPower_clicked();
    // 0x0019ed5c (4 B) _ZN11MachineInfo25on_btnPowerSwitch_clickedEv
    //   MachineInfo::on_btnPowerSwitch_clicked();
    // 0x0019ed60 (18 B) _ZN11MachineInfo15on_back_pressedEv
    //   MachineInfo::on_back_pressed();
    // 0x0019ed74 (6 B) _ZN11MachineInfo16on_back_releasedEv
    //   MachineInfo::on_back_released();
    // 0x0019ed7c (78 B) _ZN11MachineInfo10slot_debugEv
    //   MachineInfo::slot_debug();
    // 0x0019edcc (254 B) _ZN11MachineInfo18on_btnSale_clickedEv
    //   MachineInfo::on_btnSale_clicked();
    // 0x0019eecc (146 B) _ZN11MachineInfo18on_btnSale_pressedEv
    //   MachineInfo::on_btnSale_pressed();
    // 0x0019ef60 (146 B) _ZN11MachineInfo19on_btnSale_releasedEv
    //   MachineInfo::on_btnSale_released();
    // 0x0019eff4 (56 B) _ZN11MachineInfo22on_btnMaintain_clickedEv
    //   MachineInfo::on_btnMaintain_clicked();
    // 0x0019f02c (146 B) _ZN11MachineInfo22on_btnMaintain_pressedEv
    //   MachineInfo::on_btnMaintain_pressed();
    // 0x0019f0c0 (146 B) _ZN11MachineInfo23on_btnMaintain_releasedEv
    //   MachineInfo::on_btnMaintain_released();
    // 0x0019f154 (390 B) _ZN11MachineInfo19on_btnSound_clickedEv
    //   MachineInfo::on_btnSound_clicked();
    // 0x0019f2dc (4 B) _ZN11MachineInfo25on_btnSoundSwitch_clickedEv
    //   MachineInfo::on_btnSoundSwitch_clicked();
    // 0x0019f2e0 (238 B) _ZN11MachineInfo15on_left_clickedEv
    //   MachineInfo::on_left_clicked();
    // 0x0019f3d0 (238 B) _ZN11MachineInfo16on_right_clickedEv
    //   MachineInfo::on_right_clicked();
    // 0x0019f4c0 (64 B) _ZN11MachineInfo21on_btnAccount_clickedEv
    //   MachineInfo::on_btnAccount_clicked();
    // 0x0019f500 (144 B) _ZN11MachineInfo21on_btnAccount_pressedEv
    //   MachineInfo::on_btnAccount_pressed();
    // 0x0019f590 (144 B) _ZN11MachineInfo22on_btnAccount_releasedEv
    //   MachineInfo::on_btnAccount_released();
    // 0x0019f620 (208 B) _ZN11MachineInfo19on_btnLocal_pressedEv
    //   MachineInfo::on_btnLocal_pressed();
    // 0x0019f6f0 (208 B) _ZN11MachineInfo20on_btnLocal_releasedEv
    //   MachineInfo::on_btnLocal_released();
    // 0x0019f7c0 (4 B) _ZN11MachineInfo20on_btnLocal2_pressedEv
    //   MachineInfo::on_btnLocal2_pressed();
    // 0x0019f7c4 (4 B) _ZN11MachineInfo21on_btnLocal2_releasedEv
    //   MachineInfo::on_btnLocal2_released();
    // 0x0019f7c8 (406 B) _ZN11MachineInfo19on_btnLocal_clickedEv
    //   MachineInfo::on_btnLocal_clicked();
    // 0x0019f960 (4 B) _ZN11MachineInfo20on_btnLocal2_clickedEv
    //   MachineInfo::on_btnLocal2_clicked();
    // 0x0019f964 (208 B) _ZN11MachineInfo26on_btnExtruderType_pressedEv
    //   MachineInfo::on_btnExtruderType_pressed();
    // 0x0019fa34 (208 B) _ZN11MachineInfo27on_btnExtruderType_releasedEv
    //   MachineInfo::on_btnExtruderType_released();
    // 0x0019fb04 (90 B) _ZN11MachineInfo26on_btnExtruderType_clickedEv
    //   MachineInfo::on_btnExtruderType_clicked();
    // 0x0019fb60 (232 B) _ZN11MachineInfo18chooseExtruderInfoE7QString
    //   MachineInfo::chooseExtruderInfo(QString);
    // 0x0019fc48 (4 B) _ZN11MachineInfo27on_btnExtruderType2_clickedEv
    //   MachineInfo::on_btnExtruderType2_clicked();
    // 0x0019fc4c (4 B) _ZN11MachineInfo27on_btnExtruderType2_pressedEv
    //   MachineInfo::on_btnExtruderType2_pressed();
    // 0x0019fc50 (4 B) _ZN11MachineInfo28on_btnExtruderType2_releasedEv
    //   MachineInfo::on_btnExtruderType2_released();
    // 0x0019fc54 (390 B) _ZN11MachineInfo17on_btnLcd_clickedEv
    //   MachineInfo::on_btnLcd_clicked();
    // 0x0019fddc (4 B) _ZN11MachineInfo23on_btnLcdSwitch_clickedEv
    //   MachineInfo::on_btnLcdSwitch_clicked();
    // 0x0019fde0 (800 B) _ZN11MachineInfoC1EP7QWidget
    //   MachineInfo::MachineInfo(QWidget*);
    // 0x0019fde0 (800 B) _ZN11MachineInfoC2EP7QWidget
    //   MachineInfo::MachineInfo(QWidget*);
    // 0x001a0100 (1100 B) _ZN11MachineInfo20on_btnUpload_clickedEv
    //   MachineInfo::on_btnUpload_clicked();
    // 0x001a054c (1044 B) _ZN11MachineInfo16getMediaLogCountEv
    //   MachineInfo::getMediaLogCount();
    // 0x001a0960 (1454 B) _ZN11MachineInfo14chooseLanguageE13Language_Type
    //   MachineInfo::chooseLanguage(Language_Type);
    // 0x001a0f10 (384 B) _ZN11MachineInfoD2Ev
    //   MachineInfo::~MachineInfo();
    // 0x001a0f10 (384 B) _ZN11MachineInfoD1Ev
    //   MachineInfo::~MachineInfo();
    // 0x001a1090 (8 B) _ZThn8_N11MachineInfoD1Ev
    //   non-virtual thunk to MachineInfo::~MachineInfo();
    // 0x001a1098 (18 B) _ZN11MachineInfoD0Ev
    //   MachineInfo::~MachineInfo();
    // 0x001a10ac (8 B) _ZThn8_N11MachineInfoD0Ev
    //   non-virtual thunk to MachineInfo::~MachineInfo();
    // 0x001a10b4 (648 B) _ZN11MachineInfo12receiveLocalE7QString
    //   MachineInfo::receiveLocal(QString);
    // 0x001a133c (620 B) _ZN11MachineInfo11receiveDataE7QString
    //   MachineInfo::receiveData(QString);
    // 0x001a15a8 (1130 B) _ZN11MachineInfo18on_btnLogs_clickedEv
    //   MachineInfo::on_btnLogs_clicked();
    // 0x001a1a14 (1112 B) _ZN11MachineInfo16pingCheckNetworkESs
    //   MachineInfo::pingCheckNetwork(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0026da14 (20 B) _ZNK11MachineInfo10metaObjectEv
    //   MachineInfo::metaObject() const;
    // 0x0026da28 (950 B) _ZN11MachineInfo18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   MachineInfo::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026dde0 (16 B) _ZN11MachineInfo18sig_copySuccessfulEv
    //   MachineInfo::sig_copySuccessful();
    // 0x0026ddf0 (16 B) _ZN11MachineInfo14sig_copyFailedEv
    //   MachineInfo::sig_copyFailed();
    // 0x0026de00 (16 B) _ZN11MachineInfo20sig_uploadSuccessfulEv
    //   MachineInfo::sig_uploadSuccessful();
    // 0x0026de10 (16 B) _ZN11MachineInfo16sig_uploadFailedEv
    //   MachineInfo::sig_uploadFailed();
    // 0x0026de20 (16 B) _ZN11MachineInfo16translationLabelEv
    //   MachineInfo::translationLabel();
    // 0x0026de30 (44 B) _ZN11MachineInfo11qt_metacastEPKc
    //   MachineInfo::qt_metacast(char const*);
    // 0x0026de5c (48 B) _ZN11MachineInfo11qt_metacallEN11QMetaObject4CallEiPPv
    //   MachineInfo::qt_metacall(QMetaObject::Call, int, void**);
    static const QMetaObject staticMetaObject;
    // _ZN11MachineInfo25staticMetaObjectExtraDataE @0x003e2bf8, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x0026da29}
    // (Qt4 moc extra-data block, SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h/ff_batch9_moc03.cpp).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static MachineInfo *instMachineInfo;
    static QTranslator *translator;
    MachineInfo(QWidget *parent);
    ~MachineInfo();
    void sig_copySuccessful();
    void sig_copyFailed();
    void sig_uploadSuccessful();
    void sig_uploadFailed();
    void translationLabel();
    void receiveData(QString data);
    void receiveLocal(QString data);
    void chooseLanguage(Language_Type type);
    void chooseExtruderInfo(QString type);
    void doTranslationLabel();
    // Remaining slots/methods per .symtab list above (bodies in
    // ff_batch11_moreinfo.cpp/machine_info.cpp twins); decl-only
    // here so this header spells the full class surface instead
    // of only signal/param slots. Signatures from mangled names:
    // deleteLogFile(QString), on_btnLogs_clicked(),
    // pingCheckNetwork(std::string by value, _ZN...ESs),
    // getMediaLogCount() returns int (_ZN...Ev, count result).
    void initWidget();
    void updatePrinterName();
    void updatePowerOff();
    void deleteLogFile(QString path);
    void copySuccessful();
    void copyFailed();
    void uploadSuccessful();
    void uploadFailed();
    void slot_copySuccessful();
    void slot_copyFailed();
    void slot_uploadSuccessful();
    void slot_uploadFailed();
    void slot_debug();
    int getMediaLogCount();
    void pingCheckNetwork(std::string cmd);
    void on_btnUpdate_pressed();
    void on_btnUpdate_clicked();
    void on_btnUpdate_released();
    void on_btnUpdate2_pressed();
    void on_btnUpdate2_clicked();
    void on_btnUpdate2_released();
    void on_btnReset_pressed();
    void on_btnReset_clicked();
    void on_btnReset_released();
    void on_btnAdmReset_pressed();
    void on_btnAdmReset_clicked();
    void on_btnAdmReset_released();
    void on_btnLanguage_pressed();
    void on_btnLanguage_clicked();
    void on_btnLanguage_released();
    void on_btnLanguage2_pressed();
    void on_btnLanguage2_clicked();
    void on_btnLanguage2_released();
    void on_btnName_pressed();
    void on_btnName_clicked();
    void on_btnName_released();
    void on_btnName2_pressed();
    void on_btnName2_clicked();
    void on_btnName2_released();
    void on_btnLicense_pressed();
    void on_btnLicense_clicked();
    void on_btnLicense_released();
    void on_btnLogs_pressed();
    void on_btnLogs_clicked();
    void on_btnLogs_released();
    void on_btnUpload_pressed();
    void on_btnUpload_clicked();
    void on_btnUpload_released();
    void on_btnWeight_pressed();
    void on_btnWeight_clicked();
    void on_btnWeight_released();
    void on_btnFilament_clicked();
    void on_btnFilamentSwitch_clicked();
    void on_back_pressed();
    void on_back_released();
    void on_btnSale_pressed();
    void on_btnSale_clicked();
    void on_btnSale_released();
    void on_btnMaintain_pressed();
    void on_btnMaintain_clicked();
    void on_btnMaintain_released();
    void on_btnSound_clicked();
    void on_btnSoundSwitch_clicked();
    void on_btnPower_clicked();
    void on_btnPowerSwitch_clicked();
    void on_left_clicked();
    void on_right_clicked();
    void on_btnAccount_pressed();
    void on_btnAccount_clicked();
    void on_btnAccount_released();
    void on_btnLocal_pressed();
    void on_btnLocal_clicked();
    void on_btnLocal_released();
    void on_btnLocal2_pressed();
    void on_btnLocal2_clicked();
    void on_btnLocal2_released();
    void on_btnExtruderType_pressed();
    void on_btnExtruderType_clicked();
    void on_btnExtruderType_released();
    void on_btnExtruderType2_pressed();
    void on_btnExtruderType2_clicked();
    void on_btnExtruderType2_released();
    void on_btnLcd_clicked();
    void on_btnLcdSwitch_clicked();
public:
    // +0x14 ui (ctor new @0x19fde0, str [this+0x14]; ff_batch11_moreinfo.cpp).
    // +0x18 m_serial (SerialObject::getInstance() store @0x19ff0c).
    // +0x1c m_backTimer QTimer* (new QTimer(this) @0x19ff1c;
    // on_back_pressed/released start/stop, slot_debug stop).
    // sizeof 0x20 (new #32 @0x58998). All 79 Qt4 slots in the
    // header list above are declared above (bodies in
    // ff_batch11_moreinfo.cpp/machine_info.cpp twins).
    Ui::MachineInfo *ui;
    SerialObject *m_serial;
    QTimer *m_backTimer;
};
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char machineinfo_assert_size[(sizeof(MachineInfo) == 0x20) ? 1 : -1];
typedef char machineinfo_assert_ui[(offsetof(MachineInfo, ui) == 0x14) ? 1 : -1];
typedef char machineinfo_assert_serial[(offsetof(MachineInfo, m_serial) == 0x18) ? 1 : -1];
typedef char machineinfo_assert_timer[(offsetof(MachineInfo, m_backTimer) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_MACHINEINFO_H
