#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <math.h>
#include <string>
#include <map>
#include <stack>
#include <deque>
#include <ostream>

// LIBRARY jsoncpp (embedded in aliyun-oss-cpp-sdk, pinned
// third_party/aliyun-oss-cpp-sdk sdk/src/external/json/jsoncpp.cpp):
// every row bound to this file in rebrew-functions.toml is
// kind="LIBRARY" (note "jsoncpp (embedded in aliyun-oss-cpp-sdk)"),
// -O0 -std=gnu++11 -fno-exceptions. Third-party LIBRARY code, not
// first-party FUNCTION. Keep separate from first-party -O2 app TUs
// and from sibling lib_batch7/9_jsoncpp.cpp flag clusters.
// LIBRARY audit (re-verified 2026-12-15): toml binds 43 file= rows
// to this TU (all kind=LIBRARY, -O0 flags above); full toml VAs for
// this TU exceed the 39 ADDRESS anchors here by the 4 InRange rows
// at file tail. `rebrew match-lib --source-dir <this file>
// --cflags <flags above> --dry-run` reports 59 matched (6 EXACT,
// 53 RELOC, 2110 B) incl. those 4 InRange -- i.e. 15 emitted weak
// std:: instantiations have no toml row yet (the 43 bound rows plus
// _ZSt16__deque_buf_sizej are already LIBRARY; 59 - 43 - 1 = 15):
// _Rb_tree_iterator/_Rb_tree_node/__aligned_buffer for
// pair<CZString,Value> @0x2b2764/0x2b2780/0x2b279c/0x2b27c0/
// 0x2b32a4/0x2b3ddc/0x2b4e68, stack/deque for Value
// @0x2bcf60/0x2bd830/0x2bd864/0x2bdd44/0x2bf234/0x2bf274/0x2bffc0/
// 0x2c0368 (502 B total, 4 EXACT + 11 RELOC; _ZSt16__deque_buf_sizej
// @0x2bc960 is the 59th match, already LIBRARY libstdc++
// sourceless). They are LIBRARY, never FUNCTION; `match-lib
// --apply` without --cflags spuriously reports 0 matched (project
// default is -O2, verified), so always pass the -O0 cluster flags.
// Register in the toml-owning lane; rebrew-functions.toml is out of
// scope for this lane, do not hand-edit it or anchor the weak
// rows here.
namespace Json {

typedef int64_t Int64;
typedef uint64_t UInt64;
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;

enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class StaticString {
public:
    const char *c_str() const { return c_str_; }
private:
    const char *c_str_;
};

class Value {
public:
    class CZString {
    public:
        const char *cstr_;
        uint32_t storage_;
        bool operator<(const CZString &other) const;
    };

    typedef std::map<CZString, Value> ObjectValues;

    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };

#if __cplusplus >= 201103L
    Value(Value &&other);
#endif
    void initBasic(ValueType type, bool allocated = false);
    void swap(Value &other);
    void removeMember(const char *key);
    void removeMember(const std::string &key);

    // Canonical Json::Value layout (jsoncpp.cpp / lib_batch9_jsoncpp.cpp):
    // value_ +0x00 (8B), bits_ +0x08 (value_type_/allocated_),
    // comments_ +0x0c, start_ +0x10, limit_ +0x14; sizeof 0x18.
    // Evidence: initBasic 0x2b04a8 stores [this+#0xc/#0x10/#0x14],
    // Value::swap 0x2ae758 swaps +0xc/+0x10/+0x14.
    union {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        void *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;
};

class ValueIteratorBase {
public:
    typedef Value::ObjectValues::iterator ObjectIterator;
    ValueIteratorBase();
    explicit ValueIteratorBase(const ObjectIterator &current);
    void copy(const ValueIteratorBase &other);
    void increment();
    void decrement();
    Value &deref() const;
protected:
    ObjectIterator current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    explicit ValueConstIterator(const ObjectIterator &current);
    ValueConstIterator &operator=(const ValueIteratorBase &other);
};

class ValueIterator : public ValueIteratorBase {
public:
    explicit ValueIterator(const ObjectIterator &current);
    ValueIterator &operator=(const ValueIterator &other);
};

class Reader {
public:
    enum TokenType { tokenEndOfStream = 0 };
    struct Token {
        TokenType type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
        ErrorInfo();
        ~ErrorInfo();
    };
    struct StructuredError {
        ptrdiff_t offset_start;
        ptrdiff_t offset_limit;
        std::string message;
        StructuredError();
        ~StructuredError();
    };

