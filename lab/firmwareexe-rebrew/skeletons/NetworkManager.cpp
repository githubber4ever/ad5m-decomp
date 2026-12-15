/* Auto-scaffolded TU skeleton from STT_FILE 'NetworkManager.cpp'
 * Total: 22 funcs (4,474 B), unmatched: 8 funcs */
// Canonical: no NetworkManager.h scaffold yet. Global ::NetworkManager::get
// @0x002cab78 is matched in src/firmwareexe/ff_batch9_o0_sdk2.cpp (-O0 -std=gnu++11,
// NetworkManager.cpp TU); ffupserver::NetworkManager::* (post/download/get
// with RequestParam) lives in ff_batch10_o0_sdk2.cpp and is a different class.
// Unmatched here: ::NetworkManager::post @0x002cac6c, ::download @0x002cae28
// (curl -O0 cluster, cf. get). Do not redeclare ad-hoc here.
// No toml row exists for any VA below (rechecked 2026-12-15;
// libstdc++.a --dry-run: 5 matches, none at these VAs): the
// __normal_iterator operator++/operator-> rows (@0x002cb05c/@0x002cb08c)
// are libstdc++ weak instantiations unmatched by the
// match-lib --archive libstdc++.a dry-run (5 matches elsewhere:
// _M_dispose .part.2/.part.3, _Sp_counted_base, ctype pair), so
// they carry no LIBRARY row; post/download above are first-party
// FUNCTION candidates (curl DT_NEEDED glue is callees, not these
// bodies). No VA below is mis-tagged: FUNCTION candidates stay
// FUNCTION, weak STL stays unmatched sourceless LIBRARY-pending.

// ADDRESS: 0x002cac6c
// SYMBOL: _ZN14NetworkManager4postERKSsRKSt6vectorISsSaISsEES1_RSs
// DEMANGLED: NetworkManager::post(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (442 B)

// ADDRESS: 0x002cae28
// SYMBOL: _ZN14NetworkManager8downloadERKSsS1_PFiPvddddES2_
// DEMANGLED: NetworkManager::download(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int (*)(void*, double, double, double, double), void*)  (476 B)

// ADDRESS: 0x002cb004
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
// DEMANGLED: __static_initialization_and_destruction_0(int, int)  (72 B)

// ADDRESS: 0x002cb04c
// SYMBOL: _GLOBAL__sub_I__ZN14NetworkManagerC2El
// DEMANGLED: _GLOBAL__sub_I__ZN14NetworkManagerC2El  (16 B)

// ADDRESS: 0x002cb05c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKSsSt6vectorISsSaISsEEEppEi
// DEMANGLED: __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::operator++(int)  (48 B)

// ADDRESS: 0x002cb08c
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKSsSt6vectorISsSaISsEEEptEv
// DEMANGLED: __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::operator->() const  (22 B)

// ADDRESS: 0x002d3074
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
// DEMANGLED: __static_initialization_and_destruction_0(int, int)  (72 B)

// ADDRESS: 0x002d30bc
// SYMBOL: _GLOBAL__sub_I__ZN10ffupserver14NetworkManagerC2Ev
// DEMANGLED: _GLOBAL__sub_I__ZN10ffupserver14NetworkManagerC2Ev  (16 B)
