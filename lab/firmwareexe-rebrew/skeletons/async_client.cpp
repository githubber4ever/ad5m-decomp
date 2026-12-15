// .symtab evidence (no code in this skeleton):
// _ZTVN4mqtt12async_clientE @0x69e7a8 332B OBJECT GLOBAL
// sec22 (.data.rel.ro) (primary header words relocated to
// {0, _ZTIN4mqtt12async_clientE}); _ZTIN4mqtt12async_clientE
// @0x69e788 24B OBJECT GLOBAL sec22 (.data.rel.ro) =
// __vmi_class_type_info (vtable word @0x6a1278): base
// mqtt::iasync_client at offset -164 (virtual, public) per
// classes-rtti.json; no staticMetaObject/qt_meta_* (non-QObject).
// Virtual thunks _ZTv0_n<NN>_... below encode the iasync_client
// secondary-table slot offsets (e.g. D1 n16, connect n24,
// remove_token n12); primary slots follow iasync_client order.

/* Auto-scaffolded TU skeleton from STT_FILE 'async_client.cpp'
 * Total: 151 funcs (21,964 B), unmatched: 79 funcs
 * Attribution: the 78 mqtt::async_client bodies below are third-party
 * Paho MQTT C++ LIBRARY (third_party/paho.mqtt.cpp v1.2.0), never
 * first-party FUNCTION. Verified re-run 2026-12-15 dry-run:
 * `rebrew match-lib --source-dir
 * ../../third_party/paho.mqtt.cpp/src/async_client.cpp --dry-run
 * --note "paho-mqtt-cpp 1.2.0" -I ../../third_party/paho.mqtt.cpp/src
 * -I ../../third_party/paho.mqtt.c/src --cflags "-march=armv7-a
 * -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb
 * -mtls-dialect=gnu -O3 -DNDEBUG -fPIC -std=c++11 -DOPENSSL"`
 * matches 86 (22 EXACT, 64 RELOC, 5762 B) repo-wide, but only 1 of
 * the 79 anchors in this skeleton (0x3302c) is among them and in
 * toml; the other 78 (0x371f30..0x376e30) have no toml row and do
 * not byte-match upstream async_client.cpp at -O2/-O3/-O3 -DNDEBUG
 * (dry-run --json, re-verified this run). They stay sourceless
 * unmatched LIBRARY pending a flag/source variant -- do not
 * claim them matched, and do not anchor bodies here. (Earlier
 * claim that the dry-run matched this TU's 79 anchors was wrong:
 * the 86 matches are interleaved callback/token/thread_queue
 * instantiations at 0x42fdc..0x376f14, mostly already in toml.)
 * The first anchor @0x3302c is LIBRARY RELOC in toml (.isra.160
 * default_delete<thread_queue<...>> clone, 40B, per binary
 * symtab nm 0003302d; toml row symbol says .isra.158, a
 * match-lib clone-numbering artifact -- skeleton SYMBOL below
 * follows the binary symtab); the remaining
 * std::/mqtt::thread_queue/promise helpers interleaved in this TU
 * are libstdc++ LIBRARY clones, not FlashForge code. Remaining
 * unmatched in TU are libstdc++ clones (archive dry-run against
 * pinned libstdc++.a yields only 5 further matches repo-wide). */

// ADDRESS: FIRMWAREEXE 0x0003302c
// SYMBOL: _ZNKSt14default_deleteIN4mqtt12thread_queueISt10shared_ptrIKNS0_7messageEESt5dequeIS5_SaIS5_EEEEEclEPS9_.isra.160
// DEMANGLED: std::default_delete<mqtt::thread_queue<std::shared_ptr<mqtt::message const>, std::deque<std::shared_ptr<mqtt::message const>, std::allocator<std::shared_ptr<mqtt::message const> > > > >::operator()(mqtt::thread_queue<std::shared_ptr<mqtt::message const>, std::deque<std::shared_ptr<mqtt::message const>, std::allocator<std::shared_ptr<mqtt::message const> > > >*) const [clone .isra.160]  (40 B)

// ADDRESS: FIRMWAREEXE 0x00371f30
// SYMBOL: _ZN4mqtt12async_client9add_tokenESt10shared_ptrINS_5tokenEE
// DEMANGLED: mqtt::async_client::add_token(std::shared_ptr<mqtt::token>)  (188 B)

