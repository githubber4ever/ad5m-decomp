/* Auto-scaffolded TU skeleton from STT_FILE 'print.cpp'
 * Total: 149 funcs (138,328 B), unmatched: 91 funcs
 * Sync note: filamentTotalCount (@0x00138228, 296B) matched in
 * src/firmwareexe/print_ui.cpp (RELOC via explicit --va test; no
 * toml row), so dropped from this skeleton (same consolidation as
 * moc_showFileList.cpp); remaining entries stay unmatched
 * scaffolds; regenerate via `make import-firmwareexe-meta` to
 * refresh counts.
 * LIBRARY attribution (2026-12-15 audit): first 4 entries after
 * _GLOBAL__sub_I (@0x12ed28 std::default_delete<FanRunInfo>,
 * @0x12ed40 QList<EXCLUDE_OBJECT>::free, @0x12ee14 QList<QString>::
 * free, @0x12ee5c std::deque<Json::Reader::ErrorInfo>::
 * _M_destroy_data_aux) plus the trailing std::vector<std::string>::
 * _M_emplace_back_aux (@0x150440) and QList<EXCLUDE_OBJECT>::
 * ~QList/clear/detach_helper_grow/append/detach_helper block
 * (@0x1503e4..0x1507f4) are weak-template instantiations emitted
 * into this TU, not Print methods -- they are LIBRARY
 * (libstdc++/Qt4 template) bodies when matched, never
 * first-party FUNCTION; do not bind them to Print::* definitions.
 * All other entries are first-party Print::/Ui_Print methods. */

// ADDRESS: 0x00037810
// SYMBOL: _GLOBAL__sub_I__ZN5Print9instPrintE
// DEMANGLED: _GLOBAL__sub_I__ZN5Print9instPrintE  (274 B)

// ADDRESS: 0x0012ed28
// SYMBOL: _ZNKSt14default_deleteI10FanRunInfoEclEPS0_.isra.48
// DEMANGLED: std::default_delete<FanRunInfo>::operator()(FanRunInfo*) const [clone .isra.48]  (22 B)

// ADDRESS: 0x0012ed40
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE4freeEPN9QListData4DataE.isra.47
// DEMANGLED: QList<EXCLUDE_OBJECT>::free(QListData::Data*) [clone .isra.47]  (210 B)

// ADDRESS: 0x0012ee14
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.44
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.44]  (70 B)

// ADDRESS: 0x0012ee5c
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.99
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.99]  (456 B)

// ADDRESS: 0x0012f140
// SYMBOL: _ZN5Print12checkTvocFanEv
// DEMANGLED: Print::checkTvocFan()  (500 B)

// ADDRESS: 0x0012f5e0
// SYMBOL: _ZN5Print14initFanControlEv
// DEMANGLED: Print::initFanControl()  (538 B)

// ADDRESS: 0x0012f7fc
// SYMBOL: _ZN5Print16showDetailWidgetEb
// DEMANGLED: Print::showDetailWidget(bool)  (696 B)

// ADDRESS: 0x0012fab4
// SYMBOL: _ZN5Print17doAutoCalibrationEv
// DEMANGLED: Print::doAutoCalibration()  (752 B)

// ADDRESS: 0x0012fdb0
// SYMBOL: _ZN5Print20checkBedMeshMapValueEv
// DEMANGLED: Print::checkBedMeshMapValue()  (532 B)

// ADDRESS: 0x0012ffc4
// SYMBOL: _ZN5Print15preHeatingPrintEv
// DEMANGLED: Print::preHeatingPrint()  (394 B)

// ADDRESS: 0x00130268
// SYMBOL: _ZN5Print14homePrintLayerEi
// DEMANGLED: Print::homePrintLayer(int)  (832 B)

// ADDRESS: 0x001305c8
// SYMBOL: _ZN5Print19doCoolRightFanValueEf
// DEMANGLED: Print::doCoolRightFanValue(float)  (564 B)

// ADDRESS: 0x001307fc
// SYMBOL: _ZN5Print18homePrintRealSpeedEi
// DEMANGLED: Print::homePrintRealSpeed(int)  (584 B)

// ADDRESS: 0x00130b5c
// SYMBOL: _ZN5Print19completeDialogCloseEv
// DEMANGLED: Print::completeDialogClose()  (252 B)

// ADDRESS: 0x00130ca4
// SYMBOL: _ZN5Print10resetSpeedEv
// DEMANGLED: Print::resetSpeed()  (746 B)

// ADDRESS: 0x00131228
// SYMBOL: _ZN5Print28doOpenRecoveryProgressDialogEi
// DEMANGLED: Print::doOpenRecoveryProgressDialog(int)  (482 B)