    Value &currentValue();
    bool addError(const std::string &message, Token &token, const char *extra = 0);
    bool recoverFromError(TokenType skipUntilToken);
    bool addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken);
    char getNextChar();

private:
    // Canonical layout per jsoncpp.cpp Reader (ctor 0x2b6604: stack
    // move +0x00, errors deque C1 +0x28, string C1 +0x50/+0x68, ptr
    // nulls +0x54..+0x64, features word +0x6c, collectComments +
    // 0x70; parse 0x2b6860 document_ at +0x50 feeding begin_/end_/
    // current_ +0x54/+0x58/+0x5c). libstdc++ sizes (Linaro 4.9.4
    // ARM32): stack/deque 0x28 each, string 0x04 (COW), so begin_
    // lands at +0x54 as before. Naming errors_/document_ (same
    // offsets/sizes) does not move nodes_, so currentValue()/
    // addErrorAndRecover() codegen is unchanged.
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;  // +0x28 (0x28)
    std::string document_;          // +0x50 (0x04)
    const char *begin_;             // +0x54
    const char *end_;               // +0x58
    const char *current_;           // +0x5c
    const char *lastValueBegin_;    // +0x60 (verified in jsoncpp.cpp)
    Value *lastValue_;              // +0x64
    std::string comment_;           // +0x68 (0x04)
    // Features (jsoncpp.cpp:1040 canonical): 4 bools, 4B at +0x6c.
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    Features features_;             // +0x6c (4B)
    bool collectComments_;          // +0x70
};

class OurReader {
public:
    enum TokenType { tokenEndOfStream = 0 };
    struct Token {
        TokenType type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
        ErrorInfo();
        ~ErrorInfo();
    };
    struct StructuredError {
        ptrdiff_t offset_start;
        ptrdiff_t offset_limit;
        std::string message;
        StructuredError();
        ~StructuredError();
    };

    Value &currentValue();
    bool addError(const std::string &message, Token &token, const char *extra = 0);
    bool recoverFromError(TokenType skipUntilToken);
    bool addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken);
    char getNextChar();

private:
    // Canonical layout per jsoncpp.cpp OurReader (ctor 0x2b8fd0:
    // stack +0x00, errors deque +0x28, strings +0x50/+0x68, ptr
    // nulls +0x54..+0x64; tail differs from Reader: 12B OurFeatures
    // copy at +0x6c, collectComments at +0x78). begin_ stays +
    // 0x54; naming the slots does not change codegen here.
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;  // +0x28 (0x28)
    std::string document_;          // +0x50 (0x04)
    const char *begin_;             // +0x54
    const char *end_;               // +0x58
    const char *current_;           // +0x5c
    const char *lastValueBegin_;    // +0x60
    Value *lastValue_;              // +0x64
    std::string comment_;           // +0x68 (0x04)
    // OurFeatures (pinned upstream jsoncpp.cpp:1124, "exact copy of
    // Features" + extensions): 8 bools + int stackLimit_ = 12B at
    // +0x6c. Binary: ctor @0x2b8fd0 copies 12B via ldm/stm {r0,r1,r2}
    // @0x2b903e/0x2b9040; OurFeatures::all @0x2b8f6c zeroes 12B
    // (3 word stores). Was opaque uint8_t features_[12].
    struct OurFeatures {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
        bool allowSingleQuotes_;
        bool failIfExtra_;
        bool rejectDupKeys_;
        bool allowSpecialFloats_;
        int stackLimit_;
    };
    OurFeatures features_;          // +0x6c (12B)
    bool collectComments_;          // +0x78
};

class PathArgument {
public:
    enum Kind { kindNone = 0, kindIndex, kindKey };
    PathArgument();
    PathArgument(unsigned int index);
private:
    std::string key_;
    unsigned int index_;
    Kind kind_;
};

