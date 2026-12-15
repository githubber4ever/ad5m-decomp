/* Auto-scaffolded TU skeleton from STT_FILE 'ssl_options.cpp'
 * Total: 25 funcs (4,912 B), unmatched: 8 funcs */
// LIBRARY audit 2026-12-15 (rebrew 6.154.0): upstream
// third_party/paho.mqtt.cpp/src/ssl_options.cpp with both -I
// paths (see connect_options.cpp skeleton): -O2 -std=gnu++11
// 7 matched (1 EXACT + 6 RELOC, 402B) all LIBRARY;
// -fno-exceptions fails (mqtt throw). -O0: 91 matched
// (3102B), 88 LIBRARY + 3 ABSENT weak STL (0x0027be38,
// 0x0027bf10 destroy, 0x0027bfdc 124B __uninit_copy) needing
// toml-owner apply. The 8 ctors below (0x0037b8ec..0x0037c6b8)
// match at no probed grid; unmatched LIBRARY, not FUNCTION.
// Header: include/classes/mqtt_exception.h.

// ADDRESS: FIRMWAREEXE 0x0037b8ec
// SYMBOL: _ZN4mqtt11ssl_options8on_errorEPKcjPv
// DEMANGLED: mqtt::ssl_options::on_error(char const*, unsigned int, void*)  (192 B)

// ADDRESS: FIRMWAREEXE 0x0037b9f4
// SYMBOL: _ZN4mqtt11ssl_options15update_c_structEv
// DEMANGLED: mqtt::ssl_options::update_c_struct()  (168 B)

// ADDRESS: FIRMWAREEXE 0x0037ba9c
// SYMBOL: _ZN4mqtt11ssl_optionsC2EOS0_
// DEMANGLED: mqtt::ssl_options::ssl_options(mqtt::ssl_options&&)  (356 B)

// ADDRESS: FIRMWAREEXE 0x0037bc00
// SYMBOL: _ZN4mqtt11ssl_optionsC2ERKS0_
// DEMANGLED: mqtt::ssl_options::ssl_options(mqtt::ssl_options const&)  (460 B)

// ADDRESS: FIRMWAREEXE 0x0037bdcc
// SYMBOL: _ZN4mqtt11ssl_optionsaSERKS0_
// DEMANGLED: mqtt::ssl_options::operator=(mqtt::ssl_options const&)  (504 B)

// ADDRESS: FIRMWAREEXE 0x0037bfc4
// SYMBOL: _ZN4mqtt11ssl_optionsaSEOS0_
// DEMANGLED: mqtt::ssl_options::operator=(mqtt::ssl_options&&)  (328 B)

// ADDRESS: FIRMWAREEXE 0x0037c2d0
// SYMBOL: _ZN4mqtt11ssl_options15set_alpn_protosERKSt6vectorISsSaISsEE
// DEMANGLED: mqtt::ssl_options::set_alpn_protos(std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&)  (700 B)

// ADDRESS: FIRMWAREEXE 0x0037c6b8
// SYMBOL: _ZN4mqtt11ssl_optionsC2ERKSsS2_S2_S2_S2_S2_bSt6vectorISsSaISsEE
// DEMANGLED: mqtt::ssl_options::ssl_options(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, bool, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >)  (316 B)
