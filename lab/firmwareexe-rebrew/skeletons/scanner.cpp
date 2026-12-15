
// .symtab evidence (no code in this skeleton): singleton
// Canonical layout: include/classes/Scanner.h (SMO @0x3e00c8,
// ctor Scanner(QString,QWidget*) @0x188634, setupUi @0x188b00).
// _ZN7Scanner11instScannerE @0x6a21e4 4B OBJECT GLOBAL sec26 (.bss) =
// Scanner* (zero-init). _ZTV7Scanner @0x3e0208 264B: 57 primary slots +
// QPaintDevice secondary group (offset -8, header 0xfffffff8, D1/D0
// thunks @0x1862a1/@0x1862bd, QWidget thunks @0x2e6e4/@0x2ebb8/@0x303e8).

/* Auto-scaffolded TU skeleton from STT_FILE 'scanner.cpp'
 * Total: 20 funcs (14,964 B), unmatched: 16 funcs
 * LIBRARY attribution (2026-12-14): 4 LIBRARY rows here, never
 * FUNCTION -- @0x329e0 (68B LOCAL .part.0, nm) libstdc++ (GCC 4.9.4)
 * std::string _Rep dispose clone, and the 3 weak _Rb_tree<signed
 * char,...> instantiations @0x189560 (32B _M_erase), @0x189580
 * (104B _M_get_insert_unique_pos), @0x1895e8 (248B
 * _M_emplace_hint_unique; nm shows II/JJ + IJ/JJ alias spellings at
 * same VA, one body). All register only via `rebrew match-lib`
 * (--archive libstdc++.a / instantiation TU) in toml-owning lane,
 * never anchor as body. Remaining 12 rows are first-party
 * FUNCTION, not LIBRARY (incl. _GLOBAL__sub_I @0x37f84 and
 * Ui_Scanner::setupUi @0x188b00 moc WEAK from scanner TU).
 * match-lib recheck 2026-12-15 (rebrew --dry-run): libstdc++.a
 * archive alone matches none of the 4 VAs above (archive matches
 * only @0x33054/.part.2, @0x33184/.part.3, _Sp_counted_base
 * @0x42fec, ctype @0x5dbd0/@0x1f3370). A std::map<signed char,char>
 * instantiation TU at `-O2 -std=gnu++11` (project base flags
 * `-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft
 * -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu` also works) matches
 * _M_erase @0x189560 (32B RELOC) and _M_get_insert_unique_pos
 * @0x189580 (104B RELOC); _M_emplace_hint_unique @0x1895e8 (248B)
 * did not match under -O2/-O3 variants probed -- remains unmatched
 * LIBRARY candidate. Register via match-lib --apply in toml lane.
 * LIBRARY re-audit 2026-12-15 (lane 28): map instantiation TU
 * `-O2 -std=gnu++11` --dry-run still 2 RELOC (136B) at
 * @0x189560/@0x189580, none at @0x1895e8/@0x329e0; no toml rows
 * at any of the 4 VAs; _M_emplace_hint_unique stays unmatched. */

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: 0x000329e0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: 0x00037f84
// SYMBOL: _GLOBAL__sub_I__ZN7Scanner11instScannerE
// DEMANGLED: _GLOBAL__sub_I__ZN7Scanner11instScannerE  (148 B)

// ADDRESS: 0x00185d40
// SYMBOL: _ZN7Scanner4stopEv
// DEMANGLED: Scanner::stop()  (444 B)

// ADDRESS: 0x00185efc
// SYMBOL: _ZN7Scanner16on_clear_pressedEv
// DEMANGLED: Scanner::on_clear_pressed()  (468 B)

// ADDRESS: 0x001860d4
// SYMBOL: _ZN7ScannerD2Ev
// DEMANGLED: Scanner::~Scanner()  (460 B)

// ADDRESS: 0x001862c4
// SYMBOL: _ZN7Scanner14emitInputEventERK7QString
// DEMANGLED: Scanner::emitInputEvent(QString const&)  (592 B)

