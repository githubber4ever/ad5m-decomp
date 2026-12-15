// boost::re_detail::raw_storage (third-party boost.regex 1.58.0,
// LIBRARY attribution per DEPENDENCIES.md): resize(unsigned)
// @0x2a2810 (132B), insert(unsigned,unsigned) @0x2a2894 (182B).
// No first-party class header in include/classes/ for this type;
// layout is the boost header's (ptr/size/capacity triple), not
// guessed here. Sibling members in skeletons/instances.cpp
// (D2/extend/size/data/clear/align/C2 @0x2a27xx-0x2a28xx) share
// the same LIBRARY origin -- never tag FUNCTION. No toml rows
// at these VAs yet (verified 2026-12-15); promote only via
// `rebrew match-lib --apply` against a boost.regex TU.
/* Auto-scaffolded TU skeleton from STT_FILE 'regex_raw_buffer.cpp'
 * Total: 2 funcs (314 B), unmatched: 2 funcs */

// ADDRESS: FIRMWAREEXE 0x002a2810
// SYMBOL: _ZN5boost9re_detail11raw_storage6resizeEj
// DEMANGLED: boost::re_detail::raw_storage::resize(unsigned int)  (132 B)

// ADDRESS: FIRMWAREEXE 0x002a2894
// SYMBOL: _ZN5boost9re_detail11raw_storage6insertEjj
// DEMANGLED: boost::re_detail::raw_storage::insert(unsigned int, unsigned int)  (182 B)
