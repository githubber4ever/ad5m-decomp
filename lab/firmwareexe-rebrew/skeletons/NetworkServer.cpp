// STT_FILE 'NetworkServer.cpp' is a std::vector<unsigned long>
// instantiation TU (72 listed rows, all vector/allocator/iterator
// helpers @0x279f18..0x27aa98; cf. include/classes/
// ffsdk_NetworkServer.h for the first-party NetworkServer owner).
// No first-party NetworkServer method body is unmatched here, so
// no layout is asserted in this skeleton.
// LIBRARY attribution (re-verified 2026-12-15, dry-run 78
// matched / 3,120 B): explicit
// instantiation `template class std::vector<unsigned long>;`
// compiled with Linaro GCC 4.9.4 (`-march=armv7-a -mtune=cortex-a9
// -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O0
// -std=gnu++11`, the owning NetworkServer.cpp TU flags, not the
// default -O2) byte-matches this whole cluster via
// `rebrew match-lib --source-dir <instantiation TU> --dry-run`:
// 78 matched / 3,120 B (21 EXACT + 57 RELOC), 0 skipped_existing,
// covering every listed VA @0x279f18..0x27aa98 plus 6 sibling
// instantiations elsewhere (_ZnwjPv @0x275390, _ZSt4copyIPm...
// @0x29f314, _ZSt12__miter_baseIPm... @0x2a0274,
// _ZSt14__copy_move_a2ILb0IPm... @0x2a028c,
// _ZSt13__copy_move_aILb0IPm... @0x2a0de4,
// _ZNSt11__copy_moveILb0ELb1E... @0x2a1424). All rows are
// libstdc++ (GCC 4.9.4) LIBRARY, never first-party FUNCTION.
// `rebrew match-lib --archive libstdc++.a` does NOT cover this
// cluster (weak instantiation TUs are not in the archive; dry-run
// there finds only 5 unrelated rows), so do not use --archive
// for it. Rows stay listed here as unmatched-in-toml originals:
// applying the match writes rebrew-functions.toml, which is
// owned outside this skeleton lane; promote with
// `rebrew match-lib --source-dir <instantiation TU> --cflags
// "<flags above>" --note "libstdc++ (GCC 4.9.4)" --apply`
// (never hand-edit the toml, never tag FUNCTION).
/* Auto-scaffolded TU skeleton from STT_FILE 'NetworkServer.cpp'
 * Total: 85 funcs (6,928 B), unmatched: 72 funcs */

// ADDRESS: FIRMWAREEXE 0x00279f18
// SYMBOL: _ZNSt6vectorImSaImEEC1Ev
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::vector()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00279f34
// SYMBOL: _ZNSt6vectorImSaImEED1Ev
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::~vector()  (54 B)

// ADDRESS: FIRMWAREEXE 0x00279f6c
// SYMBOL: _ZNKSt6vectorImSaImEE4sizeEv
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::size() const  (32 B)

// ADDRESS: FIRMWAREEXE 0x00279f8c
// SYMBOL: _ZNSt6vectorImSaImEEixEj
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::operator[](unsigned int)  (30 B)

// ADDRESS: FIRMWAREEXE 0x00279fac
// SYMBOL: _ZNSt6vectorImSaImEE5clearEv
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::clear()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00279ff0
// SYMBOL: _ZNSt6vectorImSaImEE5beginEv
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::begin()  (32 B)

// ADDRESS: FIRMWAREEXE 0x0027a010
// SYMBOL: _ZNSt6vectorImSaImEE3endEv
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::end()  (34 B)

// ADDRESS: FIRMWAREEXE 0x0027a034
// SYMBOL: _ZN9__gnu_cxxneIPmSt6vectorImSaImEEEEbRKNS_17__normal_iteratorIT_T0_EESA_
// DEMANGLED: bool __gnu_cxx::operator!=<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > const&, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > const&)  (48 B)

// ADDRESS: FIRMWAREEXE 0x0027a064
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEdeEv
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >::operator*() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x0027a07c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEppEv
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >::operator++()  (30 B)

