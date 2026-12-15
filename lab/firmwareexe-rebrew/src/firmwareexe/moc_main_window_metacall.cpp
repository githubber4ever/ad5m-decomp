// Qt 4.8.6 moc TU for MainWindow::qt_static_metacall (0x00266894, 4228 B)
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QMainWindow>
#include <string>

enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };
enum dev_action_t { DEV_ADD = 0, DEV_REMOVE = 1, DEV_ACTION_2 = 2 };

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void emitShowLcdProtect();
    void emitMemInfoMin();
    void emitDebugMemInfo(int _t1);
    void sig_updateLedStatus();
    void sig_errorCancelPrint();
    void sig_usbUnmount();
    void sig_insertEthernet();
    void sig_startUpConnectWifi();
    void ethNotifyEvent(QString _t1, dev_action_t _t2);
    void sig_showHome();
    void guiderTranlate();
    void emitReadyKlipper();
    void emitErrorKlipper(QString _t1);
    void emitOpenCameraError();
    void emitFacadeOpenFinish(bool _t1);
    void sigCameraOpFinished(bool _t1, bool _t2);
    void emitEndUncompress(QString _t1, bool _t2, bool _t3, bool _t4);
    void emitUncompressFinishedPrint(QString _t1, bool _t2, bool _t3, int _t4);
    void delayNotifyWanBind();
    void doNotifyWanBind();
    void showLcdProtect();
    void slotEndUncompress(QString _t1, bool _t2, bool _t3, bool _t4);
    void doSetMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6);
    void uncompressFinishedPrint(QString _t1, bool _t2, bool _t3, int _t4);
    void doPrintPauseToMain();
    void doPintBuildToMain();
    void doShowSerialError(QString _t1, QString _t2, bool _t3);
    void findTheLatestFirmware();
    void cloudConnectedSuccessful();
    void cloudProgressShow(QString _t1, QString _t2, bool _t3);
    void cloudProgressClose();
    void appProgressShow(QString _t1, QString _t2, bool _t3);
    void dialogOneButtonShow(Icon_Type _t1, QString _t2);
    void slot_ThreadM23(QString _t1, bool _t2, bool _t3, bool _t4);
    void slot_getShotPictureFromFlash();
    void showCloudDownloadProgress();
    void dialogUpdateProcess(int _t1);
    void printerOSRegisterSuccessful();
    void printerOSAllocRegCodeSuccessful();
    void doChangeUserName();
    void slotConnectLost();
    void doChangeUserThum();
    void doClearUserThum();
    void doExistOut();
    void doMainFlashMachineInfo();
    void doMainAppDisconnect();
    void doMainAppDisconnectFailed();
    void doRetryTimes(int _t1);
    void doRegTimeOut();
    void doMainNimConnected();
    void doMainNimLoginFailed();
    void slotsystemNoticeMsg(QString _t1, QString _t2);
    void slotPrivateNoticeMsg(QString _t1, QString _t2, QString _t3);
    void doCloudSliceQueueStart(std::string _t1, int _t2);
    void doCloudSliceStart(std::string _t1);
    void doCloudSliceQueueUpdate(int _t1);
    void doCloudSliceProgressUpdate(int _t1);
    void doCloudSliceCancelSlice(std::string _t1);
    void doCloudSliceEnd();
    void doCloudSliceCompleted();
    void doDeviceCancelSlice();
    void slotClose();
    void showDynamicWaitingDialog(QString _t1);
    void hideDynamicWaitingDialog();
    void connectEthSuccess();
    void checkWifiSuccess(QString _t1);
    void connectWifiSuccess();
    void connectWifiFailed(QString _t1);
    void connectWifiDisconnect(QString _t1);
    void checkWifiDisconnect();
    void slotWifiNoNet(bool _t1);
    int openCamera();
    void closeCamera();
    int doOpenCameraSync();
    void doCloseCameraSync();
    bool isCameraOpBusy();
    void cameraOpFinished(bool _t1, bool _t2);
    void firstMainShow();
    void doReadyKlipper();
    void doErrorKlipper(QString _t1);
    void checkSendCmd();
    void slotFacadeOpenFinish(bool _t1);
    void doMemInfoMin();
    void doDebugMemInfo(int _t1);
    void on_home_clicked();
    void on_build_clicked();
    void on_settings_clicked();
    void on_filament_clicked();
    void on_calibration_clicked();
    void on_info_clicked();
    void updateStatusBarInfo();
    void slot_usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
    void slot_ethNotifyEvent(QString _t1, dev_action_t _t2);
    void slot_cameraNotifyEvent(dev_action_t _t1);
    void testPrint();
    void startCamera();
    void slot_connected();
    void slot_disconnected();
    void slot_changePrinterName();
    void checkRocoveryPrint();
    void checkAppTip();
    void recoveryPrintHeating();
    void doPowerOff();
    void setPaValue(QString _t1, QString _t2);
    void showScanner();
    void doShowHome();
    void goHome();
    void on_top_bed_clicked();
    void on_top_bed_pressed();
    void on_top_bed_released();
    void on_btnChinese_pressed();
    void on_btnEnglish_pressed();
    void on_btnJapanese_pressed();
    void on_btnGerman_pressed();
    void on_btnFrence_pressed();
    void on_btnSpanish_pressed();
    void on_btnKorean_pressed();
    void on_btnItaliano_pressed();
    void on_btnChinese_clicked();
    void on_btnEnglish_clicked();
    void on_btnJapanese_clicked();
    void on_btnGerman_clicked();
    void on_btnFrence_clicked();
    void on_btnSpanish_clicked();
    void on_btnKorean_clicked();
    void on_btnItaliano_clicked();
    void on_btnPortuguese_clicked();
    void on_btnPortuguese_pressed();
    void on_btnTurkish_clicked();
    void on_btnTurkish_pressed();
    void on_btnRussian_clicked();
    void on_btnRussian_pressed();
    void on_btnChineseTra_clicked();
    void on_btnChineseTra_pressed();
    void on_btnPolish_clicked();
    void on_btnPolish_pressed();
    void on_Next_clicked();
    void on_drop_clicked();
    void doGuiderTranlate();
    void showGuiderStart();
    void on_paValue_clicked();
    void doVideoTimeOut();
    void doSetCameraStatus(bool _t1);
    void doStartOrcaServer();
    void cameraOpenDelay();
    void doCameraErrorReopen();
    void doShowOpenCameraError();
    void doUpdateLedStatus();
    void orcaStartDownload(QString _t1, QString _t2, bool _t3);
};

