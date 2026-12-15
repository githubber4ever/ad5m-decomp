/* Auto-scaffolded TU skeleton from STT_FILE 'orcaServer.cpp'
 * Total: 485 funcs (162,454 B), unmatched: 119 funcs (87,150 B; 75,304 B matched)
 * Library clusters inside this TU (route via match-lib, not FUNCTION):
 *  - cpp-httplib 0.14.3: httplib::* symbols (73 entries in skeleton,
 *    incl. detail::stream_line_reader .part.105 @0x00032af0)
 *  - libstdc++: std::default_delete clones (4), std::_Function_handler/
 *    _Base_manager instantiations (32), _M_set_length_and_sharable
 *    .part.30 @0x001e79e4 (12B), _M_dispose @0x001e7e1c
 * OrcaServer::* methods taking httplib/std args are first-party.
 * _GLOBAL__sub_I @0x00038b2c (274B) is first-party TU-startup.
 * Canonical layout: include/classes/OrcaServer.h (QObject-derived
 * signal/slot contract; interior httplib span spelled only in
 * orca_server.cpp TU, not the shared header; _ZTI @0x3e5bac,
 * _ZTV @0x3e5bb8). Bodies below anchor against that header. */

// ADDRESS: FIRMWAREEXE 0x00032af0
// SYMBOL: _ZN7httplib6detail18stream_line_reader6appendEc.part.105
// DEMANGLED: httplib::detail::stream_line_reader::append(char) [clone .part.105]  (32 B)

// ADDRESS: FIRMWAREEXE 0x00032b10
// SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIPKcESaIS5_EEESaIS8_EEEclEPSA_.isra.850
// DEMANGLED: std::default_delete<std::vector<std::pair<long, std::vector<std::sub_match<char const*>, std::allocator<std::sub_match<char const*> > > >, std::allocator<std::pair<long, std::vector<std::sub_match<char const*>, std::allocator<std::sub_match<char const*> > > > > > >::operator()(std::vector<std::pair<long, std::vector<std::sub_match<char const*>, std::allocator<std::sub_match<char const*> > > >, std::allocator<std::pair<long, std::vector<std::sub_match<char const*>, std::allocator<std::sub_match<char const*> > > > > >*) const [clone .isra.850]  (50 B)

// ADDRESS: FIRMWAREEXE 0x00032b44
// SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEESaIS8_EEESaISB_EEEclEPSD_.isra.875
// DEMANGLED: std::default_delete<std::vector<std::pair<long, std::vector<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > >, std::allocator<std::pair<long, std::vector<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > > > > >::operator()(std::vector<std::pair<long, std::vector<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > >, std::allocator<std::pair<long, std::vector<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > > > > >*) const [clone .isra.875]  (50 B)

// ADDRESS: FIRMWAREEXE 0x00038b2c
// SYMBOL: _GLOBAL__sub_I__ZN10OrcaServerC2Ev
// DEMANGLED: _GLOBAL__sub_I__ZN10OrcaServerC2Ev  (274 B)

// ADDRESS: FIRMWAREEXE 0x001e79e0
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERKNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S6_E9_E9_M_invokeERKSt9_Any_dataS3_S6_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response const&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response const&)#11}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response const&)  (2 B)

// ADDRESS: FIRMWAREEXE 0x001e79e4
// SYMBOL: _ZNSs4_Rep26_M_set_length_and_sharableEj.part.30
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_set_length_and_sharable(unsigned int) [clone .part.30]  (12 B)

// ADDRESS: FIRMWAREEXE 0x001e79f0
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS2_8ResponseERKNS2_13ContentReaderEEUlRKNS2_17MultipartFormDataEE_E10_M_managerERSt9_Any_dataRKSG_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::request_upload_gcode(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)::{lambda(httplib::MultipartFormData const&)#1}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (78 B)

// ADDRESS: FIRMWAREEXE 0x001e7a40
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS2_8ResponseERKNS2_13ContentReaderEEUlPKcjE0_E10_M_managerERSt9_Any_dataRKSF_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::request_upload_gcode(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)::{lambda(char const*, unsigned int)#2}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (72 B)

// ADDRESS: FIRMWAREEXE 0x001e7a88
// SYMBOL: _ZNK7httplib6Server35dispatch_request_for_content_readerERNS_7RequestERNS_8ResponseENS_13ContentReaderERKSt6vectorISt4pairISt10unique_ptrINS_6detail11MatcherBaseESt14default_deleteISA_EESt8functionIFvRKS1_S4_RKS5_EEESaISL_EE.isra.196
// DEMANGLED: httplib::Server::dispatch_request_for_content_reader(httplib::Request&, httplib::Response&, httplib::ContentReader, std::vector<std::pair<std::unique_ptr<httplib::detail::MatcherBase, std::default_delete<httplib::detail::MatcherBase> >, std::function<void (httplib::Request const&, httplib::Response&, httplib::ContentReader const&)> >, std::allocator<std::pair<std::unique_ptr<httplib::detail::MatcherBase, std::default_delete<httplib::detail::MatcherBase> >, std::function<void (httplib::Request const&, httplib::Response&, httplib::ContentReader const&)> > > > const&) const [clone .isra.196]  (78 B)

// ADDRESS: FIRMWAREEXE 0x001e7ad8
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#1}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7b18
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE0_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#2}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7b58
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE1_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#3}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7b98
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseERKNS2_13ContentReaderEE2_E10_M_managerERSt9_Any_dataRKSD_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)#4}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7bd8
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE3_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#5}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7c18
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE4_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#6}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7c58
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE5_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#7}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7c98
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE6_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#8}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7cd8
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE7_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#9}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7d18
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS2_8ResponseEE8_E10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#10}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (64 B)

// ADDRESS: FIRMWAREEXE 0x001e7d58
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERKNS2_8ResponseEE9_E10_M_managerERSt9_Any_dataRKSB_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response const&)#11}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (60 B)