// ADDRESS: 0x00186514
// SYMBOL: _ZN7Scanner11showScanStrE7QString
// DEMANGLED: Scanner::showScanStr(QString)  (724 B)

// ADDRESS: 0x001867e8
// SYMBOL: _ZN7Scanner13on_ok_pressedEv
// DEMANGLED: Scanner::on_ok_pressed()  (668 B)

// ADDRESS: 0x00186a84
// SYMBOL: _Z17inputEventMonitorPv
// DEMANGLED: inputEventMonitor(void*)  (1224 B)

// ADDRESS: 0x00186f4c
// SYMBOL: _ZN7Scanner11init_keymapEv
// DEMANGLED: Scanner::init_keymap()  (3160 B)

// ADDRESS: 0x00187ba4
// SYMBOL: _ZN7Scanner5startEv
// DEMANGLED: Scanner::start()  (2702 B)

// ADDRESS: 0x00188634
// SYMBOL: _ZN7ScannerC1E7QStringP7QWidget
// DEMANGLED: Scanner::Scanner(QString, QWidget*)  (1228 B)

// ADDRESS: 0x00188b00
// SYMBOL: _ZN10Ui_Scanner7setupUiEP7QDialog
// DEMANGLED: Ui_Scanner::setupUi(QDialog*)  (2656 B)

// LIBRARY libstdc++ (GCC 4.9.4) weak _Rb_tree instantiation -- never FUNCTION.
// ADDRESS: 0x00189560
// SYMBOL: _ZNSt8_Rb_treeIaSt4pairIKacESt10_Select1stIS2_ESt4lessIaESaIS2_EE8_M_eraseEPSt13_Rb_tree_nodeIS2_E
// DEMANGLED: std::_Rb_tree<signed char, std::pair<signed char const, char>, std::_Select1st<std::pair<signed char const, char> >, std::less<signed char>, std::allocator<std::pair<signed char const, char> > >::_M_erase(std::_Rb_tree_node<std::pair<signed char const, char> >*)  (32 B)

// LIBRARY libstdc++ (GCC 4.9.4) weak _Rb_tree instantiation -- never FUNCTION.
// ADDRESS: 0x00189580
// SYMBOL: _ZNSt8_Rb_treeIaSt4pairIKacESt10_Select1stIS2_ESt4lessIaESaIS2_EE24_M_get_insert_unique_posERS1_
// DEMANGLED: std::_Rb_tree<signed char, std::pair<signed char const, char>, std::_Select1st<std::pair<signed char const, char> >, std::less<signed char>, std::allocator<std::pair<signed char const, char> > >::_M_get_insert_unique_pos(signed char const&)  (104 B)

// LIBRARY libstdc++ (GCC 4.9.4) weak _Rb_tree instantiation -- never FUNCTION.
// ADDRESS: 0x001895e8
// SYMBOL: _ZNSt8_Rb_treeIaSt4pairIKacESt10_Select1stIS2_ESt4lessIaESaIS2_EE22_M_emplace_hint_uniqueIJRKSt21piecewise_construct_tSt5tupleIJOaEESD_IJEEEEESt17_Rb_tree_iteratorIS2_ESt23_Rb_tree_const_iteratorIS2_EDpOT_
// DEMANGLED: std::_Rb_tree_iterator<std::pair<signed char const, char> > std::_Rb_tree<signed char, std::pair<signed char const, char>, std::_Select1st<std::pair<signed char const, char> >, std::less<signed char>, std::allocator<std::pair<signed char const, char> > >::_M_emplace_hint_unique<std::piecewise_construct_t const&, std::tuple<signed char&&>, std::tuple<> >(std::_Rb_tree_const_iterator<std::pair<signed char const, char> >, std::piecewise_construct_t const&, std::tuple<signed char&&>&&, std::tuple<>&&)  (248 B)
