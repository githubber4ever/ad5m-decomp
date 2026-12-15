/* Auto-scaffolded TU skeleton from STT_FILE 'clientAPI.cpp'
 * Total: 13 funcs (9,416 B), unmatched: 5 funcs.
 * LIBRARY attribution (re-probed 2026-12-15, rebrew 6.154.0):
 * _M_dispose @0x00032848 is third-party LIBRARY, not first-party:
 * same symbol at 14 other VAs is toml LIBRARY (libstdc++ (GCC
 * 4.9.4) x4 / boost 1.58.0 x5 / paho-mqtt-cpp 1.2.0 x4 / Qt 4.8.6
 * x1 notes; libstdc++.a archive emits _M_dispose clones), and
 * this VA has
 * no toml row yet. _GLOBAL__sub_I @0x00037924 is a CRT/TU
 * initializer, not a ClientAPI FUNCTION (no toml row; cf. other
 * _GLOBAL__sub_I LIBRARY rows). Do not tag either as first-party
 * FUNCTION; register via `rebrew match-lib --apply` (toml outside
 * scope). Only clientRecv/clientRecvSync/clientOpen below are
 * first-party.
 * Canonical layout (bodies ff_batch8_ui_dialogs.cpp ctor
 * 0x001508a8, ff_batch7_net.cpp clientClose): QObject head 8B,
 * m_fd+0x08(-1), m_buf+0x0c(new char[4096]), m_bufSize+0x10
 * (4096), m_len+0x14(0), m_pos+0x18(0), m_str+0x1c(empty
 * string), sizeof 0x20. clientRecv/Sync/Open stay unmatched. */

// ADDRESS: FIRMWAREEXE 0x00032848
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00037924
// SYMBOL: _GLOBAL__sub_I__ZN9ClientAPIC2Ev
// DEMANGLED: _GLOBAL__sub_I__ZN9ClientAPIC2Ev  (42 B)

// ADDRESS: FIRMWAREEXE 0x00150f5c
// SYMBOL: _ZN9ClientAPI10clientRecvERSsibi
// DEMANGLED: ClientAPI::clientRecv(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, int, bool, int)  (2980 B)

// ADDRESS: FIRMWAREEXE 0x00151b00
// SYMBOL: _ZN9ClientAPI14clientRecvSyncERSs
// DEMANGLED: ClientAPI::clientRecvSync(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2740 B)

// ADDRESS: FIRMWAREEXE 0x001525b4
// SYMBOL: _ZN9ClientAPI10clientOpenEv
// DEMANGLED: ClientAPI::clientOpen()  (1872 B)