// ADDRESS: FIRMWAREEXE 0x001e7d94
// SYMBOL: _ZNSt8__detail16_Hashtable_allocISaINS_10_Hash_nodeISt4pairIKSsSsELb1EEEEE19_M_allocate_bucketsEj.isra.684
// DEMANGLED: std::__detail::_Hashtable_alloc<std::allocator<std::__detail::_Hash_node<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, true> > >::_M_allocate_buckets(unsigned int) [clone .isra.684]  (34 B)

// ADDRESS: FIRMWAREEXE 0x001e7db8
// SYMBOL: _ZNK7httplib6detail2ciclERKSsS3_.isra.324
// DEMANGLED: httplib::detail::ci::operator()(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) const [clone .isra.324]  (98 B)

// ADDRESS: FIRMWAREEXE 0x001e7e1c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.26
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.26]  (70 B)

// ADDRESS: FIRMWAREEXE 0x001e7e64
// SYMBOL: _ZNSt6vectorIcSaIcEE17_M_default_appendEj.part.920
// DEMANGLED: std::vector<char, std::allocator<char> >::_M_default_append(unsigned int) [clone .part.920]  (134 B)

// ADDRESS: FIRMWAREEXE 0x001e7eec
// SYMBOL: _ZNSt6vectorISt9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEESaIS6_EE17_M_default_appendEj.part.975
// DEMANGLED: std::vector<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >::_M_default_append(unsigned int) [clone .part.975]  (240 B)

// ADDRESS: FIRMWAREEXE 0x001e7fdc
// SYMBOL: _ZN10OrcaServer14doLightControlESs
// DEMANGLED: OrcaServer::doLightControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (262 B)

// ADDRESS: FIRMWAREEXE 0x001e826c
// SYMBOL: _ZNSt17_Function_handlerIFbPKcjEZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS4_8ResponseERKNS4_13ContentReaderEEUlS1_jE0_E9_M_invokeERKSt9_Any_dataS1_j
// DEMANGLED: std::_Function_handler<bool (char const*, unsigned int), OrcaServer::request_upload_gcode(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)::{lambda(char const*, unsigned int)#2}>::_M_invoke(std::_Any_data const&, char const*, unsigned int)  (44 B)

// ADDRESS: FIRMWAREEXE 0x001e82d8
// SYMBOL: _ZN10OrcaServer15getStatusStringEv
// DEMANGLED: OrcaServer::getStatusString()  (360 B)

// ADDRESS: FIRMWAREEXE 0x001e8440
// SYMBOL: _ZNK7httplib6Server16dispatch_requestERNS_7RequestERNS_8ResponseERKSt6vectorISt4pairISt10unique_ptrINS_6detail11MatcherBaseESt14default_deleteIS9_EESt8functionIFvRKS1_S4_EEESaISI_EE.isra.192
// DEMANGLED: httplib::Server::dispatch_request(httplib::Request&, httplib::Response&, std::vector<std::pair<std::unique_ptr<httplib::detail::MatcherBase, std::default_delete<httplib::detail::MatcherBase> >, std::function<void (httplib::Request const&, httplib::Response&)> >, std::allocator<std::pair<std::unique_ptr<httplib::detail::MatcherBase, std::default_delete<httplib::detail::MatcherBase> >, std::function<void (httplib::Request const&, httplib::Response&)> > > > const&) const [clone .isra.192]  (66 B)

// ADDRESS: FIRMWAREEXE 0x001e8484
// SYMBOL: _ZN10OrcaServerC2Ev
// DEMANGLED: OrcaServer::OrcaServer()  (1688 B)

