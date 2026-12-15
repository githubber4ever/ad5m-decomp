/* Auto-scaffolded TU skeleton from STT_FILE 'nimManager.cpp'
 * Total: 43 funcs (31,546 B), unmatched: 26 funcs */

// Consolidation cross-ref (2026-12-14): nimManager.cpp stock TU
// (STT_FILE, 43 funcs/31546B, tu-coverage 17/43 matched).
// 26 unmatched rows below have no rebrew-functions.toml rows
// (skeleton-only). Bound NimManager fragments already live in
// src/firmwareexe/nim_manager.cpp (accessors/disconnectNim/
// nimLogoutSucess + NimDisconnectCB/NimLogoutCB) and interleaved
// neighbours in ff_batch7_app.cpp / flashforge_app_extra.cpp /
// ff_batch8_settings_ui.cpp / ff_batch10_net_cloud.cpp — merging
// them here needs toml rehome (out of scope) and flag
// reconciliation (nim_manager.cpp mixes plain -O2 with Qt-gated
// -ffunction-sections rows); do not merge -O0 ffsdk bodies.
// moc_nimManager.cpp is fully matched (11/11, tu-coverage).
// Skeletons stay outside src/ so rebrew test --all only
// compiles verified TUs.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (first-party FUNCTION only); skeleton std::/Json:: clone rows are instantiation remnants, not TU-defined LIBRARY bodies;
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.

// Meta/vtable evidence (firmwareExe .symtab, sec15 .rodata unless
// noted): _ZN10NimManager16staticMetaObjectE @0x3e7788 (16B) =
// [superdata _ZN7QObject16staticMetaObjectE @0x6a14b8 (16B sec26),
// stringdata _ZL29qt_meta_stringdata_NimManager @0x3e7798 (173B:
// "NimManager\0\0sigNimConnected()\0sigNimLoginFailed()\0msg\0sigNimRecvMsg(std::string)\0sigLogoutPre()\0sigLogouted()\0sigNimDisconnected()\0sigUpdateMsg()\0delayLogin()\0nimCleanup()\0\0"),
// data _ZL23qt_meta_data_NimManager @0x3e7848 (240B); 14-word header
// [rev=6, classname=0, classinfo 0/0, methods=9 @word14,
// props/enums/ctors 0/0, flags=0, signals=7], extradata @0x3e7990];
// _ZTI10NimManager @0x3e7948 (12B) base word+8 = _ZTI7QObject
// @0x6a14d8 (8B sec26) -- QObject-derived. _ZTV10NimManager
// @0x3e7958 (56B): words [0, _ZTI10NimManager, metaObject 0x271e25,
// qt_metacast 0x272015, qt_metacall 0x272041, D1 0x255369 (870B,
// below), D0 0x2556d1, ...] -- D1/D0 at slots 3/4 (+0x0c/+0x10).
// Signal indices 0..6 are the 7 signals above (activate indices
// must stay within 0..6); moc_metacall.cpp bound (_id<9) matches
// methods=9. Singleton _ZN10NimManager14instNimManagerE @0x6a2574
// (4B sec26 .bss OBJECT GLOBAL).

// ADDRESS: FIRMWAREEXE 0x00032e50
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: FIRMWAREEXE 0x000392c4
// SYMBOL: _GLOBAL__sub_I__ZN10NimManager14instNimManagerE
// DEMANGLED: _GLOBAL__sub_I__ZN10NimManager14instNimManagerE  (148 B)

// ADDRESS: FIRMWAREEXE 0x00254d10
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.18
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.18]  (456 B)

// ADDRESS: FIRMWAREEXE 0x00255368
// SYMBOL: _ZN10NimManagerD1Ev
// DEMANGLED: NimManager::~NimManager()  (870 B)

// ADDRESS: FIRMWAREEXE 0x002556e4
// SYMBOL: _Z14NimMultispotCBPKcPKv
// DEMANGLED: NimMultispotCB(char const*, void const*)  (476 B)

// ADDRESS: FIRMWAREEXE 0x002558c0
// SYMBOL: _Z12NimKickOutCBPKcPKv
// DEMANGLED: NimKickOutCB(char const*, void const*)  (492 B)

// ADDRESS: FIRMWAREEXE 0x00255aac
// SYMBOL: _Z13NimSyncDataCB15NIMDataSyncType17NIMDataSyncStatusPKcPKv
// DEMANGLED: NimSyncDataCB(NIMDataSyncType, NIMDataSyncStatus, char const*, void const*)  (530 B)

