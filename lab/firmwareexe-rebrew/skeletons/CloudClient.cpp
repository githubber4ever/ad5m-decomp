/* Auto-scaffolded TU skeleton from STT_FILE 'CloudClient.cpp'
 * Total: 46 funcs (14,654 B), unmatched: 5 funcs
 *
 * TU boundary (consolidation review): stock CloudClient.cpp is
 * 40/46 matched (8,654/14,654B, tu-coverage.txt). The 5 unmatched
 * below (registerPrinter @0x002c7534, status2json @0x002c875c,
 * parseRsp @0x002c930c, threadStatus @0x002c9cb4, _GLOBAL__sub_I
 * @0x002c9fe0) are -O0 ffsdk bodies: bound CloudClient siblings
 * stay class-grouped in the -O0 TUs where bound (ffupserver.cpp
 * ctor @0x002c7070/doNotify @0x002c7fdc/doConnectionStatusNotify
 * @0x002c80bc/reportStatus @0x002c80e8/updateSnapshot
 * @0x002c855c; ff_batch8_final_o0.cpp 0x002c72c0..0x2c73c8 run,
 * header there flags -O0 vs -O2 explicitly). No VA moved --
 * rehoming into a clean cloudclient.cpp needs new files +
 * `rebrew source rehome` toml rebinds outside this lane's scope.
 * Do NOT merge these -O0 bodies with -O2 Qt TUs.
 *
 * LIBRARY re-audit 2026-12-15: 0 toml rows for the 5 VAs below
 * (sourceless first-party FUNCTION candidates, never LIBRARY);
 * probe-only -- do not anchor bodies here or match-lib --apply
 * this skeleton. Archive probes: libstdc++.a 5/170B + libgcc.a 0
 * already-bound, libc_nonshared.a 5/96B sourceless (toml lane). */

// ADDRESS: FIRMWAREEXE 0x002c7534
// SYMBOL: _ZN11CloudClient15registerPrinterER11PrinterInfo
// DEMANGLED: CloudClient::registerPrinter(PrinterInfo&)  (2366 B)

// ADDRESS: FIRMWAREEXE 0x002c875c
// SYMBOL: _Z11status2jsonRK13PrinterStatusRSs
// DEMANGLED: status2json(PrinterStatus const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2990 B)

// ADDRESS: FIRMWAREEXE 0x002c930c
// SYMBOL: _Z8parseRspRSsR9StatusRsp
// DEMANGLED: parseRsp(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, StatusRsp&)  (2470 B)

// ADDRESS: FIRMWAREEXE 0x002c9cb4
// SYMBOL: _Z12threadStatusPv
// DEMANGLED: threadStatus(void*)  (740 B)

// ADDRESS: FIRMWAREEXE 0x002c9fe0
// SYMBOL: _GLOBAL__sub_I__ZN11CloudClientC2ERKSsil
// DEMANGLED: _GLOBAL__sub_I__ZN11CloudClientC2ERKSsil  (16 B)
