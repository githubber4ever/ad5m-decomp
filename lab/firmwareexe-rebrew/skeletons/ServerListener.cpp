/* Auto-scaffolded TU skeleton from STT_FILE 'ServerListener.cpp'
 * Total: 66 funcs (35,144 B), unmatched: 53 funcs (34,892 B; 252 B matched)
 * Library cluster (2 clones, route via match-lib, not FUNCTION):
 *  - std::string::_Rep::_M_dispose .part.0 @0x000f983c (70B) — libstdc++
 *  - std::default_delete<FanRunInfo> .isra.13 @0x000f9884 (22B) — libstdc++
 * Probed 2026-12-15: libstdc++.a match-lib matches only .part.2/.part.3
 * _M_dispose (already bound); .part.0/.isra clones stay unmatchable by
 * symbol-mode match-lib. Keep unbound LIBRARY, never FUNCTION.
 * std::* in ServerListener method signatures is first-party, not LIBRARY.
 * _GLOBAL__sub_I @0x00036f68 (274B) is first-party TU-startup.
 * Canonical layout: include/classes/ServerListener.h (QObject +
 * ffsdk::CommServer::CommListener @+0x8; _ZTI @0x3da2d8 32B,
 * _ZTV @0x3da2f8 96B). Bodies below anchor against that header. */

// ADDRESS: FIRMWAREEXE 0x00036f68
// SYMBOL: _GLOBAL__sub_I__ZN14ServerListenerC2Ev
// DEMANGLED: _GLOBAL__sub_I__ZN14ServerListenerC2Ev  (274 B)

// ADDRESS: FIRMWAREEXE 0x000f983c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// ADDRESS: FIRMWAREEXE 0x000f9884
// SYMBOL: _ZNKSt14default_deleteI10FanRunInfoEclEPS0_.isra.13
// DEMANGLED: std::default_delete<FanRunInfo>::operator()(FanRunInfo*) const [clone .isra.13]  (22 B)

// ADDRESS: FIRMWAREEXE 0x000f989c
// SYMBOL: _ZN14ServerListener17initOrcaMulticastEv
// DEMANGLED: ServerListener::initOrcaMulticast()  (428 B)

// ADDRESS: FIRMWAREEXE 0x000f9a90
// SYMBOL: _ZN14ServerListener8cmd_M104ERKSsRSs
// DEMANGLED: ServerListener::cmd_M104(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (400 B)

// ADDRESS: FIRMWAREEXE 0x000f9c20
// SYMBOL: _ZN14ServerListener16getMachineStatusE14Machine_Status
// DEMANGLED: ServerListener::getMachineStatus(Machine_Status)  (666 B)

// ADDRESS: FIRMWAREEXE 0x000f9ebc
// SYMBOL: _ZN14ServerListener8cmd_M140ERKSsRSs
// DEMANGLED: ServerListener::cmd_M140(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (412 B)

// ADDRESS: FIRMWAREEXE 0x000fa058
// SYMBOL: _ZN14ServerListener6cmd_G1ERKSsRSs
// DEMANGLED: ServerListener::cmd_G1(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (350 B)

// ADDRESS: FIRMWAREEXE 0x000fa1b8
// SYMBOL: _ZN14ServerListener7cmd_G28ERKSsRSs
// DEMANGLED: ServerListener::cmd_G28(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (294 B)

// ADDRESS: FIRMWAREEXE 0x000fa2e0
// SYMBOL: _ZN14ServerListener7cmd_G90ERSs
// DEMANGLED: ServerListener::cmd_G90(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (390 B)

// ADDRESS: FIRMWAREEXE 0x000fa468
// SYMBOL: _ZN14ServerListener7cmd_G91ERSs
// DEMANGLED: ServerListener::cmd_G91(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (394 B)

// ADDRESS: FIRMWAREEXE 0x000fa5f4
// SYMBOL: _ZN14ServerListener7cmd_G92ERKSsRSs
// DEMANGLED: ServerListener::cmd_G92(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (362 B)

// ADDRESS: FIRMWAREEXE 0x000fa7e4
// SYMBOL: _ZN14ServerListenerC1Ev
// DEMANGLED: ServerListener::ServerListener()  (886 B)

// ADDRESS: FIRMWAREEXE 0x000fab5c
// SYMBOL: _ZN14ServerListener19slot_checkHeartBeatEv
// DEMANGLED: ServerListener::slot_checkHeartBeat()  (492 B)