// ADDRESS: FIRMWAREEXE 0x00371fec
// SYMBOL: _ZN4mqtt12async_client9add_tokenESt10shared_ptrINS_14delivery_tokenEE
// DEMANGLED: mqtt::async_client::add_token(std::shared_ptr<mqtt::delivery_token>)  (188 B)

// ADDRESS: FIRMWAREEXE 0x003720a8
// SYMBOL: _ZN4mqtt12async_client12set_callbackERNS_8callbackE
// DEMANGLED: mqtt::async_client::set_callback(mqtt::callback&)  (208 B)

// ADDRESS: FIRMWAREEXE 0x00372178
// SYMBOL: _ZTv0_n108_N4mqtt12async_client12set_callbackERNS_8callbackE
// DEMANGLED: virtual thunk to mqtt::async_client::set_callback(mqtt::callback&)  (10 B)

// ADDRESS: FIRMWAREEXE 0x00372184
// SYMBOL: _ZN4mqtt12async_client12on_connectedEPvPc
// DEMANGLED: mqtt::async_client::on_connected(void*, char*)  (204 B)

// ADDRESS: FIRMWAREEXE 0x00372250
// SYMBOL: _ZN4mqtt12async_client7publishENS_10buffer_refIcEES2_ib
// DEMANGLED: mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>, int, bool)  (292 B)

// ADDRESS: FIRMWAREEXE 0x00372374
// SYMBOL: _ZTv0_n92_N4mqtt12async_client7publishENS_10buffer_refIcEES2_ib
// DEMANGLED: virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>, int, bool)  (34 B)

// ADDRESS: FIRMWAREEXE 0x00372398
// SYMBOL: _ZN4mqtt12async_client7publishENS_10buffer_refIcEEPKvjib
// DEMANGLED: mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool)  (248 B)

// ADDRESS: FIRMWAREEXE 0x00372490
// SYMBOL: _ZTv0_n80_N4mqtt12async_client7publishENS_10buffer_refIcEEPKvjib
// DEMANGLED: virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool)  (38 B)

// ADDRESS: FIRMWAREEXE 0x003724b8
// SYMBOL: _ZN4mqtt12async_client7publishENS_10buffer_refIcEEPKvjibPvRNS_16iaction_listenerE
// DEMANGLED: mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool, void*, mqtt::iaction_listener&)  (256 B)

// ADDRESS: FIRMWAREEXE 0x003725b8
// SYMBOL: _ZTv0_n88_N4mqtt12async_client7publishENS_10buffer_refIcEEPKvjibPvRNS_16iaction_listenerE
// DEMANGLED: virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool, void*, mqtt::iaction_listener&)  (46 B)

// ADDRESS: FIRMWAREEXE 0x003725e8
// SYMBOL: _ZN4mqtt12async_client7connectEv
// DEMANGLED: mqtt::async_client::connect()  (52 B)

// ADDRESS: FIRMWAREEXE 0x00372630
// SYMBOL: _ZNK4mqtt12async_client26get_pending_delivery_tokenEi
// DEMANGLED: mqtt::async_client::get_pending_delivery_token(int) const  (204 B)

// ADDRESS: FIRMWAREEXE 0x003726fc
// SYMBOL: _ZTv0_n60_NK4mqtt12async_client26get_pending_delivery_tokenEi
// DEMANGLED: virtual thunk to mqtt::async_client::get_pending_delivery_token(int) const  (20 B)

// ADDRESS: FIRMWAREEXE 0x00372710
// SYMBOL: _ZN4mqtt12async_client20on_update_connectionEPvP21MQTTAsync_connectData
// DEMANGLED: mqtt::async_client::on_update_connection(void*, MQTTAsync_connectData*)  (364 B)

// ADDRESS: FIRMWAREEXE 0x0037287c
// SYMBOL: _ZN4mqtt12async_client9reconnectEv
// DEMANGLED: mqtt::async_client::reconnect()  (460 B)

// ADDRESS: FIRMWAREEXE 0x00372a48
// SYMBOL: _ZTv0_n36_N4mqtt12async_client9reconnectEv
// DEMANGLED: virtual thunk to mqtt::async_client::reconnect()  (20 B)

