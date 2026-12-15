/* Auto-scaffolded TU skeleton from STT_FILE 'json_writer.cpp'
 * Total: 115 funcs (19,212 B), unmatched: 88 funcs
 * LIBRARY audit 2026-12-15 (lane 13, dry-run re-verified):
 * third-party jsoncpp (vendored in aliyun-oss-cpp-sdk) Json::
 * writers + emitted std::* weak helpers (unique_ptr/tuple/get/
 * moves from StreamWriterBuilder). Only 6 writer-range bodies are
 * bound today, all kind=LIBRARY note 'jsoncpp (embedded in
 * aliyun-oss-cpp-sdk)': 5 in src/firmwareexe/lib_batch9_jsoncpp.cpp
 * (Writer/StreamWriter/Factory dtors, StreamWriterBuilder::
 * operator[], Writer C1, StreamWriter::Factory C1 @0x2c304c..
 * 0x2c6a78) and valueToQuotedString/StyledWriter::writeWithIndent
 * etc. in lib_batch8_jsoncpp.cpp (-O0 -std=gnu++11, dry-run 59
 * matched/2110 B, 0 hits on the 88 VAs below). The 88 VAs here
 * (0x2c24f4..0x2c7000) have no toml row and no emitting TU yet:
 * lib_batch7/8/9_jsoncpp.cpp + jsoncpp.cpp dry-runs at their -O0
 * flags emit 0 of them (jsoncpp.cpp covers only the FastWriter
 * prologue @0x2c30e4..0x2c3114, not in this inventory). Recording
 * them needs the pinned aliyun-oss-cpp-sdk submodule (currently
 * uninitialized/empty) compiled at -O0 -std=gnu++11 --fno-exceptions
 * via a toml-scoped `match-lib --apply` (note 'jsoncpp (embedded
 * in aliyun-oss-cpp-sdk)'), never FUNCTION. Inventory only. */

// ADDRESS: 0x002c24f4
// SYMBOL: _ZN4JsonL12uintToStringEyRPc
// DEMANGLED: Json::uintToString(unsigned long long, char*&)  (106 B)

// ADDRESS: 0x002c2560
// SYMBOL: _ZN4Json13valueToStringEx
// DEMANGLED: Json::valueToString(long long)  (254 B)

// ADDRESS: 0x002c2660
// SYMBOL: _ZN4Json13valueToStringEy
// DEMANGLED: Json::valueToString(unsigned long long)  (134 B)

// ADDRESS: 0x002c2730
// SYMBOL: _ZN4Json12_GLOBAL__N_113valueToStringEdbjNS_13PrecisionTypeE
// DEMANGLED: Json::(anonymous namespace)::valueToString(double, bool, unsigned int, Json::PrecisionType)  (634 B)

// ADDRESS: 0x002c29ac
// SYMBOL: _ZN4Json13valueToStringEdjNS_13PrecisionTypeE
// DEMANGLED: Json::valueToString(double, unsigned int, Json::PrecisionType)  (44 B)

// ADDRESS: 0x002c29d8
// SYMBOL: _ZN4Json13valueToStringEb
// DEMANGLED: Json::valueToString(bool)  (94 B)

// ADDRESS: 0x002c2a38
// SYMBOL: _ZN4JsonL24isAnyCharRequiredQuotingEPKcj
// DEMANGLED: Json::isAnyCharRequiredQuoting(char const*, unsigned int)  (130 B)

// ADDRESS: 0x002c2abc
// SYMBOL: _ZN4JsonL15utf8ToCodepointERPKcS1_
// DEMANGLED: Json::utf8ToCodepoint(char const*&, char const*)  (342 B)

// ADDRESS: 0x002c2c14
// SYMBOL: _ZN4JsonL10toHex16BitEj
// DEMANGLED: Json::toHex16Bit(unsigned int)  (200 B)

// ADDRESS: 0x002c2cdc
// SYMBOL: _ZN4JsonL20valueToQuotedStringNEPKcj
// DEMANGLED: Json::valueToQuotedStringN(char const*, unsigned int)  (844 B)

// ADDRESS: 0x002c3094
// SYMBOL: _ZN4Json10FastWriterC1Ev
// DEMANGLED: Json::FastWriter::FastWriter()  (80 B)

