/* Auto-scaffolded TU skeleton from STT_FILE 'SerialObject.cpp'
 * Total: 117 funcs (96,210 B), unmatched: 49 funcs
 * Canonical class layout: include/classes/SerialObject.h
 * (offset-verified RTTI/Qt-meta layout; use it, do not redeclare).
 * Consolidation note 2026-12-15: resumeBuild @0x000c1d10 (412B)
 * now RELOC-matching anchored in src/firmwareexe/serial_object.cpp
 * (real-Qt section, file test RELOC 412/412B); removed from the
 * unmatched list below. Its toml row is still file-less
 * (RELOC verdict only), so binding needs a toml-owner register,
 * never a hand-edit. Remaining 49 stay unmatched. */

// ADDRESS: FIRMWAREEXE 0x00036088
// SYMBOL: _GLOBAL__sub_I__ZN12SerialObject5m_devE
// DEMANGLED: _GLOBAL__sub_I__ZN12SerialObject5m_devE  (326 B)

// ADDRESS: FIRMWAREEXE 0x000b5290
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.3
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.3]  (70 B)
// LIBRARY libstdc++ (GCC 4.9.4) clone, not first-party SerialObject;
// sourceless pending toml-owner match-lib --archive --apply, do not body here.

// ADDRESS: FIRMWAREEXE 0x000b52d8
// SYMBOL: _ZNKSt14default_deleteI10FanRunInfoEclEPS0_.isra.23
// DEMANGLED: std::default_delete<FanRunInfo>::operator()(FanRunInfo*) const [clone .isra.23]  (22 B)

// ADDRESS: FIRMWAREEXE 0x000b52f0
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.38
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.38]  (456 B)

// ADDRESS: FIRMWAREEXE 0x000b54b8
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.20
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.20]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000b5868
// SYMBOL: _ZN12SerialObject13setE0FilamentEb
// DEMANGLED: SerialObject::setE0Filament(bool)  (394 B)

// ADDRESS: FIRMWAREEXE 0x000b5dc8
// SYMBOL: _ZN12SerialObject17getTemperatureStrEv
// DEMANGLED: SerialObject::getTemperatureStr()  (1712 B)

// ADDRESS: FIRMWAREEXE 0x000b6760
// SYMBOL: _ZN12SerialObject18checkResponseErrorE7QString
// DEMANGLED: SerialObject::checkResponseError(QString)  (3914 B)

// ADDRESS: FIRMWAREEXE 0x000b76e4
// SYMBOL: _ZN12SerialObject21waitArriveTemperatureEbbb
// DEMANGLED: SerialObject::waitArriveTemperature(bool, bool, bool)  (346 B)

// ADDRESS: FIRMWAREEXE 0x000b796c
// SYMBOL: _ZN12SerialObject16savePowerCfgFileEv
// DEMANGLED: SerialObject::savePowerCfgFile()  (714 B)

// ADDRESS: FIRMWAREEXE 0x000b7c54
// SYMBOL: _ZN12SerialObject25getRecoveryExcludeObjectsEv
// DEMANGLED: SerialObject::getRecoveryExcludeObjects()  (602 B)

// ADDRESS: FIRMWAREEXE 0x000b7eb0
// SYMBOL: _ZN12SerialObject27clearRecoveryExcludeObjectsEv
// DEMANGLED: SerialObject::clearRecoveryExcludeObjects()  (266 B)

// ADDRESS: FIRMWAREEXE 0x000b7fbc
// SYMBOL: _ZN12SerialObject21powerSavingParamClearEv
// DEMANGLED: SerialObject::powerSavingParamClear()  (508 B)

// ADDRESS: FIRMWAREEXE 0x000b81b8
// SYMBOL: _ZN12SerialObjectC1Ev
// DEMANGLED: SerialObject::SerialObject()  (1968 B)

// ADDRESS: FIRMWAREEXE 0x000b8968
// SYMBOL: _ZN12SerialObjectD2Ev
// DEMANGLED: SerialObject::~SerialObject()  (504 B)