class Writer {
public:
    // _ZTVN4Json6WriterE @0x6168f0 (20B): 0,_ZTIN4Json6WriterE
    // @0x6169c0 (8B, no base),0,0,__cxa_pure_virtual -- pure
    // virtual dtor + pure write(Value) at word4. Declaration-only:
    // D1/C1 bodies in lib_batch7_jsoncpp.cpp (WriterD1 @0x2c304c
    // stores vptr only, no members).
    virtual ~Writer() = 0;
    virtual std::string write(const Value &root) = 0;
};

class StyledWriter : public Writer {
public:
    // _ZTIN4Json12StyledWriterE @0x61697c (12B) base=_ZTIN4Json6WriterE
    // @0x6169c0 (8B root __si typeinfo: vptr @0x6a1360, name
    // @0x6169c8 "N4Json6WriterE"; no _ZTI6Writer symbol exists).
    // _ZTVN4Json12StyledWriterE @0x6168c0 (20B): word4=
    // _ZN4Json12StyledWriter5writeERKNS_5ValueE. D1 @0x2c7000:
    // vptr@0, indentString_ dtor@20, document_ dtor@16,
    // vector dtor@4 (childValues_), bl WriterD1 -- so the former
    // flat layout (childValues_@0, rightMargin_@12, document_@16)
    // dropped the vptr word and shifted childValues_/rightMargin_;
    // document_/indentString_ offsets coincidentally survived.
    // C1 @0x2c34e0: WriterC1, vptr@0, vectorC1@4, stringC1@16
    // (document_), stringC1@20 (indentString_), 74@24
    // (rightMargin_), 3@28 (indentSize_), 0@32 (addChildValues_).
    // Upstream json.h StyledWriter tail: rightMargin_/indentSize_/
    // addChildValues_ (bool, pinned sdk json.h:2050-2052); int-sized
    // slots keep C1 stores identical. Former flat prefix put
    // childValues_@0/rightMargin_@12/document_@16/indent@20.
    std::string write(const Value &root);
    void writeIndent();
    void writeWithIndent(const std::string &value);
private:
    struct Offsets { uint32_t begin_; uint32_t end_; uint32_t capacity_; };
    Offsets childValues_;  // +0x04 (12B vector payload)
    std::string document_;    // +0x10
    std::string indentString_; // +0x14 (writeIndent appends to this)
    uint32_t rightMargin_; // +0x18 (74 in C1)
    uint32_t indentSize_;  // +0x1c (3 in C1; upstream indentSize_)
    uint32_t addChildValues_; // +0x20 (0 in C1; upstream bool word)
};

class StyledStreamWriter {
public:
    void writeIndent();
    void indent();
private:
    // Upstream json.h StyledStreamWriter (no base class):
    // ChildValues childValues_ (vector 0x0c) +0x00, document_ +0x0c,
    // indentString_ +0x10, rightMargin_ +0x14, indentation_ +0x18,
    // bitfields addChildValues_:1/indented_:1 packed in word +0x1c
    // (writeWithIndent @0x2c4bf0: ldrb [this+0x1c], ubfx #1,#1 =
    // indented_ bit1, bfc bit1). Former pad0_[12] hid childValues_;
    // former needIndent_ is the packed bitfield word, not a plain
    // bool. Typed as uint32_t bits_ (0x04) so indent()/writeIndent()
    // codegen stays byte-identical (only +0x0c/+0x10/+0x18 touched).
    struct ChildValues { uint32_t begin_; uint32_t end_; uint32_t capacity_; };
    ChildValues childValues_;     // +0x00 (vector<JSONCPP_STRING>, 12B)
    std::ostream *document_;      // +0x0c (writeIndent 0x2c4bc8: ldr [this+12])
    std::string indentString_;    // +0x10 (indent 0x2c4c30: this+16)
    uint32_t rightMargin_;        // +0x14
    std::string indentation_;     // +0x18 (indent: this+24)
    uint32_t bits_;               // +0x1c (addChildValues_:1 + indented_:1)
};