// ADDRESS: FIRMWAREEXE 0x001e8b1c
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE14_M_match_tokenENS_12_ScannerBase7_TokenTE.part.772
// DEMANGLED: std::__detail::_Compiler<std::regex_traits<char> >::_M_match_token(std::__detail::_ScannerBase::_TokenT) [clone .part.772]  (26 B)

// ADDRESS: FIRMWAREEXE 0x001e8b38
// SYMBOL: _ZN10OrcaServerD2Ev
// DEMANGLED: OrcaServer::~OrcaServer()  (316 B)

// ADDRESS: FIRMWAREEXE 0x001e8c88
// SYMBOL: _ZN10OrcaServer10setLanModeEb
// DEMANGLED: OrcaServer::setLanMode(bool)  (204 B)

// ADDRESS: FIRMWAREEXE 0x001e8d54
// SYMBOL: _ZN10OrcaServer10stopServerEv
// DEMANGLED: OrcaServer::stopServer()  (308 B)

// ADDRESS: FIRMWAREEXE 0x001e8e88
// SYMBOL: _ZN10OrcaServer15startOrcaServerEv
// DEMANGLED: OrcaServer::startOrcaServer()  (312 B)

// ADDRESS: FIRMWAREEXE 0x001e8fc0
// SYMBOL: _ZN10OrcaServer12doOrcaServerEv
// DEMANGLED: OrcaServer::doOrcaServer()  (2436 B)

// ADDRESS: FIRMWAREEXE 0x001e9944
// SYMBOL: _Z16orcaListenThreadPv
// DEMANGLED: orcaListenThread(void*)  (136 B)

// ADDRESS: FIRMWAREEXE 0x001e99cc
// SYMBOL: _ZN10OrcaServer13initIPAddressE7QString
// DEMANGLED: OrcaServer::initIPAddress(QString)  (176 B)

// ADDRESS: FIRMWAREEXE 0x001e9a7c
// SYMBOL: _ZN10OrcaServer15check_sn_accessERKN7httplib7RequestERNS0_8ResponseERSsb
// DEMANGLED: OrcaServer::check_sn_access(httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool)  (1870 B)

// ADDRESS: FIRMWAREEXE 0x001ea1cc
// SYMBOL: _ZN10OrcaServer18request_check_codeERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_check_code(httplib::Request const&, httplib::Response&)  (1620 B)

// ADDRESS: FIRMWAREEXE 0x001ea820
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#1}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001ea828
// SYMBOL: _ZN10OrcaServer15request_controlERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_control(httplib::Request const&, httplib::Response&)  (4030 B)

// ADDRESS: FIRMWAREEXE 0x001eb7e8
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E3_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#5}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001eb7f0
// SYMBOL: _ZN10OrcaServer20doTemperatureControlEiiii
// DEMANGLED: OrcaServer::doTemperatureControl(int, int, int, int)  (532 B)

// ADDRESS: FIRMWAREEXE 0x001eba04
// SYMBOL: _ZN10OrcaServer17doPrintSetControlEfiii
// DEMANGLED: OrcaServer::doPrintSetControl(float, int, int, int)  (528 B)

// ADDRESS: FIRMWAREEXE 0x001ebc14
// SYMBOL: _ZN10OrcaServer13doPrintActionESsSs
// DEMANGLED: OrcaServer::doPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (480 B)

// ADDRESS: FIRMWAREEXE 0x001ebdf4
// SYMBOL: _ZN10OrcaServer10doPowerOffESsi
// DEMANGLED: OrcaServer::doPowerOff(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int)  (384 B)

// ADDRESS: FIRMWAREEXE 0x001ebf74
// SYMBOL: _ZN10OrcaServer14doStateControlESs
// DEMANGLED: OrcaServer::doStateControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (352 B)

// ADDRESS: FIRMWAREEXE 0x001ec0d4
// SYMBOL: _ZN10OrcaServer15doCameraControlESs
// DEMANGLED: OrcaServer::doCameraControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (296 B)

// ADDRESS: FIRMWAREEXE 0x001ec1fc
// SYMBOL: _ZN10OrcaServer16doChangeUserInfoESsSs
// DEMANGLED: OrcaServer::doChangeUserInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >)  (436 B)

// ADDRESS: FIRMWAREEXE 0x001ec3b0
// SYMBOL: _ZN10OrcaServer15request_productERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_product(httplib::Request const&, httplib::Response&)  (1416 B)

