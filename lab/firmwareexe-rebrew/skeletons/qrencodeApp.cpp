/* Auto-scaffolded TU skeleton from STT_FILE 'qrencodeApp.cpp'
 * Total: 30 funcs (24,816 B), unmatched: 19 funcs */
// Canonical layout: src/firmwareexe/ff_batch9_utils_app.cpp QrencodeApp
// (QWidget base 0x14; fuller typed block + setupUi @0x1af598) with
// src/firmwareexe/flashforge_ui.cpp Ui_QrencodeApp (setupUi slot map);
// ff_batch7_ui2.cpp holds only the updateUserInfo/on_refresh_clicked
// trio under a pad-only decl. TU consolidation (2026-12-15): the
// fuller blocks already live in the utils_app/flashforge_ui TUs, so
// no rehome is done here (destinations out of scope; toml untouched).
// LIBRARY attribution (re-verified 2026-12-15): _ZNSs4_Rep10_M_dispose
// clone @0x00032a24 (68 B, LOCAL .part.1) is libstdc++ (GCC 4.9.4)
// LIBRARY, never FUNCTION; _GLOBAL__sub_I @0x00038770 is compiler
// static-init glue. QrencodeApp::* / Ui_QrencodeApp::* are first-party
// FlashForge UI FUNCTIONs -- despite the name they are not libqrencode
// 4.0.2 (that LIBRARY lives in lib_batch7_qrencode.c); do not retag.
// Audit note: 0x32a24 has no toml row yet (68B .part.1 clone variant;
// the 70B shape matches elsewhere at @0x3b17c already LIBRARY) --
// clone numbering is TU-local, register only via match-lib --apply
// from the owning qrencodeApp TU in the toml-owning lane.

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x00032a24
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.1
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.1]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00038770
// SYMBOL: _GLOBAL__sub_I__ZN11QrencodeApp15instQrencodeAppE
// DEMANGLED: _GLOBAL__sub_I__ZN11QrencodeApp15instQrencodeAppE  (148 B)

// ADDRESS: FIRMWAREEXE 0x001aa5bc
// SYMBOL: _ZN11QrencodeApp14on_out_clickedEv
// DEMANGLED: QrencodeApp::on_out_clicked()  (576 B)

// ADDRESS: FIRMWAREEXE 0x001aa808
// SYMBOL: _ZN11QrencodeApp13clearUserThumEv
// DEMANGLED: QrencodeApp::clearUserThum()  (350 B)

// ADDRESS: FIRMWAREEXE 0x001aa968
// SYMBOL: _ZN11QrencodeApp18showExistOutFailedEv
// DEMANGLED: QrencodeApp::showExistOutFailed()  (424 B)

// ADDRESS: FIRMWAREEXE 0x001aab10
// SYMBOL: _ZN11QrencodeApp13showNoNetworkEv
// DEMANGLED: QrencodeApp::showNoNetwork()  (392 B)

// ADDRESS: FIRMWAREEXE 0x001aac98
// SYMBOL: _ZN11QrencodeApp18setDomainKeepAliveEb
// DEMANGLED: QrencodeApp::setDomainKeepAlive(bool)  (572 B)

// ADDRESS: FIRMWAREEXE 0x001aaed4
// SYMBOL: _ZN11QrencodeAppD1Ev
// DEMANGLED: QrencodeApp::~QrencodeApp()  (436 B)

// ADDRESS: FIRMWAREEXE 0x001ab0ac
// SYMBOL: _ZN11QrencodeApp12base64EncodeEPKhj
// DEMANGLED: QrencodeApp::base64Encode(unsigned char const*, unsigned int)  (880 B)

// ADDRESS: FIRMWAREEXE 0x001ab41c
// SYMBOL: _ZN11QrencodeApp12showUserNameEb
// DEMANGLED: QrencodeApp::showUserName(bool)  (1594 B)

// ADDRESS: FIRMWAREEXE 0x001aba58
// SYMBOL: _ZN11QrencodeApp15loadAvatarImageERK7QStringRK5QSize
// DEMANGLED: QrencodeApp::loadAvatarImage(QString const&, QSize const&)  (2858 B)

// ADDRESS: FIRMWAREEXE 0x001ac760
// SYMBOL: _ZN11QrencodeApp12showUserThumEb
// DEMANGLED: QrencodeApp::showUserThum(bool)  (3674 B)

// ADDRESS: FIRMWAREEXE 0x001ad5f0
// SYMBOL: _ZN11QrencodeApp10rsaEncryptESsRSs
// DEMANGLED: QrencodeApp::rsaEncrypt(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (2688 B)

// ADDRESS: FIRMWAREEXE 0x001ae070
// SYMBOL: _ZN11QrencodeApp14createQrencodeEv
// DEMANGLED: QrencodeApp::createQrencode()  (2536 B)

// ADDRESS: FIRMWAREEXE 0x001aea58
// SYMBOL: _ZN11QrencodeAppC1EP7QWidget
// DEMANGLED: QrencodeApp::QrencodeApp(QWidget*)  (998 B)

// ADDRESS: FIRMWAREEXE 0x001aee40
// SYMBOL: _ZN11QrencodeApp19onGetUserInfoResultEi
// DEMANGLED: QrencodeApp::onGetUserInfoResult(int)  (476 B)

// ADDRESS: FIRMWAREEXE 0x001af030
// SYMBOL: _ZN11QrencodeApp15onQrAutoRefreshEv
// DEMANGLED: QrencodeApp::onQrAutoRefresh()  (924 B)

// ADDRESS: FIRMWAREEXE 0x001af3cc
// SYMBOL: _ZN11QrencodeApp12showExistOutEv
// DEMANGLED: QrencodeApp::showExistOut()  (428 B)

// ADDRESS: FIRMWAREEXE 0x001af598
// SYMBOL: _ZN14Ui_QrencodeApp7setupUiEP7QWidget
// DEMANGLED: Ui_QrencodeApp::setupUi(QWidget*)  (4048 B)