// ADDRESS: FIRMWAREEXE 0x0027a09c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKmSt6vectorImSaImEEEC2IPmEERKNS0_IT_NS_11__enable_ifIXsrSt10__are_sameIS9_S8_E7__valueES5_E6__typeEEE
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > >::__normal_iterator<unsigned long*>(__gnu_cxx::__normal_iterator<unsigned long*, __gnu_cxx::__enable_if<std::__are_same<unsigned long*, unsigned long*>::__value, std::vector<unsigned long, std::allocator<unsigned long> > >::__type> const&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x0027a0c0
// SYMBOL: _ZNSt6vectorImSaImEE5eraseEN9__gnu_cxx17__normal_iteratorIPKmS1_EE
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::erase(__gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (78 B)

// ADDRESS: FIRMWAREEXE 0x0027a110
// SYMBOL: _ZNSt6vectorImSaImEE9push_backERKm
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::push_back(unsigned long const&)  (62 B)

// ADDRESS: FIRMWAREEXE 0x0027a150
// SYMBOL: _ZSt12__niter_baseIPmENSt11_Niter_baseIT_E13iterator_typeES2_
// DEMANGLED: std::_Niter_base<unsigned long*>::iterator_type std::__niter_base<unsigned long*>(unsigned long*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a168
// SYMBOL: _ZNSt12_Vector_baseImSaImEE12_Vector_implD2Ev
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_Vector_impl::~_Vector_impl()  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a180
// SYMBOL: _ZNSt12_Vector_baseImSaImEEC1Ev
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_Vector_base()  (26 B)

// ADDRESS: FIRMWAREEXE 0x0027a19c
// SYMBOL: _ZNSt12_Vector_baseImSaImEED1Ev
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::~_Vector_base()  (52 B)

// ADDRESS: FIRMWAREEXE 0x0027a1d0
// SYMBOL: _ZNSt12_Vector_baseImSaImEE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_M_get_Tp_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a1e4
// SYMBOL: _ZSt8_DestroyIPmmEvT_S1_RSaIT0_E
// DEMANGLED: void std::_Destroy<unsigned long*, unsigned long>(unsigned long*, unsigned long*, std::allocator<unsigned long>&)  (26 B)

// ADDRESS: FIRMWAREEXE 0x0027a200
// SYMBOL: _ZNSt6vectorImSaImEE15_M_erase_at_endEPm
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::_M_erase_at_end(unsigned long*)  (46 B)

// ADDRESS: FIRMWAREEXE 0x0027a230
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEC2ERKS1_
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >::__normal_iterator(unsigned long* const&)  (30 B)

// ADDRESS: FIRMWAREEXE 0x0027a250
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEE4baseEv
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >::base() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a264
// SYMBOL: _ZNKSt6vectorImSaImEE6cbeginEv
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::cbegin() const  (40 B)

// ADDRESS: FIRMWAREEXE 0x0027a28c
// SYMBOL: _ZN9__gnu_cxxmiIPKmSt6vectorImSaImEEEENS_17__normal_iteratorIT_T0_E15difference_typeERKS9_SC_
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > >::difference_type __gnu_cxx::operator-<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > >(__gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > > const&, __gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > > const&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x0027a2b8
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEplEi
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >::operator+(int) const  (48 B)

// ADDRESS: FIRMWAREEXE 0x0027a2e8
// SYMBOL: _ZNSt6vectorImSaImEE8_M_eraseEN9__gnu_cxx17__normal_iteratorIPmS1_EE
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::_M_erase(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (120 B)

// ADDRESS: FIRMWAREEXE 0x0027a360
// SYMBOL: _ZSt7forwardIRKmEOT_RNSt16remove_referenceIS2_E4typeE
// DEMANGLED: unsigned long const& std::forward<unsigned long const&>(std::remove_reference<unsigned long const&>::type&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a374
// SYMBOL: _ZNSt16allocator_traitsISaImEE9constructImIRKmEEEvRS0_PT_DpOT0_
// DEMANGLED: void std::allocator_traits<std::allocator<unsigned long> >::construct<unsigned long, unsigned long const&>(std::allocator<unsigned long>&, unsigned long*, unsigned long const&)  (36 B)

// ADDRESS: FIRMWAREEXE 0x0027a398
// SYMBOL: _ZNSt6vectorImSaImEE19_M_emplace_back_auxIIRKmEEEvDpOT_
// DEMANGLED: void std::vector<unsigned long, std::allocator<unsigned long> >::_M_emplace_back_aux<unsigned long const&>(unsigned long const&)  (294 B)

// ADDRESS: FIRMWAREEXE 0x0027a4c0
// SYMBOL: _ZNSt10_Iter_baseIPmLb0EE7_S_baseES0_
// DEMANGLED: std::_Iter_base<unsigned long*, false>::_S_base(unsigned long*)  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a4d4
// SYMBOL: _ZNSt12_Vector_baseImSaImEE12_Vector_implC2Ev
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_Vector_impl::_Vector_impl()  (42 B)

// ADDRESS: FIRMWAREEXE 0x0027a500
// SYMBOL: _ZNSaImED1Ev
// DEMANGLED: std::allocator<unsigned long>::~allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a518
// SYMBOL: _ZNSt12_Vector_baseImSaImEE13_M_deallocateEPmj
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_M_deallocate(unsigned long*, unsigned int)  (36 B)

// ADDRESS: FIRMWAREEXE 0x0027a53c
// SYMBOL: _ZSt8_DestroyIPmEvT_S1_
// DEMANGLED: void std::_Destroy<unsigned long*>(unsigned long*, unsigned long*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a554
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKmSt6vectorImSaImEEEC1ERKS2_
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > >::__normal_iterator(unsigned long const* const&)  (30 B)

// ADDRESS: FIRMWAREEXE 0x0027a574
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKmSt6vectorImSaImEEE4baseEv
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long const*, std::vector<unsigned long, std::allocator<unsigned long> > >::base() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a588
// SYMBOL: _ZSt4moveIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEES6_ET0_T_S8_S7_
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > std::move<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > >(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (48 B)

// ADDRESS: FIRMWAREEXE 0x0027a5b8
// SYMBOL: _ZNSt16allocator_traitsISaImEE7destroyImEEvRS0_PT_
// DEMANGLED: void std::allocator_traits<std::allocator<unsigned long> >::destroy<unsigned long>(std::allocator<unsigned long>&, unsigned long*)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a5d0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImE9constructImIRKmEEEvPT_DpOT0_
// DEMANGLED: void __gnu_cxx::new_allocator<unsigned long>::construct<unsigned long, unsigned long const&>(unsigned long*, unsigned long const&)  (46 B)

// ADDRESS: FIRMWAREEXE 0x0027a600
// SYMBOL: _ZNKSt6vectorImSaImEE12_M_check_lenEjPKc
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::_M_check_len(unsigned int, char const*) const  (142 B)

// ADDRESS: FIRMWAREEXE 0x0027a690
// SYMBOL: _ZNSt12_Vector_baseImSaImEE11_M_allocateEj
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_M_allocate(unsigned int)  (40 B)

// ADDRESS: FIRMWAREEXE 0x0027a6b8
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPmS0_SaImEET0_T_S3_S2_RT1_
// DEMANGLED: unsigned long* std::__uninitialized_move_if_noexcept_a<unsigned long*, unsigned long*, std::allocator<unsigned long> >(unsigned long*, unsigned long*, unsigned long*, std::allocator<unsigned long>&)  (50 B)

// ADDRESS: FIRMWAREEXE 0x0027a6ec
// SYMBOL: _ZNSaImEC2Ev
// DEMANGLED: std::allocator<unsigned long>::allocator()  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a704
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImED2Ev
// DEMANGLED: __gnu_cxx::new_allocator<unsigned long>::~new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a718
// SYMBOL: _ZNSt16allocator_traitsISaImEE10deallocateERS0_Pmj
// DEMANGLED: std::allocator_traits<std::allocator<unsigned long> >::deallocate(std::allocator<unsigned long>&, unsigned long*, unsigned int)  (28 B)

// ADDRESS: FIRMWAREEXE 0x0027a734
// SYMBOL: _ZNSt12_Destroy_auxILb1EE9__destroyIPmEEvT_S3_
// DEMANGLED: void std::_Destroy_aux<true>::__destroy<unsigned long*>(unsigned long*, unsigned long*)  (18 B)

// ADDRESS: FIRMWAREEXE 0x0027a748
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEEENSt11_Miter_baseIT_E13iterator_typeES8_
// DEMANGLED: std::_Miter_base<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > >::iterator_type std::__miter_base<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > >(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a760
// SYMBOL: _ZSt14__copy_move_a2ILb1EN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEES6_ET1_T0_S8_S7_
// DEMANGLED: __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > std::__copy_move_a2<true, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > >(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, __gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (76 B)

// ADDRESS: FIRMWAREEXE 0x0027a7ac
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImE7destroyImEEvPT_
// DEMANGLED: void __gnu_cxx::new_allocator<unsigned long>::destroy<unsigned long>(unsigned long*)  (18 B)

// ADDRESS: FIRMWAREEXE 0x0027a7c0
// SYMBOL: _ZNKSt6vectorImSaImEE8max_sizeEv
// DEMANGLED: std::vector<unsigned long, std::allocator<unsigned long> >::max_size() const  (34 B)

// ADDRESS: FIRMWAREEXE 0x0027a7e4
// SYMBOL: _ZNSt16allocator_traitsISaImEE8allocateERS0_j
// DEMANGLED: std::allocator_traits<std::allocator<unsigned long> >::allocate(std::allocator<unsigned long>&, unsigned int)  (30 B)

// ADDRESS: FIRMWAREEXE 0x0027a804
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPmSt13move_iteratorIS0_EET0_T_
// DEMANGLED: std::move_iterator<unsigned long*> std::__make_move_if_noexcept_iterator<unsigned long*, std::move_iterator<unsigned long*> >(unsigned long*)  (30 B)

// ADDRESS: FIRMWAREEXE 0x0027a824
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPmES1_mET0_T_S4_S3_RSaIT1_E
// DEMANGLED: unsigned long* std::__uninitialized_copy_a<std::move_iterator<unsigned long*>, unsigned long*, unsigned long>(std::move_iterator<unsigned long*>, std::move_iterator<unsigned long*>, unsigned long*, std::allocator<unsigned long>&)  (34 B)

// ADDRESS: FIRMWAREEXE 0x0027a848
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImEC2Ev
// DEMANGLED: __gnu_cxx::new_allocator<unsigned long>::new_allocator()  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a85c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImE10deallocateEPmj
// DEMANGLED: __gnu_cxx::new_allocator<unsigned long>::deallocate(unsigned long*, unsigned int)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a874
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEELb0EE7_S_baseES6_
// DEMANGLED: std::_Iter_base<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, false>::_S_base(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a888
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEEENSt11_Niter_baseIT_E13iterator_typeES8_
// DEMANGLED: std::_Niter_base<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > >::iterator_type std::__niter_base<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > > >(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a8a0
// SYMBOL: _ZSt13__copy_move_aILb1EPmS0_ET1_T0_S2_S1_
// DEMANGLED: unsigned long* std::__copy_move_a<true, unsigned long*, unsigned long*>(unsigned long*, unsigned long*, unsigned long*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x0027a8c4
// SYMBOL: _ZNSt16allocator_traitsISaImEE8max_sizeERKS0_
// DEMANGLED: std::allocator_traits<std::allocator<unsigned long> >::max_size(std::allocator<unsigned long> const&)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027a8dc
// SYMBOL: _ZNKSt12_Vector_baseImSaImEE19_M_get_Tp_allocatorEv
// DEMANGLED: std::_Vector_base<unsigned long, std::allocator<unsigned long> >::_M_get_Tp_allocator() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x0027a8f0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImE8allocateEjPKv
// DEMANGLED: __gnu_cxx::new_allocator<unsigned long>::allocate(unsigned int, void const*)  (60 B)

// ADDRESS: FIRMWAREEXE 0x0027a92c
// SYMBOL: _ZNSt13move_iteratorIPmEC1ES0_
// DEMANGLED: std::move_iterator<unsigned long*>::move_iterator(unsigned long*)  (28 B)

// ADDRESS: FIRMWAREEXE 0x0027a948
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPmES1_ET0_T_S4_S3_
// DEMANGLED: unsigned long* std::uninitialized_copy<std::move_iterator<unsigned long*>, unsigned long*>(std::move_iterator<unsigned long*>, std::move_iterator<unsigned long*>, unsigned long*)  (36 B)

// ADDRESS: FIRMWAREEXE 0x0027a96c
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEELb1EE7_S_baseES6_
// DEMANGLED: std::_Iter_base<__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >, true>::_S_base(__gnu_cxx::__normal_iterator<unsigned long*, std::vector<unsigned long, std::allocator<unsigned long> > >)  (28 B)

// ADDRESS: FIRMWAREEXE 0x0027a988
// SYMBOL: _ZNSt11__copy_moveILb1ELb1ESt26random_access_iterator_tagE8__copy_mImEEPT_PKS3_S6_S4_
// DEMANGLED: unsigned long* std::__copy_move<true, true, std::random_access_iterator_tag>::__copy_m<unsigned long>(unsigned long const*, unsigned long const*, unsigned long*)  (58 B)

// ADDRESS: FIRMWAREEXE 0x0027a9c4
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorImE8max_sizeEv
// DEMANGLED: __gnu_cxx::new_allocator<unsigned long>::max_size() const  (22 B)

// ADDRESS: FIRMWAREEXE 0x0027a9dc
// SYMBOL: _ZNSt20__uninitialized_copyILb1EE13__uninit_copyISt13move_iteratorIPmES3_EET0_T_S6_S5_
// DEMANGLED: unsigned long* std::__uninitialized_copy<true>::__uninit_copy<std::move_iterator<unsigned long*>, unsigned long*>(std::move_iterator<unsigned long*>, std::move_iterator<unsigned long*>, unsigned long*)  (32 B)

// ADDRESS: FIRMWAREEXE 0x0027a9fc
// SYMBOL: _ZSt4copyISt13move_iteratorIPmES1_ET0_T_S4_S3_
// DEMANGLED: unsigned long* std::copy<std::move_iterator<unsigned long*>, unsigned long*>(std::move_iterator<unsigned long*>, std::move_iterator<unsigned long*>, unsigned long*)  (48 B)

// ADDRESS: FIRMWAREEXE 0x0027aa2c
// SYMBOL: _ZSt12__miter_baseISt13move_iteratorIPmEENSt11_Miter_baseIT_E13iterator_typeES4_
// DEMANGLED: std::_Miter_base<std::move_iterator<unsigned long*> >::iterator_type std::__miter_base<std::move_iterator<unsigned long*> >(std::move_iterator<unsigned long*>)  (24 B)

// ADDRESS: FIRMWAREEXE 0x0027aa44
// SYMBOL: _ZSt14__copy_move_a2ILb1EPmS0_ET1_T0_S2_S1_
// DEMANGLED: unsigned long* std::__copy_move_a2<true, unsigned long*, unsigned long*>(unsigned long*, unsigned long*, unsigned long*)  (56 B)

// ADDRESS: FIRMWAREEXE 0x0027aa7c
// SYMBOL: _ZNSt10_Iter_baseISt13move_iteratorIPmELb1EE7_S_baseES2_
// DEMANGLED: std::_Iter_base<std::move_iterator<unsigned long*>, true>::_S_base(std::move_iterator<unsigned long*>)  (26 B)

// ADDRESS: FIRMWAREEXE 0x0027aa98
// SYMBOL: _ZNKSt13move_iteratorIPmE4baseEv
// DEMANGLED: std::move_iterator<unsigned long*>::base() const  (22 B)
