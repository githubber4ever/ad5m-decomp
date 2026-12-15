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
 * (upstream paho-mqtt-cpp); no first-party layout claimed.
 * Member offsets evidenced by default ctor @0x37ed14 (296 B)
 * + setters (record-only, library-owned TU -- do not re-spell
 * as a first-party class in src/): +0x00..+0x1f 32 B copied
 * from DFLT_C_STRUCT (GOT-rel @0x37ed2a, two 16 B ldmia/stmia;
 * the C-struct shadow, topic-string bytes included);
 * +0x20/+0x24 topic_ shared_ptr<string> pair (zeroed
 * @0x37ed3c/0x37ed40; set_topic @0x37eb58 stores pair
 * @0x37eb70/@0x37eb72 + refreshes mirror +0x08 @0x37eb98;
 * called @0x37ed7e on a fresh counted string);
 * +0x28/+0x2c payload_ shared_ptr<pair> pair (set_payload
 * @0x37ec34 stores @0x37ec4c/@0x37ec4e, mirror +0x18/+0x1c
 * @0x37ec78/@0x37ec7e); qos/retain live inside the DFLT_C_STRUCT
 * copy (no distinct word stores in ctor/setters -- names not
 * claimed); +0x30 properties value (add r8,#48; ctor @0x37ed4c,
 * free @0x37ee1a) -- sizeof >= 0x30 + sizeof(properties).
 * Assignment bodies @0x37f5b0/@0x37f760 library-owned. */

// ADDRESS: FIRMWAREEXE 0x0037ed14
// SYMBOL: _ZN4mqtt12will_optionsC2Ev
// DEMANGLED: mqtt::will_options::will_options()  (296 B)

// ADDRESS: FIRMWAREEXE 0x0037f5b0
// SYMBOL: _ZN4mqtt12will_optionsaSERKS0_
// DEMANGLED: mqtt::will_options::operator=(mqtt::will_options const&)  (432 B)

// ADDRESS: FIRMWAREEXE 0x0037f760
// SYMBOL: _ZN4mqtt12will_optionsaSEOS0_
// DEMANGLED: mqtt::will_options::operator=(mqtt::will_options&&)  (364 B)
