/* Auto-scaffolded TU skeleton from STT_FILE 'token.cpp'
 * Total: 30 funcs (6,598 B), unmatched: 2 funcs */
// Canonical layout: include/classes/mqtt_token.h
// (mqtt::token::on_success @0x0037ddec below).
// Attribution (2026-12-14, corrected 2026-12-15): both rows below
// are third-party library code, not first-party. _M_dispose
// .part.2 is libstdc++ (GCC 4.9.4) @0x0003321c (toml library
// RELOC 76B; toml note 'paho-mqtt-cpp 1.2.0' is the matching TU's
// note, not this symbol's origin -- cf. .part.1/.part.3 rows);
// mqtt::token::on_success @0x0037ddec (600B,
// _ZN4mqtt5token10on_successEP21MQTTAsync_successData) is
// paho-mqtt-cpp 1.2.0 upstream token.cpp
// `token::on_success(MQTTAsync_successData*)` by .symtab/name, but
// does NOT dry-run match that TU: rebrew 6.154.0 `match-lib
// --source-dir ../../third_party/paho.mqtt.cpp/src/token.cpp
// --cflags -O3 -DNDEBUG -fPIC -std=c++11 -DOPENSSL` matches 39
// RELOC/6456B (incl. void* trampoline @0x0037e044 + on_success5
// @0x0037e04c) and excludes 0x37ddec -- do not claim a match or
// --apply it from token.cpp until the plain overload is matched
// (flags/TU variant TBD by toml owner); do not tag either row
// as first-party.

// ADDRESS: FIRMWAREEXE 0x0003321c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.2
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.2]  (76 B)

// ADDRESS: FIRMWAREEXE 0x0037ddec
// SYMBOL: _ZN4mqtt5token10on_successEP21MQTTAsync_successData
// DEMANGLED: mqtt::token::on_success(MQTTAsync_successData*)  (600 B)
