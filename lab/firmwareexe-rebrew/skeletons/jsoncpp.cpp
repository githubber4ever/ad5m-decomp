/* Auto-scaffolded TU skeleton from STT_FILE 'jsoncpp.cpp'
 * Total: 1050 funcs (89,794 B), unmatched: 44 funcs
 * LIBRARY attribution (2026-12-15 audit): all 44 entries are
 * AlibabaCloud::OSS::Json (vendored jsoncpp in aliyun-oss-cpp-sdk)
 * LIBRARY bodies, never first-party FUNCTION. Upstream re-probe
 * needs third_party/aliyun-oss-cpp-sdk initialized (submodules
 * currently uninitialized; re-verified 2026-12-15: empty dir,
 * `git submodule status` shows `-1106f4c`); small anchored bodies
 * already matched in src/firmwareexe/lib_batch7_jsoncpp.cpp are
 * not duplicated here. Re-verified 2026-12-15 (nm -S firmwareExe +
 * toml VA scan): all 44 VAs below (@0x00334cc0..0x00340f84) have
 * no toml row (rowless sourceless candidates, not FUNCTION);
 * e.g. Value(ValueType) C1/C2 @0x0033a60c (188 B, T) and
 * Reader::addComment @0x00334cc0 (168 B, T). Do not bind them to
 * first-party definitions or duplicate lib_batch7_jsoncpp.cpp's
 * 46 bound LIBRARY rows. */

// ADDRESS: 0x00334cc0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader10addCommentEPKcS4_NS1_16CommentPlacementE
// DEMANGLED: AlibabaCloud::OSS::Json::Reader::addComment(char const*, char const*, AlibabaCloud::OSS::Json::CommentPlacement)  (168 B)

// ADDRESS: 0x003373dc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader10addCommentEPKcS4_NS1_16CommentPlacementE
// DEMANGLED: AlibabaCloud::OSS::Json::OurReader::addComment(char const*, char const*, AlibabaCloud::OSS::Json::CommentPlacement)  (168 B)

// ADDRESS: 0x00339f98
// SYMBOL: _ZN12AlibabaCloud3OSS4JsonL29duplicateAndPrefixStringValueEPKcj
// DEMANGLED: AlibabaCloud::OSS::Json::duplicateAndPrefixStringValue(char const*, unsigned int)  (216 B)

// ADDRESS: 0x0033a1a8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value11CommentInfo10setCommentEPKcj
// DEMANGLED: AlibabaCloud::OSS::Json::Value::CommentInfo::setComment(char const*, unsigned int)  (176 B)

// ADDRESS: 0x0033a440
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8CZStringltERKS3_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::CZString::operator<(AlibabaCloud::OSS::Json::Value::CZString const&) const  (188 B)

// ADDRESS: 0x0033a4fc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8CZStringeqERKS3_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::CZString::operator==(AlibabaCloud::OSS::Json::Value::CZString const&) const  (156 B)

// ADDRESS: 0x0033a60c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC2ENS1_9ValueTypeE
// DEMANGLED: AlibabaCloud::OSS::Json::Value::Value(AlibabaCloud::OSS::Json::ValueType)  (188 B)

// ADDRESS: 0x0033a7a4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1EPKc
// DEMANGLED: AlibabaCloud::OSS::Json::Value::Value(char const*)  (124 B)

// ADDRESS: 0x0033a8e4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1ERKS2_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::Value(AlibabaCloud::OSS::Json::Value const&)  (428 B)

// ADDRESS: 0x0033aab8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueD2Ev
// DEMANGLED: AlibabaCloud::OSS::Json::Value::~Value()  (220 B)

// ADDRESS: 0x0033ad28
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValueltERKS2_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::operator<(AlibabaCloud::OSS::Json::Value const&) const  (536 B)

// ADDRESS: 0x0033afa4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValueeqERKS2_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::operator==(AlibabaCloud::OSS::Json::Value const&) const  (488 B)

// ADDRESS: 0x0033b1b0
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value9asCStringEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asCString() const  (140 B)

// ADDRESS: 0x0033b298
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8asStringEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asString() const  (432 B)

// ADDRESS: 0x0033b448
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value5asIntEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asInt() const  (440 B)

// ADDRESS: 0x0033b600
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value6asUIntEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asUInt() const  (436 B)

// ADDRESS: 0x0033b7b4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value7asInt64Ev
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asInt64() const  (392 B)

// ADDRESS: 0x0033b93c
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8asUInt64Ev
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asUInt64() const  (384 B)

// ADDRESS: 0x0033baf4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8asDoubleEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asDouble() const  (220 B)

// ADDRESS: 0x0033bbd0
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value7asFloatEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asFloat() const  (208 B)

// ADDRESS: 0x0033bca0
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value6asBoolEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::asBool() const  (212 B)

