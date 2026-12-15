/* Auto-scaffolded TU skeleton from STT_FILE 'Wifi.cpp'
 * Total: 59 funcs (35,710 B), unmatched: 49 funcs */
// Canonical layout: include/classes/WIFINAMESPACE_Wifi.h.
// Attribution (2026-12-14, corrected 2026-12-15, re-verified
// 2026-12-15 lane 16): weak template/clone rows below
// (QList<wifi_ap_t> free/dtor/detach_helper_grow/append,
// std::list<wifi_ap_t> assign/merge/sort/_M_clear,
// basic_stringbuf dtors, _M_dispose .part.4 @0x000d3748) are
// third-party library code (Qt 4.8.6 / libstdc++ GCC 4.9.4
// weak templates), not first-party Wifi members; _M_dispose
// .part.4 has no toml row and does not match
// `--archive libstdc++.a --dry-run` (5 recorded rows, 170B,
// reproduced lane 16) -- register via a source-TU
// `rebrew match-lib --apply` (toml outside scope). Only
// WIFINAMESPACE::Wifi members (and WifiInfo accessors bound
// in first-party TUs) are first-party. _GLOBAL__sub_I is
// TU-init glue.

// ADDRESS: FIRMWAREEXE 0x0003641c
// SYMBOL: _GLOBAL__sub_I__ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject
// DEMANGLED: _GLOBAL__sub_I__ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject  (148 B)

// ADDRESS: FIRMWAREEXE 0x000d3748
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.4
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.4]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000d3824
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE4freeEPN9QListData4DataE.isra.30
// DEMANGLED: QList<WIFINAMESPACE::wifi_ap_t>::free(QListData::Data*) [clone .isra.30]  (278 B)

// ADDRESS: FIRMWAREEXE 0x000d393c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16getConfigCountryEv
// DEMANGLED: WIFINAMESPACE::Wifi::getConfigCountry()  (828 B)

// ADDRESS: FIRMWAREEXE 0x000d3c78
// SYMBOL: _ZN13WIFINAMESPACE4WifiD1Ev
// DEMANGLED: WIFINAMESPACE::Wifi::~Wifi()  (272 B)

// ADDRESS: FIRMWAREEXE 0x000d3d9c
// SYMBOL: _ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject
// DEMANGLED: WIFINAMESPACE::Wifi::Wifi(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, QObject*)  (424 B)

// ADDRESS: FIRMWAREEXE 0x000d3fe4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi14slt_dhcp_checkEv
// DEMANGLED: WIFINAMESPACE::Wifi::slt_dhcp_check()  (286 B)

// ADDRESS: FIRMWAREEXE 0x000d4104
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10wifiApStopEv
// DEMANGLED: WIFINAMESPACE::Wifi::wifiApStop()  (416 B)

// ADDRESS: FIRMWAREEXE 0x000d42a4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi12wifiApConfigESsSs
// DEMANGLED: WIFINAMESPACE::Wifi::wifiApConfig(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (664 B)

// ADDRESS: FIRMWAREEXE 0x000d453c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiStaStopEv
// DEMANGLED: WIFINAMESPACE::Wifi::wifiStaStop()  (496 B)

// ADDRESS: FIRMWAREEXE 0x000d472c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiApStartEv
// DEMANGLED: WIFINAMESPACE::Wifi::wifiApStart()  (488 B)

// ADDRESS: FIRMWAREEXE 0x000d4914
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16startWifiPthreadEv
// DEMANGLED: WIFINAMESPACE::Wifi::startWifiPthread()  (344 B)

// ADDRESS: FIRMWAREEXE 0x000d4a6c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16parseScanResultsERK7QStringRSt4listINS_9wifi_ap_tESaIS5_EE
// DEMANGLED: WIFINAMESPACE::Wifi::parseScanResults(QString const&, std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&)  (2030 B)

// ADDRESS: FIRMWAREEXE 0x000d525c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi4scanERSt4listINS_9wifi_ap_tESaIS2_EE
// DEMANGLED: WIFINAMESPACE::Wifi::scan(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&)  (3140 B)

// ADDRESS: FIRMWAREEXE 0x000d5ea0
// SYMBOL: _ZN13WIFINAMESPACE4Wifi23send_evt_wificonnectingE7QString
// DEMANGLED: WIFINAMESPACE::Wifi::send_evt_wificonnecting(QString)  (300 B)