// ADDRESS: FIRMWAREEXE 0x000b8b74
// SYMBOL: _ZN12SerialObject10clientOpenEv
// DEMANGLED: SerialObject::clientOpen()  (490 B)

// ADDRESS: FIRMWAREEXE 0x000b8d60
// SYMBOL: _ZN12SerialObject11getInstanceERK7QStringi
// DEMANGLED: SerialObject::getInstance(QString const&, int)  (344 B)

// ADDRESS: FIRMWAREEXE 0x000b8eb8
// SYMBOL: _ZN12SerialObject11serialCloseEv
// DEMANGLED: SerialObject::serialClose()  (456 B)

// ADDRESS: FIRMWAREEXE 0x000b9080
// SYMBOL: _ZN12SerialObject10serialOpenERK7QString
// DEMANGLED: SerialObject::serialOpen(QString const&)  (880 B)

// ADDRESS: FIRMWAREEXE 0x000b93f0
// SYMBOL: _ZN12SerialObject9startM105Ev
// DEMANGLED: SerialObject::startM105()  (756 B)

// ADDRESS: FIRMWAREEXE 0x000b96e4
// SYMBOL: _ZN12SerialObject17startPrintPthreadE7QStringbbi
// DEMANGLED: SerialObject::startPrintPthread(QString, bool, bool, int)  (1008 B)

// ADDRESS: FIRMWAREEXE 0x000b9ad4
// SYMBOL: _ZN12SerialObject13testReadPrintE7QStringb
// DEMANGLED: SerialObject::testReadPrint(QString, bool)  (1360 B)

// ADDRESS: FIRMWAREEXE 0x000ba024
// SYMBOL: _ZN12SerialObject12sendGcodeCmdE7QStringb7APITypebb
// DEMANGLED: SerialObject::sendGcodeCmd(QString, bool, APIType, bool, bool)  (4440 B)

// ADDRESS: FIRMWAREEXE 0x000bb17c
// SYMBOL: _ZN12SerialObject14initPrinterFanEv
// DEMANGLED: SerialObject::initPrinterFan()  (546 B)

// ADDRESS: FIRMWAREEXE 0x000bb4e8
// SYMBOL: _ZN12SerialObject17setLeftNozzleTempEi
// DEMANGLED: SerialObject::setLeftNozzleTemp(int)  (774 B)

// ADDRESS: FIRMWAREEXE 0x000bb9c0
// SYMBOL: _ZN12SerialObject19checkLevelPinStatusEv
// DEMANGLED: SerialObject::checkLevelPinStatus()  (616 B)

// ADDRESS: FIRMWAREEXE 0x000bc12c
// SYMBOL: _ZN12SerialObject11homeManagerEbbb
// DEMANGLED: SerialObject::homeManager(bool, bool, bool)  (3582 B)

// ADDRESS: FIRMWAREEXE 0x000bcf2c
// SYMBOL: _ZN12SerialObject9initPrintEb
// DEMANGLED: SerialObject::initPrint(bool)  (1218 B)

// ADDRESS: FIRMWAREEXE 0x000bd3f0
// SYMBOL: _ZN12SerialObject25hostHeartCheckTemperatureEv
// DEMANGLED: SerialObject::hostHeartCheckTemperature()  (672 B)

// ADDRESS: FIRMWAREEXE 0x000bd6d4
// SYMBOL: _ZN12SerialObject18setRightNozzleTempEi
// DEMANGLED: SerialObject::setRightNozzleTemp(int)  (888 B)

// ADDRESS: FIRMWAREEXE 0x000bdb28
// SYMBOL: _ZN12SerialObject15setPlatformHeatEi
// DEMANGLED: SerialObject::setPlatformHeat(int)  (744 B)

// ADDRESS: FIRMWAREEXE 0x000bde10
// SYMBOL: _ZN12SerialObject21resumePrintPreHeatingEv
// DEMANGLED: SerialObject::resumePrintPreHeating()  (532 B)