// ADDRESS: 0x00131608
// SYMBOL: _ZN5Print14on_led_clickedEv
// DEMANGLED: Print::on_led_clicked()  (588 B)

// ADDRESS: 0x00131854
// SYMBOL: _ZN5Print15updateLedStatusEv
// DEMANGLED: Print::updateLedStatus()  (266 B)

// ADDRESS: 0x00131a08
// SYMBOL: _ZN5Print19removeCommentPrefixERKSs
// DEMANGLED: Print::removeCommentPrefix(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (614 B)

// ADDRESS: 0x00131c70
// SYMBOL: _ZN5Print20getPrintFilePathNameEv
// DEMANGLED: Print::getPrintFilePathName()  (388 B)

// ADDRESS: 0x00131e64
// SYMBOL: _ZN5PrintC2E7QStringbbiP7QWidget
// DEMANGLED: Print::Print(QString, bool, bool, int, QWidget*)  (4626 B)

// ADDRESS: 0x00133078
// SYMBOL: _ZN5PrintD1Ev
// DEMANGLED: Print::~Print()  (1310 B)

// ADDRESS: 0x001335bc
// SYMBOL: _ZN5Print26startAutoCalibrationThreadEv
// DEMANGLED: Print::startAutoCalibrationThread()  (628 B)

// ADDRESS: 0x00133830
// SYMBOL: _ZN5Print13preStartPrintEv
// DEMANGLED: Print::preStartPrint()  (668 B)

// ADDRESS: 0x00133acc
// SYMBOL: _ZN5Print18getBedMeshMapValueEv
// DEMANGLED: Print::getBedMeshMapValue()  (1522 B)

// ADDRESS: 0x001340c0
// SYMBOL: _ZN5Print11resetZcheckEbbb
// DEMANGLED: Print::resetZcheck(bool, bool, bool)  (618 B)

// ADDRESS: 0x0013436c
// SYMBOL: _ZN5Print20guiderPrintSaveValueEv
// DEMANGLED: Print::guiderPrintSaveValue()  (792 B)

// ADDRESS: 0x00134684
// SYMBOL: _ZN5Print10startPrintEv
// DEMANGLED: Print::startPrint()  (380 B)

// ADDRESS: 0x00134800
// SYMBOL: _ZN5Print14getTemperatureEv
// DEMANGLED: Print::getTemperature()  (3042 B)

// ADDRESS: 0x001353e4
// SYMBOL: _ZN5Print15showBedMeshInfoE7QString
// DEMANGLED: Print::showBedMeshInfo(QString)  (652 B)

// ADDRESS: 0x001357ac
// SYMBOL: _ZN5Print12slot_endM114E7QString
// DEMANGLED: Print::slot_endM114(QString)  (316 B)

// ADDRESS: 0x001358e8
// SYMBOL: _ZN5Print12slot_setM114E7QString
// DEMANGLED: Print::slot_setM114(QString)  (316 B)

// ADDRESS: 0x00135a24
// SYMBOL: _ZN5Print20slot_closeDataWidgetEv
// DEMANGLED: Print::slot_closeDataWidget()  (316 B)

// ADDRESS: 0x00135b60
// SYMBOL: _ZN5Print22startPthreadUncompressEv
// DEMANGLED: Print::startPthreadUncompress()  (1010 B)

// ADDRESS: 0x00135f54
// SYMBOL: _ZN5Print14do3MfPrintFileEv
// DEMANGLED: Print::do3MfPrintFile()  (2522 B)

// ADDRESS: 0x00136930
// SYMBOL: _ZN5Print15doEndUncompressEi
// DEMANGLED: Print::doEndUncompress(int)  (906 B)

// ADDRESS: 0x00136cbc
// SYMBOL: _ZN5Print10makeJpgDirEv
// DEMANGLED: Print::makeJpgDir()  (1272 B)

// ADDRESS: 0x001371b4
// SYMBOL: _ZN5Print17collectPrintImageEib
// DEMANGLED: Print::collectPrintImage(int, bool)  (2056 B)

// ADDRESS: 0x001379bc
// SYMBOL: _ZN5Print17showPrintProgressEfb
// DEMANGLED: Print::showPrintProgress(float, bool)  (950 B)

// ADDRESS: 0x00137d74
// SYMBOL: _ZN5Print17doChamberFanValueEf
// DEMANGLED: Print::doChamberFanValue(float)  (836 B)

// ADDRESS: 0x001380b8
// SYMBOL: _ZN5Print18doCoolLeftFanValueEf
// DEMANGLED: Print::doCoolLeftFanValue(float)  (368 B)

