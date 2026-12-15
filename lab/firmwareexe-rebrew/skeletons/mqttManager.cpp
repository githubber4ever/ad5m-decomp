/* Auto-scaffolded TU skeleton from STT_FILE 'mqttManager.cpp'
 * Total: 70 funcs (30,456 B), unmatched: 40 funcs
 * LIBRARY attribution note (2026-12-14; re-probed 2026-12-15):
 * entries below with mqtt::/Json::/std::/QList weak symbols
 * (e.g. mqtt::exception @0x00043894, mqtt::connect_options
 * D2 @0x00043e50, QList<QPair<string,int>> append/dtor,
 * Json::Reader dtor, _Sp_counted_ptr_inplace helpers) are
 * third-party LIBRARY (paho-mqtt-cpp 1.2.0 / jsoncpp / libstdc++
 * weak templates), not first-party MqttManager FUNCTIONs;
 * register via `rebrew match-lib --apply` (toml outside scope).
 * Upstream dry-runs 2026-12-15 (-O3 -DNDEBUG -fPIC -std=c++11,
 * -I paho.mqtt.c/src -I paho.mqtt.cpp/src): connect_options.cpp
 * 32 matched, async_client.cpp 86, token.cpp 39, message.cpp 12,
 * properties.cpp 13 -- but connect_options D2 @0x00043e50 and
 * exception C2 @0x00043894 still do not byte-match at
 * -O0/-O2/-O3/-Os (no flag combo tried), so they stay listed
 * here. Only MqttManager:: members are first-party.
 * Canonical layout (include/classes/MqttManager.h, _ZTI @0x3d75fc):
 * m_client+0x08 (getMqttCntStatus @0x3d660 ldr [this+8], cbz,
 * derefs client), m_word_0c+0x0c (ctor-zeroed word only),
 * bools+0x10/+0x11/+0x12, 10 std::string +0x14..+0x3c
 * (7 logged in setRegInfo @0x3e488; +0x30/+0x34/+0x38 copied only,
 * offset names retained), QMutex+0x3c/+0x40, sizeof 0x44.
 * Consolidation re-verified 2026-12-15 (cpp_elf_import.py consolidate,
 * rebrew 6.154.0): STT_FILE mqttManager.cpp -> mqttmanager.cpp is
 * MIXED -O2/-O3 ({-O2: 22, -O3: 8}; 10 movable + 5 already-home,
 * conflicted) -- split by flag group before any move; never merge
 * with -O0 paho/libstdc++ TUs. Movable D0 @0x3e474 stays in
 * ff_batch7_dtors.cpp, -O3 set 0x42fd8..0x4303c in
 * lib_batch8_mqttpp.cpp, MqttMgrRegInfo dtor @0x434e8 in
 * ff_batch9_struct_dtors.cpp. The 40 funcs below have no toml row
 * and no src anchor (verified 2026-12-15); moc_mqttManager stays
 * separate. No body moved. */

// ADDRESS: FIRMWAREEXE 0x0003585c
// SYMBOL: _GLOBAL__sub_I__ZN11MqttManagerC2EP7QObject
// DEMANGLED: _GLOBAL__sub_I__ZN11MqttManagerC2EP7QObject  (148 B)

// ADDRESS: FIRMWAREEXE 0x0003d1cc
// SYMBOL: _ZNSt14_Function_base13_Base_managerIZN11MqttManager8mqttInitERKSsS3_EUlS3_E_E10_M_managerERSt9_Any_dataRKS6_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<MqttManager::mqttInit(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)#1}>::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (66 B)

// ADDRESS: FIRMWAREEXE 0x0003d258
// SYMBOL: _ZN5QListI5QPairISsiEE4freeEPN9QListData4DataE.isra.43
// DEMANGLED: QList<QPair<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int> >::free(QListData::Data*) [clone .isra.43]  (142 B)

// ADDRESS: FIRMWAREEXE 0x0003d2e8
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.106
// DEMANGLED: std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::_M_destroy_data_aux(std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>, std::_Deque_iterator<Json::Reader::ErrorInfo, Json::Reader::ErrorInfo&, Json::Reader::ErrorInfo*>) [clone .isra.106]  (400 B)

// ADDRESS: FIRMWAREEXE 0x0003d478
// SYMBOL: _ZN11MqttManager10getRegInfoEv
// DEMANGLED: MqttManager::getRegInfo()  (486 B)