// ADDRESS: FIRMWAREEXE 0x000fad48
// SYMBOL: _ZN14ServerListener7cmd_M17ERSs
// DEMANGLED: ServerListener::cmd_M17(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (476 B)

// ADDRESS: FIRMWAREEXE 0x000faf24
// SYMBOL: _ZN14ServerListener7cmd_M18ERSs
// DEMANGLED: ServerListener::cmd_M18(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (476 B)

// ADDRESS: FIRMWAREEXE 0x000fb100
// SYMBOL: _ZN14ServerListener7cmd_M24ERSs
// DEMANGLED: ServerListener::cmd_M24(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (516 B)

// ADDRESS: FIRMWAREEXE 0x000fb304
// SYMBOL: _ZN14ServerListener7cmd_M25ERSs
// DEMANGLED: ServerListener::cmd_M25(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (514 B)

// ADDRESS: FIRMWAREEXE 0x000fb508
// SYMBOL: _ZN14ServerListener7cmd_M26ERSs
// DEMANGLED: ServerListener::cmd_M26(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (514 B)

// ADDRESS: FIRMWAREEXE 0x000fb70c
// SYMBOL: _ZN14ServerListener7cmd_M27ERSs
// DEMANGLED: ServerListener::cmd_M27(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (658 B)

// ADDRESS: FIRMWAREEXE 0x000fb9a0
// SYMBOL: _ZN14ServerListener8cmd_M105ERSs
// DEMANGLED: ServerListener::cmd_M105(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (432 B)

// ADDRESS: FIRMWAREEXE 0x000fbb50
// SYMBOL: _ZN14ServerListener8cmd_M106ERKSsRSs
// DEMANGLED: ServerListener::cmd_M106(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (748 B)

// ADDRESS: FIRMWAREEXE 0x000fbe3c
// SYMBOL: _ZN14ServerListener8cmd_M107ERKSsRSs
// DEMANGLED: ServerListener::cmd_M107(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (740 B)

// ADDRESS: FIRMWAREEXE 0x000fc120
// SYMBOL: _ZN14ServerListener8cmd_M108ERKSsRSs
// DEMANGLED: ServerListener::cmd_M108(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (458 B)

// ADDRESS: FIRMWAREEXE 0x000fc2ec
// SYMBOL: _ZN14ServerListener8cmd_M112ERSs
// DEMANGLED: ServerListener::cmd_M112(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (456 B)

// ADDRESS: FIRMWAREEXE 0x000fc4b4
// SYMBOL: _ZN14ServerListener8cmd_M114ERSs
// DEMANGLED: ServerListener::cmd_M114(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (664 B)

// ADDRESS: FIRMWAREEXE 0x000fc74c
// SYMBOL: _ZN14ServerListener8cmd_M115ERSs
// DEMANGLED: ServerListener::cmd_M115(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2524 B)

// ADDRESS: FIRMWAREEXE 0x000fd128
// SYMBOL: _ZN14ServerListener8cmd_M119ERSs
// DEMANGLED: ServerListener::cmd_M119(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (1286 B)

// ADDRESS: FIRMWAREEXE 0x000fd630
// SYMBOL: _ZN14ServerListener8cmd_M144ERSs
// DEMANGLED: ServerListener::cmd_M144(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (456 B)

// ADDRESS: FIRMWAREEXE 0x000fd7f8
// SYMBOL: _ZN14ServerListener8cmd_M145ERSs
// DEMANGLED: ServerListener::cmd_M145(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (456 B)

// ADDRESS: FIRMWAREEXE 0x000fd9c0
// SYMBOL: _ZN14ServerListener8cmd_M146ERKSsRSs
// DEMANGLED: ServerListener::cmd_M146(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (564 B)

// ADDRESS: FIRMWAREEXE 0x000fdbf4
// SYMBOL: _ZN14ServerListener8cmd_M601ERSs
// DEMANGLED: ServerListener::cmd_M601(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (560 B)

// ADDRESS: FIRMWAREEXE 0x000fde24
// SYMBOL: _ZN14ServerListener8cmd_M602ERSs
// DEMANGLED: ServerListener::cmd_M602(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (388 B)