// ADDRESS: FIRMWAREEXE 0x001ec938
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E1_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#3}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001ec940
// SYMBOL: _ZNSt17_Function_handlerIFbRKN7httplib17MultipartFormDataEEZN10OrcaServer20request_upload_gcodeERKNS0_7RequestERNS0_8ResponseERKNS0_13ContentReaderEEUlS3_E_E9_M_invokeERKSt9_Any_dataS3_
// DEMANGLED: std::_Function_handler<bool (httplib::MultipartFormData const&), OrcaServer::request_upload_gcode(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)::{lambda(httplib::MultipartFormData const&)#1}>::_M_invoke(std::_Any_data const&, httplib::MultipartFormData const&)  (1024 B)

// ADDRESS: FIRMWAREEXE 0x001ecd40
// SYMBOL: _ZN10OrcaServer16request_get_thumERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_get_thum(httplib::Request const&, httplib::Response&)  (2880 B)

// ADDRESS: FIRMWAREEXE 0x001ed880
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E7_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#9}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001ed888
// SYMBOL: _ZN10OrcaServer11getDiskFreeEv
// DEMANGLED: OrcaServer::getDiskFree()  (162 B)

// ADDRESS: FIRMWAREEXE 0x001ed92c
// SYMBOL: _ZN10OrcaServer18getGcodeListDetailE13GcodeFileInfo
// DEMANGLED: OrcaServer::getGcodeListDetail(GcodeFileInfo)  (1744 B)

// ADDRESS: FIRMWAREEXE 0x001edffc
// SYMBOL: _ZN10OrcaServer18request_gcode_listERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_gcode_list(httplib::Request const&, httplib::Response&)  (2408 B)

// ADDRESS: FIRMWAREEXE 0x001ee964
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E4_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#6}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001ee96c
// SYMBOL: _ZN10OrcaServer21request_notifyWanBindERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_notifyWanBind(httplib::Request const&, httplib::Response&)  (1318 B)

// ADDRESS: FIRMWAREEXE 0x001eee94
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E8_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#10}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001eee9c
// SYMBOL: _ZN10OrcaServer14request_detailERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_detail(httplib::Request const&, httplib::Response&)  (7308 B)

// ADDRESS: FIRMWAREEXE 0x001f0b28
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E0_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#2}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001f0b30
// SYMBOL: _ZN10OrcaServer19request_print_gcodeERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_print_gcode(httplib::Request const&, httplib::Response&)  (2022 B)

// ADDRESS: FIRMWAREEXE 0x001f1318
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E6_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#8}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001f1320
// SYMBOL: _ZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderE
// DEMANGLED: OrcaServer::request_upload_gcode(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)  (4822 B)

// ADDRESS: FIRMWAREEXE 0x001f25f8
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_S8_E2_E9_M_invokeERKSt9_Any_dataS3_S5_S8_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&, httplib::ContentReader const&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&, httplib::ContentReader const&)#4}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&, httplib::ContentReader const&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001f2600
// SYMBOL: _ZN10OrcaServer19request_gcode_thumbERKN7httplib7RequestERNS0_8ResponseE
// DEMANGLED: OrcaServer::request_gcode_thumb(httplib::Request const&, httplib::Response&)  (3430 B)

// ADDRESS: FIRMWAREEXE 0x001f3368
// SYMBOL: _ZNSt17_Function_handlerIFvRKN7httplib7RequestERNS0_8ResponseEEZN10OrcaServer12doOrcaServerEvEUlS3_S5_E5_E9_M_invokeERKSt9_Any_dataS3_S5_
// DEMANGLED: std::_Function_handler<void (httplib::Request const&, httplib::Response&), OrcaServer::doOrcaServer()::{lambda(httplib::Request const&, httplib::Response&)#7}>::_M_invoke(std::_Any_data const&, httplib::Request const&, httplib::Response&)  (8 B)

// ADDRESS: FIRMWAREEXE 0x001f5570
// SYMBOL: _ZNSt17_Function_handlerIFvvEZN7httplib6detail21write_content_chunkedIZNS1_6Server27write_content_with_providerERNS1_6StreamERKNS1_7RequestERNS1_8ResponseERKSsSD_EUlvE_NS2_10compressorEEEbS6_RKSt8functionIFbjjRNS1_8DataSinkEEERKT_RT0_RNS1_5ErrorEEUlvE2_E9_M_invokeERKSt9_Any_data
// DEMANGLED: std::_Function_handler<void (), httplib::detail::write_content_chunked<httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1}, httplib::detail::compressor>(httplib::Stream&, std::function<bool (unsigned int, unsigned int, httplib::DataSink&)> const&, httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1} const&, httplib::detail::compressor&, httplib::Error&)::{lambda()#4}>::_M_invoke(std::_Any_data const&)  (974 B)

// ADDRESS: FIRMWAREEXE 0x001f59d8
// SYMBOL: _ZN7httplib6detail10decode_urlERKSsb
// DEMANGLED: httplib::detail::decode_url(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, bool)  (812 B)

