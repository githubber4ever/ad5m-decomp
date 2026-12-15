/* Auto-scaffolded TU skeleton from STT_FILE 'buzzer.cpp'
 * Total: 11 funcs (2,762 B), unmatched: 6 funcs */
// Canonical layout: src/firmwareexe/ff_batch10_ui_core.cpp buzzerPlay
// (queue +0x14; ctor/play/stop). Consolidated here (2026-12-15):
// all three buzzer.cpp first-party rows -- buzzerPlay::start
// @0x1a8f04 (RELOC) plus getInstance @0x1a9458 / PlayerThreadHandler
// @0x1a95bc (verification-only orphans, `source rehome` dry-run:
// "no function row" for the two orphans, "does not define
// buzzerPlay::start" for start) -- live in the single buzzerPlay
// section of ff_batch9_app_o2.cpp, VA-contiguous and -O2
// -std=gnu++11 throughout; joining ff_batch10_ui_core.cpp still
// needs a toml rehome (out of scope).
// LIBRARY attribution (re-verified 2026-12-15): _ZNSs4_Rep10_M_dispose
// clone @0x001a8ebc (70 B, LOCAL .part.0) and the three std::deque weak
// instantiations @0x001a9898/0x001a98c0/0x001a9974 are libstdc++
// (GCC 4.9.4) LIBRARY, never FUNCTION -- emitted from <deque> for
// buzzerPlay::TuneId. The 3 deque rows byte-match RELOC at -O2 from
// ff_batch10_ui_core.cpp (match-lib --dry-run: 34 matches incl. all
// 3, 40B/178B/30B); only the toml-owning lane's --apply remains
// (rebrew-functions.toml writes are out of scope here). The
// _M_dispose .part.0 clone @0x001a8ebc has no toml row yet: clone
// numbering is TU-local (siblings @0x33054/0x33184 already LIBRARY
// libstdc++; standalone <string> probe matched the same 70B shape
// at @0x0003b17c, already LIBRARY), so it still needs a buzzer-TU
// probe. Toolchain libstdc++.a archive probe: 5 already-recorded
// rows only (170B), 0 new. buzzerPlay::getInstance @0x001a9458 and
// PlayerThreadHandler @0x001a95bc stay first-party FUNCTION rows;
// corrective note (2026-12-15): both DO have src/ bodies -- in
// ff_batch9_app_o2.cpp's buzzerPlay section (getInstance skips as
// "no SIZE" there because it has no toml row; PlayerThreadHandler
// likewise) -- so first-party-matching owns no missing body here,
// and ff_batch10_ui_core.cpp owns only ctor/play/stop.

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x001a8ebc
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (70 B)

// ADDRESS: FIRMWAREEXE 0x001a9458
// SYMBOL: _ZN10buzzerPlay11getInstanceESs
// DEMANGLED: buzzerPlay::getInstance(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (354 B)

// ADDRESS: FIRMWAREEXE 0x001a95bc
// SYMBOL: _Z19PlayerThreadHandlerPv
// DEMANGLED: PlayerThreadHandler(void*)  (570 B)

// LIBRARY libstdc++ (GCC 4.9.4) std::_Deque_base weak -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x001a9898
// SYMBOL: _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EED2Ev
// DEMANGLED: std::_Deque_base<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::~_Deque_base()  (40 B)

// LIBRARY libstdc++ (GCC 4.9.4) std::_Deque_base weak -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x001a98c0
// SYMBOL: _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EE17_M_initialize_mapEj
// DEMANGLED: std::_Deque_base<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::_M_initialize_map(unsigned int)  (178 B)

// LIBRARY libstdc++ (GCC 4.9.4) std::deque weak -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x001a9974
// SYMBOL: _ZNSt5dequeIN10buzzerPlay6TuneIdESaIS1_EE16_M_pop_front_auxEv
// DEMANGLED: std::deque<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::_M_pop_front_aux()  (30 B)