// ADDRESS: 0x002c312c
// SYMBOL: _ZN4Json10FastWriter5writeERKNS_5ValueE
// DEMANGLED: Json::FastWriter::write(Json::Value const&)  (76 B)

// ADDRESS: 0x002c3178
// SYMBOL: _ZN4Json10FastWriter10writeValueERKNS_5ValueE
// DEMANGLED: Json::FastWriter::writeValue(Json::Value const&)  (872 B)

// ADDRESS: 0x002c34e0
// SYMBOL: _ZN4Json12StyledWriterC1Ev
// DEMANGLED: Json::StyledWriter::StyledWriter()  (124 B)

// ADDRESS: 0x002c355c
// SYMBOL: _ZN4Json12StyledWriter5writeERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::write(Json::Value const&)  (96 B)

// ADDRESS: 0x002c35bc
// SYMBOL: _ZN4Json12StyledWriter10writeValueERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::writeValue(Json::Value const&)  (1156 B)

// ADDRESS: 0x002c3a40
// SYMBOL: _ZN4Json12StyledWriter15writeArrayValueERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::writeArrayValue(Json::Value const&)  (650 B)

// ADDRESS: 0x002c3ccc
// SYMBOL: _ZN4Json12StyledWriter16isMultilineArrayERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::isMultilineArray(Json::Value const&)  (320 B)

// ADDRESS: 0x002c3e0c
// SYMBOL: _ZN4Json12StyledWriter9pushValueERKSs
// DEMANGLED: Json::StyledWriter::pushValue(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (52 B)

// ADDRESS: 0x002c3e40
// SYMBOL: _ZN4Json12StyledWriter11writeIndentEv
// DEMANGLED: Json::StyledWriter::writeIndent()  (114 B)

// ADDRESS: 0x002c3ed8
// SYMBOL: _ZN4Json12StyledWriter6indentEv
// DEMANGLED: Json::StyledWriter::indent()  (110 B)

// ADDRESS: 0x002c3f48
// SYMBOL: _ZN4Json12StyledWriter8unindentEv
// DEMANGLED: Json::StyledWriter::unindent()  (98 B)

// ADDRESS: 0x002c3fac
// SYMBOL: _ZN4Json12StyledWriter23writeCommentBeforeValueERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::writeCommentBeforeValue(Json::Value const&)  (330 B)

// ADDRESS: 0x002c40f8
// SYMBOL: _ZN4Json12StyledWriter32writeCommentAfterValueOnSameLineERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::writeCommentAfterValueOnSameLine(Json::Value const&)  (226 B)

// ADDRESS: 0x002c41dc
// SYMBOL: _ZN4Json12StyledWriter18hasCommentForValueERKNS_5ValueE
// DEMANGLED: Json::StyledWriter::hasCommentForValue(Json::Value const&)  (64 B)

// ADDRESS: 0x002c421c
// SYMBOL: _ZN4Json18StyledStreamWriterC2ESs
// DEMANGLED: Json::StyledStreamWriter::StyledStreamWriter(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (106 B)

// ADDRESS: 0x002c4288
// SYMBOL: _ZN4Json18StyledStreamWriter5writeERSoRKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::write(std::basic_ostream<char, std::char_traits<char> >&, Json::Value const&)  (138 B)

// ADDRESS: 0x002c4314
// SYMBOL: _ZN4Json18StyledStreamWriter10writeValueERKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::writeValue(Json::Value const&)  (1162 B)

// ADDRESS: 0x002c47a0
// SYMBOL: _ZN4Json18StyledStreamWriter15writeArrayValueERKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::writeArrayValue(Json::Value const&)  (686 B)

// ADDRESS: 0x002c4a50
// SYMBOL: _ZN4Json18StyledStreamWriter16isMultilineArrayERKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::isMultilineArray(Json::Value const&)  (318 B)

// ADDRESS: 0x002c4b90
// SYMBOL: _ZN4Json18StyledStreamWriter9pushValueERKSs
// DEMANGLED: Json::StyledStreamWriter::pushValue(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (54 B)

// ADDRESS: 0x002c4bf0
// SYMBOL: _ZN4Json18StyledStreamWriter15writeWithIndentERKSs
// DEMANGLED: Json::StyledStreamWriter::writeWithIndent(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (64 B)

