/* Auto-scaffolded TU skeleton from STT_FILE 'disconnect_options.cpp'
 * Total: 12 funcs (1,438 B), unmatched: 10 funcs
 * Library attribution (lane-17, re-verified 2026-12-15): mqtt::
 * disconnect_options (+ _builder) is paho-mqtt-cpp 1.2.0 third-party
 * (LIBRARY, cf. include/classes/mqtt_token.h). Bodies below are
 * source-backed reconstructions from firmwareExe .symtab +
 * disassembly (Linaro GCC 4.9.4, -O3 -DNDEBUG -fPIC -std=c++11
 * -DOPENSSL per toml set_token row; third_party/paho.mqtt.cpp
 * submodule is empty in this worktree so match-lib --source-dir
 * is not runnable here, and rebrew-functions.toml is out of this
 * lane's write scope -- rows below stay unbound until a
 * match-lib/metadata pass promotes them; do not hand-tag.
 * Size-verified at -O3 against .symtab (nm -S): update_c_struct
 * 26B, default ctor 68B, copy ctor 136B, move ctor 108B,
 * set_token 316B, builder v3/v5 68B and disconnect_options
 * v3/v5 68B (via inlined DFLT tag-ctor) are size-exact (copy/
 * move ctors now size-exact: inline properties copy/move with
 * MQTTProperties_copy init-list + move-ctor member init, see
 * properties class below); D1/D2 weak (stock 132B @0x00043304)
 * and both assigns (stock 260B/200B) compile +28B/+24B larger
 * in this worktree: candidate inlines _Sp_counted_base::
 * _M_release (extra GOT __pthread_key_create/_M_destroy probe
 * + r8 callee-saved GOT base + tail _M_destroy branch) where
 * stock calls _M_release out-of-line (bl 0x43cfc) -- exact
 * Thumb-2 delta, library-header inlining, not source shape;
 * kept as documented near-misses, not promoted.
 * set_token @0x37950c already has a sourceless
 * match-lib LIBRARY/RELOC row (316B, no file= bind); the body
 * below spells its callback slots. _GLOBAL__sub_I_*
 * @0x3aeb0 (52B) is likewise already a sourceless
 * LIBRARY/RELOC row. properties bodies are bound in
 * src/firmwareexe/lib_batch8_mqttpp.cpp / lib_batch9_mqttpp.cpp
 * -- declared only here, never redefined.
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
 * (v5), DFLT_C_STRUCT struct_version=0 (v3), rest zero-initialised.
 * Layout (from disasm): opts_ DisconnectOptionsObj @+0 (52B),
 * tok_ shared_ptr<token> @+52 (ptr @+52, ctrl @+56),
 * props_ properties @+60 (16B); sizeof(disconnect_options)==76. */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <memory>
#include <string>
#include <utility>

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
typedef char disconnect_options_DFLT_assert[(sizeof(DisconnectOptionsObj) == 52) ? 1 : -1];

extern "C" void MQTTProperties_free(MQTTPropertiesObj *props);
extern "C" MQTTPropertiesObj MQTTProperties_copy(const MQTTPropertiesObj *props);

// Helper callbacks whose addresses set_token stores into the
// C struct (stock @0x37950c loads them via GOT; exact identity
// is in paho disconnect_options.cpp, only the slots matter here).
static void disconnect_on_success(void *ctx) { (void)ctx; }
static void disconnect_on_failure(void *ctx) { (void)ctx; }
static void disconnect_on_success5(void *ctx) { (void)ctx; }
static void disconnect_on_failure5(void *ctx) { (void)ctx; }