// ADDRESS: FIRMWAREEXE 0x000fdfa8
// SYMBOL: _ZN14ServerListener8cmd_M611ERSs
// DEMANGLED: ServerListener::cmd_M611(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (458 B)

// ADDRESS: FIRMWAREEXE 0x000fe174
// SYMBOL: _ZN14ServerListener8cmd_M612ERSs
// DEMANGLED: ServerListener::cmd_M612(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (458 B)

// ADDRESS: FIRMWAREEXE 0x000fe340
// SYMBOL: _ZN14ServerListener8cmd_M650ERSs
// DEMANGLED: ServerListener::cmd_M650(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (364 B)

// ADDRESS: FIRMWAREEXE 0x000fe4ac
// SYMBOL: _ZN14ServerListener8cmd_M651ERSs
// DEMANGLED: ServerListener::cmd_M651(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (582 B)

// ADDRESS: FIRMWAREEXE 0x000fe6f4
// SYMBOL: _ZN14ServerListener8cmd_M652ERSs
// DEMANGLED: ServerListener::cmd_M652(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (582 B)

// ADDRESS: FIRMWAREEXE 0x000fe93c
// SYMBOL: _ZN14ServerListener8cmd_M653ERKSsRSs
// DEMANGLED: ServerListener::cmd_M653(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (458 B)

// ADDRESS: FIRMWAREEXE 0x000feb08
// SYMBOL: _ZN14ServerListener8cmd_M654ERKSsRSs
// DEMANGLED: ServerListener::cmd_M654(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (458 B)

// ADDRESS: FIRMWAREEXE 0x000fecd4
// SYMBOL: _ZN14ServerListener8cmd_M661ERSs
// DEMANGLED: ServerListener::cmd_M661(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (1124 B)

// ADDRESS: FIRMWAREEXE 0x000ff138
// SYMBOL: _ZN14ServerListener8cmd_M663ERKSsRSs
// DEMANGLED: ServerListener::cmd_M663(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (446 B)

// ADDRESS: FIRMWAREEXE 0x000ff2f8
// SYMBOL: _ZN14ServerListener13stopMultiCaseEv
// DEMANGLED: ServerListener::stopMultiCase()  (596 B)

// ADDRESS: FIRMWAREEXE 0x000ff54c
// SYMBOL: _ZN14ServerListener14startMultiCaseESs
// DEMANGLED: ServerListener::startMultiCase(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (1038 B)

// ADDRESS: FIRMWAREEXE 0x000ff95c
// SYMBOL: _ZN14ServerListener8cmd_M610ERKSsRSs
// DEMANGLED: ServerListener::cmd_M610(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (514 B)

// ADDRESS: FIRMWAREEXE 0x000ffb60
// SYMBOL: _ZN14ServerListenerD1Ev
// DEMANGLED: ServerListener::~ServerListener()  (224 B)

// ADDRESS: FIRMWAREEXE 0x000ffc64
// SYMBOL: _ZN14ServerListener12dataReceivedEPKciRb
// DEMANGLED: ServerListener::dataReceived(char const*, int, bool&)  (708 B)

// ADDRESS: FIRMWAREEXE 0x000fff30
// SYMBOL: _ZN14ServerListener18slot_checkSendFileEv
// DEMANGLED: ServerListener::slot_checkSendFile()  (720 B)

// ADDRESS: FIRMWAREEXE 0x00100200
// SYMBOL: _ZN14ServerListener7cmd_M23ERKSsRSs
// DEMANGLED: ServerListener::cmd_M23(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (1164 B)

// ADDRESS: FIRMWAREEXE 0x0010068c
// SYMBOL: _ZN14ServerListener7cmd_M29ERSs
// DEMANGLED: ServerListener::cmd_M29(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (758 B)

// ADDRESS: FIRMWAREEXE 0x00100984
// SYMBOL: _ZN14ServerListener7cmd_M28ERKSsRSs
// DEMANGLED: ServerListener::cmd_M28(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (1934 B)

// ADDRESS: FIRMWAREEXE 0x00101114
// SYMBOL: _ZN14ServerListener8cmd_M662ERKSsRSs
// DEMANGLED: ServerListener::cmd_M662(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (3056 B)

// ADDRESS: FIRMWAREEXE 0x00101d04
// SYMBOL: _ZN14ServerListener11cmdReceivedERKSsiS1_RSsRb
// DEMANGLED: ServerListener::cmdReceived(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool&)  (924 B)