// ADDRESS: 0x002c4c50
// SYMBOL: _ZN4Json18StyledStreamWriter8unindentEv
// DEMANGLED: Json::StyledStreamWriter::unindent()  (114 B)

// ADDRESS: 0x002c4cc4
// SYMBOL: _ZN4Json18StyledStreamWriter23writeCommentBeforeValueERKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::writeCommentBeforeValue(Json::Value const&)  (344 B)

// ADDRESS: 0x002c4e1c
// SYMBOL: _ZN4Json18StyledStreamWriter32writeCommentAfterValueOnSameLineERKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::writeCommentAfterValueOnSameLine(Json::Value const&)  (180 B)

// ADDRESS: 0x002c4ed0
// SYMBOL: _ZN4Json18StyledStreamWriter18hasCommentForValueERKNS_5ValueE
// DEMANGLED: Json::StyledStreamWriter::hasCommentForValue(Json::Value const&)  (64 B)

// ADDRESS: 0x002c4f10
// SYMBOL: _ZN4Json23BuiltStyledStreamWriterC1ESsNS_12CommentStyle4EnumESsSsSsbjNS_13PrecisionTypeE
// DEMANGLED: Json::BuiltStyledStreamWriter::BuiltStyledStreamWriter(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, Json::CommentStyle::Enum, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, bool, unsigned int, Json::PrecisionType)  (244 B)

// ADDRESS: 0x002c5004
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter5writeERKNS_5ValueEPSo
// DEMANGLED: Json::BuiltStyledStreamWriter::write(Json::Value const&, std::basic_ostream<char, std::char_traits<char> >*)  (154 B)

// ADDRESS: 0x002c50a0
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter10writeValueERKNS_5ValueE
// DEMANGLED: Json::BuiltStyledStreamWriter::writeValue(Json::Value const&)  (1098 B)

// ADDRESS: 0x002c54ec
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter15writeArrayValueERKNS_5ValueE
// DEMANGLED: Json::BuiltStyledStreamWriter::writeArrayValue(Json::Value const&)  (836 B)

// ADDRESS: 0x002c5830
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter16isMultilineArrayERKNS_5ValueE
// DEMANGLED: Json::BuiltStyledStreamWriter::isMultilineArray(Json::Value const&)  (332 B)

// ADDRESS: 0x002c597c
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter9pushValueERKSs
// DEMANGLED: Json::BuiltStyledStreamWriter::pushValue(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (58 B)

// ADDRESS: 0x002c59b8
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter11writeIndentEv
// DEMANGLED: Json::BuiltStyledStreamWriter::writeIndent()  (62 B)

// ADDRESS: 0x002c59f8
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter15writeWithIndentERKSs
// DEMANGLED: Json::BuiltStyledStreamWriter::writeWithIndent(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (70 B)

// ADDRESS: 0x002c5a60
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter8unindentEv
// DEMANGLED: Json::BuiltStyledStreamWriter::unindent()  (114 B)

// ADDRESS: 0x002c5ad4
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter23writeCommentBeforeValueERKNS_5ValueE
// DEMANGLED: Json::BuiltStyledStreamWriter::writeCommentBeforeValue(Json::Value const&)  (360 B)

// ADDRESS: 0x002c5c3c
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter32writeCommentAfterValueOnSameLineERKNS_5ValueE
// DEMANGLED: Json::BuiltStyledStreamWriter::writeCommentAfterValueOnSameLine(Json::Value const&)  (216 B)

// ADDRESS: 0x002c5d14
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter18hasCommentForValueERKNS_5ValueE
// DEMANGLED: Json::BuiltStyledStreamWriter::hasCommentForValue(Json::Value const&)  (64 B)

// ADDRESS: 0x002c5e08
// SYMBOL: _ZN4Json19StreamWriterBuilderC2Ev
// DEMANGLED: Json::StreamWriterBuilder::StreamWriterBuilder()  (84 B)

// ADDRESS: 0x002c5e5c
// SYMBOL: _ZN4Json19StreamWriterBuilderD1Ev
// DEMANGLED: Json::StreamWriterBuilder::~StreamWriterBuilder()  (60 B)

// ADDRESS: 0x002c5eb8
// SYMBOL: _ZNK4Json19StreamWriterBuilder15newStreamWriterEv
// DEMANGLED: Json::StreamWriterBuilder::newStreamWriter() const  (1064 B)

