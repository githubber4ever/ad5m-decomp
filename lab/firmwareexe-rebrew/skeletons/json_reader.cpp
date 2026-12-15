/* Auto-scaffolded TU skeleton from STT_FILE 'json_reader.cpp'
 * Total: 585 funcs (49,006 B), unmatched: 477 funcs
 *
 * TU boundary (consolidation review): stock json_reader.cpp is
 * 108/585 matched (44,776/49,006B, tu-coverage.txt) -- the Json::
 * (not AlibabaCloud::OSS::Json::) reader TU, VA run from
 * codePointToUTF8 @0x002b63a4. Bound Json::Reader siblings stay
 * split across the jsoncpp batch TUs where bound (jsoncpp.cpp,
 * lib_batch7_jsoncpp.cpp, lib_batch8_jsoncpp.cpp; e.g. getNextChar
 * @0x002b7xxx run, addErrorAndRecover/currentValue in
 * lib_batch8_jsoncpp.cpp) -- no VA moved. Physical consolidation
 * into one json_reader.cpp TU needs per-VA `rebrew source rehome`
 * toml rebinds + destination edits outside this lane's scope, and
 * must not fold in the OSS twins (AlibabaCloud::OSS::Json::Reader
 * in lib_batch8_oss_jsoncpp.cpp / jsoncpp_extra.cpp at
 * 0x0033axxx, -O0 -fPIC) or mix flags. Unmatched below stay
 * skeleton-only until the matching lane binds them.
 *
 * LIBRARY audit 2026-12-14: every symbol below is Json:: (the
 * jsoncpp copy linked into firmwareExe, LIBRARY) -- Reader/
 * Value/Writer/StreamWriter/CharReader/OurReader families plus
 * std:: weak instantiations they emit. None is first-party
 * FlashForge FUNCTION. Bound siblings verified LIBRARY in toml
 * (e.g. lib_batch8_jsoncpp.cpp rows); unmatched here stay
 * sourceless LIBRARY candidates for match-lib --apply against
 * third_party/aliyun-oss-cpp-sdk bundled jsoncpp at the stored
 * -O0 -fPIC flags (toml lane; see jsoncpp_extra.cpp probe:
 * 52/52 OSS-namespace anchors already LIBRARY-bound).
 * LIBRARY re-audit 2026-12-15: 0x002b63a4 (and the run below)
 * still have no toml rows; archive probes (libstdc++.a 5/170B,
 * libgcc.a 0, libc_nonshared.a 5/96B) hit only already-bound
 * rows. Register via match-lib --apply (toml lane) against
 * bundled jsoncpp --offline dry-run only here. */

// ADDRESS: FIRMWAREEXE 0x002b63a4
// SYMBOL: _ZN4JsonL15codePointToUTF8Ej
// DEMANGLED: Json::codePointToUTF8(unsigned int)  (384 B)

// ADDRESS: FIRMWAREEXE 0x002b6604
// SYMBOL: _ZN4Json6ReaderC1Ev
// DEMANGLED: Json::Reader::Reader()  (182 B)

// ADDRESS: FIRMWAREEXE 0x002b66bc
// SYMBOL: _ZN4Json6ReaderC2ERKNS_8FeaturesE
// DEMANGLED: Json::Reader::Reader(Json::Features const&)  (184 B)

// ADDRESS: FIRMWAREEXE 0x002b6774
// SYMBOL: _ZN4Json6Reader5parseERKSsRNS_5ValueEb
// DEMANGLED: Json::Reader::parse(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Json::Value&, bool)  (102 B)

// ADDRESS: FIRMWAREEXE 0x002b67dc
// SYMBOL: _ZN4Json6Reader5parseERSiRNS_5ValueEb
// DEMANGLED: Json::Reader::parse(std::basic_istream<char, std::char_traits<char> >&, Json::Value&, bool)  (130 B)

// ADDRESS: FIRMWAREEXE 0x002b6860
// SYMBOL: _ZN4Json6Reader5parseEPKcS2_RNS_5ValueEb
// DEMANGLED: Json::Reader::parse(char const*, char const*, Json::Value&, bool)  (406 B)

// ADDRESS: FIRMWAREEXE 0x002b69f8
// SYMBOL: _ZN4Json6Reader9readValueEv
// DEMANGLED: Json::Reader::readValue()  (1000 B)

// ADDRESS: FIRMWAREEXE 0x002b6de0
// SYMBOL: _ZN4Json6Reader17skipCommentTokensERNS0_5TokenE
// DEMANGLED: Json::Reader::skipCommentTokens(Json::Reader::Token&)  (52 B)

// ADDRESS: FIRMWAREEXE 0x002b6e14
// SYMBOL: _ZN4Json6Reader9readTokenERNS0_5TokenE
// DEMANGLED: Json::Reader::readToken(Json::Reader::Token&)  (788 B)

// ADDRESS: FIRMWAREEXE 0x002b71e0
// SYMBOL: _ZN4Json6Reader11readCommentEv
// DEMANGLED: Json::Reader::readComment()  (204 B)

// ADDRESS: FIRMWAREEXE 0x002b72ac
// SYMBOL: _ZN4Json6Reader12normalizeEOLEPKcS2_
// DEMANGLED: Json::Reader::normalizeEOL(char const*, char const*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x002b7328
// SYMBOL: _ZN4Json6Reader10addCommentEPKcS2_NS_16CommentPlacementE
// DEMANGLED: Json::Reader::addComment(char const*, char const*, Json::CommentPlacement)  (182 B)

// ADDRESS: FIRMWAREEXE 0x002b73e0
// SYMBOL: _ZN4Json6Reader17readCStyleCommentEv
// DEMANGLED: Json::Reader::readCStyleComment()  (78 B)

// ADDRESS: FIRMWAREEXE 0x002b7430
// SYMBOL: _ZN4Json6Reader19readCppStyleCommentEv
// DEMANGLED: Json::Reader::readCppStyleComment()  (86 B)

// ADDRESS: FIRMWAREEXE 0x002b7488
// SYMBOL: _ZN4Json6Reader10readNumberEv
// DEMANGLED: Json::Reader::readNumber()  (290 B)

// ADDRESS: FIRMWAREEXE 0x002b75ac
// SYMBOL: _ZN4Json6Reader10readStringEv
// DEMANGLED: Json::Reader::readString()  (78 B)

// ADDRESS: FIRMWAREEXE 0x002b75fc
// SYMBOL: _ZN4Json6Reader10readObjectERNS0_5TokenE
// DEMANGLED: Json::Reader::readObject(Json::Reader::Token&)  (1044 B)

// ADDRESS: FIRMWAREEXE 0x002b7a10
// SYMBOL: _ZN4Json6Reader9readArrayERNS0_5TokenE
// DEMANGLED: Json::Reader::readArray(Json::Reader::Token&)  (444 B)

// ADDRESS: FIRMWAREEXE 0x002b7bcc
// SYMBOL: _ZN4Json6Reader12decodeNumberERNS0_5TokenE
// DEMANGLED: Json::Reader::decodeNumber(Json::Reader::Token&)  (158 B)

// ADDRESS: FIRMWAREEXE 0x002b7c6c
// SYMBOL: _ZN4Json6Reader12decodeNumberERNS0_5TokenERNS_5ValueE
// DEMANGLED: Json::Reader::decodeNumber(Json::Reader::Token&, Json::Value&)  (646 B)

// ADDRESS: FIRMWAREEXE 0x002b7ef4
// SYMBOL: _ZN4Json6Reader12decodeDoubleERNS0_5TokenE
// DEMANGLED: Json::Reader::decodeDouble(Json::Reader::Token&)  (158 B)

// ADDRESS: FIRMWAREEXE 0x002b7f94
// SYMBOL: _ZN4Json6Reader12decodeDoubleERNS0_5TokenERNS_5ValueE
// DEMANGLED: Json::Reader::decodeDouble(Json::Reader::Token&, Json::Value&)  (464 B)

// ADDRESS: FIRMWAREEXE 0x002b8164
// SYMBOL: _ZN4Json6Reader12decodeStringERNS0_5TokenE
// DEMANGLED: Json::Reader::decodeString(Json::Reader::Token&)  (194 B)

// ADDRESS: FIRMWAREEXE 0x002b8228
// SYMBOL: _ZN4Json6Reader12decodeStringERNS0_5TokenERSs
// DEMANGLED: Json::Reader::decodeString(Json::Reader::Token&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (862 B)

// ADDRESS: FIRMWAREEXE 0x002b8588
// SYMBOL: _ZN4Json6Reader22decodeUnicodeCodePointERNS0_5TokenERPKcS4_Rj
// DEMANGLED: Json::Reader::decodeUnicodeCodePoint(Json::Reader::Token&, char const*&, char const*, unsigned int&)  (394 B)

// ADDRESS: FIRMWAREEXE 0x002b8714
// SYMBOL: _ZN4Json6Reader27decodeUnicodeEscapeSequenceERNS0_5TokenERPKcS4_Rj
// DEMANGLED: Json::Reader::decodeUnicodeEscapeSequence(Json::Reader::Token&, char const*&, char const*, unsigned int&)  (360 B)

// ADDRESS: FIRMWAREEXE 0x002b887c
// SYMBOL: _ZN4Json6Reader8addErrorERKSsRNS0_5TokenEPKc
// DEMANGLED: Json::Reader::addError(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Json::Reader::Token&, char const*)  (108 B)

// ADDRESS: FIRMWAREEXE 0x002b88e8
// SYMBOL: _ZN4Json6Reader16recoverFromErrorENS0_9TokenTypeE
// DEMANGLED: Json::Reader::recoverFromError(Json::Reader::TokenType)  (96 B)

// ADDRESS: FIRMWAREEXE 0x002b8a54
// SYMBOL: _ZNK4Json6Reader24getLocationLineAndColumnEPKc
// DEMANGLED: Json::Reader::getLocationLineAndColumn(char const*) const  (114 B)

// ADDRESS: FIRMWAREEXE 0x002b8ae4
// SYMBOL: _ZNK4Json6Reader25getFormattedErrorMessagesEv
// DEMANGLED: Json::Reader::getFormattedErrorMessages() const  (500 B)

// ADDRESS: FIRMWAREEXE 0x002b8cd8
// SYMBOL: _ZNK4Json6Reader19getStructuredErrorsEv
// DEMANGLED: Json::Reader::getStructuredErrors() const  (204 B)

// ADDRESS: FIRMWAREEXE 0x002b8da4
// SYMBOL: _ZN4Json6Reader9pushErrorERKNS_5ValueERKSs
// DEMANGLED: Json::Reader::pushError(Json::Value const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (200 B)

// ADDRESS: FIRMWAREEXE 0x002b8e6c
// SYMBOL: _ZN4Json6Reader9pushErrorERKNS_5ValueERKSsS3_
// DEMANGLED: Json::Reader::pushError(Json::Value const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Json::Value const&)  (228 B)

// ADDRESS: FIRMWAREEXE 0x002b8f6c
// SYMBOL: _ZN4Json11OurFeatures3allEv
// DEMANGLED: Json::OurFeatures::all()  (38 B)

// ADDRESS: FIRMWAREEXE 0x002b8fd0
// SYMBOL: _ZN4Json9OurReaderC1ERKNS_11OurFeaturesE
// DEMANGLED: Json::OurReader::OurReader(Json::OurFeatures const&)  (186 B)

// ADDRESS: FIRMWAREEXE 0x002b908c
// SYMBOL: _ZN4Json9OurReader5parseEPKcS2_RNS_5ValueEb
// DEMANGLED: Json::OurReader::parse(char const*, char const*, Json::Value&, bool)  (536 B)

// ADDRESS: FIRMWAREEXE 0x002b92a4
// SYMBOL: _ZN4Json9OurReader9readValueEv
// DEMANGLED: Json::OurReader::readValue()  (1386 B)

// ADDRESS: FIRMWAREEXE 0x002b9810
// SYMBOL: _ZN4Json9OurReader17skipCommentTokensERNS0_5TokenE
// DEMANGLED: Json::OurReader::skipCommentTokens(Json::OurReader::Token&)  (52 B)

// ADDRESS: FIRMWAREEXE 0x002b9844
// SYMBOL: _ZN4Json9OurReader9readTokenERNS0_5TokenE
// DEMANGLED: Json::OurReader::readToken(Json::OurReader::Token&)  (976 B)

// ADDRESS: FIRMWAREEXE 0x002b9ccc
// SYMBOL: _ZN4Json9OurReader11readCommentEv
// DEMANGLED: Json::OurReader::readComment()  (204 B)

// ADDRESS: FIRMWAREEXE 0x002b9d98
// SYMBOL: _ZN4Json9OurReader12normalizeEOLEPKcS2_
// DEMANGLED: Json::OurReader::normalizeEOL(char const*, char const*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x002b9e14
// SYMBOL: _ZN4Json9OurReader10addCommentEPKcS2_NS_16CommentPlacementE
// DEMANGLED: Json::OurReader::addComment(char const*, char const*, Json::CommentPlacement)  (182 B)

