// .symtab evidence (no code in this skeleton):
// _ZTV19GlobalDomainManager @0x3e4e90 56B OBJECT GLOBAL .rodata
// (primary slots metaObject/qt_metacast/qt_metacall/D1/D0 +
// QObject event/eventFilter/timerEvent/childEvent/customEvent/
// connectNotify/disconnectNotify = 12 slots; no secondary group,
// no inst* singleton symbol in .symtab).
// _ZTI19GlobalDomainManager @0x3e4e80 12B .rodata;
// staticMetaObject @0x3e4da0 16B .rodata (super _ZN7QObject16staticMetaObjectE
// @0x6a14b8 16B OBJECT GLOBAL sec26 (.bss), imported Qt object);
// qt_meta_stringdata_GlobalDomainManager
// @0x3e4db0 82B, qt_meta_data_GlobalDomainManager @0x3e4e04 100B
// (rev6, methodCount 2 signals sigDomainChanged/sigAccountCleared);
// ExtraData @0x3e4ec8 8B OBJECT GLOBAL .rodata.

/* Auto-scaffolded TU skeleton from STT_FILE 'GlobalDomainManager.cpp'
 * Total: 32 funcs (26,414 B), unmatched: 17 funcs
 * Attribution: GlobalDomainManager bodies + urlEncode are first-party
 * FlashForge FUNCTION (never LIBRARY). Two anchors here are library
 * clones interleaved in this TU: _ZNSs4_Rep10_M_dispose...part.0
 * @0x1de8a0 (libstdc++ LIBRARY) and
 * _ZNSt5dequeIN4Json6Reader9ErrorInfoE..._M_destroy_data_aux.isra.33
 * @0x1de980 (libstdc++ deque<Json::Reader::ErrorInfo> instantiation,
 * jsoncpp type from aliyun-oss-cpp-sdk bundled jsoncpp; LIBRARY,
 * never FUNCTION). No toml row for the 16 anchors below except
 * urlEncode @0x1deb48 (RELOC 81.48% via ff_batch7_net.cpp,
 * verified 2026-12-15; kindless row, source=ff_batch7_net.cpp);
 * bind remaining first-party rows via `rebrew source register`,
 * library rows via `rebrew match-lib` -- never hand-edit
 * rebrew-functions.toml. The 2 library clones have no toml row
 * either (audit 2026-12-15: neither VA present in
 * rebrew-functions.toml), so they are unmatched LIBRARY, not
 * sourceless-LIBRARY rows; they stay pending a
 * template-instantiation TU / match-lib --apply in the toml
 * lane, not archive extraction.
 * Consolidation audit (tu-coverage: GlobalDomainManager.cpp
 * 15/32 matched; moc_GlobalDomainManager.cpp 6/6 fully matched):
 * the 15 first-party rows below (urlEncode + 14 class bodies;
 * urlEncode @0x1deb48 is RELOC 242B, kindless row with
 * source=ff_batch7_net.cpp) -- urlEncode is bound, the 14 class
 * bodies (getDomains @0x1dee90 .. threadLoop @0x1e4afc) have no
 * toml row and no hand body in this lane
 * (firmwareexe-firstparty-matching owns decompiling them);
 * the 2 library clones stay unmatched LIBRARY (firmwareexe-library-
 * attribution / match-lib owns them). Bound siblings stay in
 * their own TUs; class TU stays separate from the fully-bound
 * moc_GlobalDomainManager.cpp emitters. Do not merge with -O0
 * ffsdk, -fPIC, or moc_* TUs, and do not hand-edit toml to rebind. */

// ADDRESS: FIRMWAREEXE 0x000389cc
// SYMBOL: _GLOBAL__sub_I__ZN19GlobalDomainManagerC2EP7QObject
// DEMANGLED: _GLOBAL__sub_I__ZN19GlobalDomainManagerC2EP7QObject  (54 B)

// ADDRESS: FIRMWAREEXE 0x001de8a0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// ADDRESS: FIRMWAREEXE 0x001de980
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.33
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.33]  (456 B)

// ADDRESS: FIRMWAREEXE 0x001deb48
// SYMBOL: _ZL9urlEncodeRKSs
// DEMANGLED: urlEncode(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (242 B)

// ADDRESS: FIRMWAREEXE 0x001dee90
// SYMBOL: _ZN19GlobalDomainManager10getDomainsEv
// DEMANGLED: GlobalDomainManager::getDomains()  (306 B)

// ADDRESS: FIRMWAREEXE 0x001df4a0
// SYMBOL: _ZN19GlobalDomainManager19parseDomainResponseERKSsR14region_domainsRb
// DEMANGLED: GlobalDomainManager::parseDomainResponse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, region_domains&, bool&)  (1216 B)

// ADDRESS: FIRMWAREEXE 0x001df960
// SYMBOL: _ZN19GlobalDomainManager4stopEv
// DEMANGLED: GlobalDomainManager::stop()  (452 B)

// ADDRESS: FIRMWAREEXE 0x001dfe34
// SYMBOL: _ZN19GlobalDomainManager17requestRefreshNowEv
// DEMANGLED: GlobalDomainManager::requestRefreshNow()  (564 B)

// ADDRESS: FIRMWAREEXE 0x001e0068
// SYMBOL: _ZN19GlobalDomainManager13setAccelerateEb
// DEMANGLED: GlobalDomainManager::setAccelerate(bool)  (716 B)

// ADDRESS: FIRMWAREEXE 0x001e0334
// SYMBOL: _ZN19GlobalDomainManager12setKeepAliveEb
// DEMANGLED: GlobalDomainManager::setKeepAlive(bool)  (716 B)

// ADDRESS: FIRMWAREEXE 0x001e0600
// SYMBOL: _ZN19GlobalDomainManager12onPullFailedEb
// DEMANGLED: GlobalDomainManager::onPullFailed(bool)  (1408 B)

// ADDRESS: FIRMWAREEXE 0x001e0b80
// SYMBOL: _ZN19GlobalDomainManager22clearCachedAccountInfoEv
// DEMANGLED: GlobalDomainManager::clearCachedAccountInfo()  (1338 B)

// ADDRESS: FIRMWAREEXE 0x001e10bc
// SYMBOL: _ZN19GlobalDomainManager18onEmptyDomainsDataEv
// DEMANGLED: GlobalDomainManager::onEmptyDomainsData()  (632 B)

// ADDRESS: FIRMWAREEXE 0x001e1334
// SYMBOL: _ZN19GlobalDomainManager19applyExternalDomainERK14region_domains
// DEMANGLED: GlobalDomainManager::applyExternalDomain(region_domains const&)  (2328 B)

// ADDRESS: FIRMWAREEXE 0x001e1c4c
// SYMBOL: _ZN19GlobalDomainManager5startEv
// DEMANGLED: GlobalDomainManager::start()  (3260 B)

// ADDRESS: FIRMWAREEXE 0x001e2908
// SYMBOL: _ZN19GlobalDomainManager10doPullOnceEv
// DEMANGLED: GlobalDomainManager::doPullOnce()  (8690 B)

// ADDRESS: FIRMWAREEXE 0x001e4afc
// SYMBOL: _ZN19GlobalDomainManager10threadLoopEv
// DEMANGLED: GlobalDomainManager::threadLoop()  (1132 B)