// ADDRESS: FIRMWAREEXE 0x00372a5c
// SYMBOL: _ZN4mqtt12async_client7connectENS_15connect_optionsE
// DEMANGLED: mqtt::async_client::connect(mqtt::connect_options)  (448 B)

// ADDRESS: FIRMWAREEXE 0x00372c1c
// SYMBOL: _ZTv0_n24_N4mqtt12async_client7connectENS_15connect_optionsE
// DEMANGLED: virtual thunk to mqtt::async_client::connect(mqtt::connect_options)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00372c30
// SYMBOL: _ZN4mqtt12async_client10disconnectENS_18disconnect_optionsE
// DEMANGLED: mqtt::async_client::disconnect(mqtt::disconnect_options)  (300 B)

// ADDRESS: FIRMWAREEXE 0x00372d5c
// SYMBOL: _ZTv0_n44_N4mqtt12async_client10disconnectENS_18disconnect_optionsE
// DEMANGLED: virtual thunk to mqtt::async_client::disconnect(mqtt::disconnect_options)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00372d70
// SYMBOL: _ZN4mqtt12async_client7connectENS_15connect_optionsEPvRNS_16iaction_listenerE
// DEMANGLED: mqtt::async_client::connect(mqtt::connect_options, void*, mqtt::iaction_listener&)  (484 B)

// ADDRESS: FIRMWAREEXE 0x00372f54
// SYMBOL: _ZTv0_n28_N4mqtt12async_client7connectENS_15connect_optionsEPvRNS_16iaction_listenerE
// DEMANGLED: virtual thunk to mqtt::async_client::connect(mqtt::connect_options, void*, mqtt::iaction_listener&)  (28 B)

// ADDRESS: FIRMWAREEXE 0x00372f70
// SYMBOL: _ZN4mqtt12async_client10disconnectEiPvRNS_16iaction_listenerE
// DEMANGLED: mqtt::async_client::disconnect(int, void*, mqtt::iaction_listener&)  (396 B)

// ADDRESS: FIRMWAREEXE 0x003730fc
// SYMBOL: _ZTv0_n52_N4mqtt12async_client10disconnectEiPvRNS_16iaction_listenerE
// DEMANGLED: virtual thunk to mqtt::async_client::disconnect(int, void*, mqtt::iaction_listener&)  (28 B)

// ADDRESS: FIRMWAREEXE 0x00373118
// SYMBOL: _ZN4mqtt12async_client9subscribeERKSsiRKNS_17subscribe_optionsERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, mqtt::subscribe_options const&, mqtt::properties const&)  (388 B)

// ADDRESS: FIRMWAREEXE 0x0037329c
// SYMBOL: _ZTv0_n116_N4mqtt12async_client9subscribeERKSsiRKNS_17subscribe_optionsERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, mqtt::subscribe_options const&, mqtt::properties const&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x003732bc
// SYMBOL: _ZN4mqtt12async_client11unsubscribeERKSsRKNS_10propertiesE
// DEMANGLED: mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::properties const&)  (380 B)

// ADDRESS: FIRMWAREEXE 0x00373438
// SYMBOL: _ZTv0_n132_N4mqtt12async_client11unsubscribeERKSsRKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::properties const&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x0037344c
// SYMBOL: _ZN4mqtt12async_client9subscribeERKSsiPvRNS_16iaction_listenerERKNS_17subscribe_optionsERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, void*, mqtt::iaction_listener&, mqtt::subscribe_options const&, mqtt::properties const&)  (400 B)

// ADDRESS: FIRMWAREEXE 0x003735dc
// SYMBOL: _ZTv0_n120_N4mqtt12async_client9subscribeERKSsiPvRNS_16iaction_listenerERKNS_17subscribe_optionsERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::subscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, void*, mqtt::iaction_listener&, mqtt::subscribe_options const&, mqtt::properties const&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x00373608
// SYMBOL: _ZN4mqtt12async_client11unsubscribeERKSsPvRNS_16iaction_listenerERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, void*, mqtt::iaction_listener&, mqtt::properties const&)  (392 B)

