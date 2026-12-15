/* Auto-scaffolded TU skeleton from STT_FILE 'will_options.cpp'
 * Total: 14 funcs (4,756 B), unmatched: 3 funcs (1,092 B listed)
 * Consolidation note (2026-12-14, TU-boundary review): the former
 * first entry @0x00033268 (_ZNSs4_Rep10_M_disposeERKSaIcE.part.2,
 * 76 B, clone .part.2) is a sourceless LIBRARY RELOC row
 * (note "paho-mqtt-cpp 1.2.0" in toml; the symbol itself is a
 * libstdc++ GCC 4.9.4 weak _Rep clone -- the toml note records
 * the match-lib TU that emitted it, not upstream authorship)
 * already matched outside this TU; removed here so the skeleton lists
 * only will_options.cpp TU bodies (mqtt::will_options ctor +
 * copy/move assignment), which stay unmatched for the
 * firstparty-matching lane. No body moved.
 * Attribution: the 3 listed bodies are paho-mqtt-cpp 1.2.0
 * LIBRARY functions (mqtt::will_options, upstream), not
 * first-party FlashForge FUNCTION; they remain toml-absent
 * (re-verified lane-27: no toml row for @0x37ed14/@0x37f5b0/
 * @0x37f760) pending match-lib --apply by the toml owner
 * (submodule sources not initialized in this worktree --
 * third_party/paho.mqtt.cpp is an empty dir -- so no new
 * match claimed here).
 * Consolidation (lane-27): tu-coverage 10/14 matched (1,168 B
 * remaining incl. the removed clone's TU slot). No toml rows for
 * the 3 listed VAs; do not merge -O3 -fPIC paho TU with -O2 Qt.
 * Layout note: mqtt::will_options members are library-owned
 * (upstream paho-mqtt-cpp); no first-party layout claimed. */

// ADDRESS: FIRMWAREEXE 0x0037ed14
// SYMBOL: _ZN4mqtt12will_optionsC2Ev
// DEMANGLED: mqtt::will_options::will_options()  (296 B)

// ADDRESS: FIRMWAREEXE 0x0037f5b0
// SYMBOL: _ZN4mqtt12will_optionsaSERKS0_
// DEMANGLED: mqtt::will_options::operator=(mqtt::will_options const&)  (432 B)

// ADDRESS: FIRMWAREEXE 0x0037f760
// SYMBOL: _ZN4mqtt12will_optionsaSEOS0_
// DEMANGLED: mqtt::will_options::operator=(mqtt::will_options&&)  (364 B)
