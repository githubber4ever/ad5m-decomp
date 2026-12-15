
// .symtab/.data evidence (no code in this skeleton): singleton threshold
// _ZN5QtLog7logTypeE @0x6a0550 4B OBJECT GLOBAL sec25 (.data), initial
// word 2 (QtCriticalMsg) in binary; typed QtMsgType in
// ff_batch10_serial_qtlog.cpp (owning TU): instance layout
// m_dir +0x00/m_name +0x04/m_maxSize +0x08/m_maxFiles +0x0c/
// m_fd +0x10/m_path +0x14 (std::string 4B ARM32; saveLog below).
// No _ZTV/_ZTI/staticMetaObject
// for QtLog in .symtab (non-QObject helper class).

/* Auto-scaffolded TU skeleton from STT_FILE 'QtLog.cpp'
 * Total: 9 funcs (2,242 B), unmatched: 3 funcs
 * LIBRARY attribution (2026-12-14): @0x326b0 (68B LOCAL .part.0,
 * nm-verified) is libstdc++ (GCC 4.9.4) LIBRARY, never FUNCTION;
 * register only via `rebrew match-lib --archive libstdc++.a` in
 * toml-owning lane, never anchor as body (cf. @0x330a0/.part.0
 * LIBRARY match-lib row). _GLOBAL__sub_I @0x361d0 (80B) and
 * saveLog @0xccdd4 (1006B) are first-party FUNCTION, not LIBRARY;
 * no toml row/anchor yet, bodies owned by first-party lane.
 * match-lib recheck 2026-12-15: libstdc++.a --dry-run matches
 * only @0x33054/.part.2 and @0x33184/.part.3 (plus _Sp_counted_base
 * @0x42fec, ctype @0x5dbd0/@0x1f3370), none at @0x326b0 (per-TU
 * clone index); toml @0x330a0/.part.0 row came from an earlier
 * match-lib grid, not this archive probe.
 * LIBRARY re-audit 2026-12-15 (lane 28): same 5/170B archive
 * result, no toml row at @0x326b0/@0x361d0/@0xccdd4; saveLog stays
 * first-party FUNCTION candidate, never LIBRARY. */

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: 0x000326b0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: 0x000361d0
// SYMBOL: _GLOBAL__sub_I__ZN5QtLog7logTypeE
// DEMANGLED: _GLOBAL__sub_I__ZN5QtLog7logTypeE  (80 B)

// ADDRESS: 0x000ccdd4
// SYMBOL: _ZN5QtLog7saveLogE9QtMsgTypeRK7QString
// DEMANGLED: QtLog::saveLog(QtMsgType, QString const&)  (1006 B)