class StreamWriter {
public:
    // _ZTVN4Json12StreamWriterE @0x616920 (20B): 0,ZTI@0x616a04
    // (8B, no base),0,0,pure -- pure dtor + pure
    // write(Value,ostream*) word4. C1 @0x2c5d54: vptr@0, 0@4
    // (sout_). Declaration-only (bodies lib_batch7_jsoncpp.cpp).
    virtual ~StreamWriter() = 0;
    virtual void write(const Value &value, std::ostream *out) = 0;
    class Factory {
    public:
        // _ZTVN4Json12StreamWriter7FactoryE @0x616938 (20B):
        // 0,ZTI@0x616a24(8B),0,0,pure -- abstract-class vtable:
        // D1/D0 slots are 0 in stock .rodata (D1@0x2c5dc1/D0@0x2c5de9
        // exist as funcs but are not vtable slots; same GCC
        // abstract-class emission as CharReader/Writer above).
        virtual ~Factory();
        virtual StreamWriter *newStreamWriter() const = 0;
    };
private:
    std::ostream *sout_; // +0x04 (StreamWriterC1 stores 0)
};

class BuiltStyledStreamWriter : public StreamWriter {
public:
    // _ZTIN4Json23BuiltStyledStreamWriterE @0x61694c (12B)
    // base=_ZTIN4Json12StreamWriterE; _ZTV @0x6168a8 (20B) word4=
    // write(Value,ostream*). C1 @0x2c4f10: StreamWriterC1, vptr@0,
    // vector@8, indentString@20, 74@24, indentation@28, cs@32,
    // colon@36, null@40, ending@44, bits@48, precisionType@52,
    // precision@56. Former flat class (void* vptr_+sout_ prefix,
    // no base, no virtuals) emitted no _ZTV/_ZTI for this class.
    void write(const Value &value, std::ostream *out);
    void indent();
private:
    struct ChildValues { uint32_t begin_; uint32_t end_; uint32_t capacity_; };
    ChildValues childValues_;     // +0x08 (vector<JSONCPP_STRING>, 12B)
    std::string indentString_;    // +0x14 (indent 0x2c5a40: this+20)
    uint32_t rightMargin_;        // +0x18
    std::string indentation_;     // +0x1c (indent: this+28)
    uint32_t cs_;                 // +0x20 (CommentStyle::Enum)
    std::string colonSymbol_;     // +0x24
    std::string nullSymbol_;      // +0x28
    std::string endingLineFeedSymbol_; // +0x2c
    uint32_t bits_;               // +0x30 (addChildValues_/indented_/useSpecialFloats_ bitfields)
    uint32_t precisionType_;     // +0x34 (C1 @0x2c4fd2 stores arg here)
    uint32_t precision_;         // +0x38 (C1 @0x2c4fda stores arg here)
};

