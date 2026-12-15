/* Auto-scaffolded TU skeleton from STT_FILE 'printList.cpp'
 * Total: 45 funcs (35,260 B), unmatched: 38 funcs */
// Canonical layout: include/classes/PrintList.h (QObject 8B;
// QReadWriteLock m_lock@+0x08; _Vector_base triple m_vec@+0x0c;
// ff_batch9_utils_app.cpp ctor @0x000aa764). Bodies remain
// firstparty-matching lane.
// Attribution (2026-12-14, corrected 2026-12-15, re-verified
// 2026-12-15 lane 16): weak template/clone rows below
// (QVector<QXmlStreamAttribute> free/realloc, QRead/WriteLocker
// unlock, std::vector<GcodeFileInfo> dtor/operator=/insert,
// std::list<ffsdk::FileInfo> merge/sort, std::deque<Json::...>
// destroy, basic_fstream close .part.17, _M_dispose .part.7
// @0x000aa47c) are third-party library code (Qt 4.8.6 /
// libstdc++ GCC 4.9.4 / jsoncpp weak templates), not
// first-party PrintList members; _M_dispose .part.7 has no
// toml row and does not match `--archive libstdc++.a
// --dry-run` (5 recorded rows, 170B, reproduced lane 16) --
// register via a source-TU `rebrew match-lib --apply` (toml
// outside scope). Only PrintList::/GcodeFileInfo/SliceInfo
// own members are first-party; PrintList::initialize
// @0x000aa800 stays first-party FUNCTION (2B).

// ADDRESS: FIRMWAREEXE 0x00035fc0
// SYMBOL: _GLOBAL__sub_I__ZN9PrintList11getInstanceEv
// DEMANGLED: _GLOBAL__sub_I__ZN9PrintList11getInstanceEv  (154 B)

// ADDRESS: FIRMWAREEXE 0x000aa47c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.7
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.7]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000aa4c4
// SYMBOL: _ZNSt13basic_fstreamIcSt11char_traitsIcEE5closeEv.part.17
// DEMANGLED: std::basic_fstream<char, std::char_traits<char> >::close() [clone .part.17]  (18 B)

// ADDRESS: FIRMWAREEXE 0x000aa4d8
// SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE4freeEP16QVectorTypedDataIS0_E.isra.39
// DEMANGLED: QVector<QXmlStreamAttribute>::free(QVectorTypedData<QXmlStreamAttribute>*) [clone .isra.39]  (54 B)

// ADDRESS: FIRMWAREEXE 0x000aa510
// SYMBOL: _ZN9PrintListD1Ev
// DEMANGLED: PrintList::~PrintList()  (140 B)

// ADDRESS: FIRMWAREEXE 0x000aa59c
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.127
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.127]  (456 B)

// ADDRESS: FIRMWAREEXE 0x000aa804
// SYMBOL: _ZN9PrintList9printListEv
// DEMANGLED: PrintList::printList()  (356 B)

// ADDRESS: FIRMWAREEXE 0x000aa968
// SYMBOL: _ZN9PrintList11getFileInfoE7QString
// DEMANGLED: PrintList::getFileInfo(QString)  (468 B)

// ADDRESS: FIRMWAREEXE 0x000aab3c
// SYMBOL: _ZN9PrintList6removeE7QString
// DEMANGLED: PrintList::remove(QString)  (684 B)

// ADDRESS: FIRMWAREEXE 0x000aade8
// SYMBOL: _ZN9PrintList9listClearEv
// DEMANGLED: PrintList::listClear()  (186 B)

// ADDRESS: FIRMWAREEXE 0x000aaea4
// SYMBOL: _ZN9PrintList7timeSumE7QString
// DEMANGLED: PrintList::timeSum(QString)  (274 B)

// ADDRESS: FIRMWAREEXE 0x000aafb8
// SYMBOL: _ZN9PrintList15creatSoltIdFileEv
// DEMANGLED: PrintList::creatSoltIdFile()  (1678 B)

// ADDRESS: FIRMWAREEXE 0x000ab648
// SYMBOL: _ZN9PrintList9parseFileEv
// DEMANGLED: PrintList::parseFile()  (1180 B)

// ADDRESS: FIRMWAREEXE 0x000abae4
// SYMBOL: _ZN9PrintList13getFileSlotIdE7QString
// DEMANGLED: PrintList::getFileSlotId(QString)  (772 B)

// ADDRESS: FIRMWAREEXE 0x000abde8
// SYMBOL: _ZN9PrintList16getFileIfsEnableE7QString
// DEMANGLED: PrintList::getFileIfsEnable(QString)  (596 B)

// ADDRESS: FIRMWAREEXE 0x000ac03c
// SYMBOL: _ZN9PrintList16deleteFileSlotIdE7QString
// DEMANGLED: PrintList::deleteFileSlotId(QString)  (900 B)

// ADDRESS: FIRMWAREEXE 0x000ac3c0
// SYMBOL: _ZN9PrintList19addFileSlotIdToJsonE7QStringPiib
// DEMANGLED: PrintList::addFileSlotIdToJson(QString, int*, int, bool)  (3292 B)

