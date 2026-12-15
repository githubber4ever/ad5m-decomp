/* Auto-scaffolded TU skeleton from STT_FILE 'message.cpp'
 * Total: 13 funcs (4,056 B), unmatched: 5 funcs (below). The other
 * 8 message.cpp funcs are LIBRARY-attributed, sourceless rebrew
 * match-lib rows (paho-mqtt-cpp 1.2.0, file=None): clear_payload
 * 0x37a050 (144B), set_payload 0x37a0e0 (164B), copy/move ctors
 * 0x37a1d4 (348B) / 0x37a330 (300B), MQTTAsync_message ctor
 * 0x37ab80 (384B), get_topic 0x375db0 (100B), plus the
 * DFLT_C_STRUCT/DFLT_RETAINED/DFLT_QOS .rodata objects. Absence
 * here is attribution, not a gap; bodies land via match-lib.
 * Layout evidence (rebrew binary asm show): default ctor
 * _ZN4mqtt7messageC2Ev @0x37a184 copies 48B via ldm/stm x3 ->
 * sizeof(mqtt::message)==48 (0x30); buffer_ref ctor @0x37a7b0
 * stores int arg @+0x10 (str.w sl,[r6,#0x10] @0x37a85e) and
 * bool arg @+0x14 (str r4,[r6,#0x14] @0x37a866). Decl-only. */

// ADDRESS: FIRMWAREEXE 0x0037a184
// SYMBOL: _ZN4mqtt7messageC2Ev
// DEMANGLED: mqtt::message::message()  (80 B)

// ADDRESS: FIRMWAREEXE 0x0037a45c
// SYMBOL: _ZN4mqtt7messageaSERKS0_
// DEMANGLED: mqtt::message::operator=(mqtt::message const&)  (456 B)

// ADDRESS: FIRMWAREEXE 0x0037a624
// SYMBOL: _ZN4mqtt7messageaSEOS0_
// DEMANGLED: mqtt::message::operator=(mqtt::message&&)  (396 B)

// ADDRESS: FIRMWAREEXE 0x0037a7b0
// SYMBOL: _ZN4mqtt7messageC2ENS_10buffer_refIcEES2_ibRKNS_10propertiesE
// DEMANGLED: mqtt::message::message(mqtt::buffer_ref<char>, mqtt::buffer_ref<char>, int, bool, mqtt::properties const&)  (464 B)

// ADDRESS: FIRMWAREEXE 0x0037a980
// SYMBOL: _ZN4mqtt7messageC2ENS_10buffer_refIcEEPKvjibRKNS_10propertiesE
// DEMANGLED: mqtt::message::message(mqtt::buffer_ref<char>, void const*, unsigned int, int, bool, mqtt::properties const&)  (512 B)