// ADDRESS: FIRMWAREEXE 0x00266894
// SYMBOL: _ZN10MainWindow18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        MainWindow *_t = static_cast<MainWindow *>(_o);
        switch (_id) {
        case 0: _t->emitShowLcdProtect(); break;
        case 1: _t->emitMemInfoMin(); break;
        case 2: _t->emitDebugMemInfo((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->sig_updateLedStatus(); break;
        case 4: _t->sig_errorCancelPrint(); break;
        case 5: _t->sig_usbUnmount(); break;
        case 6: _t->sig_insertEthernet(); break;
        case 7: _t->sig_startUpConnectWifi(); break;
        case 8: _t->ethNotifyEvent((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< dev_action_t(*)>(_a[2]))); break;
        case 9: _t->sig_showHome(); break;
        case 10: _t->guiderTranlate(); break;
        case 11: _t->emitReadyKlipper(); break;
        case 12: _t->emitErrorKlipper((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 13: _t->emitOpenCameraError(); break;
        case 14: _t->emitFacadeOpenFinish((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 15: _t->sigCameraOpFinished((*reinterpret_cast< bool(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 16: _t->emitEndUncompress((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 17: _t->emitUncompressFinishedPrint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< int(*)>(_a[4]))); break;
        case 18: _t->delayNotifyWanBind(); break;
        case 19: _t->doNotifyWanBind(); break;
        case 20: _t->showLcdProtect(); break;
        case 21: _t->slotEndUncompress((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 22: _t->doSetMainWindowButtonEnable((*reinterpret_cast< bool(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4])), (*reinterpret_cast< bool(*)>(_a[5])), (*reinterpret_cast< bool(*)>(_a[6]))); break;
        case 23: _t->uncompressFinishedPrint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< int(*)>(_a[4]))); break;
        case 24: _t->doPrintPauseToMain(); break;
        case 25: _t->doPintBuildToMain(); break;
        case 26: _t->doShowSerialError((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 27: _t->findTheLatestFirmware(); break;
        case 28: _t->cloudConnectedSuccessful(); break;
        case 29: _t->cloudProgressShow((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 30: _t->cloudProgressClose(); break;
        case 31: _t->appProgressShow((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        case 32: _t->dialogOneButtonShow((*reinterpret_cast< Icon_Type(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 33: _t->slot_ThreadM23((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3])), (*reinterpret_cast< bool(*)>(_a[4]))); break;
        case 34: _t->slot_getShotPictureFromFlash(); break;
        case 35: _t->showCloudDownloadProgress(); break;
        case 36: _t->dialogUpdateProcess((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 37: _t->printerOSRegisterSuccessful(); break;
        case 38: _t->printerOSAllocRegCodeSuccessful(); break;
        case 39: _t->doChangeUserName(); break;
        case 40: _t->slotConnectLost(); break;
        case 41: _t->doChangeUserThum(); break;
        case 42: _t->doClearUserThum(); break;
        case 43: _t->doExistOut(); break;
        case 44: _t->doMainFlashMachineInfo(); break;
        case 45: _t->doMainAppDisconnect(); break;
        case 46: _t->doMainAppDisconnectFailed(); break;
        case 47: _t->doRetryTimes((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 48: _t->doRegTimeOut(); break;
        case 49: _t->doMainNimConnected(); break;
        case 50: _t->doMainNimLoginFailed(); break;
        case 51: _t->slotsystemNoticeMsg((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 52: _t->slotPrivateNoticeMsg((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 53: _t->doCloudSliceQueueStart((*reinterpret_cast< std::string(*)>(_a[1])), (*reinterpret_cast< int(*)>(_a[2]))); break;
        case 54: _t->doCloudSliceStart((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 55: _t->doCloudSliceQueueUpdate((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 56: _t->doCloudSliceProgressUpdate((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 57: _t->doCloudSliceCancelSlice((*reinterpret_cast< std::string(*)>(_a[1]))); break;
        case 58: _t->doCloudSliceEnd(); break;
        case 59: _t->doCloudSliceCompleted(); break;
        case 60: _t->doDeviceCancelSlice(); break;
        case 61: _t->slotClose(); break;
        case 62: _t->showDynamicWaitingDialog((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 63: _t->hideDynamicWaitingDialog(); break;
        case 64: _t->connectEthSuccess(); break;
        case 65: _t->checkWifiSuccess((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 66: _t->connectWifiSuccess(); break;
        case 67: _t->connectWifiFailed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 68: _t->connectWifiDisconnect((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 69: _t->checkWifiDisconnect(); break;
        case 70: _t->slotWifiNoNet((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 71: { int _r = _t->openCamera();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 72: _t->closeCamera(); break;
        case 73: { int _r = _t->doOpenCameraSync();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = _r; }  break;
        case 74: _t->doCloseCameraSync(); break;
        case 75: { bool _r = _t->isCameraOpBusy();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 76: _t->cameraOpFinished((*reinterpret_cast< bool(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 77: _t->firstMainShow(); break;
        case 78: _t->doReadyKlipper(); break;
        case 79: _t->doErrorKlipper((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 80: _t->checkSendCmd(); break;
        case 81: _t->slotFacadeOpenFinish((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 82: _t->doMemInfoMin(); break;
        case 83: _t->doDebugMemInfo((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 84: _t->on_home_clicked(); break;
        case 85: _t->on_build_clicked(); break;
        case 86: _t->on_settings_clicked(); break;
        case 87: _t->on_filament_clicked(); break;
        case 88: _t->on_calibration_clicked(); break;
        case 89: _t->on_info_clicked(); break;
        case 90: _t->updateStatusBarInfo(); break;
        case 91: _t->slot_usbNotifyEvent((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< dev_action_t(*)>(_a[2])), (*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 92: _t->slot_ethNotifyEvent((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< dev_action_t(*)>(_a[2]))); break;
        case 93: _t->slot_cameraNotifyEvent((*reinterpret_cast< dev_action_t(*)>(_a[1]))); break;
        case 94: _t->testPrint(); break;
        case 95: _t->startCamera(); break;
        case 96: _t->slot_connected(); break;
        case 97: _t->slot_disconnected(); break;
        case 98: _t->slot_changePrinterName(); break;
        case 99: _t->checkRocoveryPrint(); break;
        case 100: _t->checkAppTip(); break;
        case 101: _t->recoveryPrintHeating(); break;
        case 102: _t->doPowerOff(); break;
        case 103: _t->setPaValue((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 104: _t->showScanner(); break;
        case 105: _t->doShowHome(); break;
        case 106: _t->goHome(); break;
        case 107: _t->on_top_bed_clicked(); break;
        case 108: _t->on_top_bed_pressed(); break;
        case 109: _t->on_top_bed_released(); break;
        case 110: _t->on_btnChinese_pressed(); break;
        case 111: _t->on_btnEnglish_pressed(); break;
        case 112: _t->on_btnJapanese_pressed(); break;
        case 113: _t->on_btnGerman_pressed(); break;
        case 114: _t->on_btnFrence_pressed(); break;
        case 115: _t->on_btnSpanish_pressed(); break;
        case 116: _t->on_btnKorean_pressed(); break;
        case 117: _t->on_btnItaliano_pressed(); break;
        case 118: _t->on_btnChinese_clicked(); break;
        case 119: _t->on_btnEnglish_clicked(); break;
        case 120: _t->on_btnJapanese_clicked(); break;
        case 121: _t->on_btnGerman_clicked(); break;
        case 122: _t->on_btnFrence_clicked(); break;
        case 123: _t->on_btnSpanish_clicked(); break;
        case 124: _t->on_btnKorean_clicked(); break;
        case 125: _t->on_btnItaliano_clicked(); break;
        case 126: _t->on_btnPortuguese_clicked(); break;
        case 127: _t->on_btnPortuguese_pressed(); break;
        case 128: _t->on_btnTurkish_clicked(); break;
        case 129: _t->on_btnTurkish_pressed(); break;
        case 130: _t->on_btnRussian_clicked(); break;
        case 131: _t->on_btnRussian_pressed(); break;
        case 132: _t->on_btnChineseTra_clicked(); break;
        case 133: _t->on_btnChineseTra_pressed(); break;
        case 134: _t->on_btnPolish_clicked(); break;
        case 135: _t->on_btnPolish_pressed(); break;
        case 136: _t->on_Next_clicked(); break;
        case 137: _t->on_drop_clicked(); break;
        case 138: _t->doGuiderTranlate(); break;
        case 139: _t->showGuiderStart(); break;
        case 140: _t->on_paValue_clicked(); break;
        case 141: _t->doVideoTimeOut(); break;
        case 142: _t->doSetCameraStatus((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 143: _t->doStartOrcaServer(); break;
        case 144: _t->cameraOpenDelay(); break;
        case 145: _t->doCameraErrorReopen(); break;
        case 146: _t->doShowOpenCameraError(); break;
        case 147: _t->doUpdateLedStatus(); break;
        case 148: _t->orcaStartDownload((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< QString(*)>(_a[2])), (*reinterpret_cast< bool(*)>(_a[3]))); break;
        default: ;
        }
    }
}

void MainWindow::emitShowLcdProtect() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
void MainWindow::emitMemInfoMin() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
void MainWindow::emitDebugMemInfo(int _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
void MainWindow::sig_updateLedStatus() { QMetaObject::activate(this, &staticMetaObject, 3, 0); }
void MainWindow::sig_errorCancelPrint() { QMetaObject::activate(this, &staticMetaObject, 4, 0); }
void MainWindow::sig_usbUnmount() { QMetaObject::activate(this, &staticMetaObject, 5, 0); }
void MainWindow::sig_insertEthernet() { QMetaObject::activate(this, &staticMetaObject, 6, 0); }
void MainWindow::sig_startUpConnectWifi() { QMetaObject::activate(this, &staticMetaObject, 7, 0); }
void MainWindow::ethNotifyEvent(QString _t1, dev_action_t _t2) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}
void MainWindow::sig_showHome() { QMetaObject::activate(this, &staticMetaObject, 9, 0); }
void MainWindow::guiderTranlate() { QMetaObject::activate(this, &staticMetaObject, 10, 0); }
void MainWindow::emitReadyKlipper() { QMetaObject::activate(this, &staticMetaObject, 11, 0); }
void MainWindow::emitErrorKlipper(QString _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}
void MainWindow::emitOpenCameraError() { QMetaObject::activate(this, &staticMetaObject, 13, 0); }
void MainWindow::emitFacadeOpenFinish(bool _t1) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
}
void MainWindow::sigCameraOpFinished(bool _t1, bool _t2) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
}
void MainWindow::emitEndUncompress(QString _t1, bool _t2, bool _t3, bool _t4) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
}
void MainWindow::emitUncompressFinishedPrint(QString _t1, bool _t2, bool _t3, int _t4) {
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
}