// ADDRESS: FIRMWAREEXE 0x000ad09c
// SYMBOL: _ZN9PrintList13startFileScanEv
// DEMANGLED: PrintList::startFileScan()  (590 B)

// ADDRESS: FIRMWAREEXE 0x000ad2ec
// SYMBOL: _ZN9PrintList22read3mfSliceConfigFileE7QString
// DEMANGLED: PrintList::read3mfSliceConfigFile(QString)  (2932 B)

// ADDRESS: FIRMWAREEXE 0x000ade60
// SYMBOL: _ZN9PrintList17unZip3MfPrintFileE7QString
// DEMANGLED: PrintList::unZip3MfPrintFile(QString)  (2824 B)

// ADDRESS: FIRMWAREEXE 0x000ae968
// SYMBOL: _ZN9PrintList16getGcodeFileInfoERK7QString
// DEMANGLED: PrintList::getGcodeFileInfo(QString const&)  (5104 B)

// ADDRESS: FIRMWAREEXE 0x000afd58
// SYMBOL: _ZN9PrintList18getFileInfoOrParseERK7QString
// DEMANGLED: PrintList::getFileInfoOrParse(QString const&)  (1694 B)

// ADDRESS: FIRMWAREEXE 0x000b03f8
// SYMBOL: _ZN9PrintList3addE7QString
// DEMANGLED: PrintList::add(QString)  (666 B)

// ADDRESS: FIRMWAREEXE 0x000b0694
// SYMBOL: _ZN9PrintList8addFrontE7QString
// DEMANGLED: PrintList::addFront(QString)  (410 B)

// ADDRESS: FIRMWAREEXE 0x000b0830
// SYMBOL: _ZN9PrintList10doFileScanEv
// DEMANGLED: PrintList::doFileScan()  (4008 B)

// ADDRESS: FIRMWAREEXE 0x000b17e8
// SYMBOL: _ZN11QReadLocker6unlockEv
// DEMANGLED: QReadLocker::unlock()  (22 B)

// ADDRESS: FIRMWAREEXE 0x000b1800
// SYMBOL: _ZN12QWriteLocker6unlockEv
// DEMANGLED: QWriteLocker::unlock()  (22 B)

// ADDRESS: FIRMWAREEXE 0x000b1818
// SYMBOL: _ZN13GcodeFileInfoD2Ev
// DEMANGLED: GcodeFileInfo::~GcodeFileInfo()  (92 B)

// ADDRESS: FIRMWAREEXE 0x000b1874
// SYMBOL: _ZN9SliceInfoD2Ev
// DEMANGLED: SliceInfo::~SliceInfo()  (92 B)

// ADDRESS: FIRMWAREEXE 0x000b18f8
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EED2Ev
// DEMANGLED: std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> >::~vector()  (116 B)

// ADDRESS: FIRMWAREEXE 0x000b196c
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EEaSERKS2_
// DEMANGLED: std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> >::operator=(std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> > const&)  (854 B)

// ADDRESS: FIRMWAREEXE 0x000b1cc4
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE13_M_insert_auxIIS0_EEEvN9__gnu_cxx17__normal_iteratorIPS0_S2_EEDpOT_
// DEMANGLED: void std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> >::_M_insert_aux<GcodeFileInfo>(__gnu_cxx::__normal_iterator<GcodeFileInfo*, std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> > >, GcodeFileInfo&&)  (1296 B)

// ADDRESS: FIRMWAREEXE 0x000b21d4
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE13_M_insert_auxIIRKS0_EEEvN9__gnu_cxx17__normal_iteratorIPS0_S2_EEDpOT_
// DEMANGLED: void std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> >::_M_insert_aux<GcodeFileInfo const&>(__gnu_cxx::__normal_iterator<GcodeFileInfo*, std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> > >, GcodeFileInfo const&)  (1296 B)

// ADDRESS: FIRMWAREEXE 0x000b26e4
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE6insertEN9__gnu_cxx17__normal_iteratorIPKS0_S2_EERS5_
// DEMANGLED: std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> >::insert(__gnu_cxx::__normal_iterator<GcodeFileInfo const*, std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> > >, GcodeFileInfo const&)  (434 B)

// ADDRESS: FIRMWAREEXE 0x000b2898
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE19_M_emplace_back_auxIJRKS0_EEEvDpOT_
// DEMANGLED: void std::vector<GcodeFileInfo, std::allocator<GcodeFileInfo> >::_M_emplace_back_aux<GcodeFileInfo const&>(GcodeFileInfo const&)  (578 B)

// ADDRESS: FIRMWAREEXE 0x000b2adc
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI12compare_timeEEvOS3_T_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::merge<compare_time>(std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >&&, compare_time)  (74 B)

// ADDRESS: FIRMWAREEXE 0x000b2b28
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI12compare_timeEEvT_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::sort<compare_time>(compare_time)  (218 B)

// ADDRESS: FIRMWAREEXE 0x000b2c04
// SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE7reallocEii
// DEMANGLED: QVector<QXmlStreamAttribute>::realloc(int, int)  (344 B)