// ADDRESS: FIRMWAREEXE 0x00373790
// SYMBOL: _ZTv0_n144_N4mqtt12async_client11unsubscribeERKSsPvRNS_16iaction_listenerERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::unsubscribe(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, void*, mqtt::iaction_listener&, mqtt::properties const&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x003737b0
// SYMBOL: _ZN4mqtt12async_client12remove_tokenEPNS_5tokenE
// DEMANGLED: mqtt::async_client::remove_token(mqtt::token*)  (424 B)

// ADDRESS: FIRMWAREEXE 0x00373958
// SYMBOL: _ZTv0_n12_N4mqtt12async_client12remove_tokenEPNS_5tokenE
// DEMANGLED: virtual thunk to mqtt::async_client::remove_token(mqtt::token*)  (10 B)

// ADDRESS: FIRMWAREEXE 0x00373964
// SYMBOL: _ZN4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEEPvRNS_16iaction_listenerERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, void*, mqtt::iaction_listener&, mqtt::properties const&)  (492 B)

// ADDRESS: FIRMWAREEXE 0x00373b50
// SYMBOL: _ZTv0_n140_N4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEEPvRNS_16iaction_listenerERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, void*, mqtt::iaction_listener&, mqtt::properties const&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x00373b70
// SYMBOL: _ZN4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEEPvRNS_16iaction_listenerERKS5_INS_17subscribe_optionsESaISD_EERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, void*, mqtt::iaction_listener&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&)  (632 B)

// ADDRESS: FIRMWAREEXE 0x00373de8
// SYMBOL: _ZTv0_n128_N4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEEPvRNS_16iaction_listenerERKS5_INS_17subscribe_optionsESaISD_EERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, void*, mqtt::iaction_listener&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&)  (44 B)

// ADDRESS: FIRMWAREEXE 0x00373e14
// SYMBOL: _ZN4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, mqtt::properties const&)  (476 B)

// ADDRESS: FIRMWAREEXE 0x00373ff0
// SYMBOL: _ZTv0_n136_N4mqtt12async_client11unsubscribeESt10shared_ptrIKNS_17string_collectionEERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::unsubscribe(std::shared_ptr<mqtt::string_collection const>, mqtt::properties const&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00374004
// SYMBOL: _ZN4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEERKS5_INS_17subscribe_optionsESaISA_EERKNS_10propertiesE
// DEMANGLED: mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&)  (624 B)

// ADDRESS: FIRMWAREEXE 0x00374274
// SYMBOL: _ZTv0_n124_N4mqtt12async_client9subscribeESt10shared_ptrIKNS_17string_collectionEERKSt6vectorIiSaIiEERKS5_INS_17subscribe_optionsESaISA_EERKNS_10propertiesE
// DEMANGLED: virtual thunk to mqtt::async_client::subscribe(std::shared_ptr<mqtt::string_collection const>, std::vector<int, std::allocator<int> > const&, std::vector<mqtt::subscribe_options, std::allocator<mqtt::subscribe_options> > const&, mqtt::properties const&)  (32 B)

// ADDRESS: FIRMWAREEXE 0x00374294
// SYMBOL: _ZN4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEE
// DEMANGLED: mqtt::async_client::publish(std::shared_ptr<mqtt::message const>)  (512 B)

// ADDRESS: FIRMWAREEXE 0x00374494
// SYMBOL: _ZTv0_n100_N4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEE
// DEMANGLED: virtual thunk to mqtt::async_client::publish(std::shared_ptr<mqtt::message const>)  (20 B)

// ADDRESS: FIRMWAREEXE 0x003744a8
// SYMBOL: _ZN4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEEPvRNS_16iaction_listenerE
// DEMANGLED: mqtt::async_client::publish(std::shared_ptr<mqtt::message const>, void*, mqtt::iaction_listener&)  (524 B)

// ADDRESS: FIRMWAREEXE 0x003746b4
// SYMBOL: _ZTv0_n104_N4mqtt12async_client7publishESt10shared_ptrIKNS_7messageEEPvRNS_16iaction_listenerE
// DEMANGLED: virtual thunk to mqtt::async_client::publish(std::shared_ptr<mqtt::message const>, void*, mqtt::iaction_listener&)  (28 B)

// ADDRESS: FIRMWAREEXE 0x003746d0
// SYMBOL: _ZNK4mqtt12async_client27get_pending_delivery_tokensEv
// DEMANGLED: mqtt::async_client::get_pending_delivery_tokens() const  (352 B)