// ADDRESS: 0x00138350
// SYMBOL: _ZN5Print17closePrintPthreadEm
// DEMANGLED: Print::closePrintPthread(unsigned long)  (380 B)

// ADDRESS: 0x001384cc
// SYMBOL: _ZN5Print14homePrintPauseEv
// DEMANGLED: Print::homePrintPause()  (824 B)

// ADDRESS: 0x00138804
// SYMBOL: _ZN5Print20homePrintPauseFinishEv
// DEMANGLED: Print::homePrintPauseFinish()  (500 B)

// ADDRESS: 0x001389f8
// SYMBOL: _ZN5Print15homePrintResumeEv
// DEMANGLED: Print::homePrintResume()  (680 B)

// ADDRESS: 0x00138ca0
// SYMBOL: _ZN5Print21homePrintResumeFinishEb
// DEMANGLED: Print::homePrintResumeFinish(bool)  (784 B)

// ADDRESS: 0x00138fb0
// SYMBOL: _ZN5Print22printCompletedPowerOffEv
// DEMANGLED: Print::printCompletedPowerOff()  (596 B)

// ADDRESS: 0x00139204
// SYMBOL: _ZN5Print14showPrintStateE16Enum_Print_State
// DEMANGLED: Print::showPrintState(Enum_Print_State)  (1052 B)

// ADDRESS: 0x00139620
// SYMBOL: _ZN5Print16on_pause_clickedEv
// DEMANGLED: Print::on_pause_clicked()  (826 B)

// ADDRESS: 0x0013995c
// SYMBOL: _ZN5Print12doNoFilamentE12ExtruderType
// DEMANGLED: Print::doNoFilament(ExtruderType)  (454 B)

// ADDRESS: 0x00139b24
// SYMBOL: _ZN5Print17on_resume_clickedEv
// DEMANGLED: Print::on_resume_clicked()  (756 B)

// ADDRESS: 0x00139e18
// SYMBOL: _ZN5Print20doFlashPrintSetSpeedEi
// DEMANGLED: Print::doFlashPrintSetSpeed(int)  (292 B)

// ADDRESS: 0x00139f3c
// SYMBOL: _ZN5Print12resetZOffsetEv
// DEMANGLED: Print::resetZOffset()  (1394 B)

// ADDRESS: 0x0013a510
// SYMBOL: _ZN5Print15resetChamberFanEv
// DEMANGLED: Print::resetChamberFan()  (1288 B)

// ADDRESS: 0x0013aa88
// SYMBOL: _ZN5Print16resetCoollingFanEv
// DEMANGLED: Print::resetCoollingFan()  (1440 B)

// ADDRESS: 0x0013b130
// SYMBOL: _ZN5Print12getTempValueEi
// DEMANGLED: Print::getTempValue(int)  (456 B)

// ADDRESS: 0x0013b2f8
// SYMBOL: _ZN5Print28saveExcludeObjectsToRecoveryEv
// DEMANGLED: Print::saveExcludeObjectsToRecovery()  (1106 B)

// ADDRESS: 0x0013b74c
// SYMBOL: _ZN5Print29restoreRecoveryExcludeObjectsEv
// DEMANGLED: Print::restoreRecoveryExcludeObjects()  (1160 B)

// ADDRESS: 0x0013bbd4
// SYMBOL: _ZN5Print17updateExcludeListE5QListI14EXCLUDE_OBJECTE
// DEMANGLED: Print::updateExcludeList(QList<EXCLUDE_OBJECT>)  (1670 B)

// ADDRESS: 0x0013c25c
// SYMBOL: _ZN5Print32homeGcodeLoadedDoRecoveryExcludeEv
// DEMANGLED: Print::homeGcodeLoadedDoRecoveryExclude()  (368 B)

// ADDRESS: 0x0013c3cc
// SYMBOL: _ZN5Print19doAppExcludeObjectsESs
// DEMANGLED: Print::doAppExcludeObjects(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (2718 B)

// ADDRESS: 0x0013ce6c
// SYMBOL: _ZN5Print20get13thPointFromFileERKSs
// DEMANGLED: Print::get13thPointFromFile(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (3764 B)

// ADDRESS: 0x0013dd20
// SYMBOL: _ZN5Print6checkZEv
// DEMANGLED: Print::checkZ()  (3242 B)

// ADDRESS: 0x0013e9cc
// SYMBOL: _ZN5Print13endUncompressEi
// DEMANGLED: Print::endUncompress(int)  (416 B)

// ADDRESS: 0x0013eb80
// SYMBOL: _ZN5Print18saveLevelPrintDataEv
// DEMANGLED: Print::saveLevelPrintData()  (3050 B)