// ADDRESS: FIRMWAREEXE 0x000d5fcc
// SYMBOL: _ZN13WIFINAMESPACE4Wifi28send_evt_wificonnect_successE7QString
// DEMANGLED: WIFINAMESPACE::Wifi::send_evt_wificonnect_success(QString)  (372 B)

// ADDRESS: FIRMWAREEXE 0x000d6140
// SYMBOL: _ZN13WIFINAMESPACE4Wifi27send_evt_wificonnect_failedE7QString
// DEMANGLED: WIFINAMESPACE::Wifi::send_evt_wificonnect_failed(QString)  (332 B)

// ADDRESS: FIRMWAREEXE 0x000d628c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi20send_evt_delay_startEv
// DEMANGLED: WIFINAMESPACE::Wifi::send_evt_delay_start()  (264 B)

// ADDRESS: FIRMWAREEXE 0x000d6394
// SYMBOL: _ZN13WIFINAMESPACE4Wifi23send_evt_wifidisconnectE7QString
// DEMANGLED: WIFINAMESPACE::Wifi::send_evt_wifidisconnect(QString)  (368 B)

// ADDRESS: FIRMWAREEXE 0x000d6504
// SYMBOL: _ZN13WIFINAMESPACE4Wifi15HotPointManagerEv
// DEMANGLED: WIFINAMESPACE::Wifi::HotPointManager()  (2402 B)

// ADDRESS: FIRMWAREEXE 0x000d6e68
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getDisConnectEv
// DEMANGLED: WIFINAMESPACE::Wifi::getDisConnect()  (154 B)

// ADDRESS: FIRMWAREEXE 0x000d6f04
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getCurConnectEv
// DEMANGLED: WIFINAMESPACE::Wifi::getCurConnect()  (348 B)

// ADDRESS: FIRMWAREEXE 0x000d7060
// SYMBOL: _ZN13WIFINAMESPACE4Wifi15wifiAutoConnectEv
// DEMANGLED: WIFINAMESPACE::Wifi::wifiAutoConnect()  (416 B)

// ADDRESS: FIRMWAREEXE 0x000d736c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16ping_net_addressERKSs
// DEMANGLED: WIFINAMESPACE::Wifi::ping_net_address(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (316 B)

// ADDRESS: FIRMWAREEXE 0x000d74a8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10setCountryERKSs
// DEMANGLED: WIFINAMESPACE::Wifi::setCountry(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (780 B)

// ADDRESS: FIRMWAREEXE 0x000d77b4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi20writeCountryToConfigERKSs
// DEMANGLED: WIFINAMESPACE::Wifi::writeCountryToConfig(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1732 B)

// ADDRESS: FIRMWAREEXE 0x000d7e78
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10getCountryEv
// DEMANGLED: WIFINAMESPACE::Wifi::getCountry()  (844 B)

// ADDRESS: FIRMWAREEXE 0x000d81c4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi12wifiStaStartEv
// DEMANGLED: WIFINAMESPACE::Wifi::wifiStaStart()  (920 B)

// ADDRESS: FIRMWAREEXE 0x000d855c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getUrlCountryEv
// DEMANGLED: WIFINAMESPACE::Wifi::getUrlCountry()  (938 B)

// ADDRESS: FIRMWAREEXE 0x000d8908
// SYMBOL: _ZN13WIFINAMESPACE4Wifi21startWifiNoNetMonitorEv
// DEMANGLED: WIFINAMESPACE::Wifi::startWifiNoNetMonitor()  (448 B)

// ADDRESS: FIRMWAREEXE 0x000d8acc
// SYMBOL: _ZN13WIFINAMESPACE4Wifi18doWifiNoNetMonitorEv
// DEMANGLED: WIFINAMESPACE::Wifi::doWifiNoNetMonitor()  (1744 B)

// ADDRESS: FIRMWAREEXE 0x000d91a8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13removeOldSsidEv
// DEMANGLED: WIFINAMESPACE::Wifi::removeOldSsid()  (352 B)

// ADDRESS: FIRMWAREEXE 0x000d9308
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10removeSsidE7QString
// DEMANGLED: WIFINAMESPACE::Wifi::removeSsid(QString)  (744 B)

