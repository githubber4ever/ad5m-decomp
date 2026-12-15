/* Auto-scaffolded TU skeleton from STT_FILE 'Config.cpp'
 * Total: 202 funcs (49,422 B), unmatched: 15 funcs
 * (setFlashCloudAccount @0xf3bd0 and setManualEnvLock @0xf609c
 * pruned: RELOC-bound in src/firmwareexe/ff_batch10_small.cpp;
 * initLogConfig @0xed67c, getSelectExtruderTemp @0xee260,
 * setOffsetBuild @0xf353c and getOffsetBuild @0xf36bc pruned
 * 2026-12-15: bodies live in src/firmwareexe/
 * ff_batch9_config_str.cpp under ADDRESS anchors -- stock
 * Config.cpp TU, but toml rows are SIZE_MISMATCH/STUB orphans,
 * not EXACT/RELOC-bound, so the TU stays fragmented into
 * ff_batch8_config_get/_set + ff_batch9_config_str until a
 * toml-scoped rehome; do not duplicate the bodies here).
 * Bound remainder lives in src/firmwareexe/ff_batch8_config_get.cpp
 * / ff_batch8_config_set.cpp. Inventory only.
 * LIBRARY audit 2026-12-15 (lane 13, re-verified): Config::* bodies
 * above are first-party FUNCTION; interleaved std::* clones
 * (_M_dispose.part.1 @0x000ec1fc, basic_fstream::close.part.7
 * @0x000ec244, deque<Json::Reader::ErrorInfo> helper @0x000ec258)
 * are LIBRARY ('libstdc++ (GCC 4.9.4)'), never FUNCTION. All 15
 * anchors here have no toml row yet; toolchain libstdc++.a/libgcc.a
 * dry-runs match 0 of the 3 library VAs, so recording needs a
 * -O0/-O2 template-emitting TU probe + toml-scoped apply.
 * Inventory only. */

// ADDRESS: 0x00036dec
// SYMBOL: _GLOBAL__sub_I__ZN6Config17m_singletonConfigE
// DEMANGLED: _GLOBAL__sub_I__ZN6Config17m_singletonConfigE  (242 B)

// ADDRESS: 0x000ec1fc
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.1
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.1]  (70 B)

// ADDRESS: 0x000ec244
// SYMBOL: _ZNSt13basic_fstreamIcSt11char_traitsIcEE5closeEv.part.7
// DEMANGLED: std::basic_fstream<char, std::char_traits<char> >::close() [clone .part.7]  (18 B)

// ADDRESS: 0x000ec258
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.26
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.26]  (282 B)

// ADDRESS: 0x000ec374
// SYMBOL: _ZN6ConfigD2Ev
// DEMANGLED: Config::~Config()  (1284 B)

// ADDRESS: 0x000ecd80
// SYMBOL: _ZN6Config13writeToConfigEv
// DEMANGLED: Config::writeToConfig()  (656 B)

// ADDRESS: 0x000f2750
// SYMBOL: _ZN6Config20updateFileModifyTimeERKSs
// DEMANGLED: Config::updateFileModifyTime(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (3564 B)

// ADDRESS: 0x000f3818
// SYMBOL: _ZN6Config17initGeneralConfigEv
// DEMANGLED: Config::initGeneralConfig()  (952 B)

// ADDRESS: 0x000f3f5c
// SYMBOL: _ZN6Config18savePlatformConfigEv
// DEMANGLED: Config::savePlatformConfig()  (1884 B)

// ADDRESS: 0x000f498c
// SYMBOL: _ZN6Config18initPlatformConfigEv
// DEMANGLED: Config::initPlatformConfig()  (2352 B)

// ADDRESS: 0x000f52bc
// SYMBOL: _ZN6Config16initUpdateConfigEv
// DEMANGLED: Config::initUpdateConfig()  (1668 B)

// ADDRESS: 0x000f5940
// SYMBOL: _ZN6Config16saveUpdateConfigEv
// DEMANGLED: Config::saveUpdateConfig()  (1884 B)

// ADDRESS: 0x000f6238
// SYMBOL: _ZN6Config16setUpdateTestEnvEb
// DEMANGLED: Config::setUpdateTestEnv(bool)  (930 B)

// ADDRESS: 0x000f65dc
// SYMBOL: _ZN6Config14readFromConfigEv
// DEMANGLED: Config::readFromConfig()  (2704 B)

// ADDRESS: 0x000f706c
// SYMBOL: _ZN6ConfigC1Ev
// DEMANGLED: Config::Config()  (1040 B)