// ADDRESS: FIRMWAREEXE 0x0003d688
// SYMBOL: _ZN11MqttManager19buildConnectOptionsEv
// DEMANGLED: MqttManager::buildConnectOptions()  (1596 B)

// ADDRESS: FIRMWAREEXE 0x0003dcc4
// SYMBOL: _ZN11MqttManagerC1EP7QObject
// DEMANGLED: MqttManager::MqttManager(QObject*)  (528 B)

// ADDRESS: FIRMWAREEXE 0x0003ded4
// SYMBOL: _ZN11MqttManagerD1Ev
// DEMANGLED: MqttManager::~MqttManager()  (1438 B)

// ADDRESS: FIRMWAREEXE 0x0003e488
// SYMBOL: _ZN11MqttManager10setRegInfoERK14MqttMgrRegInfo
// DEMANGLED: MqttManager::setRegInfo(MqttMgrRegInfo const&)  (1272 B)

// ADDRESS: FIRMWAREEXE 0x0003e980
// SYMBOL: _ZN11MqttManager21startConnectMqttAsyncEv
// DEMANGLED: MqttManager::startConnectMqttAsync()  (1276 B)

// ADDRESS: FIRMWAREEXE 0x0003ee7c
// SYMBOL: _ZN11MqttManager15sendTeamDataMsgERKSs
// DEMANGLED: MqttManager::sendTeamDataMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (2388 B)

// ADDRESS: FIRMWAREEXE 0x0003f7d0
// SYMBOL: _ZN11MqttManager8mqttInitERKSsS1_
// DEMANGLED: MqttManager::mqttInit(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1048 B)

// ADDRESS: FIRMWAREEXE 0x0003fbe8
// SYMBOL: _ZNSt17_Function_handlerIFvRKSsEZN11MqttManager8mqttInitES1_S1_EUlS1_E_E9_M_invokeERKSt9_Any_dataS1_
// DEMANGLED: std::_Function_handler<void (std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&), MqttManager::mqttInit(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)::{lambda(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)#1}>::_M_invoke(std::_Any_data const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (454 B)

// ADDRESS: FIRMWAREEXE 0x0003fdb0
// SYMBOL: _ZN11MqttManager15subscribeTopicsEv
// DEMANGLED: MqttManager::subscribeTopics()  (1136 B)

// ADDRESS: FIRMWAREEXE 0x00040234
// SYMBOL: _ZN11MqttManager9mqttLoginEv
// DEMANGLED: MqttManager::mqttLogin()  (1208 B)

// ADDRESS: FIRMWAREEXE 0x000406ec
// SYMBOL: _ZN11MqttManager10mqttLogoutEv
// DEMANGLED: MqttManager::mqttLogout()  (1436 B)

// ADDRESS: FIRMWAREEXE 0x00040c88
// SYMBOL: _ZN11MqttManager21doConnectMqttInThreadEv
// DEMANGLED: MqttManager::doConnectMqttInThread()  (1612 B)

// ADDRESS: FIRMWAREEXE 0x000412e0
// SYMBOL: _ZN11MqttManager13handleRecvMsgERKSsS1_
// DEMANGLED: MqttManager::handleRecvMsg(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (3326 B)

// ADDRESS: FIRMWAREEXE 0x00041fe0
// SYMBOL: _ZN11MqttManager18getMqttConnectInfoEv
// DEMANGLED: MqttManager::getMqttConnectInfo()  (2620 B)

// ADDRESS: FIRMWAREEXE 0x00042a1c
// SYMBOL: _ZN11MqttManager12MqttCallback15connection_lostERKSs
// DEMANGLED: MqttManager::MqttCallback::connection_lost(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (468 B)

// ADDRESS: FIRMWAREEXE 0x00042bf0
// SYMBOL: _ZN11MqttManager12MqttCallback15message_arrivedESt10shared_ptrIKN4mqtt7messageEE
// DEMANGLED: MqttManager::MqttCallback::message_arrived(std::shared_ptr<mqtt::message const>)  (592 B)

// ADDRESS: FIRMWAREEXE 0x00042e40
// SYMBOL: _ZN11MqttManager15stopConnectMqttEv
// DEMANGLED: MqttManager::stopConnectMqtt()  (408 B)

// ADDRESS: FIRMWAREEXE 0x00043064
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceIN4mqtt7messageESaIS1_ELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
// DEMANGLED: std::_Sp_counted_ptr_inplace<mqtt::message, std::allocator<mqtt::message>, (__gnu_cxx::_Lock_policy)2>::_M_get_deleter(std::type_info const&)  (28 B)

