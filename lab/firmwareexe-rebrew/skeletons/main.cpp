/* Auto-scaffolded TU skeleton from STT_FILE 'main.cpp'
 * Total: 29 funcs (17,876 B), unmatched: 14 funcs
 * Consolidation (re-verified 2026-12-14): no row below has a toml
 * file=/kind binding yet (all verification-only/unmatched) -- there
 * is no canonical src/ home to point at: main/onShowMsg/openSerial/
 * bootSerialMainMcu etc. are NOT defined in main_window.cpp (that TU
 * holds only MainWindow bodies @0x44910..; a prior pointer claiming
 * them there was wrong and is removed). First-party-matching lane
 * owns bodies; keep this skeleton as the STT_FILE provenance list.
 * Do not merge this original main.cpp TU with -O0 ffsdk TUs.
 * LIBRARY attribution (re-verified 2026-12-15): three rows below are
 * third-party, never first-party FUNCTION -- QList<QString>::free
 * clone @0x0003b1c4 (70 B, LOCAL .isra.9), QList<QString>::append
 * @0x0003d074 (76 B, WEAK), QDebug::~QDebug @0x0003d128 (156 B,
 * WEAK D1/D2). All are Qt 4.8.6 template/inline instantiations
 * emitted into this TU; no toml row exists at these VAs yet (the
 * .isra.27 sibling @0x000d37dc is already LIBRARY Qt 4.8.6).
 * Register only via `rebrew match-lib --apply` in the toml-owning
 * lane; do not hand-edit rebrew-functions.toml or anchor them as
 * FUNCTION bodies here.
 * LIBRARY audit (2026-12-15, probes in /tmp, not committed): a
 * QList<QString>/QDebug probe TU at -O2/-O0/-O1/-Os -fno-exceptions
 * -fno-rtti emits append/QDebug/free at different sizes than the
 * target (target 76B/156B/70B vs probe -O2 108B/218B/-) and
 * match-lib --dry-run matches none of the three at any probe flag
 * (only already-LIBRARY QString::~QString/detach_helper_grow) --
 * original main TU inlining differs, so these need the original
 * main.cpp TU flags, not a synthetic probe; remain unregistered. */

// ADDRESS: FIRMWAREEXE 0x000332b4
// SYMBOL: _GLOBAL__sub_I_logFlag
// DEMANGLED: _GLOBAL__sub_I_logFlag  (154 B)

// ADDRESS: FIRMWAREEXE 0x00033350
// SYMBOL: main
// DEMANGLED: main  (9482 B)

// LIBRARY Qt 4.8.6 QList<QString>::free clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x0003b1c4
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.9
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.9]  (70 B)

// ADDRESS: FIRMWAREEXE 0x0003b20c
// SYMBOL: _Z9onShowMsg9QtMsgTypePKc
// DEMANGLED: onShowMsg(QtMsgType, char const*)  (278 B)

// ADDRESS: FIRMWAREEXE 0x0003b324
// SYMBOL: _Z10openSerialv
// DEMANGLED: openSerial()  (76 B)

// ADDRESS: FIRMWAREEXE 0x0003b370
// SYMBOL: _Z17bootSerialMainMcuv
// DEMANGLED: bootSerialMainMcu()  (632 B)

// ADDRESS: FIRMWAREEXE 0x0003b5e8
// SYMBOL: _Z23bootSerialMainEboardMcuv
// DEMANGLED: bootSerialMainEboardMcu()  (660 B)

// ADDRESS: FIRMWAREEXE 0x0003b8a4
// SYMBOL: _Z8initFontR12QApplication
// DEMANGLED: initFont(QApplication&)  (734 B)

// ADDRESS: FIRMWAREEXE 0x0003bb84
// SYMBOL: _Z15softwareVersionv
// DEMANGLED: softwareVersion()  (1852 B)

// ADDRESS: FIRMWAREEXE 0x0003c2c0
// SYMBOL: _Z14initTranslatorv
// DEMANGLED: initTranslator()  (1872 B)

// ADDRESS: FIRMWAREEXE 0x0003cc60
// SYMBOL: _ZN19PrintContinueConfigC2Ev
// DEMANGLED: PrintContinueConfig::PrintContinueConfig()  (314 B)

// ADDRESS: FIRMWAREEXE 0x0003cd9c
// SYMBOL: _ZN19PrintContinueConfigD2Ev
// DEMANGLED: PrintContinueConfig::~PrintContinueConfig()  (428 B)

// LIBRARY Qt 4.8.6 QList<QString>::append (WEAK) -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x0003d074
// SYMBOL: _ZN5QListI7QStringE6appendERKS0_
// DEMANGLED: QList<QString>::append(QString const&)  (76 B)

// LIBRARY Qt 4.8.6 QDebug::~QDebug (WEAK D1/D2) -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x0003d128
// SYMBOL: _ZN6QDebugD2Ev
// DEMANGLED: QDebug::~QDebug()  (156 B)