// ADDRESS: 0x0013f76c
// SYMBOL: _ZN5Print13doPreparationEv
// DEMANGLED: Print::doPreparation()  (5382 B)

// ADDRESS: 0x00140c88
// SYMBOL: _ZN5Print15delayStartPrintEv
// DEMANGLED: Print::delayStartPrint()  (2386 B)

// ADDRESS: 0x001415dc
// SYMBOL: _ZN5Print19clearLevelPrintDataEv
// DEMANGLED: Print::clearLevelPrintData()  (592 B)

// ADDRESS: 0x0014182c
// SYMBOL: _ZN5Print21homePrintHappendErrorEv
// DEMANGLED: Print::homePrintHappendError()  (616 B)

// ADDRESS: 0x00141a94
// SYMBOL: _ZN5Print15homePrintCancelEv
// DEMANGLED: Print::homePrintCancel()  (1346 B)

// ADDRESS: 0x00141fd8
// SYMBOL: _ZN5Print24slot_preparationFinishedEv
// DEMANGLED: Print::slot_preparationFinished()  (362 B)

// ADDRESS: 0x00142144
// SYMBOL: _ZN5Print17preHeatingPrintDoEv
// DEMANGLED: Print::preHeatingPrintDo()  (580 B)

// ADDRESS: 0x00142388
// SYMBOL: _ZN5Print21on_dataCancel_clickedEv
// DEMANGLED: Print::on_dataCancel_clicked()  (408 B)

// ADDRESS: 0x00142520
// SYMBOL: _ZN5Print14hideDataWidgetEv
// DEMANGLED: Print::hideDataWidget()  (444 B)

// ADDRESS: 0x001426dc
// SYMBOL: _ZN5Print13doCancelPrintEv
// DEMANGLED: Print::doCancelPrint()  (2192 B)

// ADDRESS: 0x00142f6c
// SYMBOL: _ZN5Print16doAppPrintActionESs
// DEMANGLED: Print::doAppPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (712 B)

// ADDRESS: 0x00143234
// SYMBOL: _ZN5Print15on_stop_clickedEv
// DEMANGLED: Print::on_stop_clicked()  (1282 B)

// ADDRESS: 0x00143738
// SYMBOL: _ZN5Print18homePrintCompletedEv
// DEMANGLED: Print::homePrintCompleted()  (1600 B)

// ADDRESS: 0x00143d78
// SYMBOL: _ZN5Print21getPrintFileDetailMsgE7QString
// DEMANGLED: Print::getPrintFileDetailMsg(QString)  (12910 B)

// ADDRESS: 0x00146fe8
// SYMBOL: _ZN5Print10initWidgetEv
// DEMANGLED: Print::initWidget()  (430 B)

// ADDRESS: 0x00147198
// SYMBOL: _ZN5Print20doPrintFileDetailMsgEv
// DEMANGLED: Print::doPrintFileDetailMsg()  (388 B)

// ADDRESS: 0x0014731c
// SYMBOL: _ZN5Print13continuePrintEv
// DEMANGLED: Print::continuePrint()  (1722 B)

// ADDRESS: 0x00147a68
// SYMBOL: _ZN8Ui_Print13retranslateUiEP7QDialog
// DEMANGLED: Ui_Print::retranslateUi(QDialog*)  (5208 B)

// ADDRESS: 0x00148ec0
// SYMBOL: _ZN8Ui_Print7setupUiEP7QDialog
// DEMANGLED: Ui_Print::setupUi(QDialog*)  (29586 B)

// ADDRESS: 0x001503e4
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTED1Ev
// DEMANGLED: QList<EXCLUDE_OBJECT>::~QList()  (36 B)

// ADDRESS: 0x00150408
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE5clearEv
// DEMANGLED: QList<EXCLUDE_OBJECT>::clear()  (56 B)

// ADDRESS: 0x00150440
// SYMBOL: _ZNSt6vectorISsSaISsEE19_M_emplace_back_auxIJRKSsEEEvDpOT_
// DEMANGLED: void std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_emplace_back_aux<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&>(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (312 B)

// ADDRESS: 0x00150578
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE18detach_helper_growEii
// DEMANGLED: QList<EXCLUDE_OBJECT>::detach_helper_grow(int, int)  (326 B)

// ADDRESS: 0x001506c0
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE6appendERKS0_
// DEMANGLED: QList<EXCLUDE_OBJECT>::append(EXCLUDE_OBJECT const&)  (182 B)

// ADDRESS: 0x001507f4
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE13detach_helperEi
// DEMANGLED: QList<EXCLUDE_OBJECT>::detach_helper(int)  (180 B)
