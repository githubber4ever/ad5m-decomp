/* Auto-scaffolded TU skeleton from STT_FILE 'response_options.cpp'
 * Total: 13 funcs (1,336 B), unmatched: 2 funcs
 * LIBRARY attribution (re-probed 2026-12-14, rebrew 6.154.0;
 * re-verified 2026-12-15): upstream paho.mqtt.cpp v1.2.0
 * response_options.cpp dry-run at -O3 -DNDEBUG -fPIC -std=c++11
 * -DOPENSSL (stored toml cflags for the matched rows; -DOPENSSL
 * is the only delta vs the earlier probe and does not change
 * the 12-row result. -I ../../third_party/paho.mqtt.c/src -I
 * ../../third_party/paho.mqtt.cpp/src; without the paho.mqtt.c
 * include the TU fails on MQTTAsync.h) matches 12 rows (2 EXACT
 * + 10 RELOC, 1164B), but operator= @0x0037b268 and ctor(int)
 * @0x0037b4f4 do NOT byte-match at -O0/-O2/-O3/-Os, with or
 * without -DOPENSSL/-DNDEBUG/-fPIC (re-probed 2026-12-15: the
 * 12 matched rows incl. update_c_struct/set_token/copy-ctor are
 * already toml LIBRARY-registered; the 2 below have no toml
 * row). VAs/sizes below are .symtab-
 * verified (nm: 0x37b268 operator=, 0x37b4f4 C1/C2(int)); they
 * stay listed here until a source-backed LIBRARY TU binds them.
 * Do not tag as first-party FUNCTION. */

// ADDRESS: FIRMWAREEXE 0x0037b268
// SYMBOL: _ZN4mqtt16response_optionsaSERKS0_
// DEMANGLED: mqtt::response_options::operator=(mqtt::response_options const&)  (168 B)

// ADDRESS: FIRMWAREEXE 0x0037b4f4
// SYMBOL: _ZN4mqtt16response_optionsC2Ei
// DEMANGLED: mqtt::response_options::response_options(int)  (84 B)