class CharReader {
    // Stock CharReader is abstract (ZTV @0x616588 20B: header
    // 0,ZTI@0x6165f0(8B) + slots 0,0,pure parse); nested Factory below is
    // the polymorphic surface this TU uses. Kept declaration-only
    // (no members) so Factory mangling stays Json::CharReader::
    // Factory without emitting a conflicting CharReader vtable.
public:
    class Factory {
    public:
        // _ZTVN4Json10CharReader7FactoryE @0x6165a0 (20B = 2-word
        // header + 3 slots): header = offset-to-top 0 /
        // _ZTIN4Json10CharReader7FactoryE @0x616614; slots are
        // 0,0,__cxa_pure_virtual@0x314dc in stock .rodata --
        // abstract-class vtable (D1@0x2bcc39/D0@0x2bcc61 funcs
        // exist but their slots are 0, as for every abstract
        // Json::* vtable here); slot2 pure newCharReader.
        virtual ~Factory();
        virtual CharReader *newCharReader() const = 0;
    };
};
class StreamWriterBuilder : public StreamWriter::Factory {
public:
    // _ZTVN4Json19StreamWriterBuilderE @0x616908 (20B = 2-word
    // header + 3 slots): header = offset-to-top 0 /
    // _ZTIN4Json19StreamWriterBuilderE @0x6169d8; slot0 D1
    // (@0x2c5e5d), slot1 D0 (@0x2c5e99), slot2 newStreamWriter
    // (_ZNK4Json19StreamWriterBuilder15newStreamWriterEv @0x2c5eb9).
    // _ZTIN4Json19StreamWriterBuilderE @0x6169d8 base slot =
    // _ZTIN4Json12StreamWriter7FactoryE @0x616a24 (8B); ctor @0x2c5e14
    // calls Factory::C1 and D1 @0x2c5e78 calls Factory::D1 (canonical:
    // lib_batch9_jsoncpp.cpp StreamWriterBuilder). Factory dtor is
    // declaration-only here (no body bound to this TU), so the D0
    // body below stays a plain D1+delete.
    virtual ~StreamWriterBuilder();
    StreamWriter *newStreamWriter() const;
    // Upstream json.h StreamWriterBuilder::settings_ (Json::Value
    // 0x18). Binary offset +0x08: ctor adds r3,#8 @0x2c5e20 then
    // ValueC1 (0x2ae318); D1 adds r3,#8 @0x2c5e6c then ValueDtor
    // (_ZN4Json5ValueD1Ev 0x2ae658) @0x2c5e70. So derived layout
    // is Factory vptr@0 + tail word@4, settings_@8, sizeof 0x20
    // (lib_batch9_jsoncpp.cpp twin spells settings_ directly;
    // OSS twin lib_batch9_oss_jsoncpp.cpp: +0x08). The 4B pad
    // keeps settings_ at its binary offset; D0 here stays RELOC
    // (D1+delete, verified) because Value has no user dtor
    // declared in this TU, so member-dtor emission does not
    // enter this TU's D0 body.
    uint32_t factory_tail_word_; // +0x04 (StreamWriter::Factory tail word;
                                 // no member access evidenced in binary --
                                 // ctor @0x2c5e14 never touches +0x04)
    Value settings_;           // +0x08 (0x18B -> sizeof 0x20)
};

static void releaseStringValue(char *value, unsigned int length);
static std::string valueToQuotedStringN(const char *value, unsigned int length);
std::string valueToString(LargestInt value);
std::string valueToString(LargestUInt value);
std::string valueToString(int value);
std::string valueToString(unsigned int value);
std::string valueToQuotedString(const char *value);
static bool IsIntegral(double d);
static char getDecimalPoint();

} // namespace Json

// ADDRESS: FIRMWAREEXE 0x002ad748
// SYMBOL: _ZN4Json17ValueIteratorBaseC2Ev
Json::ValueIteratorBase::ValueIteratorBase()
    : current_(), isNull_(true)
{
}

// ADDRESS: FIRMWAREEXE 0x002ad768
// SYMBOL: _ZN4Json17ValueIteratorBaseC2ERKSt17_Rb_tree_iteratorISt4pairIKNS_5Value8CZStringES3_EE
Json::ValueIteratorBase::ValueIteratorBase(const ObjectIterator &current)
    : current_(current), isNull_(false)
{
}

// ADDRESS: FIRMWAREEXE 0x002ad78c
// SYMBOL: _ZNK4Json17ValueIteratorBase5derefEv
Json::Value &Json::ValueIteratorBase::deref() const
{
    return current_->second;
}

// ADDRESS: FIRMWAREEXE 0x002ad7a8
// SYMBOL: _ZN4Json17ValueIteratorBase9incrementEv
void Json::ValueIteratorBase::increment()
{
    ++current_;
}

// ADDRESS: FIRMWAREEXE 0x002ad7c0
// SYMBOL: _ZN4Json17ValueIteratorBase9decrementEv
void Json::ValueIteratorBase::decrement()
{
    --current_;
}

// ADDRESS: FIRMWAREEXE 0x002ad860
// SYMBOL: _ZN4Json17ValueIteratorBase4copyERKS0_
void Json::ValueIteratorBase::copy(const Json::ValueIteratorBase &other)
{
    current_ = other.current_;
    isNull_ = other.isNull_;
}

// ADDRESS: FIRMWAREEXE 0x002adac4
// SYMBOL: _ZN4Json18ValueConstIteratorC2ERKSt17_Rb_tree_iteratorISt4pairIKNS_5Value8CZStringES3_EE
Json::ValueConstIterator::ValueConstIterator(const Json::ValueIteratorBase::ObjectIterator &current)
    : Json::ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x002adb18