// ADDRESS: FIRMWAREEXE 0x000d95f0
// SYMBOL: _ZN13WIFINAMESPACE11Wifi_MoniteEPv
// DEMANGLED: WIFINAMESPACE::Wifi_Monite(void*)  (1440 B)

// ADDRESS: FIRMWAREEXE 0x000d9b90
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiConnectERNS_8WifiInfoE
// DEMANGLED: WIFINAMESPACE::Wifi::wifiConnect(WIFINAMESPACE::WifiInfo&)  (2422 B)

// ADDRESS: FIRMWAREEXE 0x000da508
// SYMBOL: _ZN13WIFINAMESPACEL13waitWlanReadyERKSsii.constprop.63
// DEMANGLED: WIFINAMESPACE::waitWlanReady(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, int) [clone .constprop.63]  (656 B)

// ADDRESS: FIRMWAREEXE 0x000da798
// SYMBOL: _ZN13WIFINAMESPACEL16runWpaScanRoundsERKSsi.constprop.64
// DEMANGLED: WIFINAMESPACE::runWpaScanRounds(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int) [clone .constprop.64]  (1432 B)

// ADDRESS: FIRMWAREEXE 0x000dad30
// SYMBOL: _ZN13WIFINAMESPACE4Wifi14wpaScanResultsERSt4listINS_9wifi_ap_tESaIS2_EE
// DEMANGLED: WIFINAMESPACE::Wifi::wpaScanResults(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&)  (1770 B)

// ADDRESS: FIRMWAREEXE 0x000db41c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi4scanEv
// DEMANGLED: WIFINAMESPACE::Wifi::scan()  (928 B)

// ADDRESS: FIRMWAREEXE 0x000db8b4
// SYMBOL: _ZNSt15basic_stringbufIcSt11char_traitsIcESaIcEED2Ev
// DEMANGLED: std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::~basic_stringbuf()  (116 B)

// ADDRESS: FIRMWAREEXE 0x000db928
// SYMBOL: _ZNSt15basic_stringbufIcSt11char_traitsIcESaIcEED0Ev
// DEMANGLED: std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::~basic_stringbuf()  (124 B)

// ADDRESS: FIRMWAREEXE 0x000db9a4
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEED2Ev
// DEMANGLED: QList<WIFINAMESPACE::wifi_ap_t>::~QList()  (36 B)

// ADDRESS: FIRMWAREEXE 0x000db9c8
// SYMBOL: _ZNSt10_List_baseIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE8_M_clearEv
// DEMANGLED: std::_List_base<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >::_M_clear()  (294 B)

// ADDRESS: FIRMWAREEXE 0x000dbaf0
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EEaSERKS3_
// DEMANGLED: std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >::operator=(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> > const&)  (522 B)

// ADDRESS: FIRMWAREEXE 0x000dbcfc
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE18_M_assign_dispatchISt14_List_iteratorIS1_EEEvT_S7_St12__false_type
// DEMANGLED: void std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >::_M_assign_dispatch<std::_List_iterator<WIFINAMESPACE::wifi_ap_t> >(std::_List_iterator<WIFINAMESPACE::wifi_ap_t>, std::_List_iterator<WIFINAMESPACE::wifi_ap_t>, std::__false_type)  (510 B)

// ADDRESS: FIRMWAREEXE 0x000dbefc
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE18detach_helper_growEii
// DEMANGLED: QList<WIFINAMESPACE::wifi_ap_t>::detach_helper_grow(int, int)  (336 B)

// ADDRESS: FIRMWAREEXE 0x000dc04c
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE6appendERKS1_
// DEMANGLED: QList<WIFINAMESPACE::wifi_ap_t>::append(WIFINAMESPACE::wifi_ap_t const&)  (200 B)

// ADDRESS: FIRMWAREEXE 0x000dc114
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE5mergeINS0_11compare_dbmEEEvOS3_T_
// DEMANGLED: void std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >::merge<WIFINAMESPACE::compare_dbm>(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&&, WIFINAMESPACE::compare_dbm)  (74 B)

// ADDRESS: FIRMWAREEXE 0x000dc160
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE4sortINS0_11compare_dbmEEEvT_
// DEMANGLED: void std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >::sort<WIFINAMESPACE::compare_dbm>(WIFINAMESPACE::compare_dbm)  (218 B)
