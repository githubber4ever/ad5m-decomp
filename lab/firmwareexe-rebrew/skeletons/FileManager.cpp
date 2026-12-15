/* Auto-scaffolded TU skeleton from STT_FILE 'FileManager.cpp'
 * Total: 305 funcs (20,518 B), unmatched: 175 funcs
 * Canonical layout: src/firmwareexe/ff_batch8_ffsdk.cpp
 * ffsdk::FileManager (ctors/dtor); rename @0x2746b8 +
 * asyncCopyThread in ff_batch8_o0_extra.cpp (-O0 -std=gnu++11);
 * entryList @0x274c8c below still unmatched (the ffsdk.cpp
 * forwarder @0x273e74 is the distinct instance overload, already
 * bound RELOC; the static overload here has no anchored body).
 * Inventory only.
 * LIBRARY audit 2026-12-15: entryList @0x274c8c and other
 * ffsdk::FileManager/* bodies below are first-party FUNCTION
 * (bound copies in ff_batch8_ffsdk.cpp / ff_batch8_o0_extra.cpp
 * -O0 -std=gnu++11); the interleaved std::* weak helpers
 * (std::function/std::vector<_FileInfo>/__gnu_cxx iterators,
 * operator delete @0x2753a8, ~140 of the 175 unmatched) are
 * LIBRARY ('libstdc++ (GCC 4.9.4)'), never FUNCTION. No toml rows
 * for the unmatched below; recording needs toml-scoped
 * `match-lib --apply` (libstdc++.a dry-run 2026-12-15: 5 already
 * recorded, libgcc.a 0; template instantiations need a TU probe,
 * not archive byte pairs). Inventory only. */

// ADDRESS: FIRMWAREEXE 0x00274c8c
// SYMBOL: _ZN5ffsdk11FileManager9entryListERSt6vectorINS_8FileInfoESaIS2_EERKSsbbbS7_RKS1_ISsSaISsEE
// DEMANGLED: ffsdk::FileManager::entryList(std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, bool, bool, bool, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&)  (1326 B)

// ADDRESS: FIRMWAREEXE 0x002753a8
// SYMBOL: _ZdlPvS_
// DEMANGLED: operator delete(void*, void*)  (18 B)

// ADDRESS: FIRMWAREEXE 0x00275420
// SYMBOL: _ZNSt8functionIFviiEED2Ev
// DEMANGLED: std::function<void (int, int)>::~function()  (26 B)

// ADDRESS: FIRMWAREEXE 0x0027543c
// SYMBOL: _ZNSt8functionIFviEED2Ev
// DEMANGLED: std::function<void (int)>::~function()  (26 B)

// ADDRESS: FIRMWAREEXE 0x002754a0
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEED2Ev
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::~function()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00275738
// SYMBOL: _ZNSt15binary_functionIiivEC2Ev
// DEMANGLED: std::binary_function<int, int, void>::binary_function()  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027574c
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvIiiEEC2Ev
// DEMANGLED: std::_Maybe_unary_or_binary_function<void, int, int>::_Maybe_unary_or_binary_function()  (24 B)

// ADDRESS: FIRMWAREEXE 0x00275764
// SYMBOL: _ZNSt8functionIFviiEEC1Ev
// DEMANGLED: std::function<void (int, int)>::function()  (32 B)

// ADDRESS: FIRMWAREEXE 0x00275784
// SYMBOL: _ZNSt14unary_functionIivEC2Ev
// DEMANGLED: std::unary_function<int, void>::unary_function()  (20 B)

// ADDRESS: FIRMWAREEXE 0x00275798
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvJiEEC2Ev
// DEMANGLED: std::_Maybe_unary_or_binary_function<void, int>::_Maybe_unary_or_binary_function()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002757b0
// SYMBOL: _ZNSt8functionIFviEEC1Ev
// DEMANGLED: std::function<void (int)>::function()  (32 B)

// ADDRESS: FIRMWAREEXE 0x002757d0
// SYMBOL: _ZNSt8functionIFviiEEaSERKS1_
// DEMANGLED: std::function<void (int, int)>::operator=(std::function<void (int, int)> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x00275808
// SYMBOL: _ZNSt8functionIFviEEaSERKS1_
// DEMANGLED: std::function<void (int)>::operator=(std::function<void (int)> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x00275840
// SYMBOL: _ZNSt15binary_functionIiRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEvEC2Ev
// DEMANGLED: std::binary_function<int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&, void>::binary_function()  (20 B)

// ADDRESS: FIRMWAREEXE 0x00275854
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvJiRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEC1Ev
// DEMANGLED: std::_Maybe_unary_or_binary_function<void, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&>::_Maybe_unary_or_binary_function()  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027586c
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEC1Ev
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::function()  (32 B)

// ADDRESS: FIRMWAREEXE 0x002758ac
// SYMBOL: _ZNSt6vectorISsSaISsEEaSERKS1_
// DEMANGLED: std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::operator=(std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&)  (496 B)

// ADDRESS: FIRMWAREEXE 0x00275a9c
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEaSERKS8_
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::operator=(std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)> const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x00275ad4
// SYMBOL: _ZStplIcSt11char_traitsIcESaIcEESbIT_T0_T1_ERKS6_PKS3_
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::operator+<char, std::char_traits<char>, std::allocator<char> >(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, char const*)  (48 B)