// ADDRESS: FIRMWAREEXE 0x001f5d3c
// SYMBOL: _ZN7httplib6detail18stream_line_reader7getlineEv
// DEMANGLED: httplib::detail::stream_line_reader::getline()  (226 B)

// ADDRESS: FIRMWAREEXE 0x001f5f2c
// SYMBOL: _ZNSt4pairISsSsED1Ev
// DEMANGLED: std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >::~pair()  (162 B)

// ADDRESS: FIRMWAREEXE 0x001f61c8
// SYMBOL: _ZNSt17_Function_handlerIFbPKcjEZN7httplib6detail21write_content_chunkedIZNS3_6Server27write_content_with_providerERNS3_6StreamERKNS3_7RequestERNS3_8ResponseERKSsSF_EUlvE_NS4_10compressorEEEbS8_RKSt8functionIFbjjRNS3_8DataSinkEEERKT_RT0_RNS3_5ErrorEEUlS1_jE_E9_M_invokeERKSt9_Any_dataS1_j
// DEMANGLED: std::_Function_handler<bool (char const*, unsigned int), httplib::detail::write_content_chunked<httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1}, httplib::detail::compressor>(httplib::Stream&, std::function<bool (unsigned int, unsigned int, httplib::DataSink&)> const&, httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1} const&, httplib::detail::compressor&, httplib::Error&)::{lambda(char const*, unsigned int)#1}>::_M_invoke(std::_Any_data const&, char const*, unsigned int)  (660 B)

// ADDRESS: FIRMWAREEXE 0x001f65a0
// SYMBOL: _ZN7httplib6detail5splitEPKcS2_cSt8functionIFvS2_S2_EE
// DEMANGLED: httplib::detail::split(char const*, char const*, char, std::function<void (char const*, char const*)>)  (258 B)

// ADDRESS: FIRMWAREEXE 0x001f66c8
// SYMBOL: _ZN7httplib6detail27read_content_without_lengthERNS_6StreamESt8functionIFbPKcjyyEE
// DEMANGLED: httplib::detail::read_content_without_length(httplib::Stream&, std::function<bool (char const*, unsigned int, unsigned long long, unsigned long long)>)  (98 B)

// ADDRESS: FIRMWAREEXE 0x001f7008
// SYMBOL: _ZNSt6vectorISt6threadSaIS0_EE19_M_emplace_back_auxIIN7httplib10ThreadPool6workerEEEEvDpOT_
// DEMANGLED: void std::vector<std::thread, std::allocator<std::thread> >::_M_emplace_back_aux<httplib::ThreadPool::worker>(httplib::ThreadPool::worker&&)  (308 B)

// ADDRESS: FIRMWAREEXE 0x001f713c
// SYMBOL: _ZNSt17_Function_handlerIFPN7httplib9TaskQueueEvEZNS0_6ServerC4EvEUlvE_E9_M_invokeERKSt9_Any_data
// DEMANGLED: std::_Function_handler<httplib::TaskQueue* (), httplib::Server::Server()::{lambda()#1}>::_M_invoke(std::_Any_data const&)  (412 B)

// ADDRESS: FIRMWAREEXE 0x001f72d8
// SYMBOL: _ZNSt6thread5_ImplISt12_Bind_simpleIFN7httplib10ThreadPool6workerEvEEE6_M_runEv
// DEMANGLED: std::thread::_Impl<std::_Bind_simple<httplib::ThreadPool::worker ()> >::_M_run()  (392 B)

// ADDRESS: FIRMWAREEXE 0x001f790c
// SYMBOL: _ZNKSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_EN7httplib6detail2ciESaIS2_EE11equal_rangeERS1_
// DEMANGLED: std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::_Select1st<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, httplib::detail::ci, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::equal_range(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) const  (310 B)

// ADDRESS: FIRMWAREEXE 0x001f7dc8
// SYMBOL: _ZN7httplib6detail16parse_query_textERKSsRSt8multimapISsSsSt4lessISsESaISt4pairIS1_SsEEE
// DEMANGLED: httplib::detail::parse_query_text(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::multimap<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >&)  (150 B)

// ADDRESS: FIRMWAREEXE 0x001f7ec8
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_ESt4lessISsESaIS2_EE16_M_emplace_equalIJSsSsEEESt17_Rb_tree_iteratorIS2_EDpOT_
// DEMANGLED: std::_Rb_tree_iterator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::_Select1st<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::_M_emplace_equal<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&&)  (144 B)

// ADDRESS: FIRMWAREEXE 0x001f8094
// SYMBOL: _ZN7httplib6ServerD2Ev
// DEMANGLED: httplib::Server::~Server()  (892 B)

// ADDRESS: FIRMWAREEXE 0x001f86a8
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_EN7httplib6detail2ciESaIS2_EE11equal_rangeERS1_
// DEMANGLED: std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::_Select1st<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, httplib::detail::ci, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::equal_range(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (310 B)

