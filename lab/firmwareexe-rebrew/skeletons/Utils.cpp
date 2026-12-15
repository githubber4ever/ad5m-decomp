/* Auto-scaffolded TU skeleton from STT_FILE 'Utils.cpp'
 * Total: 164 funcs (33,942 B), unmatched: 39 funcs
 * Canonical layout: ::Utils (-O2, _ZN5Utils...):
 * src/firmwareexe/ff_batch10_utils.cpp (9 anchored bodies).
 * ff_batch8_o0_extra.cpp ffsdk::Utils (-O0, _ZN5ffsdk5Utils...
 * leftTrim/rightTrim/trim @0x27aebc..) is a DISTINCT class/TU;
 * do not merge across the flag boundary. Skeleton-only members
 * split(boost)/createThread/killall/system @0x217060.. stay here
 * (see ff_batch10_utils.cpp header). Inventory only.
 * LIBRARY audit 2026-12-15: ::Utils bodies (split/createThread/
 * killall/system @0x217060..) are first-party FUNCTION; the
 * interleaved boost::* regex clones (perl_matcher/regex_search/
 * basic_regex @0x32bdc..0x1d714) and std::* string/vector helpers
 * (incl. _M_dispose.part.2 @0x216ad4) are LIBRARY -- boost 1.58.0
 * (dynamically linked, DEPENDENCIES.md; weak copies emitted here)
 * resp. 'libstdc++ (GCC 4.9.4)', never FUNCTION. No toml rows for
 * the unmatched below; recording needs toml-scoped
 * `match-lib --apply` against Boost 1.58 / libstdc++.a probes.
 * Inventory only. */

// ADDRESS: FIRMWAREEXE 0x00032bdc
// SYMBOL: _ZNK5boost10shared_ptrINS_20regex_traits_wrapperINS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEEEEdeEv.isra.56.part.57
// DEMANGLED: boost::shared_ptr<boost::regex_traits_wrapper<boost::regex_traits<char, boost::cpp_regex_traits<char> > > >::operator*() const [clone .isra.56] [clone .part.57]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032bfc
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE15get_first_stateEv.part.60
// DEMANGLED: boost::basic_regex<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::get_first_state() const [clone .part.60]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032c5c
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE7get_mapEv.part.72
// DEMANGLED: boost::basic_regex<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::get_map() const [clone .part.72]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032c7c
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE11can_be_nullEv.part.74
// DEMANGLED: boost::basic_regex<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::can_be_null() const [clone .part.74]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032c9c
// SYMBOL: _ZNK5boost10shared_ptrIKNS_9re_detail31cpp_regex_traits_implementationIcEEEptEv.isra.75.part.76
// DEMANGLED: boost::shared_ptr<boost::re_detail::cpp_regex_traits_implementation<char> const>::operator->() const [clone .isra.75] [clone .part.76]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032cbc
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE9set_firstES5_jb.part.79
// DEMANGLED: boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >::set_first(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, unsigned int, bool) [clone .part.79]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032cdc
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE8get_dataEv.part.98
// DEMANGLED: boost::basic_regex<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::get_data() const [clone .part.98]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00216ad4
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.2
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.2]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00217060
// SYMBOL: _ZN5Utils5splitERKSsRKN5boost11basic_regexIcNS2_12regex_traitsIcNS2_16cpp_regex_traitsIcEEEEEEb
// DEMANGLED: Utils::split(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, boost::basic_regex<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > > const&, bool)  (1160 B)

// ADDRESS: FIRMWAREEXE 0x002174e8
// SYMBOL: _ZN5Utils12createThreadEPmPFPvS1_ES1_j
// DEMANGLED: Utils::createThread(unsigned long*, void* (*)(void*), void*, unsigned int)  (752 B)

// ADDRESS: FIRMWAREEXE 0x002177d8
// SYMBOL: _ZN5Utils7killallERKSs
// DEMANGLED: Utils::killall(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1872 B)

// ADDRESS: FIRMWAREEXE 0x00217f28
// SYMBOL: _ZN5Utils6systemERKSs
// DEMANGLED: Utils::system(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1454 B)

// ADDRESS: FIRMWAREEXE 0x002194d4
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEED2Ev
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::~perl_matcher()  (274 B)

// ADDRESS: FIRMWAREEXE 0x00219ff8
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE19match_word_boundaryEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_word_boundary()  (394 B)

// ADDRESS: FIRMWAREEXE 0x0021a184
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE17match_within_wordEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_within_word()  (406 B)

// ADDRESS: FIRMWAREEXE 0x0021a31c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE16match_word_startEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_word_start()  (326 B)

// ADDRESS: FIRMWAREEXE 0x0021a464
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE14match_word_endEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_word_end()  (370 B)

// ADDRESS: FIRMWAREEXE 0x0021a86c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE8find_impEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::find_imp()  (1288 B)

// ADDRESS: FIRMWAREEXE 0x0021ad74
// SYMBOL: _ZN5boost12regex_searchIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEEEbT_SD_RNS_13match_resultsISD_T0_EERKNS_11basic_regexIT1_T2_EENS_15regex_constants12_match_flagsESD_
// DEMANGLED: bool boost::regex_search<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, char, boost::regex_traits<char, boost::cpp_regex_traits<char> > >(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >&, boost::basic_regex<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > > const&, boost::regex_constants::_match_flags, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >)  (488 B)

