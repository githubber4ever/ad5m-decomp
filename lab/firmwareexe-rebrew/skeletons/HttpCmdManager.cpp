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
// Consolidation re-verified 2026-12-15 (nm -S + toml scan): all 19
// entries below are unbound (no toml row); AckItem ctor/dtor bodies
// bound elsewhere (toml) are not listed here. Remaining entries
// stay skeleton-only for the decompilation-owner lane.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): HttpCmdManager::* bodies below
// (@0x001d5a40+) are first-party FUNCTION, never LIBRARY. Five interleaved LIBRARY rows in
// this STT_FILE cluster must never be anchored as FUNCTION and register only via
// `rebrew match-lib` in the toml-owning lane: std::string _Rep _M_dispose clone
// @0x001d565c (70B LOCAL .part.4, libstdc++ GCC 4.9.4 -- archive alone matches only the
// @0x33054/.part.2/@0x33184/.part.3 siblings already LIBRARY), std::deque<Json::Reader::
// ErrorInfo> _M_destroy_data_aux.isra.75 @0x001d5718 (456B LOCAL, libstdc++ instantiation
// over jsoncpp type), std::vector<AckItem> dtor @0x001de110 (432B WEAK) and
// _M_emplace_back_aux @0x001de2c0 (932B WEAK), and std::_Rb_tree<string,string> helpers
// @0x001de664 (134B)/@0x001de6ec (104B)/@0x001de754 (326B) WEAK (libstdc++ instantiations).
// Toolchain archives (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B untomled,
// libgcc.a 0) touch none of these VAs directly. Do not hand-edit toml.
/* Auto-scaffolded TU skeleton from STT_FILE 'HttpCmdManager.cpp'
 * Total: 26 funcs (37,478 B), unmatched: 18 funcs (19 entries incl. _GLOBAL__sub_I; header note) */

// VA 0x00038994 (unanchored skeleton entry; matched bodies live in
// src/firmwareexe TUs -- not a format-3 anchor, as no declaration
// follows here).
// Symbol _GLOBAL__sub_I__ZN14HttpCmdManagerC2EP7QObject
// Demangled _GLOBAL__sub_I__ZN14HttpCmdManagerC2EP7QObject  (54 B)

// VA 0x001d565c (unanchored skeleton entry; see header note).
// Symbol _ZNSs4_Rep10_M_disposeERKSaIcE.part.4
// Demangled std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.4]  (70 B)

// VA 0x001d5718 (unanchored skeleton entry; see header note).
// Symbol _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.75
// Demangled std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.75]  (456 B)

// VA 0x001d5a40 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManagerC1EP7QObject
// Demangled HttpCmdManager::HttpCmdManager(QObject*)  (188 B)

// VA 0x001d5afc (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager18buildCommonHeadersERSt6vectorISsSaISsEE
// Demangled HttpCmdManager::buildCommonHeaders(std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >&)  (764 B)

// VA 0x001d5df8 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager11doFlushAcksEv
// Demangled HttpCmdManager::doFlushAcks()  (6796 B)

// VA 0x001d7884 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager4stopEv
// Demangled HttpCmdManager::stop()  (452 B)

// VA 0x001d7d28 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager13setMqttOnlineEb
// Demangled HttpCmdManager::setMqttOnline(bool)  (632 B)

// VA 0x001d7fa0 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager15updateAuthTokenERKSs
// Demangled HttpCmdManager::updateAuthToken(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1260 B)

// VA 0x001d848c (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager6ackMsgERKSsS1_S1_S1_S1_
// Demangled HttpCmdManager::ackMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1676 B)

// VA 0x001d8b18 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager13doPullCmdListEv
// Demangled HttpCmdManager::doPullCmdList()  (8844 B)

// VA 0x001dada4 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager5startERKSsS1_S1_y
// Demangled HttpCmdManager::start(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, unsigned long long)  (6194 B)

// VA 0x001dc5d8 (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager11doHeartbeatEv
// Demangled HttpCmdManager::doHeartbeat()  (4658 B)

// VA 0x001dd80c (unanchored skeleton entry; see header note).
// Symbol _ZN14HttpCmdManager10threadLoopEv
// Demangled HttpCmdManager::threadLoop()  (1908 B)

// VA 0x001de110 (unanchored skeleton entry; see header note).
// Symbol _ZNSt6vectorIN14HttpCmdManager7AckItemESaIS1_EED1Ev
// Demangled std::vector<HttpCmdManager::AckItem, std::allocator<HttpCmdManager::AckItem> >::~vector()  (432 B)

// VA 0x001de2c0 (unanchored skeleton entry; see header note).
// Symbol _ZNSt6vectorIN14HttpCmdManager7AckItemESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// Demangled void std::vector<HttpCmdManager::AckItem, std::allocator<HttpCmdManager::AckItem> >::_M_emplace_back_aux<HttpCmdManager::AckItem const&>(HttpCmdManager::AckItem const&)  (932 B)

// VA 0x001de664 (unanchored skeleton entry; see header note).
// Symbol _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE8_M_eraseEPSt13_Rb_tree_nodeISsE
// Demangled std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_erase(std::_Rb_tree_node<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >*)  (134 B)

// VA 0x001de6ec (unanchored skeleton entry; see header note).
// Symbol _ZNKSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE4findERKSs
// Demangled std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::find(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) const  (104 B)

// VA 0x001de754 (unanchored skeleton entry; see header note).
// Symbol _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE16_M_insert_uniqueIRKSsEESt4pairISt17_Rb_tree_iteratorISsEbEOT_
// Demangled std::pair<std::_Rb_tree_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, bool> std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_insert_unique<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&>(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (326 B)