// ADDRESS: 0x002c62e0
// SYMBOL: _ZN4JsonL18getValidWriterKeysEPSt3setISsSt4lessISsESaISsEE
// DEMANGLED: Json::getValidWriterKeys(std::set<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >*)  (680 B)

// ADDRESS: 0x002c6588
// SYMBOL: _ZNK4Json19StreamWriterBuilder8validateEPNS_5ValueE
// DEMANGLED: Json::StreamWriterBuilder::validate(Json::Value*) const  (296 B)

// ADDRESS: 0x002c66d0
// SYMBOL: _ZN4Json19StreamWriterBuilder11setDefaultsEPNS_5ValueE
// DEMANGLED: Json::StreamWriterBuilder::setDefaults(Json::Value*)  (482 B)

// ADDRESS: 0x002c68b4
// SYMBOL: _ZN4Json11writeStringERKNS_12StreamWriter7FactoryERKNS_5ValueE
// DEMANGLED: Json::writeString(Json::StreamWriter::Factory const&, Json::Value const&)  (146 B)

// ADDRESS: 0x002c6948
// SYMBOL: _ZN4JsonlsERSoRKNS_5ValueE
// DEMANGLED: Json::operator<<(std::basic_ostream<char, std::char_traits<char> >&, Json::Value const&)  (126 B)

// ADDRESS: 0x002c6a28
// SYMBOL: _ZSt5isnand
// DEMANGLED: std::isnan(double)  (46 B)

// ADDRESS: 0x002c6a98
// SYMBOL: _ZN4Json16fixNumericLocaleIN9__gnu_cxx17__normal_iteratorIPcSsEEEET_S5_S5_
// DEMANGLED: __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > Json::fixNumericLocale<__gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(__gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >)  (88 B)

// ADDRESS: 0x002c6af0
// SYMBOL: _ZN4Json16fixZerosInTheEndIN9__gnu_cxx17__normal_iteratorIPcSsEEEET_S5_S5_
// DEMANGLED: __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > Json::fixZerosInTheEnd<__gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(__gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >)  (184 B)

// ADDRESS: 0x002c6c08
// SYMBOL: _ZSt7forwardIRPN4Json12StreamWriterEEOT_RNSt16remove_referenceIS4_E4typeE
// DEMANGLED: Json::StreamWriter*& std::forward<Json::StreamWriter*&>(std::remove_reference<Json::StreamWriter*&>::type&)  (20 B)

// ADDRESS: 0x002c6c1c
// SYMBOL: _ZSt7forwardISt14default_deleteIN4Json12StreamWriterEEEOT_RNSt16remove_referenceIS4_E4typeE
// DEMANGLED: std::default_delete<Json::StreamWriter>&& std::forward<std::default_delete<Json::StreamWriter> >(std::remove_reference<std::default_delete<Json::StreamWriter> >::type&)  (20 B)

// ADDRESS: 0x002c6c30
// SYMBOL: _ZNSt10_Head_baseILj1ESt14default_deleteIN4Json12StreamWriterEELb1EEC1IS3_EEOT_
// DEMANGLED: std::_Head_base<1u, std::default_delete<Json::StreamWriter>, true>::_Head_base<std::default_delete<Json::StreamWriter> >(std::default_delete<Json::StreamWriter>&&)  (26 B)

// ADDRESS: 0x002c6c4c
// SYMBOL: _ZNSt11_Tuple_implILj1EJSt14default_deleteIN4Json12StreamWriterEEEEC1IS3_JEvEEOT_DpOT0_
// DEMANGLED: std::_Tuple_impl<1u, std::default_delete<Json::StreamWriter> >::_Tuple_impl<std::default_delete<Json::StreamWriter>, , void>(std::default_delete<Json::StreamWriter>&&)  (42 B)

// ADDRESS: 0x002c6c78
// SYMBOL: _ZNSt10_Head_baseILj0EPN4Json12StreamWriterELb0EEC2IRS2_EEOT_
// DEMANGLED: std::_Head_base<0u, Json::StreamWriter*, false>::_Head_base<Json::StreamWriter*&>(Json::StreamWriter*&)  (34 B)