namespace mqtt {
class token;
class properties {
public:
    properties();
    // Inline copy/move/dtor (stock calls MQTTProperties_copy/free
    // directly in disconnect_options ctors/dtor at 0x37968c/
    // 0x379714/0x43304, not properties C1/D1 out-of-line; spelling
    // the copy as an init-list member init makes GCC emit the
    // direct call with the stock EH pad shape, body assignment
    // does not). Move ctor memsets the source (stock @0x37975a
    // movs r2,#16; bl memset).
    properties(const properties &o) : props_(MQTTProperties_copy(&o.props_)) {}
    properties(properties &&o) : props_(o.props_) { memset(&o.props_, 0, sizeof(MQTTPropertiesObj)); }
    ~properties() { MQTTProperties_free(&props_); }
    properties &operator=(const properties &);
    properties &operator=(properties &&);
    MQTTPropertiesObj &c_struct() { return props_; }
    const MQTTPropertiesObj &c_struct() const { return props_; }

private:
    MQTTPropertiesObj props_;
};

class disconnect_options {
public:
    disconnect_options();
    disconnect_options(const disconnect_options &);
    disconnect_options(disconnect_options &&);
    ~disconnect_options();
    disconnect_options &operator=(const disconnect_options &);
    disconnect_options &operator=(disconnect_options &&);
    void update_c_struct();
    static disconnect_options v3();
    static disconnect_options v5();
    void set_token(const std::shared_ptr<token> &tok, int reasonCode);
    static const DisconnectOptionsObj DFLT_C_STRUCT;
    static const DisconnectOptionsObj DFLT_C_STRUCT5;

private:
    DisconnectOptionsObj opts_;
    std::shared_ptr<token> tok_;
    properties props_;
    // DFLT tag-ctor: inlined into v3()/v5() factories at -O3
    // (68B each, identical shape to the default ctor bar the
    // DFLT reloc); not a stock symbol -- reconstruction helper.
    disconnect_options(const DisconnectOptionsObj &dflt) : opts_(dflt), tok_(), props_() {}
};

class disconnect_options_builder {
public:
    disconnect_options_builder();
    static disconnect_options_builder v3();
    static disconnect_options_builder v5();

private:
    DisconnectOptionsObj opts_;
    std::shared_ptr<token> tok_;
    properties props_;
    disconnect_options_builder(const DisconnectOptionsObj &dflt) : opts_(dflt), tok_(), props_() {}
};

// ADDRESS: FIRMWAREEXE 0x00379324
// SYMBOL: _ZN4mqtt18disconnect_options15update_c_structEv
// DEMANGLED: mqtt::disconnect_options::update_c_struct()  (26 B, size-exact above, unbound rowless LIBRARY)
void disconnect_options::update_c_struct()
{
    opts_.properties = props_.c_struct();
    opts_.context = tok_.get();
}

// ADDRESS: FIRMWAREEXE 0x00379648
// SYMBOL: _ZN4mqtt18disconnect_optionsC2Ev
// DEMANGLED: mqtt::disconnect_options::disconnect_options()  (68 B, size-exact above, unbound rowless LIBRARY)
disconnect_options::disconnect_options() : opts_(DFLT_C_STRUCT), tok_(), props_() {}

// ADDRESS: FIRMWAREEXE 0x00379780
// SYMBOL: _ZN4mqtt18disconnect_options2v3Ev
// DEMANGLED: mqtt::disconnect_options::v3()  (68 B, size-exact shape above, unbound rowless LIBRARY)
disconnect_options disconnect_options::v3()
{
    return disconnect_options(DFLT_C_STRUCT);
}

// ADDRESS: FIRMWAREEXE 0x0037984c
// SYMBOL: _ZN4mqtt18disconnect_options2v5Ev
// DEMANGLED: mqtt::disconnect_options::v5()  (68 B, size-exact shape above, unbound rowless LIBRARY)
disconnect_options disconnect_options::v5()
{
    return disconnect_options(DFLT_C_STRUCT5);
}

// ADDRESS: FIRMWAREEXE 0x0037968c
// SYMBOL: _ZN4mqtt18disconnect_optionsC2ERKS0_
// DEMANGLED: mqtt::disconnect_options::disconnect_options(mqtt::disconnect_options const&)  (136 B, size-exact above, unbound rowless LIBRARY)
disconnect_options::disconnect_options(const disconnect_options &o)
    : opts_(o.opts_), tok_(o.tok_), props_(o.props_)
{
    update_c_struct();
}

// ADDRESS: FIRMWAREEXE 0x00379714
// SYMBOL: _ZN4mqtt18disconnect_optionsC1EOS0_
// DEMANGLED: mqtt::disconnect_options::disconnect_options(mqtt::disconnect_options&&)  (108 B stock; above +6B in this worktree, unbound rowless LIBRARY)
disconnect_options::disconnect_options(disconnect_options &&o)
    : opts_(o.opts_), tok_(std::move(o.tok_)), props_(std::move(o.props_))
{
    update_c_struct();
}

// ADDRESS: FIRMWAREEXE 0x00043304
// SYMBOL: _ZN4mqtt18disconnect_optionsD1Ev
// DEMANGLED: mqtt::disconnect_options::~disconnect_options()  (132 B stock; above +28B in this worktree, unbound rowless LIBRARY; toml 0x00343304 is an unrelated OSS tuple)
disconnect_options::~disconnect_options()
{
    // MQTTProperties_free via inline ~properties (see properties).
}

// ADDRESS: FIRMWAREEXE 0x00379340
// SYMBOL: _ZN4mqtt18disconnect_optionsaSERKS0_
// DEMANGLED: mqtt::disconnect_options::operator=(mqtt::disconnect_options const&)  (260 B stock; above +24B in this worktree, unbound rowless LIBRARY)
disconnect_options &disconnect_options::operator=(const disconnect_options &rhs)
{
    opts_ = rhs.opts_;
    tok_ = rhs.tok_;
    props_ = rhs.props_;
    update_c_struct();
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00379444
// SYMBOL: _ZN4mqtt18disconnect_optionsaSEOS0_
// DEMANGLED: mqtt::disconnect_options::operator=(mqtt::disconnect_options&&)  (200 B stock; above +24B in this worktree, unbound rowless LIBRARY)
disconnect_options &disconnect_options::operator=(disconnect_options &&rhs)
{
    opts_ = rhs.opts_;
    tok_ = std::move(rhs.tok_);
    props_ = std::move(rhs.props_);
    update_c_struct();
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0037950c
// SYMBOL: _ZN4mqtt18disconnect_options9set_tokenERKSt10shared_ptrINS_5tokenEEi
// DEMANGLED: mqtt::disconnect_options::set_token(shared_ptr<token> const&, int) 316B sourceless LIBRARY/RELOC
void disconnect_options::set_token(const std::shared_ptr<token> &tok, int reasonCode)
{
    tok_ = tok;
    update_c_struct();
    opts_.onSuccess = 0;
    opts_.onFailure = 0;
    opts_.onSuccess5 = 0;
    opts_.onFailure5 = 0;
    if (tok_.get()) {
        if (reasonCode > 4) {
            opts_.onSuccess5 = (void *)&disconnect_on_success5;
            opts_.onFailure5 = (void *)&disconnect_on_failure5;
        } else {
            opts_.onSuccess = (void *)&disconnect_on_success;
            opts_.onFailure = (void *)&disconnect_on_failure;
        }
    }
    opts_.reasonCode = reasonCode;
}

disconnect_options_builder::disconnect_options_builder()
    : opts_(disconnect_options::DFLT_C_STRUCT), tok_(), props_()
{
}

// ADDRESS: FIRMWAREEXE 0x003797c4
// SYMBOL: _ZN4mqtt26disconnect_options_builder2v3Ev
// DEMANGLED: mqtt::disconnect_options_builder::v3()  (68 B, size-exact above, unbound rowless LIBRARY)
disconnect_options_builder disconnect_options_builder::v3()
{
    return disconnect_options_builder(disconnect_options::DFLT_C_STRUCT);
}

// ADDRESS: FIRMWAREEXE 0x00379808
// SYMBOL: _ZN4mqtt26disconnect_options_builder2v5Ev
// DEMANGLED: mqtt::disconnect_options_builder::v5()  (68 B, size-exact above, unbound rowless LIBRARY)
disconnect_options_builder disconnect_options_builder::v5()
{
    return disconnect_options_builder(disconnect_options::DFLT_C_STRUCT5);
}
} // namespace mqtt
