#ifndef REBREW_SCAFFOLD_MAINWINDOW_H
#define REBREW_SCAFFOLD_MAINWINDOW_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d47fc) & vtable (_ZTV @ 0x003d4808)
class MainWindow : public QMainWindow /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d2c20, super=QMainWindow)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: emitShowLcdProtect()
    //   signal: emitMemInfoMin()
    //   signal: emitDebugMemInfo(int)
    //   signal: sig_updateLedStatus()
    //   signal: sig_errorCancelPrint()
    //   signal: sig_usbUnmount()
    //   signal: sig_insertEthernet()
    //   signal: sig_startUpConnectWifi()
    //   signal: ethNotifyEvent(QString,dev_action_t)
    //   signal: sig_showHome()
    //   signal: guiderTranlate()
    //   signal: emitReadyKlipper()
    //   signal: emitErrorKlipper(QString)
    //   signal: emitOpenCameraError()
    //   signal: emitFacadeOpenFinish(bool)
    //   signal: sigCameraOpFinished(bool,bool)
    //   signal: emitEndUncompress(QString,bool,bool,bool)
    //   signal: emitUncompressFinishedPrint(QString,bool,bool,int)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   delayNotifyWanBind()
    //   slot:   doNotifyWanBind()
    //   slot:   showLcdProtect()
    //   slot:   slotEndUncompress(QString,bool,bool,bool)
    //   slot:   doSetMainWindowButtonEnable(bool,bool,bool,bool,bool,bool)
    //   slot:   uncompressFinishedPrint(QString,bool,bool,int)
    //   slot:   doPrintPauseToMain()
    //   slot:   doPintBuildToMain()
    //   slot:   doShowSerialError(QString,QString,bool)
    //   slot:   findTheLatestFirmware()
    //   slot:   cloudConnectedSuccessful()
    //   slot:   cloudProgressShow(QString,QString,bool)
    //   slot:   cloudProgressClose()
    //   slot:   appProgressShow(QString,QString,bool)
    //   slot:   dialogOneButtonShow(Icon_Type,QString)
    //   slot:   slot_ThreadM23(QString,bool,bool,bool)
    //   slot:   slot_getShotPictureFromFlash()
    //   slot:   showCloudDownloadProgress()
    //   slot:   dialogUpdateProcess(int)
    //   slot:   printerOSRegisterSuccessful()
    //   slot:   printerOSAllocRegCodeSuccessful()
    //   slot:   doChangeUserName()
    //   slot:   slotConnectLost()
    //   slot:   doChangeUserThum()
    //   slot:   doClearUserThum()
    //   slot:   doExistOut()
    //   slot:   doMainFlashMachineInfo()
    //   slot:   doMainAppDisconnect()
    //   slot:   doMainAppDisconnectFailed()
    //   slot:   doRetryTimes(int)
    //   slot:   doRegTimeOut()
    //   slot:   doMainNimConnected()
    //   slot:   doMainNimLoginFailed()
    //   slot:   slotsystemNoticeMsg(QString,QString)
    //   slot:   slotPrivateNoticeMsg(QString,QString,QString)
    //   slot:   doCloudSliceQueueStart(std::string,int)
    //   slot:   doCloudSliceStart(std::string)
    //   slot:   doCloudSliceQueueUpdate(int)
    //   slot:   doCloudSliceProgressUpdate(int)
    //   slot:   doCloudSliceCancelSlice(std::string)
    //   slot:   doCloudSliceEnd()
    //   slot:   doCloudSliceCompleted()
    //   slot:   doDeviceCancelSlice()
    //   slot:   slotClose()
    //   slot:   showDynamicWaitingDialog(QString)
    //   slot:   hideDynamicWaitingDialog()
    //   slot:   connectEthSuccess()
    //   slot:   checkWifiSuccess(QString)
    //   slot:   connectWifiSuccess()
    //   slot:   connectWifiFailed(QString)
    //   slot:   connectWifiDisconnect(QString)
    //   slot:   checkWifiDisconnect()
    //   slot:   slotWifiNoNet(bool)
    //   slot:   openCamera()
    //   slot:   closeCamera()
    //   slot:   doOpenCameraSync()
    //   slot:   doCloseCameraSync()
    //   slot:   isCameraOpBusy()
    //   slot:   cameraOpFinished(bool,bool)
    //   slot:   firstMainShow()
    //   slot:   doReadyKlipper()
    //   slot:   doErrorKlipper(QString)
    //   slot:   checkSendCmd()
    //   slot:   slotFacadeOpenFinish(bool)
    //   slot:   doMemInfoMin()
    //   slot:   doDebugMemInfo(int)
    //   slot:   on_home_clicked()
    //   slot:   on_build_clicked()
    //   slot:   on_settings_clicked()
    //   slot:   on_filament_clicked()
    //   slot:   on_calibration_clicked()
    //   slot:   on_info_clicked()
    //   slot:   updateStatusBarInfo()
    //   slot:   slot_usbNotifyEvent(QString,dev_action_t,QString)
    //   slot:   slot_ethNotifyEvent(QString,dev_action_t)
    //   slot:   slot_cameraNotifyEvent(dev_action_t)
    //   slot:   testPrint()
    //   slot:   startCamera()
    //   slot:   slot_connected()
    //   slot:   slot_disconnected()
    //   slot:   slot_changePrinterName()
    //   slot:   checkRocoveryPrint()
    //   slot:   checkAppTip()
    //   slot:   recoveryPrintHeating()
    //   slot:   doPowerOff()
    //   slot:   setPaValue(QString,QString)
    //   slot:   showScanner()
    //   slot:   doShowHome()
    //   slot:   goHome()
    //   slot:   on_top_bed_clicked()
    //   slot:   on_top_bed_pressed()
    //   slot:   on_top_bed_released()
    //   slot:   on_btnChinese_pressed()
    //   slot:   on_btnEnglish_pressed()
    //   slot:   on_btnJapanese_pressed()
    //   slot:   on_btnGerman_pressed()
    //   slot:   on_btnFrence_pressed()
    //   slot:   on_btnSpanish_pressed()
    //   slot:   on_btnKorean_pressed()
    //   slot:   on_btnItaliano_pressed()
    //   slot:   on_btnChinese_clicked()
    //   slot:   on_btnEnglish_clicked()
    //   slot:   on_btnJapanese_clicked()
    //   slot:   on_btnGerman_clicked()
    //   slot:   on_btnFrence_clicked()
    //   slot:   on_btnSpanish_clicked()
    //   slot:   on_btnKorean_clicked()
    //   slot:   on_btnItaliano_clicked()
    //   slot:   on_btnPortuguese_clicked()
    //   slot:   on_btnPortuguese_pressed()
    //   slot:   on_btnTurkish_clicked()
    //   slot:   on_btnTurkish_pressed()
    //   slot:   on_btnRussian_clicked()
    //   slot:   on_btnRussian_pressed()
    //   slot:   on_btnChineseTra_clicked()
    //   slot:   on_btnChineseTra_pressed()
    //   slot:   on_btnPolish_clicked()
    //   slot:   on_btnPolish_pressed()
    //   slot:   on_Next_clicked()
    //   slot:   on_drop_clicked()
    //   slot:   doGuiderTranlate()
    //   slot:   showGuiderStart()
    //   slot:   on_paValue_clicked()
    //   slot:   doVideoTimeOut()
    //   slot:   doSetCameraStatus(bool)
    //   slot:   doStartOrcaServer()
    //   slot:   cameraOpenDelay()
    //   slot:   doCameraErrorReopen()
    //   slot:   doShowOpenCameraError()
    //   slot:   doUpdateLedStatus()
    //   slot:   orcaStartDownload(QString,QString,bool)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002666a0: MainWindow::metaObject() const
    // slot[ 1] @ 0x00267918: MainWindow::qt_metacast(char const*)
    // slot[ 2] @ 0x00267944: MainWindow::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00048ee8: MainWindow::~MainWindow()
    // slot[ 4] @ 0x00049130: MainWindow::~MainWindow()
    // slot[ 5] @ 0x0002ec3c: QMainWindow::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00030cb4: QWidget::setVisible(bool)
    // slot[14] @ 0x0002f938: QWidget::sizeHint() const
    // slot[15] @ 0x0002f9a8: QWidget::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x0002f1f0: QWidget::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0002fb58: QWidget::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031280: QWidget::closeEvent(QCloseEvent*)
    // slot[33] @ 0x000310fc: QMainWindow::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x0002e8c4: QWidget::showEvent(QShowEvent*)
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
    // slot[54] @ 0x00030ccc: QMainWindow::createPopupMenu()

    // --- Discovered methods (.symtab) ---
    // 0x00044910 (8 B) _ZN10MainWindow18mainUploadFileListEv
    //   MainWindow::mainUploadFileList();
    // 0x00044918 (78 B) _ZN10MainWindow12errorKlipperE7QString
    //   MainWindow::errorKlipper(QString);
    // 0x00044968 (116 B) _ZN10MainWindow14doErrorKlipperE7QString
    //   MainWindow::doErrorKlipper(QString);
    // 0x000449dc (2 B) _ZN10MainWindow9testPrintEv
    //   MainWindow::testPrint();
    // 0x000449e0 (168 B) _ZN10MainWindow17guiderPrintResultEb
    //   MainWindow::guiderPrintResult(bool);
    // 0x00044a88 (216 B) _ZN10MainWindow20guiderDropPrintLevelEv
    //   MainWindow::guiderDropPrintLevel();
    // 0x00044b60 (276 B) _ZN10MainWindow11checkAppTipEv
    //   MainWindow::checkAppTip();
    // 0x00044c74 (36 B) _ZN10MainWindow6goHomeEv
    //   MainWindow::goHome();
    // 0x00044c98 (22 B) _ZN10MainWindow15stopRealPthreadEv
    //   MainWindow::stopRealPthread();
    // 0x00044cb0 (108 B) _ZN10MainWindow14initFanRunInfoEv
    //   MainWindow::initFanRunInfo();
    // 0x00044d1c (298 B) _ZN10MainWindow10setPaValueE7QStringS0_
    //   MainWindow::setPaValue(QString, QString);
    // 0x00044e48 (74 B) _ZN10MainWindow12getErrorCodeEv
    //   MainWindow::getErrorCode();
    // 0x00044e94 (12 B) _ZN10MainWindow12resetIsErrorEv
    //   MainWindow::resetIsError();
    // 0x00044ea0 (8 B) _ZN10MainWindow16setPrintTimeUsedEi
    //   MainWindow::setPrintTimeUsed(int);
    // 0x00044ea8 (6 B) _ZN10MainWindow17setPrintBuildTimeEi
    //   MainWindow::setPrintBuildTime(int);
    // 0x00044eb0 (370 B) _ZN10MainWindow14setPrinterNameEv
    //   MainWindow::setPrinterName();
    // 0x00045024 (132 B) _ZN10MainWindow18setWifiNoNetStatusEb
    //   MainWindow::setWifiNoNetStatus(bool);
    // 0x000450a8 (132 B) _ZN10MainWindow18getWifiNoNetStatusEv
    //   MainWindow::getWifiNoNetStatus();
    // 0x0004512c (6 B) _ZN10MainWindow22getNozzleRightRealTempEv
    //   MainWindow::getNozzleRightRealTemp();
    // 0x00045134 (6 B) _ZN10MainWindow24getNozzleRightTargetTempEv
    //   MainWindow::getNozzleRightTargetTemp();
    // 0x0004513c (6 B) _ZN10MainWindow14getWeightValueEv
    //   MainWindow::getWeightValue();
    // 0x00045144 (6 B) _ZN10MainWindow12getTvocValueEv
    //   MainWindow::getTvocValue();
    // 0x0004514c (6 B) _ZN10MainWindow14getBedRealTempEv
    //   MainWindow::getBedRealTemp();
    // 0x00045154 (6 B) _ZN10MainWindow16getBedTargetTempEv
    //   MainWindow::getBedTargetTemp();
    // 0x0004515c (12 B) _ZN10MainWindow23mainAppFastUpdateStatusEv
    //   MainWindow::mainAppFastUpdateStatus();
    // 0x00045168 (26 B) _ZN10MainWindow20getMainMachineStatusEv
    //   MainWindow::getMainMachineStatus();
    // 0x00045184 (30 B) _ZN10MainWindow11setMoveModeE9Move_Mode
    //   MainWindow::setMoveMode(Move_Mode);
    // 0x000451a4 (28 B) _ZN10MainWindow11getMoveModeEv
    //   MainWindow::getMoveMode();
    // 0x000451c0 (18 B) _ZN10MainWindow15slotConnectLostEv
    //   MainWindow::slotConnectLost();
    // 0x000451d4 (470 B) _ZN10MainWindow19slotsystemNoticeMsgE7QStringS0_
    //   MainWindow::slotsystemNoticeMsg(QString, QString);
    // 0x000453ac (264 B) _ZN10MainWindow20slotPrivateNoticeMsgE7QStringS0_S0_
    //   MainWindow::slotPrivateNoticeMsg(QString, QString, QString);
    // 0x000454b4 (360 B) _ZN10MainWindow9slotCloseEv
    //   MainWindow::slotClose();
    // 0x0004561c (12 B) _ZN10MainWindow18mainStartAppClientEv
    //   MainWindow::mainStartAppClient();
    // 0x00045628 (20 B) _ZN10MainWindow24mainAppCloseFromQrencodeEv
    //   MainWindow::mainAppCloseFromQrencode();
    // 0x0004563c (296 B) _ZN10MainWindow25doMainAppDisconnectFailedEv
    //   MainWindow::doMainAppDisconnectFailed();
    // 0x00045764 (4 B) _ZN10MainWindow18doFacadeOpenFinishEb
    //   MainWindow::doFacadeOpenFinish(bool);
    // 0x00045768 (66 B) _ZN10MainWindow17sendRtmpH264FrameEPhi
    //   MainWindow::sendRtmpH264Frame(unsigned char*, int);
    // 0x000457ac (4 B) _ZN10MainWindow16cameraOpFinishedEbb
    //   MainWindow::cameraOpFinished(bool, bool);
    // 0x000457b0 (28 B) _ZN10MainWindow14isCameraOpBusyEv
    //   MainWindow::isCameraOpBusy();
    // 0x000457cc (8 B) _ZN10MainWindow15cameraOpenDelayEv
    //   MainWindow::cameraOpenDelay();
    // 0x000457d4 (104 B) _ZN10MainWindow20startOpenShotPictureEv
    //   MainWindow::startOpenShotPicture();
    // 0x0004583c (76 B) _ZN10MainWindow15startPolarCloudEv
    //   MainWindow::startPolarCloud();
    // 0x00045888 (18 B) _ZN10MainWindow19dialogUpdateProcessEi
    //   MainWindow::dialogUpdateProcess(int);
    // 0x0004589c (14 B) _ZN10MainWindow22slot_changePrinterNameEv
    //   MainWindow::slot_changePrinterName();
    // 0x000458ac (24 B) _ZN10MainWindow24hideDynamicWaitingDialogEv
    //   MainWindow::hideDynamicWaitingDialog();
    // 0x000458c4 (132 B) _ZN10MainWindow18setLocalPrintJobIdESs
    //   MainWindow::setLocalPrintJobId(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00045948 (1402 B) _ZN10MainWindow21findTheLatestFirmwareEv
    //   MainWindow::findTheLatestFirmware();
    // 0x00045ec4 (476 B) _ZN10MainWindow31printerOSAllocRegCodeSuccessfulEv
    //   MainWindow::printerOSAllocRegCodeSuccessful();
    // 0x000460a0 (152 B) _ZN10MainWindow25showCloudDownloadProgressEv
    //   MainWindow::showCloudDownloadProgress();
    // 0x00046138 (12 B) _ZN10MainWindow17mainClearAppJobIdEv
    //   MainWindow::mainClearAppJobId();
    // 0x00046144 (2 B) _ZN10MainWindow28slot_getShotPictureFromFlashEv
    //   MainWindow::slot_getShotPictureFromFlash();
    // 0x00046148 (32 B) _ZN10MainWindow16getHomeCompletedEv
    //   MainWindow::getHomeCompleted();
    // 0x00046168 (40 B) _ZN10MainWindow17doUpdateLedStatusEv
    //   MainWindow::doUpdateLedStatus();
    // 0x00046190 (28 B) _ZN10MainWindow10getOpenLedEv
    //   MainWindow::getOpenLed();
    // 0x000461ac (30 B) _ZN10MainWindow14setNetworkTypeE11NetworkType
    //   MainWindow::setNetworkType(NetworkType);
    // 0x000461cc (28 B) _ZN10MainWindow14getNetworkTypeEv
    //   MainWindow::getNetworkType();
    // 0x000461e8 (28 B) _ZN10MainWindow23getPrinterStatusManagerEv
    //   MainWindow::getPrinterStatusManager();
    // 0x00046204 (104 B) _ZN10MainWindow16mainClostHostpodEv
    //   MainWindow::mainClostHostpod();
    // 0x0004626c (126 B) _ZN10MainWindow20setMainJustNetworkIpESs
    //   MainWindow::setMainJustNetworkIp(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x000462ec (74 B) _ZN10MainWindow16getMainNetworkIpEv
    //   MainWindow::getMainNetworkIp();
    // 0x00046338 (222 B) _ZN10MainWindow23getNetworkConnectStatusEv
    //   MainWindow::getNetworkConnectStatus();
    // 0x00046418 (186 B) _ZN10MainWindow12doRetryTimesEi
    //   MainWindow::doRetryTimes(int);
    // 0x000464d4 (30 B) _ZN10MainWindow15setExtruderTypeE12ExtruderType
    //   MainWindow::setExtruderType(ExtruderType);
    // 0x000464f4 (2 B) _ZN10MainWindow16updateMainwindowEv
    //   MainWindow::updateMainwindow();
    // 0x000464f8 (134 B) _ZN10MainWindow14doDebugMemInfoEi
    //   MainWindow::doDebugMemInfo(int);
    // 0x00046580 (26 B) _ZN10MainWindow11clearNimLogEv
    //   MainWindow::clearNimLog();
    // 0x0004659c (8 B) _ZN10MainWindow16resetPrintStatusEv
    //   MainWindow::resetPrintStatus();
    // 0x000465a4 (2 B) _ZN10MainWindow17updatePrinterNameEv
    //   MainWindow::updatePrinterName();
    // 0x000465a8 (22 B) _ZN10MainWindow20setOperationFilamentEb
    //   MainWindow::setOperationFilament(bool);
    // 0x000465c0 (138 B) _ZN10MainWindow22getEnableWhenWaitMovieERbS0_S0_S0_S0_S0_
    //   MainWindow::getEnableWhenWaitMovie(bool&, bool&, bool&, bool&, bool&, bool&);
    // 0x0004664c (2 B) _ZN10MainWindow18on_top_bed_clickedEv
    //   MainWindow::on_top_bed_clicked();
    // 0x00046650 (2 B) _ZN10MainWindow18on_top_bed_pressedEv
    //   MainWindow::on_top_bed_pressed();
    // 0x00046654 (2 B) _ZN10MainWindow19on_top_bed_releasedEv
    //   MainWindow::on_top_bed_released();
    // 0x00046658 (1298 B) _ZN10MainWindow18guiderInitLanguageEv
    //   MainWindow::guiderInitLanguage();
    // 0x00046b6c (126 B) _ZN10MainWindow16showGuiderWidgetEv
    //   MainWindow::showGuiderWidget();
    // 0x00046bec (542 B) _ZN10MainWindow21on_btnChinese_pressedEv
    //   MainWindow::on_btnChinese_pressed();
    // 0x00046e0c (542 B) _ZN10MainWindow21on_btnEnglish_pressedEv
    //   MainWindow::on_btnEnglish_pressed();
    // 0x0004702c (542 B) _ZN10MainWindow22on_btnJapanese_pressedEv
    //   MainWindow::on_btnJapanese_pressed();
    // 0x0004724c (542 B) _ZN10MainWindow20on_btnGerman_pressedEv
    //   MainWindow::on_btnGerman_pressed();
    // 0x0004746c (542 B) _ZN10MainWindow20on_btnFrence_pressedEv
    //   MainWindow::on_btnFrence_pressed();
    // 0x0004768c (542 B) _ZN10MainWindow21on_btnSpanish_pressedEv
    //   MainWindow::on_btnSpanish_pressed();
    // 0x000478ac (542 B) _ZN10MainWindow20on_btnKorean_pressedEv
    //   MainWindow::on_btnKorean_pressed();
    // 0x00047acc (542 B) _ZN10MainWindow22on_btnItaliano_pressedEv
    //   MainWindow::on_btnItaliano_pressed();
    // 0x00047cec (542 B) _ZN10MainWindow24on_btnPortuguese_pressedEv
    //   MainWindow::on_btnPortuguese_pressed();
    // 0x00047f0c (542 B) _ZN10MainWindow21on_btnTurkish_pressedEv
    //   MainWindow::on_btnTurkish_pressed();
    // 0x0004812c (542 B) _ZN10MainWindow21on_btnRussian_pressedEv
    //   MainWindow::on_btnRussian_pressed();
    // 0x0004834c (542 B) _ZN10MainWindow24on_btnChineseTra_pressedEv
    //   MainWindow::on_btnChineseTra_pressed();
    // 0x0004856c (542 B) _ZN10MainWindow20on_btnPolish_pressedEv
    //   MainWindow::on_btnPolish_pressed();
    // 0x0004878c (86 B) _ZN10MainWindow15on_Next_clickedEv
    //   MainWindow::on_Next_clicked();
    // 0x000487e4 (58 B) _ZN10MainWindow15showGuiderStartEv
    //   MainWindow::showGuiderStart();
    // 0x00048820 (222 B) _ZN10MainWindow16doGuiderTranlateEv
    //   MainWindow::doGuiderTranlate();
    // 0x00048900 (240 B) _ZN10MainWindow18on_paValue_clickedEv
    //   MainWindow::on_paValue_clicked();
    // 0x000489f0 (324 B) _ZN10MainWindow22mainDoCircleFanControlESsSs
    //   MainWindow::mainDoCircleFanControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00048b34 (74 B) _ZN10MainWindow16getPrintFileNameEv
    //   MainWindow::getPrintFileName();
    // 0x00048b80 (36 B) _ZN10MainWindow16setPrintFileNameE7QString
    //   MainWindow::setPrintFileName(QString);
    // 0x00048ba4 (836 B) _ZN10MainWindow22getLatestVersionNumberER7QString
    //   MainWindow::getLatestVersionNumber(QString&);
    // 0x00048ee8 (576 B) _ZN10MainWindowD1Ev
    //   MainWindow::~MainWindow();
    // 0x00048ee8 (576 B) _ZN10MainWindowD2Ev
    //   MainWindow::~MainWindow();
    // 0x00049128 (8 B) _ZThn8_N10MainWindowD1Ev
    //   non-virtual thunk to MainWindow::~MainWindow();
    // 0x00049130 (18 B) _ZN10MainWindowD0Ev
    //   MainWindow::~MainWindow();
    // 0x00049144 (8 B) _ZThn8_N10MainWindowD0Ev
    //   non-virtual thunk to MainWindow::~MainWindow();
    // 0x0004914c (308 B) _ZN10MainWindow13firstMainShowEv
    //   MainWindow::firstMainShow();
    // 0x00049280 (532 B) _ZN10MainWindow9detectMcuEv
    //   MainWindow::detectMcu();
    // 0x00049494 (480 B) _ZN10MainWindow16detectTmpPrinterEv
    //   MainWindow::detectTmpPrinter();
    // 0x00049674 (208 B) _ZN10MainWindow12readyKlipperEv
    //   MainWindow::readyKlipper();
    // 0x00049764 (220 B) _ZN10MainWindow14doReadyKlipperEv
    //   MainWindow::doReadyKlipper();
    // 0x00049840 (208 B) _ZN10MainWindow15lowerLcdDisplayEv
    //   MainWindow::lowerLcdDisplay();
    // 0x00049910 (316 B) _ZN10MainWindow14showLcdProtectEv
    //   MainWindow::showLcdProtect();
    // 0x00049a4c (200 B) _ZN10MainWindow16higherLcdDisplayEv
    //   MainWindow::higherLcdDisplay();
    // 0x00049b14 (496 B) _ZN10MainWindow10doPowerOffEv
    //   MainWindow::doPowerOff();
    // 0x00049d04 (2106 B) _ZN10MainWindow18checkRocoveryPrintEv
    //   MainWindow::checkRocoveryPrint();
    // 0x0004a540 (564 B) _ZN10MainWindow9initTimerEv
    //   MainWindow::initTimer();
    // 0x0004a774 (272 B) _ZN10MainWindow18initFilamentDetectEv
    //   MainWindow::initFilamentDetect();
    // 0x0004a884 (300 B) _ZN10MainWindow18initClearEthStatusEv
    //   MainWindow::initClearEthStatus();
    // 0x0004a9b0 (312 B) _ZN10MainWindow16initSerialObjectEv
    //   MainWindow::initSerialObject();
    // 0x0004aae8 (196 B) _ZN10MainWindow12setErrorCodeE7QString
    //   MainWindow::setErrorCode(QString);
    // 0x0004abac (2262 B) _ZN10MainWindowC2EP7QWidget
    //   MainWindow::MainWindow(QWidget*);
    // 0x0004abac (2262 B) _ZN10MainWindowC1EP7QWidget
    //   MainWindow::MainWindow(QWidget*);
    // 0x0004b484 (720 B) _ZN10MainWindow17doShowSerialErrorE7QStringS0_b
    //   MainWindow::doShowSerialError(QString, QString, bool);
    // 0x0004b754 (256 B) _ZN10MainWindow20setprintFileIsGxFileEb
    //   MainWindow::setprintFileIsGxFile(bool);
    // 0x0004b854 (240 B) _ZN10MainWindow21setPrintProgressValueEf
    //   MainWindow::setPrintProgressValue(float);
    // 0x0004b944 (260 B) _ZN10MainWindow22setPrintFilamentStatusEb
    //   MainWindow::setPrintFilamentStatus(bool);
    // 0x0004ba48 (280 B) _ZN10MainWindow19checkWifiDisconnectEv
    //   MainWindow::checkWifiDisconnect();
    // 0x0004bb60 (328 B) _ZN10MainWindow17connectWifiFailedE7QString
    //   MainWindow::connectWifiFailed(QString);
    // 0x0004bca8 (240 B) _ZN10MainWindow20setMainMachineStatusE14Machine_Status
    //   MainWindow::setMainMachineStatus(Machine_Status);
    // 0x0004bd98 (144 B) _ZN10MainWindow16setPrinterStatusEbb
    //   MainWindow::setPrinterStatus(bool, bool);
    // 0x0004be28 (248 B) _ZN10MainWindow12startHotPlugEv
    //   MainWindow::startHotPlug();
    // 0x0004bf20 (556 B) _ZN10MainWindow15startFlashPrintEv
    //   MainWindow::startFlashPrint();
    // 0x0004c14c (1706 B) _ZN10MainWindow15startFlashCloudEv
    //   MainWindow::startFlashCloud();
    // 0x0004c7f8 (1244 B) _ZN10MainWindow10mcuVersionEv
    //   MainWindow::mcuVersion();
    // 0x0004ccd4 (2554 B) _ZN10MainWindow8startAppEv
    //   MainWindow::startApp();
    // 0x0004d6d0 (216 B) _ZN10MainWindow22doMainFlashMachineInfoEv
    //   MainWindow::doMainFlashMachineInfo();
    // 0x0004d7a8 (276 B) _ZN10MainWindow16doChangeUserNameEv
    //   MainWindow::doChangeUserName();
    // 0x0004d8bc (276 B) _ZN10MainWindow16doChangeUserThumEv
    //   MainWindow::doChangeUserThum();
    // 0x0004d9d0 (216 B) _ZN10MainWindow15doClearUserThumEv
    //   MainWindow::doClearUserThum();
    // 0x0004daa8 (240 B) _ZN10MainWindow12doRegTimeOutEv
    //   MainWindow::doRegTimeOut();
    // 0x0004db98 (408 B) _ZN10MainWindow10doExistOutEv
    //   MainWindow::doExistOut();
    // 0x0004dd30 (340 B) _ZN10MainWindow24startOrcaServerAlwayOpenEv
    //   MainWindow::startOrcaServerAlwayOpen();
    // 0x0004de84 (456 B) _ZN10MainWindow15doNotifyWanBindEv
    //   MainWindow::doNotifyWanBind();
    // 0x0004e04c (224 B) _ZN10MainWindow18delayNotifyWanBindEv
    //   MainWindow::delayNotifyWanBind();
    // 0x0004e12c (224 B) _ZN10MainWindow20doMainNimLoginFailedEv
    //   MainWindow::doMainNimLoginFailed();
    // 0x0004e20c (164 B) _ZN10MainWindow18doMainNimConnectedEv
    //   MainWindow::doMainNimConnected();
    // 0x0004e2b0 (448 B) _ZN10MainWindow17doStartOrcaServerEv
    //   MainWindow::doStartOrcaServer();
    // 0x0004e470 (344 B) _ZN10MainWindow17orcaStartDownloadE7QStringS0_b
    //   MainWindow::orcaStartDownload(QString, QString, bool);
    // 0x0004e5c8 (296 B) _ZN10MainWindow14stopOrcaServerEv
    //   MainWindow::stopOrcaServer();
    // 0x0004e6f0 (848 B) _ZN10MainWindow14getUrlTimezoneEv
    //   MainWindow::getUrlTimezone();
    // 0x0004ea40 (916 B) _ZN10MainWindow17setSystemTimezoneERKSs
    //   MainWindow::setSystemTimezone(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0004edd4 (1196 B) _ZN10MainWindow25syncSystemTimeByNtpClientEv
    //   MainWindow::syncSystemTimeByNtpClient();
    // 0x0004f280 (332 B) _ZN10MainWindow13ntpSyncThreadEPv
    //   MainWindow::ntpSyncThread(void*);
    // 0x0004f3cc (232 B) _ZN10MainWindow24startNtpSyncAfterNetworkEv
    //   MainWindow::startNtpSyncAfterNetwork();
    // 0x0004f4b4 (1564 B) _ZN10MainWindow13startAiliLiveEv
    //   MainWindow::startAiliLive();
    // 0x0004fad0 (436 B) _ZN10MainWindow21ensureAiliLiveStartedEv
    //   MainWindow::ensureAiliLiveStarted();
    // 0x0004fc84 (204 B) _ZN10MainWindow15openVideoStreamEv
    //   MainWindow::openVideoStream();
    // 0x0004fd50 (224 B) _ZN10MainWindow20slotFacadeOpenFinishEb
    //   MainWindow::slotFacadeOpenFinish(bool);
    // 0x0004fe30 (1188 B) _ZN10MainWindow20doFacadeOpenStreamerEv
    //   MainWindow::doFacadeOpenStreamer();
    // 0x000502e0 (324 B) _ZN10MainWindow16closeVideoStreamEv
    //   MainWindow::closeVideoStream();
    // 0x00050424 (68 B) _ZN10MainWindow17actionVideoStreamESs
    //   MainWindow::actionVideoStream(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00050468 (240 B) _ZN10MainWindow18mainCloseAppClientEb
    //   MainWindow::mainCloseAppClient(bool);
    // 0x00050558 (560 B) _ZN10MainWindow16setMainNetworkIpESs
    //   MainWindow::setMainNetworkIp(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00050788 (3024 B) _ZN10MainWindow14initMainWindowEv
    //   MainWindow::initMainWindow();
    // 0x00051358 (348 B) _ZN10MainWindow21connectWifiDisconnectE7QString
    //   MainWindow::connectWifiDisconnect(QString);
    // 0x000514b4 (284 B) _ZN10MainWindow19doMainAppDisconnectEv
    //   MainWindow::doMainAppDisconnect();
    // 0x000515d0 (608 B) _ZN10MainWindow20doFacadeStopStreamerEv
    //   MainWindow::doFacadeStopStreamer();
    // 0x0005183c (312 B) _ZN10MainWindow19doCameraErrorReopenEv
    //   MainWindow::doCameraErrorReopen();
    // 0x00051974 (168 B) _ZN10MainWindow17doSetCameraStatusEb
    //   MainWindow::doSetCameraStatus(bool);
    // 0x00051a1c (524 B) _ZN10MainWindow14doVideoTimeOutEv
    //   MainWindow::doVideoTimeOut();
    // 0x00051c28 (288 B) _ZN10MainWindow10openCameraEv
    //   MainWindow::openCamera();
    // 0x00051d48 (428 B) _ZN10MainWindow11closeCameraEv
    //   MainWindow::closeCamera();
    // 0x00051ef4 (680 B) _ZN10MainWindow16doOpenCameraSyncEv
    //   MainWindow::doOpenCameraSync();
    // 0x0005219c (316 B) _ZN10MainWindow21doShowOpenCameraErrorEv
    //   MainWindow::doShowOpenCameraError();
    // 0x000522d8 (468 B) _ZN10MainWindow17doCloseCameraSyncEv
    //   MainWindow::doCloseCameraSync();
    // 0x00052580 (200 B) _ZN10MainWindow14startPrinterOsEv
    //   MainWindow::startPrinterOs();
    // 0x00052648 (200 B) _ZN10MainWindow14slot_connectedEv
    //   MainWindow::slot_connected();
    // 0x00052710 (348 B) _ZN10MainWindow24showDynamicWaitingDialogE7QString
    //   MainWindow::showDynamicWaitingDialog(QString);
    // 0x0005286c (1312 B) _ZN10MainWindow20checkFirmwareVersionEv
    //   MainWindow::checkFirmwareVersion();
    // 0x00052d8c (540 B) _ZN10MainWindow16connectNetworkDoEv
    //   MainWindow::connectNetworkDo();
    // 0x00052fa8 (528 B) _ZN10MainWindow17connectEthSuccessEv
    //   MainWindow::connectEthSuccess();
    // 0x000531b8 (204 B) _ZN10MainWindow15startConnectEthEv
    //   MainWindow::startConnectEth();
    // 0x00053284 (1060 B) _ZN10MainWindow18connectWifiSuccessEv
    //   MainWindow::connectWifiSuccess();
    // 0x000536a8 (28 B) _ZN10MainWindow16checkWifiSuccessE7QString
    //   MainWindow::checkWifiSuccess(QString);
    // 0x000536c4 (200 B) _ZN10MainWindow27printerOSRegisterSuccessfulEv
    //   MainWindow::printerOSRegisterSuccessful();
    // 0x0005378c (232 B) _ZN10MainWindow24cloudConnectedSuccessfulEv
    //   MainWindow::cloudConnectedSuccessful();
    // 0x00053874 (368 B) _ZN10MainWindow17cloudProgressShowE7QStringS0_b
    //   MainWindow::cloudProgressShow(QString, QString, bool);
    // 0x000539e4 (536 B) _ZN10MainWindow15appProgressShowE7QStringS0_b
    //   MainWindow::appProgressShow(QString, QString, bool);
    // 0x00053bfc (248 B) _ZN10MainWindow18cloudProgressCloseEv
    //   MainWindow::cloudProgressClose();
    // 0x00053cf4 (224 B) _ZN10MainWindow17slot_disconnectedEv
    //   MainWindow::slot_disconnected();
    // 0x00053dd4 (344 B) _ZN10MainWindow19dialogOneButtonShowE9Icon_Type7QString
    //   MainWindow::dialogOneButtonShow(Icon_Type, QString);
    // 0x00053f2c (720 B) _ZN10MainWindow26startPthreadMainUncompressEb
    //   MainWindow::startPthreadMainUncompress(bool);
    // 0x000541fc (942 B) _ZN10MainWindow14slot_ThreadM23E7QStringbbb
    //   MainWindow::slot_ThreadM23(QString, bool, bool, bool);
    // 0x000545ac (304 B) _ZN10MainWindow17mainEndUncompressE7QStringbbb
    //   MainWindow::mainEndUncompress(QString, bool, bool, bool);
    // 0x000546dc (2126 B) _ZN10MainWindow19mainStartUncompressEv
    //   MainWindow::mainStartUncompress();
    // 0x00054f38 (876 B) _ZN10MainWindow17slotEndUncompressE7QStringbbb
    //   MainWindow::slotEndUncompress(QString, bool, bool, bool);
    // 0x000552a4 (252 B) _ZN10MainWindow13clearAgoStateEv
    //   MainWindow::clearAgoState();
    // 0x000553a0 (632 B) _ZN10MainWindow19slot_ethNotifyEventE7QString12dev_action_t
    //   MainWindow::slot_ethNotifyEvent(QString, dev_action_t);
    // 0x00055618 (316 B) _ZN10MainWindow22slot_cameraNotifyEventE12dev_action_t
    //   MainWindow::slot_cameraNotifyEvent(dev_action_t);
    // 0x00055754 (128 B) _ZN10MainWindow11startCameraEv
    //   MainWindow::startCamera();
    // 0x000557d4 (604 B) _ZN10MainWindow19slot_usbNotifyEventE7QString12dev_action_tS0_
    //   MainWindow::slot_usbNotifyEvent(QString, dev_action_t, QString);
    // 0x00055a30 (592 B) _ZN10MainWindow10setOpenLedEb
    //   MainWindow::setOpenLed(bool);
    // 0x00055c80 (248 B) _ZN10MainWindow7initLedEv
    //   MainWindow::initLed();
    // 0x00055d78 (228 B) _ZN10MainWindow23setPrinterStatusManagerE20PrinterStatusManager
    //   MainWindow::setPrinterStatusManager(PrinterStatusManager);
    // 0x00055e5c (256 B) _ZN10MainWindow12startPthreadEv
    //   MainWindow::startPthread();
    // 0x00055f5c (340 B) _ZN10MainWindow15checkEthHotPlugEv
    //   MainWindow::checkEthHotPlug();
    // 0x000560b0 (524 B) _ZN10MainWindow7memInfoEv
    //   MainWindow::memInfo();
    // 0x000562bc (212 B) _ZN10MainWindow12doMemInfoMinEv
    //   MainWindow::doMemInfoMin();
    // 0x00056390 (212 B) _ZN10MainWindow10dropCachesEv
    //   MainWindow::dropCaches();
    // 0x000564ec (388 B) _ZN10MainWindow16createPrintVideoE7QString
    //   MainWindow::createPrintVideo(QString);
    // 0x00056670 (1700 B) _ZN10MainWindow19updateStatusBarInfoEv
    //   MainWindow::updateStatusBarInfo();
    // 0x00056d14 (212 B) _ZN10MainWindow13slotWifiNoNetEb
    //   MainWindow::slotWifiNoNet(bool);
    // 0x00056de8 (928 B) _ZN10MainWindow11showScannerEv
    //   MainWindow::showScanner();
    // 0x00057188 (1482 B) _ZN10MainWindow27doSetMainWindowButtonEnableEbbbbbb
    //   MainWindow::doSetMainWindowButtonEnable(bool, bool, bool, bool, bool, bool);
    // 0x00057754 (236 B) _ZN10MainWindow15closeHomeWidgetEv
    //   MainWindow::closeHomeWidget();
    // 0x00057840 (256 B) _ZN10MainWindow19closeFileListWidgetEv
    //   MainWindow::closeFileListWidget();
    // 0x00057940 (460 B) _ZN10MainWindow19closeSettingsWidgetEv
    //   MainWindow::closeSettingsWidget();
    // 0x00057b0c (220 B) _ZN10MainWindow19closeFilamentWidgetEv
    //   MainWindow::closeFilamentWidget();
    // 0x00057be8 (256 B) _ZN10MainWindow15closeInfoWidgetEv
    //   MainWindow::closeInfoWidget();
    // 0x00057ce8 (2704 B) _ZN10MainWindow12showMainIconE10MainWidget
    //   MainWindow::showMainIcon(MainWidget);
    // 0x00058778 (570 B) _ZN10MainWindow16changeMainwindowE10MainWidget
    //   MainWindow::changeMainwindow(MainWidget);
    // 0x000589b4 (222 B) _ZN10MainWindow21guiderCompleteGoBuildEv
    //   MainWindow::guiderCompleteGoBuild();
    // 0x00058a94 (312 B) _ZN10MainWindow16on_build_clickedEv
    //   MainWindow::on_build_clicked();
    // 0x00058bcc (312 B) _ZN10MainWindow19on_settings_clickedEv
    //   MainWindow::on_settings_clicked();
    // 0x00058d04 (328 B) _ZN10MainWindow17mainDoCalibrationESsSs
    //   MainWindow::mainDoCalibration(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00058e4c (198 B) _ZN10MainWindow19on_filament_clickedEv
    //   MainWindow::on_filament_clicked();
    // 0x00058f14 (50 B) _ZN10MainWindow22on_calibration_clickedEv
    //   MainWindow::on_calibration_clicked();
    // 0x00058f48 (312 B) _ZN10MainWindow15on_info_clickedEv
    //   MainWindow::on_info_clicked();
    // 0x00059080 (324 B) _ZN10MainWindow14showMainwindowEv
    //   MainWindow::showMainwindow();
    // 0x000591c4 (78 B) _ZN10MainWindow20guiderCompleteGoMainEv
    //   MainWindow::guiderCompleteGoMain();
    // 0x00059214 (4 B) _ZN10MainWindow15on_drop_clickedEv
    //   MainWindow::on_drop_clicked();
    // 0x00059218 (392 B) _ZN10MainWindow12checkSendCmdEv
    //   MainWindow::checkSendCmd();
    // 0x000593a0 (692 B) _ZN10MainWindow15on_home_clickedEv
    //   MainWindow::on_home_clicked();
    // 0x00059654 (380 B) _ZN10MainWindow19printFinishShowHomeEv
    //   MainWindow::printFinishShowHome();
    // 0x000597d0 (364 B) _ZN10MainWindow10doShowHomeEv
    //   MainWindow::doShowHome();
    // 0x0005993c (208 B) _ZN10MainWindow17doPintBuildToMainEv
    //   MainWindow::doPintBuildToMain();
    // 0x00059a0c (224 B) _ZN10MainWindow18doPrintPauseToMainEv
    //   MainWindow::doPrintPauseToMain();
    // 0x00059aec (500 B) _ZN10MainWindow22setEnableWhenWaitMovieEbbbbbb
    //   MainWindow::setEnableWhenWaitMovie(bool, bool, bool, bool, bool, bool);
    // 0x00059ce0 (1686 B) _ZN10MainWindow14chooseLanguageE13Language_Type
    //   MainWindow::chooseLanguage(Language_Type);
    // 0x0005a378 (10 B) _ZN10MainWindow24on_btnChineseTra_clickedEv
    //   MainWindow::on_btnChineseTra_clicked();
    // 0x0005a384 (10 B) _ZN10MainWindow21on_btnRussian_clickedEv
    //   MainWindow::on_btnRussian_clicked();
    // 0x0005a390 (10 B) _ZN10MainWindow21on_btnTurkish_clickedEv
    //   MainWindow::on_btnTurkish_clicked();
    // 0x0005a39c (10 B) _ZN10MainWindow24on_btnPortuguese_clickedEv
    //   MainWindow::on_btnPortuguese_clicked();
    // 0x0005a3a8 (10 B) _ZN10MainWindow22on_btnItaliano_clickedEv
    //   MainWindow::on_btnItaliano_clicked();
    // 0x0005a3b4 (10 B) _ZN10MainWindow21on_btnChinese_clickedEv
    //   MainWindow::on_btnChinese_clicked();
    // 0x0005a3c0 (10 B) _ZN10MainWindow21on_btnEnglish_clickedEv
    //   MainWindow::on_btnEnglish_clicked();
    // 0x0005a3cc (10 B) _ZN10MainWindow22on_btnJapanese_clickedEv
    //   MainWindow::on_btnJapanese_clicked();
    // 0x0005a3d8 (10 B) _ZN10MainWindow20on_btnGerman_clickedEv
    //   MainWindow::on_btnGerman_clicked();
    // 0x0005a3e4 (10 B) _ZN10MainWindow20on_btnFrence_clickedEv
    //   MainWindow::on_btnFrence_clicked();
    // 0x0005a3f0 (10 B) _ZN10MainWindow21on_btnSpanish_clickedEv
    //   MainWindow::on_btnSpanish_clicked();
    // 0x0005a3fc (10 B) _ZN10MainWindow20on_btnKorean_clickedEv
    //   MainWindow::on_btnKorean_clicked();
    // 0x0005a408 (10 B) _ZN10MainWindow20on_btnPolish_clickedEv
    //   MainWindow::on_btnPolish_clicked();
    // 0x0005a414 (196 B) _ZN10MainWindow21closeCloudSliceWidgetEv
    //   MainWindow::closeCloudSliceWidget();
    // 0x0005a4d8 (772 B) _ZN10MainWindow15showPrintWidgetE7QStringbbi
    //   MainWindow::showPrintWidget(QString, bool, bool, int);
    // 0x0005a7dc (172 B) _ZN10MainWindow17guiderPrintWidgetEv
    //   MainWindow::guiderPrintWidget();
    // 0x0005a888 (1232 B) _ZN10MainWindow20recoveryPrintHeatingEv
    //   MainWindow::recoveryPrintHeating();
    // 0x0005ad58 (224 B) _ZN10MainWindow23uncompressFinishedPrintE7QStringbbi
    //   MainWindow::uncompressFinishedPrint(QString, bool, bool, int);
    // 0x0005ae38 (436 B) _ZN10MainWindow22doCloudSliceQueueStartESsi
    //   MainWindow::doCloudSliceQueueStart(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int);
    // 0x0005afec (664 B) _ZN10MainWindow17doCloudSliceStartESs
    //   MainWindow::doCloudSliceStart(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0005b284 (184 B) _ZN10MainWindow23doCloudSliceQueueUpdateEi
    //   MainWindow::doCloudSliceQueueUpdate(int);
    // 0x0005b33c (184 B) _ZN10MainWindow26doCloudSliceProgressUpdateEi
    //   MainWindow::doCloudSliceProgressUpdate(int);
    // 0x0005b3f4 (684 B) _ZN10MainWindow23doCloudSliceCancelSliceESs
    //   MainWindow::doCloudSliceCancelSlice(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x0005b6a0 (192 B) _ZN10MainWindow19doDeviceCancelSliceEv
    //   MainWindow::doDeviceCancelSlice();
    // 0x0005b760 (204 B) _ZN10MainWindow15doCloudSliceEndEv
    //   MainWindow::doCloudSliceEnd();
    // 0x0005b82c (232 B) _ZN10MainWindow21doCloudSliceCompletedEv
    //   MainWindow::doCloudSliceCompleted();
    // 0x002666a0 (20 B) _ZNK10MainWindow10metaObjectEv
    //   MainWindow::metaObject() const;
    // 0x002666b4 (16 B) _ZN10MainWindow18emitShowLcdProtectEv
    //   MainWindow::emitShowLcdProtect();
    // 0x002666c4 (16 B) _ZN10MainWindow14emitMemInfoMinEv
    //   MainWindow::emitMemInfoMin();
    // 0x002666d4 (34 B) _ZN10MainWindow16emitDebugMemInfoEi
    //   MainWindow::emitDebugMemInfo(int);
    // 0x002666f8 (16 B) _ZN10MainWindow19sig_updateLedStatusEv
    //   MainWindow::sig_updateLedStatus();
    // 0x00266708 (16 B) _ZN10MainWindow20sig_errorCancelPrintEv
    //   MainWindow::sig_errorCancelPrint();
    // 0x00266718 (16 B) _ZN10MainWindow14sig_usbUnmountEv
    //   MainWindow::sig_usbUnmount();
    // 0x00266728 (16 B) _ZN10MainWindow18sig_insertEthernetEv
    //   MainWindow::sig_insertEthernet();
    // 0x00266738 (16 B) _ZN10MainWindow22sig_startUpConnectWifiEv
    //   MainWindow::sig_startUpConnectWifi();
    // 0x00266748 (36 B) _ZN10MainWindow14ethNotifyEventE7QString12dev_action_t
    //   MainWindow::ethNotifyEvent(QString, dev_action_t);
    // 0x0026676c (16 B) _ZN10MainWindow12sig_showHomeEv
    //   MainWindow::sig_showHome();
    // 0x0026677c (16 B) _ZN10MainWindow14guiderTranlateEv
    //   MainWindow::guiderTranlate();
    // 0x0026678c (16 B) _ZN10MainWindow16emitReadyKlipperEv
    //   MainWindow::emitReadyKlipper();
    // 0x0026679c (30 B) _ZN10MainWindow16emitErrorKlipperE7QString
    //   MainWindow::emitErrorKlipper(QString);
    // 0x002667bc (16 B) _ZN10MainWindow19emitOpenCameraErrorEv
    //   MainWindow::emitOpenCameraError();
    // 0x002667cc (38 B) _ZN10MainWindow20emitFacadeOpenFinishEb
    //   MainWindow::emitFacadeOpenFinish(bool);
    // 0x002667f4 (48 B) _ZN10MainWindow19sigCameraOpFinishedEbb
    //   MainWindow::sigCameraOpFinished(bool, bool);
    // 0x00266824 (54 B) _ZN10MainWindow17emitEndUncompressE7QStringbbb
    //   MainWindow::emitEndUncompress(QString, bool, bool, bool);
    // 0x0026685c (54 B) _ZN10MainWindow27emitUncompressFinishedPrintE7QStringbbi
    //   MainWindow::emitUncompressFinishedPrint(QString, bool, bool, int);
    // 0x00266894 (4228 B) _ZN10MainWindow18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   MainWindow::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00267918 (44 B) _ZN10MainWindow11qt_metacastEPKc
    //   MainWindow::qt_metacast(char const*);
    // 0x00267944 (48 B) _ZN10MainWindow11qt_metacallEN11QMetaObject4CallEiPPv
    //   MainWindow::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_MAINWINDOW_H