// ADDRESS: 0x002c6c9c
// SYMBOL: _ZNSt11_Tuple_implILj0EIPN4Json12StreamWriterESt14default_deleteIS1_EEEC2IRS2_IS4_EvEEOT_DpOT0_
// DEMANGLED: std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >::_Tuple_impl<Json::StreamWriter*<std::default_delete<Json::StreamWriter> >&, void>(Json::StreamWriter*<std::default_delete<Json::StreamWriter> >&, (void&&)...)  (56 B)

// ADDRESS: 0x002c6cd4
// SYMBOL: _ZNSt5tupleIJPN4Json12StreamWriterESt14default_deleteIS1_EEEC2IRS2_S4_vEEOT_OT0_
// DEMANGLED: std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> >::tuple<Json::StreamWriter*&, std::default_delete<Json::StreamWriter>, void>(Json::StreamWriter*&, std::default_delete<Json::StreamWriter>&&)  (50 B)

// ADDRESS: 0x002c6d08
// SYMBOL: _ZNSt10unique_ptrIN4Json12StreamWriterESt14default_deleteIS1_EEC1EPS1_
// DEMANGLED: std::unique_ptr<Json::StreamWriter, std::default_delete<Json::StreamWriter> >::unique_ptr(Json::StreamWriter*)  (34 B)

// ADDRESS: 0x002c6d2c
// SYMBOL: _ZNSt10_Head_baseILj0EPN4Json12StreamWriterELb0EE7_M_headERS3_
// DEMANGLED: std::_Head_base<0u, Json::StreamWriter*, false>::_M_head(std::_Head_base<0u, Json::StreamWriter*, false>&)  (20 B)

// ADDRESS: 0x002c6d40
// SYMBOL: _ZNSt11_Tuple_implILj0EJPN4Json12StreamWriterESt14default_deleteIS1_EEE7_M_headERS5_
// DEMANGLED: std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >::_M_head(std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >&)  (26 B)

// ADDRESS: 0x002c6d5c
// SYMBOL: _ZSt12__get_helperILj0EPN4Json12StreamWriterEJSt14default_deleteIS1_EEENSt9__add_refIT0_E4typeERSt11_Tuple_implIXT_EJS6_DpT1_EE
// DEMANGLED: std::__add_ref<Json::StreamWriter*>::type std::__get_helper<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >(std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >&)  (24 B)

// ADDRESS: 0x002c6d74
// SYMBOL: _ZSt3getILj0EJPN4Json12StreamWriterESt14default_deleteIS1_EEENSt9__add_refINSt13tuple_elementIXT_ESt5tupleIJDpT0_EEE4typeEE4typeERSA_
// DEMANGLED: std::__add_ref<std::tuple_element<0u, std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> > >::type>::type std::get<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >(std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> >&)  (26 B)

// ADDRESS: 0x002c6d90
// SYMBOL: _ZNSt10unique_ptrIN4Json12StreamWriterESt14default_deleteIS1_EED1Ev
// DEMANGLED: std::unique_ptr<Json::StreamWriter, std::default_delete<Json::StreamWriter> >::~unique_ptr()  (62 B)

// ADDRESS: 0x002c6dd0
// SYMBOL: _ZNKSt10unique_ptrIN4Json12StreamWriterESt14default_deleteIS1_EEptEv
// DEMANGLED: std::unique_ptr<Json::StreamWriter, std::default_delete<Json::StreamWriter> >::operator->() const  (24 B)

// ADDRESS: 0x002c6de8
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPcSsEC1ERKS1_
// DEMANGLED: __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >::__normal_iterator(char* const&)  (30 B)

// ADDRESS: 0x002c6e08
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPcSsEmiEi
// DEMANGLED: __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >::operator-(int) const  (48 B)

// ADDRESS: 0x002c6e58
// SYMBOL: _ZNSt10_Head_baseILj1ESt14default_deleteIN4Json12StreamWriterEELb1EE7_M_headERS4_
// DEMANGLED: std::_Head_base<1u, std::default_delete<Json::StreamWriter>, true>::_M_head(std::_Head_base<1u, std::default_delete<Json::StreamWriter>, true>&)  (20 B)

// ADDRESS: 0x002c6e6c
// SYMBOL: _ZNSt11_Tuple_implILj1EJSt14default_deleteIN4Json12StreamWriterEEEE7_M_headERS4_
// DEMANGLED: std::_Tuple_impl<1u, std::default_delete<Json::StreamWriter> >::_M_head(std::_Tuple_impl<1u, std::default_delete<Json::StreamWriter> >&)  (24 B)