// ADDRESS: FIRMWAREEXE 0x001f9090
// SYMBOL: _ZN7httplib6detail28write_content_without_lengthIZNS_6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsSB_EUlvE_EEbS4_RKSt8functionIFbjjRNS_8DataSinkEEERKT_
// DEMANGLED: bool httplib::detail::write_content_without_length<httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1}>(httplib::Stream&, std::function<bool (unsigned int, unsigned int, httplib::DataSink&)> const&, httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1} const&)  (676 B)

// ADDRESS: FIRMWAREEXE 0x001f9334
// SYMBOL: _ZN7httplib6detail13write_contentIZNS_6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsSB_EUlvE_EEbS4_RKSt8functionIFbjjRNS_8DataSinkEEEjjT_RNS_5ErrorE
// DEMANGLED: bool httplib::detail::write_content<httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1}>(httplib::Stream&, std::function<bool (unsigned int, unsigned int, httplib::DataSink&)> const&, unsigned int, unsigned int, httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1}, httplib::Error&)  (604 B)

// ADDRESS: FIRMWAREEXE 0x001f9590
// SYMBOL: _ZN7httplib6detail21write_content_chunkedIZNS_6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsSB_EUlvE_NS0_10compressorEEEbS4_RKSt8functionIFbjjRNS_8DataSinkEEERKT_RT0_RNS_5ErrorE
// DEMANGLED: bool httplib::detail::write_content_chunked<httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1}, httplib::detail::compressor>(httplib::Stream&, std::function<bool (unsigned int, unsigned int, httplib::DataSink&)> const&, httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda()#1} const&, httplib::detail::compressor&, httplib::Error&)  (816 B)

// ADDRESS: FIRMWAREEXE 0x001f98c0
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsN7httplib17MultipartFormDataEESt10_Select1stIS4_ESt4lessISsESaIS4_EE16_M_emplace_equalIJRS1_RKS3_EEESt17_Rb_tree_iteratorIS4_EDpOT_
// DEMANGLED: std::_Rb_tree_iterator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, httplib::MultipartFormData> > std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, httplib::MultipartFormData>, std::_Select1st<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, httplib::MultipartFormData> >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, httplib::MultipartFormData> > >::_M_emplace_equal<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, httplib::MultipartFormData const&>(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, httplib::MultipartFormData const&)  (312 B)

// ADDRESS: FIRMWAREEXE 0x001fa21c
// SYMBOL: _ZNK7httplib6Server18parse_request_lineEPKcRNS_7RequestE
// DEMANGLED: httplib::Server::parse_request_line(char const*, httplib::Request&) const  (834 B)

// ADDRESS: FIRMWAREEXE 0x001fa954
// SYMBOL: _ZN7httplib8Response11set_contentEPKcjRKSs
// DEMANGLED: httplib::Response::set_content(char const*, unsigned int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (280 B)

// ADDRESS: FIRMWAREEXE 0x001fab90
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI27compare_character_time_orcaEEvOS3_T_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::merge<compare_character_time_orca>(std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >&&, compare_character_time_orca)  (74 B)

// ADDRESS: FIRMWAREEXE 0x001fabdc
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI27compare_character_time_orcaEEvT_
// DEMANGLED: void std::list<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::sort<compare_character_time_orca>(compare_character_time_orca)  (218 B)

// ADDRESS: FIRMWAREEXE 0x001fadd4
// SYMBOL: _ZNSt17_Function_handlerIFvPKcS1_EZNK7httplib6Server18parse_request_lineES1_RNS3_7RequestEEUlS1_S1_E0_E9_M_invokeERKSt9_Any_dataS1_S1_
// DEMANGLED: std::_Function_handler<void (char const*, char const*), httplib::Server::parse_request_line(char const*, httplib::Request&) const::{lambda(char const*, char const*)#2}>::_M_invoke(std::_Any_data const&, char const*, char const*)  (356 B)

// ADDRESS: FIRMWAREEXE 0x001faf38
// SYMBOL: _ZN7httplib6detail12read_headersERNS_6StreamERSt8multimapISsSsNS0_2ciESaISt4pairIKSsSsEEE
// DEMANGLED: httplib::detail::read_headers(httplib::Stream&, std::multimap<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >, httplib::detail::ci, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >&)  (834 B)

// ADDRESS: FIRMWAREEXE 0x001fb27c
// SYMBOL: _ZN7httplib6detail20read_content_chunkedINS_7RequestEEEbRNS_6StreamERT_St8functionIFbPKcjyyEE
// DEMANGLED: bool httplib::detail::read_content_chunked<httplib::Request>(httplib::Stream&, httplib::Request&, std::function<bool (char const*, unsigned int, unsigned long long, unsigned long long)>)  (1106 B)