// ADDRESS: 0x0033bd74
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value15isConvertibleToENS1_9ValueTypeE
// DEMANGLED: AlibabaCloud::OSS::Json::Value::isConvertibleTo(AlibabaCloud::OSS::Json::ValueType) const  (584 B)

// ADDRESS: 0x0033bfbc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value4sizeEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::size() const  (208 B)

// ADDRESS: 0x0033c100
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value5clearEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::clear()  (140 B)

// ADDRESS: 0x0033c18c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value6resizeEj
// DEMANGLED: AlibabaCloud::OSS::Json::Value::resize(unsigned int)  (304 B)

// ADDRESS: 0x0033c2bc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueixEj
// DEMANGLED: AlibabaCloud::OSS::Json::Value::operator[](unsigned int)  (376 B)

// ADDRESS: 0x0033c434
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueixEi
// DEMANGLED: AlibabaCloud::OSS::Json::Value::operator[](int)  (100 B)

// ADDRESS: 0x0033c498
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValueixEj
// DEMANGLED: AlibabaCloud::OSS::Json::Value::operator[](unsigned int) const  (256 B)

// ADDRESS: 0x0033c598
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValueixEi
// DEMANGLED: AlibabaCloud::OSS::Json::Value::operator[](int) const  (100 B)

// ADDRESS: 0x0033c640
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value16resolveReferenceEPKc
// DEMANGLED: AlibabaCloud::OSS::Json::Value::resolveReference(char const*)  (392 B)

// ADDRESS: 0x0033c7c8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value16resolveReferenceEPKcS4_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::resolveReference(char const*, char const*)  (392 B)

// ADDRESS: 0x0033c9b4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value4findEPKcS4_
// DEMANGLED: AlibabaCloud::OSS::Json::Value::find(char const*, char const*) const  (256 B)

// ADDRESS: 0x0033ce34
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value12removeMemberEPKc
// DEMANGLED: AlibabaCloud::OSS::Json::Value::removeMember(char const*)  (152 B)

// ADDRESS: 0x0033d0d4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value14getMemberNamesEv
// DEMANGLED: AlibabaCloud::OSS::Json::Value::getMemberNames() const  (372 B)

// ADDRESS: 0x0033e0c4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13valueToStringEx
// DEMANGLED: AlibabaCloud::OSS::Json::valueToString(long long)  (220 B)

// ADDRESS: 0x0033e1a0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13valueToStringEy
// DEMANGLED: AlibabaCloud::OSS::Json::valueToString(unsigned long long)  (120 B)

// ADDRESS: 0x0033e260
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12_GLOBAL__N_113valueToStringEdbj
// DEMANGLED: AlibabaCloud::OSS::Json::(anonymous namespace)::valueToString(double, bool, unsigned int)  (428 B)

// ADDRESS: 0x0033e488
// SYMBOL: _ZN12AlibabaCloud3OSS4JsonL24isAnyCharRequiredQuotingEPKcj
// DEMANGLED: AlibabaCloud::OSS::Json::isAnyCharRequiredQuoting(char const*, unsigned int)  (132 B)

// ADDRESS: 0x0033f2cc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StyledWriter15writeArrayValueERKNS1_5ValueE
// DEMANGLED: AlibabaCloud::OSS::Json::StyledWriter::writeArrayValue(AlibabaCloud::OSS::Json::Value const&)  (572 B)

// ADDRESS: 0x0033f760
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StyledWriter8unindentEv
// DEMANGLED: AlibabaCloud::OSS::Json::StyledWriter::unindent()  (100 B)

// ADDRESS: 0x0033fe94
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18StyledStreamWriter15writeArrayValueERKNS1_5ValueE
// DEMANGLED: AlibabaCloud::OSS::Json::StyledStreamWriter::writeArrayValue(AlibabaCloud::OSS::Json::Value const&)  (608 B)

// ADDRESS: 0x003402ec
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18StyledStreamWriter8unindentEv
// DEMANGLED: AlibabaCloud::OSS::Json::StyledStreamWriter::unindent()  (116 B)

// ADDRESS: 0x00340a64
// SYMBOL: _ZN12AlibabaCloud3OSS4Json23BuiltStyledStreamWriter15writeArrayValueERKNS1_5ValueE
// DEMANGLED: AlibabaCloud::OSS::Json::BuiltStyledStreamWriter::writeArrayValue(AlibabaCloud::OSS::Json::Value const&)  (760 B)

// ADDRESS: 0x00340f84
// SYMBOL: _ZN12AlibabaCloud3OSS4Json23BuiltStyledStreamWriter8unindentEv
// DEMANGLED: AlibabaCloud::OSS::Json::BuiltStyledStreamWriter::unindent()  (116 B)