// ADDRESS: FIRMWAREEXE 0x00043080
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISsSaISsELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
// DEMANGLED: std::_Sp_counted_ptr_inplace<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, (__gnu_cxx::_Lock_policy)2>::_M_get_deleter(std::type_info const&)  (28 B)

// ADDRESS: FIRMWAREEXE 0x0004309c
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISsSaISsELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
// DEMANGLED: std::_Sp_counted_ptr_inplace<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, (__gnu_cxx::_Lock_policy)2>::_M_dispose()  (92 B)

// ADDRESS: FIRMWAREEXE 0x000430f8
// SYMBOL: _ZN4mqtt9exceptionD2Ev
// DEMANGLED: mqtt::exception::~exception()  (108 B)

// ADDRESS: FIRMWAREEXE 0x00043164
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceIN4mqtt7messageESaIS1_ELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
// DEMANGLED: std::_Sp_counted_ptr_inplace<mqtt::message, std::allocator<mqtt::message>, (__gnu_cxx::_Lock_policy)2>::_M_dispose()  (250 B)

// ADDRESS: FIRMWAREEXE 0x00043260
// SYMBOL: _ZN4mqtt9exceptionD0Ev
// DEMANGLED: mqtt::exception::~exception()  (112 B)

// ADDRESS: FIRMWAREEXE 0x00043304
// SYMBOL: _ZN4mqtt18disconnect_optionsD1Ev
// DEMANGLED: mqtt::disconnect_options::~disconnect_options()  (132 B)

// ADDRESS: FIRMWAREEXE 0x00043388
// SYMBOL: _ZN4mqtt12async_client10disconnectEv
// DEMANGLED: mqtt::async_client::disconnect()  (166 B)

// ADDRESS: FIRMWAREEXE 0x00043430
// SYMBOL: _ZTv0_n40_N4mqtt12async_client10disconnectEv
// DEMANGLED: virtual thunk to mqtt::async_client::disconnect()  (182 B)

// ADDRESS: FIRMWAREEXE 0x00043804
// SYMBOL: _ZN9__gnu_cxx12__to_xstringISscEET_PFiPT0_jPKS2_St9__va_listEjS5_z
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> > __gnu_cxx::__to_xstring<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, char>(int (*)(char*, unsigned int, char const*, std::__va_list), unsigned int, char const*, ...)  (144 B)

// ADDRESS: FIRMWAREEXE 0x00043894
// SYMBOL: _ZN4mqtt9exceptionC2EiNS_10ReasonCodeERKSs
// DEMANGLED: mqtt::exception::exception(int, mqtt::ReasonCode, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1000 B)

// ADDRESS: FIRMWAREEXE 0x00043cd8
// SYMBOL: _ZN5QListI5QPairISsiEED1Ev
// DEMANGLED: QList<QPair<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int> >::~QList()  (36 B)

// ADDRESS: FIRMWAREEXE 0x00043d74
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_ESt4lessISsESaIS2_EE8_M_eraseEPSt13_Rb_tree_nodeIS2_E
// DEMANGLED: std::_Rb_tree<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::_Select1st<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >::_M_erase(std::_Rb_tree_node<std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >*)  (220 B)

// ADDRESS: FIRMWAREEXE 0x00043e50
// SYMBOL: _ZN4mqtt15connect_optionsD2Ev
// DEMANGLED: mqtt::connect_options::~connect_options()  (1588 B)

// ADDRESS: FIRMWAREEXE 0x000444ac
// SYMBOL: _ZN5QListI5QPairISsiEE18detach_helper_growEii
// DEMANGLED: QList<QPair<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int> >::detach_helper_grow(int, int)  (236 B)

// ADDRESS: FIRMWAREEXE 0x00044598
// SYMBOL: _ZN5QListI5QPairISsiEE6appendERKS1_
// DEMANGLED: QList<QPair<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int> >::append(QPair<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int> const&)  (86 B)

// ADDRESS: FIRMWAREEXE 0x000445f0
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EED2Ev
// DEMANGLED: std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::~_Deque_base()  (40 B)

// ADDRESS: FIRMWAREEXE 0x00044618
// SYMBOL: _ZN4Json6ReaderD1Ev
// DEMANGLED: Json::Reader::~Reader()  (274 B)
