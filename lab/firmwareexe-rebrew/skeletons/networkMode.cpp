/* Auto-scaffolded TU skeleton from STT_FILE 'networkMode.cpp'
 * Total: 12 funcs (5,902 B), unmatched: 7 funcs
 * Consolidation (2026-12-14): already class-owned in src/ apart from
 * these 7 unmatched rows. Matched siblings: enableSwitch-ish bodies in
 * ff_batch7_ui.cpp (@0x1e68a0/@0x1e68ac), dtor in ff_batch7_dtors.cpp
 * (@0x1e6a58), moc @0x270304.. in ff_batch9_moc15.cpp/moc_metacast.cpp/
 * moc_metacall.cpp. Remaining 7 (createPrintId @0x1e63a0, ctor/dtor/
 * slots @0x1e6540/@0x1e68b0/@0x1e6a74/@0x1e6f34, _GLOBAL__sub_I
 * @0x38a98, stray _M_dispose.part.0 @0x32aac) have no toml row/anchor;
 * keep separate until bodies exist.
 * LIBRARY attribution (2026-12-14, re-verified 2026-12-15): @0x32aac
 * (68B LOCAL .part.0, nm-verified) is libstdc++ (GCC 4.9.4) LIBRARY,
 * never FUNCTION; never anchor as body. NOTE: `rebrew match-lib
 * --archive libstdc++.a` dry-run (GCC 4.9.4 archive, 2026-12-15) does
 * NOT match this 68B clone (only the 76B .part.2/.part.3 clones
 * @0x33054/@0x33184, already LIBRARY-bound sourceless); the bound
 * 68B siblings (@0x325a0 Qt 4.8.6, @0x3288c boost 1.58.0) registered
 * via source matches. Re-probed 2026-12-15 (AUTO_FIX): a -O2/-O3
 * std::string<vector> TU emits only the 70B .part.0 clone (cmp-order
 * fold vs stock 68B), so source/--flag-grid also misses @0x32aac
 * today; toml-owning lane must register it from a TU whose clone
 * folds to 68B (or archive member with that shape), not archive-only.
 * Remaining 6 rows are first-party FUNCTION, not LIBRARY.
 * Layout: include/classes/NetworkMode.h (QDialog 0x14, ui@+0x14);
 * the Ui_* setupUi symbol below is the stock generated class. */

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x00032aac
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00038a98
// SYMBOL: _GLOBAL__sub_I__ZN11NetworkMode15instNetworkModeE
// DEMANGLED: _GLOBAL__sub_I__ZN11NetworkMode15instNetworkModeE  (148 B)

// ADDRESS: FIRMWAREEXE 0x001e63a0
// SYMBOL: _ZN11NetworkMode13createPrintIdEv
// DEMANGLED: NetworkMode::createPrintId()  (414 B)

// ADDRESS: FIRMWAREEXE 0x001e6540
// SYMBOL: _ZN11NetworkMode21on_switchMode_clickedEv
// DEMANGLED: NetworkMode::on_switchMode_clicked()  (862 B)

// ADDRESS: FIRMWAREEXE 0x001e68b0
// SYMBOL: _ZN11NetworkModeD1Ev
// DEMANGLED: NetworkMode::~NetworkMode()  (416 B)

// ADDRESS: FIRMWAREEXE 0x001e6a74
// SYMBOL: _ZN11NetworkModeC2EP7QWidget
// DEMANGLED: NetworkMode::NetworkMode(QWidget*)  (1216 B)

// ADDRESS: FIRMWAREEXE 0x001e6f34
// SYMBOL: _ZN14Ui_NetworkMode7setupUiEP7QDialog
// DEMANGLED: Ui_NetworkMode::setupUi(QDialog*)  (2730 B)
