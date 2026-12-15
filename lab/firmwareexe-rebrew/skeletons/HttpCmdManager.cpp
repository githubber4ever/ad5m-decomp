// Canonical layout: include/classes/HttpCmdManager.h (SMO @0x003e4cb0
// 16B .rodata, _ZTI @0x003e4d50 12B, _ZTV @0x003e4d60 0x38;
// QObject-derived, nested AckItem per
// std::vector<HttpCmdManager::AckItem> symbols @0x001de110/
// @0x001de2c0 below). Method list below per .symtab.
// STT_FILE remainder is only the 3 symbols actually in this
// original TU (580 B total: _GLOBAL__sub_I @0x38994 54B,
// _M_dispose.part.4 @0x1d565c 70B,
// deque _M_destroy_data_aux.isra.75 @0x1d5718 456B). The
// HttpCmdManager:: method bodies below (@0x1d5a40+) are listed
// for the lane that owns them (decompilation), not as unmatched
// rows of this STT_FILE TU; do not rebind without toml.
// joinHeaders (116B @0x1d56a4) is the free helper buildCommonHeaders
// calls with the headers vector; it is matched RELOC in
// src/firmwareexe/ff_batch10_serial_free2.cpp (toml row), so its
// stale skeleton entry is dropped (same consolidation as
// print.cpp filamentTotalCount); entry order restored to strict
// VA order (@0x1d56a4 no longer breaks the @0x1d5718 flank).
/* Auto-scaffolded TU skeleton from STT_FILE 'HttpCmdManager.cpp'
 * Total: 26 funcs (37,478 B), unmatched: 18 funcs */

// ADDRESS: FIRMWAREEXE 0x00038994
// SYMBOL: _GLOBAL__sub_I__ZN14HttpCmdManagerC2EP7QObject
// DEMANGLED: _GLOBAL__sub_I__ZN14HttpCmdManagerC2EP7QObject  (54 B)

// ADDRESS: FIRMWAREEXE 0x001d565c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.4
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.4]  (70 B)

// ADDRESS: FIRMWAREEXE 0x001d5718
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.75
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.75]  (456 B)

// ADDRESS: FIRMWAREEXE 0x001d5a40
// SYMBOL: _ZN14HttpCmdManagerC1EP7QObject
// DEMANGLED: HttpCmdManager::HttpCmdManager(QObject*)  (188 B)

// ADDRESS: FIRMWAREEXE 0x001d5afc
// SYMBOL: _ZN14HttpCmdManager18buildCommonHeadersERSt6vectorISsSaISsEE
// DEMANGLED: HttpCmdManager::buildCommonHeaders(std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >&)  (764 B)

// ADDRESS: FIRMWAREEXE 0x001d5df8
// SYMBOL: _ZN14HttpCmdManager11doFlushAcksEv
// DEMANGLED: HttpCmdManager::doFlushAcks()  (6796 B)

// ADDRESS: FIRMWAREEXE 0x001d7884
// SYMBOL: _ZN14HttpCmdManager4stopEv
// DEMANGLED: HttpCmdManager::stop()  (452 B)

// ADDRESS: FIRMWAREEXE 0x001d7d28
// SYMBOL: _ZN14HttpCmdManager13setMqttOnlineEb
// DEMANGLED: HttpCmdManager::setMqttOnline(bool)  (632 B)

// ADDRESS: FIRMWAREEXE 0x001d7fa0
// SYMBOL: _ZN14HttpCmdManager15updateAuthTokenERKSs
// DEMANGLED: HttpCmdManager::updateAuthToken(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1260 B)

// ADDRESS: FIRMWAREEXE 0x001d848c
// SYMBOL: _ZN14HttpCmdManager6ackMsgERKSsS1_S1_S1_S1_
// DEMANGLED: HttpCmdManager::ackMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1676 B)

// ADDRESS: FIRMWAREEXE 0x001d8b18
// SYMBOL: _ZN14HttpCmdManager13doPullCmdListEv
// DEMANGLED: HttpCmdManager::doPullCmdList()  (8844 B)

// ADDRESS: FIRMWAREEXE 0x001dada4
// SYMBOL: _ZN14HttpCmdManager5startERKSsS1_S1_y
// DEMANGLED: HttpCmdManager::start(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, unsigned long long)  (6194 B)

// ADDRESS: FIRMWAREEXE 0x001dc5d8
// SYMBOL: _ZN14HttpCmdManager11doHeartbeatEv
// DEMANGLED: HttpCmdManager::doHeartbeat()  (4658 B)

// ADDRESS: FIRMWAREEXE 0x001dd80c
// SYMBOL: _ZN14HttpCmdManager10threadLoopEv
// DEMANGLED: HttpCmdManager::threadLoop()  (1908 B)

// ADDRESS: FIRMWAREEXE 0x001de110
// SYMBOL: _ZNSt6vectorIN14HttpCmdManager7AckItemESaIS1_EED1Ev
// DEMANGLED: std::vector<HttpCmdManager::AckItem, std::allocator<HttpCmdManager::AckItem> >::~vector()  (432 B)

// ADDRESS: FIRMWAREEXE 0x001de2c0
// SYMBOL: _ZNSt6vectorIN14HttpCmdManager7AckItemESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// DEMANGLED: void std::vector<HttpCmdManager::AckItem, std::allocator<HttpCmdManager::AckItem> >::_M_emplace_back_aux<HttpCmdManager::AckItem const&>(HttpCmdManager::AckItem const&)  (932 B)

// ADDRESS: FIRMWAREEXE 0x001de664
// SYMBOL: _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE8_M_eraseEPSt13_Rb_tree_nodeISsE
// DEMANGLED: std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_erase(std::_Rb_tree_node<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >*)  (134 B)

// ADDRESS: FIRMWAREEXE 0x001de6ec
// SYMBOL: _ZNKSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE4findERKSs
// DEMANGLED: std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::find(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) const  (104 B)

// ADDRESS: FIRMWAREEXE 0x001de754
// SYMBOL: _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE16_M_insert_uniqueIRKSsEESt4pairISt17_Rb_tree_iteratorISsEbEOT_
// DEMANGLED: std::pair<std::_Rb_tree_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, bool> std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_insert_unique<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&>(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (326 B)