// SYMBOL: _ZN4Json18ValueConstIteratoraSERKNS_17ValueIteratorBaseE
Json::ValueConstIterator &Json::ValueConstIterator::operator=(const Json::ValueIteratorBase &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002adb54
// SYMBOL: _ZN4Json13ValueIteratorC2ERKSt17_Rb_tree_iteratorISt4pairIKNS_5Value8CZStringES3_EE
Json::ValueIterator::ValueIterator(const Json::ValueIteratorBase::ObjectIterator &current)
    : Json::ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x002adc14
// SYMBOL: _ZN4Json13ValueIteratoraSERKS0_
Json::ValueIterator &Json::ValueIterator::operator=(const Json::ValueIterator &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002ade04
// SYMBOL: _ZN4Json5Value11CommentInfoD2Ev
Json::Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        Json::releaseStringValue(comment_, 0);
}

#if __cplusplus >= 201103L
// ADDRESS: FIRMWAREEXE 0x002ae630
// SYMBOL: _ZN4Json5ValueC2EOS0_
Json::Value::Value(Json::Value &&other)
{
    initBasic(nullValue);
    swap(other);
}
#endif

// ADDRESS: FIRMWAREEXE 0x002b10cc
// SYMBOL: _ZN4Json5Value12removeMemberERKSs
void Json::Value::removeMember(const std::string &key)
{
    removeMember(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x002b14ac
// SYMBOL: _ZN4JsonL10IsIntegralEd
static __attribute__((used)) bool Json::IsIntegral(double d)
{
    double integral_part;
    return modf(d, &integral_part) == 0.0;
}

// ADDRESS: FIRMWAREEXE 0x002b1d1c
// SYMBOL: _ZN4Json12PathArgumentC2Ev
Json::PathArgument::PathArgument()
    : key_(), index_(), kind_(Json::PathArgument::kindNone)
{
}

// ADDRESS: FIRMWAREEXE 0x002b1d44
// SYMBOL: _ZN4Json12PathArgumentC2Ej
Json::PathArgument::PathArgument(unsigned int index)
    : key_(), index_(index), kind_(Json::PathArgument::kindIndex)
{
}

namespace Json {
template <typename T, typename U>
static bool InRange(double d, T min, U max)
{
    return d >= min && d <= max;
}

// LIBRARY jsoncpp InRange<T,U> (upstream jsoncpp.cpp:2561)
// explicit instantiations bound in rebrew-functions.toml
// @0x002b2420/0x002b2464/0x002b24a8/0x002b24f0 (symbols
// _ZN4JsonL7InRangeIiiEEbdT_T0_ etc.), kind="LIBRARY" there.
// No ADDRESS anchors here: generated template-emission convention
// shared with explicit-instantiation TUs (e.g.
// lib_batch8_oss_outcome.cpp); rebrew test emits these 4 rows
// RELOC from this TU. Do not add ADDRESS anchors (would rebind
// template rows as first-party definitions).
// Consolidation (2026-12-15): moved from file tail (after
// @0x002c5e98) into VA order between PathArgument @0x002b1d44
// and getDecimalPoint @0x002b6380, matching the lib_batch7
// VA-order precedent; per-function bytes unchanged
// (-ffunction-sections, verified by rebrew test).
template bool InRange<int, int>(double, int, int);
template bool InRange<int, unsigned int>(double, int, unsigned int);
template bool InRange<long long, long long>(double, long long, long long);
template bool InRange<int, unsigned long long>(double, int, unsigned long long);
} // namespace Json

// ADDRESS: FIRMWAREEXE 0x002b6380
// SYMBOL: _ZN4JsonL15getDecimalPointEv
static __attribute__((used)) char Json::getDecimalPoint()
{
    struct lconv *lc = localeconv();
    return lc ? *(lc->decimal_point) : '\0';
}

// ADDRESS: FIRMWAREEXE 0x002b8948
// SYMBOL: _ZN4Json6Reader18addErrorAndRecoverERKSsRNS0_5TokenENS0_9TokenTypeE
bool Json::Reader::addErrorAndRecover(const std::string &message, Json::Reader::Token &token, Json::Reader::TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x002b8974
// SYMBOL: _ZN4Json6Reader12currentValueEv
Json::Value &Json::Reader::currentValue()
{
    return *(nodes_.top());
}

// ADDRESS: FIRMWAREEXE 0x002bb5c0
// SYMBOL: _ZN4Json9OurReader18addErrorAndRecoverERKSsRNS0_5TokenENS0_9TokenTypeE
bool Json::OurReader::addErrorAndRecover(const std::string &message, Json::OurReader::Token &token, Json::OurReader::TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x002bb5ec
// SYMBOL: _ZN4Json9OurReader12currentValueEv
Json::Value &Json::OurReader::currentValue()
{
    return *(nodes_.top());
}

// ADDRESS: FIRMWAREEXE 0x002bc9dc
// SYMBOL: _ZN4Json6Reader9ErrorInfoC2Ev
Json::Reader::ErrorInfo::ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x002bc9f8
// SYMBOL: _ZN4Json6Reader9ErrorInfoD2Ev
Json::Reader::ErrorInfo::~ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x002bca14
// SYMBOL: _ZN4Json6Reader15StructuredErrorC2Ev
Json::Reader::StructuredError::StructuredError() {}
// ADDRESS: FIRMWAREEXE 0x002bca30
// SYMBOL: _ZN4Json6Reader15StructuredErrorD2Ev
Json::Reader::StructuredError::~StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x002bca4c
// SYMBOL: _ZN4Json9OurReader9ErrorInfoC2Ev
Json::OurReader::ErrorInfo::ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x002bca68
// SYMBOL: _ZN4Json9OurReader9ErrorInfoD2Ev
Json::OurReader::ErrorInfo::~ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x002bca84
// SYMBOL: _ZN4Json9OurReader15StructuredErrorC2Ev
Json::OurReader::StructuredError::StructuredError() {}
// ADDRESS: FIRMWAREEXE 0x002bcaa0
// SYMBOL: _ZN4Json9OurReader15StructuredErrorD2Ev
Json::OurReader::StructuredError::~StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x002bcc38
// SYMBOL: _ZN4Json10CharReader7FactoryD2Ev
// ADDRESS: FIRMWAREEXE 0x002bcc60
// SYMBOL: _ZN4Json10CharReader7FactoryD0Ev
Json::CharReader::Factory::~Factory() {}

// ADDRESS: FIRMWAREEXE 0x002c26e8
// SYMBOL: _ZN4Json13valueToStringEi
std::string Json::valueToString(int value)
{
    return Json::valueToString(Json::LargestInt(value));
}

// ADDRESS: FIRMWAREEXE 0x002c270c
// SYMBOL: _ZN4Json13valueToStringEj
std::string Json::valueToString(unsigned int value)
{
    return Json::valueToString(Json::LargestUInt(value));
}

// ADDRESS: FIRMWAREEXE 0x002c3028
// SYMBOL: _ZN4Json19valueToQuotedStringEPKc
std::string Json::valueToQuotedString(const char *value)
{
    return Json::valueToQuotedStringN(value, strlen(value));
}

// ADDRESS: FIRMWAREEXE 0x002c3eb4
// SYMBOL: _ZN4Json12StyledWriter15writeWithIndentERKSs
void Json::StyledWriter::writeWithIndent(const std::string &value)
{
    writeIndent();
    document_ += value;
}

// ADDRESS: FIRMWAREEXE 0x002c4bc8
// SYMBOL: _ZN4Json18StyledStreamWriter11writeIndentEv
void Json::StyledStreamWriter::writeIndent()
{
    *document_ << '\n' << indentString_;
}

// ADDRESS: FIRMWAREEXE 0x002c4c30
// SYMBOL: _ZN4Json18StyledStreamWriter6indentEv
void Json::StyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x002c5a40
// SYMBOL: _ZN4Json23BuiltStyledStreamWriter6indentEv
void Json::BuiltStyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x002c5e98
// SYMBOL: _ZN4Json19StreamWriterBuilderD0Ev
Json::StreamWriterBuilder::~StreamWriterBuilder() {}