// ADDRESS: FIRMWAREEXE 0x00275b48
// SYMBOL: _ZNKSt8functionIFviiEEcvbEv
// DEMANGLED: std::function<void (int, int)>::operator bool() const  (32 B)

// ADDRESS: FIRMWAREEXE 0x00275b7c
// SYMBOL: _ZNKSt8functionIFviiEEclEii
// DEMANGLED: std::function<void (int, int)>::operator()(int, int) const  (76 B)

// ADDRESS: FIRMWAREEXE 0x00275bc8
// SYMBOL: _ZNSt8functionIFviiEEC1EDn
// DEMANGLED: std::function<void (int, int)>::function(decltype(nullptr))  (34 B)

// ADDRESS: FIRMWAREEXE 0x00275bec
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE5clearEv
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::clear()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00275c08
// SYMBOL: _ZSt4moveIRN5ffsdk8FileInfoEEONSt16remove_referenceIT_E4typeEOS4_
// DEMANGLED: std::remove_reference<ffsdk::FileInfo&>::type&& std::move<ffsdk::FileInfo&>(ffsdk::FileInfo&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00275c1c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE9push_backEOS1_
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::push_back(ffsdk::FileInfo&&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x00275c3c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EEC1Ev
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::vector()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00275c58
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE3endEv
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::end()  (34 B)

// ADDRESS: FIRMWAREEXE 0x00275c7c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE5beginEv
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::begin()  (32 B)

// ADDRESS: FIRMWAREEXE 0x00275c9c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEC1IPS2_EERKNS0_IT_NS_11__enable_ifIXsrSt10__are_sameISB_SA_E7__valueES7_E6__typeEEE
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::__normal_iterator<ffsdk::FileInfo*>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, __gnu_cxx::__enable_if<std::__are_same<ffsdk::FileInfo*, ffsdk::FileInfo*>::__value, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::__type> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x00275cc0
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE6insertIN9__gnu_cxx17__normal_iteratorIPS1_S3_EEvEES8_NS6_IPKS1_S3_EET_SC_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::insert<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, void>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (112 B)

// ADDRESS: FIRMWAREEXE 0x00275d88
// SYMBOL: _ZNKSt6vectorISsSaISsEEixEj
// DEMANGLED: std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::operator[](unsigned int) const  (30 B)

// ADDRESS: FIRMWAREEXE 0x00275da8
// SYMBOL: _ZSt4sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEPFbRKS3_SA_EEvT_SD_T0_
// DEMANGLED: void std::sort<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&))  (36 B)

// ADDRESS: FIRMWAREEXE 0x00275dcc
// SYMBOL: _ZNSt8functionIFviiEEC1ERKS1_
// DEMANGLED: std::function<void (int, int)>::function(std::function<void (int, int)> const&)  (88 B)

// ADDRESS: FIRMWAREEXE 0x00275e24
// SYMBOL: _ZNSt8functionIFviEEC2ERKS1_
// DEMANGLED: std::function<void (int)>::function(std::function<void (int)> const&)  (88 B)

// ADDRESS: FIRMWAREEXE 0x00275e7c
// SYMBOL: _ZNKSt8functionIFviEEcvbEv
// DEMANGLED: std::function<void (int)>::operator bool() const  (32 B)

// ADDRESS: FIRMWAREEXE 0x00275e9c
// SYMBOL: _ZNSt6vectorISsSaISsEEC1ERKS1_
// DEMANGLED: std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::vector(std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > const&)  (150 B)

// ADDRESS: FIRMWAREEXE 0x00275f34
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEC2ERKS8_
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::function(std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)> const&)  (88 B)

// ADDRESS: FIRMWAREEXE 0x00275f8c
// SYMBOL: _ZNKSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEcvbEv
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::operator bool() const  (32 B)