// ADDRESS: 0x002c6e84
// SYMBOL: _ZSt12__get_helperILj1ESt14default_deleteIN4Json12StreamWriterEEJEENSt9__add_refIT0_E4typeERSt11_Tuple_implIXT_EJS5_DpT1_EE
// DEMANGLED: std::__add_ref<std::default_delete<Json::StreamWriter> >::type std::__get_helper<1u, std::default_delete<Json::StreamWriter>>(std::_Tuple_impl<1u, std::default_delete<Json::StreamWriter>>&)  (24 B)

// ADDRESS: 0x002c6e9c
// SYMBOL: _ZSt3getILj1EIPN4Json12StreamWriterESt14default_deleteIS1_EEENSt9__add_refINSt13tuple_elementIXT_ESt5tupleIIDpT0_EEE4typeEE4typeERSA_
// DEMANGLED: std::__add_ref<std::tuple_element<1u, std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> > >::type>::type std::get<1u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >(std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> >&)  (24 B)

// ADDRESS: 0x002c6eb4
// SYMBOL: _ZNSt10unique_ptrIN4Json12StreamWriterESt14default_deleteIS1_EE11get_deleterEv
// DEMANGLED: std::unique_ptr<Json::StreamWriter, std::default_delete<Json::StreamWriter> >::get_deleter()  (26 B)

// ADDRESS: 0x002c6ed0
// SYMBOL: _ZNKSt14default_deleteIN4Json12StreamWriterEEclEPS1_
// DEMANGLED: std::default_delete<Json::StreamWriter>::operator()(Json::StreamWriter*) const  (34 B)

// ADDRESS: 0x002c6ef4
// SYMBOL: _ZNSt10_Head_baseILj0EPN4Json12StreamWriterELb0EE7_M_headERKS3_
// DEMANGLED: std::_Head_base<0u, Json::StreamWriter*, false>::_M_head(std::_Head_base<0u, Json::StreamWriter*, false> const&)  (20 B)

// ADDRESS: 0x002c6f08
// SYMBOL: _ZNSt11_Tuple_implILj0EJPN4Json12StreamWriterESt14default_deleteIS1_EEE7_M_headERKS5_
// DEMANGLED: std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >::_M_head(std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> > const&)  (26 B)

// ADDRESS: 0x002c6f24
// SYMBOL: _ZSt12__get_helperILj0EPN4Json12StreamWriterEISt14default_deleteIS1_EEENSt11__add_c_refIT0_E4typeERKSt11_Tuple_implIXT_EIS6_DpT1_EE
// DEMANGLED: std::__add_c_ref<Json::StreamWriter*>::type std::__get_helper<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >(std::_Tuple_impl<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> > const&)  (24 B)

// ADDRESS: 0x002c6f3c
// SYMBOL: _ZSt3getILj0EIPN4Json12StreamWriterESt14default_deleteIS1_EEENSt11__add_c_refINSt13tuple_elementIXT_ESt5tupleIIDpT0_EEE4typeEE4typeERKSA_
// DEMANGLED: std::__add_c_ref<std::tuple_element<0u, std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> > >::type>::type std::get<0u, Json::StreamWriter*, std::default_delete<Json::StreamWriter> >(std::tuple<Json::StreamWriter*, std::default_delete<Json::StreamWriter> > const&)  (26 B)

// ADDRESS: 0x002c6f58
// SYMBOL: _ZNKSt10unique_ptrIN4Json12StreamWriterESt14default_deleteIS1_EE3getEv
// DEMANGLED: std::unique_ptr<Json::StreamWriter, std::default_delete<Json::StreamWriter> >::get() const  (28 B)

// ADDRESS: 0x002c6f74
// SYMBOL: _ZN4Json23BuiltStyledStreamWriterD1Ev
// DEMANGLED: Json::BuiltStyledStreamWriter::~BuiltStyledStreamWriter()  (108 B)

// ADDRESS: 0x002c7000
// SYMBOL: _ZN4Json12StyledWriterD2Ev
// DEMANGLED: Json::StyledWriter::~StyledWriter()  (80 B)