// ADDRESS: FIRMWAREEXE 0x00255cc0
// SYMBOL: _ZN10NimManagerC1Ev
// DEMANGLED: NimManager::NimManager()  (648 B)

// ADDRESS: FIRMWAREEXE 0x00255f48
// SYMBOL: _ZN10NimManager14doNimSendMsgCBESs
// DEMANGLED: NimManager::doNimSendMsgCB(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (1274 B)

// ADDRESS: FIRMWAREEXE 0x002564c8
// SYMBOL: _ZN10NimManager14nimLoginSucessEv
// DEMANGLED: NimManager::nimLoginSucess()  (856 B)

// ADDRESS: FIRMWAREEXE 0x00256820
// SYMBOL: _ZN10NimManager9doReloginESs
// DEMANGLED: NimManager::doRelogin(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (608 B)

// ADDRESS: FIRMWAREEXE 0x00256a80
// SYMBOL: _Z16NimAutoReloginCBPKcPKv
// DEMANGLED: NimAutoReloginCB(char const*, void const*)  (600 B)

// ADDRESS: FIRMWAREEXE 0x00256cd8
// SYMBOL: _ZN10NimManager7nimInitEv
// DEMANGLED: NimManager::nimInit()  (1354 B)

// ADDRESS: FIRMWAREEXE 0x00257224
// SYMBOL: _ZN10NimManager16dealSubscribeMsgESs
// DEMANGLED: NimManager::dealSubscribeMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (1300 B)

// ADDRESS: FIRMWAREEXE 0x00257738
// SYMBOL: _Z10NimLoginCBPKcPKv
// DEMANGLED: NimLoginCB(char const*, void const*)  (1072 B)

// ADDRESS: FIRMWAREEXE 0x00257b68
// SYMBOL: _Z14NimSubscribeCBiiPKcS0_PKv
// DEMANGLED: NimSubscribeCB(int, int, char const*, char const*, void const*)  (1700 B)

// ADDRESS: FIRMWAREEXE 0x0025820c
// SYMBOL: _ZN10NimManager8nimLoginEv
// DEMANGLED: NimManager::nimLogin()  (2704 B)

// ADDRESS: FIRMWAREEXE 0x00258c9c
// SYMBOL: _ZN10NimManager18nimTeamSendMessageESs
// DEMANGLED: NimManager::nimTeamSendMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (2148 B)

// ADDRESS: FIRMWAREEXE 0x00259500
// SYMBOL: _ZN10NimManager17nimP2PSendMessageESsSs
// DEMANGLED: NimManager::nimP2PSendMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (2764 B)

// ADDRESS: FIRMWAREEXE 0x0025a180
// SYMBOL: _ZN10NimManager14receiveMessageESs
// DEMANGLED: NimManager::receiveMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (2034 B)

// ADDRESS: FIRMWAREEXE 0x0025a974
// SYMBOL: _Z15NimReceiveMsgCBPKcS0_PKv
// DEMANGLED: NimReceiveMsgCB(char const*, char const*, void const*)  (1040 B)

// ADDRESS: FIRMWAREEXE 0x0025ad84
// SYMBOL: _ZN10NimManager15sendTeamDataMsgESsb
// DEMANGLED: NimManager::sendTeamDataMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, bool)  (1418 B)

// ADDRESS: FIRMWAREEXE 0x0025b310
// SYMBOL: _ZN10NimManager16doNimSubscribeCBESs
// DEMANGLED: NimManager::doNimSubscribeCB(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (1852 B)

// ADDRESS: FIRMWAREEXE 0x0025ba4c
// SYMBOL: _Z22NimSubscribeBathPushCBiPKcS0_PKv
// DEMANGLED: NimSubscribeBathPushCB(int, char const*, char const*, void const*)  (1434 B)

// ADDRESS: FIRMWAREEXE 0x0025bfe8
// SYMBOL: _Z18NimSubscribePushCBiPKcS0_PKv
// DEMANGLED: NimSubscribePushCB(int, char const*, char const*, void const*)  (1434 B)

// ADDRESS: FIRMWAREEXE 0x0025c584
// SYMBOL: _ZN10NimManager15startConnectNimEv
// DEMANGLED: NimManager::startConnectNim()  (532 B)