// ADDRESS: FIRMWAREEXE 0x00275fac
// SYMBOL: _ZSt7forwardIRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEOT_RNSt16remove_referenceIS7_E4typeE
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const& std::forward<std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&>(std::remove_reference<std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00275fc0
// SYMBOL: _ZNKSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEclEiS6_
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::operator()(int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&) const  (72 B)

// ADDRESS: FIRMWAREEXE 0x002760a0
// SYMBOL: _ZNSt8functionIFviiEE4swapERS1_
// DEMANGLED: std::function<void (int, int)>::swap(std::function<void (int, int)>&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x002760e0
// SYMBOL: _ZNSt8functionIFviEE4swapERS1_
// DEMANGLED: std::function<void (int)>::swap(std::function<void (int)>&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x00276218
// SYMBOL: _ZNSt6vectorISsSaISsEE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKSsS1_EEEEPSsjT_S9_
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >* std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_allocate_and_copy<__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >(unsigned int, __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >)  (92 B)

// ADDRESS: FIRMWAREEXE 0x00276358
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEE4swapERS8_
// DEMANGLED: std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::swap(std::function<void (int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x00276398
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE15_M_erase_at_endEPS1_
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_erase_at_end(ffsdk::FileInfo*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x002763c8
// SYMBOL: _ZSt7forwardIN5ffsdk8FileInfoEEOT_RNSt16remove_referenceIS2_E4typeE
// DEMANGLED: ffsdk::FileInfo&& std::forward<ffsdk::FileInfo>(std::remove_reference<ffsdk::FileInfo>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002763dc
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE12emplace_backIJS1_EEEvDpOT_
// DEMANGLED: void std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::emplace_back<ffsdk::FileInfo>(ffsdk::FileInfo&&)  (82 B)

// ADDRESS: FIRMWAREEXE 0x00276430
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE12_Vector_implD1Ev
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_Vector_impl::~_Vector_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x00276448
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EEC1Ev
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_Vector_base()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00276464
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EED2Ev
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::~_Vector_base()  (64 B)

// ADDRESS: FIRMWAREEXE 0x002764a4
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002764b8
// SYMBOL: _ZSt8_DestroyIPN5ffsdk8FileInfoES1_EvT_S3_RSaIT0_E
// DEMANGLED: void std::_Destroy<ffsdk::FileInfo*, ffsdk::FileInfo>(ffsdk::FileInfo*, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo>&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x002764d4
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEC1ERKS3_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::__normal_iterator(ffsdk::FileInfo* const&)  (30 B)

// ADDRESS: FIRMWAREEXE 0x002764f4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEE4baseEv
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::base() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x00276508
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE6cbeginEv
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::cbegin() const  (40 B)

// ADDRESS: FIRMWAREEXE 0x00276530
// SYMBOL: _ZN9__gnu_cxxmiIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEENS_17__normal_iteratorIT_T0_E15difference_typeERKSB_SE_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::difference_type __gnu_cxx::operator-<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&, __gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&)  (56 B)

// ADDRESS: FIRMWAREEXE 0x00276568
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEplEi
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::operator+(int) const  (52 B)

// ADDRESS: FIRMWAREEXE 0x0027659c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE18_M_insert_dispatchIN9__gnu_cxx17__normal_iteratorIPS1_S3_EEEEvS8_T_S9_St12__false_type
// DEMANGLED: void std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_insert_dispatch<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, std::__false_type)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002765f0
// SYMBOL: _ZN9__gnu_cxx5__ops16__iter_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEENS0_15_Iter_comp_iterIT_EES9_
// DEMANGLED: __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> __gnu_cxx::__ops::__iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>(bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&))  (30 B)

// ADDRESS: FIRMWAREEXE 0x00276610
// SYMBOL: _ZSt6__sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
// DEMANGLED: void std::__sort<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (88 B)

// ADDRESS: FIRMWAREEXE 0x0027669c
// SYMBOL: _ZNSt12_Vector_baseISsSaISsEEC1EjRKS0_
// DEMANGLED: std::_Vector_base<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_Vector_base(unsigned int, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > const&)  (54 B)

// ADDRESS: FIRMWAREEXE 0x002767ec
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiiEEONSt16remove_referenceIT_E4typeEOS7_
// DEMANGLED: std::remove_reference<void (*&)(std::_Any_data const&, int, int)>::type&& std::move<void (*&)(std::_Any_data const&, int, int)>(void (*&)(std::_Any_data const&, int, int))  (20 B)

// ADDRESS: FIRMWAREEXE 0x00276800
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiiEEvRT_S6_
// DEMANGLED: void std::swap<void (*)(std::_Any_data const&, int, int)>(void (*&)(std::_Any_data const&, int, int), void (*&)(std::_Any_data const&, int, int))  (60 B)

// ADDRESS: FIRMWAREEXE 0x0027683c
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiEEONSt16remove_referenceIT_E4typeEOS7_
// DEMANGLED: std::remove_reference<void (*&)(std::_Any_data const&, int)>::type&& std::move<void (*&)(std::_Any_data const&, int)>(void (*&)(std::_Any_data const&, int))  (20 B)

// ADDRESS: FIRMWAREEXE 0x00276850
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiEEvRT_S6_
// DEMANGLED: void std::swap<void (*)(std::_Any_data const&, int)>(void (*&)(std::_Any_data const&, int), void (*&)(std::_Any_data const&, int))  (60 B)

// ADDRESS: FIRMWAREEXE 0x00276a44
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiRKSt6vectorIN5ffsdk8FileInfoESaIS5_EEEEONSt16remove_referenceIT_E4typeEOSE_
// DEMANGLED: std::remove_reference<void (*&)(std::_Any_data const&, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>::type&& std::move<void (*&)(std::_Any_data const&, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>(void (*&)(std::_Any_data const&, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&))  (20 B)

// ADDRESS: FIRMWAREEXE 0x00276a58
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiRKSt6vectorIN5ffsdk8FileInfoESaIS5_EEEEvRT_SD_
// DEMANGLED: void std::swap<void (*)(std::_Any_data const&, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&)>(void (*&)(std::_Any_data const&, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&), void (*&)(std::_Any_data const&, int, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > const&))  (60 B)

// ADDRESS: FIRMWAREEXE 0x00276a94
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE9constructIS1_IS1_EEEvRS2_PT_DpOT0_
// DEMANGLED: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE9constructIS1_IS1_EEEvRS2_PT_DpOT0_  (36 B)

// ADDRESS: FIRMWAREEXE 0x00276ab8
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE19_M_emplace_back_auxIJS1_EEEvDpOT_
// DEMANGLED: void std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_emplace_back_aux<ffsdk::FileInfo>(ffsdk::FileInfo&&)  (318 B)

// ADDRESS: FIRMWAREEXE 0x00276bf8
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE12_Vector_implC1Ev
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_Vector_impl::_Vector_impl()  (42 B)

// ADDRESS: FIRMWAREEXE 0x00276c24
// SYMBOL: _ZNSaIN5ffsdk8FileInfoEED2Ev
// DEMANGLED: std::allocator<ffsdk::FileInfo>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x00276c3c
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE13_M_deallocateEPS1_j
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_deallocate(ffsdk::FileInfo*, unsigned int)  (36 B)

// ADDRESS: FIRMWAREEXE 0x00276c60
// SYMBOL: _ZSt8_DestroyIPN5ffsdk8FileInfoEEvT_S3_
// DEMANGLED: void std::_Destroy<ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x00276c78
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEC1ERKS4_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::__normal_iterator(ffsdk::FileInfo const* const&)  (30 B)

// ADDRESS: FIRMWAREEXE 0x00276c98
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEE4baseEv
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo const*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::base() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x00276cac
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE15_M_range_insertIN9__gnu_cxx17__normal_iteratorIPS1_S3_EEEEvS8_T_S9_St20forward_iterator_tag
// DEMANGLED: void std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_range_insert<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, std::forward_iterator_tag)  (668 B)

// ADDRESS: FIRMWAREEXE 0x00276f5c
// SYMBOL: _ZN9__gnu_cxx5__ops15_Iter_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEC1ES7_
// DEMANGLED: __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>::_Iter_comp_iter(bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&))  (28 B)

// ADDRESS: FIRMWAREEXE 0x00276f78
// SYMBOL: _ZN9__gnu_cxxneIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
// DEMANGLED: bool __gnu_cxx::operator!=<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x00276fa8
// SYMBOL: _ZN9__gnu_cxxmiIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEENS_17__normal_iteratorIT_T0_E15difference_typeERKSA_SD_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::difference_type __gnu_cxx::operator-<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&)  (56 B)

// ADDRESS: FIRMWAREEXE 0x00276fe0
// SYMBOL: _ZSt16__introsort_loopIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiNS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_T1_
// DEMANGLED: void std::__introsort_loop<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (110 B)

// ADDRESS: FIRMWAREEXE 0x00277050
// SYMBOL: _ZSt22__final_insertion_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
// DEMANGLED: void std::__final_insertion_sort<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (110 B)

// ADDRESS: FIRMWAREEXE 0x002772e0
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIPSsS2_EET0_T_S4_S3_
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >* std::__uninitialized_copy<false>::__uninit_copy<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>(std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (94 B)

// ADDRESS: FIRMWAREEXE 0x00277340
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE9constructIS2_JS2_EEEvPT_DpOT0_
// DEMANGLED: void __gnu_cxx::new_allocator<ffsdk::FileInfo>::construct<ffsdk::FileInfo, ffsdk::FileInfo>(ffsdk::FileInfo*, ffsdk::FileInfo&&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x00277374
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE12_M_check_lenEjPKc
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_check_len(unsigned int, char const*) const  (142 B)

// ADDRESS: FIRMWAREEXE 0x00277404
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE11_M_allocateEj
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_allocate(unsigned int)  (40 B)

// ADDRESS: FIRMWAREEXE 0x0027742c
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE4sizeEv
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::size() const  (44 B)

// ADDRESS: FIRMWAREEXE 0x00277458
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPN5ffsdk8FileInfoES2_SaIS1_EET0_T_S5_S4_RT1_
// DEMANGLED: ffsdk::FileInfo* std::__uninitialized_move_if_noexcept_a<ffsdk::FileInfo*, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo> >(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo>&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x0027748c
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE7destroyIS1_EEvRS2_PT_
// DEMANGLED: void std::allocator_traits<std::allocator<ffsdk::FileInfo> >::destroy<ffsdk::FileInfo>(std::allocator<ffsdk::FileInfo>&, ffsdk::FileInfo*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002774a4
// SYMBOL: _ZNSaIN5ffsdk8FileInfoEEC1Ev
// DEMANGLED: std::allocator<ffsdk::FileInfo>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x002774bc
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEED1Ev
// DEMANGLED: __gnu_cxx::new_allocator<ffsdk::FileInfo>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x002774d0
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE10deallocateERS2_PS1_j
// DEMANGLED: std::allocator_traits<std::allocator<ffsdk::FileInfo> >::deallocate(std::allocator<ffsdk::FileInfo>&, ffsdk::FileInfo*, unsigned int)  (28 B)

// ADDRESS: FIRMWAREEXE 0x002774ec
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN5ffsdk8FileInfoEEEvT_S5_
// DEMANGLED: void std::_Destroy_aux<false>::__destroy<ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x0027751c
// SYMBOL: _ZSt8distanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt15iterator_traitsIT_E15difference_typeESA_SA_
// DEMANGLED: std::iterator_traits<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >::difference_type std::distance<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (38 B)

// ADDRESS: FIRMWAREEXE 0x00277544
// SYMBOL: _ZSt22__uninitialized_move_aIPN5ffsdk8FileInfoES2_SaIS1_EET0_T_S5_S4_RT1_
// DEMANGLED: ffsdk::FileInfo* std::__uninitialized_move_a<ffsdk::FileInfo*, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo> >(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo>&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x00277578
// SYMBOL: _ZSt13move_backwardIPN5ffsdk8FileInfoES2_ET0_T_S4_S3_
// DEMANGLED: ffsdk::FileInfo* std::move_backward<ffsdk::FileInfo*, ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002775a8
// SYMBOL: _ZSt4copyIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET0_T_SA_S9_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::copy<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (48 B)

// ADDRESS: FIRMWAREEXE 0x002775d8
// SYMBOL: _ZSt7advanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEjEvRT_T0_
// DEMANGLED: void std::advance<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, unsigned int>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >&, unsigned int)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002775fc
// SYMBOL: _ZSt22__uninitialized_copy_aIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES4_S3_ET0_T_SA_S9_RSaIT1_E
// DEMANGLED: ffsdk::FileInfo* std::__uninitialized_copy_a<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo*, ffsdk::FileInfo>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo>&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x00277620
// SYMBOL: _ZSt14__partial_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_T0_
// DEMANGLED: void std::__partial_sort<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (42 B)

// ADDRESS: FIRMWAREEXE 0x0027764c
// SYMBOL: _ZSt27__unguarded_partition_pivotIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEET_SG_SG_T0_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::__unguarded_partition_pivot<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (130 B)

// ADDRESS: FIRMWAREEXE 0x00277720
// SYMBOL: _ZSt16__insertion_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
// DEMANGLED: void std::__insertion_sort<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (242 B)

// ADDRESS: FIRMWAREEXE 0x00277814
// SYMBOL: _ZSt26__unguarded_insertion_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
// DEMANGLED: void std::__unguarded_insertion_sort<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (72 B)

// ADDRESS: FIRMWAREEXE 0x00277874
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIN9__gnu_cxx17__normal_iteratorIPKSsSt6vectorISsSaISsEEEEPSsEET0_T_SC_SB_
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >* std::__uninitialized_copy<false>::__uninit_copy<__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*>(__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x00277aa4
// SYMBOL: _ZSt10_ConstructISsJRSsEEvPT_DpOT0_
// DEMANGLED: void std::_Construct<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&>(std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x00277ae4
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE8max_sizeEv
// DEMANGLED: std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::max_size() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x00277b30
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE8allocateERS2_j
// DEMANGLED: std::allocator_traits<std::allocator<ffsdk::FileInfo> >::allocate(std::allocator<ffsdk::FileInfo>&, unsigned int)  (30 B)

// ADDRESS: FIRMWAREEXE 0x00277b50
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPN5ffsdk8FileInfoESt13move_iteratorIS2_EET0_T_
// DEMANGLED: std::move_iterator<ffsdk::FileInfo*> std::__make_move_if_noexcept_iterator<ffsdk::FileInfo*, std::move_iterator<ffsdk::FileInfo*> >(ffsdk::FileInfo*)  (30 B)

// ADDRESS: FIRMWAREEXE 0x00277b70
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPN5ffsdk8FileInfoEES3_S2_ET0_T_S6_S5_RSaIT1_E
// DEMANGLED: ffsdk::FileInfo* std::__uninitialized_copy_a<std::move_iterator<ffsdk::FileInfo*>, ffsdk::FileInfo*, ffsdk::FileInfo>(std::move_iterator<ffsdk::FileInfo*>, std::move_iterator<ffsdk::FileInfo*>, ffsdk::FileInfo*, std::allocator<ffsdk::FileInfo>&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x00277b94
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE7destroyIS2_EEvPT_
// DEMANGLED: void __gnu_cxx::new_allocator<ffsdk::FileInfo>::destroy<ffsdk::FileInfo>(ffsdk::FileInfo*)  (22 B)

// ADDRESS: FIRMWAREEXE 0x00277bac
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<ffsdk::FileInfo>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x00277bc0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE10deallocateEPS2_j
// DEMANGLED: __gnu_cxx::new_allocator<ffsdk::FileInfo>::deallocate(ffsdk::FileInfo*, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x00277bd8
// SYMBOL: _ZSt11__addressofIN5ffsdk8FileInfoEEPT_RS2_
// DEMANGLED: ffsdk::FileInfo* std::__addressof<ffsdk::FileInfo>(ffsdk::FileInfo&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00277bec
// SYMBOL: _ZSt8_DestroyIN5ffsdk8FileInfoEEvPT_
// DEMANGLED: void std::_Destroy<ffsdk::FileInfo>(ffsdk::FileInfo*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00277c00
// SYMBOL: _ZSt19__iterator_categoryIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt15iterator_traitsIT_E17iterator_categoryERKSA_
// DEMANGLED: std::iterator_traits<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >::iterator_category std::__iterator_category<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&)  (18 B)

// ADDRESS: FIRMWAREEXE 0x00277c14
// SYMBOL: _ZSt10__distanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt15iterator_traitsIT_E15difference_typeESA_SA_St26random_access_iterator_tag
// DEMANGLED: std::iterator_traits<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >::difference_type std::__distance<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, std::random_access_iterator_tag)  (38 B)

// ADDRESS: FIRMWAREEXE 0x00277c3c
// SYMBOL: _ZSt18make_move_iteratorIPN5ffsdk8FileInfoEESt13move_iteratorIT_ES4_
// DEMANGLED: std::move_iterator<ffsdk::FileInfo*> std::make_move_iterator<ffsdk::FileInfo*>(ffsdk::FileInfo*)  (30 B)

// ADDRESS: FIRMWAREEXE 0x00277c5c
// SYMBOL: _ZSt12__miter_baseIPN5ffsdk8FileInfoEENSt11_Miter_baseIT_E13iterator_typeES4_
// DEMANGLED: std::_Miter_base<ffsdk::FileInfo*>::iterator_type std::__miter_base<ffsdk::FileInfo*>(ffsdk::FileInfo*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x00277c74
// SYMBOL: _ZSt23__copy_move_backward_a2ILb1EPN5ffsdk8FileInfoES2_ET1_T0_S4_S3_
// DEMANGLED: ffsdk::FileInfo* std::__copy_move_backward_a2<true, ffsdk::FileInfo*, ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*)  (56 B)

// ADDRESS: FIRMWAREEXE 0x00277cac
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt11_Miter_baseIT_E13iterator_typeESA_
// DEMANGLED: std::_Miter_base<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >::iterator_type std::__miter_base<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (24 B)

// ADDRESS: FIRMWAREEXE 0x00277cc4
// SYMBOL: _ZSt14__copy_move_a2ILb0EN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET1_T0_SA_S9_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::__copy_move_a2<false, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (76 B)

// ADDRESS: FIRMWAREEXE 0x00277d10
// SYMBOL: _ZSt9__advanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiEvRT_T0_St26random_access_iterator_tag
// DEMANGLED: void std::__advance<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >&, int, std::random_access_iterator_tag)  (26 B)

// ADDRESS: FIRMWAREEXE 0x00277d2c
// SYMBOL: _ZSt18uninitialized_copyIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES4_ET0_T_SA_S9_
// DEMANGLED: ffsdk::FileInfo* std::uninitialized_copy<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo*>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x00277d50
// SYMBOL: _ZSt13__heap_selectIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_T0_
// DEMANGLED: void std::__heap_select<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (96 B)

// ADDRESS: FIRMWAREEXE 0x00277db0
// SYMBOL: _ZSt11__sort_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
// DEMANGLED: void std::__sort_heap<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (74 B)

// ADDRESS: FIRMWAREEXE 0x00277dfc
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEmiEi
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::operator-(int) const  (54 B)

// ADDRESS: FIRMWAREEXE 0x00277e34
// SYMBOL: _ZSt22__move_median_to_firstIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_SG_T0_
// DEMANGLED: void std::__move_median_to_first<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (168 B)

// ADDRESS: FIRMWAREEXE 0x00277edc
// SYMBOL: _ZSt21__unguarded_partitionIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEET_SG_SG_SG_T0_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::__unguarded_partition<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (144 B)

// ADDRESS: FIRMWAREEXE 0x00277f6c
// SYMBOL: _ZN9__gnu_cxxeqIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
// DEMANGLED: bool __gnu_cxx::operator==<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x00277f9c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEppEv
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::operator++()  (32 B)

// ADDRESS: FIRMWAREEXE 0x00277fbc
// SYMBOL: _ZN9__gnu_cxx5__ops15_Iter_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEclINS_17__normal_iteratorIPS3_St6vectorIS3_SaIS3_EEEESF_EEbT_T0_
// DEMANGLED: bool __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>::operator()<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (54 B)

// ADDRESS: FIRMWAREEXE 0x00277ff4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEdeEv
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x0027800c
// SYMBOL: _ZSt13move_backwardIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET0_T_SA_S9_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::move_backward<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (48 B)

// ADDRESS: FIRMWAREEXE 0x0027803c
// SYMBOL: _ZN9__gnu_cxx5__ops15__val_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEENS0_14_Val_comp_iterIT_EENS0_15_Iter_comp_iterIS9_EE
// DEMANGLED: __gnu_cxx::__ops::_Val_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> __gnu_cxx::__ops::__val_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>(__gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (32 B)

// ADDRESS: FIRMWAREEXE 0x0027805c
// SYMBOL: _ZSt25__unguarded_linear_insertIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops14_Val_comp_iterIPFbRKS3_SC_EEEEvT_T0_
// DEMANGLED: void std::__unguarded_linear_insert<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Val_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Val_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (190 B)

// ADDRESS: FIRMWAREEXE 0x00278198
// SYMBOL: _ZSt10_ConstructISsIRKSsEEvPT_DpOT0_
// DEMANGLED: _ZSt10_ConstructISsIRKSsEEvPT_DpOT0_  (64 B)

// ADDRESS: FIRMWAREEXE 0x00278204
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE8max_sizeERKS2_
// DEMANGLED: std::allocator_traits<std::allocator<ffsdk::FileInfo> >::max_size(std::allocator<ffsdk::FileInfo> const&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027821c
// SYMBOL: _ZNKSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x00278230
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<ffsdk::FileInfo>::allocate(unsigned int, void const*)  (64 B)

// ADDRESS: FIRMWAREEXE 0x00278270
// SYMBOL: _ZNSt13move_iteratorIPN5ffsdk8FileInfoEEC2ES2_
// DEMANGLED: std::move_iterator<ffsdk::FileInfo*>::move_iterator(ffsdk::FileInfo*)  (28 B)

// ADDRESS: FIRMWAREEXE 0x0027828c
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPN5ffsdk8FileInfoEES3_ET0_T_S6_S5_
// DEMANGLED: ffsdk::FileInfo* std::uninitialized_copy<std::move_iterator<ffsdk::FileInfo*>, ffsdk::FileInfo*>(std::move_iterator<ffsdk::FileInfo*>, std::move_iterator<ffsdk::FileInfo*>, ffsdk::FileInfo*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x002782b0
// SYMBOL: _ZNSt10_Iter_baseIPN5ffsdk8FileInfoELb0EE7_S_baseES2_
// DEMANGLED: std::_Iter_base<ffsdk::FileInfo*, false>::_S_base(ffsdk::FileInfo*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002782c4
// SYMBOL: _ZSt12__niter_baseIPN5ffsdk8FileInfoEENSt11_Niter_baseIT_E13iterator_typeES4_
// DEMANGLED: std::_Niter_base<ffsdk::FileInfo*>::iterator_type std::__niter_base<ffsdk::FileInfo*>(ffsdk::FileInfo*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x002782dc
// SYMBOL: _ZSt22__copy_move_backward_aILb1EPN5ffsdk8FileInfoES2_ET1_T0_S4_S3_
// DEMANGLED: ffsdk::FileInfo* std::__copy_move_backward_a<true, ffsdk::FileInfo*, ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x00278300
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEELb0EE7_S_baseES8_
// DEMANGLED: std::_Iter_base<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, false>::_S_base(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00278314
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESA_
// DEMANGLED: std::_Niter_base<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >::iterator_type std::__niter_base<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027832c
// SYMBOL: _ZSt13__copy_move_aILb0EPN5ffsdk8FileInfoES2_ET1_T0_S4_S3_
// DEMANGLED: ffsdk::FileInfo* std::__copy_move_a<false, ffsdk::FileInfo*, ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x00278350
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEpLEi
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::operator+=(int)  (40 B)

// ADDRESS: FIRMWAREEXE 0x00278378
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS5_SaIS5_EEEES6_EET0_T_SC_SB_
// DEMANGLED: ffsdk::FileInfo* std::__uninitialized_copy<false>::__uninit_copy<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo*>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x002783f4
// SYMBOL: _ZSt11__make_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
// DEMANGLED: void std::__make_heap<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (244 B)

// ADDRESS: FIRMWAREEXE 0x002784e8
// SYMBOL: _ZN9__gnu_cxxltIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
// DEMANGLED: bool __gnu_cxx::operator< <ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > const&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x00278518
// SYMBOL: _ZSt10__pop_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_T0_
// DEMANGLED: void std::__pop_heap<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (198 B)

// ADDRESS: FIRMWAREEXE 0x002785e0
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEmmEv
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >::operator--()  (32 B)

// ADDRESS: FIRMWAREEXE 0x00278600
// SYMBOL: _ZSt9iter_swapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_EvT_T0_
// DEMANGLED: void std::iter_swap<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (44 B)

// ADDRESS: FIRMWAREEXE 0x0027862c
// SYMBOL: _ZSt23__copy_move_backward_a2ILb1EN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET1_T0_SA_S9_
// DEMANGLED: __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > std::__copy_move_backward_a2<true, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (76 B)

// ADDRESS: FIRMWAREEXE 0x00278678
// SYMBOL: _ZN9__gnu_cxx5__ops14_Val_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEC2ES7_
// DEMANGLED: __gnu_cxx::__ops::_Val_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>::_Val_comp_iter(bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&))  (28 B)

// ADDRESS: FIRMWAREEXE 0x00278694
// SYMBOL: _ZN9__gnu_cxx5__ops14_Val_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEclIS3_NS_17__normal_iteratorIPS3_St6vectorIS3_SaIS3_EEEEEEbRT_T0_
// DEMANGLED: bool __gnu_cxx::__ops::_Val_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>::operator()<ffsdk::FileInfo, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > > >(ffsdk::FileInfo&, __gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (42 B)

// ADDRESS: FIRMWAREEXE 0x002786c0
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<ffsdk::FileInfo>::max_size() const  (26 B)

// ADDRESS: FIRMWAREEXE 0x002786dc
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyISt13move_iteratorIPN5ffsdk8FileInfoEES5_EET0_T_S8_S7_
// DEMANGLED: ffsdk::FileInfo* std::__uninitialized_copy<false>::__uninit_copy<std::move_iterator<ffsdk::FileInfo*>, ffsdk::FileInfo*>(std::move_iterator<ffsdk::FileInfo*>, std::move_iterator<ffsdk::FileInfo*>, ffsdk::FileInfo*)  (124 B)

// ADDRESS: FIRMWAREEXE 0x00278758
// SYMBOL: _ZNSt20__copy_move_backwardILb1ELb0ESt26random_access_iterator_tagE13__copy_move_bIPN5ffsdk8FileInfoES5_EET0_T_S7_S6_
// DEMANGLED: ffsdk::FileInfo* std::__copy_move_backward<true, false, std::random_access_iterator_tag>::__copy_move_b<ffsdk::FileInfo*, ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*)  (86 B)

// ADDRESS: FIRMWAREEXE 0x002787b0
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES8_
// DEMANGLED: std::_Iter_base<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, true>::_S_base(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >)  (28 B)

// ADDRESS: FIRMWAREEXE 0x0027881c
// SYMBOL: _ZNSt11__copy_moveILb0ELb0ESt26random_access_iterator_tagE8__copy_mIPN5ffsdk8FileInfoES5_EET0_T_S7_S6_
// DEMANGLED: ffsdk::FileInfo* std::__copy_move<false, false, std::random_access_iterator_tag>::__copy_m<ffsdk::FileInfo*, ffsdk::FileInfo*>(ffsdk::FileInfo*, ffsdk::FileInfo*, ffsdk::FileInfo*)  (78 B)

// ADDRESS: FIRMWAREEXE 0x0027886c
// SYMBOL: _ZSt7forwardIRN5ffsdk8FileInfoEEOT_RNSt16remove_referenceIS3_E4typeE
// DEMANGLED: ffsdk::FileInfo& std::forward<ffsdk::FileInfo&>(std::remove_reference<ffsdk::FileInfo&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x002788e0
// SYMBOL: _ZSt10_ConstructIN5ffsdk8FileInfoEIRS1_EEvPT_DpOT0_
// DEMANGLED: void std::_Construct<ffsdk::FileInfo, ffsdk::FileInfo&>(ffsdk::FileInfo*, ffsdk::FileInfo&)  (64 B)

// ADDRESS: FIRMWAREEXE 0x00278920
// SYMBOL: _ZSt13__adjust_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiS3_NS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_T0_SH_T1_T2_
// DEMANGLED: void std::__adjust_heap<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int, ffsdk::FileInfo, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int, int, ffsdk::FileInfo, __gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (376 B)

// ADDRESS: FIRMWAREEXE 0x00278a98
// SYMBOL: _ZSt4swapIN5ffsdk8FileInfoEEvRT_S3_
// DEMANGLED: void std::swap<ffsdk::FileInfo>(ffsdk::FileInfo&, ffsdk::FileInfo&)  (98 B)

// ADDRESS: FIRMWAREEXE 0x00278afc
// SYMBOL: _ZStneIPN5ffsdk8FileInfoEEbRKSt13move_iteratorIT_ES7_
// DEMANGLED: bool std::operator!=<ffsdk::FileInfo*>(std::move_iterator<ffsdk::FileInfo*> const&, std::move_iterator<ffsdk::FileInfo*> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x00278b20
// SYMBOL: _ZNSt13move_iteratorIPN5ffsdk8FileInfoEEppEv
// DEMANGLED: std::move_iterator<ffsdk::FileInfo*>::operator++()  (32 B)

// ADDRESS: FIRMWAREEXE 0x00278b40
// SYMBOL: _ZNKSt13move_iteratorIPN5ffsdk8FileInfoEEdeEv
// DEMANGLED: std::move_iterator<ffsdk::FileInfo*>::operator*() const  (28 B)

// ADDRESS: FIRMWAREEXE 0x00278b5c
// SYMBOL: _ZSt10_ConstructIN5ffsdk8FileInfoEIS1_EEvPT_DpOT0_
// DEMANGLED: void std::_Construct<ffsdk::FileInfo, ffsdk::FileInfo>(ffsdk::FileInfo*, ffsdk::FileInfo&&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x00278b8c
// SYMBOL: _ZN9__gnu_cxx5__ops15__iter_comp_valIPFbRKN5ffsdk8FileInfoES5_EEENS0_14_Iter_comp_valIT_EENS0_15_Iter_comp_iterIS9_EE
// DEMANGLED: __gnu_cxx::__ops::_Iter_comp_val<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> __gnu_cxx::__ops::__iter_comp_val<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>(__gnu_cxx::__ops::_Iter_comp_iter<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (32 B)

// ADDRESS: FIRMWAREEXE 0x00278bac
// SYMBOL: _ZSt11__push_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiS3_NS0_5__ops14_Iter_comp_valIPFbRKS3_SC_EEEEvT_T0_SH_T1_T2_
// DEMANGLED: void std::__push_heap<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int, ffsdk::FileInfo, __gnu_cxx::__ops::_Iter_comp_val<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)> >(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, int, int, ffsdk::FileInfo, __gnu_cxx::__ops::_Iter_comp_val<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>)  (216 B)

// ADDRESS: FIRMWAREEXE 0x00278c84
// SYMBOL: _ZSteqIPN5ffsdk8FileInfoEEbRKSt13move_iteratorIT_ES7_
// DEMANGLED: bool std::operator==<ffsdk::FileInfo*>(std::move_iterator<ffsdk::FileInfo*> const&, std::move_iterator<ffsdk::FileInfo*> const&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x00278cb0
// SYMBOL: _ZN9__gnu_cxx5__ops14_Iter_comp_valIPFbRKN5ffsdk8FileInfoES5_EEC2ES7_
// DEMANGLED: __gnu_cxx::__ops::_Iter_comp_val<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>::_Iter_comp_val(bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&))  (28 B)

// ADDRESS: FIRMWAREEXE 0x00278ccc
// SYMBOL: _ZN9__gnu_cxx5__ops14_Iter_comp_valIPFbRKN5ffsdk8FileInfoES5_EEclINS_17__normal_iteratorIPS3_St6vectorIS3_SaIS3_EEEES3_EEbT_RT0_
// DEMANGLED: bool __gnu_cxx::__ops::_Iter_comp_val<bool (*)(ffsdk::FileInfo const&, ffsdk::FileInfo const&)>::operator()<__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo>(__gnu_cxx::__normal_iterator<ffsdk::FileInfo*, std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> > >, ffsdk::FileInfo&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x00278cf8
// SYMBOL: _ZNKSt13move_iteratorIPN5ffsdk8FileInfoEE4baseEv
// DEMANGLED: std::move_iterator<ffsdk::FileInfo*>::base() const  (22 B)
