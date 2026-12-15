/* Auto-scaffolded TU skeleton from STT_FILE 'common.cpp'
 * Total: 30 funcs (33,810 B), unmatched: 27 funcs (33,546 B; 264 B matched)
 * Library clusters (route via match-lib, not FUNCTION):
 *  - libstdc++: _M_dispose .part.0 @0x00032628 (68B)
 *  - Qt 4.8.6 templates: QList<QString>::free .isra.9 @0x000a20e4 (70B),
 *    QMap<int,MFConfig>::freeData .isra.13 @0x000a212c (94B),
 *    QMap<int,MFConfig>::detach_helper @0x000aa3c0 (188B)
 * Probed 2026-12-15 (scoped lane): staged-Qt explicit instantiation
 * (Linaro 4.9.4 -O2 -ffunction-sections, MFConfig={QString,QString})
 * emits QList<QString>::free 0x46B and QMap freeData 0x5eB byte-identical
 * to targets @0xa20e4/@0xa212c modulo blx relocs; detach_helper 0xceB
 * vs 0xbcB target solely EH landing pads (target inlines freeData;
 * -fno-exceptions emits 0xb6B). `rebrew match-lib --archive/--source-dir`
 * returns 0 for these: target symbols carry .isra clones, candidate
 * symbols are uncloned weak. Keep unbound; do not claim as FUNCTION.
 * Same clone barrier for libstdc++ .part.0 _M_dispose (archive matches
 * only .part.2/.part.3 already bound, 0 new via --apply).
 * Global evidence (.symtab): g_file_thum_mutex @0x006a1950, 24B OBJECT
 * GLOBAL .bss (sec26) -- ffsdk::Mutex (pthread_mutex_t 24B; ctor
 * _ZN5ffsdk5MutexC1Ev @0x00278e00 pthread_mutex_init on sole member).
 * Its _GLOBAL__sub_I initializer below (0x00035f70) calls that ctor on
 * &g_file_thum_mutex (this+4 store belongs to preceding ICON_PATH
 * @0x006a194c). Declared nowhere else; sole definition belongs here. */

// ADDRESS: FIRMWAREEXE 0x00032628
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00035f70
// SYMBOL: _GLOBAL__sub_I_g_file_thum_mutex
// DEMANGLED: _GLOBAL__sub_I_g_file_thum_mutex  (80 B)

// ADDRESS: FIRMWAREEXE 0x000a20e4
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.9
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.9]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000a212c
// SYMBOL: _ZN4QMapIi8MFConfigE8freeDataEP8QMapData.isra.13
// DEMANGLED: QMap<int, MFConfig>::freeData(QMapData*) [clone .isra.13]  (94 B)

// ADDRESS: FIRMWAREEXE 0x000a21ec
// SYMBOL: _Z16getEtcMacAddressv
// DEMANGLED: getEtcMacAddress()  (208 B)

// ADDRESS: FIRMWAREEXE 0x000a2360
// SYMBOL: _Z10strToUtf_8RK7QString
// DEMANGLED: strToUtf_8(QString const&)  (172 B)

// ADDRESS: FIRMWAREEXE 0x000a2414
// SYMBOL: _Z10shellQuoteRK7QString
// DEMANGLED: shellQuote(QString const&)  (356 B)

// ADDRESS: FIRMWAREEXE 0x000a2578
// SYMBOL: _Z8gxPixmapRK7QStringiib
// DEMANGLED: gxPixmap(QString const&, int, int, bool)  (864 B)

// ADDRESS: FIRMWAREEXE 0x000a28d8
// SYMBOL: _Z7gxImageRK7QStringiib
// DEMANGLED: gxImage(QString const&, int, int, bool)  (662 B)

// ADDRESS: FIRMWAREEXE 0x000a2b70
// SYMBOL: _Z15ParseXYZEFField7QStringS_
// DEMANGLED: ParseXYZEFField(QString, QString)  (714 B)

// ADDRESS: FIRMWAREEXE 0x000a2e3c
// SYMBOL: _Z12getNetworkIpSsRSs
// DEMANGLED: getNetworkIp(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (566 B)

// ADDRESS: FIRMWAREEXE 0x000a3074
// SYMBOL: _Z13getNetworkMacSsRSs
// DEMANGLED: getNetworkMac(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (884 B)

// ADDRESS: FIRMWAREEXE 0x000a33e8
// SYMBOL: _Z16check_free_spacePKc
// DEMANGLED: check_free_space(char const*)  (734 B)

// ADDRESS: FIRMWAREEXE 0x000a36c8
// SYMBOL: _Z15ethInsertStatusv
// DEMANGLED: ethInsertStatus()  (1378 B)

// ADDRESS: FIRMWAREEXE 0x000a3c2c
// SYMBOL: _Z14createQrenCode7QStringi
// DEMANGLED: createQrenCode(QString, int)  (890 B)

// ADDRESS: FIRMWAREEXE 0x000a3fa8
// SYMBOL: _Z11gcodePixmapRK7QStringiib
// DEMANGLED: gcodePixmap(QString const&, int, int, bool)  (3048 B)

// ADDRESS: FIRMWAREEXE 0x000a4b90
// SYMBOL: _Z17readFileGetPixmapRK7QStringiib
// DEMANGLED: readFileGetPixmap(QString const&, int, int, bool)  (544 B)

// ADDRESS: FIRMWAREEXE 0x000a4db0
// SYMBOL: _Z10gcodeImageRK7QStringiib
// DEMANGLED: gcodeImage(QString const&, int, int, bool)  (2882 B)

// ADDRESS: FIRMWAREEXE 0x000a58f4
// SYMBOL: _Z16readFileGetImageRK7QStringiib
// DEMANGLED: readFileGetImage(QString const&, int, int, bool)  (480 B)

// ADDRESS: FIRMWAREEXE 0x000a5ad4
// SYMBOL: _Z14recoverCfgFileRK7QStringS1_S1_
// DEMANGLED: recoverCfgFile(QString const&, QString const&, QString const&)  (2992 B)

// ADDRESS: FIRMWAREEXE 0x000a6684
// SYMBOL: _Z18setNetworkStaticIp7QString
// DEMANGLED: setNetworkStaticIp(QString)  (4982 B)

// ADDRESS: FIRMWAREEXE 0x000a79fc
// SYMBOL: _Z14savePrinterCfgv
// DEMANGLED: savePrinterCfg()  (612 B)

// ADDRESS: FIRMWAREEXE 0x000a7c60
// SYMBOL: _Z20deleteLevelPrintDatav
// DEMANGLED: deleteLevelPrintData()  (3128 B)

// ADDRESS: FIRMWAREEXE 0x000a8898
// SYMBOL: _Z17addLevelPrintDatav
// DEMANGLED: addLevelPrintData()  (2348 B)

// ADDRESS: FIRMWAREEXE 0x000a91c4
// SYMBOL: _Z13read3mfConfig7QStringR4QMapIi8MFConfigE
// DEMANGLED: read3mfConfig(QString, QMap<int, MFConfig>&)  (3218 B)

// ADDRESS: FIRMWAREEXE 0x000a9e58
// SYMBOL: _Z17resetInitialAnglev
// DEMANGLED: resetInitialAngle()  (1384 B)

// ADDRESS: FIRMWAREEXE 0x000aa3c0
// SYMBOL: _ZN4QMapIi8MFConfigE13detach_helperEv
// DEMANGLED: QMap<int, MFConfig>::detach_helper()  (188 B)
