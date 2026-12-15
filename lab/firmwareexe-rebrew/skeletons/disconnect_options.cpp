/* Auto-scaffolded TU skeleton from STT_FILE 'disconnect_options.cpp'
 * Total: 12 funcs (1,438 B), unmatched: 10 funcs
 * Consolidation (lane-17, re-verified 2026-12-14, LIBRARY audit
 * 2026-12-15): mqtt::disconnect_options (+ _builder) is
 * paho-mqtt-cpp 1.2.0 third-party (LIBRARY, cf.
 * include/classes/mqtt_token.h scaffold). No src/firmwareexe body
 * for the funcs below and no toml row for any func below (nm -S:
 * update_c_struct @0x379324 26B .. v5 @0x37984c 68B, D1/D2 weak
 * W @0x00043304 132B re-verified this run -- still no toml row
 * at 0x00043304 (toml 0x00343304 is an unrelated OSS tuple);
 * submodules third_party/paho.mqtt.cpp empty in
 * this worktree, so match-lib --source-dir not runnable here --
 * do not hand-tag FUNCTION); set_token @0x37950c is the exception
 * -- sourceless match-lib LIBRARY/RELOC row (316B, paho-mqtt-cpp
 * 1.2.0, no file= bind) whose body spells the C-struct callback
 * slots below. _GLOBAL__sub_I_disconnect_options.cpp @0x3aeb0
 * (52B) is likewise already a sourceless LIBRARY/RELOC row.
 * Only a decl-only forward decl in mqtt_update_mgr.cpp here.
 * Library-attribution lane owns matches; keep skeleton separate
 * from first-party Qt TUs.
 * .rodata globals (.symtab OBJECT GLOBAL sec15, 52B each):
 * _ZN4mqtt18disconnect_options13DFLT_C_STRUCTE @0x6284c8 and
 * _ZN4mqtt18disconnect_options14DFLT_C_STRUCT5E @0x628494 (v5 variant);
 * 52B == sizeof of the C struct they initialise (update_c_struct
 * @0x379324 touches it) -- do not type as void-star or smaller struct.
 * Typed decls below: .rodata dump {MQTD, struct_version=0/1, rest 0}
 * matches paho DisconnectOptionsObj (paho_mqtt_c.c: struct_id[4]
 * +0, struct_version +4, timeout +8, onSuccess +12, onFailure +16,
 * context +20, properties(16B) +24, reasonCode +40, onSuccess5 +44,
 * onFailure5 +48 == 52B). DFLT_C_STRUCT5 carries struct_version=1
 * (v5), DFLT_C_STRUCT struct_version=0 (v3), rest zero-initialised. */

#include <stdint.h>

namespace mqtt {
struct MQTTPropertiesObj {
    int count;
    int max_count;
    int length;
    void *array;
};
struct DisconnectOptionsObj {
    char struct_id[4];
    int struct_version;
    int timeout;
    void *onSuccess;
    void *onFailure;
    void *context;
    MQTTPropertiesObj properties;
    int reasonCode;
    void *onSuccess5;
    void *onFailure5;
};
class disconnect_options {
public:
    static const DisconnectOptionsObj DFLT_C_STRUCT;
    static const DisconnectOptionsObj DFLT_C_STRUCT5;
};
} // namespace mqtt
typedef char disconnect_options_DFLT_assert[(sizeof(mqtt::DisconnectOptionsObj) == 52) ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x00379324
// SYMBOL: _ZN4mqtt18disconnect_options15update_c_structEv
// DEMANGLED: mqtt::disconnect_options::update_c_struct()  (26 B)

// ADDRESS: FIRMWAREEXE 0x00379340
// SYMBOL: _ZN4mqtt18disconnect_optionsaSERKS0_
// DEMANGLED: mqtt::disconnect_options::operator=(mqtt::disconnect_options const&)  (260 B)

// ADDRESS: FIRMWAREEXE 0x00379444
// SYMBOL: _ZN4mqtt18disconnect_optionsaSEOS0_
// DEMANGLED: mqtt::disconnect_options::operator=(mqtt::disconnect_options&&)  (200 B)

// ADDRESS: FIRMWAREEXE 0x00379648
// SYMBOL: _ZN4mqtt18disconnect_optionsC2Ev
// DEMANGLED: mqtt::disconnect_options::disconnect_options()  (68 B)

// ADDRESS: FIRMWAREEXE 0x0037968c
// SYMBOL: _ZN4mqtt18disconnect_optionsC2ERKS0_
// DEMANGLED: mqtt::disconnect_options::disconnect_options(mqtt::disconnect_options const&)  (136 B)

// ADDRESS: FIRMWAREEXE 0x00379714
// SYMBOL: _ZN4mqtt18disconnect_optionsC1EOS0_
// DEMANGLED: mqtt::disconnect_options::disconnect_options(mqtt::disconnect_options&&)  (108 B)

// ADDRESS: FIRMWAREEXE 0x00379780
// SYMBOL: _ZN4mqtt18disconnect_options2v3Ev
// DEMANGLED: mqtt::disconnect_options::v3()  (68 B)

// ADDRESS: FIRMWAREEXE 0x003797c4
// SYMBOL: _ZN4mqtt26disconnect_options_builder2v3Ev
// DEMANGLED: mqtt::disconnect_options_builder::v3()  (68 B)

// ADDRESS: FIRMWAREEXE 0x00379808
// SYMBOL: _ZN4mqtt26disconnect_options_builder2v5Ev
// DEMANGLED: mqtt::disconnect_options_builder::v5()  (68 B)

// ADDRESS: FIRMWAREEXE 0x0037984c
// SYMBOL: _ZN4mqtt18disconnect_options2v5Ev
// DEMANGLED: mqtt::disconnect_options::v5()  (68 B)

// ADDRESS: FIRMWAREEXE 0x0037950c
// SYMBOL: _ZN4mqtt18disconnect_options9set_tokenERKSt10shared_ptrINS_5tokenEEi
// DEMANGLED: mqtt::disconnect_options::set_token(shared_ptr<token> const&, int) 316B sourceless LIBRARY/RELOC