// ADDRESS: FIRMWAREEXE 0x002b9ecc
// SYMBOL: _ZN4Json9OurReader17readCStyleCommentEv
// DEMANGLED: Json::OurReader::readCStyleComment()  (78 B)

// ADDRESS: FIRMWAREEXE 0x002b9f1c
// SYMBOL: _ZN4Json9OurReader19readCppStyleCommentEv
// DEMANGLED: Json::OurReader::readCppStyleComment()  (86 B)

// ADDRESS: FIRMWAREEXE 0x002b9f74
// SYMBOL: _ZN4Json9OurReader10readNumberEb
// DEMANGLED: Json::OurReader::readNumber(bool)  (338 B)

// ADDRESS: FIRMWAREEXE 0x002ba0c8
// SYMBOL: _ZN4Json9OurReader10readStringEv
// DEMANGLED: Json::OurReader::readString()  (78 B)

// ADDRESS: FIRMWAREEXE 0x002ba118
// SYMBOL: _ZN4Json9OurReader21readStringSingleQuoteEv
// DEMANGLED: Json::OurReader::readStringSingleQuote()  (78 B)

// ADDRESS: FIRMWAREEXE 0x002ba168
// SYMBOL: _ZN4Json9OurReader10readObjectERNS0_5TokenE
// DEMANGLED: Json::OurReader::readObject(Json::OurReader::Token&)  (1254 B)

// ADDRESS: FIRMWAREEXE 0x002ba650
// SYMBOL: _ZN4Json9OurReader9readArrayERNS0_5TokenE
// DEMANGLED: Json::OurReader::readArray(Json::OurReader::Token&)  (444 B)

// ADDRESS: FIRMWAREEXE 0x002ba80c
// SYMBOL: _ZN4Json9OurReader12decodeNumberERNS0_5TokenE
// DEMANGLED: Json::OurReader::decodeNumber(Json::OurReader::Token&)  (158 B)

// ADDRESS: FIRMWAREEXE 0x002ba8ac
// SYMBOL: _ZN4Json9OurReader12decodeNumberERNS0_5TokenERNS_5ValueE
// DEMANGLED: Json::OurReader::decodeNumber(Json::OurReader::Token&, Json::Value&)  (552 B)

// ADDRESS: FIRMWAREEXE 0x002baad4
// SYMBOL: _ZN4Json9OurReader12decodeDoubleERNS0_5TokenE
// DEMANGLED: Json::OurReader::decodeDouble(Json::OurReader::Token&)  (158 B)

// ADDRESS: FIRMWAREEXE 0x002bab74
// SYMBOL: _ZN4Json9OurReader12decodeDoubleERNS0_5TokenERNS_5ValueE
// DEMANGLED: Json::OurReader::decodeDouble(Json::OurReader::Token&, Json::Value&)  (616 B)

// ADDRESS: FIRMWAREEXE 0x002baddc
// SYMBOL: _ZN4Json9OurReader12decodeStringERNS0_5TokenE
// DEMANGLED: Json::OurReader::decodeString(Json::OurReader::Token&)  (194 B)

// ADDRESS: FIRMWAREEXE 0x002baea0
// SYMBOL: _ZN4Json9OurReader12decodeStringERNS0_5TokenERSs
// DEMANGLED: Json::OurReader::decodeString(Json::OurReader::Token&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (862 B)

// ADDRESS: FIRMWAREEXE 0x002bb200
// SYMBOL: _ZN4Json9OurReader22decodeUnicodeCodePointERNS0_5TokenERPKcS4_Rj
// DEMANGLED: Json::OurReader::decodeUnicodeCodePoint(Json::OurReader::Token&, char const*&, char const*, unsigned int&)  (394 B)

// ADDRESS: FIRMWAREEXE 0x002bb38c
// SYMBOL: _ZN4Json9OurReader27decodeUnicodeEscapeSequenceERNS0_5TokenERPKcS4_Rj
// DEMANGLED: Json::OurReader::decodeUnicodeEscapeSequence(Json::OurReader::Token&, char const*&, char const*, unsigned int&)  (360 B)

// ADDRESS: FIRMWAREEXE 0x002bb4f4
// SYMBOL: _ZN4Json9OurReader8addErrorERKSsRNS0_5TokenEPKc
// DEMANGLED: Json::OurReader::addError(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Json::OurReader::Token&, char const*)  (108 B)

// ADDRESS: FIRMWAREEXE 0x002bb560
// SYMBOL: _ZN4Json9OurReader16recoverFromErrorENS0_9TokenTypeE
// DEMANGLED: Json::OurReader::recoverFromError(Json::OurReader::TokenType)  (96 B)

// ADDRESS: FIRMWAREEXE 0x002bb6cc
// SYMBOL: _ZNK4Json9OurReader24getLocationLineAndColumnEPKc
// DEMANGLED: Json::OurReader::getLocationLineAndColumn(char const*) const  (114 B)

// ADDRESS: FIRMWAREEXE 0x002bb740
// SYMBOL: _ZNK4Json9OurReader25getFormattedErrorMessagesEv
// DEMANGLED: Json::OurReader::getFormattedErrorMessages() const  (500 B)

// ADDRESS: FIRMWAREEXE 0x002bb934
// SYMBOL: _ZNK4Json9OurReader19getStructuredErrorsEv
// DEMANGLED: Json::OurReader::getStructuredErrors() const  (204 B)

// ADDRESS: FIRMWAREEXE 0x002bba00
// SYMBOL: _ZN4Json9OurReader9pushErrorERKNS_5ValueERKSs
// DEMANGLED: Json::OurReader::pushError(Json::Value const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (200 B)

// ADDRESS: FIRMWAREEXE 0x002bbac8
// SYMBOL: _ZN4Json9OurReader9pushErrorERKNS_5ValueERKSsS3_
// DEMANGLED: Json::OurReader::pushError(Json::Value const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, Json::Value const&)  (228 B)

// ADDRESS: FIRMWAREEXE 0x002bbbc8
// SYMBOL: _ZN4Json17CharReaderBuilderC1Ev
// DEMANGLED: Json::CharReaderBuilder::CharReaderBuilder()  (84 B)

// ADDRESS: FIRMWAREEXE 0x002bbc1c
// SYMBOL: _ZN4Json17CharReaderBuilderD2Ev
// DEMANGLED: Json::CharReaderBuilder::~CharReaderBuilder()  (60 B)

// ADDRESS: FIRMWAREEXE 0x002bbc58
// SYMBOL: _ZN4Json17CharReaderBuilderD0Ev
// DEMANGLED: Json::CharReaderBuilder::~CharReaderBuilder()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bbc78
// SYMBOL: _ZNK4Json17CharReaderBuilder13newCharReaderEv
// DEMANGLED: Json::CharReaderBuilder::newCharReader() const  (364 B)

// ADDRESS: FIRMWAREEXE 0x002bbde4
// SYMBOL: _ZN4JsonL18getValidReaderKeysEPSt3setISsSt4lessISsESaISsEE
// DEMANGLED: Json::getValidReaderKeys(std::set<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >*)  (962 B)

// ADDRESS: FIRMWAREEXE 0x002bc1a8
// SYMBOL: _ZNK4Json17CharReaderBuilder8validateEPNS_5ValueE
// DEMANGLED: Json::CharReaderBuilder::validate(Json::Value*) const  (296 B)

// ADDRESS: FIRMWAREEXE 0x002bc2f0
// SYMBOL: _ZN4Json17CharReaderBuilder10strictModeEPNS_5ValueE
// DEMANGLED: Json::CharReaderBuilder::strictMode(Json::Value*)  (594 B)

// ADDRESS: FIRMWAREEXE 0x002bc544
// SYMBOL: _ZN4Json17CharReaderBuilder11setDefaultsEPNS_5ValueE
// DEMANGLED: Json::CharReaderBuilder::setDefaults(Json::Value*)  (658 B)

// ADDRESS: FIRMWAREEXE 0x002bc7d8
// SYMBOL: _ZN4Json15parseFromStreamERKNS_10CharReader7FactoryERSiPNS_5ValueEPSs
// DEMANGLED: Json::parseFromStream(Json::CharReader::Factory const&, std::basic_istream<char, std::char_traits<char> >&, Json::Value*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (254 B)

// ADDRESS: FIRMWAREEXE 0x002bc8d8
// SYMBOL: _ZN4JsonrsERSiRNS_5ValueE
// DEMANGLED: Json::operator>>(std::basic_istream<char, std::char_traits<char> >&, Json::Value&)  (136 B)

// ADDRESS: FIRMWAREEXE 0x002bc9c0
// SYMBOL: _ZNSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEED1Ev
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::~stack()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bcb24
// SYMBOL: _ZN4Json9OurReaderD1Ev
// DEMANGLED: Json::OurReader::~OurReader()  (56 B)

// ADDRESS: FIRMWAREEXE 0x002bcb5c
// SYMBOL: _ZN4Json13OurCharReaderC2EbRKNS_11OurFeaturesE
// DEMANGLED: Json::OurCharReader::OurCharReader(bool, Json::OurFeatures const&)  (76 B)

// ADDRESS: FIRMWAREEXE 0x002bcba8
// SYMBOL: _ZN4Json13OurCharReader5parseEPKcS2_PNS_5ValueEPSs
// DEMANGLED: Json::OurCharReader::parse(char const*, char const*, Json::Value*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (112 B)

// ADDRESS: FIRMWAREEXE 0x002bcc80
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EEC2Ev
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::deque()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bcc9c
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EED1Ev
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::~deque()  (74 B)