// ADDRESS: FIRMWAREEXE 0x00374830
// SYMBOL: _ZTv0_n64_NK4mqtt12async_client27get_pending_delivery_tokensEv
// DEMANGLED: virtual thunk to mqtt::async_client::get_pending_delivery_tokens() const  (20 B)

// ADDRESS: FIRMWAREEXE 0x00374844
// SYMBOL: _ZN4mqtt12async_clientC2ERKSsS2_iS2_
// DEMANGLED: mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (404 B)

// ADDRESS: FIRMWAREEXE 0x003749f0
// SYMBOL: _ZN4mqtt12async_clientC1ERKSsS2_iS2_
// DEMANGLED: mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (392 B)

// ADDRESS: FIRMWAREEXE 0x00374b8c
// SYMBOL: _ZN4mqtt12async_clientC2ERKSsS2_RKNS_14create_optionsES2_
// DEMANGLED: mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (396 B)

// ADDRESS: FIRMWAREEXE 0x00374d18
// SYMBOL: _ZN4mqtt12async_clientC1ERKSsS2_RKNS_14create_optionsES2_
// DEMANGLED: mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (388 B)

// ADDRESS: FIRMWAREEXE 0x00374e9c
// SYMBOL: _ZN4mqtt12async_clientC2ERKSsS2_RKNS_14create_optionsEPNS_19iclient_persistenceE
// DEMANGLED: mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, mqtt::iclient_persistence*)  (532 B)

// ADDRESS: FIRMWAREEXE 0x003750fc
// SYMBOL: _ZN4mqtt12async_clientC1ERKSsS2_RKNS_14create_optionsEPNS_19iclient_persistenceE
// DEMANGLED: mqtt::async_client::async_client(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, mqtt::create_options const&, mqtt::iclient_persistence*)  (524 B)

// ADDRESS: FIRMWAREEXE 0x0037534c
// SYMBOL: _ZN4mqtt12async_client14stop_consumingEv
// DEMANGLED: mqtt::async_client::stop_consuming()  (90 B)

// ADDRESS: FIRMWAREEXE 0x003753a8
// SYMBOL: _ZTv0_n152_N4mqtt12async_client14stop_consumingEv
// DEMANGLED: virtual thunk to mqtt::async_client::stop_consuming()  (10 B)

// ADDRESS: FIRMWAREEXE 0x003753b4
// SYMBOL: _ZN4mqtt12async_clientD1Ev
// DEMANGLED: mqtt::async_client::~async_client()  (236 B)

// ADDRESS: FIRMWAREEXE 0x003754a0
// SYMBOL: _ZTv0_n16_N4mqtt12async_clientD1Ev
// DEMANGLED: virtual thunk to mqtt::async_client::~async_client()  (10 B)

// ADDRESS: FIRMWAREEXE 0x003754dc
// SYMBOL: _ZN4mqtt12async_clientD2Ev
// DEMANGLED: mqtt::async_client::~async_client()  (236 B)

// ADDRESS: FIRMWAREEXE 0x003755c8
// SYMBOL: _ZN4mqtt12async_client18on_connection_lostEPvPc
// DEMANGLED: mqtt::async_client::on_connection_lost(void*, char*)  (160 B)

// ADDRESS: FIRMWAREEXE 0x00375668
// SYMBOL: _ZN4mqtt12async_client15on_disconnectedEPvP14MQTTProperties15MQTTReasonCodes
// DEMANGLED: mqtt::async_client::on_disconnected(void*, MQTTProperties*, MQTTReasonCodes)  (110 B)

// ADDRESS: FIRMWAREEXE 0x003756d8
// SYMBOL: _ZN4mqtt12async_client18on_message_arrivedEPvPciP17MQTTAsync_message
// DEMANGLED: mqtt::async_client::on_message_arrived(void*, char*, int, MQTTAsync_message*)  (496 B)

// ADDRESS: FIRMWAREEXE 0x003758c8
// SYMBOL: _ZN4mqtt12async_client15start_consumingEv
// DEMANGLED: mqtt::async_client::start_consuming()  (424 B)

// ADDRESS: FIRMWAREEXE 0x00375a70
// SYMBOL: _ZTv0_n148_N4mqtt12async_client15start_consumingEv
// DEMANGLED: virtual thunk to mqtt::async_client::start_consuming()  (10 B)

