/* Auto-scaffolded TU skeleton from STT_FILE 'regex.cpp'
 * Total: 37 funcs (2,080 B), unmatched: 36 funcs */
// Third-party boost::regex (cf. lib_batch8_oss_dtors.cpp): upstream
// Boost 1.58.0 headers (boost/regex.hpp); do not redeclare
// mem_block_cache ad-hoc. No toml row exists for any VA below
// (rechecked 2026-12-15; the sole boost row in this VA cluster,
// _ZThn16_..._D1Ev @0x002a24f4, is bound separately). No Boost
// headers are staged in this repo (third_party/ has no boost/
// submodule; build/upstream-libs/ has only qt-4.8.6), so matching
// this TU needs Boost 1.58.0 staged first; the DT_NEEDED libboost_*
// in DEPENDENCIES.md are the dynamic Boost libs and do not cover
// this statically linked TU.
// mem_block_cache layout (upstream): void* m_next @+0x00, void* m_block @+0x04, void* m_end @+0x08.
// Attribution integrity (rechecked 2026-12-15): every VA below is
// boost 1.58.0 LIBRARY (regex_error/re_detail/exception_detail);
// the sole toml row in this cluster, _ZThn16_...D1Ev @0x2a24f4
// (8B RELOC, note boost 1.58.0), is kind=LIBRARY -- correct.
// The remaining 36 VAs have no toml row and must not be defined
// here as first-party FUNCTION; they stay unmatched until Boost
// 1.58.0 is staged and match-lib --apply runs. Do not confuse
// with libstdc++ _M_dispose clones mis-noted boost in toml at
// @0x3288c etc. (those are libstdc++, see flashConfig.cpp).

// ADDRESS: 0x002a1fcc
// SYMBOL: _ZN5boost11regex_errorC1ERKSsNS_15regex_constants10error_typeEi
// DEMANGLED: boost::regex_error::regex_error(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, boost::regex_constants::error_type, int)  (56 B)

// ADDRESS: 0x002a2004
// SYMBOL: _ZN5boost11regex_errorC1ENS_15regex_constants10error_typeE
// DEMANGLED: boost::regex_error::regex_error(boost::regex_constants::error_type)  (140 B)

// ADDRESS: 0x002a2090
// SYMBOL: _ZN5boost11regex_errorD2Ev
// DEMANGLED: boost::regex_error::~regex_error()  (48 B)

// ADDRESS: 0x002a20c0
// SYMBOL: _ZN5boost11regex_errorD0Ev
// DEMANGLED: boost::regex_error::~regex_error()  (30 B)

// ADDRESS: 0x002a20e0
// SYMBOL: _ZNK5boost11regex_error5raiseEv
// DEMANGLED: boost::regex_error::raise() const  (14 B)

// ADDRESS: 0x002a20f0
// SYMBOL: _ZN5boost9re_detail19raise_runtime_errorERKSt13runtime_error
// DEMANGLED: boost::re_detail::raise_runtime_error(std::runtime_error const&)  (14 B)

// ADDRESS: 0x002a2100
// SYMBOL: _ZN5boost9re_detail14verify_optionsEjNS_15regex_constants12_match_flagsE
// DEMANGLED: boost::re_detail::verify_options(unsigned int, boost::regex_constants::_match_flags)  (176 B)

// ADDRESS: 0x002a21b0
// SYMBOL: _ZN5boost9re_detail13get_mem_blockEv
// DEMANGLED: boost::re_detail::get_mem_block()  (22 B)

// ADDRESS: 0x002a21c8
// SYMBOL: _ZN5boost9re_detail13put_mem_blockEPv
// DEMANGLED: boost::re_detail::put_mem_block(void*)  (28 B)

// ADDRESS: 0x002a21e4
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
// DEMANGLED: __static_initialization_and_destruction_0(int, int)  (60 B)

// ADDRESS: 0x002a2220
// SYMBOL: _GLOBAL__sub_I__ZN5boost11regex_errorC2ERKSsNS_15regex_constants10error_typeEi
// DEMANGLED: _GLOBAL__sub_I__ZN5boost11regex_errorC2ERKSsNS_15regex_constants10error_typeEi  (16 B)

// ADDRESS: 0x002a2230
// SYMBOL: _ZN5boost9re_detail15mem_block_cacheD1Ev
// DEMANGLED: boost::re_detail::mem_block_cache::~mem_block_cache()  (50 B)

// ADDRESS: 0x002a2264
// SYMBOL: _ZN5boost9re_detail15mem_block_cache3getEv
// DEMANGLED: boost::re_detail::mem_block_cache::get()  (110 B)

// ADDRESS: 0x002a22d4
// SYMBOL: _ZN5boost9re_detail15mem_block_cache3putEPv
// DEMANGLED: boost::re_detail::mem_block_cache::put(void*)  (88 B)

// ADDRESS: 0x002a232c
// SYMBOL: _ZN5boost11regex_errorC2ERKS0_
// DEMANGLED: boost::regex_error::regex_error(boost::regex_error const&)  (60 B)

