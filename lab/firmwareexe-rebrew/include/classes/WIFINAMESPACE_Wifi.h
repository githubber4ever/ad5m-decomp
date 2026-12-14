#ifndef REBREW_SCAFFOLD_WIFINAMESPACE_WIFI_H
#define REBREW_SCAFFOLD_WIFINAMESPACE_WIFI_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d9018) & vtable (_ZTV @ 0x003d9028)
class WIFINAMESPACE::Wifi : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d8d20, super=QObject)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: evt_wificonnecting(QString)
    //   signal: evt_wificonnect_success(QString)
    //   signal: evt_wificonnect_failed(QString)
    //   signal: evt_wifidisconnect(QString)
    //   signal: evt_delay_start()
    //   signal: emitScanFinished(int)
    //   signal: sigWifiNoNet(bool)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   send_evt_wificonnecting(QString)
    //   slot:   send_evt_wificonnect_success(QString)
    //   slot:   send_evt_wificonnect_failed(QString)
    //   slot:   send_evt_wifidisconnect(QString)
    //   slot:   send_evt_delay_start()
    //   slot:   slt_dhcp_check()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00269b80: WIFINAMESPACE::Wifi::metaObject() const
    // slot[ 1] @ 0x00269f64: WIFINAMESPACE::Wifi::qt_metacast(char const*)
    // slot[ 2] @ 0x00269f90: WIFINAMESPACE::Wifi::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000d3c78: WIFINAMESPACE::Wifi::~Wifi()
    // slot[ 4] @ 0x000d3d88: WIFINAMESPACE::Wifi::~Wifi()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x000d393c (828 B) _ZN13WIFINAMESPACE4Wifi16getConfigCountryEv
    //   WIFINAMESPACE::Wifi::getConfigCountry();
    // 0x000d3c78 (272 B) _ZN13WIFINAMESPACE4WifiD1Ev
    //   WIFINAMESPACE::Wifi::~Wifi();
    // 0x000d3c78 (272 B) _ZN13WIFINAMESPACE4WifiD2Ev
    //   WIFINAMESPACE::Wifi::~Wifi();
    // 0x000d3d88 (18 B) _ZN13WIFINAMESPACE4WifiD0Ev
    //   WIFINAMESPACE::Wifi::~Wifi();
    // 0x000d3d9c (424 B) _ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject
    //   WIFINAMESPACE::Wifi::Wifi(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, QObject*);
    // 0x000d3d9c (424 B) _ZN13WIFINAMESPACE4WifiC1ERKSsS2_P7QObject
    //   WIFINAMESPACE::Wifi::Wifi(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, QObject*);
    // 0x000d3f44 (158 B) _ZN13WIFINAMESPACE4Wifi13getScanResultERSt4listINS_9wifi_ap_tESaIS2_EE
    //   WIFINAMESPACE::Wifi::getScanResult(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&);
    // 0x000d3fe4 (286 B) _ZN13WIFINAMESPACE4Wifi14slt_dhcp_checkEv
    //   WIFINAMESPACE::Wifi::slt_dhcp_check();
    // 0x000d4104 (416 B) _ZN13WIFINAMESPACE4Wifi10wifiApStopEv
    //   WIFINAMESPACE::Wifi::wifiApStop();
    // 0x000d42a4 (664 B) _ZN13WIFINAMESPACE4Wifi12wifiApConfigESsSs
    //   WIFINAMESPACE::Wifi::wifiApConfig(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x000d453c (496 B) _ZN13WIFINAMESPACE4Wifi11wifiStaStopEv
    //   WIFINAMESPACE::Wifi::wifiStaStop();
    // 0x000d472c (488 B) _ZN13WIFINAMESPACE4Wifi11wifiApStartEv
    //   WIFINAMESPACE::Wifi::wifiApStart();
    // 0x000d4914 (344 B) _ZN13WIFINAMESPACE4Wifi16startWifiPthreadEv
    //   WIFINAMESPACE::Wifi::startWifiPthread();
    // 0x000d4a6c (2030 B) _ZN13WIFINAMESPACE4Wifi16parseScanResultsERK7QStringRSt4listINS_9wifi_ap_tESaIS5_EE
    //   WIFINAMESPACE::Wifi::parseScanResults(QString const&, std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&);
    // 0x000d525c (3140 B) _ZN13WIFINAMESPACE4Wifi4scanERSt4listINS_9wifi_ap_tESaIS2_EE
    //   WIFINAMESPACE::Wifi::scan(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&);
    // 0x000d5ea0 (300 B) _ZN13WIFINAMESPACE4Wifi23send_evt_wificonnectingE7QString
    //   WIFINAMESPACE::Wifi::send_evt_wificonnecting(QString);
    // 0x000d5fcc (372 B) _ZN13WIFINAMESPACE4Wifi28send_evt_wificonnect_successE7QString
    //   WIFINAMESPACE::Wifi::send_evt_wificonnect_success(QString);
    // 0x000d6140 (332 B) _ZN13WIFINAMESPACE4Wifi27send_evt_wificonnect_failedE7QString
    //   WIFINAMESPACE::Wifi::send_evt_wificonnect_failed(QString);
    // 0x000d628c (264 B) _ZN13WIFINAMESPACE4Wifi20send_evt_delay_startEv
    //   WIFINAMESPACE::Wifi::send_evt_delay_start();
    // 0x000d6394 (368 B) _ZN13WIFINAMESPACE4Wifi23send_evt_wifidisconnectE7QString
    //   WIFINAMESPACE::Wifi::send_evt_wifidisconnect(QString);
    // 0x000d6504 (2402 B) _ZN13WIFINAMESPACE4Wifi15HotPointManagerEv
    //   WIFINAMESPACE::Wifi::HotPointManager();
    // 0x000d6e68 (154 B) _ZN13WIFINAMESPACE4Wifi13getDisConnectEv
    //   WIFINAMESPACE::Wifi::getDisConnect();
    // 0x000d6f04 (348 B) _ZN13WIFINAMESPACE4Wifi13getCurConnectEv
    //   WIFINAMESPACE::Wifi::getCurConnect();
    // 0x000d7060 (416 B) _ZN13WIFINAMESPACE4Wifi15wifiAutoConnectEv
    //   WIFINAMESPACE::Wifi::wifiAutoConnect();
    // 0x000d7200 (364 B) _ZN13WIFINAMESPACE4Wifi19exec_cmd_get_outputERKSsRSs
    //   WIFINAMESPACE::Wifi::exec_cmd_get_output(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x000d736c (316 B) _ZN13WIFINAMESPACE4Wifi16ping_net_addressERKSs
    //   WIFINAMESPACE::Wifi::ping_net_address(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000d74a8 (780 B) _ZN13WIFINAMESPACE4Wifi10setCountryERKSs
    //   WIFINAMESPACE::Wifi::setCountry(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000d77b4 (1732 B) _ZN13WIFINAMESPACE4Wifi20writeCountryToConfigERKSs
    //   WIFINAMESPACE::Wifi::writeCountryToConfig(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000d7e78 (844 B) _ZN13WIFINAMESPACE4Wifi10getCountryEv
    //   WIFINAMESPACE::Wifi::getCountry();
    // 0x000d81c4 (920 B) _ZN13WIFINAMESPACE4Wifi12wifiStaStartEv
    //   WIFINAMESPACE::Wifi::wifiStaStart();
    // 0x000d855c (938 B) _ZN13WIFINAMESPACE4Wifi13getUrlCountryEv
    //   WIFINAMESPACE::Wifi::getUrlCountry();
    // 0x000d8908 (448 B) _ZN13WIFINAMESPACE4Wifi21startWifiNoNetMonitorEv
    //   WIFINAMESPACE::Wifi::startWifiNoNetMonitor();
    // 0x000d8ac8 (4 B) _ZN13WIFINAMESPACE4Wifi22checkAndSetWifiCountryEv
    //   WIFINAMESPACE::Wifi::checkAndSetWifiCountry();
    // 0x000d8acc (1744 B) _ZN13WIFINAMESPACE4Wifi18doWifiNoNetMonitorEv
    //   WIFINAMESPACE::Wifi::doWifiNoNetMonitor();
    // 0x000d91a8 (352 B) _ZN13WIFINAMESPACE4Wifi13removeOldSsidEv
    //   WIFINAMESPACE::Wifi::removeOldSsid();
    // 0x000d9308 (744 B) _ZN13WIFINAMESPACE4Wifi10removeSsidE7QString
    //   WIFINAMESPACE::Wifi::removeSsid(QString);
    // 0x000d9b90 (2422 B) _ZN13WIFINAMESPACE4Wifi11wifiConnectERNS_8WifiInfoE
    //   WIFINAMESPACE::Wifi::wifiConnect(WIFINAMESPACE::WifiInfo&);
    // 0x000dad30 (1770 B) _ZN13WIFINAMESPACE4Wifi14wpaScanResultsERSt4listINS_9wifi_ap_tESaIS2_EE
    //   WIFINAMESPACE::Wifi::wpaScanResults(std::list<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >&);
    // 0x000db41c (928 B) _ZN13WIFINAMESPACE4Wifi4scanEv
    //   WIFINAMESPACE::Wifi::scan();
    // 0x00269b80 (20 B) _ZNK13WIFINAMESPACE4Wifi10metaObjectEv
    //   WIFINAMESPACE::Wifi::metaObject() const;
    // 0x00269b94 (756 B) _ZN13WIFINAMESPACE4Wifi18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   WIFINAMESPACE::Wifi::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00269e88 (30 B) _ZN13WIFINAMESPACE4Wifi18evt_wificonnectingE7QString
    //   WIFINAMESPACE::Wifi::evt_wificonnecting(QString);
    // 0x00269ea8 (30 B) _ZN13WIFINAMESPACE4Wifi23evt_wificonnect_successE7QString
    //   WIFINAMESPACE::Wifi::evt_wificonnect_success(QString);
    // 0x00269ec8 (30 B) _ZN13WIFINAMESPACE4Wifi22evt_wificonnect_failedE7QString
    //   WIFINAMESPACE::Wifi::evt_wificonnect_failed(QString);
    // 0x00269ee8 (30 B) _ZN13WIFINAMESPACE4Wifi18evt_wifidisconnectE7QString
    //   WIFINAMESPACE::Wifi::evt_wifidisconnect(QString);
    // 0x00269f08 (16 B) _ZN13WIFINAMESPACE4Wifi15evt_delay_startEv
    //   WIFINAMESPACE::Wifi::evt_delay_start();
    // 0x00269f18 (34 B) _ZN13WIFINAMESPACE4Wifi16emitScanFinishedEi
    //   WIFINAMESPACE::Wifi::emitScanFinished(int);
    // 0x00269f3c (38 B) _ZN13WIFINAMESPACE4Wifi12sigWifiNoNetEb
    //   WIFINAMESPACE::Wifi::sigWifiNoNet(bool);
    // 0x00269f64 (44 B) _ZN13WIFINAMESPACE4Wifi11qt_metacastEPKc
    //   WIFINAMESPACE::Wifi::qt_metacast(char const*);
    // 0x00269f90 (48 B) _ZN13WIFINAMESPACE4Wifi11qt_metacallEN11QMetaObject4CallEiPPv
    //   WIFINAMESPACE::Wifi::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_WIFINAMESPACE_WIFI_H