// ADDRESS: FIRMWAREEXE 0x001fbaf4
// SYMBOL: _ZNK7httplib6Server17read_content_coreERNS_6StreamERNS_7RequestERNS_8ResponseESt8functionIFbPKcjEES7_IFbRKNS_17MultipartFormDataEEESB_
// DEMANGLED: httplib::Server::read_content_core(httplib::Stream&, httplib::Request&, httplib::Response&, std::function<bool (char const*, unsigned int)>, std::function<bool (httplib::MultipartFormData const&)>, std::function<bool (char const*, unsigned int)>) const  (1796 B)

// ADDRESS: FIRMWAREEXE 0x001fc9d4
// SYMBOL: _ZN7httplib6detail28make_multipart_data_boundaryEv
// DEMANGLED: httplib::detail::make_multipart_data_boundary()  (1316 B)

// ADDRESS: FIRMWAREEXE 0x001fd4c4
// SYMBOL: _ZNSt4pairIKSsSsED1Ev
// DEMANGLED: std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >::~pair()  (162 B)

// ADDRESS: FIRMWAREEXE 0x001fd568
// SYMBOL: _ZNSt10_HashtableISsSt4pairIKSsSsESaIS2_ENSt8__detail10_Select1stESt8equal_toISsESt4hashISsENS4_18_Mod_range_hashingENS4_20_Default_ranged_hashENS4_20_Prime_rehash_policyENS4_17_Hashtable_traitsILb1ELb0ELb1EEEE21_M_insert_unique_nodeEjjPNS4_10_Hash_nodeIS2_Lb1EEE
// DEMANGLED: std::_Hashtable<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::__detail::_Select1st, std::equal_to<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::hash<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::__detail::_Mod_range_hashing, std::__detail::_Default_ranged_hash, std::__detail::_Prime_rehash_policy, std::__detail::_Hashtable_traits<true, false, true> >::_M_insert_unique_node(unsigned int, unsigned int, std::__detail::_Hash_node<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, true>*)  (166 B)

// ADDRESS: FIRMWAREEXE 0x001fe53c
// SYMBOL: _ZN7httplib6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsS9_
// DEMANGLED: httplib::Server::write_content_with_provider(httplib::Stream&, httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (740 B)

// ADDRESS: FIRMWAREEXE 0x001feed4
// SYMBOL: _ZN7httplib6Server19write_response_coreERNS_6StreamEbRKNS_7RequestERNS_8ResponseEb
// DEMANGLED: httplib::Server::write_response_core(httplib::Stream&, bool, httplib::Request const&, httplib::Response&, bool)  (2456 B)

// ADDRESS: FIRMWAREEXE 0x00200e58
// SYMBOL: _ZNSt8__detail9_ExecutorIN9__gnu_cxx17__normal_iteratorIPKcSsEESaISt9sub_matchIS5_EESt12regex_traitsIcELb1EE6_M_dfsILb0EEEvl
// DEMANGLED: void std::__detail::_Executor<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::regex_traits<char>, true>::_M_dfs<false>(long)  (912 B)

// ADDRESS: FIRMWAREEXE 0x002013fc
// SYMBOL: _ZNSt8__detail9_ExecutorIN9__gnu_cxx17__normal_iteratorIPKcSsEESaISt9sub_matchIS5_EESt12regex_traitsIcELb1EE6_M_dfsILb1EEEvl
// DEMANGLED: void std::__detail::_Executor<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::sub_match<__gnu_cxx::__normal_iterator<char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::regex_traits<char>, true>::_M_dfs<true>(long)  (928 B)

// ADDRESS: FIRMWAREEXE 0x002018fc
// SYMBOL: _ZNSt8__detail9_ExecutorIPKcSaISt9sub_matchIS2_EESt12regex_traitsIcELb1EE6_M_dfsILb0EEEvl
// DEMANGLED: void std::__detail::_Executor<char const*, std::allocator<std::sub_match<char const*> >, std::regex_traits<char>, true>::_M_dfs<false>(long)  (900 B)

// ADDRESS: FIRMWAREEXE 0x00201e7c
// SYMBOL: _ZNSt8__detail9_ExecutorIPKcSaISt9sub_matchIS2_EESt12regex_traitsIcELb1EE6_M_dfsILb1EEEvl
// DEMANGLED: void std::__detail::_Executor<char const*, std::allocator<std::sub_match<char const*> >, std::regex_traits<char>, true>::_M_dfs<true>(long)  (924 B)

// ADDRESS: FIRMWAREEXE 0x002055b4
// SYMBOL: _ZNSt14_Function_base13_Base_managerINSt8__detail15_BracketMatcherISt12regex_traitsIcELb0ELb1EEEE10_M_managerERSt9_Any_dataRKS7_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<std::__detail::_BracketMatcher<std::regex_traits<char>, false, true> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (754 B)

