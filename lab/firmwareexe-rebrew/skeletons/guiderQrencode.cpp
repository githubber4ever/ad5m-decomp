
// Canonical layout: include/classes/GuiderQrencode.h (QWidget head
// +0x14, sole member ui +0x14 Ui::GuiderQrencode* 0x38 setupUi
// @0x242b90; ctor @0x242700; base64Encode @0x23fcf8, rsaEncrypt
// (std::string,std::string&) @0x241464, convertToGrayImage @0x24066c).
// .symtab evidence (no code in this skeleton): singleton already typed
// GuiderQrencode* in ff_batch9_moc11.cpp / ff_batch7_ui2.cpp:
// _ZN14GuiderQrencode18instGuiderQrencodeE @0x6a24f8 4B OBJECT GLOBAL
// sec26 (.bss) = GuiderQrencode* (zero-init).

/* Auto-scaffolded TU skeleton from STT_FILE 'guiderQrencode.cpp'
 * Total: 22 funcs (18,654 B), unmatched: 15 funcs
 * Sync note: convertToGrayImage (@0x0024066c, 348B) matched in
 * src/firmwareexe/ff_batch9_utils_app.cpp (RELOC 348/348B,
 * sourceless verdict-only toml row; see that TU header), so
 * dropped from this skeleton; remaining entries stay unmatched
 * scaffolds. Regenerate via `make import-firmwareexe-meta`.
 * LIBRARY attribution (2026-12-14): @0x32dc8 (68B LOCAL .part.0,
 * nm-verified) is libstdc++ (GCC 4.9.4) LIBRARY, never FUNCTION;
 * register only via `rebrew match-lib --archive libstdc++.a` in
 * toml-owning lane, never anchor as body. Remaining rows below
 * are first-party FUNCTION, not LIBRARY (incl.
 * Ui_GuiderQrencode::setupUi @0x242b90 moc-generated WEAK).
 * createQrencode @0x241ee4 calls libqrencode 4.0.2 LIBRARY helpers
 * but is itself first-party; never retag it LIBRARY.
 * match-lib recheck 2026-12-15: libstdc++.a --dry-run matches
 * none at @0x32dc8 (per-TU clone index; archive hits only
 * @0x33054/.part.2, @0x33184/.part.3, @0x42fec, @0x5dbd0,
 * @0x1f3370). libqrencode 4.0.2 helpers called by createQrencode
 * stay LIBRARY in their own TUs (lib_batch7_qrencode.c).
 * LIBRARY re-audit 2026-12-15 (lane 28): libqrencode --source-dir
 * -O2 --dry-run 32 matched (3 EXACT + 29 RELOC, 3350B, already
 * LIBRARY); no toml row at @0x32dc8; convertToGrayImage
 * @0x24066c toml row is sourceless verdict-only RELOC (no
 * kind/file/symbol), FUNCTION in ff_batch9_utils_app.cpp. */

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: 0x00032dc8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: 0x00038fcc
// SYMBOL: _GLOBAL__sub_I__ZN14GuiderQrencode18instGuiderQrencodeE
// DEMANGLED: _GLOBAL__sub_I__ZN14GuiderQrencode18instGuiderQrencodeE  (148 B)

// ADDRESS: 0x0023f36c
// SYMBOL: _ZN14GuiderQrencode15on_back_clickedEv
// DEMANGLED: GuiderQrencode::on_back_clicked()  (412 B)

// ADDRESS: 0x0023f508
// SYMBOL: _ZN14GuiderQrencodeD2Ev
// DEMANGLED: GuiderQrencode::~GuiderQrencode()  (416 B)

// ADDRESS: 0x0023f6cc
// SYMBOL: _ZN14GuiderQrencode15on_drop_clickedEv
// DEMANGLED: GuiderQrencode::on_drop_clicked()  (460 B)

// ADDRESS: 0x0023f898
// SYMBOL: _ZN14GuiderQrencode15on_Next_clickedEv
// DEMANGLED: GuiderQrencode::on_Next_clicked()  (460 B)

// ADDRESS: 0x0023fa64
// SYMBOL: _ZN14GuiderQrencode14on_out_clickedEv
// DEMANGLED: GuiderQrencode::on_out_clicked()  (660 B)

// ADDRESS: 0x0023fcf8
// SYMBOL: _ZN14GuiderQrencode12base64EncodeEPKhj
// DEMANGLED: GuiderQrencode::base64Encode(unsigned char const*, unsigned int)  (880 B)

// ADDRESS: 0x00240068
// SYMBOL: _ZN14GuiderQrencode12showUserNameEb
// DEMANGLED: GuiderQrencode::showUserName(bool)  (1538 B)

// ADDRESS: 0x002407c8
// SYMBOL: _ZN14GuiderQrencode12showUserThumEb
// DEMANGLED: GuiderQrencode::showUserThum(bool)  (3226 B)

// ADDRESS: 0x00241464
// SYMBOL: _ZN14GuiderQrencode10rsaEncryptESsRSs
// DEMANGLED: GuiderQrencode::rsaEncrypt(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2688 B)

// ADDRESS: 0x00241ee4
// SYMBOL: _ZN14GuiderQrencode14createQrencodeEv
// DEMANGLED: GuiderQrencode::createQrencode()  (2074 B)

// ADDRESS: 0x00242700
// SYMBOL: _ZN14GuiderQrencodeC2EP7QWidget
// DEMANGLED: GuiderQrencode::GuiderQrencode(QWidget*)  (732 B)

// ADDRESS: 0x002429dc
// SYMBOL: _ZN14GuiderQrencode12showExistOutEv
// DEMANGLED: GuiderQrencode::showExistOut()  (408 B)

// ADDRESS: 0x00242b90
// SYMBOL: _ZN17Ui_GuiderQrencode7setupUiEP7QWidget
// DEMANGLED: Ui_GuiderQrencode::setupUi(QWidget*)  (4006 B)