// ADDRESS: FIRMWAREEXE 0x000be024
// SYMBOL: _ZN12SerialObject15doQueryResponseE7QString
// DEMANGLED: SerialObject::doQueryResponse(QString)  (3956 B)

// ADDRESS: FIRMWAREEXE 0x000bef98
// SYMBOL: _ZN12SerialObject13doApiResponseE7QString
// DEMANGLED: SerialObject::doApiResponse(QString)  (1604 B)

// ADDRESS: FIRMWAREEXE 0x000bf5dc
// SYMBOL: _ZN12SerialObject19seekNumOfRowsOfFileER5QFileP12GXFileHeaderb
// DEMANGLED: SerialObject::seekNumOfRowsOfFile(QFile&, GXFileHeader*, bool)  (5224 B)

// ADDRESS: FIRMWAREEXE 0x000c0a44
// SYMBOL: _ZN12SerialObject12openPrintFanE7QString
// DEMANGLED: SerialObject::openPrintFan(QString)  (2186 B)

// ADDRESS: FIRMWAREEXE 0x000c12d0
// SYMBOL: _ZN12SerialObject13closePrintFanE7QString
// DEMANGLED: SerialObject::closePrintFan(QString)  (1206 B)

// ADDRESS: FIRMWAREEXE 0x000c1788
// SYMBOL: _ZN12SerialObject25setRecoveryExcludeObjectsERK7QString
// DEMANGLED: SerialObject::setRecoveryExcludeObjects(QString const&)  (1416 B)

// ADDRESS: FIRMWAREEXE 0x000c1eac
// SYMBOL: _ZN12SerialObject10pauseBuildEv
// DEMANGLED: SerialObject::pauseBuild()  (412 B)

// ADDRESS: FIRMWAREEXE 0x000c2048
// SYMBOL: _ZN12SerialObject14setLayerHeightEf
// DEMANGLED: SerialObject::setLayerHeight(float)  (432 B)

// ADDRESS: FIRMWAREEXE 0x000c21f8
// SYMBOL: _ZN12SerialObject11connectRecvEv
// DEMANGLED: SerialObject::connectRecv()  (508 B)

// ADDRESS: FIRMWAREEXE 0x000c23f4
// SYMBOL: _ZN12SerialObject17deletePrinterDataEv
// DEMANGLED: SerialObject::deletePrinterData()  (596 B)

// ADDRESS: FIRMWAREEXE 0x000c2648
// SYMBOL: _ZN12SerialObject28getRecoveryPrintSeekFromFileE7QStringi
// DEMANGLED: SerialObject::getRecoveryPrintSeekFromFile(QString, int)  (7768 B)

// ADDRESS: FIRMWAREEXE 0x000c44a0
// SYMBOL: _ZN12SerialObject20getRecoveryPrintSeekE7QString
// DEMANGLED: SerialObject::getRecoveryPrintSeek(QString)  (7746 B)

// ADDRESS: FIRMWAREEXE 0x000c62e4
// SYMBOL: _ZN12SerialObject11serialPrintE7QStringb
// DEMANGLED: SerialObject::serialPrint(QString, bool)  (10754 B)

// ADDRESS: FIRMWAREEXE 0x000c8ce8
// SYMBOL: _ZN12SerialObject8printNowEv
// DEMANGLED: SerialObject::printNow()  (472 B)

// ADDRESS: FIRMWAREEXE 0x000c8ec0
// SYMBOL: _Z12printPthreadPv
// DEMANGLED: printPthread(void*)  (404 B)

// ADDRESS: FIRMWAREEXE 0x000c9054
// SYMBOL: _ZN12SerialObject9printFileERK7QStringb
// DEMANGLED: SerialObject::printFile(QString const&, bool)  (14346 B)

// ADDRESS: FIRMWAREEXE 0x000cc87c
// SYMBOL: _ZN17RecoveryPrintInfoD2Ev
// DEMANGLED: RecoveryPrintInfo::~RecoveryPrintInfo()  (176 B)