// ADDRESS: FIRMWAREEXE 0x00376408
// SYMBOL: _ZN4mqtt12async_client7publishENS_10buffer_refIcEES2_
// DEMANGLED: mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>)  (124 B)

// ADDRESS: FIRMWAREEXE 0x00376484
// SYMBOL: _ZTv0_n96_N4mqtt12async_client7publishENS_10buffer_refIcEES2_
// DEMANGLED: virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>)  (148 B)

// ADDRESS: FIRMWAREEXE 0x00376518
// SYMBOL: _ZN4mqtt12async_client7publishENS_10buffer_refIcEEPKvj
// DEMANGLED: mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int)  (96 B)

// ADDRESS: FIRMWAREEXE 0x00376578
// SYMBOL: _ZTv0_n84_N4mqtt12async_client7publishENS_10buffer_refIcEEPKvj
// DEMANGLED: virtual thunk to mqtt::async_client::publish(mqtt::buffer_ref<char>, void const*, unsigned int)  (120 B)

// ADDRESS: FIRMWAREEXE 0x003765f0
// SYMBOL: _ZN4mqtt12thread_queueISt10shared_ptrIKNS_7messageEESt5dequeIS4_SaIS4_EEE3getEv
// DEMANGLED: mqtt::thread_queue<std::shared_ptr<mqtt::message const>, std::deque<std::shared_ptr<mqtt::message const>, std::allocator<std::shared_ptr<mqtt::message const> > > >::get()  (244 B)

// ADDRESS: FIRMWAREEXE 0x003766e4
// SYMBOL: _ZN4mqtt12async_client15consume_messageEv
// DEMANGLED: mqtt::async_client::consume_message()  (16 B)

// ADDRESS: FIRMWAREEXE 0x003766f4
// SYMBOL: _ZTv0_n156_N4mqtt12async_client15consume_messageEv
// DEMANGLED: virtual thunk to mqtt::async_client::consume_message()  (38 B)

// ADDRESS: FIRMWAREEXE 0x0037690c
// SYMBOL: _ZN4mqtt12thread_queueISt10shared_ptrIKNS_7messageEESt5dequeIS4_SaIS4_EEE7try_getEPS4_
// DEMANGLED: mqtt::thread_queue<std::shared_ptr<mqtt::message const>, std::deque<std::shared_ptr<mqtt::message const>, std::allocator<std::shared_ptr<mqtt::message const> > > >::try_get(std::shared_ptr<mqtt::message const>*)  (268 B)

// ADDRESS: FIRMWAREEXE 0x00376a18
// SYMBOL: _ZN4mqtt12async_client19try_consume_messageEPSt10shared_ptrIKNS_7messageEE
// DEMANGLED: mqtt::async_client::try_consume_message(std::shared_ptr<mqtt::message const>*)  (8 B)

// ADDRESS: FIRMWAREEXE 0x00376a20
// SYMBOL: _ZTv0_n160_N4mqtt12async_client19try_consume_messageEPSt10shared_ptrIKNS_7messageEE
// DEMANGLED: virtual thunk to mqtt::async_client::try_consume_message(std::shared_ptr<mqtt::message const>*)  (16 B)

// ADDRESS: FIRMWAREEXE 0x00376a30
// SYMBOL: _ZN4mqtt12async_client7connectEPvRNS_16iaction_listenerE
// DEMANGLED: mqtt::async_client::connect(void*, mqtt::iaction_listener&)  (66 B)

// ADDRESS: FIRMWAREEXE 0x00376a74
// SYMBOL: _ZTv0_n32_N4mqtt12async_client7connectEPvRNS_16iaction_listenerE
// DEMANGLED: virtual thunk to mqtt::async_client::connect(void*, mqtt::iaction_listener&)  (20 B)

// ADDRESS: FIRMWAREEXE 0x00376e30
// SYMBOL: _ZN4mqtt12thread_queueISt10shared_ptrIKNS_7messageEESt5dequeIS4_SaIS4_EEE3putES4_
// DEMANGLED: mqtt::thread_queue<std::shared_ptr<mqtt::message const>, std::deque<std::shared_ptr<mqtt::message const>, std::allocator<std::shared_ptr<mqtt::message const> > > >::put(std::shared_ptr<mqtt::message const>)  (228 B)