// ADDRESS: FIRMWAREEXE 0x002bcce8
// SYMBOL: _ZSt4moveIRSt5dequeIPN4Json5ValueESaIS3_EEEONSt16remove_referenceIT_E4typeEOS8_
// DEMANGLED: std::remove_reference<std::deque<Json::Value*, std::allocator<Json::Value*> >&>::type&& std::move<std::deque<Json::Value*, std::allocator<Json::Value*> >&>(std::deque<Json::Value*, std::allocator<Json::Value*> >&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bccfc
// SYMBOL: _ZNSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEEC1EOS5_
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::stack(std::deque<Json::Value*, std::allocator<Json::Value*> >&&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bcd24
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EEC2Ev
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::deque()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bcd40
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EED2Ev
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::~deque()  (74 B)

// ADDRESS: FIRMWAREEXE 0x002bcdc0
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE5clearEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::clear()  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bcde8
// SYMBOL: _ZNKSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEE5emptyEv
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::empty() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bce04
// SYMBOL: _ZNSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEE3popEv
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::pop()  (22 B)

// ADDRESS: FIRMWAREEXE 0x002bce1c
// SYMBOL: _ZSt4moveIRPN4Json5ValueEEONSt16remove_referenceIT_E4typeEOS5_
// DEMANGLED: std::remove_reference<Json::Value*&>::type&& std::move<Json::Value*&>(Json::Value*&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bce30
// SYMBOL: _ZNSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEE4pushEOS2_
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::push(Json::Value*&&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002bce54
// SYMBOL: _ZNKSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEE4sizeEv
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::size() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bcea0
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE9push_backERKS2_
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::push_back(Json::Reader::ErrorInfo const&)  (66 B)

// ADDRESS: FIRMWAREEXE 0x002bcee4
// SYMBOL: _ZNKSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE4sizeEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::size() const  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bcf08
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE6resizeEj
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::resize(unsigned int)  (86 B)

// ADDRESS: FIRMWAREEXE 0x002bcf60
// SYMBOL: _ZNSt5stackIPN4Json5ValueESt5dequeIS2_SaIS2_EEE3topEv
// DEMANGLED: std::stack<Json::Value*, std::deque<Json::Value*, std::allocator<Json::Value*> > >::top()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bcf7c
// SYMBOL: _ZNKSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE5beginEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::begin() const  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bcf9c
// SYMBOL: _ZNKSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE3endEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::end() const  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bcfbc
// SYMBOL: _ZStneIN4Json6Reader9ErrorInfoERKS2_PS3_EbRKSt15_Deque_iteratorIT_T0_T1_ESC_
// DEMANGLED: bool std::operator!=<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*> const&, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002bcfe0
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERKS2_PS3_EppEv
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>::operator++()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002bd020
// SYMBOL: _ZNKSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERKS2_PS3_EdeEv
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002bd038
// SYMBOL: _ZNSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EEC1Ev
// DEMANGLED: std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::vector()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bd054
// SYMBOL: _ZNSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EED2Ev
// DEMANGLED: std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::~vector()  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bd08c
// SYMBOL: _ZNSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EE9push_backERKS2_
// DEMANGLED: std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::push_back(Json::Reader::StructuredError const&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002bd0cc
// SYMBOL: _ZNKSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE5emptyEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::empty() const  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bd0f0
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EEC1Ev
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::deque()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bd10c
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EED1Ev
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::~deque()  (74 B)

// ADDRESS: FIRMWAREEXE 0x002bd158
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE5clearEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::clear()  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bd180
// SYMBOL: _ZN4Json21fixNumericLocaleInputIPcEEvT_S2_
// DEMANGLED: void Json::fixNumericLocaleInput<char*>(char*, char*)  (68 B)

// ADDRESS: FIRMWAREEXE 0x002bd1c4
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE9push_backERKS2_
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::push_back(Json::OurReader::ErrorInfo const&)  (66 B)

// ADDRESS: FIRMWAREEXE 0x002bd208
// SYMBOL: _ZNKSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE4sizeEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::size() const  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bd22c
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE6resizeEj
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::resize(unsigned int)  (86 B)

// ADDRESS: FIRMWAREEXE 0x002bd284
// SYMBOL: _ZNKSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE5beginEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::begin() const  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bd2a4
// SYMBOL: _ZNKSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE3endEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::end() const  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bd2c4
// SYMBOL: _ZStneIN4Json9OurReader9ErrorInfoERKS2_PS3_EbRKSt15_Deque_iteratorIT_T0_T1_ESC_
// DEMANGLED: bool std::operator!=<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*> const&, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002bd2e8
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERKS2_PS3_EppEv
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>::operator++()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002bd328
// SYMBOL: _ZNKSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERKS2_PS3_EdeEv
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002bd340
// SYMBOL: _ZNSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EEC1Ev
// DEMANGLED: std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::vector()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bd35c
// SYMBOL: _ZNSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EED1Ev
// DEMANGLED: std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::~vector()  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bd394
// SYMBOL: _ZNSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EE9push_backERKS2_
// DEMANGLED: std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::push_back(Json::OurReader::StructuredError const&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002bd3d4
// SYMBOL: _ZNKSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE5emptyEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::empty() const  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bd590
// SYMBOL: _ZSt7forwardIRPN4Json10CharReaderEEOT_RNSt16remove_referenceIS4_E4typeE
// DEMANGLED: Json::CharReader*& std::forward<Json::CharReader*&>(std::remove_reference<Json::CharReader*&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bd5a4
// SYMBOL: _ZSt7forwardISt14default_deleteIN4Json10CharReaderEEEOT_RNSt16remove_referenceIS4_E4typeE
// DEMANGLED: std::default_delete<Json::CharReader>&& std::forward<std::default_delete<Json::CharReader> >(std::remove_reference<std::default_delete<Json::CharReader> >::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bd5cc
// SYMBOL: _ZNSt10_Head_baseILj1ESt14default_deleteIN4Json10CharReaderEELb1EEC1IS3_EEOT_
// DEMANGLED: std::_Head_base<1u, std::default_delete<Json::CharReader>, true>::_Head_base<std::default_delete<Json::CharReader> >(std::default_delete<Json::CharReader>&&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bd5e8
// SYMBOL: _ZNSt11_Tuple_implILj1EJSt14default_deleteIN4Json10CharReaderEEEEC1IS3_JEvEEOT_DpOT0_
// DEMANGLED: std::_Tuple_impl<1u, std::default_delete<Json::CharReader> >::_Tuple_impl<std::default_delete<Json::CharReader>, , void>(std::default_delete<Json::CharReader>&&)  (42 B)

// ADDRESS: FIRMWAREEXE 0x002bd614
// SYMBOL: _ZNSt10_Head_baseILj0EPN4Json10CharReaderELb0EEC2IRS2_EEOT_
// DEMANGLED: std::_Head_base<0u, Json::CharReader*, false>::_Head_base<Json::CharReader*&>(Json::CharReader*&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002bd638
// SYMBOL: _ZNSt11_Tuple_implILj0EJPN4Json10CharReaderESt14default_deleteIS1_EEEC2IRS2_JS4_EvEEOT_DpOT0_
// DEMANGLED: std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> >::_Tuple_impl<Json::CharReader*&, std::default_delete<Json::CharReader>, void>(Json::CharReader*&, std::default_delete<Json::CharReader>&&)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002bd670
// SYMBOL: _ZNSt5tupleIJPN4Json10CharReaderESt14default_deleteIS1_EEEC1IRS2_S4_vEEOT_OT0_
// DEMANGLED: std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> >::tuple<Json::CharReader*&, std::default_delete<Json::CharReader>, void>(Json::CharReader*&, std::default_delete<Json::CharReader>&&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x002bd6a4
// SYMBOL: _ZNSt10unique_ptrIN4Json10CharReaderESt14default_deleteIS1_EEC2EPS1_
// DEMANGLED: std::unique_ptr<Json::CharReader, std::default_delete<Json::CharReader> >::unique_ptr(Json::CharReader*)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002bd6c8
// SYMBOL: _ZNSt10_Head_baseILj0EPN4Json10CharReaderELb0EE7_M_headERS3_
// DEMANGLED: std::_Head_base<0u, Json::CharReader*, false>::_M_head(std::_Head_base<0u, Json::CharReader*, false>&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bd6dc
// SYMBOL: _ZNSt11_Tuple_implILj0EJPN4Json10CharReaderESt14default_deleteIS1_EEE7_M_headERS5_
// DEMANGLED: std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> >::_M_head(std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> >&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bd6f8
// SYMBOL: _ZSt12__get_helperILj0EPN4Json10CharReaderEISt14default_deleteIS1_EEENSt9__add_refIT0_E4typeERSt11_Tuple_implIXT_EIS6_DpT1_EE
// DEMANGLED: std::__add_ref<Json::CharReader*>::type std::__get_helper<0u, Json::CharReader*, std::default_delete<Json::CharReader> >(std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> >&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bd710
// SYMBOL: _ZSt3getILj0EJPN4Json10CharReaderESt14default_deleteIS1_EEENSt9__add_refINSt13tuple_elementIXT_ESt5tupleIJDpT0_EEE4typeEE4typeERSA_
// DEMANGLED: std::__add_ref<std::tuple_element<0u, std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> > >::type>::type std::get<0u, Json::CharReader*, std::default_delete<Json::CharReader> >(std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> >&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bd72c
// SYMBOL: _ZNSt10unique_ptrIN4Json10CharReaderESt14default_deleteIS1_EED1Ev
// DEMANGLED: std::unique_ptr<Json::CharReader, std::default_delete<Json::CharReader> >::~unique_ptr()  (62 B)

// ADDRESS: FIRMWAREEXE 0x002bd76c
// SYMBOL: _ZNKSt10unique_ptrIN4Json10CharReaderESt14default_deleteIS1_EEptEv
// DEMANGLED: std::unique_ptr<Json::CharReader, std::default_delete<Json::CharReader> >::operator->() const  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bd784
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE11_Deque_implD1Ev
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_Deque_impl::~_Deque_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bd79c
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EEC2Ev
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_Deque_base()  (48 B)

// ADDRESS: FIRMWAREEXE 0x002bd7cc
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EED2Ev
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::~_Deque_base()  (68 B)

// ADDRESS: FIRMWAREEXE 0x002bd810
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE5beginEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::begin()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bd830
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE3endEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::end()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bd850
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bd864
// SYMBOL: _ZNSt15_Deque_iteratorIPN4Json5ValueERS2_PS2_EC2ERKS5_
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::_Deque_iterator(std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bd89c
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE15_M_destroy_dataESt15_Deque_iteratorIS2_RS2_PS2_ES8_RKS3_
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::_M_destroy_data(std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>, std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>, std::allocator<Json::Value*> const&)  (22 B)

// ADDRESS: FIRMWAREEXE 0x002bd8b4
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EEC2EOS4_
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::deque(std::deque<Json::Value*, std::allocator<Json::Value*> >&&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bd8dc
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE11_Deque_implD1Ev
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_Deque_impl::~_Deque_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bd8f4
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EEC2Ev
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_Deque_base()  (48 B)

// ADDRESS: FIRMWAREEXE 0x002bd924
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE5beginEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::begin()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bd944
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE3endEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::end()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002bd964
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bd978
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_EC2ERKS5_
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::_Deque_iterator(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bd9b0
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE15_M_destroy_dataESt15_Deque_iteratorIS2_RS2_PS2_ES8_RKS3_
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::allocator<Json::Reader::ErrorInfo> const&)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002bd9ec
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE15_M_erase_at_endESt15_Deque_iteratorIS2_RS2_PS2_E
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_erase_at_end(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>)  (100 B)

// ADDRESS: FIRMWAREEXE 0x002bda50
// SYMBOL: _ZNKSt5dequeIPN4Json5ValueESaIS2_EE5emptyEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::empty() const  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bda74
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE8pop_backEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::pop_back()  (58 B)

// ADDRESS: FIRMWAREEXE 0x002bdab0
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE9push_backEOS2_
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::push_back(Json::Value*&&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x002bdad0
// SYMBOL: _ZNKSt5dequeIPN4Json5ValueESaIS2_EE4sizeEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::size() const  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bdaf4
// SYMBOL: _ZSt7forwardIRKN4Json6Reader9ErrorInfoEEOT_RNSt16remove_referenceIS5_E4typeE
// DEMANGLED: Json::Reader::ErrorInfo const& std::forward<Json::Reader::ErrorInfo const&>(std::remove_reference<Json::Reader::ErrorInfo const&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bdb08
// SYMBOL: _ZN4Json6Reader9ErrorInfoC2ERKS1_
// DEMANGLED: Json::Reader::ErrorInfo::ErrorInfo(Json::Reader::ErrorInfo const&)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002bdb40
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEE9constructIS3_IRKS3_EEEvPT_DpOT0_
// DEMANGLED: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEE9constructIS3_IRKS3_EEEvPT_DpOT0_  (66 B)

// ADDRESS: FIRMWAREEXE 0x002bdb84
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE16_M_push_back_auxIIRKS2_EEEvDpOT_
// DEMANGLED: void std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_push_back_aux<Json::Reader::ErrorInfo const&>(Json::Reader::ErrorInfo const&)  (134 B)

// ADDRESS: FIRMWAREEXE 0x002bdc0c
// SYMBOL: _ZStmiIN4Json6Reader9ErrorInfoERS2_PS2_ENSt15_Deque_iteratorIT_T0_T1_E15difference_typeERKS9_SC_
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::difference_type std::operator-<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&)  (102 B)

// ADDRESS: FIRMWAREEXE 0x002bdc74
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE17_M_default_appendEj
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_default_append(unsigned int)  (150 B)

// ADDRESS: FIRMWAREEXE 0x002bdd0c
// SYMBOL: _ZNKSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_EplEi
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::operator+(int) const  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bdd44
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE4backEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::back()  (50 B)

// ADDRESS: FIRMWAREEXE 0x002bdd78
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERKS2_PS3_EC1ERKS_IS2_RS2_PS2_E
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>::_Deque_iterator(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bddb0
// SYMBOL: _ZSteqIN4Json6Reader9ErrorInfoERKS2_PS3_EbRKSt15_Deque_iteratorIT_T0_T1_ESC_
// DEMANGLED: bool std::operator==<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*> const&, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*> const&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bddd8
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERKS2_PS3_E11_M_set_nodeEPPS2_
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>::_M_set_node(Json::Reader::ErrorInfo**)  (52 B)

// ADDRESS: FIRMWAREEXE 0x002bde0c
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EE12_Vector_implD2Ev
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_Vector_impl::~_Vector_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bde24
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EEC2Ev
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_Vector_base()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bde40
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EED2Ev
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::~_Vector_base()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002bde80
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bde94
// SYMBOL: _ZSt8_DestroyIPN4Json6Reader15StructuredErrorES2_EvT_S4_RSaIT0_E
// DEMANGLED: void std::_Destroy<Json::Reader::StructuredError*, Json::Reader::StructuredError>(Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError>&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002bdeb0
// SYMBOL: _ZSt7forwardIRKN4Json6Reader15StructuredErrorEEOT_RNSt16remove_referenceIS5_E4typeE
// DEMANGLED: Json::Reader::StructuredError const& std::forward<Json::Reader::StructuredError const&>(std::remove_reference<Json::Reader::StructuredError const&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bdec4
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json6Reader15StructuredErrorEEE9constructIS2_IRKS2_EEEvRS3_PT_DpOT0_
// DEMANGLED: _ZNSt16allocator_traitsISaIN4Json6Reader15StructuredErrorEEE9constructIS2_IRKS2_EEEvRS3_PT_DpOT0_  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bdee8
// SYMBOL: _ZNSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EE19_M_emplace_back_auxIJRKS2_EEEvDpOT_
// DEMANGLED: void std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_M_emplace_back_aux<Json::Reader::StructuredError const&>(Json::Reader::StructuredError const&)  (318 B)

// ADDRESS: FIRMWAREEXE 0x002be028
// SYMBOL: _ZSteqIN4Json6Reader9ErrorInfoERS2_PS2_EbRKSt15_Deque_iteratorIT_T0_T1_ESB_
// DEMANGLED: bool std::operator==<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002be050
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE11_Deque_implD1Ev
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_Deque_impl::~_Deque_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002be068
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EEC1Ev
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_Deque_base()  (48 B)

// ADDRESS: FIRMWAREEXE 0x002be098
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EED2Ev
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::~_Deque_base()  (68 B)

// ADDRESS: FIRMWAREEXE 0x002be0dc
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE5beginEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::begin()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002be0fc
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE3endEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::end()  (30 B)

// ADDRESS: FIRMWAREEXE 0x002be11c
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002be130
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_EC1ERKS5_
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::_Deque_iterator(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002be168
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE15_M_destroy_dataESt15_Deque_iteratorIS2_RS2_PS2_ES8_RKS3_
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_destroy_data(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::allocator<Json::OurReader::ErrorInfo> const&)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002be1a4
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE15_M_erase_at_endESt15_Deque_iteratorIS2_RS2_PS2_E
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_erase_at_end(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>)  (100 B)

// ADDRESS: FIRMWAREEXE 0x002be208
// SYMBOL: _ZSt7forwardIRKN4Json9OurReader9ErrorInfoEEOT_RNSt16remove_referenceIS5_E4typeE
// DEMANGLED: Json::OurReader::ErrorInfo const& std::forward<Json::OurReader::ErrorInfo const&>(std::remove_reference<Json::OurReader::ErrorInfo const&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002be21c
// SYMBOL: _ZN4Json9OurReader9ErrorInfoC1ERKS1_
// DEMANGLED: Json::OurReader::ErrorInfo::ErrorInfo(Json::OurReader::ErrorInfo const&)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002be254
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader9ErrorInfoEE9constructIS3_JRKS3_EEEvPT_DpOT0_
// DEMANGLED: void __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo>::construct<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&>(Json::OurReader::ErrorInfo*, Json::OurReader::ErrorInfo const&)  (66 B)

// ADDRESS: FIRMWAREEXE 0x002be298
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE16_M_push_back_auxIIRKS2_EEEvDpOT_
// DEMANGLED: void std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_push_back_aux<Json::OurReader::ErrorInfo const&>(Json::OurReader::ErrorInfo const&)  (134 B)

// ADDRESS: FIRMWAREEXE 0x002be320
// SYMBOL: _ZStmiIN4Json9OurReader9ErrorInfoERS2_PS2_ENSt15_Deque_iteratorIT_T0_T1_E15difference_typeERKS9_SC_
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::difference_type std::operator-<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&)  (102 B)

// ADDRESS: FIRMWAREEXE 0x002be388
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE17_M_default_appendEj
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_default_append(unsigned int)  (150 B)

// ADDRESS: FIRMWAREEXE 0x002be420
// SYMBOL: _ZNKSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_EplEi
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::operator+(int) const  (54 B)

// ADDRESS: FIRMWAREEXE 0x002be458
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERKS2_PS3_EC1ERKS_IS2_RS2_PS2_E
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>::_Deque_iterator(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002be490
// SYMBOL: _ZSteqIN4Json9OurReader9ErrorInfoERKS2_PS3_EbRKSt15_Deque_iteratorIT_T0_T1_ESC_
// DEMANGLED: bool std::operator==<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*> const&, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*> const&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002be4b8
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERKS2_PS3_E11_M_set_nodeEPPS2_
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>::_M_set_node(Json::OurReader::ErrorInfo**)  (52 B)

// ADDRESS: FIRMWAREEXE 0x002be4ec
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EE12_Vector_implD2Ev
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_Vector_impl::~_Vector_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002be504
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EEC2Ev
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_Vector_base()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002be520
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EED1Ev
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::~_Vector_base()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002be560
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002be574
// SYMBOL: _ZSt8_DestroyIPN4Json9OurReader15StructuredErrorES2_EvT_S4_RSaIT0_E
// DEMANGLED: void std::_Destroy<Json::OurReader::StructuredError*, Json::OurReader::StructuredError>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError>&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002be590
// SYMBOL: _ZSt7forwardIRKN4Json9OurReader15StructuredErrorEEOT_RNSt16remove_referenceIS5_E4typeE
// DEMANGLED: Json::OurReader::StructuredError const& std::forward<Json::OurReader::StructuredError const&>(std::remove_reference<Json::OurReader::StructuredError const&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002be5a4
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json9OurReader15StructuredErrorEEE9constructIS2_IRKS2_EEEvRS3_PT_DpOT0_
// DEMANGLED: _ZNSt16allocator_traitsISaIN4Json9OurReader15StructuredErrorEEE9constructIS2_IRKS2_EEEvRS3_PT_DpOT0_  (36 B)

// ADDRESS: FIRMWAREEXE 0x002be5c8
// SYMBOL: _ZNSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EE19_M_emplace_back_auxIJRKS2_EEEvDpOT_
// DEMANGLED: void std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_M_emplace_back_aux<Json::OurReader::StructuredError const&>(Json::OurReader::StructuredError const&)  (318 B)

// ADDRESS: FIRMWAREEXE 0x002be708
// SYMBOL: _ZSteqIN4Json9OurReader9ErrorInfoERS2_PS2_EbRKSt15_Deque_iteratorIT_T0_T1_ESB_
// DEMANGLED: bool std::operator==<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002be8e8
// SYMBOL: _ZNSt10_Head_baseILj1ESt14default_deleteIN4Json10CharReaderEELb1EE7_M_headERS4_
// DEMANGLED: std::_Head_base<1u, std::default_delete<Json::CharReader>, true>::_M_head(std::_Head_base<1u, std::default_delete<Json::CharReader>, true>&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002be8fc
// SYMBOL: _ZNSt11_Tuple_implILj1EJSt14default_deleteIN4Json10CharReaderEEEE7_M_headERS4_
// DEMANGLED: std::_Tuple_impl<1u, std::default_delete<Json::CharReader> >::_M_head(std::_Tuple_impl<1u, std::default_delete<Json::CharReader> >&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002be914
// SYMBOL: _ZSt12__get_helperILj1ESt14default_deleteIN4Json10CharReaderEEJEENSt9__add_refIT0_E4typeERSt11_Tuple_implIXT_EJS5_DpT1_EE
// DEMANGLED: std::__add_ref<std::default_delete<Json::CharReader> >::type std::__get_helper<1u, std::default_delete<Json::CharReader>>(std::_Tuple_impl<1u, std::default_delete<Json::CharReader>>&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002be92c
// SYMBOL: _ZSt3getILj1EIPN4Json10CharReaderESt14default_deleteIS1_EEENSt9__add_refINSt13tuple_elementIXT_ESt5tupleIIDpT0_EEE4typeEE4typeERSA_
// DEMANGLED: std::__add_ref<std::tuple_element<1u, std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> > >::type>::type std::get<1u, Json::CharReader*, std::default_delete<Json::CharReader> >(std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> >&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002be944
// SYMBOL: _ZNSt10unique_ptrIN4Json10CharReaderESt14default_deleteIS1_EE11get_deleterEv
// DEMANGLED: std::unique_ptr<Json::CharReader, std::default_delete<Json::CharReader> >::get_deleter()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002be960
// SYMBOL: _ZNKSt14default_deleteIN4Json10CharReaderEEclEPS1_
// DEMANGLED: std::default_delete<Json::CharReader>::operator()(Json::CharReader*) const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002be984
// SYMBOL: _ZNSt10_Head_baseILj0EPN4Json10CharReaderELb0EE7_M_headERKS3_
// DEMANGLED: std::_Head_base<0u, Json::CharReader*, false>::_M_head(std::_Head_base<0u, Json::CharReader*, false> const&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002be998
// SYMBOL: _ZNSt11_Tuple_implILj0EIPN4Json10CharReaderESt14default_deleteIS1_EEE7_M_headERKS5_
// DEMANGLED: std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> >::_M_head(std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> > const&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002be9b4
// SYMBOL: _ZSt12__get_helperILj0EPN4Json10CharReaderEISt14default_deleteIS1_EEENSt11__add_c_refIT0_E4typeERKSt11_Tuple_implIXT_EIS6_DpT1_EE
// DEMANGLED: std::__add_c_ref<Json::CharReader*>::type std::__get_helper<0u, Json::CharReader*, std::default_delete<Json::CharReader> >(std::_Tuple_impl<0u, Json::CharReader*, std::default_delete<Json::CharReader> > const&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002be9cc
// SYMBOL: _ZSt3getILj0EJPN4Json10CharReaderESt14default_deleteIS1_EEENSt11__add_c_refINSt13tuple_elementIXT_ESt5tupleIJDpT0_EEE4typeEE4typeERKSA_
// DEMANGLED: std::__add_c_ref<std::tuple_element<0u, std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> > >::type>::type std::get<0u, Json::CharReader*, std::default_delete<Json::CharReader> >(std::tuple<Json::CharReader*, std::default_delete<Json::CharReader> > const&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002be9e8
// SYMBOL: _ZNKSt10unique_ptrIN4Json10CharReaderESt14default_deleteIS1_EE3getEv
// DEMANGLED: std::unique_ptr<Json::CharReader, std::default_delete<Json::CharReader> >::get() const  (28 B)

// ADDRESS: FIRMWAREEXE 0x002bea04
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE11_Deque_implC1Ev
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_Deque_impl::_Deque_impl()  (56 B)

// ADDRESS: FIRMWAREEXE 0x002bea3c
// SYMBOL: _ZNSaIPN4Json5ValueEED1Ev
// DEMANGLED: std::allocator<Json::Value*>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bea54
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE17_M_initialize_mapEj
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_initialize_map(unsigned int)  (250 B)

// ADDRESS: FIRMWAREEXE 0x002beb50
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE16_M_destroy_nodesEPPS2_S6_
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_destroy_nodes(Json::Value***, Json::Value***)  (50 B)

// ADDRESS: FIRMWAREEXE 0x002beb84
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE17_M_deallocate_mapEPPS2_j
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_deallocate_map(Json::Value***, unsigned int)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bebbc
// SYMBOL: _ZSt4moveIRSaIPN4Json5ValueEEEONSt16remove_referenceIT_E4typeEOS6_
// DEMANGLED: std::remove_reference<std::allocator<Json::Value*>&>::type&& std::move<std::allocator<Json::Value*>&>(std::allocator<Json::Value*>&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bebd0
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EEC2EOS4_
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_Deque_base(std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >&&)  (140 B)

// ADDRESS: FIRMWAREEXE 0x002bec5c
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE11_Deque_implC1Ev
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_Deque_impl::_Deque_impl()  (56 B)

// ADDRESS: FIRMWAREEXE 0x002bec94
// SYMBOL: _ZNSaIN4Json6Reader9ErrorInfoEED2Ev
// DEMANGLED: std::allocator<Json::Reader::ErrorInfo>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002becac
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE17_M_initialize_mapEj
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_initialize_map(unsigned int)  (254 B)

// ADDRESS: FIRMWAREEXE 0x002bedac
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE16_M_destroy_nodesEPPS2_S6_
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_nodes(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (50 B)

// ADDRESS: FIRMWAREEXE 0x002bede0
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE17_M_deallocate_mapEPPS2_j
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_deallocate_map(Json::Reader::ErrorInfo**, unsigned int)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bee18
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>)  (184 B)

// ADDRESS: FIRMWAREEXE 0x002beed0
// SYMBOL: _ZSteqIPN4Json5ValueERS2_PS2_EbRKSt15_Deque_iteratorIT_T0_T1_ESB_
// DEMANGLED: bool std::operator==<Json::Value*, Json::Value*&, Json::Value**>(std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**> const&, std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**> const&)  (38 B)

// ADDRESS: FIRMWAREEXE 0x002beef8
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEE7destroyIS3_EEvPT_
// DEMANGLED: void __gnu_cxx::new_allocator<Json::Value*>::destroy<Json::Value*>(Json::Value**)  (18 B)

// ADDRESS: FIRMWAREEXE 0x002bef0c
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE15_M_pop_back_auxEv
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::_M_pop_back_aux()  (72 B)

// ADDRESS: FIRMWAREEXE 0x002bef54
// SYMBOL: _ZSt7forwardIPN4Json5ValueEEOT_RNSt16remove_referenceIS3_E4typeE
// DEMANGLED: Json::Value*&& std::forward<Json::Value*>(std::remove_reference<Json::Value*>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bef68
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE12emplace_backIIS2_EEEvDpOT_
// DEMANGLED: void std::deque<Json::Value*, std::allocator<Json::Value*> >::emplace_back<Json::Value*>(Json::Value*&&)  (82 B)

// ADDRESS: FIRMWAREEXE 0x002befbc
// SYMBOL: _ZStmiIPN4Json5ValueERS2_PS2_ENSt15_Deque_iteratorIT_T0_T1_E15difference_typeERKS9_SC_
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::difference_type std::operator-<Json::Value*, Json::Value*&, Json::Value**>(std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**> const&, std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**> const&)  (78 B)

// ADDRESS: FIRMWAREEXE 0x002bf00c
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE22_M_reserve_map_at_backEj
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_reserve_map_at_back(unsigned int)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bf044
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE16_M_allocate_nodeEv
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_allocate_node()  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bf06c
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_E11_M_set_nodeEPS4_
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::_M_set_node(Json::Reader::ErrorInfo**)  (52 B)

// ADDRESS: FIRMWAREEXE 0x002bf0a0
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE18_M_deallocate_nodeEPS2_
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_deallocate_node(Json::Reader::ErrorInfo*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bf0c4
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_E14_S_buffer_sizeEv
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002bf0d4
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE27_M_reserve_elements_at_backEj
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_reserve_elements_at_back(unsigned int)  (88 B)

// ADDRESS: FIRMWAREEXE 0x002bf12c
// SYMBOL: _ZSt25__uninitialized_default_aISt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS3_PS3_ES3_EvT_S7_RSaIT0_E
// DEMANGLED: void std::__uninitialized_default_a<std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, Json::Reader::ErrorInfo>(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::allocator<Json::Reader::ErrorInfo>&)  (58 B)

// ADDRESS: FIRMWAREEXE 0x002bf168
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_EpLEi
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::operator+=(int)  (204 B)

// ADDRESS: FIRMWAREEXE 0x002bf234
// SYMBOL: _ZNSt15_Deque_iteratorIPN4Json5ValueERS2_PS2_EmmEv
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::operator--()  (62 B)

// ADDRESS: FIRMWAREEXE 0x002bf274
// SYMBOL: _ZNKSt15_Deque_iteratorIPN4Json5ValueERS2_PS2_EdeEv
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002bf28c
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERKS2_PS3_E14_S_buffer_sizeEv
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo const&, Json::Reader::ErrorInfo const*>::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002bf29c
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EE12_Vector_implC1Ev
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_Vector_impl::_Vector_impl()  (42 B)

// ADDRESS: FIRMWAREEXE 0x002bf2c8
// SYMBOL: _ZNSaIN4Json6Reader15StructuredErrorEED1Ev
// DEMANGLED: std::allocator<Json::Reader::StructuredError>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bf2e0
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EE13_M_deallocateEPS2_j
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_M_deallocate(Json::Reader::StructuredError*, unsigned int)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bf304
// SYMBOL: _ZSt8_DestroyIPN4Json6Reader15StructuredErrorEEvT_S4_
// DEMANGLED: void std::_Destroy<Json::Reader::StructuredError*>(Json::Reader::StructuredError*, Json::Reader::StructuredError*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bf31c
// SYMBOL: _ZN4Json6Reader15StructuredErrorC1ERKS1_
// DEMANGLED: Json::Reader::StructuredError::StructuredError(Json::Reader::StructuredError const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bf354
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEE9constructIS3_IRKS3_EEEvPT_DpOT0_
// DEMANGLED: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEE9constructIS3_IRKS3_EEEvPT_DpOT0_  (66 B)

// ADDRESS: FIRMWAREEXE 0x002bf398
// SYMBOL: _ZNKSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EE12_M_check_lenEjPKc
// DEMANGLED: std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_M_check_len(unsigned int, char const*) const  (142 B)

// ADDRESS: FIRMWAREEXE 0x002bf428
// SYMBOL: _ZNSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EE11_M_allocateEj
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_M_allocate(unsigned int)  (40 B)

// ADDRESS: FIRMWAREEXE 0x002bf450
// SYMBOL: _ZNKSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EE4sizeEv
// DEMANGLED: std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::size() const  (44 B)

// ADDRESS: FIRMWAREEXE 0x002bf47c
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPN4Json6Reader15StructuredErrorES3_SaIS2_EET0_T_S6_S5_RT1_
// DEMANGLED: Json::Reader::StructuredError* std::__uninitialized_move_if_noexcept_a<Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError> >(Json::Reader::StructuredError*, Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError>&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x002bf4b0
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json6Reader15StructuredErrorEEE7destroyIS2_EEvRS3_PT_
// DEMANGLED: void std::allocator_traits<std::allocator<Json::Reader::StructuredError> >::destroy<Json::Reader::StructuredError>(std::allocator<Json::Reader::StructuredError>&, Json::Reader::StructuredError*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bf4c8
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE11_Deque_implC2Ev
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_Deque_impl::_Deque_impl()  (56 B)

// ADDRESS: FIRMWAREEXE 0x002bf500
// SYMBOL: _ZNSaIN4Json9OurReader9ErrorInfoEED1Ev
// DEMANGLED: std::allocator<Json::OurReader::ErrorInfo>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bf518
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE17_M_initialize_mapEj
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_initialize_map(unsigned int)  (254 B)

// ADDRESS: FIRMWAREEXE 0x002bf618
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE16_M_destroy_nodesEPPS2_S6_
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_destroy_nodes(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (50 B)

// ADDRESS: FIRMWAREEXE 0x002bf64c
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE17_M_deallocate_mapEPPS2_j
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_deallocate_map(Json::OurReader::ErrorInfo**, unsigned int)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bf684
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>)  (184 B)

// ADDRESS: FIRMWAREEXE 0x002bf73c
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE22_M_reserve_map_at_backEj
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_reserve_map_at_back(unsigned int)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bf774
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE16_M_allocate_nodeEv
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_allocate_node()  (38 B)

// ADDRESS: FIRMWAREEXE 0x002bf79c
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_E11_M_set_nodeEPS4_
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::_M_set_node(Json::OurReader::ErrorInfo**)  (52 B)

// ADDRESS: FIRMWAREEXE 0x002bf7d0
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE18_M_deallocate_nodeEPS2_
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_deallocate_node(Json::OurReader::ErrorInfo*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bf7f4
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_E14_S_buffer_sizeEv
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002bf804
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE27_M_reserve_elements_at_backEj
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_reserve_elements_at_back(unsigned int)  (88 B)

// ADDRESS: FIRMWAREEXE 0x002bf85c
// SYMBOL: _ZSt25__uninitialized_default_aISt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS3_PS3_ES3_EvT_S7_RSaIT0_E
// DEMANGLED: void std::__uninitialized_default_a<std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, Json::OurReader::ErrorInfo>(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::allocator<Json::OurReader::ErrorInfo>&)  (58 B)

// ADDRESS: FIRMWAREEXE 0x002bf898
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_EpLEi
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::operator+=(int)  (204 B)

// ADDRESS: FIRMWAREEXE 0x002bf964
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERKS2_PS3_E14_S_buffer_sizeEv
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo const&, Json::OurReader::ErrorInfo const*>::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002bf974
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EE12_Vector_implC1Ev
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_Vector_impl::_Vector_impl()  (42 B)

// ADDRESS: FIRMWAREEXE 0x002bf9a0
// SYMBOL: _ZNSaIN4Json9OurReader15StructuredErrorEED1Ev
// DEMANGLED: std::allocator<Json::OurReader::StructuredError>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bf9b8
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EE13_M_deallocateEPS2_j
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_M_deallocate(Json::OurReader::StructuredError*, unsigned int)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002bf9dc
// SYMBOL: _ZSt8_DestroyIPN4Json9OurReader15StructuredErrorEEvT_S4_
// DEMANGLED: void std::_Destroy<Json::OurReader::StructuredError*>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bf9f4
// SYMBOL: _ZN4Json9OurReader15StructuredErrorC1ERKS1_
// DEMANGLED: Json::OurReader::StructuredError::StructuredError(Json::OurReader::StructuredError const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002bfa2c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEE9constructIS3_JRKS3_EEEvPT_DpOT0_
// DEMANGLED: void __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError, Json::OurReader::StructuredError const&>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError const&)  (66 B)

// ADDRESS: FIRMWAREEXE 0x002bfa70
// SYMBOL: _ZNKSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EE12_M_check_lenEjPKc
// DEMANGLED: std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_M_check_len(unsigned int, char const*) const  (142 B)

// ADDRESS: FIRMWAREEXE 0x002bfb00
// SYMBOL: _ZNSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EE11_M_allocateEj
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_M_allocate(unsigned int)  (40 B)

// ADDRESS: FIRMWAREEXE 0x002bfb28
// SYMBOL: _ZNKSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EE4sizeEv
// DEMANGLED: std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::size() const  (44 B)

// ADDRESS: FIRMWAREEXE 0x002bfb54
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPN4Json9OurReader15StructuredErrorES3_SaIS2_EET0_T_S6_S5_RT1_
// DEMANGLED: Json::OurReader::StructuredError* std::__uninitialized_move_if_noexcept_a<Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError> >(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError>&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x002bfb88
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json9OurReader15StructuredErrorEEE7destroyIS2_EEvRS3_PT_
// DEMANGLED: void std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::destroy<Json::OurReader::StructuredError>(std::allocator<Json::OurReader::StructuredError>&, Json::OurReader::StructuredError*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bfc60
// SYMBOL: _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE10_M_insert_ISsEESt17_Rb_tree_iteratorISsEPSt18_Rb_tree_node_baseSA_OT_
// DEMANGLED: std::_Rb_tree_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_insert_<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&&)  (166 B)

// ADDRESS: FIRMWAREEXE 0x002bfec8
// SYMBOL: _ZNSaIPN4Json5ValueEEC1Ev
// DEMANGLED: std::allocator<Json::Value*>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002bfee0
// SYMBOL: _ZNSt15_Deque_iteratorIPN4Json5ValueERS2_PS2_EC1Ev
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::_Deque_iterator()  (44 B)

// ADDRESS: FIRMWAREEXE 0x002bff0c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEED1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value*>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002bff20
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE15_M_allocate_mapEj
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_allocate_map(unsigned int)  (74 B)

// ADDRESS: FIRMWAREEXE 0x002bff6c
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE15_M_create_nodesEPPS2_S6_
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_create_nodes(Json::Value***, Json::Value***)  (82 B)

// ADDRESS: FIRMWAREEXE 0x002bffc0
// SYMBOL: _ZNSt15_Deque_iteratorIPN4Json5ValueERS2_PS2_E11_M_set_nodeEPS4_
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::_M_set_node(Json::Value***)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002bfff0
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE18_M_deallocate_nodeEPS2_
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_deallocate_node(Json::Value**)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c0014
// SYMBOL: _ZNKSt11_Deque_baseIPN4Json5ValueESaIS2_EE20_M_get_map_allocatorEv
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_get_map_allocator() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c0038
// SYMBOL: _ZNSaIPPN4Json5ValueEED2Ev
// DEMANGLED: std::allocator<Json::Value**>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0050
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPPN4Json5ValueEE10deallocateEPS4_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value**>::deallocate(Json::Value***, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0068
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE11_Deque_implC1EOS3_
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_Deque_impl::_Deque_impl(std::allocator<Json::Value*>&&)  (68 B)

// ADDRESS: FIRMWAREEXE 0x002c00ac
// SYMBOL: _ZSt4moveIRSt15_Deque_iteratorIPN4Json5ValueERS3_PS3_EEONSt16remove_referenceIT_E4typeEOS9_
// DEMANGLED: std::remove_reference<std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>&>::type&& std::move<std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>&>(std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c00c0
// SYMBOL: _ZSt4swapISt15_Deque_iteratorIPN4Json5ValueERS3_PS3_EEvRT_S8_
// DEMANGLED: void std::swap<std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**> >(std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>&, std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>&)  (80 B)

// ADDRESS: FIRMWAREEXE 0x002c0110
// SYMBOL: _ZSt4moveIRPPPN4Json5ValueEEONSt16remove_referenceIT_E4typeEOS7_
// DEMANGLED: std::remove_reference<Json::Value***&>::type&& std::move<Json::Value***&>(Json::Value***&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0124
// SYMBOL: _ZSt4swapIPPPN4Json5ValueEEvRT_S6_
// DEMANGLED: void std::swap<Json::Value***>(Json::Value***&, Json::Value***&)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c0160
// SYMBOL: _ZNSaIN4Json6Reader9ErrorInfoEEC2Ev
// DEMANGLED: std::allocator<Json::Reader::ErrorInfo>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0178
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_EC1Ev
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::_Deque_iterator()  (44 B)

// ADDRESS: FIRMWAREEXE 0x002c01a4
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEED1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c01b8
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE15_M_allocate_mapEj
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_allocate_map(unsigned int)  (74 B)

// ADDRESS: FIRMWAREEXE 0x002c0204
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE15_M_create_nodesEPPS2_S6_
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_create_nodes(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (82 B)

// ADDRESS: FIRMWAREEXE 0x002c0258
// SYMBOL: _ZNKSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE20_M_get_map_allocatorEv
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_get_map_allocator() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c027c
// SYMBOL: _ZNSaIPN4Json6Reader9ErrorInfoEED2Ev
// DEMANGLED: std::allocator<Json::Reader::ErrorInfo*>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0294
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json6Reader9ErrorInfoEE10deallocateEPS4_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo*>::deallocate(Json::Reader::ErrorInfo**, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c02ac
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE14_S_buffer_sizeEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002c02bc
// SYMBOL: _ZSt8_DestroyIPN4Json6Reader9ErrorInfoES2_EvT_S4_RSaIT0_E
// DEMANGLED: void std::_Destroy<Json::Reader::ErrorInfo*, Json::Reader::ErrorInfo>(Json::Reader::ErrorInfo*, Json::Reader::ErrorInfo*, std::allocator<Json::Reader::ErrorInfo>&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c02d8
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEE9constructIS3_IS3_EEEvPT_DpOT0_
// DEMANGLED: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEE9constructIS3_IS3_EEEvPT_DpOT0_  (46 B)

// ADDRESS: FIRMWAREEXE 0x002c0308
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE16_M_push_back_auxIJS2_EEEvDpOT_
// DEMANGLED: void std::deque<Json::Value*, std::allocator<Json::Value*> >::_M_push_back_aux<Json::Value*>(Json::Value*&&)  (94 B)

// ADDRESS: FIRMWAREEXE 0x002c0368
// SYMBOL: _ZNSt15_Deque_iteratorIPN4Json5ValueERS2_PS2_E14_S_buffer_sizeEv
// DEMANGLED: std::_Deque_iterator<Json::Value*, Json::Value*&, Json::Value**>::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002c0378
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE17_M_reallocate_mapEjb
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_reallocate_map(unsigned int, bool)  (310 B)

// ADDRESS: FIRMWAREEXE 0x002c04b0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo>::allocate(unsigned int, void const*)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002c04f0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEE10deallocateEPS3_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo>::deallocate(Json::Reader::ErrorInfo*, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0508
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE23_M_new_elements_at_backEj
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_new_elements_at_back(unsigned int)  (204 B)

// ADDRESS: FIRMWAREEXE 0x002c05d4
// SYMBOL: _ZSt23__uninitialized_defaultISt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS3_PS3_EEvT_S7_
// DEMANGLED: void std::__uninitialized_default<std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> >(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>)  (62 B)

// ADDRESS: FIRMWAREEXE 0x002c0614
// SYMBOL: _ZNSaIN4Json6Reader15StructuredErrorEEC1Ev
// DEMANGLED: std::allocator<Json::Reader::StructuredError>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c062c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEED2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::StructuredError>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0640
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json6Reader15StructuredErrorEEE10deallocateERS3_PS2_j
// DEMANGLED: std::allocator_traits<std::allocator<Json::Reader::StructuredError> >::deallocate(std::allocator<Json::Reader::StructuredError>&, Json::Reader::StructuredError*, unsigned int)  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c065c
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN4Json6Reader15StructuredErrorEEEvT_S6_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<Json::Reader::StructuredError*>(Json::Reader::StructuredError*, Json::Reader::StructuredError*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x002c068c
// SYMBOL: _ZNKSt6vectorIN4Json6Reader15StructuredErrorESaIS2_EE8max_sizeEv
// DEMANGLED: std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::max_size() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c06b0
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json6Reader15StructuredErrorEEE8allocateERS3_j
// DEMANGLED: std::allocator_traits<std::allocator<Json::Reader::StructuredError> >::allocate(std::allocator<Json::Reader::StructuredError>&, unsigned int)  (30 B)

// ADDRESS: FIRMWAREEXE 0x002c06d0
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPN4Json6Reader15StructuredErrorESt13move_iteratorIS3_EET0_T_
// DEMANGLED: std::move_iterator<Json::Reader::StructuredError*> std::__make_move_if_noexcept_iterator<Json::Reader::StructuredError*, std::move_iterator<Json::Reader::StructuredError*> >(Json::Reader::StructuredError*)  (30 B)

// ADDRESS: FIRMWAREEXE 0x002c06f0
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPN4Json6Reader15StructuredErrorEES4_S3_ET0_T_S7_S6_RSaIT1_E
// DEMANGLED: Json::Reader::StructuredError* std::__uninitialized_copy_a<std::move_iterator<Json::Reader::StructuredError*>, Json::Reader::StructuredError*, Json::Reader::StructuredError>(std::move_iterator<Json::Reader::StructuredError*>, std::move_iterator<Json::Reader::StructuredError*>, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError>&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c0714
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEE7destroyIS3_EEvPT_
// DEMANGLED: void __gnu_cxx::new_allocator<Json::Reader::StructuredError>::destroy<Json::Reader::StructuredError>(Json::Reader::StructuredError*)  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c072c
// SYMBOL: _ZNSaIN4Json9OurReader9ErrorInfoEEC2Ev
// DEMANGLED: std::allocator<Json::OurReader::ErrorInfo>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0744
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_EC2Ev
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::_Deque_iterator()  (44 B)

// ADDRESS: FIRMWAREEXE 0x002c0770
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader9ErrorInfoEED2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0784
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE15_M_allocate_mapEj
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_allocate_map(unsigned int)  (74 B)

// ADDRESS: FIRMWAREEXE 0x002c07d0
// SYMBOL: _ZNSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE15_M_create_nodesEPPS2_S6_
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_create_nodes(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (82 B)

// ADDRESS: FIRMWAREEXE 0x002c0824
// SYMBOL: _ZNKSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE20_M_get_map_allocatorEv
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_get_map_allocator() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c0848
// SYMBOL: _ZNSaIPN4Json9OurReader9ErrorInfoEED2Ev
// DEMANGLED: std::allocator<Json::OurReader::ErrorInfo*>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0860
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json9OurReader9ErrorInfoEE10deallocateEPS4_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo*>::deallocate(Json::OurReader::ErrorInfo**, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0878
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE14_S_buffer_sizeEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_S_buffer_size()  (16 B)

// ADDRESS: FIRMWAREEXE 0x002c0888
// SYMBOL: _ZSt8_DestroyIPN4Json9OurReader9ErrorInfoES2_EvT_S4_RSaIT0_E
// DEMANGLED: void std::_Destroy<Json::OurReader::ErrorInfo*, Json::OurReader::ErrorInfo>(Json::OurReader::ErrorInfo*, Json::OurReader::ErrorInfo*, std::allocator<Json::OurReader::ErrorInfo>&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c08a4
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE17_M_reallocate_mapEjb
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_reallocate_map(unsigned int, bool)  (310 B)

// ADDRESS: FIRMWAREEXE 0x002c09dc
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader9ErrorInfoEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo>::allocate(unsigned int, void const*)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002c0a1c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader9ErrorInfoEE10deallocateEPS3_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo>::deallocate(Json::OurReader::ErrorInfo*, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0a34
// SYMBOL: _ZNSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE23_M_new_elements_at_backEj
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_new_elements_at_back(unsigned int)  (204 B)

// ADDRESS: FIRMWAREEXE 0x002c0b00
// SYMBOL: _ZSt23__uninitialized_defaultISt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS3_PS3_EEvT_S7_
// DEMANGLED: void std::__uninitialized_default<std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> >(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>)  (62 B)

// ADDRESS: FIRMWAREEXE 0x002c0b40
// SYMBOL: _ZNSaIN4Json9OurReader15StructuredErrorEEC2Ev
// DEMANGLED: std::allocator<Json::OurReader::StructuredError>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0b58
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEED1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0b6c
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json9OurReader15StructuredErrorEEE10deallocateERS3_PS2_j
// DEMANGLED: std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::deallocate(std::allocator<Json::OurReader::StructuredError>&, Json::OurReader::StructuredError*, unsigned int)  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c0b88
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN4Json9OurReader15StructuredErrorEEEvT_S6_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<Json::OurReader::StructuredError*>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x002c0bb8
// SYMBOL: _ZNKSt6vectorIN4Json9OurReader15StructuredErrorESaIS2_EE8max_sizeEv
// DEMANGLED: std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::max_size() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c0bdc
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json9OurReader15StructuredErrorEEE8allocateERS3_j
// DEMANGLED: std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::allocate(std::allocator<Json::OurReader::StructuredError>&, unsigned int)  (30 B)

// ADDRESS: FIRMWAREEXE 0x002c0bfc
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPN4Json9OurReader15StructuredErrorESt13move_iteratorIS3_EET0_T_
// DEMANGLED: std::move_iterator<Json::OurReader::StructuredError*> std::__make_move_if_noexcept_iterator<Json::OurReader::StructuredError*, std::move_iterator<Json::OurReader::StructuredError*> >(Json::OurReader::StructuredError*)  (30 B)

// ADDRESS: FIRMWAREEXE 0x002c0c1c
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPN4Json9OurReader15StructuredErrorEES4_S3_ET0_T_S7_S6_RSaIT1_E
// DEMANGLED: Json::OurReader::StructuredError* std::__uninitialized_copy_a<std::move_iterator<Json::OurReader::StructuredError*>, Json::OurReader::StructuredError*, Json::OurReader::StructuredError>(std::move_iterator<Json::OurReader::StructuredError*>, std::move_iterator<Json::OurReader::StructuredError*>, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError>&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c0c40
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEE7destroyIS3_EEvPT_
// DEMANGLED: void __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::destroy<Json::OurReader::StructuredError>(Json::OurReader::StructuredError*)  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c0cc8
// SYMBOL: _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE14_M_create_nodeIISsEEEPSt13_Rb_tree_nodeISsEDpOT_
// DEMANGLED: std::_Rb_tree_node<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >* std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::_Identity<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_create_node<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&&)  (104 B)

// ADDRESS: FIRMWAREEXE 0x002c0e10
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value*>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0e24
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPPN4Json5ValueEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value**>::allocate(unsigned int, void const*)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c0e60
// SYMBOL: _ZNSt11_Deque_baseIPN4Json5ValueESaIS2_EE16_M_allocate_nodeEv
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_allocate_node()  (38 B)

// ADDRESS: FIRMWAREEXE 0x002c0e88
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEE10deallocateEPS3_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value*>::deallocate(Json::Value**, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0ea0
// SYMBOL: _ZNKSt11_Deque_baseIPN4Json5ValueESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Deque_base<Json::Value*, std::allocator<Json::Value*> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0eb4
// SYMBOL: _ZNSaIPPN4Json5ValueEEC1IS1_EERKSaIT_E
// DEMANGLED: std::allocator<Json::Value**>::allocator<Json::Value*>(std::allocator<Json::Value*> const&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c0ed0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPPN4Json5ValueEED1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value**>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0ee4
// SYMBOL: _ZNSaIPN4Json5ValueEEC1ERKS2_
// DEMANGLED: std::allocator<Json::Value*>::allocator(std::allocator<Json::Value*> const&)  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c0f00
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0f14
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json6Reader9ErrorInfoEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo*>::allocate(unsigned int, void const*)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c0f50
// SYMBOL: _ZNKSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0f64
// SYMBOL: _ZNSaIPN4Json6Reader9ErrorInfoEEC2IS1_EERKSaIT_E
// DEMANGLED: std::allocator<Json::Reader::ErrorInfo*>::allocator<Json::Reader::ErrorInfo>(std::allocator<Json::Reader::ErrorInfo> const&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c0f80
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json6Reader9ErrorInfoEED1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo*>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c0f94
// SYMBOL: _ZSt8_DestroyIPN4Json6Reader9ErrorInfoEEvT_S4_
// DEMANGLED: void std::_Destroy<Json::Reader::ErrorInfo*>(Json::Reader::ErrorInfo*, Json::Reader::ErrorInfo*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c0fac
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE22_M_reserve_map_at_backEj
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::_M_reserve_map_at_back(unsigned int)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002c0fe4
// SYMBOL: _ZSt4copyIPPN4Json6Reader9ErrorInfoES4_ET0_T_S6_S5_
// DEMANGLED: Json::Reader::ErrorInfo** std::copy<Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c1014
// SYMBOL: _ZSt13copy_backwardIPPN4Json6Reader9ErrorInfoES4_ET0_T_S6_S5_
// DEMANGLED: Json::Reader::ErrorInfo** std::copy_backward<Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c1044
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN4Json6Reader9ErrorInfoEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo>::max_size() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c1060
// SYMBOL: _ZNKSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE8max_sizeEv
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::max_size() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c1084
// SYMBOL: _ZNSt25__uninitialized_default_1ILb0EE16__uninit_defaultISt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS5_PS5_EEEvT_S9_
// DEMANGLED: void std::__uninitialized_default_1<false>::__uninit_default<std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> >(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>)  (150 B)

// ADDRESS: FIRMWAREEXE 0x002c111c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::StructuredError>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1130
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEE10deallocateEPS3_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::StructuredError>::deallocate(Json::Reader::StructuredError*, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c1148
// SYMBOL: _ZSt11__addressofIN4Json6Reader15StructuredErrorEEPT_RS3_
// DEMANGLED: Json::Reader::StructuredError* std::__addressof<Json::Reader::StructuredError>(Json::Reader::StructuredError&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c115c
// SYMBOL: _ZSt8_DestroyIN4Json6Reader15StructuredErrorEEvPT_
// DEMANGLED: void std::_Destroy<Json::Reader::StructuredError>(Json::Reader::StructuredError*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1170
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json6Reader15StructuredErrorEEE8max_sizeERKS3_
// DEMANGLED: std::allocator_traits<std::allocator<Json::Reader::StructuredError> >::max_size(std::allocator<Json::Reader::StructuredError> const&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c1188
// SYMBOL: _ZNKSt12_Vector_baseIN4Json6Reader15StructuredErrorESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c119c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::StructuredError>::allocate(unsigned int, void const*)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002c11dc
// SYMBOL: _ZNSt13move_iteratorIPN4Json6Reader15StructuredErrorEEC2ES3_
// DEMANGLED: std::move_iterator<Json::Reader::StructuredError*>::move_iterator(Json::Reader::StructuredError*)  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c11f8
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPN4Json6Reader15StructuredErrorEES4_ET0_T_S7_S6_
// DEMANGLED: Json::Reader::StructuredError* std::uninitialized_copy<std::move_iterator<Json::Reader::StructuredError*>, Json::Reader::StructuredError*>(std::move_iterator<Json::Reader::StructuredError*>, std::move_iterator<Json::Reader::StructuredError*>, Json::Reader::StructuredError*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c121c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader9ErrorInfoEEC1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1230
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json9OurReader9ErrorInfoEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo*>::allocate(unsigned int, void const*)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c126c
// SYMBOL: _ZNKSt11_Deque_baseIN4Json9OurReader9ErrorInfoESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Deque_base<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1280
// SYMBOL: _ZNSaIPN4Json9OurReader9ErrorInfoEEC2IS1_EERKSaIT_E
// DEMANGLED: std::allocator<Json::OurReader::ErrorInfo*>::allocator<Json::OurReader::ErrorInfo>(std::allocator<Json::OurReader::ErrorInfo> const&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c129c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json9OurReader9ErrorInfoEED2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo*>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c12b0
// SYMBOL: _ZSt8_DestroyIPN4Json9OurReader9ErrorInfoEEvT_S4_
// DEMANGLED: void std::_Destroy<Json::OurReader::ErrorInfo*>(Json::OurReader::ErrorInfo*, Json::OurReader::ErrorInfo*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c12c8
// SYMBOL: _ZSt4copyIPPN4Json9OurReader9ErrorInfoES4_ET0_T_S6_S5_
// DEMANGLED: Json::OurReader::ErrorInfo** std::copy<Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c12f8
// SYMBOL: _ZSt13copy_backwardIPPN4Json9OurReader9ErrorInfoES4_ET0_T_S6_S5_
// DEMANGLED: Json::OurReader::ErrorInfo** std::copy_backward<Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c1328
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN4Json9OurReader9ErrorInfoEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo>::max_size() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c1344
// SYMBOL: _ZNKSt5dequeIN4Json9OurReader9ErrorInfoESaIS2_EE8max_sizeEv
// DEMANGLED: std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::max_size() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c1368
// SYMBOL: _ZNSt25__uninitialized_default_1ILb0EE16__uninit_defaultISt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS5_PS5_EEEvT_S9_
// DEMANGLED: void std::__uninitialized_default_1<false>::__uninit_default<std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> >(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>)  (150 B)

// ADDRESS: FIRMWAREEXE 0x002c1400
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1414
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEE10deallocateEPS3_j
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::deallocate(Json::OurReader::StructuredError*, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c142c
// SYMBOL: _ZSt11__addressofIN4Json9OurReader15StructuredErrorEEPT_RS3_
// DEMANGLED: Json::OurReader::StructuredError* std::__addressof<Json::OurReader::StructuredError>(Json::OurReader::StructuredError&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1440
// SYMBOL: _ZSt8_DestroyIN4Json9OurReader15StructuredErrorEEvPT_
// DEMANGLED: void std::_Destroy<Json::OurReader::StructuredError>(Json::OurReader::StructuredError*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1454
// SYMBOL: _ZNSt16allocator_traitsISaIN4Json9OurReader15StructuredErrorEEE8max_sizeERKS3_
// DEMANGLED: std::allocator_traits<std::allocator<Json::OurReader::StructuredError> >::max_size(std::allocator<Json::OurReader::StructuredError> const&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c146c
// SYMBOL: _ZNKSt12_Vector_baseIN4Json9OurReader15StructuredErrorESaIS2_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1480
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::allocate(unsigned int, void const*)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002c14c0
// SYMBOL: _ZNSt13move_iteratorIPN4Json9OurReader15StructuredErrorEEC1ES3_
// DEMANGLED: std::move_iterator<Json::OurReader::StructuredError*>::move_iterator(Json::OurReader::StructuredError*)  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c14dc
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPN4Json9OurReader15StructuredErrorEES4_ET0_T_S7_S6_
// DEMANGLED: Json::OurReader::StructuredError* std::uninitialized_copy<std::move_iterator<Json::OurReader::StructuredError*>, Json::OurReader::StructuredError*>(std::move_iterator<Json::OurReader::StructuredError*>, std::move_iterator<Json::OurReader::StructuredError*>, Json::OurReader::StructuredError*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c15dc
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIPPN4Json5ValueEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value**>::max_size() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c15f4
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value*>::allocate(unsigned int, void const*)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c1630
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPPN4Json5ValueEEC1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value**>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1644
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json5ValueEEC2ERKS4_
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value*>::new_allocator(__gnu_cxx::new_allocator<Json::Value*> const&)  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c165c
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIPN4Json6Reader9ErrorInfoEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo*>::max_size() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c1674
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json6Reader9ErrorInfoEEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::ErrorInfo*>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1688
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN4Json6Reader9ErrorInfoEEEvT_S6_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<Json::Reader::ErrorInfo*>(Json::Reader::ErrorInfo*, Json::Reader::ErrorInfo*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x002c16b8
// SYMBOL: _ZNSt5dequeIPN4Json5ValueESaIS2_EE17_M_reallocate_mapEjb
// DEMANGLED: std::deque<Json::Value*, std::allocator<Json::Value*> >::_M_reallocate_map(unsigned int, bool)  (310 B)

// ADDRESS: FIRMWAREEXE 0x002c17f0
// SYMBOL: _ZSt12__miter_baseIPPN4Json6Reader9ErrorInfoEENSt11_Miter_baseIT_E13iterator_typeES6_
// DEMANGLED: std::_Miter_base<Json::Reader::ErrorInfo**>::iterator_type std::__miter_base<Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c1808
// SYMBOL: _ZSt14__copy_move_a2ILb0EPPN4Json6Reader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Reader::ErrorInfo** std::__copy_move_a2<false, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c1840
// SYMBOL: _ZSt23__copy_move_backward_a2ILb0EPPN4Json6Reader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Reader::ErrorInfo** std::__copy_move_backward_a2<false, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c1878
// SYMBOL: _ZStneIN4Json6Reader9ErrorInfoERS2_PS2_EbRKSt15_Deque_iteratorIT_T0_T1_ESB_
// DEMANGLED: bool std::operator!=<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c189c
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_EppEv
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::operator++()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002c18dc
// SYMBOL: _ZNKSt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS2_PS2_EdeEv
// DEMANGLED: std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c18f4
// SYMBOL: _ZSt11__addressofIN4Json6Reader9ErrorInfoEEPT_RS3_
// DEMANGLED: Json::Reader::ErrorInfo* std::__addressof<Json::Reader::ErrorInfo>(Json::Reader::ErrorInfo&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1908
// SYMBOL: _ZSt10_ConstructIN4Json6Reader9ErrorInfoEIEEvPT_DpOT0_
// DEMANGLED: void std::_Construct<Json::Reader::ErrorInfo>(Json::Reader::ErrorInfo*)  (72 B)

// ADDRESS: FIRMWAREEXE 0x002c1950
// SYMBOL: _ZSt8_DestroyISt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS3_PS3_EEvT_S7_
// DEMANGLED: void std::_Destroy<std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> >(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c1988
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN4Json6Reader15StructuredErrorEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Reader::StructuredError>::max_size() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c19a4
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyISt13move_iteratorIPN4Json6Reader15StructuredErrorEES6_EET0_T_S9_S8_
// DEMANGLED: Json::Reader::StructuredError* std::__uninitialized_copy<false>::__uninit_copy<std::move_iterator<Json::Reader::StructuredError*>, Json::Reader::StructuredError*>(std::move_iterator<Json::Reader::StructuredError*>, std::move_iterator<Json::Reader::StructuredError*>, Json::Reader::StructuredError*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x002c1a20
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIPN4Json9OurReader9ErrorInfoEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo*>::max_size() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c1a38
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIPN4Json9OurReader9ErrorInfoEEC1Ev
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::ErrorInfo*>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1a4c
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN4Json9OurReader9ErrorInfoEEEvT_S6_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<Json::OurReader::ErrorInfo*>(Json::OurReader::ErrorInfo*, Json::OurReader::ErrorInfo*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x002c1a7c
// SYMBOL: _ZSt12__miter_baseIPPN4Json9OurReader9ErrorInfoEENSt11_Miter_baseIT_E13iterator_typeES6_
// DEMANGLED: std::_Miter_base<Json::OurReader::ErrorInfo**>::iterator_type std::__miter_base<Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c1a94
// SYMBOL: _ZSt14__copy_move_a2ILb0EPPN4Json9OurReader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::OurReader::ErrorInfo** std::__copy_move_a2<false, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c1acc
// SYMBOL: _ZSt23__copy_move_backward_a2ILb0EPPN4Json9OurReader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::OurReader::ErrorInfo** std::__copy_move_backward_a2<false, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c1b04
// SYMBOL: _ZStneIN4Json9OurReader9ErrorInfoERS2_PS2_EbRKSt15_Deque_iteratorIT_T0_T1_ESB_
// DEMANGLED: bool std::operator!=<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c1b28
// SYMBOL: _ZNSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_EppEv
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::operator++()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002c1b68
// SYMBOL: _ZNKSt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS2_PS2_EdeEv
// DEMANGLED: std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c1b80
// SYMBOL: _ZSt11__addressofIN4Json9OurReader9ErrorInfoEEPT_RS3_
// DEMANGLED: Json::OurReader::ErrorInfo* std::__addressof<Json::OurReader::ErrorInfo>(Json::OurReader::ErrorInfo&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1b94
// SYMBOL: _ZSt10_ConstructIN4Json9OurReader9ErrorInfoEJEEvPT_DpOT0_
// DEMANGLED: void std::_Construct<Json::OurReader::ErrorInfo>(Json::OurReader::ErrorInfo*)  (72 B)

// ADDRESS: FIRMWAREEXE 0x002c1bdc
// SYMBOL: _ZSt8_DestroyISt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS3_PS3_EEvT_S7_
// DEMANGLED: void std::_Destroy<std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> >(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c1c14
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN4Json9OurReader15StructuredErrorEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::OurReader::StructuredError>::max_size() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002c1c30
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyISt13move_iteratorIPN4Json9OurReader15StructuredErrorEES6_EET0_T_S9_S8_
// DEMANGLED: Json::OurReader::StructuredError* std::__uninitialized_copy<false>::__uninit_copy<std::move_iterator<Json::OurReader::StructuredError*>, Json::OurReader::StructuredError*>(std::move_iterator<Json::OurReader::StructuredError*>, std::move_iterator<Json::OurReader::StructuredError*>, Json::OurReader::StructuredError*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x002c1d44
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIPN4Json5ValueEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<Json::Value*>::max_size() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c1d5c
// SYMBOL: _ZSt8_DestroyIN4Json6Reader9ErrorInfoEEvPT_
// DEMANGLED: void std::_Destroy<Json::Reader::ErrorInfo>(Json::Reader::ErrorInfo*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1d70
// SYMBOL: _ZSt4copyIPPPN4Json5ValueES4_ET0_T_S6_S5_
// DEMANGLED: Json::Value*** std::copy<Json::Value***, Json::Value***>(Json::Value***, Json::Value***, Json::Value***)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c1da0
// SYMBOL: _ZSt13copy_backwardIPPPN4Json5ValueES4_ET0_T_S6_S5_
// DEMANGLED: Json::Value*** std::copy_backward<Json::Value***, Json::Value***>(Json::Value***, Json::Value***, Json::Value***)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c1dd0
// SYMBOL: _ZNSt10_Iter_baseIPPN4Json6Reader9ErrorInfoELb0EE7_S_baseES4_
// DEMANGLED: std::_Iter_base<Json::Reader::ErrorInfo**, false>::_S_base(Json::Reader::ErrorInfo**)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1de4
// SYMBOL: _ZSt12__niter_baseIPPN4Json6Reader9ErrorInfoEENSt11_Niter_baseIT_E13iterator_typeES6_
// DEMANGLED: std::_Niter_base<Json::Reader::ErrorInfo**>::iterator_type std::__niter_base<Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c1dfc
// SYMBOL: _ZSt13__copy_move_aILb0EPPN4Json6Reader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Reader::ErrorInfo** std::__copy_move_a<false, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c1e20
// SYMBOL: _ZSt22__copy_move_backward_aILb0EPPN4Json6Reader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Reader::ErrorInfo** std::__copy_move_backward_a<false, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**>(Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**, Json::Reader::ErrorInfo**)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c1e44
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyISt15_Deque_iteratorIN4Json6Reader9ErrorInfoERS5_PS5_EEEvT_S9_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*> >(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c1e80
// SYMBOL: _ZStneIPN4Json6Reader15StructuredErrorEEbRKSt13move_iteratorIT_ES8_
// DEMANGLED: bool std::operator!=<Json::Reader::StructuredError*>(std::move_iterator<Json::Reader::StructuredError*> const&, std::move_iterator<Json::Reader::StructuredError*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c1ea4
// SYMBOL: _ZNSt13move_iteratorIPN4Json6Reader15StructuredErrorEEppEv
// DEMANGLED: std::move_iterator<Json::Reader::StructuredError*>::operator++()  (32 B)

// ADDRESS: FIRMWAREEXE 0x002c1ec4
// SYMBOL: _ZSt4moveIRN4Json6Reader15StructuredErrorEEONSt16remove_referenceIT_E4typeEOS5_
// DEMANGLED: std::remove_reference<Json::Reader::StructuredError&>::type&& std::move<Json::Reader::StructuredError&>(Json::Reader::StructuredError&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1ed8
// SYMBOL: _ZNKSt13move_iteratorIPN4Json6Reader15StructuredErrorEEdeEv
// DEMANGLED: std::move_iterator<Json::Reader::StructuredError*>::operator*() const  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c1ef4
// SYMBOL: _ZSt7forwardIN4Json6Reader15StructuredErrorEEOT_RNSt16remove_referenceIS3_E4typeE
// DEMANGLED: Json::Reader::StructuredError&& std::forward<Json::Reader::StructuredError>(std::remove_reference<Json::Reader::StructuredError>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1f08
// SYMBOL: _ZN4Json6Reader15StructuredErrorC1EOS1_
// DEMANGLED: Json::Reader::StructuredError::StructuredError(Json::Reader::StructuredError&&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002c1f40
// SYMBOL: _ZSt10_ConstructIN4Json6Reader15StructuredErrorEJS2_EEvPT_DpOT0_
// DEMANGLED: void std::_Construct<Json::Reader::StructuredError, Json::Reader::StructuredError>(Json::Reader::StructuredError*, Json::Reader::StructuredError&&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c1f70
// SYMBOL: _ZSt8_DestroyIN4Json9OurReader9ErrorInfoEEvPT_
// DEMANGLED: void std::_Destroy<Json::OurReader::ErrorInfo>(Json::OurReader::ErrorInfo*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1f84
// SYMBOL: _ZNSt10_Iter_baseIPPN4Json9OurReader9ErrorInfoELb0EE7_S_baseES4_
// DEMANGLED: std::_Iter_base<Json::OurReader::ErrorInfo**, false>::_S_base(Json::OurReader::ErrorInfo**)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c1f98
// SYMBOL: _ZSt12__niter_baseIPPN4Json9OurReader9ErrorInfoEENSt11_Niter_baseIT_E13iterator_typeES6_
// DEMANGLED: std::_Niter_base<Json::OurReader::ErrorInfo**>::iterator_type std::__niter_base<Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c1fb0
// SYMBOL: _ZSt13__copy_move_aILb0EPPN4Json9OurReader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::OurReader::ErrorInfo** std::__copy_move_a<false, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c1fd4
// SYMBOL: _ZSt22__copy_move_backward_aILb0EPPN4Json9OurReader9ErrorInfoES4_ET1_T0_S6_S5_
// DEMANGLED: Json::OurReader::ErrorInfo** std::__copy_move_backward_a<false, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**>(Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**, Json::OurReader::ErrorInfo**)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c1ff8
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyISt15_Deque_iteratorIN4Json9OurReader9ErrorInfoERS5_PS5_EEEvT_S9_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*> >(std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>, std::_Deque_iterator<Json::OurReader::ErrorInfo, Json::OurReader::ErrorInfo&, Json::OurReader::ErrorInfo*>)  (60 B)

// ADDRESS: FIRMWAREEXE 0x002c2034
// SYMBOL: _ZStneIPN4Json9OurReader15StructuredErrorEEbRKSt13move_iteratorIT_ES8_
// DEMANGLED: bool std::operator!=<Json::OurReader::StructuredError*>(std::move_iterator<Json::OurReader::StructuredError*> const&, std::move_iterator<Json::OurReader::StructuredError*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x002c2058
// SYMBOL: _ZNSt13move_iteratorIPN4Json9OurReader15StructuredErrorEEppEv
// DEMANGLED: std::move_iterator<Json::OurReader::StructuredError*>::operator++()  (32 B)

// ADDRESS: FIRMWAREEXE 0x002c2078
// SYMBOL: _ZSt4moveIRN4Json9OurReader15StructuredErrorEEONSt16remove_referenceIT_E4typeEOS5_
// DEMANGLED: std::remove_reference<Json::OurReader::StructuredError&>::type&& std::move<Json::OurReader::StructuredError&>(Json::OurReader::StructuredError&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c208c
// SYMBOL: _ZNKSt13move_iteratorIPN4Json9OurReader15StructuredErrorEEdeEv
// DEMANGLED: std::move_iterator<Json::OurReader::StructuredError*>::operator*() const  (28 B)

// ADDRESS: FIRMWAREEXE 0x002c20a8
// SYMBOL: _ZSt7forwardIN4Json9OurReader15StructuredErrorEEOT_RNSt16remove_referenceIS3_E4typeE
// DEMANGLED: Json::OurReader::StructuredError&& std::forward<Json::OurReader::StructuredError>(std::remove_reference<Json::OurReader::StructuredError>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c20bc
// SYMBOL: _ZN4Json9OurReader15StructuredErrorC1EOS1_
// DEMANGLED: Json::OurReader::StructuredError::StructuredError(Json::OurReader::StructuredError&&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002c20f4
// SYMBOL: _ZSt10_ConstructIN4Json9OurReader15StructuredErrorEJS2_EEvPT_DpOT0_
// DEMANGLED: void std::_Construct<Json::OurReader::StructuredError, Json::OurReader::StructuredError>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError&&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002c2178
// SYMBOL: _ZSt12__miter_baseIPPPN4Json5ValueEENSt11_Miter_baseIT_E13iterator_typeES6_
// DEMANGLED: std::_Miter_base<Json::Value***>::iterator_type std::__miter_base<Json::Value***>(Json::Value***)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c2190
// SYMBOL: _ZSt14__copy_move_a2ILb0EPPPN4Json5ValueES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Value*** std::__copy_move_a2<false, Json::Value***, Json::Value***>(Json::Value***, Json::Value***, Json::Value***)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c21c8
// SYMBOL: _ZSt23__copy_move_backward_a2ILb0EPPPN4Json5ValueES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Value*** std::__copy_move_backward_a2<false, Json::Value***, Json::Value***>(Json::Value***, Json::Value***, Json::Value***)  (56 B)

// ADDRESS: FIRMWAREEXE 0x002c2200
// SYMBOL: _ZNSt11__copy_moveILb0ELb1ESt26random_access_iterator_tagE8__copy_mIPN4Json6Reader9ErrorInfoEEEPT_PKS7_SA_S8_
// DEMANGLED: Json::Reader::ErrorInfo** std::__copy_move<false, true, std::random_access_iterator_tag>::__copy_m<Json::Reader::ErrorInfo*>(Json::Reader::ErrorInfo* const*, Json::Reader::ErrorInfo* const*, Json::Reader::ErrorInfo**)  (58 B)

// ADDRESS: FIRMWAREEXE 0x002c223c
// SYMBOL: _ZNSt20__copy_move_backwardILb0ELb1ESt26random_access_iterator_tagE13__copy_move_bIPN4Json6Reader9ErrorInfoEEEPT_PKS7_SA_S8_
// DEMANGLED: Json::Reader::ErrorInfo** std::__copy_move_backward<false, true, std::random_access_iterator_tag>::__copy_move_b<Json::Reader::ErrorInfo*>(Json::Reader::ErrorInfo* const*, Json::Reader::ErrorInfo* const*, Json::Reader::ErrorInfo**)  (68 B)

// ADDRESS: FIRMWAREEXE 0x002c2280
// SYMBOL: _ZSteqIPN4Json6Reader15StructuredErrorEEbRKSt13move_iteratorIT_ES8_
// DEMANGLED: bool std::operator==<Json::Reader::StructuredError*>(std::move_iterator<Json::Reader::StructuredError*> const&, std::move_iterator<Json::Reader::StructuredError*> const&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x002c22ac
// SYMBOL: _ZNSt11__copy_moveILb0ELb1ESt26random_access_iterator_tagE8__copy_mIPN4Json9OurReader9ErrorInfoEEEPT_PKS7_SA_S8_
// DEMANGLED: Json::OurReader::ErrorInfo** std::__copy_move<false, true, std::random_access_iterator_tag>::__copy_m<Json::OurReader::ErrorInfo*>(Json::OurReader::ErrorInfo* const*, Json::OurReader::ErrorInfo* const*, Json::OurReader::ErrorInfo**)  (58 B)

// ADDRESS: FIRMWAREEXE 0x002c22e8
// SYMBOL: _ZNSt20__copy_move_backwardILb0ELb1ESt26random_access_iterator_tagE13__copy_move_bIPN4Json9OurReader9ErrorInfoEEEPT_PKS7_SA_S8_
// DEMANGLED: Json::OurReader::ErrorInfo** std::__copy_move_backward<false, true, std::random_access_iterator_tag>::__copy_move_b<Json::OurReader::ErrorInfo*>(Json::OurReader::ErrorInfo* const*, Json::OurReader::ErrorInfo* const*, Json::OurReader::ErrorInfo**)  (68 B)

// ADDRESS: FIRMWAREEXE 0x002c232c
// SYMBOL: _ZSteqIPN4Json9OurReader15StructuredErrorEEbRKSt13move_iteratorIT_ES8_
// DEMANGLED: bool std::operator==<Json::OurReader::StructuredError*>(std::move_iterator<Json::OurReader::StructuredError*> const&, std::move_iterator<Json::OurReader::StructuredError*> const&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x002c2374
// SYMBOL: _ZNSt10_Iter_baseIPPPN4Json5ValueELb0EE7_S_baseES4_
// DEMANGLED: std::_Iter_base<Json::Value***, false>::_S_base(Json::Value***)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002c2388
// SYMBOL: _ZSt12__niter_baseIPPPN4Json5ValueEENSt11_Niter_baseIT_E13iterator_typeES6_
// DEMANGLED: std::_Niter_base<Json::Value***>::iterator_type std::__niter_base<Json::Value***>(Json::Value***)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002c23a0
// SYMBOL: _ZSt13__copy_move_aILb0EPPPN4Json5ValueES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Value*** std::__copy_move_a<false, Json::Value***, Json::Value***>(Json::Value***, Json::Value***, Json::Value***)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c23c4
// SYMBOL: _ZSt22__copy_move_backward_aILb0EPPPN4Json5ValueES4_ET1_T0_S6_S5_
// DEMANGLED: Json::Value*** std::__copy_move_backward_a<false, Json::Value***, Json::Value***>(Json::Value***, Json::Value***, Json::Value***)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002c23e8
// SYMBOL: _ZNKSt13move_iteratorIPN4Json6Reader15StructuredErrorEE4baseEv
// DEMANGLED: std::move_iterator<Json::Reader::StructuredError*>::base() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c2400
// SYMBOL: _ZNKSt13move_iteratorIPN4Json9OurReader15StructuredErrorEE4baseEv
// DEMANGLED: std::move_iterator<Json::OurReader::StructuredError*>::base() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x002c2418
// SYMBOL: _ZNSt11__copy_moveILb0ELb1ESt26random_access_iterator_tagE8__copy_mIPPN4Json5ValueEEEPT_PKS7_SA_S8_
// DEMANGLED: Json::Value*** std::__copy_move<false, true, std::random_access_iterator_tag>::__copy_m<Json::Value**>(Json::Value** const*, Json::Value** const*, Json::Value***)  (58 B)

// ADDRESS: FIRMWAREEXE 0x002c2454
// SYMBOL: _ZNSt20__copy_move_backwardILb0ELb1ESt26random_access_iterator_tagE13__copy_move_bIPPN4Json5ValueEEEPT_PKS7_SA_S8_
// DEMANGLED: Json::Value*** std::__copy_move_backward<false, true, std::random_access_iterator_tag>::__copy_move_b<Json::Value**>(Json::Value** const*, Json::Value** const*, Json::Value***)  (68 B)

// ADDRESS: FIRMWAREEXE 0x002c2498
// SYMBOL: _ZN4Json13OurCharReaderD2Ev
// DEMANGLED: Json::OurCharReader::~OurCharReader()  (60 B)