// ADDRESS: 0x002a2368
// SYMBOL: _ZN5boost16exception_detail19error_info_injectorINS_11regex_errorEEC2ERKS3_
// DEMANGLED: boost::exception_detail::error_info_injector<boost::regex_error>::error_info_injector(boost::exception_detail::error_info_injector<boost::regex_error> const&)  (84 B)

// ADDRESS: 0x002a23bc
// SYMBOL: _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEEC1ERKS5_
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::clone_impl(boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> > const&)  (112 B)

// ADDRESS: 0x002a242c
// SYMBOL: _ZN5boost15throw_exceptionINS_11regex_errorEEEvRKT_
// DEMANGLED: void boost::throw_exception<boost::regex_error>(boost::regex_error const&)  (104 B)

// ADDRESS: 0x002a2494
// SYMBOL: _ZN5boost17enable_error_infoINS_11regex_errorEEENS_16exception_detail29enable_error_info_return_typeIT_E4typeERKS4_
// DEMANGLED: boost::exception_detail::enable_error_info_return_type<boost::regex_error>::type boost::enable_error_info<boost::regex_error>(boost::regex_error const&)  (26 B)

// ADDRESS: 0x002a24b0
// SYMBOL: _ZN5boost16exception_detail19error_info_injectorINS_11regex_errorEED1Ev
// DEMANGLED: boost::exception_detail::error_info_injector<boost::regex_error>::~error_info_injector()  (68 B)

// ADDRESS: 0x002a24fc
// SYMBOL: _ZN5boost16exception_detail19error_info_injectorINS_11regex_errorEED0Ev
// DEMANGLED: boost::exception_detail::error_info_injector<boost::regex_error>::~error_info_injector()  (30 B)

// ADDRESS: 0x002a251c
// SYMBOL: _ZThn16_N5boost16exception_detail19error_info_injectorINS_11regex_errorEED0Ev
// DEMANGLED: non-virtual thunk to boost::exception_detail::error_info_injector<boost::regex_error>::~error_info_injector()  (6 B)

// ADDRESS: 0x002a2524
// SYMBOL: _ZN5boost24enable_current_exceptionINS_16exception_detail19error_info_injectorINS_11regex_errorEEEEENS1_10clone_implIT_EERKS6_
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> > boost::enable_current_exception<boost::exception_detail::error_info_injector<boost::regex_error> >(boost::exception_detail::error_info_injector<boost::regex_error> const&)  (26 B)

// ADDRESS: 0x002a2540
// SYMBOL: _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEED1Ev
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::~clone_impl()  (88 B)

// ADDRESS: 0x002a2598
// SYMBOL: _ZThn16_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEED1Ev
// DEMANGLED: non-virtual thunk to boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::~clone_impl()  (6 B)

// ADDRESS: 0x002a25a0
// SYMBOL: _ZTv0_n20_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEED1Ev
// DEMANGLED: virtual thunk to boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::~clone_impl()  (38 B)

// ADDRESS: 0x002a25c8
// SYMBOL: _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEED0Ev
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::~clone_impl()  (30 B)

// ADDRESS: 0x002a25e8
// SYMBOL: _ZThn16_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEED0Ev
// DEMANGLED: non-virtual thunk to boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::~clone_impl()  (6 B)

// ADDRESS: 0x002a25f0
// SYMBOL: _ZTv0_n20_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEED0Ev
// DEMANGLED: virtual thunk to boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::~clone_impl()  (38 B)

// ADDRESS: 0x002a2618
// SYMBOL: _ZN5boost16exception_detail19error_info_injectorINS_11regex_errorEEC2ERKS2_
// DEMANGLED: boost::exception_detail::error_info_injector<boost::regex_error>::error_info_injector(boost::regex_error const&)  (60 B)

// ADDRESS: 0x002a2654
// SYMBOL: _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEEC1ERKS4_
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::clone_impl(boost::exception_detail::error_info_injector<boost::regex_error> const&)  (120 B)

// ADDRESS: 0x002a26cc
// SYMBOL: _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEE5cloneEv
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::clone() const  (64 B)

// ADDRESS: 0x002a270c
// SYMBOL: _ZTv0_n12_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEE5cloneEv
// DEMANGLED: virtual thunk to boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::clone() const  (38 B)

// ADDRESS: 0x002a2734
// SYMBOL: _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEE7rethrowEv
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::rethrow() const  (58 B)

// ADDRESS: 0x002a2770
// SYMBOL: _ZTv0_n16_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEE7rethrowEv
// DEMANGLED: virtual thunk to boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::rethrow() const  (34 B)

// ADDRESS: 0x002a2794
// SYMBOL: _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_11regex_errorEEEEC1ERKS5_NS5_9clone_tagE
// DEMANGLED: boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::clone_impl(boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> > const&, boost::exception_detail::clone_impl<boost::exception_detail::error_info_injector<boost::regex_error> >::clone_tag)  (124 B)
