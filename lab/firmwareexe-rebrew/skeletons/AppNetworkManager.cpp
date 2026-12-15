/* Auto-scaffolded TU skeleton from STT_FILE 'AppNetworkManager.cpp'
 * Total: 12 funcs (8,044 B), unmatched: 8 funcs
 * Consolidation (2026-12-14, TU-boundary lane): STT_FILE AppNetworkManager.cpp
 * (@0x1d3808..0x1d42cc, incl. _GLOBAL__sub_I @0x38968) stays a separate
 * unmatched TU. Its 8 entries below have no rebrew-functions.toml row and
 * no // ADDRESS: anchor in src/firmwareexe/ (verified 2026-12-14); matched
 * siblings in the same original TU (write_func_common/write_func_download
 * @0x1d3758/@0x1d37a0 in ff_batch7_app.cpp, get/setTimeout
 * @0x1d37d4/@0x1d37ec in ff_batch7_net.cpp) are already class-owned apart
 * from these 8. Do not merge into
 * ff_batch11_* / -O0 ffsdk TUs: AppNetworkManager is -O2 Qt TU. Moving any
 * entry needs `rebrew source rehome` (writes rebrew-functions.toml, never
 * hand-edit) once a body exists; bodies are owned by
 * firmwareexe-firstparty-matching, not this lane.
 * LIBRARY attribution (2026-12-14): @0x32a68 (skeleton odd Thumb
 * 0x32a69, 68B LOCAL .part.1, nm-verified) is libstdc++ (GCC 4.9.4)
 * LIBRARY, never FUNCTION; register only via `rebrew match-lib
 * --archive libstdc++.a` in toml-owning lane, never anchor as body.
 * Remaining 7 rows are first-party FUNCTION, not LIBRARY. */

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x00032a69
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.1
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.1]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00038968
// SYMBOL: _GLOBAL__sub_I__ZN17AppNetworkManagerC2El
// DEMANGLED: _GLOBAL__sub_I__ZN17AppNetworkManagerC2El  (42 B)

// ADDRESS: FIRMWAREEXE 0x001d3808
// SYMBOL: _ZN17AppNetworkManager8downloadERKSsS1_PFiPvddddES2_
// DEMANGLED: AppNetworkManager::download(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int (*)(void*, double, double, double, double), void*)  (416 B)

// ADDRESS: FIRMWAREEXE 0x001d39a8
// SYMBOL: _ZN17AppNetworkManagerD1Ev
// DEMANGLED: AppNetworkManager::~AppNetworkManager()  (384 B)

// ADDRESS: FIRMWAREEXE 0x001d3b28
// SYMBOL: _ZN17AppNetworkManagerC2El
// DEMANGLED: AppNetworkManager::AppNetworkManager(long)  (408 B)

// ADDRESS: FIRMWAREEXE 0x001d3cc0
// SYMBOL: _ZN17AppNetworkManager3getERKSsRSs
// DEMANGLED: AppNetworkManager::get(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (1548 B)

// ADDRESS: FIRMWAREEXE 0x001d42cc
// SYMBOL: _ZN17AppNetworkManager3getERKSsRKSt6vectorISsSaISsEERSs
// DEMANGLED: AppNetworkManager::get(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2260 B)

// ADDRESS: FIRMWAREEXE 0x001d4ba0
// SYMBOL: _ZN17AppNetworkManager4postERKSsRKSt6vectorISsSaISsEES1_RSs
// DEMANGLED: AppNetworkManager::post(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2748 B)
