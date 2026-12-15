/* Auto-scaffolded TU skeleton from STT_FILE 'buzzer.cpp'
 * Total: 11 funcs (2,762 B), unmatched: 6 funcs */
// Canonical layout: src/firmwareexe/ff_batch10_ui_core.cpp buzzerPlay (queue +0x14). Stub row: ff_batch9_app_o2.cpp buzzerPlay::start().
// LIBRARY attribution (2026-12-14): _ZNSs4_Rep10_M_dispose clone
// @0x001a8ebc (70 B, LOCAL .part.0) and the three std::deque weak
// instantiations @0x001a9898/0x001a98c0/0x001a9974 below are libstdc++
// (GCC 4.9.4) LIBRARY, never FUNCTION -- emitted from <deque> for
// buzzerPlay::TuneId. No toml row at these VAs yet; register via
// match-lib --apply only. buzzerPlay::getInstance @0x001a9458 and
// PlayerThreadHandler @0x001a95bc stay first-party FUNCTION rows
// with no src/ body yet (ff_batch10_ui_core.cpp owns the buzzerPlay
// layout + ctor/play/stop bodies only; getInstance is not defined
// there), so first-party-matching owns their bodies.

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