// ADDRESS: FIRMWAREEXE 0x0021af5c
// SYMBOL: _ZN5boost9re_detail16re_is_set_memberIN9__gnu_cxx17__normal_iteratorIPKcSsEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEjEET_SB_SB_PKNS0_11re_set_longIT2_EERKNS0_10regex_dataIT0_T1_EEb
// DEMANGLED: __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > boost::re_detail::re_is_set_member<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, char, boost::regex_traits<char, boost::cpp_regex_traits<char> >, unsigned int>(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, boost::re_detail::re_set_long<unsigned int> const*, boost::re_detail::regex_data<char, boost::regex_traits<char, boost::cpp_regex_traits<char> > > const&, bool)  (1374 B)

// ADDRESS: FIRMWAREEXE 0x0021b7d8
// SYMBOL: _ZNSt6vectorIN5boost9re_detail14recursion_infoINS0_13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS0_9sub_matchIS8_EEEEEEESaISD_EE19_M_emplace_back_auxIISD_EEEvDpOT_
// DEMANGLED: void std::vector<boost::re_detail::recursion_info<boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > >, std::allocator<boost::re_detail::recursion_info<boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > > > >::_M_emplace_back_aux<boost::re_detail::recursion_info<boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > > >(boost::re_detail::recursion_info<boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > >&&)  (930 B)

// ADDRESS: FIRMWAREEXE 0x0021be98
// SYMBOL: _ZN5boost9re_detail11raise_errorINS_20regex_traits_wrapperINS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEEEEEvRKT_NS_15regex_constants10error_typeE
// DEMANGLED: void boost::re_detail::raise_error<boost::regex_traits_wrapper<boost::regex_traits<char, boost::cpp_regex_traits<char> > > >(boost::regex_traits_wrapper<boost::regex_traits<char, boost::cpp_regex_traits<char> > > const&, boost::regex_constants::error_type)  (256 B)

// ADDRESS: FIRMWAREEXE 0x0021bfd4
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE15match_recursionEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_recursion()  (1116 B)

// ADDRESS: FIRMWAREEXE 0x0021c430
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE13match_endmarkEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_endmark()  (732 B)

// ADDRESS: FIRMWAREEXE 0x0021c70c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE11match_matchEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_match()  (888 B)

// ADDRESS: FIRMWAREEXE 0x0021d53c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE17find_restart_wordEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::find_restart_word()  (384 B)

// ADDRESS: FIRMWAREEXE 0x0021d714
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE15match_startmarkEv
// DEMANGLED: boost::re_detail::perl_matcher<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, boost::regex_traits<char, boost::cpp_regex_traits<char> > >::match_startmark()  (1328 B)

// ADDRESS: FIRMWAREEXE 0x0027bac4
// SYMBOL: _ZSt9transformIN9__gnu_cxx17__normal_iteratorIPKcSsEENS1_IPcSsEEPFiiEET0_T_SA_S9_T1_
// DEMANGLED: __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > std::transform<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, int (*)(int)>(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, int (*)(int))  (104 B)

// ADDRESS: FIRMWAREEXE 0x0027bb4c
// SYMBOL: _ZNK5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE6prefixEv
// DEMANGLED: boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >::prefix() const  (42 B)

// ADDRESS: FIRMWAREEXE 0x0027bb78
// SYMBOL: _ZNK5boost9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEEcvSbIcT_T0_EISt11char_traitsIcESaIcEEEv
// DEMANGLED: boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::operator std::basic_string<char, std::char_traits<char>, std::allocator<char> ><std::char_traits<char>, std::allocator<char> >() const  (104 B)

// ADDRESS: FIRMWAREEXE 0x0027bc20
// SYMBOL: _ZNK5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE6suffixEv
// DEMANGLED: boost::match_results<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<boost::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >::suffix() const  (42 B)

// ADDRESS: FIRMWAREEXE 0x0027bc98
// SYMBOL: _ZNSsC2IN9__gnu_cxx17__normal_iteratorIPKcSsEEEET_S5_RKSaIcE
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<char> const&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x0027bd10
// SYMBOL: _ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPKcSsEEEEPcT_S6_RKSaIcE
// DEMANGLED: char* std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_S_construct<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<char> const&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x0027bd30
// SYMBOL: _ZN9__gnu_cxx13new_allocatorISsE9constructISsIRKSsEEEvPT_DpOT0_
// DEMANGLED: _ZN9__gnu_cxx13new_allocatorISsE9constructISsIRKSsEEEvPT_DpOT0_  (66 B)

// ADDRESS: FIRMWAREEXE 0x0027be38
// SYMBOL: _ZNSt16allocator_traitsISaISsEE7destroyISsEEvRS0_PT_
// DEMANGLED: void std::allocator_traits<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::destroy<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >(std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027be84
// SYMBOL: _ZNSs16_S_construct_auxIN9__gnu_cxx17__normal_iteratorIPKcSsEEEEPcT_S6_RKSaIcESt12__false_type
// DEMANGLED: char* std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_S_construct_aux<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<char> const&, std::__false_type)  (36 B)

// ADDRESS: FIRMWAREEXE 0x0027bf10
// SYMBOL: _ZN9__gnu_cxx13new_allocatorISsE7destroyISsEEvPT_
// DEMANGLED: void __gnu_cxx::new_allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >::destroy<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >(std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (22 B)

// ADDRESS: FIRMWAREEXE 0x0027bfc8
// SYMBOL: _ZN9__gnu_cxx17__is_null_pointerINS_17__normal_iteratorIPKcSsEEEEbT_
// DEMANGLED: bool __gnu_cxx::__is_null_pointer<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >)  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027bfdc
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyISt13move_iteratorIPSsES3_EET0_T_S6_S5_
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >* std::__uninitialized_copy<false>::__uninit_copy<std::move_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>(std::move_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>, std::move_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (124 B)