// ADDRESS: FIRMWAREEXE 0x002058a8
// SYMBOL: _ZNSt14_Function_base13_Base_managerINSt8__detail15_BracketMatcherISt12regex_traitsIcELb1ELb1EEEE10_M_managerERSt9_Any_dataRKS7_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<std::__detail::_BracketMatcher<std::regex_traits<char>, true, true> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (754 B)

// ADDRESS: FIRMWAREEXE 0x00207828
// SYMBOL: _ZNKSt8__detail15_BracketMatcherISt12regex_traitsIcELb0ELb1EE8_M_applyEcSt17integral_constantIbLb0EE
// DEMANGLED: std::__detail::_BracketMatcher<std::regex_traits<char>, false, true>::_M_apply(char, std::integral_constant<bool, false>) const  (552 B)

// ADDRESS: FIRMWAREEXE 0x00208070
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb1ELb0EEEvv
// DEMANGLED: void std::__detail::_Compiler<std::regex_traits<char> >::_M_insert_character_class_matcher<true, false>()  (622 B)

// ADDRESS: FIRMWAREEXE 0x002082e0
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb0ELb0EEEvv
// DEMANGLED: void std::__detail::_Compiler<std::regex_traits<char> >::_M_insert_character_class_matcher<false, false>()  (874 B)

// ADDRESS: FIRMWAREEXE 0x002086fc
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE18_M_expression_termILb0ELb0EEEbRSt4pairIbcERNS_15_BracketMatcherIS2_XT_EXT0_EEE
// DEMANGLED: bool std::__detail::_Compiler<std::regex_traits<char> >::_M_expression_term<false, false>(std::pair<bool, char>&, std::__detail::_BracketMatcher<std::regex_traits<char>, false, false>&)  (1354 B)

// ADDRESS: FIRMWAREEXE 0x00208c48
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE25_M_insert_bracket_matcherILb0ELb0EEEvb
// DEMANGLED: void std::__detail::_Compiler<std::regex_traits<char> >::_M_insert_bracket_matcher<false, false>(bool)  (882 B)

// ADDRESS: FIRMWAREEXE 0x00209a1c
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE18_M_expression_termILb0ELb1EEEbRSt4pairIbcERNS_15_BracketMatcherIS2_XT_EXT0_EEE
// DEMANGLED: bool std::__detail::_Compiler<std::regex_traits<char> >::_M_expression_term<false, true>(std::pair<bool, char>&, std::__detail::_BracketMatcher<std::regex_traits<char>, false, true>&)  (1332 B)

// ADDRESS: FIRMWAREEXE 0x0020b844
// SYMBOL: _ZN7httplib6Server4PostERKSsSt8functionIFvRKNS_7RequestERNS_8ResponseEEE
// DEMANGLED: httplib::Server::Post(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::function<void (httplib::Request const&, httplib::Response&)>)  (122 B)

// ADDRESS: FIRMWAREEXE 0x0020c928
// SYMBOL: _ZN7httplib6Server19handle_file_requestERKNS_7RequestERNS_8ResponseEb
// DEMANGLED: httplib::Server::handle_file_request(httplib::Request const&, httplib::Response&, bool)  (1156 B)

// ADDRESS: FIRMWAREEXE 0x0020cdac
// SYMBOL: _ZN7httplib6Server7routingERNS_7RequestERNS_8ResponseERNS_6StreamE
// DEMANGLED: httplib::Server::routing(httplib::Request&, httplib::Response&, httplib::Stream&)  (1642 B)

// ADDRESS: FIRMWAREEXE 0x0020d418
// SYMBOL: _ZN7httplib6Server15process_requestERNS_6StreamEbRbRKSt8functionIFvRNS_7RequestEEE
// DEMANGLED: httplib::Server::process_request(httplib::Stream&, bool, bool&, std::function<void (httplib::Request&)> const&)  (3140 B)

// ADDRESS: FIRMWAREEXE 0x0020e05c
// SYMBOL: _ZN7httplib6Server24process_and_close_socketEi
// DEMANGLED: httplib::Server::process_and_close_socket(int)  (548 B)

// ADDRESS: FIRMWAREEXE 0x0020e280
// SYMBOL: _ZN7httplib6detail23MultipartFormDataParser5parseEPKcjRKSt8functionIFbS3_jEERKS4_IFbRKNS_17MultipartFormDataEEE
// DEMANGLED: httplib::detail::MultipartFormDataParser::parse(char const*, unsigned int, std::function<bool (char const*, unsigned int)> const&, std::function<bool (httplib::MultipartFormData const&)> const&)  (3500 B)
