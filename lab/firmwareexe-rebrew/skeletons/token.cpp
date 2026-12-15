/* Auto-scaffolded TU skeleton from STT_FILE 'token.cpp'
 * Total: 30 funcs (6,598 B), unmatched: 2 funcs */
// Canonical layout: include/classes/mqtt_token.h
// (mqtt::token::on_success @0x0037ddec below).
// Attribution (2026-12-14, corrected 2026-12-15, re-verified
// 2026-12-15 lane 16): both rows below are third-party library
// code, not first-party. _M_dispose .part.2 is libstdc++
// (GCC 4.9.4) @0x0003321c (toml LIBRARY RELOC 76B, note
// 'paho-mqtt-cpp 1.2.0' is the matching TU's note, not this
// symbol's origin -- cf. .part.1 @0x0003288c note 'boost 1.58.0'
// and the libstdc++.a hits .part.2 @0x00033054/.part.3
// @0x00033184 noted 'libstdc++ (GCC 4.9.4)'; whole _M_dispose
// family is libstdc++ string code, toml owner to retag notes);
// mqtt::token::on_success @0x0037ddec (600B,
// _ZN4mqtt5token10on_successEP21MQTTAsync_successData) is
// paho-mqtt-cpp 1.2.0 upstream token.cpp
// `token::on_success(MQTTAsync_successData*)` by .symtab/name,
// but does NOT dry-run match that TU: rebrew 6.154.0 `match-lib
// --source-dir ../../third_party/paho.mqtt.cpp/src/token.cpp
// -I ../../third_party/paho.mqtt.c/src
// -I ../../third_party/paho.mqtt.cpp/src
// --cflags -O3 -DNDEBUG -fPIC -std=c++11 -DOPENSSL --dry-run`
// matches 39 (4 EXACT + 35 RELOC, 6456B; incl. void* trampoline
// @0x0037e044 + on_success5 @0x0037e04c) and excludes 0x37ddec
// (without the paho-mqtt-c -I the TU fails to compile:
// MQTTAsync.h not found). Do not claim a match or --apply it
// from token.cpp until the plain overload is matched
// (flags/TU variant TBD by toml owner); do not tag either row
// as first-party. mqtt::subscribe_response dtors
// (@0x0037e444/@0x0037e4f4) stay LIBRARY RELOC in toml (see
// mqtt_subscribe_response.h), not first-party.

// ADDRESS: FIRMWAREEXE 0x0003321c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.2
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.2]  (76 B)

// ADDRESS: FIRMWAREEXE 0x0037ddec
// SYMBOL: _ZN4mqtt5token10on_successEP21MQTTAsync_successData
// DEMANGLED: mqtt::token::on_success(MQTTAsync_successData*)  (600 B)
